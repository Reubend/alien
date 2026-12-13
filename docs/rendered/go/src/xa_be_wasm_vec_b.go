// [Alien pure view (go) | 138 fns, 0 structs | 3 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`.
// local
func xaBeWasmPushUnary(ins any, op any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	src := func() any { if (ty == nil) { return alHead(args) }; return nth(1, args) }()
	d := alHead(xaAirInstDsts(ins))
	dt := xaBeWasmTyname(xaAirVDstType(d))
	sty := xaBeWasmOpty(src, fx)
	return xaBeWasmStrCase(
		op,
		"l.zext"(
			func() any {
				if alEqual(sty, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, acc)
					return []any{alCons(173, alHead(r)), alTail(r), 126}
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					zm := xaBeWasmZmask(sty)
					return []any{
						func() any {
							if (zm == nil) {
								return alHead(r)
							} else if (zm == 4294967295) {
								return alCons(173, alCons(167, alHead(r)))
							} else {
								return alCons(131, xaObjWasmI64Const(zm, alHead(r)))
							}
						}(),
						alTail(r),
						126,
					}
				}
			}(),
		),
		"l.sext"(
			func() any {
				if alEqual(sty, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, xaObjWasmI64Const(0, acc))
					return []any{alCons(125, alCons(173, alHead(r))), alTail(r), 126}
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return []any{xaBeWasmWrap(dt, xaBeWasmWrap(sty, alHead(r))), alTail(r), 126}
				}
			}(),
		),
		"l.trunc"(
			func() any {
				if alEqual(dt, "b1") {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return []any{alCons(113, xaObjWasmI32Const(1, alCons(167, alHead(r)))), alTail(r), 127}
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return []any{xaBeWasmWrap(dt, alHead(r)), alTail(r), 126}
				}
			}(),
		),
		"l.bitcast"(
			func() any {
				svt := xaBeWasmVt(sty)
				dvt := xaBeWasmVt(dt)
				if (alEq(xaAirVOpTag(src), alSym("imm-i")) && (dvt == 124)) {
					return []any{xaObjWasmF64ConstBits(xaAirVOpArg1(src), acc), mc, 124}
				} else if (alEq(xaAirVOpTag(src), alSym("imm-i")) && (dvt == 125)) {
					return []any{xaObjWasmF32ConstBits(xaAirVOpArg1(src), acc), mc, 125}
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
					return []any{a2, alTail(r), dvt}
				}
			}(),
		),
		"l.not"(
			func() any {
				if alEqual(dt, "b1") {
					r := xaBeWasmOp(src, 127, nil, fx, mc, acc)
					return []any{alCons(69, alHead(r)), alTail(r), 127}
				} else {
					r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
					return []any{xaBeWasmWrap(dt, alCons(133, xaObjWasmI64Const(-1, alHead(r)))), alTail(r), 126}
				}
			}(),
		),
		"l.neg"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, xaObjWasmI64Const(0, acc))
				return []any{xaBeWasmWrap(dt, alCons(125, alHead(r))), alTail(r), 126}
			}(),
		),
		"l.clz"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return []any{alCons(121, alHead(r)), alTail(r), 126}
			}(),
		),
		"l.ctz"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return []any{alCons(122, alHead(r)), alTail(r), 126}
			}(),
		),
		"l.popcnt"(
			func() any {
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				zm := xaBeWasmZmask(dt)
				a1 := func() any { if (zm == nil) { return alHead(r) }; return alCons(131, xaObjWasmI64Const(zm, alHead(r))) }()
				return []any{alCons(123, a1), alTail(r), 126}
			}(),
		),
		"l.fsqrt"(
			func() any {
				f32p := alEqual(dt, "f32")
				r := xaBeWasmOp(src, func() any { if alTruthy(f32p) { return 125 }; return 124 }(), nil, fx, mc, acc)
				return []any{
					alCons(func() any { if alTruthy(f32p) { return 145 }; return 159 }(), alHead(r)),
					alTail(r),
					func() any { if alTruthy(f32p) { return 125 }; return 124 }(),
				}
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
				return []any{alCons(wop, alHead(r)), alTail(r), 124}
			}(),
		),
		"l.cvt.f64.i64"(
			func() any {
				f32p := alEqual(dt, "f32")
				r := xaBeWasmOp(src, 126, nil, fx, mc, acc)
				return []any{
					alCons(func() any { if alTruthy(f32p) { return 180 }; return 185 }(), alHead(r)),
					alTail(r),
					func() any { if alTruthy(f32p) { return 125 }; return 124 }(),
				}
			}(),
		),
		"l.cvt.f32.f64"(
			func() any {
				r := xaBeWasmOp(src, 124, nil, fx, mc, acc)
				return []any{alCons(182, alHead(r)), alTail(r), 125}
			}(),
		),
		"l.cvt.f64.f32"(
			func() any {
				r := xaBeWasmOp(src, 125, nil, fx, mc, acc)
				return []any{alCons(187, alHead(r)), alTail(r), 124}
			}(),
		),
		else_(func() any { panic(alCat("xa-be-wasm-push-unary: unexpected op ", op)) }()),
	)
}

// Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`.
func xaBeWasmPushCmp(op any, args any, invertP any, fx any, mc any, acc any) any {
	eff := func() any {
		if (!alTruthy(invertP)) {
			return op
		} else {
			return xaBeWasmStrCase(
				op,
				"l.eq"("l.ne"),
				"l.ne"("l.eq"),
				"l.lt"("l.ge"),
				"l.ge"("l.lt"),
				"l.le"("l.gt"),
				"l.gt"("l.le"),
				"l.ult"("l.uge"),
				"l.uge"("l.ult"),
				"l.ule"("l.ugt"),
				"l.ugt"("l.ule"),
				else_(op),
			)
		}
	}()
	vt := xaBeWasmCmpVt(args, fx)
	a0 := nth(0, args)
	a1 := nth(1, args)
	if (alEqual(eff, "l.eq") && alEq(xaAirVOpTag(a1), alSym("imm-i")) && (xaAirVOpArg1(a1) == 0)) {
		r := xaBeWasmOp(a0, vt, nil, fx, mc, acc)
		return alCons(alCons(func() any { if (vt == 127) { return 69 }; return 80 }(), alHead(r)), alTail(r))
	} else if (alEqual(eff, "l.eq") && alEq(xaAirVOpTag(a0), alSym("imm-i")) && (xaAirVOpArg1(a0) == 0)) {
		r := xaBeWasmOp(a1, vt, nil, fx, mc, acc)
		return alCons(alCons(func() any { if (vt == 127) { return 69 }; return 80 }(), alHead(r)), alTail(r))
	} else {
		r := xaBeWasmOp2(args, vt, fx, mc, acc)
		o64 := xaBeWasmStrCase(
			eff,
			"l.eq"(81),
			"l.ne"(82),
			"l.lt"(83),
			"l.le"(87),
			"l.gt"(85),
			"l.ge"(89),
			"l.ult"(84),
			"l.ule"(88),
			"l.ugt"(86),
			else_(90),
		)
		o32 := xaBeWasmStrCase(
			eff,
			"l.eq"(70),
			"l.ne"(71),
			"l.lt"(72),
			"l.le"(76),
			"l.gt"(74),
			"l.ge"(78),
			"l.ult"(73),
			"l.ule"(77),
			"l.ugt"(75),
			else_(79),
		)
		return alCons(alCons(func() any { if (vt == 127) { return o32 }; return o64 }(), alHead(r)), alTail(r))
	}
}

// Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly.
func xaBeWasmPushBrCond(condOp any, invertP any, fx any, mc any, acc any) any {
	tr := func() any { if alEq(xaAirVOpTag(condOp), alSym("var")) { return xaBeWasmTreeOf(xaAirVOpArg1(condOp), fx) }; return nil }()
	top := func() any { if (tr == nil) { return "" }; return alStr(xaAirInstOp(tr)) }()
	if (alEqual(top, "l.not") &&
		alEqual(xaBeWasmTyname(xaAirVDstType(alHead(xaAirInstDsts(tr)))), "b1")) {
		return xaBeWasmPushBrCond(alHead(xaAirInstArgs(tr)), (!alTruthy(invertP)), fx, mc, acc)
	} else if (alEqual(top, "l.eq") ||
		alEqual(top, "l.ne") ||
		alEqual(top, "l.lt") ||
		alEqual(top, "l.le") ||
		alEqual(top, "l.gt") ||
		alEqual(top, "l.ge") ||
		alEqual(top, "l.ult") ||
		alEqual(top, "l.ule") ||
		alEqual(top, "l.ugt") ||
		alEqual(top, "l.uge")) {
		return xaBeWasmPushCmp(top, xaAirInstArgs(tr), invertP, fx, mc, acc)
	} else {
		r := xaBeWasmOp(condOp, 127, nil, fx, mc, acc)
		return alCons(func() any { if alTruthy(invertP) { return alCons(69, alHead(r)) }; return alHead(r) }(), alTail(r))
	}
}

// Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`.
func xaBeWasmEmitTree(ins any, want any, fx any, mc any, acc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	dt := xaBeWasmTyname(xaAirVDstType(d))
	res := xaBeWasmStrCase(
		op,
		"l.add"(xaBeWasmPushAlu(ins, 124, 106, fx, mc, acc)),
		"l.sub"(xaBeWasmPushAlu(ins, 125, 107, fx, mc, acc)),
		"l.mul"(xaBeWasmPushAlu(ins, 126, 108, fx, mc, acc)),
		"l.and"(xaBeWasmPushAlu(ins, 131, 113, fx, mc, acc)),
		"l.or"(xaBeWasmPushAlu(ins, 132, 114, fx, mc, acc)),
		"l.xor"(xaBeWasmPushAlu(ins, 133, 115, fx, mc, acc)),
		("l.eq"("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))(
			func() any {
				r := xaBeWasmPushCmp(op, args, nil, fx, mc, acc)
				return []any{alHead(r), alTail(r), 127}
			}(),
		),
		("l.shl"("l.shr", "l.sar"))(
			func() any {
				r0 := xaBeWasmOp(nth(0, args), 126, nil, fx, mc, acc)
				zm := xaBeWasmZmask(dt)
				a1 := func() any {
					if (alEqual(op, "l.shr") && (!(zm == nil))) {
						if (zm == 4294967295) {
							return alCons(173, alCons(167, alHead(r0)))
						} else {
							return alCons(131, xaObjWasmI64Const(zm, alHead(r0)))
						}
					} else if (alEqual(op, "l.sar") && (!(zm == nil))) {
						return xaBeWasmWrap(dt, alHead(r0))
					} else {
						return alHead(r0)
					}
				}()
				r1 := xaBeWasmOp(nth(1, args), 126, nil, fx, alTail(r0), a1)
				opc := func() any {
					if alEqual(op, "l.shl") {
						return 134
					} else if alEqual(op, "l.shr") {
						return 136
					} else {
						return 135
					}
				}()
				return []any{xaBeWasmWrap(dt, alCons(opc, alHead(r1))), alTail(r1), 126}
			}(),
		),
		("l.fadd"("l.fsub", "l.fmul", "l.fdiv"))(
			func() any {
				f32p := alEqual(dt, "f32")
				vt := func() any { if alTruthy(f32p) { return 125 }; return 124 }()
				r := xaBeWasmOp2(args, vt, fx, mc, acc)
				opc := xaBeWasmStrCase(
					op,
					"l.fadd"(func() any { if alTruthy(f32p) { return 146 }; return 160 }()),
					"l.fsub"(func() any { if alTruthy(f32p) { return 147 }; return 161 }()),
					"l.fmul"(func() any { if alTruthy(f32p) { return 148 }; return 162 }()),
					else_(func() any { if alTruthy(f32p) { return 149 }; return 163 }()),
				)
				return []any{alCons(opc, alHead(r)), alTail(r), vt}
			}(),
		),
		("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(
			func() any {
				vt := xaBeWasmVt(dt)
				r := xaBeWasmOp(alHead(args), vt, nil, fx, mc, acc)
				return []any{alHead(r), alTail(r), vt}
			}(),
		),
		"l.fix.word"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, acc)
				return []any{
					func() any { if (!(xaAirVGetAttr(xaAirInstAttrs(ins), "tag0") == nil)) { return alHead(r) }; return alCons(131, xaObjWasmI64Const(-8, alHead(r))) }(),
					alTail(r),
					126,
				}
			}(),
		),
		"l.tag"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, acc)
				return []any{alCons(124, xaObjWasmI64Const(xaAirVOpArg1(nth(1, args)), alHead(r))), alTail(r), 126}
			}(),
		),
		"l.addr"(
			func() any {
				r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, acc)
				return []any{alCons(131, xaObjWasmI64Const(-8, alHead(r))), alTail(r), 126}
			}(),
		),
		"l.select"(
			func() any {
				vt := xaBeWasmVt(dt)
				r0 := xaBeWasmOp(nth(1, args), vt, nil, fx, mc, acc)
				r1 := xaBeWasmOp(nth(2, args), vt, nil, fx, alTail(r0), alHead(r0))
				r2 := xaBeWasmOp(nth(0, args), 127, nil, fx, alTail(r1), alHead(r1))
				return []any{xaObjWasmSelect(alHead(r2)), alTail(r2), vt}
			}(),
		),
		"l.rotr32"(
			func() any {
				r0 := xaBeWasmOp(nth(0, args), 127, nil, fx, mc, acc)
				r1 := xaBeWasmOp(nth(1, args), 127, nil, fx, alTail(r0), alHead(r0))
				return []any{
					alCons(func() any { if alEqual(dt, "i32") { return 172 }; return 173 }(), alCons(120, alHead(r1))),
					alTail(r1),
					126,
				}
			}(),
		),
		"l.alloca"(
			func() any {
				off := alGet(alGet(fx, "alloca"), dn)
				return []any{
					func() any { if (off == 0) { return xaBeWasmAsm(acc, lget(alGet(fx, "tlow")), op(173)) }; return xaBeWasmAsm(acc, lget(alGet(fx, "tlow")), op(173), i64(off), op(124)) }(),
					mc,
					126,
				}
			}(),
		),
		"l.sym.addr"(
			func() any {
				lbl := alStr(xaAirVOpArg1(alHead(args)))
				fnm := xaBeWasmCodeLblName(lbl, mc)
				return []any{
					func() any { if (fnm == nil) { return xaBeWasmAddr64(lbl, 0, acc) }; return alCons([]any{alSym("tslot"), fnm}, acc) }(),
					mc,
					126,
				}
			}(),
		),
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
		)(
			func() any {
				r := xaBeWasmPushVbin(ins, op, fx, mc, acc)
				return []any{alHead(r), alTail(r), 123}
			}(),
		),
		"v.sqrt"(
			func() any {
				r := xaBeWasmPushVsqrt(ins, fx, mc, acc)
				return []any{alHead(r), alTail(r), 123}
			}(),
		),
		else_(xaBeWasmPushUnary(ins, op, fx, mc, acc)),
	)
	return alCons(xaBeWasmConv(nth(2, res), want, nth(0, res)), nth(1, res))
}

// Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body.
// local
func xaBeWasmPeepCount(xs any, gc any, sc any, tc any) any {
	if (xs == nil) {
		return []any{gc, sc, tc}
	} else if pairp(alHead(xs)) {
		return xaBeWasmPeepCount(alTail(xs), gc, sc, tc)
	} else if (alHead(xs) == 32) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r)
		c := alGet(gc, idx)
		return xaBeWasmPeepCount(
			alTail(r),
			alPut(gc, idx, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			sc,
			tc,
		)
	} else if (alHead(xs) == 33) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r)
		c := alGet(sc, idx)
		return xaBeWasmPeepCount(
			alTail(r),
			gc,
			alPut(sc, idx, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			tc,
		)
	} else if (alHead(xs) == 34) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r)
		c := alGet(tc, idx)
		return xaBeWasmPeepCount(
			alTail(r),
			gc,
			sc,
			alPut(tc, idx, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
		)
	} else {
		return xaBeWasmPeepCount(alHead(xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil)), gc, sc, tc)
	}
}

// Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls).
func xaBeWasmDietStubSpecs() any {
	return []any{
		[]any{"__wasm_pro_nat", []any{"i32"}, nil, []any{127}, nil},
		[]any{"__wasm_pro_nat_ng", []any{"i32"}, nil, []any{127}, nil},
		[]any{"__wasm_epi_ssp", []any{"i32"}, nil, []any{127}, nil},
		[]any{"__wasm_pro_ssp384", nil, nil, nil, nil},
		[]any{"__wasm_pro_ssp384_ng", nil, nil, nil, nil},
		[]any{"__wasm_epi_ssp384", nil, nil, nil, nil},
		[]any{"__wasm_ld32", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld32_o", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_st32", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
		[]any{"__wasm_st32_o", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{
			"__wasm_ld64_x8",
			[]any{"i64", "i64", "i64"},
			[]any{"i64"},
			[]any{126, 126, 126},
			[]any{126},
		},
		[]any{"__wasm_st64_x8", []any{"i64", "i64", "i64", "i64"}, nil, []any{126, 126, 126, 126}, nil},
		[]any{"__wasm_ld64_x8_11", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_st64_x8_11", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{
			"__wasm_ld32_x4",
			[]any{"i64", "i64", "i64"},
			[]any{"i64"},
			[]any{126, 126, 126},
			[]any{126},
		},
		[]any{"__wasm_st32_x4", []any{"i64", "i64", "i64", "i64"}, nil, []any{126, 126, 126, 126}, nil},
		[]any{"__wasm_ld32_x4_11", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_st32_x4_11", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{"__wasm_ld8u", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_ld8u_o", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_ld8_x1_14", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_ld8u_x1_14", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_ld8_x1_11", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_ld8u_x1_11", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_st8_x1_11", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{"__wasm_st8_x1_19", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{"__wasm_tag1_ne", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_tag1_eq", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_tag5_ne", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_tag5_eq", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_tag2_ne", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_tag2_eq", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_vec_wr", []any{"i64"}, []any{"i64"}, []any{126}, []any{126}},
		[]any{"__wasm_shl3_ovf", []any{"i64"}, []any{"i32", "i64"}, []any{126}, []any{127, 126}},
		[]any{"__wasm_shl3_ok", []any{"i64"}, []any{"i32", "i64"}, []any{126}, []any{127, 126}},
		[]any{"__wasm_sdiv", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_udiv", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_srem", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_urem", []any{"i64", "i64"}, []any{"i64"}, []any{126, 126}, []any{126}},
		[]any{"__wasm_f64_to_i64", []any{"f64"}, []any{"i64"}, []any{124}, []any{126}},
		[]any{"__wasm_memcpy", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{"__wasm_memset", []any{"i64", "i32", "i64"}, nil, []any{126, 127, 126}, nil},
		[]any{"__wasm_chk32", []any{"i64"}, []any{"i32"}, []any{126}, []any{127}},
		[]any{"__wasm_chk32_off", []any{"i64", "i64"}, []any{"i32"}, []any{126, 126}, []any{127}},
		[]any{
			"rt_wasm_qs_unpack",
			[]any{"i32", "i32", "i32", "i32", "i32", "i32"},
			nil,
			[]any{127, 127, 127, 127, 127, 127},
			nil,
		},
		[]any{"__wasm_r0", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r1", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r2", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r3", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r4", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r5", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r6", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r7", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r8", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r9", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r10", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r11", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r12", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r13", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r14", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_r15", nil, []any{"i64"}, nil, []any{126}},
		[]any{"__wasm_w0", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w1", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w2", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w3", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w4", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w5", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w6", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w7", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w8", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w9", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w10", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w11", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w12", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w13", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w14", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_w15", []any{"i64"}, nil, []any{126}, nil},
		[]any{"__wasm_r01", nil, []any{"i64", "i64"}, nil, []any{126, 126}},
		[]any{"__wasm_r012", nil, []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}},
		[]any{"__wasm_r23", nil, []any{"i64", "i64"}, nil, []any{126, 126}},
		[]any{"__wasm_w01", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
		[]any{"__wasm_w012", []any{"i64", "i64", "i64"}, nil, []any{126, 126, 126}, nil},
		[]any{"__wasm_w23", []any{"i64", "i64"}, nil, []any{126, 126}, nil},
	}
}

// Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`.
// local
func xaBeWasmRslotBody(k any) any {
	return []any{nil, xaBeWasmAsm(nil, gget(xaBeWasmGTsb()), mem(41, 3, alWrap((8 * k))))}
}

// Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`.
// local
func xaBeWasmWslotBody(k any) any {
	return []any{nil, xaBeWasmAsm(nil, gget(xaBeWasmGTsb()), lget(0), mem(55, 3, alWrap((8 * k))))}
}

// Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`).
func xaBeWasmSlotFidxMap(pfx any, k any, lim any, mc any, m any) any {
	if (k >= lim) {
		return m
	} else {
		info := xaBeWasmFnInfo(alCat(pfx, alStr(k)), mc)
		return xaBeWasmSlotFidxMap(
			pfx,
			alWrap((k + 1)),
			lim,
			mc,
			func() any { if (info == nil) { return m }; return alPut(m, k, nth(0, info)) }(),
		)
	}
}

// Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns.
// local
func xaBeWasmProNatBody(ng any, mc any) any {
	lim := func() any { if alTruthy(ng) { return xaBeWasmShadowLoMc(mc) }; return xaBeWasmShadowSoftMc(mc) }()
	err := func() any { if (alTruthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) == nil)) { return "rt_wasm_stack_trap" }; return "rt_sb_stack_err" }()
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGSsp()),
			lget(0),
			op(173),
			op(125),
			ltee(1),
			i64(lim),
			op(83),
			trapIf(err, mc),
			lget(1),
			gset(xaBeWasmGSsp()),
		),
	}
}

// Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns.
// local
func xaBeWasmProSsp384Body(ng any, mc any) any {
	lim := func() any { if alTruthy(ng) { return xaBeWasmShadowLoMc(mc) }; return xaBeWasmShadowSoftMc(mc) }()
	err := func() any { if (alTruthy(ng) || (xaBeWasmFnInfo("rt_sb_stack_err", mc) == nil)) { return "rt_wasm_stack_trap" }; return "rt_sb_stack_err" }()
	return []any{
		[]any{126},
		xaBeWasmAsm(
			nil,
			gget(xaBeWasmGSsp()),
			i64(384),
			op(125),
			ltee(0),
			i64(lim),
			op(83),
			trapIf(err, mc),
			lget(0),
			gset(xaBeWasmGSsp()),
		),
	}
}

// Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`).
func xaBeWasmDietStubBody(nm any, mc any) any {
	return xaBeWasmStrCase(
		nm,
		"rt_wasm_qs_unpack"(xaBeWasmQsUnpackBody()),
		"__wasm_r0"(xaBeWasmRslotBody(0)),
		"__wasm_r1"(xaBeWasmRslotBody(1)),
		"__wasm_r2"(xaBeWasmRslotBody(2)),
		"__wasm_r3"(xaBeWasmRslotBody(3)),
		"__wasm_r4"(xaBeWasmRslotBody(4)),
		"__wasm_r5"(xaBeWasmRslotBody(5)),
		"__wasm_r6"(xaBeWasmRslotBody(6)),
		"__wasm_r7"(xaBeWasmRslotBody(7)),
		"__wasm_r8"(xaBeWasmRslotBody(8)),
		"__wasm_r9"(xaBeWasmRslotBody(9)),
		"__wasm_r10"(xaBeWasmRslotBody(10)),
		"__wasm_r11"(xaBeWasmRslotBody(11)),
		"__wasm_r12"(xaBeWasmRslotBody(12)),
		"__wasm_r13"(xaBeWasmRslotBody(13)),
		"__wasm_r14"(xaBeWasmRslotBody(14)),
		"__wasm_r15"(xaBeWasmRslotBody(15)),
		"__wasm_w0"(xaBeWasmWslotBody(0)),
		"__wasm_w1"(xaBeWasmWslotBody(1)),
		"__wasm_w2"(xaBeWasmWslotBody(2)),
		"__wasm_w3"(xaBeWasmWslotBody(3)),
		"__wasm_w4"(xaBeWasmWslotBody(4)),
		"__wasm_w5"(xaBeWasmWslotBody(5)),
		"__wasm_w6"(xaBeWasmWslotBody(6)),
		"__wasm_w7"(xaBeWasmWslotBody(7)),
		"__wasm_w8"(xaBeWasmWslotBody(8)),
		"__wasm_w9"(xaBeWasmWslotBody(9)),
		"__wasm_w10"(xaBeWasmWslotBody(10)),
		"__wasm_w11"(xaBeWasmWslotBody(11)),
		"__wasm_w12"(xaBeWasmWslotBody(12)),
		"__wasm_w13"(xaBeWasmWslotBody(13)),
		"__wasm_w14"(xaBeWasmWslotBody(14)),
		"__wasm_w15"(xaBeWasmWslotBody(15)),
		"__wasm_r01"(xaBeWasmRslot2Body(0, 1)),
		"__wasm_r012"(xaBeWasmRslot3Body(0, 1, 2)),
		"__wasm_r23"(xaBeWasmRslot2Body(2, 3)),
		"__wasm_w01"(xaBeWasmWslot2Body(0, 1)),
		"__wasm_w012"(xaBeWasmWslot3Body(0, 1, 2)),
		"__wasm_w23"(xaBeWasmWslot2Body(2, 3)),
		"__wasm_pro_nat"(xaBeWasmProNatBody(nil, mc)),
		"__wasm_pro_nat_ng"(xaBeWasmProNatBody(true, mc)),
		"__wasm_epi_ssp"(
			[]any{
				nil,
				xaBeWasmAsm(nil, gget(xaBeWasmGSsp()), lget(0), op(173), op(124), gset(xaBeWasmGSsp())),
			},
		),
		"__wasm_pro_ssp384"(xaBeWasmProSsp384Body(nil, mc)),
		"__wasm_pro_ssp384_ng"(xaBeWasmProSsp384Body(true, mc)),
		"__wasm_epi_ssp384"([]any{nil, xaBeWasmAsm(nil, gget(xaBeWasmGSsp()), i64(384), op(124), gset(xaBeWasmGSsp()))}),
		"__wasm_ld32"(xaBeWasmLdKBody(0, 4, 52, 2, mc)),
		"__wasm_ld32_o"(xaBeWasmLdOBody(4, 52, 2, mc)),
		"__wasm_st32"(xaBeWasmStKBody(0, 4, 62, 2, mc)),
		"__wasm_st32_o"(xaBeWasmStOBody(4, 62, 2, mc)),
		"__wasm_ld64_x8"(xaBeWasmLdxOBody(3, 8, 41, 3, mc)),
		"__wasm_st64_x8"(xaBeWasmStxOBody(3, 8, 55, 3, mc)),
		"__wasm_ld64_x8_11"(xaBeWasmLdxKBody(3, 11, 8, 41, 3, mc)),
		"__wasm_st64_x8_11"(xaBeWasmStxKBody(3, 11, 8, 55, 3, mc)),
		"__wasm_ld32_x4"(xaBeWasmLdxOBody(2, 4, 52, 2, mc)),
		"__wasm_st32_x4"(xaBeWasmStxOBody(2, 4, 62, 2, mc)),
		"__wasm_ld32_x4_11"(xaBeWasmLdxKBody(2, 11, 4, 52, 2, mc)),
		"__wasm_st32_x4_11"(xaBeWasmStxKBody(2, 11, 4, 62, 2, mc)),
		"__wasm_ld8u"(xaBeWasmLdKBody(0, 1, 49, 0, mc)),
		"__wasm_ld8u_o"(xaBeWasmLdOBody(1, 49, 0, mc)),
		"__wasm_ld8_x1_14"(xaBeWasmLdxKBody(0, 14, 1, 48, 0, mc)),
		"__wasm_ld8u_x1_14"(xaBeWasmLdxKBody(0, 14, 1, 49, 0, mc)),
		"__wasm_ld8_x1_11"(xaBeWasmLdxKBody(0, 11, 1, 48, 0, mc)),
		"__wasm_ld8u_x1_11"(xaBeWasmLdxKBody(0, 11, 1, 49, 0, mc)),
		"__wasm_st8_x1_11"(xaBeWasmStxKBody(0, 11, 1, 60, 0, mc)),
		"__wasm_st8_x1_19"(xaBeWasmStxKBody(0, 19, 1, 60, 0, mc)),
		"__wasm_tag1_ne"(xaBeWasmTagChkBody(1, 82)),
		"__wasm_tag1_eq"(xaBeWasmTagChkBody(1, 81)),
		"__wasm_tag5_ne"(xaBeWasmTagChkBody(5, 82)),
		"__wasm_tag5_eq"(xaBeWasmTagChkBody(5, 81)),
		"__wasm_tag2_ne"(xaBeWasmTagChkBody(2, 82)),
		"__wasm_tag2_eq"(xaBeWasmTagChkBody(2, 81)),
		"__wasm_vec_wr"(xaBeWasmVecWrBody(mc)),
		"__wasm_shl3_ovf"(xaBeWasmShl3ChkBody(82)),
		"__wasm_shl3_ok"(xaBeWasmShl3ChkBody(81)),
		"__wasm_udiv"(
			[]any{
				nil,
				xaBeWasmAsm(nil, lget(1), op(80), trapIf("rt_div_zero", mc), lget(0), lget(1), op(128)),
			},
		),
		"__wasm_urem"(
			[]any{
				nil,
				xaBeWasmAsm(nil, lget(1), op(80), trapIf("rt_div_zero", mc), lget(0), lget(1), op(130)),
			},
		),
		"__wasm_sdiv"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(1),
					op(80),
					trapIf("rt_div_zero", mc),
					lget(1),
					i64(-1),
					op(81),
					if_(126),
					i64(0),
					lget(0),
					op(125),
					else_(),
					lget(0),
					lget(1),
					op(127),
					end(),
				),
			},
		),
		"__wasm_srem"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(1),
					op(80),
					trapIf("rt_div_zero", mc),
					lget(1),
					i64(-1),
					op(81),
					if_(126),
					i64(0),
					else_(),
					lget(0),
					lget(1),
					op(129),
					end(),
				),
			},
		),
		"__wasm_f64_to_i64"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(0),
					lget(0),
					op(97),
					lget(0),
					f64b(-4332462841530417152),
					op(102),
					op(113),
					lget(0),
					f64b(4890909195324358656),
					op(99),
					op(113),
					if_(126),
					lget(0),
					op(176),
					else_(),
					i64(-9223372036854775808),
					end(),
				),
			},
		),
		"__wasm_memcpy"(
			[]any{
				[]any{126},
				xaBeWasmAsm(
					nil,
					lget(2),
					i64(0),
					op(85),
					if_(64),
					lget(2),
					gget(xaBeWasmGMemlim()),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					gget(xaBeWasmGMemlim()),
					lget(2),
					op(125),
					ltee(3),
					lget(0),
					i64(4096),
					op(125),
					op(84),
					trapIf("rt_wasm_oob_trap", mc),
					lget(1),
					i64(4096),
					op(125),
					lget(3),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					op(167),
					lget(1),
					op(167),
					lget(2),
					op(167),
					mcopy(),
					end(),
				),
			},
		),
		"__wasm_memset"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(2),
					i64(0),
					op(85),
					if_(64),
					lget(2),
					gget(xaBeWasmGMemlim()),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					i64(4096),
					op(125),
					gget(xaBeWasmGMemlim()),
					lget(2),
					op(125),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					op(167),
					lget(1),
					lget(2),
					op(167),
					mfill(),
					end(),
				),
			},
		),
		"__wasm_chk32"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(0),
					i64(4096),
					op(125),
					gget(xaBeWasmGLim(16)),
					i64(16),
					op(125),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					op(167),
				),
			},
		),
		"__wasm_chk32_off"(
			[]any{
				nil,
				xaBeWasmAsm(
					nil,
					lget(0),
					lget(1),
					op(125),
					gget(xaBeWasmGLim(16)),
					i64(16),
					op(125),
					op(86),
					trapIf("rt_wasm_oob_trap", mc),
					lget(0),
					op(167),
				),
			},
		),
		else_(func() any { panic(alCat("xa-be-wasm: no stub body for ", nm)) }()),
	)
}

// Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`.
func xaBeWasmDivremNorm(unsigned any, dt any, zm any, acc any) any {
	if (alTruthy(unsigned) && alTruthy(zm)) {
		if (zm == 4294967295) {
			return alCons(173, alCons(167, acc))
		} else {
			return alCons(131, xaObjWasmI64Const(zm, acc))
		}
	} else if ((!alTruthy(unsigned)) && alTruthy(zm)) {
		return xaBeWasmWrap(dt, acc)
	} else {
		return acc
	}
}

// Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub.
func xaBeWasmDivremDiet(ins any, kind any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := alHead(xaAirInstDsts(ins))
	dt := xaBeWasmTyname(xaAirVDstType(d))
	zm := xaBeWasmZmask(dt)
	unsigned := (alEqual(kind, "udiv") || alEqual(kind, "urem"))
	bop := nth(1, args)
	immK0 := func() any { if alEq(xaAirVOpTag(bop), alSym("imm-i")) { return xaAirVOpArg1(bop) }; return nil }()
	immK := func() any {
		if (!numberp(immK0)) {
			return nil
		} else if (alTruthy(unsigned) && alTruthy(zm)) {
			return alMod(immK0, (zm + 1))
		} else if alTruthy(unsigned) {
			return alMod(immK0, alBigInt("18446744073709551616"))
		} else {
			return xaBeWasmPconstWrap(immK0, dt)
		}
	}()
	safeImm := alAnd(
		numberp(immK),
		func() any {
			return alAnd(
				(!(immK == 0)),
				func() any {
					return alOr(unsigned, func() any { return (!(immK == -1)) })
				},
			)
		},
	)
	stubNm := alCat("__wasm_", kind)
	stubInfo := xaBeWasmFnInfo(stubNm, mc)
	r0 := xaBeWasmOp(nth(0, args), 126, nil, fx, mc, acc)
	a0 := xaBeWasmDivremNorm(unsigned, dt, zm, alHead(r0))
	if alTruthy(safeImm) {
		opc := xaBeWasmStrCase(kind, "sdiv"(127), "udiv"(128), "srem"(129), else_(130))
		return alCons(xaBeWasmSet(
			xaAirVDstName(d),
			126,
			fx,
			xaBeWasmWrap(dt, alCons(opc, xaObjWasmI64Const(immK, a0))),
		), alTail(r0))
	} else if (!(stubInfo == nil)) {
		r1 := xaBeWasmOp(bop, 126, nil, fx, alTail(r0), a0)
		a1 := xaBeWasmDivremNorm(unsigned, dt, zm, alHead(r1))
		return alCons(xaBeWasmSet(xaAirVDstName(d), 126, fx, xaBeWasmWrap(dt, xaObjWasmCall(nth(0, stubInfo), a1))), alTail(r1))
	} else {
		return xaBeWasmDivremFallback(ins, kind, fx, mc, acc)
	}
}

// Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general).
func xaBeWasmEmitLoadxDiet(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	dsk := xaBeWasmSlotOf(dn, fx)
	a0 := xaBeWasmSlotPre(dsk, fx, acc)
	mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
	scale := nth(2, rest)
	off := func() any { if (xaListLen(rest) >= 4) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
	sk := func() any { if alEq(xaAirVOpTag(scale), alSym("imm-i")) { return xaAirVOpArg1(scale) }; return 0 }()
	ok := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaAirVOpArg1(off) }; return nil }()
	spec := xaBeWasmLdxSpecStub(mty, sk, ok, mc)
	stub := func() any { if (!(spec == nil)) { return nil }; return xaBeWasmLdxGenStub(mty, sk, mc) }()
	if (!(spec == nil)) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, a0)
		r1 := xaBeWasmOp(nth(1, rest), 126, nil, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmSetPre(dn, dsk, 126, fx, xaObjWasmCall(nth(0, spec), alHead(r1))), alTail(r1))
	} else if (!(stub == nil)) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, a0)
		r1 := xaBeWasmOp(nth(1, rest), 126, nil, fx, alTail(r0), alHead(r0))
		r2 := xaBeWasmOp(off, 126, nil, fx, alTail(r1), alHead(r1))
		return alCons(xaBeWasmSetPre(dn, dsk, 126, fx, xaObjWasmCall(nth(0, stub), alHead(r2))), alTail(r2))
	} else if (!(xaBeWasmFnInfo("__wasm_chk8", mc) == nil)) {
		r := xaBeWasmAddrx(nth(0, rest), nth(1, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, a0)
		return alCons(xaBeWasmSetPre(dn, dsk, xaBeWasmMemVt(mty), fx, xaBeWasmLoadTy(mty, alHead(r))), alTail(r))
	} else {
		r := xaBeWasmAddrxB(nth(0, rest), nth(1, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, a0)
		return alCons(xaBeWasmSetPre(
			dn,
			dsk,
			xaBeWasmMemVt(mty),
			fx,
			xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), alHead(r)),
		), alTail(r))
	}
}

// Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`.
func xaBeWasmFcmpDiet(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	hasPred := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
	p0 := func() any { if alTruthy(hasPred) { return stringDowncase(xaAirVOpArg1(alHead(args))) }; return "eq" }()
	pred := xaBeWasmStrCase(
		p0,
		"=="("eq"),
		"!="("une"),
		"<"("olt"),
		"<="("ole"),
		">"("ogt"),
		">="("oge"),
		else_(p0),
	)
	rem := func() any { if alTruthy(hasPred) { return alTail(args) }; return args }()
	f32p := (alEqual(xaBeWasmOpty(nth(0, rem), fx), "f32") || alEqual(xaBeWasmOpty(nth(1, rem), fx), "f32"))
	vt := func() any { if alTruthy(f32p) { return 125 }; return 124 }()
	o := func() any { if alTruthy(f32p) { return -6 }; return 0 }()
	dn := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	if (alEqual(pred, "eq") ||
		alEqual(pred, "oeq") ||
		alEqual(pred, "ne") ||
		alEqual(pred, "une") ||
		alEqual(pred, "lt") ||
		alEqual(pred, "olt") ||
		alEqual(pred, "gt") ||
		alEqual(pred, "ogt") ||
		alEqual(pred, "le") ||
		alEqual(pred, "ole") ||
		alEqual(pred, "ge") ||
		alEqual(pred, "oge") ||
		alEqual(pred, "ult") ||
		alEqual(pred, "ule") ||
		alEqual(pred, "ugt") ||
		alEqual(pred, "uge")) {
		r := xaBeWasmOp2(rem, vt, fx, mc, acc)
		a2 := xaBeWasmStrCase(
			pred,
			"eq"("oeq")(alCons((97 + o), alHead(r))),
			"ne"("une")(alCons((98 + o), alHead(r))),
			"lt"("olt")(alCons((99 + o), alHead(r))),
			"gt"("ogt")(alCons((100 + o), alHead(r))),
			"le"("ole")(alCons((101 + o), alHead(r))),
			"ge"("oge")(alCons((102 + o), alHead(r))),
			"ult"(alCons(69, alCons((102 + o), alHead(r)))),
			"ule"(alCons(69, alCons((100 + o), alHead(r)))),
			"ugt"(alCons(69, alCons((101 + o), alHead(r)))),
			else_(alCons(69, alCons((99 + o), alHead(r)))),
		)
		return alCons(xaBeWasmSet(dn, 127, fx, a2), alTail(r))
	} else if ((alEqual(pred, "ord") || alEqual(pred, "uno")) && alEqual(nth(0, rem), nth(1, rem))) {
		tf := func() any { if alTruthy(f32p) { return alGet(fx, "tg") }; return alGet(fx, "tf") }()
		r0 := xaBeWasmOp(nth(0, rem), vt, nil, fx, mc, acc)
		a1 := xaBeWasmAsm(
			alHead(r0),
			ltee(tf),
			lget(tf),
			cons((func() any { if alEqual(pred, "ord") { return 97 }; return 98 }() + o)),
		)
		return alCons(xaBeWasmSet(dn, 127, fx, a1), alTail(r0))
	} else {
		tf := func() any { if alTruthy(f32p) { return alGet(fx, "tg") }; return alGet(fx, "tf") }()
		tf2 := func() any { if alTruthy(f32p) { return alGet(fx, "tg2") }; return alGet(fx, "tf2") }()
		r0 := xaBeWasmOp(nth(0, rem), vt, nil, fx, mc, acc)
		a0 := xaObjWasmLocalSet(tf, alHead(r0))
		r1 := xaBeWasmOp(nth(1, rem), vt, nil, fx, alTail(r0), a0)
		a1 := xaObjWasmLocalSet(tf2, alHead(r1))
		ord := xaBeWasmAsm(
			nil,
			lget(tf),
			lget(tf),
			cons((97 + o)),
			lget(tf2),
			lget(tf2),
			cons((97 + o)),
			cons(113),
		)
		one := xaBeWasmAsm(
			nil,
			lget(tf),
			lget(tf2),
			cons((99 + o)),
			lget(tf),
			lget(tf2),
			cons((100 + o)),
			cons(114),
		)
		a2 := xaBeWasmStrCase(
			pred,
			"ord"(xaBeWasmAccAppend(ord, a1)),
			"uno"(xaBeWasmAccAppend(alCons(69, ord), a1)),
			"one"(xaBeWasmAccAppend(one, a1)),
			"ueq"(xaBeWasmAccAppend(alCons(69, one), a1)),
			else_(func() any { panic(alCat("unsupported on wasm32: fcmp predicate ", pred)) }()),
		)
		return alCons(xaBeWasmSet(dn, 127, fx, a2), alTail(r1))
	}
}

// Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general).
func xaBeWasmEmitStorexDiet(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	n := xaListLen(rest)
	vop := nth(alWrap((n - 1)), rest)
	scale := nth(2, rest)
	off := func() any { if (n >= 5) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
	mty := func() any { if (ty == nil) { return xaBeWasmOpty(vop, fx) }; return ty }()
	sk := func() any { if alEq(xaAirVOpTag(scale), alSym("imm-i")) { return xaAirVOpArg1(scale) }; return 0 }()
	ok := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaAirVOpArg1(off) }; return nil }()
	spec := xaBeWasmStxSpecStub(mty, sk, ok, mc)
	stub := func() any { if (!(spec == nil)) { return nil }; return xaBeWasmStxGenStub(mty, sk, mc) }()
	if (!(spec == nil)) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, acc)
		r1 := xaBeWasmOp(nth(1, rest), 126, nil, fx, alTail(r0), alHead(r0))
		r2 := xaBeWasmOp(vop, 126, nil, fx, alTail(r1), alHead(r1))
		return alCons(xaObjWasmCall(nth(0, spec), alHead(r2)), alTail(r2))
	} else if (!(stub == nil)) {
		r0 := xaBeWasmOp(nth(0, rest), 126, nil, fx, mc, acc)
		r1 := xaBeWasmOp(nth(1, rest), 126, nil, fx, alTail(r0), alHead(r0))
		r2 := xaBeWasmOp(off, 126, nil, fx, alTail(r1), alHead(r1))
		r3 := xaBeWasmOp(vop, 126, nil, fx, alTail(r2), alHead(r2))
		return alCons(xaObjWasmCall(nth(0, stub), alHead(r3)), alTail(r3))
	} else if (!(xaBeWasmFnInfo("__wasm_chk8", mc) == nil)) {
		r0 := xaBeWasmAddrx(nth(0, rest), nth(1, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTy(mty, alHead(r1)), alTail(r1))
	} else {
		r0 := xaBeWasmAddrxB(nth(0, rest), nth(1, rest), scale, off, xaBeWasmMemWidth(mty), fx, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), alHead(r1)), alTail(r1))
	}
}

// True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting.
// local
func xaBeWasmW256InstOkP(ins any, valtbl any, mc any) any {
	op := alStr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	d0 := func() any { if pairp(ds) { return alHead(ds) }; return nil }()
	dty := func() any { if (d0 == nil) { return nil }; return xaAirVDstType(d0) }()
	hasW := alOr(xaBeA64VWideTyP(dty), func() any { return xaBeA64VWideOpsP(xaAirInstArgs(ins), valtbl) })
	if (!alTruthy(hasW)) {
		return true
	} else if (alEqual(op, "v.div") || alEqual(op, "v.sqrt")) {
		return alAnd(pairp(dty), func() any { return xaBeWasmVflP(alStr(nth(1, dty))) })
	} else if alEqual(op, "v.fma") {
		if (pairp(dty) && alTruthy(xaBeWasmVflP(alStr(nth(1, dty))))) {
			return (!(xaBeWasmFnInfo(xaBeWasmFmaHelper(alEqual(alStr(nth(1, dty)), "f32"), nil), mc) == nil))
		} else {
			return true
		}
	} else {
		return true
	}
}

// Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block.
// local
func xaBeWasmW256InstsOkP(insts any, i any, n any, valtbl any, mc any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaBeWasmW256InstOkP(xaAirVInstAt(insts, i), valtbl, mc)) {
		return xaBeWasmW256InstsOkP(insts, alWrap((i + 1)), n, valtbl, mc)
	} else {
		return nil
	}
}

// Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization.
// local
func xaBeWasmW256BlksOkP(blks any, b any, nb any, valtbl any, mc any) any {
	if (b >= nb) {
		return true
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, b))
		if alTruthy(xaBeWasmW256InstsOkP(insts, 0, xaAirVNinsts(insts), valtbl, mc)) {
			return xaBeWasmW256BlksOkP(blks, alWrap((b + 1)), nb, valtbl, mc)
		} else {
			return nil
		}
	}
}

// Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
// failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
func xaBeWasmW256Fn(fn any, mc any) any {
	if (!alTruthy(xaAirOptLvAvx2P(fn))) {
		return fn
	} else {
		blks := xaAirFnBlocks(fn)
		if alTruthy(xaBeWasmW256BlksOkP(blks, 0, xaAirVNblks(blks), xaAirFnValtbl(fn), mc)) {
			return xaBeA64NeonW256Fn(fn)
		} else {
			return xaAirOptLvAvx2StripFn(fn)
		}
	}
}

// True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching.
// local
func xaBeWasmVpairI64OpP(op any, lvt any) any {
	tg := xaAirVOpTag(op)
	return alOr(
		alEq(tg, alSym("imm-i")),
		func() any {
			return alAnd(
				alEq(tg, alSym("var")),
				func() any {
					return func() any {
						v := alGet(lvt, xaAirVOpArg1(op))
						return ((v == nil) || (v == 126))
					}()
				},
			)
		},
	)
}

// Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`).
// local
func xaBeWasmVpairBlkAdd16(insts any, i any, n any, lvt any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		m1 := func() any {
			if (alEqual(op, "l.add") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				alEqual(xaBeWasmTyname(xaAirVDstType(alHead(ds))), "i64") &&
				pairp(args) &&
				pairp(alTail(args))) {
				a0 := nth(0, args)
				a1 := nth(1, args)
				dn := xaAirVDstName(alHead(ds))
				if (alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
					(xaAirVOpArg1(a1) == 16) &&
					alTruthy(xaBeWasmVpairI64OpP(a0, lvt))) {
					return alPut(m, dn, a0)
				} else if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					(xaAirVOpArg1(a0) == 16) &&
					alTruthy(xaBeWasmVpairI64OpP(a1, lvt))) {
					return alPut(m, dn, a1)
				} else {
					return m
				}
			} else {
				return m
			}
		}()
		return xaBeWasmVpairBlkAdd16(insts, alWrap((i + 1)), n, lvt, m1)
	}
}

// True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition.
// local
func xaBeWasmVpairOff16P(off0 any, off1 any, add16 any) any {
	if (alEq(xaAirVOpTag(off0), alSym("imm-i")) && alEq(xaAirVOpTag(off1), alSym("imm-i"))) {
		k0 := xaAirVOpArg1(off0)
		k1 := xaAirVOpArg1(off1)
		return ((k0 >= -9223372036854775808) && (k0 <= 9223372036854775791) && (k1 == (k0 + 16)))
	} else if alEq(xaAirVOpTag(off1), alSym("var")) {
		src := alGet(add16, xaAirVOpArg1(off1))
		return ((!(src == nil)) && alEqual(src, off0))
	} else {
		return nil
	}
}

