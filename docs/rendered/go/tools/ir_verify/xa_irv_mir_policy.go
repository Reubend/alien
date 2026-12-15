// [Alien pure view (go) | 140 fns, 0 structs | 0 effectful]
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
func alValues(xs ...any) []any { return xs }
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

// Return true when `rt-tbls` carries the 7th-element `--strict-unpriv` policy flag (slot 5 is Wave-10 `mir-nhr`).
func xavRtStrictUnprivP(rtTbls any) bool {
	return (!(xavRtTbl(rtTbls, 6, nil) == nil))
}

// Construct `rt-tbls` with optional Tier B `--strict-unpriv` capability-free policy enabled (slot 5 = placeholder mir-nhr).
func xavMakeRtTablesOpts(strictUnpriv bool) []any {
	return append(xavMakeRtTables(), []any{map[any]any{}, strictUnpriv})
}

// Construct `rt-tbls` for linked-image `--image` mode (slot 7 = t allows byte-grounded FMA/F16C MIR ops 215/216/225/226).
func xavMakeRtTablesImage() []any {
	return append(xavMakeRtTables(), []any{map[any]any{}, nil, true})
}

// Return true when `rt-tbls` carries the linked-image byte-grounded CPU feature evidence flag (slot 7 strictly `t`).
func xavRtImageFpxP(rtTbls any) bool {
	return alEq(xavRtTbl(rtTbls, 7, nil), true)
}

// Return true when `rt-tbls` carries the `--allow-priv-isa` marker symbol for narrow Typed Alien-S `l.isa` MIR ops.
func xavRtAllowPrivIsaP(rtTbls any) bool {
	if pairp(rtTbls) {
		return xavListFold(
			func(acc bool, x any) bool {
				return (alTruthy(acc) || alEq(x, alSym("allow-priv-isa")))
			},
			nil,
			rtTbls,
		)
	} else {
		panic("non-exhaustive")
	}
}

// Return `rt-tbls` marked to permit the narrow Typed Alien-S `l.isa` MIR matrix under `--strict-unpriv`.
func xavRtWithAllowPrivIsa(rtTbls []any) []any {
	return append(rtTbls, []any{alSym("allow-priv-isa")})
}

// Build the `xjtbl_* -> exact .data slot span` map from a function's 6th-element jump-table slot manifests.
func xavAmirBuildJspanMap(jtbls any, acc XaiStrIntMap) XaiStrIntMap {
	if (!pairp(jtbls)) {
		return acc
	} else {
		jt := alHead(jtbls)
		if (pairp(jt) && stringp(alHead(jt))) {
			return xavAmirBuildJspanMap(alTail(jtbls), alPut(acc, alHead(jt), xavListLen(alTail(jt))))
		} else {
			return xavAmirBuildJspanMap(alTail(jtbls), acc)
		}
	}
}

// Delete a single register `r`'s exclusive unsigned upper bound from `(ubnds, um)` in O(1).
func xavUbndDelReg(ubnds XaiIntIntMap, um int64, r int64) (XaiIntIntMap, int64) {
	bit := xavBitm(r)
	if ((um & bit) == 0) {
		return ubnds, um
	} else {
		return alDel(ubnds, r), (um & (bit ^ 65535))
	}
}

// Delete every register whose bit is set in `kill` from `ubnds`, stopping as soon as `kill` reaches zero.
// local
func xavUbndDelKillLoop(ubnds XaiIntIntMap, kill int64, r int64) XaiIntIntMap {
	if (kill == 0) {
		return ubnds
	} else if ((kill & 1) == 0) {
		return xavUbndDelKillLoop(ubnds, alShr(kill, 1), alWrap((r + 1)))
	} else {
		return xavUbndDelKillLoop(alDel(ubnds, r), alShr(kill, 1), alWrap((r + 1)))
	}
}

// Clear all unsigned upper bounds in bitmask `mask` from `(ubnds, um)`, skipping in O(1) when disjoint.
func xavUbndDelMask(ubnds XaiIntIntMap, um int64, mask int64) (XaiIntIntMap, int64) {
	kill := (um & mask)
	if (kill == 0) {
		return ubnds, um
	} else {
		return xavUbndDelKillLoop(ubnds, kill, 0), (um & (kill ^ 65535))
	}
}

// Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`) to `min(old, u)`.
func xavUbndTighten(ubnds XaiIntIntMap, um int64, r int64, u int64) (XaiIntIntMap, int64) {
	if ((r < 0) || (r >= 16) || (u <= 0)) {
		return ubnds, um
	} else {
		bit := xavBitm(r)
		if (!((um & bit) == 0)) {
			old := alGet(ubnds, r)
			if (u < old) {
				return alPut(ubnds, r, u), um
			} else {
				return ubnds, um
			}
		} else {
			return alPut(ubnds, r, u), (um | bit)
		}
	}
}

// Compare active unsigned upper bounds for bitmask `m` across two maps without generic HAMT NaN scans.
// local
func xavUbndEqLoop(u1 XaiIntIntMap, u2 XaiIntIntMap, m int64, r int64) bool {
	if (m == 0) {
		return true
	} else if ((m & 1) == 0) {
		return xavUbndEqLoop(u1, u2, alShr(m, 1), alWrap((r + 1)))
	} else if (alGet(u1, r) == alGet(u2, r)) {
		return xavUbndEqLoop(u1, u2, alShr(m, 1), alWrap((r + 1)))
	} else {
		return nil
	}
}

// Fast pointer- and bitmask-first equality for separate `(ubnds, um)` pairs.
func xavUbndEqP(u1 XaiIntIntMap, m1 int64, u2 XaiIntIntMap, m2 int64) bool {
	if (!(m1 == m2)) {
		return nil
	} else if ((m1 == 0) || alEq(u1, u2)) {
		return true
	} else {
		return xavUbndEqLoop(u1, u2, m1, 0)
	}
}

// Update common keys in `acc` (started from `u1` with dropped keys removed) to `max(u1[r], u2[r])`.
// local
func xavUbndMergeCommon(acc XaiIntIntMap, u2 XaiIntIntMap, common int64, r int64) XaiIntIntMap {
	if (common == 0) {
		return acc
	} else if ((common & 1) == 0) {
		return xavUbndMergeCommon(acc, u2, alShr(common, 1), alWrap((r + 1)))
	} else {
		va := alGet(acc, r)
		vb := alGet(u2, r)
		return xavUbndMergeCommon(
			func() any { if (vb > va) { return alPut(acc, r, vb) }; return acc }(),
			u2,
			alShr(common, 1),
			alWrap((r + 1)),
		)
	}
}

// Merge two `(ubnds, um)` pairs at a CFG join (`max` on common registers, drop others), keeping `u1` eq when unchanged.
func xavUbndMerge(u1 XaiIntIntMap, m1 int64, u2 XaiIntIntMap, m2 int64) (XaiIntIntMap, int64) {
	if ((m1 == m2) && alEq(u1, u2)) {
		return u1, m1
	} else {
		common := (m1 & m2)
		if (common == 0) {
			return func() any {
				if (m1 == 0) {
					return u1
				} else if (m2 == 0) {
					return u2
				} else {
					return map[any]any{}
				}
			}(), 0
		} else {
			drop := (m1 & (common ^ 65535))
			u1d := func() any { if (drop == 0) { return u1 }; return xavUbndDelKillLoop(u1, drop, 0) }()
			return xavUbndMergeCommon(u1d, u2, common, 0), common
		}
	}
}

// Compute `1 << sh` for `sh` in `1..31` (logical right shift upper-bound width for `shr-ri`).
// local
func xavUbndPow2(sh int64) int64 {
	return alWrap(alShl(1, sh))
}

