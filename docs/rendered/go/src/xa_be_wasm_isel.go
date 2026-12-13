// [Alien pure view (go) | 172 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Local index of an SSA value in the current function (error when unknown).
func xaBeWasmLoc(name any, fx any) any {
	i := alGet(alGet(fx, "loc"), name)
	if (i == nil) {
		panic(alCat("xa-be-wasm: unknown SSA value ", alStr(name), " in ", alStr(alGet(fx, "name"))))
	} else {
		return i
	}
}

// Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil.
func xaBeWasmKconstOf(name any, fx any) any {
	km := alGet(fx, "kconst")
	if (km == nil) {
		return nil
	} else {
		return alGet(km, name)
	}
}

// Wasm valtype of an SSA value's local.
func xaBeWasmLvt(name any, fx any) any {
	v := alGet(alGet(fx, "lvt"), name)
	if (v == nil) {
		return 126
	} else {
		return v
	}
}

// Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves).
func xaBeWasmConv(from any, to any, acc any) any {
	if (from == to) {
		return acc
	} else if ((from == 127) && (to == 126)) {
		return alCons(173, acc)
	} else if ((from == 126) && (to == 127)) {
		return alCons(167, acc)
	} else if ((from == 126) && (to == 124)) {
		return alCons(191, acc)
	} else if ((from == 124) && (to == 126)) {
		return alCons(189, acc)
	} else if ((from == 126) && (to == 125)) {
		return alCons(190, alCons(167, acc))
	} else if ((from == 125) && (to == 126)) {
		return alCons(172, alCons(188, acc))
	} else if ((from == 127) && (to == 125)) {
		return alCons(190, acc)
	} else if ((from == 125) && (to == 127)) {
		return alCons(188, acc)
	} else if ((from == 124) && (to == 125)) {
		return alCons(182, acc)
	} else if ((from == 125) && (to == 124)) {
		return alCons(187, acc)
	} else if ((from == 127) && (to == 124)) {
		return alCons(191, alCons(173, acc))
	} else if ((from == 124) && (to == 127)) {
		return alCons(167, alCons(189, acc))
	} else {
		panic(alCat("xa-be-wasm: unsupported value conversion ", alStr(from), " -> ", alStr(to)))
	}
}

// Load an 8-byte cell at a data label (`i32.const addr; i64.load`).
func xaBeWasmLoadCell(lbl any, acc any) any {
	return xaObjWasmMem(41, 3, 0, xaBeWasmAddr32(lbl, 0, acc))
}

// Decode an imm-f payload string into its IEEE-754 64-bit pattern.
func xaBeWasmFbits(a1 any) any {
	sp := xaBeA64FloatSpecialBits(a1)
	if (!(sp == nil)) {
		return sp
	} else if alTruthy(xaAirHexImmP(a1)) {
		return xaBeA64ParseHexI64(a1)
	} else {
		return xaBeA64F64ToBits(f64(a1))
	}
}

// Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc).
func xaBeWasmNewLbl(pfx any, mc any) any {
	lp := xaCmodNextId(alGet(mc, "cmod"))
	cm := alTail(lp)
	return alCons(xaObjSym(pfx, alHead(lp), cm), alPut(mc, "cmod", cm))
}

// Append one data IR record to the cmod data section held in mc.
func xaBeWasmEmitData(rec any, mc any) any {
	return alPut(mc, "cmod", xaCmodEmitData(rec, alGet(mc, "cmod")))
}

// Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits.
func xaBeWasmStaticF64Box(bits any, mc any, acc any) any {
	fmap := alGet(mc, "f64-lbls")
	hit := func() any { if (fmap == nil) { return nil }; return alGet(fmap, bits) }()
	if (!(hit == nil)) {
		return alCons(xaBeWasmAddr64(hit, 5, acc), mc)
	} else {
		lp := xaBeWasmNewLbl("xbw_df64_", mc)
		lbl := alHead(lp)
		mc1 := func() any {
			__th_1 := alTail(lp)
			__th_2 := xaBeWasmEmitData([]any{50}, __th_1)
			__th_3 := xaBeWasmEmitData([]any{0, lbl}, __th_2)
			__th_4 := xaBeWasmEmitData([]any{46, 4312}, __th_3)
			return xaBeWasmEmitData([]any{46, bits}, __th_4)
		}()
		mc2 := func() any { if (fmap == nil) { return mc1 }; return alPut(mc1, "f64-lbls", alPut(fmap, bits, lbl)) }()
		return alCons(xaBeWasmAddr64(lbl, 5, acc), mc2)
	}
}

// Push a static string object pointer (tag 2), using the empty-string singleton for "".
func xaBeWasmStrConst(s any, mc any, acc any) any {
	if (alLen(s) == 0) {
		return alCons(xaBeWasmLoadCell("rt_val_empty_str", acc), mc)
	} else {
		pr := xaCmodInternStr(s, alGet(mc, "cmod"))
		cm := alTail(pr)
		lbl := xaObjSym("xstr_", alHead(pr), cm)
		return alCons(xaBeWasmAddr64(lbl, 2, acc), alPut(mc, "cmod", cm))
	}
}

// Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t).
func xaBeWasmSymConst(s any, mc any, acc any) any {
	low := stringDowncase(s)
	if alEqual(low, "t") {
		return alCons(xaBeWasmLoadCell("rt_val_t", acc), mc)
	} else {
		pr := xaCmodInternSym(low, alGet(mc, "cmod"))
		cm := alTail(pr)
		lbl := xaObjSym("xsym_", alHead(pr), cm)
		return alCons(xaBeWasmLoadCell(lbl, acc), alPut(mc, "cmod", cm))
	}
}

// Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot.
func xaBeWasmIntVal(n any, mc any, acc any) any {
	if alTruthy(xaBeA64FixnumFits(n)) {
		return alCons(xaObjWasmI64Const((n * 8), acc), mc)
	} else {
		pr := xaCmodInternBig(alStr(n), alGet(mc, "cmod"))
		cm := alTail(pr)
		lbl := xaObjSym("xbig_", alHead(pr), cm)
		return alCons(xaBeWasmLoadCell(lbl, acc), alPut(mc, "cmod", cm))
	}
}

// Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val.
func xaBeWasmTvecConst(kind any, payload any, mc any, acc any) any {
	lp := xaBeWasmNewLbl("xbw_dtv_", mc)
	lbl := alHead(lp)
	xs := func() any { if (payload == nil) { return nil }; return xaBeA64VecToList(payload) }()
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
	aligned := xaBeA64AlignUp((16 + (n * eb)), 8)
	hdr := (knum + (aligned * 256))
	mc1 := func() any {
		__th_1 := alTail(lp)
		__th_2 := xaBeWasmEmitData([]any{50}, __th_1)
		__th_3 := xaBeWasmEmitData([]any{0, lbl}, __th_2)
		__th_4 := xaBeWasmEmitData([]any{46, hdr}, __th_3)
		return xaBeWasmEmitData([]any{46, n}, __th_4)
	}()
	cm := alGet(mc1, "cmod")
	cm2 := func() any {
		if alEqual(kind, "u8-vec") {
			return xaBeA64EmitByteListData(xs, cm)
		} else if alEqual(kind, "i32-vec") {
			return xaBeA64EmitI32ListData(xs, cm)
		} else {
			return xaBeA64EmitI64ListData(xs, cm)
		}
	}()
	return alCons(xaBeWasmAddr64(lbl, 5, acc), alPut(mc1, "cmod", cm2))
}

// Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules).
func xaBeWasmDataConst(lbl any, boxed any, fx any, mc any, acc any) any {
	dm := alGet(fx, "dm")
	entry := func() any { if (dm == nil) { return nil }; return alGet(dm, lbl) }()
	if (entry == nil) {
		panic(alCat("unsupported on wasm32: unresolved AIR data label ", alStr(lbl)))
	} else {
		kind := nth(0, entry)
		payload := nth(1, entry)
		if alEqual(kind, "string") {
			return xaBeWasmStrConst(payload, mc, acc)
		} else if alEqual(kind, "bytes") {
			if stringp(payload) {
				return xaBeWasmStrConst(payload, mc, acc)
			} else {
				return xaBeWasmStrConst(xaBeWasmBytesToStr(xaBeA64VecToList(payload), nil), mc, acc)
			}
		} else if alEqual(kind, "raw") {
			if numberp(payload) {
				return alCons(xaObjWasmI64Const(payload, acc), mc)
			} else if (stringp(payload) || pairp(payload) || vecp(payload)) {
				rmap := alGet(mc, "raw-lbls")
				rkey := func() any { if (rmap == nil) { return nil }; return alCat(func() any { if alTruthy(alGet(fx, "rt-p")) { return "r:" }; return "u:" }(), alStr(lbl)) }()
				hit := func() any { if (rkey == nil) { return nil }; return alGet(rmap, rkey) }()
				if (!(hit == nil)) {
					if alEqual(alHead(hit), payload) {
						return alCons(xaBeWasmAddr64(alTail(hit), 0, acc), mc)
					} else {
						panic(alCat("xa-be-wasm: conflicting raw data payload for label ", rkey))
					}
				} else {
					lp := xaBeWasmNewLbl("xbw_dr_", mc)
					l2 := alHead(lp)
					mc1 := alTail(lp)
					mc2 := func() any {
						if stringp(payload) {
							return alPut(mc1, "cmod", xaBeA64EmitRawStrData(l2, payload, alGet(mc1, "cmod")))
						} else {
							m1 := func() any {
								__th_1 := mc1
								__th_2 := xaBeWasmEmitData([]any{50}, __th_1)
								return xaBeWasmEmitData([]any{0, l2}, __th_2)
							}()
							cm := xaBeA64EmitByteListData(xaBeA64VecToList(payload), alGet(m1, "cmod"))
							return alPut(m1, "cmod", cm)
						}
					}()
					mc3 := func() any { if (rkey == nil) { return mc2 }; return alPut(mc2, "raw-lbls", alPut(rmap, rkey, alCons(payload, l2))) }()
					return alCons(xaBeWasmAddr64(l2, 0, acc), mc3)
				}
			} else {
				return alCons(xaObjWasmI64Const(0, acc), mc)
			}
		} else if alEqual(kind, "symbol") {
			return xaBeWasmSymConst(alStr(payload), mc, acc)
		} else if alEqual(kind, "bigint") {
			dec := func() any { if stringp(payload) { return payload }; return alStr(payload) }()
			pr := xaCmodInternBig(dec, alGet(mc, "cmod"))
			cm := alTail(pr)
			return alCons(xaBeWasmLoadCell(xaObjSym("xbig_", alHead(pr), cm), acc), alPut(mc, "cmod", cm))
		} else if alEqual(kind, "f64") {
			bits := xaBeWasmFbits(func() any { if f64p(payload) { return alStr(payload) }; return alStr(payload) }())
			if alTruthy(boxed) {
				return xaBeWasmStaticF64Box(bits, mc, acc)
			} else {
				return alCons(xaObjWasmI64Const(bits, acc), mc)
			}
		} else if (alEqual(kind, "u8-vec") || alEqual(kind, "i32-vec") || alEqual(kind, "i64-vec")) {
			return xaBeWasmTvecConst(kind, payload, mc, acc)
		} else if (alEqual(kind, "pair") || alEqual(kind, "vec") || alEqual(kind, "map")) {
			pr := xaBeA64DataQuote(kind, lbl, payload, alGet(mc, "cmod"))
			cm := alTail(pr)
			return alCons(xaBeWasmLoadCell(xaObjSym("xq_", alHead(pr), cm), acc), alPut(mc, "cmod", cm))
		} else {
			return alCons(xaObjWasmI64Const(7, acc), mc)
		}
	}
}

// Convert a list of byte integers into a byte string.
func xaBeWasmBytesToStr(xs any, acc any) any {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaBeWasmBytesToStr(alTail(xs), alCons(bytesByte(alHead(xs)), acc))
	}
}

// Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
// (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
func xaBeWasmOp(op any, want any, boxed any, fx any, mc any, acc any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if alEq(tag, alSym("var")) {
		tr := xaBeWasmTreeOf(a1, fx)
		if (!(tr == nil)) {
			return xaBeWasmEmitTree(tr, want, fx, mc, acc)
		} else {
			kw := xaBeWasmKconstOf(a1, fx)
			if (!(kw == nil)) {
				return alCons(xaBeWasmConv(126, want, xaObjWasmI64Const(kw, acc)), mc)
			} else {
				srm := alGet(fx, "slot-res")
				sk := func() any { if (srm == nil) { return nil }; return alGet(srm, a1) }()
				if (!(sk == nil)) {
					rm := alGet(fx, "rslot-m")
					rf := func() any { if (rm == nil) { return nil }; return alGet(rm, sk) }()
					return alCons(xaBeWasmConv(
						126,
						want,
						func() any { if (!(rf == nil)) { return xaObjWasmCall(rf, acc) }; return xaObjWasmMem(41, 3, alWrap((8 * sk)), xaObjWasmLocalGet(alGet(fx, "tsb"), acc)) }(),
					), mc)
				} else {
					return alCons(xaBeWasmConv(xaBeWasmLvt(a1, fx), want, xaObjWasmLocalGet(xaBeWasmLoc(a1, fx), acc)), mc)
				}
			}
		}
	} else if alEq(tag, alSym("imm-i")) {
		if alTruthy(boxed) {
			r := xaBeWasmIntVal(a1, mc, acc)
			return alCons(xaBeWasmConv(126, want, alHead(r)), alTail(r))
		} else if (want == 127) {
			return alCons(xaObjWasmI32Const(a1, acc), mc)
		} else if (want == 124) {
			return alCons(xaObjWasmF64ConstBits(xaBeA64F64ToBits(f64(a1)), acc), mc)
		} else if (want == 125) {
			return alCons(alCons(182, xaObjWasmF64ConstBits(xaBeA64F64ToBits(f64(a1)), acc)), mc)
		} else {
			return alCons(xaObjWasmI64Const(a1, acc), mc)
		}
	} else if alEq(tag, alSym("imm-f")) {
		bits := xaBeWasmFbits(a1)
		if alTruthy(boxed) {
			r := xaBeWasmStaticF64Box(bits, mc, acc)
			return alCons(xaBeWasmConv(126, want, alHead(r)), alTail(r))
		} else if (want == 124) {
			return alCons(xaObjWasmF64ConstBits(bits, acc), mc)
		} else if (want == 125) {
			fb := xaBeWasmF32ExactBits(bits)
			return alCons(func() any { if (fb == nil) { return alCons(182, xaObjWasmF64ConstBits(bits, acc)) }; return xaObjWasmF32ConstBits(fb, acc) }(), mc)
		} else if (want == 127) {
			return alCons(xaObjWasmI32Const(alMod(bits, 4294967296), acc), mc)
		} else {
			return alCons(xaObjWasmI64Const(bits, acc), mc)
		}
	} else if alEq(tag, alSym("imm-nil")) {
		return alCons(xaBeWasmConv(126, want, xaObjWasmI64Const(7, acc)), mc)
	} else if alEq(tag, alSym("imm-t")) {
		return alCons(xaBeWasmConv(126, want, xaBeWasmLoadCell("rt_val_t", acc)), mc)
	} else if alEq(tag, alSym("imm-sym")) {
		r := xaBeWasmSymConst(alStr(a1), mc, acc)
		return alCons(xaBeWasmConv(126, want, alHead(r)), alTail(r))
	} else if alEq(tag, alSym("imm-str")) {
		r := xaBeWasmStrConst(a1, mc, acc)
		return alCons(xaBeWasmConv(126, want, alHead(r)), alTail(r))
	} else if alEq(tag, alSym("imm-data")) {
		r := xaBeWasmDataConst(a1, boxed, fx, mc, acc)
		return alCons(xaBeWasmConv(126, want, alHead(r)), alTail(r))
	} else {
		panic(alCat("xa-be-wasm: unsupported operand ", alStr(op)))
	}
}

// Push a list of operands converted to the given valtype list (raw immediates).
func xaBeWasmOps(ops any, wants any, fx any, mc any, acc any) any {
	if (ops == nil) {
		return alCons(acc, mc)
	} else if (wants == nil) {
		panic(alCat("xa-be-wasm: too many call arguments in ", alStr(alGet(fx, "name"))))
	} else {
		r := xaBeWasmOp(alHead(ops), alHead(wants), nil, fx, mc, acc)
		return xaBeWasmOps(alTail(ops), alTail(wants), fx, alTail(r), alHead(r))
	}
}

// Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident).
func xaBeWasmSet(name any, from any, fx any, acc any) any {
	srm := alGet(fx, "slot-res")
	sk := func() any { if (srm == nil) { return nil }; return alGet(srm, name) }()
	if (!(sk == nil)) {
		wm := alGet(fx, "wslot-m")
		wf := func() any { if (wm == nil) { return nil }; return alGet(wm, sk) }()
		a0 := xaBeWasmConv(from, 126, acc)
		if (!(wf == nil)) {
			return xaObjWasmCall(wf, a0)
		} else {
			ta := alGet(fx, "ta")
			__th_1 := a0
			__th_2 := xaObjWasmLocalSet(ta, __th_1)
			__th_3 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_2)
			__th_4 := xaObjWasmLocalGet(ta, __th_3)
			return xaObjWasmMem(55, 3, alWrap((8 * sk)), __th_4)
		}
	} else {
		return xaObjWasmLocalSet(xaBeWasmLoc(name, fx), xaBeWasmConv(from, xaBeWasmLvt(name, fx), acc))
	}
}

// Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types).
func xaBeWasmWrap(ty any, acc any) any {
	if alEqual(ty, "i8") {
		return alCons(194, acc)
	} else if alEqual(ty, "i16") {
		return alCons(195, acc)
	} else if alEqual(ty, "i32") {
		return alCons(196, acc)
	} else {
		return acc
	}
}

// Byte mask for zero-extending a narrow source type (nil for 64-bit types).
func xaBeWasmZmask(ty any) any {
	if alEqual(ty, "i8") {
		return 255
	} else if alEqual(ty, "i16") {
		return 65535
	} else if alEqual(ty, "i32") {
		return 4294967295
	} else {
		return nil
	}
}

// Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8).
func xaBeWasmMemWidth(ty any) any {
	if (alEqual(ty, "i8") || alEqual(ty, "b1")) {
		return 1
	} else if alEqual(ty, "i16") {
		return 2
	} else if (alEqual(ty, "i32") || alEqual(ty, "f32")) {
		return 4
	} else if alEqual(ty, "vec") {
		return 16
	} else {
		return 8
	}
}

// Name of the outlined bounds-check helper for access width nb, or nil.
func xaBeWasmChkStub(nb any) any {
	if (nb == 1) {
		return "__wasm_chk1"
	} else if (nb == 2) {
		return "__wasm_chk2"
	} else if (nb == 4) {
		return "__wasm_chk4"
	} else if (nb == 8) {
		return "__wasm_chk8"
	} else if (nb == 16) {
		return "__wasm_chk16"
	} else {
		return nil
	}
}

// Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
// outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
func xaBeWasmChkAddr(nb any, fx any, mc any, acc any) any {
	snm := xaBeWasmChkStub(nb)
	info := func() any { if (snm == nil) { return nil }; return xaBeWasmFnInfo(snm, mc) }()
	if (!(info == nil)) {
		return xaObjWasmCall(nth(0, info), acc)
	} else {
		ta := alGet(fx, "ta")
		lim := xaBeWasmGLim(nb)
		__th_1 := acc
		__th_2 := xaObjWasmLocalTee(ta, __th_1)
		__th_3 := xaObjWasmI64Const(4096, __th_2)
		__th_4 := xaObjWasmOp(125, __th_3)
		__th_5 := xaBeWasmChkLimit(nb, lim, __th_4)
		__th_6 := xaBeWasmOobBr(__th_5)
		__th_7 := xaObjWasmLocalGet(ta, __th_6)
		return xaObjWasmOp(167, __th_7)
	}
}

// Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
// is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
func xaBeWasmChkAddrB(nb any, fx any, mc any, acc any) any {
	ta := alGet(fx, "ta")
	__th_1 := acc
	__th_2 := xaObjWasmLocalTee(ta, __th_1)
	__th_3 := xaBeWasmChkLimit(nb, xaBeWasmGLim(nb), __th_2)
	__th_4 := xaBeWasmOobBr(__th_3)
	__th_5 := xaObjWasmLocalGet(ta, __th_4)
	return xaObjWasmOp(167, __th_5)
}

// Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
// the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
func xaBeWasmBiasP(off any) any {
	return (alEq(xaAirVOpTag(off), alSym("imm-i")) && (!(xaAirVOpArg1(off) == 0)))
}

// Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off.
func xaBeWasmMoff(off any) any {
	if alTruthy(xaBeWasmBiasP(off)) {
		return 4096
	} else {
		return 0
	}
}

// Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present.
func xaBeWasmChkLimit(nb any, lim any, acc any) any {
	if (lim == nil) {
		return xaBeWasmChkSpan(nb, xaObjWasmGlobalGet(xaBeWasmGMemlim(), acc))
	} else {
		return xaObjWasmOp(86, xaObjWasmGlobalGet(lim, acc))
	}
}

// Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
// a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
func xaBeWasmOobBr(acc any) any {
	return alCons([]any{alSym("tbr")}, acc)
}

// Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
// traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
func xaBeWasmChkSpan(nb any, acc any) any {
	if (nb <= 1) {
		return xaObjWasmOp(90, acc)
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmI64Const(nb, __th_1)
		__th_3 := xaObjWasmOp(125, __th_2)
		return xaObjWasmOp(86, __th_3)
	}
}

// Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
// accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
func xaBeWasmChkRange(n any, fx any, mc any, acc any) any {
	__th_1 := acc
	__th_2 := xaObjWasmLocalGet(alGet(fx, "ta"), __th_1)
	__th_3 := xaObjWasmI64Const(4096, __th_2)
	__th_4 := xaObjWasmOp(125, __th_3)
	__th_5 := xaObjWasmLocalGet(n, __th_4)
	__th_6 := xaObjWasmOp(124, __th_5)
	__th_7 := xaObjWasmGlobalGet(xaBeWasmGMemlim(), __th_6)
	__th_8 := xaObjWasmOp(86, __th_7)
	return xaBeWasmOobBr(__th_8)
}

// Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access.
func xaBeWasmAddr(base any, off any, nb any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(base, 126, nil, fx, mc, acc)
	r1 := func() any {
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			return r0
		} else {
			r := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(alCons(124, alHead(r)), alTail(r))
		}
	}()
	return alCons(xaBeWasmChkAddr(nb, fx, alTail(r1), alHead(r1)), alTail(r1))
}

// Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32.
func xaBeWasmVmemAddr(base any, off any, fx any, mc any, acc any) any {
	k := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaAirVOpArg1(off) }; return 0 }()
	info := xaBeWasmFnInfo("__wasm_chk16_off", mc)
	if ((!(info == nil)) && (1 <= k) && (k <= 4096)) {
		r := xaBeWasmOp(base, 126, nil, fx, mc, acc)
		return []any{xaObjWasmCall(nth(0, info), xaObjWasmI64Const((4096 - k), alHead(r))), alTail(r), k}
	} else {
		r := xaBeWasmAddr(base, off, 16, fx, mc, acc)
		return []any{alHead(r), alTail(r), 0}
	}
}

// Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
// biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
func xaBeWasmAddrB(base any, off any, nb any, fx any, mc any, acc any) any {
	if alTruthy(xaBeWasmBiasP(off)) {
		r0 := xaBeWasmOp(base, 126, nil, fx, mc, acc)
		return alCons(xaBeWasmChkAddrB(
			nb,
			fx,
			alTail(r0),
			alCons(124, xaObjWasmI64Const((xaAirVOpArg1(off) - 4096), alHead(r0))),
		), alTail(r0))
	} else {
		return xaBeWasmAddr(base, off, nb, fx, mc, acc)
	}
}

// Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing).
func xaBeWasmAddrxB(base any, idx any, scale any, off any, nb any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(base, 126, nil, fx, mc, acc)
	r1 := xaBeWasmOp(idx, 126, nil, fx, alTail(r0), alHead(r0))
	r2 := xaBeWasmOp(scale, 126, nil, fx, alTail(r1), alHead(r1))
	a2 := alCons(124, alCons(126, alHead(r2)))
	if alTruthy(xaBeWasmBiasP(off)) {
		return alCons(xaBeWasmChkAddrB(
			nb,
			fx,
			alTail(r2),
			alCons(124, xaObjWasmI64Const((xaAirVOpArg1(off) - 4096), a2)),
		), alTail(r2))
	} else if alEq(xaAirVOpTag(off), alSym("imm-i")) {
		return alCons(xaBeWasmChkAddr(nb, fx, alTail(r2), a2), alTail(r2))
	} else {
		r3 := xaBeWasmOp(off, 126, nil, fx, alTail(r2), a2)
		return alCons(xaBeWasmChkAddr(nb, fx, alTail(r3), alCons(124, alHead(r3))), alTail(r3))
	}
}

// Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`).
func xaBeWasmAddrx(base any, idx any, scale any, off any, nb any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(base, 126, nil, fx, mc, acc)
	r1 := xaBeWasmOp(idx, 126, nil, fx, alTail(r0), alHead(r0))
	sk := func() any { if alEq(xaAirVOpTag(scale), alSym("imm-i")) { return xaAirVOpArg1(scale) }; return 0 }()
	r2 := func() any {
		if (sk == 1) {
			return r1
		} else if (sk == 2) {
			return alCons(alCons(134, xaObjWasmI64Const(1, alHead(r1))), alTail(r1))
		} else if (sk == 4) {
			return alCons(alCons(134, xaObjWasmI64Const(2, alHead(r1))), alTail(r1))
		} else if (sk == 8) {
			return alCons(alCons(134, xaObjWasmI64Const(3, alHead(r1))), alTail(r1))
		} else {
			rs := xaBeWasmOp(scale, 126, nil, fx, alTail(r1), alHead(r1))
			return alCons(alCons(126, alHead(rs)), alTail(rs))
		}
	}()
	a2 := alCons(124, alHead(r2))
	r3 := func() any {
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			return alCons(a2, alTail(r2))
		} else {
			ro := xaBeWasmOp(off, 126, nil, fx, alTail(r2), a2)
			return alCons(alCons(124, alHead(ro)), alTail(ro))
		}
	}()
	return alCons(xaBeWasmChkAddr(nb, fx, alTail(r3), alHead(r3)), alTail(r3))
}

// Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype.
func xaBeWasmLoadTy(ty any, acc any) any {
	return xaBeWasmLoadTyO(ty, 0, acc)
}

// xa-be-wasm-load-ty with static memarg offset mo.
func xaBeWasmLoadTyO(ty any, mo any, acc any) any {
	if alEqual(ty, "f64") {
		return xaObjWasmMem(43, 3, mo, acc)
	} else if alEqual(ty, "f32") {
		return xaObjWasmMem(42, 2, mo, acc)
	} else if alEqual(ty, "i32") {
		return xaObjWasmMem(52, 2, mo, acc)
	} else if alEqual(ty, "i16") {
		return xaObjWasmMem(50, 1, mo, acc)
	} else if alEqual(ty, "i8") {
		return xaObjWasmMem(48, 0, mo, acc)
	} else if alEqual(ty, "b1") {
		__th_1 := acc
		__th_2 := xaObjWasmMem(45, 0, mo, __th_1)
		__th_3 := xaObjWasmI32Const(0, __th_2)
		return xaObjWasmOp(71, __th_3)
	} else if alEqual(ty, "vec") {
		return xaObjWasmUleb(mo, xaObjWasmUleb(4, xaObjWasmUleb(0, alCons(253, acc))))
	} else {
		return xaObjWasmMem(41, 3, mo, acc)
	}
}

// Emit a typed store of (i32 address, value) on the stack.
func xaBeWasmStoreTy(ty any, acc any) any {
	return xaBeWasmStoreTyO(ty, 0, acc)
}

// xa-be-wasm-store-ty with static memarg offset mo.
func xaBeWasmStoreTyO(ty any, mo any, acc any) any {
	if alEqual(ty, "f64") {
		return xaObjWasmMem(57, 3, mo, acc)
	} else if alEqual(ty, "f32") {
		return xaObjWasmMem(56, 2, mo, acc)
	} else if alEqual(ty, "i32") {
		return xaObjWasmMem(62, 2, mo, acc)
	} else if alEqual(ty, "i16") {
		return xaObjWasmMem(61, 1, mo, acc)
	} else if alEqual(ty, "i8") {
		return xaObjWasmMem(60, 0, mo, acc)
	} else if alEqual(ty, "b1") {
		return xaObjWasmMem(58, 0, mo, acc)
	} else if alEqual(ty, "vec") {
		return xaObjWasmUleb(mo, xaObjWasmUleb(4, xaObjWasmUleb(11, alCons(253, acc))))
	} else {
		return xaObjWasmMem(55, 3, mo, acc)
	}
}

// Valtype produced by xa-be-wasm-load-ty for an AIR memory type.
func xaBeWasmMemVt(ty any) any {
	if alEqual(ty, "f64") {
		return 124
	} else if alEqual(ty, "f32") {
		return 125
	} else if alEqual(ty, "b1") {
		return 127
	} else if alEqual(ty, "vec") {
		return 123
	} else {
		return 126
	}
}

// Extract the AIR type name of an (imm-type T) first operand, or nil.
func xaBeWasmImmType(args any) any {
	if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) {
		return xaBeWasmTyname(xaAirVOpArg1(alHead(args)))
	} else {
		return nil
	}
}

// Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name.
func xaBeWasmFnInfo(name any, mc any) any {
	return alGet(alGet(mc, "fns"), name)
}

// Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc).
func xaBeWasmThunkSlot(name any, mc any) any {
	hit := alGet(alGet(mc, "thunks"), name)
	if (!(hit == nil)) {
		return alCons(hit, mc)
	} else if (xaBeWasmFnInfo(name, mc) == nil) {
		panic(alCat("xa-be-wasm: address of unknown function ", alStr(name)))
	} else {
		k := alWrap((alGet(mc, "nthunk") + 1))
		return alCons(k, func() any {
			__th_1 := mc
			__th_2 := xaBeWasmMput("nthunk", k, __th_1)
			__th_3 := xaBeWasmMput("thunks", alPut(alGet(mc, "thunks"), name, k), __th_2)
			return xaBeWasmMput("thunk-ord", alCons(name, alGet(mc, "thunk-ord")), __th_3)
		}())
	}
}

// Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels.
func xaBeWasmCodeLblName(lbl any, mc any) any {
	nm := alGet(alGet(mc, "lbl2name"), lbl)
	if (!(nm == nil)) {
		return nm
	} else if (!(xaBeWasmFnInfo(lbl, mc) == nil)) {
		return lbl
	} else {
		return nil
	}
}

// Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition).
func xaBeWasmSpill(names any, fx any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		srm := alGet(fx, "slot-res")
		if ((!(srm == nil)) && (!(alGet(srm, nm) == nil))) {
			return xaBeWasmSpill(alTail(names), fx, acc)
		} else {
			k := alGet(alGet(fx, "slots"), nm)
			wm := alGet(fx, "wslot-m")
			wf := func() any { if (wm == nil) { return nil }; return alGet(wm, k) }()
			return xaBeWasmSpill(
				alTail(names),
				fx,
				func() any {
					if (!(wf == nil)) {
						return xaObjWasmCall(wf, xaObjWasmLocalGet(xaBeWasmLoc(nm, fx), acc))
					} else {
						__th_1 := acc
						__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
						__th_3 := xaObjWasmLocalGet(xaBeWasmLoc(nm, fx), __th_2)
						return xaObjWasmMem(55, 3, alWrap((8 * k)), __th_3)
					}
				}(),
			)
		}
	}
}

// Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot).
func xaBeWasmReload(names any, fx any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		srm := alGet(fx, "slot-res")
		if ((!(srm == nil)) && (!(alGet(srm, nm) == nil))) {
			return xaBeWasmReload(alTail(names), fx, acc)
		} else {
			k := alGet(alGet(fx, "slots"), nm)
			rm := alGet(fx, "rslot-m")
			rf := func() any { if (rm == nil) { return nil }; return alGet(rm, k) }()
			return xaBeWasmReload(
				alTail(names),
				fx,
				func() any {
					if (!(rf == nil)) {
						return xaObjWasmLocalSet(xaBeWasmLoc(nm, fx), xaObjWasmCall(rf, acc))
					} else {
						__th_1 := acc
						__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
						__th_3 := xaObjWasmMem(41, 3, alWrap((8 * k)), __th_2)
						return xaObjWasmLocalSet(xaBeWasmLoc(nm, fx), __th_3)
					}
				}(),
			)
		}
	}
}

// Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots.
func xaBeWasmReloadAt(bi any, ii any, names any, fx any, acc any) any {
	rs := alGet(fx, "rskip")
	sk := func() any { if (rs == nil) { return nil }; return alGet(rs, alWrap((alWrap((bi * 100000)) + ii))) }()
	return xaBeWasmReload(
		func() any { if (sk == nil) { return names }; return xaBeWasmSsyncDrop(names, sk, nil) }(),
		fx,
		acc,
	)
}

// True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint).
func xaBeWasmAnyLocalValP(names any, fx any) any {
	srm := alGet(fx, "slot-res")
	return xaBeWasmAnyLocalValLoop(names, srm)
}

// Tail-recursive check of xa-be-wasm-any-local-val-p.
func xaBeWasmAnyLocalValLoop(names any, srm any) any {
	if (names == nil) {
		return nil
	} else if ((srm == nil) || (alGet(srm, alHead(names)) == nil)) {
		return true
	} else {
		return xaBeWasmAnyLocalValLoop(alTail(names), srm)
	}
}

// Val names live across the safepoint at (bi, ii).
func xaBeWasmAcross(bi any, ii any, fx any) any {
	return alGet(alGet(fx, "across"), alWrap((alWrap((bi * 100000)) + ii)))
}

// The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
// on every path there (xa-be-wasm-ssync-skip), in order.
func xaBeWasmUnsynced(bi any, ii any, xs any, fx any) any {
	sk := alGet(alGet(fx, "ssync"), alWrap((alWrap((bi * 100000)) + ii)))
	if (sk == nil) {
		return xs
	} else {
		return xaBeWasmSsyncDrop(xs, sk, nil)
	}
}

// Names of xs that set map sk does not hold, in order.
func xaBeWasmSsyncDrop(xs any, sk any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alGet(sk, alHead(xs)) == nil) {
		return xaBeWasmSsyncDrop(alTail(xs), sk, alCons(alHead(xs), acc))
	} else {
		return xaBeWasmSsyncDrop(alTail(xs), sk, acc)
	}
}

// Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K.
func xaBeWasmStage(args any, j any, fx any, mc any, acc any) any {
	if (args == nil) {
		return alCons(acc, mc)
	} else {
		a0 := xaObjWasmLocalGet(alGet(fx, "tsb"), acc)
		r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, a0)
		a1 := xaObjWasmMem(55, 3, alWrap((8 * alWrap((alGet(fx, "K") + j)))), alHead(r))
		return xaBeWasmStage(alTail(args), alWrap((j + 1)), fx, alTail(r), a1)
	}
}

// Push the i32 argv pointer of the stage area.
func xaBeWasmArgv32(fx any, acc any) any {
	__th_1 := acc
	__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
	__th_3 := xaObjWasmI32Const(alWrap((8 * alGet(fx, "K"))), __th_2)
	return xaObjWasmOp(106, __th_3)
}

// Clear expired stage roots after their consumer returns, without disturbing the primary result.
func xaBeWasmClearStage(n any, fx any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaBeWasmArgv32(fx, __th_1)
		__th_3 := xaObjWasmI32Const(0, __th_2)
		__th_4 := xaObjWasmI32Const(alWrap((n * 8)), __th_3)
		return xaObjWasmMemoryFill(__th_4)
	}
}

// Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals.
func xaBeWasmRecv(dsts any, pvt any, fixedN any, fx any, acc any) any {
	if (dsts == nil) {
		if (pvt == nil) {
			return acc
		} else {
			return xaObjWasmDrop(acc)
		}
	} else {
		a0 := func() any { if (pvt == nil) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, xaObjWasmI64Const(7, acc)) }; return xaBeWasmSet(xaAirVDstName(alHead(dsts)), pvt, fx, acc) }()
		return xaBeWasmRecvExtra(alTail(dsts), 1, fixedN, fx, a0)
	}
}

// Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k).
func xaBeWasmRecvExtra(dsts any, k any, fixedN any, fx any, acc any) any {
	if ((dsts == nil) || (k > 7)) {
		return acc
	} else {
		nm := xaAirVDstName(alHead(dsts))
		a1 := func() any {
			if ((!(fixedN == nil)) && (fixedN > k)) {
				return xaObjWasmGlobalGet(xaBeWasmGMv(k), acc)
			} else {
				__th_1 := acc
				__th_2 := xaObjWasmGlobalGet(xaBeWasmGMvn(), __th_1)
				__th_3 := xaObjWasmI32Const(k, __th_2)
				__th_4 := xaObjWasmOp(74, __th_3)
				__th_5 := xaObjWasmIf(126, __th_4)
				__th_6 := xaObjWasmGlobalGet(xaBeWasmGMv(k), __th_5)
				__th_7 := xaObjWasmElse(__th_6)
				__th_8 := xaObjWasmI64Const(7, __th_7)
				return xaObjWasmEnd(__th_8)
			}
		}()
		return xaBeWasmRecvExtra(alTail(dsts), alWrap((k + 1)), fixedN, fx, xaBeWasmSet(nm, 126, fx, a1))
	}
}

// Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI.
func xaBeWasmNativeRetsP(blks any, i any, n any) any {
	if (i >= xaAirVNblks(blks)) {
		return true
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		op := alStr(xaAirTermOp(tm))
		return alAnd(
			func() any {
				if alEqual(op, "ret") {
					return (n == xaListLen(xaAirTermArgs(tm)))
				} else {
					return (alEqual(op, "br") ||
						alEqual(op, "jump") ||
						alEqual(op, "switch") ||
						alEqual(op, "trap") ||
						alEqual(op, "unreachable"))
				}
			}(),
			func() any {
				return xaBeWasmNativeRetsP(blks, alWrap((i + 1)), n)
			},
		)
	}
}

// Plan stack pops in reverse order; also collect destinations that need nil padding.
func xaBeWasmNativePops(vts any, ds any, acc any) any {
	if (vts == nil) {
		return alCons(acc, ds)
	} else {
		return xaBeWasmNativePops(
			alTail(vts),
			func() any { if (ds == nil) { return nil }; return alTail(ds) }(),
			alCons([]any{
				alHead(vts),
				func() any { if (ds == nil) { return nil }; return xaAirVDstName(alHead(ds)) }(),
			}, acc),
		)
	}
}

// Consume native results before any safepoint, rooting tagged results exactly as for single-result calls.
func xaBeWasmNativeRecv(pops any, fx any, acc any) any {
	if (pops == nil) {
		return acc
	} else {
		p := alHead(pops)
		return xaBeWasmNativeRecv(
			alTail(pops),
			fx,
			func() any { if (nth(1, p) == nil) { return xaObjWasmDrop(acc) }; return xaBeWasmSet(nth(1, p), alHead(p), fx, acc) }(),
		)
	}
}

// Pad missing fixed results without reading or mutating the legacy multiple-value state.
func xaBeWasmNativePad(ds any, k any, fx any, acc any) any {
	if ((ds == nil) || (k > 7)) {
		return acc
	} else {
		return xaBeWasmNativePad(
			alTail(ds),
			alWrap((k + 1)),
			fx,
			xaBeWasmSet(xaAirVDstName(alHead(ds)), 126, fx, xaObjWasmI64Const(7, acc)),
		)
	}
}

// Stash typed extra results into the legacy globals, leaving the primary result on the stack.
func xaBeWasmNativeToMv(vts any, k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeWasmNativeToMv(
			alTail(vts),
			alWrap((k - 1)),
			xaObjWasmGlobalSet(xaBeWasmGMv(k), xaBeWasmConv(alHead(vts), 126, acc)),
		)
	}
}