// True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair.
// local
func xaBeWasmVpairMatchP(ins0 any, ins1 any, add16 any, valtbl any) any {
	op0 := alStr(xaAirInstOp(ins0))
	op1 := alStr(xaAirInstOp(ins1))
	a0 := xaAirInstArgs(ins0)
	a1 := xaAirInstArgs(ins1)
	if (alEqual(op0, "v.load") && alEqual(op1, "v.load")) {
		d0 := alHead(xaAirInstDsts(ins0))
		d1 := alHead(xaAirInstDsts(ins1))
		return alAnd(
			alEqual(nth(1, a0), nth(1, a1)),
			func() any {
				return alAnd(
					xaBeWasmVpairOff16P(nth(2, a0), nth(2, a1), add16),
					func() any {
						return alAnd(
							xaBeWasmV128TyP(xaAirVDstType(d0)),
							func() any {
								return alAnd(
									xaBeWasmV128TyP(xaAirVDstType(d1)),
									func() any {
										return (!(alEqual(xaAirVDstName(d0), xaAirVDstName(d1))))
									},
								)
							},
						)
					},
				)
			},
		)
	} else if (alEqual(op0, "v.store") && alEqual(op1, "v.store")) {
		return alAnd(
			alEqual(nth(1, a0), nth(1, a1)),
			func() any {
				return alAnd(
					xaBeWasmVpairOff16P(nth(2, a0), nth(2, a1), add16),
					func() any {
						return alAnd(
							xaBeWasmV128TyP(xaAirVOpType(nth(3, a0), valtbl)),
							func() any {
								return xaBeWasmV128TyP(xaAirVOpType(nth(3, a1), valtbl))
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

// Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses.
// local
func xaBeWasmVpairScanInsts(insts any, i any, n any, bi any, add16 any, valtbl any, ppos any, fused any) any {
	if (i >= n) {
		return alCons(ppos, fused)
	} else if ((alWrap((i + 1)) < n) &&
		alTruthy(xaBeWasmVpairMatchP(xaAirVInstAt(insts, i), xaAirVInstAt(insts, alWrap((i + 1))), add16, valtbl))) {
		off1 := nth(2, xaAirInstArgs(xaAirVInstAt(insts, alWrap((i + 1)))))
		v1 := func() any { if alEq(xaAirVOpTag(off1), alSym("var")) { return xaAirVOpArg1(off1) }; return nil }()
		fused1 := func() any {
			if ((!(v1 == nil)) && (!(alGet(add16, v1) == nil))) {
				c := alGet(fused, v1)
				return alPut(fused, v1, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
			} else {
				return fused
			}
		}()
		return xaBeWasmVpairScanInsts(
			insts,
			alWrap((i + 2)),
			n,
			bi,
			add16,
			valtbl,
			alPut(ppos, alWrap((alWrap((bi * 4294967296)) + i)), true),
			fused1,
		)
	} else {
		return xaBeWasmVpairScanInsts(insts, alWrap((i + 1)), n, bi, add16, valtbl, ppos, fused)
	}
}

// Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`.
// local
func xaBeWasmVpairScanBlks(blks any, bi any, nb any, lvt any, valtbl any, ppos any, fused any) any {
	if (bi >= nb) {
		return alCons(ppos, fused)
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		n := xaAirVNinsts(insts)
		add16 := xaBeWasmVpairBlkAdd16(insts, 0, n, lvt, map[any]any{})
		r := xaBeWasmVpairScanInsts(insts, 0, n, bi, add16, valtbl, ppos, fused)
		return xaBeWasmVpairScanBlks(blks, alWrap((bi + 1)), nb, lvt, valtbl, alHead(r), alTail(r))
	}
}

// Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses.
// local
func xaBeWasmVpairDead(ks any, fused any, uses any, srm any, slots any, dead any) any {
	if (ks == nil) {
		return dead
	} else {
		k := alHead(ks)
		ok := (alEqual(alGet(fused, k), alGet(uses, k)) && (alGet(srm, k) == nil) && (alGet(slots, k) == nil))
		return xaBeWasmVpairDead(
			alTail(ks),
			fused,
			uses,
			srm,
			slots,
			func() any { if alTruthy(ok) { return alPut(dead, k, true) }; return dead }(),
		)
	}
}

// Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`.
func xaBeWasmVpairPlan(blks any, nb any, lvt any, valtbl any, uses any, srm any, slots any) any {
	r := xaBeWasmVpairScanBlks(blks, 0, nb, lvt, valtbl, map[any]any{}, map[any]any{})
	fused := alTail(r)
	return alCons(alHead(r), xaBeWasmVpairDead(mapKeys(fused), fused, uses, srm, slots, map[any]any{}))
}

// Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets.
// local
func xaBeWasmVmemAddr32(base any, off any, fx any, mc any, acc any) any {
	k := func() any { if alEq(xaAirVOpTag(off), alSym("imm-i")) { return xaAirVOpArg1(off) }; return 0 }()
	ioff := xaBeWasmFnInfo("__wasm_chk32_off", mc)
	ichk := xaBeWasmFnInfo("__wasm_chk32", mc)
	if ((!(ioff == nil)) && (1 <= k) && (k <= 4080)) {
		r := xaBeWasmOp(base, 126, nil, fx, mc, acc)
		return []any{xaObjWasmCall(nth(0, ioff), xaObjWasmI64Const((4096 - k), alHead(r))), alTail(r), k}
	} else {
		r0 := xaBeWasmOp(base, 126, nil, fx, mc, acc)
		r1 := func() any {
			if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
				return r0
			} else {
				r := xaBeWasmOp(off, 126, nil, fx, alTail(r0), alHead(r0))
				return alCons(alCons(124, alHead(r)), alTail(r))
			}
		}()
		a := func() any { if (!(ichk == nil)) { return xaObjWasmCall(nth(0, ichk), alHead(r1)) }; return xaBeWasmChkAddr(32, fx, alTail(r1), alHead(r1)) }()
		return []any{a, alTail(r1), 0}
	}
}

// True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader.
// local
func xaBeWasmVpairSkipP(k0 any, fx any) any {
	vp1 := alGet(fx, "vp-skip")
	sp := alGet(fx, "mchk-span")
	vp2 := func() any { if (sp == nil) { return nil }; return alGet(sp, "vp-skip") }()
	return (((!(vp1 == nil)) && (!(alGet(vp1, k0) == nil))) ||
		((!(vp2 == nil)) && (!(alGet(vp2, k0) == nil))))
}

// Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer.
func xaBeWasmEmitVpair(ins0 any, ins1 any, bi any, ii any, fx any, mc any, acc any) any {
	op := alStr(xaAirInstOp(ins0))
	a0 := xaAirInstArgs(ins0)
	a1 := xaAirInstArgs(ins1)
	ti := alGet(fx, "ti")
	bop := nth(1, a0)
	oop := nth(2, a0)
	skip := alGet(fx, "mchk-skip")
	k0 := alWrap((alWrap((bi * 4294967296)) + ii))
	unck := ((!(skip == nil)) && (!(alGet(skip, k0) == nil)) && (!(alGet(skip, alWrap((k0 + 1))) == nil)))
	r0 := func() any {
		if alTruthy(xaBeWasmVpairSkipP(k0, fx)) {
			rb := xaBeWasmOp(bop, 126, nil, fx, mc, acc)
			ro := xaBeWasmOp(oop, 126, nil, fx, alTail(rb), xaObjWasmOp(167, alHead(rb)))
			return []any{xaObjWasmOp(106, xaObjWasmOp(167, alHead(ro))), alTail(ro), 0}
		} else if alTruthy(unck) {
			return xaBeWasmVmemAddrUnck(bop, oop, 4080, fx, mc, acc)
		} else {
			return xaBeWasmVmemAddr32(bop, oop, fx, mc, acc)
		}
	}()
	mo := nth(2, r0)
	if alEqual(op, "v.load") {
		d0 := xaAirVDstName(alHead(xaAirInstDsts(ins0)))
		d1 := xaAirVDstName(alHead(xaAirInstDsts(ins1)))
		a := func() any {
			__th_1 := nth(0, r0)
			__th_2 := xaObjWasmLocalTee(ti, __th_1)
			__th_3 := xaBeWasmLoadTyO("vec", mo, __th_2)
			__th_4 := xaBeWasmSet(d0, 123, fx, __th_3)
			__th_5 := xaObjWasmLocalGet(ti, __th_4)
			__th_6 := xaBeWasmLoadTyO("vec", alWrap((mo + 16)), __th_5)
			return xaBeWasmSet(d1, 123, fx, __th_6)
		}()
		return alCons(a, nth(1, r0))
	} else {
		r1 := xaBeWasmOp(nth(3, a0), 123, nil, fx, nth(1, r0), xaObjWasmLocalTee(ti, nth(0, r0)))
		aSt0 := xaObjWasmLocalGet(ti, xaBeWasmStoreTyO("vec", mo, alHead(r1)))
		r2 := xaBeWasmOp(nth(3, a1), 123, nil, fx, alTail(r1), aSt0)
		return alCons(xaBeWasmStoreTyO("vec", alWrap((mo + 16)), alHead(r2)), alTail(r2))
	}
}

// True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`.
// local
func xaBeWasmNloopPredsOkP(ps any, h any, b any) any {
	if (ps == nil) {
		return true
	} else if ((alHead(ps) < h) || (alHead(ps) == b)) {
		return xaBeWasmNloopPredsOkP(alTail(ps), h, b)
	} else {
		return nil
	}
}

// Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`.
// local
func xaBeWasmNloopsScan(blks any, bidx any, preds any, h any, nb any, hdrs any, bodies any) any {
	if (alWrap((h + 1)) >= nb) {
		return alCons(hdrs, bodies)
	} else {
		b := alWrap((h + 1))
		bh := xaAirVBlkAt(blks, h)
		bb := xaAirVBlkAt(blks, b)
		th := xaAirBlkTerm(bh)
		tb := xaAirBlkTerm(bb)
		okT := alAnd(
			(!(th == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(th)), "br"),
					func() any {
						return alAnd(
							(xaAirBlkParams(bb) == nil),
							func() any {
								return alAnd(
									(!(tb == nil)),
									func() any {
										return alAnd(
											alEqual(alStr(xaAirTermOp(tb)), "jump"),
											func() any {
												return alAnd(
													(alGet(bidx, xaAirVOpArg1(alHead(xaAirTermArgs(tb)))) == h),
													func() any {
														return alAnd(
															alEqual(alGet(preds, b), []any{h}),
															func() any {
																return xaBeWasmNloopPredsOkP(alGet(preds, h), h, b)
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
		if (!alTruthy(okT)) {
			return xaBeWasmNloopsScan(blks, bidx, preds, alWrap((h + 1)), nb, hdrs, bodies)
		} else {
			targs := xaAirTermArgs(th)
			bt := nth(1, targs)
			bf := nth(2, targs)
			ti := alGet(bidx, xaAirVOpArg1(bt))
			fi := alGet(bidx, xaAirVOpArg1(bf))
			isT := ((ti == b) && (xaAirVOpArg2(bt) == nil) && ((fi < h) || (fi > b)))
			isF := ((fi == b) && (xaAirVOpArg2(bf) == nil) && ((ti < h) || (ti > b)))
			if (alTruthy(isT) || alTruthy(isF)) {
				return xaBeWasmNloopsScan(
					blks,
					bidx,
					preds,
					alWrap((h + 2)),
					nb,
					alPut(hdrs, h, alCons(b, isT)),
					alPut(bodies, b, h),
				)
			} else {
				return xaBeWasmNloopsScan(blks, bidx, preds, alWrap((h + 1)), nb, hdrs, bodies)
			}
		}
	}
}

// Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`.
func xaBeWasmNloops(blks any, infos any, bidx any, nb any) any {
	return xaBeWasmNloopsScan(
		blks,
		bidx,
		xaBeWasmSsyncPreds(infos, 0, nb, map[any]any{}),
		0,
		nb,
		map[any]any{},
		map[any]any{},
	)
}

// Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`.
func xaBeWasmEmitNloopBr(tm any, bi any, fx any, mc any, acc any) any {
	args := xaAirTermArgs(tm)
	c0 := nth(0, args)
	bt := nth(1, args)
	bf := nth(2, args)
	bodyIsT := alTail(alGet(alGet(fx, "nloop-hdr"), bi))
	ex := func() any { if alTruthy(bodyIsT) { return bf }; return bt }()
	j := xaBeWasmEdgeIdx(ex, fx)
	if ((j > bi) && (xaAirVOpArg2(ex) == nil)) {
		r0 := xaBeWasmPushBrCond(c0, bodyIsT, fx, mc, acc)
		return alCons(xaBeWasmBrif(ex, bi, 1, fx, alHead(r0)), alTail(r0))
	} else {
		r0 := xaBeWasmPushBrCond(c0, bodyIsT, fx, mc, acc)
		r1 := xaBeWasmEdge(ex, bi, 2, fx, alTail(r0), xaObjWasmIf(64, alHead(r0)))
		return alCons(xaObjWasmEnd(alHead(r1)), alTail(r1))
	}
}

// Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`).
func xaBeWasmEmitNloopBack(tm any, h any, fx any, mc any, acc any) any {
	r := xaBeWasmEdgeCopy(alHead(xaAirTermArgs(tm)), h, fx, mc, acc)
	return alCons(xaObjWasmBr(0, alHead(r)), alTail(r))
}

// True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`.
// local
func xaBeWasmBytesHas4P(bs any, b0 any, b1 any, b2 any, b3 any) any {
	if ((bs == nil) ||
		(alTail(bs) == nil) ||
		(alTail(alTail(bs)) == nil) ||
		(alTail(alTail(alTail(bs))) == nil)) {
		return nil
	} else if (alEqual(nth(0, bs), b0) &&
		alEqual(nth(1, bs), b1) &&
		alEqual(nth(2, bs), b2) &&
		alEqual(nth(3, bs), b3)) {
		return true
	} else {
		return xaBeWasmBytesHas4P(alTail(bs), b0, b1, b2, b3)
	}
}

// True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`.
// local
func xaBeWasmBytesHas3P(bs any, b0 any, b1 any, b2 any) any {
	if ((bs == nil) || (alTail(bs) == nil) || (alTail(alTail(bs)) == nil)) {
		return nil
	} else if (alEqual(nth(0, bs), b0) && alEqual(nth(1, bs), b1) && alEqual(nth(2, bs), b2)) {
		return true
	} else {
		return xaBeWasmBytesHas3P(alTail(bs), b0, b1, b2)
	}
}

// Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission.
// local
func xaBeWasmF32DivsqrtSrc() any {
	return alCat("(air-module wasm_f32_ds\n", "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n", "    (attrs (effects read write) loop-opt)\n", "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n", "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n", "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n", "      (= (vs (vec f32 4)) (v.sqrt va))\n", "      (= (vr (vec f32 4)) (v.div vs vb))\n", "      (v.store (type (vec f32 4)) d (i 11) vr)\n", "      (ret d))))\n")
}

// Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`.
// local
func xaBeWasmW256StSrc() any {
	return alCat("(air-module wasm_w256\n", "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n", "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n", "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))))\n")
}

// Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip.
// local
func xaBeWasmW256BadSrc() any {
	return alCat("(air-module wasm_w256_bad\n", "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write div sync) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n", "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n", "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n", "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n", "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n", "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n", "    (block vz () (v.zeroupper) (jump done i4))\n", "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n", "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n", "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n", "    (block done ((ix i64)) (ret d))\n", "    (block done2 ((iy i64)) (ret a))))\n")
}

// Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt.
func xaBeWasmW256Selftest() any {
	infos := alPut(alPut(alPut(alPut(map[any]any{}, "rt_wasm_oob_trap", []any{0}), "__wasm_chk16", []any{1}), "__wasm_chk32", []any{2}), "__wasm_chk32_off", []any{3})
	mc := alPut(alPut(map[any]any{}, "nogc", map[any]any{}), "fns", infos)
	pr := xaAirParseStr(xaBeWasmW256StSrc())
	fn0 := func() any { if alTruthy(alHead(pr)) { return alHead(xaAirModFuncs(alTail(pr))) }; return nil }()
	fn1 := func() any { if (fn0 == nil) { return nil }; return xaBeWasmW256Fn(fn0, mc) }()
	rec := func() any { if (fn1 == nil) { return nil }; return alHead(xaBeWasmCompileFn(fn0, nil, nil, nil, mc)) }()
	body := func() any { if (rec == nil) { return nil }; return reverse(nth(4, rec)) }()
	hasLd16 := xaBeWasmBytesHas4P(body, 253, 0, 4, 16)
	hasSt16 := xaBeWasmBytesHas4P(body, 253, 11, 4, 16)
	hasNloop := xaBeWasmBytesHas3P(body, 12, 0, 11)
	bpr := xaAirParseStr(xaBeWasmW256BadSrc())
	bfn0 := func() any { if alTruthy(alHead(bpr)) { return alHead(xaAirModFuncs(alTail(bpr))) }; return nil }()
	bfn1 := func() any { if (bfn0 == nil) { return nil }; return xaBeWasmW256Fn(bfn0, mc) }()
	badOk := ((!(bfn1 == nil)) &&
		(!alTruthy(xaAirOptLvAvx2P(bfn1))) &&
		(alGet(xaAirFnBlkidx(bfn1), "h4") == nil))
	dpr := xaAirParseStr(xaBeWasmF32DivsqrtSrc())
	dfn0 := func() any { if alTruthy(alHead(dpr)) { return alHead(xaAirModFuncs(alTail(dpr))) }; return nil }()
	drec := func() any { if (dfn0 == nil) { return nil }; return alHead(xaBeWasmCompileFn(dfn0, nil, nil, nil, mc)) }()
	dbody := func() any { if (drec == nil) { return nil }; return reverse(nth(4, drec)) }()
	hasF32Sqrt := xaBeWasmBytesHas3P(dbody, 253, 227, 1)
	hasF32Div := xaBeWasmBytesHas3P(dbody, 253, 231, 1)
	ok := alAnd(
		(!(fn1 == nil)),
		func() any {
			return alAnd(
				(!alTruthy(xaAirOptLvAvx2P(fn1))),
				func() any {
					return alAnd(
						hasLd16,
						func() any {
							return alAnd(
								hasSt16,
								func() any {
									return alAnd(
										hasNloop,
										func() any {
											return alAnd(badOk, func() any { return alAnd(hasF32Sqrt, func() any { return hasF32Div }) })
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
	if alTruthy(ok) {
		return true
	} else {
		panic(alCat("wasm-w256 selftest: ", formatSexp(
	[]any{
		alSym("ld16"),
		hasLd16,
		alSym("st16"),
		hasSt16,
		alSym("nloop"),
		hasNloop,
		alSym("bad"),
		badOk,
		alSym("f32-sqrt"),
		hasF32Sqrt,
		alSym("f32-div"),
		hasF32Div,
	},
)))
	}
}

// CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`).
// !caps: !io
func xaBeWasmW256SelftestCli() any {
	xaBeWasmW256Selftest()
	print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt")
	return 0
}

// Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive).
// local
func xaBeWasmGdUseOps(stk any, uc any) any {
	if (!pairp(stk)) {
		return uc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaBeWasmGdUseOps(rem, uc)
		} else if alEq(alHead(x), alSym("var")) {
			vn := nth(1, x)
			c := alGet(uc, vn)
			return xaBeWasmGdUseOps(
				rem,
				alPut(uc, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if alEq(alHead(x), alSym("blk-ref")) {
			return xaBeWasmGdUseOps(alCons(nth(2, x), rem), uc)
		} else if symbolp(alHead(x)) {
			return xaBeWasmGdUseOps(alCons(alTail(x), rem), uc)
		} else {
			return xaBeWasmGdUseOps(alCons(alHead(x), alCons(alTail(x), rem)), uc)
		}
	}
}

// Count SSA var uses across instructions `i..n-1` into map `uc`.
// local
func xaBeWasmGdUseInsts(insts any, i any, n any, uc any) any {
	if (i >= n) {
		return uc
	} else {
		return xaBeWasmGdUseInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaBeWasmGdUseOps(xaAirInstArgs(xaAirVInstAt(insts, i)), uc),
		)
	}
}

// Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`.
func xaBeWasmGdScanBlks(blks any, bi any, nb any, bmap any, uc any) any {
	if (bi >= nb) {
		return alCons(bmap, uc)
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		uc1 := xaBeWasmGdUseInsts(insts, 0, xaAirVNinsts(insts), uc)
		tm := xaAirBlkTerm(b)
		uc2 := func() any { if (tm == nil) { return uc1 }; return xaBeWasmGdUseOps(xaAirTermArgs(tm), uc1) }()
		return xaBeWasmGdScanBlks(blks, alWrap((bi + 1)), nb, alPut(bmap, xaAirBlkName(b), b), uc2)
	}
}

// Return single destination var name of instruction `ins`, or nil.
func xaBeWasmGdDst(ins any) any {
	ds := xaAirInstDsts(ins)
	if (pairp(ds) && (alTail(ds) == nil)) {
		return xaAirVDstName(alHead(ds))
	} else {
		return nil
	}
}

// True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string.
// local
func xaBeWasmGdIsRtypeErrP(dlbl any, dm any) any {
	e := func() any { if (dm == nil) { return nil }; return alGet(dm, dlbl) }()
	return (pairp(e) && alEqual(nth(0, e), "string") && alEqual(nth(1, e), "Runtime type error\n"))
}

// Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil.
func xaBeWasmGdTagTail(insts any, ni any) any {
	if (ni < 3) {
		return nil
	} else {
		i0 := xaAirVInstAt(insts, alWrap((ni - 3)))
		i1 := xaAirVInstAt(insts, alWrap((ni - 2)))
		i2 := xaAirVInstAt(insts, alWrap((ni - 1)))
		bv := xaBeWasmGdDst(i0)
		av := xaBeWasmGdDst(i1)
		cv := xaBeWasmGdDst(i2)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		if (alTruthy(bv) &&
			alTruthy(av) &&
			alTruthy(cv) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.val.bits") &&
			pairp(a0) &&
			alEq(xaAirVOpTag(alHead(a0)), alSym("var")) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), bv) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), 7) &&
			alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), av) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i"))) {
			return []any{xaAirVOpArg1(alHead(a0)), bv, av, cv, xaAirVOpArg1(nth(1, a2))}
		} else {
			return nil
		}
	}
}

// Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil.
func xaBeWasmGdErrStr(eb any) any {
	if ((eb == nil) ||
		pairp(xaAirBlkParams(eb)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler"))) {
		return nil
	} else {
		is := xaAirBlkInsts(eb)
		tm := xaAirBlkTerm(eb)
		if ((xaAirVNinsts(is) == 1) && (!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "trap")) {
			i0 := xaAirVInstAt(is, 0)
			dn := xaBeWasmGdDst(i0)
			a0 := xaAirInstArgs(i0)
			ta := xaAirTermArgs(tm)
			if (alTruthy(dn) &&
				alEqual(alStr(xaAirInstOp(i0)), "h.const") &&
				pairp(a0) &&
				alEq(xaAirVOpTag(alHead(a0)), alSym("imm-data")) &&
				(xaListLen(ta) == 2) &&
				alEqual(alStr(xaAirVOpArg1(nth(0, ta))), "user_str") &&
				alEq(xaAirVOpTag(nth(1, ta)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(1, ta)), dn)) {
				return xaAirVOpArg1(alHead(a0))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`.
// local
func xaBeWasmGdJumpOnlyP(blk any, tgt any) any {
	return alAnd(
		(!(blk == nil)),
		func() any {
			return alAnd(
				(xaAirBlkParams(blk) == nil),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
						func() any {
							return alAnd(
								(xaAirVNinsts(xaAirBlkInsts(blk)) == 0),
								func() any {
									return func() any {
										tm := xaAirBlkTerm(blk)
										ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) { return xaAirTermArgs(tm) }; return nil }()
										return ((xaListLen(ta) == 1) &&
											alEq(alHead(alHead(ta)), alSym("blk-ref")) &&
											alEqual(nth(1, alHead(ta)), tgt) &&
											(nth(2, alHead(ta)) == nil))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
// `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
// local
func xaBeWasmGdMatchSub104(b_sub any, v any, err any, bmap any, uc any) any {
	if ((b_sub == nil) ||
		pairp(xaAirBlkParams(b_sub)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_sub), "handler")) ||
		(!(xaAirVNinsts(xaAirBlkInsts(b_sub)) == 3))) {
		return nil
	} else {
		is := xaAirBlkInsts(b_sub)
		tm := xaAirBlkTerm(b_sub)
		i0 := xaAirVInstAt(is, 0)
		i1 := xaAirVInstAt(is, 1)
		i2 := xaAirVInstAt(is, 2)
		hv := xaBeWasmGdDst(i0)
		sv := xaBeWasmGdDst(i1)
		c1 := xaBeWasmGdDst(i2)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		svu := func() any { if (sv == nil) { return 0 }; return alGet(uc, sv) }()
		if (alTruthy(hv) &&
			alTruthy(sv) &&
			alTruthy(c1) &&
			alEqual(alGet(uc, hv), 1) &&
			alEqual(alGet(uc, c1), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			(xaListLen(a0) == 3) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a0)), v) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a0)), -5) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), hv) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), 248) &&
			alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), sv) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, a2)), 104) &&
			(xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), c1) &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil)) {
			okNm := nth(1, nth(1, ta))
			f1 := nth(1, nth(2, ta))
			if (alEqual(svu, 1) && (alEqual(f1, err) || alTruthy(xaBeWasmGdJumpOnlyP(alGet(bmap, f1), err)))) {
				return okNm
			} else if (alEqual(svu, 2) || alEqual(svu, 3)) {
				b120 := alGet(bmap, f1)
				if ((!(b120 == nil)) &&
					(xaAirBlkParams(b120) == nil) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b120), "handler")))) &&
					(xaAirVNinsts(xaAirBlkInsts(b120)) == 1) &&
					(!(xaAirBlkTerm(b120) == nil))) {
					j0 := xaAirVInstAt(xaAirBlkInsts(b120), 0)
					c2 := xaBeWasmGdDst(j0)
					ja := xaAirInstArgs(j0)
					jtm := xaAirBlkTerm(b120)
					jop := alStr(xaAirTermOp(jtm))
					jta := xaAirTermArgs(jtm)
					eq120 := alAnd(
						c2,
						func() any {
							return (alEqual(alStr(xaAirInstOp(j0)), "l.eq") &&
								(xaListLen(ja) == 2) &&
								alEq(xaAirVOpTag(nth(0, ja)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, ja)), sv) &&
								alEq(xaAirVOpTag(nth(1, ja)), alSym("imm-i")) &&
								alEqual(xaAirVOpArg1(nth(1, ja)), 120))
						},
					)
					jmpErr := alAnd(
						eq120,
						func() any {
							return (alEqual(svu, 2) &&
								(alGet(uc, c2) == nil) &&
								alEqual(jop, "jump") &&
								(xaListLen(jta) == 1) &&
								alEq(alHead(alHead(jta)), alSym("blk-ref")) &&
								alEqual(nth(1, alHead(jta)), err) &&
								(nth(2, alHead(jta)) == nil))
						},
					)
					f2 := func() any {
						if (alTruthy(eq120) &&
							alEqual(alGet(uc, c2), 1) &&
							alEqual(jop, "br") &&
							(xaListLen(jta) == 3) &&
							alEq(xaAirVOpTag(nth(0, jta)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(0, jta)), c2) &&
							alEqual(nth(1, nth(1, jta)), err) &&
							(nth(2, nth(1, jta)) == nil) &&
							(nth(2, nth(2, jta)) == nil)) {
							return nth(1, nth(2, jta))
						} else {
							return nil
						}
					}()
					if alTruthy(jmpErr) {
						return okNm
					} else if (f2 == nil) {
						return nil
					} else if alEqual(svu, 2) {
						if (alEqual(f2, err) || alTruthy(xaBeWasmGdJumpOnlyP(alGet(bmap, f2), err))) {
							return okNm
						} else {
							return nil
						}
					} else {
						b152 := alGet(bmap, f2)
						if ((!(b152 == nil)) &&
							(xaAirBlkParams(b152) == nil) &&
							(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b152), "handler")))) &&
							(xaAirVNinsts(xaAirBlkInsts(b152)) == 1) &&
							alEqual(alStr(xaAirTermOp(xaAirBlkTerm(b152))), "br")) {
							k0 := xaAirVInstAt(xaAirBlkInsts(b152), 0)
							c3 := xaBeWasmGdDst(k0)
							ka := xaAirInstArgs(k0)
							kta := xaAirTermArgs(xaAirBlkTerm(b152))
							if (alTruthy(c3) &&
								alEqual(alGet(uc, c3), 1) &&
								alEqual(alStr(xaAirInstOp(k0)), "l.eq") &&
								(xaListLen(ka) == 2) &&
								alEq(xaAirVOpTag(nth(0, ka)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, ka)), sv) &&
								alEq(xaAirVOpTag(nth(1, ka)), alSym("imm-i")) &&
								alEqual(xaAirVOpArg1(nth(1, ka)), 152) &&
								(xaListLen(kta) == 3) &&
								alEq(xaAirVOpTag(nth(0, kta)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(0, kta)), c3) &&
								alEqual(nth(1, nth(1, kta)), err) &&
								(nth(2, nth(1, kta)) == nil) &&
								alEqual(nth(1, nth(2, kta)), err) &&
								(nth(2, nth(2, kta)) == nil)) {
								return okNm
							} else {
								return nil
							}
						} else {
							return nil
						}
					}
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

// Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
// strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
// local
func xaBeWasmGdMatchStruct(b_len any, v any, err any, bmap any, uc any) any {
	ni := func() any {
		if ((b_len == nil) ||
			pairp(xaAirBlkParams(b_len)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_len), "handler"))) {
			return -1
		} else {
			return xaAirVNinsts(xaAirBlkInsts(b_len))
		}
	}()
	if ((!(ni == 3)) && (!(ni == 2))) {
		return nil
	} else {
		is := xaAirBlkInsts(b_len)
		tm := xaAirBlkTerm(b_len)
		i0 := xaAirVInstAt(is, 0)
		a0 := xaAirInstArgs(i0)
		lv := xaBeWasmGdDst(i0)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		lenFx := func() any {
			if (alTruthy(lv) &&
				alEqual(alGet(uc, lv), 1) &&
				alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
				(xaListLen(a0) == 3) &&
				alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
				alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(1, a0)), v) &&
				alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
				(xaListLen(ta) == 3) &&
				alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
				(nth(2, nth(1, ta)) == nil) &&
				alEqual(nth(1, nth(2, ta)), err) &&
				(nth(2, nth(2, ta)) == nil)) {
				if (ni == 3) {
					i1 := xaAirVInstAt(is, 1)
					i2 := xaAirVInstAt(is, 2)
					lfx := xaBeWasmGdDst(i1)
					cl := xaBeWasmGdDst(i2)
					a1 := xaAirInstArgs(i1)
					a2 := xaAirInstArgs(i2)
					if (alTruthy(lfx) &&
						alTruthy(cl) &&
						alEqual(alGet(uc, lfx), 1) &&
						alEqual(alGet(uc, cl), 1) &&
						alEqual(alStr(xaAirInstOp(i1)), "l.shl") &&
						(xaListLen(a1) == 2) &&
						alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, a1)), lv) &&
						alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(1, a1)), 3) &&
						alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
						(xaListLen(a2) == 2) &&
						alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, a2)), lfx) &&
						alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(0, ta)), cl)) {
						c := xaAirVOpArg1(nth(1, a2))
						if (numberp(c) && (!f64p(c))) {
							return c
						} else {
							return nil
						}
					} else {
						return nil
					}
				} else {
					i1 := xaAirVInstAt(is, 1)
					cl := xaBeWasmGdDst(i1)
					a1 := xaAirInstArgs(i1)
					rl := func() any { if (xaListLen(a1) == 2) { return xaAirVOpArg1(nth(1, a1)) }; return nil }()
					if (alTruthy(cl) &&
						alEqual(alGet(uc, cl), 1) &&
						alEqual(alStr(xaAirInstOp(i1)), "l.eq") &&
						(xaListLen(a1) == 2) &&
						alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, a1)), lv) &&
						alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
						numberp(rl) &&
						(!f64p(rl)) &&
						(rl >= 0) &&
						(rl <= 144115188075855871) &&
						alEqual(xaAirVOpArg1(nth(0, ta)), cl)) {
						return alWrap(alShl(rl, 3))
					} else {
						return nil
					}
				}
			} else {
				return nil
			}
		}()
		if (!(lenFx == nil)) {
			bt := alGet(bmap, nth(1, nth(1, ta)))
			if ((!(bt == nil)) &&
				(xaAirBlkParams(bt) == nil) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bt), "handler")))) &&
				(xaAirVNinsts(xaAirBlkInsts(bt)) == 5) &&
				alEqual(alStr(xaAirTermOp(xaAirBlkTerm(bt))), "br")) {
				tis := xaAirBlkInsts(bt)
				tta := xaAirTermArgs(xaAirBlkTerm(bt))
				t0 := xaAirVInstAt(tis, 0)
				t1 := xaAirVInstAt(tis, 1)
				t2 := xaAirVInstAt(tis, 2)
				t3 := xaAirVInstAt(tis, 3)
				t4 := xaAirVInstAt(tis, 4)
				tv := xaBeWasmGdDst(t0)
				sv := xaBeWasmGdDst(t1)
				tb := xaBeWasmGdDst(t2)
				sb := xaBeWasmGdDst(t3)
				ct := xaBeWasmGdDst(t4)
				if (alTruthy(tv) &&
					alTruthy(sv) &&
					alTruthy(tb) &&
					alTruthy(sb) &&
					alTruthy(ct) &&
					alEqual(alGet(uc, tv), 1) &&
					alEqual(alGet(uc, sv), 1) &&
					alEqual(alGet(uc, tb), 1) &&
					alEqual(alGet(uc, sb), 1) &&
					alEqual(alGet(uc, ct), 1) &&
					alEqual(alStr(xaAirInstOp(t0)), "l.load") &&
					alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(t0))), "val") &&
					alEq(xaAirVOpTag(nth(1, xaAirInstArgs(t0))), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(t0))), v) &&
					alEq(xaAirVOpTag(nth(2, xaAirInstArgs(t0))), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, xaAirInstArgs(t0))), 11) &&
					alEqual(alStr(xaAirInstOp(t1)), "h.const") &&
					alEq(xaAirVOpTag(alHead(xaAirInstArgs(t1))), alSym("imm-sym")) &&
					alEqual(alStr(xaAirInstOp(t2)), "l.val.bits") &&
					alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(t2))), tv) &&
					alEqual(alStr(xaAirInstOp(t3)), "l.val.bits") &&
					alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(t3))), sv) &&
					alEqual(alStr(xaAirInstOp(t4)), "l.eq") &&
					alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(t4))), tb) &&
					alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(t4))), sb) &&
					(xaListLen(tta) == 3) &&
					alEq(xaAirVOpTag(nth(0, tta)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, tta)), ct) &&
					(nth(2, nth(1, tta)) == nil) &&
					alEqual(nth(1, nth(2, tta)), err) &&
					(nth(2, nth(2, tta)) == nil)) {
					return []any{lenFx, xaAirVOpArg1(alHead(xaAirInstArgs(t1))), nth(1, nth(1, tta))}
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

// Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
// and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
// local
func xaBeWasmGdMatchAdt(b_len any, v any, err any, bmap any, uc any) any {
	ni := func() any {
		if ((b_len == nil) ||
			pairp(xaAirBlkParams(b_len)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_len), "handler"))) {
			return -1
		} else {
			return xaAirVNinsts(xaAirBlkInsts(b_len))
		}
	}()
	if ((!(ni == 3)) && (!(ni == 2))) {
		return nil
	} else {
		is := xaAirBlkInsts(b_len)
		tm := xaAirBlkTerm(b_len)
		i0 := xaAirVInstAt(is, 0)
		a0 := xaAirInstArgs(i0)
		lv := xaBeWasmGdDst(i0)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		lenOk := alAnd(
			lv,
			func() any {
				return (alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
					(xaListLen(a0) == 3) &&
					alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
					alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, a0)), v) &&
					alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
					(xaListLen(ta) == 3) &&
					alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
					(nth(2, nth(1, ta)) == nil) &&
					alEqual(nth(1, nth(2, ta)), err) &&
					(nth(2, nth(2, ta)) == nil))
			},
		)
		lvU := func() any { if alTruthy(lv) { return alGet(uc, lv) }; return 0 }()
		lfxRes := func() any {
			if (!alTruthy(lenOk)) {
				return nil
			} else if (ni == 3) {
				i1 := xaAirVInstAt(is, 1)
				i2 := xaAirVInstAt(is, 2)
				lfx := xaBeWasmGdDst(i1)
				cl := xaBeWasmGdDst(i2)
				a1 := xaAirInstArgs(i1)
				a2 := xaAirInstArgs(i2)
				if (alTruthy(lfx) &&
					alTruthy(cl) &&
					alEqual(alGet(uc, cl), 1) &&
					alEqual(alStr(xaAirInstOp(i1)), "l.shl") &&
					(xaListLen(a1) == 2) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a1)), lv) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), 3) &&
					alEqual(alStr(xaAirInstOp(i2)), "l.ge") &&
					(xaListLen(a2) == 2) &&
					alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
					alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(0, ta)), cl)) {
					if (alEqual(xaAirVOpArg1(nth(0, a2)), lfx) && alEqual(xaAirVOpArg1(nth(1, a2)), 8) && (lvU >= 1)) {
						return alCons(lfx, func() any { if (lvU > 1) { return lv }; return nil }())
					} else if (alEqual(xaAirVOpArg1(nth(0, a2)), lv) && alEqual(xaAirVOpArg1(nth(1, a2)), 1) && (lvU >= 2)) {
						return alCons(lfx, func() any { if (lvU > 2) { return lv }; return nil }())
					} else {
						return nil
					}
				} else {
					return nil
				}
			} else {
				i1 := xaAirVInstAt(is, 1)
				cl := xaBeWasmGdDst(i1)
				a1 := xaAirInstArgs(i1)
				if (alTruthy(cl) &&
					(lvU >= 1) &&
					alEqual(alGet(uc, cl), 1) &&
					alEqual(alStr(xaAirInstOp(i1)), "l.ge") &&
					(xaListLen(a1) == 2) &&
					alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, a1)), lv) &&
					alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, a1)), 1) &&
					alEqual(xaAirVOpArg1(nth(0, ta)), cl)) {
					return alCons(nil, func() any { if (lvU > 1) { return lv }; return nil }())
				} else {
					return nil
				}
			}
		}()
		if (!(lfxRes == nil)) {
			lfx := alHead(lfxRes)
			liveLv := alTail(lfxRes)
			bt0 := alGet(bmap, nth(1, nth(1, ta)))
			if ((!(bt0 == nil)) &&
				(xaAirBlkParams(bt0) == nil) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bt0), "handler")))) &&
				(xaAirVNinsts(xaAirBlkInsts(bt0)) == 4) &&
				alEqual(alStr(xaAirTermOp(xaAirBlkTerm(bt0))), "br")) {
				tis := xaAirBlkInsts(bt0)
				tta := xaAirTermArgs(xaAirBlkTerm(bt0))
				t0 := xaAirVInstAt(tis, 0)
				t1 := xaAirVInstAt(tis, 1)
				t2 := xaAirVInstAt(tis, 2)
				t3 := xaAirVInstAt(tis, 3)
				tv := xaBeWasmGdDst(t0)
				tb := xaBeWasmGdDst(t1)
				ta_v := xaBeWasmGdDst(t2)
				ct0 := xaBeWasmGdDst(t3)
				cseCt := alAnd(ct0, func() any { return alEqual(alGet(uc, ct0), 4) })
				lb1Ct := alAnd(ct0, func() any { return alEqual(alGet(uc, ct0), 1) })
				blo := func() any {
					if (alTruthy(tv) &&
						alTruthy(tb) &&
						alTruthy(ta_v) &&
						alTruthy(ct0) &&
						alEqual(alGet(uc, tv), 4) &&
						alEqual(alGet(uc, tb), 4) &&
						((alTruthy(cseCt) && alEqual(alGet(uc, ta_v), 2)) ||
							(alTruthy(lb1Ct) && (alEqual(alGet(uc, ta_v), 3) || alEqual(alGet(uc, ta_v), 4)))) &&
						alEqual(alStr(xaAirInstOp(t0)), "l.load") &&
						alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(t0))), "val") &&
						alEq(xaAirVOpTag(nth(1, xaAirInstArgs(t0))), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(t0))), v) &&
						alEq(xaAirVOpTag(nth(2, xaAirInstArgs(t0))), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(2, xaAirInstArgs(t0))), 11) &&
						alEqual(alStr(xaAirInstOp(t1)), "l.val.bits") &&
						alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(t1))), tv) &&
						alEqual(alStr(xaAirInstOp(t2)), "l.and") &&
						alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(t2))), tb) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(t2))), 7) &&
						alEqual(alStr(xaAirInstOp(t3)), "l.eq") &&
						alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(t3))), ta_v) &&
						alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(t3))), 0) &&
						(xaListLen(tta) == 3) &&
						alEq(xaAirVOpTag(nth(0, tta)), alSym("var")) &&
						alEqual(xaAirVOpArg1(nth(0, tta)), ct0) &&
						(nth(2, nth(1, tta)) == nil) &&
						(nth(2, nth(2, tta)) == nil)) {
						return alGet(bmap, nth(1, nth(1, tta)))
					} else {
						return nil
					}
				}()
				if ((!(blo == nil)) &&
					(xaAirBlkParams(blo) == nil) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blo), "handler")))) &&
					(xaAirVNinsts(xaAirBlkInsts(blo)) == 1) &&
					alEqual(alStr(xaAirTermOp(xaAirBlkTerm(blo))), "br")) {
					lo0 := xaAirVInstAt(xaAirBlkInsts(blo), 0)
					clo := xaBeWasmGdDst(lo0)
					lota := xaAirTermArgs(xaAirBlkTerm(blo))
					lo_w := xaAirVOpArg1(nth(1, xaAirInstArgs(lo0)))
					loFa := func() any { if (xaListLen(lota) == 3) { return nth(2, nth(2, lota)) }; return nil }()
					bhi := func() any {
						if (alTruthy(clo) &&
							alEqual(alGet(uc, clo), 1) &&
							alEqual(alStr(xaAirInstOp(lo0)), "l.ge") &&
							alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(lo0))), tb) &&
							alEq(xaAirVOpTag(nth(1, xaAirInstArgs(lo0))), alSym("imm-i")) &&
							numberp(lo_w) &&
							(!f64p(lo_w)) &&
							(lo_w >= 0) &&
							(lo_w <= 1152921504606846975) &&
							((lo_w & 7) == 0) &&
							(xaListLen(lota) == 3) &&
							alEqual(xaAirVOpArg1(nth(0, lota)), clo) &&
							(nth(2, nth(1, lota)) == nil) &&
							alTruthy(func() any {
								if alTruthy(cseCt) {
									return ((xaListLen(loFa) == 1) &&
										alEq(xaAirVOpTag(alHead(loFa)), alSym("var")) &&
										alEqual(xaAirVOpArg1(alHead(loFa)), ct0))
								} else {
									return (loFa == nil)
								}
							}())) {
							return alGet(bmap, nth(1, nth(1, lota)))
						} else {
							return nil
						}
					}()
					if ((!(bhi == nil)) &&
						(xaAirBlkParams(bhi) == nil) &&
						(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(bhi), "handler")))) &&
						(xaAirVNinsts(xaAirBlkInsts(bhi)) == 1) &&
						alEqual(alStr(xaAirTermOp(xaAirBlkTerm(bhi))), "br")) {
						hi0 := xaAirVInstAt(xaAirBlkInsts(bhi), 0)
						chi := xaBeWasmGdDst(hi0)
						hita := xaAirTermArgs(xaAirBlkTerm(bhi))
						hi_w := xaAirVOpArg1(nth(1, xaAirInstArgs(hi0)))
						hiFa := func() any { if (xaListLen(hita) == 3) { return nth(2, nth(2, hita)) }; return nil }()
						ok := func() any { if (xaListLen(hita) == 3) { return nth(1, nth(1, hita)) }; return nil }()
						bj_nm := func() any { if (xaListLen(hita) == 3) { return nth(1, nth(2, hita)) }; return nil }()
						if (alTruthy(chi) &&
							alEqual(alGet(uc, chi), 1) &&
							alEqual(alStr(xaAirInstOp(hi0)), "l.lt") &&
							alEqual(xaAirVOpArg1(nth(0, xaAirInstArgs(hi0))), tb) &&
							alEq(xaAirVOpTag(nth(1, xaAirInstArgs(hi0))), alSym("imm-i")) &&
							numberp(hi_w) &&
							(!f64p(hi_w)) &&
							(hi_w >= lo_w) &&
							(hi_w <= 1152921504606846975) &&
							((hi_w & 7) == 0) &&
							(xaListLen(hita) == 3) &&
							alEqual(xaAirVOpArg1(nth(0, hita)), chi) &&
							(nth(2, nth(1, hita)) == nil) &&
							alEqual(bj_nm, nth(1, nth(2, lota))) &&
							alTruthy(func() any {
								if alTruthy(cseCt) {
									return ((xaListLen(hiFa) == 1) &&
										alEq(xaAirVOpTag(alHead(hiFa)), alSym("var")) &&
										alEqual(xaAirVOpArg1(alHead(hiFa)), ct0))
								} else {
									return (hiFa == nil)
								}
							}()) &&
							alTruthy(xaBeWasmGdAdtSlowOkP(
								alGet(bmap, nth(1, nth(2, tta))),
								alGet(bmap, bj_nm),
								bj_nm,
								tv,
								tb,
								ta_v,
								ct0,
								lo_w,
								hi_w,
								ok,
								err,
								bmap,
								uc,
							))) {
							return []any{lfx, lo_w, hi_w, ok, liveLv}
						} else {
							return nil
						}
					} else {
						return nil
					}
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