// Advance per-GPR exclusive unsigned upper bounds `(ubnds, um)` across one MIR instruction.
// Opcodes verified against `src/xa_ir_asm.aln`: 1=mov-rr, 4=mov-ri, 10=cmp-ri, 13=test-ri (flag-only),
// 24=sub-rr, 27=xor-rr, 31=and-ri, 35=shr-ri (logical), 36=sar-ri (signed, clears), 141=movzx-rb,
// 163=xor-rr32. All other GPR writes clear via fail-closed `xav-gpr-write-superset`.
func xavUbndStepInst(ins []any, ubnds XaiIntIntMap, um int64) (XaiIntIntMap, int64) {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 10, 13, 21, 22, 28, 263, 60:
		return ubnds, um
	case 4:
		d := xavI1(ins)
		imm := xavI2(ins)
		if (alTruthy(fixnump(imm)) && (imm >= 0) && (imm <= 2147483646)) {
			return alPut(ubnds, d, alWrap((imm + 1))), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 24, 27, 163:
		d := xavI1(ins)
		if alEqual(d, xavI2(ins)) {
			return alPut(ubnds, d, 1), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		if (!((um & xavBitm(s)) == 0)) {
			return alPut(ubnds, d, alGet(ubnds, s)), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 31:
		d := xavI1(ins)
		m := xavI2(ins)
		if (alTruthy(fixnump(m)) && (m >= 0) && (m <= 2147483646)) {
			return alPut(ubnds, d, alWrap((m + 1))), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 35:
		d := xavI1(ins)
		imm := xavI2(ins)
		k := func() any { if alTruthy(fixnump(imm)) { return (imm & 63) }; return 0 }()
		if ((k >= 33) && (k <= 63)) {
			return alPut(ubnds, d, xavUbndPow2(alWrap((64 - k)))), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 140:
		d := xavI2(ins)
		if ((!((um & xavBitm(d)) == 0)) && (alGet(ubnds, d) <= 1)) {
			return alPut(ubnds, d, 2), (um | xavBitm(d))
		} else {
			return xavUbndDelReg(ubnds, um, d)
		}
	case 141:
		d := xavI1(ins)
		return alPut(ubnds, d, 256), (um | xavBitm(d))
	case 9, 59, 53:
		return xavUbndDelMask(ubnds, um, 4039)
	default:
		if (um == 0) {
			return ubnds, 0
		} else {
			return xavUbndDelMask(ubnds, um, xavGprWriteSuperset(ins))
		}
	}
}

// Register equal to `r` at the bound's compare through a same-block copy (`s` the block start): scanning back from
// `i`, the nearest `mov x, r` or `mov r, x` when neither register is written between it and the compare (`wm`, the
// registers written so far), else -1. The x86-64 peephole forwards a scrutinee spill into a `mov rax, r11` and then
// reads the compare from r11 while the jump-table load still indexes with rax.
// local
func xavUbndCopyPartner(imap XaiInstVec, s int64, i int64, r int64, wm int64) int64 {
	if (i < s) {
		return -1
	} else {
		ins := alAt(imap, i)
		w := xavGprWriteSuperset(ins)
		d := xavI1(ins)
		src := xavI2(ins)
		if ((alHead(ins) == 1) &&
			alTruthy(fixnump(d)) &&
			alTruthy(fixnump(src)) &&
			(!(d == src)) &&
			((d == r) || (src == r))) {
			x := func() any { if (d == r) { return src }; return d }()
			if ((wm & (xavBitm(r) | xavBitm(x))) == 0) {
				return x
			} else {
				return -1
			}
		} else if (!((w & xavBitm(r)) == 0)) {
			return -1
		} else {
			return xavUbndCopyPartner(imap, s, alWrap((i - 1)), r, (wm | w))
		}
	}
}

// Detect an adjacent `cmp-ri r, K` (`op 10`, `0 <= K < 2^31`) immediately followed by an unsigned conditional
// jump (`op 5|6`, cc in ae/a/b/be/e) ending block `[s, e)` with distinct taken and fallthrough blocks.
// Returns `(values target-blk reg exclusive-ubnd partner)`, the same bound also holding for `partner` (a copy of `reg`
// at the compare, xav-ubnd-copy-partner; -1 when none), or `(values -1 -1 0 -1)` when no unsigned bound is proved.
func xavUbndBranchEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64) (any, any, any, any) {
	tb, r, k := xavUbndBranchEdge0(imap, s, e, l2b, fallBlk)
	return tb, r, k, func() any { if (tb < 0) { return -1 }; return xavUbndCopyPartner(imap, s, alWrap((e - 3)), r, 0) }()
}

// xav-ubnd-branch-edge without the copy partner: `(values target-blk reg exclusive-ubnd)` or `(values -1 -1 0)`.
// local
func xavUbndBranchEdge0(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64) (any, any, any) {
	i0 := alWrap((e - 1))
	if (i0 < alWrap((s + 1))) {
		return -1, -1, 0
	} else {
		ins0 := alAt(imap, i0)
		ins1 := alAt(imap, alWrap((i0 - 1)))
		op0 := alHead(ins0)
		op1 := alHead(ins1)
		if (!((op1 == 10) &&
			((op0 == 5) || (op0 == 6)) &&
			alTruthy(fixnump(xavI1(ins1))) &&
			(xavI1(ins1) >= 0) &&
			(xavI1(ins1) < 16) &&
			alTruthy(fixnump(xavI2(ins1))) &&
			(xavI2(ins1) >= 0) &&
			(xavI2(ins1) <= 2147483646))) {
			return -1, -1, 0
		} else {
			r := xavI1(ins1)
			k := xavI2(ins1)
			cc := xavI1(ins0)
			tk := xavLblKey(xavI2(ins0))
			tblk := func() any { if alHas(l2b, tk) { return alGet(l2b, tk) }; return -1 }()
			if ((tblk < 0) || (tblk == fallBlk)) {
				return -1, -1, 0
			} else if (alEqual(cc, "ae") && (k >= 1)) {
				return fallBlk, r, k
			} else if alEqual(cc, "a") {
				return fallBlk, r, alWrap((k + 1))
			} else if (alEqual(cc, "b") && (k >= 1)) {
				return tblk, r, k
			} else if alEqual(cc, "be") {
				return tblk, r, alWrap((k + 1))
			} else if alEqual(cc, "e") {
				return tblk, r, alWrap((k + 1))
			} else if alEqual(cc, "ne") {
				return fallBlk, r, alWrap((k + 1))
			} else {
				return -1, -1, 0
			}
		}
	}
}

// Apply an unsigned upper-bound refinement `(r < u)` to outgoing edges targeting `tgt-blk`.
func xavUbndMarkEdges(edges XaiEdgeList, tgtBlk int64, r int64, u int64, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		ed := alHead(edges)
		b := alHead(ed)
		st := alTail(ed)
		if (b == tgtBlk) {
			nub, num := xavUbndTighten(alAt(st, 11), alAt(st, 12), r, u)
			return xavUbndMarkEdges(
				alTail(edges),
				tgtBlk,
				r,
				u,
				alCons(alCons(b, xavAmirStCfiOf(
					xavAmirMkSt(
						alAt(st, 0),
						alAt(st, 1),
						alAt(st, 2),
						alAt(st, 3),
						alAt(st, 4),
						alAt(st, 5),
						alAt(st, 6),
						alAt(st, 7),
						alAt(st, 8),
						alAt(st, 9),
						alAt(st, 10),
						nub,
						num,
						alAt(st, 13),
					),
					st,
				)), acc),
			)
		} else {
			return xavUbndMarkEdges(alTail(edges), tgtBlk, r, u, alCons(ed, acc))
		}
	}
}

// Locate the index of the `(44 dst base idx)` table-load instruction for a jump-table block ending at `e - 1`,
// returning `(values load-idx tlbl)` or `(values -1 nil)`.
func xavAmirJtblLoadSite(imap XaiInstVec, s int64, cur int64, dstReg int64, rem int64) any {
	if ((cur < s) || (rem < 0)) {
		return alValues(-1, nil)
	} else {
		ins := alAt(imap, cur)
		op := alHead(ins)
		if ((op == 44) && (xavI1(ins) == dstReg)) {
			if ((cur > s) && (xavListLen(ins) == 4)) {
				i2 := alAt(imap, alWrap((cur - 1)))
				if ((alHead(i2) == 15) &&
					(xavI1(i2) == xavI2(ins)) &&
					stringp(xavI2(i2)) &&
					alTruthy(xavAmirUserNsP(xavI2(i2), "xjtbl_"))) {
					return alValues(cur, xavI2(i2))
				} else {
					return alValues(-1, nil)
				}
			} else {
				return alValues(-1, nil)
			}
		} else if ((op == 9) ||
			(op == 59) ||
			(op == 53) ||
			(op == 54) ||
			(op == 55) ||
			(op == 243) ||
			(op == 244)) {
			return alValues(-1, nil)
		} else if (!((xavGprWriteSuperset(ins) & xavBitm(dstReg)) == 0)) {
			return alValues(-1, nil)
		} else {
			return xavAmirJtblLoadSite(imap, s, alWrap((cur - 1)), dstReg, alWrap((rem - 1)))
		}
	}
}

// Verify pre-step at a jump-table `(44 dst base idx)` load that `0 <= unsigned(idx) < span` holds in `st`.
func xavAmirJtblBoundsErr(ins []any, st XaiAmirSt, tlbl string, span int64, fnName string, idx int64) string {
	ireg := xavI3(ins)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	if (span <= 0) {
		return alCat(fnName, "@", alStr(idx), ": jump-table dispatch ", tlbl, " has non-positive span")
	} else if ((um & xavBitm(ireg)) == 0) {
		return alCat(fnName, "@", alStr(idx), ": jump-table dispatch ", tlbl, " index ", xavRegName(ireg), " not proven in [0, ", alStr(span), ")")
	} else if (alGet(ubnds, ireg) > span) {
		return alCat(fnName, "@", alStr(idx), ": jump-table dispatch ", tlbl, " index ", xavRegName(ireg), " bound ", alStr(alGet(ubnds, ireg)), " exceeds table span ", alStr(span))
	} else {
		return ""
	}
}

// Exact SysV GPR arity (`1..4`, or `-1` if non-user-callable) for public `rt_ext_bytes_*` builtins emitted by user MIR.
// Excludes internal helpers (`rt_ext_bytes_resolve`, `rt_ext_bytes_prescan_no_host*`) and data labels.
// local
func xavAmirRtArityExtBytes(nm string) int64 {
	if (!((alLen(nm) >= 14) && alTruthy(stringEqAt(nm, 0, "rt_ext_bytes_")))) {
		return -1
	} else if (alEqual(nm, "rt_ext_bytes_p") ||
		alEqual(nm, "rt_ext_bytes_from_str") ||
		alEqual(nm, "rt_ext_bytes_len")) {
		return 1
	} else if (alEqual(nm, "rt_ext_bytes_u8_at") ||
		alEqual(nm, "rt_ext_bytes_u16_at") ||
		alEqual(nm, "rt_ext_bytes_u32_at") ||
		alEqual(nm, "rt_ext_bytes_i64_at") ||
		alEqual(nm, "rt_ext_bytes_u64_at") ||
		alEqual(nm, "rt_ext_bytes_eq")) {
		return 2
	} else if (alEqual(nm, "rt_ext_bytes_slice") ||
		alEqual(nm, "rt_ext_bytes_to_str") ||
		alEqual(nm, "rt_ext_bytes_eq_str_at")) {
		return 3
	} else if (alEqual(nm, "rt_ext_bytes_crc32c") ||
		alEqual(nm, "rt_ext_bytes_cmp_str_range") ||
		alEqual(nm, "rt_ext_bytes_f32_dot_at") ||
		alEqual(nm, "rt_ext_bytes_f32_l2_at") ||
		alEqual(nm, "rt_ext_bytes_f32_dot_at_u") ||
		alEqual(nm, "rt_ext_bytes_f32_l2_at_u")) {
		return 4
	} else {
		return -1
	}
}

// Exact SysV GPR arity (`1..6`, or `-1` if non-user-callable) for public `rt_mut_bytes_*` builtins emitted by user MIR.
// Excludes internal helpers (`rt_mut_bytes_resolve`, `rt_mut_bytes_src_resolve`, `rt_mut_bytes_vp8_fancy_strip`,
// `rt_mut_bytes_color_strip420`, `rt_mut_bytes_wrap`) and data labels (`rt_mut_bytes_gen`).
// local
func xavAmirRtArityMutBytes(nm string) int64 {
	if (!((alLen(nm) >= 14) && alTruthy(stringEqAt(nm, 0, "rt_mut_bytes_")))) {
		return -1
	} else if (alEqual(nm, "rt_mut_bytes_p") || alEqual(nm, "rt_mut_bytes_len")) {
		return 1
	} else if (alEqual(nm, "rt_mut_bytes_u8_at") ||
		alEqual(nm, "rt_mut_bytes_u16_at") ||
		alEqual(nm, "rt_mut_bytes_u32_at") ||
		alEqual(nm, "rt_mut_bytes_i64_at")) {
		return 2
	} else if (alEqual(nm, "rt_mut_bytes_set_u8") ||
		alEqual(nm, "rt_mut_bytes_set_u16") ||
		alEqual(nm, "rt_mut_bytes_set_u32") ||
		alEqual(nm, "rt_mut_bytes_set_i64")) {
		return 3
	} else if alEqual(nm, "rt_mut_bytes_fill") {
		return 4
	} else if alEqual(nm, "rt_mut_bytes_copy_from") {
		return 5
	} else if (alEqual(nm, "rt_mut_bytes_swizzle4") ||
		alEqual(nm, "rt_mut_bytes_color_conv") ||
		alEqual(nm, "rt_mut_bytes_png_unfilter") ||
		alEqual(nm, "rt_mut_bytes_yuv420_to_rgba")) {
		return 6
	} else {
		return -1
	}
}

// Non-prefix runtime lowering/ABI helpers explicitly emitted by AIR/x86-64 lowering for unprivileged user MIR.
// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) lookup with zero list allocation. Excludes the
// raw-pointer runtime-internal helpers (rt_call_clo_vec, rt_big_cmp_abs, rt_cstr_to_num, rt_crc32c_hw, rt_el_core,
// rt_ryu_ent_mv, rt_sha256_blocks_shani, rt_sha1_blocks_shani, rt_vref_f64s, rt_vref_i64s) and rt_error, which user MIR never calls.
// local
func xavAmirRtCoreAllowP(lbl string) bool {
	if (alLen(lbl) < 6) {
		return nil
	} else {
		__xar_case_k := alAt(lbl, 3)
		switch __xar_case_k {
		case 97:
			return (alEqual(lbl, "rt_alloc") ||
				alEqual(lbl, "rt_alloc_slow") ||
				alEqual(lbl, "rt_alloc_clo") ||
				alEqual(lbl, "rt_arena_enter") ||
				alEqual(lbl, "rt_arena_exit") ||
				alEqual(lbl, "rt_arena_exit_mv") ||
				alEqual(lbl, "rt_arena_unwind_to") ||
				alEqual(lbl, "rt_arena_unwind_to_depth") ||
				alEqual(lbl, "rt_add2") ||
				alEqual(lbl, "rt_add2_fold"))
		case 98:
			return alEqual(lbl, "rt_bad_ret")
		case 99:
			return (alEqual(lbl, "rt_call_clo") || alEqual(lbl, "rt_cmp") || alEqual(lbl, "rt_cmp_i"))
		case 100:
			return (alEqual(lbl, "rt_div_zero") || alEqual(lbl, "rt_div2"))
		case 101:
			return (alEqual(lbl, "rt_equal_bool") || (xavAmirRtArityExtBytes(lbl) >= 0))
		case 102:
			return (alEqual(lbl, "rt_fx_ovf") ||
				alEqual(lbl, "rt_f64_both") ||
				alEqual(lbl, "rt_f64_box") ||
				alEqual(lbl, "rt_f64_box_slow") ||
				alEqual(lbl, "rt_f64_to_str_raw") ||
				alEqual(lbl, "rt_f64_unbox") ||
				alEqual(lbl, "rt_f64_from_i64_u") ||
				alEqual(lbl, "rt_fma_soft_f64") ||
				alEqual(lbl, "rt_fma_soft_f32") ||
				alEqual(lbl, "rt_fmsub_soft_f64") ||
				alEqual(lbl, "rt_fmsub_soft_f32") ||
				alEqual(lbl, "rt_fma_soft_v2f64") ||
				alEqual(lbl, "rt_fma_soft_v4f32") ||
				alEqual(lbl, "rt_f16_to_f32") ||
				alEqual(lbl, "rt_f32_to_f16") ||
				alEqual(lbl, "rt_f16_widen_v") ||
				alEqual(lbl, "rt_f16_narrow_v"))
		case 103:
			return alEqual(lbl, "rt_gc_oom")
		case 105:
			return alEqual(lbl, "rt_i64_to_val")
		case 109:
			return (alEqual(lbl, "rt_mul2") ||
				alEqual(lbl, "rt_mul2_fold") ||
				alEqual(lbl, "rt_mod2") ||
				alEqual(lbl, "rt_map_get_str_range") ||
				(xavAmirRtArityMutBytes(lbl) >= 0))
		case 110:
			return alEqual(lbl, "rt_neg")
		case 114:
			return alEqual(lbl, "rt_rem_slot")
		case 115:
			return (alEqual(lbl, "rt_sandbox_fuel_err") ||
				alEqual(lbl, "rt_sandbox_tick") ||
				alEqual(lbl, "rt_sb_cap_err") ||
				alEqual(lbl, "rt_sb_stack_err") ||
				alEqual(lbl, "rt_soft_f64_floor") ||
				alEqual(lbl, "rt_soft_f64_ceil") ||
				alEqual(lbl, "rt_soft_f64_trunc") ||
				alEqual(lbl, "rt_soft_f64_round") ||
				alEqual(lbl, "rt_sub2") ||
				alEqual(lbl, "rt_sub2_fold") ||
				alEqual(lbl, "rt_slice_chk") ||
				alEqual(lbl, "rt_str_append2") ||
				alEqual(lbl, "rt_str_range_eq") ||
				alEqual(lbl, "rt_str_range_to_str") ||
				alEqual(lbl, "rt_str_range_to_sym"))
		case 116:
			return (alEqual(lbl, "rt_tail_guard") ||
				alEqual(lbl, "rt_tail_guard_chk") ||
				alEqual(lbl, "rt_type_err"))
		case 117:
			return (alEqual(lbl, "rt_unwind_return") || alEqual(lbl, "rt_u64_to_val"))
		case 118:
			return (alEqual(lbl, "rt_val_to_i64") || alEqual(lbl, "rt_val_to_raw_i64"))
		case 119:
			return (alEqual(lbl, "rt_w1d_in_nursery") ||
				alEqual(lbl, "rt_w1d_vec_writable") ||
				alEqual(lbl, "rt_w1d_strbuf_writable") ||
				alEqual(lbl, "rt_w1d_hash_seed") ||
				alEqual(lbl, "rt_w1d_u64_to_val") ||
				alEqual(lbl, "rt_w1d_i64_to_val") ||
				alEqual(lbl, "rt_w1d_val_to_low_u64"))
		case 120:
			return alEqual(lbl, "rt_x64_wr_slow")
		default:
			return nil
		}
	}
}

// Only names in the public ACR arity table are callable. Family prefixes are dispatch keys, not grants.
// local
func xavAmirRtAcrAllowP(lbl string) bool {
	return (xavAmirRtArityAcr(lbl) >= 0)
}

// Tier A FFI allowlist: the exact `rt_ffi_*` entrypoints the compiler emits for user MIR (src/xa_comp_mac.aln,
// src/xa_air_lower*.aln, src/xa_be_x64*.aln), dispatched in O(1) on byte 7, so a new internal FFI helper (`*_raw`,
// `*_slow`, cleanup, trap or sandbox-cap routines) is never user-callable by accident.
// local
func xavAmirRtFfiAllowP(lbl string) bool {
	if (alLen(lbl) < 9) {
		return nil
	} else {
		__xar_case_k := alAt(lbl, 7)
		switch __xar_case_k {
		case 97:
			return alEqual(lbl, "rt_ffi_alloc_buf")
		case 98:
			return (alEqual(lbl, "rt_ffi_bool_to_val") || alEqual(lbl, "rt_ffi_box_f64"))
		case 99:
			return (alEqual(lbl, "rt_ffi_cleanup_pop_one") ||
				alEqual(lbl, "rt_ffi_cleanup_unwind") ||
				alEqual(lbl, "rt_ffi_clear_last_err") ||
				alEqual(lbl, "rt_ffi_copy_at") ||
				alEqual(lbl, "rt_ffi_cstr_to_val"))
		case 101:
			return alEqual(lbl, "rt_ffi_ext_bytes_wrap")
		case 102:
			return (alEqual(lbl, "rt_ffi_f64_dot_norm_ptr") ||
				alEqual(lbl, "rt_ffi_f64_dot_ptr") ||
				alEqual(lbl, "rt_ffi_f64_dot_ptr_u") ||
				alEqual(lbl, "rt_ffi_find_json_special") ||
				alEqual(lbl, "rt_ffi_free_buf"))
		case 104:
			return (alEqual(lbl, "rt_ffi_handle_new") ||
				alEqual(lbl, "rt_ffi_handle_get") ||
				alEqual(lbl, "rt_ffi_handle_set") ||
				alEqual(lbl, "rt_ffi_handle_take") ||
				alEqual(lbl, "rt_ffi_handle_put") ||
				alEqual(lbl, "rt_ffi_handle_poison") ||
				alEqual(lbl, "rt_ffi_handle_free") ||
				alEqual(lbl, "rt_ffi_handle_valid_p"))
		case 105:
			return alEqual(lbl, "rt_ffi_i64_to_val")
		case 109:
			return (alEqual(lbl, "rt_ffi_memcpy") || alEqual(lbl, "rt_ffi_memeq") || alEqual(lbl, "rt_ffi_memset"))
		case 110:
			return alEqual(lbl, "rt_ffi_null_ptr")
		case 112:
			return (alEqual(lbl, "rt_ffi_parse_f64_to") ||
				alEqual(lbl, "rt_ffi_parse_i64_to") ||
				alEqual(lbl, "rt_ffi_ptr_add") ||
				alEqual(lbl, "rt_ffi_ptr_null_p"))
		case 114:
			return (alEqual(lbl, "rt_ffi_read_bytes") ||
				alEqual(lbl, "rt_ffi_read_cstr") ||
				alEqual(lbl, "rt_ffi_read_f32") ||
				alEqual(lbl, "rt_ffi_read_f64") ||
				alEqual(lbl, "rt_ffi_read_f64_vec") ||
				alEqual(lbl, "rt_ffi_read_f64_vec_into") ||
				alEqual(lbl, "rt_ffi_read_i32") ||
				alEqual(lbl, "rt_ffi_read_i64") ||
				alEqual(lbl, "rt_ffi_read_i64_fx") ||
				alEqual(lbl, "rt_ffi_read_i64_vec") ||
				alEqual(lbl, "rt_ffi_read_leb128_to") ||
				alEqual(lbl, "rt_ffi_read_str") ||
				alEqual(lbl, "rt_ffi_read_u32") ||
				alEqual(lbl, "rt_ffi_read_u32_be") ||
				alEqual(lbl, "rt_ffi_read_u64_be") ||
				alEqual(lbl, "rt_ffi_read_u8") ||
				alEqual(lbl, "rt_ffi_read_zigzag_array") ||
				alEqual(lbl, "rt_ffi_read_zigzag_to"))
		case 115:
			return (alEqual(lbl, "rt_ffi_scan_copy_json_str") ||
				alEqual(lbl, "rt_ffi_secret_alloc") ||
				alEqual(lbl, "rt_ffi_set_last_err") ||
				alEqual(lbl, "rt_ffi_set_last_err_val") ||
				alEqual(lbl, "rt_ffi_skip_json_ws") ||
				alEqual(lbl, "rt_ffi_span_eq") ||
				alEqual(lbl, "rt_ffi_state_get") ||
				alEqual(lbl, "rt_ffi_state_set"))
		case 117:
			return alEqual(lbl, "rt_ffi_u64_to_val")
		case 118:
			return (alEqual(lbl, "rt_ffi_val_to_bool") ||
				alEqual(lbl, "rt_ffi_val_to_cstr_buf") ||
				alEqual(lbl, "rt_ffi_val_to_f32") ||
				alEqual(lbl, "rt_ffi_val_to_f64") ||
				alEqual(lbl, "rt_ffi_val_to_i32") ||
				alEqual(lbl, "rt_ffi_val_to_i64") ||
				alEqual(lbl, "rt_ffi_val_to_u32") ||
				alEqual(lbl, "rt_ffi_val_to_u64"))
		case 119:
			return (alEqual(lbl, "rt_ffi_write_bytes") ||
				alEqual(lbl, "rt_ffi_write_f32") ||
				alEqual(lbl, "rt_ffi_write_f64") ||
				alEqual(lbl, "rt_ffi_write_f64_vec") ||
				alEqual(lbl, "rt_ffi_write_i32") ||
				alEqual(lbl, "rt_ffi_write_i64") ||
				alEqual(lbl, "rt_ffi_write_i64_dec") ||
				alEqual(lbl, "rt_ffi_write_i64_vec") ||
				alEqual(lbl, "rt_ffi_write_leb128") ||
				alEqual(lbl, "rt_ffi_write_u32_be") ||
				alEqual(lbl, "rt_ffi_write_u64_be") ||
				alEqual(lbl, "rt_ffi_write_u8") ||
				alEqual(lbl, "rt_ffi_write_zigzag") ||
				alEqual(lbl, "rt_ffi_write_zigzag_array") ||
				alEqual(lbl, "rt_ffi_write_zigzag_from"))
		case 122:
			return alEqual(lbl, "rt_ffi_zeroize")
		default:
			return nil
		}
	}
}

// True when `lbl` is a runtime-internal argument-taking `rt_err_*` helper that compiled user MIR never calls directly
// (user MIR only emits `rt_err_i64_val` and 0-argument error traps).
// local
func xavAmirRtInternalErrP(lbl string) bool {
	return ((alLen(lbl) >= 10) &&
		alTruthy(stringEqAt(lbl, 0, "rt_err_")) &&
		(alEqual(lbl, "rt_err_i64_msg") ||
			alEqual(lbl, "rt_err_arity_clo") ||
			alEqual(lbl, "rt_err_vsz") ||
			alEqual(lbl, "rt_err_expects") ||
			alEqual(lbl, "rt_err_len_type") ||
			alEqual(lbl, "rt_err_not_f64") ||
			alEqual(lbl, "rt_err_not_i64v") ||
			alEqual(lbl, "rt_err_not_f64v") ||
			alEqual(lbl, "rt_err_not_f32v") ||
			alEqual(lbl, "rt_err_not_i32v") ||
			alEqual(lbl, "rt_err_not_u8v")))
}

// Tier A fast path for an `rt_*` string already cleared by `internal-unwind-p` and `rt-data-lbl-p`.
// Explicitly excludes runtime-internal argument-taking `rt_err_*` helpers and `pal_`/`lib_` sub-prefixes.
// local
func xavAmirRtCallableFastP(lbl string) bool {
	if alTruthy(xavAmirRtInternalErrP(lbl)) {
		return nil
	} else if alTruthy(stringEqAt(lbl, 0, "rt_b_")) {
		return ((!(alTruthy(stringEqAt(lbl, 5, "pal_")))) && (!(alTruthy(stringEqAt(lbl, 5, "lib_")))))
	} else if alTruthy(xavTrapLabelP(lbl)) {
		return true
	} else if alTruthy(stringEqAt(lbl, 0, "rt_err_")) {
		return true
	} else if alTruthy(stringEqAt(lbl, 0, "rt_prim_")) {
		return true
	} else if alTruthy(stringEqAt(lbl, 0, "rt_fbip_")) {
		return ((!(alTruthy(stringEqAt(lbl, 8, "pal_")))) && (!(alTruthy(stringEqAt(lbl, 8, "lib_")))))
	} else if alTruthy(stringEqAt(lbl, 0, "rt_ffi_")) {
		return xavAmirRtFfiAllowP(lbl)
	} else if alTruthy(stringEqAt(lbl, 0, "rt_acr_")) {
		return xavAmirRtAcrAllowP(lbl)
	} else {
		return xavAmirRtCoreAllowP(lbl)
	}
}

// Tier A (default): true when `lbl` is an audited user-callable `rt_*` runtime entrypoint.
// Rejects all `rt_pal_*`, `rt_gc_run`, `rt_old_alloc`, `rt_w1s_*`, `rt_w2s_*`, `rt_w2p_*`,
// `rt_acr_reactor_*`, `rt_acr_slab_*`, `rt_acr_uring_*`, `rt_acr_ctx_*`, `rt_lib_*`, `rt_perm_*`,
// `rt_clone_thread`, `rt_jit_invoke_tramp`, raw internal FFI/ACR/crypto helpers, and any uncatalogued symbol.
func xavAmirRtCallableP(lbl any) bool {
	if (!stringp(lbl)) {
		return nil
	} else if (!(alTruthy(stringEqAt(lbl, 0, "rt_")))) {
		return true
	} else if alTruthy(xavAmirInternalUnwindP(lbl)) {
		return nil
	} else if alTruthy(xavAmirRtDataLblP(lbl)) {
		return nil
	} else {
		return xavAmirRtCallableFastP(lbl)
	}
}

// True when a `rt_b_*` or `rt_clo_*` suffix names an effectful builtin (IO/FS/Net/Exec/Actors/JIT/FFI).
// Dispatches on the first byte of `suf` so pure builtins reject in 1-4 prefix checks.
// local
func xavAmirEffectfulBuiltinSuffixP(suf string) bool {
	if (alLen(suf) == 0) {
		return nil
	} else {
		__xar_case_k := alAt(suf, 0)
		switch __xar_case_k {
		case 97:
			return stringEqAt(suf, 0, "append_file")
		case 98:
			return stringEqAt(suf, 0, "bytes_write_file")
		case 99:
			return stringEqAt(suf, 0, "cli_args")
		case 100:
			return stringEqAt(suf, 0, "demonitor")
		case 101:
			return (alTruthy(stringEqAt(suf, 0, "exit_signal")) ||
				alTruthy(stringEqAt(suf, 0, "eval")) ||
				alTruthy(stringEqAt(suf, 0, "exit")))
		case 102:
			return (alTruthy(stringEqAt(suf, 0, "fd_")) ||
				alTruthy(stringEqAt(suf, 0, "ffi_")) ||
				alTruthy(stringEqAt(suf, 0, "future")) ||
				alTruthy(stringEqAt(suf, 0, "force")))
		case 103:
			return stringEqAt(suf, 0, "getenv")
		case 108:
			return (alTruthy(stringEqAt(suf, 0, "link")) ||
				alTruthy(stringEqAt(suf, 0, "load")) ||
				alTruthy(stringEqAt(suf, 0, "lib_")))
		case 109:
			return (alTruthy(stringEqAt(suf, 0, "mmap_")) ||
				alTruthy(stringEqAt(suf, 0, "monitor")) ||
				alTruthy(stringEqAt(suf, 0, "monotonic_")) ||
				alTruthy(stringEqAt(suf, 0, "make_pid")))
		case 110:
			return stringEqAt(suf, 0, "node_")
		case 112:
			return (alTruthy(stringEqAt(suf, 0, "proc_")) ||
				alTruthy(stringEqAt(suf, 0, "print")) ||
				alTruthy(stringEqAt(suf, 0, "pid_alive")) ||
				alTruthy(stringEqAt(suf, 0, "par_run")) ||
				alTruthy(stringEqAt(suf, 0, "pmap")) ||
				alTruthy(stringEqAt(suf, 0, "pfold")) ||
				alTruthy(stringEqAt(suf, 0, "pal_")))
		case 114:
			return (alTruthy(stringEqAt(suf, 0, "read_")) || alTruthy(stringEqAt(suf, 0, "recv")))
		case 115:
			return (alTruthy(stringEqAt(suf, 0, "sys_")) ||
				alTruthy(stringEqAt(suf, 0, "shm_")) ||
				alTruthy(stringEqAt(suf, 0, "spawn")) ||
				alTruthy(stringEqAt(suf, 0, "send")) ||
				alTruthy(stringEqAt(suf, 0, "self")) ||
				alTruthy(stringEqAt(suf, 0, "sleep")) ||
				alTruthy(stringEqAt(suf, 0, "secret_slot_random")) ||
				alTruthy(stringEqAt(suf, 0, "secret_slot_from_ffi")))
		case 116:
			return (alTruthy(stringEqAt(suf, 0, "tcp_")) ||
				alTruthy(stringEqAt(suf, 0, "tcp6_")) ||
				alTruthy(stringEqAt(suf, 0, "trap_exit")))
		case 117:
			return (alTruthy(stringEqAt(suf, 0, "udp_")) ||
				alTruthy(stringEqAt(suf, 0, "unix_")) ||
				alTruthy(stringEqAt(suf, 0, "uring_")) ||
				alTruthy(stringEqAt(suf, 0, "unlink")))
		case 119:
			return (alTruthy(stringEqAt(suf, 0, "write_")) || alTruthy(stringEqAt(suf, 0, "wall_")))
		case 120:
			return (alTruthy(stringEqAt(suf, 0, "xa_jit_")) || alTruthy(stringEqAt(suf, 0, "xa_try")))
		default:
			return nil
		}
	}
}

// Tier B fast path for an `rt_*` string already cleared by Tier A (`xav-amir-rt-callable-fast-p`).
// local
func xavAmirRtStrictUnprivFastP(lbl string) bool {
	if alTruthy(stringEqAt(lbl, 0, "rt_b_")) {
		return (!(alTruthy(xavAmirEffectfulBuiltinSuffixP(alSub(lbl, 5, alLen(lbl))))))
	} else if alTruthy(stringEqAt(lbl, 0, "rt_ffi_")) {
		return nil
	} else if alTruthy(stringEqAt(lbl, 0, "rt_fbip_ffi_")) {
		return nil
	} else if alTruthy(stringEqAt(lbl, 0, "rt_acr_")) {
		return nil
	} else {
		return true
	}
}

// Tier B (`--strict-unpriv`): true when `lbl` is permitted in capability-free pure unprivileged MIR.
// Rejects all `rt_ffi_*`, `rt_fbip_ffi_*`, `rt_acr_*`, and effectful `rt_b_*` entrypoints.
func xavAmirRtStrictUnprivP(lbl any) bool {
	if (!alTruthy(xavAmirRtCallableP(lbl))) {
		return nil
	} else if (!stringp(lbl)) {
		return nil
	} else if (!(alTruthy(stringEqAt(lbl, 0, "rt_")))) {
		return true
	} else {
		return xavAmirRtStrictUnprivFastP(lbl)
	}
}

// Tier B (`--strict-unpriv`): true when static builtin closure `lbl` (`rt_clo_*`) is pure and may be materialized.
func xavAmirCloStrictUnprivP(lbl any) bool {
	if (!stringp(lbl)) {
		return true
	} else if alTruthy(stringEqAt(lbl, 0, "rt_acr_clo_")) {
		return nil
	} else if (!(alTruthy(stringEqAt(lbl, 0, "rt_clo_")))) {
		return true
	} else {
		return (!(alTruthy(xavAmirEffectfulBuiltinSuffixP(alSub(lbl, 7, alLen(lbl))))))
	}
}

// Tier B (`--strict-unpriv`): true when `lbl` names an unverified cross-unit symbol: a label outside `rt_*` and
// outside this dump's function entries that carries an XAO object prefix, a cross-unit `xfn_`/`xfn:` entry, or a
// bare exported closure `xclo:<name>` whose `xfn:<name>` this dump does not define.
func xavAmirStrictCrossUnitLblP(lbl any, fnEntries XaiStrSet) bool {
	if (!stringp(lbl)) {
		return nil
	} else if alTruthy(stringEqAt(lbl, 0, "rt_")) {
		return nil
	} else if alHas(fnEntries, lbl) {
		return nil
	} else if (xavAmirObjpfxLen(lbl) > 0) {
		return true
	} else if (alTruthy(stringEqAt(lbl, 0, "xfn_")) || alTruthy(stringEqAt(lbl, 0, "xfn:"))) {
		return true
	} else if alTruthy(stringEqAt(lbl, 0, "xclo:")) {
		return (!(alHas(fnEntries, alCat("xfn:", alSub(lbl, 5, alLen(lbl))))))
	} else {
		return nil
	}
}

// True when any 8-byte aligned frame slot in `[lo, hi)` is tagged raw, uninitialized, or a dead call-clobbered spill.
// local
func xavAmirStagedSlotsBadP(rslots XaiRslotsMap, lo int64, hi int64) bool {
	if (lo >= hi) {
		return nil
	} else if alTruthy(func() any {
		v := xavRsGet(rslots, lo)
		return ((!(v == nil)) &&
			(!(alEq(v, alSym("nfx")))) &&
			(!(alEq(v, alSym("nfx-nil")))) &&
			(!(alEq(v, alSym("fx")))))
	}()) {
		return true
	} else {
		return xavAmirStagedSlotsBadP(rslots, alWrap((lo + 8)), hi)
	}
}

// Check staged-argument frame window for `(count-reg, base-reg)`: fails closed unless `count-reg` has a proven
// unsigned upper bound `N = ub - 1`. When `N == 0`, `base-reg` is never dereferenced; when `N > 0`, `base-reg`
// MUST be a tracked frame pointer at an aligned offset inside both the allocated stack `[rsp+8 .. -8)` and the
// counted GC-slot window `[rbp - 8*(nslots+1) .. rbp - 8)` whose entire footprint `[off .. off + 8*N)` holds
// initialized tagged values and stays strictly below `-8`.
// local
func xavAmirStagedWindowErr(st XaiAmirSt, cntReg int64, baseReg int64, tgt string, fnName string, idx int64) string {
	fpm := alAt(st, 10)
	ubnds := alAt(st, 11)
	um := alAt(st, 12)
	flags := alAt(st, 2)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	nslots := alAt(st, 1)
	be := func() any { if (alLen(fpm) == 0) { return nil }; return alMapGetOr(fpm, baseReg, nil) }()
	if ((um & xavBitm(cntReg)) == 0) {
		return alCat(fnName, "@", alStr(idx), ": staged-array count in ", xavRegName(cntReg), " has no proven upper bound for ", tgt)
	} else {
		maxCnt := alWrap((alGet(ubnds, cntReg) - 1))
		if (maxCnt <= 0) {
			return ""
		} else if ((be == nil) || (!alTruthy(framed)) || (!alTruthy(hasPushi)) || (!numberp(be))) {
			return alCat(fnName, "@", alStr(idx), ": staged-array base in ", xavRegName(baseReg), " is not a counted frame pointer for ", tgt)
		} else {
			rbpOff := alWrap((be + 8))
			gcLo := alWrap((-8 * alWrap((nslots + 1))))
			endOff := alWrap((rbpOff + alWrap((8 * maxCnt))))
			if (rbpOff < alWrap((alAt(st, 0) + 8))) {
				return alCat(fnName, "@", alStr(idx), ": staged-array base [rbp", alStr(rbpOff), "] below allocated stack rsp for ", tgt)
			} else if ((rbpOff < gcLo) || (rbpOff >= -8) || (!((rbpOff & 7) == 0))) {
				return alCat(fnName, "@", alStr(idx), ": staged-array base [rbp", alStr(rbpOff), "] outside counted GC window for ", tgt)
			} else if (endOff > -8) {
				return alCat(fnName, "@", alStr(idx), ": staged-array footprint [rbp", alStr(rbpOff), " + ", alStr(alWrap((8 * maxCnt))), ") overlaps protected frame header for ", tgt)
			} else if alTruthy(xavAmirStagedSlotsBadP(alAt(st, 6), rbpOff, endOff)) {
				return alCat(fnName, "@", alStr(idx), ": staged-array footprint [rbp", alStr(rbpOff), "..", alStr(endOff), ") contains raw/uninit slot for ", tgt)
			} else {
				return ""
			}
		}
	}
}

// Check one SysV/closure argument register `r` at a call/jmp to `tgt` (or indirect when `tgt` is nil).
// local
func xavAmirCheckArgReg(r int64, fpm XaiFpMap, dm int64, tgt any, allowFrameR int64, allowElblR int64, allowTcR int64, fnName string, idx int64) string {
	bit := xavBitm(r)
	if ((!(r == allowTcR)) && alHas(fpm, alWrap((r + 16)))) {
		return alCat(fnName, "@", alStr(idx), ": thread-context pointer passed in ", xavRegName(r), " to ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }())
	} else if (!((alMapGetOr(fpm, 36, 0) & bit) == 0)) {
		return alCat(fnName, "@", alStr(idx), ": local code label passed in ", xavRegName(r), " to ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }())
	} else if ((!(r == allowElblR)) && (!((alMapGetOr(fpm, 37, 0) & bit) == 0))) {
		return alCat(fnName, "@", alStr(idx), ": rip-relative label address passed in ", xavRegName(r), " to ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }())
	} else if ((!(r == allowFrameR)) && alHas(fpm, r)) {
		return alCat(fnName, "@", alStr(idx), ": frame pointer passed in ", xavRegName(r), " to ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }())
	} else if ((!((dm & bit) == 0)) && alTruthy(xavAmirClobArgCheckedP(tgt, r))) {
		return alCat(fnName, "@", alStr(idx), ": call-clobbered register passed in ", xavRegName(r), " to ", alStr(tgt))
	} else {
		return ""
	}
}

// True when a call-clobbered dead register (state slot 13) in `r` must be rejected at a transfer to `tgt`: every
// direct target but an indirect one (`nil`, whose arity is unknown), the published multi-value return registers
// (checked through the slot-13 publication bad flag instead), r10 of rt_call_clo (an output there) and the
// forwarded argument registers of rt_tail_guard (checked against the tail callee, xav-amir-tg-clob-err).
// local
func xavAmirClobArgCheckedP(tgt any, r int64) bool {
	if (tgt == nil) {
		return nil
	} else if alEqual(tgt, "<mv-return>") {
		return nil
	} else if alEqual(tgt, "rt_call_clo") {
		return (!(r == 10))
	} else if alEqual(tgt, "rt_tail_guard") {
		return (r == 11)
	} else {
		return true
	}
}

// Check every GPR set in `mask` (ascending register order) at a transfer to `tgt` with xav-amir-check-arg-reg.
func xavAmirCheckMaskRegs(mask int64, r int64, fpm XaiFpMap, dm int64, tgt any, allowFrameR int64, allowElblR int64, allowTcR int64, fnName string, idx int64) string {
	if ((mask == 0) || (r >= 16)) {
		return ""
	} else if ((mask & 1) == 0) {
		return xavAmirCheckMaskRegs(
			alShr(mask, 1),
			alWrap((r + 1)),
			fpm,
			dm,
			tgt,
			allowFrameR,
			allowElblR,
			allowTcR,
			fnName,
			idx,
		)
	} else {
		e := xavAmirCheckArgReg(r, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
		if (!(alEqual(e, ""))) {
			return e
		} else {
			return xavAmirCheckMaskRegs(
				alShr(mask, 1),
				alWrap((r + 1)),
				fpm,
				dm,
				tgt,
				allowFrameR,
				allowElblR,
				allowTcR,
				fnName,
				idx,
			)
		}
	}
}

// Check the first `n` SysV GPR argument registers (`rdi, rsi, rdx, rcx, r8, r9`) in exact order with zero list allocation.
// local
func xavAmirCheckSysvN(n int64, fpm XaiFpMap, dm int64, tgt any, allowFrameR int64, allowElblR int64, allowTcR int64, fnName string, idx int64) string {
	if (n <= 0) {
		return ""
	} else {
		e1 := xavAmirCheckArgReg(7, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
		if ((!(alEqual(e1, ""))) || (n <= 1)) {
			return e1
		} else {
			e2 := xavAmirCheckArgReg(6, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
			if ((!(alEqual(e2, ""))) || (n <= 2)) {
				return e2
			} else {
				e3 := xavAmirCheckArgReg(2, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
				if ((!(alEqual(e3, ""))) || (n <= 3)) {
					return e3
				} else {
					e4 := xavAmirCheckArgReg(1, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
					if ((!(alEqual(e4, ""))) || (n <= 4)) {
						return e4
					} else {
						e5 := xavAmirCheckArgReg(8, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
						if ((!(alEqual(e5, ""))) || (n <= 5)) {
							return e5
						} else {
							return xavAmirCheckArgReg(9, fpm, dm, tgt, allowFrameR, allowElblR, allowTcR, fnName, idx)
						}
					}
				}
			}
		}
	}
}

// Check closure-call argument registers `(7, 6, 2, 10)` in exact order with zero list allocation.
// local
func xavAmirCheckCloRegs(fpm XaiFpMap, dm int64, tgt any, allowFrameR int64, fnName string, idx int64) string {
	e := xavAmirCheckSysvN(3, fpm, dm, tgt, allowFrameR, -1, -1, fnName, idx)
	if (!(alEqual(e, ""))) {
		return e
	} else {
		return xavAmirCheckArgReg(10, fpm, dm, tgt, allowFrameR, -1, -1, fnName, idx)
	}
}

// Check `rt_tail_guard` argument registers `(7, 6, 2, 1, 8, 9, 10, 0, 11)` in exact order with zero list allocation.
// local
func xavAmirCheckTgRegs(fpm XaiFpMap, dm int64, tgt any, fnName string, idx int64) string {
	e := xavAmirCheckSysvN(6, fpm, dm, tgt, -1, 11, -1, fnName, idx)
	if (!(alEqual(e, ""))) {
		return e
	} else {
		e7 := xavAmirCheckArgReg(10, fpm, dm, tgt, -1, 11, -1, fnName, idx)
		if (!(alEqual(e7, ""))) {
			return e7
		} else {
			e8 := xavAmirCheckArgReg(0, fpm, dm, tgt, -1, 11, -1, fnName, idx)
			if (!(alEqual(e8, ""))) {
				return e8
			} else {
				return xavAmirCheckArgReg(11, fpm, dm, tgt, -1, 11, -1, fnName, idx)
			}
		}
	}
}

// Exact fixed arity for `rt_b_*` helpers (low char buckets 'a'..'i', mirroring `xa-be-x64-rt-fixed-arity-b-lo`).
// local
func xavAmirRtArityBLo(nm string, c5 int64) int64 {
	__xar_case_k := c5
	switch __xar_case_k {
	case 97:
		if alEqual(nm, "rt_b_assoc") {
			return 2
		} else if alEqual(nm, "rt_b_append_file") {
			return 2
		} else if alEqual(nm, "rt_b_at") {
			return 2
		} else if alEqual(nm, "rt_b_adler32_combine") {
			return 3
		} else if alEqual(nm, "rt_b_adler32_update") {
			return 4
		} else {
			return -1
		}
	case 98:
		if (alEqual(nm, "rt_b_bytes_byte") ||
			alEqual(nm, "rt_b_bytes_u32") ||
			alEqual(nm, "rt_b_bytes_u64") ||
			alEqual(nm, "rt_b_bytes_concat") ||
			alEqual(nm, "rt_b_bits_to_f64") ||
			alEqual(nm, "rt_b_bytes_ascii_upcase") ||
			alEqual(nm, "rt_b_bytes_ascii_downcase") ||
			alEqual(nm, "rt_b_bytes_keccak_f1600") ||
			alEqual(nm, "rt_b_bytes_sha512") ||
			alEqual(nm, "rt_b_bytes_sha384") ||
			alEqual(nm, "rt_b_bytes_sha1") ||
			alEqual(nm, "rt_b_bytes_hmac_sha256_init") ||
			alEqual(nm, "rt_b_bytes_sha256_midstate") ||
			alEqual(nm, "rt_b_bytes_keccak_f1600_4x")) {
			return 1
		} else if (alEqual(nm, "rt_b_bytes_u32_at") ||
			alEqual(nm, "rt_b_bytes_u64_at") ||
			alEqual(nm, "rt_b_bytes_i64_at") ||
			alEqual(nm, "rt_b_bytes_u16_at") ||
			alEqual(nm, "rt_b_bytes_u56_at") ||
			alEqual(nm, "rt_b_bytes_u16be_at") ||
			alEqual(nm, "rt_b_bytes_u32be_at") ||
			alEqual(nm, "rt_b_bytes_f64_at") ||
			alEqual(nm, "rt_b_bytes_f32_at") ||
			alEqual(nm, "rt_b_bytes_f64be_at") ||
			alEqual(nm, "rt_b_bytes_skip_ws") ||
			alEqual(nm, "rt_b_bytes_find_non_ascii") ||
			alEqual(nm, "rt_b_bytes_scan_atom") ||
			alEqual(nm, "rt_b_bytes_find_html_special") ||
			alEqual(nm, "rt_b_bytes_aes128_ecb_block") ||
			alEqual(nm, "rt_b_bytes_aes256_ecb_block") ||
			alEqual(nm, "rt_b_bytes_aes128_ecb_decrypt_block") ||
			alEqual(nm, "rt_b_bytes_aes256_ecb_decrypt_block") ||
			alEqual(nm, "rt_b_bytes_hmac_sha1") ||
			alEqual(nm, "rt_b_bytes_hmac_sha256_mac")) {
			return 2
		} else if (alEqual(nm, "rt_b_bytes_patch_u32") ||
			alEqual(nm, "rt_b_bytes_write_file") ||
			alEqual(nm, "rt_b_bytes_find_byte") ||
			alEqual(nm, "rt_b_bytes_find_json_special") ||
			alEqual(nm, "rt_b_bytes_skip_json_ws") ||
			alEqual(nm, "rt_b_bytes_from_tvec") ||
			alEqual(nm, "rt_b_bytes_to_i64_vec") ||
			alEqual(nm, "rt_b_bytes_to_f64_vec") ||
			alEqual(nm, "rt_b_bytes_to_i32_vec") ||
			alEqual(nm, "rt_b_bytes_to_f32_vec") ||
			alEqual(nm, "rt_b_bytes_crc32c") ||
			alEqual(nm, "rt_b_bytes_keccak_absorb") ||
			alEqual(nm, "rt_b_bytes_blake2b") ||
			alEqual(nm, "rt_b_bytes_aes128_cbc_mac") ||
			alEqual(nm, "rt_b_bytes_aes128_ctr32be") ||
			alEqual(nm, "rt_b_bytes_modexp_ct")) {
			return 3
		} else if (alEqual(nm, "rt_b_bytes_find_byte_in") ||
			alEqual(nm, "rt_b_bytes_xxh32") ||
			alEqual(nm, "rt_b_bytes_xxh64") ||
			alEqual(nm, "rt_b_bytes_xxh64_low") ||
			alEqual(nm, "rt_b_bytes_aes128_gcm_seal") ||
			alEqual(nm, "rt_b_bytes_aes128_gcm_open") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_seal") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_open") ||
			alEqual(nm, "rt_b_bytes_aes128_gcm_seal_iv") ||
			alEqual(nm, "rt_b_bytes_aes128_gcm_open_iv") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_seal_iv") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_open_iv") ||
			alEqual(nm, "rt_b_bytes_chacha20_poly1305_seal") ||
			alEqual(nm, "rt_b_bytes_chacha20_poly1305_open") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_siv_seal") ||
			alEqual(nm, "rt_b_bytes_aes256_gcm_siv_open") ||
			alEqual(nm, "rt_b_bytes_keccak_sponge") ||
			alEqual(nm, "rt_b_bytes_keccak_xof4x") ||
			alEqual(nm, "rt_b_bytes_sha256_slice")) {
			return 4
		} else if (alEqual(nm, "rt_b_bytes_blake2b_param") || alEqual(nm, "rt_b_bytes_sha256_from_midstate")) {
			return 5
		} else {
			return -1
		}
	case 99:
		if alEqual(nm, "rt_b_cons") {
			return 2
		} else if alEqual(nm, "rt_b_char_code_at") {
			return 2
		} else if alEqual(nm, "rt_b_cli_args") {
			return 0
		} else if (alEqual(nm, "rt_b_car") ||
			alEqual(nm, "rt_b_cdr") ||
			alEqual(nm, "rt_b_cadr") ||
			alEqual(nm, "rt_b_cddr") ||
			alEqual(nm, "rt_b_caar") ||
			alEqual(nm, "rt_b_cdar") ||
			alEqual(nm, "rt_b_char_code")) {
			return 1
		} else if (alEqual(nm, "rt_b_crc32c_str") ||
			alEqual(nm, "rt_b_crc32c_u8_vec") ||
			alEqual(nm, "rt_b_crc32_ieee_str") ||
			alEqual(nm, "rt_b_crc32_ieee_u8_vec")) {
			return 4
		} else {
			return -1
		}
	case 101:
		if (alEqual(nm, "rt_b_eq") || alEqual(nm, "rt_b_equal") || alEqual(nm, "rt_b_elt")) {
			return 2
		} else if alEqual(nm, "rt_b_ext_bytes_f32_beam_search") {
			return 4
		} else if alEqual(nm, "rt_b_ext_bytes_f32_certify_slab") {
			return 5
		} else if alEqual(nm, "rt_b_ext_bytes_f32_dot_batch") {
			return 6
		} else {
			return -1
		}
	case 102:
		if (alEqual(nm, "rt_b_functionp") ||
			alEqual(nm, "rt_b_futurep") ||
			alEqual(nm, "rt_b_fixnump") ||
			alEqual(nm, "rt_b_f64p") ||
			alEqual(nm, "rt_b_f64_vecp") ||
			alEqual(nm, "rt_b_f32_vecp") ||
			alEqual(nm, "rt_b_f64") ||
			alEqual(nm, "rt_b_f64_i64") ||
			alEqual(nm, "rt_b_f64_to_int") ||
			alEqual(nm, "rt_b_f64_to_str") ||
			alEqual(nm, "rt_b_f64_sqrt") ||
			alEqual(nm, "rt_b_f64_floor") ||
			alEqual(nm, "rt_b_f64_ceil") ||
			alEqual(nm, "rt_b_f64_trunc") ||
			alEqual(nm, "rt_b_format_sexp") ||
			alEqual(nm, "rt_b_format_program") ||
			alEqual(nm, "rt_b_force") ||
			alEqual(nm, "rt_b_future") ||
			alEqual(nm, "rt_b_f64_vec_from_list") ||
			alEqual(nm, "rt_b_f64_vec_len") ||
			alEqual(nm, "rt_b_f64_vec_sum") ||
			alEqual(nm, "rt_b_f64_vec_sum_u") ||
			alEqual(nm, "rt_b_f32_vec_from_list") ||
			alEqual(nm, "rt_b_f32_vec_len") ||
			alEqual(nm, "rt_b_f32_vec_sum") ||
			alEqual(nm, "rt_b_f64_to_bits") ||
			alEqual(nm, "rt_b_f64_vec_scale_u") ||
			alEqual(nm, "rt_b_f16_bits_to_f32") ||
			alEqual(nm, "rt_b_f32_to_f16_bits")) {
			return 1
		} else if (alEqual(nm, "rt_b_f64_vec_axpy") ||
			alEqual(nm, "rt_b_f64_vec_set") ||
			alEqual(nm, "rt_b_f32_vec_set") ||
			alEqual(nm, "rt_b_f64_beam_sort") ||
			alEqual(nm, "rt_b_f64_vec_dot_sel") ||
			alEqual(nm, "rt_b_f64_vec_mul_add1") ||
			alEqual(nm, "rt_b_f64_fma") ||
			alEqual(nm, "rt_b_f32_fma")) {
			return 3
		} else if alTruthy(xavStrStartsWithP(nm, "rt_b_fd_")) {
			return xavAmirRtArityFd(nm)
		} else if (alEqual(nm, "rt_b_f64_beam_reset") || alEqual(nm, "rt_b_f64_vec_mask_dot")) {
			return 4
		} else if (alEqual(nm, "rt_b_f64_vec_filter_sel") ||
			alEqual(nm, "rt_b_f64_vec_scatter_add") ||
			alEqual(nm, "rt_b_f32_vec_dot_at")) {
			return 5
		} else if (alEqual(nm, "rt_b_f64_beam_merge") ||
			alEqual(nm, "rt_b_f64_vec_mask_filter") ||
			alEqual(nm, "rt_b_f64_vec_scatter_add2") ||
			alEqual(nm, "rt_b_f32_beam_search") ||
			alEqual(nm, "rt_b_f32_beam_step") ||
			alEqual(nm, "rt_b_f32_vec_dot_batch") ||
			alEqual(nm, "rt_b_f32_vec_dot_rows") ||
			alEqual(nm, "rt_b_f32_vec_rng_select")) {
			return 6
		} else if (alTruthy(xavStrStartsWithP(nm, "rt_b_fx")) ||
			alTruthy(xavStrStartsWithP(nm, "rt_b_f64_")) ||
			alTruthy(xavStrStartsWithP(nm, "rt_b_f32_"))) {
			return 2
		} else {
			return -1
		}
	case 103:
		if (alEqual(nm, "rt_b_gt") || alEqual(nm, "rt_b_ge") || alEqual(nm, "rt_b_get")) {
			return 2
		} else {
			return -1
		}
	case 104:
		if (alEqual(nm, "rt_b_hmac_sha256") || alEqual(nm, "rt_b_has")) {
			return 2
		} else {
			return -1
		}
	case 105:
		if (alEqual(nm, "rt_b_int") ||
			alEqual(nm, "rt_b_i64_vecp") ||
			alEqual(nm, "rt_b_i32_vecp") ||
			alEqual(nm, "rt_b_i64_bit_raw") ||
			alEqual(nm, "rt_b_i64_popcnt") ||
			alEqual(nm, "rt_b_i64_ctz") ||
			alEqual(nm, "rt_b_i64_clz") ||
			alEqual(nm, "rt_b_i64_vec_from_list") ||
			alEqual(nm, "rt_b_i64_vec_len") ||
			alEqual(nm, "rt_b_i64_vec_sum") ||
			alEqual(nm, "rt_b_i32_vec_from_list") ||
			alEqual(nm, "rt_b_i32_vec_len") ||
			alEqual(nm, "rt_b_i32_vec_sum")) {
			return 1
		} else if (alEqual(nm, "rt_b_i64_vec_set") || alEqual(nm, "rt_b_i32_vec_set")) {
			return 3
		} else if (alEqual(nm, "rt_b_i32_vec_filter_sel") ||
			alEqual(nm, "rt_b_i32_vec_hist") ||
			alEqual(nm, "rt_b_i64_vec_radix_part8") ||
			alEqual(nm, "rt_b_i64_vec_hash_sum") ||
			alEqual(nm, "rt_b_i64_vec_ntt") ||
			alEqual(nm, "rt_b_i64_vec_pqmul") ||
			alEqual(nm, "rt_b_i64_vec_ecc")) {
			return 4
		} else if (alEqual(nm, "rt_b_i32_vec_mask_range") || alEqual(nm, "rt_b_i32_vec_filter_range")) {
			return 5
		} else if (alEqual(nm, "rt_b_i32_vec_pack_cond") || alEqual(nm, "rt_b_i32_vec_argon2_fill_block")) {
			return 6
		} else if (alTruthy(xavStrStartsWithP(nm, "rt_b_i64_vec_")) ||
			alTruthy(xavStrStartsWithP(nm, "rt_b_i32_vec_"))) {
			return 2
		} else {
			return -1
		}
	default:
		return -1
	}
}

// Exact SysV GPR arity (or -1) of the `rt_b_fd_*` file-descriptor and mmap helpers (`src/xa_air_rt_w1_fd.aln`,
// `src/xa_air_rt_w1_uring.aln`), so a call reads exactly its argument registers rather than all six.
// local
func xavAmirRtArityFd(nm string) int64 {
	if (alEqual(nm, "rt_b_fd_close") ||
		alEqual(nm, "rt_b_fd_size") ||
		alEqual(nm, "rt_b_fd_fdatasync") ||
		alEqual(nm, "rt_b_fd_fsync_dir") ||
		alEqual(nm, "rt_b_fd_munmap") ||
		alEqual(nm, "rt_b_fd_mmap_len")) {
		return 1
	} else if (alEqual(nm, "rt_b_fd_write_append") ||
		alEqual(nm, "rt_b_fd_ftruncate") ||
		alEqual(nm, "rt_b_fd_flock") ||
		alEqual(nm, "rt_b_fd_mmap_read_i64")) {
		return 2
	} else if (alEqual(nm, "rt_b_fd_open") ||
		alEqual(nm, "rt_b_fd_pread") ||
		alEqual(nm, "rt_b_fd_pwrite") ||
		alEqual(nm, "rt_b_fd_pread_u8") ||
		alEqual(nm, "rt_b_fd_fallocate") ||
		alEqual(nm, "rt_b_fd_fallocate_keep_size") ||
		alEqual(nm, "rt_b_fd_mmap_ro") ||
		alEqual(nm, "rt_b_fd_mmap_read_u8") ||
		alEqual(nm, "rt_b_fd_mmap_read_i64_vec") ||
		alEqual(nm, "rt_b_fd_mmap_read_f64_vec") ||
		alEqual(nm, "rt_b_fd_mmap_read_i32_vec") ||
		alEqual(nm, "rt_b_fd_mmap_read_f32_vec")) {
		return 3
	} else if alEqual(nm, "rt_b_fd_pwrite_u8") {
		return 5
	} else {
		return -1
	}
}

// Exact fixed arity for `rt_b_*` helpers (high char buckets 'l'..'x', mirroring `xa-be-x64-rt-fixed-arity-b-hi`).
// local
func xavAmirRtArityBHi(nm string, c5 int64) int64 {
	__xar_case_k := c5
	switch __xar_case_k {
	case 108:
		if (alEqual(nm, "rt_b_len") || alEqual(nm, "rt_b_length") || alEqual(nm, "rt_b_list_to_vec")) {
			return 1
		} else if (alEqual(nm, "rt_b_lt") || alEqual(nm, "rt_b_le")) {
			return 2
		} else {
			return -1
		}
	case 109:
		if alEqual(nm, "rt_b_make_map") {
			return 0
		} else if alEqual(nm, "rt_b_monotonic_ns") {
			return 0
		} else if (alEqual(nm, "rt_b_map_put") ||
			alEqual(nm, "rt_b_map_fold") ||
			alEqual(nm, "rt_b_map_get_id_sub") ||
			alEqual(nm, "rt_b_map_get_str_sub")) {
			return 3
		} else if (alEqual(nm, "rt_b_mapp") ||
			alEqual(nm, "rt_b_map_len") ||
			alEqual(nm, "rt_b_map_keys") ||
			alEqual(nm, "rt_b_map_from_pairs") ||
			alEqual(nm, "rt_b_mmap_file") ||
			alEqual(nm, "rt_b_monitor")) {
			return 1
		} else if (alEqual(nm, "rt_b_map_get") ||
			alEqual(nm, "rt_b_map_has") ||
			alEqual(nm, "rt_b_map_del") ||
			alEqual(nm, "rt_b_map_get_raw") ||
			alEqual(nm, "rt_b_map_has_raw") ||
			alEqual(nm, "rt_b_map_get_sym_raw") ||
			alEqual(nm, "rt_b_map_has_sym_raw") ||
			alEqual(nm, "rt_b_map_merge") ||
			alEqual(nm, "rt_b_member") ||
			alEqual(nm, "rt_b_make_pid")) {
			return 2
		} else {
			return -1
		}
	case 110:
		if alEqual(nm, "rt_b_nth") {
			return 2
		} else if (alEqual(nm, "rt_b_null") ||
			alEqual(nm, "rt_b_not") ||
			alEqual(nm, "rt_b_numberp") ||
			alEqual(nm, "rt_b_number_to_string")) {
			return 1
		} else if (alEqual(nm, "rt_b_num_eq") || alEqual(nm, "rt_b_node_listen")) {
			return 2
		} else if alEqual(nm, "rt_b_node_connect") {
			return 3
		} else {
			return -1
		}
	case 112:
		if alEqual(nm, "rt_b_pvec_new") {
			return 0
		} else if alEqual(nm, "rt_b_put") {
			return 3
		} else if alEqual(nm, "rt_b_pfold") {
			return 4
		} else if (alEqual(nm, "rt_b_pairp") ||
			alEqual(nm, "rt_b_pidp") ||
			alEqual(nm, "rt_b_parse_lisp") ||
			alEqual(nm, "rt_b_par_run") ||
			alEqual(nm, "rt_b_print_str") ||
			alEqual(nm, "rt_b_print_err_str") ||
			alEqual(nm, "rt_b_proc_spawn") ||
			alEqual(nm, "rt_b_proc_read_line") ||
			alEqual(nm, "rt_b_proc_wait") ||
			alEqual(nm, "rt_b_pvecp") ||
			alEqual(nm, "rt_b_pvec_len")) {
			return 1
		} else if (alEqual(nm, "rt_b_pmap") ||
			alEqual(nm, "rt_b_pmap_vec") ||
			alEqual(nm, "rt_b_proc_write") ||
			alEqual(nm, "rt_b_pvec_ref") ||
			alEqual(nm, "rt_b_pvec_push")) {
			return 2
		} else {
			return -1
		}
	case 114:
		if (alEqual(nm, "rt_b_read_line") ||
			alEqual(nm, "rt_b_recv") ||
			alEqual(nm, "rt_b_recv_stash_take")) {
			return 0
		} else if (alEqual(nm, "rt_b_reverse") ||
			alEqual(nm, "rt_b_read_file") ||
			alEqual(nm, "rt_b_recv_timeout") ||
			alEqual(nm, "rt_b_recv_deadline") ||
			alEqual(nm, "rt_b_recv_mbox_raw") ||
			alEqual(nm, "rt_b_recv_stash_put")) {
			return 1
		} else {
			return -1
		}
	case 115:
		if (alEqual(nm, "rt_b_sys_argv") ||
			alEqual(nm, "rt_b_sys_time_ns") ||
			alEqual(nm, "rt_b_sys_wall_seconds") ||
			alEqual(nm, "rt_b_sys_getcwd") ||
			alEqual(nm, "rt_b_self")) {
			return 0
		} else if (alEqual(nm, "rt_b_secret_slot_aead_seal_into") ||
			alEqual(nm, "rt_b_secret_slot_aead_open_into") ||
			alEqual(nm, "rt_b_secret_slot_quic_1rtt_seal_into") ||
			alEqual(nm, "rt_b_secret_slot_quic_1rtt_open_into")) {
			return 6
		} else if (alEqual(nm, "rt_b_secret_slot_aead_seal") ||
			alEqual(nm, "rt_b_secret_slot_aead_open") ||
			alEqual(nm, "rt_b_secret_slot_tls13_seal")) {
			return 5
		} else if (alEqual(nm, "rt_b_sys_fd_write_bytes") ||
			alEqual(nm, "rt_b_secret_slot_hkdf_expand") ||
			alEqual(nm, "rt_b_secret_slot_tls13_open")) {
			return 4
		} else if alEqual(nm, "rt_b_strbuf_push_slice") {
			return 4
		} else if (alEqual(nm, "rt_b_substring") ||
			alEqual(nm, "rt_b_string_eq_at") ||
			alEqual(nm, "rt_b_string_find") ||
			alEqual(nm, "rt_b_slice") ||
			alEqual(nm, "rt_b_shm_ring_call") ||
			alEqual(nm, "rt_b_sys_fd_read_ptr") ||
			alEqual(nm, "rt_b_sys_fd_read_exact_ptr") ||
			alEqual(nm, "rt_b_sys_fd_write_ptr") ||
			alEqual(nm, "rt_b_strbuf_push_backref") ||
			alEqual(nm, "rt_b_secret_slot_hmac_into") ||
			alEqual(nm, "rt_b_secret_slot_hkdf_iv12") ||
			alEqual(nm, "rt_b_secret_slot_slice")) {
			return 3
		} else if (alEqual(nm, "rt_b_string_ref") ||
			alEqual(nm, "rt_b_string_join") ||
			alEqual(nm, "rt_b_spawn") ||
			alEqual(nm, "rt_b_send") ||
			alEqual(nm, "rt_b_sys_rename") ||
			alEqual(nm, "rt_b_sys_exec") ||
			alEqual(nm, "rt_b_sys_fd_read_bytes") ||
			alEqual(nm, "rt_b_slice_ref") ||
			alEqual(nm, "rt_b_slice_eq") ||
			alEqual(nm, "rt_b_secret_slot_aes128_ecb") ||
			alEqual(nm, "rt_b_secret_slot_ct_eq") ||
			alEqual(nm, "rt_b_secret_slot_concat") ||
			alEqual(nm, "rt_b_secret_slot_from_ffi") ||
			alTruthy(xavStrStartsWithP(nm, "rt_b_strbuf_push_"))) {
			return 2
		} else if (alEqual(nm, "rt_b_symbolp") ||
			alEqual(nm, "rt_b_stringp") ||
			alEqual(nm, "rt_b_slicep") ||
			alEqual(nm, "rt_b_strbufp") ||
			alEqual(nm, "rt_b_string_length") ||
			alEqual(nm, "rt_b_slice_len") ||
			alEqual(nm, "rt_b_str") ||
			alEqual(nm, "rt_b_sym") ||
			alEqual(nm, "rt_b_string_downcase") ||
			alEqual(nm, "rt_b_string_to_symbol") ||
			alEqual(nm, "rt_b_symbol_to_string") ||
			alEqual(nm, "rt_b_string_to_number") ||
			alEqual(nm, "rt_b_sha256") ||
			alEqual(nm, "rt_b_sys_stat") ||
			alEqual(nm, "rt_b_sys_lstat") ||
			alEqual(nm, "rt_b_sys_readlink") ||
			alEqual(nm, "rt_b_sys_mkdir") ||
			alEqual(nm, "rt_b_sys_unlink") ||
			alEqual(nm, "rt_b_sys_readdir") ||
			alEqual(nm, "rt_b_slice_to_string") ||
			alEqual(nm, "rt_b_slice_to_symbol") ||
			alEqual(nm, "rt_b_shm_ring_attach") ||
			alEqual(nm, "rt_b_shm_ring_close") ||
			alEqual(nm, "rt_b_strbuf_new") ||
			alEqual(nm, "rt_b_sys_random_bytes") ||
			alEqual(nm, "rt_b_secret_slot_from_bytes") ||
			alEqual(nm, "rt_b_secret_slot_random") ||
			alEqual(nm, "rt_b_secret_slot_len") ||
			alEqual(nm, "rt_b_secret_slot_live_p") ||
			alEqual(nm, "rt_b_secret_slot_wipe") ||
			alEqual(nm, "rt_b_strbuf_len") ||
			alEqual(nm, "rt_b_strbuf_to_str") ||
			alEqual(nm, "rt_b_strbuf_clear")) {
			return 1
		} else {
			return -1
		}
	case 117:
		if alEqual(nm, "rt_b_uring_probe") {
			return 0
		} else if (alEqual(nm, "rt_b_u64") ||
			alEqual(nm, "rt_b_u64_to_i64") ||
			alEqual(nm, "rt_b_u64_not") ||
			alEqual(nm, "rt_b_u64_bswap")) {
			return 1
		} else if (alEqual(nm, "rt_b_u64_add") ||
			alEqual(nm, "rt_b_u64_sub") ||
			alEqual(nm, "rt_b_u64_mul") ||
			alEqual(nm, "rt_b_u64_mulhi") ||
			alEqual(nm, "rt_b_u64_div") ||
			alEqual(nm, "rt_b_u64_rem") ||
			alEqual(nm, "rt_b_u64_add_carry") ||
			alEqual(nm, "rt_b_u64_sub_borrow") ||
			alEqual(nm, "rt_b_u64_and") ||
			alEqual(nm, "rt_b_u64_or") ||
			alEqual(nm, "rt_b_u64_xor") ||
			alEqual(nm, "rt_b_u64_shl") ||
			alEqual(nm, "rt_b_u64_shr") ||
			alEqual(nm, "rt_b_u64_sar") ||
			alEqual(nm, "rt_b_u64_rotl") ||
			alEqual(nm, "rt_b_u64_rotr") ||
			alEqual(nm, "rt_b_u64_eq") ||
			alEqual(nm, "rt_b_u64_lt") ||
			alEqual(nm, "rt_b_u64_le") ||
			alEqual(nm, "rt_b_u64_gt") ||
			alEqual(nm, "rt_b_u64_ge")) {
			return 2
		} else if (alEqual(nm, "rt_b_uring_open") || alEqual(nm, "rt_b_uring_close")) {
			return 1
		} else if (alEqual(nm, "rt_b_uring_batch_pwrite_sync") ||
			alEqual(nm, "rt_b_uring_ring_pread_u8") ||
			alEqual(nm, "rt_b_u8_vec_fill")) {
			return 4
		} else if (alEqual(nm, "rt_b_uring_ring_pwrite_sync") ||
			alEqual(nm, "rt_b_u8_vec_copy_str_2d") ||
			alEqual(nm, "rt_b_u8_vec_copy") ||
			alEqual(nm, "rt_b_u8_vec_eq_range")) {
			return 5
		} else if (alEqual(nm, "rt_b_unix_read_line_bounded") ||
			alEqual(nm, "rt_b_unix_write_bounded") ||
			alEqual(nm, "rt_b_u8_vec_set") ||
			alEqual(nm, "rt_b_u8_vec_set_u16") ||
			alEqual(nm, "rt_b_u8_vec_set_u32") ||
			alEqual(nm, "rt_b_u8_vec_set_u56") ||
			alEqual(nm, "rt_b_u8_vec_find") ||
			alEqual(nm, "rt_b_u8_vec_copy_str") ||
			alEqual(nm, "rt_b_uring_batch_pread_u8")) {
			return 3
		} else if (alEqual(nm, "rt_b_unix_write") ||
			alEqual(nm, "rt_b_u8_vec_make") ||
			alEqual(nm, "rt_b_u8_vec_ref") ||
			alEqual(nm, "rt_b_u8_vec_u16_at") ||
			alEqual(nm, "rt_b_u8_vec_u32_at") ||
			alEqual(nm, "rt_b_u8_vec_u56_at")) {
			return 2
		} else if (alEqual(nm, "rt_b_unix_listen") ||
			alEqual(nm, "rt_b_unix_accept") ||
			alEqual(nm, "rt_b_unix_connect") ||
			alEqual(nm, "rt_b_unix_read_line") ||
			alEqual(nm, "rt_b_unix_close") ||
			alEqual(nm, "rt_b_u8_vecp") ||
			alEqual(nm, "rt_b_u8_vec_from_list") ||
			alEqual(nm, "rt_b_u8_vec_len") ||
			alEqual(nm, "rt_b_u8_vec_sum")) {
			return 1
		} else if (alEqual(nm, "rt_b_u8_vec_adc_rows") ||
			alEqual(nm, "rt_b_u8_vec_hamming_rows") ||
			alEqual(nm, "rt_b_u8_vec_blit_2d")) {
			return 6
		} else {
			return -1
		}
	case 118:
		if (alEqual(nm, "rt_b_vec_ref") ||
			alEqual(nm, "rt_b_vec_make") ||
			alEqual(nm, "rt_b_vecx_append") ||
			alEqual(nm, "rt_b_vecx_push") ||
			alEqual(nm, "rt_b_vecx_take") ||
			alEqual(nm, "rt_b_vecx_drop")) {
			return 2
		} else if (alEqual(nm, "rt_b_vec_set") || alEqual(nm, "rt_b_vecx_sub")) {
			return 3
		} else if (alEqual(nm, "rt_b_vecp") || alEqual(nm, "rt_b_vec_len") || alEqual(nm, "rt_b_vecx_tail")) {
			return 1
		} else {
			return -1
		}
	case 119:
		if alEqual(nm, "rt_b_write_stdout") {
			return 1
		} else if (alEqual(nm, "rt_b_write_file") || alEqual(nm, "rt_b_write_elf_raw")) {
			return 2
		} else {
			return -1
		}
	case 120:
		if alEqual(nm, "rt_b_xa_try") {
			return 1
		} else if alEqual(nm, "rt_b_xa_jit_call") {
			return 3
		} else {
			return -1
		}
	default:
		return -1
	}
}

// Exact SysV GPR arity (`0..6`, or `-1` if unknown) for Tier A `rt_ffi_*` helpers (matches `src/xa_air_rt_pal_ffi.aln`
// and `src/xa_comp_mac.aln`; `rt_ffi_box_f64` takes its `f64` argument in `xmm0`, so its GPR arity is 0).
// local
func xavAmirRtArityFfi(nm string) int64 {
	if (alLen(nm) < 9) {
		return -1
	} else {
		__xar_case_k := alAt(nm, 7)
		switch __xar_case_k {
		case 97:
			if alEqual(nm, "rt_ffi_alloc_buf") {
				return 1
			} else {
				return -1
			}
		case 98:
			if alEqual(nm, "rt_ffi_box_f64") {
				return 0
			} else if (alEqual(nm, "rt_ffi_bool_to_val") || alEqual(nm, "rt_ffi_bmi2_probe")) {
				return 1
			} else {
				return -1
			}
		case 99:
			if (alEqual(nm, "rt_ffi_cleanup_pop_one") || alEqual(nm, "rt_ffi_clear_last_err")) {
				return 0
			} else if (alEqual(nm, "rt_ffi_cleanup_unwind") || alEqual(nm, "rt_ffi_cstr_to_val")) {
				return 1
			} else if alEqual(nm, "rt_ffi_copy_at") {
				return 5
			} else {
				return -1
			}
		case 101:
			if alEqual(nm, "rt_ffi_ext_bytes_wrap") {
				return 1
			} else {
				return -1
			}
		case 102:
			if alEqual(nm, "rt_ffi_free_buf") {
				return 2
			} else if (alEqual(nm, "rt_ffi_f64_dot_norm_ptr") ||
				alEqual(nm, "rt_ffi_f64_dot_ptr") ||
				alEqual(nm, "rt_ffi_f64_dot_ptr_u") ||
				alEqual(nm, "rt_ffi_find_json_special")) {
				return 3
			} else {
				return -1
			}
		case 104:
			if (alEqual(nm, "rt_ffi_handle_new") ||
				alEqual(nm, "rt_ffi_handle_get") ||
				alEqual(nm, "rt_ffi_handle_take") ||
				alEqual(nm, "rt_ffi_handle_poison") ||
				alEqual(nm, "rt_ffi_handle_free") ||
				alEqual(nm, "rt_ffi_handle_valid_p")) {
				return 1
			} else if (alEqual(nm, "rt_ffi_handle_set") || alEqual(nm, "rt_ffi_handle_put")) {
				return 2
			} else {
				return -1
			}
		case 105:
			if alEqual(nm, "rt_ffi_i64_to_val") {
				return 1
			} else {
				return -1
			}
		case 108:
			if (alEqual(nm, "rt_ffi_leb128_dec_bmi2") || alEqual(nm, "rt_ffi_leb128_enc_bmi2")) {
				return 5
			} else {
				return -1
			}
		case 109:
			if (alEqual(nm, "rt_ffi_memcpy") || alEqual(nm, "rt_ffi_memset")) {
				return 3
			} else if alEqual(nm, "rt_ffi_memeq") {
				return 5
			} else {
				return -1
			}
		case 110:
			if alEqual(nm, "rt_ffi_null_ptr") {
				return 0
			} else {
				return -1
			}
		case 112:
			if alEqual(nm, "rt_ffi_ptr_null_p") {
				return 1
			} else if alEqual(nm, "rt_ffi_ptr_add") {
				return 2
			} else if (alEqual(nm, "rt_ffi_parse_f64_to") || alEqual(nm, "rt_ffi_parse_i64_to")) {
				return 5
			} else {
				return -1
			}
		case 114:
			if (alEqual(nm, "rt_ffi_read_bytes") ||
				alEqual(nm, "rt_ffi_read_cstr") ||
				alEqual(nm, "rt_ffi_read_f32") ||
				alEqual(nm, "rt_ffi_read_f64") ||
				alEqual(nm, "rt_ffi_read_f64_vec") ||
				alEqual(nm, "rt_ffi_read_i32") ||
				alEqual(nm, "rt_ffi_read_i64") ||
				alEqual(nm, "rt_ffi_read_i64_fx") ||
				alEqual(nm, "rt_ffi_read_i64_vec") ||
				alEqual(nm, "rt_ffi_read_str") ||
				alEqual(nm, "rt_ffi_read_u32") ||
				alEqual(nm, "rt_ffi_read_u32_be") ||
				alEqual(nm, "rt_ffi_read_u64_be") ||
				alEqual(nm, "rt_ffi_read_u8")) {
				return 2
			} else if alEqual(nm, "rt_ffi_read_f64_vec_into") {
				return 3
			} else if (alEqual(nm, "rt_ffi_read_leb128_to") ||
				alEqual(nm, "rt_ffi_read_zigzag_array") ||
				alEqual(nm, "rt_ffi_read_zigzag_to")) {
				return 5
			} else {
				return -1
			}
		case 115:
			if alEqual(nm, "rt_ffi_state_get") {
				return 0
			} else if (alEqual(nm, "rt_ffi_secret_alloc") ||
				alEqual(nm, "rt_ffi_set_last_err_val") ||
				alEqual(nm, "rt_ffi_state_set")) {
				return 1
			} else if alEqual(nm, "rt_ffi_set_last_err") {
				return 2
			} else if (alEqual(nm, "rt_ffi_skip_json_ws") || alEqual(nm, "rt_ffi_span_eq")) {
				return 3
			} else if alEqual(nm, "rt_ffi_scan_copy_json_str") {
				return 6
			} else {
				return -1
			}
		case 117:
			if alEqual(nm, "rt_ffi_u64_to_val") {
				return 1
			} else {
				return -1
			}
		case 118:
			if (alEqual(nm, "rt_ffi_val_to_bool") ||
				alEqual(nm, "rt_ffi_val_to_cstr_buf") ||
				alEqual(nm, "rt_ffi_val_to_f32") ||
				alEqual(nm, "rt_ffi_val_to_f64") ||
				alEqual(nm, "rt_ffi_val_to_i32") ||
				alEqual(nm, "rt_ffi_val_to_i64") ||
				alEqual(nm, "rt_ffi_val_to_u32") ||
				alEqual(nm, "rt_ffi_val_to_u64")) {
				return 1
			} else {
				return -1
			}
		case 119:
			if (alEqual(nm, "rt_ffi_write_bytes") ||
				alEqual(nm, "rt_ffi_write_f32") ||
				alEqual(nm, "rt_ffi_write_f64") ||
				alEqual(nm, "rt_ffi_write_f64_vec") ||
				alEqual(nm, "rt_ffi_write_i32") ||
				alEqual(nm, "rt_ffi_write_i64") ||
				alEqual(nm, "rt_ffi_write_i64_vec") ||
				alEqual(nm, "rt_ffi_write_u32_be") ||
				alEqual(nm, "rt_ffi_write_u64_be") ||
				alEqual(nm, "rt_ffi_write_u8")) {
				return 3
			} else if (alEqual(nm, "rt_ffi_write_i64_dec") ||
				alEqual(nm, "rt_ffi_write_leb128") ||
				alEqual(nm, "rt_ffi_write_zigzag")) {
				return 4
			} else if (alEqual(nm, "rt_ffi_write_zigzag_array") || alEqual(nm, "rt_ffi_write_zigzag_from")) {
				return 5
			} else {
				return -1
			}
		case 122:
			if alEqual(nm, "rt_ffi_zeroize") {
				return 2
			} else {
				return -1
			}
		default:
			return -1
		}
	}
}

// Public ACR entrypoints emitted by the ACR pass and their exact SysV GPR arities (`0..6`).
// Return -1 for everything else, including raw reactor, dirty worker, and UDP buffer helpers.
// local
func xavAmirRtArityAcr(nm string) int64 {
	if (alLen(nm) < 9) {
		return -1
	} else if alTruthy(stringEqAt(nm, 7, "io_")) {
		if (alEqual(nm, "rt_acr_io_read_line") || alEqual(nm, "rt_acr_io_sys_getcwd")) {
			return 0
		} else if (alEqual(nm, "rt_acr_io_proc_read_line") ||
			alEqual(nm, "rt_acr_io_proc_spawn") ||
			alEqual(nm, "rt_acr_io_proc_wait") ||
			alEqual(nm, "rt_acr_io_read_file") ||
			alEqual(nm, "rt_acr_io_sys_lstat") ||
			alEqual(nm, "rt_acr_io_sys_mkdir") ||
			alEqual(nm, "rt_acr_io_sys_readdir") ||
			alEqual(nm, "rt_acr_io_sys_readlink") ||
			alEqual(nm, "rt_acr_io_sys_stat") ||
			alEqual(nm, "rt_acr_io_sys_unlink") ||
			alEqual(nm, "rt_acr_io_fd_fdatasync") ||
			alEqual(nm, "rt_acr_io_fd_fsync_dir")) {
			return 1
		} else if (alEqual(nm, "rt_acr_io_append_file") ||
			alEqual(nm, "rt_acr_io_proc_write") ||
			alEqual(nm, "rt_acr_io_sys_exec") ||
			alEqual(nm, "rt_acr_io_sys_rename") ||
			alEqual(nm, "rt_acr_io_write_file") ||
			alEqual(nm, "rt_acr_io_fd_flock")) {
			return 2
		} else if (alEqual(nm, "rt_acr_io_bytes_write_file") || alEqual(nm, "rt_acr_io_shm_ring_call")) {
			return 3
		} else {
			return -1
		}
	} else if alTruthy(stringEqAt(nm, 7, "tcp")) {
		if (alEqual(nm, "rt_acr_tcp_close") ||
			alEqual(nm, "rt_acr_tcp_listen") ||
			alEqual(nm, "rt_acr_tcp_listen_reuseport") ||
			alEqual(nm, "rt_acr_tcp6_listen") ||
			alEqual(nm, "rt_acr_tcp6_listen_reuseport")) {
			return 1
		} else if alEqual(nm, "rt_acr_tcp_accept") {
			return 2
		} else if (alEqual(nm, "rt_acr_tcp_connect") ||
			alEqual(nm, "rt_acr_tcp6_connect") ||
			alEqual(nm, "rt_acr_tcp_read") ||
			alEqual(nm, "rt_acr_tcp_sendfile") ||
			alEqual(nm, "rt_acr_tcp_write")) {
			return 3
		} else if alEqual(nm, "rt_acr_tcp_owner_cas") {
			return 4
		} else {
			return -1
		}
	} else if alTruthy(stringEqAt(nm, 7, "udp_")) {
		if alEqual(nm, "rt_acr_udp_close") {
			return 1
		} else if (alEqual(nm, "rt_acr_udp_bind") || alEqual(nm, "rt_acr_udp_set_gro")) {
			return 2
		} else if (alEqual(nm, "rt_acr_udp_recv_from") || alEqual(nm, "rt_acr_udp_recv_gro")) {
			return 3
		} else if alEqual(nm, "rt_acr_udp_recv_batch") {
			return 4
		} else if (alEqual(nm, "rt_acr_udp_send_batch") || alEqual(nm, "rt_acr_udp_send_to")) {
			return 5
		} else if alEqual(nm, "rt_acr_udp_send_gso") {
			return 6
		} else {
			return -1
		}
	} else if alTruthy(stringEqAt(nm, 7, "unix_")) {
		if (alEqual(nm, "rt_acr_unix_accept") ||
			alEqual(nm, "rt_acr_unix_close") ||
			alEqual(nm, "rt_acr_unix_connect") ||
			alEqual(nm, "rt_acr_unix_listen") ||
			alEqual(nm, "rt_acr_unix_read_line")) {
			return 1
		} else if alEqual(nm, "rt_acr_unix_write") {
			return 2
		} else if (alEqual(nm, "rt_acr_unix_read_line_bounded") || alEqual(nm, "rt_acr_unix_write_bounded")) {
			return 3
		} else {
			return -1
		}
	} else if (alEqual(nm, "rt_acr_make_ref") ||
		alEqual(nm, "rt_acr_poll") ||
		alEqual(nm, "rt_acr_recv") ||
		alEqual(nm, "rt_acr_self") ||
		alEqual(nm, "rt_acr_sys_time_ns") ||
		alEqual(nm, "rt_acr_sys_wall_seconds")) {
		return 0
	} else if (alEqual(nm, "rt_acr_demonitor") ||
		alEqual(nm, "rt_acr_force") ||
		alEqual(nm, "rt_acr_future") ||
		alEqual(nm, "rt_acr_recv_deadline") ||
		alEqual(nm, "rt_acr_link") ||
		alEqual(nm, "rt_acr_monitor") ||
		alEqual(nm, "rt_acr_monotonic_ns") ||
		alEqual(nm, "rt_acr_par_run") ||
		alEqual(nm, "rt_acr_pid_alive") ||
		alEqual(nm, "rt_acr_recv_f64_vec") ||
		alEqual(nm, "rt_acr_recv_i64_vec") ||
		alEqual(nm, "rt_acr_recv_mbox_raw") ||
		alEqual(nm, "rt_acr_recv_timeout") ||
		alEqual(nm, "rt_acr_trap_exit") ||
		alEqual(nm, "rt_acr_unlink")) {
		return 1
	} else if (alEqual(nm, "rt_acr_exit_signal") ||
		alEqual(nm, "rt_acr_node_listen") ||
		alEqual(nm, "rt_acr_pmap") ||
		alEqual(nm, "rt_acr_pmap_vec") ||
		alEqual(nm, "rt_acr_send") ||
		alEqual(nm, "rt_acr_send_move") ||
		alEqual(nm, "rt_acr_spawn")) {
		return 2
	} else if alEqual(nm, "rt_acr_node_connect") {
		return 3
	} else if alEqual(nm, "rt_acr_pfold") {
		return 4
	} else {
		return -1
	}
}

// Return the fixed SysV argument count (`0..6`) for an `rt_*` target (using exact arity tables to avoid
// false positives on dead scratch registers left by `h.catch.enter` or prior operations).
// local
func xavAmirRtArity(tgt string) int64 {
	if alTruthy(xavTrapLabelP(tgt)) {
		return 0
	} else if ((alLen(tgt) >= 6) && alTruthy(stringEqAt(tgt, 0, "rt_b_"))) {
		c5 := alAt(tgt, 5)
		ar := func() any { if (c5 < 108) { return xavAmirRtArityBLo(tgt, c5) }; return xavAmirRtArityBHi(tgt, c5) }()
		if (ar >= 0) {
			return ar
		} else {
			return 6
		}
	} else if ((alLen(tgt) >= 9) && alTruthy(stringEqAt(tgt, 0, "rt_ffi_"))) {
		ar := xavAmirRtArityFfi(tgt)
		if (ar >= 0) {
			return ar
		} else {
			return 6
		}
	} else if ((alLen(tgt) >= 9) && alTruthy(stringEqAt(tgt, 0, "rt_acr_"))) {
		ar := xavAmirRtArityAcr(tgt)
		if (ar >= 0) {
			return ar
		} else {
			return 6
		}
	} else if ((alLen(tgt) >= 14) && alTruthy(stringEqAt(tgt, 0, "rt_ext_bytes_"))) {
		ar := xavAmirRtArityExtBytes(tgt)
		if (ar >= 0) {
			return ar
		} else {
			return 6
		}
	} else if ((alLen(tgt) >= 14) && alTruthy(stringEqAt(tgt, 0, "rt_mut_bytes_"))) {
		ar := xavAmirRtArityMutBytes(tgt)
		if (ar >= 0) {
			return ar
		} else {
			return 6
		}
	} else if ((alLen(tgt) >= 9) && alTruthy(stringEqAt(tgt, 0, "rt_fbip_"))) {
		if ((alLen(tgt) >= 13) && alTruthy(stringEqAt(tgt, 8, "ffi_"))) {
			ar := xavAmirRtArityFfi(alCat("rt_", alSub(tgt, 8, alLen(tgt))))
			if (ar >= 0) {
				return ar
			} else {
				return 6
			}
		} else {
			bn := alCat("rt_b_", alSub(tgt, 8, alLen(tgt)))
			c5 := alAt(bn, 5)
			ar := func() any { if (c5 < 108) { return xavAmirRtArityBLo(bn, c5) }; return xavAmirRtArityBHi(bn, c5) }()
			if (ar >= 0) {
				return ar
			} else {
				return 6
			}
		}
	} else if (alEqual(tgt, "rt_arena_enter") ||
		alEqual(tgt, "rt_arena_exit_mv") ||
		alEqual(tgt, "rt_f64_box") ||
		alEqual(tgt, "rt_f64_box_slow") ||
		alEqual(tgt, "rt_f64_to_str_raw") ||
		alEqual(tgt, "rt_sandbox_tick") ||
		alEqual(tgt, "rt_freeze_const_globals") ||
		alEqual(tgt, "rt_gc_entry") ||
		alEqual(tgt, "rt_x64_wr_slow") ||
		alEqual(tgt, "rt_prim_oob") ||
		alEqual(tgt, "rt_prim_oob_val") ||
		alEqual(tgt, "rt_fma_soft_f64") ||
		alEqual(tgt, "rt_fma_soft_f32") ||
		alEqual(tgt, "rt_fmsub_soft_f64") ||
		alEqual(tgt, "rt_fmsub_soft_f32") ||
		alEqual(tgt, "rt_soft_f64_floor") ||
		alEqual(tgt, "rt_soft_f64_ceil") ||
		alEqual(tgt, "rt_soft_f64_trunc") ||
		alEqual(tgt, "rt_f32_to_f16")) {
		return 0
	} else if (alEqual(tgt, "rt_alloc") ||
		alEqual(tgt, "rt_alloc_slow") ||
		alEqual(tgt, "rt_arena_exit") ||
		alEqual(tgt, "rt_unwind_return") ||
		alEqual(tgt, "rt_bad_ret") ||
		alEqual(tgt, "rt_fatal_str") ||
		alEqual(tgt, "rt_w1d_in_nursery") ||
		alEqual(tgt, "rt_w1d_vec_writable") ||
		alEqual(tgt, "rt_w1d_strbuf_writable") ||
		alEqual(tgt, "rt_w1d_hash_seed") ||
		alEqual(tgt, "rt_w1d_u64_to_val") ||
		alEqual(tgt, "rt_w1d_i64_to_val") ||
		alEqual(tgt, "rt_w1d_val_to_low_u64") ||
		alEqual(tgt, "rt_f64_unbox") ||
		alEqual(tgt, "rt_f64_from_i64_u") ||
		alEqual(tgt, "rt_i64_to_val") ||
		alEqual(tgt, "rt_u64_to_val") ||
		alEqual(tgt, "rt_val_to_i64") ||
		alEqual(tgt, "rt_val_to_raw_i64") ||
		alEqual(tgt, "rt_neg") ||
		alEqual(tgt, "rt_f16_to_f32") ||
		alEqual(tgt, "rt_fma_soft_v2f64") ||
		alEqual(tgt, "rt_fma_soft_v4f32") ||
		alEqual(tgt, "rt_f16_narrow_v") ||
		alEqual(tgt, "rt_fbip_reverse") ||
		alEqual(tgt, "rt_sb_longjmp") ||
		alEqual(tgt, "rt_aead_hw_probe") ||
		alEqual(tgt, "rt_aead_aes128_ecb_hw") ||
		alEqual(tgt, "rt_aead_aes_ecb_hw") ||
		alEqual(tgt, "rt_aead_aes128_cbcmac_hw") ||
		alEqual(tgt, "rt_aead_aes128_ctr_hw") ||
		alEqual(tgt, "rt_aead_aes128_gcm_hw") ||
		alEqual(tgt, "rt_aead_aes256_gcm_hw") ||
		alEqual(tgt, "rt_aead_chacha20_avx2")) {
		return 1
	} else if (alEqual(tgt, "rt_add2") ||
		alEqual(tgt, "rt_add2_fold") ||
		alEqual(tgt, "rt_sub2") ||
		alEqual(tgt, "rt_sub2_fold") ||
		alEqual(tgt, "rt_mul2") ||
		alEqual(tgt, "rt_mul2_fold") ||
		alEqual(tgt, "rt_div2") ||
		alEqual(tgt, "rt_mod2") ||
		alEqual(tgt, "rt_cmp") ||
		alEqual(tgt, "rt_cmp_i") ||
		alEqual(tgt, "rt_equal_bool") ||
		alEqual(tgt, "rt_str_append2") ||
		alEqual(tgt, "rt_rem_slot") ||
		alEqual(tgt, "rt_f64_both") ||
		alEqual(tgt, "rt_arena_unwind_to_depth") ||
		alEqual(tgt, "rt_f16_widen_v") ||
		alEqual(tgt, "rt_cstr_to_num") ||
		alEqual(tgt, "rt_vref_f64s") ||
		alEqual(tgt, "rt_vref_i64s") ||
		alEqual(tgt, "rt_fbip_f64_beam_pop")) {
		return 2
	} else if (alEqual(tgt, "rt_slice_chk") ||
		alEqual(tgt, "rt_str_range_to_str") ||
		alEqual(tgt, "rt_str_range_to_sym") ||
		alEqual(tgt, "rt_crc32c_hw") ||
		alEqual(tgt, "rt_sha256_blocks_shani") ||
		alEqual(tgt, "rt_sha1_blocks_shani")) {
		return 3
	} else if (alEqual(tgt, "rt_map_get_str_range") ||
		alEqual(tgt, "rt_str_range_eq") ||
		alEqual(tgt, "rt_clone_thread")) {
		return 4
	} else {
		return 6
	}
}

// Check indirect `call-r` / `jmp-r` target register `treg` for frame-pointer, TC-pointer or call-clobbered dead targets
// (local code labels in `treg` are already rejected by xav-amir-step-call / xav-amir-step-ctl).
// local
func xavAmirCheckIndTgt(treg int64, fpm XaiFpMap, dm int64, fnName string, idx int64) string {
	if (alTruthy(xavFpmBareP(fpm)) && (dm == 0)) {
		return ""
	} else if alHas(fpm, alWrap((treg + 16))) {
		return alCat(fnName, "@", alStr(idx), ": forbidden indirect transfer to thread-context pointer in ", xavRegName(treg))
	} else if alHas(fpm, treg) {
		return alCat(fnName, "@", alStr(idx), ": forbidden indirect transfer to frame pointer in ", xavRegName(treg))
	} else if (!((dm & xavBitm(treg)) == 0)) {
		return alCat(fnName, "@", alStr(idx), ": forbidden indirect transfer to call-clobbered register ", xavRegName(treg))
	} else {
		return ""
	}
}

// Proven `count - 1` bound of the staged-array count register `r` is positive (the base register may be read),
// from the separate unsigned upper bounds `(ubnds, um)` of `st`.
// local
func xavAmirStagedCntPosP(st XaiAmirSt, r int64) bool {
	return ((!((alAt(st, 12) & xavBitm(r)) == 0)) && (alGet(alAt(st, 11), r) > 1))
}

// Live-on-entry GPR mask of a direct user callee `tgt` from the inter-procedural `fn-amasks` table (rt-tbls slot 7):
// a function of the dump has its computed mask, any other callee (another unit, never verified here) every GPR but
// rsp/rbp/r12/r13 (53199, fail closed).
// local
func xavAmirUserCalleeMask(tgt any, rtTbls any) int64 {
	amap := xavRtTbl(rtTbls, 7, nil)
	if ((!(amap == nil)) && alHas(amap, tgt)) {
		return alNarrow[int64](alGet(amap, tgt))
	} else {
		return 53199
	}
}

// Required stack-scratch byte span in `rdi` for the raw-pointer vector software helpers (48 for FMA, 32 for f16
// narrow, 16 for f16 widen), or 0 for every other routine.
func xavAmirVecScratchSize(tgt any) int64 {
	if (!stringp(tgt)) {
		return 0
	} else if (alEqual(tgt, "rt_fma_soft_v2f64") || alEqual(tgt, "rt_fma_soft_v4f32")) {
		return 48
	} else if alEqual(tgt, "rt_f16_narrow_v") {
		return 32
	} else if alEqual(tgt, "rt_f16_widen_v") {
		return 16
	} else {
		return 0
	}
}

// True when every 8-byte aligned frame slot covering `[slot, hi)` is already tagged raw (`t` or `'adr`) in `rslots`,
// preventing an in-place float/f16 read or write from touching uninitialized/tagged/`'fx`/`'nfx`/`'clob` slots.
// local
func xavAmirVecOutRawOkP(rslots XaiRslotsMap, slot int64, hi int64) bool {
	if (slot >= hi) {
		return true
	} else if alTruthy(func() any {
		v := xavRsGet(rslots, slot)
		return (alEq(v, true) || alEq(v, alSym("adr")))
	}()) {
		return xavAmirVecOutRawOkP(rslots, alWrap((slot + 8)), hi)
	} else {
		return nil
	}
}

// True when some 8-byte aligned frame slot covering `[slot, hi)` is an R2-03 `'adr` address spill in `rslots`
// (`all` nil), or when every such slot is one (`all` t).
// local
func xavAmirVecAdrP(rslots XaiRslotsMap, slot int64, hi int64, all bool) bool {
	if (slot >= hi) {
		return all
	} else if alEq(alEq(xavRsGet(rslots, slot), alSym("adr")), (!alTruthy(all))) {
		return (!alTruthy(all))
	} else {
		return xavAmirVecAdrP(rslots, alWrap((slot + 8)), hi, all)
	}
}

// Verify the raw-pointer stack-scratch buffer in `rdi` (and `rsi` provenance for `rt_f16_widen_v`) before calling
// `rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`, or `rt_f16_widen_v`: `rdi` must be a proven
// known-offset frame pointer with `[buf, buf+sz)` inside the allocated stack, disjoint from the protected frame
// header, saved callee-saved slots, GC-root slots, and `'clob` spills. The helper reads all `sz` bytes and writes the
// first 16 in place, like an XMM load and store, so every footprint word must already be raw in `rslots` (`t` or
// `'adr`: never uninitialized, tagged or fixnum), and an `'adr` word anywhere in it needs `'adr` output words (R2-03).
func xavAmirVecScratchErr(st XaiAmirSt, sz int64, tgt string, fnName string, idx int64) string {
	rsp := alAt(st, 0)
	nslots := alAt(st, 1)
	flags := alAt(st, 2)
	rslots := alAt(st, 6)
	soffs := alAt(st, 7)
	fpm := alAt(st, 10)
	cd := alAt(st, 13)
	dm := xavCdDead(cd)
	framed := xavFlagPm(flags, 1)
	hasPushi := xavFlagPm(flags, 2)
	rbpSaved := xavFlagPm(flags, 4)
	nhi := func() any { if (xavHi(flags) > nslots) { return xavHi(flags) }; return nslots }()
	gcHi := alWrap((-8 * alWrap((nhi + 1))))
	be := xavFpBaseEa(7, rsp, framed, fpm)
	e7 := xavAmirCheckArgReg(7, fpm, dm, tgt, 7, -1, -1, fnName, idx)
	e6 := func() any { if alEqual(tgt, "rt_f16_widen_v") { return xavAmirCheckArgReg(6, fpm, dm, tgt, -1, -1, -1, fnName, idx) }; return "" }()
	if (!(alEqual(e7, ""))) {
		return e7
	} else if (!(alEqual(e6, ""))) {
		return e6
	} else if (!numberp(be)) {
		return alCat(fnName, "@", alStr(idx), ": vector scratch buffer in rdi is not a known-offset frame pointer for ", tgt)
	} else if (be < rsp) {
		return alCat(fnName, "@", alStr(idx), ": vector scratch buffer in rdi below allocated stack rsp for ", tgt)
	} else if (!alTruthy(framed)) {
		endEa := alWrap((be + sz))
		if (endEa > func() any { if alTruthy(rbpSaved) { return -8 }; return 0 }()) {
			return alCat(fnName, "@", alStr(idx), ": unframed vector scratch buffer overlaps saved rbp/caller frame for ", tgt)
		} else if ((!(soffs == nil)) && alTruthy(xavAmirSoffsOverlapP(soffs, be, endEa))) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch buffer overlaps saved callee-saved register slot for ", tgt)
		} else {
			return ""
		}
	} else {
		rbpOff := alWrap((be + 8))
		rbpEnd := alWrap((rbpOff + sz))
		if (rbpEnd > -8) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch buffer [rbp", alStr(rbpOff), "..", alStr(rbpEnd), ") overlaps protected frame header for ", tgt)
		} else if alTruthy(xavAmirSoffsOverlapP(soffs, rbpOff, rbpEnd)) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch buffer [rbp", alStr(rbpOff), "..", alStr(rbpEnd), ") overlaps saved callee-saved register slot for ", tgt)
		} else if (alTruthy(hasPushi) && (nhi > 0) && (rbpOff < -8) && (rbpEnd > gcHi)) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch buffer [rbp", alStr(rbpOff), "..", alStr(rbpEnd), ") overlaps GC-root slots for ", tgt)
		} else if ((!((cd & 1048576) == 0)) && alTruthy(xavAmirClobRangeP(rslots, rbpOff, sz))) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch buffer [rbp", alStr(rbpOff), "..", alStr(rbpEnd), ") overlaps call-clobbered spill slot for ", tgt)
		} else if (!(alTruthy(xavAmirVecOutRawOkP(rslots, (rbpOff & -8), rbpEnd)))) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch footprint [rbp", alStr(rbpOff), "..", alStr(rbpEnd), ") is not pre-initialized raw scratch for ", tgt)
		} else if (alTruthy(xavAmirVecAdrP(rslots, (rbpOff & -8), rbpEnd, nil)) &&
			(!(alTruthy(xavAmirVecAdrP(rslots, (rbpOff & -8), alWrap((rbpOff + 16)), true))))) {
			return alCat(fnName, "@", alStr(idx), ": vector scratch reads an address spill into unmarked raw output for ", tgt)
		} else {
			return ""
		}
	}
}

// Count of leading SysV argument registers (`rdi`, `rsi`, `rdx`) that MUST hold tagged Alien values (never `vk == 2`
// `'raw`, such as a forged tag-2/tag-5 immediate) for runtime routine `tgt`, or 0 when arguments may be raw.
// local
func xavAmirRtValArgN(tgt string) int64 {
	if (alEqual(tgt, "rt_err_i64_val") ||
		alEqual(tgt, "rt_w1d_val_to_low_u64") ||
		alEqual(tgt, "rt_neg") ||
		alEqual(tgt, "rt_f64_unbox") ||
		alEqual(tgt, "rt_f64_from_i64_u") ||
		alEqual(tgt, "rt_val_to_i64") ||
		alEqual(tgt, "rt_val_to_raw_i64") ||
		alEqual(tgt, "rt_fbip_reverse")) {
		return 1
	} else if (alEqual(tgt, "rt_str_append2") ||
		alEqual(tgt, "rt_add2") ||
		alEqual(tgt, "rt_add2_fold") ||
		alEqual(tgt, "rt_sub2") ||
		alEqual(tgt, "rt_sub2_fold") ||
		alEqual(tgt, "rt_mul2") ||
		alEqual(tgt, "rt_mul2_fold") ||
		alEqual(tgt, "rt_div2") ||
		alEqual(tgt, "rt_mod2") ||
		alEqual(tgt, "rt_cmp") ||
		alEqual(tgt, "rt_cmp_i") ||
		alEqual(tgt, "rt_equal_bool")) {
		return 2
	} else if (alEqual(tgt, "rt_fbip_vec_set") || alEqual(tgt, "rt_fbip_map_put")) {
		return 3
	} else if (!((alLen(tgt) >= 6) && alTruthy(stringEqAt(tgt, 0, "rt_b_")))) {
		return 0
	} else {
		__xar_case_k := alAt(tgt, 5)
		switch __xar_case_k {
		case 97:
			if (alEqual(tgt, "rt_b_at") || alEqual(tgt, "rt_b_assoc")) {
				return 2
			} else {
				return 0
			}
		case 99:
			if (alEqual(tgt, "rt_b_car") ||
				alEqual(tgt, "rt_b_cdr") ||
				alEqual(tgt, "rt_b_cadr") ||
				alEqual(tgt, "rt_b_cddr") ||
				alEqual(tgt, "rt_b_caar") ||
				alEqual(tgt, "rt_b_cdar") ||
				alEqual(tgt, "rt_b_char_code")) {
				return 1
			} else if (alEqual(tgt, "rt_b_cons") || alEqual(tgt, "rt_b_char_code_at")) {
				return 2
			} else {
				return 0
			}
		case 101:
			if (alEqual(tgt, "rt_b_eq") || alEqual(tgt, "rt_b_equal")) {
				return 2
			} else {
				return 0
			}
		case 102:
			if (alEqual(tgt, "rt_b_format_sexp") ||
				alEqual(tgt, "rt_b_f64p") ||
				alEqual(tgt, "rt_b_functionp") ||
				alEqual(tgt, "rt_b_f64_to_int") ||
				alEqual(tgt, "rt_b_f64_to_str") ||
				alEqual(tgt, "rt_b_f64_vecp") ||
				alEqual(tgt, "rt_b_f64_vec_len") ||
				alEqual(tgt, "rt_b_f32_vecp") ||
				alEqual(tgt, "rt_b_f32_vec_len")) {
				return 1
			} else {
				return 0
			}
		case 103:
			if (alEqual(tgt, "rt_b_gt") || alEqual(tgt, "rt_b_ge")) {
				return 2
			} else {
				return 0
			}
		case 105:
			if (alEqual(tgt, "rt_b_int") ||
				alEqual(tgt, "rt_b_i64_bit_raw") ||
				alEqual(tgt, "rt_b_i64_vecp") ||
				alEqual(tgt, "rt_b_i64_vec_len") ||
				alEqual(tgt, "rt_b_i32_vecp") ||
				alEqual(tgt, "rt_b_i32_vec_len")) {
				return 1
			} else {
				return 0
			}
		case 108:
			if (alEqual(tgt, "rt_b_len") || alEqual(tgt, "rt_b_length") || alEqual(tgt, "rt_b_list_to_vec")) {
				return 1
			} else if (alEqual(tgt, "rt_b_lt") || alEqual(tgt, "rt_b_le")) {
				return 2
			} else {
				return 0
			}
		case 109:
			if (alEqual(tgt, "rt_b_mapp") ||
				alEqual(tgt, "rt_b_map_len") ||
				alEqual(tgt, "rt_b_map_keys") ||
				alEqual(tgt, "rt_b_map_from_pairs")) {
				return 1
			} else if (alEqual(tgt, "rt_b_map_get") ||
				alEqual(tgt, "rt_b_map_has") ||
				alEqual(tgt, "rt_b_map_get_raw") ||
				alEqual(tgt, "rt_b_map_has_raw") ||
				alEqual(tgt, "rt_b_map_get_sym_raw") ||
				alEqual(tgt, "rt_b_map_has_sym_raw") ||
				alEqual(tgt, "rt_b_map_del") ||
				alEqual(tgt, "rt_b_map_merge") ||
				alEqual(tgt, "rt_b_member")) {
				return 2
			} else if alEqual(tgt, "rt_b_map_put") {
				return 3
			} else {
				return 0
			}
		case 110:
			if (alEqual(tgt, "rt_b_null") ||
				alEqual(tgt, "rt_b_not") ||
				alEqual(tgt, "rt_b_numberp") ||
				alEqual(tgt, "rt_b_number_to_string")) {
				return 1
			} else if (alEqual(tgt, "rt_b_nth") || alEqual(tgt, "rt_b_num_eq")) {
				return 2
			} else {
				return 0
			}
		case 112:
			if (alEqual(tgt, "rt_b_pairp") ||
				alEqual(tgt, "rt_b_pidp") ||
				alEqual(tgt, "rt_b_pvecp") ||
				alEqual(tgt, "rt_b_pvec_len")) {
				return 1
			} else if (alEqual(tgt, "rt_b_pvec_ref") || alEqual(tgt, "rt_b_pvec_push")) {
				return 2
			} else if alEqual(tgt, "rt_b_put") {
				return 3
			} else {
				return 0
			}
		case 114:
			if alEqual(tgt, "rt_b_reverse") {
				return 1
			} else {
				return 0
			}
		case 115:
			if (alEqual(tgt, "rt_b_str") ||
				alEqual(tgt, "rt_b_sym") ||
				alEqual(tgt, "rt_b_symbolp") ||
				alEqual(tgt, "rt_b_stringp") ||
				alEqual(tgt, "rt_b_slicep") ||
				alEqual(tgt, "rt_b_string_length") ||
				alEqual(tgt, "rt_b_slice_len") ||
				alEqual(tgt, "rt_b_string_to_symbol") ||
				alEqual(tgt, "rt_b_symbol_to_string") ||
				alEqual(tgt, "rt_b_string_to_number") ||
				alEqual(tgt, "rt_b_slice_to_string") ||
				alEqual(tgt, "rt_b_slice_to_symbol")) {
				return 1
			} else if (alEqual(tgt, "rt_b_string_ref") ||
				alEqual(tgt, "rt_b_string_join") ||
				alEqual(tgt, "rt_b_slice_ref") ||
				alEqual(tgt, "rt_b_slice_eq")) {
				return 2
			} else if (alEqual(tgt, "rt_b_substring") ||
				alEqual(tgt, "rt_b_string_eq_at") ||
				alEqual(tgt, "rt_b_string_find") ||
				alEqual(tgt, "rt_b_slice")) {
				return 3
			} else {
				return 0
			}
		case 117:
			if (alEqual(tgt, "rt_b_u8_vecp") ||
				alEqual(tgt, "rt_b_u8_vec_len") ||
				alEqual(tgt, "rt_b_u64") ||
				alEqual(tgt, "rt_b_u64_to_i64") ||
				alEqual(tgt, "rt_b_u64_not") ||
				alEqual(tgt, "rt_b_u64_bswap")) {
				return 1
			} else if (alEqual(tgt, "rt_b_u64_add") ||
				alEqual(tgt, "rt_b_u64_sub") ||
				alEqual(tgt, "rt_b_u64_mul") ||
				alEqual(tgt, "rt_b_u64_mulhi") ||
				alEqual(tgt, "rt_b_u64_div") ||
				alEqual(tgt, "rt_b_u64_rem") ||
				alEqual(tgt, "rt_b_u64_add_carry") ||
				alEqual(tgt, "rt_b_u64_sub_borrow") ||
				alEqual(tgt, "rt_b_u64_and") ||
				alEqual(tgt, "rt_b_u64_or") ||
				alEqual(tgt, "rt_b_u64_xor") ||
				alEqual(tgt, "rt_b_u64_shl") ||
				alEqual(tgt, "rt_b_u64_shr") ||
				alEqual(tgt, "rt_b_u64_sar") ||
				alEqual(tgt, "rt_b_u64_rotl") ||
				alEqual(tgt, "rt_b_u64_rotr") ||
				alEqual(tgt, "rt_b_u64_eq") ||
				alEqual(tgt, "rt_b_u64_lt") ||
				alEqual(tgt, "rt_b_u64_le") ||
				alEqual(tgt, "rt_b_u64_gt") ||
				alEqual(tgt, "rt_b_u64_ge")) {
				return 2
			} else {
				return 0
			}
		case 118:
			if (alEqual(tgt, "rt_b_vecp") || alEqual(tgt, "rt_b_vec_len")) {
				return 1
			} else if (alEqual(tgt, "rt_b_vec_ref") || alEqual(tgt, "rt_b_vec_make")) {
				return 2
			} else if alEqual(tgt, "rt_b_vec_set") {
				return 3
			} else {
				return 0
			}
		default:
			return 0
		}
	}
}

// Reject raw (`vk == 2`) values passed into guaranteed tagged-`val` SysV argument registers of runtime routine `tgt`.
// local
func xavAmirRtValArgErr(tgt string, vk int64, fnName string, idx int64) string {
	n := xavAmirRtValArgN(tgt)
	if (n <= 0) {
		return ""
	} else if (xavVkGet(vk, 7) == 2) {
		return alCat(fnName, "@", alStr(idx), ": raw/unboxed value passed in rdi to ", tgt)
	} else if ((n >= 2) && (xavVkGet(vk, 6) == 2)) {
		return alCat(fnName, "@", alStr(idx), ": raw/unboxed value passed in rsi to ", tgt)
	} else if ((n >= 3) && (xavVkGet(vk, 2) == 2)) {
		return alCat(fnName, "@", alStr(idx), ": raw/unboxed value passed in rdx to ", tgt)
	} else {
		return ""
	}
}

// Compute non-fpm R2-03 address-provenance bitmask of `st`: fresh allocation pointers (`amask`), untagged heap
// pointers (`aux >> 32`), and extra address-derived registers (`cd.adr`).
// local
func xavAmirTransferAdrMask(st XaiAmirSt) int64 {
	return ((alAt(st, 3) & 65535) | ((alShr(alAt(st, 8), 32) & 65535) | xavCdAdr(alAt(st, 13))))
}

// Lowest GPR bit index set in nonzero 16-bit bitmask `m` starting from `r`.
// local
func xavAmirLowBitReg(m int64, r int64) int64 {
	if (r >= 16) {
		return 0
	} else if (!((m & 1) == 0)) {
		return r
	} else {
		return xavAmirLowBitReg(alShr(m, 1), alWrap((r + 1)))
	}
}

// Reject any GPR in `mask` carrying R2-03 address provenance (`amask`, `aux.untag`, `cd.adr`) at a transfer to `tgt`.
// local
func xavAmirAdrMaskErr(mask int64, adrM int64, tgt any, fnName string, idx int64) string {
	hit := (mask & adrM)
	if (hit == 0) {
		return ""
	} else {
		return alCat(fnName, "@", alStr(idx), ": address-derived or raw allocation pointer in ", xavRegName(xavAmirLowBitReg(hit, 0)), " passed to ", func() any { if (tgt == nil) { return "<indirect>" }; return alStr(tgt) }())
	}
}

// Intra-procedural argument provenance check for direct `rt_*` calls/jumps, direct user calls/tail-jumps (against the
// callee's live-on-entry mask) and indirect `call-r`/`jmp-r`. Enforces TC, local-code-label, exact-label,
// frame-pointer, call-clobbered-dead and raw-in-val-arg rules (with audited exceptions for `rt_alloc_clo`,
// `rt_tail_guard`, `rt_call_clo`, variadic staged arrays, and stack-scratch vector soft helpers).
func xavAmirCallProvErr(op int64, tgt any, st XaiAmirSt, rtTbls any, fnName string, idx int64) string {
	fpm := alAt(st, 10)
	dm := xavCdDead(alAt(st, 13))
	clean := alAnd(xavFpmBareP(fpm), func() any { return (dm == 0) })
	if ((op == 59) || (op == 60)) {
		if alTruthy(clean) {
			return ""
		} else if (!numberp(tgt)) {
			return xavAmirCheckSysvN(6, fpm, dm, nil, -1, -1, -1, fnName, idx)
		} else {
			te := xavAmirCheckIndTgt(tgt, fpm, dm, fnName, idx)
			if (!(alEqual(te, ""))) {
				return te
			} else {
				return xavAmirCheckSysvN(6, fpm, dm, nil, -1, tgt, -1, fnName, idx)
			}
		}
	} else if (!stringp(tgt)) {
		return ""
	} else if (!(alTruthy(stringEqAt(tgt, 0, "rt_")))) {
		if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckMaskRegs(
				xavAmirUserCalleeMask(tgt, rtTbls),
				0,
				fpm,
				dm,
				tgt,
				-1,
				-1,
				-1,
				fnName,
				idx,
			)
		}
	} else if alEqual(tgt, "rt_arena_unwind_to") {
		return alCat(fnName, "@", alStr(idx), ": forbidden standalone call to rt_arena_unwind_to outside verified catch-arena-unwind block")
	} else if alEqual(tgt, "rt_call_clo") {
		we := xavAmirStagedWindowErr(st, 6, 2, tgt, fnName, idx)
		if (!(alEqual(we, ""))) {
			return we
		} else if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckCloRegs(
				fpm,
				dm,
				tgt,
				func() any { if alTruthy(xavAmirStagedCntPosP(st, 6)) { return 2 }; return -1 }(),
				fnName,
				idx,
			)
		}
	} else if alTruthy(xavRtVariadicNameP(tgt)) {
		we := xavAmirStagedWindowErr(st, 7, 6, tgt, fnName, idx)
		if (!(alEqual(we, ""))) {
			return we
		} else if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckSysvN(
				2,
				fpm,
				dm,
				tgt,
				func() any { if alTruthy(xavAmirStagedCntPosP(st, 7)) { return 6 }; return -1 }(),
				-1,
				-1,
				fnName,
				idx,
			)
		}
	} else if (xavAmirVecScratchSize(tgt) > 0) {
		return xavAmirVecScratchErr(st, xavAmirVecScratchSize(tgt), tgt, fnName, idx)
	} else if alEqual(tgt, "rt_err_i64_val") {
		pe := func() any { if alTruthy(clean) { return "" }; return xavAmirCheckSysvN(1, fpm, dm, tgt, -1, -1, -1, fnName, idx) }()
		if (!(alEqual(pe, ""))) {
			return pe
		} else {
			return xavAmirRtValArgErr(tgt, alAt(st, 5), fnName, idx)
		}
	} else if alTruthy(xavTrapLabelP(tgt)) {
		return ""
	} else if alEqual(tgt, "rt_alloc_clo") {
		if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckSysvN(4, fpm, dm, tgt, -1, 7, -1, fnName, idx)
		}
	} else if alEqual(tgt, "rt_tail_guard") {
		if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckTgRegs(fpm, dm, tgt, fnName, idx)
		}
	} else if alEqual(tgt, "rt_tail_guard_chk") {
		if alTruthy(clean) {
			return ""
		} else {
			e0 := xavAmirCheckArgReg(0, fpm, dm, tgt, -1, -1, -1, fnName, idx)
			if (!(alEqual(e0, ""))) {
				return e0
			} else {
				return xavAmirCheckArgReg(11, fpm, dm, tgt, -1, -1, -1, fnName, idx)
			}
		}
	} else if alEqual(tgt, "rt_x64_wr_slow") {
		pe := func() any { if alTruthy(clean) { return "" }; return xavAmirCheckArgReg(10, fpm, dm, tgt, -1, -1, -1, fnName, idx) }()
		if (!(alEqual(pe, ""))) {
			return pe
		} else if (xavVkGet(alAt(st, 5), 10) == 0) {
			return alCat(fnName, "@", alStr(idx), ": uninitialized r10 passed to rt_x64_wr_slow")
		} else {
			return ""
		}
	} else if alEqual(tgt, "rt_call_clo_vec") {
		if alTruthy(clean) {
			return ""
		} else {
			return xavAmirCheckCloRegs(fpm, dm, tgt, -1, fnName, idx)
		}
	} else {
		pe := func() any { if alTruthy(clean) { return "" }; return xavAmirCheckSysvN(xavAmirRtArity(tgt), fpm, dm, tgt, -1, -1, -1, fnName, idx) }()
		if (!(alEqual(pe, ""))) {
			return pe
		} else {
			return xavAmirRtValArgErr(tgt, alAt(st, 5), fnName, idx)
		}
	}
}