// Bridge native results at legacy tail calls, closure thunks, and generated entry points.
func xaBeWasmCallLegacy(info any, acc any) any {
	if (!(alTruthy(nth(4, info)))) {
		return acc
	} else {
		vts := xaBeWasmInfoRvts(info)
		n := xaListLen(vts)
		__th_1 := acc
		__th_2 := xaBeWasmNativeToMv(reverse(vts), alWrap((n - 1)), __th_1)
		__th_3 := xaObjWasmI32Const(n, __th_2)
		return xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_3)
	}
}

// Actual Wasm result vector of a callable, including all fixed native results when enabled.
func xaBeWasmInfoRvts(info any) any {
	if alTruthy(nth(4, info)) {
		return xaBeWasmTysToVts(nth(2, info), nil)
	} else {
		return xaBeWasmResVts(nth(2, info))
	}
}

// Wasm param valtypes of a callable record.
func xaBeWasmInfoPvts(info any) any {
	return xaBeWasmTysToVts(nth(1, info), nil)
}

// Map a list of AIR types to valtypes.
func xaBeWasmTysToVts(tys any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmTysToVts(alTail(tys), alCons(xaBeWasmVt(alHead(tys)), acc))
	}
}

// Wasm primary result valtype of a callable record (nil when void).
func xaBeWasmInfoRvt(info any) any {
	rs := nth(2, info)
	if (rs == nil) {
		return nil
	} else {
		return xaBeWasmVt(alHead(rs))
	}
}

// Fixed result count of a callable record (nil when var-results).
func xaBeWasmInfoNres(info any) any {
	if alTruthy(nth(3, info)) {
		return nil
	} else {
		return xaListLen(nth(2, info))
	}
}

// Is runtime routine `nm` called with the variadic (argc, argv) ABI?
func xaBeWasmVariadicP(nm any, mc any) any {
	info := xaBeWasmFnInfo(nm, mc)
	return alAnd(
		(!(info == nil)),
		func() any {
			return alAnd(xaBeA64RtVariadicP(nm), func() any { return (xaListLen(nth(1, info)) == 2) })
		},
	)
}

// Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
// Leaves the primary result on the stack; returns (acc mc pvt info).
func xaBeWasmEmitCallCore(nm any, cargs any, fx any, mc any, acc any) any {
	info := xaBeWasmFnInfo(nm, mc)
	if (info == nil) {
		panic(alCat("unsupported on wasm32: call to unknown function ", alStr(nm)))
	} else if alTruthy(xaBeWasmVariadicP(nm, mc)) {
		r := xaBeWasmStage(cargs, 0, fx, mc, acc)
		a1 := func() any {
			__th_1 := alHead(r)
			__th_2 := xaObjWasmI64Const(xaListLen(cargs), __th_1)
			__th_3 := xaBeWasmArgv32(fx, __th_2)
			__th_4 := xaObjWasmOp(173, __th_3)
			return xaObjWasmCall(nth(0, info), __th_4)
		}()
		return []any{xaBeWasmClearStage(xaListLen(cargs), fx, a1), alTail(r), xaBeWasmInfoRvt(info), info}
	} else {
		pv := xaBeWasmInfoPvts(info)
		_ = func() any { if (!(xaListLen(pv) == xaListLen(cargs))) { return func() any { panic(alCat("xa-be-wasm: arity mismatch calling ", alCat(alStr(nm), alCat(" from ", alStr(alGet(fx, "name")))))) }() }; return true }()
		r := xaBeWasmOps(cargs, pv, fx, mc, acc)
		return []any{xaObjWasmCall(nth(0, info), alHead(r)), alTail(r), xaBeWasmInfoRvt(info), info}
	}
}

// Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload.
func xaBeWasmEmitCall(ins any, bi any, ii any, fx any, mc any, acc any) any {
	inl := xaBeWasmEmitCallInline(ins, bi, fx, mc, acc)
	if (!(inl == nil)) {
		return inl
	} else {
		args := xaAirInstArgs(ins)
		nm := xaAirVCalleeName(args)
		sp := xaBeWasmSafepointP(ins, alGet(mc, "nogc"))
		xs := func() any { if alTruthy(sp) { return xaBeWasmAcross(bi, ii, fx) }; return nil }()
		a0 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
		ds := xaAirInstDsts(ins)
		info0 := xaBeWasmFnInfo(nm, mc)
		dsk := func() any {
			if ((!(info0 == nil)) &&
				(!(alTruthy(nth(4, info0)))) &&
				(!(xaBeWasmInfoRvt(info0) == nil)) &&
				pairp(ds) &&
				(alTail(ds) == nil)) {
				return xaBeWasmSlotOf(xaAirVDstName(alHead(ds)), fx)
			} else {
				return nil
			}
		}()
		cr := xaBeWasmEmitCallCore(nm, alTail(args), fx, mc, xaBeWasmSlotPre(dsk, fx, a0))
		info := nth(3, cr)
		a1 := func() any {
			if (!(dsk == nil)) {
				return xaBeWasmSetPre(xaAirVDstName(alHead(ds)), dsk, nth(2, cr), fx, nth(0, cr))
			} else if alTruthy(nth(4, info)) {
				p := xaBeWasmNativePops(xaBeWasmInfoRvts(info), ds, nil)
				return xaBeWasmNativePad(
					alTail(p),
					xaBeWasmInfoNres(info),
					fx,
					xaBeWasmNativeRecv(alHead(p), fx, nth(0, cr)),
				)
			} else {
				return xaBeWasmRecv(ds, nth(2, cr), nil, fx, nth(0, cr))
			}
		}()
		return alCons(xaBeWasmReloadAt(bi, ii, xs, fx, a1), nth(1, cr))
	}
}

// Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args.
func xaBeWasmCloCallee(clo any, argc any, tailP any, fx any, mc any, acc any) any {
	r := xaBeWasmOp(clo, 126, nil, fx, mc, acc)
	ta := alGet(fx, "ta")
	a1 := xaBeWasmAsm(
		alHead(r),
		ltee(ta),
		i64(7),
		op(131),
		i64(4),
		op(82),
		if_(64),
		call(nth(0, xaBeWasmFnInfo("rt_err_notfn", mc))),
		unreach(),
		end(),
		lget(ta),
		xaBeWasmCloArgv(tailP, fx),
		i32(argc),
		xaBeWasmLoadCloIndex(ta, fx, mc),
	)
	return alCons(a1, alTail(r))
}

// Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame.
func xaBeWasmCloArgv(tailP any, fx any, acc any) any {
	if alTruthy(tailP) {
		return xaBeWasmAddr32("rt_wasm_tail_argv", 0, acc)
	} else {
		return xaBeWasmArgv32(fx, acc)
	}
}

// Lower call.clo / h.mv.call through the uniform closure signature.
func xaBeWasmEmitCallClo(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	cargs := alTail(args)
	ds := xaAirInstDsts(ins)
	dsk := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaBeWasmSlotOf(xaAirVDstName(alHead(ds)), fx) }; return nil }()
	xs := xaBeWasmAcross(bi, ii, fx)
	a0 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
	r1 := xaBeWasmStage(cargs, 0, fx, mc, a0)
	r2 := xaBeWasmCloCallee(
		alHead(args),
		xaListLen(cargs),
		nil,
		fx,
		alTail(r1),
		xaBeWasmSlotPre(dsk, fx, alHead(r1)),
	)
	a3 := xaBeWasmClearStage(xaListLen(cargs), fx, xaObjWasmCallIndirect(xaBeWasmCloType(), alHead(r2)))
	a4 := func() any { if (!(dsk == nil)) { return xaBeWasmSetPre(xaAirVDstName(alHead(ds)), dsk, 126, fx, a3) }; return xaBeWasmRecv(ds, 126, nil, fx, a3) }()
	return alCons(xaBeWasmReloadAt(bi, ii, xs, fx, a4), alTail(r2))
}

// Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
// Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
func xaBeWasmEmitAlloc(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	opN := nth(0, args)
	opH := nth(1, args)
	dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	xs := xaBeWasmAcross(bi, ii, fx)
	ta := alGet(fx, "ta")
	tb := alGet(fx, "tb")
	sk := xaBeWasmSlotOf(dn, fx)
	directP := ((sk == nil) && (xaBeWasmLvt(dn, fx) == 126))
	dl := func() any { if alTruthy(directP) { return alGet(alGet(fx, "loc"), dn) }; return tb }()
	immP := xaBeWasmAllocImmP(opN)
	tryInfo := xaBeWasmFnInfo("__wasm_try_alloc", mc)
	hdrInfo := xaBeWasmFnInfo("__wasm_alloc_hdr", mc)
	slowIdx := nth(0, xaBeWasmFnInfo("rt_alloc_slow", mc))
	if (alTruthy(immP) &&
		alEq(xaAirVOpTag(opH), alSym("imm-i")) &&
		(!(alTruthy(xaBeWasmAnyLocalValP(xs, fx)))) &&
		(!(hdrInfo == nil))) {
		sz := xaBeWasmAlign(xaAirVOpArg1(opN), 8)
		r1 := xaBeWasmOp(opH, 126, nil, fx, mc, xaObjWasmI64Const(sz, xaBeWasmSlotPre(sk, fx, acc)))
		return alCons(xaBeWasmSetPre(dn, sk, 126, fx, xaObjWasmCall(nth(0, hdrInfo), alHead(r1))), alTail(r1))
	} else {
		r0 := func() any {
			if alTruthy(immP) {
				sz := xaBeWasmAlign(xaAirVOpArg1(opN), 8)
				if (!(tryInfo == nil)) {
					return alCons(xaBeWasmAsm(
						acc,
						i64(sz),
						call(nth(0, tryInfo)),
						ltee(dl),
						op(80),
						if_(64),
						xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
						i64(sz),
						call(slowIdx),
						lset(dl),
						xaBeWasmReloadAt(bi, ii, xs, fx),
						end(),
						lget(dl),
						op(167),
					), mc)
				} else {
					return alCons(xaBeWasmAsm(
						acc,
						gget(xaBeWasmGHp()),
						i64(sz),
						op(124),
						ltee(ta),
						gget(xaBeWasmGHl()),
						op(88),
						gget(xaBeWasmGGcStress()),
						op(69),
						op(113),
						if_(126),
						gget(xaBeWasmGHp()),
						lget(ta),
						gset(xaBeWasmGHp()),
						else_(),
						xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
						i64(sz),
						call(slowIdx),
						xaBeWasmReloadAt(bi, ii, xs, fx),
						end(),
						ltee(dl),
						op(167),
					), mc)
				}
			} else {
				a1 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
				r := xaBeWasmOp(opN, 126, nil, fx, mc, a1)
				return alCons(xaBeWasmAsm(
					xaBeWasmReloadAt(
						bi,
						ii,
						xs,
						fx,
						xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_alloc", mc)), alHead(r)),
					),
					ltee(dl),
					op(167),
				), alTail(r))
			}
		}()
		r3 := xaBeWasmOp(opH, 126, nil, fx, alTail(r0), alHead(r0))
		a4 := xaObjWasmMem(55, 3, 0, alHead(r3))
		return alCons(func() any { if alTruthy(directP) { return a4 }; return xaBeWasmSetFromLocal(dn, dl, fx, a4) }(), alTail(r3))
	}
}

// Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill.
func xaBeWasmEmitAllocFill(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	opN := nth(0, args)
	opH := nth(1, args)
	opV := nth(2, args)
	xs := xaBeWasmAcross(bi, ii, fx)
	tb := alGet(fx, "tb")
	vfill := alAnd(
		alEq(xaAirVOpTag(opV), alSym("var")),
		func() any {
			return xaBeWasmValP(xaAirVOpArg1(opV), alGet(fx, "lvtbl"))
		},
	)
	wbs := func() any { if (alEq(xaAirVOpTag(opH), alSym("imm-i")) && (alMod(xaAirVOpArg1(opH), 256) == 104)) { return 16 }; return 8 }()
	a1 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
	r1 := xaBeWasmOp(opN, 126, nil, fx, mc, a1)
	a2 := func() any {
		__th_1 := alHead(r1)
		__th_2 := xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_alloc", mc)), __th_1)
		__th_3 := xaBeWasmReloadAt(bi, ii, xs, fx, __th_2)
		__th_4 := xaObjWasmLocalTee(tb, __th_3)
		return xaObjWasmOp(167, __th_4)
	}()
	r2 := xaBeWasmOp(opH, 126, nil, fx, alTail(r1), a2)
	a3 := xaObjWasmLocalGet(tb, xaObjWasmMem(55, 3, 0, alHead(r2)))
	r3 := xaBeWasmOp(opN, 126, nil, fx, alTail(r2), a3)
	r4 := xaBeWasmOp(opV, 126, vfill, fx, alTail(r3), alHead(r3))
	a5 := func() any {
		__th_1 := alHead(r4)
		__th_2 := xaObjWasmI64Const(wbs, __th_1)
		__th_3 := xaObjWasmI64Const(func() any { if alTruthy(vfill) { return 1 }; return 0 }(), __th_2)
		return xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_wasm_alloc_fill", alTail(r4))), __th_3)
	}()
	return alCons(xaBeWasmSetFromLocal(xaAirVDstName(alHead(xaAirInstDsts(ins))), tb, fx, a5), alTail(r4))
}

// Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers.
func xaBeWasmEmitCloNew(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	fname := xaAirVCalleeName(args)
	envs := alTail(args)
	dname := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	if (envs == nil) {
		clbl := xaBeA64CloLbl(fname, alGet(fx, "flm"))
		if (clbl == nil) {
			panic(alCat("unsupported on wasm32: unknown builtin closure ", alStr(fname)))
		} else {
			sk := xaBeWasmSlotOf(dname, fx)
			return alCons(xaBeWasmSetPre(dname, sk, 126, fx, xaBeWasmAddr64(clbl, 4, xaBeWasmSlotPre(sk, fx, acc))), mc)
		}
	} else {
		nenv := xaListLen(envs)
		h := alGet(alGet(fx, "flm"), fname)
		arity := func() any { if (h == nil) { return 0 }; return nth(2, h) }()
		tnm := func() any { if ((!(xaBeWasmFnInfo(fname, mc) == nil)) || (h == nil)) { return fname }; return xaBeWasmCodeLblName(nth(0, h), mc) }()
		tfnm := func() any { if (tnm == nil) { return fname }; return tnm }()
		xs := xaBeWasmAcross(bi, ii, fx)
		tb := alGet(fx, "tb")
		a1 := func() any {
			__th_1 := acc
			__th_2 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, __th_1)
			__th_3 := alCons([]any{alSym("tslot"), tfnm}, __th_2)
			__th_4 := xaObjWasmI64Const(arity, __th_3)
			__th_5 := xaObjWasmI64Const(nenv, __th_4)
			__th_6 := xaObjWasmI64Const(7, __th_5)
			__th_7 := xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_alloc_clo", mc)), __th_6)
			__th_8 := xaBeWasmReloadAt(bi, ii, xs, fx, __th_7)
			return xaObjWasmLocalSet(tb, __th_8)
		}()
		r := xaBeWasmCloFill(envs, 0, fx, mc, a1)
		return alCons(xaBeWasmSetFromLocal(dname, tb, fx, alHead(r)), alTail(r))
	}
}

// Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers).
func xaBeWasmCloFill(envs any, i any, fx any, mc any, acc any) any {
	if (envs == nil) {
		return alCons(acc, mc)
	} else {
		tb := alGet(fx, "tb")
		off := alWrap((36 + alWrap((8 * i))))
		a0 := func() any {
			__th_1 := acc
			__th_2 := xaObjWasmLocalGet(tb, __th_1)
			__th_3 := xaObjWasmI64Const(off, __th_2)
			return xaObjWasmOp(124, __th_3)
		}()
		r := xaBeWasmOp(alHead(envs), 126, nil, fx, mc, a0)
		a2 := xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_rem_slot", mc)), alHead(r))
		return xaBeWasmCloFill(alTail(envs), alWrap((i + 1)), fx, alTail(r), a2)
	}
}

// Push both operands of a binary op converted to valtype vt.
func xaBeWasmOp2(args any, vt any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(nth(0, args), vt, nil, fx, mc, acc)
	return xaBeWasmOp(nth(1, args), vt, nil, fx, alTail(r0), alHead(r0))
}

// Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes).
func xaBeWasmAlu(ins any, op64 any, op32 any, fx any, mc any, acc any) any {
	dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	sk := xaBeWasmSlotOf(dn, fx)
	r := xaBeWasmPushAlu(ins, op64, op32, fx, mc, xaBeWasmSlotPre(sk, fx, acc))
	return alCons(xaBeWasmSetPre(dn, sk, nth(2, r), fx, nth(0, r)), nth(1, r))
}

// Operand valtype used for an integer compare (i32 when an operand is a b1 value).
func xaBeWasmCmpVt(args any, fx any) any {
	a := nth(0, args)
	b := nth(1, args)
	if ((alEq(xaAirVOpTag(a), alSym("var")) && (xaBeWasmLvt(xaAirVOpArg1(a), fx) == 127)) ||
		(alEq(xaAirVOpTag(b), alSym("var")) && (xaBeWasmLvt(xaAirVOpArg1(b), fx) == 127))) {
		return 127
	} else {
		return 126
	}
}

// Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`).
func xaBeWasmCmp(ins any, op64 any, op32 any, fx any, mc any, acc any) any {
	r := xaBeWasmPushCmp(alStr(xaAirInstOp(ins)), xaAirInstArgs(ins), nil, fx, mc, acc)
	dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	return alCons(xaBeWasmSet(dn, 127, fx, alHead(r)), alTail(r))
}

// Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap).
func xaBeWasmShift(ins any, kind any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx)
	dt := xaBeWasmTyname(xaAirVDstType(d))
	r0 := xaBeWasmOp(nth(0, args), 126, nil, fx, mc, xaBeWasmSlotPre(sk, fx, acc))
	zm := xaBeWasmZmask(dt)
	a1 := func() any {
		if (alEqual(kind, "shr") && (!(zm == nil))) {
			return alCons(131, xaObjWasmI64Const(zm, alHead(r0)))
		} else if (alEqual(kind, "sar") && (!(zm == nil))) {
			return xaBeWasmWrap(dt, alHead(r0))
		} else {
			return alHead(r0)
		}
	}()
	r1 := xaBeWasmOp(nth(1, args), 126, nil, fx, alTail(r0), a1)
	opc := func() any {
		if alEqual(kind, "shl") {
			return 134
		} else if alEqual(kind, "shr") {
			return 136
		} else {
			return 135
		}
	}()
	return alCons(xaBeWasmSetPre(dn, sk, 126, fx, xaBeWasmWrap(dt, alCons(opc, alHead(r1)))), alTail(r1))
}

// Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths.
func xaBeWasmMulOvf(ins any, fx any, mc any, acc any) any {
	return xaBeWasmMulOvfFast(ins, fx, mc, acc)
}

// Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths.
func xaBeWasmOvf(ins any, kind any, fx any, mc any, acc any) any {
	return xaBeWasmOvfFast(ins, kind, fx, mc, acc)
}

// Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs.
func xaBeWasmDivrem(ins any, kind any, fx any, mc any, acc any) any {
	return xaBeWasmDivremDiet(ins, kind, fx, mc, acc)
}

// Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures).
func xaBeWasmDivremFallback(ins any, kind any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	dt := xaBeWasmTyname(xaAirVDstType(d))
	zm := xaBeWasmZmask(dt)
	unsigned := (alEqual(kind, "udiv") || alEqual(kind, "urem"))
	ta := alGet(fx, "ta")
	tb := alGet(fx, "tb")
	r0 := xaBeWasmOp(nth(0, args), 126, nil, fx, mc, acc)
	a0 := xaObjWasmLocalSet(ta, xaBeWasmDivremNorm(unsigned, dt, zm, alHead(r0)))
	r1 := xaBeWasmOp(nth(1, args), 126, nil, fx, alTail(r0), a0)
	a1 := xaObjWasmLocalSet(tb, xaBeWasmDivremNorm(unsigned, dt, zm, alHead(r1)))
	a2 := xaBeWasmAsm(
		a1,
		lget(tb),
		op(80),
		if_(64),
		call(nth(0, xaBeWasmFnInfo("rt_div_zero", mc))),
		unreach(),
		end(),
	)
	a3 := xaBeWasmStrCase(
		kind,
		"udiv"(xaBeWasmAsm(a2, lget(ta), lget(tb), op(128))),
		"urem"(xaBeWasmAsm(a2, lget(ta), lget(tb), op(130))),
		else_(
			xaBeWasmAsm(
				a2,
				lget(tb),
				i64(-1),
				op(81),
				if_(126),
				i64(0),
				lget(ta),
				op(125),
				xaBeWasmSdivM1Fix(kind),
				else_(),
				lget(ta),
				lget(tb),
				op(func() any { if alEqual(kind, "sdiv") { return 127 }; return 129 }()),
				end(),
			),
		),
	)
	return alCons(xaBeWasmSet(xaAirVDstName(d), 126, fx, xaBeWasmWrap(dt, a3)), alTail(r1))
}