// Copy `insts[0..end-1]` into a reversed list `acc`.
func xaBeWasmGdPrefixRev(insts any, i any, end any, acc any) any {
	if (i >= end) {
		return acc
	} else {
		return xaBeWasmGdPrefixRev(insts, alWrap((i + 1)), end, alCons(xaAirVInstAt(insts, i), acc))
	}
}

// Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure.
func xaBeWasmGdKeepTail(insts any, ni any, bv any, av any, cv any, uc any, acc any) any {
	kcv := (func() any {
		c := alGet(uc, cv)
		if (c == nil) {
			return 0
		} else {
			return c
		}
	}() > 1)
	kav := alOr(
		kcv,
		func() any {
			return (func() any {
				c := alGet(uc, av)
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}() > 1)
		},
	)
	kbv := alOr(
		kav,
		func() any {
			return (func() any {
				c := alGet(uc, bv)
				if (c == nil) {
					return 0
				} else {
					return c
				}
			}() > 1)
		},
	)
	a0 := func() any { if alTruthy(kbv) { return alCons(xaAirVInstAt(insts, alWrap((ni - 3))), acc) }; return acc }()
	a1 := func() any { if alTruthy(kav) { return alCons(xaAirVInstAt(insts, alWrap((ni - 2))), a0) }; return a0 }()
	if alTruthy(kcv) {
		return alCons(xaAirVInstAt(insts, alWrap((ni - 1))), a1)
	} else {
		return a1
	}
}

// Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
// Returns `(cons vals-list t)` on match, else nil.
// local
func xaBeWasmGdMatchVstores(insts any, idx any, k any, p any, off any, acc any) any {
	if (k <= 0) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(insts, idx)
		args := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "l.store") &&
			(xaListLen(args) == 4) &&
			alEqual(xaAirVOpArg1(nth(0, args)), "val") &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, args)), p) &&
			alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, args)), off) &&
			alEq(xaAirVOpTag(nth(3, args)), alSym("var"))) {
			return xaBeWasmGdMatchVstores(
				insts,
				alWrap((idx + 1)),
				alWrap((k - 1)),
				p,
				alWrap((off + 8)),
				alCons(nth(3, args), acc),
			)
		} else {
			return nil
		}
	}
}

// Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`).
// local
func xaBeWasmGdVecRtName(k any) any {
	if (k == 1) {
		return "rt_alloc_vec1_wasm"
	} else if (k == 2) {
		return "rt_alloc_vec2_wasm"
	} else if (k == 3) {
		return "rt_alloc_vec3_wasm"
	} else if (k == 4) {
		return "rt_alloc_vec4_wasm"
	} else if (k == 5) {
		return "rt_alloc_vec5_wasm"
	} else if (k == 6) {
		return "rt_alloc_vec6_wasm"
	} else if (k == 7) {
		return "rt_alloc_vec7_wasm"
	} else {
		return "rt_alloc_vec8_wasm"
	}
}

// Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`.
// local
func xaBeWasmGdAllocInsts(insts any, i any, n any, uc any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		i0 := xaAirVInstAt(insts, i)
		op0 := alStr(xaAirInstOp(i0))
		p := func() any { if alEqual(op0, "l.alloc") { return xaBeWasmGdDst(i0) }; return nil }()
		a0 := func() any { if (p == nil) { return nil }; return xaAirInstArgs(i0) }()
		sz := func() any {
			if ((xaListLen(a0) == 2) &&
				alEq(xaAirVOpTag(nth(0, a0)), alSym("imm-i")) &&
				alEq(xaAirVOpTag(nth(1, a0)), alSym("imm-i"))) {
				return xaAirVOpArg1(nth(0, a0))
			} else {
				return -1
			}
		}()
		hdr := func() any { if (sz >= 0) { return xaAirVOpArg1(nth(1, a0)) }; return -1 }()
		if ((sz == 24) && (hdr == 6152) && (alWrap((i + 4)) <= n) && alEqual(alGet(uc, p), 3)) {
			vs := xaBeWasmGdMatchVstores(insts, alWrap((i + 1)), 2, p, 8, nil)
			it := xaAirVInstAt(insts, alWrap((i + 3)))
			ta := xaAirInstArgs(it)
			if ((!(vs == nil)) &&
				alEqual(alStr(xaAirInstOp(it)), "l.tag") &&
				(xaListLen(ta) == 2) &&
				alEqual(xaAirVOpArg1(nth(0, ta)), p) &&
				alEqual(xaAirVOpArg1(nth(1, ta)), 1)) {
				return xaBeWasmGdAllocInsts(
					insts,
					alWrap((i + 4)),
					n,
					uc,
					alCons(xaAirMkInst(
						xaAirInstDsts(it),
						"call.rt",
						alCons([]any{alSym("imm-sym"), "rt_b_cons"}, vs),
						xaAirInstFacts(it),
						xaAirInstSrc(it),
						xaAirInstAttrs(it),
					), acc),
				)
			} else {
				return xaBeWasmGdAllocInsts(insts, alWrap((i + 1)), n, uc, alCons(i0, acc))
			}
		} else if ((sz >= 24) && (sz <= 80) && ((sz & 7) == 0) && (hdr == (alWrap(alShl(sz, 8)) | 104))) {
			k := alShr(alWrap((sz - 16)), 3)
			end := alWrap((i + alWrap((k + 3))))
			if ((end <= n) && alEqual(alGet(uc, p), alWrap((k + 2)))) {
				i1 := xaAirVInstAt(insts, alWrap((i + 1)))
				a1 := xaAirInstArgs(i1)
				vs := func() any {
					if (alEqual(alStr(xaAirInstOp(i1)), "l.store") &&
						(xaListLen(a1) == 4) &&
						alEqual(xaAirVOpArg1(nth(0, a1)), "i64") &&
						alEqual(xaAirVOpArg1(nth(1, a1)), p) &&
						alEqual(xaAirVOpArg1(nth(2, a1)), 8) &&
						alEq(xaAirVOpTag(nth(3, a1)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(3, a1)), k)) {
						return xaBeWasmGdMatchVstores(insts, alWrap((i + 2)), k, p, 16, nil)
					} else {
						return nil
					}
				}()
				it := xaAirVInstAt(insts, alWrap((end - 1)))
				ta := xaAirInstArgs(it)
				if ((!(vs == nil)) &&
					alEqual(alStr(xaAirInstOp(it)), "l.tag") &&
					(xaListLen(ta) == 2) &&
					alEqual(xaAirVOpArg1(nth(0, ta)), p) &&
					alEqual(xaAirVOpArg1(nth(1, ta)), 5)) {
					return xaBeWasmGdAllocInsts(
						insts,
						end,
						n,
						uc,
						alCons(xaAirMkInst(
							xaAirInstDsts(it),
							"call.rt",
							alCons([]any{alSym("imm-sym"), xaBeWasmGdVecRtName(k)}, vs),
							xaAirInstFacts(it),
							xaAirInstSrc(it),
							xaAirInstAttrs(it),
						), acc),
					)
				} else {
					return xaBeWasmGdAllocInsts(insts, alWrap((i + 1)), n, uc, alCons(i0, acc))
				}
			} else {
				return xaBeWasmGdAllocInsts(insts, alWrap((i + 1)), n, uc, alCons(i0, acc))
			}
		} else {
			return xaBeWasmGdAllocInsts(insts, alWrap((i + 1)), n, uc, alCons(i0, acc))
		}
	}
}

// First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`.
func xaBeWasmGdFresh(pfx any, vt any, uc any, nid any) any {
	nm := alCat(pfx, alStr(nid))
	if ((!(alGet(vt, nm) == nil)) || (!(alGet(uc, nm) == nil))) {
		return xaBeWasmGdFresh(pfx, vt, uc, alWrap((nid + 1)))
	} else {
		return alCons(nm, alWrap((nid + 1)))
	}
}

// Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`.
// local
func xaBeWasmGdOutlineBlks(blks any, bi any, nb any, bmap any, uc any, dm any, vt any, nid any, acc any) any {
	if (bi >= nb) {
		return []any{xaAirListToVec(reverse(acc)), vt, nid}
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		insts0 := xaAirBlkInsts(b)
		insts := xaBeWasmGdAllocInsts(insts0, 0, xaAirVNinsts(insts0), uc, nil)
		ni := xaAirVNinsts(insts)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tsrc := func() any { if (tm == nil) { return nil }; return xaAirTermSrc(tm) }()
		tt := func() any {
			if (alEqual(top, "br") &&
				(xaListLen(ta) == 3) &&
				(nth(2, nth(1, ta)) == nil) &&
				(nth(2, nth(2, ta)) == nil)) {
				return xaBeWasmGdTagTail(insts, ni)
			} else {
				return nil
			}
		}()
		if (alEqual(top, "br") && (xaListLen(ta) == 3) && alEqual(nth(1, ta), nth(2, ta))) {
			return xaBeWasmGdOutlineBlks(
				blks,
				alWrap((bi + 1)),
				nb,
				bmap,
				uc,
				dm,
				vt,
				nid,
				alCons(xaAirMkBlk(
					xaAirBlkId(b),
					bn,
					xaAirBlkParams(b),
					insts,
					xaAirMkTerm("jump", []any{nth(1, ta)}, tsrc, xaAirTermAttrs(tm)),
					xaAirBlkAttrs(b),
				), acc),
			)
		} else if ((!(tt == nil)) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), nth(3, tt))) {
			v := nth(0, tt)
			bv := nth(1, tt)
			av := nth(2, tt)
			cv := nth(3, tt)
			k := nth(4, tt)
			ok := nth(1, nth(1, ta))
			err := nth(1, nth(2, ta))
			eb := alGet(bmap, err)
			estr := xaBeWasmGdErrStr(eb)
			rtypeP := alAnd((!(estr == nil)), func() any { return xaBeWasmGdIsRtypeErrP(estr, dm) })
			subLen := func() any { if ((k == 5) && alTruthy(rtypeP)) { return xaBeWasmGdMatchSub104(alGet(bmap, ok), v, err, bmap, uc) }; return nil }()
			stM := func() any { if (subLen == nil) { return nil }; return xaBeWasmGdMatchStruct(alGet(bmap, subLen), v, err, bmap, uc) }()
			adtM := func() any { if ((subLen == nil) || (!(stM == nil))) { return nil }; return xaBeWasmGdMatchAdt(alGet(bmap, subLen), v, err, bmap, uc) }()
			etrap := func() any {
				if ((!(eb == nil)) &&
					(xaAirBlkParams(eb) == nil) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) &&
					(xaAirVNinsts(xaAirBlkInsts(eb)) == 0) &&
					(!(xaAirBlkTerm(eb) == nil)) &&
					alEqual(alStr(xaAirTermOp(xaAirBlkTerm(eb))), "trap")) {
					return xaAirTermArgs(xaAirBlkTerm(eb))
				} else {
					return nil
				}
			}()
			ekind := func() any { if pairp(etrap) { return alStr(xaAirVOpArg1(alHead(etrap))) }; return "" }()
			if (!(stM == nil)) {
				fr := xaBeWasmGdFresh("__wgd_", vt, uc, nid)
				svar := alHead(fr)
				p0 := xaBeWasmGdKeepTail(
					insts,
					ni,
					bv,
					av,
					cv,
					uc,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
				)
				p1 := alCons(xaAirMkInst(
					nil,
					"call.rt",
					[]any{
						[]any{alSym("imm-sym"), "rt_wasm_chk_struct"},
						[]any{alSym("var"), v},
						[]any{alSym("imm-i"), nth(0, stM)},
						[]any{alSym("var"), svar},
					},
					nil,
					tsrc,
					nil,
				), alCons(xaAirMkInst(
					[]any{[]any{svar, "val"}},
					"h.const",
					[]any{[]any{alSym("imm-sym"), nth(1, stM)}},
					nil,
					tsrc,
					nil,
				), p0))
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					alPut(vt, svar, []any{svar, "val", nil}),
					alTail(fr),
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p1)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), nth(2, stM), nil}}, tsrc, nil),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else if (!(adtM == nil)) {
				lfx0 := nth(0, adtM)
				liveLv := nth(4, adtM)
				fr := func() any { if (lfx0 == nil) { return xaBeWasmGdFresh("__wgd_", vt, uc, nid) }; return alCons(lfx0, nid) }()
				dvar := alHead(fr)
				vt1 := func() any { if (lfx0 == nil) { return alPut(vt, dvar, []any{dvar, "i64", nil}) }; return vt }()
				nid1 := alTail(fr)
				p0 := xaBeWasmGdKeepTail(
					insts,
					ni,
					bv,
					av,
					cv,
					uc,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
				)
				p1 := alCons(xaAirMkInst(
					[]any{[]any{dvar, "i64"}},
					"call.rt",
					[]any{
						[]any{alSym("imm-sym"), "rt_wasm_chk_adt"},
						[]any{alSym("var"), v},
						[]any{alSym("imm-i"), nth(1, adtM)},
						[]any{alSym("imm-i"), nth(2, adtM)},
					},
					nil,
					tsrc,
					nil,
				), p0)
				p2 := func() any {
					if (liveLv == nil) {
						return p1
					} else {
						return alCons(xaAirMkInst(
							[]any{[]any{liveLv, "i64"}},
							"l.load",
							[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), v}, []any{alSym("imm-i"), 3}},
							nil,
							tsrc,
							nil,
						), p1)
					}
				}()
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt1,
					nid1,
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p2)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), nth(3, adtM), nil}}, tsrc, nil),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else if (((k == 2) && alEqual(ekind, "type") && (xaListLen(etrap) == 1)) ||
				((k == 1) && alEqual(ekind, "pair") && (xaListLen(etrap) == 1)) ||
				((k == 0) && alEqual(ekind, "int") && (xaListLen(etrap) == 1)) ||
				((k == 0) &&
					alEqual(ekind, "i64") &&
					(xaListLen(etrap) == 2) &&
					alEq(xaAirVOpTag(nth(1, etrap)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, etrap)), v))) {
				rnm := func() any {
					if (k == 2) {
						return "rt_wasm_chk_tag2"
					} else if (k == 1) {
						return "rt_wasm_chk_pair"
					} else if alEqual(ekind, "i64") {
						return "rt_wasm_chk_i64"
					} else {
						return "rt_wasm_chk_int"
					}
				}()
				p0 := xaBeWasmGdKeepTail(
					insts,
					ni,
					bv,
					av,
					cv,
					uc,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
				)
				p1 := alCons(xaAirMkInst(
					nil,
					"call.rt",
					[]any{[]any{alSym("imm-sym"), rnm}, []any{alSym("var"), v}},
					nil,
					tsrc,
					nil,
				), p0)
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt,
					nid,
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p1)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), ok, nil}}, tsrc, nil),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else if ((k == 5) &&
				alEqual(ekind, "type") &&
				(xaListLen(etrap) == 1) &&
				(!(xaBeWasmGdMatchChkSub(alGet(bmap, ok), v, err, uc) == nil))) {
				sm := xaBeWasmGdMatchChkSub(alGet(bmap, ok), v, err, uc)
				p0 := xaBeWasmGdKeepTail(
					insts,
					ni,
					bv,
					av,
					cv,
					uc,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
				)
				p1 := alCons(xaAirMkInst(
					nil,
					"call.rt",
					[]any{
						[]any{alSym("imm-sym"), "rt_wasm_chk_sub"},
						[]any{alSym("var"), v},
						[]any{alSym("imm-i"), alHead(sm)},
					},
					nil,
					tsrc,
					nil,
				), p0)
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt,
					nid,
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p1)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), alTail(sm), nil}}, tsrc, nil),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else if ((!(estr == nil)) && (!(k == 5))) {
				fr := xaBeWasmGdFresh("__wgd_", vt, uc, nid)
				mvar := alHead(fr)
				p0 := xaBeWasmGdKeepTail(
					insts,
					ni,
					bv,
					av,
					cv,
					uc,
					xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil),
				)
				p1 := alCons(xaAirMkInst(
					nil,
					"call.rt",
					[]any{
						[]any{alSym("imm-sym"), "rt_wasm_chk_tag_msg"},
						[]any{alSym("var"), v},
						[]any{alSym("imm-i"), k},
						[]any{alSym("var"), mvar},
					},
					nil,
					tsrc,
					nil,
				), alCons(xaAirMkInst(
					[]any{[]any{mvar, "val"}},
					"h.const",
					[]any{[]any{alSym("imm-data"), estr}},
					nil,
					tsrc,
					nil,
				), p0))
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					alPut(vt, mvar, []any{mvar, "val", nil}),
					alTail(fr),
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p1)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), ok, nil}}, tsrc, nil),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else {
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt,
					nid,
					alCons(xaAirMkBlk(xaAirBlkId(b), bn, xaAirBlkParams(b), insts, tm, xaAirBlkAttrs(b)), acc),
				)
			}
		} else {
			mg := xaBeWasmGdMatchMapRaw(insts, ni, tm, bmap, uc, blks, nb)
			if (!(mg == nil)) {
				p0 := xaBeWasmGdPrefixRev(insts, 0, alWrap((ni - 3)), nil)
				p1 := alCons(nth(0, mg), p0)
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt,
					nid,
					alCons(xaAirMkBlk(
						xaAirBlkId(b),
						bn,
						xaAirBlkParams(b),
						xaAirListToVec(reverse(p1)),
						xaAirMkTerm(
							"jump",
							[]any{[]any{alSym("blk-ref"), nth(1, mg), []any{[]any{alSym("var"), nth(2, mg)}}}},
							tsrc,
							nil,
						),
						xaAirBlkAttrs(b),
					), acc),
				)
			} else {
				return xaBeWasmGdOutlineBlks(
					blks,
					alWrap((bi + 1)),
					nb,
					bmap,
					uc,
					dm,
					vt,
					nid,
					alCons(xaAirMkBlk(xaAirBlkId(b), bn, xaAirBlkParams(b), insts, tm, xaAirBlkAttrs(b)), acc),
				)
			}
		}
	}
}

// Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil.
// local
func xaBeWasmGdMatchChkSub(b_sub any, v any, err any, uc any) any {
	ni := func() any {
		if ((b_sub == nil) ||
			pairp(xaAirBlkParams(b_sub)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b_sub), "handler"))) {
			return -1
		} else {
			return xaAirVNinsts(xaAirBlkInsts(b_sub))
		}
	}()
	if ((!(ni == 3)) && (!(ni == 4))) {
		return nil
	} else {
		is := xaAirBlkInsts(b_sub)
		tm := xaAirBlkTerm(b_sub)
		o := alWrap((ni - 3))
		rf := func() any { if (ni == 4) { return xaAirVInstAt(is, 0) }; return nil }()
		rfd := func() any { if (rf == nil) { return v }; return xaBeWasmGdDst(rf) }()
		rfOk := alOr(
			(rf == nil),
			func() any {
				return alAnd(
					rfd,
					func() any {
						return (alEqual(alGet(uc, rfd), 1) &&
							alEqual(alStr(xaAirInstOp(rf)), "h.refine") &&
							pairp(xaAirInstArgs(rf)) &&
							alEq(xaAirVOpTag(alHead(xaAirInstArgs(rf))), alSym("var")) &&
							alEqual(xaAirVOpArg1(alHead(xaAirInstArgs(rf))), v))
					},
				)
			},
		)
		i0 := xaAirVInstAt(is, o)
		i1 := xaAirVInstAt(is, alWrap((o + 1)))
		i2 := xaAirVInstAt(is, alWrap((o + 2)))
		hv := xaBeWasmGdDst(i0)
		sv := xaBeWasmGdDst(i1)
		c1 := xaBeWasmGdDst(i2)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) { return xaAirTermArgs(tm) }; return nil }()
		if (alTruthy(rfOk) &&
			alTruthy(hv) &&
			alTruthy(sv) &&
			alTruthy(c1) &&
			alEqual(alGet(uc, hv), 1) &&
			alEqual(alGet(uc, sv), 1) &&
			alEqual(alGet(uc, c1), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			(xaListLen(a0) == 3) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), "i64") &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a0)), rfd) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a0)), -5) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.and") &&
			(xaListLen(a1) == 2) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), hv) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, a1)), 248) &&
			alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), sv) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			(xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), c1) &&
			(nth(2, nth(1, ta)) == nil) &&
			alEqual(nth(1, nth(2, ta)), err) &&
			(nth(2, nth(2, ta)) == nil)) {
			return alCons(xaAirVOpArg1(nth(1, a2)), nth(1, nth(1, ta)))
		} else {
			return nil
		}
	}
}

// Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide.
// local
func xaBeWasmGdLpField(tag any, payload any) any {
	s := alStr(payload)
	return alCat(tag, alCat(":", alCat(alStr(alLen(s)), alCat(":", alCat(s, ";")))))
}

// Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported.
// local
func xaBeWasmGdConstOpKey(op any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		return xaBeWasmGdLpField("i", xaAirVOpArg1(op))
	} else if alEq(tg, alSym("imm-data")) {
		return xaBeWasmGdLpField("d", xaAirVOpArg1(op))
	} else if alEq(tg, alSym("imm-sym")) {
		return xaBeWasmGdLpField("s", xaAirVOpArg1(op))
	} else if alEq(tg, alSym("imm-nil")) {
		return "nil:0:;"
	} else if alEq(tg, alSym("imm-t")) {
		return "t:0:;"
	} else {
		return nil
	}
}

// Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const.
// local
func xaBeWasmGdCollectHconsts(insts any, i any, end any, cm any) any {
	if (i >= end) {
		return cm
	} else {
		ins := xaAirVInstAt(insts, i)
		dn := xaBeWasmGdDst(ins)
		a := xaAirInstArgs(ins)
		k := func() any { if (alTruthy(dn) && alEqual(alStr(xaAirInstOp(ins)), "h.const") && (xaListLen(a) == 1)) { return xaBeWasmGdConstOpKey(alHead(a)) }; return nil }()
		if (k == nil) {
			return nil
		} else {
			return xaBeWasmGdCollectHconsts(insts, alWrap((i + 1)), end, alPut(cm, dn, k))
		}
	}
}

// Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const.
// local
func xaBeWasmGdJoinConstArgs(ops any, cm any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		k := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return alGet(cm, xaAirVOpArg1(op)) }; return nil }()
		if (k == nil) {
			return nil
		} else {
			return xaBeWasmGdJoinConstArgs(alTail(ops), cm, alCat(acc, k))
		}
	}
}

// Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil.
// local
func xaBeWasmGdConstRetKey(b any) any {
	tm := xaAirBlkTerm(b)
	is := xaAirBlkInsts(b)
	ni := xaAirVNinsts(is)
	ta := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "ret")) { return xaAirTermArgs(tm) }; return nil }()
	rv := func() any { if ((xaListLen(ta) == 1) && alEq(xaAirVOpTag(alHead(ta)), alSym("var"))) { return xaAirVOpArg1(alHead(ta)) }; return nil }()
	if ((rv == nil) || (ni <= 0) || (ni > 9)) {
		return nil
	} else if (ni == 1) {
		cm := xaBeWasmGdCollectHconsts(is, 0, 1, map[any]any{})
		if ((!(cm == nil)) && (!(alGet(cm, rv) == nil))) {
			return alCat("cret:", alGet(cm, rv))
		} else {
			return nil
		}
	} else {
		cm := xaBeWasmGdCollectHconsts(is, 0, alWrap((ni - 1)), map[any]any{})
		last := func() any { if (cm == nil) { return nil }; return xaAirVInstAt(is, alWrap((ni - 1))) }()
		la := func() any { if (last == nil) { return nil }; return xaAirInstArgs(last) }()
		rnm := func() any {
			if ((!(last == nil)) &&
				alEqual(xaBeWasmGdDst(last), rv) &&
				alEqual(alStr(xaAirInstOp(last)), "call.rt") &&
				pairp(la) &&
				alEq(xaAirVOpTag(alHead(la)), alSym("imm-sym"))) {
				return alStr(xaAirVOpArg1(alHead(la)))
			} else {
				return nil
			}
		}()
		if ((rnm == nil) ||
			((!(alEqual(rnm, "rt_b_cons"))) && (!(alTruthy(stringEqAt(rnm, 0, "rt_alloc_vec")))))) {
			return nil
		} else {
			ak := xaBeWasmGdJoinConstArgs(alTail(la), cm, "")
			if (ak == nil) {
				return nil
			} else {
				return alCat(xaBeWasmGdLpField("calret", rnm), ak)
			}
		}
	}
}

// Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
// Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
// local
func xaBeWasmGdTrapKey(b any, dbgP any) any {
	if (pairp(xaAirBlkParams(b)) || alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "handler"))) {
		return nil
	} else {
		es := xaBeWasmGdErrStr(b)
		if (!(es == nil)) {
			return xaBeWasmGdLpField("ustr", es)
		} else {
			tm := xaAirBlkTerm(b)
			if ((xaAirVNinsts(xaAirBlkInsts(b)) == 0) &&
				(!(tm == nil)) &&
				alEqual(alStr(xaAirTermOp(tm)), "trap") &&
				(xaListLen(xaAirTermArgs(tm)) == 1)) {
				return xaBeWasmGdLpField("trap", xaAirVOpArg1(alHead(xaAirTermArgs(tm))))
			} else if alTruthy(dbgP) {
				return nil
			} else {
				return xaBeWasmGdConstRetKey(b)
			}
		}
	}
}

// Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy.
// local
func xaBeWasmGdTrapRedir(blks any, bi any, entry any, dbgP any, seen any, redir any) any {
	if (bi < 0) {
		return redir
	} else {
		b := xaAirVBlkAt(blks, bi)
		bn := xaAirBlkName(b)
		k := func() any { if alEqual(bn, entry) { return nil }; return xaBeWasmGdTrapKey(b, dbgP) }()
		if (k == nil) {
			return xaBeWasmGdTrapRedir(blks, alWrap((bi - 1)), entry, dbgP, seen, redir)
		} else {
			c := alGet(seen, k)
			if (c == nil) {
				return xaBeWasmGdTrapRedir(blks, alWrap((bi - 1)), entry, dbgP, alPut(seen, k, bn), redir)
			} else {
				return xaBeWasmGdTrapRedir(blks, alWrap((bi - 1)), entry, dbgP, seen, alPut(redir, bn, c))
			}
		}
	}
}

// Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`.
// local
func xaBeWasmGdRewOps(ops any, redir any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		x := alHead(ops)
		return xaBeWasmGdRewOps(
			alTail(ops),
			redir,
			alCons(func() any {
				if (pairp(x) && alEq(alHead(x), alSym("blk-ref"))) {
					r := alGet(redir, nth(1, x))
					if (r == nil) {
						return x
					} else {
						return []any{alSym("blk-ref"), r, nth(2, x)}
					}
				} else {
					return x
				}
			}(), acc),
		)
	}
}

// Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`.
// local
func xaBeWasmGdApplyRedir(blks any, bi any, nb any, redir any, acc any) any {
	if (bi >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		return xaBeWasmGdApplyRedir(
			blks,
			alWrap((bi + 1)),
			nb,
			redir,
			alCons(func() any {
				if (tm == nil) {
					return b
				} else {
					return xaAirMkBlk(
						xaAirBlkId(b),
						xaAirBlkName(b),
						xaAirBlkParams(b),
						xaAirBlkInsts(b),
						xaAirMkTerm(
							xaAirTermOp(tm),
							xaBeWasmGdRewOps(xaAirTermArgs(tm), redir, nil),
							xaAirTermSrc(tm),
							xaAirTermAttrs(tm),
						),
						xaAirBlkAttrs(b),
					)
				}
			}(), acc),
		)
	}
}

// Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2).
// local
func xaBeWasmGdPredOfOps(args any, tgt any, c int64) any {
	if ((!pairp(args)) || (c >= 2)) {
		return c
	} else if (pairp(alHead(args)) &&
		alEq(alHead(alHead(args)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(args)), tgt)) {
		return xaBeWasmGdPredOfOps(alTail(args), tgt, alWrap((c + 1)))
	} else if (pairp(alHead(args)) &&
		alEq(alHead(alHead(args)), alSym("sw-arm")) &&
		pairp(nth(2, alHead(args))) &&
		alEqual(nth(1, nth(2, alHead(args))), tgt)) {
		return xaBeWasmGdPredOfOps(alTail(args), tgt, alWrap((c + 1)))
	} else {
		return xaBeWasmGdPredOfOps(alTail(args), tgt, c)
	}
}

// Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2).
// local
func xaBeWasmGdPredOf(blks any, i int64, nb int64, tgt any, c int64) any {
	if ((i >= nb) || (c >= 2)) {
		return c
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		c1 := func() any { if (tm == nil) { return c }; return xaBeWasmGdPredOfOps(xaAirTermArgs(tm), tgt, c) }()
		return xaBeWasmGdPredOf(blks, alWrap((i + 1)), nb, tgt, c1)
	}
}

// Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
// strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
// Returns `(list call-inst join-blk res-var)` or nil.
// local
func xaBeWasmGdMatchMapRaw(insts any, ni any, tm any, bmap any, uc any, blks any, nb any) any {
	if ((ni < 3) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		ta := xaAirTermArgs(tm)
		i0 := xaAirVInstAt(insts, alWrap((ni - 3)))
		i1 := xaAirVInstAt(insts, alWrap((ni - 2)))
		i2 := xaAirVInstAt(insts, alWrap((ni - 1)))
		r0 := xaBeWasmGdDst(i0)
		r1 := xaBeWasmGdDst(i1)
		r2 := xaBeWasmGdDst(i2)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		if (alTruthy(r0) &&
			alTruthy(r1) &&
			alTruthy(r2) &&
			(xaListLen(ta) == 3) &&
			alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ta)), r2) &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil) &&
			alEqual(alGet(uc, r0), 1) &&
			alEqual(alGet(uc, r1), 1) &&
			alEqual(alGet(uc, r2), 1) &&
			alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			(xaListLen(a0) == 3) &&
			alEqual(xaAirVOpArg1(nth(0, a0)), "val") &&
			alEqual(xaAirVOpArg1(nth(2, a0)), 11) &&
			alEqual(alStr(xaAirInstOp(i1)), "l.val.bits") &&
			(xaListLen(a1) == 1) &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a1)), r0) &&
			alEqual(alStr(xaAirInstOp(i2)), "l.eq") &&
			(xaListLen(a2) == 2) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), r1) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, a2)), 7)) {
			ebNm := nth(1, nth(1, ta))
			sbNm := nth(1, nth(2, ta))
			eb := alGet(bmap, ebNm)
			sb := alGet(bmap, sbNm)
			if ((!(eb == nil)) &&
				(!(sb == nil)) &&
				(!(alEqual(ebNm, sbNm))) &&
				(xaBeWasmGdPredOf(blks, 0, nb, ebNm, 0) == 1) &&
				(xaBeWasmGdPredOf(blks, 0, nb, sbNm, 0) == 1) &&
				(xaAirBlkParams(eb) == nil) &&
				(xaAirBlkParams(sb) == nil) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(eb), "handler")))) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(sb), "handler")))) &&
				(xaAirVNinsts(xaAirBlkInsts(sb)) == 1) &&
				(!(xaAirBlkTerm(eb) == nil)) &&
				alEqual(alStr(xaAirTermOp(xaAirBlkTerm(eb))), "jump") &&
				(!(xaAirBlkTerm(sb) == nil)) &&
				alEqual(alStr(xaAirTermOp(xaAirBlkTerm(sb))), "jump")) {
				ea := xaAirTermArgs(xaAirBlkTerm(eb))
				sa := xaAirTermArgs(xaAirBlkTerm(sb))
				ej := nth(1, alHead(ea))
				sj := nth(1, alHead(sa))
				eops := nth(2, alHead(ea))
				sops := nth(2, alHead(sa))
				sc := xaAirVInstAt(xaAirBlkInsts(sb), 0)
				scn := func() any { if alEqual(alStr(xaAirInstOp(sc)), "call.rt") { return xaAirVCalleeName(xaAirInstArgs(sc)) }; return nil }()
				sdst := xaBeWasmGdDst(sc)
				eni := xaAirVNinsts(xaAirBlkInsts(eb))
				eNilP := func() any {
					if ((eni == 0) && (xaListLen(eops) == 1) && alEq(xaAirVOpTag(alHead(eops)), alSym("imm-nil"))) {
						return true
					} else if ((eni == 1) && (xaListLen(eops) == 1) && alEq(xaAirVOpTag(alHead(eops)), alSym("var"))) {
						ei0 := xaAirVInstAt(xaAirBlkInsts(eb), 0)
						return (alEqual(alStr(xaAirInstOp(ei0)), "h.const") &&
							alEqual(xaBeWasmGdDst(ei0), xaAirVOpArg1(alHead(eops))) &&
							alEq(xaAirVOpTag(alHead(xaAirInstArgs(ei0))), alSym("imm-nil")))
					} else {
						return nil
					}
				}()
				if (alTruthy(eNilP) &&
					alEqual(ej, sj) &&
					alTruthy(sdst) &&
					(alEqual(scn, "rt_b_map_get_raw") || alEqual(scn, "rt_b_map_has_raw")) &&
					(xaListLen(xaAirInstArgs(sc)) == 3) &&
					alEqual(nth(1, xaAirInstArgs(sc)), nth(1, a0)) &&
					(xaListLen(sops) == 1) &&
					alEq(xaAirVOpTag(alHead(sops)), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(sops)), sdst)) {
					return []any{sc, sj, sdst}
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

// Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
// `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
// local
func xaBeWasmGdSgetBlks(fn any, blks any) any {
	if ((!(xaAirVNblks(blks) == 1)) ||
		(!(xaListLen(xaAirFnParams(fn)) == 1)) ||
		(!(xaListLen(xaAirFnRets(fn)) == 1)) ||
		(!(alEqual(alHead(xaAirFnRets(fn)), "val")))) {
		return blks
	} else {
		b := xaAirVBlkAt(blks, 0)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		tm := xaAirBlkTerm(b)
		if (((!(ni == 3)) && (!(ni == 4))) ||
			(tm == nil) ||
			(!(alEqual(alStr(xaAirTermOp(tm)), "ret"))) ||
			(!(xaListLen(xaAirTermArgs(tm)) == 1)) ||
			(!(alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("var"))))) {
			return blks
		} else {
			p0 := xaAirVParamName(alHead(xaAirFnParams(fn)))
			rv := xaAirVOpArg1(alHead(xaAirTermArgs(tm)))
			i0 := xaAirVInstAt(insts, 0)
			i1 := xaAirVInstAt(insts, 1)
			i2 := xaAirVInstAt(insts, 2)
			svar := xaBeWasmGdDst(i0)
			a1 := xaAirInstArgs(i1)
			a2 := xaAirInstArgs(i2)
			fv := xaBeWasmGdDst(i2)
			ok0 := alAnd(
				svar,
				func() any {
					return alAnd(
						fv,
						func() any {
							return (alEqual(fv, rv) &&
								alEqual(alStr(xaAirInstOp(i0)), "h.const") &&
								alEqual(alStr(xaAirInstOp(i1)), "call.rt") &&
								alEqual(xaAirVCalleeName(a1), "rt_wasm_chk_struct") &&
								(xaListLen(a1) == 4) &&
								alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(1, a1)), p0) &&
								alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")) &&
								alEq(xaAirVOpTag(nth(3, a1)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(3, a1)), svar) &&
								alEqual(alStr(xaAirInstOp(i2)), "l.load") &&
								(xaListLen(a2) == 3) &&
								alEqual(xaAirVOpArg1(nth(0, a2)), "val") &&
								alEq(xaAirVOpTag(nth(1, a2)), alSym("var")) &&
								alEqual(xaAirVOpArg1(nth(1, a2)), p0) &&
								alEq(xaAirVOpTag(nth(2, a2)), alSym("imm-i")))
						},
					)
				},
			)
			if (!alTruthy(ok0)) {
				return blks
			} else {
				baseArgs := []any{[]any{alSym("var"), p0}, nth(2, a1), []any{alSym("var"), svar}, nth(2, a2)}
				tcall := func() any {
					if (ni == 3) {
						return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_any"}, baseArgs)
					} else {
						i3 := xaAirVInstAt(insts, 3)
						a3 := xaAirInstArgs(i3)
						c3 := func() any { if alEqual(alStr(xaAirInstOp(i3)), "call.rt") { return xaAirVCalleeName(a3) }; return nil }()
						if (alEqual(c3, "rt_wasm_chk_i64") &&
							(xaListLen(a3) == 2) &&
							alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a3)), fv)) {
							return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_i64"}, baseArgs)
						} else if (alEqual(c3, "rt_wasm_chk_int") &&
							(xaListLen(a3) == 2) &&
							alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a3)), fv)) {
							return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_int"}, baseArgs)
						} else if (alEqual(c3, "rt_wasm_chk_tag2") &&
							(xaListLen(a3) == 2) &&
							alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a3)), fv)) {
							return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_tag2"}, baseArgs)
						} else if (alEqual(c3, "rt_wasm_chk_pair") &&
							(xaListLen(a3) == 2) &&
							alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a3)), fv)) {
							return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_pair"}, baseArgs)
						} else if (alEqual(c3, "rt_wasm_chk_sub") &&
							(xaListLen(a3) == 3) &&
							alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
							alEqual(xaAirVOpArg1(nth(1, a3)), fv) &&
							alEq(xaAirVOpTag(nth(2, a3)), alSym("imm-i"))) {
							return alCons([]any{alSym("imm-sym"), "rt_wasm_sget_sub"}, xaAppendFast(baseArgs, []any{nth(2, a3)}))
						} else {
							return nil
						}
					}
				}()
				if (tcall == nil) {
					return blks
				} else {
					return xaAirListToVec(
						[]any{
							xaAirMkBlk(
								xaAirBlkId(b),
								xaAirBlkName(b),
								xaAirBlkParams(b),
								xaAirListToVec([]any{i0}),
								xaAirMkTerm("tailcall.rt", tcall, xaAirTermSrc(tm), nil),
								xaAirBlkAttrs(b),
							),
						},
					)
				}
			}
		}
	}
}

// Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`.
// local
func xaBeWasmDietGuardsFn(fn any, dm any, dbgP any) any {
	blks0 := xaAirFnBlocks(fn)
	nb0 := xaAirVNblks(blks0)
	if (nb0 <= 0) {
		return fn
	} else {
		sc := xaBeWasmGdScanBlks(blks0, 0, nb0, map[any]any{}, map[any]any{})
		vt0 := func() any {
			v := xaAirFnValtbl(fn)
			if (v == nil) {
				return map[any]any{}
			} else {
				return v
			}
		}()
		ol := xaBeWasmGdOutlineBlks(blks0, 0, nb0, alHead(sc), alTail(sc), dm, vt0, 0, nil)
		blks1 := nth(0, ol)
		vt1 := nth(1, ol)
		entry := xaAirBlkName(xaAirVBlkAt(blks1, 0))
		redir := xaBeWasmGdTrapRedir(blks1, alWrap((nb0 - 1)), entry, dbgP, map[any]any{}, map[any]any{})
		blks2 := func() any { if (alLen(redir) == 0) { return blks1 }; return xaBeWasmGdApplyRedir(blks1, 0, nb0, redir, nil) }()
		st := xaBeWasmSfBlks(blks2, 0, nb0, nil, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
		reach := xaBeWasmCfgReach([]any{entry}, map[any]any{}, nth(3, st))
		rcfg := xaBeWasmBuildReachCfg(
			blks2,
			0,
			nb0,
			reach,
			nth(3, st),
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		blks3 := xaBeWasmGdPruneMerge(
			blks2,
			0,
			nb0,
			entry,
			reach,
			nth(2, st),
			nth(0, rcfg),
			map[any]any{},
			map[any]any{},
			nil,
		)
		nb3 := xaAirVNblks(blks3)
		sc3 := xaBeWasmGdScanBlks(blks3, 0, nb3, map[any]any{}, map[any]any{})
		in3 := xaBeWasmGdPredCounts(blks3, 0, nb3, map[any]any{})
		m2r := xaBeWasmGdMatch2Blks(blks3, 0, nb3, entry, alHead(sc3), alTail(sc3), in3, vt1, 0, nil)
		blks4 := nth(0, m2r)
		__th_1 := func() any {
			if (nth(2, m2r) == 0) {
				return blks4
			} else {
				st4 := xaBeWasmSfBlks(blks4, 0, nb3, nil, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
				r4 := xaBeWasmCfgReach([]any{entry}, map[any]any{}, nth(3, st4))
				rc4 := xaBeWasmBuildReachCfg(
					blks4,
					0,
					nb3,
					r4,
					nth(3, st4),
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
				return xaBeWasmGdPruneMerge(
					blks4,
					0,
					nb3,
					entry,
					r4,
					nth(2, st4),
					nth(0, rc4),
					map[any]any{},
					map[any]any{},
					nil,
				)
			}
		}()
		__th_2 := xaBeWasmGdSgetBlks(fn, __th_1)
		return xaAirOptRebuildFn(fn, __th_2)
	}
}

// Map `xa-be-wasm-diet-guards-fn` over function list `fns`.
// local
func xaBeWasmDietGuardsFns(fns any, dm any, dbgP any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmDietGuardsFns(
			alTail(fns),
			dm,
			dbgP,
			alCons(xaBeWasmDietGuardsFn(alHead(fns), dm, dbgP), acc),
		)
	}
}

// Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting.
func xaBeWasmDietGuardsMod(lmod any, dm any, dbgP any) any {
	fns1 := xaBeWasmDietGuardsFns(xaAirModFuncs(lmod), dm, dbgP, nil)
	eng := map[any]any{}
	if1 := xaBeWasmImmRetRound(fns1, map[any]any{}, map[any]any{}, eng)
	if2 := xaBeWasmImmRetRound(fns1, if1, if1, eng)
	fns2 := xaBeWasmStampImmFns(fns1, if2, eng, nil)
	return xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), fns2, xaAirModAttrs(lmod))
}

// Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown).
// local
func xaBeWasmVSecRank(id any) any {
	if (id == 0) {
		return 0
	} else if ((id >= 1) && (id <= 5)) {
		return id
	} else if (id == 13) {
		return 6
	} else if ((id >= 6) && (id <= 9)) {
		return alWrap((id + 1))
	} else if (id == 12) {
		return 11
	} else if (id == 10) {
		return 12
	} else if (id == 11) {
		return 13
	} else {
		return -1
	}
}

// Read integer counter `k` from binary-verifier state map `st` (defaulting to 0).
// local
func xaBeWasmVSget(st any, k any) any {
	v := alGet(st, k)
	if (v == nil) {
		return 0
	} else {
		return v
	}
}

// True when Wasm options map `wo` enables flag `k`.
// local
func xaBeWasmVWo(wo any, k any) any {
	return ((!(wo == nil)) && (!(alGet(wo, k) == nil)))
}

// Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string.
// local
func xaBeWasmVUleb(bv any, pos any, end any, sh any, acc any) any {
	if (pos >= end) {
		return "truncated ULEB128"
	} else if (sh > 28) {
		return "overlong ULEB128 (>5 bytes)"
	} else {
		b := alVecRef(bv, pos)
		lo := (b & 127)
		v := (acc | alWrap(alShl(lo, sh)))
		if ((sh == 28) && (lo >= 16)) {
			return "ULEB128 exceeds u32"
		} else if ((b & 128) == 0) {
			return alCons(v, alWrap((pos + 1)))
		} else {
			return xaBeWasmVUleb(bv, alWrap((pos + 1)), end, alWrap((sh + 7)), v)
		}
	}
}

// Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`.
// local
func xaBeWasmVSleb32(bv any, pos any, end any, sh any, acc any) any {
	if (pos >= end) {
		return "truncated SLEB128"
	} else if (sh > 28) {
		return "overlong SLEB128 (>5 bytes)"
	} else {
		b := alVecRef(bv, pos)
		lo := (b & 127)
		v := (acc | alWrap(alShl(lo, sh)))
		if ((sh == 28) && (!((b & 128) == 0))) {
			return "overlong SLEB128 (>5 bytes)"
		} else if ((sh == 28) && (!(((b & 120) == 0) || ((b & 120) == 120)))) {
			return "SLEB128 5th byte has invalid sign extension bits"
		} else if ((b & 128) == 0) {
			ns := alWrap((sh + 7))
			sv := func() any {
				if (sh == 28) {
					u32 := (v & 4294967295)
					if (!((b & 8) == 0)) {
						return (u32 - 4294967296)
					} else {
						return u32
					}
				} else if ((ns < 32) && (!((b & 64) == 0))) {
					return alWrap((v - alWrap(alShl(1, ns))))
				} else {
					return v
				}
			}()
			return alCons(sv, alWrap((pos + 1)))
		} else {
			return xaBeWasmVSleb32(bv, alWrap((pos + 1)), end, alWrap((sh + 7)), v)
		}
	}
}

// Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string.
// local
func xaBeWasmVSkipSleb64(bv any, pos any, end any, k any) any {
	if (pos >= end) {
		return "truncated SLEB64"
	} else if (k >= 10) {
		return "overlong SLEB64 (>10 bytes)"
	} else {
		b := alVecRef(bv, pos)
		if ((k == 9) && (!((b & 128) == 0))) {
			return "overlong SLEB64 (>10 bytes)"
		} else if ((k == 9) && (!((b == 0) || (b == 127)))) {
			return "SLEB64 10th byte has invalid sign extension bits"
		} else if ((b & 128) == 0) {
			return alWrap((pos + 1))
		} else {
			return xaBeWasmVSkipSleb64(bv, alWrap((pos + 1)), end, alWrap((k + 1)))
		}
	}
}

// True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref).
// local
func xaBeWasmVValtypeP(vt any) any {
	return ((vt == 127) ||
		(vt == 126) ||
		(vt == 125) ||
		(vt == 124) ||
		(vt == 123) ||
		(vt == 112) ||
		(vt == 111))
}

// True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`).
// local
func xaBeWasmVValtypeOkP(vt any, wo any) any {
	return alAnd(
		xaBeWasmVValtypeP(vt),
		func() any {
			return ((!(vt == 123)) || (!(alTruthy(xaBeWasmVWo(wo, "no-simd")))))
		},
	)
}

// True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F).
// local
func xaBeWasmVReftypeP(rt any) any {
	return ((rt == 112) || (rt == 111))
}

// Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string.
// local
func xaBeWasmVValtypes(bv any, pos any, end any, rem any, wo any) any {
	if (rem <= 0) {
		return pos
	} else if (pos >= end) {
		return "truncated valtype vector"
	} else if (!(alTruthy(xaBeWasmVValtypeOkP(alVecRef(bv, pos), wo)))) {
		return alCat("invalid or forbidden valtype byte ", alStr(alVecRef(bv, pos)))
	} else {
		return xaBeWasmVValtypes(bv, alWrap((pos + 1)), end, alWrap((rem - 1)), wo)
	}
}

// Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string.
// local
func xaBeWasmVTypes(bv any, pos any, end any, rem any, wo any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Type section"
		}
	} else if (pos >= end) {
		return "truncated Type section entry"
	} else if (!(alVecRef(bv, pos) == 96)) {
		return alCat("invalid Type section form byte ", alStr(alVecRef(bv, pos)))
	} else {
		pr := xaBeWasmVUleb(bv, alWrap((pos + 1)), end, 0, 0)
		if stringp(pr) {
			return alCat("Type params: ", pr)
		} else {
			p1 := xaBeWasmVValtypes(bv, alTail(pr), end, alHead(pr), wo)
			if stringp(p1) {
				return alCat("Type params: ", p1)
			} else {
				rr := xaBeWasmVUleb(bv, p1, end, 0, 0)
				if stringp(rr) {
					return alCat("Type results: ", rr)
				} else {
					p2 := xaBeWasmVValtypes(bv, alTail(rr), end, alHead(rr), wo)
					if stringp(p2) {
						return alCat("Type results: ", p2)
					} else {
						return xaBeWasmVTypes(bv, p2, end, alWrap((rem - 1)), wo)
					}
				}
			}
		}
	}
}

// Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap.
// local
func xaBeWasmVSkipLocals(bv any, pos any, end any, rem any, tot any, wo any) any {
	if (rem <= 0) {
		return pos
	} else {
		cr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(cr) {
			return cr
		} else {
			p1 := alTail(cr)
			ntot := (tot + alHead(cr))
			if (ntot > 4294967295) {
				return "local count sum exceeds u32 in Code body"
			} else if (p1 >= end) {
				return "truncated local valtype in Code body"
			} else if (!(alTruthy(xaBeWasmVValtypeOkP(alVecRef(bv, p1), wo)))) {
				return alCat("invalid or forbidden local valtype byte ", alStr(alVecRef(bv, p1)))
			} else {
				return xaBeWasmVSkipLocals(bv, alWrap((p1 + 1)), end, alWrap((rem - 1)), ntot, wo)
			}
		}
	}
}

// Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary.
// local
func xaBeWasmVFuncSec(bv any, pos any, end any, rem any, ntypes any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Function section"
		}
	} else {
		tr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(tr) {
			return alCat("Function section type index: ", tr)
		} else if (alHead(tr) >= ntypes) {
			return alCat("Function section type index ", alCat(alStr(alHead(tr)), alCat(" out of bounds (ntypes=", alCat(alStr(ntypes), ")"))))
		} else {
			return xaBeWasmVFuncSec(bv, alTail(tr), end, alWrap((rem - 1)), ntypes)
		}
	}
}

// Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string.
// local
func xaBeWasmVLimits(bv any, pos any, end any, allowShared any, maxLim any) any {
	if (pos >= end) {
		return "truncated limits flag"
	} else {
		fl := alVecRef(bv, pos)
		hasMax := alOr((fl == 1), func() any { return alAnd(allowShared, func() any { return (fl == 3) }) })
		okFl := alOr(
			(fl == 0),
			func() any {
				return alOr((fl == 1), func() any { return alAnd(allowShared, func() any { return (fl == 3) }) })
			},
		)
		if (!alTruthy(okFl)) {
			return alCat("invalid limits flag ", alStr(fl))
		} else {
			rmin := xaBeWasmVUleb(bv, alWrap((pos + 1)), end, 0, 0)
			if stringp(rmin) {
				return alCat("limits min: ", rmin)
			} else if (alHead(rmin) > maxLim) {
				return alCat("limits min exceeds ", alStr(maxLim))
			} else if (!alTruthy(hasMax)) {
				return alCons(alHead(rmin), alTail(rmin))
			} else {
				rmax := xaBeWasmVUleb(bv, alTail(rmin), end, 0, 0)
				if stringp(rmax) {
					return alCat("limits max: ", rmax)
				} else if (alHead(rmax) > maxLim) {
					return alCat("limits max exceeds ", alStr(maxLim))
				} else if (alHead(rmin) > alHead(rmax)) {
					return "limits min exceeds max"
				} else {
					return alCons(alHead(rmin), alTail(rmax))
				}
			}
		}
	}
}

// Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string.
// local
func xaBeWasmVSkipName(bv any, pos any, end any) any {
	lr := xaBeWasmVUleb(bv, pos, end, 0, 0)
	if stringp(lr) {
		return alCat("name: ", lr)
	} else {
		p1 := alWrap((alTail(lr) + alHead(lr)))
		if (p1 > end) {
			return "name overruns section"
		} else {
			return p1
		}
	}
}

// Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication.
// local
func xaBeWasmVSliceBs(bv any, pos any, end any, acc any) any {
	if (pos >= end) {
		return reverse(acc)
	} else {
		return xaBeWasmVSliceBs(bv, alWrap((pos + 1)), end, alCons(alVecRef(bv, pos), acc))
	}
}

// Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission.
// local
func xaBeWasmVCustom(bv any, p0 any, p1 any, wo any) any {
	lr := xaBeWasmVUleb(bv, p0, p1, 0, 0)
	if stringp(lr) {
		return alCat("Custom section name: ", lr)
	} else {
		nlen := alHead(lr)
		ns := alTail(lr)
		ne := alWrap((ns + nlen))
		if (ne > p1) {
			return "Custom section name overruns section"
		} else if (alTruthy(xaBeWasmVWo(wo, "strip")) &&
			(nlen == 4) &&
			(alVecRef(bv, ns) == 110) &&
			(alVecRef(bv, alWrap((ns + 1))) == 97) &&
			(alVecRef(bv, alWrap((ns + 2))) == 109) &&
			(alVecRef(bv, alWrap((ns + 3))) == 101)) {
			return "Custom \"name\" section emitted under --wasm-strip"
		} else {
			return nil
		}
	}
}

// Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness.
// local
func xaBeWasmVImports(bv any, pos any, end any, rem any, st any, wo any) any {
	if (rem <= 0) {
		if (pos == end) {
			return st
		} else {
			return "trailing bytes in Import section"
		}
	} else {
		p1 := xaBeWasmVSkipName(bv, pos, end)
		if stringp(p1) {
			return alCat("import module ", p1)
		} else {
			p2 := xaBeWasmVSkipName(bv, p1, end)
			if stringp(p2) {
				return alCat("import field ", p2)
			} else if (p2 >= end) {
				return "truncated import descriptor"
			} else {
				kind := alVecRef(bv, p2)
				p3 := alWrap((p2 + 1))
				ntypes := xaBeWasmVSget(st, "ntypes")
				if (kind == 0) {
					tr := xaBeWasmVUleb(bv, p3, end, 0, 0)
					if stringp(tr) {
						return tr
					} else if (alHead(tr) >= ntypes) {
						return "function import type index out of bounds"
					} else {
						return xaBeWasmVImports(
							bv,
							alTail(tr),
							end,
							alWrap((rem - 1)),
							alPut(st, "nimp-fn", alWrap((xaBeWasmVSget(st, "nimp-fn") + 1))),
							wo,
						)
					}
				} else if (kind == 1) {
					if (p3 >= end) {
						return "truncated table import"
					} else if (!(alTruthy(xaBeWasmVReftypeP(alVecRef(bv, p3))))) {
						return "invalid table import reftype"
					} else {
						lr := xaBeWasmVLimits(bv, alWrap((p3 + 1)), end, nil, 4294967295)
						if stringp(lr) {
							return lr
						} else {
							return xaBeWasmVImports(
								bv,
								alTail(lr),
								end,
								alWrap((rem - 1)),
								alPut(st, "nimp-tab", alWrap((xaBeWasmVSget(st, "nimp-tab") + 1))),
								wo,
							)
						}
					}
				} else if (kind == 2) {
					if (xaBeWasmVSget(st, "nmem") > 0) {
						return "multiple linear memories declared/imported"
					} else {
						lr := xaBeWasmVLimits(bv, p3, end, true, 65536)
						if stringp(lr) {
							return lr
						} else {
							return xaBeWasmVImports(
								bv,
								alTail(lr),
								end,
								alWrap((rem - 1)),
								alPut(alPut(st, "nmem", 1), "min-pages", alHead(lr)),
								wo,
							)
						}
					}
				} else if (kind == 3) {
					if (alWrap((p3 + 2)) > end) {
						return "truncated global import"
					} else if (!(alTruthy(xaBeWasmVValtypeOkP(alVecRef(bv, p3), wo)))) {
						return "invalid or forbidden global import valtype"
					} else if ((!(alVecRef(bv, alWrap((p3 + 1))) == 0)) && (!(alVecRef(bv, alWrap((p3 + 1))) == 1))) {
						return "invalid global import mutability flag"
					} else {
						return xaBeWasmVImports(
							bv,
							alWrap((p3 + 2)),
							end,
							alWrap((rem - 1)),
							alPut(st, "nimp-glob", alWrap((xaBeWasmVSget(st, "nimp-glob") + 1))),
							wo,
						)
					}
				} else if (kind == 4) {
					if alTruthy(xaBeWasmVWo(wo, "no-eh")) {
						return "tag import emitted under --wasm-no-eh"
					} else if (p3 >= end) {
						return "truncated tag import"
					} else if (!(alVecRef(bv, p3) == 0)) {
						return "invalid tag import attribute byte"
					} else {
						tr := xaBeWasmVUleb(bv, alWrap((p3 + 1)), end, 0, 0)
						if stringp(tr) {
							return tr
						} else if (alHead(tr) >= ntypes) {
							return "tag import type index out of bounds"
						} else {
							return xaBeWasmVImports(
								bv,
								alTail(tr),
								end,
								alWrap((rem - 1)),
								alPut(st, "ntag", alWrap((xaBeWasmVSget(st, "ntag") + 1))),
								wo,
							)
						}
					}
				} else {
					return alCat("unknown import kind ", alStr(kind))
				}
			}
		}
	}
}

// Verify `rem` Table section (`id == 4`) entries; returns nil or error string.
// local
func xaBeWasmVTables(bv any, pos any, end any, rem any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Table section"
		}
	} else if (pos >= end) {
		return "truncated Table entry"
	} else if (!(alTruthy(xaBeWasmVReftypeP(alVecRef(bv, pos))))) {
		return "invalid Table reftype byte"
	} else {
		lr := xaBeWasmVLimits(bv, alWrap((pos + 1)), end, nil, 4294967295)
		if stringp(lr) {
			return alCat("Table limits: ", lr)
		} else {
			return xaBeWasmVTables(bv, alTail(lr), end, alWrap((rem - 1)))
		}
	}
}

// Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string.
// local
func xaBeWasmVTags(bv any, pos any, end any, rem any, ntypes any, wo any) any {
	if alTruthy(xaBeWasmVWo(wo, "no-eh")) {
		return "Tag section emitted under --wasm-no-eh"
	} else if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Tag section"
		}
	} else if (pos >= end) {
		return "truncated Tag entry"
	} else if (!(alVecRef(bv, pos) == 0)) {
		return "invalid Tag attribute byte"
	} else {
		tr := xaBeWasmVUleb(bv, alWrap((pos + 1)), end, 0, 0)
		if stringp(tr) {
			return alCat("Tag type index: ", tr)
		} else if (alHead(tr) >= ntypes) {
			return "Tag type index out of bounds"
		} else {
			return xaBeWasmVTags(bv, alTail(tr), end, alWrap((rem - 1)), ntypes, wo)
		}
	}
}

// Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string.
// local
func xaBeWasmVConstExpr(bv any, pos any, end any, st any, wo any) any {
	if (pos >= end) {
		return "truncated constant expression"
	} else {
		op := alVecRef(bv, pos)
		p1 := alWrap((pos + 1))
		if (op == 11) {
			return p1
		} else if (op == 65) {
			r := xaBeWasmVSleb32(bv, p1, end, 0, 0)
			if stringp(r) {
				return r
			} else {
				return xaBeWasmVConstExpr(bv, alTail(r), end, st, wo)
			}
		} else if (op == 66) {
			p2 := xaBeWasmVSkipSleb64(bv, p1, end, 0)
			if stringp(p2) {
				return p2
			} else {
				return xaBeWasmVConstExpr(bv, p2, end, st, wo)
			}
		} else if (op == 67) {
			if (alWrap((p1 + 4)) > end) {
				return "truncated f32.const"
			} else {
				return xaBeWasmVConstExpr(bv, alWrap((p1 + 4)), end, st, wo)
			}
		} else if (op == 68) {
			if (alWrap((p1 + 8)) > end) {
				return "truncated f64.const"
			} else {
				return xaBeWasmVConstExpr(bv, alWrap((p1 + 8)), end, st, wo)
			}
		} else if (op == 35) {
			r := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r) {
				return r
			} else if (alHead(r) >= xaBeWasmVSget(st, "nimp-glob")) {
				return "const expr global.get out of imported-global bounds"
			} else {
				return xaBeWasmVConstExpr(bv, alTail(r), end, st, wo)
			}
		} else if (op == 208) {
			if ((p1 >= end) || (!(alTruthy(xaBeWasmVReftypeP(alVecRef(bv, p1)))))) {
				return "invalid ref.null reftype in const expr"
			} else {
				return xaBeWasmVConstExpr(bv, alWrap((p1 + 1)), end, st, wo)
			}
		} else if (op == 210) {
			r := xaBeWasmVUleb(bv, p1, end, 0, 0)
			nf := alWrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")))
			if stringp(r) {
				return r
			} else if (alHead(r) >= nf) {
				return "const expr ref.func index out of bounds"
			} else {
				return xaBeWasmVConstExpr(bv, alTail(r), end, st, wo)
			}
		} else if (op == 253) {
			if alTruthy(xaBeWasmVWo(wo, "no-simd")) {
				return "SIMD v128.const emitted under --wasm-no-simd"
			} else if ((p1 >= end) || (!(alVecRef(bv, p1) == 12)) || (alWrap((p1 + 17)) > end)) {
				return "invalid or truncated SIMD const expr"
			} else {
				return xaBeWasmVConstExpr(bv, alWrap((p1 + 17)), end, st, wo)
			}
		} else {
			return alCat("invalid opcode ", alCat(alStr(op), " in constant expression"))
		}
	}
}

// Verify `rem` Global section (`id == 6`) entries; returns nil or error string.
// local
func xaBeWasmVGlobals(bv any, pos any, end any, rem any, st any, wo any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Global section"
		}
	} else if (alWrap((pos + 2)) > end) {
		return "truncated Global entry"
	} else if (!(alTruthy(xaBeWasmVValtypeOkP(alVecRef(bv, pos), wo)))) {
		return "invalid or forbidden Global valtype"
	} else if ((!(alVecRef(bv, alWrap((pos + 1))) == 0)) && (!(alVecRef(bv, alWrap((pos + 1))) == 1))) {
		return "invalid Global mutability flag"
	} else {
		p2 := xaBeWasmVConstExpr(bv, alWrap((pos + 2)), end, st, wo)
		if stringp(p2) {
			return alCat("Global init: ", p2)
		} else {
			return xaBeWasmVGlobals(bv, p2, end, alWrap((rem - 1)), st, wo)
		}
	}
}

// Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index.
// local
func xaBeWasmVExports(bv any, pos any, end any, rem any, st any, seen any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Export section"
		}
	} else {
		lr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(lr) {
			return alCat("Export name: ", lr)
		} else {
			ns := alTail(lr)
			ne := alWrap((ns + alHead(lr)))
			if (ne > end) {
				return "Export name overruns section"
			} else if (ne >= end) {
				return "truncated Export descriptor"
			} else {
				nk := formatSexp(xaBeWasmVSliceBs(bv, ns, ne, nil))
				kind := alVecRef(bv, ne)
				ir := xaBeWasmVUleb(bv, alWrap((ne + 1)), end, 0, 0)
				if (!(alGet(seen, nk) == nil)) {
					return "duplicate Export name"
				} else if stringp(ir) {
					return alCat("Export index: ", ir)
				} else {
					idx := alHead(ir)
					lim := func() any {
						if (kind == 0) {
							return alWrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")))
						} else if (kind == 1) {
							return alWrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab")))
						} else if (kind == 2) {
							return xaBeWasmVSget(st, "nmem")
						} else if (kind == 3) {
							return alWrap((xaBeWasmVSget(st, "nimp-glob") + xaBeWasmVSget(st, "nglob")))
						} else if (kind == 4) {
							return xaBeWasmVSget(st, "ntag")
						} else {
							return -1
						}
					}()
					if (lim < 0) {
						return alCat("unknown Export kind ", alStr(kind))
					} else if (idx >= lim) {
						return alCat("Export index ", alCat(alStr(idx), alCat(" out of bounds for kind ", alStr(kind))))
					} else {
						return xaBeWasmVExports(bv, alTail(ir), end, alWrap((rem - 1)), st, alPut(seen, nk, true))
					}
				}
			}
		}
	}
}

// Verify `rem` function indices in an Element segment against total function count `nf`.
// local
func xaBeWasmVElemFidxs(bv any, pos any, end any, rem any, nf any) any {
	if (rem <= 0) {
		return pos
	} else {
		fr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(fr) {
			return alCat("Element func index: ", fr)
		} else if (alHead(fr) >= nf) {
			return "Element func index out of bounds"
		} else {
			return xaBeWasmVElemFidxs(bv, alTail(fr), end, alWrap((rem - 1)), nf)
		}
	}
}

// Verify `rem` active Element segments (`id == 9`); returns nil or error string.
// local
func xaBeWasmVElems(bv any, pos any, end any, rem any, st any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Element section"
		}
	} else if (alWrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab"))) <= 0) {
		return "Element segment present without table"
	} else {
		fr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(fr) {
			return alCat("Element flag: ", fr)
		} else if (!(alHead(fr) == 0)) {
			return "unsupported non-active Element segment flag"
		} else if ((alTail(fr) >= end) || (!(alVecRef(bv, alTail(fr)) == 65))) {
			return "Element segment expected i32.const offset"
		} else {
			or1 := xaBeWasmVSleb32(bv, alWrap((alTail(fr) + 1)), end, 0, 0)
			if stringp(or1) {
				return alCat("Element offset: ", or1)
			} else if ((alTail(or1) >= end) || (!(alVecRef(bv, alTail(or1)) == 11))) {
				return "Element offset missing 0x0B end"
			} else {
				nr := xaBeWasmVUleb(bv, alWrap((alTail(or1) + 1)), end, 0, 0)
				if stringp(nr) {
					return alCat("Element func count: ", nr)
				} else {
					p2 := xaBeWasmVElemFidxs(
						bv,
						alTail(nr),
						end,
						alHead(nr),
						alWrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc"))),
					)
					if stringp(p2) {
						return p2
					} else {
						return xaBeWasmVElems(bv, p2, end, alWrap((rem - 1)), st)
					}
				}
			}
		}
	}
}

// Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string.
// local
func xaBeWasmVBrTbl(bv any, pos any, end any, rem any, depth any) any {
	if (rem <= 0) {
		return pos
	} else {
		lr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(lr) {
			return alCat("br_table label: ", lr)
		} else if (alHead(lr) >= depth) {
			return "br_table label exceeds block nesting depth"
		} else {
			return xaBeWasmVBrTbl(bv, alTail(lr), end, alWrap((rem - 1)), depth)
		}
	}
}

// Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string.
// local
func xaBeWasmVShufLanes(bv any, pos any, end any, k any) any {
	if (k >= 16) {
		return pos
	} else if (pos >= end) {
		return "truncated i8x16.shuffle lane mask"
	} else if (alVecRef(bv, pos) >= 32) {
		return "i8x16.shuffle lane index >= 32"
	} else {
		return xaBeWasmVShufLanes(bv, alWrap((pos + 1)), end, alWrap((k + 1)))
	}
}

// Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op.
// local
func xaBeWasmVSimdLaneMax(sub any) any {
	if (((sub >= 21) && (sub <= 23)) || (sub == 84) || (sub == 88)) {
		return 16
	} else if (((sub >= 24) && (sub <= 26)) || (sub == 85) || (sub == 89)) {
		return 8
	} else if (((sub >= 27) && (sub <= 28)) || ((sub >= 31) && (sub <= 32)) || (sub == 86) || (sub == 90)) {
		return 4
	} else if (((sub >= 29) && (sub <= 30)) || ((sub >= 33) && (sub <= 34)) || (sub == 87) || (sub == 91)) {
		return 2
	} else {
		return 0
	}
}

// Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string.
// local
func xaBeWasmVInstSimd(bv any, pos any, end any, st any, wo any) any {
	if alTruthy(xaBeWasmVWo(wo, "no-simd")) {
		return "SIMD128 opcode emitted under --wasm-no-simd"
	} else {
		sr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(sr) {
			return alCat("SIMD sub-opcode: ", sr)
		} else {
			sub := alHead(sr)
			p := alTail(sr)
			nmem := xaBeWasmVSget(st, "nmem")
			if ((sub <= 11) || (sub == 92) || (sub == 93)) {
				if (nmem <= 0) {
					return "SIMD memory op without linear memory"
				} else {
					r1 := xaBeWasmVUleb(bv, p, end, 0, 0)
					if stringp(r1) {
						return r1
					} else {
						r2 := xaBeWasmVUleb(bv, alTail(r1), end, 0, 0)
						if stringp(r2) {
							return r2
						} else {
							return alTail(r2)
						}
					}
				}
			} else if (sub == 12) {
				if (alWrap((p + 16)) > end) {
					return "truncated v128.const"
				} else {
					return alWrap((p + 16))
				}
			} else if (sub == 13) {
				return xaBeWasmVShufLanes(bv, p, end, 0)
			} else if ((sub >= 21) && (sub <= 34)) {
				if (p >= end) {
					return "truncated SIMD lane immediate"
				} else if (alVecRef(bv, p) >= xaBeWasmVSimdLaneMax(sub)) {
					return "SIMD lane index out of range"
				} else {
					return alWrap((p + 1))
				}
			} else if ((sub >= 84) && (sub <= 91)) {
				if (nmem <= 0) {
					return "SIMD lane memory op without linear memory"
				} else {
					r1 := xaBeWasmVUleb(bv, p, end, 0, 0)
					if stringp(r1) {
						return r1
					} else {
						r2 := xaBeWasmVUleb(bv, alTail(r1), end, 0, 0)
						if stringp(r2) {
							return r2
						} else if (alTail(r2) >= end) {
							return "truncated SIMD memory lane byte"
						} else if (alVecRef(bv, alTail(r2)) >= xaBeWasmVSimdLaneMax(sub)) {
							return "SIMD memory lane out of range"
						} else {
							return alWrap((alTail(r2) + 1))
						}
					}
				}
			} else if (sub <= 255) {
				return p
			} else {
				return alCat("unknown SIMD128 sub-opcode ", alStr(sub))
			}
		}
	}
}

// Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string.
// local
func xaBeWasmVInstFc(bv any, pos any, end any, st any) any {
	sr := xaBeWasmVUleb(bv, pos, end, 0, 0)
	if stringp(sr) {
		return alCat("0xFC sub-opcode: ", sr)
	} else {
		sub := alHead(sr)
		p := alTail(sr)
		nmem := xaBeWasmVSget(st, "nmem")
		if (sub <= 7) {
			return p
		} else if (sub == 8) {
			if (nmem <= 0) {
				return "memory.init without linear memory"
			} else {
				r1 := xaBeWasmVUleb(bv, p, end, 0, 0)
				if stringp(r1) {
					return r1
				} else if ((alTail(r1) >= end) || (!(alVecRef(bv, alTail(r1)) == 0))) {
					return "bad memory.init memidx"
				} else {
					return alWrap((alTail(r1) + 1))
				}
			}
		} else if (sub == 9) {
			r1 := xaBeWasmVUleb(bv, p, end, 0, 0)
			if stringp(r1) {
				return r1
			} else {
				return alTail(r1)
			}
		} else if (sub == 10) {
			if (nmem <= 0) {
				return "memory.copy without linear memory"
			} else if ((alWrap((p + 2)) > end) ||
				(!(alVecRef(bv, p) == 0)) ||
				(!(alVecRef(bv, alWrap((p + 1))) == 0))) {
				return "bad memory.copy memidx"
			} else {
				return alWrap((p + 2))
			}
		} else if (sub == 11) {
			if (nmem <= 0) {
				return "memory.fill without linear memory"
			} else if ((p >= end) || (!(alVecRef(bv, p) == 0))) {
				return "bad memory.fill memidx"
			} else {
				return alWrap((p + 1))
			}
		} else {
			return alCat("unknown 0xFC sub-opcode ", alStr(sub))
		}
	}
}

// Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string.
// local
func xaBeWasmVBlocktype(bv any, pos any, end any, st any, wo any) any {
	if (pos >= end) {
		return "truncated blocktype"
	} else {
		b := alVecRef(bv, pos)
		if ((b == 64) || alTruthy(xaBeWasmVValtypeOkP(b, wo))) {
			return alWrap((pos + 1))
		} else if (b == 123) {
			return "v128 blocktype emitted under --wasm-no-simd"
		} else {
			sr := xaBeWasmVSleb32(bv, pos, end, 0, 0)
			if stringp(sr) {
				return alCat("blocktype: ", sr)
			} else if ((alHead(sr) < 0) || (alHead(sr) >= xaBeWasmVSget(st, "ntypes"))) {
				return "blocktype type index out of bounds"
			} else {
				return alTail(sr)
			}
		}
	}
}

// Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string.
// local
func xaBeWasmVInstStep(op any, bv any, p1 any, end any, depth any, st any, wo any) any {
	nf := alWrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")))
	ntab := alWrap((xaBeWasmVSget(st, "nimp-tab") + xaBeWasmVSget(st, "ntab")))
	nglob := alWrap((xaBeWasmVSget(st, "nimp-glob") + xaBeWasmVSget(st, "nglob")))
	ntypes := xaBeWasmVSget(st, "ntypes")
	ntag := xaBeWasmVSget(st, "ntag")
	if ((op <= 1) ||
		(op == 15) ||
		(op == 26) ||
		(op == 27) ||
		(op == 209) ||
		((op >= 69) && (op <= 196))) {
		return p1
	} else if (op == 28) {
		cr := xaBeWasmVUleb(bv, p1, end, 0, 0)
		if stringp(cr) {
			return cr
		} else {
			return xaBeWasmVValtypes(bv, alTail(cr), end, alHead(cr), wo)
		}
	} else if ((op == 12) || (op == 13) || (op == 9)) {
		if ((op == 9) && alTruthy(xaBeWasmVWo(wo, "no-eh"))) {
			return "rethrow emitted under --wasm-no-eh"
		} else {
			r := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r) {
				return r
			} else if (alHead(r) >= depth) {
				return "branch label exceeds nesting depth"
			} else {
				return alTail(r)
			}
		}
	} else if (op == 14) {
		cr := xaBeWasmVUleb(bv, p1, end, 0, 0)
		if stringp(cr) {
			return cr
		} else {
			return xaBeWasmVBrTbl(bv, alTail(cr), end, alWrap((alHead(cr) + 1)), depth)
		}
	} else if (op == 8) {
		if alTruthy(xaBeWasmVWo(wo, "no-eh")) {
			return "throw emitted under --wasm-no-eh"
		} else {
			r := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r) {
				return r
			} else if (alHead(r) >= ntag) {
				return "throw tag index out of bounds"
			} else {
				return alTail(r)
			}
		}
	} else if ((op == 16) || (op == 18) || (op == 210)) {
		if ((op == 18) && alTruthy(xaBeWasmVWo(wo, "no-tail-call"))) {
			return "return_call emitted under --wasm-no-tail-call"
		} else {
			r := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r) {
				return r
			} else if (alHead(r) >= nf) {
				return "call/ref.func function index out of bounds"
			} else {
				return alTail(r)
			}
		}
	} else if ((op == 17) || (op == 19)) {
		if ((op == 19) && alTruthy(xaBeWasmVWo(wo, "no-tail-call"))) {
			return "return_call_indirect emitted under --wasm-no-tail-call"
		} else {
			r1 := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r1) {
				return r1
			} else if (alHead(r1) >= ntypes) {
				return "call_indirect type index out of bounds"
			} else {
				r2 := xaBeWasmVUleb(bv, alTail(r1), end, 0, 0)
				if stringp(r2) {
					return r2
				} else if (alHead(r2) >= ntab) {
					return "call_indirect table index out of bounds"
				} else {
					return alTail(r2)
				}
			}
		}
	} else if ((op >= 32) && (op <= 34)) {
		r := xaBeWasmVUleb(bv, p1, end, 0, 0)
		if stringp(r) {
			return r
		} else {
			return alTail(r)
		}
	} else if ((op == 35) || (op == 36)) {
		r := xaBeWasmVUleb(bv, p1, end, 0, 0)
		if stringp(r) {
			return r
		} else if (alHead(r) >= nglob) {
			return "global.get/set index out of bounds"
		} else {
			return alTail(r)
		}
	} else if ((op == 37) || (op == 38)) {
		r := xaBeWasmVUleb(bv, p1, end, 0, 0)
		if stringp(r) {
			return r
		} else if (alHead(r) >= ntab) {
			return "table.get/set index out of bounds"
		} else {
			return alTail(r)
		}
	} else if ((op >= 40) && (op <= 62)) {
		if (xaBeWasmVSget(st, "nmem") <= 0) {
			return "memory load/store without linear memory"
		} else {
			r1 := xaBeWasmVUleb(bv, p1, end, 0, 0)
			if stringp(r1) {
				return r1
			} else {
				r2 := xaBeWasmVUleb(bv, alTail(r1), end, 0, 0)
				if stringp(r2) {
					return r2
				} else {
					return alTail(r2)
				}
			}
		}
	} else if ((op == 63) || (op == 64)) {
		if (xaBeWasmVSget(st, "nmem") <= 0) {
			return "memory.size/grow without linear memory"
		} else if ((p1 >= end) || (!(alVecRef(bv, p1) == 0))) {
			return "invalid memory.size/grow index"
		} else {
			return alWrap((p1 + 1))
		}
	} else if (op == 65) {
		r := xaBeWasmVSleb32(bv, p1, end, 0, 0)
		if stringp(r) {
			return r
		} else {
			return alTail(r)
		}
	} else if (op == 66) {
		return xaBeWasmVSkipSleb64(bv, p1, end, 0)
	} else if (op == 67) {
		if (alWrap((p1 + 4)) > end) {
			return "truncated f32.const"
		} else {
			return alWrap((p1 + 4))
		}
	} else if (op == 68) {
		if (alWrap((p1 + 8)) > end) {
			return "truncated f64.const"
		} else {
			return alWrap((p1 + 8))
		}
	} else if (op == 208) {
		if ((p1 >= end) || (!(alTruthy(xaBeWasmVReftypeP(alVecRef(bv, p1)))))) {
			return "invalid ref.null"
		} else {
			return alWrap((p1 + 1))
		}
	} else if (op == 252) {
		return xaBeWasmVInstFc(bv, p1, end, st)
	} else if (op == 253) {
		return xaBeWasmVInstSimd(bv, p1, end, st, wo)
	} else {
		return alCat("unknown Wasm opcode ", alStr(op))
	}
}

// Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
// control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
// local
func xaBeWasmVCodeInsts(bv any, pos any, end any, depth any, st any, wo any) any {
	if (pos >= end) {
		return "unterminated Wasm function body (missing end opcode)"
	} else {
		op := alVecRef(bv, pos)
		p1 := alWrap((pos + 1))
		if ((op == 2) || (op == 3) || (op == 4) || (op == 6)) {
			if ((op == 6) && alTruthy(xaBeWasmVWo(wo, "no-eh"))) {
				return "try opcode emitted under --wasm-no-eh"
			} else {
				p2 := xaBeWasmVBlocktype(bv, p1, end, st, wo)
				if stringp(p2) {
					return p2
				} else {
					return xaBeWasmVCodeInsts(bv, p2, end, alWrap((depth + 1)), st, wo)
				}
			}
		} else if ((op == 5) || (op == 25)) {
			if ((op == 25) && alTruthy(xaBeWasmVWo(wo, "no-eh"))) {
				return "catch_all emitted under --wasm-no-eh"
			} else if (depth < 2) {
				return "else/catch_all outside structured block"
			} else {
				return xaBeWasmVCodeInsts(bv, p1, end, depth, st, wo)
			}
		} else if (op == 7) {
			if alTruthy(xaBeWasmVWo(wo, "no-eh")) {
				return "catch emitted under --wasm-no-eh"
			} else if (depth < 2) {
				return "catch outside try block"
			} else {
				r := xaBeWasmVUleb(bv, p1, end, 0, 0)
				if stringp(r) {
					return r
				} else if (alHead(r) >= xaBeWasmVSget(st, "ntag")) {
					return "catch tag index out of bounds"
				} else {
					return xaBeWasmVCodeInsts(bv, alTail(r), end, depth, st, wo)
				}
			}
		} else if (op == 24) {
			if alTruthy(xaBeWasmVWo(wo, "no-eh")) {
				return "delegate emitted under --wasm-no-eh"
			} else if (depth < 2) {
				return "delegate outside try block"
			} else {
				r := xaBeWasmVUleb(bv, p1, end, 0, 0)
				if stringp(r) {
					return r
				} else if (alHead(r) >= alWrap((depth - 1))) {
					return "delegate depth out of bounds"
				} else {
					return xaBeWasmVCodeInsts(bv, alTail(r), end, alWrap((depth - 1)), st, wo)
				}
			}
		} else if (op == 11) {
			nd := alWrap((depth - 1))
			if (nd == 0) {
				if (p1 == end) {
					return nil
				} else {
					return "trailing bytes after function body end"
				}
			} else {
				return xaBeWasmVCodeInsts(bv, p1, end, nd, st, wo)
			}
		} else {
			p2 := xaBeWasmVInstStep(op, bv, p1, end, depth, st, wo)
			if stringp(p2) {
				return p2
			} else {
				return xaBeWasmVCodeInsts(bv, p2, end, depth, st, wo)
			}
		}
	}
}

// Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk.
// local
func xaBeWasmVCodeBodies(bv any, pos any, end any, rem any, idx any, st any, wo any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Wasm Code section"
		}
	} else {
		sr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(sr) {
			return alCat("Code body ", alCat(alStr(idx), alCat(": ", sr)))
		} else {
			bsz := alHead(sr)
			bstart := alTail(sr)
			bend := alWrap((bstart + bsz))
			if ((bsz <= 0) || (bend > end)) {
				return alCat("Code body ", alCat(alStr(idx), " size out of section bounds"))
			} else if (!(alVecRef(bv, alWrap((bend - 1))) == 11)) {
				return alCat("Code body ", alCat(alStr(idx), " missing trailing 0x0B end opcode"))
			} else {
				lr := xaBeWasmVUleb(bv, bstart, bend, 0, 0)
				if stringp(lr) {
					return alCat("Code body ", alCat(alStr(idx), alCat(" locals: ", lr)))
				} else {
					pcode := xaBeWasmVSkipLocals(bv, alTail(lr), bend, alHead(lr), 0, wo)
					if stringp(pcode) {
						return alCat("Code body ", alCat(alStr(idx), alCat(": ", pcode)))
					} else if (pcode >= bend) {
						return alCat("Code body ", alCat(alStr(idx), " has empty instruction stream"))
					} else {
						ierr := xaBeWasmVCodeInsts(bv, pcode, bend, 1, st, wo)
						if (!(ierr == nil)) {
							return alCat("Code body ", alCat(alStr(idx), alCat(": ", ierr)))
						} else {
							return xaBeWasmVCodeBodies(bv, bend, end, alWrap((rem - 1)), alWrap((idx + 1)), st, wo)
						}
					}
				}
			}
		}
	}
}

// Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants.
// local
func xaBeWasmVMemory(bv any, pos any, end any, st any, wo any) any {
	if alTruthy(xaBeWasmVWo(wo, "import-memory")) {
		return "Memory section emitted under --wasm-import-memory"
	} else if (xaBeWasmVSget(st, "nmem") > 0) {
		return "Memory section present alongside imported linear memory"
	} else {
		cr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(cr) {
			return alCat("Memory section: ", cr)
		} else if (!(alHead(cr) == 1)) {
			return "Memory section must declare exactly 1 memory"
		} else {
			lr := xaBeWasmVLimits(bv, alTail(cr), end, true, 65536)
			if stringp(lr) {
				return alCat("Memory section: ", lr)
			} else if (!(alTail(lr) == end)) {
				return "trailing bytes in Memory section"
			} else {
				return alPut(alPut(st, "nmem", 1), "min-pages", alHead(lr))
			}
		}
	}
}

// Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string.
// local
func xaBeWasmVDatas(bv any, pos any, end any, rem any, minBytes any, idx any) any {
	if (rem <= 0) {
		if (pos == end) {
			return nil
		} else {
			return "trailing bytes in Data section"
		}
	} else {
		fr := xaBeWasmVUleb(bv, pos, end, 0, 0)
		if stringp(fr) {
			return alCat("Data segment ", alCat(alStr(idx), alCat(": ", fr)))
		} else if (!(alHead(fr) == 0)) {
			return alCat("Data segment ", alCat(alStr(idx), " unsupported non-active flag"))
		} else if (minBytes < 0) {
			return alCat("Data segment ", alCat(alStr(idx), " active segment without declared/imported memory"))
		} else if ((alTail(fr) >= end) || (!(alVecRef(bv, alTail(fr)) == 65))) {
			return alCat("Data segment ", alCat(alStr(idx), " expected i32.const offset expression"))
		} else {
			or1 := xaBeWasmVSleb32(bv, alWrap((alTail(fr) + 1)), end, 0, 0)
			if stringp(or1) {
				return alCat("Data segment ", alCat(alStr(idx), alCat(" offset: ", or1)))
			} else if ((alTail(or1) >= end) || (!(alVecRef(bv, alTail(or1)) == 11))) {
				return alCat("Data segment ", alCat(alStr(idx), " offset expr missing 0x0B end"))
			} else {
				lr := xaBeWasmVUleb(bv, alWrap((alTail(or1) + 1)), end, 0, 0)
				if stringp(lr) {
					return alCat("Data segment ", alCat(alStr(idx), alCat(" len: ", lr)))
				} else {
					off := alHead(or1)
					dlen := alHead(lr)
					dend := alWrap((alTail(lr) + dlen))
					if (off < 0) {
						return alCat("Data segment ", alCat(alStr(idx), " has negative i32 offset"))
					} else if (dend > end) {
						return alCat("Data segment ", alCat(alStr(idx), " payload out of section bounds"))
					} else if ((off + dlen) > minBytes) {
						return alCat("Data segment ", alCat(alStr(idx), " exceeds initial memory min-pages limit"))
					} else {
						return xaBeWasmVDatas(bv, dend, end, alWrap((rem - 1)), minBytes, alWrap((idx + 1)))
					}
				}
			}
		}
	}
}

// Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string.
// local
func xaBeWasmVSecBody(id any, bv any, p0 any, p1 any, st any, wo any) any {
	if (id == 0) {
		e := xaBeWasmVCustom(bv, p0, p1, wo)
		if (e == nil) {
			return st
		} else {
			return e
		}
	} else if (id == 1) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Type section: ", r)
		} else {
			e := xaBeWasmVTypes(bv, alTail(r), p1, alHead(r), wo)
			if (e == nil) {
				return alPut(st, "ntypes", alHead(r))
			} else {
				return e
			}
		}
	} else if (id == 2) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Import section: ", r)
		} else {
			return xaBeWasmVImports(bv, alTail(r), p1, alHead(r), st, wo)
		}
	} else if (id == 3) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Function section: ", r)
		} else {
			e := xaBeWasmVFuncSec(bv, alTail(r), p1, alHead(r), xaBeWasmVSget(st, "ntypes"))
			if (e == nil) {
				return alPut(st, "nfunc", alHead(r))
			} else {
				return e
			}
		}
	} else if (id == 4) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Table section: ", r)
		} else {
			e := xaBeWasmVTables(bv, alTail(r), p1, alHead(r))
			if (e == nil) {
				return alPut(st, "ntab", alHead(r))
			} else {
				return e
			}
		}
	} else if (id == 5) {
		return xaBeWasmVMemory(bv, p0, p1, st, wo)
	} else if (id == 13) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Tag section: ", r)
		} else {
			e := xaBeWasmVTags(bv, alTail(r), p1, alHead(r), xaBeWasmVSget(st, "ntypes"), wo)
			if (e == nil) {
				return alPut(st, "ntag", alWrap((xaBeWasmVSget(st, "ntag") + alHead(r))))
			} else {
				return e
			}
		}
	} else if (id == 6) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Global section: ", r)
		} else {
			e := xaBeWasmVGlobals(bv, alTail(r), p1, alHead(r), st, wo)
			if (e == nil) {
				return alPut(st, "nglob", alHead(r))
			} else {
				return e
			}
		}
	} else if (id == 7) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Export section: ", r)
		} else {
			e := xaBeWasmVExports(bv, alTail(r), p1, alHead(r), st, map[any]any{})
			if (e == nil) {
				return st
			} else {
				return e
			}
		}
	} else if (id == 8) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		nf := alWrap((xaBeWasmVSget(st, "nimp-fn") + xaBeWasmVSget(st, "nfunc")))
		if stringp(r) {
			return alCat("Start section: ", r)
		} else if (!(alTail(r) == p1)) {
			return "trailing bytes in Start section"
		} else if (alHead(r) >= nf) {
			return "Start section function index out of bounds"
		} else {
			return st
		}
	} else if (id == 9) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Element section: ", r)
		} else {
			e := xaBeWasmVElems(bv, alTail(r), p1, alHead(r), st)
			if (e == nil) {
				return st
			} else {
				return e
			}
		}
	} else if (id == 12) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("DataCount section: ", r)
		} else if (!(alTail(r) == p1)) {
			return "trailing bytes in DataCount section"
		} else {
			return alPut(st, "ndcnt", alHead(r))
		}
	} else if (id == 10) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		if stringp(r) {
			return alCat("Code section: ", r)
		} else {
			e := xaBeWasmVCodeBodies(bv, alTail(r), p1, alHead(r), 0, st, wo)
			if (e == nil) {
				return alPut(st, "ncode", alHead(r))
			} else {
				return e
			}
		}
	} else if (id == 11) {
		r := xaBeWasmVUleb(bv, p0, p1, 0, 0)
		ndcnt := alGet(st, "ndcnt")
		if stringp(r) {
			return alCat("Data section: ", r)
		} else if ((!(ndcnt == nil)) && (!(alHead(r) == ndcnt))) {
			return "DataCount section count != Data section count"
		} else {
			nmem := xaBeWasmVSget(st, "nmem")
			mb := func() any { if (nmem > 0) { return (xaBeWasmVSget(st, "min-pages") * 65536) }; return -1 }()
			e := xaBeWasmVDatas(bv, alTail(r), p1, alHead(r), mb, 0)
			if (e == nil) {
				return alPut(st, "ndata", alHead(r))
			} else {
				return e
			}
		}
	} else {
		return st
	}
}

// Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options.
// local
func xaBeWasmVSecs(bv any, pos any, n any, prevRk any, st any, wo any) any {
	if (pos == n) {
		nfunc := xaBeWasmVSget(st, "nfunc")
		ncode := xaBeWasmVSget(st, "ncode")
		ndcnt := alGet(st, "ndcnt")
		ndata := xaBeWasmVSget(st, "ndata")
		if (!(nfunc == ncode)) {
			return alCat("Function section count (", alCat(alStr(nfunc), alCat(") != Code section count (", alCat(alStr(ncode), ")"))))
		} else if ((!(ndcnt == nil)) && (!(ndcnt == ndata))) {
			return "DataCount section count != Data section count"
		} else if (alTruthy(xaBeWasmVWo(wo, "import-memory")) && (xaBeWasmVSget(st, "nmem") <= 0)) {
			return "--wasm-import-memory enabled but no imported linear memory found"
		} else {
			return nil
		}
	} else {
		id := alVecRef(bv, pos)
		rk := xaBeWasmVSecRank(id)
		sr := xaBeWasmVUleb(bv, alWrap((pos + 1)), n, 0, 0)
		if (rk < 0) {
			return alCat("unknown Wasm section id ", alStr(id))
		} else if ((rk > 0) && (rk <= prevRk)) {
			return alCat("Wasm section id ", alCat(alStr(id), " violates canonical section order"))
		} else if stringp(sr) {
			return alCat("section ", alCat(alStr(id), alCat(" size: ", sr)))
		} else {
			p0 := alTail(sr)
			p1 := alWrap((p0 + alHead(sr)))
			nrk := func() any { if (rk > 0) { return rk }; return prevRk }()
			if (p1 > n) {
				return alCat("section ", alCat(alStr(id), " overruns EOF"))
			} else {
				st1 := xaBeWasmVSecBody(id, bv, p0, p1, st, wo)
				if stringp(st1) {
					return st1
				} else {
					return xaBeWasmVSecs(bv, p1, n, nrk, st1, wo)
				}
			}
		}
	}
}

// Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`.
// local
func xaBeWasmVStrToVec(s any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeWasmVStrToVec(s, alWrap((i + 1)), n, alCons(alAt(s, i), acc))
	}
}

// Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string.
func xaBeWasmVerifyBinOpts(bytes any, wo any) any {
	bv := func() any {
		if stringp(bytes) {
			n := alLen(bytes)
			return xaBeWasmVStrToVec(bytes, 0, n, nil)
		} else {
			return xaAirListToVec(bytes)
		}
	}()
	n := alLen(bv)
	if (n < 8) {
		return "Wasm binary shorter than 8-byte header"
	} else if (!((alVecRef(bv, 0) == 0) &&
		(alVecRef(bv, 1) == 97) &&
		(alVecRef(bv, 2) == 115) &&
		(alVecRef(bv, 3) == 109) &&
		(alVecRef(bv, 4) == 1) &&
		(alVecRef(bv, 5) == 0) &&
		(alVecRef(bv, 6) == 0) &&
		(alVecRef(bv, 7) == 0))) {
		return "invalid Wasm magic/version header"
	} else {
		return xaBeWasmVSecs(bv, 8, n, 0, map[any]any{}, wo)
	}
}

// Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string.
func xaBeWasmVerifyBin(bytes any) any {
	return xaBeWasmVerifyBinOpts(bytes, nil)
}

// Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`.
// local
func xaBeWasmVCountVals(ks any, vt any, n any) any {
	if (ks == nil) {
		return n
	} else if alTruthy(xaBeWasmValP(alHead(ks), vt)) {
		return xaBeWasmVCountVals(alTail(ks), vt, alWrap((n + 1)))
	} else {
		return xaBeWasmVCountVals(alTail(ks), vt, n)
	}
}

// Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`.
// local
func xaBeWasmVShadowOne(f any, maxSlots any, availBytes any, mc any) any {
	vt := xaAirFnValtbl(f)
	nv := xaBeWasmVCountVals(mapKeys(vt), vt, 0)
	blks := xaAirFnBlocks(f)
	nb := xaAirVNblks(blks)
	nogc := func() any {
		if (mc == nil) {
			return map[any]any{}
		} else {
			g := alGet(mc, "nogc")
			if (g == nil) {
				return map[any]any{}
			} else {
				return g
			}
		}
	}()
	fnRes := func() any {
		info := func() any { if ((mc == nil) || (alGet(mc, "fns") == nil)) { return nil }; return xaBeWasmFnInfo(xaAirFnName(f), mc) }()
		if (info == nil) {
			return xaBeWasmResVts(xaAirFnRets(f))
		} else {
			return xaBeWasmInfoRvts(info)
		}
	}()
	scan := func() any { if (availBytes <= 0) { return nil }; return xaBeWasmScanFn(blks, 0, nb, fnRes, mc, 0, 0, map[any]any{}, nil, nil) }()
	s := func() any { if (scan == nil) { return 0 }; return nth(0, scan) }()
	r := func() any { if (scan == nil) { return 0 }; return nth(1, scan) }()
	hasCall := func() any { if (scan == nil) { return nil }; return nth(4, scan) }()
	nat := func() any {
		if (!alTruthy(hasCall)) {
			return 0
		} else {
			fps := xaAirFnParams(f)
			np := xaListLen(fps)
			eps := func() any { if (nb > 0) { return xaAirBlkParams(xaAirVBlkAt(blks, 0)) }; return nil }()
			sp := xaBeWasmSeedParams(fps, eps, 0, map[any]any{}, map[any]any{})
			al := xaBeWasmAssignLocals(blks, 0, nb, alHead(sp), alTail(sp), np, nil)
			ntemp := func() any {
				if (alTruthy(xaBeWasmHasV128LocalP(nth(3, al))) ||
					alTruthy(xaBeWasmFnHasSdotP(blks, 0, nb)) ||
					alTruthy(xaBeWasmFnHasF64LoadxP(blks, 0, nb))) {
					return 21
				} else {
					return 17
				}
			}()
			return xaBeWasmNativeReserve(alWrap((np + alWrap((ntemp + xaListLen(nth(3, al)))))))
		}
	}()
	rb := alWrap((xaBeWasmAlign(r, 16) + nat))
	worstTot := alWrap((alWrap((8 * alWrap((alWrap((nv + s)) + 2)))) + rb))
	if ((nv <= maxSlots) && ((availBytes <= 0) || (worstTot <= availBytes))) {
		return nil
	} else {
		cfg := xaBeWasmCfgInfo(blks, vt)
		livein := xaBeWasmLiveFix(nth(2, cfg), map[any]any{}, nb)
		across := xaBeWasmAcrossAll(blks, nth(2, cfg), livein, 0, nb, vt, nogc, map[any]any{})
		k := alTail(xaBeWasmAssignSlots(mapKeys(across), across, map[any]any{}, 0))
		tot := alWrap((alWrap((8 * alWrap((alWrap((k + s)) + 2)))) + rb))
		if (k > maxSlots) {
			return alCat("function ", alCat(alStr(xaAirFnName(f)), alCat(" requires ", alCat(alStr(k), alCat(" shadow slots exceeding target cap ", alStr(maxSlots))))))
		} else if ((availBytes > 0) && (tot > availBytes)) {
			return alCat("function ", alCat(alStr(xaAirFnName(f)), alCat(" requires ", alCat(alStr(tot), alCat(" shadow-frame bytes exceeding target cap ", alStr(availBytes))))))
		} else {
			return nil
		}
	}
}

// Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits.
// local
func xaBeWasmVShadowFnsMc(fns any, maxSlots any, availBytes any, mc any) any {
	if (fns == nil) {
		return nil
	} else {
		err := xaBeWasmVShadowOne(alHead(fns), maxSlots, availBytes, mc)
		if (!(err == nil)) {
			return err
		} else {
			return xaBeWasmVShadowFnsMc(alTail(fns), maxSlots, availBytes, mc)
		}
	}
}

// Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`.
// local
func xaBeWasmVShadowFns(fns any, maxSlots any) any {
	return xaBeWasmVShadowFnsMc(fns, maxSlots, 0, nil)
}

// Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534).
func xaBeWasmVMaxSlots(mc any) any {
	return alWrap((alShr(alWrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))), 4) - 2))
}

// Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`).
func xaBeWasmVAvailBytes(mc any) any {
	return alWrap((alWrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))) - 16384))
}

// Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
// alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
// sections, instruction streams, index bounds, and `--wasm-*` feature gates.
func xaBeWasmVerifyIrMod(ufns any, wasmBytes any, mc any) any {
	maxSlots := xaBeWasmVMaxSlots(mc)
	availBytes := xaBeWasmVAvailBytes(mc)
	serr := xaBeWasmVShadowFnsMc(ufns, maxSlots, availBytes, mc)
	berr := func() any { if (serr == nil) { return xaBeWasmVerifyBinOpts(wasmBytes, alGet(mc, "wo")) }; return serr }()
	if (!(berr == nil)) {
		panic(alCat("Wasm --verify-ir failed: ", berr))
	} else {
		return true
	}
}

// Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates).
// local
func xaBeWasmVSelftestExtra() any {
	badDnomem := []any{0, 97, 115, 109, 1, 0, 0, 0, 11, 7, 1, 0, 65, 16, 11, 1, 42}
	badDupmem := []any{0, 97, 115, 109, 1, 0, 0, 0, 2, 10, 1, 3, 101, 110, 118, 1, 109, 2, 0, 1, 5, 3, 1, 0, 1}
	badTidx := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 5, 10, 4, 1, 2, 0, 11}
	badTform := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 97, 0, 0}
	badTval := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 5, 1, 96, 1, 153, 0}
	badOpc := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 5, 1, 3, 0, 255, 11}
	badUnbal := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 2, 64, 11}
	badDupexp := []any{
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
		3,
		2,
		1,
		0,
		7,
		9,
		2,
		1,
		102,
		0,
		0,
		1,
		102,
		0,
		0,
		10,
		4,
		1,
		2,
		0,
		11,
	}
	badOobexp := []any{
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
		3,
		2,
		1,
		0,
		7,
		5,
		1,
		1,
		102,
		0,
		99,
		10,
		4,
		1,
		2,
		0,
		11,
	}
	badCust := []any{0, 97, 115, 109, 1, 0, 0, 0, 0, 1, 10}
	badOobcall := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 16, 99, 11}
	badLoovf := []any{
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
		3,
		2,
		1,
		0,
		10,
		12,
		1,
		10,
		2,
		255,
		255,
		255,
		255,
		15,
		127,
		1,
		127,
		11,
	}
	badDcnt := []any{0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 0, 1, 12, 1, 2, 11, 7, 1, 0, 65, 16, 11, 1, 42}
	hasRcall := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 18, 0, 11}
	hasSimd := []any{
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
		3,
		2,
		1,
		0,
		10,
		23,
		1,
		21,
		0,
		253,
		12,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		0,
		26,
		11,
	}
	hasTag := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 13, 3, 1, 0, 0}
	prAlloca := xaAirParseMod(
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("big_a"),
				nil,
				alSym("->"),
				[]any{alSym("i64")},
				[]any{alSym("attrs"), []any{alSym("effects")}},
				[]any{
					alSym("block"),
					alSym("entry"),
					nil,
					[]any{
						alSym("="),
						[]any{alSym("p"), alSym("ptr")},
						[]any{alSym("l.alloca"), []any{alSym("i"), 200000}},
					},
					[]any{alSym("="), []any{alSym("x"), alSym("i64")}, []any{alSym("l.ptr.to.i64"), alSym("p")}},
					[]any{alSym("ret"), alSym("x")},
				},
			},
		},
	)
	fnsA := func() any { if alTruthy(xaAirErrP(prAlloca)) { return nil }; return xaAirModFuncs(alTail(prAlloca)) }()
	mcCmp := alPut(map[any]any{}, "wo", alPut(map[any]any{}, "compact", true))
	allocaRej := func() any { if (fnsA == nil) { return nil }; return xaBeWasmVShadowFnsMc(fnsA, xaBeWasmVMaxSlots(mcCmp), xaBeWasmVAvailBytes(mcCmp), mcCmp) }()
	return (stringp(xaBeWasmVerifyBin(badDnomem)) &&
		stringp(xaBeWasmVerifyBin(badDupmem)) &&
		stringp(xaBeWasmVerifyBin(badTidx)) &&
		stringp(xaBeWasmVerifyBin(badTform)) &&
		stringp(xaBeWasmVerifyBin(badTval)) &&
		stringp(xaBeWasmVerifyBin(badOpc)) &&
		stringp(xaBeWasmVerifyBin(badUnbal)) &&
		stringp(xaBeWasmVerifyBin(badDupexp)) &&
		stringp(xaBeWasmVerifyBin(badOobexp)) &&
		stringp(xaBeWasmVerifyBin(badCust)) &&
		stringp(xaBeWasmVerifyBin(badOobcall)) &&
		stringp(xaBeWasmVerifyBin(badLoovf)) &&
		stringp(xaBeWasmVerifyBin(badDcnt)) &&
		(xaBeWasmVerifyBinOpts(hasRcall, nil) == nil) &&
		stringp(xaBeWasmVerifyBinOpts(hasRcall, alPut(map[any]any{}, "no-tail-call", true))) &&
		(xaBeWasmVerifyBinOpts(hasSimd, nil) == nil) &&
		stringp(xaBeWasmVerifyBinOpts(hasSimd, alPut(map[any]any{}, "no-simd", true))) &&
		(xaBeWasmVerifyBinOpts(hasTag, nil) == nil) &&
		stringp(xaBeWasmVerifyBinOpts(hasTag, alPut(map[any]any{}, "no-eh", true))) &&
		stringp(allocaRej) &&
		(stringFind(allocaRej, "shadow-frame bytes exceeding target cap", 0) >= 0))
}

// CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement.
// !caps: (!io !try)
func xaBeWasmVerifyBinSelftestCli() any {
	valid := []any{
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
		3,
		2,
		1,
		0,
		5,
		4,
		1,
		1,
		2,
		4,
		10,
		4,
		1,
		2,
		0,
		11,
		11,
		7,
		1,
		0,
		65,
		16,
		11,
		1,
		42,
	}
	badMagic := []any{0, 97, 115, 108, 1, 0, 0, 0}
	badTrunc := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 10, 1, 96}
	badOrder := []any{0, 97, 115, 109, 1, 0, 0, 0, 3, 2, 1, 0, 1, 4, 1, 96, 0, 0}
	badCount := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 2, 0, 0, 10, 4, 1, 2, 0, 11}
	badEnd := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 4, 1, 2, 0, 1}
	badMem := []any{0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 8, 4}
	badSleb5 := []any{
		0,
		97,
		115,
		109,
		1,
		0,
		0,
		0,
		5,
		4,
		1,
		1,
		2,
		4,
		11,
		11,
		1,
		0,
		65,
		255,
		255,
		255,
		255,
		64,
		11,
		1,
		42,
	}
	badDmin := []any{0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 1, 4, 11, 9, 1, 0, 65, 128, 128, 4, 11, 1, 42}
	badFtrail := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 1, 0, 99, 10, 4, 1, 2, 0, 11}
	badLtype := []any{0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 1, 1, 99, 11}
	capDef := xaBeWasmVMaxSlots(alPut(map[any]any{}, "wo", map[any]any{}))
	capCmp := xaBeWasmVMaxSlots(alPut(map[any]any{}, "wo", alPut(map[any]any{}, "compact", true)))
	prSh := xaAirParseMod(
		[]any{
			alSym("air-module"),
			alSym("m"),
			[]any{
				alSym("func"),
				alSym("live4"),
				[]any{
					[]any{alSym("a"), alSym("val")},
					[]any{alSym("b"), alSym("val")},
					[]any{alSym("c"), alSym("val")},
					[]any{alSym("d"), alSym("val")},
				},
				alSym("->"),
				[]any{alSym("val")},
				[]any{alSym("attrs"), []any{alSym("effects"), alSym("alloc")}},
				[]any{
					alSym("block"),
					alSym("entry"),
					[]any{
						[]any{alSym("a"), alSym("val")},
						[]any{alSym("b"), alSym("val")},
						[]any{alSym("c"), alSym("val")},
						[]any{alSym("d"), alSym("val")},
					},
					[]any{
						alSym("="),
						[]any{alSym("r"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("a"), alSym("b")},
					},
					[]any{
						alSym("="),
						[]any{alSym("r2"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("r"), alSym("c")},
					},
					[]any{
						alSym("="),
						[]any{alSym("r3"), alSym("val")},
						[]any{alSym("call.rt"), []any{alSym("sym"), alSym("rt_b_cons")}, alSym("r2"), alSym("d")},
					},
					[]any{alSym("ret"), alSym("r3")},
				},
			},
		},
	)
	fnsSh := func() any { if alTruthy(xaAirErrP(prSh)) { return nil }; return xaAirModFuncs(alTail(prSh)) }()
	shRej := func() any { if (fnsSh == nil) { return nil }; return xaBeWasmVShadowFns(fnsSh, 1) }()
	shOk := func() any { if (fnsSh == nil) { return "parse-err" }; return xaBeWasmVShadowFns(fnsSh, 2) }()
	irvBad := xaTry(
		func() any {
			return xaBeWasmVerifyIrMod(nil, badEnd, alPut(map[any]any{}, "wo", map[any]any{}))
		},
	)
	extraOk := xaBeWasmVSelftestExtra()
	ok := alAnd(
		(xaBeWasmVerifyBin(valid) == nil),
		func() any {
			return alAnd(
				stringp(xaBeWasmVerifyBin(badMagic)),
				func() any {
					return alAnd(
						stringp(xaBeWasmVerifyBin(badTrunc)),
						func() any {
							return alAnd(
								stringp(xaBeWasmVerifyBin(badOrder)),
								func() any {
									return alAnd(
										stringp(xaBeWasmVerifyBin(badCount)),
										func() any {
											return alAnd(
												stringp(xaBeWasmVerifyBin(badEnd)),
												func() any {
													return alAnd(
														stringp(xaBeWasmVerifyBin(badMem)),
														func() any {
															return alAnd(
																stringp(xaBeWasmVerifyBin(badSleb5)),
																func() any {
																	return alAnd(
																		stringp(xaBeWasmVerifyBin(badDmin)),
																		func() any {
																			return alAnd(
																				stringp(xaBeWasmVerifyBin(badFtrail)),
																				func() any {
																					return alAnd(
																						stringp(xaBeWasmVerifyBin(badLtype)),
																						func() any {
																							return alAnd(
																								(capCmp < capDef),
																								func() any {
																									return alAnd(
																										stringp(shRej),
																										func() any {
																											return alAnd(
																												(stringFind(shRej, "shadow slots exceeding target cap", 0) >= 0),
																												func() any {
																													return alAnd(
																														(shOk == nil),
																														func() any {
																															return alAnd(alEq(alAt(irvBad, 0), alSym("err")), func() any { return extraOk })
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
				},
			)
		},
	)
	if alTruthy(ok) {
		print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback")
		return 0
	} else {
		print(
			alCat("[FAIL] xa-be-wasm-verify-bin self-test failed: ", formatSexp(
				[]any{
					alSym("v"),
					xaBeWasmVerifyBin(valid),
					alSym("dmin"),
					xaBeWasmVerifyBin(badDmin),
					alSym("sleb"),
					xaBeWasmVerifyBin(badSleb5),
					alSym("ft"),
					xaBeWasmVerifyBin(badFtrail),
					alSym("lt"),
					xaBeWasmVerifyBin(badLtype),
					alSym("pr"),
					alHead(prSh),
					alSym("rej"),
					shRej,
					alSym("ok"),
					shOk,
					alSym("irv"),
					irvBad,
					alSym("extra"),
					extraOk,
				},
			)),
		)
		return 1
	}
}

// Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`.
func xaBeWasmAdjPeers(u any, xs any, s any) any {
	if (xs == nil) {
		return s
	} else if alEqual(alHead(xs), u) {
		return xaBeWasmAdjPeers(u, alTail(xs), s)
	} else {
		return xaBeWasmAdjPeers(u, alTail(xs), alPut(s, alHead(xs), true))
	}
}

// Record pairwise interference among every `val` name in one safepoint `across` set `xs`.
func xaBeWasmAdjSet(rem any, xs any, adj any) any {
	if (rem == nil) {
		return adj
	} else {
		u := alHead(rem)
		cur := func() any {
			v := alGet(adj, u)
			if (v == nil) {
				return map[any]any{}
			} else {
				return v
			}
		}()
		return xaBeWasmAdjSet(alTail(rem), xs, alPut(adj, u, xaBeWasmAdjPeers(u, xs, cur)))
	}
}

// Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets.
func xaBeWasmBuildAdj(keys any, across any, adj any) any {
	if (keys == nil) {
		return adj
	} else {
		xs := alGet(across, alHead(keys))
		return xaBeWasmBuildAdj(alTail(keys), across, xaBeWasmAdjSet(xs, xs, adj))
	}
}

// Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`.
func xaBeWasmUsedColors(nbrs any, m any, used any) any {
	if (nbrs == nil) {
		return used
	} else {
		c := alGet(m, alHead(nbrs))
		return xaBeWasmUsedColors(
			alTail(nbrs),
			m,
			func() any { if (c == nil) { return used }; return alPut(used, c, true) }(),
		)
	}
}

// Find the smallest non-negative shadow slot index absent from `used`.
func xaBeWasmFirstFreeColor(c any, used any) any {
	if (alGet(used, c) == nil) {
		return c
	} else {
		return xaBeWasmFirstFreeColor(alWrap((c + 1)), used)
	}
}

// Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`.
func xaBeWasmColorLoop(names any, adj any, m any, base any, k any) any {
	if (names == nil) {
		return alCons(m, k)
	} else if (!(alGet(m, alHead(names)) == nil)) {
		return xaBeWasmColorLoop(alTail(names), adj, m, base, k)
	} else {
		u := alHead(names)
		nbrs := func() any {
			v := alGet(adj, u)
			if (v == nil) {
				return nil
			} else {
				return mapKeys(v)
			}
		}()
		used := xaBeWasmUsedColors(nbrs, m, map[any]any{})
		c := xaBeWasmFirstFreeColor(base, used)
		k1 := func() any { if (c >= k) { return alWrap((c + 1)) }; return k }()
		return xaBeWasmColorLoop(alTail(names), adj, alPut(m, u, c), base, k1)
	}
}

// Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`.
func xaBeWasmSsyncOwners(xs any, slots any, m any) any {
	if (xs == nil) {
		return m
	} else {
		sl := alGet(slots, alHead(xs))
		return xaBeWasmSsyncOwners(
			alTail(xs),
			slots,
			func() any { if (sl == nil) { return m }; return alPut(m, sl, alHead(xs)) }(),
		)
	}
}

// Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`.
func xaBeWasmSsyncKillClob(ks any, s any, slots any, owners any) any {
	if (ks == nil) {
		return s
	} else {
		u := alHead(ks)
		sl := alGet(slots, u)
		ow := func() any { if (sl == nil) { return nil }; return alGet(owners, sl) }()
		return xaBeWasmSsyncKillClob(
			alTail(ks),
			func() any { if ((!(ow == nil)) && (!(alEqual(ow, u)))) { return alDel(s, u) }; return s }(),
			slots,
			owners,
		)
	}
}

// CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
// same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
// !caps: !io
func xaBeWasmSlotCompactSelftestCli() any {
	seqAc := func() any {
		__th_1 := map[any]any{}
		__th_2 := xaBeWasmMput(1, []any{"v0"}, __th_1)
		__th_3 := xaBeWasmMput(2, []any{"v1"}, __th_2)
		__th_4 := xaBeWasmMput(3, []any{"v2"}, __th_3)
		__th_5 := xaBeWasmMput(4, []any{"v3"}, __th_4)
		__th_6 := xaBeWasmMput(5, []any{"v4"}, __th_5)
		__th_7 := xaBeWasmMput(6, []any{"v5"}, __th_6)
		__th_8 := xaBeWasmMput(7, []any{"v6"}, __th_7)
		__th_9 := xaBeWasmMput(8, []any{"v7"}, __th_8)
		__th_10 := xaBeWasmMput(9, []any{"v8"}, __th_9)
		return xaBeWasmMput(10, []any{"v9"}, __th_10)
	}()
	rSeq := xaBeWasmAssignSlots(mapKeys(seqAc), seqAc, map[any]any{}, 0)
	simAc := alPut(alPut(map[any]any{}, 1, []any{"a", "b", "c", "d"}), 2, []any{"b", "e"})
	rSim := xaBeWasmAssignSlots(mapKeys(simAc), simAc, map[any]any{}, 0)
	slSim := alHead(rSim)
	slSh := alPut(alPut(alPut(map[any]any{}, "v0", 0), "v1", 0), "v2", 1)
	sInit := alPut(alPut(map[any]any{}, "v0", true), "v2", true)
	acSp := alPut(map[any]any{}, 5, []any{"v1"})
	fakeCall := xaAirMkInst(nil, "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_cons"}}, nil, nil, nil)
	fakeAlloc := xaAirMkInst(nil, "l.alloc", []any{[]any{alSym("imm-i"), 16}}, nil, nil, nil)
	sAfterCall := xaBeWasmSsyncStep(fakeCall, 5, sInit, acSp, slSh)
	sAfterAlloc := xaBeWasmSsyncStep(fakeAlloc, 5, sInit, acSp, slSh)
	hi512 := xaBeWasmShadowHi(alPut(map[any]any{}, "wo", alPut(map[any]any{}, "stack-kib", 512)))
	hi2048 := xaBeWasmShadowHi(alPut(map[any]any{}, "wo", alPut(map[any]any{}, "stack-kib", 2048)))
	obj := "0000000000000000000000000000000000000000000000000000000000000000"
	eV2 := xaXifAbiEntryMk(
		"k10",
		"m1",
		"raw-f64-v2",
		[]any{
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
		},
		[]any{alSym("f64")},
		nil,
		"x86_64-linux",
		"o2",
		obj,
	)
	eMv := xaXifAbiEntryMk(
		"pair2",
		"m1",
		"raw-mv",
		[]any{alSym("i64"), alSym("i64")},
		[]any{alSym("i64"), alSym("i64")},
		nil,
		"aarch64-linux",
		"o2",
		obj,
	)
	eBad := xaXifAbiEntryMk(
		"badk",
		"m1",
		"bogus-abi",
		[]any{alSym("val")},
		[]any{alSym("val")},
		nil,
		"x86_64-linux",
		"o2",
		obj,
	)
	eBadMv := xaXifAbiEntryMk(
		"badmv",
		"m1",
		"raw-mv",
		[]any{alSym("i64")},
		[]any{alSym("i64")},
		nil,
		"aarch64-linux",
		"o2",
		obj,
	)
	eBadV2 := xaXifAbiEntryMk(
		"badv2",
		"m1",
		"raw-f64-v2",
		[]any{alSym("val"), alSym("val")},
		[]any{alSym("val")},
		nil,
		"x86_64-linux",
		"o2",
		obj,
	)
	ok := alAnd(
		(alTail(rSeq) == 1),
		func() any {
			return alAnd(
				(alTail(rSim) == 4),
				func() any {
					return alAnd(
						(!(alGet(slSim, "a") == alGet(slSim, "b"))),
						func() any {
							return alAnd(
								(!(alGet(slSim, "b") == alGet(slSim, "e"))),
								func() any {
									return alAnd(
										(alGet(sAfterCall, "v0") == nil),
										func() any {
											return alAnd(
												(!(alGet(sAfterCall, "v1") == nil)),
												func() any {
													return alAnd(
														(!(alGet(sAfterCall, "v2") == nil)),
														func() any {
															return alAnd(
																(alGet(sAfterAlloc, "v0") == nil),
																func() any {
																	return alAnd(
																		(alGet(sAfterAlloc, "v1") == nil),
																		func() any {
																			return alAnd(
																				(!(alGet(sAfterAlloc, "v2") == nil)),
																				func() any {
																					return alAnd(
																						(hi512 == alWrap((xaBeWasmShadowLo() + alWrap((512 * 1024))))),
																						func() any {
																							return alAnd(
																								(hi2048 == alWrap((xaBeWasmShadowLo() + alWrap((2048 * 1024))))),
																								func() any {
																									return alAnd(
																										xaXifAbiEntryValidP(eV2),
																										func() any {
																											return alAnd(
																												xaXifAbiEntryValidP(eMv),
																												func() any {
																													return ((!alTruthy(xaXifAbiEntryValidP(eBad))) &&
																														(!alTruthy(xaXifAbiEntryValidP(eBadMv))) &&
																														(!alTruthy(xaXifAbiEntryValidP(eBadV2))))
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
		},
	)
	if alTruthy(ok) {
		print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv")
		return 0
	} else {
		print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed")
		return 1
	}
}