// Check return registers at `ret` (`op 21`) so a callee cannot launder TC, frame, code-label or dead call-clobbered
// provenance back to its caller in `rax` (non-`$f64`) or in the multi-value registers published in state slot 13.
func xavAmirRetProvErr(st XaiAmirSt, fnName string, idx int64) string {
	fpm := alAt(st, 10)
	cd := alAt(st, 13)
	dm := xavCdDead(cd)
	if (alTruthy(xavFpmBareP(fpm)) && (cd == 0)) {
		return ""
	} else {
		mvraw := xavCdMv(cd)
		mvk := (mvraw & 7)
		e0 := func() any { if alTruthy(xavStrEndsWithP(fnName, "$f64")) { return "" }; return xavAmirCheckArgReg(0, fpm, dm, "<return>", -1, -1, -1, fnName, idx) }()
		if (!(alEqual(e0, ""))) {
			return e0
		} else if (!((mvraw & 8) == 0)) {
			return alCat(fnName, "@", alStr(idx), ": call-clobbered register returned via published MV return")
		} else if (mvk < 2) {
			return ""
		} else {
			return xavAmirCheckMaskRegs(xavAmirMvNeedMask(mvk), 0, fpm, dm, "<mv-return>", -1, -1, -1, fnName, idx)
		}
	}
}

