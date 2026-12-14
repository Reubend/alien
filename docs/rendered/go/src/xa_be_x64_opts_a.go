// [Alien pure view (go) | 171 fns, 0 structs | 0 effectful]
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

// src/xa_be_x64_opts_a.aln -- x86-64 AIR-L Backend Kit: Backend Optimizations Part A (section 8b: liveness rewriter, br-clean, stub/ddb, dead-slot-stores, lcse, loop rotation)
// Shard of the x86-64 AIR-L backend kit (src/xa_be_x64.aln holds the module overview and shard list);
// pure Stage-0, xa-be-x64- namespace.
// Map a known fixed call arity `k` (0..5) to the SysV GPR argument mask plus `r10`, `rsp`, `rbp`, `r12`, `r13`.
func xaBeX64LvArityUseMask(k any) any {
	__xar_case_k := k
	switch __xar_case_k {
	case 0:
		return 13360
	case 1:
		return 13488
	case 2:
		return 13552
	case 3:
		return 13556
	case 4:
		return 13558
	case 5:
		return 13814
	default:
		return 14326
	}
}

// Return the exact conservative GPR use mask read by a direct call to `tgt` (using `call-arity-m` and known RT ABIs).
func xaBeX64LvCallUseMask(tgt any, callArityM any) any {
	arity := func() any { if (callArityM == nil) { return nil }; return alGet(callArityM, tgt) }()
	if (alEqual(tgt, "rt_tail_guard_chk") || alEqual(tgt, "rt_tail_guard")) {
		return 65535
	} else if (alEqual(tgt, "rt_call_clo") || alEqual(tgt, "rt_call_clo_vec")) {
		return 13556
	} else if (!(arity == nil)) {
		return xaBeX64LvArityUseMask(arity)
	} else if (stringp(tgt) && (alLen(tgt) >= 4) && alTruthy(stringEqAt(tgt, 0, "rt_"))) {
		if (alEqual(tgt, "rt_prim_oob") ||
			alEqual(tgt, "rt_prim_oob_val") ||
			alEqual(tgt, "rt_div_zero") ||
			alEqual(tgt, "rt_gc_oom") ||
			alEqual(tgt, "rt_sandbox_fuel_err") ||
			alEqual(tgt, "rt_sb_stack_err") ||
			alEqual(tgt, "rt_err_catch_depth")) {
			return 13360
		} else if alEqual(tgt, "rt_fatal_str") {
			return 13488
		} else if alTruthy(xaBeX64RtVariadicP(tgt)) {
			return 13552
		} else if (alEqual(tgt, "rt_err_type") ||
			alEqual(tgt, "rt_err_pair") ||
			alEqual(tgt, "rt_err_not_num") ||
			alEqual(tgt, "rt_err_i64_val") ||
			alEqual(tgt, "rt_err_arity") ||
			alEqual(tgt, "rt_err_i64raw_ovf") ||
			alEqual(tgt, "rt_err_not_str") ||
			alEqual(tgt, "rt_err_not_vec") ||
			alEqual(tgt, "rt_err_not_map") ||
			alEqual(tgt, "rt_err_not_slice") ||
			alEqual(tgt, "rt_err_notfn") ||
			alEqual(tgt, "rt_err_expects")) {
			return 13552
		} else {
			rk := xaBeX64RtFixedArity1(tgt)
			if (rk >= 0) {
				return (xaBeX64LvArityUseMask(rk) & 64511)
			} else {
				return 14326
			}
		}
	} else if (stringp(tgt) && (alLen(tgt) >= 4) && alTruthy(stringEqAt(tgt, 0, "xfn_"))) {
		return 14326
	} else {
		return 14327
	}
}

// A lane of -1 was never written. Some cold-call root checks distinguish an absent lane from an explicit zero.
func xaBeX64LvGet(liveIn any, bid any) any {
	v := alVecRef(liveIn, bid)
	if (v < 0) {
		return nil
	} else {
		return v
	}
}

// Compute the 17-bit liveness mask (bits 0..15 = GPRs, bit 16 = RFLAGS) immediately BEFORE `ins` given `live` after.
// Conservatively over-approximates reads and under-approximates defs for every x86-64 IR opcode 0..176. A call also
// reads the GC root registers rbx/r14/r15 (49160): a callee saves them into GC-scanned slots, so the nil scrub of a
// dead arena pointer before `rt_arena_exit` (xa-be-x64-emit-arena-exit) must never be deleted as a dead def.
func xaBeX64LvStep(ins any, live any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 51, 191, 75, 186:
		return live
	case 5, 6:
		tgt := nth(2, ins)
		tbid := alGet(lblToBid, tgt)
		tRaw := func() any { if (tbid == nil) { return nil }; return xaBeX64LvGet(liveInM, tbid) }()
		tIn := func() any {
			if (!(tbid == nil)) {
				if (tRaw == nil) {
					return 0
				} else {
					return tRaw
				}
			} else if alEqual(tgt, "rt_sb_stack_err") {
				return 13360
			} else {
				return 65535
			}
		}()
		return (live | (65536 | tIn))
	case 7, 8:
		tgt := alHead(alTail(ins))
		tbid := alGet(lblToBid, tgt)
		if (!(tbid == nil)) {
			tr := xaBeX64LvGet(liveInM, tbid)
			if (tr == nil) {
				return 0
			} else {
				return tr
			}
		} else {
			return ((retMask & 49160) | xaBeX64LvCallUseMask(tgt, callArityM))
		}
	case 21:
		return retMask
	case 60:
		return 65535
	case 9:
		tgt := alHead(alTail(ins))
		if alEqual(tgt, "rt_tail_guard_chk") {
			return 65535
		} else {
			return ((live & 61496) | (49160 | xaBeX64LvCallUseMask(tgt, callArityM)))
		}
	case 59:
		return ((live & 61496) | (63486 | alWrap(alShl(1, alHead(alTail(ins))))))
	case 1:
		return ((live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins)))))) | alWrap(alShl(1, nth(2, ins))))
	case 2, 14, 38, 135, 143, 245, 261:
		return ((live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins)))))) | alWrap(alShl(1, nth(2, ins))))
	case 3, 39, 136, 144:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(3, ins)))))
	case 4, 15, 16, 70, 80, 84, 93, 132:
		return (live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins))))))
	case 10, 13:
		return ((live & 65535) | alWrap(alShl(1, alHead(alTail(ins)))))
	case 11, 12, 31, 32, 33:
		db := alWrap(alShl(1, alHead(alTail(ins))))
		if alTruthy(xaPeepNopP(ins)) {
			return (live | db)
		} else {
			return ((live & 65535) | db)
		}
	case 17, 71, 79, 92:
		return (live | alWrap(alShl(1, nth(2, ins))))
	case 18:
		return (live | (16 | alWrap(alShl(1, alHead(alTail(ins))))))
	case 19:
		return ((live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins)))))) | 16)
	case 20:
		return (live | 16)
	case 22, 28:
		return ((live & 65535) | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))
	case 263:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))
	case 23, 24, 25, 26:
		return ((live & 65535) | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))
	case 27, 163:
		d := alHead(alTail(ins))
		s := nth(2, ins)
		if (d == s) {
			return (live & (131071 ^ (65536 | alWrap(alShl(1, d)))))
		} else {
			return ((live & 65535) | (alWrap(alShl(1, d)) | alWrap(alShl(1, s))))
		}
	case 29, 30:
		return (live | (65536 | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins))))))
	case 34, 35, 36, 61, 62, 137, 183, 138, 207, 141:
		return (live | alWrap(alShl(1, alHead(alTail(ins)))))
	case 37:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))
	case 40, 42, 44, 187, 120, 148, 246, 247:
		return ((live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins)))))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 41, 43, 45, 188, 190, 248:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))))
	case 196, 197, 210:
		return (live | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 211:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))
	case 52:
		return ((live & (131071 ^ 4)) | 1)
	case 54, 55:
		return (live | 194)
	case 243, 244:
		return (live | 131)
	case 56, 77, 78, 189, 139:
		return ((live & (131071 ^ alWrap(alShl(1, alHead(alTail(ins)))))) | alWrap(alShl(1, nth(2, ins))))
	case 57, 58, 67:
		return (live | (2 | alWrap(alShl(1, alHead(alTail(ins))))))
	case 63, 64:
		return ((live & (131071 ^ 5)) | (1 | alWrap(alShl(1, alHead(alTail(ins))))))
	case 65, 66, 238:
		return (live | (5 | alWrap(alShl(1, alHead(alTail(ins))))))
	case 68:
		return (live & (131071 ^ 5))
	case 69:
		return ((live & (131071 ^ (65536 | alWrap(alShl(1, alHead(alTail(ins))))))) | alWrap(alShl(1, nth(2, ins))))
	case 72, 73:
		return (live | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(3, ins)))))
	case 74:
		return ((live & 65535) | (1 | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(3, ins))))))
	case 76:
		return (live | (65536 | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))))
	case 140:
		return (live | (65536 | alWrap(alShl(1, nth(2, ins)))))
	case 142:
		return (live | alWrap(alShl(1, alHead(alTail(ins)))))
	case 145:
		return ((live & (131071 ^ alWrap(alShl(1, nth(2, ins))))) | alWrap(alShl(1, nth(3, ins))))
	case 150:
		return live
	case 91:
		return (live & 65535)
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
		return (live | alWrap(alShl(1, nth(2, ins))))
	case 96, 98, 107, 115, 122, 128, 151:
		return (live | alWrap(alShl(1, alHead(alTail(ins)))))
	case 82, 83, 85, 86, 87, 88, 89, 90, 94, 99, 100, 101, 102, 105, 108, 109, 110, 112, 113, 116, 117, 118, 119, 123, 124, 125, 129, 130, 131, 133, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
		return live
	default:
		return 131071
	}
}

// Summarize reversed straight-line IR (calls read the GC roots just as in `lv-step`).
// Return packed `(use | kill << 17)`, or pair it with the unconsumed tail at the first conditional branch.
func xaBeX64LvBodyUd(revBody any, u any, k any, callArityM any) any {
	if (revBody == nil) {
		return (u | alWrap(alShl(k, 17)))
	} else {
		ins := alHead(revBody)
		op := alHead(ins)
		rem := alTail(revBody)
		__xar_case_k := op
		switch __xar_case_k {
		case 5, 6:
			return alCons((u | alWrap(alShl(k, 17))), revBody)
		case 0, 51, 191, 75, 186, 150, 82, 83, 85, 86, 87, 88, 89, 90, 94, 99, 100, 101, 102, 105, 108, 109, 110, 112, 113, 116, 117, 118, 119, 123, 124, 125, 129, 130, 131, 133, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
			return xaBeX64LvBodyUd(rem, u, k, callArityM)
		case 9:
			tgt := alHead(alTail(ins))
			if alEqual(tgt, "rt_tail_guard_chk") {
				return xaBeX64LvBodyUd(rem, 65535, (k | 65536), callArityM)
			} else {
				return xaBeX64LvBodyUd(
					rem,
					((u & 61496) | (49160 | xaBeX64LvCallUseMask(tgt, callArityM))),
					(k | 69575),
					callArityM,
				)
			}
		case 59:
			return xaBeX64LvBodyUd(
				rem,
				((u & 61496) | (63486 | alWrap(alShl(1, alHead(alTail(ins)))))),
				(k | 69575),
				callArityM,
			)
		case 1, 2, 14, 38, 56, 77, 78, 189, 135, 139, 143, 245, 261:
			db := alWrap(alShl(1, alHead(alTail(ins))))
			return xaBeX64LvBodyUd(
				rem,
				((u & (131071 ^ db)) | alWrap(alShl(1, nth(2, ins)))),
				(k | db),
				callArityM,
			)
		case 3, 39, 136, 144, 72, 73:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(3, ins))))),
				k,
				callArityM,
			)
		case 4, 15, 16, 70, 80, 84, 93, 132:
			db := alWrap(alShl(1, alHead(alTail(ins))))
			return xaBeX64LvBodyUd(rem, (u & (131071 ^ db)), (k | db), callArityM)
		case 10, 13:
			return xaBeX64LvBodyUd(
				rem,
				((u & 65535) | alWrap(alShl(1, alHead(alTail(ins))))),
				(k | 65536),
				callArityM,
			)
		case 11, 12, 31, 32, 33:
			db := alWrap(alShl(1, alHead(alTail(ins))))
			if alTruthy(xaPeepNopP(ins)) {
				return xaBeX64LvBodyUd(rem, (u | db), k, callArityM)
			} else {
				return xaBeX64LvBodyUd(rem, ((u & 65535) | db), (k | 65536), callArityM)
			}
		case 17, 71, 79, 92:
			return xaBeX64LvBodyUd(rem, (u | alWrap(alShl(1, nth(2, ins)))), k, callArityM)
		case 18:
			return xaBeX64LvBodyUd(rem, (u | (16 | alWrap(alShl(1, alHead(alTail(ins)))))), k, callArityM)
		case 19:
			db := alWrap(alShl(1, alHead(alTail(ins))))
			return xaBeX64LvBodyUd(rem, ((u & (131071 ^ db)) | 16), (k | db), callArityM)
		case 20:
			return xaBeX64LvBodyUd(rem, (u | 16), k, callArityM)
		case 22, 23, 24, 25, 26, 28:
			return xaBeX64LvBodyUd(
				rem,
				((u & 65535) | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins))))),
				(k | 65536),
				callArityM,
			)
		case 263:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins))))),
				k,
				callArityM,
			)
		case 27, 163:
			d := alHead(alTail(ins))
			s := nth(2, ins)
			if (d == s) {
				db := (65536 | alWrap(alShl(1, d)))
				return xaBeX64LvBodyUd(rem, (u & (131071 ^ db)), (k | db), callArityM)
			} else {
				return xaBeX64LvBodyUd(
					rem,
					((u & 65535) | (alWrap(alShl(1, d)) | alWrap(alShl(1, s)))),
					(k | 65536),
					callArityM,
				)
			}
		case 29, 30:
			return xaBeX64LvBodyUd(
				rem,
				(u | (65536 | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins)))))),
				k,
				callArityM,
			)
		case 34, 35, 36, 61, 62, 137, 183, 138, 207:
			return xaBeX64LvBodyUd(rem, (u | alWrap(alShl(1, alHead(alTail(ins))))), k, callArityM)
		case 141:
			d := alHead(alTail(ins))
			if (pairp(rem) && (alHead(alHead(rem)) == 140) && (nth(2, alHead(rem)) == d)) {
				db := alWrap(alShl(1, d))
				return xaBeX64LvBodyUd(alTail(rem), ((u & (131071 ^ db)) | 65536), (k | db), callArityM)
			} else {
				return xaBeX64LvBodyUd(rem, (u | alWrap(alShl(1, d))), k, callArityM)
			}
		case 142, 96, 98, 107, 115, 122, 128, 151:
			return xaBeX64LvBodyUd(rem, (u | alWrap(alShl(1, alHead(alTail(ins))))), k, callArityM)
		case 37:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins))))),
				k,
				callArityM,
			)
		case 40, 42, 44, 187, 120, 148, 246, 247:
			db := alWrap(alShl(1, alHead(alTail(ins))))
			return xaBeX64LvBodyUd(
				rem,
				((u & (131071 ^ db)) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))),
				(k | db),
				callArityM,
			)
		case 41, 43, 45, 188, 190, 248:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, alHead(alTail(ins)))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))),
				k,
				callArityM,
			)
		case 52:
			return xaBeX64LvBodyUd(rem, ((u & (131071 ^ 4)) | 1), (k | 4), callArityM)
		case 54, 55:
			return xaBeX64LvBodyUd(rem, (u | 194), k, callArityM)
		case 243, 244:
			return xaBeX64LvBodyUd(rem, (u | 131), k, callArityM)
		case 57, 58, 67:
			return xaBeX64LvBodyUd(rem, (u | (2 | alWrap(alShl(1, alHead(alTail(ins)))))), k, callArityM)
		case 63, 64:
			return xaBeX64LvBodyUd(
				rem,
				((u & (131071 ^ 5)) | (1 | alWrap(alShl(1, alHead(alTail(ins)))))),
				(k | 5),
				callArityM,
			)
		case 65, 66, 238:
			return xaBeX64LvBodyUd(rem, (u | (5 | alWrap(alShl(1, alHead(alTail(ins)))))), k, callArityM)
		case 68:
			return xaBeX64LvBodyUd(rem, (u & (131071 ^ 5)), (k | 5), callArityM)
		case 69:
			db := (65536 | alWrap(alShl(1, alHead(alTail(ins)))))
			return xaBeX64LvBodyUd(
				rem,
				((u & (131071 ^ db)) | alWrap(alShl(1, nth(2, ins)))),
				(k | db),
				callArityM,
			)
		case 74:
			return xaBeX64LvBodyUd(
				rem,
				((u & 65535) | (1 | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(3, ins)))))),
				(k | 65536),
				callArityM,
			)
		case 76:
			return xaBeX64LvBodyUd(
				rem,
				(u | (65536 | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))),
				k,
				callArityM,
			)
		case 140:
			return xaBeX64LvBodyUd(rem, (u | (65536 | alWrap(alShl(1, nth(2, ins))))), k, callArityM)
		case 145:
			db := alWrap(alShl(1, nth(2, ins)))
			return xaBeX64LvBodyUd(
				rem,
				((u & (131071 ^ db)) | alWrap(alShl(1, nth(3, ins)))),
				(k | db),
				callArityM,
			)
		case 91:
			return xaBeX64LvBodyUd(rem, (u & 65535), (k | 65536), callArityM)
		case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
			return xaBeX64LvBodyUd(rem, (u | alWrap(alShl(1, nth(2, ins)))), k, callArityM)
		case 196, 197, 210:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))),
				k,
				callArityM,
			)
		case 211:
			return xaBeX64LvBodyUd(
				rem,
				(u | (alWrap(alShl(1, alHead(alTail(ins)))) | alWrap(alShl(1, nth(2, ins))))),
				k,
				callArityM,
			)
		default:
			return xaBeX64LvBodyUd(rem, 131071, k, callArityM)
		}
	}
}

// Split a flat x86-64 IR list into basic blocks at labels and unconditional terminators (keeping mid-block jccs
// inside their block to keep block counts small), dropping unreferenced local labels inline (preserving `cold-first`),
// tracking per-block `has-jcc-p` and whole-function `mv-ret-p` in a single pass.
// !unique: lblMap: !map
func xaBeX64LvSplit(xs any, refM any, coldFirst any, bid any, curLbls any, curRev any, curJcc any, mvP any, blksAcc any, lblMap map[any]any) any {
	if (xs == nil) {
		bFinal := func() any { if ((curLbls == nil) && (curRev == nil)) { return blksAcc }; return alCons([]any{bid, reverse(curLbls), curRev, nil, curJcc}, blksAcc) }()
		return []any{reverse(bFinal), lblMap, mvP}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			lbl := nth(1, ins)
			if ((!(refM == nil)) &&
				alTruthy(xaBeX64PeepLocalLblP(lbl)) &&
				(!(alHas(refM, lbl))) &&
				(!(alEqual(ins, coldFirst)))) {
				return xaBeX64LvSplit(alTail(xs), refM, coldFirst, bid, curLbls, curRev, curJcc, mvP, blksAcc, lblMap)
			} else if (curRev == nil) {
				return xaBeX64LvSplit(
					alTail(xs),
					refM,
					coldFirst,
					bid,
					alCons(ins, curLbls),
					nil,
					nil,
					mvP,
					blksAcc,
					alPut(lblMap, lbl, bid),
				)
			} else {
				nbid := alWrap((bid + 1))
				return xaBeX64LvSplit(
					alTail(xs),
					refM,
					coldFirst,
					nbid,
					[]any{ins},
					nil,
					nil,
					mvP,
					alCons([]any{bid, reverse(curLbls), curRev, true, curJcc}, blksAcc),
					alPut(lblMap, lbl, nbid),
				)
			}
		} else if ((op == 7) || (op == 8) || (op == 21) || (op == 60)) {
			nbid := alWrap((bid + 1))
			return xaBeX64LvSplit(
				alTail(xs),
				refM,
				coldFirst,
				nbid,
				nil,
				nil,
				nil,
				mvP,
				alCons([]any{bid, reverse(curLbls), alCons(ins, curRev), nil, curJcc}, blksAcc),
				lblMap,
			)
		} else if ((op == 5) || (op == 6)) {
			return xaBeX64LvSplit(
				alTail(xs),
				refM,
				coldFirst,
				bid,
				curLbls,
				alCons(ins, curRev),
				true,
				mvP,
				blksAcc,
				lblMap,
			)
		} else {
			mv1 := alOr(
				mvP,
				func() any {
					return (((op == 71) && ((nth(1, ins) == 216) || (nth(1, ins) == 224))) ||
						((op == 70) && (nth(2, ins) == 224)))
				},
			)
			return xaBeX64LvSplit(
				alTail(xs),
				refM,
				coldFirst,
				bid,
				curLbls,
				alCons(ins, curRev),
				curJcc,
				mv1,
				blksAcc,
				lblMap,
			)
		}
	}
}

// Pre-resolve each mid-block conditional branch and summarize the straight-line segment after it.
// The segments are consumed backwards, in the same order as the original instruction transfers.
// local
func xaBeX64LvJccSegments(revBody any, lblToBid any, callArityM any, acc any) any {
	uk := xaBeX64LvBodyUd(revBody, 0, 0, callArityM)
	if (!pairp(uk)) {
		return alCons(uk, reverse(acc))
	} else {
		rest := alTail(uk)
		tgt := nth(2, alHead(rest))
		bid := alGet(lblToBid, tgt)
		edge := func() any { if (bid == nil) { return func() any { if alEqual(tgt, "rt_sb_stack_err") { return -13361 }; return -65536 }() }; return bid }()
		return xaBeX64LvJccSegments(alTail(rest), lblToBid, callArityM, alCons(alCons(alHead(uk), edge), acc))
	}
}

// Prepare the terminal transfer and the ordered straight-line summaries of a block with internal branches.
// local
func xaBeX64LvPrepJcc(revInsts any, lblToBid any, callArityM any, retMask any) any {
	ins := alHead(revInsts)
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 7, 8:
		tgt := alHead(alTail(ins))
		bid := alGet(lblToBid, tgt)
		segs := xaBeX64LvJccSegments(alTail(revInsts), lblToBid, callArityM, nil)
		if (bid == nil) {
			return []any{
				alHead(segs),
				3,
				((retMask & 49160) | xaBeX64LvCallUseMask(tgt, callArityM)),
				alTail(segs),
			}
		} else {
			return []any{alHead(segs), 2, bid, alTail(segs)}
		}
	case 21, 60:
		segs := xaBeX64LvJccSegments(alTail(revInsts), lblToBid, callArityM, nil)
		return []any{
			alHead(segs),
			3,
			func() any { if (op == 21) { return retMask }; return 65535 }(),
			alTail(segs),
		}
	default:
		segs := xaBeX64LvJccSegments(revInsts, lblToBid, callArityM, nil)
		return []any{alHead(segs), 0, 0, alTail(segs)}
	}
}

// Precompute body and terminal transfers once so the sweeps visit only blocks and conditional edges.
func xaBeX64LvPrepBlks(blksList any, lblToBid any, callArityM any, retMask any, acc any) any {
	if (blksList == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := alHead(blksList)
		revInsts := alVecRef(b, 2)
		ftP := alVecRef(b, 3)
		hasJcc := alVecRef(b, 4)
		if alTruthy(hasJcc) {
			summary := xaBeX64LvPrepJcc(revInsts, lblToBid, callArityM, retMask)
			uk := alHead(summary)
			return xaBeX64LvPrepBlks(
				alTail(blksList),
				lblToBid,
				callArityM,
				retMask,
				alCons([]any{
					alVecRef(b, 0),
					alVecRef(b, 1),
					revInsts,
					ftP,
					(uk & 131071),
					alShr(uk, 17),
					4,
					alTail(summary),
				}, acc),
			)
		} else {
			lastIns := func() any { if pairp(revInsts) { return alHead(revInsts) }; return nil }()
			lop := func() any { if (lastIns == nil) { return -1 }; return alHead(lastIns) }()
			if ((lop == 7) || (lop == 8)) {
				tgt := nth(1, lastIns)
				tbid := alGet(lblToBid, tgt)
				uk := xaBeX64LvBodyUd(alTail(revInsts), 0, 0, callArityM)
				if (!(tbid == nil)) {
					return xaBeX64LvPrepBlks(
						alTail(blksList),
						lblToBid,
						callArityM,
						retMask,
						alCons([]any{alVecRef(b, 0), alVecRef(b, 1), revInsts, nil, (uk & 131071), alShr(uk, 17), 2, tbid}, acc),
					)
				} else {
					return xaBeX64LvPrepBlks(
						alTail(blksList),
						lblToBid,
						callArityM,
						retMask,
						alCons([]any{
							alVecRef(b, 0),
							alVecRef(b, 1),
							revInsts,
							nil,
							(uk & 131071),
							alShr(uk, 17),
							3,
							((retMask & 49160) | xaBeX64LvCallUseMask(tgt, callArityM)),
						}, acc),
					)
				}
			} else if (lop == 21) {
				uk := xaBeX64LvBodyUd(alTail(revInsts), 0, 0, callArityM)
				return xaBeX64LvPrepBlks(
					alTail(blksList),
					lblToBid,
					callArityM,
					retMask,
					alCons([]any{alVecRef(b, 0), alVecRef(b, 1), revInsts, nil, (uk & 131071), alShr(uk, 17), 3, retMask}, acc),
				)
			} else if (lop == 60) {
				uk := xaBeX64LvBodyUd(alTail(revInsts), 0, 0, callArityM)
				return xaBeX64LvPrepBlks(
					alTail(blksList),
					lblToBid,
					callArityM,
					retMask,
					alCons([]any{alVecRef(b, 0), alVecRef(b, 1), revInsts, nil, (uk & 131071), alShr(uk, 17), 3, 65535}, acc),
				)
			} else {
				uk := xaBeX64LvBodyUd(revInsts, 0, 0, callArityM)
				return xaBeX64LvPrepBlks(
					alTail(blksList),
					lblToBid,
					callArityM,
					retMask,
					alCons([]any{alVecRef(b, 0), alVecRef(b, 1), revInsts, ftP, (uk & 131071), alShr(uk, 17), 0, 0}, acc),
				)
			}
		}
	}
}

// Apply the precomputed straight-line transfer after the terminator or the last internal edge.
// local
func xaBeX64LvBlockIn(blk any, tailIn any) any {
	return (alVecRef(blk, 4) | (tailIn & (131071 ^ alVecRef(blk, 5))))
}

// Apply each cached conditional edge, threading ownership back to the descending block sweep.
// local
// !unique: liveIn: !i64-vec
func xaBeX64LvSweepJcc(blks any, i any, nb any, liveIn []int64, iter any, chg any, segs any, live any) any {
	if (segs == nil) {
		old := alVecRef(liveIn, i)
		newIn := xaBeX64LvBlockIn(alVecRef(blks, i), live)
		if (newIn == func() any { if (old < 0) { return 0 }; return old }()) {
			return xaBeX64LvSweep(blks, alWrap((i - 1)), nb, liveIn, iter, chg)
		} else {
			return xaBeX64LvSweep(blks, alWrap((i - 1)), nb, i64VecSet(liveIn, i, newIn), iter, true)
		}
	} else {
		seg := alHead(segs)
		uk := alHead(seg)
		edge := alTail(seg)
		edgeIn := func() any { if (edge < 0) { return alWrap((-1 - edge)) }; return alVecRef(liveIn, edge) }()
		v := ((uk & 131071) | (live & (131071 ^ alShr(uk, 17))))
		return xaBeX64LvSweepJcc(
			blks,
			i,
			nb,
			liveIn,
			iter,
			chg,
			alTail(segs),
			(65536 | (v | func() any { if (edgeIn < 0) { return 0 }; return edgeIn }())),
		)
	}
}

// Sweep backwards using dense live-in masks. Keep the original update order and 24-sweep fail-closed bound.
// local
// !unique: liveIn: !i64-vec
func xaBeX64LvSweep(blks any, i any, nb any, liveIn []int64, iter any, chg any) any {
	if (i < 0) {
		if (!alTruthy(chg)) {
			return liveIn
		} else if (iter >= 23) {
			return nil
		} else {
			return xaBeX64LvSweep(blks, alWrap((nb - 1)), nb, liveIn, alWrap((iter + 1)), nil)
		}
	} else {
		blk := alVecRef(blks, i)
		tk0 := alVecRef(blk, 6)
		ta0 := alVecRef(blk, 7)
		mixedP := (tk0 == 4)
		tk := func() any { if alTruthy(mixedP) { return alHead(ta0) }; return tk0 }()
		ta := func() any { if alTruthy(mixedP) { return nth(1, ta0) }; return ta0 }()
		next := alWrap((i + 1))
		raw := func() any {
			__xar_case_k := tk
			switch __xar_case_k {
			case 0:
				if (alTruthy(alVecRef(blk, 3)) && (next < nb)) {
					return alVecRef(liveIn, next)
				} else {
					return 0
				}
			case 2:
				return alVecRef(liveIn, ta)
			default:
				return ta
			}
		}()
		tailIn := func() any { if (raw < 0) { return 0 }; return raw }()
		if alTruthy(mixedP) {
			return xaBeX64LvSweepJcc(blks, i, nb, liveIn, iter, chg, nth(2, ta0), tailIn)
		} else {
			old := alVecRef(liveIn, i)
			newIn := xaBeX64LvBlockIn(blk, tailIn)
			if (newIn == func() any { if (old < 0) { return 0 }; return old }()) {
				return xaBeX64LvSweep(blks, alWrap((i - 1)), nb, liveIn, iter, chg)
			} else {
				return xaBeX64LvSweep(blks, alWrap((i - 1)), nb, i64VecSet(liveIn, i, newIn), iter, true)
			}
		}
	}
}

// Solve from an untouched live-in table; retain unwritten lanes for the cold-call root analysis.
func xaBeX64LvSolve(blks any, nb any) any {
	return xaBeX64LvSweep(blks, alWrap((nb - 1)), nb, i64VecMake(nb, -1), 0, nil)
}

// Check whether `ins` is a pure single-GPR-defining instruction safe to delete when its destination is dead
// (respecting stack-only loads for non-faulting safety and requiring flags dead for flag-setting ops).
func xaBeX64LvDeadDefP(ins any, live any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 4, 14, 15, 16, 56, 70, 141, 148:
		d := nth(1, ins)
		return ((!(d == 4)) && (!(d == 5)) && ((live & alWrap(alShl(1, d))) == 0))
	case 76, 140, 145:
		d := nth(2, ins)
		return ((!(d == 4)) && (!(d == 5)) && ((live & alWrap(alShl(1, d))) == 0))
	case 2, 38, 135, 143, 245, 261:
		d := nth(1, ins)
		return ((nth(2, ins) == 5) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) < 0) &&
			(!(d == 4)) &&
			(!(d == 5)) &&
			((live & alWrap(alShl(1, d))) == 0))
	case 11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 61, 62, 69, 77, 137, 183, 138, 207, 163:
		d := nth(1, ins)
		return ((!(d == 4)) && (!(d == 5)) && ((live & alWrap(alShl(1, d))) == 0) && ((live & 65536) == 0))
	default:
		return nil
	}
}