// For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN).
func xaBeWasmSdivM1Fix(kind any, acc any) any {
	if alEqual(kind, "srem") {
		return xaObjWasmI64Const(0, xaObjWasmDrop(acc))
	} else {
		return acc
	}
}

// Lower a float binary op on f64 or f32 by destination type.
func xaBeWasmFbin(ins any, o64 any, o32 any, fx any, mc any, acc any) any {
	d := alHead(xaAirInstDsts(ins))
	f32p := alEqual(xaBeWasmTyname(xaAirVDstType(d)), "f32")
	vt := func() any { if alTruthy(f32p) { return 125 }; return 124 }()
	r := xaBeWasmOp2(xaAirInstArgs(ins), vt, fx, mc, acc)
	return alCons(xaBeWasmSet(
		xaAirVDstName(d),
		vt,
		fx,
		alCons(func() any { if alTruthy(f32p) { return o32 }; return o64 }(), alHead(r)),
	), alTail(r))
}

// Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
// ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
// the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
func xaBeWasmFminmax(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	tf := alGet(fx, "tf")
	tf2 := alGet(fx, "tf2")
	r0 := xaBeWasmOp(nth(0, args), 124, nil, fx, mc, acc)
	a0 := xaObjWasmLocalSet(tf, alHead(r0))
	r1 := xaBeWasmOp(nth(1, args), 124, nil, fx, alTail(r0), a0)
	a1 := xaObjWasmLocalSet(tf2, alHead(r1))
	ab := xaObjWasmLocalGet(tf2, xaObjWasmLocalGet(tf, a1))
	cmp := alCons(func() any { if alEqual(alStr(xaAirInstOp(ins)), "l.fmin") { return 99 }; return 100 }(), xaObjWasmLocalGet(tf2, xaObjWasmLocalGet(tf, ab)))
	return alCons(xaBeWasmSet(xaAirVDstName(d), 124, fx, xaObjWasmSelect(cmp)), alTail(r1))
}

// Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`).
func xaBeWasmFcmp(ins any, fx any, mc any, acc any) any {
	return xaBeWasmFcmpDiet(ins, fx, mc, acc)
}

// AIR type name of an operand (vars from the value table, immediates by tag).
func xaBeWasmOpty(op any, fx any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeWasmVty(xaAirVOpArg1(op), alGet(fx, "valtbl"))
	} else {
		return xaBeWasmTyname(xaAirVOpType(op, nil))
	}
}

// Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination.
func xaBeWasmMove(ins any, fx any, mc any, acc any) any {
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx)
	vt := xaBeWasmLvt(dn, fx)
	r := xaBeWasmOp(alHead(xaAirInstArgs(ins)), vt, nil, fx, mc, xaBeWasmSlotPre(sk, fx, acc))
	return alCons(xaBeWasmSetPre(dn, sk, vt, fx, alHead(r)), alTail(r))
}

// Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil.
func xaBeWasmLd64OffStub(k any) any {
	if (k == 0) {
		return "__wasm_ld64"
	} else if (k == -5) {
		return "__wasm_ld64_m5"
	} else if (k == 3) {
		return "__wasm_ld64_3"
	} else if (k == 6) {
		return "__wasm_ld64_6"
	} else if (k == 7) {
		return "__wasm_ld64_7"
	} else if (k == 8) {
		return "__wasm_ld64_8"
	} else if (k == 11) {
		return "__wasm_ld64_11"
	} else if (k == 14) {
		return "__wasm_ld64_14"
	} else if (k == 15) {
		return "__wasm_ld64_15"
	} else if (k == 16) {
		return "__wasm_ld64_16"
	} else if (k == 19) {
		return "__wasm_ld64_19"
	} else if (k == 24) {
		return "__wasm_ld64_24"
	} else if (k == 27) {
		return "__wasm_ld64_27"
	} else {
		return nil
	}
}

// Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil.
func xaBeWasmSt64OffStub(k any) any {
	if (k == 0) {
		return "__wasm_st64"
	} else if (k == 8) {
		return "__wasm_st64_8"
	} else if (k == 16) {
		return "__wasm_st64_16"
	} else if (k == 24) {
		return "__wasm_st64_24"
	} else if (k == 32) {
		return "__wasm_st64_32"
	} else {
		return nil
	}
}

// Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers.
func xaBeWasmEmitLoad(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx)
	a0 := xaBeWasmSlotPre(sk, fx, acc)
	mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
	off := func() any { if pairp(alTail(rest)) { return nth(1, rest) }; return []any{alSym("imm-i"), 0} }()
	ldInfo := xaBeWasmFnInfo("__wasm_ld64_o", mc)
	ld8Info := xaBeWasmFnInfo("__wasm_ld8_o", mc)
	chkP := (!(xaBeWasmFnInfo("__wasm_chk8", mc) == nil))
	if ((!(ldInfo == nil)) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8)) {
		spec := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaBeWasmLd64OffStub(xaAirVOpArg1(off)) }; return nil }()
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, a0)
		if (!(spec == nil)) {
			return alCons(xaBeWasmSetPre(dn, sk, 126, fx, xaObjWasmCall(xaBeWasmFidx(spec, alTail(r0)), alHead(r0))), alTail(r0))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaBeWasmSetPre(dn, sk, 126, fx, xaObjWasmCall(nth(0, ldInfo), alHead(r1))), alTail(r1))
		}
	} else if ((!(ld8Info == nil)) && alEqual(mty, "i8")) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, a0)
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			return alCons(xaBeWasmSetPre(
				dn,
				sk,
				126,
				fx,
				xaObjWasmCall(xaBeWasmFidx("__wasm_ld8", alTail(r0)), alHead(r0)),
			), alTail(r0))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaBeWasmSetPre(dn, sk, 126, fx, xaObjWasmCall(nth(0, ld8Info), alHead(r1))), alTail(r1))
		}
	} else if ((!(xaBeWasmFnInfo("__wasm_ld32_o", mc) == nil)) && alEqual(mty, "i32")) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, a0)
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			return alCons(xaBeWasmSetPre(
				dn,
				sk,
				126,
				fx,
				xaObjWasmCall(xaBeWasmFidx("__wasm_ld32", alTail(r0)), alHead(r0)),
			), alTail(r0))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaBeWasmSetPre(
				dn,
				sk,
				126,
				fx,
				xaObjWasmCall(xaBeWasmFidx("__wasm_ld32_o", alTail(r1)), alHead(r1)),
			), alTail(r1))
		}
	} else if alTruthy(chkP) {
		r := xaBeWasmAddr(nth(0, rest), off, xaBeWasmMemWidth(mty), fx, mc, a0)
		return alCons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, alHead(r))), alTail(r))
	} else {
		r := xaBeWasmAddrB(nth(0, rest), off, xaBeWasmMemWidth(mty), fx, mc, a0)
		return alCons(xaBeWasmSetPre(
			dn,
			sk,
			xaBeWasmMemVt(mty),
			fx,
			xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), alHead(r)),
		), alTail(r))
	}
}

// Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers.
func xaBeWasmEmitStore(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	off := nth(1, rest)
	vop := nth(2, rest)
	mty := func() any { if (ty == nil) { return xaBeWasmOpty(vop, fx) }; return ty }()
	stInfo := xaBeWasmFnInfo("__wasm_st64_o", mc)
	st8Info := xaBeWasmFnInfo("__wasm_st8_o", mc)
	chkP := (!(xaBeWasmFnInfo("__wasm_chk8", mc) == nil))
	if ((!(stInfo == nil)) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8)) {
		spec := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaBeWasmSt64OffStub(xaAirVOpArg1(off)) }; return nil }()
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, acc)
		if (!(spec == nil)) {
			r1 := xaBeWasmOp(vop, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaObjWasmCall(xaBeWasmFidx(spec, alTail(r1)), alHead(r1)), alTail(r1))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			r2 := xaBeWasmOp(vop, 126, nil, fx, alTail(r1), alHead(r1))
			return alCons(xaObjWasmCall(nth(0, stInfo), alHead(r2)), alTail(r2))
		}
	} else if ((!(st8Info == nil)) && alEqual(mty, "i8")) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, acc)
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			r1 := xaBeWasmOp(vop, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaObjWasmCall(xaBeWasmFidx("__wasm_st8", alTail(r1)), alHead(r1)), alTail(r1))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			r2 := xaBeWasmOp(vop, 126, nil, fx, alTail(r1), alHead(r1))
			return alCons(xaObjWasmCall(nth(0, st8Info), alHead(r2)), alTail(r2))
		}
	} else if ((!(xaBeWasmFnInfo("__wasm_st32_o", mc) == nil)) && alEqual(mty, "i32")) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, acc)
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			r1 := xaBeWasmOp(vop, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(xaObjWasmCall(xaBeWasmFidx("__wasm_st32", alTail(r1)), alHead(r1)), alTail(r1))
		} else {
			r1 := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			r2 := xaBeWasmOp(vop, 126, nil, fx, alTail(r1), alHead(r1))
			return alCons(xaObjWasmCall(xaBeWasmFidx("__wasm_st32_o", alTail(r2)), alHead(r2)), alTail(r2))
		}
	} else if alTruthy(chkP) {
		r0 := xaBeWasmAddr(nth(0, rest), off, xaBeWasmMemWidth(mty), fx, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTy(mty, alHead(r1)), alTail(r1))
	} else {
		r0 := xaBeWasmAddrB(nth(0, rest), off, xaBeWasmMemWidth(mty), fx, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), alHead(r1)), alTail(r1))
	}
}

// Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available).
func xaBeWasmEmitLoadx(ins any, fx any, mc any, acc any) any {
	return xaBeWasmEmitLoadxDiet(ins, fx, mc, acc)
}

// Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available).
func xaBeWasmEmitStorex(ins any, fx any, mc any, acc any) any {
	return xaBeWasmEmitStorexDiet(ins, fx, mc, acc)
}

// Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers).
func xaBeWasmEmitStoreWb(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	obj := nth(0, args)
	off := nth(1, args)
	v := nth(2, args)
	r0 := xaBeWasmOp(obj, 126, nil, fx, mc, acc)
	r1 := func() any {
		if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
			return r0
		} else {
			ro := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
			return alCons(alCons(124, alHead(ro)), alTail(ro))
		}
	}()
	r2 := xaBeWasmOp(v, 126, nil, fx, alTail(r1), alHead(r1))
	return alCons(xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_rem_slot", alTail(r2))), alHead(r2)), alTail(r2))
}

// Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic).
func xaBeWasmTcAddr(sname any, idx any, fx any, mc any, acc any) any {
	sinfo := xaAirTcSlotInfo(sname)
	_ = func() any { if (sinfo == nil) { return func() any { panic(alCat("unsupported on wasm32: unknown TC slot ", alStr(sname))) }() }; return true }()
	off := (xaBeWasmTcBase() + nth(0, sinfo))
	if (idx == nil) {
		return alCons(xaObjWasmI32Const(off, acc), mc)
	} else if alEq(xaAirVOpTag(idx), alSym("imm-i")) {
		return alCons(xaObjWasmI32Const((off + (8 * xaAirVOpArg1(idx))), acc), mc)
	} else {
		r := xaBeWasmOp(idx, 126, nil, fx, mc, xaObjWasmI64Const(off, acc))
		return alCons(xaBeWasmChkAddr(8, fx, alTail(r), alCons(124, alCons(134, xaObjWasmI64Const(3, alHead(r))))), alTail(r))
	}
}

// Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0).
func xaBeWasmEmitTcLoad(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rem := func() any { if (ty == nil) { return args }; return alTail(args) }()
	d := alHead(xaAirInstDsts(ins))
	sn := xaAirVTcSlotName(alHead(rem))
	hasIdx := pairp(alTail(rem))
	mty := func() any { if alTruthy(xaAirVFloatTypeP(xaAirVDstType(d))) { return "f64" }; return "i64" }()
	if ((!alTruthy(hasIdx)) && alEqual(sn, "base")) {
		return alCons(xaBeWasmSet(xaAirVDstName(d), 126, fx, xaObjWasmI64Const(xaBeWasmTcBase(), acc)), mc)
	} else if ((!alTruthy(hasIdx)) && alEqual(sn, "sandbox")) {
		return alCons(xaBeWasmSet(xaAirVDstName(d), 126, fx, xaObjWasmI64Const(0, acc)), mc)
	} else {
		r := xaBeWasmTcAddr(
			sn,
			func() any { if alTruthy(hasIdx) { return nth(1, rem) }; return nil }(),
			fx,
			mc,
			acc,
		)
		return alCons(xaBeWasmSet(xaAirVDstName(d), xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, alHead(r))), alTail(r))
	}
}

// Lower l.tc.store: [(type T)] slot [idx] value.
func xaBeWasmEmitTcStore(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rem := func() any { if (ty == nil) { return args }; return alTail(args) }()
	n := xaListLen(rem)
	mty0 := func() any { if (ty == nil) { return "i64" }; return ty }()
	mty := func() any { if alEqual(mty0, "f64") { return "f64" }; return "i64" }()
	r0 := xaBeWasmTcAddr(
		xaAirVTcSlotName(alHead(rem)),
		func() any { if (n == 3) { return nth(1, rem) }; return nil }(),
		fx,
		mc,
		acc,
	)
	r1 := xaBeWasmOp(nth(alWrap((n - 1)), rem), xaBeWasmMemVt(mty), nil, fx, alTail(r0), alHead(r0))
	return alCons(xaBeWasmStoreTy(mty, alHead(r1)), alTail(r1))
}

// Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present.
func xaBeWasmEmitMemBulk(ins any, copyP any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	sinfo := xaBeWasmFnInfo(
		func() any { if alTruthy(copyP) { return "__wasm_memcpy" }; return "__wasm_memset" }(),
		mc,
	)
	if (!(sinfo == nil)) {
		r0 := xaBeWasmOp(nth(0, args), 126, nil, fx, mc, acc)
		r1 := xaBeWasmOp(
			nth(1, args),
			func() any { if alTruthy(copyP) { return 126 }; return 127 }(),
			nil,
			fx,
			alTail(r0),
			alHead(r0),
		)
		r2 := xaBeWasmOp(nth(2, args), 126, nil, fx, alTail(r1), alHead(r1))
		return alCons(xaObjWasmCall(nth(0, sinfo), alHead(r2)), alTail(r2))
	} else {
		tc := alGet(fx, "tc")
		r0 := xaBeWasmOp(nth(2, args), 126, nil, fx, mc, acc)
		a0 := xaBeWasmAsm(
			alHead(r0),
			ltee(tc),
			i64(0),
			op(85),
			if_(64),
			lget(tc),
			gget(xaBeWasmGMemlim()),
			op(86),
			xaBeWasmOobBr(),
		)
		r1 := xaBeWasmOp(nth(0, args), 126, nil, fx, alTail(r0), a0)
		a1 := xaBeWasmChkRange(
			tc,
			fx,
			alTail(r1),
			xaBeWasmChkAddr(1, fx, alTail(r1), xaObjWasmLocalTee(alGet(fx, "ta"), alHead(r1))),
		)
		r2 := func() any {
			if alTruthy(copyP) {
				r := xaBeWasmOp(nth(1, args), 126, nil, fx, alTail(r1), a1)
				return alCons(xaBeWasmChkRange(
					tc,
					fx,
					alTail(r),
					xaBeWasmChkAddr(1, fx, alTail(r), xaObjWasmLocalTee(alGet(fx, "ta"), alHead(r))),
				), alTail(r))
			} else {
				return xaBeWasmOp(nth(1, args), 127, nil, fx, alTail(r1), a1)
			}
		}()
		a3 := xaBeWasmAsm(alHead(r2), lget(tc), op(167))
		a4 := func() any { if alTruthy(copyP) { return xaObjWasmMemoryCopy(a3) }; return xaObjWasmMemoryFill(a3) }()
		return alCons(xaObjWasmEnd(a4), alTail(r2))
	}
}

// Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded).
func xaBeWasmEmitAtomic(ins any, kind any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rem := func() any { if (ty == nil) { return args }; return alTail(args) }()
	dsts := xaAirInstDsts(ins)
	mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(alHead(dsts))) }; return ty }()
	mvt := xaBeWasmMemVt(mty)
	ta := alGet(fx, "ta")
	ti := alGet(fx, "ti")
	tb := alGet(fx, "tb")
	r0 := xaBeWasmAddr(nth(0, rem), nth(1, rem), xaBeWasmMemWidth(mty), fx, mc, acc)
	a0 := xaObjWasmLocalSet(ti, alHead(r0))
	oldA := xaBeWasmLoadTy(mty, xaObjWasmLocalGet(ti, a0))
	a1 := xaObjWasmLocalSet(tb, xaBeWasmConv(mvt, 126, oldA))
	if alEqual(kind, "cas") {
		r1 := xaBeWasmOp(nth(2, rem), 126, nil, fx, alTail(r0), xaObjWasmLocalGet(tb, a1))
		a2 := func() any {
			__th_1 := xaBeWasmWrap(mty, alHead(r1))
			__th_2 := xaObjWasmOp(81, __th_1)
			__th_3 := xaObjWasmLocalTee(alGet(fx, "ti2"), __th_2)
			__th_4 := xaObjWasmIf(64, __th_3)
			return xaObjWasmLocalGet(ti, __th_4)
		}()
		r2 := xaBeWasmOp(nth(3, rem), mvt, nil, fx, alTail(r1), a2)
		a3 := func() any {
			__th_1 := alHead(r2)
			__th_2 := xaBeWasmStoreTy(mty, __th_1)
			return xaObjWasmEnd(__th_2)
		}()
		a4 := func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, xaObjWasmLocalGet(tb, a3)) }; return a3 }()
		a5 := func() any { if (xaListLen(dsts) >= 2) { return xaBeWasmSet(xaAirVDstName(nth(1, dsts)), 127, fx, xaObjWasmLocalGet(alGet(fx, "ti2"), a4)) }; return a4 }()
		return alCons(a5, alTail(r2))
	} else {
		a2 := xaObjWasmLocalGet(ti, a1)
		r1 := xaBeWasmOp(
			nth(2, rem),
			126,
			nil,
			fx,
			alTail(r0),
			func() any { if alEqual(kind, "xadd") { return xaObjWasmLocalGet(tb, a2) }; return a2 }(),
		)
		a3 := func() any { if alEqual(kind, "xadd") { return alCons(124, alHead(r1)) }; return alHead(r1) }()
		a4 := xaBeWasmStoreTy(mty, xaBeWasmConv(126, mvt, a3))
		a5 := func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, xaObjWasmLocalGet(tb, a4)) }; return a4 }()
		return alCons(a5, alTail(r1))
	}
}

// Syscall names emulated by `rt_wasm_sys_<name>` routines.
func xaBeWasmSysRoutineP(nm any) any {
	return (alEqual(nm, "mmap") ||
		alEqual(nm, "munmap") ||
		alEqual(nm, "write") ||
		alEqual(nm, "read") ||
		alEqual(nm, "exit_group") ||
		alEqual(nm, "exit") ||
		alEqual(nm, "clock_gettime"))
}

// Model the few portable runtime probes with defined single-instance behavior.
func xaBeWasmSysConst(nm any) any {
	return xaBeWasmStrCase(
		nm,
		"futex"(
			"sched_yield",
			"nanosleep",
			"madvise",
			"mprotect",
			"rt_sigaction",
			"rt_sigprocmask",
			"sigaltstack",
			"close",
			"fsync",
			"membarrier",
			"set_robust_list",
			"munlock",
			"mlock",
			"getuid",
			"geteuid",
			"getgid",
			"getegid",
		)(0),
		("getpid"("gettid", "getppid"))(1),
		else_(nil),
	)
}