// GPR mask of the extra multi-value return registers a published count `k` makes the caller read: rdx for 2, rdx/rcx
// for 3, rdx/rcx/r8 for 4 or more (the remaining values live in the GC-scanned mv-roots).
func xavAmirMvNeedMask(k int64) int64 {
	if (k >= 4) {
		return 262
	} else if (k == 3) {
		return 6
	} else if (k == 2) {
		return 4
	} else {
		return 0
	}
}

// True when `ins` is `bsf`/`bsr d, s` (78 / 139) whose source `s` is proven nonzero in `fpm[42]`, so the instruction
// unconditionally writes all 64 bits of `d` and never observes the prior value of `d`.
func xavAmirBsxNzP(ins []any, fpm XaiFpMap) bool {
	op := alHead(ins)
	return (((op == 78) || (op == 139)) && (!((xavFpmNz(fpm) & xavBitm(xavI2(ins))) == 0)))
}

// Advance must-nonzero GPR bitmask `fpm[42]` across one non-call instruction `ins`, reading old mask from `fpm` and
// writing onto `fpm-out` with zero map mutations when the mask is absent and unchanged.
func xavAmirNzStep(ins []any, prevIns any, op int64, wmask int64, fpm XaiFpMap, fpmOut XaiFpMap) XaiFpMap {
	nz0 := xavFpmNz(fpm)
	if (nz0 == 0) {
		if alEq(fpmOut, fpm) {
			return fpmOut
		} else {
			return xavFpmNzPut(fpmOut, 0)
		}
	} else if (op == 1) {
		d := xavI1(ins)
		s := xavI2(ins)
		db := xavBitm(d)
		clr := (nz0 & ((db ^ 65535) & 65535))
		nz1 := func() any { if ((nz0 & xavBitm(s)) == 0) { return clr }; return (clr | db) }()
		if (alEq(fpmOut, fpm) && (nz1 == nz0)) {
			return fpmOut
		} else {
			return xavFpmNzPut(fpmOut, nz1)
		}
	} else if ((op == 76) && (!(alTruthy(xavAmirBsxCmoveP(ins, prevIns))))) {
		d := xavI2(ins)
		s := xavI3(ins)
		db := xavBitm(d)
		both := ((!((nz0 & db) == 0)) && (!((nz0 & xavBitm(s)) == 0)))
		nz1 := func() any { if alTruthy(both) { return nz0 }; return (nz0 & ((db ^ 65535) & 65535)) }()
		if (alEq(fpmOut, fpm) && (nz1 == nz0)) {
			return fpmOut
		} else {
			return xavFpmNzPut(fpmOut, nz1)
		}
	} else if (wmask == 0) {
		if alEq(fpmOut, fpm) {
			return fpmOut
		} else {
			return xavFpmNzPut(fpmOut, nz0)
		}
	} else {
		nz1 := (nz0 & ((wmask ^ 65535) & 65535))
		if (alEq(fpmOut, fpm) && (nz1 == nz0)) {
			return fpmOut
		} else {
			return xavFpmNzPut(fpmOut, nz1)
		}
	}
}