// Retarget a single-def producer instruction's destination GPR from `r` to `dst`, returning the rewritten
// instruction (or `'drop` if `(1 dst dst)`), or nil when `ins` is not a retargetable producer of `r`.
func xaBeX64LvRetargetProd(ins any, r any, dst any, flagFreeOnlyP any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		if (nth(1, ins) == r) {
			if (dst == nth(2, ins)) {
				return alSym("drop")
			} else {
				return []any{1, dst, nth(2, ins)}
			}
		} else {
			return nil
		}
	case 4, 15, 16, 56, 70, 80, 84, 93, 132:
		if (nth(1, ins) == r) {
			return []any{op, dst, nth(2, ins)}
		} else {
			return nil
		}
	case 2, 14, 38, 135, 143, 245, 261:
		if ((nth(1, ins) == r) && (!((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16)))) {
			return []any{op, dst, nth(2, ins), nth(3, ins)}
		} else {
			return nil
		}
	case 145:
		if (nth(2, ins) == r) {
			return []any{145, nth(1, ins), dst, nth(3, ins)}
		} else {
			return nil
		}
	case 148:
		if (nth(1, ins) == r) {
			return []any{148, dst, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)}
		} else {
			return nil
		}
	case 40, 42, 44, 187, 120, 246, 247:
		if (nth(1, ins) == r) {
			t4 := alTail(alTail(alTail(alTail(ins))))
			if pairp(t4) {
				return []any{op, dst, nth(2, ins), nth(3, ins), alHead(t4)}
			} else {
				return []any{op, dst, nth(2, ins), nth(3, ins)}
			}
		} else {
			return nil
		}
	case 163:
		if ((!alTruthy(flagFreeOnlyP)) && (nth(1, ins) == r) && (nth(2, ins) == r)) {
			return []any{163, dst, dst}
		} else {
			return nil
		}
	case 69, 78, 189, 139:
		if ((!alTruthy(flagFreeOnlyP)) && (nth(1, ins) == r)) {
			return []any{op, dst, nth(2, ins)}
		} else {
			return nil
		}
	case 77:
		if ((!alTruthy(flagFreeOnlyP)) && (nth(1, ins) == r)) {
			return []any{77, dst, nth(2, ins), nth(3, ins)}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Retarget a 2-op read-modify-write ALU instruction on `r` to operate on `dst` (when `dst` is not its rhs).
func xaBeX64LvRetargetRmw(ins any, r any, dst any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 11, 12, 31, 32, 33, 34, 35, 36:
		if (nth(1, ins) == r) {
			return []any{op, dst, nth(2, ins)}
		} else {
			return nil
		}
	case 61, 62:
		if (nth(1, ins) == r) {
			return []any{op, dst}
		} else {
			return nil
		}
	case 23, 24, 25, 26, 27, 37:
		if ((nth(1, ins) == r) && (!(nth(2, ins) == dst))) {
			return []any{op, dst, func() any { if (nth(2, ins) == r) { return dst }; return nth(2, ins) }()}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Extract the read GPR bitmask of a flag-free producer instruction (for 1-instruction commute hazard check).
func xaBeX64LvProdUseMask(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 1, 2, 14, 38, 56, 135, 143, 245, 261:
		return alWrap(alShl(1, nth(2, ins)))
	case 145:
		return alWrap(alShl(1, nth(3, ins)))
	case 40, 42, 44, 187, 120, 148, 246, 247:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	default:
		return 0
	}
}

// Fold `(14 r base disp)` into a directly following memory op `ins1` whose base is `r` (when `r` is dead after `ins1`,
// even when `dst != r`), returning the folded memory op or nil.
func xaBeX64LvFoldLeaMem(r any, base any, disp any, ins1 any) any {
	op1 := alHead(ins1)
	if (((op1 == 2) || (op1 == 38) || (op1 == 135) || (op1 == 143) || (op1 == 245) || (op1 == 261)) &&
		(nth(2, ins1) == r)) {
		sum := (disp + nth(3, ins1))
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			return []any{op1, nth(1, ins1), base, sum}
		} else {
			return nil
		}
	} else if (((op1 == 3) || (op1 == 39) || (op1 == 136) || (op1 == 144)) &&
		(nth(1, ins1) == r) &&
		(!(nth(3, ins1) == r))) {
		sum := (disp + nth(2, ins1))
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			return []any{op1, base, sum, nth(3, ins1)}
		} else {
			return nil
		}
	} else if (((op1 == 40) ||
			(op1 == 42) ||
			(op1 == 44) ||
			(op1 == 187) ||
			(op1 == 120) ||
			(op1 == 246) ||
			(op1 == 247)) &&
		(nth(2, ins1) == r) &&
		(!(nth(3, ins1) == r)) &&
		alTruthy(xaBeX64SibRegsOkP(base, nth(3, ins1)))) {
		t4 := alTail(alTail(alTail(alTail(ins1))))
		disp2 := func() any { if pairp(t4) { return alHead(t4) }; return 0 }()
		sum := (disp + disp2)
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			if (sum == 0) {
				return []any{op1, nth(1, ins1), base, nth(3, ins1)}
			} else {
				return []any{op1, nth(1, ins1), base, nth(3, ins1), sum}
			}
		} else {
			return nil
		}
	} else if (((op1 == 41) || (op1 == 43) || (op1 == 45) || (op1 == 188) || (op1 == 248)) &&
		(nth(1, ins1) == r) &&
		(!(nth(2, ins1) == r)) &&
		(!(nth(3, ins1) == r)) &&
		alTruthy(xaBeX64SibRegsOkP(base, nth(2, ins1)))) {
		t4 := alTail(alTail(alTail(alTail(ins1))))
		disp2 := func() any { if pairp(t4) { return alHead(t4) }; return 0 }()
		sum := (disp + disp2)
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			if (sum == 0) {
				return []any{op1, base, nth(2, ins1), nth(3, ins1)}
			} else {
				return []any{op1, base, nth(2, ins1), nth(3, ins1), sum}
			}
		} else {
			return nil
		}
	} else if ((op1 == 148) &&
		(nth(2, ins1) == r) &&
		(!(nth(3, ins1) == r)) &&
		alTruthy(xaBeX64SibRegsOkP(base, nth(3, ins1)))) {
		sum := (disp + nth(5, ins1))
		if (alTruthy(xaBeX64I32Fits(sum)) && (!((base == 5) && (sum < 0)))) {
			return []any{148, nth(1, ins1), base, nth(3, ins1), nth(4, ins1), sum}
		} else {
			return nil
		}
	} else {
		return xaBeX64LvFoldLeaIdx(r, base, disp, ins1)
	}
}

// True when the value a `lea r, ...` leaves in `r` is dead after memory op `o0` (`l0` = live after `o0`): `r` is not
// live there, or `o0` is a load or `lea-sib` overwriting `r` after forming its address from it.
func xaBeX64LvLeaDiesP(r any, o0 any, l0 any) any {
	return alOr(
		((l0 & alWrap(alShl(1, r))) == 0),
		func() any {
			return alAnd(
				pairp(o0),
				func() any {
					return func() any {
						__xar_case_k := alHead(o0)
						switch __xar_case_k {
						case 2, 38, 135, 143, 245, 261, 40, 42, 44, 187, 120, 148, 246, 247:
							return (nth(1, o0) == r)
						default:
							return nil
						}
					}()
				},
			)
		},
	)
}

// Index scale (1, 4 or 8) of indexed load or store opcode `op`, or 0 for any other opcode.
// local
func xaBeX64LvIdxScale(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 40, 41, 187, 188, 246, 247, 248:
		return 1
	case 42, 43, 120:
		return 4
	case 44, 45:
		return 8
	default:
		return 0
	}
}

// Fold `(14 r base disp)` into a directly following indexed load, store or `lea-sib` `ins1` that uses `r` only as its
// index (the caller proves `r` dead after `ins1`): `[b + (base + disp) * sc + d2]` is `[b + base * sc + (d2 + disp * sc)]`
// in wrapping 64-bit address arithmetic. The new index is never rsp, rbp or r11 and the memory base is never rbp, so no
// frame-slot access shape changes. Returns the folded instruction or nil.
// local
func xaBeX64LvFoldLeaIdx(r any, base any, disp any, ins1 any) any {
	op1 := alHead(ins1)
	sc := func() any { if (op1 == 148) { return alWrap(alShl(1, nth(4, ins1))) }; return xaBeX64LvIdxScale(op1) }()
	if ((sc == 0) || (base == 4) || (base == 5) || (base == 11) || (!numberp(disp))) {
		return nil
	} else if (((op1 == 40) ||
			(op1 == 42) ||
			(op1 == 44) ||
			(op1 == 187) ||
			(op1 == 120) ||
			(op1 == 246) ||
			(op1 == 247)) &&
		(nth(3, ins1) == r) &&
		(!(nth(2, ins1) == r)) &&
		(!(nth(2, ins1) == 5)) &&
		alTruthy(xaBeX64SibRegsOkP(nth(2, ins1), base))) {
		sum := (xaIdxDisp(ins1) + (disp * sc))
		if (!alTruthy(xaBeX64I32Fits(sum))) {
			return nil
		} else if (sum == 0) {
			return []any{op1, nth(1, ins1), nth(2, ins1), base}
		} else {
			return []any{op1, nth(1, ins1), nth(2, ins1), base, sum}
		}
	} else if (((op1 == 41) || (op1 == 43) || (op1 == 45) || (op1 == 188) || (op1 == 248)) &&
		(nth(2, ins1) == r) &&
		(!(nth(1, ins1) == r)) &&
		(!(nth(3, ins1) == r)) &&
		(!(nth(1, ins1) == 5)) &&
		alTruthy(xaBeX64SibRegsOkP(nth(1, ins1), base))) {
		sum := (xaIdxDisp(ins1) + (disp * sc))
		if (!alTruthy(xaBeX64I32Fits(sum))) {
			return nil
		} else if (sum == 0) {
			return []any{op1, nth(1, ins1), base, nth(3, ins1)}
		} else {
			return []any{op1, nth(1, ins1), base, nth(3, ins1), sum}
		}
	} else if ((op1 == 148) &&
		(nth(3, ins1) == r) &&
		(!(nth(2, ins1) == r)) &&
		(!(nth(2, ins1) == 5)) &&
		alTruthy(xaBeX64SibRegsOkP(nth(2, ins1), base))) {
		sum := (nth(5, ins1) + (disp * sc))
		if alTruthy(xaBeX64I32Fits(sum)) {
			return []any{148, nth(1, ins1), nth(2, ins1), base, nth(4, ins1), sum}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether a flag-free instruction `ins` touches (reads or writes) register `r` (for `setcc+cmovcc` collapse).
func xaBeX64LvTranspTouchesP(ins any, r any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 4, 15, 16:
		return (nth(1, ins) == r)
	case 1, 2, 14, 38, 135, 143, 245, 261:
		return ((nth(1, ins) == r) || (nth(2, ins) == r))
	case 148:
		return ((nth(1, ins) == r) || (nth(2, ins) == r) || (nth(3, ins) == r))
	default:
		return true
	}
}

// Check whether `ins` is a pure flag-free GPR/load op safe to keep across `setcc+movzx+test+cmovcc` collapse.
func xaBeX64LvCmovTranspP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 1, 2, 4, 14, 15, 16, 38, 135, 143, 245, 261, 148:
		return true
	default:
		return nil
	}
}

// Scan up to `rem` flag-transparent instructions after `test r, r` to find a `(76 "e"|"ne" dst src)` with flags dead.
func xaBeX64LvFindCmovPost(xs any, ls any, rem any, postAcc any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		op := alHead(x)
		if ((op == 76) && (alEqual(nth(1, x), "e") || alEqual(nth(1, x), "ne")) && ((lx & 65536) == 0)) {
			return []any{reverse(postAcc), x, lx, alTail(xs), alTail(ls)}
		} else if ((rem > 0) && alTruthy(xaBeX64LvCmovTranspP(x))) {
			return xaBeX64LvFindCmovPost(alTail(xs), alTail(ls), alWrap((rem - 1)), alCons(x, postAcc))
		} else {
			return nil
		}
	}
}

// Scan up to `rem` flag-transparent instructions (not touching `r`) after `movzx-rb r` to find `(28 r r)` + `cmovcc`.
func xaBeX64LvFindCmovPre(r any, xs any, ls any, rem any, preAcc any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		op := alHead(x)
		if ((op == 28) && (nth(1, x) == r) && (nth(2, x) == r) && ((lx & alWrap(alShl(1, r))) == 0)) {
			post := xaBeX64LvFindCmovPost(alTail(xs), alTail(ls), 2, nil)
			if (post == nil) {
				return nil
			} else {
				return alCons(reverse(preAcc), post)
			}
		} else if ((rem > 0) && alTruthy(xaBeX64LvCmovTranspP(x)) && (!(alTruthy(xaBeX64LvTranspTouchesP(x, r))))) {
			return xaBeX64LvFindCmovPre(r, alTail(xs), alTail(ls), alWrap((rem - 1)), alCons(x, preAcc))
		} else {
			return nil
		}
	}
}

// Prepend a reversed list of rewritten instructions onto `(out . out-lives)` recomputing exact live-after masks.
func xaBeX64LvPrependRewritten(revXs any, live any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if (revXs == nil) {
		return []any{live, out, outLives}
	} else {
		x := alHead(revXs)
		nl := xaBeX64LvStep(x, live, lblToBid, liveInM, callArityM, retMask)
		return xaBeX64LvPrependRewritten(
			alTail(revXs),
			nl,
			alCons(x, out),
			alCons(live, outLives),
			lblToBid,
			liveInM,
			callArityM,
			retMask,
		)
	}
}

// Return the bitmask of GPRs read or written by a straight-line instruction allowed inside spill-cache promotion, or -1 if disallowed.
func xaBeX64LvScRwMask(ins any, off any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 37, 56, 77, 163:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 4, 10, 11, 12, 13, 15, 16, 31, 32, 33, 34, 35, 36, 61, 62, 70, 141:
		return alWrap(alShl(1, nth(1, ins)))
	case 71:
		return alWrap(alShl(1, nth(2, ins)))
	case 150:
		return 0
	case 2, 38, 135, 143, 245, 261:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 14:
		if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
		}
	case 3, 39, 136, 144:
		if ((nth(1, ins) == 5) && (nth(2, ins) <= alWrap((off + 7))) && (nth(2, ins) >= alWrap((off - 7)))) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(3, ins))))
		}
	case 142:
		if ((nth(1, ins) == 5) && (nth(2, ins) <= alWrap((off + 7))) && (nth(2, ins) >= alWrap((off - 7)))) {
			return -1
		} else {
			return alWrap(alShl(1, nth(1, ins)))
		}
	case 40, 42, 44, 187, 120, 246, 247:
		return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 196, 197, 210:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 211:
		if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
		}
	case 148:
		if ((nth(2, ins) == 5) && (nth(5, ins) < 0)) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
		}
	case 41, 43, 45, 188, 190, 248:
		if (nth(1, ins) == 5) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
		}
	case 76:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 140:
		return alWrap(alShl(1, nth(2, ins)))
	case 145:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	default:
		return -1
	}
}

// Pick a free caller-saved GPR from `(10 0 1 2 6 7 8 9)` not set in `busy-m`, preferring `pref` when eligible.
func xaBeX64LvPickFreeSc(pref any, busyM any, cands any) any {
	if ((pref >= 0) &&
		((pref == 0) ||
			(pref == 1) ||
			(pref == 2) ||
			(pref == 6) ||
			(pref == 7) ||
			(pref == 8) ||
			(pref == 9) ||
			(pref == 10)) &&
		((busyM & alWrap(alShl(1, pref))) == 0)) {
		return pref
	} else if (cands == nil) {
		return -1
	} else if ((busyM & alWrap(alShl(1, alHead(cands)))) == 0) {
		return alHead(cands)
	} else {
		return xaBeX64LvPickFreeSc(-1, busyM, alTail(cands))
	}
}

// Scan up to `steps` straight-line instructions after `(3 5 off 11)` for a reload `(2 r_use 5 off)` where a free
// caller-saved GPR can cache `[rbp+off]` in place of `r11`, avoiding the store-to-load reload stall.
func xaBeX64LvScFind(xs any, ls any, off any, steps any, busyM any, midRev any) any {
	if ((xs == nil) || (steps <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		xop := alHead(x)
		if ((xop == 2) &&
			(nth(2, x) == 5) &&
			(nth(3, x) == off) &&
			(!(nth(1, x) == 4)) &&
			(!(nth(1, x) == 5))) {
			rUse := nth(1, x)
			rf := xaBeX64LvPickFreeSc(rUse, busyM, []any{10, 0, 1, 2, 6, 7, 8, 9})
			if (rf < 0) {
				return nil
			} else {
				return []any{rf, rUse, midRev, lx, alTail(xs), alTail(ls)}
			}
		} else {
			rw := xaBeX64LvScRwMask(x, off)
			if (rw < 0) {
				return nil
			} else {
				return xaBeX64LvScFind(
					alTail(xs),
					alTail(ls),
					off,
					alWrap((steps - 1)),
					(busyM | (lx | rw)),
					alCons(x, midRev),
				)
			}
		}
	}
}

// Try Rule 5/5b/5c/6 when the next emitted instruction `o0` is a register move `(1 dst r)` with `r` dead in `l0`,
// True when `ins` is the `movsxd dst, r11d` second half of a Wave 4A-3 caller-stack `raw-i32` load pair.
// local
func xaBeX64LvStkI32P(ins any, rem any) any {
	return (pairp(ins) &&
		(alHead(ins) == 145) &&
		(nth(1, ins) == 32) &&
		(nth(3, ins) == 11) &&
		pairp(rem) &&
		pairp(alHead(rem)) &&
		(alHead(alHead(rem)) == 135) &&
		(nth(1, alHead(rem)) == 11) &&
		(nth(2, alHead(rem)) == 5) &&
		numberp(nth(3, alHead(rem))) &&
		(nth(3, alHead(rem)) >= 16))
}

// True when any leaf-clone tagged `div`/`idiv` (`(65|66 rd (xa-div nm aloc bloc))`) within `steps` instructions of `xs`
// names `(gpr . r)` as its AIR operand location, so copy-retargeting must not eliminate the write to `r`.
// local
func xaBeX64LvDivTagUsesP(xs any, r any, steps any) any {
	if ((xs == nil) || (steps <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (op == 50) {
			return xaBeX64LvDivTagUsesP(alTail(xs), r, steps)
		} else if ((op == 0) || (op == 7) || (op == 8)) {
			return nil
		} else if (((op == 65) || (op == 66)) && pairp(alTail(alTail(x)))) {
			tag := nth(2, x)
			if (pairp(tag) &&
				alEq(alHead(tag), alSym("xa-div")) &&
				(alEqual(nth(2, tag), alCons(alSym("gpr"), r)) || alEqual(nth(3, tag), alCons(alSym("gpr"), r)))) {
				return true
			} else {
				return xaBeX64LvDivTagUsesP(alTail(xs), r, alWrap((steps - 1)))
			}
		} else {
			return xaBeX64LvDivTagUsesP(alTail(xs), r, alWrap((steps - 1)))
		}
	}
}

// returning `(list next-rem nlive new-out new-lives)` or nil.
func xaBeX64LvTryMovNext(ins any, op any, rem any, o0 any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	dst := nth(1, o0)
	r := nth(2, o0)
	if ((dst == r) ||
		(dst == 4) ||
		(dst == 5) ||
		(r == 4) ||
		(r == 5) ||
		(!((l0 & alWrap(alShl(1, r))) == 0)) ||
		alTruthy(xaBeX64LvDivTagUsesP(alTail(out), r, 12))) {
		return nil
	} else {
		rw1 := func() any { if alTruthy(xaBeX64LvStkI32P(ins, rem)) { return nil }; return xaBeX64LvRetargetProd(ins, r, dst, nil) }()
		if (!(rw1 == nil)) {
			if alEq(rw1, alSym("drop")) {
				return []any{rem, l0, alTail(out), alTail(outLives)}
			} else {
				nlive := xaBeX64LvStep(rw1, l0, lblToBid, liveInM, callArityM, retMask)
				return []any{rem, nlive, alCons(rw1, alTail(out)), alCons(l0, alTail(outLives))}
			}
		} else if (((op == 23) || (op == 25) || (op == 26) || (op == 27) || (op == 37)) &&
			(nth(1, ins) == r) &&
			(nth(2, ins) == dst)) {
			nins := []any{op, dst, r}
			nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
		} else if (((op == 11) || (op == 12)) &&
			(nth(1, ins) == r) &&
			((l0 & 65536) == 0) &&
			(!(pairp(rem) && (alHead(alHead(rem)) == 15) && (nth(1, alHead(rem)) == r))) &&
			alTruthy(func() any {
				disp := func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()
				return xaBeX64I32Fits(disp)
			}())) {
			disp := func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()
			nins := func() any { if (disp == 0) { return []any{1, dst, r} }; return []any{14, dst, r, disp} }()
			nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
		} else if ((op == 23) &&
			(nth(1, ins) == r) &&
			((l0 & 65536) == 0) &&
			alTruthy(func() any {
				s := nth(2, ins)
				return ((!(s == 4)) && (!(s == 5)) && ((!((r & 7) == 4)) || (!((s & 7) == 4))))
			}())) {
			s := nth(2, ins)
			swp := ((s & 7) == 4)
			nins := []any{
				148,
				dst,
				func() any { if alTruthy(swp) { return s }; return r }(),
				func() any { if alTruthy(swp) { return r }; return s }(),
				0,
				0,
			}
			nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
		} else if ((op == 4) || (op == 15) || (op == 16)) {
			return xaBeX64LvFoldConstSwap(ins, op, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		} else if pairp(rem) {
			aluRw := xaBeX64LvRetargetRmw(ins, r, dst)
			if ((aluRw == nil) || alTruthy(xaBeX64LvStkI32P(alHead(rem), alTail(rem)))) {
				return nil
			} else {
				prodRw := xaBeX64LvRetargetProd(alHead(rem), r, dst, nil)
				if (prodRw == nil) {
					return nil
				} else {
					lMid := xaBeX64LvStep(aluRw, l0, lblToBid, liveInM, callArityM, retMask)
					if alEq(prodRw, alSym("drop")) {
						return []any{alTail(rem), lMid, alCons(aluRw, alTail(out)), alCons(l0, alTail(outLives))}
					} else {
						lPre := xaBeX64LvStep(prodRw, lMid, lblToBid, liveInM, callArityM, retMask)
						return []any{
							alTail(rem),
							lPre,
							alCons(prodRw, alCons(aluRw, alTail(out))),
							alCons(lMid, alCons(l0, alTail(outLives))),
						}
					}
				}
			}
		} else {
			return nil
		}
	}
}

// Destination GPR written by a retargetable single-def producer instruction, or -1 otherwise.
// local
func xaBeX64LvProdDst(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 2, 4, 14, 15, 16, 38, 40, 42, 44, 56, 69, 70, 77, 78, 80, 84, 93, 120, 132, 135, 139, 143, 148, 187, 189, 245, 246, 247, 261:
		return nth(1, ins)
	case 163:
		if (nth(1, ins) == nth(2, ins)) {
			return nth(1, ins)
		} else {
			return -1
		}
	case 145:
		return nth(2, ins)
	default:
		return -1
	}
}

// Scan up to 3 independent straight-line ops past `ins` (producing `r`) for a terminal `(1 dst r)` with `r` dead,
// retargeting `ins` in place without reordering loads/stores. Returns `(list nlive new-out new-lives)` or nil.
// local
func xaBeX64LvRetargetScan(ins any, r any, xs any, ls any, touched any, steps any, midRev any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		if (pairp(midRev) &&
			(alHead(x) == 1) &&
			(nth(2, x) == r) &&
			alTruthy(func() any {
				dst := nth(1, x)
				return ((!(dst == r)) &&
					(!(dst == 4)) &&
					(!(dst == 5)) &&
					((lx & alWrap(alShl(1, r))) == 0) &&
					((touched & (alWrap(alShl(1, r)) | alWrap(alShl(1, dst)))) == 0))
			}())) {
			rw := xaBeX64LvRetargetProd(ins, r, nth(1, x), nil)
			if (rw == nil) {
				return nil
			} else {
				allRev := func() any { if alEq(rw, alSym("drop")) { return midRev }; return xaAppendFast(midRev, []any{rw}) }()
				return xaBeX64LvPrependRewritten(
					allRev,
					lx,
					alTail(xs),
					alTail(ls),
					lblToBid,
					liveInM,
					callArityM,
					retMask,
				)
			}
		} else if (steps <= 0) {
			return nil
		} else {
			mw := xaBeX64LvStraightRwMask(x)
			if ((mw < 0) || (!((mw & alWrap(alShl(1, r))) == 0))) {
				return nil
			} else {
				return xaBeX64LvRetargetScan(
					ins,
					r,
					alTail(xs),
					alTail(ls),
					(touched | mw),
					alWrap((steps - 1)),
					alCons(x, midRev),
					lblToBid,
					liveInM,
					callArityM,
					retMask,
				)
			}
		}
	}
}

// Try Rule 5d/7 (1-op add/sub->lea commute past `o0`, or in-place producer retarget across 1..3 independent ops),
// returning `(list nlive new-out new-lives)` or nil.
func xaBeX64LvTryMovNext2(ins any, op any, rem any, o0 any, o1 any, l1 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	op0 := alHead(o0)
	dst := func() any { if pairp(o1) { return nth(1, o1) }; return -1 }()
	r := func() any { if pairp(o1) { return nth(2, o1) }; return -1 }()
	if (pairp(o1) &&
		(alHead(o1) == 1) &&
		(!(dst == r)) &&
		(!(dst == 4)) &&
		(!(dst == 5)) &&
		(!(r == 4)) &&
		(!(r == 5)) &&
		((l1 & alWrap(alShl(1, r))) == 0) &&
		((op == 11) || (op == 12)) &&
		(nth(1, ins) == r) &&
		(!(pairp(rem) && (alHead(alHead(rem)) == 15) && (nth(1, alHead(rem)) == r))) &&
		((l1 & 65536) == 0) &&
		((op0 == 1) || (op0 == 2) || (op0 == 4) || (op0 == 14)) &&
		(!(nth(1, o0) == r)) &&
		(!(nth(1, o0) == dst)) &&
		((op0 == 4) || (!(nth(2, o0) == r))) &&
		alTruthy(xaBeX64I32Fits(func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()))) {
		disp := func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()
		nins := func() any { if (disp == 0) { return []any{1, dst, r} }; return []any{14, dst, r, disp} }()
		lMid := xaBeX64LvStep(nins, l1, lblToBid, liveInM, callArityM, retMask)
		nlive := xaBeX64LvStep(o0, lMid, lblToBid, liveInM, callArityM, retMask)
		return []any{
			nlive,
			alCons(o0, alCons(nins, alTail(alTail(out)))),
			alCons(lMid, alCons(l1, alTail(alTail(outLives)))),
		}
	} else {
		pr := xaBeX64LvProdDst(ins)
		if ((pr < 0) || (pr == 4) || (pr == 5) || alTruthy(xaBeX64LvStkI32P(ins, rem))) {
			return nil
		} else {
			return xaBeX64LvRetargetScan(ins, pr, out, outLives, 0, 3, nil, lblToBid, liveInM, callArityM, retMask)
		}
	}
}

// Return the 16-bit GPR read/write mask for a straight-line instruction with no implicit GPRs, or -1 otherwise.
func xaBeX64LvStraightRwMask(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 1, 2, 14, 22, 23, 24, 25, 26, 27, 28, 263, 37, 38, 56, 69, 77, 78, 189, 135, 139, 143, 245, 261, 163:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 4, 10, 11, 12, 13, 15, 16, 31, 32, 33, 34, 35, 36, 61, 62, 70, 80, 84, 93, 96, 98, 107, 115, 122, 128, 132, 137, 183, 138, 207, 141, 142, 151:
		return alWrap(alShl(1, nth(1, ins)))
	case 71, 79, 81, 92, 95, 97, 106, 111, 114, 121, 126, 127, 134, 140, 171:
		return alWrap(alShl(1, nth(2, ins)))
	case 3, 39, 136, 144:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 40, 41, 42, 43, 44, 187, 45, 188, 190, 120, 148, 246, 247, 248:
		return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 196, 197, 210:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 211:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 76, 145:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 150:
		return 0
	default:
		return -1
	}
}

// True when `(145 w r r)` is followed within `steps` straight-line instructions not touching `r` by an equal-or-narrower
// store of `r` (not using `r` as base or index) after which `r` is dead in `ls`.
// local
func xaBeX64LvDeadSextP(w any, r any, xs any, ls any, steps any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		xop := alHead(x)
		rbit := alWrap(alShl(1, r))
		if (((xop == 39) || ((xop == 144) && (w >= 16)) || ((xop == 136) && (w >= 32))) &&
			(nth(3, x) == r) &&
			(!(nth(1, x) == r))) {
			return ((lx & rbit) == 0)
		} else if (((xop == 41) || (((xop == 43) || (xop == 248)) && (w >= 32))) &&
			(nth(3, x) == r) &&
			(!(nth(1, x) == r)) &&
			(!(nth(2, x) == r))) {
			return ((lx & rbit) == 0)
		} else if (steps <= 0) {
			return nil
		} else {
			rw := xaBeX64LvStraightRwMask(x)
			if ((rw >= 0) && ((rw & rbit) == 0)) {
				return xaBeX64LvDeadSextP(w, r, alTail(xs), alTail(ls), alWrap((steps - 1)))
			} else {
				return nil
			}
		}
	}
}

// Return the GPR tested against zero by `(28 r r)` or `(10 r 0)`, or -1 otherwise.
// local
func xaBeX64LvNzTestReg(ins any) any {
	op := alHead(ins)
	if ((op == 28) && (nth(1, ins) == nth(2, ins))) {
		return nth(1, ins)
	} else if ((op == 10) && numberp(nth(2, ins)) && (nth(2, ins) == 0)) {
		return nth(1, ins)
	} else {
		return -1
	}
}