// Format a user-facing diagnostic for an unsupported syscall on wasm32.
func xaBeWasmUnsupSysMsg(nm any, wasi any) any {
	if (alEqual(nm, "openat") ||
		alEqual(nm, "open") ||
		alEqual(nm, "statx") ||
		alEqual(nm, "newfstatat") ||
		alEqual(nm, "fstat") ||
		alEqual(nm, "stat") ||
		alEqual(nm, "lstat") ||
		alEqual(nm, "unlinkat") ||
		alEqual(nm, "unlink") ||
		alEqual(nm, "mkdirat") ||
		alEqual(nm, "mkdir") ||
		alEqual(nm, "renameat") ||
		alEqual(nm, "rename") ||
		alEqual(nm, "getdents64") ||
		alEqual(nm, "readlinkat") ||
		alEqual(nm, "getcwd") ||
		alEqual(nm, "ftruncate") ||
		alEqual(nm, "fallocate") ||
		alEqual(nm, "lseek")) {
		return alCat("unsupported on ", func() any { if alTruthy(wasi) { return "wasm32-wasi" }; return "wasm32" }(), ": filesystem access (", func() any {
			if alEqual(nm, "openat") {
				return "open"
			} else if alEqual(nm, "statx") {
				return "stat"
			} else {
				return nm
			}
		}(), ")")
	} else {
		return alCat("unsupported on wasm32: syscall ", nm)
	}
}

// Lower a supported syscall to emulation or a documented probe result.
func xaBeWasmEmitSys(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	nm := stringDowncase(alStr(xaAirVOpArg1(alHead(args))))
	dsts := xaAirInstDsts(ins)
	rnm := alCat("rt_wasm_sys_", nm)
	if (alTruthy(xaBeWasmSysRoutineP(nm)) && (!(xaBeWasmFnInfo(rnm, mc) == nil))) {
		info := xaBeWasmFnInfo(rnm, mc)
		np := xaListLen(nth(1, info))
		cargs := xaBeWasmTakePad(alTail(args), np, nil)
		r := xaBeWasmOps(cargs, xaBeWasmInfoPvts(info), fx, mc, acc)
		a1 := xaObjWasmCall(nth(0, info), alHead(r))
		return alCons(func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, a1) }; return xaObjWasmDrop(a1) }(), alTail(r))
	} else {
		v := xaBeWasmSysConst(nm)
		if (v == nil) {
			panic(xaBeWasmUnsupSysMsg(nm, alGet(mc, "wasi")))
		} else {
			return alCons(func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, xaObjWasmI64Const(v, acc)) }; return acc }(), mc)
		}
	}
}

// Take exactly n operands, padding with (imm-i 0).
func xaBeWasmTakePad(xs any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else if (xs == nil) {
		return xaBeWasmTakePad(nil, alWrap((n - 1)), alCons([]any{alSym("imm-i"), 0}, acc))
	} else {
		return xaBeWasmTakePad(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub).
func xaBeWasmScrub(live any, fx any, acc any) any {
	return xaBeWasmScrubLoop(
		0,
		alGet(fx, "N"),
		xaBeWasmSetAddList(xaBeWasmSlotIds(live, fx, nil), map[any]any{}),
		fx,
		acc,
	)
}

// Map live names to their slot indices.
func xaBeWasmSlotIds(names any, fx any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaBeWasmSlotIds(alTail(names), fx, alCons(alGet(alGet(fx, "slots"), alHead(names)), acc))
	}
}

// Scrub loop over slot indices.
func xaBeWasmScrubLoop(k any, n any, keep any, fx any, acc any) any {
	if (k >= n) {
		return acc
	} else {
		return xaBeWasmScrubLoop(
			alWrap((k + 1)),
			n,
			keep,
			fx,
			func() any {
				if (!(alGet(keep, k) == nil)) {
					return acc
				} else {
					__th_1 := acc
					__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
					__th_3 := xaObjWasmI64Const(7, __th_2)
					return xaObjWasmMem(55, 3, alWrap((8 * k)), __th_3)
				}
			}(),
		)
	}
}

// Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values).
func xaBeWasmEmitArenaExit(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	xs := xaBeWasmAcross(bi, ii, fx)
	a0 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
	if (xaListLen(dsts) <= 1) {
		r := func() any { if pairp(args) { return xaBeWasmOp(alHead(args), 126, nil, fx, mc, a0) }; return alCons(xaObjWasmI64Const(7, a0), mc) }()
		a1 := func() any {
			__th_1 := alHead(r)
			__th_2 := xaObjWasmLocalSet(alGet(fx, "ta"), __th_1)
			__th_3 := xaBeWasmScrub(xs, fx, __th_2)
			__th_4 := xaObjWasmLocalGet(alGet(fx, "ta"), __th_3)
			return xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_arena_exit", mc)), __th_4)
		}()
		a2 := func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, a1) }; return xaObjWasmDrop(a1) }()
		return alCons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), alTail(r))
	} else {
		r := xaBeWasmStage(args, 0, fx, mc, a0)
		keep := xaBeWasmScrubKeepStage(xs, xaListLen(args), fx)
		a1 := func() any {
			__th_1 := alHead(r)
			__th_2 := xaBeWasmScrubLoop(0, alGet(fx, "N"), keep, fx, __th_1)
			return xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_arena_exit_mv", mc)), __th_2)
		}()
		a2 := xaBeWasmClearStage(xaListLen(args), fx, xaBeWasmUnstage(dsts, 0, fx, a1))
		return alCons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), alTail(r))
	}
}

// Keep-set for multi-value arena exit: live slots plus the staged result slots.
func xaBeWasmScrubKeepStage(live any, n any, fx any) any {
	return xaBeWasmKeepRange(
		alGet(fx, "K"),
		n,
		xaBeWasmSetAddList(xaBeWasmSlotIds(live, fx, nil), map[any]any{}),
	)
}

// Add slot indices base..base+n-1 to a keep set.
func xaBeWasmKeepRange(base any, n any, m any) any {
	if (n <= 0) {
		return m
	} else {
		return xaBeWasmKeepRange(alWrap((base + 1)), alWrap((n - 1)), alPut(m, base, true))
	}
}

// Move staged stage-slot values back into destinations.
func xaBeWasmUnstage(dsts any, j any, fx any, acc any) any {
	if (dsts == nil) {
		return acc
	} else {
		return xaBeWasmUnstage(
			alTail(dsts),
			alWrap((j + 1)),
			fx,
			xaBeWasmSet(
				xaAirVDstName(alHead(dsts)),
				126,
				fx,
				func() any {
					__th_1 := acc
					__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
					return xaObjWasmMem(41, 3, alWrap((8 * alWrap((alGet(fx, "K") + j)))), __th_2)
				}(),
			),
		)
	}
}

// Lower conversion/bit ops with a single operand.
func xaBeWasmEmitUnary(ins any, op any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	src := func() any { if (ty == nil) { return alHead(args) }; return nth(1, args) }()
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	dt := xaBeWasmTyname(xaAirVDstType(d))
	sty := xaBeWasmOpty(src, fx)
	return xaBeWasmStrCase(
		op,
		"l.zext"(
			func() any {
				if alEqual(sty, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 126, fx, alCons(173, alHead(r))), alTail(r))
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					zm := xaBeWasmZmask(sty)
					return alCons(xaBeWasmSet(
						dn,
						126,
						fx,
						func() any {
							if (zm == nil) {
								return alHead(r)
							} else if (zm == 4294967295) {
								return alCons(173, alCons(167, alHead(r)))
							} else {
								return alCons(131, xaObjWasmI64Const(zm, alHead(r)))
							}
						}(),
					), alTail(r))
				}
			}(),
		),
		"l.sext"(
			func() any {
				if alEqual(sty, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, xaObjWasmI64Const(0, acc))
					return alCons(xaBeWasmSet(dn, 126, fx, alCons(125, alCons(173, alHead(r)))), alTail(r))
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 126, fx, xaBeWasmWrap(dt, xaBeWasmWrap(sty, alHead(r)))), alTail(r))
				}
			}(),
		),
		"l.trunc"(
			func() any {
				if alEqual(dt, "b1") {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 127, fx, alCons(113, xaObjWasmI32Const(1, alCons(167, alHead(r))))), alTail(r))
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 126, fx, xaBeWasmWrap(dt, alHead(r))), alTail(r))
				}
			}(),
		),
		"l.bitcast"(
			func() any {
				svt := xaBeWasmVt(sty)
				dvt := xaBeWasmVt(dt)
				if (alEq(xaAirVOpTag(src), alSym("imm-i")) && (dvt == 124)) {
					return alCons(xaBeWasmSet(dn, 124, fx, xaObjWasmF64ConstBits(xaAirVOpArg1(src), acc)), mc)
				} else if (alEq(xaAirVOpTag(src), alSym("imm-i")) && (dvt == 125)) {
					return alCons(xaBeWasmSet(dn, 125, fx, xaObjWasmF32ConstBits(xaAirVOpArg1(src), acc)), mc)
				} else {
					r := xaBeWasmOp(src, svt, nil, fx, mc, acc)
					a1 := func() any {
						if ((svt == 125) && (dvt == 126)) {
							return alCons(172, alCons(188, alHead(r)))
						} else if ((svt == 126) && (dvt == 125)) {
							return alCons(190, alCons(167, alHead(r)))
						} else {
							return xaBeWasmConv(svt, dvt, alHead(r))
						}
					}()
					a2 := func() any { if ((dvt == 126) && alEqual(dt, "i32") && (!(svt == 125))) { return alCons(196, a1) }; return a1 }()
					return alCons(xaBeWasmSet(dn, dvt, fx, a2), alTail(r))
				}
			}(),
		),
		"l.not"(
			func() any {
				if alEqual(dt, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 127, fx, alCons(69, alHead(r))), alTail(r))
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return alCons(xaBeWasmSet(dn, 126, fx, xaBeWasmWrap(dt, alCons(133, xaObjWasmI64Const(-1, alHead(r))))), alTail(r))
				}
			}(),
		),
		"l.neg"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, xaObjWasmI64Const(0, acc))
				return alCons(xaBeWasmSet(dn, 126, fx, xaBeWasmWrap(dt, alCons(125, alHead(r)))), alTail(r))
			}(),
		),
		"l.clz"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return alCons(xaBeWasmSet(dn, 126, fx, alCons(121, alHead(r))), alTail(r))
			}(),
		),
		"l.ctz"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return alCons(xaBeWasmSet(dn, 126, fx, alCons(122, alHead(r))), alTail(r))
			}(),
		),
		"l.popcnt"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				zm := xaBeWasmZmask(dt)
				a1 := func() any { if (zm == nil) { return alHead(r) }; return alCons(131, xaObjWasmI64Const(zm, alHead(r))) }()
				return alCons(xaBeWasmSet(dn, 126, fx, alCons(123, a1)), alTail(r))
			}(),
		),
		"l.bswap"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				a1 := xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_wasm_bswap64", mc)), alHead(r))
				a2 := xaBeWasmStrCase(
					dt,
					"i8"(alCons(194, alHead(r))),
					"i16"(alCons(195, alCons(135, xaObjWasmI64Const(48, a1)))),
					"i32"(alCons(196, alCons(135, xaObjWasmI64Const(32, a1)))),
					else_(a1),
				)
				return alCons(xaBeWasmSet(dn, 126, fx, a2), alTail(r))
			}(),
		),
		"l.fsqrt"(
			func() any {
				f32p := alEqual(dt, "f32")
				r := xaBeWasmOp(src, func() any { if alTruthy(f32p) { return 125 }; return 124 }(), nil, fx, mc, acc)
				return alCons(xaBeWasmSet(
					dn,
					func() any { if alTruthy(f32p) { return 125 }; return 124 }(),
					fx,
					alCons(func() any { if alTruthy(f32p) { return 145 }; return 159 }(), alHead(r)),
				), alTail(r))
			}(),
		),
		("l.ffloor"("l.fceil", "l.ftrunc"))(
			func() any {
				r := xaBeWasmOp(src, 124, nil, fx, mc, acc)
				wop := func() any {
					if alEqual(op, "l.fceil") {
						return 155
					} else if alEqual(op, "l.ffloor") {
						return 156
					} else {
						return 157
					}
				}()
				return alCons(xaBeWasmSet(dn, 124, fx, alCons(wop, alHead(r))), alTail(r))
			}(),
		),
		"l.cvt.i64.f64"(
			func() any {
				sinfo := xaBeWasmFnInfo("__wasm_f64_to_i64", mc)
				r := xaBeWasmOp(src, 124, nil, fx, mc, acc)
				if (!(sinfo == nil)) {
					return alCons(xaBeWasmSet(dn, 126, fx, xaObjWasmCall(nth(0, sinfo), alHead(r))), alTail(r))
				} else {
					tf := alGet(fx, "tf")
					a1 := xaBeWasmAsm(
						alHead(r),
						ltee(tf),
						lget(tf),
						op(97),
						lget(tf),
						f64b(-4332462841530417152),
						op(102),
						op(113),
						lget(tf),
						f64b(4890909195324358656),
						op(99),
						op(113),
						if_(126),
						lget(tf),
						op(176),
						else_(),
						i64(-9223372036854775808),
						end(),
					)
					return alCons(xaBeWasmSet(dn, 126, fx, a1), alTail(r))
				}
			}(),
		),
		"l.cvt.f64.i64"(
			func() any {
				f32p := alEqual(dt, "f32")
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return alCons(xaBeWasmSet(
					dn,
					func() any { if alTruthy(f32p) { return 125 }; return 124 }(),
					fx,
					alCons(func() any { if alTruthy(f32p) { return 180 }; return 185 }(), alHead(r)),
				), alTail(r))
			}(),
		),
		"l.cvt.f32.f64"(
			func() any {
				r := xaBeWasmOp(src, 124, nil, fx, mc, acc)
				return alCons(xaBeWasmSet(dn, 125, fx, alCons(182, alHead(r))), alTail(r))
			}(),
		),
		"l.cvt.f64.f32"(
			func() any {
				r := xaBeWasmOp(src, 125, nil, fx, mc, acc)
				return alCons(xaBeWasmSet(dn, 124, fx, alCons(187, alHead(r))), alTail(r))
			}(),
		),
		else_(func() any { panic(alCat("unsupported on wasm32: ", op)) }()),
	)
}

// Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise).
func xaBeWasmEmitRotr32(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	r0 := xaBeWasmOp(nth(0, args), 127, nil, fx, mc, acc)
	r1 := xaBeWasmOp(nth(1, args), 127, nil, fx, alTail(r0), alHead(r0))
	a2 := alCons(func() any { if alEqual(xaBeWasmTyname(xaAirVDstType(d)), "i32") { return 172 }; return 173 }(), alCons(120, alHead(r1)))
	return alCons(xaBeWasmSet(xaAirVDstName(d), 126, fx, a2), alTail(r1))
}

// Lower l.select c a b with numeric wasm `select`.
func xaBeWasmEmitSelect(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx)
	vt := xaBeWasmLvt(dn, fx)
	r0 := xaBeWasmOp(nth(1, args), vt, nil, fx, mc, xaBeWasmSlotPre(sk, fx, acc))
	r1 := xaBeWasmOp(nth(2, args), vt, nil, fx, alTail(r0), alHead(r0))
	r2 := xaBeWasmOp(nth(0, args), 127, nil, fx, alTail(r1), alHead(r1))
	return alCons(xaBeWasmSetPre(dn, sk, vt, fx, xaObjWasmSelect(alHead(r2))), alTail(r2))
}

// Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address.
func xaBeWasmEmitSymAddr(ins any, fx any, mc any, acc any) any {
	lbl := alStr(xaAirVOpArg1(alHead(xaAirInstArgs(ins))))
	dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	fnm := xaBeWasmCodeLblName(lbl, mc)
	if (fnm == nil) {
		return alCons(xaBeWasmSet(dn, 126, fx, xaBeWasmAddr64(lbl, 0, acc)), mc)
	} else {
		return alCons(xaBeWasmSet(dn, 126, fx, alCons([]any{alSym("tslot"), fnm}, acc)), mc)
	}
}

// Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination.
func xaBeWasmEmitNullaryCall(ins any, nm any, pre any, fx any, mc any, acc any) any {
	a1 := xaObjWasmCall(nth(0, xaBeWasmFnInfo(nm, mc)), xaBeWasmAccAppend(pre, acc))
	dsts := xaAirInstDsts(ins)
	return alCons(func() any { if pairp(dsts) { return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, a1) }; return xaObjWasmDrop(a1) }(), mc)
}

// Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly).
func xaBeWasmLowerInst(ins any, bi any, ii any, fx any, mc any, acc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	d0 := func() any { if pairp(dsts) { return xaAirVDstName(alHead(dsts)) }; return nil }()
	return xaBeWasmStrCase(
		op,
		("h.const"("l.fix.word", "l.tag", "l.addr"))(xaBeWasmEmitSlotOp(ins, op, d0, fx, mc, acc)),
		"l.add"("l.ptr.add")(xaBeWasmAlu(ins, 124, 106, fx, mc, acc)),
		"l.sub"(xaBeWasmAlu(ins, 125, 107, fx, mc, acc)),
		"l.mul"(xaBeWasmAlu(ins, 126, 108, fx, mc, acc)),
		"l.and"(xaBeWasmAlu(ins, 131, 113, fx, mc, acc)),
		"l.or"(xaBeWasmAlu(ins, 132, 114, fx, mc, acc)),
		"l.xor"(xaBeWasmAlu(ins, 133, 115, fx, mc, acc)),
		"l.eq"(xaBeWasmCmp(ins, 81, 70, fx, mc, acc)),
		"l.ne"(xaBeWasmCmp(ins, 82, 71, fx, mc, acc)),
		"l.lt"(xaBeWasmCmp(ins, 83, 72, fx, mc, acc)),
		"l.le"(xaBeWasmCmp(ins, 87, 76, fx, mc, acc)),
		"l.gt"(xaBeWasmCmp(ins, 85, 74, fx, mc, acc)),
		"l.ge"(xaBeWasmCmp(ins, 89, 78, fx, mc, acc)),
		"l.ult"(xaBeWasmCmp(ins, 84, 73, fx, mc, acc)),
		"l.ule"(xaBeWasmCmp(ins, 88, 77, fx, mc, acc)),
		"l.ugt"(xaBeWasmCmp(ins, 86, 75, fx, mc, acc)),
		"l.uge"(xaBeWasmCmp(ins, 90, 79, fx, mc, acc)),
		"l.shl"(xaBeWasmShift(ins, "shl", fx, mc, acc)),
		"l.shr"(xaBeWasmShift(ins, "shr", fx, mc, acc)),
		"l.sar"(xaBeWasmShift(ins, "sar", fx, mc, acc)),
		"l.add.ovf"(xaBeWasmOvf(ins, "add", fx, mc, acc)),
		"l.sub.ovf"(xaBeWasmOvf(ins, "sub", fx, mc, acc)),
		"l.mul.ovf"(xaBeWasmMulOvf(ins, fx, mc, acc)),
		"l.add.c"(xaBeWasmOvf(ins, "addc", fx, mc, acc)),
		"l.sub.c"(xaBeWasmOvf(ins, "subc", fx, mc, acc)),
		"l.sdiv"(xaBeWasmDivrem(ins, "sdiv", fx, mc, acc)),
		"l.udiv"(xaBeWasmDivrem(ins, "udiv", fx, mc, acc)),
		"l.srem"(xaBeWasmDivrem(ins, "srem", fx, mc, acc)),
		"l.urem"(xaBeWasmDivrem(ins, "urem", fx, mc, acc)),
		"l.mulh"("l.umulh")(
			func() any {
				r := xaBeWasmOp2(args, 126, fx, mc, acc)
				return alCons(xaBeWasmSet(
					d0,
					126,
					fx,
					xaObjWasmCall(
						nth(
							0,
							xaBeWasmFnInfo(
								func() any { if alEqual(op, "l.mulh") { return "rt_wasm_mulh" }; return "rt_wasm_umulh" }(),
								mc,
							),
						),
						alHead(r),
					),
				), alTail(r))
			}(),
		),
		"l.select"(xaBeWasmEmitSelect(ins, fx, mc, acc)),
		("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xaBeWasmMove(ins, fx, mc, acc)),
		("l.load"("l.load.imm", "l.load.acq", "l.load.sc"))(xaBeWasmEmitLoadOpt(ins, bi, ii, fx, mc, acc)),
		("l.store"("l.store.rel", "l.store.sc"))(xaBeWasmEmitStoreOpt(ins, bi, ii, fx, mc, acc)),
		"l.loadx"(xaBeWasmEmitLoadxOpt(ins, bi, ii, fx, mc, acc)),
		"l.storex"(xaBeWasmEmitStorexOpt(ins, bi, ii, fx, mc, acc)),
		"l.store.wb"(xaBeWasmEmitStoreWb(ins, fx, mc, acc)),
		"l.alloc"(xaBeWasmEmitAlloc(ins, bi, ii, fx, mc, acc)),
		"l.alloc.fill"(xaBeWasmEmitAllocFill(ins, bi, ii, fx, mc, acc)),
		"l.alloca"(
			func() any {
				off := alGet(alGet(fx, "alloca"), d0)
				return alCons(xaBeWasmSet(
					d0,
					126,
					fx,
					func() any { if (off == 0) { return xaBeWasmAsm(acc, lget(alGet(fx, "tlow")), op(173)) }; return xaBeWasmAsm(acc, lget(alGet(fx, "tlow")), op(173), i64(off), op(124)) }(),
				), mc)
			}(),
		),
		"l.hp.get"(alCons(xaBeWasmSet(d0, 126, fx, xaObjWasmGlobalGet(xaBeWasmGHp(), acc)), mc)),
		"l.hl.get"(alCons(xaBeWasmSet(d0, 126, fx, xaObjWasmGlobalGet(xaBeWasmGHl(), acc)), mc)),
		"l.fp.get"(alCons(xaBeWasmSet(d0, 126, fx, xaObjWasmGlobalGet(xaBeWasmGFp(), acc)), mc)),
		"l.clo.self"(alCons(xaBeWasmSet(d0, 126, fx, xaObjWasmGlobalGet(xaBeWasmGClo(), acc)), mc)),
		"l.hp.set"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, acc)
				return alCons(xaObjWasmGlobalSet(xaBeWasmGHp(), alHead(r)), alTail(r))
			}(),
		),
		"l.hl.set"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, acc)
				return alCons(xaObjWasmGlobalSet(xaBeWasmGHl(), alHead(r)), alTail(r))
			}(),
		),
		"l.sym.addr"(xaBeWasmEmitSymAddr(ins, fx, mc, acc)),
		"l.tc.load"(xaBeWasmEmitTcLoad(ins, fx, mc, acc)),
		"l.tc.store"(xaBeWasmEmitTcStore(ins, fx, mc, acc)),
		"l.memcpy"(xaBeWasmEmitMemBulk(ins, true, fx, mc, acc)),
		"l.memset"(xaBeWasmEmitMemBulk(ins, nil, fx, mc, acc)),
		"l.cas"(xaBeWasmEmitAtomic(ins, "cas", fx, mc, acc)),
		"l.xadd"(xaBeWasmEmitAtomic(ins, "xadd", fx, mc, acc)),
		"l.xchg"(xaBeWasmEmitAtomic(ins, "xchg", fx, mc, acc)),
		"l.fadd"(xaBeWasmFbin(ins, 160, 146, fx, mc, acc)),
		"l.fsub"(xaBeWasmFbin(ins, 161, 147, fx, mc, acc)),
		"l.fmul"(xaBeWasmFbin(ins, 162, 148, fx, mc, acc)),
		"l.fdiv"(xaBeWasmFbin(ins, 163, 149, fx, mc, acc)),
		"l.fma"(xaBeWasmEmitFma(ins, nil, fx, mc, acc)),
		"l.fmsub"(xaBeWasmEmitFma(ins, true, fx, mc, acc)),
		"l.f16.widen"(xaBeWasmEmitF16(ins, true, fx, mc, acc)),
		"l.f16.narrow"(xaBeWasmEmitF16(ins, nil, fx, mc, acc)),
		"l.fcmp"(xaBeWasmFcmp(ins, fx, mc, acc)),
		"l.fmin"("l.fmax")(xaBeWasmFminmax(ins, fx, mc, acc)),
		"l.zext"(
			"l.sext",
			"l.trunc",
			"l.bitcast",
			"l.not",
			"l.neg",
			"l.clz",
			"l.ctz",
			"l.popcnt",
			"l.bswap",
			"l.fsqrt",
			"l.ffloor",
			"l.fceil",
			"l.ftrunc",
			"l.cvt.i64.f64",
			"l.cvt.f64.i64",
			"l.cvt.f32.f64",
			"l.cvt.f64.f32",
		)(xaBeWasmEmitUnary(ins, op, fx, mc, acc)),
		"l.rotr32"(xaBeWasmEmitRotr32(ins, fx, mc, acc)),
		"l.cycles"(xaBeWasmEmitNullaryCall(ins, "rt_wasm_clock_ns", xaObjWasmI64Const(1, nil), fx, mc, acc)),
		"l.cpu.has"(alCons(xaBeWasmSet(d0, 126, fx, xaObjWasmI64Const(0, acc)), mc)),
		"l.fence"(func() any { if alTruthy(xaAirVIoFenceOrd(args, xaAirInstAttrs(ins))) { return func() any { panic("unsupported on wasm32: native hardware I/O fence") }() }; return alCons(acc, mc) }()),
		("l.spin-hint"("l.icache.flush", "v.zeroupper"))(alCons(acc, mc)),
		"l.sys"(xaBeWasmEmitSys(ins, bi, ii, fx, mc, acc)),
		("call"("call.u", "call.rt"))(xaBeWasmEmitCall(ins, bi, ii, fx, mc, acc)),
		"call.clo"("h.mv.call")(xaBeWasmEmitCallClo(ins, bi, ii, fx, mc, acc)),
		"call.ext"("call.ext.raw")(xaBeWasmEmitCallExt(ins, bi, ii, fx, mc, acc)),
		"h.clo.new"(xaBeWasmEmitCloNew(ins, bi, ii, fx, mc, acc)),
		"h.arena.enter"(
			func() any {
				xs := xaBeWasmAcross(bi, ii, fx)
				return alCons(xaBeWasmAsm(
					acc,
					xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx),
					call(nth(0, xaBeWasmFnInfo("rt_arena_enter", mc))),
					xaBeWasmReloadAt(bi, ii, xs, fx),
				), mc)
			}(),
		),
		"h.arena.exit"(xaBeWasmEmitArenaExit(ins, bi, ii, fx, mc, acc)),
		"v.add"(
			"v.sub",
			"v.mul",
			"v.div",
			"v.min",
			"v.max",
			"v.and",
			"v.or",
			"v.xor",
			"v.cmpeq",
			"v.cmpgt",
		)(xaBeWasmEmitVbin(ins, op, fx, mc, acc)),
		"v.sqrt"(xaBeWasmEmitVsqrt(ins, fx, mc, acc)),
		"v.fma"(xaBeWasmEmitVfma(ins, fx, mc, acc)),
		"v.f16.widen"(xaBeWasmEmitVf16(ins, true, fx, mc, acc)),
		"v.f16.narrow"(xaBeWasmEmitVf16(ins, nil, fx, mc, acc)),
		"v.sdot"(xaBeWasmEmitVsdot(ins, fx, mc, acc)),
		"v.pack"("v.packh")(xaBeWasmEmitVpack(ins, fx, mc, acc)),
		"v.broadcast"(xaBeWasmEmitVbcast(ins, fx, mc, acc)),
		"v.extract"(xaBeWasmEmitVextract(ins, fx, mc, acc)),
		"v.movemask"(xaBeWasmEmitVmovemask(ins, fx, mc, acc)),
		"v.widen"(xaBeWasmEmitVwiden(ins, fx, mc, acc)),
		"v.reduce"(xaBeWasmEmitVreduce(ins, fx, mc, acc)),
		"v.load"(xaBeWasmEmitVmem(ins, bi, ii, nil, fx, mc, acc)),
		"v.store"(xaBeWasmEmitVmem(ins, bi, ii, true, fx, mc, acc)),
		else_(func() any { panic(alCat("unsupported on wasm32: AIR-L op ", op)) }()),
	)
}

// Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32).
func xaBeWasmFfiVt(ty any) any {
	s := alStr(ty)
	if (alEqual(s, "i64") || alEqual(s, "u64") || alEqual(s, "int")) {
		return 126
	} else if alEqual(s, "f64") {
		return 124
	} else if alEqual(s, "f32") {
		return 125
	} else {
		return 127
	}
}

// Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
// inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
// on its own shadow frame and arena state even if the host caught a trap of a nested export.
func xaBeWasmEmitCallExt(ins any, bi any, ii any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	sym := alStr(xaAirVOpArg1(alHead(args)))
	imp := alGet(alGet(mc, "imports"), sym)
	if (imp == nil) {
		panic(alCat("unsupported on wasm32: call.ext ", sym, " (only declared extern-c host imports are callable)"))
	} else {
		cargs := alTail(alTail(args))
		pvts := nth(1, imp)
		xs := xaBeWasmAcross(bi, ii, fx)
		a0 := xaBeWasmSpill(xaBeWasmUnsynced(bi, ii, xs, fx), fx, acc)
		r := xaBeWasmExtArgs(cargs, pvts, fx, mc, a0)
		a1 := func() any {
			__th_1 := alHead(r)
			__th_2 := xaBeWasmHostEnter(fx, mc, __th_1)
			__th_3 := xaObjWasmCall(nth(0, imp), __th_2)
			return xaObjWasmCall(xaBeWasmFidx("rt_wasm_host_return", mc), __th_3)
		}()
		rvt := nth(2, imp)
		dsts := xaAirInstDsts(ins)
		a2 := func() any {
			if (dsts == nil) {
				if (rvt == nil) {
					return a1
				} else {
					return xaObjWasmDrop(a1)
				}
			} else if (rvt == nil) {
				return xaBeWasmSet(xaAirVDstName(alHead(dsts)), 126, fx, xaObjWasmI64Const(0, a1))
			} else if (rvt == 127) {
				return xaBeWasmSet(
					xaAirVDstName(alHead(dsts)),
					126,
					fx,
					alCons(func() any { if alTruthy(nth(3, imp)) { return 172 }; return 173 }(), a1),
				)
			} else {
				return xaBeWasmSet(xaAirVDstName(alHead(dsts)), rvt, fx, a1)
			}
		}()
		return alCons(xaBeWasmReloadAt(bi, ii, xs, fx, a2), alTail(r))
	}
}

// Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed).
func xaBeWasmExtArgs(ops any, vts any, fx any, mc any, acc any) any {
	if ((ops == nil) || (vts == nil)) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmOp(
			alHead(ops),
			func() any { if (alHead(vts) == 127) { return 126 }; return alHead(vts) }(),
			nil,
			fx,
			mc,
			acc,
		)
		return xaBeWasmExtArgs(
			alTail(ops),
			alTail(vts),
			fx,
			alTail(r),
			func() any { if (alHead(vts) == 127) { return alCons(167, alHead(r)) }; return alHead(r) }(),
		)
	}
}

// Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
// $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
// stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
// rt_wasm_host_return pops the record once the import returns.
func xaBeWasmHostEnter(fx any, mc any, acc any) any {
	ta := alGet(fx, "ta")
	return xaBeWasmAsm(
		acc,
		gget(xaBeWasmGSsp()),
		i64(xaBeWasmHostRecSize()),
		op(125),
		ltee(ta),
		i64(xaBeWasmShadowSoftMc(mc)),
		op(83),
		trapIf("rt_sb_stack_err", mc),
		lget(ta),
		gset(xaBeWasmGSsp()),
		lget(ta),
		op(167),
		gget(xaBeWasmGImpRec()),
		mem(55, 3, 0),
		lget(ta),
		op(167),
		gget(xaBeWasmGFp()),
		mem(55, 3, 8),
		lget(ta),
		op(167),
		i32(xaBeWasmTcArenaDepth()),
		mem(41, 3, 0),
		mem(55, 3, 16),
		lget(ta),
		op(167),
		i32(xaBeWasmTcFfiTop()),
		mem(41, 3, 0),
		mem(55, 3, 24),
		lget(ta),
		op(167),
		i32(xaBeWasmTcCstrTop()),
		mem(41, 3, 0),
		mem(55, 3, 32),
		lget(ta),
		op(167),
		gget(xaBeWasmGAct()),
		op(173),
		mem(55, 3, 40),
		lget(ta),
		gset(xaBeWasmGImpRec()),
		i32(0),
		gset(xaBeWasmGAct()),
	)
}

// Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks.
func xaBeWasmWslotId(sk any, fx any) any {
	if (sk == nil) {
		return nil
	} else {
		wm := alGet(fx, "wslot-m")
		ilb := alGet(fx, "in-loop-blks")
		bi := alGet(fx, "cur-bi")
		if ((wm == nil) || ((!(ilb == nil)) && (!(bi == nil)) && (!(alGet(ilb, bi) == nil)))) {
			return nil
		} else {
			return alGet(wm, sk)
		}
	}
}

// Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`.
func xaBeWasmLdKBody(off any, nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			i64((off - 4096)),
			op(124),
			ltee(1),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(1),
			op(167),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`.
func xaBeWasmLdOBody(nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			lget(1),
			op(124),
			i64(4096),
			op(125),
			ltee(2),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(2),
			op(167),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`.
func xaBeWasmStKBody(off any, nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			i64((off - 4096)),
			op(124),
			ltee(2),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(2),
			op(167),
			lget(1),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`.
func xaBeWasmStOBody(nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			lget(1),
			op(124),
			i64(4096),
			op(125),
			ltee(3),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(3),
			op(167),
			lget(2),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`.
func xaBeWasmLdxKBody(sh any, off any, nb any, memop any, al any, mc any) any {
	idxA := func() any { if (sh == 0) { return xaBeWasmAsm(nil, lget(0), lget(1), op(124)) }; return xaBeWasmAsm(nil, lget(0), lget(1), i64(sh), op(134), op(124)) }()
	return []any{
		[]any{126},
		xaBeWasmAsm(
			idxA,
			i64((off - 4096)),
			op(124),
			ltee(2),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(2),
			op(167),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`.
func xaBeWasmStxKBody(sh any, off any, nb any, memop any, al any, mc any) any {
	idxA := func() any { if (sh == 0) { return xaBeWasmAsm(nil, lget(0), lget(1), op(124)) }; return xaBeWasmAsm(nil, lget(0), lget(1), i64(sh), op(134), op(124)) }()
	return []any{
		[]any{126},
		xaBeWasmAsm(
			idxA,
			i64((off - 4096)),
			op(124),
			ltee(3),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(3),
			op(167),
			lget(2),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`.
func xaBeWasmLdxOBody(sh any, nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			lget(1),
			i64(sh),
			op(134),
			op(124),
			lget(2),
			op(124),
			i64(4096),
			op(125),
			ltee(3),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(3),
			op(167),
			mem(memop, al, 4096),
		),
	}
}

// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`.
func xaBeWasmStxOBody(sh any, nb any, memop any, al any, mc any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			lget(0),
			lget(1),
			i64(sh),
			op(134),
			op(124),
			lget(2),
			op(124),
			i64(4096),
			op(125),
			ltee(4),
			gget(xaBeWasmGLim(nb)),
			op(86),
			trapIf("rt_wasm_oob_trap", mc),
			lget(4),
			op(167),
			lget(3),
			mem(memop, al, 4096),
		),
	}
}

// Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil.
func xaBeWasmLdxSpecStub(mty any, sk any, ok any, mc any) any {
	if (ok == nil) {
		return nil
	} else if ((sk == 4) && alEqual(mty, "i32") && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_ld32_x4_11", mc)
	} else if ((sk == 8) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8) && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_ld64_x8_11", mc)
	} else if ((sk == 1) && alEqual(mty, "i8") && (ok == 14)) {
		return xaBeWasmFnInfo("__wasm_ld8_x1_14", mc)
	} else if ((sk == 1) && alEqual(mty, "i8") && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_ld8_x1_11", mc)
	} else {
		return nil
	}
}

// Resolve a general indexed load stub info for `(mty, scale)`, or nil.
func xaBeWasmLdxGenStub(mty any, sk any, mc any) any {
	if ((sk == 8) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8)) {
		return xaBeWasmFnInfo("__wasm_ld64_x8", mc)
	} else if ((sk == 4) && alEqual(mty, "i32")) {
		return xaBeWasmFnInfo("__wasm_ld32_x4", mc)
	} else {
		return nil
	}
}

// Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil.
func xaBeWasmStxSpecStub(mty any, sk any, ok any, mc any) any {
	if (ok == nil) {
		return nil
	} else if ((sk == 4) && alEqual(mty, "i32") && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_st32_x4_11", mc)
	} else if ((sk == 8) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8) && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_st64_x8_11", mc)
	} else if ((sk == 1) && alEqual(mty, "i8") && (ok == 11)) {
		return xaBeWasmFnInfo("__wasm_st8_x1_11", mc)
	} else if ((sk == 1) && alEqual(mty, "i8") && (ok == 19)) {
		return xaBeWasmFnInfo("__wasm_st8_x1_19", mc)
	} else {
		return nil
	}
}

// Resolve a general indexed store stub info for `(mty, scale)`, or nil.
func xaBeWasmStxGenStub(mty any, sk any, mc any) any {
	if ((sk == 8) && (xaBeWasmMemVt(mty) == 126) && (xaBeWasmMemWidth(mty) == 8)) {
		return xaBeWasmFnInfo("__wasm_st64_x8", mc)
	} else if ((sk == 4) && alEqual(mty, "i32")) {
		return xaBeWasmFnInfo("__wasm_st32_x4", mc)
	} else {
		return nil
	}
}

// Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`.
// local
func xaBeWasmSpPut(nm any, tag any, auxNm any, mc any, m any) any {
	i0 := xaBeWasmFnInfo(nm, mc)
	if (i0 == nil) {
		return m
	} else {
		aux := func() any {
			if (auxNm == nil) {
				return nil
			} else {
				ia := xaBeWasmFnInfo(auxNm, mc)
				if (ia == nil) {
					return nil
				} else {
					return nth(0, ia)
				}
			}
		}()
		return alPut(m, nth(0, i0), alCons(tag, aux))
	}
}

// Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`.
// local
func xaBeWasmSpRslots(k any, mc any, m any) any {
	if (k >= 16) {
		return m
	} else {
		return xaBeWasmSpRslots(
			alWrap((k + 1)),
			mc,
			xaBeWasmSpPut(alCat("__wasm_r", alStr(k)), alSym("rslot"), nil, mc, m),
		)
	}
}

// Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq).
func xaBeWasmShl3ChkBody(cmp any) any {
	return []any{
		[]any{126},
		xaBeWasmAsm(nil, lget(0), i64(3), op(134), ltee(1), i64(3), op(135), lget(0), op(cmp), lget(1)),
	}
}

// Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne).
func xaBeWasmTagChkBody(k any, cmp any) any {
	return []any{nil, xaBeWasmAsm(nil, lget(0), i64(7), op(131), i64(k), op(cmp))}
}

// Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`.
func xaBeWasmVecWrBody(mc any) any {
	wi := xaBeWasmFnInfo("rt_w1d_vec_writable", mc)
	if (wi == nil) {
		return []any{nil, xaObjWasmUnreachable(nil)}
	} else {
		return []any{nil, xaBeWasmAsm(nil, lget(0), i64(5), op(125), rcall(nth(0, wi), mc))}
	}
}

// Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
// (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
// local
func xaBeWasmSpLiveLoop(ks any, stubM any, seen any) any {
	if (ks == nil) {
		return seen
	} else {
		k := alHead(ks)
		v := alGet(stubM, k)
		seen1 := func() any {
			if numberp(v) {
				return alPut(seen, v, true)
			} else if (pairp(v) && numberp(alTail(v))) {
				return alPut(seen, alTail(v), true)
			} else {
				return seen
			}
		}()
		return xaBeWasmSpLiveLoop(alTail(ks), stubM, seen1)
	}
}

// Return `live-seen` augmented with peephole target stubs present in `stub-m`.
func xaBeWasmStubPeepLive(stubM any, liveSeen any) any {
	if ((stubM == nil) || (alLen(stubM) == 0)) {
		return liveSeen
	} else {
		return xaBeWasmSpLiveLoop(mapKeys(stubM), stubM, liveSeen)
	}
}

// Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes.
func xaBeWasmStubPeepMap(mc any) any {
	m0 := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaBeWasmSpPut("__wasm_ld8", alSym("ld8"), "__wasm_ld8u", mc, __th_1)
		__th_3 := xaBeWasmSpPut("__wasm_ld8_o", alSym("ld8"), "__wasm_ld8u_o", mc, __th_2)
		__th_4 := xaBeWasmSpPut("__wasm_ld8_x1_14", alSym("ld8"), "__wasm_ld8u_x1_14", mc, __th_3)
		__th_5 := xaBeWasmSpPut("__wasm_ld8_x1_11", alSym("ld8"), "__wasm_ld8u_x1_11", mc, __th_4)
		__th_6 := xaBeWasmSpPut("__wasm_ld32", alSym("ld32"), nil, mc, __th_5)
		__th_7 := xaBeWasmSpPut("__wasm_ld32_o", alSym("ld32"), nil, mc, __th_6)
		__th_8 := xaBeWasmSpPut("__wasm_ld32_x4", alSym("ld32"), nil, mc, __th_7)
		__th_9 := xaBeWasmSpPut("__wasm_ld32_x4_11", alSym("ld32"), nil, mc, __th_8)
		__th_10 := xaBeWasmSpPut("__wasm_pro", alSym("pro"), "__wasm_pro_v", mc, __th_9)
		__th_11 := xaBeWasmSpPut("__wasm_pro_ng", alSym("pro"), "__wasm_pro_v_ng", mc, __th_10)
		return xaBeWasmSpRslots(0, mc, __th_11)
	}()
	if (!(alTruthy(xaBeWasmO(mc, "compact")))) {
		return m0
	} else {
		wi := xaBeWasmFnInfo("rt_w1d_vec_writable", mc)
		vw := xaBeWasmFnInfo("__wasm_vec_wr", mc)
		m1 := func() any { if ((!(wi == nil)) && (!(vw == nil))) { return alPut(m0, alSym("vec-wr"), alCons(nth(0, wi), nth(0, vw))) }; return m0 }()
		t1n := xaBeWasmFnInfo("__wasm_tag1_ne", mc)
		t1e := xaBeWasmFnInfo("__wasm_tag1_eq", mc)
		t5n := xaBeWasmFnInfo("__wasm_tag5_ne", mc)
		t5e := xaBeWasmFnInfo("__wasm_tag5_eq", mc)
		t2n := xaBeWasmFnInfo("__wasm_tag2_ne", mc)
		t2e := xaBeWasmFnInfo("__wasm_tag2_eq", mc)
		sn := xaBeWasmFnInfo("__wasm_shl3_ovf", mc)
		se := xaBeWasmFnInfo("__wasm_shl3_ok", mc)
		m2 := func() any { if ((sn == nil) || (se == nil)) { return m1 }; return alPut(alPut(m1, alSym("sh3n"), nth(0, sn)), alSym("sh3e"), nth(0, se)) }()
		return xaBeWasmStubPeepMapExt(
			mc,
			func() any {
				if ((t1n == nil) || (t1e == nil) || (t5n == nil) || (t5e == nil) || (t2n == nil) || (t2e == nil)) {
					return m2
				} else {
					return alPut(alPut(alPut(alPut(alPut(alPut(m2, alSym("t1n"), nth(0, t1n)), alSym("t1e"), nth(0, t1e)), alSym("t5n"), nth(0, t5n)), alSym("t5e"), nth(0, t5e)), alSym("t2n"), nth(0, t2n)), alSym("t2e"), nth(0, t2e))
				}
			}(),
		)
	}
}

// Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale.
// local
func xaBeWasmPeepStubCall(fi any, ent any, rest any, acc any) any {
	tag := alHead(ent)
	sk1 := xaObjWasmPpSkipDbg(rest, nil)
	r1 := alHead(sk1)
	d1 := alTail(sk1)
	hit := func() any {
		if (alEq(tag, alSym("ld8")) &&
			(!(alTail(ent) == nil)) &&
			pairp(r1) &&
			(!pairp(alHead(r1))) &&
			(alHead(r1) == 66)) {
			sl := xaBeWasmPeepSleb(alTail(r1), 0, 1)
			sk2 := func() any { if alEqual(alHead(sl), 255) { return xaObjWasmPpSkipDbg(alTail(sl), d1) }; return nil }()
			r2 := func() any { if (sk2 == nil) { return nil }; return alHead(sk2) }()
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 131)) {
				return []any{alTail(ent), alTail(r2), alTail(sk2)}
			} else {
				return nil
			}
		} else if (alEq(tag, alSym("ld8")) && pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 194)) {
			return []any{fi, alTail(r1), d1}
		} else if (alEq(tag, alSym("ld32")) && pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 196)) {
			return []any{fi, alTail(r1), d1}
		} else {
			return nil
		}
	}()
	nfi := func() any { if (hit == nil) { return fi }; return nth(0, hit) }()
	after := func() any { if (hit == nil) { return rest }; return nth(1, hit) }()
	a1 := func() any { if (hit == nil) { return xaObjWasmCall(nfi, acc) }; return xaObjWasmPpRevcat(reverse(nth(2, hit)), xaObjWasmCall(nfi, acc)) }()
	un := xaBeWasmPeepNarrowUnscale(after, a1)
	if (!(un == nil)) {
		return alCons(nth(0, un), nth(2, un))
	} else {
		return alCons(after, a1)
	}
}

// Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`.
// local
func xaBeWasmPeepTagChk(rest any, stubM any, acc any) any {
	if ((alGet(stubM, alSym("t1n")) == nil) ||
		(!(pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 7)))) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(alTail(rest), nil)
		r1 := alHead(sk1)
		if (!(pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 131))) {
			return nil
		} else {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) &&
				(!pairp(alHead(r2))) &&
				(alHead(r2) == 66) &&
				pairp(alTail(r2)) &&
				(!pairp(alHead(alTail(r2)))))) {
				return nil
			} else {
				k := alHead(alTail(r2))
				sk3 := xaObjWasmPpSkipDbg(alTail(alTail(r2)), alTail(sk2))
				r3 := alHead(sk3)
				if (!(((k == 1) || (k == 2) || (k == 5)) &&
					pairp(r3) &&
					(!pairp(alHead(r3))) &&
					((alHead(r3) == 81) || (alHead(r3) == 82)))) {
					return nil
				} else {
					op3 := alHead(r3)
					sk4 := xaObjWasmPpSkipDbg(alTail(r3), alTail(sk3))
					r4 := alHead(sk4)
					inv := (pairp(r4) && (!pairp(alHead(r4))) && (alHead(r4) == 69))
					eqp := func() any { if alTruthy(inv) { return (op3 == 82) }; return (op3 == 81) }()
					key := func() any {
						if (k == 1) {
							if alTruthy(eqp) {
								return alSym("t1e")
							} else {
								return alSym("t1n")
							}
						} else if (k == 5) {
							if alTruthy(eqp) {
								return alSym("t5e")
							} else {
								return alSym("t5n")
							}
						} else {
							if alTruthy(eqp) {
								return alSym("t2e")
							} else {
								return alSym("t2n")
							}
						}
					}()
					fi := alGet(stubM, key)
					after := func() any { if alTruthy(inv) { return alTail(r4) }; return alTail(r3) }()
					dbgs := func() any { if alTruthy(inv) { return alTail(sk4) }; return alTail(sk3) }()
					return alCons(after, xaObjWasmCall(fi, xaObjWasmPpRevcat(reverse(dbgs), acc)))
				}
			}
		}
	}
}

// Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`.
// local
func xaBeWasmPeepVecWr(rest any, stubM any, acc any) any {
	vw := alGet(stubM, alSym("vec-wr"))
	if ((vw == nil) || (!(pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 5)))) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(alTail(rest), nil)
		r1 := alHead(sk1)
		if (!(pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 125))) {
			return nil
		} else {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
			r2 := alHead(sk2)
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 16)) {
				ul := xaObjWasmPpUleb(alTail(r2), 0, 1)
				if (alHead(ul) == alHead(vw)) {
					return alCons(alTail(ul), xaObjWasmCall(alTail(vw), xaObjWasmPpRevcat(reverse(alTail(sk2)), acc)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil.
// local
func xaBeWasmMatchTee(xs any) any {
	if ((xs == nil) || pairp(alHead(xs))) {
		return nil
	} else if (alHead(xs) == 34) {
		u := xaObjWasmPpUleb(alTail(xs), 0, 1)
		return []any{alHead(u), alTail(u), nil}
	} else if (alHead(xs) == 33) {
		u1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		sk := xaObjWasmPpSkipDbg(alTail(u1), nil)
		r1 := alHead(sk)
		if (pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 32)) {
			u2 := xaObjWasmPpUleb(alTail(r1), 0, 1)
			if (alHead(u2) == alHead(u1)) {
				return []any{alHead(u1), alTail(u2), alTail(sk)}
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

// Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
// -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
// local
func xaBeWasmPeepShl3Chk(a any, rest any, d0 any, stubM any, acc any) any {
	if (alGet(stubM, alSym("sh3n")) == nil) {
		return nil
	} else {
		sk1 := xaObjWasmPpSkipDbg(rest, d0)
		r1 := alHead(sk1)
		if (!(pairp(r1) &&
			(!pairp(alHead(r1))) &&
			(alHead(r1) == 66) &&
			pairp(alTail(r1)) &&
			(!pairp(alHead(alTail(r1)))) &&
			(alHead(alTail(r1)) == 3))) {
			return nil
		} else {
			sk2 := xaObjWasmPpSkipDbg(alTail(alTail(r1)), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 134))) {
				return nil
			} else {
				sk3 := xaObjWasmPpSkipDbg(alTail(r2), alTail(sk2))
				tb := xaBeWasmMatchTee(alHead(sk3))
				if ((tb == nil) || (nth(0, tb) == a)) {
					return nil
				} else {
					b := nth(0, tb)
					sk4 := xaObjWasmPpSkipDbg(nth(1, tb), xaAppendFast(nth(2, tb), alTail(sk3)))
					r4 := alHead(sk4)
					if (!(pairp(r4) &&
						(!pairp(alHead(r4))) &&
						(alHead(r4) == 66) &&
						pairp(alTail(r4)) &&
						(!pairp(alHead(alTail(r4)))) &&
						(alHead(alTail(r4)) == 3))) {
						return nil
					} else {
						sk5 := xaObjWasmPpSkipDbg(alTail(alTail(r4)), alTail(sk4))
						r5 := alHead(sk5)
						if (!(pairp(r5) && (!pairp(alHead(r5))) && (alHead(r5) == 135))) {
							return nil
						} else {
							sk6 := xaObjWasmPpSkipDbg(alTail(r5), alTail(sk5))
							r6 := alHead(sk6)
							if (!(pairp(r6) && (!pairp(alHead(r6))) && (alHead(r6) == 32))) {
								return nil
							} else {
								ua := xaObjWasmPpUleb(alTail(r6), 0, 1)
								sk7 := func() any { if (alHead(ua) == a) { return xaObjWasmPpSkipDbg(alTail(ua), alTail(sk6)) }; return nil }()
								r7 := func() any { if (sk7 == nil) { return nil }; return alHead(sk7) }()
								if (pairp(r7) && (!pairp(alHead(r7))) && ((alHead(r7) == 81) || (alHead(r7) == 82))) {
									op7 := alHead(r7)
									sk8 := xaObjWasmPpSkipDbg(alTail(r7), alTail(sk7))
									r8 := alHead(sk8)
									inv := (pairp(r8) && (!pairp(alHead(r8))) && (alHead(r8) == 69))
									eqp := func() any { if alTruthy(inv) { return (op7 == 82) }; return (op7 == 81) }()
									fi := alGet(stubM, func() any { if alTruthy(eqp) { return alSym("sh3e") }; return alSym("sh3n") }())
									dbgs := func() any { if alTruthy(inv) { return alTail(sk8) }; return alTail(sk7) }()
									__th_1 := acc
									__th_2 := xaObjWasmLocalTee(a, __th_1)
									__th_3 := xaObjWasmPpRevcat(reverse(dbgs), __th_2)
									__th_4 := xaObjWasmCall(fi, __th_3)
									__th_5 := xaObjWasmLocalSet(b, __th_4)
									return alCons(func() any { if alTruthy(inv) { return alTail(r8) }; return alTail(r7) }(), __th_5)
								} else {
									return nil
								}
							}
						}
					}
				}
			}
		}
	}
}

// Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs.
// local
func xaBeWasmPeepStubLoop(xs any, stubM any, outlP any, cstk any, ldepth any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmPeepStubLoop(alTail(xs), stubM, outlP, cstk, ldepth, alCons(alHead(xs), acc))
	} else if (alHead(xs) == 16) {
		ul := xaObjWasmPpUleb(alTail(xs), 0, 1)
		ent := alGet(stubM, alHead(ul))
		if ((!(ent == nil)) && (alEq(alHead(ent), alSym("ld8")) || alEq(alHead(ent), alSym("ld32")))) {
			m := xaBeWasmPeepStubCall(alHead(ul), ent, alTail(ul), acc)
			return xaBeWasmPeepStubLoop(alHead(m), stubM, outlP, cstk, ldepth, alTail(m))
		} else if ((!(ent == nil)) && alEq(alHead(ent), alSym("rpair"))) {
			m := xaBeWasmPeepRslotPair(ent, alTail(ul), acc)
			if (!(m == nil)) {
				return xaBeWasmPeepStubLoop(alHead(m), stubM, outlP, cstk, ldepth, alTail(m))
			} else {
				return xaBeWasmPeepStubLoop(alTail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(alHead(ul), acc))
			}
		} else if ((!(ent == nil)) && alEq(alHead(ent), alSym("wpair"))) {
			m := xaBeWasmPeepWslotPair(ent, alTail(ul), acc)
			if (!(m == nil)) {
				return xaBeWasmPeepStubLoop(alHead(m), stubM, outlP, cstk, ldepth, alTail(m))
			} else {
				return xaBeWasmPeepStubLoop(alTail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(alHead(ul), acc))
			}
		} else if ((!(ent == nil)) && alEq(alHead(ent), alSym("pro")) && (!(alTail(ent) == nil))) {
			sk := xaObjWasmPpSkipDbg(alTail(ul), nil)
			r1 := alHead(sk)
			if (pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 26)) {
				return xaBeWasmPeepStubLoop(
					alTail(r1),
					stubM,
					outlP,
					cstk,
					ldepth,
					xaObjWasmPpRevcat(reverse(alTail(sk)), xaObjWasmCall(alTail(ent), acc)),
				)
			} else {
				return xaBeWasmPeepStubLoop(alTail(ul), stubM, outlP, cstk, ldepth, xaObjWasmCall(alHead(ul), acc))
			}
		} else {
			cp := xaObjWasmPpCopyImm(16, alTail(xs), alCons(16, acc))
			return xaBeWasmPeepStubLoop(alHead(cp), stubM, outlP, cstk, ldepth, alTail(cp))
		}
	} else if ((alHead(xs) == 33) || (alHead(xs) == 34)) {
		ta := func() any { if (alTruthy(outlP) && (ldepth == 0)) { return xaBeWasmMatchTee(xs) }; return nil }()
		m := func() any { if (ta == nil) { return nil }; return xaBeWasmPeepShl3Chk(nth(0, ta), nth(1, ta), nth(2, ta), stubM, acc) }()
		if (!(m == nil)) {
			return xaBeWasmPeepStubLoop(alHead(m), stubM, outlP, cstk, ldepth, alTail(m))
		} else {
			cp := xaObjWasmPpCopyImm(alHead(xs), alTail(xs), alCons(alHead(xs), acc))
			return xaBeWasmPeepStubLoop(alHead(cp), stubM, outlP, cstk, ldepth, alTail(cp))
		}
	} else if (alHead(xs) == 66) {
		m := alOr(
			func() any { if (alTruthy(outlP) && (ldepth == 0)) { return xaBeWasmPeepTagChk(alTail(xs), stubM, acc) }; return nil }(),
			func() any {
				return xaBeWasmPeepVecWr(alTail(xs), stubM, acc)
			},
		)
		if (!(m == nil)) {
			return xaBeWasmPeepStubLoop(alHead(m), stubM, outlP, cstk, ldepth, alTail(m))
		} else {
			cp := xaObjWasmPpCopyImm(66, alTail(xs), alCons(66, acc))
			return xaBeWasmPeepStubLoop(alHead(cp), stubM, outlP, cstk, ldepth, alTail(cp))
		}
	} else {
		op := alHead(xs)
		cp := xaObjWasmPpCopyImm(op, alTail(xs), alCons(op, acc))
		cstk2 := func() any {
			if (op == 3) {
				return alCons(true, cstk)
			} else if ((op == 2) || (op == 4) || (op == 6)) {
				return alCons(nil, cstk)
			} else if ((op == 11) || (op == 24)) {
				if pairp(cstk) {
					return alTail(cstk)
				} else {
					return nil
				}
			} else {
				return cstk
			}
		}()
		ld2 := func() any {
			if (op == 3) {
				return alWrap((ldepth + 1))
			} else if (((op == 11) || (op == 24)) && pairp(cstk) && alTruthy(alHead(cstk))) {
				return alWrap((ldepth - 1))
			} else {
				return ldepth
			}
		}()
		return xaBeWasmPeepStubLoop(alHead(cp), stubM, outlP, cstk2, ld2, alTail(cp))
	}
}

// Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`.
func xaBeWasmPeepStubLoads(xs any, stubM any, outlP any) any {
	if ((stubM == nil) || (alLen(stubM) == 0)) {
		return xs
	} else {
		return xaBeWasmPeepStubLoop(xs, stubM, outlP, nil, 0, nil)
	}
}

// Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil.
func xaBeWasmPeepPushDrop(after any, acc any) any {
	sk1 := xaObjWasmPpSkipDbg(after, acc)
	r1 := alHead(sk1)
	if (!(pairp(r1) &&
		(!pairp(alHead(r1))) &&
		alTruthy(func() any {
			u := alHead(r1)
			return ((u == 69) ||
				(u == 80) ||
				(u == 167) ||
				(u == 172) ||
				(u == 173) ||
				(u == 194) ||
				(u == 195) ||
				(u == 196))
		}()))) {
		return nil
	} else {
		sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
		r2 := alHead(sk2)
		if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 26)) {
			return alCons(alTail(r2), alTail(sk2))
		} else {
			return nil
		}
	}
}

// Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies.
// local
func xaBeWasmCfEntryImm(xs any, np any, sc any, tc any, seen any, imm any) any {
	if (xs == nil) {
		return imm
	} else if pairp(alHead(xs)) {
		if alEq(alHead(alHead(xs)), alSym("dbg")) {
			return xaBeWasmCfEntryImm(alTail(xs), np, sc, tc, seen, imm)
		} else {
			return imm
		}
	} else if (alHead(xs) == 2) {
		cp := xaObjWasmPpCopyImm(2, alTail(xs), nil)
		return xaBeWasmCfEntryImm(alHead(cp), np, sc, tc, seen, imm)
	} else if alTruthy(xaObjWasmPpCopyBarrierP(alHead(xs))) {
		return imm
	} else if (alHead(xs) == 32) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		v := alHead(r1)
		sk := xaObjWasmPpSkipDbg(alTail(r1), nil)
		r2 := alHead(sk)
		if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 33)) {
			d1 := xaObjWasmPpUleb(alTail(r2), 0, 1)
			d := alHead(d1)
			u0 := alGet(imm, v)
			u := func() any { if (u0 == nil) { return v }; return u0 }()
			if ((d >= np) &&
				(!(d == u)) &&
				alEqual(alGet(sc, d), 1) &&
				(alGet(tc, d) == nil) &&
				(alGet(seen, d) == nil) &&
				(alGet(sc, u) == nil) &&
				(alGet(tc, u) == nil)) {
				return xaBeWasmCfEntryImm(alTail(d1), np, sc, tc, alPut(seen, v, true), alPut(imm, d, u))
			} else {
				return xaBeWasmCfEntryImm(alTail(d1), np, sc, tc, alPut(seen, v, true), imm)
			}
		} else {
			return xaBeWasmCfEntryImm(alTail(r1), np, sc, tc, alPut(seen, v, true), imm)
		}
	} else {
		cp := xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil)
		return xaBeWasmCfEntryImm(alHead(cp), np, sc, tc, seen, imm)
	}
}