// Preserve only `keep-m` bits of must-nonzero GPR bitmask `fpm[42]` across a call.
func xavAmirNzStepCall(keepM int64, fpmIn XaiFpMap, fpmOut XaiFpMap) XaiFpMap {
	nz1 := (xavFpmNz(fpmIn) & keepM)
	if (alEq(fpmOut, fpmIn) && (nz1 == xavFpmNz(fpmIn))) {
		return fpmOut
	} else {
		return xavFpmNzPut(fpmOut, nz1)
	}
}

// Identify a ZF-setting instruction before jcc `i0` in `[s, ...)` that proves register `r` nonzero on its `ZF=0` edge;
// returns `(values r pol copies-p)` where `pol` is `"e"` or `"ne"` and `copies-p` is true when prior copies share `r != 0`.
// local
func xavNzGuardShape(imap XaiInstVec, s int64, i0 int64) (int64, string, bool) {
	cc0 := nth(1, alAt(imap, i0))
	if (!(alEqual(cc0, "e") || alEqual(cc0, "ne"))) {
		return -1, "", nil
	} else {
		k := xavZeroGuardSkipXmm(imap, s, alWrap((i0 - 1)))
		if (k < s) {
			return -1, "", nil
		} else {
			ins1 := alAt(imap, k)
			op1 := alHead(ins1)
			if ((op1 == 28) && alTruthy(xavRegOkP(xavI1(ins1))) && alEqual(xavI1(ins1), xavI2(ins1))) {
				return xavI1(ins1), cc0, true
			} else if ((op1 == 10) && alTruthy(xavRegOkP(xavI1(ins1))) && alEqual(xavI2(ins1), 0)) {
				return xavI1(ins1), cc0, true
			} else if (((op1 == 23) || (op1 == 24) || (op1 == 25) || (op1 == 26) || (op1 == 27)) &&
				alTruthy(xavRegOkP(xavI1(ins1))) &&
				alTruthy(xavRegOkP(xavI2(ins1)))) {
				return xavI1(ins1), cc0, nil
			} else if (((op1 == 11) || (op1 == 12) || (op1 == 31) || (op1 == 32) || (op1 == 33)) &&
				alTruthy(xavRegOkP(xavI1(ins1))) &&
				numberp(xavI2(ins1)) &&
				(!f64p(xavI2(ins1))) &&
				alTruthy(xavI32OkP(xavI2(ins1)))) {
				return xavI1(ins1), cc0, nil
			} else if (((op1 == 34) || (op1 == 35) || (op1 == 36)) &&
				alTruthy(xavRegOkP(xavI1(ins1))) &&
				alTruthy(fixnump(xavI2(ins1))) &&
				(!((xavI2(ins1) & 63) == 0))) {
				return xavI1(ins1), cc0, nil
			} else {
				return -1, "", nil
			}
		}
	}
}

// Target block and GPR bitmask `(values blk mask)` proven nonzero on the `ZF=0` edge leaving block `[s, e)`, or
// `(values -1 0)` when the block does not end in a recognized nonzero-proving `jcc`.
func xavNzGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, eq0 any) (int64, int64) {
	i0 := alWrap((e - 1))
	if ((alWrap((i0 - 1)) < s) ||
		alTruthy(func() any {
			op0 := alHead(alAt(imap, i0))
			return (!((op0 == 5) || (op0 == 6)))
		}())) {
		return -1, 0
	} else {
		r, pol, copiesP := xavNzGuardShape(imap, s, i0)
		if (r < 0) {
			return -1, 0
		} else {
			tgt := nth(2, alAt(imap, i0))
			tk := xavLblKey(tgt)
			blk := func() any {
				if alEqual(pol, "e") {
					if (alTruthy(xavTrapLabelP(tgt)) || (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))) {
						return fallBlk
					} else {
						return -1
					}
				} else if alEqual(pol, "ne") {
					if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
						return alGet(l2b, tk)
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			if (blk < 0) {
				return -1, 0
			} else {
				mask := func() any {
					if alTruthy(copiesP) {
						k := xavZeroGuardSkipXmm(imap, s, alWrap((i0 - 1)))
						vids := xavVidSimLoop(imap, s, k, xavEqToVids(eq0, 0, map[any]any{}), 16)
						vr := alMapGetOr(vids, r, r)
						return (xavVidMatchMaskLoop(vids, vr, vr, 0, 0) | xavBitm(r))
					} else {
						return xavBitm(r)
					}
				}()
				return blk, mask
			}
		}
	}
}

// Set must-nonzero GPR bits `nz-m` inside `fpm[42]` on every edge entering `nz-blk`.
func xavAmirMarkNzEdges(edges XaiEdgeList, nzBlk int64, nzM int64, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		ed := alHead(edges)
		st := alTail(ed)
		if (!(alHead(ed) == nzBlk)) {
			return xavAmirMarkNzEdges(alTail(edges), nzBlk, nzM, alCons(ed, acc))
		} else {
			fpm := alAt(st, 10)
			nz1 := (xavFpmNz(fpm) | nzM)
			nfpm := xavFpmNzPut(fpm, nz1)
			nst := xavAmirStCfiOf(
				xavAmirMkSt(
					alAt(st, 0),
					alAt(st, 1),
					alAt(st, 2),
					alAt(st, 3),
					alAt(st, 4),
					alAt(st, 5),
					alAt(st, 6),
					alAt(st, 7),
					alAt(st, 8),
					alAt(st, 9),
					nfpm,
					alAt(st, 11),
					alAt(st, 12),
					alAt(st, 13),
				),
				st,
			)
			return xavAmirMarkNzEdges(alTail(edges), nzBlk, nzM, alCons(alCons(alHead(ed), nst), acc))
		}
	}
}

// Call-clobbered dead-register mask (state slot 13) after one non-call instruction: overwriting a register clears its
// bit, a computation from a dead register propagates it, and a reload from a `'clob` frame spill sets it.
// local
func xavAmirClobDeadMask(ins []any, prevIns any, c0 int64, spill bool, rsp int64, framed bool, rslots XaiRslotsMap, fpm XaiFpMap, rmask int64, wmask int64) int64 {
	op := alHead(ins)
	notw := ((wmask ^ 65535) & 65535)
	if ((op == 2) && (!alTruthy(spill))) {
		return (c0 & notw)
	} else if (op == 2) {
		be := func() any { if alTruthy(framed) { return xavFpBaseEa(xavI2(ins), rsp, framed, fpm) }; return nil }()
		roff := func() any { if numberp(be) { return alWrap((alWrap((be + xavI3(ins))) + 8)) }; return 1 }()
		clobLd := (((roff & 7) == 0) && alEq(xavRsGet(rslots, roff), alSym("clob")))
		if alTruthy(clobLd) {
			return ((c0 & notw) | xavBitm(xavI1(ins)))
		} else {
			return (c0 & notw)
		}
	} else if (c0 == 0) {
		return 0
	} else if ((op == 9) || (op == 59) || (wmask == 0)) {
		return c0
	} else if ((op == 4) ||
		(op == 15) ||
		(op == 16) ||
		(op == 70) ||
		(op == 80) ||
		(op == 93) ||
		(op == 260) ||
		(op == 271) ||
		(op == 272) ||
		alTruthy(xavAmirSetccZextP(ins, prevIns)) ||
		(((op == 24) || (op == 27) || (op == 163)) && alEqual(xavI1(ins), xavI2(ins)))) {
		return (c0 & notw)
	} else if (op == 1) {
		if ((c0 & xavBitm(xavI2(ins))) == 0) {
			return (c0 & notw)
		} else {
			return ((c0 & notw) | xavBitm(xavI1(ins)))
		}
	} else if alTruthy(xavAmirBsxNzP(ins, fpm)) {
		if ((c0 & xavBitm(xavI2(ins))) == 0) {
			return (c0 & notw)
		} else {
			return ((c0 & notw) | xavBitm(xavI1(ins)))
		}
	} else if alTruthy(xavAmirBsxCmoveP(ins, prevIns)) {
		if ((c0 & (xavBitm(xavI2(prevIns)) | xavBitm(xavI3(ins)))) == 0) {
			return (c0 & notw)
		} else {
			return ((c0 & notw) | xavBitm(xavI2(ins)))
		}
	} else if (op == 76) {
		if ((c0 & (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))) == 0) {
			return c0
		} else {
			return (c0 | xavBitm(xavI2(ins)))
		}
	} else if (!((rmask & c0) == 0)) {
		return ((c0 & notw) | wmask)
	} else {
		return (c0 & notw)
	}
}