// True when `(xs, ls)` begins with `mov $imm, r11; bsf/bsr dst, src; cmove dst, r11` with `src/dst != r11` and `r11` dead after `cmove`.
// local
func xaBeX64LvCtzGuardMatchP(src any, xs any, ls any) any {
	if ((src >= 0) && (!(src == 11)) && pairp(xs) && pairp(alTail(xs)) && pairp(alTail(alTail(xs)))) {
		x0 := nth(0, xs)
		x1 := nth(1, xs)
		x2 := nth(2, xs)
		l2 := nth(2, ls)
		return alAnd(
			(alHead(x0) == 4),
			func() any {
				return alAnd(
					(nth(1, x0) == 11),
					func() any {
						return alAnd(
							((alHead(x1) == 78) || (alHead(x1) == 139)),
							func() any {
								return alAnd(
									(nth(2, x1) == src),
									func() any {
										return func() any {
											dst := nth(1, x1)
											return ((!(dst == 11)) &&
												(alHead(x2) == 76) &&
												alEqual(nth(1, x2), "e") &&
												(nth(2, x2) == dst) &&
												(nth(3, x2) == 11) &&
												((l2 & 2048) == 0))
										}()
									},
								)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Drop redundant `mov $imm, r11; ...; cmove dst, r11` around `bsf`/`bsr` immediately after `test/cmp src, 0; je lbl`.
// local
func xaBeX64LvRwNzCtz(ins any, rem any, o0 any, o0Op any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	src := xaBeX64LvNzTestReg(ins)
	if ((src >= 0) &&
		((o0Op == 5) || (o0Op == 6)) &&
		alEqual(nth(1, o0), "e") &&
		alTruthy(xaBeX64LvCtzGuardMatchP(src, alTail(out), alTail(outLives)))) {
		o2 := nth(2, out)
		l3 := nth(3, outLives)
		tailO := alTail(alTail(alTail(alTail(out))))
		tailL := alTail(alTail(alTail(alTail(outLives))))
		l0New := xaBeX64LvStep(o2, l3, lblToBid, liveInM, callArityM, retMask)
		lIns := xaBeX64LvStep(o0, l0New, lblToBid, liveInM, callArityM, retMask)
		nlive := xaBeX64LvStep(ins, lIns, lblToBid, liveInM, callArityM, retMask)
		return []any{
			rem,
			nlive,
			alCons(ins, alCons(o0, alCons(o2, tailO))),
			alCons(lIns, alCons(l0New, alCons(l3, tailL))),
		}
	} else {
		return nil
	}
}

// Finalize a rewritten block, stripping a leading `mov $imm, r11; ...; cmove dst, r11` when `nz-r` is proven non-zero on entry.
// local
func xaBeX64LvFinishBlk(nzR any, out any, outLives any) any {
	if alTruthy(xaBeX64LvCtzGuardMatchP(nzR, out, outLives)) {
		return alCons(nth(1, out), alTail(alTail(alTail(out))))
	} else {
		return out
	}
}

// Live-in mask of local jump target `lbl`, or -1 when it is not a block of this function or liveness is unsolved.
func xaBeX64LvTgtIn(lbl any, lblToBid any, liveInM any) any {
	tbid := func() any { if ((liveInM == nil) || (lblToBid == nil)) { return nil }; return alGet(lblToBid, lbl) }()
	if (tbid == nil) {
		return -1
	} else {
		v := xaBeX64LvGet(liveInM, tbid)
		if (v == nil) {
			return 0
		} else {
			return v
		}
	}
}

// True when RFLAGS (bit 65536) is dead at jump target `lbl` (local block or external non-local ABI/trap label).
func xaBeX64LvTgtFlDeadP(lbl any, lblToBid any, liveInM any) any {
	tin := xaBeX64LvTgtIn(lbl, lblToBid, liveInM)
	if (tin >= 0) {
		return ((tin & 65536) == 0)
	} else {
		return (!alTruthy(xaBeX64PeepLocalLblP(lbl)))
	}
}

// True when flags consumer `o0` (jcc, setcc or cmovcc) reads only ZF or SF (`e`, `ne`, `s`, `ns`) and RFLAGS is dead
// after it on every path (`l0` = live after `o0`; a jcc needs a local or external target whose live-in lacks RFLAGS).
// local
func xaBeX64LvZsUseP(o0 any, l0 any, lblToBid any, liveInM any) any {
	return alAnd(
		((l0 & 65536) == 0),
		func() any {
			return alAnd(
				func() any {
					cc := nth(1, o0)
					return (alEqual(cc, "e") || alEqual(cc, "ne") || alEqual(cc, "s") || alEqual(cc, "ns"))
				}(),
				func() any {
					return func() any {
						__xar_case_k := alHead(o0)
						switch __xar_case_k {
						case 5, 6:
							return xaBeX64LvTgtFlDeadP(nth(2, o0), lblToBid, liveInM)
						case 76, 140:
							return true
						default:
							return nil
						}
					}()
				},
			)
		},
	)
}

// True when `p` leaves ZF and SF exactly as `test r, r` on its 64-bit result in `r` would: add, sub, and, or, xor, neg,
// or a shift by a count that is nonzero mod 64 (a zero count leaves RFLAGS untouched). Immediate forms with a zero
// operand are excluded because the assembler peepholes may delete them; `imul` leaves ZF and SF undefined.
// local
func xaBeX64LvZsSrcP(p any, r any) any {
	return alAnd(
		pairp(p),
		func() any {
			return func() any {
				__xar_case_k := alHead(p)
				switch __xar_case_k {
				case 23, 24, 25, 26, 27, 61:
					return (nth(1, p) == r)
				case 11, 12, 31, 32, 33:
					return ((nth(1, p) == r) && numberp(nth(2, p)) && (!(alEqual(nth(2, p), 0))))
				case 34, 35, 36:
					return ((nth(1, p) == r) && numberp(nth(2, p)) && (!((nth(2, p) & 63) == 0)))
				default:
					return nil
				}
			}()
		},
	)
}

// `shr t, 63` (after an optional `mov t, r`) right before `test t, t` whose jcc `o0` reads ZF only: when `t` is dead
// after the jcc on both paths, returns `(cons src rest)` (the register whose sign bit the jcc can test directly and the
// instructions before the idiom), else nil.
// local
func xaBeX64LvSignSrc(tr any, rem any, o0 any, l0 any, lblToBid any, liveInM any) any {
	p := alHead(rem)
	if (((alHead(o0) == 5) || (alHead(o0) == 6)) &&
		(alEqual(nth(1, o0), "e") || alEqual(nth(1, o0), "ne")) &&
		(alHead(p) == 35) &&
		(nth(1, p) == tr) &&
		alEqual(nth(2, p), 63) &&
		((l0 & alWrap(alShl(1, tr))) == 0) &&
		((xaBeX64LvTgtIn(nth(2, o0), lblToBid, liveInM) & alWrap(alShl(1, tr))) == 0)) {
		q := func() any { if pairp(alTail(rem)) { return nth(1, rem) }; return nil }()
		if (pairp(q) &&
			(alHead(q) == 1) &&
			(nth(1, q) == tr) &&
			(!(nth(2, q) == tr)) &&
			(!(nth(2, q) == 4)) &&
			(!(nth(2, q) == 5))) {
			return alCons(nth(2, q), alTail(alTail(rem)))
		} else {
			return alCons(tr, alTail(rem))
		}
	} else {
		return nil
	}
}

// Zero-test elision at `ins` = `test r, r` / `cmp r, 0` feeding only the ZF/SF consumer `o0`: the test vanishes when
// the instruction before it already set ZF and SF from `r`, and `mov t, r; shr t, 63; test t, t; jne/je L` with `t`
// dead becomes `test r, r; js/jns L`. Returns the rewrite continuation `(rem live out out-lives)` or nil.
// local
func xaBeX64LvRwTestElide(ins any, rem any, live any, o0 any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := xaBeX64LvNzTestReg(ins)
	if ((r < 0) ||
		(r == 4) ||
		(r == 5) ||
		(!pairp(rem)) ||
		(!(alTruthy(xaBeX64LvZsUseP(o0, l0, lblToBid, liveInM))))) {
		return nil
	} else {
		sg := xaBeX64LvSignSrc(r, rem, o0, l0, lblToBid, liveInM)
		if (!(sg == nil)) {
			nt := []any{28, alHead(sg), alHead(sg)}
			nj := []any{
				alHead(o0),
				func() any { if alEqual(nth(1, o0), "ne") { return "s" }; return "ns" }(),
				nth(2, o0),
			}
			lj := xaBeX64LvStep(nj, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{
				alTail(sg),
				xaBeX64LvStep(nt, lj, lblToBid, liveInM, callArityM, retMask),
				alCons(nt, alCons(nj, alTail(out))),
				alCons(lj, alCons(l0, alTail(outLives))),
			}
		} else if alTruthy(xaBeX64LvZsSrcP(alHead(rem), r)) {
			return []any{rem, live, out, outLives}
		} else {
			return nil
		}
	}
}

// Zero-test rewrites at `ins` = `test r, r` / `cmp r, 0`: the guarded `bsf`/`bsr` cleanup, else zero-test elision.
// local
func xaBeX64LvRwTest(ins any, rem any, live any, o0 any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	h := xaBeX64LvRwNzCtz(
		ins,
		rem,
		o0,
		alHead(o0),
		out,
		outLives,
		lblToBid,
		liveInM,
		callArityM,
		retMask,
	)
	if (h == nil) {
		return xaBeX64LvRwTestElide(
			ins,
			rem,
			live,
			o0,
			l0,
			out,
			outLives,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
		)
	} else {
		return h
	}
}

// Merge label `lbl`'s incoming non-zero register provenance (`r >= 0` or `-1` for mixed/poisoned) into `m`.
// local
func xaBeX64LvNzLblMerge(m any, lbl any, r any) any {
	cur := alGet(m, lbl)
	if (cur == nil) {
		return alPut(m, lbl, r)
	} else if (cur == r) {
		return m
	} else {
		return alPut(m, lbl, -1)
	}
}

// Scan one block's reversed instructions for `test/cmp r, 0; jne lbl` provenance, poisoning all other label uses;
// returns `nil` if an indirect `jmp-r` (op 60) is present.
// local
func xaBeX64LvNzScanRev(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		__xar_case_k := op
		switch __xar_case_k {
		case 60:
			return nil
		case 5, 6:
			r := func() any { if (alEqual(nth(1, ins), "ne") && pairp(rest)) { return xaBeX64LvNzTestReg(alHead(rest)) }; return -1 }()
			return xaBeX64LvNzScanRev(rest, xaBeX64LvNzLblMerge(m, nth(2, ins), r))
		case 7, 8, 9, 17, 47:
			return xaBeX64LvNzScanRev(rest, alPut(m, nth(1, ins), -1))
		case 15, 16, 180:
			return xaBeX64LvNzScanRev(rest, alPut(m, nth(2, ins), -1))
		default:
			return xaBeX64LvNzScanRev(rest, m)
		}
	}
}

// Build a map from local labels to a GPR guaranteed non-zero on every incoming edge, or `nil` if indirect jumps exist.
// local
func xaBeX64LvNzLbls(blks any, i any, nb any, m any) any {
	if (i >= nb) {
		return m
	} else {
		m1 := xaBeX64LvNzScanRev(alVecRef(alVecRef(blks, i), 2), m)
		if (m1 == nil) {
			return nil
		} else {
			return xaBeX64LvNzLbls(blks, alWrap((i + 1)), nb, m1)
		}
	}
}

// Per-opcode backward liveness folds for `xa-be-x64-lv-rewrite-blk`, falling through to `xa-be-x64-lv-rw-extra`.
// local
func xaBeX64LvRwOp(ins any, op any, rem any, live any, o0 any, o0Op any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any, localSlotM any) any {
	hit := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case 10, 28:
			return xaBeX64LvRwTest(ins, rem, live, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		case 140:
			return xaBeX64LvRwSetcc(ins, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		case 38, 40, 135, 42:
			r := nth(1, ins)
			if ((op == 42) &&
				(o0Op == 145) &&
				(nth(1, o0) == 32) &&
				(nth(3, o0) == r) &&
				((nth(2, o0) == r) || ((l0 & alWrap(alShl(1, r))) == 0))) {
				nd := nth(2, o0)
				nins := func() any { if pairp(alTail(alTail(alTail(alTail(ins))))) { return []any{120, nd, nth(2, ins), nth(3, ins), nth(4, ins)} }; return []any{120, nd, nth(2, ins), nth(3, ins)} }()
				return []any{
					rem,
					xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask),
					alCons(nins, alTail(out)),
					alCons(l0, alTail(outLives)),
				}
			} else if ((o0Op == 34) &&
				(nth(1, o0) == r) &&
				(!(r == 4)) &&
				(!(r == 5)) &&
				numberp(nth(2, o0)) &&
				(nth(2, o0) >= 1) &&
				(nth(2, o0) <= 3)) {
				k := nth(2, o0)
				ch := xaBeX64LvShlCmpChain(
					r,
					k,
					alWrap((alWrap(alShl(1, k)) - 1)),
					alTail(out),
					alTail(outLives),
					lblToBid,
					liveInM,
					8,
					nil,
				)
				if (ch == nil) {
					return nil
				} else {
					res := xaBeX64LvPrependRewritten(
						xaAppendFast(nth(0, ch), []any{ins}),
						nth(1, ch),
						nth(2, ch),
						nth(3, ch),
						lblToBid,
						liveInM,
						callArityM,
						retMask,
					)
					return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
				}
			} else {
				return nil
			}
		case 15:
			r := nth(1, ins)
			if (((l0 & alWrap(alShl(1, r))) == 0) &&
				(((o0Op == 2) && (nth(2, o0) == r) && (nth(3, o0) == 0)) ||
					((o0Op == 3) &&
						(nth(1, o0) == r) &&
						(nth(2, o0) == 0) &&
						(!(nth(3, o0) == r)) &&
						(!(nth(3, o0) == 11)) &&
						((l0 & 2048) == 0)))) {
				lbl := nth(2, ins)
				nins := func() any { if (o0Op == 2) { return []any{16, nth(1, o0), lbl} }; return []any{17, lbl, nth(3, o0)} }()
				nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
				return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
			} else {
				return nil
			}
		case 11, 12:
			d := nth(1, ins)
			dp := func() any { if (op == 11) { return nth(2, ins) }; return alWrap((0 - nth(2, ins))) }()
			if ((o0Op == 23) &&
				(nth(1, o0) == d) &&
				(!(d == 4)) &&
				(!(d == 5)) &&
				alTruthy(func() any {
					s := nth(2, o0)
					return ((!(s == d)) && (!(s == 4)) && (!(s == 5)))
				}()) &&
				((l0 & 65536) == 0) &&
				alTruthy(xaBeX64I32Fits(dp))) {
				f := []any{148, d, d, nth(2, o0), 0, dp}
				return []any{
					rem,
					xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
					alCons(f, alTail(out)),
					alCons(l0, alTail(outLives)),
				}
			} else {
				return nil
			}
		case 14:
			return xaBeX64LvRwLea(ins, rem, o0, o0Op, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		case 23:
			f := xaBeX64LvFoldAddSib(nth(1, ins), nth(2, ins), o0, l0)
			if (f == nil) {
				return nil
			} else {
				return []any{
					rem,
					xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
					alCons(f, alTail(out)),
					alCons(l0, alTail(outLives)),
				}
			}
		case 34:
			f := xaBeX64LvFoldShlAdd(nth(1, ins), nth(2, ins), o0, l0)
			if (f == nil) {
				return nil
			} else {
				return []any{
					rem,
					xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
					alCons(f, alTail(out)),
					alCons(l0, alTail(outLives)),
				}
			}
		case 148:
			f := xaBeX64LvFoldLeasib(ins, o0, l0)
			if (f == nil) {
				return nil
			} else {
				return []any{
					rem,
					xaBeX64LvStep(f, l0, lblToBid, liveInM, callArityM, retMask),
					alCons(f, alTail(out)),
					alCons(l0, alTail(outLives)),
				}
			}
		case 1:
			return xaBeX64LvRwMov(ins, rem, o0, o0Op, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		default:
			return nil
		}
	}()
	if (!(hit == nil)) {
		return hit
	} else {
		return xaBeX64LvRwExtra(
			ins,
			op,
			rem,
			o0,
			o0Op,
			l0,
			out,
			outLives,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
			localSlotM,
		)
	}
}

// Rewrite one basic block backwards using exact 17-bit liveness (`out-lives` parallels `out`, holding the exact
// live-after mask of each instruction in `out`): dead-def deletion, zero-idiom `xor32`, dead-dst `and->test`,
// `setcc+movzx+test+jcc/cmovcc` collapse, zero-test elision, `lea`/`add`/`shl`/`lea-sib` SIB folding, multi-cmp
// `movzx/movl+shl+cmp` elision, spill-cache promotion, emergency-scratch elimination, and producer-to-copy retargeting.
func xaBeX64LvRewriteBlk(revInsts any, live any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any, safeSlotMin any, nzR any, localSlotM any) any {
	if (revInsts == nil) {
		return xaBeX64LvFinishBlk(nzR, out, outLives)
	} else {
		ins0 := alHead(revInsts)
		rem := alTail(revInsts)
		op0In := alHead(ins0)
		ins := func() any {
			if ((op0In == 4) && alEqual(nth(2, ins0), 0) && ((live & 65536) == 0)) {
				return []any{163, nth(1, ins0), nth(1, ins0)}
			} else if ((op0In == 31) &&
				alTruthy(func() any {
					r := nth(1, ins0)
					imm := nth(2, ins0)
					return alAnd(
						(!(r == 4)),
						func() any {
							return alAnd(
								(!(r == 5)),
								func() any {
									return alAnd(
										alOr(
											((imm >= 0) && (imm <= 127)),
											func() any {
												return alAnd((!(r == 0)), func() any { return xaBeX64I32Fits(imm) })
											},
										),
										func() any {
											return (((live & alWrap(alShl(1, r))) == 0) && (!((live & 65536) == 0)))
										},
									)
								},
							)
						},
					)
				}())) {
				return []any{13, nth(1, ins0), nth(2, ins0)}
			} else if ((op0In == 26) &&
				(!(nth(1, ins0) == 4)) &&
				(!(nth(1, ins0) == 5)) &&
				((live & alWrap(alShl(1, nth(1, ins0)))) == 0) &&
				(!((live & 65536) == 0))) {
				return []any{28, nth(1, ins0), nth(2, ins0)}
			} else if ((op0In == 77) &&
				((live & 65536) == 0) &&
				alTruthy(func() any {
					d := nth(1, ins0)
					s := nth(2, ins0)
					return ((!(d == 4)) &&
						(!(d == 5)) &&
						(!(s == 4)) &&
						(!(s == 5)) &&
						(!((s & 7) == 4)) &&
						(xaBeX64MulLeaSc(nth(3, ins0)) > 0))
				}())) {
				return []any{148, nth(1, ins0), nth(2, ins0), nth(2, ins0), xaBeX64MulLeaSc(nth(3, ins0)), 0}
			} else {
				return ins0
			}
		}()
		op := alHead(ins)
		if ((alTruthy(xaBeX64LvDeadDefP(ins, live)) && (!(alTruthy(xaBeX64LvStkI32P(ins, rem))))) ||
			((op == 3) &&
				(!(localSlotM == nil)) &&
				(nth(1, ins) == 5) &&
				alHas(localSlotM, nth(2, ins)) &&
				alTruthy(xaBeX64LvLocalSlotDeadP(out, nth(2, ins)))) ||
			((op == 145) &&
				(nth(2, ins) == nth(3, ins)) &&
				alTruthy(func() any {
					w := nth(1, ins)
					return alAnd(
						((w == 8) || (w == 16) || (w == 32)),
						func() any {
							return xaBeX64LvDeadSextP(w, nth(2, ins), out, outLives, 8)
						},
					)
				}()))) {
			return xaBeX64LvRewriteBlk(
				rem,
				live,
				out,
				outLives,
				lblToBid,
				liveInM,
				callArityM,
				retMask,
				safeSlotMin,
				nzR,
				localSlotM,
			)
		} else if (out == nil) {
			nlive := xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask)
			return xaBeX64LvRewriteBlk(
				rem,
				nlive,
				alCons(ins, out),
				alCons(live, outLives),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
				safeSlotMin,
				nzR,
				localSlotM,
			)
		} else {
			o0 := alHead(out)
			o0Op := alHead(o0)
			l0 := alHead(outLives)
			resSp := func() any {
				if ((o0Op == 3) &&
					(!(safeSlotMin == nil)) &&
					(nth(1, o0) == 5) &&
					(nth(3, o0) == 11) &&
					(nth(2, o0) < 0) &&
					(nth(2, o0) >= safeSlotMin) &&
					((l0 & 2048) == 0) &&
					(!((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) >= 16))) &&
					(!(xaBeX64LvRetargetProd(ins, 11, 10, true) == nil))) {
					return xaBeX64LvScFind(alTail(out), alTail(outLives), nth(2, o0), 6, l0, nil)
				} else {
					return nil
				}
			}()
			if (!(resSp == nil)) {
				off := nth(2, o0)
				rf := nth(0, resSp)
				rUse := nth(1, resSp)
				midRev := nth(2, resSp)
				lLd := nth(3, resSp)
				tailO := nth(4, resSp)
				tailL := nth(5, resSp)
				insRw := xaBeX64LvRetargetProd(ins, 11, rf, true)
				o0Rw := []any{3, 5, off, rf}
				preRev := func() any { if (rf == rUse) { return midRev }; return alCons([]any{1, rUse, rf}, midRev) }()
				allRev := func() any {
					w0 := xaAppendFast(preRev, []any{o0Rw})
					if alEq(insRw, alSym("drop")) {
						return w0
					} else {
						return xaAppendFast(w0, []any{insRw})
					}
				}()
				res := xaBeX64LvPrependRewritten(allRev, lLd, tailO, tailL, lblToBid, liveInM, callArityM, retMask)
				return xaBeX64LvRewriteBlk(
					rem,
					nth(0, res),
					nth(1, res),
					nth(2, res),
					lblToBid,
					liveInM,
					callArityM,
					retMask,
					safeSlotMin,
					nzR,
					localSlotM,
				)
			} else {
				opHit := xaBeX64LvRwOp(
					ins,
					op,
					rem,
					live,
					o0,
					o0Op,
					l0,
					out,
					outLives,
					lblToBid,
					liveInM,
					callArityM,
					retMask,
					localSlotM,
				)
				if (!(opHit == nil)) {
					return xaBeX64LvRewriteBlk(
						nth(0, opHit),
						nth(1, opHit),
						nth(2, opHit),
						nth(3, opHit),
						lblToBid,
						liveInM,
						callArityM,
						retMask,
						safeSlotMin,
						nzR,
						localSlotM,
					)
				} else {
					mv1 := func() any { if (o0Op == 1) { return xaBeX64LvTryMovNext(ins, op, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask) }; return nil }()
					if (!(mv1 == nil)) {
						return xaBeX64LvRewriteBlk(
							nth(0, mv1),
							nth(1, mv1),
							nth(2, mv1),
							nth(3, mv1),
							lblToBid,
							liveInM,
							callArityM,
							retMask,
							safeSlotMin,
							nzR,
							localSlotM,
						)
					} else {
						mv2 := func() any {
							if pairp(alTail(out)) {
								return xaBeX64LvTryMovNext2(
									ins,
									op,
									rem,
									o0,
									nth(1, out),
									nth(1, outLives),
									out,
									outLives,
									lblToBid,
									liveInM,
									callArityM,
									retMask,
								)
							} else {
								return nil
							}
						}()
						if (!(mv2 == nil)) {
							return xaBeX64LvRewriteBlk(
								rem,
								nth(0, mv2),
								nth(1, mv2),
								nth(2, mv2),
								lblToBid,
								liveInM,
								callArityM,
								retMask,
								safeSlotMin,
								nzR,
								localSlotM,
							)
						} else {
							nlive := func() any { if ((op == 140) && (o0Op == 141) && (nth(1, o0) == nth(2, ins))) { return ((l0 & (131071 ^ alWrap(alShl(1, nth(2, ins))))) | 65536) }; return xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask) }()
							return xaBeX64LvRewriteBlk(
								rem,
								nlive,
								alCons(ins, out),
								alCons(live, outLives),
								lblToBid,
								liveInM,
								callArityM,
								retMask,
								safeSlotMin,
								nzR,
								localSlotM,
							)
						}
					}
				}
			}
		}
	}
}

// Setcc-after-movzx-rb peephole: when the current `setcc r` is followed by a `movzx r, r` and a test/jcc on r,
// collapse into a direct `jcc` (materializing fallthrough constant 0/1 after `jcc` when `r` is dead at target for
// macro-fusion, or propagating through a subsequent `cmov`).
func xaBeX64LvRwSetcc(ins any, rem any, o0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if ((alHead(o0) == 141) && (nth(1, o0) == nth(2, ins))) {
		r := nth(2, ins)
		if (pairp(alTail(out)) &&
			pairp(alTail(alTail(out))) &&
			alTruthy(func() any {
				o1 := nth(1, out)
				o2 := nth(2, out)
				l2 := nth(2, outLives)
				return alAnd(
					(((alHead(o1) == 28) && (nth(1, o1) == r) && (nth(2, o1) == r)) ||
						((alHead(o1) == 10) && (nth(1, o1) == r) && alEqual(nth(2, o1), 0))),
					func() any {
						return alAnd(
							((alHead(o2) == 5) || (alHead(o2) == 6)),
							func() any {
								return alAnd(
									(alEqual(nth(1, o2), "e") || alEqual(nth(1, o2), "ne")),
									func() any {
										return alAnd(
											alOr(alEqual(nth(1, o2), "ne"), func() any { return xaBeX64InvertibleCcP(nth(1, ins)) }),
											func() any {
												return alAnd(
													((l2 & 65536) == 0),
													func() any {
														return xaBeX64LvTgtFlDeadP(nth(2, o2), lblToBid, liveInM)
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
			}())) {
			o2 := nth(2, out)
			l1 := nth(1, outLives)
			l2 := nth(2, outLives)
			cc := nth(1, ins)
			effCc := func() any { if alEqual(nth(1, o2), "e") { return xaBeX64InvertCc(cc) }; return cc }()
			njcc := []any{alHead(o2), effCc, nth(2, o2)}
			tailO := alTail(alTail(alTail(out)))
			tailL := alTail(alTail(alTail(outLives)))
			tin := xaBeX64LvTgtIn(nth(2, o2), lblToBid, liveInM)
			if ((l1 & alWrap(alShl(1, r))) == 0) {
				nlive := xaBeX64LvStep(njcc, l2, lblToBid, liveInM, callArityM, retMask)
				return []any{rem, nlive, alCons(njcc, tailO), alCons(l2, tailL)}
			} else if ((tin >= 0) && ((tin & alWrap(alShl(1, r))) == 0) && (!(r == 4)) && (!(r == 5))) {
				fv := func() any { if alEqual(nth(1, o2), "e") { return 1 }; return 0 }()
				mi := func() any { if ((fv == 0) && ((l2 & 65536) == 0)) { return []any{163, r, r} }; return []any{4, r, fv} }()
				lm := xaBeX64LvStep(mi, l2, lblToBid, liveInM, callArityM, retMask)
				nlive := xaBeX64LvStep(njcc, lm, lblToBid, liveInM, callArityM, retMask)
				return []any{rem, nlive, alCons(njcc, alCons(mi, tailO)), alCons(lm, alCons(l2, tailL))}
			} else {
				lj := xaBeX64LvStep(njcc, l2, lblToBid, liveInM, callArityM, retMask)
				lzx := xaBeX64LvStep(o0, lj, lblToBid, liveInM, callArityM, retMask)
				nlive := ((lj & (131071 ^ alWrap(alShl(1, r)))) | 65536)
				return []any{
					rem,
					nlive,
					alCons(ins, alCons(o0, alCons(njcc, tailO))),
					alCons(lzx, alCons(lj, alCons(l2, tailL))),
				}
			}
		} else {
			ex := xaBeX64LvRwSetccExtra(ins, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask)
			if (!(ex == nil)) {
				return ex
			} else {
				m := xaBeX64LvFindCmovPre(r, alTail(out), alTail(outLives), 2, nil)
				if ((m == nil) ||
					(alEqual(nth(1, nth(2, m)), "e") && (!(alTruthy(xaBeX64InvertibleCcP(nth(1, ins))))))) {
					return nil
				} else {
					preTs := nth(0, m)
					postTs := nth(1, m)
					cmov := nth(2, m)
					lCmov := nth(3, m)
					tailO := nth(4, m)
					tailL := nth(5, m)
					effCc := func() any { if alEqual(nth(1, cmov), "e") { return xaBeX64InvertCc(nth(1, ins)) }; return nth(1, ins) }()
					cmovRw := []any{76, effCc, nth(2, cmov), nth(3, cmov)}
					revSeq := alCons(cmovRw, xaAppendFast(reverse(postTs), reverse(preTs)))
					res := xaBeX64LvPrependRewritten(revSeq, lCmov, tailO, tailL, lblToBid, liveInM, callArityM, retMask)
					return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
				}
			}
		}
	} else {
		return nil
	}
}

// True when `o0` unconditionally overwrites `r` after reading it (so `mov r, s` can substitute `s` even if `r` is live).
// local
func xaBeX64LvMovOvwP(o0 any, o0Op any, r any) any {
	__xar_case_k := o0Op
	switch __xar_case_k {
	case 2, 14, 38, 135, 143, 245, 261, 40, 42, 44, 120, 148, 187, 246, 247, 56, 69, 77, 189:
		return (nth(1, o0) == r)
	case 145:
		return (nth(2, o0) == r)
	default:
		return nil
	}
}

// `mov r, s` peephole: fold `and r,m; cmp r,k; jcc` into `test s,m; jcc` (for k=0 or single-bit k=m) or
// `lea r,[s-k]; test r,m; jcc`, and substitute source `s` into `o0` when `r` dies or `o0` overwrites `r`.
func xaBeX64LvRwMov(ins any, rem any, o0 any, o0Op any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := nth(1, ins)
	s := nth(2, ins)
	if ((!(r == s)) &&
		(!(r == 4)) &&
		(!(r == 5)) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		(o0Op == 31) &&
		(nth(1, o0) == r) &&
		numberp(nth(2, o0)) &&
		pairp(alTail(out)) &&
		pairp(alTail(alTail(out))) &&
		alTruthy(func() any {
			o1 := nth(1, out)
			o2 := nth(2, out)
			l1 := nth(1, outLives)
			l2 := nth(2, outLives)
			return alAnd(
				(alHead(o1) == 10),
				func() any {
					return alAnd(
						(nth(1, o1) == r),
						func() any {
							return alAnd(
								numberp(nth(2, o1)),
								func() any {
									return alAnd(
										((l1 & alWrap(alShl(1, r))) == 0),
										func() any {
											return alAnd(
												((alHead(o2) == 5) || (alHead(o2) == 6)),
												func() any {
													return alAnd(
														(alEqual(nth(1, o2), "e") || alEqual(nth(1, o2), "ne")),
														func() any {
															return alAnd(
																((l2 & 65536) == 0),
																func() any {
																	return xaBeX64LvTgtFlDeadP(nth(2, o2), lblToBid, liveInM)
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
		}())) {
		m := nth(2, o0)
		k := nth(2, nth(1, out))
		o2 := nth(2, out)
		l2 := nth(2, outLives)
		tailO := alTail(alTail(alTail(out)))
		tailL := alTail(alTail(alTail(outLives)))
		tok := alOr(
			((m >= 0) && (m <= 127)),
			func() any {
				return alAnd((!(s == 0)), func() any { return xaBeX64I32Fits(m) })
			},
		)
		if (alTruthy(tok) && (k == 0)) {
			nt := []any{13, s, m}
			lo2 := xaBeX64LvStep(o2, l2, lblToBid, liveInM, callArityM, retMask)
			nlive := xaBeX64LvStep(nt, lo2, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nt, alCons(o2, tailO)), alCons(lo2, alCons(l2, tailL))}
		} else if (alTruthy(tok) && (m > 0) && alEqual(k, m) && ((m & alWrap((m - 1))) == 0)) {
			nt := []any{13, s, m}
			nj := []any{alHead(o2), xaBeX64InvertCc(nth(1, o2)), nth(2, o2)}
			lo2 := xaBeX64LvStep(nj, l2, lblToBid, liveInM, callArityM, retMask)
			nlive := xaBeX64LvStep(nt, lo2, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nt, alCons(nj, tailO)), alCons(lo2, alCons(l2, tailL))}
		} else if ((m > 0) && (m <= 127) && ((m & alWrap((m + 1))) == 0) && (k > 0) && (k <= m)) {
			nlea := []any{14, r, s, alWrap((0 - k))}
			ntst := []any{13, r, m}
			lo2 := xaBeX64LvStep(o2, l2, lblToBid, liveInM, callArityM, retMask)
			ltst := xaBeX64LvStep(ntst, lo2, lblToBid, liveInM, callArityM, retMask)
			nlive := xaBeX64LvStep(nlea, ltst, lblToBid, liveInM, callArityM, retMask)
			return []any{
				rem,
				nlive,
				alCons(nlea, alCons(ntst, alCons(o2, tailO))),
				alCons(ltst, alCons(lo2, alCons(l2, tailL))),
			}
		} else {
			return nil
		}
	} else if ((!(r == s)) &&
		(!(r == 4)) &&
		(!(r == 5)) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		(((l0 & alWrap(alShl(1, r))) == 0) || alTruthy(xaBeX64LvMovOvwP(o0, o0Op, r)))) {
		nins := xaBeX64LvRwMovSubst(o0, o0Op, r, s, ((l0 & alWrap(alShl(1, r))) == 0))
		if (nins == nil) {
			return xaBeX64LvFoldMovRmwSt(r, s, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask)
		} else {
			nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
		}
	} else {
		return xaBeX64LvFoldMovRmwSt(r, s, rem, o0, out, outLives, lblToBid, liveInM, callArityM, retMask)
	}
}

// Attempt to rewrite `o0` by substituting source `s` for `r` (when `r` is dead in `l0`, or `o0` overwrites `r`).
func xaBeX64LvRwMovSubst(o0 any, o0Op any, r any, s any, rDeadP any) any {
	__xar_case_k := o0Op
	switch __xar_case_k {
	case 10, 13:
		if (alTruthy(rDeadP) && (nth(1, o0) == r)) {
			return []any{o0Op, s, nth(2, o0)}
		} else {
			return nil
		}
	case 31:
		if (alTruthy(rDeadP) &&
			(nth(1, o0) == r) &&
			(((nth(2, o0) >= 0) && (nth(2, o0) <= 127)) ||
				((!(s == 0)) && alTruthy(xaBeX64I32Fits(nth(2, o0)))))) {
			return []any{13, s, nth(2, o0)}
		} else {
			return nil
		}
	case 22, 28, 263:
		if (alTruthy(rDeadP) && ((nth(1, o0) == r) || (nth(2, o0) == r))) {
			return []any{
				o0Op,
				func() any { if (nth(1, o0) == r) { return s }; return nth(1, o0) }(),
				func() any { if (nth(2, o0) == r) { return s }; return nth(2, o0) }(),
			}
		} else {
			return nil
		}
	case 2, 14, 38, 135, 143, 245, 261:
		if ((nth(2, o0) == r) && (alTruthy(rDeadP) || (nth(1, o0) == r))) {
			return []any{o0Op, nth(1, o0), s, nth(3, o0)}
		} else {
			return nil
		}
	case 40, 42, 44, 120, 187, 246, 247:
		b := nth(2, o0)
		ix := nth(3, o0)
		if (((b == r) || (ix == r)) && (alTruthy(rDeadP) || (nth(1, o0) == r))) {
			nb := func() any { if (b == r) { return s }; return b }()
			nix := func() any { if (ix == r) { return s }; return ix }()
			t4 := alTail(alTail(alTail(alTail(o0))))
			if pairp(t4) {
				return []any{o0Op, nth(1, o0), nb, nix, alHead(t4)}
			} else {
				return []any{o0Op, nth(1, o0), nb, nix}
			}
		} else {
			return nil
		}
	case 148:
		b := nth(2, o0)
		ix := nth(3, o0)
		if (((b == r) || (ix == r)) && (alTruthy(rDeadP) || (nth(1, o0) == r))) {
			return []any{
				148,
				nth(1, o0),
				func() any { if (b == r) { return s }; return b }(),
				func() any { if (ix == r) { return s }; return ix }(),
				nth(4, o0),
				nth(5, o0),
			}
		} else {
			return nil
		}
	case 41, 43, 45, 188, 248:
		b := nth(1, o0)
		ix := nth(2, o0)
		v := nth(3, o0)
		if (alTruthy(rDeadP) && ((b == r) || (ix == r) || (v == r))) {
			nb := func() any { if (b == r) { return s }; return b }()
			nix := func() any { if (ix == r) { return s }; return ix }()
			nv := func() any { if (v == r) { return s }; return v }()
			t4 := alTail(alTail(alTail(alTail(o0))))
			if pairp(t4) {
				return []any{o0Op, nb, nix, nv, alHead(t4)}
			} else {
				return []any{o0Op, nb, nix, nv}
			}
		} else {
			return nil
		}
	case 3, 39, 136, 144:
		if (alTruthy(rDeadP) && ((nth(1, o0) == r) || (nth(3, o0) == r))) {
			return []any{
				o0Op,
				func() any { if (nth(1, o0) == r) { return s }; return nth(1, o0) }(),
				nth(2, o0),
				func() any { if (nth(3, o0) == r) { return s }; return nth(3, o0) }(),
			}
		} else {
			return nil
		}
	case 142:
		if (alTruthy(rDeadP) && (nth(1, o0) == r)) {
			return []any{142, s, nth(2, o0), nth(3, o0)}
		} else {
			return nil
		}
	case 23, 24, 25, 26, 27, 37:
		if (alTruthy(rDeadP) && (nth(2, o0) == r) && (!(nth(1, o0) == r))) {
			return []any{o0Op, nth(1, o0), s}
		} else {
			return nil
		}
	case 56, 69, 189:
		if ((nth(2, o0) == r) && (alTruthy(rDeadP) || (nth(1, o0) == r))) {
			return []any{o0Op, nth(1, o0), s}
		} else {
			return nil
		}
	case 78, 139:
		if (alTruthy(rDeadP) && (nth(2, o0) == r) && (!(nth(1, o0) == r))) {
			return []any{o0Op, nth(1, o0), s}
		} else {
			return nil
		}
	case 77:
		if ((nth(2, o0) == r) && (alTruthy(rDeadP) || (nth(1, o0) == r))) {
			return []any{77, nth(1, o0), s, nth(3, o0)}
		} else {
			return nil
		}
	case 76:
		if (alTruthy(rDeadP) && (nth(3, o0) == r) && (!(nth(2, o0) == r))) {
			return []any{76, nth(1, o0), nth(2, o0), s}
		} else {
			return nil
		}
	case 145:
		if ((nth(3, o0) == r) && (alTruthy(rDeadP) || (nth(2, o0) == r))) {
			return []any{145, nth(1, o0), nth(2, o0), s}
		} else {
			return nil
		}
	case 17:
		if (alTruthy(rDeadP) && (nth(2, o0) == r) && (!(s == 11))) {
			return []any{17, nth(1, o0), s}
		} else {
			return nil
		}
	case 71, 79, 92:
		if (alTruthy(rDeadP) && (nth(2, o0) == r)) {
			return []any{o0Op, nth(1, o0), s}
		} else {
			return nil
		}
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
		if (alTruthy(rDeadP) && (nth(2, o0) == r)) {
			return []any{o0Op, nth(1, o0), s, nth(3, o0)}
		} else {
			return nil
		}
	case 96, 98, 107, 115, 122, 128, 151:
		if (alTruthy(rDeadP) && (nth(1, o0) == r)) {
			return []any{o0Op, s, nth(2, o0), nth(3, o0)}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Rewrite from the last block to the first, prepending each rewritten body once.
// Keep the accumulated suffix out of the block rewriter so its local folds cannot cross labels.
// local
func xaBeX64LvEmitBlks(blks any, i any, nb any, lblToBid any, liveInM any, callArityM any, retMask any, safeSlotMin any, nzM any, localSlotM any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		blk := alVecRef(blks, i)
		next := alWrap((i + 1))
		ftRaw := func() any { if (alTruthy(alVecRef(blk, 3)) && (next < nb)) { return xaBeX64LvGet(liveInM, next) }; return nil }()
		liveOut := func() any { if (ftRaw == nil) { return 0 }; return ftRaw }()
		lbls := alVecRef(blk, 1)
		nzR := func() any {
			if ((!(nzM == nil)) &&
				(i > 0) &&
				(!(alTruthy(alVecRef(alVecRef(blks, alWrap((i - 1))), 3)))) &&
				pairp(lbls) &&
				(alTail(lbls) == nil) &&
				alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(lbls))))) {
				v := alGet(nzM, nth(1, alHead(lbls)))
				if (v == nil) {
					return -1
				} else {
					return v
				}
			} else {
				return -1
			}
		}()
		rwInsts := xaBeX64LvRewriteBlk(
			alVecRef(blk, 2),
			liveOut,
			nil,
			nil,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
			safeSlotMin,
			nzR,
			localSlotM,
		)
		return xaBeX64LvEmitBlks(
			blks,
			alWrap((i - 1)),
			nb,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
			safeSlotMin,
			nzM,
			localSlotM,
			xaAppendFast(lbls, xaAppendFast(rwInsts, acc)),
		)
	}
}

// Exact 17-bit (16 GPR + RFLAGS) backward liveness and dead-def/copy-retarget optimization over one function's IR,
// stripping unreferenced local labels inline (preserving `cold-first`), fast-pathing single-block leaf functions,
// seeding `mv-ret-p` so `raw-mv` and multi-return `no-tc` functions keep `rdx`/`rcx`/`r8` live at `ret`,
// and using pre-summarized O(1) block fixpoint sweeps for multi-block functions.
func xaBeX64LivenessOptR3(irList any, refM any, coldFirst any, callArityM any, safeSlotMin any, mvRetP any) any {
	if (irList == nil) {
		return irList
	} else {
		dcl := xaBeX64LvDupColdLoad(irList, refM, coldFirst)
		ir0 := alHead(dcl)
		ref0 := alTail(dcl)
		lslots := xaBeX64LvLocalSlots(ir0, safeSlotMin)
		sp := xaBeX64LvSplit(ir0, ref0, coldFirst, 0, nil, nil, nil, mvRetP, nil, map[any]any{})
		blksRaw := nth(0, sp)
		lblToBid := nth(1, sp)
		retMask := func() any { if alTruthy(nth(2, sp)) { return 61759 }; return 61497 }()
		if (blksRaw == nil) {
			return ir0
		} else if ((alTail(blksRaw) == nil) && (!(alTruthy(alAt(alHead(blksRaw), 4))))) {
			b0 := alHead(blksRaw)
			rev0 := alVecRef(b0, 2)
			lop := func() any { if pairp(rev0) { return alHead(alHead(rev0)) }; return -1 }()
			selfJmp := (((lop == 7) || (lop == 8)) && alHas(lblToBid, nth(1, alHead(rev0))))
			if (!alTruthy(selfJmp)) {
				rw0 := xaBeX64LvRewriteBlk(
					rev0,
					0,
					nil,
					nil,
					lblToBid,
					nil,
					callArityM,
					retMask,
					safeSlotMin,
					-1,
					lslots,
				)
				return xaAppendFast(alVecRef(b0, 1), rw0)
			} else {
				blks := xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, nil)
				liveInM := xaBeX64LvSolve(blks, 1)
				if (liveInM == nil) {
					return ir0
				} else {
					return xaBeX64LvEmitBlks(
						blks,
						0,
						1,
						lblToBid,
						liveInM,
						callArityM,
						retMask,
						safeSlotMin,
						nil,
						lslots,
						nil,
					)
				}
			}
		} else {
			blks := xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, nil)
			nb := alLen(blks)
			liveInM := xaBeX64LvSolve(blks, nb)
			if (liveInM == nil) {
				return ir0
			} else {
				nzM := func() any { if (nb > 1) { return xaBeX64LvNzLbls(blks, 0, nb, map[any]any{}) }; return nil }()
				outIr := xaBeX64LvEmitBlks(
					blks,
					alWrap((nb - 1)),
					nb,
					lblToBid,
					liveInM,
					callArityM,
					retMask,
					safeSlotMin,
					nzM,
					lslots,
					nil,
				)
				s1 := xaBeX64LvSinkSetccCold(outIr, coldFirst, lblToBid, liveInM)
				return xaBeX64LvSinkRotLoops(s1, coldFirst, safeSlotMin, lblToBid, liveInM, callArityM, retMask)
			}
		}
	}
}

// Backwards-compatible 5-argument liveness pass entry point (`mv-ret-p` inferred from TC ops only).
func xaBeX64LivenessOptR2(irList any, refM any, coldFirst any, callArityM any, safeSlotMin any) any {
	return xaBeX64LivenessOptR3(irList, refM, coldFirst, callArityM, safeSlotMin, nil)
}

// Backwards-compatible 4-argument liveness pass entry point (spill-cache promotion disabled).
func xaBeX64LivenessOptEx(irList any, refM any, coldFirst any, callArityM any) any {
	return xaBeX64LivenessOptR2(irList, refM, coldFirst, callArityM, nil)
}

// Backwards-compatible 1-argument liveness pass entry point.
func xaBeX64LivenessOpt(irList any) any {
	return xaBeX64LivenessOptEx(irList, nil, nil, nil)
}

// Copy the unchanged run up to `stop` onto the reversed edited prefix, only when an edit needs it.
// local
func xaBeX64BrFlush(xs any, stop any, acc any) any {
	if alEq(xs, stop) {
		return acc
	} else {
		return xaBeX64BrFlush(alTail(xs), stop, alCons(alHead(xs), acc))
	}
}

// Trim exposed fallthrough branches, sharing the untouched suffix. `prev` is the last emitted instruction,
// whether it lives in the pending original run or the already edited prefix.
// local
func xaBeX64BrCleanLoop(xs any, pending any, prev any, hasLj any, acc any) any {
	if (xs == nil) {
		return alCons(xaRevPrepend(acc, pending), hasLj)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 5:
			dst := nth(2, ins)
			if alTruthy(xaBeX64PeepLeadingLblP(r1, dst)) {
				return xaBeX64BrCleanLoop(r1, r1, prev, hasLj, xaBeX64BrFlush(pending, xs, acc))
			} else if (pairp(r1) &&
				(caar(r1) == 7) &&
				alTruthy(xaBeX64PeepLocalLblP(alHead(alTail(alHead(r1))))) &&
				alTruthy(xaBeX64PeepLeadingLblP(alTail(r1), dst))) {
				dst2 := alHead(alTail(alHead(r1)))
				rest := alTail(r1)
				pre := xaBeX64BrFlush(pending, xs, acc)
				if alTruthy(xaBeX64PeepLeadingLblP(rest, dst2)) {
					return xaBeX64BrCleanLoop(rest, rest, prev, hasLj, pre)
				} else {
					j := []any{5, xaBeX64InvertCc(alHead(alTail(ins))), dst2}
					return xaBeX64BrCleanLoop(rest, rest, j, hasLj, alCons(j, pre))
				}
			} else {
				return xaBeX64BrCleanLoop(r1, pending, ins, hasLj, acc)
			}
		case 7:
			dst := alHead(alTail(ins))
			if alTruthy(xaBeX64PeepLeadingLblP(r1, dst)) {
				return xaBeX64BrCleanLoop(r1, r1, prev, hasLj, xaBeX64BrFlush(pending, xs, acc))
			} else if (pairp(prev) &&
				(alHead(prev) == 5) &&
				alTruthy(xaBeX64PeepLocalLblP(dst)) &&
				alTruthy(xaBeX64PeepLeadingLblP(r1, nth(2, prev)))) {
				j := []any{5, xaBeX64InvertCc(alHead(alTail(prev))), dst}
				pre := xaBeX64BrFlush(pending, xs, acc)
				return xaBeX64BrCleanLoop(r1, r1, j, hasLj, alCons(j, alTail(pre)))
			} else {
				return xaBeX64BrCleanLoop(
					r1,
					pending,
					ins,
					alOr(hasLj, func() any { return xaBeX64PeepLocalLblP(dst) }),
					acc,
				)
			}
		default:
			return xaBeX64BrCleanLoop(r1, pending, ins, hasLj, acc)
		}
	}
}

// Return `(cleaned-ir . has-local-jmp)` to let the caller skip stub analysis on straight-line code.
// local
func xaBeX64BrClean(ir any) any {
	return xaBeX64BrCleanLoop(ir, ir, nil, nil, nil)
}

// Scan IR to count direct branch refs to local labels, detect fallthrough/aliased labels, and mark indirect targets.
func xaBeX64StubScan(xs any, prevTermP any, refCnt any, fallM any, badM any) any {
	if (xs == nil) {
		return []any{refCnt, fallM, badM}
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := nth(1, ins)
			nextLbl := (pairp(r1) && (alHead(alHead(r1)) == 0))
			fm1 := func() any { if ((!alTruthy(prevTermP)) || alTruthy(nextLbl)) { return alPut(fallM, l, true) }; return fallM }()
			return xaBeX64StubScan(r1, nil, refCnt, fm1, badM)
		case 5, 6:
			l := nth(2, ins)
			c := alGet(refCnt, l)
			return xaBeX64StubScan(
				r1,
				nil,
				alPut(refCnt, l, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
				fallM,
				badM,
			)
		case 7, 8:
			l := nth(1, ins)
			c := alGet(refCnt, l)
			return xaBeX64StubScan(
				r1,
				true,
				alPut(refCnt, l, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
				fallM,
				badM,
			)
		case 21, 60:
			return xaBeX64StubScan(r1, true, refCnt, fallM, badM)
		case 15, 16:
			return xaBeX64StubScan(r1, nil, refCnt, fallM, alPut(badM, nth(2, ins), true))
		case 17, 47:
			return xaBeX64StubScan(r1, nil, refCnt, fallM, alPut(badM, nth(1, ins), true))
		default:
			return xaBeX64StubScan(r1, nil, refCnt, fallM, badM)
		}
	}
}

// Run post-liveness micro-peepholes with optional `align32-p` and explicit `single-ret-p` ABI guarantee.
func xaBeX64PostPeepRawOpts(ir any, align32P any, singleRetP any) any {
	if (ir == nil) {
		return ir
	} else {
		ir1 := xaBeX64PpRawLoop(ir, xaBeX64PpLblTails(ir, map[any]any{}), align32P, singleRetP, nil)
		if alTruthy(singleRetP) {
			return xaBeX64PpExtPass(ir1)
		} else {
			return ir1
		}
	}
}

// Run post-liveness micro-peepholes conservatively without assuming single-register return ABI.
func xaBeX64PostPeepRaw(ir any) any {
	return xaBeX64PostPeepRawOpts(ir, nil, nil)
}

// True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
// local
func xaBeX64NoMvFwdBlksP(blks any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alEqual(top, "tailcall") ||
			alEqual(top, "tailcall.u") ||
			alEqual(top, "tailcall.rt") ||
			alEqual(top, "tailcall.clo") ||
			alEqual(top, "h.catch-ret")) {
			return nil
		} else {
			return xaBeX64NoMvFwdBlksP(blks, alWrap((i + 1)), n)
		}
	}
}

// True when `air-fn` can only return at most 1 GPR value (in `rax`), never multi-value `rax:rdx:rcx:r8`.
// local
func xaBeX64SingleRetFnP(airFn any) any {
	return alAnd(
		(xaListLen(xaAirFnRets(airFn)) <= 1),
		func() any {
			return func() any {
				blks := xaAirFnBlocks(airFn)
				return xaBeX64NoMvFwdBlksP(blks, 0, xaAirVNblks(blks))
			}()
		},
	)
}

// Replace rbp-framed prologue/epilogue in spill-free uncounted functions (`no-tc`+`noguard`, or call/trap-free leaves)
// with compact push/pop, and strip redundant `gs:[224]` clears on verified `"sv-nomv"` functions.
func xaBeX64CompactRawFrame(ir any, airFn any, fr any, noguardP any, hasFpGetP any) any {
	return xaBeX64CompactRawFrameEx(ir, airFn, fr, noguardP, hasFpGetP, nil)
}

func xaBeX64CompactRawFrameEx(ir any, airFn any, fr any, noguardP any, hasFpGetP any, sysvSelfOkP any) any {
	ir0 := xaBeX64DedupLeaR11(xaBeX64StripSvNomv(ir, airFn))
	noTcP := xaAirVHasAttrP(xaAirFnAttrs(airFn), "no-tc")
	rawOk := alAnd(noguardP, func() any { return noTcP })
	fname := xaAirFnName(airFn)
	isRtFn := alAnd(
		stringp(fname),
		func() any {
			return alAnd((alLen(fname) >= 3), func() any { return stringEqAt(fname, 0, "rt_") })
		},
	)
	singleRetP := alAnd(noguardP, func() any { return xaBeX64SingleRetFnP(airFn) })
	ir1 := func() any {
		if alTruthy(singleRetP) {
			return xaBeX64PostPeepRawOpts(
				ir0,
				alAnd(
					noTcP,
					func() any {
						return ((!alTruthy(isRtFn)) && (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airFn), "opt-size")))))
					},
				),
				true,
			)
		} else {
			return ir0
		}
	}()
	res := func() any {
		if ((ir1 == nil) ||
			alTruthy(hasFpGetP) ||
			(xaBeX64FrTier2OutBytes(fr) > 0) ||
			alTruthy(xaBeX64Tier2InP(airFn)) ||
			alTruthy(xaBeX64FrCountedP(fr)) ||
			alTruthy(xaBeX64FrFramelessP(fr)) ||
			(alTruthy(isRtFn) && (!alTruthy(rawOk)))) {
			return ir1
		} else {
			sc := xaBeX64CrfScan(ir1, xaBeX64CrfLbls(ir1, map[any]any{}), nil, nil, nil, nil, 0)
			if ((sc == nil) ||
				((!alTruthy(rawOk)) &&
					(alTruthy(nth(1, sc)) || alTruthy(nth(2, sc)) || alTruthy(nth(3, sc))) &&
					(!(alTruthy(sysvSelfOkP) &&
						(!alTruthy(isRtFn)) &&
						alTruthy(xaBeX64CrfSelfNogcOkP(ir1, nth(0, sc), nth(4, sc), nth(3, sc))))))) {
				if alTruthy(rawOk) {
					return xaBeX64FramedRawOpt(xaBeX64TrimFramedCs(ir1), (!alTruthy(isRtFn)))
				} else {
					return ir1
				}
			} else {
				saves := nth(0, sc)
				hasRetCall := nth(1, sc)
				hasTrapCall := nth(2, sc)
				hasTrapJmp := nth(3, sc)
				usedCs := nth(4, sc)
				kept0 := xaBeX64CrfFilterSaves(saves, usedCs, nil)
				dem := xaBeX64CrfDemoteLoop(ir1, kept0, xaBeX64PpLblTails(ir1, map[any]any{}), nil)
				ir2 := alHead(dem)
				kept := alTail(dem)
				k := xaListLen(kept)
				evenK := ((k & 1) == 0)
				tailOpt := alAnd(
					(k == 0),
					func() any {
						return alAnd(hasRetCall, func() any { return xaBeX64CrfAllTailP(ir2, saves) })
					},
				)
				effRetCall := alAnd(hasRetCall, func() any { return (!alTruthy(tailOpt)) })
				pad8 := alAnd(effRetCall, func() any { return evenK })
				padTraps := alAnd(
					(!alTruthy(effRetCall)),
					func() any {
						return alAnd(hasTrapCall, func() any { return evenK })
					},
				)
				if (alTruthy(xaBeX64CrfHasHeapP(kept)) ||
					(alTruthy(hasTrapJmp) && ((!alTruthy(evenK)) || alTruthy(pad8)))) {
					if alTruthy(rawOk) {
						return xaBeX64FramedRawOpt(xaBeX64TrimFramedCs(ir1), (!alTruthy(isRtFn)))
					} else {
						return ir1
					}
				} else {
					return xaBeX64CrfRewrite(
						ir2,
						saves,
						xaBeX64CrfPushRev(kept, pad8, nil),
						xaBeX64CrfPopRev(kept, pad8),
						padTraps,
						tailOpt,
						nil,
						nil,
					)
				}
			}
		}
	}()
	return xaBeX64UarchPost(xaBeX64PpAddJccPass(res), fr, hasFpGetP)
}

// Classify an IR opcode for the scalar XMM passes: 0 touches no XMM register, 1 is an allowed scalar (low-lane) XMM
// op, 2 is a branch, call or return ending straight-line facts, 3 is a vector op that can observe or move bits 127:64
// of an XMM register (it disqualifies the whole function; unknown future opcodes count as vector ops).
func xaBeX64XsClass(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 79, 80, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 105, 114, 115, 116, 117, 118, 119, 152, 161, 162, 168, 180, 184, 185, 196, 197, 262:
		return 1
	case 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 50, 53, 59, 60:
		return 2
	case 81, 82, 83, 84, 85, 97, 98, 99, 100, 101, 102, 106, 107, 108, 109, 110, 111, 112, 113, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 151, 153, 154, 155, 156, 157, 158, 159, 160, 164, 165, 166, 167, 169, 170, 171, 172, 173, 174, 175, 176, 179, 181:
		return 3
	default:
		if (op >= 192) {
			return 3
		} else {
			return 0
		}
	}
}

// True when `xs` touches XMM registers only through scalar ops, so no instruction reads, stores or moves bits 127:64
// into a low lane, a GPR, memory or RFLAGS, and touches at least one: every XMM register is then a 64-bit scalar.
func xaBeX64XsScalarIrP(xs any, seen any) any {
	if (xs == nil) {
		return seen
	} else {
		__xar_case_k := xaBeX64XsClass(alHead(alHead(xs)))
		switch __xar_case_k {
		case 3:
			return nil
		case 1:
			return xaBeX64XsScalarIrP(alTail(xs), true)
		default:
			return xaBeX64XsScalarIrP(alTail(xs), seen)
		}
	}
}

// Packed scalar-view XMM effect of an allowed op: bits 0..15 = registers read, bits 16..31 = registers whose low lane
// is overwritten without being read. Read-modify-write ops (`addsd`, `cvtsd2ss`, `addss`, `vfmadd`) only read.
func xaBeX64XsUd(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 79, 92, 95, 114, 180, 196, 197:
		return alWrap(alShl(1, alWrap((16 + nth(1, ins)))))
	case 80, 93:
		return alWrap(alShl(1, nth(2, ins)))
	case 96, 115:
		return alWrap(alShl(1, nth(3, ins)))
	case 90, 94, 116, 152, 262:
		return (alWrap(alShl(1, alWrap((16 + nth(1, ins))))) | alWrap(alShl(1, nth(2, ins))))
	case 86, 87, 88, 89, 91, 117, 118, 119, 184, 185:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 161, 162:
		return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 168:
		if (nth(1, ins) == nth(2, ins)) {
			return alWrap(alShl(1, alWrap((16 + nth(1, ins)))))
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
		}
	default:
		return 0
	}
}

// Scalar-view XMM liveness before `ins` from the 16-bit mask `live` after it. Branches, calls and returns make every
// XMM register live (their targets and callees are not analysed); labels pass liveness through to the fallthrough.
func xaBeX64XsLiveBefore(ins any, live any) any {
	cls := xaBeX64XsClass(alHead(ins))
	if (cls == 2) {
		return 65535
	} else if (cls == 1) {
		ud := xaBeX64XsUd(ins)
		return ((live & (65535 ^ alShr(ud, 16))) | (ud & 65535))
	} else {
		return live
	}
}

// The XMM register an allowed scalar op writes, fully or partially, or -1 when it writes none.
func xaBeX64XsDst(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 79, 86, 87, 88, 89, 90, 92, 94, 95, 114, 116, 117, 118, 119, 152, 161, 162, 168, 180, 184, 185, 196, 197, 262:
		return nth(1, ins)
	default:
		return -1
	}
}

// True for a scalar op whose only effect is writing the low lane of its first operand without reading it (a register
// copy, a GPR move, a frame/pool load or a zero idiom), so it can be deleted once that register is dead.
func xaBeX64XsPureDefP(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 79, 94, 152, 180:
		return true
	case 95, 114:
		return ((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0))
	case 168:
		return (nth(1, ins) == nth(2, ins))
	default:
		return nil
	}
}

// Retarget a pure low-lane producer of XMM `(nth 1 ins)` (load, SIB load, pool load, GPR move, int conversion, copy,
// `sqrtsd`, `cvtss2sd`) to write `b` instead, reading the same sources at the same point; nil for any other op.
func xaBeX64XsRetarget(ins any, b any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 79, 92, 90, 94, 116, 152, 180:
		return []any{alHead(ins), b, nth(2, ins)}
	case 262:
		return []any{262, b, nth(2, ins), nth(3, ins)}
	case 95, 114:
		if ((nth(2, ins) == 5) && numberp(nth(3, ins)) && (nth(3, ins) >= 16)) {
			return nil
		} else {
			return []any{alHead(ins), b, nth(2, ins), nth(3, ins)}
		}
	case 196, 197:
		return []any{alHead(ins), b, nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins)}
	default:
		return nil
	}
}

// Fold `ins` with the instruction `o0` emitted right after it (`l0` = XMM live after `o0`): `movsd d, s; sqrtsd d, d`
// becomes `sqrtsd d, s`, and a pure producer of `a` whose value `o0` = `movsd b, a` copies on while `a` dies is
// retargeted to write `b`. Returns the replacement for both instructions, `'drop` when both vanish, or nil.
func xaBeX64XsPairRw(ins any, o0 any, l0 any) any {
	op := alHead(ins)
	op0 := alHead(o0)
	if ((op == 94) &&
		((op0 == 90) || (op0 == 116)) &&
		(nth(1, o0) == nth(1, ins)) &&
		(nth(2, o0) == nth(1, ins))) {
		return []any{op0, nth(1, ins), nth(2, ins)}
	} else if ((op == 94) && (op0 == 262) && (nth(1, o0) == nth(1, ins)) && (nth(2, o0) == nth(1, ins))) {
		return []any{262, nth(1, ins), nth(2, ins), nth(3, o0)}
	} else if (((op0 == 94) || (op0 == 152)) &&
		(nth(2, o0) == nth(1, ins)) &&
		(!(nth(1, o0) == nth(1, ins))) &&
		((l0 & alWrap(alShl(1, nth(1, ins)))) == 0)) {
		n := xaBeX64XsRetarget(ins, nth(1, o0))
		if (n == nil) {
			return nil
		} else if (((alHead(n) == 94) || (alHead(n) == 152)) && (nth(1, n) == nth(2, n))) {
			return alSym("drop")
		} else if (alHead(n) == 94) {
			return []any{152, nth(1, n), nth(2, n)}
		} else {
			return n
		}
	} else {
		return nil
	}
}

// Emit `ins` (a scalar `movsd d, s` register copy becomes the full-width `movdqa d, s`, which register renaming
// eliminates and which carries no false dependency on `d`) or fold it into the next emitted instruction.
func xaBeX64XsBwdPair(ins any, rem any, live any, out any, outl any) any {
	o0 := func() any { if pairp(out) { return alHead(out) }; return nil }()
	l0 := func() any { if pairp(outl) { return alHead(outl) }; return 65535 }()
	n := func() any { if (o0 == nil) { return nil }; return xaBeX64XsPairRw(ins, o0, l0) }()
	if (n == nil) {
		e := func() any { if (alHead(ins) == 94) { return []any{152, nth(1, ins), nth(2, ins)} }; return ins }()
		return xaBeX64XsBwd(rem, xaBeX64XsLiveBefore(ins, live), alCons(e, out), alCons(live, outl))
	} else if alEq(n, alSym("drop")) {
		return xaBeX64XsBwd(rem, l0, alTail(out), alTail(outl))
	} else {
		return xaBeX64XsBwd(rem, xaBeX64XsLiveBefore(n, l0), alCons(n, alTail(out)), alCons(l0, alTail(outl)))
	}
}

// Backward block-local scalar XMM liveness rewrite of reversed IR `rev` (`live` = XMM live after `(car rev)`, `outl`
// parallels `out` with each instruction's live-after mask): drops self copies and dead pure defs, then folds pairs.
func xaBeX64XsBwd(rev any, live any, out any, outl any) any {
	if (rev == nil) {
		return out
	} else {
		ins := alHead(rev)
		op := alHead(ins)
		cls := xaBeX64XsClass(op)
		if (cls == 2) {
			return xaBeX64XsBwd(alTail(rev), 65535, alCons(ins, out), alCons(live, outl))
		} else if (!(cls == 1)) {
			return xaBeX64XsBwd(alTail(rev), live, alCons(ins, out), alCons(live, outl))
		} else if (((op == 94) || (op == 152)) && (nth(1, ins) == nth(2, ins))) {
			return xaBeX64XsBwd(alTail(rev), live, out, outl)
		} else if (alTruthy(xaBeX64XsPureDefP(ins)) && ((live & alWrap(alShl(1, nth(1, ins)))) == 0)) {
			return xaBeX64XsBwd(alTail(rev), live, out, outl)
		} else {
			return xaBeX64XsBwdPair(ins, alTail(rev), live, out, outl)
		}
	}
}

// Drop every `(key . x)` fact of alist `m` whose XMM register is `x`.
func xaBeX64XsKillReg(m any, x any, acc any) any {
	if (m == nil) {
		return acc
	} else if (alTail(alHead(m)) == x) {
		return xaBeX64XsKillReg(alTail(m), x, acc)
	} else {
		return xaBeX64XsKillReg(alTail(m), x, alCons(alHead(m), acc))
	}
}

// Drop every register-equality fact `(a . b)` of alist `m` naming XMM register `x` on either side.
func xaBeX64XsKillEq(m any, x any, acc any) any {
	if (m == nil) {
		return acc
	} else if ((alHead(alHead(m)) == x) || (alTail(alHead(m)) == x)) {
		return xaBeX64XsKillEq(alTail(m), x, acc)
	} else {
		return xaBeX64XsKillEq(alTail(m), x, alCons(alHead(m), acc))
	}
}

// Drop every slot fact `(off . x)` whose 8-byte slot `[rbp + off]` overlaps the written bytes `[k, k + w)`.
func xaBeX64XsKillSlot(m any, k any, w any, acc any) any {
	if (m == nil) {
		return acc
	} else if alTruthy(func() any {
		off := alHead(alHead(m))
		return ((off < alWrap((k + w))) && (k < alWrap((off + 8))))
	}()) {
		return xaBeX64XsKillSlot(alTail(m), k, w, acc)
	} else {
		return xaBeX64XsKillSlot(alTail(m), k, w, alCons(alHead(m), acc))
	}
}

// The XMM register a slot fact records for `[rbp + off]`, or -1.
func xaBeX64XsSlotGet(m any, off any) any {
	if (m == nil) {
		return -1
	} else if (alHead(alHead(m)) == off) {
		return alTail(alHead(m))
	} else {
		return xaBeX64XsSlotGet(alTail(m), off)
	}
}

// True when equality alist `m` records that XMM registers `a` and `b` hold the same low lane.
func xaBeX64XsEqP(m any, a any, b any) any {
	if (m == nil) {
		return nil
	} else if alTruthy(func() any {
		p := alHead(m)
		return (((alHead(p) == a) && (alTail(p) == b)) || ((alHead(p) == b) && (alTail(p) == a)))
	}()) {
		return true
	} else {
		return xaBeX64XsEqP(alTail(m), a, b)
	}
}

// Collapse `(4/15/16 cr val); (1 t s); (1 s cr); (1 cr t)` (or symmetric `(1 t cr); (1 cr s); (1 s t)`) with dead `t`
// into `(1 cr s); (4/15/16 s val)`, eliminating 2-cycle parallel-copy swaps after rematerialized return constants.
func xaBeX64LvFoldConstSwap(ins any, op any, rem any, o0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if (((op == 4) || (op == 15) || (op == 16)) && pairp(alTail(out)) && pairp(alTail(alTail(out)))) {
		cr := nth(1, ins)
		t0 := nth(1, o0)
		s0 := nth(2, o0)
		o1 := nth(1, out)
		o2 := nth(2, out)
		l2 := nth(2, outLives)
		s := func() any {
			if ((alHead(o1) == 1) &&
				(alHead(o2) == 1) &&
				(nth(1, o1) == s0) &&
				(nth(2, o1) == cr) &&
				(nth(1, o2) == cr) &&
				(nth(2, o2) == t0)) {
				return s0
			} else if ((alHead(o1) == 1) &&
				(alHead(o2) == 1) &&
				(s0 == cr) &&
				(nth(1, o1) == cr) &&
				(nth(1, o2) == nth(2, o1)) &&
				(nth(2, o2) == t0)) {
				return nth(2, o1)
			} else {
				return -1
			}
		}()
		if ((s >= 0) &&
			(!(s == cr)) &&
			(!(t0 == cr)) &&
			(!(t0 == s)) &&
			(!(cr == 4)) &&
			(!(cr == 5)) &&
			(!(s == 4)) &&
			(!(s == 5)) &&
			(!(t0 == 4)) &&
			(!(t0 == 5)) &&
			((l2 & alWrap(alShl(1, t0))) == 0)) {
			n2 := []any{op, s, nth(2, ins)}
			n1 := []any{1, cr, s}
			lm := xaBeX64LvStep(n2, l2, lblToBid, liveInM, callArityM, retMask)
			nl := xaBeX64LvStep(n1, lm, lblToBid, liveInM, callArityM, retMask)
			return []any{
				rem,
				nl,
				alCons(n1, alCons(n2, alTail(alTail(alTail(out))))),
				alCons(lm, alCons(l2, alTail(alTail(alTail(outLives))))),
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `(3 5 off r)` precedes `ins` within `fuel` non-clobbering ops (proving `r` still caches `[rbp+off]`).
// local
func xaBeX64LvHasPriorSpillP(r any, off any, rem any, fuel int64) any {
	if ((rem == nil) || (fuel <= 0)) {
		return nil
	} else {
		x := alHead(rem)
		op := alHead(x)
		if ((op == 3) && (nth(1, x) == 5) && (nth(2, x) == off) && (nth(3, x) == r)) {
			return true
		} else if ((op == 5) ||
			(op == 6) ||
			(op == 10) ||
			(op == 13) ||
			(op == 22) ||
			(op == 28) ||
			(op == 263) ||
			(((op == 1) ||
					(op == 2) ||
					(op == 4) ||
					(op == 14) ||
					(op == 38) ||
					(op == 135) ||
					(op == 245) ||
					(op == 261)) &&
				(!(nth(1, x) == r)))) {
			return xaBeX64LvHasPriorSpillP(r, off, alTail(rem), alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Handle `(14 r base disp)` folds in `lv-rewrite-blk`: preserve cached spill reg across `lea; test; jcc; reload`,
// or fold `lea` directly into a following memory/SIB op (at distance 0 or across 1..2 independent pure/load ops).
func xaBeX64LvRwLea(ins any, rem any, o0 any, o0Op any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := nth(1, ins)
	base := nth(2, ins)
	disp := nth(3, ins)
	f0 := func() any { if alTruthy(xaBeX64LvLeaDiesP(r, o0, l0)) { return xaBeX64LvFoldLeaMem(r, base, disp, o0) }; return nil }()
	if (!(f0 == nil)) {
		return []any{
			rem,
			xaBeX64LvStep(f0, l0, lblToBid, liveInM, callArityM, retMask),
			alCons(f0, alTail(out)),
			alCons(l0, alTail(outLives)),
		}
	} else if ((r == base) &&
		(!(r == 4)) &&
		(!(r == 5)) &&
		(o0Op == 13) &&
		(nth(1, o0) == r) &&
		((l0 & alWrap(alShl(1, r))) == 0) &&
		pairp(alTail(out)) &&
		pairp(alTail(alTail(out))) &&
		alTruthy(func() any {
			o1 := nth(1, out)
			o2 := nth(2, out)
			return alAnd(
				((alHead(o1) == 5) || (alHead(o1) == 6)),
				func() any {
					return alAnd(
						(alHead(o2) == 2),
						func() any {
							return alAnd(
								(nth(2, o2) == 5),
								func() any {
									return alAnd(
										(nth(3, o2) < -8),
										func() any {
											return alAnd(
												(!(nth(1, o2) == 4)),
												func() any {
													return alAnd(
														(!(nth(1, o2) == 5)),
														func() any {
															return xaBeX64LvHasPriorSpillP(r, nth(3, o2), rem, 6)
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
		}())) {
		o1 := nth(1, out)
		o2 := nth(2, out)
		l2 := nth(2, outLives)
		dst := nth(1, o2)
		tin := xaBeX64LvTgtIn(nth(2, o1), lblToBid, liveInM)
		tf := func() any {
			if (tin < 0) {
				return -1
			} else {
				return xaBeX64LvPickFreeSc(
					-1,
					(l2 | (tin | (alWrap(alShl(1, r)) | alWrap(alShl(1, dst))))),
					func() any { if (numberp(nth(2, o0)) && (nth(2, o0) >= 0) && (nth(2, o0) <= 127)) { return []any{10, 0, 1, 2, 6, 7, 8, 9} }; return []any{10, 1, 2, 6, 7, 8, 9} }(),
				)
			}
		}()
		if (tf < 0) {
			return nil
		} else {
			bseq := []any{o1, []any{13, tf, nth(2, o0)}, []any{14, tf, r, disp}}
			rev := func() any { if (dst == r) { return bseq }; return alCons([]any{1, dst, r}, bseq) }()
			res := xaBeX64LvPrependRewritten(
				rev,
				l2,
				alTail(alTail(alTail(out))),
				alTail(alTail(alTail(outLives))),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		}
	} else if (pairp(alTail(out)) &&
		alTruthy(xaBeX64LvLeaDiesP(r, nth(1, out), nth(1, outLives))) &&
		alTruthy(func() any {
			mw := xaBeX64LvStraightRwMask(o0)
			return ((mw >= 0) &&
				((mw & (alWrap(alShl(1, r)) | alWrap(alShl(1, base)))) == 0) &&
				(!(o0Op == 3)) &&
				(!(o0Op == 39)) &&
				(!(o0Op == 136)) &&
				(!(o0Op == 144)) &&
				(!(o0Op == 142)))
		}())) {
		f1 := xaBeX64LvFoldLeaMem(r, base, disp, nth(1, out))
		if (f1 == nil) {
			return nil
		} else {
			l1 := nth(1, outLives)
			lMid := xaBeX64LvStep(f1, l1, lblToBid, liveInM, callArityM, retMask)
			return []any{
				rem,
				xaBeX64LvStep(o0, lMid, lblToBid, liveInM, callArityM, retMask),
				alCons(o0, alCons(f1, alTail(alTail(out)))),
				alCons(lMid, alCons(l1, alTail(alTail(outLives)))),
			}
		}
	} else if (pairp(alTail(out)) &&
		pairp(alTail(alTail(out))) &&
		alTruthy(xaBeX64LvLeaDiesP(r, nth(2, out), nth(2, outLives))) &&
		alTruthy(func() any {
			m0 := xaBeX64LvStraightRwMask(o0)
			m1 := xaBeX64LvStraightRwMask(nth(1, out))
			rb := (alWrap(alShl(1, r)) | alWrap(alShl(1, base)))
			return ((m0 >= 0) && (m1 >= 0) && (((m0 | m1) & rb) == 0))
		}())) {
		f2 := xaBeX64LvFoldLeaMem(r, base, disp, nth(2, out))
		if (f2 == nil) {
			return nil
		} else {
			res := xaBeX64LvPrependRewritten(
				[]any{f2, nth(1, out), o0},
				nth(2, outLives),
				alTail(alTail(alTail(out))),
				alTail(alTail(alTail(outLives))),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		}
	} else {
		return nil
	}
}

// The frame bytes `(off . width)` that `ins` stores at `[rbp + off]`, `'all` when it may write any frame slot
// (rbp-based indexed stores and atomics, string moves, writing rbp or letting the frame address escape), else nil.
// Stores through any other base register never reach the unescaped frame, as in the forward GPR slot cache.
func xaBeX64XsFrameWrite(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 3, 142, 96:
		if (nth(1, ins) == 5) {
			return alCons(nth(2, ins), 8)
		} else {
			return nil
		}
	case 136, 115:
		if (nth(1, ins) == 5) {
			return alCons(nth(2, ins), 4)
		} else {
			return nil
		}
	case 144:
		if (nth(1, ins) == 5) {
			return alCons(nth(2, ins), 2)
		} else {
			return nil
		}
	case 39:
		if (nth(1, ins) == 5) {
			return alCons(nth(2, ins), 1)
		} else {
			return nil
		}
	case 41, 43, 45, 188, 190, 211, 248:
		if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
			return alSym("all")
		} else {
			return nil
		}
	case 72, 73, 74:
		if (nth(1, ins) == 5) {
			return alSym("all")
		} else {
			return nil
		}
	case 54, 55, 243, 244:
		return alSym("all")
	default:
		if (alTruthy(xaBeX64ShRbpEscapeP(ins)) || (!((xaBeX64RcsDefMask(ins, nil) & 32) == 0))) {
			return alSym("all")
		} else {
			return nil
		}
	}
}

// Same-block XMM fact update for an instruction kept as is: kill slot facts its frame store overlaps and every fact
// about the XMM register it writes, then record a frame spill `movsd [rbp + off], x` (off within `smin..-8`).
func xaBeX64XsFwdStep(ins any, smin any, sm any, em any) any {
	w := xaBeX64XsFrameWrite(ins)
	sm1 := func() any {
		if alEq(w, alSym("all")) {
			return nil
		} else if (w == nil) {
			return sm
		} else {
			return xaBeX64XsKillSlot(sm, alHead(w), alTail(w), nil)
		}
	}()
	x := xaBeX64XsDst(ins)
	sm2 := func() any { if (x < 0) { return sm1 }; return xaBeX64XsKillReg(sm1, x, nil) }()
	em2 := func() any { if (x < 0) { return em }; return xaBeX64XsKillEq(em, x, nil) }()
	if ((alHead(ins) == 96) &&
		(nth(1, ins) == 5) &&
		(nth(2, ins) < 0) &&
		(nth(2, ins) >= smin) &&
		(!(alTruthy(xaBeX64ListLongerP(sm2, 24))))) {
		return alCons(alCons(alCons(nth(2, ins), nth(3, ins)), sm2), em2)
	} else {
		return alCons(sm2, em2)
	}
}

// Forward same-block XMM store-to-load forwarding and copy elimination over straight-line code: a reload of a frame
// slot whose spilled value still sits in an XMM register becomes a register copy (or vanishes), and a copy between
// registers already holding the same low lane vanishes. Labels, calls, jumps and returns clear every fact; frame
// slots are raw (non-GC) scalar spills, so no copying-GC update can reach them.
func xaBeX64XsFwd(xs any, smin any, sm any, em any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) || ((xaBeX64XsClass(op) == 2) && (!(op == 5)) && (!(op == 6)))) {
			return xaBeX64XsFwd(r1, smin, nil, nil, alCons(ins, acc))
		} else if ((op == 95) && (nth(2, ins) == 5) && (nth(3, ins) < 0) && (nth(3, ins) >= smin)) {
			x := nth(1, ins)
			off := nth(3, ins)
			y := xaBeX64XsSlotGet(sm, off)
			sm1 := xaBeX64XsKillReg(sm, x, nil)
			em1 := xaBeX64XsKillEq(em, x, nil)
			if (y == x) {
				return xaBeX64XsFwd(r1, smin, sm, em, acc)
			} else if (y >= 0) {
				return xaBeX64XsFwd(
					r1,
					smin,
					alCons(alCons(off, x), sm1),
					alCons(alCons(x, y), em1),
					alCons([]any{94, x, y}, acc),
				)
			} else {
				return xaBeX64XsFwd(
					r1,
					smin,
					func() any { if alTruthy(xaBeX64ListLongerP(sm1, 24)) { return nil }; return alCons(alCons(off, x), sm1) }(),
					em1,
					alCons(ins, acc),
				)
			}
		} else if (((op == 94) || (op == 152)) &&
			((nth(1, ins) == nth(2, ins)) || alTruthy(xaBeX64XsEqP(em, nth(1, ins), nth(2, ins))))) {
			return xaBeX64XsFwd(r1, smin, sm, em, acc)
		} else if ((op == 94) || (op == 152)) {
			d := nth(1, ins)
			return xaBeX64XsFwd(
				r1,
				smin,
				xaBeX64XsKillReg(sm, d, nil),
				alCons(alCons(d, nth(2, ins)), xaBeX64XsKillEq(em, d, nil)),
				alCons(ins, acc),
			)
		} else {
			st := xaBeX64XsFwdStep(ins, smin, sm, em)
			return xaBeX64XsFwd(r1, smin, alHead(st), alTail(st), alCons(ins, acc))
		}
	}
}

// Break partial-register false XMM dependencies before `cvtsi2sd d, r` and cross-register `sqrtsd`/`cvtss2sd`/
// `cvtsd2ss` (`d != s`) by inserting a 0-latency `pxor d, d` (op 168, flag-preserving) unless `prev` already zeroed `d`.
// local
func xaBeX64XsDepBreak(xs any, prev any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		needP := ((op == 92) || (((op == 90) || (op == 116) || (op == 117)) && (!(nth(1, ins) == nth(2, ins)))))
		if (alTruthy(needP) &&
			(!(pairp(prev) &&
				(alHead(prev) == 168) &&
				(nth(1, prev) == nth(1, ins)) &&
				(nth(2, prev) == nth(1, ins))))) {
			d := nth(1, ins)
			return xaBeX64XsDepBreak(alTail(xs), ins, alCons(ins, alCons([]any{168, d, d}, acc)))
		} else {
			return xaBeX64XsDepBreak(alTail(xs), ins, alCons(ins, acc))
		}
	}
}

// Rewrite `jb Lf; je Lt; [jmp Lf]` (from ordered FP `==`) to `jne Lf; jb Lf; [jmp Lt]` (dropping `jmp Lt` when `Lt`
// follows), or to the 2-branch `jne Lf; jae Lt` when `Lf:` is the immediate fallthrough label, so `<` and `>` share
// one predictable `jne` and the carry branch only fires on NaN (0% taken on finite floats).
// local
func xaBeX64FcmpBrOpt(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		i0 := alHead(xs)
		r1 := alTail(xs)
		i1 := func() any { if pairp(r1) { return alHead(r1) }; return nil }()
		r2 := func() any { if pairp(r1) { return alTail(r1) }; return nil }()
		i2 := func() any { if pairp(r2) { return alHead(r2) }; return nil }()
		if ((alHead(i0) == 5) &&
			alEqual(nth(1, i0), "b") &&
			pairp(i1) &&
			(alHead(i1) == 5) &&
			alEqual(nth(1, i1), "e") &&
			(!(alEqual(nth(2, i0), nth(2, i1)))) &&
			pairp(i2)) {
			lf := nth(2, i0)
			lt := nth(2, i1)
			if ((alHead(i2) == 7) && alEqual(nth(1, i2), lf)) {
				r3 := alTail(r2)
				fallT := (pairp(r3) && (alHead(alHead(r3)) == 0) && alEqual(nth(1, alHead(r3)), lt))
				a1 := alCons([]any{5, "b", lf}, alCons([]any{5, "ne", lf}, acc))
				return xaBeX64FcmpBrOpt(
					r3,
					func() any { if alTruthy(fallT) { return a1 }; return alCons([]any{7, lt}, a1) }(),
				)
			} else if ((alHead(i2) == 0) && alEqual(nth(1, i2), lf)) {
				return xaBeX64FcmpBrOpt(r2, alCons([]any{5, "ae", lt}, alCons([]any{5, "ne", lf}, acc)))
			} else {
				return xaBeX64FcmpBrOpt(r1, alCons(i0, acc))
			}
		} else {
			return xaBeX64FcmpBrOpt(r1, alCons(i0, acc))
		}
	}
}

// Scalar XMM machine peepholes for a function whose XMM use is purely scalar (never SIMD): same-block XMM
// store-to-load forwarding and copy elimination (framed functions with an unescaped frame), then block-local XMM
// liveness rewrites, emitting every remaining `movsd` register copy as a rename-eliminated full `movdqa`, followed by
// low-mispredict `f64=` branch ordering and partial-XMM dependency breaking (`pxor` before `cvtsi2sd`/`sqrtsd`).
func xaBeX64XsPeep(ir any, fr any, hasFpGetP any, safeSlotMin any) any {
	if (ir == nil) {
		return ir
	} else {
		s1 := func() any {
			if (alTruthy(xaBeX64FrHasSimd(fr)) || (!(alTruthy(xaBeX64XsScalarIrP(ir, nil))))) {
				return ir
			} else {
				f := func() any { if (alTruthy(hasFpGetP) || alTruthy(xaBeX64FrFramelessP(fr))) { return ir }; return xaBeX64XsFwd(ir, safeSlotMin, nil, nil, nil) }()
				return xaBeX64XsBwd(reverse(f), 65535, nil, nil)
			}
		}()
		return xaBeX64XsDepBreak(xaBeX64FcmpBrOpt(s1, nil), nil, nil)
	}
}

// Scan template DAG `tdag` to compute node use-counts, `iv-uses`, `ones`/`zero`/`mul` flags, and `mul-inv`.
// local
func xaBeX64AvxDagInfoLoop(tdag any, i any, n any, uses any, ivUses any, flg any, mulInv any) any {
	if (i >= n) {
		return []any{uses, ivUses, nth(0, flg), nth(1, flg), nth(2, flg), mulInv}
	} else {
		nd := alVecRef(tdag, i)
		tag := alHead(nd)
		ones := nth(0, flg)
		zr := nth(1, flg)
		hmul := nth(2, flg)
		if (alEq(tag, alSym("iv")) ||
			alEq(tag, alSym("inv")) ||
			alEq(tag, alSym("ld")) ||
			alEq(tag, alSym("acc"))) {
			return xaBeX64AvxDagInfoLoop(tdag, alWrap((i + 1)), n, uses, ivUses, flg, mulInv)
		} else if alEq(tag, alSym("un")) {
			op := nth(1, nd)
			a := nth(2, nd)
			u1 := i64VecSet(uses, a, alWrap((alVecRef(uses, a) + 1)))
			return xaBeX64AvxDagInfoLoop(
				tdag,
				alWrap((i + 1)),
				n,
				u1,
				ivUses,
				[]any{
					alOr(ones, func() any { return alEq(op, alSym("not")) }),
					alOr(zr, func() any { return alEq(op, alSym("neg")) }),
					hmul,
				},
				mulInv,
			)
		} else if alEq(tag, alSym("sh")) {
			a := nth(2, nd)
			u1 := i64VecSet(uses, a, alWrap((alVecRef(uses, a) + 1)))
			return xaBeX64AvxDagInfoLoop(tdag, alWrap((i + 1)), n, u1, ivUses, flg, mulInv)
		} else {
			op := nth(1, nd)
			a := nth(2, nd)
			b := nth(3, nd)
			u1 := i64VecSet(uses, a, alWrap((alVecRef(uses, a) + 1)))
			u2 := i64VecSet(u1, b, alWrap((alVecRef(u1, b) + 1)))
			mp := alEq(op, alSym("mul"))
			mi1 := func() any {
				if alTruthy(mp) {
					na := alVecRef(tdag, a)
					nb := alVecRef(tdag, b)
					if alEq(alHead(nb), alSym("inv")) {
						return alPut(mulInv, nth(1, nb), true)
					} else if alEq(alHead(na), alSym("inv")) {
						return alPut(mulInv, nth(1, na), true)
					} else {
						return mulInv
					}
				} else {
					return mulInv
				}
			}()
			return xaBeX64AvxDagInfoLoop(
				tdag,
				alWrap((i + 1)),
				n,
				u2,
				ivUses,
				[]any{ones, zr, alOr(hmul, func() any { return mp })},
				mi1,
			)
		}
	}
}

// Add accumulator root references into `uses`.
// local
func xaBeX64AvxDagAddRoots(roots any, uses any) any {
	if (roots == nil) {
		return uses
	} else {
		tid := nth(2, alHead(roots))
		return xaBeX64AvxDagAddRoots(alTail(roots), i64VecSet(uses, tid, alWrap((alVecRef(uses, tid) + 1))))
	}
}

// Sum total DAG uses per deduplicated `iv-vec` index into `iv-uses`.
// local
func xaBeX64AvxDagSumIvs(tdag any, i any, n any, uses any, ivUses any) any {
	if (i >= n) {
		return ivUses
	} else {
		nd := alVecRef(tdag, i)
		return xaBeX64AvxDagSumIvs(
			tdag,
			alWrap((i + 1)),
			n,
			uses,
			func() any {
				if alEq(alHead(nd), alSym("iv")) {
					idx := nth(1, nd)
					return i64VecSet(ivUses, idx, alWrap((alVecRef(ivUses, idx) + alVecRef(uses, i))))
				} else {
					return ivUses
				}
			}(),
		)
	}
}

// Build a list `(0 1 k k+1 ... 15)` of free YMM register indices with reserved scratch `0` and `1` first.
func xaBeX64AvxFreeList(k any, acc any) any {
	if (k >= 16) {
		return alCons(0, alCons(1, reverse(acc)))
	} else {
		return xaBeX64AvxFreeList(alWrap((k + 1)), alCons(k, acc))
	}
}

// Allocate sequential YMM registers for list `xs` starting at `nxt`, returning `(list vec-of-ymms next-ymm)`.
// local
func xaBeX64AvxAllocSeq(xs any, nxt any, acc any) any {
	if (xs == nil) {
		return []any{xaAirListToVec(reverse(acc)), nxt}
	} else {
		return xaBeX64AvxAllocSeq(alTail(xs), alWrap((nxt + 1)), alCons(nxt, acc))
	}
}

// Allocate sequential YMM registers for each key in `ks`, returning `(list map next-ymm)`.
// local
func xaBeX64AvxAllocMap(ks any, nxt any, m any) any {
	if (ks == nil) {
		return []any{m, nxt}
	} else {
		return xaBeX64AvxAllocMap(alTail(ks), alWrap((nxt + 1)), alPut(m, alHead(ks), nxt))
	}
}

// Extract IV register numbers from `ivs` alist.
// local
func xaBeX64AvxIvRegs(ivs any, acc any) any {
	if (ivs == nil) {
		return reverse(acc)
	} else {
		return xaBeX64AvxIvRegs(alTail(ivs), alCons(alHead(alHead(ivs)), acc))
	}
}

// Assign pinned YMM registers (starting at `ymm2`, keeping `ymm0`/`ymm1` always free) for `nv` (`1` or `2`) 4-lane groups.
// Returns a 10-slot vec: `0:inv-ys 1:mhi-m 2:ones-y 3:zero-y 4:delta-m 5:iv0 6:iv1 7:acc0 8:acc1 9:free`.
// local
func xaBeX64AvxAllocPins(plan any, info any, nv int64) any {
	ivVecs := nth(1, plan)
	invConsts := nth(2, plan)
	accRoots := nth(3, plan)
	ivs := nth(4, plan)
	onesP := nth(2, info)
	zeroP := nth(3, info)
	mulInv := nth(5, info)
	r0 := xaBeX64AvxAllocSeq(invConsts, 2, nil)
	r1 := xaBeX64AvxAllocMap(mapKeys(mulInv), nth(1, r0), map[any]any{})
	n0 := nth(1, r1)
	onesY := func() any { if alTruthy(onesP) { return n0 }; return -1 }()
	n1 := func() any { if alTruthy(onesP) { return alWrap((n0 + 1)) }; return n0 }()
	zeroY := func() any { if alTruthy(zeroP) { return n1 }; return -1 }()
	n2 := func() any { if alTruthy(zeroP) { return alWrap((n1 + 1)) }; return n1 }()
	rd := xaBeX64AvxAllocMap(xaBeX64AvxIvRegs(ivs, nil), n2, map[any]any{})
	ri0 := xaBeX64AvxAllocSeq(ivVecs, nth(1, rd), nil)
	ri1 := func() any { if (nv == 2) { return xaBeX64AvxAllocSeq(ivVecs, nth(1, ri0), nil) }; return []any{nil, nth(1, ri0)} }()
	ra0 := xaBeX64AvxAllocSeq(accRoots, nth(1, ri1), nil)
	ra1 := func() any { if (nv == 2) { return xaBeX64AvxAllocSeq(accRoots, nth(1, ra0), nil) }; return []any{nil, nth(1, ra0)} }()
	endY := nth(1, ra1)
	if (endY > 16) {
		return nil
	} else {
		return []any{
			nth(0, r0),
			nth(0, r1),
			onesY,
			zeroY,
			nth(0, rd),
			nth(0, ri0),
			nth(0, ri1),
			nth(0, ra0),
			nth(0, ra1),
			xaBeX64AvxFreeList(endY, nil),
		}
	}
}

// Emit GPR instructions computing affine `(base pos neg imm)` into `tmp`, prepended onto reversed `acc`.
// local
func xaBeX64AvxEmitAff(tmp any, base any, pos any, neg any, imm any, acc any) any {
	initSt := func() any {
		if (!(base == nil)) {
			return []any{alCons([]any{1, tmp, base}, acc), pos, imm}
		} else if (!(imm == 0)) {
			return []any{alCons([]any{4, tmp, imm}, acc), pos, 0}
		} else if pairp(pos) {
			return []any{alCons([]any{1, tmp, alHead(pos)}, acc), alTail(pos), imm}
		} else {
			return []any{alCons([]any{163, tmp, tmp}, acc), nil, 0}
		}
	}()
	a2 := xaBeX64AvxEmitAffOps(
		tmp,
		24,
		neg,
		xaBeX64AvxEmitAffOps(tmp, 23, nth(1, initSt), nth(0, initSt)),
	)
	remI := nth(2, initSt)
	if (remI == 0) {
		return a2
	} else {
		return alCons([]any{11, tmp, remI}, a2)
	}
}

// Emit `(op tmp r)` for each register `r` in `rs`, prepended onto reversed `acc`.
// local
func xaBeX64AvxEmitAffOps(tmp any, op any, rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeX64AvxEmitAffOps(tmp, op, alTail(rs), alCons([]any{op, tmp, alHead(rs)}, acc))
	}
}

// Emit 256-bit AVX2 preheader broadcasts for invariant constants and `vpshufd $0xB1` high-dword multiplier copies.
func xaBeX64AvxEmitConsts(ics any, i any, invYs any, mhiM any, tmp any, acc any) any {
	if (ics == nil) {
		return acc
	} else {
		ck := alHead(ics)
		y := alVecRef(invYs, i)
		a1 := func() any { if alEq(alHead(ck), alSym("reg")) { return xaBeX64AvxV256Bcast(y, alTail(ck), acc) }; return xaBeX64AvxV256BcastImm(y, alTail(ck), tmp, acc) }()
		mh := alGet(mhiM, i)
		return xaBeX64AvxEmitConsts(
			alTail(ics),
			alWrap((i + 1)),
			invYs,
			mhiM,
			tmp,
			func() any { if (mh == nil) { return a1 }; return alCons([]any{255, mh, y, 177}, a1) }(),
		)
	}
}

// Emit 256-bit `ones` (`vpcmpeqb`) and `zero` (`vpxor`) constant masks when needed by `not`/`neg`.
func xaBeX64AvxEmitV256Masks(pins any, acc any) any {
	oy := alVecRef(pins, 2)
	a1 := func() any { if (oy < 0) { return acc }; return alCons([]any{131, oy, oy, oy}, acc) }()
	zy := alVecRef(pins, 3)
	if (zy < 0) {
		return a1
	} else {
		return alCons([]any{113, zy, zy, zy}, a1)
	}
}

// Broadcast `1 * D` into each IV's delta YMM register `delta-m[r]`.
// local
func xaBeX64AvxEmitDeltas1(ivs any, deltaM any, tmp any, acc any) any {
	if (ivs == nil) {
		return acc
	} else {
		ent := alHead(ivs)
		d := alTail(ent)
		return xaBeX64AvxEmitDeltas1(
			alTail(ivs),
			deltaM,
			tmp,
			xaBeX64AvxV256Bcast(
				alGet(deltaM, alHead(ent)),
				tmp,
				xaBeX64AvxEmitAff(tmp, nil, nth(1, d), nth(2, d), nth(3, d), acc),
			),
		)
	}
}

// Scale every IV delta YMM in `delta-m` from `1 * D` to `scale-k * D` (`1..4`).
// local
func xaBeX64AvxScaleDeltas(ivs any, deltaM any, scaleK int64, acc any) any {
	if (ivs == nil) {
		return acc
	} else {
		return xaBeX64AvxScaleDeltas(
			alTail(ivs),
			deltaM,
			scaleK,
			xaBeX64AvxScaleY(alGet(deltaM, alHead(alHead(ivs))), scaleK, acc),
		)
	}
}

// Pack four 64-bit lanes `[r+o0, r+o1, r+o2, r+o3]` into `ymm_y` (`y >= 2`) via 100% VEX ops using scratch `ymm0`/`ymm1`/`tmp`.
// local
func xaBeX64AvxPack4(y any, r any, o0 any, o1 any, o2 any, o3 any, tmp any, acc any) any {
	a0 := alCons([]any{259, y, tmp}, xaBeX64AvxEmitAff(tmp, r, nth(1, o0), nth(2, o0), nth(3, o0), acc))
	a1 := alCons([]any{252, y, y, 0}, alCons([]any{259, 0, tmp}, xaBeX64AvxEmitAff(tmp, r, nth(1, o1), nth(2, o1), nth(3, o1), a0)))
	a2 := alCons([]any{259, 0, tmp}, xaBeX64AvxEmitAff(tmp, r, nth(1, o2), nth(2, o2), nth(3, o2), a1))
	a3 := alCons([]any{252, 0, 0, 1}, alCons([]any{259, 1, tmp}, xaBeX64AvxEmitAff(tmp, r, nth(1, o3), nth(2, o3), nth(3, o3), a2)))
	return alCons([]any{257, y, y, 0, 1}, a3)
}

// Pack 4-lane AVX2 IV vectors `iv0` (and `iv1 = iv0 + D` when `nv = 2`), optionally shifting `iv0` by `+D` for hybrid modes.
// local
func xaBeX64AvxPackIvs(ivVecs any, i any, iv0Ys any, iv1Ys any, deltaM any, nv int64, shift0P any, tmp any, acc any) any {
	if (ivVecs == nil) {
		return acc
	} else {
		ivk := alHead(ivVecs)
		r := nth(0, ivk)
		y0 := alVecRef(iv0Ys, i)
		yd := alGet(deltaM, r)
		a1 := xaBeX64AvxPack4(y0, r, nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), tmp, acc)
		a2 := func() any { if alTruthy(shift0P) { return alCons([]any{172, y0, y0, yd}, a1) }; return a1 }()
		a3 := func() any { if (nv == 2) { return alCons([]any{172, alVecRef(iv1Ys, i), y0, yd}, a2) }; return a2 }()
		return xaBeX64AvxPackIvs(alTail(ivVecs), alWrap((i + 1)), iv0Ys, iv1Ys, deltaM, nv, shift0P, tmp, a3)
	}
}

// Add invariant affine delta `d = (nil pos neg imm)` into GPR `tmp`.
// local
func xaBeX64AvxEmitAffAdd(tmp any, d any, acc any) any {
	a2 := xaBeX64AvxEmitAffOps(tmp, 24, nth(2, d), xaBeX64AvxEmitAffOps(tmp, 23, nth(1, d), acc))
	im := nth(3, d)
	if (im == 0) {
		return a2
	} else {
		return alCons([]any{11, tmp, im}, a2)
	}
}

// Emit identity initialization (`0` via `vpxor`, `-1` via `vpcmpeqb`) for each 256-bit AVX2 accumulator in `acc-roots`.
// local
func xaBeX64AvxEmitAccInits(accRoots any, i any, accYs any, acc any) any {
	if (accRoots == nil) {
		return acc
	} else {
		rop := nth(1, alHead(accRoots))
		ya := alVecRef(accYs, i)
		return xaBeX64AvxEmitAccInits(
			alTail(accRoots),
			alWrap((i + 1)),
			accYs,
			alCons(func() any { if alEq(rop, alSym("and")) { return []any{131, ya, ya, ya} }; return []any{113, ya, ya, ya} }(), acc),
		)
	}
}

// Emit common 256-bit AVX2 preheader: constants, masks, `1*D` deltas, packed IVs (`iv0`/`iv1`), scaled deltas, and acc inits.
// local
func xaBeX64AvxEmitV256Pre(plan any, pins any, nv int64, shift0P any, scaleK int64, tmp any, acc any) any {
	a1 := xaBeX64AvxEmitConsts(nth(2, plan), 0, alVecRef(pins, 0), alVecRef(pins, 1), tmp, acc)
	a2 := xaBeX64AvxEmitV256Masks(pins, a1)
	a3 := xaBeX64AvxEmitDeltas1(nth(4, plan), alVecRef(pins, 4), tmp, a2)
	a4 := xaBeX64AvxPackIvs(
		nth(1, plan),
		0,
		alVecRef(pins, 5),
		alVecRef(pins, 6),
		alVecRef(pins, 4),
		nv,
		shift0P,
		tmp,
		a3,
	)
	a5 := xaBeX64AvxScaleDeltas(nth(4, plan), alVecRef(pins, 4), scaleK, a4)
	a6 := xaBeX64AvxEmitAccInits(nth(3, plan), 0, alVecRef(pins, 7), a5)
	if (nv == 2) {
		return xaBeX64AvxEmitAccInits(nth(3, plan), 0, alVecRef(pins, 8), a6)
	} else {
		return a6
	}
}

// Copy an `i64-vec` of length `n` into a fresh `i64-vec`.
// local
func xaBeX64AvxCopyIv(src any, i any, n any, dst any) any {
	if (i >= n) {
		return dst
	} else {
		return xaBeX64AvxCopyIv(src, alWrap((i + 1)), n, i64VecSet(dst, i, alVecRef(src, i)))
	}
}

// Decrement remaining use of `cid`: frees dead temp YMM, or advances IV via `vpaddq` on final consumer.
// local
func xaBeX64AvxV256Dec(cid any, keepY any, tdag any, ivVecs any, rem any, ivRem any, loc any, ivYs any, deltaM any, free any, acc any) any {
	r1 := alWrap((alVecRef(rem, cid) - 1))
	rem1 := i64VecSet(rem, cid, r1)
	nd := alVecRef(tdag, cid)
	tag := alHead(nd)
	if alEq(tag, alSym("iv")) {
		idx := nth(1, nd)
		ir1 := alWrap((alVecRef(ivRem, idx) - 1))
		ivr1 := i64VecSet(ivRem, idx, ir1)
		if (ir1 == 0) {
			yiv := alVecRef(ivYs, idx)
			yd := alGet(deltaM, nth(0, nth(idx, ivVecs)))
			return []any{rem1, ivr1, free, alCons([]any{172, yiv, yiv, yd}, acc)}
		} else {
			return []any{rem1, ivr1, free, acc}
		}
	} else if (alEq(tag, alSym("inv")) || alEq(tag, alSym("acc"))) {
		return []any{rem1, ivRem, free, acc}
	} else if ((r1 == 0) && (!(alVecRef(loc, cid) == keepY))) {
		return []any{rem1, ivRem, alCons(alVecRef(loc, cid), free), acc}
	} else {
		return []any{rem1, ivRem, free, acc}
	}
}

// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op (`rem[cid] == 1`).
// local
func xaBeX64AvxTempDiesP(cid any, tdag any, rem any) any {
	tag := alHead(alVecRef(tdag, cid))
	return ((!(alEq(tag, alSym("iv")))) &&
		(!(alEq(tag, alSym("inv")))) &&
		(!(alEq(tag, alSym("acc")))) &&
		(alVecRef(rem, cid) == 1))
}

// Emit first-class 256-bit AVX2 64-bit shift or rotate `(op ra k)` (4×64-bit lanes); returns `(list dst rem iv-rem free acc)` or nil.
// local
func xaBeX64AvxEmitV256Sh(op any, a any, k any, tdag any, ivVecs any, rem any, ivRem any, loc any, ivYs any, deltaM any, free any, acc any) any {
	ra := alVecRef(loc, a)
	reuse := xaBeX64AvxTempDiesP(a, tdag, rem)
	if (alEq(op, alSym("ror")) && (!(k == 32))) {
		if ((free == nil) || ((!alTruthy(reuse)) && (alTail(free) == nil))) {
			return nil
		} else {
			t0 := func() any { if alTruthy(reuse) { return ra }; return alHead(free) }()
			t1 := func() any { if alTruthy(reuse) { return alHead(free) }; return alHead(alTail(free)) }()
			f1 := func() any { if alTruthy(reuse) { return alTail(free) }; return alTail(alTail(free)) }()
			a1 := alCons([]any{174, t0, t0, t1}, alCons([]any{253, t0, ra, k}, alCons([]any{254, t1, ra, alWrap((64 - k))}, acc)))
			return alCons(t0, xaBeX64AvxV256Dec(a, t0, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, alCons(t1, f1), a1))
		}
	} else if ((!alTruthy(reuse)) && (free == nil)) {
		return nil
	} else {
		dst := func() any { if alTruthy(reuse) { return ra }; return alHead(free) }()
		f1 := func() any { if alTruthy(reuse) { return free }; return alTail(free) }()
		ins := func() any {
			if alEq(op, alSym("shr")) {
				return []any{253, dst, ra, k}
			} else if alEq(op, alSym("shl")) {
				return []any{254, dst, ra, k}
			} else {
				return []any{255, dst, ra, 177}
			}
		}()
		return alCons(dst, xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, alCons(ins, acc)))
	}
}

// Emit first-class 256-bit AVX2 64-bit multiply `(a * b)` mod 2^64 (invariant or variable); returns `(list dst rem iv-rem free acc)` or nil.
// local
func xaBeX64AvxEmitV256Mul(a any, b any, tdag any, ivVecs any, rem any, ivRem any, loc any, pins any, ivYs any, deltaM any, free any, acc any) any {
	na := alVecRef(tdag, a)
	nb := alVecRef(tdag, b)
	invB := alEq(alHead(nb), alSym("inv"))
	invA := ((!alTruthy(invB)) && alEq(alHead(na), alSym("inv")))
	if (alTruthy(invB) || alTruthy(invA)) {
		xid := func() any { if alTruthy(invB) { return a }; return b }()
		mid := func() any { if alTruthy(invB) { return b }; return a }()
		invIdx := nth(1, func() any { if alTruthy(invB) { return nb }; return na }())
		rx := alVecRef(loc, xid)
		ym := alVecRef(alVecRef(pins, 0), invIdx)
		ymh := alGet(alVecRef(pins, 1), invIdx)
		reuseX := xaBeX64AvxTempDiesP(xid, tdag, rem)
		if ((free == nil) ||
			(alTail(free) == nil) ||
			((!alTruthy(reuseX)) && (alTail(alTail(free)) == nil))) {
			return nil
		} else {
			t0 := func() any { if alTruthy(reuseX) { return rx }; return alHead(free) }()
			t1 := func() any { if alTruthy(reuseX) { return alHead(free) }; return alHead(alTail(free)) }()
			t2 := func() any { if alTruthy(reuseX) { return alHead(alTail(free)) }; return nth(2, free) }()
			f1 := func() any { if alTruthy(reuseX) { return alTail(alTail(free)) }; return alTail(alTail(alTail(free))) }()
			a1 := alCons([]any{172, t0, t0, t1}, alCons([]any{254, t1, t1, 32}, alCons([]any{172, t1, t1, t2}, alCons([]any{251, t1, t1, ym}, alCons([]any{251, t0, rx, ym}, alCons([]any{251, t2, rx, ymh}, alCons([]any{255, t1, rx, 177}, acc)))))))
			d1 := xaBeX64AvxV256Dec(
				xid,
				t0,
				tdag,
				ivVecs,
				rem,
				ivRem,
				loc,
				ivYs,
				deltaM,
				alCons(t1, alCons(t2, f1)),
				a1,
			)
			d2 := xaBeX64AvxV256Dec(
				mid,
				t0,
				tdag,
				ivVecs,
				nth(0, d1),
				nth(1, d1),
				loc,
				ivYs,
				deltaM,
				nth(2, d1),
				nth(3, d1),
			)
			return alCons(t0, d2)
		}
	} else if ((free == nil) || (alTail(free) == nil) || (alTail(alTail(free)) == nil)) {
		return nil
	} else {
		ra := alVecRef(loc, a)
		rb := alVecRef(loc, b)
		t0 := alHead(free)
		t1 := alHead(alTail(free))
		t2 := nth(2, free)
		f1 := alTail(alTail(alTail(free)))
		a1 := alCons([]any{172, t0, t0, t1}, alCons([]any{254, t1, t1, 32}, alCons([]any{172, t1, t1, t2}, alCons([]any{251, t0, ra, rb}, alCons([]any{251, t2, t2, ra}, alCons([]any{251, t1, t1, rb}, alCons([]any{255, t2, rb, 177}, alCons([]any{255, t1, ra, 177}, acc))))))))
		d1 := xaBeX64AvxV256Dec(
			a,
			t0,
			tdag,
			ivVecs,
			rem,
			ivRem,
			loc,
			ivYs,
			deltaM,
			alCons(t1, alCons(t2, f1)),
			a1,
		)
		d2 := xaBeX64AvxV256Dec(
			b,
			t0,
			tdag,
			ivVecs,
			nth(0, d1),
			nth(1, d1),
			loc,
			ivYs,
			deltaM,
			nth(2, d1),
			nth(3, d1),
		)
		return alCons(t0, d2)
	}
}

// Emit one 256-bit AVX2 template DAG node `i`, returning `(list loc rem iv-rem free acc)` or nil on YMM exhaustion.
// local
func xaBeX64AvxEmitV256Node(i any, tdag any, ivVecs any, rem any, ivRem any, loc any, pins any, ivYs any, deltaM any, free any, acc any) any {
	nd := alVecRef(tdag, i)
	tag := alHead(nd)
	if alEq(tag, alSym("iv")) {
		return []any{i64VecSet(loc, i, alVecRef(ivYs, nth(1, nd))), rem, ivRem, free, acc}
	} else if alEq(tag, alSym("inv")) {
		return []any{i64VecSet(loc, i, alVecRef(alVecRef(pins, 0), nth(1, nd))), rem, ivRem, free, acc}
	} else if alEq(tag, alSym("un")) {
		op := nth(1, nd)
		a := nth(2, nd)
		ra := alVecRef(loc, a)
		reuse := xaBeX64AvxTempDiesP(a, tdag, rem)
		if ((!alTruthy(reuse)) && (free == nil)) {
			return nil
		} else {
			dst := func() any { if alTruthy(reuse) { return ra }; return alHead(free) }()
			f1 := func() any { if alTruthy(reuse) { return free }; return alTail(free) }()
			ins := func() any { if alEq(op, alSym("not")) { return []any{113, dst, ra, alVecRef(pins, 2)} }; return []any{249, dst, alVecRef(pins, 3), ra} }()
			return alCons(i64VecSet(loc, i, dst), xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, alCons(ins, acc)))
		}
	} else if alEq(tag, alSym("sh")) {
		sr := xaBeX64AvxEmitV256Sh(
			nth(1, nd),
			nth(2, nd),
			nth(3, nd),
			tdag,
			ivVecs,
			rem,
			ivRem,
			loc,
			ivYs,
			deltaM,
			free,
			acc,
		)
		if (sr == nil) {
			return nil
		} else {
			return alCons(i64VecSet(loc, i, alHead(sr)), alTail(sr))
		}
	} else {
		op := nth(1, nd)
		a := nth(2, nd)
		b := nth(3, nd)
		if alEq(op, alSym("mul")) {
			mr := xaBeX64AvxEmitV256Mul(a, b, tdag, ivVecs, rem, ivRem, loc, pins, ivYs, deltaM, free, acc)
			if (mr == nil) {
				return nil
			} else {
				return alCons(i64VecSet(loc, i, alHead(mr)), alTail(mr))
			}
		} else {
			ra := alVecRef(loc, a)
			rb := alVecRef(loc, b)
			raOk := xaBeX64AvxTempDiesP(a, tdag, rem)
			rbOk := alAnd((!alTruthy(raOk)), func() any { return xaBeX64AvxTempDiesP(b, tdag, rem) })
			reuse := alOr(raOk, func() any { return rbOk })
			if ((!alTruthy(reuse)) && (free == nil)) {
				return nil
			} else {
				dst := func() any {
					if alTruthy(raOk) {
						return ra
					} else if alTruthy(rbOk) {
						return rb
					} else {
						return alHead(free)
					}
				}()
				f1 := func() any { if alTruthy(reuse) { return free }; return alTail(free) }()
				a1 := alCons(xaBeX64AvxV256Bin(op, dst, ra, rb), acc)
				d1 := xaBeX64AvxV256Dec(a, dst, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, f1, a1)
				d2 := xaBeX64AvxV256Dec(
					b,
					dst,
					tdag,
					ivVecs,
					nth(0, d1),
					nth(1, d1),
					loc,
					ivYs,
					deltaM,
					nth(2, d1),
					nth(3, d1),
				)
				return alCons(i64VecSet(loc, i, dst), d2)
			}
		}
	}
}

// Emit all 256-bit AVX2 DAG nodes `0..n-1`, returning `(list loc rem iv-rem free acc)` or nil.
func xaBeX64AvxEmitV256Loop(i any, n any, tdag any, ivVecs any, rem any, ivRem any, loc any, pins any, ivYs any, deltaM any, free any, acc any) any {
	if (i >= n) {
		return []any{loc, rem, ivRem, free, acc}
	} else {
		r := xaBeX64AvxEmitV256Node(i, tdag, ivVecs, rem, ivRem, loc, pins, ivYs, deltaM, free, acc)
		if (r == nil) {
			return nil
		} else {
			return xaBeX64AvxEmitV256Loop(
				alWrap((i + 1)),
				n,
				tdag,
				ivVecs,
				nth(1, r),
				nth(2, r),
				nth(0, r),
				pins,
				ivYs,
				deltaM,
				nth(3, r),
				nth(4, r),
			)
		}
	}
}

// Fold each DAG accumulator root into its 256-bit AVX2 accumulator `acc-ys[j]`.
// local
func xaBeX64AvxEmitV256Accs(roots any, j any, tdag any, ivVecs any, rem any, ivRem any, loc any, ivYs any, deltaM any, accYs any, free any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		rt := alHead(roots)
		rop := nth(1, rt)
		tid := nth(2, rt)
		ya := alVecRef(accYs, j)
		ins := xaBeX64AvxV256Bin(rop, ya, ya, alVecRef(loc, tid))
		d1 := xaBeX64AvxV256Dec(tid, -1, tdag, ivVecs, rem, ivRem, loc, ivYs, deltaM, free, alCons(ins, acc))
		return xaBeX64AvxEmitV256Accs(
			alTail(roots),
			alWrap((j + 1)),
			tdag,
			ivVecs,
			nth(0, d1),
			nth(1, d1),
			loc,
			ivYs,
			deltaM,
			accYs,
			nth(2, d1),
			nth(3, d1),
		)
	}
}

// Emit one complete 4-lane 256-bit AVX2 DAG body + accumulator updates; returns reversed IR or nil.
// local
func xaBeX64AvxEmitV256Dag(plan any, info any, pins any, ivYs any, deltaM any, accYs any, free any, acc any) any {
	tdag := nth(0, plan)
	nt := alLen(tdag)
	ivVecs := nth(1, plan)
	ni := xaListLen(ivVecs)
	rem := xaBeX64AvxCopyIv(nth(0, info), 0, nt, i64VecMake(nt, 0))
	ivRem := xaBeX64AvxCopyIv(nth(1, info), 0, ni, i64VecMake(ni, 0))
	r := xaBeX64AvxEmitV256Loop(
		0,
		nt,
		tdag,
		ivVecs,
		rem,
		ivRem,
		i64VecMake(nt, -1),
		pins,
		ivYs,
		deltaM,
		free,
		acc,
	)
	if (r == nil) {
		return nil
	} else {
		return xaBeX64AvxEmitV256Accs(
			nth(3, plan),
			0,
			tdag,
			ivVecs,
			nth(1, r),
			nth(2, r),
			nth(0, r),
			ivYs,
			deltaM,
			accYs,
			nth(3, r),
			nth(4, r),
		)
	}
}

// Decrement scalar DAG node use in hybrid emitter; advances scalar IV on final use unless ping-pong already stepped it.
// local
func xaBeX64AvxScDec(cid any, keepR any, tdag any, invConsts any, rem any, loc any, ppP any, ivStep any, free any, acc any) any {
	r1 := alWrap((alVecRef(rem, cid) - 1))
	rem1 := i64VecSet(rem, cid, r1)
	tag := alHead(alVecRef(tdag, cid))
	pinP := ((alEq(tag, alSym("iv")) && (!alTruthy(ppP))) ||
		(alEq(tag, alSym("inv")) &&
			alEq(alHead(nth(nth(1, alVecRef(tdag, cid)), invConsts)), alSym("reg"))))
	if (alEq(tag, alSym("iv")) && (!alTruthy(ppP)) && (r1 == 0)) {
		return []any{rem1, free, alCons(ivStep, acc)}
	} else if (alTruthy(pinP) || (!(r1 == 0)) || (alVecRef(loc, cid) == keepR)) {
		return []any{rem1, free, acc}
	} else {
		return []any{rem1, alCons(alVecRef(loc, cid), free), acc}
	}
}

// True when scalar DAG node `cid` is a modifiable temp dying at this use (`rem[cid] == 1`).
// local
func xaBeX64AvxScDiesP(cid any, tdag any, invConsts any, rem any, ppP any) any {
	nd := alVecRef(tdag, cid)
	return alAnd(
		(alVecRef(rem, cid) == 1),
		func() any {
			return alOr(
				alAnd(alEq(alHead(nd), alSym("iv")), func() any { return ppP }),
				func() any {
					return ((!(alEq(alHead(nd), alSym("iv")))) &&
						(!(alEq(alHead(nd), alSym("inv")) && alEq(alHead(nth(nth(1, nd), invConsts)), alSym("reg")))))
				},
			)
		},
	)
}

// Emit one scalar GPR DAG node `i` for a hybrid scalar lane; returns `(list loc rem free acc)` or nil.
// local
func xaBeX64AvxEmitScNode(i any, tdag any, invConsts any, rem any, loc any, rIv any, ppP any, ivStep any, free any, acc any) any {
	nd := alVecRef(tdag, i)
	tag := alHead(nd)
	if alEq(tag, alSym("iv")) {
		return []any{i64VecSet(loc, i, rIv), rem, free, acc}
	} else if alEq(tag, alSym("inv")) {
		ck := nth(nth(1, nd), invConsts)
		if alEq(alHead(ck), alSym("reg")) {
			return []any{i64VecSet(loc, i, alTail(ck)), rem, free, acc}
		} else if (free == nil) {
			return nil
		} else {
			dst := alHead(free)
			return []any{i64VecSet(loc, i, dst), rem, alTail(free), alCons([]any{4, dst, alTail(ck)}, acc)}
		}
	} else if (alEq(tag, alSym("un")) || alEq(tag, alSym("sh"))) {
		op := nth(1, nd)
		a := nth(2, nd)
		ra := alVecRef(loc, a)
		reuse := xaBeX64AvxScDiesP(a, tdag, invConsts, rem, ppP)
		if ((!alTruthy(reuse)) && (free == nil)) {
			return nil
		} else {
			dst := func() any { if alTruthy(reuse) { return ra }; return alHead(free) }()
			f1 := func() any { if alTruthy(reuse) { return free }; return alTail(free) }()
			a0 := func() any { if alTruthy(reuse) { return acc }; return alCons([]any{1, dst, ra}, acc) }()
			ins := func() any {
				if alEq(op, alSym("not")) {
					return []any{62, dst}
				} else if alEq(op, alSym("neg")) {
					return []any{61, dst}
				} else if alEq(op, alSym("shl")) {
					return []any{34, dst, nth(3, nd)}
				} else if alEq(op, alSym("shr")) {
					return []any{35, dst, nth(3, nd)}
				} else {
					return []any{183, dst, nth(3, nd)}
				}
			}()
			d1 := xaBeX64AvxScDec(a, dst, tdag, invConsts, rem, loc, ppP, ivStep, f1, alCons(ins, a0))
			return alCons(i64VecSet(loc, i, dst), d1)
		}
	} else {
		op := nth(1, nd)
		a := nth(2, nd)
		b := nth(3, nd)
		ra := alVecRef(loc, a)
		rb := alVecRef(loc, b)
		raOk := xaBeX64AvxScDiesP(a, tdag, invConsts, rem, ppP)
		rbOk := alAnd(
			(!alTruthy(raOk)),
			func() any {
				return alAnd(
					(!(alEq(op, alSym("sub")))),
					func() any {
						return xaBeX64AvxScDiesP(b, tdag, invConsts, rem, ppP)
					},
				)
			},
		)
		reuse := alOr(raOk, func() any { return rbOk })
		if ((!alTruthy(reuse)) && (free == nil)) {
			return nil
		} else {
			dst := func() any {
				if alTruthy(raOk) {
					return ra
				} else if alTruthy(rbOk) {
					return rb
				} else {
					return alHead(free)
				}
			}()
			f1 := func() any { if alTruthy(reuse) { return free }; return alTail(free) }()
			a1 := func() any {
				if alTruthy(raOk) {
					return alCons(xaBeX64AvxScBin(op, ra, rb), acc)
				} else if alTruthy(rbOk) {
					return alCons(xaBeX64AvxScBin(op, rb, ra), acc)
				} else {
					return alCons(xaBeX64AvxScBin(op, dst, rb), alCons([]any{1, dst, ra}, acc))
				}
			}()
			d1 := xaBeX64AvxScDec(a, dst, tdag, invConsts, rem, loc, ppP, ivStep, f1, a1)
			d2 := xaBeX64AvxScDec(b, dst, tdag, invConsts, nth(0, d1), loc, ppP, ivStep, nth(1, d1), nth(2, d1))
			return alCons(i64VecSet(loc, i, dst), d2)
		}
	}
}

// Loop emitting all scalar DAG nodes `0..n-1` for one hybrid scalar lane.
// local
func xaBeX64AvxEmitScLoop(i any, n any, tdag any, invConsts any, rem any, loc any, rIv any, ppP any, ivStep any, free any, acc any) any {
	if (i >= n) {
		return []any{loc, rem, free, acc}
	} else {
		r := xaBeX64AvxEmitScNode(i, tdag, invConsts, rem, loc, rIv, ppP, ivStep, free, acc)
		if (r == nil) {
			return nil
		} else {
			return xaBeX64AvxEmitScLoop(
				alWrap((i + 1)),
				n,
				tdag,
				invConsts,
				nth(1, r),
				nth(0, r),
				rIv,
				ppP,
				ivStep,
				nth(2, r),
				nth(3, r),
			)
		}
	}
}

// Emit one complete scalar lane for single-IV/single-acc hybrid loop, returning forward IR list or nil.
// local
func xaBeX64AvxEmitScLane(plan any, info any, rIv any, ppP any, ivStep any, rAcc any, free any) any {
	tdag := nth(0, plan)
	nt := alLen(tdag)
	invConsts := nth(2, plan)
	rt := alHead(nth(3, plan))
	rop := nth(1, rt)
	tid := nth(2, rt)
	rem := xaBeX64AvxCopyIv(nth(0, info), 0, nt, i64VecMake(nt, 0))
	a0 := func() any { if alTruthy(ppP) { return []any{ivStep} }; return nil }()
	r := xaBeX64AvxEmitScLoop(
		0,
		nt,
		tdag,
		invConsts,
		rem,
		i64VecMake(nt, -1),
		rIv,
		ppP,
		ivStep,
		free,
		a0,
	)
	if (r == nil) {
		return nil
	} else {
		loc := nth(0, r)
		a1 := alCons(xaBeX64AvxScBin(rop, rAcc, alVecRef(loc, tid)), nth(3, r))
		d1 := xaBeX64AvxScDec(tid, -1, tdag, invConsts, nth(1, r), loc, ppP, ivStep, nth(2, r), a1)
		return reverse(nth(2, d1))
	}
}

// Split forward instruction list `xs` by taking up to `k` elements onto reversed `acc`; returns `(cons new-acc rest)`.
// local
func xaBeX64AvxTakeRev(xs any, k int64, acc any) any {
	if ((xs == nil) || (k <= 0)) {
		return alCons(acc, xs)
	} else {
		return xaBeX64AvxTakeRev(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Interleave forward AVX2 instruction list `vxs` evenly across a list of forward scalar lane lists `slanes` onto reversed `acc`.
func xaBeX64AvxInterleave(slanes any, vxs any, nRem int64, acc any) any {
	if (slanes == nil) {
		return xaRevPrepend(vxs, acc)
	} else {
		a1 := xaRevPrepend(alHead(slanes), acc)
		vlen := xaListLen(vxs)
		q := func() any { if (nRem <= 1) { return vlen }; return alDiv(alWrap((vlen + alWrap((nRem - 1)))), nRem) }()
		tk := xaBeX64AvxTakeRev(vxs, q, a1)
		return xaBeX64AvxInterleave(alTail(slanes), alTail(tk), alWrap((nRem - 1)), alHead(tk))
	}
}

// Collect bitmask of GPRs referenced as `(reg . r)` inside `inv-consts`.
// local
func xaBeX64AvxInvRegMask(ics any, m any) any {
	if (ics == nil) {
		return m
	} else {
		ck := alHead(ics)
		return xaBeX64AvxInvRegMask(
			alTail(ics),
			func() any { if alEq(alHead(ck), alSym("reg")) { return (m | alWrap(alShl(1, alTail(ck)))) }; return m }(),
		)
	}
}

// Collect all caller-saved GPRs in `cands` whose bit is 0 in `mask`.
// local
func xaBeX64AvxFreeGprs(mask any, cands any, acc any) any {
	if (cands == nil) {
		return reverse(acc)
	} else {
		return xaBeX64AvxFreeGprs(
			mask,
			alTail(cands),
			func() any { if ((mask & alWrap(alShl(1, alHead(cands)))) == 0) { return alCons(alHead(cands), acc) }; return acc }(),
		)
	}
}

// Pair up to `need` stashable GPRs from `cands` (absent from `forbid`) with spare XMMs (keeping `>= 3` XMMs free).
// local
func xaBeX64AvxStashGprs(cands any, forbid any, freeXs any, need int64, acc any) any {
	if ((cands == nil) || (need <= 0) || (xaListLen(freeXs) <= 3)) {
		return []any{reverse(acc), freeXs}
	} else {
		r := alHead(cands)
		if (!((forbid & alWrap(alShl(1, r))) == 0)) {
			return xaBeX64AvxStashGprs(alTail(cands), forbid, freeXs, need, acc)
		} else {
			rx := reverse(freeXs)
			xs := alHead(rx)
			f1 := reverse(alTail(rx))
			return xaBeX64AvxStashGprs(
				alTail(cands),
				(forbid | alWrap(alShl(1, r))),
				f1,
				alWrap((need - 1)),
				alCons(alCons(r, xs), acc),
			)
		}
	}
}

// Emit `(259 x r)` (`vmovq xmm, r`) saves for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
func xaBeX64AvxEmitStashes(stashes any, acc any) any {
	if (stashes == nil) {
		return acc
	} else {
		return xaBeX64AvxEmitStashes(
			alTail(stashes),
			alCons([]any{259, alTail(alHead(stashes)), alHead(alHead(stashes))}, acc),
		)
	}
}

// Emit `(260 r x)` (`vmovq r, xmm`) restores for stashed `(r . x)` pairs, prepended onto reversed `acc`.
// local
func xaBeX64AvxEmitRestores(stashes any, acc any) any {
	if (stashes == nil) {
		return acc
	} else {
		return xaBeX64AvxEmitRestores(
			alTail(stashes),
			alCons([]any{260, alHead(alHead(stashes)), alTail(alHead(stashes))}, acc),
		)
	}
}

// Emit scalar accumulator identity init (`xor r, r` for xor/add/or, `mov r, -1` for and) onto reversed `acc`.
// local
func xaBeX64AvxInitScAcc(r any, rop any, acc any) any {
	return alCons(func() any { if alEq(rop, alSym("and")) { return []any{4, r, -1} }; return []any{163, r, r} }(), acc)
}

// Merge 2nd-group 256-bit AVX2 accumulators `acc1-ys` into `acc0-ys`.
// local
func xaBeX64AvxMergeAccs(roots any, j any, acc0Ys any, acc1Ys any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		rop := nth(1, alHead(roots))
		y0 := alVecRef(acc0Ys, j)
		y1 := alVecRef(acc1Ys, j)
		return xaBeX64AvxMergeAccs(
			alTail(roots),
			alWrap((j + 1)),
			acc0Ys,
			acc1Ys,
			alCons(xaBeX64AvxV256Bin(rop, y0, y0, y1), acc),
		)
	}
}

// Horizontally reduce each 4-lane 256-bit AVX2 accumulator `acc0-ys[j]` into its scalar GPR `r` via scratch `ymm0`/`tmp`.
// local
func xaBeX64AvxHreduceAccs(roots any, j any, acc0Ys any, tmp any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		rt := alHead(roots)
		r := nth(0, rt)
		rop := nth(1, rt)
		y0 := alVecRef(acc0Ys, j)
		a1 := alCons(xaBeX64AvxScBin(rop, r, tmp), alCons([]any{260, tmp, y0}, alCons(xaBeX64AvxV256Bin(rop, y0, y0, 0), alCons([]any{255, 0, y0, 238}, alCons(xaBeX64AvxV256Bin(rop, y0, y0, 0), alCons([]any{258, 0, y0, 1}, acc))))))
		return xaBeX64AvxHreduceAccs(alTail(roots), alWrap((j + 1)), acc0Ys, tmp, a1)
	}
}

// Locate the first `iv-vec` entry whose base GPR is `r`, returning `(cons index lane0-offset)`.
// local
func xaBeX64AvxFindIvVec(r any, ivVecs any, i any) any {
	if (nth(0, alHead(ivVecs)) == r) {
		return alCons(i, nth(1, alHead(ivVecs)))
	} else {
		return xaBeX64AvxFindIvVec(r, alTail(ivVecs), alWrap((i + 1)))
	}
}

// Recover final scalar value for each IV `r` as `lane0(ymmIV0) - off_0` (exact mod 2^64).
// local
func xaBeX64AvxRecoverIvs(ivs any, ivVecs any, iv0Ys any, tmp any, acc any) any {
	if (ivs == nil) {
		return acc
	} else {
		r := alHead(alHead(ivs))
		ivInfo := xaBeX64AvxFindIvVec(r, ivVecs, 0)
		o0 := alTail(ivInfo)
		a1 := alCons([]any{260, r, alVecRef(iv0Ys, alHead(ivInfo))}, acc)
		a2 := func() any { if (pairp(nth(1, o0)) || pairp(nth(2, o0)) || (!(nth(3, o0) == 0))) { return alCons([]any{24, r, tmp}, xaBeX64AvxEmitAff(tmp, nil, nth(1, o0), nth(2, o0), nth(3, o0), a1)) }; return a1 }()
		return xaBeX64AvxRecoverIvs(alTail(ivs), ivVecs, iv0Ys, tmp, a2)
	}
}

// Recover scalar IV `r` directly from live scalar `r = s_final + o0` as `r - o0` via `tmp`.
// local
func xaBeX64AvxRecoverScIv(r any, o0 any, tmp any, acc any) any {
	if (pairp(nth(1, o0)) || pairp(nth(2, o0)) || (!(nth(3, o0) == 0))) {
		return alCons([]any{24, r, tmp}, xaBeX64AvxEmitAff(tmp, nil, nth(1, o0), nth(2, o0), nth(3, o0), acc))
	} else {
		return acc
	}
}

// Emit trip-count guard jumping to `skip-lbl` unless strictly more than `4 * vstep` counter units remain.
// local
func xaBeX64AvxEmitGuard(kind any, cnt any, vstep0 any, lim any, tmp any, skipLbl any, acc any) any {
	return xaBeX64AvxEmitGuardK(
		kind,
		cnt,
		func() any { if (alEq(kind, alSym("jl-i")) && (!(alTruthy(xaBeX64I32Fits((lim - (4 * vstep0))))))) { return vstep0 }; return alWrap((4 * vstep0)) }(),
		lim,
		tmp,
		skipLbl,
		acc,
	)
}

// Emit the guard of `xa-be-x64-avx-emit-guard` for minimum remaining counter units `vstep`.
// local
func xaBeX64AvxEmitGuardK(kind any, cnt any, vstep any, lim any, tmp any, skipLbl any, acc any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("js"):
		return alCons([]any{5, "ge", skipLbl}, alCons([]any{10, cnt, alWrap((0 - vstep))}, acc))
	case alSym("jl-i"):
		return alCons([]any{5, "ge", skipLbl}, alCons([]any{10, cnt, alWrap((lim - vstep))}, acc))
	case alSym("jl-r"):
		return alCons([]any{5, "le", skipLbl}, alCons([]any{10, tmp, vstep}, alCons([]any{5, "o", skipLbl}, alCons([]any{24, tmp, cnt}, alCons([]any{1, tmp, lim}, acc)))))
	case alSym("jl-m"):
		return alCons([]any{5, "le", skipLbl}, alCons([]any{10, tmp, vstep}, alCons([]any{5, "o", skipLbl}, alCons([]any{24, tmp, cnt}, alCons([]any{2, tmp, 5, alHead(lim)}, acc)))))
	default:
		return alCons([]any{5, "le", skipLbl}, alCons([]any{10, cnt, vstep}, acc))
	}
}

// Emit counter bias (`js`/`jg`/`jne1`) or `tmp = lim - vstep` (`jl-r`/`jl-m`) right before entering a stepped loop.
// local
func xaBeX64AvxEmitBias(kind any, cnt any, vstep any, lim any, tmp any, acc any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("js"):
		return alCons([]any{11, cnt, vstep}, acc)
	case alSym("jl-r"):
		return alCons([]any{12, tmp, vstep}, alCons([]any{1, tmp, lim}, acc))
	case alSym("jl-m"):
		return alCons([]any{12, tmp, vstep}, alCons([]any{2, tmp, 5, alHead(lim)}, acc))
	case alSym("jg"), alSym("jne1"):
		return alCons([]any{12, cnt, vstep}, acc)
	default:
		return acc
	}
}

// Emit counter unbias after exiting a biased loop.
// local
func xaBeX64AvxEmitUnbias(kind any, cnt any, vstep any, acc any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("js"):
		return alCons([]any{12, cnt, vstep}, acc)
	case alSym("jg"), alSym("jne1"):
		return alCons([]any{11, cnt, vstep}, acc)
	default:
		return acc
	}
}

// Emit backedge latch for a biased stepped loop.
// local
func xaBeX64AvxEmitLatch(kind any, cnt any, vstep any, lim any, tmp any, lbl any, acc any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case alSym("js"):
		return alCons([]any{5, "s", lbl}, alCons([]any{11, cnt, vstep}, acc))
	case alSym("jl-i"):
		return alCons([]any{5, "l", lbl}, alCons([]any{10, cnt, alWrap((lim - vstep))}, alCons([]any{11, cnt, vstep}, acc)))
	case alSym("jl-r"), alSym("jl-m"):
		return alCons([]any{5, "l", lbl}, alCons([]any{22, cnt, tmp}, alCons([]any{11, cnt, vstep}, acc)))
	default:
		return alCons([]any{5, "g", lbl}, alCons([]any{12, cnt, vstep}, acc))
	}
}

// Rewrite `orig-loop` (instructions between `L_hdr` and its backedge) with its backedge targeting `l-sc`.
func xaBeX64AvxRetargetSc(origRev any, lSc any) any {
	jcc := alHead(origRev)
	return reverse(alCons([]any{alHead(jcc), nth(1, jcc), lSc}, alTail(origRev)))
}

// Allocate `k` module-unique numeric local labels from `cmod`, returning `(cons lbls new-cmod)`.
func xaBeX64AvxAllocLbls(k int64, cmod any, acc any) any {
	if (k <= 0) {
		return alCons(reverse(acc), cmod)
	} else {
		lp := xaCmodLabel(".Lavx_", cmod)
		return xaBeX64AvxAllocLbls(alWrap((k - 1)), alTail(lp), alCons(alHead(lp), acc))
	}
}

// Count `(iv ...)` nodes in `tdag`; hybrid scalar modes require exactly one `(iv 0)` node (at index 0).
// local
func xaBeX64AvxCountIvNodes(tdag any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeX64AvxCountIvNodes(
			tdag,
			alWrap((i + 1)),
			n,
			func() any { if alEq(alHead(alVecRef(tdag, i)), alSym("iv")) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Compute bitmask of all GPRs in list `rs`.
// local
func xaBeX64AvxRegListMask(rs any, m any) any {
	if (rs == nil) {
		return m
	} else {
		return xaBeX64AvxRegListMask(alTail(rs), (m | alWrap(alShl(1, alHead(rs)))))
	}
}

// Emit a pair of zero-mov Mode-1 scalar lanes `(r0, stp0)` and `(r1, stp1)`; when `a1 < 0` and both results land in
// `r0`/`r1`, tree-fold `(r1 rop r0)` then `(a0 rop r1)` to halve the `a0` dependency chain with zero extra GPRs/insns.
// local
func xaBeX64AvxEmitPpPair(plan any, info any, r0 any, stp0 any, r1 any, stp1 any, a0 any, a1 any) any {
	tdag := nth(0, plan)
	nt := alLen(tdag)
	ics := nth(2, plan)
	rt := alHead(nth(3, plan))
	rop := nth(1, rt)
	tid := nth(2, rt)
	rem0 := xaBeX64AvxCopyIv(nth(0, info), 0, nt, i64VecMake(nt, 0))
	rem1 := xaBeX64AvxCopyIv(nth(0, info), 0, nt, i64VecMake(nt, 0))
	c0 := xaBeX64AvxEmitScLoop(
		0,
		nt,
		tdag,
		ics,
		rem0,
		i64VecMake(nt, -1),
		r0,
		true,
		stp0,
		nil,
		[]any{stp0},
	)
	c1 := func() any {
		if (c0 == nil) {
			return nil
		} else {
			return xaBeX64AvxEmitScLoop(
				0,
				nt,
				tdag,
				ics,
				rem1,
				i64VecMake(nt, -1),
				r1,
				true,
				stp1,
				nil,
				[]any{stp1},
			)
		}
	}()
	if (c1 == nil) {
		return nil
	} else {
		k0 := alVecRef(nth(0, c0), tid)
		k1 := alVecRef(nth(0, c1), tid)
		if ((a1 < 0) && (k0 == r0) && (k1 == r1) && (!(r0 == r1))) {
			return []any{
				reverse(nth(3, c0)),
				reverse(alCons(xaBeX64AvxScBin(rop, a0, r1), alCons(xaBeX64AvxScBin(rop, r1, r0), nth(3, c1)))),
			}
		} else {
			return []any{
				reverse(alCons(xaBeX64AvxScBin(rop, a0, k0), nth(3, c0))),
				reverse(alCons(xaBeX64AvxScBin(rop, func() any { if (a1 >= 0) { return a1 }; return a0 }(), k1), nth(3, c1))),
			}
		}
	}
}

// Build Hybrid Mode 1 (`8s + 16v` zero-mov 2-round ping-pong = 24 lanes/iter, `vstep = 6 * step`), or nil.
// local
func xaBeX64AvxTryHybPp(lHdr any, latch any, plan any, info any, origRev any, freeGs any, forbidSt any, tmp any, cmod any) any {
	kind := nth(0, latch)
	cnt := nth(1, latch)
	step := nth(2, latch)
	lim := nth(3, latch)
	tdag := nth(0, plan)
	ivVecs := nth(1, plan)
	accRoots := nth(3, plan)
	ivs := nth(4, plan)
	u := nth(5, plan)
	s6 := alWrap((6 * step))
	ok := alAnd(
		(u == 4),
		func() any {
			return alAnd(
				(xaListLen(ivs) == 1),
				func() any {
					return alAnd(
						(xaListLen(ivVecs) == 1),
						func() any {
							return alAnd(
								(xaListLen(accRoots) == 1),
								func() any {
									return alAnd(
										(xaBeX64AvxCountIvNodes(tdag, 0, alLen(tdag), 0) == 1),
										func() any {
											return alAnd(
												alEq(alHead(alVecRef(tdag, 0)), alSym("iv")),
												func() any {
													return alAnd(
														(!(alTruthy(nth(4, info)))),
														func() any {
															return alAnd(
																(alLen(tdag) <= 6),
																func() any {
																	return alAnd(
																		(alVecRef(nth(0, info), 0) == 1),
																		func() any {
																			return alAnd(
																				(xaListLen(freeGs) >= 4),
																				func() any {
																					return alAnd(
																						xaBeX64I32Fits((6 * step)),
																						func() any {
																							return alOr((!(alEq(kind, alSym("jl-i")))), func() any { return xaBeX64I32Fits((lim - (6 * step))) })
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
	if (!alTruthy(ok)) {
		return nil
	} else {
		pins := xaBeX64AvxAllocPins(plan, info, 2)
		if (pins == nil) {
			return nil
		} else {
			s0 := alHead(alHead(ivs))
			d := alTail(alHead(ivs))
			ivk := alHead(ivVecs)
			o0 := nth(1, ivk)
			o1 := nth(2, ivk)
			o2 := nth(3, ivk)
			o3 := nth(4, ivk)
			a0 := nth(0, alHead(accRoots))
			rop := nth(1, alHead(accRoots))
			s1 := nth(0, freeGs)
			s2 := nth(1, freeGs)
			s3 := nth(2, freeGs)
			st12 := nth(3, freeGs)
			restGs := alTail(alTail(alTail(alTail(freeGs))))
			needSt := alWrap((3 - xaListLen(restGs)))
			fb := (forbidSt | xaBeX64AvxRegListMask(freeGs, 0))
			sr := func() any { if (needSt > 0) { return xaBeX64AvxStashGprs([]any{7, 8, 9, 10, 11, 0, 1, 2, 6}, fb, alVecRef(pins, 9), needSt, nil) }; return []any{nil, alVecRef(pins, 9)} }()
			stashes := nth(0, sr)
			fys := nth(1, sr)
			pool := xaAppendFast(restGs, xaBeX64AvxIvRegs(stashes, nil))
			if (xaListLen(pool) < 2) {
				return nil
			} else {
				p0 := nth(0, pool)
				p1 := nth(1, pool)
				a1 := func() any { if (xaListLen(pool) >= 3) { return nth(2, pool) }; return -1 }()
				q0 := xaBeX64AvxEmitPpPair(
					plan,
					info,
					s0,
					[]any{148, p0, s0, st12, 0, 0},
					s1,
					[]any{148, p1, s1, st12, 0, 0},
					a0,
					a1,
				)
				q1 := func() any {
					if (q0 == nil) {
						return nil
					} else {
						return xaBeX64AvxEmitPpPair(
							plan,
							info,
							s2,
							[]any{148, s0, s2, st12, 0, 0},
							s3,
							[]any{148, s1, s3, st12, 0, 0},
							a0,
							a1,
						)
					}
				}()
				q2 := func() any {
					if (q1 == nil) {
						return nil
					} else {
						return xaBeX64AvxEmitPpPair(
							plan,
							info,
							s0,
							[]any{148, s2, s0, st12, 0, 0},
							s1,
							[]any{148, s3, s1, st12, 0, 0},
							a0,
							a1,
						)
					}
				}()
				q3 := func() any {
					if (q2 == nil) {
						return nil
					} else {
						return xaBeX64AvxEmitPpPair(
							plan,
							info,
							p0,
							[]any{148, s0, p0, st12, 0, 0},
							p1,
							[]any{148, s1, p1, st12, 0, 0},
							a0,
							a1,
						)
					}
				}()
				v0 := xaBeX64AvxEmitV256Dag(
					plan,
					info,
					pins,
					alVecRef(pins, 5),
					alVecRef(pins, 4),
					alVecRef(pins, 7),
					fys,
					nil,
				)
				v1 := xaBeX64AvxEmitV256Dag(
					plan,
					info,
					pins,
					alVecRef(pins, 6),
					alVecRef(pins, 4),
					alVecRef(pins, 8),
					fys,
					nil,
				)
				if ((q3 == nil) || (v0 == nil) || (v1 == nil)) {
					return nil
				} else {
					al := xaBeX64AvxAllocLbls(2, cmod, nil)
					ls := alHead(al)
					cm1 := alTail(al)
					lHyb := nth(0, ls)
					lSc := nth(1, ls)
					jlrP := alEq(kind, alSym("jl-r"))
					p00 := func() any { if alTruthy(jlrP) { return alCons([]any{5, "o", lSc}, alCons([]any{11, tmp, s6}, alCons([]any{1, tmp, lim}, []any{[]any{0, lHdr}}))) }; return []any{[]any{0, lHdr}} }()
					p0_2 := xaBeX64AvxEmitGuard(kind, cnt, s6, lim, tmp, lSc, p00)
					p1_2 := alCons([]any{5, "e", lSc}, alCons([]any{28, tmp, tmp}, alCons([]any{16, tmp, "rt_has_avx2_fma"}, p0_2)))
					p2 := xaBeX64AvxEmitV256Pre(plan, pins, 2, true, 3, tmp, p1_2)
					p3 := xaBeX64AvxEmitAff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p2)
					p4 := xaBeX64AvxEmitAff(s2, s0, nth(1, o2), nth(2, o2), nth(3, o2), p3)
					p5 := xaBeX64AvxEmitAff(s3, s0, nth(1, o3), nth(2, o3), nth(3, o3), p4)
					p6 := xaBeX64AvxEmitAffAdd(s0, o0, p5)
					p7 := alCons([]any{148, st12, st12, st12, 1, 0}, xaBeX64AvxEmitAff(st12, nil, nth(1, d), nth(2, d), nth(3, d), p6))
					p8 := xaBeX64AvxEmitStashes(stashes, p7)
					p9 := func() any { if (a1 >= 0) { return xaBeX64AvxInitScAcc(a1, rop, p8) }; return p8 }()
					p10 := func() any { if alTruthy(jlrP) { return alCons([]any{11, cnt, s6}, p9) }; return xaBeX64AvxEmitBias(kind, cnt, s6, lim, tmp, p9) }()
					b0_2 := alCons([]any{0, lHyb}, alCons([]any{191}, p10))
					b1 := xaBeX64AvxInterleave(q0, reverse(v0), 2, b0_2)
					b2 := xaBeX64AvxInterleave(q1, reverse(v1), 2, b1)
					b3 := xaBeX64AvxInterleave(q2, reverse(v0), 2, b2)
					b4 := xaBeX64AvxInterleave(q3, reverse(v1), 2, b3)
					e0 := func() any { if alTruthy(jlrP) { return alCons([]any{5, "l", lHyb}, alCons([]any{22, cnt, lim}, alCons([]any{11, cnt, s6}, b4))) }; return xaBeX64AvxEmitLatch(kind, cnt, s6, lim, tmp, lHyb, b4) }()
					e1 := func() any { if (a1 >= 0) { return alCons(xaBeX64AvxScBin(rop, a0, a1), e0) }; return e0 }()
					e2 := xaBeX64AvxMergeAccs(accRoots, 0, alVecRef(pins, 7), alVecRef(pins, 8), e1)
					e3 := xaBeX64AvxHreduceAccs(accRoots, 0, alVecRef(pins, 7), p0, e2)
					e4 := alCons([]any{105}, xaBeX64AvxEmitRestores(stashes, e3))
					e5 := xaBeX64AvxRecoverScIv(s0, o0, s1, e4)
					e6 := func() any { if alTruthy(jlrP) { return alCons([]any{12, cnt, s6}, e5) }; return xaBeX64AvxEmitUnbias(kind, cnt, s6, e5) }()
					sc := alCons([]any{0, lSc}, xaBeX64AvxRetargetSc(origRev, lSc))
					return alCons(xaRevPrepend(e6, sc), cm1)
				}
			}
		}
	}
}

// Build Hybrid Mode 2 (`4s + 8v` = 12 lanes/iter for `nv=2`, or `4s + 4v` = 8 lanes/iter for `nv=1`), or nil.
// local
func xaBeX64AvxTryHybHeavyNv(lHdr any, latch any, plan any, info any, origRev any, freeGs any, forbidSt any, tmp any, cmod any, nv int64) any {
	kind := nth(0, latch)
	cnt := nth(1, latch)
	step := nth(2, latch)
	lim := nth(3, latch)
	tdag := nth(0, plan)
	ivVecs := nth(1, plan)
	accRoots := nth(3, plan)
	ivs := nth(4, plan)
	u := nth(5, plan)
	mult := alWrap((nv + 1))
	vstep := alWrap((mult * step))
	step2 := func() any {
		if ((u == 4) &&
			(xaListLen(ivs) == 1) &&
			(xaListLen(ivVecs) == 1) &&
			(xaListLen(accRoots) == 1) &&
			(xaBeX64AvxCountIvNodes(tdag, 0, alLen(tdag), 0) == 1)) {
			ivk := alHead(ivVecs)
			return xaBeX64AvxStep2(nth(1, ivk), nth(2, ivk), nth(3, ivk), nth(4, ivk), alTail(alHead(ivs)))
		} else {
			return nil
		}
	}()
	ok := alAnd(
		(!(step2 == nil)),
		func() any {
			return alAnd(
				(xaListLen(freeGs) >= 2),
				func() any {
					return alAnd(
						xaBeX64I32Fits((mult * step)),
						func() any {
							return alOr(
								(!(alEq(kind, alSym("jl-i")))),
								func() any {
									return xaBeX64I32Fits((lim - (mult * step)))
								},
							)
						},
					)
				},
			)
		},
	)
	if (!alTruthy(ok)) {
		return nil
	} else {
		pins := xaBeX64AvxAllocPins(plan, info, nv)
		if (pins == nil) {
			return nil
		} else {
			s0 := alHead(alHead(ivs))
			ivk := alHead(ivVecs)
			o0 := nth(1, ivk)
			o1 := nth(2, ivk)
			a0 := nth(0, alHead(accRoots))
			rop := nth(1, alHead(accRoots))
			s1 := nth(0, freeGs)
			st2 := nth(1, freeGs)
			restGs := alTail(alTail(freeGs))
			needSt := alWrap((4 - xaListLen(restGs)))
			fb := (forbidSt | xaBeX64AvxRegListMask(freeGs, 0))
			sr := func() any { if (needSt > 0) { return xaBeX64AvxStashGprs([]any{10, 8, 9, 11, 0, 1, 2, 6, 7}, fb, alVecRef(pins, 9), needSt, nil) }; return []any{nil, alVecRef(pins, 9)} }()
			stashes := nth(0, sr)
			fys := nth(1, sr)
			pool := xaAppendFast(restGs, xaBeX64AvxIvRegs(stashes, nil))
			if (xaListLen(pool) < 3) {
				return nil
			} else {
				scT0 := nth(0, pool)
				scT1 := nth(1, pool)
				stBig := nth(2, pool)
				a1 := func() any { if (xaListLen(pool) >= 4) { return nth(3, pool) }; return -1 }()
				accB := func() any { if (a1 >= 0) { return a1 }; return a0 }()
				scFree := []any{scT0, scT1}
				l0 := xaBeX64AvxEmitScLane(plan, info, s0, nil, []any{23, s0, st2}, a0, scFree)
				l1 := xaBeX64AvxEmitScLane(plan, info, s1, nil, []any{23, s1, st2}, accB, scFree)
				l2 := xaBeX64AvxEmitScLane(plan, info, s0, nil, []any{23, s0, stBig}, a0, scFree)
				l3 := xaBeX64AvxEmitScLane(plan, info, s1, nil, []any{23, s1, stBig}, accB, scFree)
				v0 := xaBeX64AvxEmitV256Dag(
					plan,
					info,
					pins,
					alVecRef(pins, 5),
					alVecRef(pins, 4),
					alVecRef(pins, 7),
					fys,
					nil,
				)
				v1 := func() any {
					if ((v0 == nil) || (nv == 1)) {
						return v0
					} else {
						return xaBeX64AvxEmitV256Dag(
							plan,
							info,
							pins,
							alVecRef(pins, 6),
							alVecRef(pins, 4),
							alVecRef(pins, 8),
							fys,
							nil,
						)
					}
				}()
				if ((l0 == nil) || (l1 == nil) || (l2 == nil) || (l3 == nil) || (v0 == nil) || (v1 == nil)) {
					return nil
				} else {
					al := xaBeX64AvxAllocLbls(2, cmod, nil)
					ls := alHead(al)
					cm1 := alTail(al)
					lHyb := nth(0, ls)
					lSc := nth(1, ls)
					p0_2 := xaBeX64AvxEmitGuard(kind, cnt, vstep, lim, tmp, lSc, []any{[]any{0, lHdr}})
					p1_2 := alCons([]any{5, "e", lSc}, alCons([]any{28, tmp, tmp}, alCons([]any{16, tmp, "rt_has_avx2_fma"}, p0_2)))
					p2 := xaBeX64AvxEmitV256Pre(plan, pins, nv, true, mult, tmp, p1_2)
					p3 := xaBeX64AvxEmitAff(s1, s0, nth(1, o1), nth(2, o1), nth(3, o1), p2)
					p4 := xaBeX64AvxEmitAffAdd(s0, o0, p3)
					p5 := xaBeX64AvxEmitAff(st2, nil, nth(1, step2), nth(2, step2), nth(3, step2), p4)
					p6 := xaBeX64AvxEmitStashes(stashes, p5)
					p7 := alCons([]any{148, stBig, st2, st2, func() any { if (nv == 2) { return 2 }; return 1 }(), 0}, p6)
					p8 := func() any { if (a1 >= 0) { return xaBeX64AvxInitScAcc(a1, rop, p7) }; return p7 }()
					p9 := xaBeX64AvxEmitBias(kind, cnt, vstep, lim, tmp, p8)
					b0_2 := alCons([]any{0, lHyb}, alCons([]any{191}, p9))
					b1 := func() any {
						if (nv == 2) {
							return xaBeX64AvxInterleave(
								[]any{l2, l3},
								reverse(v1),
								2,
								xaBeX64AvxInterleave([]any{l0, l1}, reverse(v0), 2, b0_2),
							)
						} else {
							return xaBeX64AvxInterleave([]any{l0, l1, l2, l3}, reverse(v0), 4, b0_2)
						}
					}()
					e0 := xaBeX64AvxEmitLatch(kind, cnt, vstep, lim, tmp, lHyb, b1)
					e1 := func() any { if (a1 >= 0) { return alCons(xaBeX64AvxScBin(rop, a0, a1), e0) }; return e0 }()
					e2 := func() any { if (nv == 2) { return xaBeX64AvxMergeAccs(accRoots, 0, alVecRef(pins, 7), alVecRef(pins, 8), e1) }; return e1 }()
					e3 := xaBeX64AvxHreduceAccs(accRoots, 0, alVecRef(pins, 7), scT0, e2)
					e4 := alCons([]any{105}, xaBeX64AvxEmitRestores(stashes, e3))
					e5 := xaBeX64AvxRecoverScIv(s0, o0, s1, e4)
					e6 := xaBeX64AvxEmitUnbias(kind, cnt, vstep, e5)
					sc := alCons([]any{0, lSc}, xaBeX64AvxRetargetSc(origRev, lSc))
					return alCons(xaRevPrepend(e6, sc), cm1)
				}
			}
		}
	}
}

// Build Pure 256-bit AVX2 mode (`0s + 8v` for `u=4, nv=2` or `0s + 4v` for `u=1,2,4, nv=1`), or nil.
// local
func xaBeX64AvxTryPureV256Nv(lHdr any, latch any, plan any, info any, origRev any, tmp any, cmod any, nv int64) any {
	kind := nth(0, latch)
	cnt := nth(1, latch)
	step := nth(2, latch)
	lim := nth(3, latch)
	u := nth(5, plan)
	scaleK := func() any {
		__xar_case_k := u
		switch __xar_case_k {
		case 4:
			return nv
		case 2:
			return 2
		default:
			return 4
		}
	}()
	vstep := alWrap((scaleK * step))
	limOk := alAnd(
		xaBeX64I32Fits((scaleK * step)),
		func() any {
			return alOr(
				(!(alEq(kind, alSym("jl-i")))),
				func() any {
					return xaBeX64I32Fits((lim - (scaleK * step)))
				},
			)
		},
	)
	if (!alTruthy(limOk)) {
		return nil
	} else {
		pins := xaBeX64AvxAllocPins(plan, info, nv)
		if (pins == nil) {
			return nil
		} else {
			fys := alVecRef(pins, 9)
			b0 := xaBeX64AvxEmitV256Dag(
				plan,
				info,
				pins,
				alVecRef(pins, 5),
				alVecRef(pins, 4),
				alVecRef(pins, 7),
				fys,
				nil,
			)
			b1_2 := func() any {
				if ((b0 == nil) || (nv == 1)) {
					return b0
				} else {
					return xaBeX64AvxEmitV256Dag(
						plan,
						info,
						pins,
						alVecRef(pins, 6),
						alVecRef(pins, 4),
						alVecRef(pins, 8),
						fys,
						b0,
					)
				}
			}()
			if (b1_2 == nil) {
				return nil
			} else {
				al := xaBeX64AvxAllocLbls(2, cmod, nil)
				ls := alHead(al)
				cm1 := alTail(al)
				lVec := nth(0, ls)
				lSc := nth(1, ls)
				a0 := xaBeX64AvxEmitGuard(kind, cnt, vstep, lim, tmp, lSc, []any{[]any{0, lHdr}})
				a1 := alCons([]any{5, "e", lSc}, alCons([]any{28, tmp, tmp}, alCons([]any{16, tmp, "rt_has_avx2_fma"}, a0)))
				a2 := xaBeX64AvxEmitV256Pre(plan, pins, nv, nil, scaleK, tmp, a1)
				a3 := xaBeX64AvxEmitBias(kind, cnt, vstep, lim, tmp, a2)
				a4 := xaAppendFast(b1_2, alCons([]any{0, lVec}, alCons([]any{191}, a3)))
				a5 := xaBeX64AvxEmitLatch(kind, cnt, vstep, lim, tmp, lVec, a4)
				a6 := func() any { if (nv == 2) { return xaBeX64AvxMergeAccs(nth(3, plan), 0, alVecRef(pins, 7), alVecRef(pins, 8), a5) }; return a5 }()
				a7 := xaBeX64AvxHreduceAccs(nth(3, plan), 0, alVecRef(pins, 7), tmp, a6)
				a8 := alCons([]any{105}, xaBeX64AvxRecoverIvs(nth(4, plan), nth(1, plan), alVecRef(pins, 5), tmp, a7))
				a9 := xaBeX64AvxEmitUnbias(kind, cnt, vstep, a8)
				sc := alCons([]any{0, lSc}, xaBeX64AvxRetargetSc(origRev, lSc))
				return alCons(xaRevPrepend(a9, sc), cm1)
			}
		}
	}
}

// Build guarded Hybrid Scalar+AVX2 or Pure 256-bit AVX2 loop IR using 100% first-class opcodes 0..260.
// local
func xaBeX64AvxBuildLoop(lHdr any, latch any, plan any, origRev any, entryLive any, exitLive any, cmod any) any {
	kind := nth(0, latch)
	cnt := nth(1, latch)
	lim := nth(3, latch)
	copyR := nth(5, latch)
	defM := nth(6, plan)
	useM := nth(7, plan)
	tdag := nth(0, plan)
	nt := alLen(tdag)
	ni := xaListLen(nth(1, plan))
	busyAll := (48 | (entryLive | (exitLive | (defM | (useM | (alWrap(alShl(1, cnt)) | (func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }() | func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }())))))))
	tmpCands := xaBeX64AvxFreeGprs(busyAll, []any{11, 10, 0, 1, 2, 6, 7, 8, 9}, nil)
	tmp := func() any { if (tmpCands == nil) { return -1 }; return alHead(tmpCands) }()
	if ((tmp < 0) || (!((entryLive & 65536) == 0)) || (!((exitLive & 65536) == 0))) {
		return nil
	} else {
		i0 := xaBeX64AvxDagInfoLoop(
			tdag,
			0,
			nt,
			i64VecMake(nt, 0),
			i64VecMake(ni, 0),
			[]any{nil, nil, nil},
			map[any]any{},
		)
		u1 := xaBeX64AvxDagAddRoots(nth(3, plan), nth(0, i0))
		info := []any{
			u1,
			xaBeX64AvxDagSumIvs(tdag, 0, nt, u1, nth(1, i0)),
			nth(2, i0),
			nth(3, i0),
			nth(4, i0),
			nth(5, i0),
		}
		invRm := xaBeX64AvxInvRegMask(nth(2, plan), 0)
		keepTmp := func() any { if (alEq(kind, alSym("jl-r")) || alEq(kind, alSym("jl-m"))) { return alWrap(alShl(1, tmp)) }; return 0 }()
		liveHyb := (48 | (entryLive | (exitLive | (invRm | (keepTmp | (alWrap(alShl(1, cnt)) | (func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }() | func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }())))))))
		freeGs := xaBeX64AvxFreeGprs(liveHyb, []any{2, 11, 6, 7, 9, 10, 0, 1, 8}, nil)
		forbidSt := (61496 | ((exitLive & 65535) | (invRm | (keepTmp | (alWrap(alShl(1, cnt)) | (func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }() | (func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }() | (func() any { if pairp(nth(4, plan)) { return alWrap(alShl(1, alHead(alHead(nth(4, plan))))) }; return 0 }() | func() any { if pairp(nth(3, plan)) { return alWrap(alShl(1, nth(0, alHead(nth(3, plan))))) }; return 0 }()))))))))
		freePp := func() any { if alEq(kind, alSym("jl-r")) { return alCons(tmp, freeGs) }; return freeGs }()
		r1 := xaBeX64AvxTryHybPp(lHdr, latch, plan, info, origRev, freePp, forbidSt, tmp, cmod)
		if (!(r1 == nil)) {
			return r1
		} else {
			r2 := xaBeX64AvxTryHybHeavyNv(lHdr, latch, plan, info, origRev, freeGs, forbidSt, tmp, cmod, 2)
			if (!(r2 == nil)) {
				return r2
			} else {
				r3 := xaBeX64AvxTryHybHeavyNv(lHdr, latch, plan, info, origRev, freeGs, forbidSt, tmp, cmod, 1)
				if (!(r3 == nil)) {
					return r3
				} else {
					r4 := func() any { if (nth(5, plan) == 4) { return xaBeX64AvxTryPureV256Nv(lHdr, latch, plan, info, origRev, tmp, cmod, 2) }; return nil }()
					if (!(r4 == nil)) {
						return r4
					} else {
						return xaBeX64AvxTryPureV256Nv(lHdr, latch, plan, info, origRev, tmp, cmod, 1)
					}
				}
			}
		}
	}
}

// Compute live-mask right after the exact backedge `jcc` at `skip-n` instructions from the end of `rev-body`
// (fails closed with -1 if `skip-n < 0` or `rev-body` does not land on `jcc`, so a later backedge to the same header
// inside the same `lv-split` block can never mask live uses between the first and second backedges).
func xaBeX64AvxExitLive(revBody any, skipN any, live any, jcc any, lblToBid any, liveInM any, retMask any) any {
	if ((revBody == nil) || (skipN < 0)) {
		return -1
	} else if (skipN == 0) {
		if alEqual(alHead(revBody), jcc) {
			return live
		} else {
			return -1
		}
	} else {
		return xaBeX64AvxExitLive(
			alTail(revBody),
			alWrap((skipN - 1)),
			xaBeX64LvStep(alHead(revBody), live, lblToBid, liveInM, nil, retMask),
			jcc,
			lblToBid,
			liveInM,
			retMask,
		)
	}
}

// Collect instructions of a single-block loop starting right after `(0 l-hdr)` up to `(5/6 cc l-hdr)`.
// Returns `(cons rev-loop-insts-incl-jcc rest-after-jcc)` or nil if another label/branch/call occurs first.
// local
func xaBeX64AvxCollectLoop(xs any, lHdr any, n any, acc any) any {
	if ((xs == nil) || (n > 160)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), lHdr)) {
			return alCons(alCons(ins, acc), alTail(xs))
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 59) ||
			(op == 60)) {
			return nil
		} else {
			return xaBeX64AvxCollectLoop(alTail(xs), lHdr, alWrap((n + 1)), alCons(ins, acc))
		}
	}
}

// Retarget final write-only VEX destination in reversed `prep-rev` from `res-y` to `dst-y`, or prepend `vpor`.
func xaBeX64AvxRetargetY(prepRev any, resY any, dstY any) any {
	if (resY == dstY) {
		return prepRev
	} else if (pairp(prepRev) &&
		(nth(1, alHead(prepRev)) == resY) &&
		alTruthy(func() any {
			__xar_case_k := alHead(alHead(prepRev))
			switch __xar_case_k {
			case 113, 172, 174, 249, 250, 251, 252, 253, 254, 255, 264, 265:
				return true
			default:
				return nil
			}
		}())) {
		return alCons(alCons(alHead(alHead(prepRev)), alCons(dstY, alTail(alTail(alHead(prepRev))))), alTail(prepRev))
	} else {
		return alCons([]any{174, dstY, resY, resY}, prepRev)
	}
}

// Build guarded 4-lane 256-bit AVX2 u64 load-prep + serial scalar fold loop IR (64 B hybrid or 64 B pure-AVX2 pipeline).
// local
func xaBeX64LfBuild(lh any, lf any, entryLive any, exitLive any, origRev any, cmod any) any {
	kind := nth(0, lf)
	cnt := nth(1, lf)
	lim := nth(2, lf)
	idxR := nth(3, lf)
	step := nth(4, lf)
	base := nth(5, lf)
	disp := nth(6, lf)
	tdag := nth(7, lf)
	invConsts := nth(8, lf)
	kOut := nth(9, lf)
	kTid := nth(10, lf)
	fold := nth(11, lf)
	laneWm := nth(12, lf)
	laneRm := nth(13, lf)
	invRm := nth(14, lf)
	lane0 := nth(16, lf)
	busy := (48 | (entryLive | (exitLive | (laneWm | (laneRm | (invRm | (alWrap(alShl(1, base)) | (alWrap(alShl(1, cnt)) | func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }()))))))))
	uCands := xaBeX64AvxFreeGprs(busy, []any{9, 10, 11, 2, 8, 6, 7, 0, 1}, nil)
	limOk := alOr(
		alEq(kind, alSym("jl-r")),
		func() any {
			return alAnd(xaBeX64I32Fits((lim + step)), func() any { return xaBeX64I32Fits((4 * step)) })
		},
	)
	if ((uCands == nil) || (!alTruthy(limOk))) {
		return nil
	} else {
		uIdx := alHead(uCands)
		nt := alLen(tdag)
		i0 := xaBeX64AvxDagInfoLoop(
			tdag,
			0,
			nt,
			i64VecMake(nt, 0),
			i64VecMake(1, 0),
			[]any{nil, nil, nil},
			map[any]any{},
		)
		u1 := i64VecSet(nth(0, i0), kTid, alWrap((alVecRef(nth(0, i0), kTid) + 1)))
		r0 := xaBeX64AvxAllocSeq(invConsts, 2, nil)
		r1 := xaBeX64AvxAllocMap(mapKeys(nth(5, i0)), nth(1, r0), map[any]any{})
		n0 := nth(1, r1)
		oy := func() any { if alTruthy(nth(2, i0)) { return n0 }; return -1 }()
		n1 := func() any { if alTruthy(nth(2, i0)) { return alWrap((n0 + 1)) }; return n0 }()
		zy := func() any { if alTruthy(nth(3, i0)) { return n1 }; return -1 }()
		n2 := func() any { if alTruthy(nth(3, i0)) { return alWrap((n1 + 1)) }; return n1 }()
		if (n2 > 13) {
			return nil
		} else {
			pins := []any{nth(0, r0), nth(0, r1), oy, zy, nil, nil, nil, nil, nil, nil}
			idxOk := (((laneRm & alWrap(alShl(1, cnt))) == 0) &&
				((idxR < 0) ||
					(((idxR == nth(15, lf)) || ((laneRm & alWrap(alShl(1, idxR))) == 0)) &&
						((!(alEq(kind, alSym("jl-r")))) || (!(idxR == lim))))))
			hybOk := alAnd(
				idxOk,
				func() any {
					return alAnd(
						(n2 <= 12),
						func() any {
							return alAnd(
								pairp(lane0),
								func() any {
									return alAnd(
										xaBeX64I32Fits((disp + 64)),
										func() any {
											return alAnd(
												(!alTruthy(xaBeX64LfHasMulP(fold))),
												func() any {
													return func() any { if alEq(kind, alSym("jl-r")) { return pairp(alTail(uCands)) }; return xaBeX64I32Fits((lim - alWrap((2 * step)))) }()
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
			h64 := func() any {
				if alTruthy(hybOk) {
					return xaBeX64LfBuildHyb64(
						lh,
						lf,
						uIdx,
						func() any { if alEq(kind, alSym("jl-r")) { return alHead(alTail(uCands)) }; return -1 }(),
						pins,
						n2,
						tdag,
						u1,
						origRev,
						cmod,
					)
				} else {
					return nil
				}
			}()
			sc32Ok := alAnd(
				(h64 == nil),
				func() any {
					return alAnd(
						idxOk,
						func() any {
							return alAnd(
								pairp(lane0),
								func() any {
									return alAnd(
										xaBeX64LfHasMulP(fold),
										func() any {
											return alAnd(
												(xaBeX64LfPrepMulCnt(tdag, 0, nt, 0) <= 2),
												func() any {
													return xaBeX64I32Fits((disp + 24))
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
			sc32 := func() any { if alTruthy(sc32Ok) { return xaBeX64LfBuildSc32(lh, lf, uIdx, exitLive, origRev, cmod) }; return nil }()
			p64Ok := alAnd(
				(h64 == nil),
				func() any {
					return alAnd(
						(sc32 == nil),
						func() any {
							return alAnd(
								idxOk,
								func() any {
									return alAnd(
										(n2 <= 11),
										func() any {
											return alAnd(
												xaBeX64I32Fits((disp + 64)),
												func() any {
													return alAnd(
														xaBeX64I32Fits((2 * step)),
														func() any {
															return alOr(
																alEq(kind, alSym("jl-r")),
																func() any {
																	return xaBeX64I32Fits((lim + alWrap((2 * step))))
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
			p64 := func() any { if alTruthy(p64Ok) { return xaBeX64LfBuildPipe64(lh, lf, uIdx, pins, n2, tdag, u1, origRev, cmod) }; return nil }()
			if (!(h64 == nil)) {
				return h64
			} else if (!(sc32 == nil)) {
				return sc32
			} else if (!(p64 == nil)) {
				return p64
			} else {
				fys := alTail(xaBeX64AvxFreeList(n2, nil))
				loc0 := i64VecSet(i64VecMake(nt, -1), 0, 0)
				dr := xaBeX64AvxEmitV256Loop(1, nt, tdag, nil, u1, i64VecMake(1, 0), loc0, pins, nil, nil, fys, nil)
				if ((dr == nil) || (nth(3, dr) == nil) || (alTail(nth(3, dr)) == nil)) {
					return nil
				} else {
					resY := alVecRef(nth(0, dr), kTid)
					tY := alHead(nth(3, dr))
					hiY := alHead(alTail(nth(3, dr)))
					al := xaBeX64AvxAllocLbls(3, cmod, nil)
					ls := alHead(al)
					cm1 := alTail(al)
					lVec := nth(0, ls)
					lSc := nth(1, ls)
					lDone := nth(2, ls)
					p0 := alCons([]any{5, "ge", lSc}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), []any{[]any{0, lh}}))
					p1 := func() any { if alEq(kind, alSym("jl-r")) { return alCons([]any{5, "o", lSc}, alCons([]any{11, uIdx, step}, alCons([]any{1, uIdx, lim}, p0))) }; return p0 }()
					p2_2 := alCons([]any{5, "l", lSc}, alCons([]any{10, uIdx, alWrap((4 * step))}, alCons([]any{5, "o", lSc}, alCons([]any{24, uIdx, cnt}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{1, uIdx, lim} }; return []any{4, uIdx, lim} }(), p1)))))
					p3_2 := alCons([]any{5, "e", lSc}, alCons([]any{28, uIdx, uIdx}, alCons([]any{16, uIdx, "rt_has_avx2_fma"}, p2_2)))
					p4_2 := xaBeX64AvxEmitV256Masks(
						pins,
						xaBeX64AvxEmitConsts(invConsts, 0, alVecRef(pins, 0), alVecRef(pins, 1), uIdx, p3_2),
					)
					p5_2 := func() any { if (step == 256) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p4_2)) }; return alCons([]any{1, uIdx, cnt}, p4_2) }()
					b1_2 := xaAppendFast(
						nth(4, dr),
						alCons([]any{210, 0, base, uIdx, disp, 0, 3}, alCons([]any{0, lVec}, alCons([]any{191}, p5_2))),
					)
					b5 := xaBeX64LfEmitFold4(resY, hiY, tY, kOut, fold, b1_2)
					b6 := alCons([]any{5, "l", lVec}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), alCons([]any{11, cnt, step}, alCons([]any{11, uIdx, 32}, b5))))
					e0_2 := alCons([]any{105}, b6)
					e1_2 := func() any { if ((idxR >= 0) && (!((exitLive & alWrap(alShl(1, idxR))) == 0))) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e0_2)) }; return e0_2 }()
					sc := alCons([]any{0, lSc}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), []any{[]any{0, lDone}}))
					return alCons(xaRevPrepend(alCons([]any{7, lDone}, e1_2), sc), cm1)
				}
			}
		}
	}
}

// Emit scalar fold ops `fops` updating accumulator `v` using lane input `k-tmp`, prepended onto reversed `acc`.
// local
func xaBeX64StEmitFold(v any, kTmp any, fops any, acc any) any {
	if (fops == nil) {
		return acc
	} else {
		f := alHead(fops)
		op := nth(0, f)
		arg := nth(1, f)
		if (pairp(arg) && alEq(alHead(arg), alSym("imm")) && (!alTruthy(xaBeX64I32Fits(alTail(arg))))) {
			return xaBeX64StEmitFold(
				v,
				kTmp,
				alTail(fops),
				alCons(xaBeX64AvxScBin(op, v, kTmp), alCons([]any{4, kTmp, alTail(arg)}, acc)),
			)
		} else {
			ins := func() any {
				if alEq(op, alSym("not")) {
					return []any{62, v}
				} else if alEq(op, alSym("neg")) {
					return []any{61, v}
				} else if alEq(op, alSym("shl")) {
					return []any{34, v, arg}
				} else if alEq(op, alSym("shr")) {
					return []any{35, v, arg}
				} else if alEq(op, alSym("ror")) {
					return []any{183, v, arg}
				} else if alEq(arg, alSym("k")) {
					return xaBeX64AvxScBin(op, v, kTmp)
				} else if alEq(alHead(arg), alSym("reg")) {
					return xaBeX64AvxScBin(op, v, alTail(arg))
				} else if alEq(op, alSym("mul")) {
					return []any{77, v, v, alTail(arg)}
				} else {
					return []any{
						func() any {
							__xar_case_k := op
							switch __xar_case_k {
							case alSym("add"):
								return 11
							case alSym("sub"):
								return 12
							case alSym("and"):
								return 31
							case alSym("or"):
								return 32
							default:
								return 33
							}
						}(),
						v,
						alTail(arg),
					}
				}
			}()
			return xaBeX64StEmitFold(v, kTmp, alTail(fops), alCons(ins, acc))
		}
	}
}

// Emit Mode 5 preheader guards (trip-count, signed overflow, and `rt_has_avx2_fma`) using only `g-tmp`.
// local
func xaBeX64StEmitGuards(lh any, kind any, cnt any, lim any, step any, gTmp any, lSc any) any {
	a0 := []any{[]any{0, lh}}
	a1 := func() any {
		if alEq(kind, alSym("jl-m")) {
			return alCons([]any{5, "o", lSc}, alCons([]any{11, gTmp, step}, alCons([]any{5, "ge", lSc}, alCons([]any{22, cnt, gTmp}, alCons([]any{2, gTmp, 5, alHead(lim)}, a0)))))
		} else if alEq(kind, alSym("jl-r")) {
			return alCons([]any{5, "o", lSc}, alCons([]any{11, gTmp, step}, alCons([]any{1, gTmp, lim}, alCons([]any{5, "ge", lSc}, alCons([]any{22, cnt, lim}, a0)))))
		} else {
			return alCons([]any{5, "ge", lSc}, alCons([]any{10, cnt, lim}, a0))
		}
	}()
	a2 := alCons([]any{5, "l", lSc}, alCons([]any{10, gTmp, alWrap((4 * step))}, alCons([]any{5, "o", lSc}, alCons([]any{24, gTmp, cnt}, alCons(func() any {
		if alEq(kind, alSym("jl-m")) {
			return []any{2, gTmp, 5, alHead(lim)}
		} else if alEq(kind, alSym("jl-r")) {
			return []any{1, gTmp, lim}
		} else {
			return []any{4, gTmp, lim}
		}
	}(), a1)))))
	return alCons([]any{5, "e", lSc}, alCons([]any{28, gTmp, gTmp}, alCons([]any{16, gTmp, "rt_has_avx2_fma"}, a2)))
}

// Build 4 forward lane extract+fold lists for prepped Mode 5H vector `py`.
// local
func xaBeX64StFoldLanes(py any, hi any, ty any, k any, vs any, fops any) any {
	return []any{
		alCons([]any{258, hi, py, 1}, alCons([]any{260, k, py}, reverse(xaBeX64StEmitFold(nth(0, vs), k, fops, nil)))),
		alCons([]any{255, ty, py, 238}, alCons([]any{260, k, ty}, reverse(xaBeX64StEmitFold(nth(1, vs), k, fops, nil)))),
		alCons([]any{260, k, hi}, reverse(xaBeX64StEmitFold(nth(2, vs), k, fops, nil))),
		alCons([]any{255, ty, hi, 238}, alCons([]any{260, k, ty}, reverse(xaBeX64StEmitFold(nth(3, vs), k, fops, nil)))),
	}
}

// Emit one software-pipelined Mode 5H step: load `[base+u-idx+ndisp]` and interleave next prep with folding `psrc`.
// local
func xaBeX64StPipeStep(base any, uIdx any, ndisp any, prepFwd any, psrc any, pdst any, hi any, ty any, k any, vs any, fops any, acc any) any {
	fs := xaBeX64StFoldLanes(psrc, hi, ty, k, vs, fops)
	a0 := alCons([]any{210, 0, base, uIdx, ndisp, 0, 3}, acc)
	if (psrc == pdst) {
		return xaBeX64AvxInterleave(
			[]any{xaAppendFast(nth(0, fs), nth(1, fs)), nth(2, fs), nth(3, fs)},
			prepFwd,
			3,
			a0,
		)
	} else {
		return xaBeX64AvxInterleave(fs, prepFwd, 4, a0)
	}
}

// Emit epilogue-only 4-lane scalar fold of Mode 5H prepped vector `py` onto reversed `acc`.
// local
func xaBeX64StFoldOnly(py any, hi any, ty any, k any, vs any, fops any, acc any) any {
	fs := xaBeX64StFoldLanes(py, hi, ty, k, vs, fops)
	return xaRevPrepend(
		nth(3, fs),
		xaRevPrepend(nth(2, fs), xaRevPrepend(nth(1, fs), xaRevPrepend(nth(0, fs), acc))),
	)
}

// Emit 1 or 2 unpipelined stripes of Mode 5H onto reversed `acc`.
// local
func xaBeX64StEmitHyb(base any, uIdx any, disp any, ns int64, prepRev any, resY any, tY any, hiY any, kTmp any, vs any, fops any, acc any) any {
	b4_2 := xaBeX64StFoldOnly(
		resY,
		hiY,
		tY,
		kTmp,
		vs,
		fops,
		xaAppendFast(prepRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, acc)),
	)
	if (ns <= 1) {
		return b4_2
	} else {
		return xaBeX64StEmitHyb(
			base,
			uIdx,
			(disp + 32),
			alWrap((ns - 1)),
			prepRev,
			resY,
			tY,
			hiY,
			kTmp,
			vs,
			fops,
			b4_2,
		)
	}
}

// Emit 1 or 2 stripes of Mode 5P (pure 256-bit AVX2 4-lane stripe) onto reversed `acc`.
// local
func xaBeX64StEmitPure(base any, uIdx any, disp any, ns int64, dagRev any, resY any, ymmV any, acc any) any {
	b0 := xaAppendFast(dagRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, acc))
	b1_2 := func() any { if (resY == ymmV) { return b0 }; return alCons([]any{174, ymmV, resY, resY}, b0) }()
	if (ns <= 1) {
		return b1_2
	} else {
		return xaBeX64StEmitPure(base, uIdx, (disp + 32), alWrap((ns - 1)), dagRev, resY, ymmV, b1_2)
	}
}

// Build software-pipelined Mode 5H loop IR (`ns=2` 64 B/iter ping-pong or `ns=1` 32 B/iter), or nil on YMM exhaustion.
// local
func xaBeX64StBuildPipe(lh any, st any, exitLive any, origRev any, cmod any, gTmp any, uIdx any, kTmp any, lim2 any, pins any, n2 any, tdag any, invs any, rtid any, u1 any, fops any) any {
	kind := nth(0, st)
	cnt := nth(1, st)
	lim := nth(2, st)
	idxR := nth(3, st)
	copyR := nth(4, st)
	step := nth(5, st)
	tgd := nth(6, st)
	ns := nth(7, st)
	base := nth(8, st)
	disp := nth(9, st)
	vs := nth(10, st)
	limR := func() any { if alEq(kind, alSym("jl-m")) { return alTail(lim) }; return lim2 }()
	pa := n2
	pb := func() any { if (ns == 2) { return alWrap((n2 + 1)) }; return n2 }()
	hi := func() any { if (ns == 2) { return alWrap((n2 + 2)) }; return alWrap((n2 + 1)) }()
	ty := alWrap((hi + 1))
	fys := alTail(xaBeX64AvxFreeList(alWrap((ty + 1)), nil))
	loc0 := i64VecSet(i64VecMake(alLen(tdag), -1), 0, 0)
	dr := xaBeX64AvxEmitV256Loop(
		1,
		alLen(tdag),
		tdag,
		nil,
		u1,
		i64VecMake(1, 0),
		loc0,
		pins,
		nil,
		nil,
		fys,
		nil,
	)
	if (dr == nil) {
		return nil
	} else {
		resY := alVecRef(nth(0, dr), rtid)
		paRev := xaBeX64AvxRetargetY(nth(4, dr), resY, pa)
		pbRev := func() any { if (ns == 2) { return xaBeX64AvxRetargetY(nth(4, dr), resY, pb) }; return paRev }()
		paFwd := reverse(paRev)
		pbFwd := reverse(pbRev)
		al := xaBeX64AvxAllocLbls(3, cmod, nil)
		ls := alHead(al)
		cm1 := alTail(al)
		lVec := nth(0, ls)
		lSc := nth(1, ls)
		lDone := nth(2, ls)
		p0 := xaBeX64StEmitGuards(lh, kind, cnt, lim, step, gTmp, lSc)
		p1 := xaBeX64AvxEmitV256Masks(
			pins,
			xaBeX64AvxEmitConsts(invs, 0, alVecRef(pins, 0), alVecRef(pins, 1), uIdx, p0),
		)
		p3_2 := func() any {
			if alEq(kind, alSym("jl-m")) {
				return alCons([]any{12, limR, step}, alCons([]any{2, limR, 5, alHead(lim)}, p1))
			} else if alEq(kind, alSym("jl-r")) {
				return alCons([]any{12, lim2, step}, alCons([]any{1, lim2, lim}, p1))
			} else {
				return p1
			}
		}()
		p4_2 := func() any { if alTruthy(tgd) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p3_2)) }; return alCons([]any{1, uIdx, cnt}, p3_2) }()
		p5_2 := xaAppendFast(paRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, p4_2))
		b0 := alCons([]any{0, lVec}, alCons([]any{191}, p5_2))
		b1_2 := func() any {
			if (ns == 2) {
				return xaBeX64StPipeStep(
					base,
					uIdx,
					(disp + 64),
					paFwd,
					pb,
					pa,
					hi,
					ty,
					kTmp,
					vs,
					fops,
					xaBeX64StPipeStep(base, uIdx, (disp + 32), pbFwd, pa, pb, hi, ty, kTmp, vs, fops, b0),
				)
			} else {
				return xaBeX64StPipeStep(base, uIdx, (disp + 32), paFwd, pa, pa, hi, ty, kTmp, vs, fops, b0)
			}
		}()
		b2_2 := alCons([]any{5, "l", lVec}, alCons(func() any { if alEq(kind, alSym("jl-i")) { return []any{10, cnt, (lim - step)} }; return []any{22, cnt, limR} }(), alCons([]any{11, cnt, step}, alCons([]any{11, uIdx, alWrap((32 * ns))}, b1_2))))
		ep0 := func() any {
			if (ns == 2) {
				return xaBeX64StFoldOnly(
					pb,
					hi,
					ty,
					kTmp,
					vs,
					fops,
					xaBeX64StPipeStep(base, uIdx, (disp + 32), pbFwd, pa, pb, hi, ty, kTmp, vs, fops, b2_2),
				)
			} else {
				return xaBeX64StFoldOnly(pa, hi, ty, kTmp, vs, fops, b2_2)
			}
		}()
		e1_2 := alCons([]any{105}, alCons([]any{11, cnt, step}, ep0))
		e1b := func() any { if (alEq(kind, alSym("jl-m")) && (!((exitLive & alWrap(alShl(1, limR))) == 0))) { return alCons([]any{2, limR, 5, alHead(lim)}, e1_2) }; return e1_2 }()
		e2_2 := func() any { if ((copyR >= 0) && (!((exitLive & alWrap(alShl(1, copyR))) == 0))) { return alCons([]any{1, copyR, cnt}, e1b) }; return e1b }()
		e3_2 := func() any { if ((idxR >= 0) && (!((exitLive & alWrap(alShl(1, idxR))) == 0))) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e2_2)) }; return e2_2 }()
		sc := alCons([]any{0, lSc}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), []any{[]any{0, lDone}}))
		return alCons(xaRevPrepend(alCons([]any{7, lDone}, e3_2), sc), cm1)
	}
}

// Build guarded Mode 5 (4-lane parallel stripe 256-bit AVX2, Pure 5P or software-pipelined Hybrid 5H) loop IR.
// local
func xaBeX64StBuild(lh any, st any, entryLive any, exitLive any, origRev any, cmod any) any {
	kind := nth(0, st)
	cnt := nth(1, st)
	lim := nth(2, st)
	idxR := nth(3, st)
	copyR := nth(4, st)
	step := nth(5, st)
	tgd := nth(6, st)
	ns := nth(7, st)
	base := nth(8, st)
	disp := nth(9, st)
	vs := nth(10, st)
	mode := nth(11, st)
	invRm := nth(12, st)
	pureP := alEq(alHead(mode), alSym("pure"))
	vM := xaBeX64AvxRegListMask(vs, 0)
	limR := func() any {
		if alEq(kind, alSym("jl-r")) {
			return lim
		} else if alEq(kind, alSym("jl-m")) {
			return alTail(lim)
		} else {
			return -1
		}
	}()
	ciM := (func() any { if (copyR >= 0) { return alWrap(alShl(1, copyR)) }; return 0 }() | func() any { if (idxR >= 0) { return alWrap(alShl(1, idxR)) }; return 0 }())
	coreM := (48 | (alWrap(alShl(1, base)) | (alWrap(alShl(1, cnt)) | (vM | (invRm | func() any { if alEq(kind, alSym("jl-r")) { return alWrap(alShl(1, lim)) }; return 0 }())))))
	gCs := xaBeX64AvxFreeGprs(
		(coreM | (entryLive | (exitLive | ciM))),
		[]any{11, 10, 9, 2, 8, 6, 7, 0, 1},
		nil,
	)
	vCs := xaBeX64AvxFreeGprs(
		(coreM | ((exitLive & (65535 ^ ciM)) | func() any { if (limR >= 0) { return alWrap(alShl(1, limR)) }; return 0 }())),
		[]any{0, 2, 9, 10, 11, 8, 6, 7, 1},
		nil,
	)
	limOk := alAnd(
		xaBeX64I32Fits((4 * step)),
		func() any {
			return alOr((!(alEq(kind, alSym("jl-i")))), func() any { return xaBeX64I32Fits((lim + step)) })
		},
	)
	if ((gCs == nil) ||
		(vCs == nil) ||
		((!alTruthy(pureP)) && (alTail(vCs) == nil)) ||
		(!alTruthy(limOk))) {
		return nil
	} else {
		gTmp := alHead(gCs)
		uIdx := alHead(vCs)
		kTmp := func() any { if alTruthy(pureP) { return -1 }; return alHead(alTail(vCs)) }()
		tdag := nth(1, mode)
		invs := nth(2, mode)
		rtid := nth(3, mode)
		nt := alLen(tdag)
		i0 := xaBeX64AvxDagInfoLoop(
			tdag,
			0,
			nt,
			i64VecMake(nt, 0),
			i64VecMake(1, 0),
			[]any{nil, nil, nil},
			map[any]any{},
		)
		u1 := i64VecSet(nth(0, i0), rtid, alWrap((alVecRef(nth(0, i0), rtid) + 1)))
		r0 := xaBeX64AvxAllocSeq(invs, 2, nil)
		r1 := xaBeX64AvxAllocMap(mapKeys(nth(5, i0)), nth(1, r0), map[any]any{})
		n0 := nth(1, r1)
		oy := func() any { if alTruthy(nth(2, i0)) { return n0 }; return -1 }()
		n1 := func() any { if alTruthy(nth(2, i0)) { return alWrap((n0 + 1)) }; return n0 }()
		zy := func() any { if alTruthy(nth(3, i0)) { return n1 }; return -1 }()
		n2 := func() any { if alTruthy(nth(3, i0)) { return alWrap((n1 + 1)) }; return n1 }()
		if (n2 > func() any { if alTruthy(pureP) { return 12 }; return 13 }()) {
			return nil
		} else {
			pins := []any{nth(0, r0), nth(0, r1), oy, zy, nil, nil, nil, nil, nil, nil}
			pipeOk := alAnd(
				(!alTruthy(pureP)),
				func() any {
					return alAnd(
						(alWrap((n2 + func() any { if (ns == 2) { return 4 }; return 3 }())) <= 14),
						func() any {
							return alAnd(
								xaBeX64I32Fits((disp + alWrap((32 * ns)))),
								func() any {
									return func() any {
										if alEq(kind, alSym("jl-m")) {
											return true
										} else if alEq(kind, alSym("jl-i")) {
											return xaBeX64I32Fits((lim - step))
										} else {
											return pairp(alTail(alTail(vCs)))
										}
									}()
								},
							)
						},
					)
				},
			)
			pp0 := func() any {
				if alTruthy(pipeOk) {
					return xaBeX64StBuildPipe(
						lh,
						st,
						exitLive,
						origRev,
						cmod,
						gTmp,
						uIdx,
						kTmp,
						func() any { if alEq(kind, alSym("jl-r")) { return nth(2, vCs) }; return -1 }(),
						pins,
						n2,
						tdag,
						invs,
						rtid,
						u1,
						nth(4, mode),
					)
				} else {
					return nil
				}
			}()
			pp := func() any {
				if ((!alTruthy(pureP)) && (!(pp0 == nil))) {
					return xaBeX64StTryAvx512(
						lh,
						st,
						exitLive,
						pp0,
						gTmp,
						uIdx,
						tdag,
						invs,
						rtid,
						u1,
						nth(2, i0),
						nth(3, i0),
						nth(4, mode),
					)
				} else {
					return pp0
				}
			}()
			if (!(pp == nil)) {
				return pp
			} else {
				ymmV := func() any { if alTruthy(pureP) { return n2 }; return -1 }()
				fys := alTail(xaBeX64AvxFreeList(
					func() any { if alTruthy(pureP) { return alWrap((n2 + 1)) }; return n2 }(),
					nil,
				))
				loc0 := func() any {
					l := i64VecSet(i64VecMake(nt, -1), 0, 0)
					if alTruthy(pureP) {
						return i64VecSet(l, 1, ymmV)
					} else {
						return l
					}
				}()
				dr := xaBeX64AvxEmitV256Loop(
					func() any { if alTruthy(pureP) { return 2 }; return 1 }(),
					nt,
					tdag,
					nil,
					u1,
					i64VecMake(1, 0),
					loc0,
					pins,
					nil,
					nil,
					fys,
					nil,
				)
				if ((dr == nil) || ((!alTruthy(pureP)) && ((nth(3, dr) == nil) || (alTail(nth(3, dr)) == nil)))) {
					return nil
				} else {
					resY := alVecRef(nth(0, dr), rtid)
					al := xaBeX64AvxAllocLbls(3, cmod, nil)
					ls := alHead(al)
					cm1 := alTail(al)
					lVec := nth(0, ls)
					lSc := nth(1, ls)
					lDone := nth(2, ls)
					p0 := xaBeX64StEmitGuards(lh, kind, cnt, lim, step, gTmp, lSc)
					p1 := xaBeX64AvxEmitV256Masks(
						pins,
						xaBeX64AvxEmitConsts(invs, 0, alVecRef(pins, 0), alVecRef(pins, 1), uIdx, p0),
					)
					p2_2 := func() any { if (!alTruthy(pureP)) { return p1 }; return alCons([]any{257, ymmV, ymmV, 0, 1}, alCons([]any{252, 0, 0, 1}, alCons([]any{259, 1, nth(3, vs)}, alCons([]any{259, 0, nth(2, vs)}, alCons([]any{252, ymmV, ymmV, 0}, alCons([]any{259, 0, nth(1, vs)}, alCons([]any{259, ymmV, nth(0, vs)}, p1))))))) }()
					p3_2 := func() any { if alEq(kind, alSym("jl-m")) { return alCons([]any{2, limR, 5, alHead(lim)}, p2_2) }; return p2_2 }()
					p4_2 := func() any { if alTruthy(tgd) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p3_2)) }; return alCons([]any{1, uIdx, cnt}, p3_2) }()
					b0 := alCons([]any{0, lVec}, alCons([]any{191}, p4_2))
					b1_2 := func() any {
						if alTruthy(pureP) {
							return xaBeX64StEmitPure(base, uIdx, disp, ns, nth(4, dr), resY, ymmV, b0)
						} else {
							return xaBeX64StEmitHyb(
								base,
								uIdx,
								disp,
								ns,
								nth(4, dr),
								resY,
								alHead(nth(3, dr)),
								alHead(alTail(nth(3, dr))),
								kTmp,
								vs,
								nth(4, mode),
								b0,
							)
						}
					}()
					b2_2 := alCons([]any{5, "l", lVec}, alCons(func() any { if alEq(kind, alSym("jl-i")) { return []any{10, cnt, lim} }; return []any{22, cnt, limR} }(), alCons([]any{11, cnt, step}, alCons([]any{11, uIdx, alWrap((32 * ns))}, b1_2))))
					e0_2 := func() any { if (!alTruthy(pureP)) { return b2_2 }; return alCons([]any{260, nth(3, vs), 1}, alCons([]any{255, 1, 0, 238}, alCons([]any{260, nth(2, vs), 0}, alCons([]any{260, nth(1, vs), 1}, alCons([]any{255, 1, ymmV, 238}, alCons([]any{260, nth(0, vs), ymmV}, alCons([]any{258, 0, ymmV, 1}, b2_2))))))) }()
					e1_2 := alCons([]any{105}, e0_2)
					e2_2 := func() any { if ((copyR >= 0) && (!((exitLive & alWrap(alShl(1, copyR))) == 0))) { return alCons([]any{1, copyR, cnt}, e1_2) }; return e1_2 }()
					e3_2 := func() any { if ((idxR >= 0) && (!((exitLive & alWrap(alShl(1, idxR))) == 0))) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e2_2)) }; return e2_2 }()
					sc := alCons([]any{0, lSc}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), []any{[]any{0, lDone}}))
					return alCons(xaRevPrepend(alCons([]any{7, lDone}, e3_2), sc), cm1)
				}
			}
		}
	}
}

// Walk IR `xs`, rewriting eligible single-block counted loops (up to `budget` loops per function).
// local
func xaBeX64AvxRewriteIr(xs any, irAll any, prevLblP any, blks any, nb any, lblToBid any, liveInM any, retMask any, rawHi int64, cmod any, budget int64, chg any, acc any) any {
	if (xs == nil) {
		return []any{reverse(acc), cmod, chg}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) &&
			(budget > 0) &&
			(!alTruthy(prevLblP)) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			(!(pairp(r1) && (alHead(alHead(r1)) == 0)))) {
			lh := nth(1, ins)
			col := xaBeX64AvxCollectLoop(r1, lh, 0, nil)
			bid := func() any { if (col == nil) { return nil }; return alGet(lblToBid, lh) }()
			if ((col == nil) || (bid == nil)) {
				return xaBeX64AvxRewriteIr(
					r1,
					irAll,
					true,
					blks,
					nb,
					lblToBid,
					liveInM,
					retMask,
					rawHi,
					cmod,
					budget,
					chg,
					alCons(ins, acc),
				)
			} else {
				origRev := alHead(col)
				afterJcc := alTail(col)
				blk := alVecRef(blks, bid)
				nxtB := alWrap((bid + 1))
				ftRaw := func() any { if (alTruthy(alVecRef(blk, 3)) && (nxtB < nb)) { return xaBeX64LvGet(liveInM, nxtB) }; return nil }()
				ftLive := func() any { if (ftRaw == nil) { return 0 }; return ftRaw }()
				entRaw := xaBeX64LvGet(liveInM, bid)
				entryLive := func() any { if (entRaw == nil) { return 131071 }; return entRaw }()
				exitLive := xaBeX64AvxExitLive(
					alVecRef(blk, 2),
					alWrap((xaListLen(alVecRef(blk, 2)) - xaListLen(origRev))),
					ftLive,
					alHead(origRev),
					lblToBid,
					liveInM,
					retMask,
				)
				latch := func() any { if (exitLive < 0) { return nil }; return xaBeX64AvxMatchLatch(alTail(origRev), alHead(origRev)) }()
				plan := func() any { if (latch == nil) { return nil }; return xaBeX64AvxAnalyze(latch, exitLive) }()
				built := func() any {
					if (!(plan == nil)) {
						return xaBeX64AvxBuildLoop(lh, latch, plan, origRev, entryLive, exitLive, cmod)
					} else if (exitLive < 0) {
						return nil
					} else {
						rc := xaBeX64LfCountRefs(irAll, lh, 0)
						lf := xaBeX64LfAnalyze(origRev, acc, entryLive, exitLive, rc)
						if (!(lf == nil)) {
							return xaBeX64LfBuild(lh, lf, entryLive, exitLive, origRev, cmod)
						} else {
							st := xaBeX64StAnalyzeX(origRev, afterJcc, acc, entryLive, exitLive, rc, irAll, lh, rawHi)
							if (st == nil) {
								return nil
							} else {
								return xaBeX64StBuild(lh, st, entryLive, exitLive, origRev, cmod)
							}
						}
					}
				}()
				if (built == nil) {
					return xaBeX64AvxRewriteIr(
						r1,
						irAll,
						true,
						blks,
						nb,
						lblToBid,
						liveInM,
						retMask,
						rawHi,
						cmod,
						budget,
						chg,
						alCons(ins, acc),
					)
				} else {
					return xaBeX64AvxRewriteIr(
						afterJcc,
						irAll,
						nil,
						blks,
						nb,
						lblToBid,
						liveInM,
						retMask,
						rawHi,
						alTail(built),
						alWrap((budget - 1)),
						true,
						xaRevPrepend(alHead(built), acc),
					)
				}
			}
		} else {
			return xaBeX64AvxRewriteIr(
				r1,
				irAll,
				(op == 0),
				blks,
				nb,
				lblToBid,
				liveInM,
				retMask,
				rawHi,
				cmod,
				budget,
				chg,
				alCons(ins, acc),
			)
		}
	}
}

// General-purpose x86-64 Hybrid Scalar + 256-bit AVX2 counted-loop auto-vectorizer over `(cons ir cmod)`.
// Vectorizes pure 64-bit integer affine-IV, load-prep+fold, and 4-lane stripe loops behind `rt_has_avx2_fma`.
func xaBeX64Avx2VecWrap(pair any, airFn any, fr any) any {
	ir := alHead(pair)
	cmod := alTail(pair)
	if (!(alTruthy(xaBeX64AvxFnOkP(ir, airFn, fr, cmod)))) {
		return pair
	} else {
		refM := xaBeX64CollectRefLbls(ir, map[any]any{})
		mvRetP := (xaBeX64RetGprCount(xaAirFnRets(airFn), 0) >= 2)
		sp := xaBeX64LvSplit(ir, refM, nil, 0, nil, nil, nil, mvRetP, nil, map[any]any{})
		blksRaw := nth(0, sp)
		lblToBid := nth(1, sp)
		retMask := func() any { if alTruthy(nth(2, sp)) { return 61759 }; return 61497 }()
		if (blksRaw == nil) {
			return pair
		} else {
			blks := xaBeX64LvPrepBlks(blksRaw, lblToBid, nil, retMask, nil)
			nb := alLen(blks)
			liveInM := xaBeX64LvSolve(blks, nb)
			rhi0 := func() any {
				if ((fr == nil) ||
					alTruthy(xaBeX64FrFramelessP(fr)) ||
					(!(xaBeX64FrProfFid(fr) == nil)) ||
					(xaBeX64FrAllocaBase(fr) < 0)) {
					return 0
				} else {
					return alWrap((0 - alWrap((xaBeX64FrTopUsed(fr) + alWrap((8 * xaListLen(xaBeX64FrSavedRawOffs(fr))))))))
				}
			}()
			rhi := func() any {
				if ((rhi0 < 0) &&
					alTruthy(func() any {
						ok := xaBeX64LrFnOk(ir, rhi0, -1000000000, true)
						return alAnd((!(ok == nil)), func() any { return alTail(ok) })
					}())) {
					return rhi0
				} else {
					return 0
				}
			}()
			if (liveInM == nil) {
				return pair
			} else {
				rw := xaBeX64AvxRewriteIr(ir, ir, nil, blks, nb, lblToBid, liveInM, retMask, rhi, cmod, 4, nil, nil)
				if alTruthy(nth(2, rw)) {
					return alCons(nth(0, rw), nth(1, rw))
				} else {
					return pair
				}
			}
		}
	}
}