// Invalidate all straight-line copy entries whose key or source equals written local `w`.
// local
func xaBeWasmCfKill(ks any, w any, av any) any {
	if (ks == nil) {
		return av
	} else if ((alHead(ks) == w) || (alGet(av, alHead(ks)) == w)) {
		return xaBeWasmCfKill(alTail(ks), w, alDel(av, alHead(ks)))
	} else {
		return xaBeWasmCfKill(alTail(ks), w, av)
	}
}

// Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases.
// local
func xaBeWasmCfRw(xs any, imm any, av any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmCfRw(alTail(xs), imm, av, alCons(alHead(xs), acc))
	} else if (alHead(xs) == 32) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		v := alHead(r1)
		u0 := func() any {
			h := alGet(imm, v)
			if (h == nil) {
				return v
			} else {
				return h
			}
		}()
		u := func() any {
			h := alGet(av, u0)
			if (h == nil) {
				return u0
			} else {
				return h
			}
		}()
		sk := xaObjWasmPpSkipDbg(alTail(r1), nil)
		r2 := alHead(sk)
		if (pairp(r2) && (!pairp(alHead(r2))) && ((alHead(r2) == 33) || (alHead(r2) == 34))) {
			op2 := alHead(r2)
			d1 := xaObjWasmPpUleb(alTail(r2), 0, 1)
			d := alHead(d1)
			da := xaBeWasmPcpEmitDbg(reverse(alTail(sk)), acc)
			if (d == u) {
				return xaBeWasmCfRw(
					alTail(d1),
					imm,
					av,
					func() any { if (op2 == 33) { return da }; return xaObjWasmLocalGet(u, da) }(),
				)
			} else {
				av1 := alPut(xaBeWasmCfKill(mapKeys(av), d, av), d, u)
				a1 := xaObjWasmOpU(op2, d, xaBeWasmPcpEmitDbg(reverse(alTail(sk)), xaObjWasmLocalGet(u, acc)))
				return xaBeWasmCfRw(alTail(d1), imm, av1, a1)
			}
		} else {
			return xaBeWasmCfRw(alTail(r1), imm, av, xaObjWasmLocalGet(u, acc))
		}
	} else if ((alHead(xs) == 33) || (alHead(xs) == 34)) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		av1 := xaBeWasmCfKill(mapKeys(av), alHead(r1), av)
		return xaBeWasmCfRw(alTail(r1), imm, av1, xaObjWasmOpU(alHead(xs), alHead(r1), acc))
	} else {
		op := alHead(xs)
		cp := xaObjWasmPpCopyImm(op, alTail(xs), alCons(op, acc))
		av1 := func() any { if alTruthy(xaObjWasmPpCopyBarrierP(op)) { return map[any]any{} }; return av }()
		return xaBeWasmCfRw(alHead(cp), imm, av1, alTail(cp))
	}
}

// Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp).
func xaBeWasmPeepCopyFwd(xs any, np any) any {
	cnt := xaBeWasmPeepCount(xs, map[any]any{}, map[any]any{}, map[any]any{})
	imm := xaBeWasmCfEntryImm(xs, np, nth(1, cnt), nth(2, cnt), map[any]any{}, map[any]any{})
	return xaBeWasmCfRw(xs, imm, map[any]any{}, nil)
}

// Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1.
// local
func xaBeWasmPcpSwapOp(op any) any {
	i := xaObjWasmPpSwapBinop(op)
	if (i >= 0) {
		return i
	} else if ((op == 91) || (op == 92) || (op == 97) || (op == 98)) {
		return op
	} else if ((op == 93) || (op == 95) || (op == 99) || (op == 101)) {
		return alWrap((op + 1))
	} else if ((op == 94) || (op == 96) || (op == 100) || (op == 102)) {
		return alWrap((op - 1))
	} else {
		return -1
	}
}

// Count `(loc 32 v)` reads across post-coloring forward stream `xs`.
// local
func xaBeWasmPcpGcnt(xs any, m any) any {
	if (xs == nil) {
		return m
	} else if pairp(alHead(xs)) {
		x := alHead(xs)
		return xaBeWasmPcpGcnt(
			alTail(xs),
			func() any { if (alEq(alHead(x), alSym("loc")) && (nth(1, x) == 32)) { return xaObjWasmPpInc(m, nth(2, x)) }; return m }(),
		)
	} else {
		return xaBeWasmPcpGcnt(alHead(xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil)), m)
	}
}

// Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`.
// local
func xaBeWasmPcpPush(xs any, x any, stubM any) any {
	if (xs == nil) {
		return nil
	} else {
		it := alHead(xs)
		if pairp(it) {
			if (alEq(alHead(it), alSym("loc")) && (nth(1, it) == 32) && (!(nth(2, it) == x))) {
				return alCons(alTail(xs), []any{it})
			} else if (alEq(alHead(it), alSym("call")) &&
				(nth(1, it) == 16) &&
				(!(stubM == nil)) &&
				alTruthy(func() any {
					e := alGet(stubM, nth(2, it))
					return (pairp(e) && (alEq(alHead(e), alSym("rslot")) || alEq(alHead(e), alSym("rpair"))))
				}())) {
				return alCons(alTail(xs), []any{it})
			} else {
				return nil
			}
		} else if (it == 65) {
			cp := xaObjWasmPpCopyImm(65, alTail(xs), []any{65})
			nx := xaBeWasmPcpNext(alHead(cp), nil)
			if ((!(nx == nil)) &&
				(!pairp(alHead(alHead(nx)))) &&
				(alHead(alHead(nx)) >= 40) &&
				(alHead(alHead(nx)) <= 53)) {
				lop := alHead(alHead(nx))
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx)), alTail(cp))
				cp2 := xaObjWasmPpCopyImm(lop, alTail(alHead(nx)), alCons(lop, a1))
				return alCons(alHead(cp2), alTail(cp2))
			} else {
				return alCons(alHead(cp), alTail(cp))
			}
		} else if ((it == 66) || (it == 67) || (it == 68) || (it == 35)) {
			cp := xaObjWasmPpCopyImm(it, alTail(xs), []any{it})
			return alCons(alHead(cp), alTail(cp))
		} else {
			return nil
		}
	}
}

// Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`.
// local
func xaBeWasmPcpSpg(rest any, x any, np any, gcnt any, stubM any, acc any) any {
	nx1 := xaBeWasmPcpNext(rest, nil)
	if (nx1 == nil) {
		return nil
	} else {
		p := xaBeWasmPcpPush(alHead(nx1), x, stubM)
		if (p == nil) {
			return nil
		} else {
			nx2 := xaBeWasmPcpNext(alHead(p), nil)
			if (!((!(nx2 == nil)) &&
				pairp(alHead(alHead(nx2))) &&
				alEq(alHead(alHead(alHead(nx2))), alSym("loc")) &&
				(nth(1, alHead(alHead(nx2))) == 32) &&
				(nth(2, alHead(alHead(nx2))) == x))) {
				return nil
			} else {
				nx3 := xaBeWasmPcpNext(alTail(alHead(nx2)), nil)
				if (!((!(nx3 == nil)) && (!pairp(alHead(alHead(nx3)))))) {
					return nil
				} else {
					sw := xaBeWasmPcpSwapOp(alHead(alHead(nx3)))
					if (sw < 0) {
						return nil
					} else {
						a0 := func() any { if ((x >= np) && alEqual(alGet(gcnt, x), 1)) { return acc }; return alCons([]any{alSym("loc"), 34, x}, acc) }()
						a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), a0)
						a2 := xaBeWasmPcpEmitDbg(reverse(alTail(p)), a1)
						a3 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), a2)
						a4 := xaBeWasmPcpEmitDbg(reverse(alTail(nx3)), a3)
						return alCons(alTail(alHead(nx3)), alCons(sw, a4))
					}
				}
			}
		}
	}
}

// Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`.
// local
func xaBeWasmPcpDupConst(op any, rest any, acc any) any {
	cp1 := xaObjWasmPpCopyImm(op, rest, []any{op})
	nx1 := xaBeWasmPcpNext(alHead(cp1), nil)
	if (!((!(nx1 == nil)) &&
		pairp(alHead(alHead(nx1))) &&
		alEq(alHead(alHead(alHead(nx1))), alSym("loc")) &&
		(nth(1, alHead(alHead(nx1))) == 33))) {
		return nil
	} else {
		a := nth(2, alHead(alHead(nx1)))
		nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
		if (!((!(nx2 == nil)) && (!pairp(alHead(alHead(nx2)))) && (alHead(alHead(nx2)) == op))) {
			return nil
		} else {
			cp2 := xaObjWasmPpCopyImm(op, alTail(alHead(nx2)), []any{op})
			nx3 := func() any { if alEqual(alTail(cp1), alTail(cp2)) { return xaBeWasmPcpNext(alHead(cp2), nil) }; return nil }()
			if ((!(nx3 == nil)) &&
				pairp(alHead(alHead(nx3))) &&
				alEq(alHead(alHead(alHead(nx3))), alSym("loc")) &&
				(nth(1, alHead(alHead(nx3))) == 33)) {
				b := nth(2, alHead(alHead(nx3)))
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(cp1)), acc)
				a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), a1)
				a3 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), alCons([]any{alSym("loc"), 34, a}, a2))
				a4 := xaBeWasmPcpEmitDbg(reverse(alTail(nx3)), a3)
				return alCons(alTail(alHead(nx3)), alCons([]any{alSym("loc"), 33, b}, a4))
			} else {
				return nil
			}
		}
	}
}

// Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`.
// local
func xaBeWasmPcpTeeSetGet(a any, rest any, acc any) any {
	nx1 := xaBeWasmPcpNext(rest, nil)
	if (!((!(nx1 == nil)) &&
		pairp(alHead(alHead(nx1))) &&
		alEq(alHead(alHead(alHead(nx1))), alSym("loc")) &&
		(nth(1, alHead(alHead(nx1))) == 33))) {
		return nil
	} else {
		b := nth(2, alHead(alHead(nx1)))
		nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
		if (!((!(nx2 == nil)) &&
			pairp(alHead(alHead(nx2))) &&
			alEq(alHead(alHead(alHead(nx2))), alSym("loc")) &&
			(nth(1, alHead(alHead(nx2))) == 32))) {
			return nil
		} else {
			c := nth(2, alHead(alHead(nx2)))
			if ((c == a) && (!(a == b))) {
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), alCons([]any{alSym("loc"), 34, b}, acc))
				a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), alCons([]any{alSym("loc"), 34, a}, a1))
				return alCons(alTail(alHead(nx2)), a2)
			} else if (c == b) {
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), alCons([]any{alSym("loc"), 34, a}, acc))
				a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), alCons([]any{alSym("loc"), 34, b}, a1))
				return alCons(alTail(alHead(nx2)), a2)
			} else {
				return nil
			}
		}
	}
}

// Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`.
// local
func xaBeWasmPcpDupGet(s any, rest any, acc any) any {
	nx1 := xaBeWasmPcpNext(rest, nil)
	if (!((!(nx1 == nil)) &&
		pairp(alHead(alHead(nx1))) &&
		alEq(alHead(alHead(alHead(nx1))), alSym("loc")) &&
		(nth(1, alHead(alHead(nx1))) == 33) &&
		(!(nth(2, alHead(alHead(nx1))) == s)))) {
		return nil
	} else {
		a := nth(2, alHead(alHead(nx1)))
		nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
		if (!((!(nx2 == nil)) &&
			pairp(alHead(alHead(nx2))) &&
			alEq(alHead(alHead(alHead(nx2))), alSym("loc")) &&
			(nth(1, alHead(alHead(nx2))) == 32) &&
			(nth(2, alHead(alHead(nx2))) == s))) {
			return nil
		} else {
			nx3 := xaBeWasmPcpNext(alTail(alHead(nx2)), nil)
			if ((!(nx3 == nil)) &&
				pairp(alHead(alHead(nx3))) &&
				alEq(alHead(alHead(alHead(nx3))), alSym("loc")) &&
				(nth(1, alHead(alHead(nx3))) == 33)) {
				b := nth(2, alHead(alHead(nx3)))
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), alCons([]any{alSym("loc"), 32, s}, acc))
				a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), alCons([]any{alSym("loc"), 34, a}, a1))
				a3 := xaBeWasmPcpEmitDbg(reverse(alTail(nx3)), a2)
				return alCons(alTail(alHead(nx3)), alCons([]any{alSym("loc"), 33, b}, a3))
			} else {
				return nil
			}
		}
	}
}

// Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`).
// local
func xaBeWasmPcpI64ne0(rest any, acc any) any {
	if (!(pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 0))) {
		return nil
	} else {
		nx1 := xaBeWasmPcpNext(alTail(rest), nil)
		if (!((!(nx1 == nil)) && (!pairp(alHead(alHead(nx1)))) && (alHead(alHead(nx1)) == 82))) {
			return nil
		} else {
			a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), alCons(80, acc))
			nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
			if ((!(nx2 == nil)) && (!pairp(alHead(alHead(nx2)))) && (alHead(alHead(nx2)) == 69)) {
				return alCons(alTail(alHead(nx2)), xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), a1))
			} else {
				return alCons(alTail(alHead(nx1)), alCons(69, a1))
			}
		}
	}
}

// Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`.
// local
func xaBeWasmPcpSinkSet(pRev any, after any, np any, gcnt any, stubM any, acc any) any {
	nx1 := xaBeWasmPcpNext(after, nil)
	if (!((!(nx1 == nil)) &&
		pairp(alHead(alHead(nx1))) &&
		alEq(alHead(alHead(alHead(nx1))), alSym("loc")) &&
		(nth(1, alHead(alHead(nx1))) == 33))) {
		return nil
	} else {
		x := nth(2, alHead(alHead(nx1)))
		if (!((x >= np) && alEqual(alGet(gcnt, x), 1))) {
			return nil
		} else {
			nx2 := xaBeWasmPcpNext(alTail(alHead(nx1)), nil)
			if (nx2 == nil) {
				return nil
			} else {
				py := xaBeWasmPcpPush(alHead(nx2), x, stubM)
				if (py == nil) {
					return nil
				} else {
					nx3 := xaBeWasmPcpNext(alHead(py), nil)
					if ((!(nx3 == nil)) &&
						pairp(alHead(alHead(nx3))) &&
						alEq(alHead(alHead(alHead(nx3))), alSym("loc")) &&
						(nth(1, alHead(alHead(nx3))) == 32) &&
						(nth(2, alHead(alHead(nx3))) == x)) {
						a1 := xaBeWasmPcpEmitDbg(reverse(alTail(nx1)), acc)
						a2 := xaBeWasmPcpEmitDbg(reverse(alTail(nx2)), a1)
						a3 := xaBeWasmPcpEmitDbg(reverse(alTail(py)), a2)
						a4 := xaBeWasmPcpEmitDbg(reverse(alTail(nx3)), a3)
						return alCons(alTail(alHead(nx3)), xaBeWasmPcpEmitDbg(reverse(pRev), a4))
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`.
// local
func xaBeWasmPcpExtPass(xs any, np any, gcnt any, stubM any, cstk any, acc any, chg any) any {
	if (xs == nil) {
		return alCons(acc, chg)
	} else {
		x := alHead(xs)
		if pairp(x) {
			if alEq(alHead(x), alSym("loc")) {
				op := nth(1, x)
				v := nth(2, x)
				m := func() any {
					if (op == 34) {
						return xaBeWasmPcpTeeSetGet(v, alTail(xs), acc)
					} else if (op == 33) {
						return xaBeWasmPcpSpg(alTail(xs), v, np, gcnt, stubM, acc)
					} else if (op == 32) {
						return alOr(
							xaBeWasmPcpDupGet(v, alTail(xs), acc),
							func() any {
								return alOr(
									xaBeWasmPcpSinkSet([]any{x}, alTail(xs), np, gcnt, stubM, acc),
									func() any {
										return xaBeWasmPcpSink2([]any{x}, alTail(xs), np, gcnt, stubM, acc)
									},
								)
							},
						)
					} else {
						return nil
					}
				}()
				if (!(m == nil)) {
					return xaBeWasmPcpExtPass(alHead(m), np, gcnt, stubM, cstk, alTail(m), true)
				} else {
					return xaBeWasmPcpExtPass(alTail(xs), np, gcnt, stubM, cstk, alCons(x, acc), chg)
				}
			} else {
				return xaBeWasmPcpExtPass(alTail(xs), np, gcnt, stubM, cstk, alCons(x, acc), chg)
			}
		} else if ((x == 65) || (x == 66)) {
			cp0 := xaObjWasmPpCopyImm(x, alTail(xs), []any{x})
			m := alOr(
				func() any { if (x == 66) { return xaBeWasmPcpI64ne0(alTail(xs), acc) }; return nil }(),
				func() any {
					return alOr(
						xaBeWasmPcpDupConst(x, alTail(xs), acc),
						func() any {
							return alOr(
								xaBeWasmPcpSinkSet(alTail(cp0), alHead(cp0), np, gcnt, stubM, acc),
								func() any {
									return xaBeWasmPcpSink2(alTail(cp0), alHead(cp0), np, gcnt, stubM, acc)
								},
							)
						},
					)
				},
			)
			if (!(m == nil)) {
				return xaBeWasmPcpExtPass(alHead(m), np, gcnt, stubM, cstk, alTail(m), true)
			} else {
				return xaBeWasmPcpExtPass(
					alHead(cp0),
					np,
					gcnt,
					stubM,
					cstk,
					xaBeWasmPcpEmitDbg(reverse(alTail(cp0)), acc),
					chg,
				)
			}
		} else if (x == 69) {
			m := xaBeWasmPcpEqz(alTail(xs), cstk, acc)
			if (!(m == nil)) {
				return xaBeWasmPcpExtPass(alHead(m), np, gcnt, stubM, cstk, alTail(m), true)
			} else {
				return xaBeWasmPcpExtPass(alTail(xs), np, gcnt, stubM, cstk, alCons(69, acc), chg)
			}
		} else if (x == 167) {
			m := xaBeWasmPeepWrapExt(alTail(xs), acc)
			if (!(m == nil)) {
				return xaBeWasmPcpExtPass(nth(0, m), np, gcnt, stubM, cstk, nth(2, m), true)
			} else {
				return xaBeWasmPcpExtPass(alTail(xs), np, gcnt, stubM, cstk, alCons(167, acc), chg)
			}
		} else {
			cp := xaObjWasmPpCopyImm(x, alTail(xs), alCons(x, acc))
			cstk2 := func() any {
				if (x == 2) {
					return alCons(func() any { if (pairp(alTail(xs)) && (!pairp(alHead(alTail(xs)))) && (alHead(alTail(xs)) == 64)) { return 0 }; return 2 }(), cstk)
				} else if (x == 3) {
					return alCons(func() any { if (pairp(alTail(xs)) && (!pairp(alHead(alTail(xs)))) && (alHead(alTail(xs)) == 64)) { return 1 }; return 2 }(), cstk)
				} else if ((x == 4) || (x == 6)) {
					return alCons(2, cstk)
				} else if ((x == 11) || (x == 24)) {
					if pairp(cstk) {
						return alTail(cstk)
					} else {
						return nil
					}
				} else {
					return cstk
				}
			}()
			return xaBeWasmPcpExtPass(alHead(cp), np, gcnt, stubM, cstk2, alTail(cp), chg)
		}
	}
}

// Fixpoint driver for extended post-coloring peepholes on reversed `crev`.
// local
func xaBeWasmPcpExtFix(crev any, np any, stubM any, fuel any) any {
	if (fuel <= 0) {
		return crev
	} else {
		fwd := reverse(crev)
		gcnt := xaBeWasmPcpGcnt(fwd, map[any]any{})
		r := xaBeWasmPcpExtPass(fwd, np, gcnt, stubM, nil, nil, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaBeWasmPcpExtFix(xaBeWasmPostColorPeep(alHead(r)), np, stubM, alWrap((fuel - 1)))
		}
	}
}

// Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`.
func xaBeWasmPcpExt(crev any, np any, stubM any) any {
	return xaBeWasmPcpExtFix(crev, np, stubM, 4)
}