// Multi-value publication word (state slot 13, `count | 8*bad`) after one non-call instruction: `(71 216 r)` and
// `(150 216 imm)` set the count (from r's proven bound, else 4), `(71 224 r)` with r the caller's post-return rsp
// publishes it (bad when a needed register is dead, xav-amir-mv-need-mask), a later dead write into a needed register
// marks it bad, and `syscall` or `(150 224 0)` withdraws it.
// local
func xavAmirMvPubWord(ins []any, mv0 int64, c1 int64, rsp int64, framed bool, fpm XaiFpMap, ubnds XaiIntIntMap, um int64, wmask int64) int64 {
	op := alHead(ins)
	mv0k := (mv0 & 7)
	mv0bad := (mv0 & 8)
	pubP := ((op == 71) &&
		alEqual(xavI1(ins), 224) &&
		alEqual(xavFpBaseEa(xavI2(ins), rsp, framed, fpm), 8))
	chkK := func() any { if alTruthy(pubP) { return func() any { if (mv0k >= 2) { return mv0k }; return 4 }() }; return mv0k }()
	need := xavAmirMvNeedMask(chkK)
	badNow := func() any {
		if ((need > 0) &&
			((alTruthy(pubP) && (!((c1 & need) == 0))) || ((mv0k > 1) && (!((c1 & (wmask & need)) == 0))))) {
			return 8
		} else {
			return 0
		}
	}()
	if ((op == 71) && alEqual(xavI1(ins), 216)) {
		r := xavI2(ins)
		ub := func() any { if (alTruthy(fixnump(r)) && (r >= 0) && (r < 16) && (!((um & xavBitm(r)) == 0))) { return alGet(ubnds, r) }; return 0 }()
		return (func() any {
			if (ub <= 0) {
				return 4
			} else if (alWrap((ub - 1)) > 4) {
				return 4
			} else {
				return alWrap((ub - 1))
			}
		}() | mv0bad)
	} else if ((op == 150) && alEqual(xavI1(ins), 216)) {
		iv := xavI2(ins)
		return (func() any {
			if (!alTruthy(fixnump(iv))) {
				return 4
			} else if (iv <= 1) {
				return 0
			} else if (iv > 4) {
				return 4
			} else {
				return iv
			}
		}() | mv0bad)
	} else if alTruthy(pubP) {
		return (chkK | (mv0bad | badNow))
	} else if ((op == 53) || ((op == 150) && alEqual(xavI1(ins), 224) && alEqual(xavI2(ins), 0))) {
		return 0
	} else {
		return (mv0k | (mv0bad | badNow))
	}
}

// True when `ins` spills a call-clobbered dead register (mask `c0`) into an aligned frame slot at or below rbp-16,
// the store xav-amir-update-vkind tags `'clob` in rslots (and xav-amir-clob-dead-err allows).
func xavAmirClobSpillP(ins []any, c0 int64, rsp int64, framed bool, fpm XaiFpMap) bool {
	return ((alHead(ins) == 3) &&
		alTruthy(framed) &&
		(!(c0 == 0)) &&
		(!((c0 & xavBitm(xavI3(ins))) == 0)) &&
		alTruthy(func() any {
			be := xavFpBaseEa(xavI1(ins), rsp, framed, fpm)
			return alAnd(
				numberp(be),
				func() any {
					return func() any {
						roff := alWrap((alWrap((be + xavI2(ins))) + 8))
						return (((roff & 7) == 0) && (roff <= -16))
					}()
				},
			)
		}()))
}

// Advance the call-clobber fields of packed slot-13 word `cd` (bits 0..15 dead GPR mask, 16..19 multi-value publication
// word, bit 20 sticky `'clob`-spill marker) across one non-call instruction while preserving R2-03 bits 21..55 untouched.
func xavAmirClobDeadStep(ins []any, prevIns any, rsp int64, framed bool, rslots XaiRslotsMap, fpm XaiFpMap, cd int64, ubnds XaiIntIntMap, um int64, rmask int64, wmask int64) int64 {
	op := alHead(ins)
	if (((cd & 2097151) == 0) && (!((op == 71) || (op == 150)))) {
		return cd
	} else {
		c0 := xavCdDead(cd)
		spill := (!((cd & 1048576) == 0))
		c1 := func() any { if ((c0 == 0) && (!(alTruthy(spill) && (op == 2)))) { return 0 }; return xavAmirClobDeadMask(ins, prevIns, c0, spill, rsp, framed, rslots, fpm, rmask, wmask) }()
		mv0 := xavCdMv(cd)
		mv1 := func() any { if ((mv0 == 0) && (!((op == 71) || (op == 150)))) { return 0 }; return xavAmirMvPubWord(ins, mv0, c1, rsp, framed, fpm, ubnds, um, wmask) }()
		sp1 := func() any { if (alTruthy(spill) || ((!(c0 == 0)) && alTruthy(xavAmirClobSpillP(ins, c0, rsp, framed, fpm)))) { return 1048576 }; return 0 }()
		if ((c1 == c0) && (mv1 == mv0) && (sp1 == (cd & 1048576))) {
			return cd
		} else {
			return xavCdPack(c1, mv1, (sp1 | (cd & 288230376149614592)))
		}
	}
}

// True when some 8-byte frame slot from `slot` (8-aligned) below the rbp-relative end `hi` is a `'clob` spill.
// local
func xavAmirClobSlotsP(rslots XaiRslotsMap, slot int64, hi int64) bool {
	if (slot >= hi) {
		return nil
	} else if alEq(xavRsGet(rslots, slot), alSym("clob")) {
		return true
	} else {
		return xavAmirClobSlotsP(rslots, alWrap((slot + 8)), hi)
	}
}

// True when some 8-byte frame slot overlapping the rbp-relative byte range `[roff, roff + w)` is a `'clob` spill.
// local
func xavAmirClobRangeP(rslots XaiRslotsMap, roff int64, w int64) bool {
	return xavAmirClobSlotsP(rslots, (roff & -8), alWrap((roff + w)))
}

// While some frame slot may hold a `'clob` spill (state slot 13 bit 20), only an aligned qword `mov` or `movsd` store
// may touch it: a reload (`2`, which marks its destination dead) or a full 8-byte overwrite (`3`, `142`, `96`). A partial,
// vector load, wider SIMD, atomic, SIB, `pop` or `rep movs` access, or a load through a frame address of unknown offset,
// could rebuild the dead value unmarked.
func xavAmirClobSlotErr(ins []any, mkind int64, base int64, disp int64, width int64, rsp int64, framed bool, fpm XaiFpMap, rslots XaiRslotsMap) string {
	op := alHead(ins)
	if (!alTruthy(framed)) {
		return ""
	} else if ((mkind == 6) || (mkind == 7)) {
		if ((xavFpBaseEa(base, rsp, framed, fpm) == nil) &&
			(xavFpBaseEa(
				func() any { if (mkind == 6) { return xavI3(ins) }; return xavI2(ins) }(),
				rsp,
				framed,
				fpm,
			) == nil)) {
			return ""
		} else {
			return "SIB access through a frame address while a call-clobbered spill is live"
		}
	} else if ((op == 54) || (op == 55)) {
		if ((xavFpBaseEa(6, rsp, framed, fpm) == nil) && (xavFpBaseEa(7, rsp, framed, fpm) == nil)) {
			return ""
		} else {
			return "rep movs over the frame while a call-clobbered spill is live"
		}
	} else if ((op == 243) || (op == 244)) {
		if (xavFpBaseEa(7, rsp, framed, fpm) == nil) {
			return ""
		} else {
			return "rep stos over the frame while a call-clobbered spill is live"
		}
	} else if (op == 19) {
		if alTruthy(xavAmirClobRangeP(rslots, alWrap((rsp + 8)), 8)) {
			return "pop of a call-clobbered spill slot"
		} else {
			return ""
		}
	} else if ((mkind >= 1) && (mkind <= 5)) {
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if alEq(be, alSym("raw")) {
			return "frame access of unknown offset while a call-clobbered spill is live"
		} else if (!numberp(be)) {
			return ""
		} else {
			roff := alWrap((alWrap((be + disp)) + 8))
			if (!(alTruthy(xavAmirClobRangeP(rslots, roff, width)))) {
				return ""
			} else if (((op == 2) || (op == 3) || (op == 142) || (op == 96)) && (width == 8) && ((roff & 7) == 0)) {
				return ""
			} else {
				return "partial, vector or atomic access to a call-clobbered spill slot"
			}
		}
	} else {
		return ""
	}
}

// Reject a dangerous use of a call-clobbered dead register (mask `c0`, state slot 13): a memory access through it, an escape
// store (an aligned qword frame spill is allowed and tracked as `'clob`), an indirect branch, `rep movs` or `syscall`.
func xavAmirClobDeadErr(ins []any, mkind int64, base int64, rsp int64, framed bool, fpm XaiFpMap, c0 int64) string {
	if (c0 == 0) {
		return ""
	} else {
		op := alHead(ins)
		esc := xavAmirEscapeSrc(ins)
		frameSpillP := alAnd(
			(op == 3),
			func() any {
				return alAnd(
					framed,
					func() any {
						return func() any {
							be := xavFpBaseEa(xavI1(ins), rsp, framed, fpm)
							return alAnd(
								numberp(be),
								func() any {
									return func() any {
										roff := alWrap((alWrap((be + xavI2(ins))) + 8))
										return (((roff & 7) == 0) && (roff <= -16))
									}()
								},
							)
						}()
					},
				)
			},
		)
		if ((mkind >= 1) && (mkind <= 5) && (!((c0 & xavBitm(base)) == 0))) {
			return alCat("memory access through call-clobbered register ", xavRegName(base))
		} else if ((mkind == 6) && ((!((c0 & xavBitm(xavI2(ins))) == 0)) || (!((c0 & xavBitm(xavI3(ins))) == 0)))) {
			return "SIB load through call-clobbered register"
		} else if ((mkind == 7) && ((!((c0 & xavBitm(xavI1(ins))) == 0)) || (!((c0 & xavBitm(xavI2(ins))) == 0)))) {
			return "SIB store through call-clobbered register"
		} else if ((esc >= 0) && (!alTruthy(frameSpillP)) && (!((c0 & xavBitm(esc)) == 0))) {
			return alCat("call-clobbered register ", xavRegName(esc), " escapes register file")
		} else if (((op == 54) || (op == 55)) && (!((c0 & 194) == 0))) {
			return "rep movs through call-clobbered rcx/rsi/rdi"
		} else if (((op == 243) || (op == 244)) && (!((c0 & 131) == 0))) {
			return "rep stos through call-clobbered rax/rcx/rdi"
		} else if ((op == 53) && (!((c0 & 1989) == 0))) {
			return "call-clobbered register passed to syscall"
		} else {
			return ""
		}
	}
}

// Check a rt_tail_guard transfer at `idx` of `imap`: every register its guarded tail callee may read on entry (the
// callee's live-on-entry mask when the same-block `lea-rip r11` names a user function, rax/rdi/rsi for the rt_b_apply
// and rt_b_funcall dispatchers, otherwise rax/r10 plus the closure arity proven by a `(2 r clo 12) (10 r K)` check, all
// six SysV arguments when unproven) must not be a call-clobbered dead register (r11 itself is checked as an argument).
func xavAmirTgClobErr(st XaiAmirSt, imap XaiInstVec, rtTbls any, fnName string, idx int64) string {
	c0 := xavCdDead(alAt(st, 13))
	if (c0 == 0) {
		return ""
	} else {
		tgLbl := xavAmirTgTarget(imap, alWrap((idx - 1)), 12)
		m := func() any {
			if (alEqual(tgLbl, "rt_b_apply") || alEqual(tgLbl, "rt_b_funcall")) {
				return 193
			} else if (stringp(tgLbl) && (!(alTruthy(stringEqAt(tgLbl, 0, "rt_"))))) {
				return (1 | xavAmirUserCalleeMask(tgLbl, rtTbls))
			} else {
				return (1025 | xavAmirCloArityMask(imap, alWrap((idx - 1)), 11))
			}
		}()
		bad := (c0 & (m & 63487))
		if (bad == 0) {
			return ""
		} else {
			return alCat(fnName, "@", alStr(idx), ": call-clobbered register ", xavRegName(xavFirstBitLoop(bad, 0)), " forwarded through rt_tail_guard to ", func() any { if stringp(tgLbl) { return tgLbl }; return "<dynamic>" }())
		}
	}
}

// Reject R2-03 address-derived or raw allocation pointers (`amask`, `aux.untag`, `cd.adr`) across interprocedural
// transfers (`ret`, direct user calls/tail-jumps, indirect `call-r`/`jmp-r`, and closure/tail-guard dispatchers).
func xavAmirTransferAdrErr(ins []any, op int64, st XaiAmirSt, imap XaiInstVec, jtl bool, rtTbls any, fnName string, idx int64) string {
	if (!((op == 21) ||
		(op == 9) ||
		(op == 59) ||
		((op == 60) && (!alTruthy(jtl))) ||
		((op >= 5) && (op <= 8)))) {
		return ""
	} else {
		adrM := xavAmirTransferAdrMask(st)
		if ((adrM & 4095) == 0) {
			return ""
		} else if (op == 21) {
			mvk := (xavCdMv(alAt(st, 13)) & 7)
			e0 := func() any { if alTruthy(xavStrEndsWithP(fnName, "$f64")) { return "" }; return xavAmirAdrMaskErr(1, adrM, "<return>", fnName, idx) }()
			if ((!(alEqual(e0, ""))) || (mvk < 2)) {
				return e0
			} else {
				return xavAmirAdrMaskErr(xavAmirMvNeedMask(mvk), adrM, "<mv-return>", fnName, idx)
			}
		} else if ((op == 59) || (op == 60)) {
			if alTruthy(fixnump(xavI1(ins))) {
				treg := xavI1(ins)
				tb := xavBitm(treg)
				elblP := (!((alMapGetOr(alAt(st, 10), 37, 0) & tb) == 0))
				am := (xavAmirCloArityMask(imap, alWrap((idx - 1)), treg) & (tb ^ -1))
				m := func() any { if alTruthy(elblP) { return am }; return (am | tb) }()
				return xavAmirAdrMaskErr(m, adrM, nil, fnName, idx)
			} else {
				return ""
			}
		} else {
			tgt := func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }()
			if (!stringp(tgt)) {
				return ""
			} else if (!(alTruthy(stringEqAt(tgt, 0, "rt_")))) {
				return xavAmirAdrMaskErr(xavAmirUserCalleeMask(tgt, rtTbls), adrM, tgt, fnName, idx)
			} else if alEqual(tgt, "rt_call_clo") {
				return xavAmirAdrMaskErr(
					func() any { if alTruthy(xavAmirStagedCntPosP(st, 6)) { return 192 }; return 196 }(),
					adrM,
					tgt,
					fnName,
					idx,
				)
			} else if alEqual(tgt, "rt_call_clo_vec") {
				return xavAmirAdrMaskErr(1220, adrM, tgt, fnName, idx)
			} else if alEqual(tgt, "rt_alloc_clo") {
				return xavAmirAdrMaskErr(198, adrM, tgt, fnName, idx)
			} else if alEqual(tgt, "rt_tail_guard_chk") {
				return xavAmirAdrMaskErr(2049, adrM, tgt, fnName, idx)
			} else if alEqual(tgt, "rt_tail_guard") {
				tgLbl := xavAmirTgTarget(imap, alWrap((idx - 1)), 12)
				m := func() any {
					if (alEqual(tgLbl, "rt_b_apply") || alEqual(tgLbl, "rt_b_funcall")) {
						return 193
					} else if (stringp(tgLbl) && (!(alTruthy(stringEqAt(tgLbl, 0, "rt_"))))) {
						return (1 | xavAmirUserCalleeMask(tgLbl, rtTbls))
					} else {
						return (1025 | xavAmirCloArityMask(imap, alWrap((idx - 1)), 11))
					}
				}()
				return xavAmirAdrMaskErr(
					(2049 | (m & 63487)),
					adrM,
					func() any { if stringp(tgLbl) { return tgLbl }; return tgt }(),
					fnName,
					idx,
				)
			} else {
				return ""
			}
		}
	}
}

// True when bit `r` of the 16-bit mask at bit offset `sh` of the packed CFI word `w` is set.
func xavCfiHasP(w int64, sh int64, r int64) bool {
	return ((r >= 0) && (r < 16) && (!((alShr(w, sh) & xavBit(r)) == 0)))
}

// `cfa` word `a` with GPR `d` re-marked: forged `f`, static-derived `s`, exact user entry address `e`.
func xavCfaPut(a int64, d int64, f bool, s bool, e bool) int64 {
	bt := xavBit(d)
	clr := (a & ((bt | (alWrap(alShl(bt, 16)) | alWrap(alShl(bt, 32)))) ^ -1))
	return (clr | (func() any { if alTruthy(f) { return bt }; return 0 }() | (func() any { if alTruthy(s) { return alWrap(alShl(bt, 16)) }; return 0 }() | func() any { if alTruthy(e) { return alWrap(alShl(bt, 32)) }; return 0 }())))
}

// `cfb` word `b` with GPR `d` re-marked: guarded closure `g`, closure code word `w`, current fuel `fl`, current fuel
// minus a positive immediate `fd` (rax..r11 only).
func xavCfbPut(b int64, d int64, g bool, w bool, fl bool, fd bool) int64 {
	bt := xavBit(d)
	bd := func() any { if (d < 12) { return alWrap(alShl(bt, 48)) }; return 0 }()
	clr := (b & ((bt | (alWrap(alShl(bt, 16)) | (alWrap(alShl(bt, 32)) | bd))) ^ -1))
	return (clr | (func() any { if alTruthy(g) { return bt }; return 0 }() | (func() any { if alTruthy(w) { return alWrap(alShl(bt, 16)) }; return 0 }() | (func() any { if alTruthy(fl) { return alWrap(alShl(bt, 32)) }; return 0 }() | func() any { if (alTruthy(fd) && (d < 12)) { return bd }; return 0 }()))))
}

// F/S bits (1 forged, 2 static-derived) of the memory word at key `k` of map `m`: 3 for the fail-closed 'all.
func xavCfmGet(m any, k int64) int64 {
	if (m == nil) {
		return 0
	} else if alEq(m, alSym("all")) {
		return 3
	} else {
		return alNarrow[int64](alMapGetOr(m, k, 0))
	}
}

// Memory map `m` with the word at key `k` set to F/S bits `v`, removed when 0; 'all stays 'all.
func xavCfmPut(m any, k int64, v int64) any {
	if alEq(m, alSym("all")) {
		return m
	} else if (v == 0) {
		if (m == nil) {
			return m
		} else if (!(alHas(m, k))) {
			return m
		} else if (alLen(m) == 1) {
			return nil
		} else {
			return alDel(m, k)
		}
	} else if (m == nil) {
		return alPut(map[any]any{}, k, v)
	} else if (alMapGetOr(m, k, 0) == v) {
		return m
	} else {
		return alPut(m, k, v)
	}
}

// Memory map `m` with every aligned word from key `k` (8-aligned) below `end` marked forged.
// local
func xavCfmTaintLoop(m any, k int64, end int64) any {
	if (k >= end) {
		return m
	} else {
		return xavCfmTaintLoop(xavCfmPut(m, k, ((xavCfmGet(m, k) & 3) | 1)), alWrap((k + 8)), end)
	}
}

// Join of two memory maps at a CFG merge: the union of their words, each with the union of its F/S bits; `a`
// itself when it already covers `b`.
func xavCfmMerge(a any, b any) any {
	if alEq(a, b) {
		return a
	} else if (alEq(a, alSym("all")) || alEq(b, alSym("all"))) {
		return alSym("all")
	} else if (b == nil) {
		return xavCfmDropG(a, mapKeys(a), a)
	} else if (a == nil) {
		return xavCfmDropG(b, mapKeys(b), b)
	} else {
		res := xavCfmMergeLoop(mapKeys(a), a, b, xavCfmMergeLoop(mapKeys(b), b, a, a))
		if (alLen(res) == 0) {
			return nil
		} else {
			return res
		}
	}
}

// Fold the words of keys `ks` of map `b` into `acc` (xav-cfm-merge against the other side `o`): F/S bits unite and
// the guarded-closure bit 4 survives only where both sides carry it.
// local
func xavCfmMergeLoop(ks []any, b any, o any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		old := alMapGetOr(acc, k, 0)
		vb := alGet(b, k)
		v := (((old | vb) & 3) | ((vb & alMapGetOr(o, k, 0)) & 4))
		return xavCfmMergeLoop(
			alTail(ks),
			b,
			o,
			func() any {
				if (v == old) {
					return acc
				} else if (v == 0) {
					return alDel(acc, k)
				} else {
					return alPut(acc, k, v)
				}
			}(),
		)
	}
}

// Map `m` without the guarded-closure bit 4 on keys `ks` (a merge with a side that marks nothing), `m0` itself when
// none carried it.
// local
func xavCfmDropG(m0 any, ks []any, m any) any {
	if (ks == nil) {
		if (alLen(m) == 0) {
			return nil
		} else {
			return m
		}
	} else {
		v := alGet(m, alHead(ks))
		return xavCfmDropG(
			m0,
			alTail(ks),
			func() any {
				if ((v & 4) == 0) {
					return m
				} else if (v == 4) {
					return alDel(m, alHead(ks))
				} else {
					return alPut(m, alHead(ks), (v & 3))
				}
			}(),
		)
	}
}

// True when the memory maps `a` and `b` mark the same words with the same bits.
func xavCfmEqP(a any, b any) bool {
	if alEq(a, b) {
		return true
	} else if ((a == nil) || (b == nil) || alEq(a, alSym("all")) || alEq(b, alSym("all"))) {
		return nil
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else {
		return xavCfmEqLoop(mapKeys(a), a, b)
	}
}

// True when every key of `ks` maps to the same bits in `a` and `b`.
// local
func xavCfmEqLoop(ks []any, a any, b any) bool {
	if (ks == nil) {
		return true
	} else if (!(alGet(a, alHead(ks)) == alMapGetOr(b, alHead(ks), -1))) {
		return nil
	} else {
		return xavCfmEqLoop(alTail(ks), a, b)
	}
}

// State `st` with CFI words `a`, `b`, memory map `m` and environment word `e` (slots 14..17), `st` itself when they
// are unchanged.
func xavAmirStCfie(st XaiAmirSt, a int64, b int64, m any, e int64) XaiAmirSt {
	if ((alAt(st, 14) == a) && (alAt(st, 15) == b) && alEq(alAt(st, 16), m) && (alAt(st, 17) == e)) {
		return st
	} else {
		return []any{
			alAt(st, 0),
			alAt(st, 1),
			alAt(st, 2),
			alAt(st, 3),
			alAt(st, 4),
			alAt(st, 5),
			alAt(st, 6),
			alAt(st, 7),
			alAt(st, 8),
			alAt(st, 9),
			alAt(st, 10),
			alAt(st, 11),
			alAt(st, 12),
			alAt(st, 13),
			a,
			b,
			m,
			e,
		}
	}
}

// State `st` with CFI words `a`, `b` and memory map `m` (slots 14..16) and its environment word kept, minus every WR
// code word `b` no longer marks W (WR is a subset of W).
func xavAmirStCfi(st XaiAmirSt, a int64, b int64, m any) XaiAmirSt {
	return xavAmirStCfie(st, a, b, m, (alAt(st, 17) & (4294967296 | (65535 | (b & 4294901760)))))
}

// True when environment word `e` (slot 17) carries EN: r10 is still the very closure the function was entered with.
func xavCfeEnP(e int64) bool {
	return (!((e & 4294967296) == 0))
}

// State `dst` carrying the CFI slots of `src`.
func xavAmirStCfiOf(dst XaiAmirSt, src XaiAmirSt) XaiAmirSt {
	return xavAmirStCfie(dst, alAt(src, 14), alAt(src, 15), alAt(src, 16), alAt(src, 17))
}

// CFI slots joined at a CFG merge of `old` and `new`: (values cfa cfb cfm cfe), F and S by union, the rest by
// intersection.
func xavAmirCfiJoin(old XaiAmirSt, new_2 XaiAmirSt) (any, any, any, any) {
	a1 := alAt(old, 14)
	a2 := alAt(new_2, 14)
	return (((a1 | a2) & 4294967295) | ((a1 & a2) & alWrap(alShl(65535, 32)))), (alAt(old, 15) & alAt(new_2, 15)), xavCfmMerge(alAt(old, 16), alAt(new_2, 16)), (alAt(old, 17) & alAt(new_2, 17))
}

// True when GPR `r` of state `st` may hold a real closure if its low 3 bits are the tag 4: not forged, a value kind
// (tagged or any), no fresh allocation and no frame, thread-context, local code label or label address provenance.
func xavAmirCfiEligP(st XaiAmirSt, r int64) bool {
	fpm := alAt(st, 10)
	k := xavVkGet(alAt(st, 5), r)
	return ((r >= 0) &&
		(r < 16) &&
		(!(r == 4)) &&
		(!(r == 5)) &&
		(!(r == 12)) &&
		(!(r == 13)) &&
		(!(alTruthy(xavCfiHasP(alAt(st, 14), 0, r)))) &&
		((k == 1) || (k == 3)) &&
		((alAt(st, 3) & xavBit(r)) == 0) &&
		((alLen(fpm) == 0) ||
			((!(alHas(fpm, r))) &&
				(!(alHas(fpm, alWrap((r + 16))))) &&
				(((alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) & xavBit(r)) == 0))))
}

// Memory-map key of the word at `[base+disp]` in state `st`: its entry-rsp-relative frame address, 2^40 plus its
// thread-context offset through the exact TC base, or nil (heap or other untracked memory, or an unknown offset).
func xavAmirCfiMemKey(st XaiAmirSt, base int64, disp any) any {
	fpm := alAt(st, 10)
	be := xavFpBaseEa(base, alAt(st, 0), xavFlagPm(alAt(st, 2), 1), fpm)
	p := xavFpmTcProv(fpm, base)
	if (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000))) {
		return nil
	} else if numberp(be) {
		return alWrap((be + disp))
	} else if (pairp(p) && alEq(alHead(p), alSym("tcb")) && numberp(alTail(p))) {
		return alWrap((1099511627776 + alWrap((alTail(p) + disp))))
	} else {
		return nil
	}
}

// F/S bits of the qword a load of `[base+disp]` reads in state `st`: an aligned frame word or a thread-context value
// word its memory-map bits (every raw TC word, the fuel included, is forged), a frame or TC address of unknown offset
// forged, a word read through a static-data-derived base forged (string bytes and constant pools are no values), and
// any other heap word clean (the memory-trust boundary: words stored to the heap are not tracked).
func xavAmirCfiLoadBits(st XaiAmirSt, base int64, disp any) int64 {
	fpm := alAt(st, 10)
	be := xavFpBaseEa(base, alAt(st, 0), xavFlagPm(alAt(st, 2), 1), fpm)
	p := xavFpmTcProv(fpm, base)
	if (!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000))) {
		return 1
	} else if numberp(be) {
		ea := alWrap((be + disp))
		if ((ea & 7) == 0) {
			return xavCfmGet(alAt(st, 16), ea)
		} else {
			return 1
		}
	} else if (!(be == nil)) {
		return 1
	} else if (!(p == nil)) {
		if (pairp(p) &&
			alEq(alHead(p), alSym("tcb")) &&
			numberp(alTail(p)) &&
			alTruthy(xavTcValueOffP(alWrap((alTail(p) + disp))))) {
			return xavCfmGet(alAt(st, 16), alWrap((1099511627776 + alWrap((alTail(p) + disp)))))
		} else {
			return 1
		}
	} else if alTruthy(xavCfiHasP(alAt(st, 14), 16, base)) {
		return 1
	} else {
		return 0
	}
}

// True when a qword SIB load `[base + idx*k]` in state `st` may read a forged word: a frame or thread-context base or
// index (those words are tracked only at exact offsets), or a static-data or constant-derived base (string bytes,
// constant pools, absolute addresses); the index is an offset, so a constant index into a value stays clean.
// local
func xavAmirCfiSibForgedP(st XaiAmirSt, base int64, idx int64) bool {
	fpm := alAt(st, 10)
	rsp := alAt(st, 0)
	framed := xavFlagPm(alAt(st, 2), 1)
	return ((!(xavFpBaseEa(base, rsp, framed, fpm) == nil)) ||
		(!(xavFpBaseEa(idx, rsp, framed, fpm) == nil)) ||
		(!(xavFpmTcProv(fpm, base) == nil)) ||
		(!(xavFpmTcProv(fpm, idx) == nil)) ||
		alTruthy(xavCfiHasP(alAt(st, 14), 16, base)))
}

// F/S bits a qword store records for source GPR `r` in `cfa` word `a`.
// local
func xavCfiSrcBits(a int64, r int64) int64 {
	return (func() any { if alTruthy(xavCfiHasP(a, 0, r)) { return 1 }; return 0 }() | func() any { if alTruthy(xavCfiHasP(a, 16, r)) { return 2 }; return 0 }())
}

// F/S bits a qword store records for an immediate: forged (1) when its low 3 bits are the closure tag 4, and
// static-derived (2) when it may be an absolute mapped address (>= 64 KiB, xav-cfi-abs-imm-p).
// local
func xavCfiImmBits(imm any) int64 {
	return (func() any { if (numberp(imm) && (!f64p(imm)) && alEqual(alMod(imm, 8), 4)) { return 1 }; return 0 }() | func() any { if alTruthy(xavCfiAbsImmP(imm)) { return 2 }; return 0 }())
}

// True when immediate `imm` may be an absolute address of mapped memory: at least 64 KiB (Linux never maps the pages
// below mmap_min_addr, so nil, small fixnums and other small constants that merge with pointers stay clean).
// local
func xavCfiAbsImmP(imm any) bool {
	return (numberp(imm) && (!f64p(imm)) && (imm >= 65536))
}

// Memory map `m` after a store of `w` bytes at key `k` (nil: untracked memory) whose qword F/S bits are `v` (-1 for
// a partial, XMM or atomic store): an aligned qword records `v`, anything else marks every touched word forged.
// local
func xavCfmStore(m any, k any, w int64, v int64) any {
	if (k == nil) {
		return m
	} else if ((w == 8) && (v >= 0) && ((k & 7) == 0)) {
		return xavCfmPut(m, k, v)
	} else {
		return xavCfmTaintLoop(m, (k & -8), alWrap((k + w)))
	}
}

// Memory map after `ins` in state `st` (`a` its pre-state `cfa` word): every store into a tracked frame or
// thread-context word (push, mov, immediate, partial, XMM, atomic, direct gs:) updates it (xav-cfm-store).
func xavAmirCfiStoreMap(ins []any, st XaiAmirSt, a int64) any {
	op := alHead(ins)
	m := alAt(st, 16)
	__xar_case_k := op
	switch __xar_case_k {
	case 18:
		return xavCfmStore(m, alWrap((alAt(st, 0) - 8)), 8, xavCfiSrcBits(a, xavI1(ins)))
	case 20:
		return xavCfmStore(m, alWrap((alAt(st, 0) - 8)), 8, xavCfiImmBits(xavI1(ins)))
	case 3:
		k := xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins))
		r := xavI3(ins)
		sb := xavCfiSrcBits(a, r)
		gbit := func() any {
			if (numberp(k) &&
				(k < 0) &&
				(alWrap((k + 8)) <= -16) &&
				alTruthy(xavFlagPm(alAt(st, 2), 1)) &&
				((sb & 1) == 0) &&
				alTruthy(xavCfiHasP(alAt(st, 15), 0, r))) {
				return 4
			} else {
				return 0
			}
		}()
		return xavCfmStore(m, k, 8, (sb | gbit))
	case 142:
		return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), 8, xavCfiImmBits(xavI3(ins)))
	case 73:
		return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), 8, xavCfiSrcBits(a, xavI3(ins)))
	case 71, 150:
		off := xavI1(ins)
		if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
			return m
		} else {
			return xavCfmStore(
				m,
				alWrap((1099511627776 + off)),
				8,
				func() any { if (op == 71) { return xavCfiSrcBits(a, xavI2(ins)) }; return xavCfiImmBits(xavI2(ins)) }(),
			)
		}
	case 39, 136, 144, 72, 74, 96, 98, 107, 115, 122, 128, 151:
		w := func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case 39:
				return 1
			case 144:
				return 2
			case 136, 115:
				return 4
			case 72, 74, 96:
				return 8
			case 98, 151:
				return 16
			default:
				return 32
			}
		}()
		return xavCfmStore(m, xavAmirCfiMemKey(st, xavI1(ins), xavI2(ins)), w, -1)
	default:
		return m
	}
}

// True when lea-rip label `lbl` is the exact entry of a user function (`xfn_*` / `xfn:*`, bare or behind an object
// prefix), never a local block label of the current function (xav-amir-code-ref-p) or a runtime routine.
// local
func xavAmirCfiEntryLblP(lbl any, l2b XaiStrIntMap) bool {
	return (stringp(lbl) &&
		(alTruthy(xavAmirUserNsP(lbl, "xfn_")) || alTruthy(xavAmirUserNsP(lbl, "xfn:"))) &&
		(!(alTruthy(xavAmirCodeRefP(lbl, l2b)))))
}

// `(values cfa cfb)` for GPR destination `d` of a load (or the old memory word of xadd / xchg / cmpxchg) of
// `[base+disp]` in state `st` over defaults `a0`/`b0`: the code word `[c+4]` of a guarded closure `c` (W, forged: a
// code address is no value), otherwise the word's F/S bits (xav-amir-cfi-load-bits) unless `fx` proves a fixnum, and a
// guarded closure (G) from a frame word a closure guard marked (memory-map bit 4) that reloads as a value (`dvk`, the
// destination's value kind after the step: a slot left unscanned across a GC call reloads raw).
// local
func xavAmirCfiLoadDst(st XaiAmirSt, a0 int64, b0 int64, d int64, base int64, disp any, fx_2 bool, ext int64, dvk int64) (any, any) {
	cw := alAnd(
		alEqual(disp, 4),
		func() any {
			return alAnd((ext < 0), func() any { return xavCfiHasP(alAt(st, 15), 0, base) })
		},
	)
	bits := (func() any { if (ext < 0) { return 0 }; return ext }() | xavAmirCfiLoadBits(st, base, disp))
	g := ((ext < 0) && (!alTruthy(cw)) && ((bits & 5) == 4) && ((dvk == 1) || (dvk == 3)))
	return xavCfaPut(
		a0,
		d,
		alOr(cw, func() any { return ((!alTruthy(fx_2)) && (!((bits & 1) == 0))) }),
		(!((bits & 2) == 0)),
		nil,
	), xavCfbPut(b0, d, g, cw, nil, nil)
}

// `(values cfa cfb)` after non-call `ins` (state `st` before it; `fxp` and `nvk` the fixnum mask and value kinds after
// the step, `rmask`/`wmask` its GPR read and write masks): every written GPR loses its G/W/E/FL/FD marks and becomes
// forged unless `fxp` proves it a fixnum, and static-derived when it read a static-derived GPR; copies, cmov, loads,
// constants (static-derived when they may be an absolute address, xav-cfi-abs-imm-p), lea-sib (static-derived through
// its base only), rip-relative value loads, static-object and allocation tags and the fuel tick refine that.
func xavAmirCfiRegs(ins []any, prevIns any, st XaiAmirSt, fxp int64, nvk int64, rmask int64, wmask int64, l2b XaiStrIntMap, codeLbls XaiStrSet) any {
	op := alHead(ins)
	a := alAt(st, 14)
	b := alAt(st, 15)
	wm3 := (wmask | (alWrap(alShl(wmask, 16)) | alWrap(alShl(wmask, 32))))
	sdef := func() any { if ((alShr(a, 16) & rmask) == 0) { return 0 }; return wmask }()
	a0 := ((a & (wm3 ^ -1)) | ((wmask & (fxp ^ -1)) | alWrap(alShl(sdef, 16))))
	b0 := (b & ((wm3 | alWrap(alShl((wmask & 4095), 48))) ^ -1))
	d := func() any { if ((op == 76) || (op == 140)) { return xavI2(ins) }; return xavI1(ins) }()
	dfx := alAnd(
		fixnump(d),
		func() any {
			return ((d >= 0) && (d < 16) && (!((fxp & alWrap(alShl(1, d))) == 0)))
		},
	)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		s := xavI2(ins)
		return alValues(xavCfaPut(a0, d, xavCfiHasP(a, 0, s), xavCfiHasP(a, 16, s), xavCfiHasP(a, 32, s)), xavCfbPut(
			b0,
			d,
			xavCfiHasP(b, 0, s),
			xavCfiHasP(b, 16, s),
			xavCfiHasP(b, 32, s),
			xavCfiHasP(b, 48, s),
		))
	case 76:
		s := xavI3(ins)
		return alValues(xavCfaPut(
			a0,
			d,
			alOr(xavCfiHasP(a, 0, d), func() any { return xavCfiHasP(a, 0, s) }),
			alOr(xavCfiHasP(a, 16, d), func() any { return xavCfiHasP(a, 16, s) }),
			alAnd(xavCfiHasP(a, 32, d), func() any { return xavCfiHasP(a, 32, s) }),
		), xavCfbPut(
			b0,
			d,
			alAnd(xavCfiHasP(b, 0, d), func() any { return xavCfiHasP(b, 0, s) }),
			alAnd(xavCfiHasP(b, 16, d), func() any { return xavCfiHasP(b, 16, s) }),
			alAnd(xavCfiHasP(b, 32, d), func() any { return xavCfiHasP(b, 32, s) }),
			alAnd(xavCfiHasP(b, 48, d), func() any { return xavCfiHasP(b, 48, s) }),
		))
	case 2:
		return xavAmirCfiLoadDst(st, a0, b0, d, xavI2(ins), xavI3(ins), dfx, -1, xavVkGet(nvk, d))
	case 44, 187:
		return alValues(xavCfaPut(
			a0,
			d,
			alAnd((!alTruthy(dfx)), func() any { return xavAmirCfiSibForgedP(st, xavI2(ins), xavI3(ins)) }),
			nil,
			nil,
		), b0)
	case 72, 73:
		return xavAmirCfiLoadDst(st, a0, b0, xavI3(ins), xavI1(ins), xavI2(ins), nil, 0, 0)
	case 74:
		return xavAmirCfiLoadDst(st, a0, b0, 0, xavI1(ins), xavI2(ins), nil, xavCfiSrcBits(a, 0), 0)
	case 19:
		bits := xavCfmGet(alAt(st, 16), alAt(st, 0))
		return alValues(xavCfaPut(a0, d, ((!alTruthy(dfx)) && (!((bits & 1) == 0))), (!((bits & 2) == 0)), nil), b0)
	case 70:
		off := xavI2(ins)
		bits := func() any { if (numberp(off) && alTruthy(xavTcValueOffP(off))) { return xavCfmGet(alAt(st, 16), alWrap((1099511627776 + off))) }; return 1 }()
		return alValues(xavCfaPut(a0, d, (!((bits & 1) == 0)), (!((bits & 2) == 0)), nil), xavCfbPut(b0, d, nil, nil, alEqual(off, 328), nil))
	case 4:
		return alValues(xavCfaPut(a0, d, (!((xavCfiImmBits(xavI2(ins)) & 1) == 0)), xavCfiAbsImmP(xavI2(ins)), nil), b0)
	case 148:
		return alValues(xavCfaPut(a0, d, (!alTruthy(dfx)), xavCfiHasP(a, 16, xavI2(ins)), nil), b0)
	case 16:
		return alValues(xavCfaPut(a0, d, (!(alTruthy(xavAmirRripValLblP(xavI2(ins), codeLbls)))), nil, nil), b0)
	case 15:
		return alValues(xavCfaPut(
			a0,
			d,
			true,
			xavAmirStaticObjLblP(xavI2(ins), codeLbls),
			xavAmirCfiEntryLblP(xavI2(ins), l2b),
		), b0)
	case 11, 14:
		return alValues(xavAmirCfiTagA(ins, prevIns, st, a, a0, dfx, codeLbls), xavAmirCfiTickB(ins, b, b0))
	case 12:
		return alValues(a0, xavAmirCfiTickB(ins, b, b0))
	case 24, 27, 163:
		return alValues(func() any { if alEqual(d, xavI2(ins)) { return xavCfaPut(a0, d, nil, nil, nil) }; return a0 }(), b0)
	case 71:
		if alEqual(xavI1(ins), 328) {
			return alValues(a0, ((b & 4294967295) | alWrap(alShl(xavBit(xavI2(ins)), 32))))
		} else {
			return alValues(a0, b0)
		}
	default:
		return alValues(a0, b0)
	}
}

// `cfa` word after `add d, imm` (11) or `lea d, [base+disp]` (14) over default `a0`: the static-object tag right
// after its lea-rip (xav-amir-static-tag-p) is a static value (clean, static-derived), an allocation tag of a fresh
// nursery object is a clean value unless it is the closure tag 4 (AIR never builds a closure inline), and
// `lea d, [s+0]` copies s's F/S/E bits.
// local
func xavAmirCfiTagA(ins []any, prevIns any, st XaiAmirSt, a int64, a0 int64, dfx bool, codeLbls XaiStrSet) int64 {
	op := alHead(ins)
	d := xavI1(ins)
	base := func() any { if (op == 11) { return d }; return xavI2(ins) }()
	k := func() any { if (op == 11) { return xavI2(ins) }; return xavI3(ins) }()
	if (!numberp(k)) {
		return a0
	} else if alTruthy(xavAmirStaticTagP(prevIns, base, k, codeLbls)) {
		return xavCfaPut(a0, d, nil, true, nil)
	} else if ((!((alAt(st, 3) & xavBit(base)) == 0)) && (k >= 1) && (k <= 6)) {
		return xavCfaPut(a0, d, (k == 4), nil, nil)
	} else if ((op == 14) && alEqual(k, 0)) {
		return xavCfaPut(
			a0,
			d,
			alAnd((!alTruthy(dfx)), func() any { return xavCfiHasP(a, 0, base) }),
			xavCfiHasP(a, 16, base),
			xavCfiHasP(a, 32, base),
		)
	} else {
		return a0
	}
}

// `cfb` word after `sub d, imm` (12) over default `b0`: the sandbox fuel tick makes `d` a decremented fuel copy (FD)
// when it held the current fuel (FL, never an earlier decrement: one tick, one subtraction) and `imm` is a positive
// i32.
// local
func xavAmirCfiTickB(ins []any, b int64, b0 int64) int64 {
	d := xavI1(ins)
	k := xavI2(ins)
	if ((alHead(ins) == 12) &&
		numberp(k) &&
		(!f64p(k)) &&
		(k >= 1) &&
		(k <= 2147483647) &&
		alTruthy(xavCfiHasP(b, 32, d))) {
		return xavCfbPut(b0, d, nil, nil, nil, true)
	} else {
		return b0
	}
}

// `(values cfa cfb)` after call `ins` (9 / 59) from state `st`: the caller-saved GPRs (rax, rcx, rdx, rsi, rdi,
// r8..r11) lose every mark and become forged except the return registers (rax, and rdx/rcx/r8 after a user call that
// may return several values), rt_tail_guard_chk passes rax through, and no fuel copy survives (the callee ticks it).
func xavAmirCfiCall(ins []any, st XaiAmirSt) (any, any) {
	a := alAt(st, 14)
	tgt := func() any { if (alHead(ins) == 9) { return xavI1(ins) }; return nil }()
	tgc := alEqual(tgt, "rt_tail_guard_chk")
	wrs := alEqual(tgt, "rt_x64_wr_slow")
	res := (func() any { if (alTruthy(tgc) || alTruthy(wrs) || (xavAmirVecScratchSize(tgt) > 0)) { return 0 }; return 1 }() | func() any {
		if (alTruthy(xavMvUserCallP(tgt)) &&
			(!(alEqual(tgt, "rt_b_funcall"))) &&
			(!(stringp(tgt) && alTruthy(xavStrEndsWithP(tgt, "$f64"))))) {
			return 262
		} else {
			return 0
		}
	}())
	c := func() any {
		if alTruthy(wrs) {
			return 3072
		} else if alTruthy(tgc) {
			return 4038
		} else {
			return 4039
		}
	}()
	c3 := (c | (alWrap(alShl(c, 16)) | alWrap(alShl(c, 32))))
	return ((a & (c3 ^ -1)) | (c & (res ^ -1))), ((alAt(st, 15) & 4294967295) & ((c | alWrap(alShl(c, 16))) ^ -1))
}

// Drop bit 4 (`G`) from every `cfm` word outside the live GC-scanned root window `[ea = -8*(nslots+2), -24]` across a
// call: unscanned frame slots are not updated by a moving GC, so a closure pointer in them may be stale after a call.
// local
func xavCfmCallDropG(m any, framed bool, nslots int64) any {
	if ((m == nil) || alEq(m, alSym("all"))) {
		return m
	} else if ((!alTruthy(framed)) || (nslots <= 0)) {
		return xavCfmDropG(m, mapKeys(m), m)
	} else {
		lo := alWrap((-8 * alWrap((nslots + 2))))
		res := alMapFold(func(acc any, k int64, v int64) any {
			if (((v & 4) == 0) || ((k >= lo) && (k <= -24))) {
				return acc
			} else if (v == 4) {
				return alDel(acc, k)
			} else {
				return alPut(acc, k, (v & 3))
			}
		}, m, m)
		if (alLen(res) == 0) {
			return nil
		} else {
			return res
		}
	}
}

// `(values cfa cfb cfm cfe)` (slots 14..17) after `ins` stepped from `st`, folded into the step's single post-state
// allocation (xav-amir-mk-stf): `sw` packs the GPR read (bits 0..15) and write (bits 16..31) masks of `ins`, and
// `fxp` / `nvk` are the post-step fixnum mask and value kinds (xav-amir-cfi-regs, xav-amir-cfi-call,
// xav-amir-cfi-store-map, xav-amir-cfi-env-step). A call clobbers r10, so no Q copy or WR code word survives it, and
// any guarded-closure bit on an unscanned frame slot is cleared.
func xavAmirCfiWords(ins []any, prevIns any, st XaiAmirSt, sw int64, fxp int64, nvk int64, l2b XaiStrIntMap, codeLbls XaiStrSet) (any, any, any, any) {
	op := alHead(ins)
	if ((op == 9) || (op == 59)) {
		a, b := xavAmirCfiCall(ins, st)
		wrs := ((op == 9) && alEqual(xavI1(ins), "rt_x64_wr_slow"))
		m0 := func() any { if alTruthy(wrs) { return alAt(st, 16) }; return xavCfmCallDropG(alAt(st, 16), xavFlagPm(alAt(st, 2), 1), alAt(st, 1)) }()
		m1 := func() any {
			if ((op == 9) && stringp(xavI1(ins)) && (xavAmirVecScratchSize(xavI1(ins)) > 0)) {
				be := xavFpBaseEa(7, alAt(st, 0), xavFlagPm(alAt(st, 2), 1), alAt(st, 10))
				if numberp(be) {
					return xavCfmStore(m0, be, 16, -1)
				} else {
					return alSym("all")
				}
			} else {
				return m0
			}
		}()
		return a, b, m1, 0
	} else {
		wmask := (alShr(sw, 16) & 65535)
		a, b := func() any { if ((wmask == 0) && (!alTruthy(xavAmirCfiRegsOpP(op)))) { return alValues(alAt(st, 14), alAt(st, 15)) }; return xavAmirCfiRegs(ins, prevIns, st, fxp, nvk, (sw & 65535), wmask, l2b, codeLbls) }()
		return a, b, xavAmirCfiStoreMap(ins, st, alAt(st, 14)), xavAmirCfiEnvStep(ins, st, wmask, b)
	}
}

// True when xav-amir-cfi-regs gives opcode `op` its own transfer arm; any other instruction that writes no GPR leaves
// the `cfa` and `cfb` words unchanged, so xav-amir-cfi-words skips the call for it.
// local
func xavAmirCfiRegsOpP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 76, 2, 44, 187, 72, 73, 74, 19, 70, 4, 148, 16, 15, 11, 14, 12, 24, 27, 163, 71:
		return true
	default:
		return nil
	}
}

// True when GPR `s` holds the value of r10 in environment word `e` (r10 itself or a Q copy).
// local
func xavCfeR10P(e int64, s any) bool {
	return (alTruthy(fixnump(s)) && (s >= 0) && (s < 16) && ((s == 10) || (!((e & xavBitm(s)) == 0))))
}

// Environment word (slot 17) after non-call `ins` from `st` (`wmask` its GPR write mask, `nb` the post-step `cfb`):
// a write that may change r10 empties Q and WR (`mov r10, s` / `lea r10, [s+0]` of a register outside Q restarts Q
// as {s}; a copy from r10 or a Q register, or a cmov between two of them, keeps r10's value); a copy of r10 or a Q
// register joins Q, any other write leaves it; a copy keeps the WR mark of its source, a cmov only when both sides
// carry it, and `mov d, [c+4]` of a guarded closure `c` (a W code word, xav-amir-cfi-load-dst) is WR when `c` is
// r10 or in Q. WR stays a subset of the post-step W marks, and EN survives only while r10 keeps its value.
func xavAmirCfiEnvStep(ins []any, st XaiAmirSt, wmask int64, nb int64) int64 {
	ew := alAt(st, 17)
	if (wmask == 0) {
		if ((ew < 4294967296) || ((xavGprWriteSuperset(ins) & 1024) == 0)) {
			return ew
		} else {
			return (ew & 4294967295)
		}
	} else {
		op := alHead(ins)
		en := (ew & 4294967296)
		e := (ew & 65535)
		wr := (alShr(ew, 16) & 65535)
		cp := ((op == 1) || ((op == 14) && alEqual(xavI3(ins), 0)))
		d := func() any {
			if alTruthy(cp) {
				return xavI1(ins)
			} else if (op == 76) {
				return xavI2(ins)
			} else if (op == 2) {
				return xavI1(ins)
			} else {
				return -1
			}
		}()
		s := func() any {
			if alTruthy(cp) {
				return xavI2(ins)
			} else if (op == 76) {
				return xavI3(ins)
			} else if (op == 2) {
				return xavI2(ins)
			} else {
				return -1
			}
		}()
		sR10 := xavCfeR10P(e, s)
		keep := ((wmask ^ -1) & 65535)
		e1 := (e & keep)
		wr1 := (wr & keep)
		if (!((wmask & 1024) == 0)) {
			if ((alTruthy(cp) || (op == 76)) && alEqual(d, 10) && alTruthy(sR10)) {
				return (ew & (4294967296 | (65535 | (nb & 4294901760))))
			} else if (alTruthy(cp) && alEqual(d, 10) && alTruthy(fixnump(s)) && (s >= 0) && (s < 16)) {
				return xavBitm(s)
			} else {
				return 0
			}
		} else if (alTruthy(cp) && alTruthy(fixnump(d)) && (d >= 0) && (d < 16)) {
			return (en | (func() any { if alTruthy(sR10) { return (e1 | xavBitm(d)) }; return e1 }() | alWrap(alShl(((wr1 | func() any { if (alTruthy(fixnump(s)) && (s >= 0) && (s < 16) && (!((wr & xavBitm(s)) == 0))) { return xavBitm(d) }; return 0 }()) & alShr(nb, 16)), 16))))
		} else if ((op == 76) && alTruthy(fixnump(d)) && (d >= 0) && (d < 16)) {
			return (en | (func() any { if (alTruthy(sR10) && (!((e & xavBitm(d)) == 0))) { return (e1 | xavBitm(d)) }; return e1 }() | alWrap(alShl(((wr1 | func() any {
				if (alTruthy(fixnump(s)) &&
					(s >= 0) &&
					(s < 16) &&
					(!((wr & xavBitm(s)) == 0)) &&
					(!((wr & xavBitm(d)) == 0))) {
					return xavBitm(d)
				} else {
					return 0
				}
			}()) & alShr(nb, 16)), 16))))
		} else if ((op == 2) &&
			alEqual(xavI3(ins), 4) &&
			alTruthy(sR10) &&
			alTruthy(fixnump(d)) &&
			(d >= 0) &&
			(d < 16)) {
			return (en | (e1 | alWrap(alShl(((wr1 | xavBitm(d)) & alShr(nb, 16)), 16))))
		} else {
			return (en | (e1 | alWrap(alShl((wr1 & alShr(nb, 16)), 16))))
		}
	}
}

// Indirect transfer check of target GPR `tr` (`what` names the transfer) under `cfa`/`cfb`/`cfe` words `a`/`b`/`e`:
// "" when it holds the exact address of a user function entry, or the code word of a guarded closure that is
// bit-identical to r10 (WR: the callee reads its captured values from the closure in r10, so the environment must be
// the very closure the code word came from, not another guarded closure) while r10 is a guarded closure; else why not.
// local
func xavAmirCfiTgtErr(tr int64, a int64, b int64, e int64, what string) string {
	if alTruthy(xavCfiHasP(a, 32, tr)) {
		return ""
	} else if (alTruthy(xavCfiHasP(b, 16, tr)) &&
		alTruthy(xavCfiHasP(b, 0, 10)) &&
		alTruthy(xavCfiHasP(e, 16, tr))) {
		return ""
	} else if (alTruthy(xavCfiHasP(b, 16, tr)) && alTruthy(xavCfiHasP(b, 0, 10))) {
		return alCat(what, " through ", xavRegName(tr), " with the code word of a guarded closure other than the closure", " environment r10 (mixed closure code word and environment)")
	} else if alTruthy(xavCfiHasP(b, 16, tr)) {
		return alCat(what, " through ", xavRegName(tr), " with a closure environment r10 that is not a guarded closure")
	} else {
		return alCat("unverified ", what, " target ", xavRegName(tr), ": not the code word of a tag-4-guarded closure nor a function entry address")
	}
}

// rt_b_funcall / rt_b_apply check: "" unless the staged argv[0] (the closure, a counted frame word at the frame
// pointer in rsi, verified by xav-amir-staged-window-err) may be forged.
// local
func xavAmirCfiArgv0Err(st XaiAmirSt, tgt string) string {
	fpm := alAt(st, 10)
	be := func() any { if (alLen(fpm) == 0) { return nil }; return alMapGetOr(fpm, 6, nil) }()
	if (!(alTruthy(xavAmirStagedCntPosP(st, 7)))) {
		return ""
	} else if (!numberp(be)) {
		return alCat("closure dispatcher ", tgt, " argv[0] is not a tracked frame word")
	} else if (!((xavCfmGet(alAt(st, 16), be) & 1) == 0)) {
		return alCat("closure dispatcher ", tgt, " called with a forged closure in argv[0]")
	} else {
		return ""
	}
}

// CFI sink kind of a direct transfer target `tgt`, one length dispatch instead of a chain of string compares: 1
// rt_tail_guard, 2 rt_call_clo / rt_call_clo_vec, 3 rt_alloc_clo, 4 rt_b_funcall / rt_b_apply, 5 a runtime routine
// calling the closure in rdi, 6 one calling the closures in rdi and rsi (xav-amir-rt-clo-arg-mask), 7 rt_f16_widen_v
// (needs half selector + cfm taint), 8 rt_f16_narrow_v / rt_fma_soft_v* (needs cfm taint), 0 anything else.
func xavAmirCfiRtKind(tgt any) int64 {
	if (!(stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_")))) {
		return 0
	} else {
		__xar_case_k := alLen(tgt)
		switch __xar_case_k {
		case 9:
			if alEqual(tgt, "rt_b_pmap") {
				return 5
			} else {
				return 0
			}
		case 10:
			if alEqual(tgt, "rt_b_apply") {
				return 4
			} else if alEqual(tgt, "rt_b_spawn") {
				return 5
			} else if alEqual(tgt, "rt_b_pfold") {
				return 6
			} else {
				return 0
			}
		case 11:
			if alEqual(tgt, "rt_call_clo") {
				return 2
			} else if alEqual(tgt, "rt_b_xa_try") {
				return 5
			} else if alEqual(tgt, "rt_acr_pmap") {
				return 5
			} else if alEqual(tgt, "rt_b_future") {
				return 5
			} else {
				return 0
			}
		case 12:
			if alEqual(tgt, "rt_alloc_clo") {
				return 3
			} else if alEqual(tgt, "rt_b_funcall") {
				return 4
			} else if alEqual(tgt, "rt_acr_spawn") {
				return 5
			} else if alEqual(tgt, "rt_acr_pfold") {
				return 6
			} else {
				return 0
			}
		case 13:
			if alEqual(tgt, "rt_tail_guard") {
				return 1
			} else if alEqual(tgt, "rt_b_map_fold") {
				return 5
			} else if alEqual(tgt, "rt_b_pmap_vec") {
				return 5
			} else if alEqual(tgt, "rt_acr_future") {
				return 5
			} else {
				return 0
			}
		case 14:
			if alEqual(tgt, "rt_f16_widen_v") {
				return 7
			} else {
				return 0
			}
		case 15:
			if alEqual(tgt, "rt_call_clo_vec") {
				return 2
			} else if alEqual(tgt, "rt_acr_pmap_vec") {
				return 5
			} else if alEqual(tgt, "rt_f16_narrow_v") {
				return 8
			} else {
				return 0
			}
		case 17:
			if (alEqual(tgt, "rt_fma_soft_v2f64") || alEqual(tgt, "rt_fma_soft_v4f32")) {
				return 8
			} else {
				return 0
			}
		default:
			return 0
		}
	}
}

// CFI and fuel sink check of `ins` in state `st` (before it; `jtbl-last` marks a verified jump-table dispatch): every
// indirect call or jump (call-r, jmp-r, rt_tail_guard's r11) goes to a guarded closure's code word or a function
// entry, the closure dispatchers get an unforged closure (rt_call_clo* in rdi, rt_b_funcall / rt_b_apply in argv[0],
// the closure arguments of xav-amir-rt-clo-arg-mask), rt_alloc_clo gets a function entry, and gs:[328] only ever
// receives the current fuel minus a positive immediate.
func xavAmirCfiSinkErr(ins []any, st XaiAmirSt, jtblLast bool) string {
	op := alHead(ins)
	a := alAt(st, 14)
	b := alAt(st, 15)
	if ((op == 59) || (op == 60)) {
		if ((op == 60) && alTruthy(jtblLast)) {
			return ""
		} else {
			return xavAmirCfiTgtErr(
				xavI1(ins),
				a,
				b,
				alAt(st, 17),
				func() any { if (op == 59) { return "call-r" }; return "jmp-r" }(),
			)
		}
	} else if ((op == 71) && alEqual(xavI1(ins), 328)) {
		if alTruthy(xavCfiHasP(b, 48, xavI2(ins))) {
			return ""
		} else {
			return "sandbox fuel gs:[328] written with a value that is not the current fuel minus a positive immediate"
		}
	} else if (!((op == 5) || (op == 6) || (op == 7) || (op == 8) || (op == 9))) {
		return ""
	} else {
		tgt := func() any { if ((op == 5) || (op == 6)) { return xavI2(ins) }; return xavI1(ins) }()
		k := xavAmirCfiRtKind(tgt)
		__xar_case_k := k
		switch __xar_case_k {
		case 0, 7, 8:
			return ""
		case 1:
			return xavAmirCfiTgtErr(11, a, b, alAt(st, 17), "rt_tail_guard")
		case 2:
			if alTruthy(xavAmirCfiEligP(st, 7)) {
				return ""
			} else {
				return alCat("closure dispatcher ", tgt, " called with a forged closure value in rdi")
			}
		case 3:
			if alTruthy(xavCfiHasP(a, 32, 7)) {
				return ""
			} else {
				return "rt_alloc_clo code pointer rdi is not the address of a user function entry"
			}
		case 4:
			return xavAmirCfiArgv0Err(st, tgt)
		default:
			if (!(alTruthy(xavAmirCfiEligP(st, 7)))) {
				return alCat("runtime routine ", tgt, " called with a forged closure value in rdi")
			} else if ((k == 6) && (!(alTruthy(xavAmirCfiEligP(st, 6))))) {
				return alCat("runtime routine ", tgt, " called with a forged closure value in rsi")
			} else {
				return ""
			}
		}
	}
}

// Successor entered when the closure tag test ending block `[s, e)` (last instruction `i0`) matched (ZF=1: the
// fallthrough of `ne`, the local target of `e`), or -1.
// local
func xavAmirCloMatchBlk(i0 []any, l2b XaiStrIntMap, fallBlk int64) int64 {
	tgt := xavI2(i0)
	tk := xavLblKey(tgt)
	tb := func() any { if alHas(l2b, tk) { return alGet(l2b, tk) }; return -1 }()
	if (!((alHead(i0) == 5) || (alHead(i0) == 6))) {
		return -1
	} else if (alEqual(xavI1(i0), "ne") &&
		(alTruthy(xavTrapLabelP(tgt)) || ((tb >= 0) && (!(tb == fallBlk))))) {
		return fallBlk
	} else if (alEqual(xavI1(i0), "e") && (tb >= 0) && (!(tb == fallBlk))) {
		return tb
	} else {
		return -1
	}
}

// True when the last write to GPR `c` in `imap[s..i)` is a constant whose low 3 bits are not the closure tag 4 (so a
// tag-4 test of it never matches), scanning back with the fail-closed write superset.
// local
func xavAmirCloConstP(imap XaiInstVec, s int64, i int64, c int64) bool {
	if (i < s) {
		return nil
	} else {
		ins := alAt(imap, i)
		if ((xavGprWriteSuperset(ins) & xavBit(c)) == 0) {
			return xavAmirCloConstP(imap, s, alWrap((i - 1)), c)
		} else if ((alHead(ins) == 4) && alEqual(xavI1(ins), c) && numberp(xavI2(ins)) && (!f64p(xavI2(ins)))) {
			return (!(alEqual(alMod(xavI2(ins), 8), 4)))
		} else {
			return nil
		}
	}
}

// Closure tag guard ending block `[s, e)` (`eq0` / `slots0` the copy partition and rbp-slot equalities at its entry,
// xav-amir-copy-eq): nil, or `(blk reg mask base disp drop eq-slots)` for the successor `blk` entered when the low 3 bits
// matched the tag 4. Register forms `(14 t c -4) (13 t 7) (5|6 cc L)` and `(1 t c) (31 t 7) (10 t 4) (5|6 cc L)` test c
// (`reg`; `mask` the GPRs and `eq-slots` the rbp frame slots then bit-identical to it); `(2 t base disp) (31 t 7)
// (10 t 4) (5|6 cc L)` and `(3 base disp t) (31 t 7) (10 t 4) (5|6 cc L)` test a frame word (`reg` -1); `drop` is t when
// c is a block-local constant whose low bits are not 4, so the matching edge is never taken.
func xavAmirCloGuardInfo(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, eq0 any, slots0 XaiIntIntMap) any {
	if (alWrap((e - s)) < 3) {
		return nil
	} else {
		i0 := alAt(imap, alWrap((e - 1)))
		i1 := alAt(imap, alWrap((e - 2)))
		i2 := alAt(imap, alWrap((e - 3)))
		i3 := func() any { if (alWrap((e - 4)) >= s) { return alAt(imap, alWrap((e - 4))) }; return []any{-1} }()
		leaP := alAnd(
			(alHead(i2) == 14),
			func() any {
				return alAnd(
					alEqual(xavI3(i2), -4),
					func() any {
						return alAnd(
							(alHead(i1) == 13),
							func() any {
								return alAnd(
									alEqual(xavI2(i1), 7),
									func() any {
										return alAnd(
											alEqual(xavI1(i1), xavI1(i2)),
											func() any {
												return alAnd(fixnump(xavI2(i2)), func() any { return (!(alEqual(xavI1(i2), xavI2(i2)))) })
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
		andP := alAnd(
			(!alTruthy(leaP)),
			func() any {
				return alAnd(
					(alHead(i1) == 10),
					func() any {
						return alAnd(
							alEqual(xavI2(i1), 4),
							func() any {
								return alAnd(
									(alHead(i2) == 31),
									func() any {
										return alAnd(
											alEqual(xavI2(i2), 7),
											func() any {
												return alAnd(
													alEqual(xavI1(i1), xavI1(i2)),
													func() any {
														return alAnd(
															((alHead(i3) == 1) || (alHead(i3) == 2)),
															func() any {
																return alAnd(
																	alEqual(xavI1(i3), xavI1(i2)),
																	func() any {
																		return alAnd(fixnump(xavI2(i3)), func() any { return (!(alEqual(xavI1(i3), xavI2(i3)))) })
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
		stP := alAnd(
			(!alTruthy(leaP)),
			func() any {
				return alAnd(
					(!alTruthy(andP)),
					func() any {
						return alAnd(
							(alHead(i1) == 10),
							func() any {
								return alAnd(
									alEqual(xavI2(i1), 4),
									func() any {
										return alAnd(
											(alHead(i2) == 31),
											func() any {
												return alAnd(
													alEqual(xavI2(i2), 7),
													func() any {
														return alAnd(
															alEqual(xavI1(i1), xavI1(i2)),
															func() any {
																return alAnd(
																	(alHead(i3) == 3),
																	func() any {
																		return alAnd(
																			alEqual(xavI3(i3), xavI1(i2)),
																			func() any {
																				return alAnd(
																					fixnump(xavI1(i3)),
																					func() any {
																						return alAnd(
																							(!(alEqual(xavI1(i3), xavI3(i3)))),
																							func() any {
																								return func() any {
																									tr := xavI3(i3)
																									return alAnd(
																										fixnump(tr),
																										func() any {
																											return ((tr >= 0) && (tr < 16) && (!(tr == 4)) && (!(tr == 5)) && (!(tr == 12)) && (!(tr == 13)))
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
		blk := func() any { if (alTruthy(leaP) || alTruthy(andP) || alTruthy(stP)) { return xavAmirCloMatchBlk(i0, l2b, fallBlk) }; return -1 }()
		if (blk < 0) {
			return nil
		} else if (alTruthy(andP) && (alHead(i3) == 2)) {
			return []any{blk, -1, 0, xavI2(i3), xavI3(i3), nil, nil}
		} else if alTruthy(stP) {
			return []any{
				blk,
				-1,
				0,
				xavI1(i3),
				xavI2(i3),
				xavAmirCloConstP(imap, s, alWrap((e - 5)), xavI3(i3)),
				nil,
			}
		} else {
			c := xavI2(func() any { if alTruthy(leaP) { return i2 }; return i3 }())
			lim := alWrap((e - func() any { if alTruthy(leaP) { return 3 }; return 4 }()))
			vids, slots1 := xavSlotEqSim(imap, s, alWrap((e - 1)), eq0, slots0)
			v := alMapGetOr(vids, c, c)
			gm := (xavVidMatchMaskLoop(vids, v, v, 0, 0) & 53199)
			return []any{
				blk,
				c,
				gm,
				0,
				0,
				xavAmirCloConstP(imap, s, alWrap((lim - 1)), c),
				xavSlotEqMatchList(slots1, (gm | xavBit(c))),
			}
		}
	}
}

// Mark every eligible rbp frame slot in `disps` (proven bit-identical to the guarded register) with bit 4 (`G`) in `m`.
// local
func xavAmirMarkEqSlots(st XaiAmirSt, disps XaiIntList, m any) any {
	if (disps == nil) {
		return m
	} else {
		disp := alHead(disps)
		if alTruthy(xavAmirCfiSlotEligP(st, 5, disp)) {
			k := xavAmirCfiMemKey(st, 5, disp)
			return xavAmirMarkEqSlots(
				st,
				alTail(disps),
				func() any { if numberp(k) { return xavCfmPut(m, k, (xavCfmGet(m, k) | 4)) }; return m }(),
			)
		} else {
			return xavAmirMarkEqSlots(st, alTail(disps), m)
		}
	}
}

// True when the aligned frame word at `[base+disp]` of state `st` may hold a real closure: an unforged memory-map
// word holding a tagged value (no raw, uninitialized, allocation or call-clobbered slot tag) in a framed function.
// local
func xavAmirCfiSlotEligP(st XaiAmirSt, base int64, disp any) bool {
	framed := xavFlagPm(alAt(st, 2), 1)
	be := xavFpBaseEa(base, alAt(st, 0), framed, alAt(st, 10))
	return (alTruthy(framed) &&
		numberp(be) &&
		numberp(disp) &&
		(disp >= -1000000000) &&
		(disp <= 1000000000) &&
		alTruthy(func() any {
			ea := alWrap((be + disp))
			tag := xavRsGet(alAt(st, 6), alWrap((ea + 8)))
			return (((ea & 7) == 0) &&
				(alWrap((ea + 8)) <= -16) &&
				((xavCfmGet(alAt(st, 16), ea) & 5) == 0) &&
				((tag == nil) || alEq(tag, alSym("nfx")) || alEq(tag, alSym("nfx-nil"))))
		}()))
}

// Apply closure guard `gi` (xav-amir-clo-guard-info) to `edges`: the matching edge into `(car gi)` is dropped when it is
// never taken, otherwise a closure-eligible guarded register, its register copies, and its bit-identical eligible rbp
// frame slots become guarded closures (G), and a guarded eligible frame word is marked guarded (memory-map bit 4).
func xavAmirMarkCloEdges(edges XaiEdgeList, gi any, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		ed := alHead(edges)
		st := alTail(ed)
		c := nth(1, gi)
		if (!(alHead(ed) == alHead(gi))) {
			return xavAmirMarkCloEdges(alTail(edges), gi, alCons(ed, acc))
		} else if alTruthy(nth(5, gi)) {
			return xavAmirMarkCloEdges(alTail(edges), gi, acc)
		} else if ((c >= 0) && alTruthy(xavAmirCfiEligP(st, c))) {
			gm := (nth(2, gi) | xavBit(c))
			q := func() any { if ((gm & 1024) == 0) { return 0 }; return (gm & (1024 ^ 65535)) }()
			m2 := xavAmirMarkEqSlots(st, nth(6, gi), alAt(st, 16))
			return xavAmirMarkCloEdges(
				alTail(edges),
				gi,
				alCons(alCons(alHead(ed), xavAmirStCfie(st, alAt(st, 14), (alAt(st, 15) | gm), m2, (alAt(st, 17) | q))), acc),
			)
		} else if ((c < 0) && alTruthy(xavAmirCfiSlotEligP(st, nth(3, gi), nth(4, gi)))) {
			k := xavAmirCfiMemKey(st, nth(3, gi), nth(4, gi))
			return xavAmirMarkCloEdges(
				alTail(edges),
				gi,
				alCons(alCons(alHead(ed), xavAmirStCfi(
					st,
					alAt(st, 14),
					alAt(st, 15),
					xavCfmPut(alAt(st, 16), k, (xavCfmGet(alAt(st, 16), k) | 4)),
				)), acc),
			)
		} else {
			return xavAmirMarkCloEdges(alTail(edges), gi, alCons(ed, acc))
		}
	}
}

// True when the user function `lbl` of this dump reads r10 on entry (its live-on-entry mask, rt-tbls slot 7, computed
// by xav-amir-compute-interproc): a closure body that takes its captured values from the closure in r10. A function of
// another unit is verified there, against the same rule for its own callers.
// local
func xavAmirEnvReaderP(lbl any, rtTbls any) bool {
	amap := xavRtTbl(rtTbls, 7, nil)
	return (stringp(lbl) && (!(amap == nil)) && alHas(amap, lbl) && (!((alGet(amap, lbl) & 1024) == 0)))
}

// Label that the same-block `lea-rip` feeding GPR `r` at `imap[i]` (scanning back at most `rem` instructions through
// `mov` and `lea r, [s+0]` copies) materialized, or nil when a label, call, other write or the scan limit comes first.
// local
func xavAmirLripSrc(imap XaiInstVec, i int64, r int64, rem int64) any {
	if ((i < 0) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 0) || (op == 9) || (op == 59)) {
			return nil
		} else if ((xavGprWriteSuperset(ins) & xavBit(r)) == 0) {
			return xavAmirLripSrc(imap, alWrap((i - 1)), r, alWrap((rem - 1)))
		} else if ((op == 15) && alEqual(xavI1(ins), r) && stringp(xavI2(ins))) {
			return xavI2(ins)
		} else if ((op == 1) && alEqual(xavI1(ins), r) && alTruthy(fixnump(xavI2(ins)))) {
			return xavAmirLripSrc(imap, alWrap((i - 1)), xavI2(ins), alWrap((rem - 1)))
		} else if ((op == 14) &&
			alEqual(xavI1(ins), r) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alEqual(xavI3(ins), 0)) {
			return xavAmirLripSrc(imap, alWrap((i - 1)), xavI2(ins), alWrap((rem - 1)))
		} else {
			return nil
		}
	}
}

// Immediate last stored into GPR `r` before `imap[i]` within the same straight-line block, following plain `mov` and
// `lea r, [s+0]` copies up to `rem` instructions back, or nil when a label, call, other write, or the limit comes first.
// local
func xavAmirConstCopySrc(imap XaiInstVec, i int64, r int64, rem int64) any {
	if ((i < 0) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 0) || (op == 9) || (op == 59)) {
			return nil
		} else if ((xavGprWriteSuperset(ins) & xavBit(r)) == 0) {
			return xavAmirConstCopySrc(imap, alWrap((i - 1)), r, alWrap((rem - 1)))
		} else if ((op == 4) && alEqual(xavI1(ins), r) && alTruthy(fixnump(xavI2(ins)))) {
			return xavI2(ins)
		} else if (((op == 24) || (op == 27) || (op == 163)) && alEqual(xavI1(ins), r) && alEqual(xavI2(ins), r)) {
			return 0
		} else if ((op == 1) && alEqual(xavI1(ins), r) && alTruthy(fixnump(xavI2(ins)))) {
			return xavAmirConstCopySrc(imap, alWrap((i - 1)), xavI2(ins), alWrap((rem - 1)))
		} else if ((op == 14) &&
			alEqual(xavI1(ins), r) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alEqual(xavI3(ins), 0)) {
			return xavAmirConstCopySrc(imap, alWrap((i - 1)), xavI2(ins), alWrap((rem - 1)))
		} else {
			return nil
		}
	}
}

// True when `rt_f16_widen_v`'s `half` selector in `rsi` (reg 6) is proven in `{0, 1}` via a same-block constant/copy
// or an active unsigned upper bound `<= 2`, bounding `[buf + (half << 3) .. +8)` inside the 16-byte scratch buffer.
// local
func xavAmirHalfOkP(st XaiAmirSt, imap XaiInstVec, idx int64) bool {
	h := xavAmirConstCopySrc(imap, alWrap((idx - 1)), 6, 64)
	return ((alTruthy(fixnump(h)) && ((h == 0) || (h == 1))) ||
		((!((alAt(st, 12) & 64) == 0)) && (alGet(alAt(st, 11), 6) <= 2)))
}

// Closure-environment check of transfer `ins` at `idx` of function `fn-name` in state `st`: a user function that reads
// r10 on entry (xav-amir-env-reader-p) takes its captured values from the closure in r10, which holds them only when it
// is the closure the body was allocated for, the one whose code word an indirect closure transfer jumps through
// (xav-amir-cfi-tgt-err). Any other entry is refused: a direct call or jump naming the reader, and an indirect
// transfer through an exact entry address (E, resolved to its same-block lea-rip by xav-amir-lrip-src, unresolved
// while the dump has a reader: fail closed), except a self transfer whose r10 is still its entry closure (EN).
// Also verifies that `rt_f16_widen_v`'s `half` selector in `rsi` is proven in `{0, 1}`.
func xavAmirCfiEnvErr(ins []any, st XaiAmirSt, imap XaiInstVec, rtTbls any, idx int64, fnName string) string {
	op := alHead(ins)
	tgt := func() any {
		if ((op == 7) || (op == 8) || (op == 9)) {
			return xavI1(ins)
		} else if ((op == 5) || (op == 6)) {
			return xavI2(ins)
		} else {
			return nil
		}
	}()
	ireg := func() any {
		if ((op == 59) || (op == 60)) {
			return xavI1(ins)
		} else if alEqual(tgt, "rt_tail_guard") {
			return 11
		} else {
			return -1
		}
	}()
	lbl := func() any {
		if (stringp(tgt) && (!(alTruthy(stringEqAt(tgt, 0, "rt_"))))) {
			return tgt
		} else if (alTruthy(fixnump(ireg)) &&
			(ireg >= 0) &&
			alTruthy(xavCfiHasP(alAt(st, 14), 32, ireg)) &&
			(alLen(xavRtTbl(rtTbls, 12, map[any]any{})) > 0)) {
			l := xavAmirLripSrc(imap, alWrap((idx - 1)), ireg, 24)
			if (l == nil) {
				return alSym("unknown")
			} else {
				return l
			}
		} else {
			return nil
		}
	}()
	if alEqual(tgt, "rt_f16_widen_v") {
		if alTruthy(xavAmirHalfOkP(st, imap, idx)) {
			return ""
		} else {
			return "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
		}
	} else if (!(alEq(lbl, alSym("unknown")) || (stringp(lbl) && alTruthy(xavAmirEnvReaderP(lbl, rtTbls))))) {
		return ""
	} else if (alEqual(lbl, fnName) && alTruthy(xavCfeEnP(alAt(st, 17)))) {
		return ""
	} else {
		return alCat("function ", func() any { if stringp(lbl) { return lbl }; return "<indirect entry>" }(), " reads r10 as its closure environment but is entered ", xavAmirEnvEntryWhy(st, alEqual(lbl, fnName)))
	}
}

// Why state `st` may not enter a function that reads r10 on entry (xav-amir-cfi-env-err; `self-p` a self transfer,
// the edge back into its entry block included): the existing guard and static-record reasons first, then the
// identity reason (another closure, even a guarded one, may hold fewer captured slots than the body reads).
// local
func xavAmirEnvEntryWhy(st XaiAmirSt, selfP bool) string {
	if (!(alTruthy(xavCfiHasP(alAt(st, 15), 0, 10)))) {
		return "with an r10 that is not a guarded closure"
	} else if alTruthy(xavCfiHasP(alAt(st, 14), 16, 10)) {
		return "with a static closure record in r10 (no captured slots)"
	} else if alTruthy(selfP) {
		return "again with an r10 other than its unmodified entry closure"
	} else {
		return "directly, not through the code word of its own closure (another closure may hold fewer captured slots)"
	}
}

// Immediate the last same-block write of GPR `r` before `imap[i]` stored (`mov r, imm`, or a zeroing `xor` / `sub r,
// r`; scanning back at most `rem` instructions), or nil when a label, call, any other write or the limit comes first.
// local
func xavAmirConstSrc(imap XaiInstVec, i int64, r int64, rem int64) any {
	if ((i < 0) || (rem < 0)) {
		return nil
	} else {
		ins := alAt(imap, i)
		op := alHead(ins)
		if ((op == 0) || (op == 9) || (op == 59)) {
			return nil
		} else if ((xavGprWriteSuperset(ins) & xavBit(r)) == 0) {
			return xavAmirConstSrc(imap, alWrap((i - 1)), r, alWrap((rem - 1)))
		} else if ((op == 4) && alEqual(xavI1(ins), r) && alTruthy(fixnump(xavI2(ins)))) {
			return xavI2(ins)
		} else if (((op == 24) || (op == 27) || (op == 163)) && alEqual(xavI1(ins), r) && alEqual(xavI2(ins), r)) {
			return 0
		} else {
			return nil
		}
	}
}

// Number of SysV argument registers (rdi, rsi, rdx, rcx, r8, r9 in order) up to the last one GPR mask `m` holds: the
// arity a closure body with live-on-entry mask `m` must declare.
func xavAmirArityNeed(m int64) int64 {
	if (!((m & 512) == 0)) {
		return 6
	} else if (!((m & 256) == 0)) {
		return 5
	} else if (!((m & 2) == 0)) {
		return 4
	} else if (!((m & 4) == 0)) {
		return 3
	} else if (!((m & 64) == 0)) {
		return 2
	} else if (!((m & 128) == 0)) {
		return 1
	} else {
		return 0
	}
}

// Capture-count and arity check of a transfer to rt_alloc_clo at `idx` of `imap` from state `st`: the closure body it
// allocates for (the same-block lea-rip of rdi, xav-amir-lrip-src) reads `k` captured slots of its environment (rt-tbls
// slot 12, xav-amir-env-extents; 0 when it reads none), so `nenv` in rdx must be a same-block constant of at least `k`
// (xav-amir-const-src); and it reads the argument registers of its live-on-entry mask (rt-tbls slot 7), so the arity
// in rsi must be a same-block constant covering them (a negative one never passes an arity guard): a guarded closure
// call trusts the arity word for the registers it passes (xav-amir-clo-arity-mask). An rdi that is no exact entry
// address is xav-amir-cfi-sink-err's to refuse; an unresolved one, an unbounded extent and a body the dump does not
// define (but in Tier A another unit's export) fail closed.
// local
func xavAmirAllocCloErr(st XaiAmirSt, imap XaiInstVec, idx int64, rtTbls any) string {
	if (!(alTruthy(xavCfiHasP(alAt(st, 14), 32, 7)))) {
		return ""
	} else {
		lbl := xavAmirLripSrc(imap, alWrap((idx - 1)), 7, 64)
		ext := xavRtTbl(rtTbls, 12, map[any]any{})
		amap := xavRtTbl(rtTbls, 7, map[any]any{})
		k := func() any {
			if (!stringp(lbl)) {
				return 0
			} else if alHas(ext, lbl) {
				return alGet(ext, lbl)
			} else {
				return 0
			}
		}()
		need := func() any { if (stringp(lbl) && alHas(amap, lbl)) { return xavAmirArityNeed(alGet(amap, lbl)) }; return 0 }()
		arity := func() any { if (need > 0) { return xavAmirConstSrc(imap, alWrap((idx - 1)), 6, 64) }; return 0 }()
		nenv := func() any { if (k > 0) { return xavAmirConstSrc(imap, alWrap((idx - 1)), 2, 64) }; return 0 }()
		if (!stringp(lbl)) {
			return "rt_alloc_clo code pointer rdi is not a same-block lea-rip of a function entry"
		} else if ((!(alHas(amap, lbl))) &&
			(alTruthy(xavRtStrictUnprivP(rtTbls)) || alTruthy(xavAmirFnSameUnitP(lbl)))) {
			return alCat("rt_alloc_clo of ", lbl, ", a closure body this dump does not define (its captured slots are unknown)")
		} else if ((need > 0) && ((!alTruthy(fixnump(arity))) || ((arity >= 0) && (arity < need)))) {
			return alCat("rt_alloc_clo of ", lbl, " declares arity ", func() any { if alTruthy(fixnump(arity)) { return alStr(arity) }; return "<no same-block constant>" }(), " in rsi, but its body reads ", alStr(need), " argument registers")
		} else if (k == 0) {
			return ""
		} else if (k >= xavEnvUnbounded()) {
			return alCat("rt_alloc_clo of ", lbl, ", whose closure environment escapes or is read at an unknown offset")
		} else if (!alTruthy(fixnump(nenv))) {
			return alCat("rt_alloc_clo of ", lbl, " (its body reads ", alStr(k), " captured slots) with no same-block constant nenv in rdx")
		} else if (nenv < k) {
			return alCat("rt_alloc_clo of ", lbl, " allocates ", alStr(nenv), " captured slots, but its body reads ", alStr(k))
		} else {
			return ""
		}
	}
}

// True when local label `lbl` of `imap` starts a block whose first instruction calls or jumps to rt_sandbox_fuel_err:
// the cold fuel-exhaustion stub of a framed loop-header tick (xa-be-x64-emit-sb-fuel-loop).
// local
func xavAmirFuelStubP(imap XaiInstVec, lbl any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := alAt(imap, i)
		return ((alHead(ins) == 0) && alEqual(xavLblKey(xavI1(ins)), xavLblKey(lbl)))
	}()) {
		j := xavAmirSkipLblIdx(imap, alWrap((i + 1)), n)
		return ((j < n) &&
			alTruthy(func() any {
				nx := alAt(imap, j)
				return (((alHead(nx) == 9) || (alHead(nx) == 7)) && alEqual(xavI1(nx), "rt_sandbox_fuel_err"))
			}()))
	} else {
		return xavAmirFuelStubP(imap, lbl, alWrap((i + 1)), n)
	}
}

// First index at or after `i` (below `n`) of `imap` that is no label pseudo-instruction.
// local
func xavAmirSkipLblIdx(imap XaiInstVec, i int64, n int64) int64 {
	if ((i < n) && (alHead(alAt(imap, i)) == 0)) {
		return xavAmirSkipLblIdx(imap, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Fuel tick shape check of the fuel store `ins` = `(71 328 r)` at `idx`: "" when the instruction before it is the
// `sub r, imm` that produced r (its flags reach the check) and the one after it is `jl` to rt_sandbox_fuel_err or to
// a cold stub calling it (xav-amir-fuel-stub-p), the compiler fuel tick; else why not. Without that trap a guest could
// keep storing smaller budgets past zero until the signed 64-bit fuel wraps around to a huge positive value.
func xavAmirFuelTickErr(ins []any, imap XaiInstVec, idx int64) string {
	n := alLen(imap)
	r := xavI2(ins)
	pv := func() any { if (idx > 0) { return alAt(imap, alWrap((idx - 1))) }; return []any{-1} }()
	nx := func() any { if (alWrap((idx + 1)) < n) { return alAt(imap, alWrap((idx + 1))) }; return []any{-1} }()
	tgt := func() any { if (alHead(nx) == 5) { return xavI2(nx) }; return nil }()
	if (!((alHead(pv) == 12) && alEqual(xavI1(pv), r))) {
		return "sandbox fuel gs:[328] store not directly after the subtraction of its fuel tick"
	} else if (!((alHead(nx) == 5) &&
		alEqual(xavI1(nx), "l") &&
		(alEqual(tgt, "rt_sandbox_fuel_err") || alTruthy(xavAmirFuelStubP(imap, tgt, 0, n))))) {
		return "sandbox fuel gs:[328] store not directly followed by the jl rt_sandbox_fuel_err trap of its fuel tick"
	} else {
		return ""
	}
}

// Why some edge of `edges` into the entry block 0 of a function that reads r10 on entry may not re-enter its body
// (`need` bit 2, xav-amir-verify-fn), or "": every such edge must still carry the unmodified entry closure in r10
// (EN, xav-cfe-en-p), since a jump back re-enters the body with that environment (xav-amir-cfi-env-err).
func xavAmirEntryEdgesErr(edges XaiEdgeList) string {
	if (edges == nil) {
		return ""
	} else if ((alHead(alHead(edges)) == 0) && (!(alTruthy(xavCfeEnP(alAt(alTail(alHead(edges)), 17)))))) {
		st := alTail(alHead(edges))
		return alCat("jump back to the entry of a function that reads r10 as its closure environment with an r10 ", func() any { if ((!(alTruthy(xavCfiHasP(alAt(st, 15), 0, 10)))) || alTruthy(xavCfiHasP(alAt(st, 14), 16, 10))) { return "that is not a guarded closure (or is a static closure record)" }; return "other than its unmodified entry closure" }())
	} else {
		return xavAmirEntryEdgesErr(alTail(edges))
	}
}

