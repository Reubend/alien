// [Alien pure view (go) | 46 fns, 0 structs | 0 effectful]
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

// Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value).
func xaBeX64WideTyP(ty any) any {
	return (xaBeX64VBytes(ty) > 16)
}

// Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one.
func xaBeX64WideOpsP(ops any, valtbl any) any {
	if (!pairp(ops)) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(ops)
		return alAnd(
			pairp(op),
			func() any {
				return alOr(
					alAnd(
						alEq(xaAirVOpTag(op), alSym("imm-type")),
						func() any {
							return xaBeX64WideTyP(xaAirVOpArg1(op))
						},
					),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(op), alSym("var")),
							func() any {
								return xaBeX64WideTyP(xaAirVOpType(op, valtbl))
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeX64WideOpsP(alTail(ops), valtbl)
	}
}

// Whether any parameter entry has a 256-bit vector type.
func xaBeX64WideParamsP(ps any) any {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xaBeX64WideTyP(xaAirVParamType(alHead(ps)))) {
		return true
	} else {
		return xaBeX64WideParamsP(alTail(ps))
	}
}

// Whether any type of a list is a 256-bit vector.
func xaBeX64WideTysP(ts any) any {
	if (!pairp(ts)) {
		return nil
	} else if alTruthy(xaBeX64WideTyP(alHead(ts))) {
		return true
	} else {
		return xaBeX64WideTysP(alTail(ts))
	}
}

// Whether any (name type) destination has a 256-bit vector type.
func xaBeX64WideDstsP(ds any) any {
	if (!pairp(ds)) {
		return nil
	} else if alTruthy(xaBeX64WideTyP(xaAirVDstType(alHead(ds)))) {
		return true
	} else {
		return xaBeX64WideDstsP(alTail(ds))
	}
}

// Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]).
func xaBeX64CallOpP(opstr any) any {
	return (alEqual(opstr, "call") ||
		alEqual(opstr, "call.u") ||
		alEqual(opstr, "call.rt") ||
		alEqual(opstr, "call.clo") ||
		alEqual(opstr, "call.ext") ||
		alEqual(opstr, "call.ext.raw") ||
		alEqual(opstr, "h.mv.call"))
}

// Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
// type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
// overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
// leaf-local: register-resident inside one function, crossing only block edges).
func xaBeX64WideAbiSite(airFn any) any {
	valtbl := xaAirFnValtbl(airFn)
	blks := xaAirFnBlocks(airFn)
	if alTruthy(xaBeX64WideParamsP(xaAirFnParams(airFn))) {
		return "a parameter"
	} else if alTruthy(xaBeX64WideTysP(xaAirFnRets(airFn))) {
		return "a return value"
	} else {
		return xaBeX64WideAbiBlks(blks, 0, xaAirVNblks(blks), valtbl)
	}
}

// Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description.
func xaBeX64WideAbiBlks(blks any, b any, nb any, valtbl any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := xaAirVBlkAt(blks, b)
		insts := xaAirBlkInsts(blk)
		hit := xaBeX64WideAbiInsts(insts, 0, xaAirVNinsts(insts), valtbl)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (!(tm == nil)) { return alStr(xaAirTermOp(tm)) }; return "" }()
		if (!(hit == nil)) {
			return hit
		} else if ((alEqual(top, "ret") || alTruthy(xaAirVTailcallOpP(top))) &&
			alTruthy(xaBeX64WideOpsP(xaAirTermArgs(tm), valtbl))) {
			return alCat("a ", alCat(top, " operand"))
		} else {
			return xaBeX64WideAbiBlks(blks, alWrap((b + 1)), nb, valtbl)
		}
	}
}

// Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description.
func xaBeX64WideAbiInsts(insts any, i any, n any, valtbl any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		if (alTruthy(xaBeX64CallOpP(opstr)) &&
			(alTruthy(xaBeX64WideDstsP(xaAirInstDsts(ins))) ||
				alTruthy(xaBeX64WideOpsP(xaAirInstArgs(ins), valtbl)))) {
			return alCat("a ", alCat(opstr, " argument or result"))
		} else {
			return xaBeX64WideAbiInsts(insts, alWrap((i + 1)), n, valtbl)
		}
	}
}

// Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit).
func xaBeX64Cas64P(ins any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	mty := func() any {
		if alTruthy(hasTy) {
			return alStr(xaAirVOpArg1(alHead(args)))
		} else if pairp(dsts) {
			return alStr(xaAirVDstType(alHead(dsts)))
		} else {
			return "i64"
		}
	}()
	return (!(alEqual(mty, "b1") ||
		alEqual(mty, "i8") ||
		alEqual(mty, "i16") ||
		alEqual(mty, "i32") ||
		alEqual(mty, "f32")))
}

// Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
// Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
func xaBeX64EmitCas64Core(d0Xloc any, opBase any, opOff any, opOld any, opNew any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	offImm := func() any { if (alEq(xaAirVOpTag(opOff), alSym("imm-i")) && alTruthy(xaBeX64I32Fits(xaAirVOpArg1(opOff)))) { return xaAirVOpArg1(opOff) }; return nil }()
	ng := func() any { if alEq(xaAirVOpTag(opNew), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opNew), locMap, vmap, fr)) }; return -1 }()
	directBaseP := ((bg >= 0) &&
		(!(bg == 0)) &&
		(!(bg == 4)) &&
		(!(bg == 5)) &&
		(!(bg == 11)) &&
		(!(bg == 12)) &&
		(!(bg == 13)) &&
		(!(offImm == nil)))
	directNewP := ((ng >= 0) && (!(ng == 0)) && (!(ng == 11)))
	if (alTruthy(directBaseP) && alTruthy(directNewP)) {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opOld, 0, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{74, bg, offImm, ng}, __th_2)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_3)
	} else if alTruthy(directBaseP) {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(opNew, 11, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(opOld, 0, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{74, bg, offImm, 11}, __th_3)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_4)
	} else if alTruthy(directNewP) {
		__th_1 := st
		__th_2 := xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64LoadOpGpr(opOld, 0, locMap, vmap, fr, nil, dataMap, __th_2)
		__th_4 := xaBeX64Emit([]any{74, 11, 0, ng}, __th_3)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_4)
	} else {
		og := func() any { if alEq(xaAirVOpTag(opOld), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr)) }; return -1 }()
		t0 := xaBeX64PickGprTemp(func() any { if (og >= 0) { return []any{0, og} }; return []any{0} }())
		tmp0 := xaBeX64FrTmp0(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
		__th_3 := xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opNew, t0, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64LoadOpGpr(opOld, 0, locMap, vmap, fr, nil, dataMap, __th_4)
		__th_6 := xaBeX64Emit([]any{74, 11, 0, t0}, __th_5)
		__th_7 := xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_6)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_7)
	}
}

// Lower a single instruction for callers that do not already have its decoded opcode.
func xaBeX64LowerInst(ins any, ipos any, airFn any, ctx any, st any) any {
	op0 := xaAirInstOp(ins)
	opstr := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	n := alLen(opstr)
	c0 := func() any { if (n > 0) { return alAt(opstr, 0) }; return 0 }()
	c2 := func() any { if (n > 2) { return alAt(opstr, 2) }; return 0 }()
	return xaBeX64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0, c2)
}

// Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop.
func xaBeX64LowerInstOp(ins any, ipos any, airFn any, ctx []any, st any, opstr any, c0 any, c2 any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	dataMap := alVecRef(ctx, 1)
	locMap := alVecRef(ctx, 2)
	vmap := alVecRef(ctx, 3)
	fr := alVecRef(ctx, 4)
	valtbl := xaAirFnValtbl(airFn)
	hasD0 := pairp(dsts)
	d0 := func() any { if alTruthy(hasD0) { return alHead(dsts) }; return nil }()
	d0Ty := func() any { if alTruthy(hasD0) { return xaAirVDstType(d0) }; return "val" }()
	d0Xloc := func() any { if alTruthy(hasD0) { return xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr) }; return nil }()
	if (c0 == 99) {
		return xaBeX64LowerInstOpC(
			ins,
			ipos,
			airFn,
			ctx,
			st,
			opstr,
			c0,
			c2,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			hasD0,
			d0,
			d0Ty,
			d0Xloc,
		)
	} else if (c0 == 104) {
		return xaBeX64LowerInstOpH(
			ins,
			ipos,
			airFn,
			ctx,
			st,
			opstr,
			c0,
			c2,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			hasD0,
			d0,
			d0Ty,
			d0Xloc,
		)
	} else if (c0 == 118) {
		return xaBeX64LowerInstOpV(
			ins,
			ipos,
			airFn,
			ctx,
			st,
			opstr,
			c0,
			c2,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			hasD0,
			d0,
			d0Ty,
			d0Xloc,
		)
	} else if (c0 == 108) {
		__xar_case_k := c2
		switch __xar_case_k {
		case 108:
			return xaBeX64LowerInstOpLl(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 97:
			return xaBeX64LowerInstOpLa(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 115:
			return xaBeX64LowerInstOpLs(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 118:
			if (alEqual(opstr, "l.val.bits") || alEqual(opstr, "l.val.from.i64")) {
				return xaBeX64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 116:
			return xaBeX64LowerInstOpLt(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 101:
			if alEqual(opstr, "l.eq") {
				return xaBeX64EmitCmpB1("e", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 110:
			return xaBeX64LowerInstOpLn(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 112:
			return xaBeX64LowerInstOpLp(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 103:
			if alEqual(opstr, "l.gt") {
				return xaBeX64EmitCmpB1("g", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
			} else if alEqual(opstr, "l.ge") {
				return xaBeX64EmitCmpB1("ge", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 117:
			return xaBeX64LowerInstOpLu(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 122:
			return xaBeX64LowerInstOpLz(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 111:
			if alEqual(opstr, "l.or") {
				return xaBeX64EmitAluGpr(
					25,
					32,
					d0Xloc,
					nth(0, args),
					nth(1, args),
					alStr(d0Ty),
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 120:
			return xaBeX64LowerInstOpLx(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 109:
			return xaBeX64LowerInstOpLm(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 102:
			return xaBeX64LowerInstOpLf(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 99:
			return xaBeX64LowerInstOpLc(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 104:
			if alEqual(opstr, "l.hp.get") {
				return xaBeX64StoreGpr(d0Xloc, 12, st)
			} else if alEqual(opstr, "l.hp.set") {
				return xaBeX64LoadOpGpr(alHead(args), 12, locMap, vmap, fr, nil, dataMap, st)
			} else if alEqual(opstr, "l.hl.get") {
				return xaBeX64StoreGpr(d0Xloc, 13, st)
			} else if alEqual(opstr, "l.hl.set") {
				return xaBeX64LoadOpGpr(alHead(args), 13, locMap, vmap, fr, nil, dataMap, st)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 105:
			if alEqual(opstr, "l.i64.to.ptr") {
				return xaBeX64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
			} else if alEqual(opstr, "l.icache.flush") {
				return st
			} else if alEqual(opstr, "l.isa") {
				return xaBeX64LowerIsa(ins, dsts, args, locMap, vmap, fr, dataMap, st)
			} else {
				panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
			}
		case 98:
			return xaBeX64LowerInstOpLb(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		case 114:
			return xaBeX64LowerInstOpLr(
				ins,
				ipos,
				airFn,
				ctx,
				st,
				opstr,
				c0,
				c2,
				args,
				dsts,
				dataMap,
				locMap,
				vmap,
				fr,
				valtbl,
				hasD0,
				d0,
				d0Ty,
				d0Xloc,
			)
		default:
			panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number.
func xaBeX64SysNum(sname any) any {
	if alEqual(sname, "read") {
		return 0
	} else if alEqual(sname, "write") {
		return 1
	} else if alEqual(sname, "open") {
		return 2
	} else if alEqual(sname, "close") {
		return 3
	} else if alEqual(sname, "stat") {
		return 4
	} else if alEqual(sname, "fstat") {
		return 5
	} else if alEqual(sname, "lstat") {
		return 6
	} else if alEqual(sname, "poll") {
		return 7
	} else if alEqual(sname, "lseek") {
		return 8
	} else if alEqual(sname, "mmap") {
		return 9
	} else if alEqual(sname, "mprotect") {
		return 10
	} else if alEqual(sname, "munmap") {
		return 11
	} else if alEqual(sname, "madvise") {
		return 28
	} else if alEqual(sname, "mlock") {
		return 149
	} else if alEqual(sname, "brk") {
		return 12
	} else if alEqual(sname, "rt_sigaction") {
		return 13
	} else if alEqual(sname, "ioctl") {
		return 16
	} else if alEqual(sname, "pread64") {
		return 17
	} else if alEqual(sname, "pwrite64") {
		return 18
	} else if alEqual(sname, "pipe") {
		return 22
	} else if alEqual(sname, "sched_yield") {
		return 24
	} else if alEqual(sname, "dup") {
		return 32
	} else if alEqual(sname, "dup2") {
		return 33
	} else if alEqual(sname, "nanosleep") {
		return 35
	} else if alEqual(sname, "getpid") {
		return 39
	} else if alEqual(sname, "socket") {
		return 41
	} else if alEqual(sname, "connect") {
		return 42
	} else if alEqual(sname, "accept") {
		return 43
	} else if alEqual(sname, "sendto") {
		return 44
	} else if alEqual(sname, "recvfrom") {
		return 45
	} else if alEqual(sname, "shutdown") {
		return 48
	} else if alEqual(sname, "bind") {
		return 49
	} else if alEqual(sname, "listen") {
		return 50
	} else if alEqual(sname, "setsockopt") {
		return 54
	} else if alEqual(sname, "getsockopt") {
		return 55
	} else if alEqual(sname, "clone") {
		return 56
	} else if alEqual(sname, "fork") {
		return 57
	} else if alEqual(sname, "execve") {
		return 59
	} else if alEqual(sname, "exit") {
		return 60
	} else if alEqual(sname, "wait4") {
		return 61
	} else if alEqual(sname, "kill") {
		return 62
	} else if alEqual(sname, "fcntl") {
		return 72
	} else if alEqual(sname, "flock") {
		return 73
	} else if alEqual(sname, "fsync") {
		return 74
	} else if alEqual(sname, "fdatasync") {
		return 75
	} else if alEqual(sname, "io_uring_setup") {
		return 425
	} else if alEqual(sname, "io_uring_enter") {
		return 426
	} else if alEqual(sname, "ftruncate") {
		return 77
	} else if alEqual(sname, "fallocate") {
		return 285
	} else if alEqual(sname, "getcwd") {
		return 79
	} else if alEqual(sname, "chdir") {
		return 80
	} else if alEqual(sname, "rename") {
		return 82
	} else if alEqual(sname, "mkdir") {
		return 83
	} else if alEqual(sname, "rmdir") {
		return 84
	} else if alEqual(sname, "unlink") {
		return 87
	} else if alEqual(sname, "readlink") {
		return 89
	} else if alEqual(sname, "chmod") {
		return 90
	} else if alEqual(sname, "fchmod") {
		return 91
	} else if alEqual(sname, "umask") {
		return 95
	} else if alEqual(sname, "getrlimit") {
		return 97
	} else if alEqual(sname, "getuid") {
		return 102
	} else if alEqual(sname, "getgid") {
		return 104
	} else if alEqual(sname, "geteuid") {
		return 107
	} else if alEqual(sname, "getegid") {
		return 108
	} else if alEqual(sname, "setpgid") {
		return 109
	} else if alEqual(sname, "waitid") {
		return 247
	} else if alEqual(sname, "getppid") {
		return 110
	} else if alEqual(sname, "prctl") {
		return 157
	} else if alEqual(sname, "arch_prctl") {
		return 158
	} else if alEqual(sname, "gettid") {
		return 186
	} else if alEqual(sname, "futex") {
		return 202
	} else if alEqual(sname, "getdents64") {
		return 217
	} else if alEqual(sname, "clock_gettime") {
		return 228
	} else if alEqual(sname, "exit_group") {
		return 231
	} else if alEqual(sname, "openat") {
		return 257
	} else if alEqual(sname, "mkdirat") {
		return 258
	} else if alEqual(sname, "newfstatat") {
		return 262
	} else if alEqual(sname, "unlinkat") {
		return 263
	} else if alEqual(sname, "renameat") {
		return 264
	} else if alEqual(sname, "readlinkat") {
		return 267
	} else if alEqual(sname, "fchmodat") {
		return 268
	} else if alEqual(sname, "ppoll") {
		return 271
	} else if alEqual(sname, "accept4") {
		return 288
	} else if alEqual(sname, "dup3") {
		return 292
	} else if alEqual(sname, "pipe2") {
		return 293
	} else if alEqual(sname, "prlimit64") {
		return 302
	} else if alEqual(sname, "renameat2") {
		return 316
	} else if alEqual(sname, "seccomp") {
		return 317
	} else if alEqual(sname, "getrandom") {
		return 318
	} else if alEqual(sname, "statx") {
		return 332
	} else if alEqual(sname, "close_range") {
		return 436
	} else {
		return nil
	}
}

// `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLr(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.rotr32") {
		dg := xaBeX64OpGprId(d0Xloc)
		rD := func() any { if ((dg >= 0) && (!(dg == 1))) { return dg }; return 11 }()
		dty := alStr(d0Ty)
		wrapTy := func() any { if alEqual(dty, "i32") { return "i32" }; return "i64" }()
		if alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) {
			ri := func() any { if (dg >= 0) { return dg }; return 11 }()
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(nth(0, args), ri, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{137, ri, alMod(xaAirVOpArg1(nth(1, args)), 32)}, __th_2)
			__th_4 := xaBeX64WrapRegWidth(ri, wrapTy, true, __th_3)
			return xaBeX64StoreGpr(d0Xloc, ri, __th_4)
		} else {
			aXloc := func() any { if alEq(xaAirVOpTag(nth(0, args)), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(nth(0, args)), locMap, vmap, fr) }; return nil }()
			bXloc := func() any { if alEq(xaAirVOpTag(nth(1, args)), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(nth(1, args)), locMap, vmap, fr) }; return nil }()
			ag := func() any { if (aXloc == nil) { return -1 }; return xaBeX64OpGprId(aXloc) }()
			bg := func() any { if (bXloc == nil) { return -1 }; return xaBeX64OpGprId(bXloc) }()
			f0 := func() any { if (bg >= 0) { return []any{rD, 1, bg} }; return []any{rD, 1} }()
			forb := func() any { if (ag >= 0) { return alCons(ag, f0) }; return f0 }()
			t0 := xaBeX64PickGprTemp(forb)
			tmp0 := xaBeX64FrTmp0(fr)
			tmp1 := xaBeX64FrTmp1(fr)
			needSaveRcx := (!(dg == 1))
			s0 := xaBeX64Emit([]any{3, 5, tmp0, t0}, st)
			s1 := func() any { if alTruthy(needSaveRcx) { return xaBeX64Emit([]any{3, 5, tmp1, 1}, s0) }; return s0 }()
			s2 := func() any {
				__th_1 := s1
				__th_2 := xaBeX64LoadOpGpr(nth(0, args), t0, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeX64Emit([]any{56, t0, t0}, __th_2)
				__th_4 := xaBeX64LoadOpGpr(nth(1, args), 1, locMap, vmap, fr, nil, dataMap, __th_3)
				__th_5 := xaBeX64Emit([]any{31, 1, 31}, __th_4)
				__th_6 := xaBeX64Emit([]any{1, rD, t0}, __th_5)
				__th_7 := xaBeX64Emit([]any{58, rD}, __th_6)
				__th_8 := xaBeX64Emit([]any{61, 1}, __th_7)
				__th_9 := xaBeX64Emit([]any{11, 1, 32}, __th_8)
				__th_10 := xaBeX64Emit([]any{31, 1, 31}, __th_9)
				__th_11 := xaBeX64Emit([]any{57, t0}, __th_10)
				__th_12 := xaBeX64Emit([]any{56, t0, t0}, __th_11)
				__th_13 := xaBeX64Emit([]any{25, rD, t0}, __th_12)
				return xaBeX64WrapRegWidth(rD, wrapTy, true, __th_13)
			}()
			s3 := func() any { if alTruthy(needSaveRcx) { return xaBeX64Emit([]any{2, 1, 5, tmp1}, s2) }; return s2 }()
			__th_1 := s3
			__th_2 := xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLb(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.bitcast") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		dty := alStr(d0Ty)
		if (alEqual(dty, "f64") &&
			(xaBeX64OpXmmId(d0Xloc) >= 0) &&
			(alEq(xaAirVOpTag(srcOp), alSym("imm-i")) || alEq(xaAirVOpTag(srcOp), alSym("imm-f")))) {
			a1 := xaAirVOpArg1(srcOp)
			bits := func() any { if alEq(xaAirVOpTag(srcOp), alSym("imm-f")) { return xaBeA64ImmFBits(a1) }; return a1 }()
			return xaBeX64EmitF64BitsXmm(bits, xaBeX64OpXmmId(d0Xloc), st)
		} else if (alEqual(dty, "f32") && alEq(xaAirVOpTag(srcOp), alSym("imm-f"))) {
			dx := xaBeX64OpXmmId(d0Xloc)
			tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
			tmp0 := xaBeX64FrTmp0(fr)
			s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
			s1 := func() any {
				__th_1 := s0
				__th_2 := xaBeX64LoadOpXmmTyped(srcOp, "f32", tx, locMap, vmap, fr, dataMap, __th_1)
				return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_2)
			}()
			if (dx < 0) {
				return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s1)
			} else {
				return s1
			}
		} else if alEqual(dty, "i32") {
			s1 := xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, nil, dataMap, st)
			dg := xaBeX64OpGprId(d0Xloc)
			if (dg >= 0) {
				return xaBeX64WrapRegWidth(dg, "i32", true, s1)
			} else {
				__th_1 := s1
				__th_2 := xaBeX64LoadGpr(d0Xloc, 11, __th_1)
				__th_3 := xaBeX64WrapRegWidth(11, "i32", true, __th_2)
				return xaBeX64StoreGpr(d0Xloc, 11, __th_3)
			}
		} else {
			return xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, nil, dataMap, st)
		}
	} else if alEqual(opstr, "l.bswap") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		dty := alStr(d0Ty)
		if alEqual(dty, "i8") {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64WrapRegWidth(rD, "i8", true, __th_2)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
		} else if alEqual(dty, "i16") {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{138, rD}, __th_2)
			__th_4 := xaBeX64Emit([]any{35, rD, 16}, __th_3)
			__th_5 := xaBeX64WrapRegWidth(rD, "i16", true, __th_4)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_5)
		} else if alEqual(dty, "i32") {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{138, rD}, __th_2)
			__th_4 := xaBeX64WrapRegWidth(rD, "i32", true, __th_3)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_4)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{207, rD}, __th_2)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLc(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.clo.self") {
		return st
	} else if alEqual(opstr, "l.ctz") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		opA := alHead(args)
		ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
		srcR := func() any { if (ag >= 0) { return ag }; return 11 }()
		lzeroR := xaBeX64NewLbl(".Lctz0_", st)
		lzero := alHead(lzeroR)
		ldnR := xaBeX64NewLbl(".Lctzd_", alTail(lzeroR))
		ldn := alHead(ldnR)
		st0 := func() any { if (srcR == ag) { return alTail(ldnR) }; return xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, alTail(ldnR)) }()
		if alTruthy(xaBeX64NzCtzP(ctx, d0)) {
			__th_1 := func() any { if (rD == srcR) { return st0 }; return xaBeX64Emit([]any{163, rD, rD}, st0) }()
			__th_2 := xaBeX64Emit([]any{189, rD, srcR}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		} else if ((!(rD == 11)) && (!(srcR == 11))) {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{4, 11, 64}, __th_1)
			__th_3 := xaBeX64Emit([]any{78, rD, srcR}, __th_2)
			__th_4 := xaBeX64Emit([]any{76, "e", rD, 11}, __th_3)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_4)
		} else if (!(rD == 11)) {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{4, rD, 64}, __th_1)
			__th_3 := xaBeX64Emit([]any{78, 11, 11}, __th_2)
			__th_4 := xaBeX64Emit([]any{76, "ne", rD, 11}, __th_3)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_4)
		} else {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{28, srcR, srcR}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "e", lzero}, __th_2)
			__th_4 := xaBeX64Emit([]any{78, rD, srcR}, __th_3)
			__th_5 := xaBeX64Emit([]any{7, ldn}, __th_4)
			__th_6 := xaBeX64Emit([]any{0, lzero}, __th_5)
			__th_7 := xaBeX64Emit([]any{4, rD, 64}, __th_6)
			__th_8 := xaBeX64Emit([]any{0, ldn}, __th_7)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_8)
		}
	} else if alEqual(opstr, "l.clz") {
		return xaBeX64EmitClzClean(d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.cvt.i64.f64") {
		dx := xaBeX64OpGprId(d0Xloc)
		rD := func() any { if (dx >= 0) { return dx }; return 11 }()
		sx := xaBeX64VOpXid(alHead(args), locMap, vmap, fr)
		tx := xaBeX64PickXmmTemp(fr, nil)
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any {
			if (sx >= 0) {
				return xaBeX64Emit([]any{93, rD, sx}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, __th_1)
				__th_3 := xaBeX64LoadOpXmm(alHead(args), tx, locMap, vmap, fr, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{93, rD, tx}, __th_3)
				return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, __th_4)
			}
		}()
		return xaBeX64StoreGpr(d0Xloc, rD, s0)
	} else if alEqual(opstr, "l.cvt.f64.i64") {
		dx := xaBeX64OpXmmId(d0Xloc)
		tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeX64LoadOpGpr(alHead(args), 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{92, tx, 11}, __th_2)
			return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
		}()
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s1)
		} else {
			return s1
		}
	} else if alEqual(opstr, "l.cvt.f32.f64") {
		dx := xaBeX64OpXmmId(d0Xloc)
		tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeX64LoadOpXmm(alHead(args), tx, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{117, tx, tx}, __th_2)
			return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
		}()
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s1)
		} else {
			return s1
		}
	} else if alEqual(opstr, "l.cvt.f64.f32") {
		dx := xaBeX64OpXmmId(d0Xloc)
		tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeX64LoadOpXmm(alHead(args), tx, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{116, tx, tx}, __th_2)
			return xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
		}()
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s1)
		} else {
			return s1
		}
	} else if alEqual(opstr, "l.cas") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return alStr(d0Ty) }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		if (alEqual(mty, "b1") ||
			alEqual(mty, "i8") ||
			alEqual(mty, "i16") ||
			alEqual(mty, "i32") ||
			alEqual(mty, "f32")) {
			return xaBeX64EmitSub64Atomic("cas", mty, dsts, rem, locMap, vmap, fr, dataMap, st)
		} else {
			s1 := xaBeX64EmitCas64Core(
				d0Xloc,
				nth(0, rem),
				nth(1, rem),
				nth(2, rem),
				nth(3, rem),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
			if (xaListLen(dsts) >= 2) {
				d1Xloc := xaBeX64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
				d1g := xaBeX64OpGprId(d1Xloc)
				if (d1g >= 0) {
					__th_1 := s1
					__th_2 := xaBeX64Emit([]any{140, "e", d1g}, __th_1)
					return xaBeX64Emit([]any{141, d1g}, __th_2)
				} else {
					t0 := xaBeX64PickGprTemp([]any{0})
					tmp0 := xaBeX64FrTmp0(fr)
					__th_1 := s1
					__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
					__th_3 := xaBeX64Emit([]any{140, "e", t0}, __th_2)
					__th_4 := xaBeX64Emit([]any{141, t0}, __th_3)
					__th_5 := xaBeX64StoreGpr(d1Xloc, t0, __th_4)
					return xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_5)
				}
			} else {
				return s1
			}
		}
	} else if alEqual(opstr, "l.cycles") {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{68}, __th_1)
		__th_3 := xaBeX64Emit([]any{34, 2, 32}, __th_2)
		__th_4 := xaBeX64Emit([]any{25, 0, 2}, __th_3)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_4)
	} else if alEqual(opstr, "l.cpu.has") {
		return xaBeX64EmitCpuHas(d0Xloc, args, fr, st)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLf(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.fix.word") {
		if (alTruthy(xaBeX64AttrFlagP(xaAirInstAttrs(ins), "tag0")) ||
			alTruthy(xaBeX64OpShl3P(alHead(args), airFn))) {
			return xaBeX64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
		} else {
			rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{31, rD, -8}, __th_2)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
		}
	} else if alEqual(opstr, "l.fp.get") {
		return xaBeX64StoreGpr(d0Xloc, 5, st)
	} else if alEqual(opstr, "l.fadd") {
		f32P := alEqual(alStr(d0Ty), "f32")
		return xaBeX64EmitXmmBinopEx(
			func() any { if alTruthy(f32P) { return 118 }; return 86 }(),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
			nil,
			nil,
		)
	} else if alEqual(opstr, "l.fsub") {
		f32P := alEqual(alStr(d0Ty), "f32")
		return xaBeX64EmitXmmBinopEx(
			87,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
			f32P,
			nil,
		)
	} else if alEqual(opstr, "l.fmul") {
		f32P := alEqual(alStr(d0Ty), "f32")
		return xaBeX64EmitXmmBinopEx(
			func() any { if alTruthy(f32P) { return 119 }; return 88 }(),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
			nil,
			nil,
		)
	} else if alEqual(opstr, "l.fdiv") {
		f32P := alEqual(alStr(d0Ty), "f32")
		return xaBeX64EmitXmmBinopEx(
			89,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
			f32P,
			nil,
		)
	} else if alEqual(opstr, "l.fsqrt") {
		f32P := alEqual(alStr(d0Ty), "f32")
		ety := func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()
		dx := xaBeX64OpXmmId(d0Xloc)
		tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
		s1 := xaBeX64LoadOpXmmTyped(alHead(args), ety, tx, locMap, vmap, fr, dataMap, s0)
		s2 := func() any { if alTruthy(f32P) { return xaBeX64Emit([]any{116, tx, tx}, s1) }; return s1 }()
		s3 := xaBeX64Emit([]any{90, tx, tx}, s2)
		s4 := func() any { if alTruthy(f32P) { return xaBeX64Emit([]any{117, tx, tx}, s3) }; return s3 }()
		s5 := xaBeX64StoreXmm(d0Xloc, tx, fr, s4)
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s5)
		} else {
			return s5
		}
	} else if (alEqual(opstr, "l.ffloor") || alEqual(opstr, "l.fceil") || alEqual(opstr, "l.ftrunc")) {
		_req := xaBeX64FpxRequire(ins, "sse41")
		imm := func() any {
			if alEqual(opstr, "l.ffloor") {
				return 9
			} else if alEqual(opstr, "l.fceil") {
				return 10
			} else {
				return 11
			}
		}()
		dx := xaBeX64OpXmmId(d0Xloc)
		tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
		tmp0 := xaBeX64FrTmp0(fr)
		s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, st) }; return st }()
		s1 := xaBeX64LoadOpXmmTyped(alHead(args), "f64", tx, locMap, vmap, fr, dataMap, s0)
		s2 := xaBeX64Emit([]any{262, tx, tx, imm}, s1)
		s3 := xaBeX64StoreXmm(d0Xloc, tx, fr, s2)
		if (dx < 0) {
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, s3)
		} else {
			return s3
		}
	} else if (alEqual(opstr, "l.fma") || alEqual(opstr, "l.fmsub")) {
		return xaBeX64LowerFmaOp(ins, opstr, ctx, st)
	} else if (alEqual(opstr, "l.f16.widen") || alEqual(opstr, "l.f16.narrow")) {
		return xaBeX64EmitF16(ins, d0Xloc, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.fcmp") {
		return xaBeX64EmitFcmp(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "l.fmin") || alEqual(opstr, "l.fmax")) {
		return xaBeX64EmitFminmax(opstr, d0Xloc, args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.fence") {
		return xaBeX64EmitFence(ins, args, fr, st)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLm(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.mul") {
		return xaBeX64EmitAluGpr(
			37,
			77,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			alStr(d0Ty),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.mul.ovf") {
		d1Xloc := xaBeX64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
		return xaBeX64EmitAluOvf(
			37,
			"o",
			d0Xloc,
			d1Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.mulh") {
		return xaBeX64EmitMulWide(64, nth(0, args), nth(1, args), nil, d0Xloc, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.memcpy") {
		lenOp := nth(2, args)
		immLenP := alEq(xaAirVOpTag(lenOp), alSym("imm-i"))
		immN := func() any { if alTruthy(immLenP) { return xaAirVOpArg1(lenOp) }; return 0 }()
		if (alTruthy(immLenP) && (immN <= 0)) {
			return st
		} else if (alTruthy(immLenP) && (immN <= 64)) {
			__th_1 := st
			__th_2 := xaBeX64EmitFixedArgsSetup(
				[]any{nth(0, args), nth(1, args)},
				nil,
				valtbl,
				locMap,
				vmap,
				fr,
				dataMap,
				__th_1,
			)
			return xaBeX64EmitMemcpyImm(0, immN, __th_2)
		} else {
			lqR := xaBeX64NewLbl(".Lmcpq_", st)
			lq := alHead(lqR)
			lbR := xaBeX64NewLbl(".Lmcpb_", alTail(lqR))
			lb := alHead(lbR)
			lbtR := xaBeX64NewLbl(".Lmcpt_", alTail(lbR))
			lbt := alHead(lbtR)
			lrepR := xaBeX64NewLbl(".Lmcpr_", alTail(lbtR))
			lrep := alHead(lrepR)
			ldnR := xaBeX64NewLbl(".Lmcdn_", alTail(lrepR))
			ldn := alHead(ldnR)
			__th_1 := alTail(ldnR)
			__th_2 := xaBeX64EmitFixedArgsSetup(args, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{28, 2, 2}, __th_2)
			__th_4 := xaBeX64Emit([]any{5, "le", ldn}, __th_3)
			__th_5 := xaBeX64Emit([]any{1, 1, 2}, __th_4)
			__th_6 := xaBeX64Emit([]any{10, 1, 64}, __th_5)
			__th_7 := xaBeX64Emit([]any{5, "ae", lrep}, __th_6)
			__th_8 := xaBeX64Emit([]any{35, 1, 3}, __th_7)
			__th_9 := xaBeX64Emit([]any{5, "e", lbt}, __th_8)
			__th_10 := xaBeX64Emit([]any{0, lq}, __th_9)
			__th_11 := xaBeX64Emit([]any{2, 11, 6, 0}, __th_10)
			__th_12 := xaBeX64Emit([]any{3, 7, 0, 11}, __th_11)
			__th_13 := xaBeX64Emit([]any{11, 6, 8}, __th_12)
			__th_14 := xaBeX64Emit([]any{11, 7, 8}, __th_13)
			__th_15 := xaBeX64Emit([]any{12, 1, 1}, __th_14)
			__th_16 := xaBeX64Emit([]any{5, "ne", lq}, __th_15)
			__th_17 := xaBeX64Emit([]any{0, lbt}, __th_16)
			__th_18 := xaBeX64Emit([]any{31, 2, 7}, __th_17)
			__th_19 := xaBeX64Emit([]any{5, "e", ldn}, __th_18)
			__th_20 := xaBeX64Emit([]any{0, lb}, __th_19)
			__th_21 := xaBeX64Emit([]any{38, 11, 6, 0}, __th_20)
			__th_22 := xaBeX64Emit([]any{39, 7, 0, 11}, __th_21)
			__th_23 := xaBeX64Emit([]any{11, 6, 1}, __th_22)
			__th_24 := xaBeX64Emit([]any{11, 7, 1}, __th_23)
			__th_25 := xaBeX64Emit([]any{12, 2, 1}, __th_24)
			__th_26 := xaBeX64Emit([]any{5, "ne", lb}, __th_25)
			__th_27 := xaBeX64Emit([]any{7, ldn}, __th_26)
			__th_28 := xaBeX64Emit([]any{0, lrep}, __th_27)
			__th_29 := xaBeX64Emit([]any{35, 1, 3}, __th_28)
			__th_30 := xaBeX64Emit([]any{55}, __th_29)
			__th_31 := xaBeX64Emit([]any{31, 2, 7}, __th_30)
			__th_32 := xaBeX64Emit([]any{5, "e", ldn}, __th_31)
			__th_33 := xaBeX64Emit([]any{1, 1, 2}, __th_32)
			__th_34 := xaBeX64Emit([]any{54}, __th_33)
			return xaBeX64Emit([]any{0, ldn}, __th_34)
		}
	} else if alEqual(opstr, "l.memset") {
		lqwR := xaBeX64NewLbl(".Lmsqw_", st)
		lqw := alHead(lqwR)
		ltlR := xaBeX64NewLbl(".Lmstl_", alTail(lqwR))
		ltl := alHead(ltlR)
		lbR := xaBeX64NewLbl(".Lmset_", alTail(ltlR))
		lb := alHead(lbR)
		lrepR := xaBeX64NewLbl(".Lmsr_", alTail(lbR))
		lrep := alHead(lrepR)
		ldnR := xaBeX64NewLbl(".Lmsdn_", alTail(lrepR))
		ldn := alHead(ldnR)
		__th_1 := alTail(ldnR)
		__th_2 := xaBeX64EmitFixedArgsSetup(args, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{28, 2, 2}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "le", ldn}, __th_3)
		__th_5 := xaBeX64Emit([]any{10, 2, 8}, __th_4)
		__th_6 := xaBeX64Emit([]any{5, "l", ltl}, __th_5)
		__th_7 := xaBeX64Emit([]any{31, 6, 255}, __th_6)
		__th_8 := xaBeX64Emit([]any{4, 0, 72340172838076673}, __th_7)
		__th_9 := xaBeX64Emit([]any{37, 0, 6}, __th_8)
		__th_10 := xaBeX64Emit([]any{10, 2, 64}, __th_9)
		__th_11 := xaBeX64Emit([]any{5, "ae", lrep}, __th_10)
		__th_12 := xaBeX64Emit([]any{0, lqw}, __th_11)
		__th_13 := xaBeX64Emit([]any{3, 7, 0, 0}, __th_12)
		__th_14 := xaBeX64Emit([]any{11, 7, 8}, __th_13)
		__th_15 := xaBeX64Emit([]any{12, 2, 8}, __th_14)
		__th_16 := xaBeX64Emit([]any{10, 2, 8}, __th_15)
		__th_17 := xaBeX64Emit([]any{5, "ge", lqw}, __th_16)
		__th_18 := xaBeX64Emit([]any{0, ltl}, __th_17)
		__th_19 := xaBeX64Emit([]any{28, 2, 2}, __th_18)
		__th_20 := xaBeX64Emit([]any{5, "e", ldn}, __th_19)
		__th_21 := xaBeX64Emit([]any{0, lb}, __th_20)
		__th_22 := xaBeX64Emit([]any{39, 7, 0, 6}, __th_21)
		__th_23 := xaBeX64Emit([]any{11, 7, 1}, __th_22)
		__th_24 := xaBeX64Emit([]any{12, 2, 1}, __th_23)
		__th_25 := xaBeX64Emit([]any{5, "ne", lb}, __th_24)
		__th_26 := xaBeX64Emit([]any{7, ldn}, __th_25)
		__th_27 := xaBeX64Emit([]any{0, lrep}, __th_26)
		__th_28 := xaBeX64Emit([]any{1, 1, 2}, __th_27)
		__th_29 := xaBeX64Emit([]any{35, 1, 3}, __th_28)
		__th_30 := xaBeX64Emit([]any{244}, __th_29)
		__th_31 := xaBeX64Emit([]any{31, 2, 7}, __th_30)
		__th_32 := xaBeX64Emit([]any{5, "e", ldn}, __th_31)
		__th_33 := xaBeX64Emit([]any{1, 1, 2}, __th_32)
		__th_34 := xaBeX64Emit([]any{243}, __th_33)
		return xaBeX64Emit([]any{0, ldn}, __th_34)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLx(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.xor") {
		return xaBeX64EmitAluGpr(
			27,
			33,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			alStr(d0Ty),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if (alEqual(opstr, "l.xchg") || alEqual(opstr, "l.xadd")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return alStr(d0Ty) }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		if (alEqual(mty, "b1") ||
			alEqual(mty, "i8") ||
			alEqual(mty, "i16") ||
			alEqual(mty, "i32") ||
			alEqual(mty, "f32")) {
			return xaBeX64EmitSub64Atomic(
				func() any { if alEqual(opstr, "l.xchg") { return "xchg" }; return "xadd" }(),
				mty,
				dsts,
				rem,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			opBase := nth(0, rem)
			opOff := nth(1, rem)
			opVal := nth(2, rem)
			dg := xaBeX64OpGprId(d0Xloc)
			t0 := func() any { if (dg >= 0) { return dg }; return xaBeX64PickGprTemp(nil) }()
			tmp0 := xaBeX64FrTmp0(fr)
			lckOp := func() any { if alEqual(opstr, "l.xchg") { return 73 }; return 72 }()
			s0 := func() any { if (dg < 0) { return xaBeX64Emit([]any{3, 5, tmp0, t0}, st) }; return st }()
			s1 := func() any {
				__th_1 := s0
				__th_2 := xaBeX64EmitAddrAdd(11, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{lckOp, 11, 0, t0}, __th_3)
				return xaBeX64StoreGpr(d0Xloc, t0, __th_4)
			}()
			if (dg < 0) {
				return xaBeX64Emit([]any{2, t0, 5, tmp0}, s1)
			} else {
				return s1
			}
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLz(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.zext") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		sty := alStr(xaAirVOpType(srcOp, valtbl))
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		st1 := xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, st)
		__th_1 := func() any {
			if (!(alEqual(sty, "b1"))) {
				return xaBeX64WrapRegWidth(rD, sty, nil, st1)
			} else if alTruthy(xaAirOptLCmpResultP(srcOp, valtbl)) {
				return st1
			} else {
				return xaBeX64Emit([]any{31, rD, 1}, st1)
			}
		}()
		__th_2 := xaBeX64WrapRegWidth(rD, alStr(d0Ty), true, __th_1)
		return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLu(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.ult") {
		return xaBeX64EmitCmpB1("b", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.ule") {
		return xaBeX64EmitCmpB1("be", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.ugt") {
		return xaBeX64EmitCmpB1("a", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.uge") {
		return xaBeX64EmitCmpB1("ae", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "l.udiv") || alEqual(opstr, "l.urem")) {
		return xaBeX64LeafTagDiv(
			dataMap,
			d0,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			st,
			xaBeX64EmitDivrem(
				opstr,
				d0Ty,
				d0Xloc,
				nth(0, args),
				nth(1, args),
				xaAirInstAttrs(ins),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			),
		)
	} else if alEqual(opstr, "l.umulh") {
		return xaBeX64EmitMulWide(63, nth(0, args), nth(1, args), nil, d0Xloc, locMap, vmap, fr, dataMap, st)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate).
func xaBeX64EmitDivremSigned(remP any, wty any, dstXloc any, opA any, st1 any) any {
	resR := func() any { if alTruthy(remP) { return 2 }; return 0 }()
	noMinOvf := (alEqual(wty, "i64") &&
		alEq(xaAirVOpTag(opA), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(opA)) &&
		(!f64p(xaAirVOpArg1(opA))) &&
		(!(xaAirOptKbWrap(xaAirVOpArg1(opA)) == -9223372036854775808)))
	st2 := func() any {
		if alTruthy(noMinOvf) {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{52}, __th_1)
			__th_3 := xaBeX64Emit([]any{66, 11}, __th_2)
			return xaBeX64WrapRegWidth(resR, wty, true, __th_3)
		} else {
			l1 := xaBeX64NewLbl(".Ldivok_", st1)
			lok := alHead(l1)
			l2 := xaBeX64NewLbl(".Ldivdn_", alTail(l1))
			ldn := alHead(l2)
			__th_1 := alTail(l2)
			__th_2 := xaBeX64Emit([]any{10, 11, -1}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "ne", lok}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 2, -9223372036854775808}, __th_3)
			__th_5 := xaBeX64Emit([]any{22, 0, 2}, __th_4)
			__th_6 := xaBeX64Emit([]any{5, "ne", lok}, __th_5)
			__th_7 := xaBeX64Emit(
				[]any{4, resR, func() any { if alTruthy(remP) { return 0 }; return -9223372036854775808 }()},
				__th_6,
			)
			__th_8 := xaBeX64Emit([]any{7, ldn}, __th_7)
			__th_9 := xaBeX64Emit([]any{0, lok}, __th_8)
			__th_10 := xaBeX64Emit([]any{52}, __th_9)
			__th_11 := xaBeX64Emit([]any{66, 11}, __th_10)
			__th_12 := xaBeX64Emit([]any{0, ldn}, __th_11)
			return xaBeX64WrapRegWidth(resR, wty, true, __th_12)
		}
	}()
	return xaBeX64StoreGpr(dstXloc, resR, st2)
}

// `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLp(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.ptr.add") {
		return xaBeX64EmitAluGpr(
			23,
			11,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			"i64",
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.ptr.to.i64") {
		return xaBeX64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
	} else if alEqual(opstr, "l.popcnt") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		dty := alStr(d0Ty)
		opA := alHead(args)
		ag := func() any { if (alTruthy(xaBeX64W64P(dty)) && alEq(xaAirVOpTag(opA), alSym("var"))) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
		if (ag >= 0) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{69, rD, ag}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		} else {
			s0 := xaBeX64LoadOpGpr(opA, 11, locMap, vmap, fr, nil, dataMap, st)
			s1 := func() any {
				if alEqual(dty, "i8") {
					return xaBeX64Emit([]any{31, 11, 255}, s0)
				} else if alEqual(dty, "i16") {
					return xaBeX64Emit([]any{31, 11, 65535}, s0)
				} else if alEqual(dty, "i32") {
					return xaBeX64Emit([]any{56, 11, 11}, s0)
				} else {
					return s0
				}
			}()
			__th_1 := s1
			__th_2 := xaBeX64Emit([]any{69, rD, 11}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLn(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.ne") {
		return xaBeX64EmitCmpB1("ne", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.not") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{62, rD}, __th_2)
		__th_4 := xaBeX64WrapRegWidth(rD, alStr(d0Ty), true, __th_3)
		return xaBeX64StoreGpr(d0Xloc, rD, __th_4)
	} else if alEqual(opstr, "l.neg") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{61, rD}, __th_2)
		__th_4 := xaBeX64WrapRegWidth(rD, alStr(d0Ty), true, __th_3)
		return xaBeX64StoreGpr(d0Xloc, rD, __th_4)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLt(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.tag") {
		opA := nth(0, args)
		tg := xaAirVOpArg1(nth(1, args))
		dg := xaBeX64OpGprId(d0Xloc)
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
		if (tg == 0) {
			return xaBeX64MoveOpToXloc(d0Xloc, opA, locMap, vmap, fr, nil, dataMap, st)
		} else if ((ag >= 0) && (!(rD == ag)) && alTruthy(xaBeX64I32Fits(tg))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{14, rD, ag, tg}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{11, rD, tg}, __th_2)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
		}
	} else if alEqual(opstr, "l.tc.load") {
		return xaBeX64EmitTcLoad(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.tc.store") {
		return xaBeX64EmitTcStore(args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.trunc") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		if alEq(xaAirVOpTag(srcOp), alSym("imm-i")) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{4, rD, xaBeX64FoldTruncImm(xaAirVOpArg1(srcOp), alStr(d0Ty))}, __th_1)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64WrapRegWidth(rD, alStr(d0Ty), true, __th_2)
			return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLs(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if (alEqual(opstr, "l.store") || alEqual(opstr, "l.store.vol")) {
		return xaBeX64EmitStore(args, nil, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.sub") {
		return xaBeX64EmitAluGpr(
			24,
			12,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			alStr(d0Ty),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.shl") {
		return xaBeX64EmitShift(
			34,
			57,
			"shl",
			alStr(d0Ty),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.shr") {
		return xaBeX64EmitShift(
			35,
			58,
			"shr",
			alStr(d0Ty),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.sar") {
		return xaBeX64EmitShift(
			36,
			67,
			"sar",
			alStr(d0Ty),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.storex") {
		return xaBeX64EmitStorex(args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.store.wb") {
		return xaBeX64EmitStoreWb(args, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.select") {
		return xaBeX64EmitSelect(
			d0Xloc,
			nth(0, args),
			nth(1, args),
			nth(2, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.sym.addr") {
		lbl := alStr(xaAirVOpArg1(nth(0, args)))
		dg := xaBeX64OpGprId(d0Xloc)
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{15, rD, lbl}, __th_1)
		return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
	} else if alEqual(opstr, "l.sext") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		sty := alStr(xaAirVOpType(srcOp, valtbl))
		w := func() any {
			if alEqual(sty, "i8") {
				return 8
			} else if alEqual(sty, "i16") {
				return 16
			} else if alEqual(sty, "i32") {
				return 32
			} else {
				return 0
			}
		}()
		dg := xaBeX64OpGprId(d0Xloc)
		rD := func() any { if (dg >= 0) { return dg }; return 11 }()
		sg := func() any { if alEq(xaAirVOpTag(srcOp), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr)) }; return -1 }()
		if (w > 0) {
			if (sg >= 0) {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{145, w, rD, sg}, __th_1)
				return xaBeX64StoreGpr(d0Xloc, rD, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeX64Emit([]any{145, w, rD, rD}, __th_2)
				return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
			}
		} else {
			return xaBeX64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, nil, dataMap, st)
		}
	} else if (alEqual(opstr, "l.sub.ovf") || alEqual(opstr, "l.sub.c")) {
		d1Xloc := xaBeX64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
		return xaBeX64EmitAluOvf(
			24,
			func() any { if alEqual(opstr, "l.sub.c") { return "b" }; return "o" }(),
			d0Xloc,
			d1Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if (alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.srem")) {
		return xaBeX64LeafTagDiv(
			dataMap,
			d0,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			st,
			xaBeX64EmitDivrem(
				opstr,
				d0Ty,
				d0Xloc,
				nth(0, args),
				nth(1, args),
				xaAirInstAttrs(ins),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			),
		)
	} else if (alEqual(opstr, "l.store.rel") || alEqual(opstr, "l.store.sc")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return "i64" }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		if alEqual(mty, "i16") {
			return xaBeX64EmitSub64Atomic("store", "i16", nil, rem, locMap, vmap, fr, dataMap, st)
		} else {
			return xaBeX64EmitStore(args, alEqual(opstr, "l.store.sc"), locMap, vmap, fr, dataMap, st)
		}
	} else if alEqual(opstr, "l.sys") {
		sysRegs := []any{"rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"}
		a0 := alHead(args)
		sysArgs := func() any {
			if alEq(xaAirVOpTag(a0), alSym("imm-sym")) {
				sname := stringDowncase(xaAirVOpArg1(a0))
				snum := xaBeX64SysNum(sname)
				if (snum == nil) {
					panic(alCat("Unknown Linux x86-64 syscall name in l.sys: ", sname))
				} else {
					return alCons([]any{alSym("imm-i"), snum}, alTail(args))
				}
			} else {
				return args
			}
		}()
		sp := xaBeX64MvRegPairsTyped(sysArgs, sysRegs, nil, locMap, vmap, nil, nil)
		movs := func() any { if (alHead(sp) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(sp), "r11") }()
		__th_1 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("Syscall parcopy error: ", nth(1, movs))) }() }; return xaBeX64EmitParcopyMovs(movs, fr, st) }()
		__th_2 := xaBeX64LoadImmTypedArgs(alTail(sp), locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{53}, __th_2)
		return xaBeX64StoreGpr(d0Xloc, 0, __th_3)
	} else if alEqual(opstr, "l.spin-hint") {
		return xaBeX64Emit([]any{75}, st)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLa(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "l.add") {
		return xaBeX64EmitAluGpr(
			23,
			11,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			alStr(d0Ty),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.and") {
		return xaBeX64EmitAluGpr(
			26,
			31,
			d0Xloc,
			nth(0, args),
			nth(1, args),
			alStr(d0Ty),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.alloc") {
		return xaBeX64EmitAlloc(
			d0Xloc,
			args,
			xaAirInstAttrs(ins),
			nil,
			valtbl,
			locMap,
			vmap,
			fr,
			dataMap,
			xaBeX64CspSaves(ctx, ipos),
			st,
		)
	} else if alEqual(opstr, "l.addr") {
		rD := func() any { if (xaBeX64OpGprId(d0Xloc) >= 0) { return xaBeX64OpGprId(d0Xloc) }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(0, args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{31, rD, -8}, __th_2)
		return xaBeX64StoreGpr(d0Xloc, rD, __th_3)
	} else if (alEqual(opstr, "l.add.ovf") || alEqual(opstr, "l.add.c")) {
		d1Xloc := xaBeX64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
		return xaBeX64EmitAluOvf(
			23,
			func() any { if alEqual(opstr, "l.add.c") { return "b" }; return "o" }(),
			d0Xloc,
			d1Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else if alEqual(opstr, "l.alloc.fill") {
		return xaBeX64EmitAlloc(
			d0Xloc,
			args,
			xaAirInstAttrs(ins),
			true,
			valtbl,
			locMap,
			vmap,
			fr,
			dataMap,
			nil,
			st,
		)
	} else if alEqual(opstr, "l.alloca") {
		dname := alStr(xaAirVDstName(d0))
		aoff := alGet(xaBeX64FrAllocaMap(fr), dname)
		if (aoff == nil) {
			panic(alCat("Missing alloca frame slot for: ", dname))
		} else {
			effOff := (xaBeX64FrAllocaBase(fr) + aoff)
			dg := xaBeX64OpGprId(d0Xloc)
			rD := func() any { if (dg >= 0) { return dg }; return 11 }()
			st1 := func() any {
				if alTruthy(xaBeX64I32Fits(effOff)) {
					return xaBeX64Emit([]any{14, rD, 5, effOff}, st)
				} else {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{4, rD, effOff}, __th_1)
					return xaBeX64Emit([]any{23, rD, 5}, __th_2)
				}
			}()
			return xaBeX64StoreGpr(d0Xloc, rD, st1)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
func xaBeX64LowerInstOpLl(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if (alEqual(opstr, "l.load") || alEqual(opstr, "l.load.imm")) {
		return xaBeX64EmitLoad(d0Xloc, args, d0Ty, nil, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.loadx") {
		return xaBeX64EmitLoadx(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.lt") {
		return xaBeX64EmitCmpB1("l", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "l.le") {
		return xaBeX64EmitCmpB1("le", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "l.load.vol") || alEqual(opstr, "l.load.acq") || alEqual(opstr, "l.load.sc")) {
		return xaBeX64EmitLoad(
			d0Xloc,
			args,
			d0Ty,
			(alEqual(opstr, "l.load.acq") || alEqual(opstr, "l.load.sc")),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
func xaBeX64LowerInstOpV(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	fast := xaBeX64EmitVFast(opstr, args, d0Xloc, d0Ty, valtbl, locMap, vmap, fr, st)
	if (!(fast == nil)) {
		return fast
	} else if (alEqual(opstr, "v.pack") && alTruthy(xaBeX64WideTyP(d0Ty))) {
		rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
		dx := xaBeX64OpXmmId(d0Xloc)
		ax := func() any { if pairp(rem) { return xaBeX64VOpXid(nth(0, rem), locMap, vmap, fr) }; return -1 }()
		bx := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaBeX64VOpXid(nth(1, rem), locMap, vmap, fr) }; return -1 }()
		if ((dx >= 0) && (ax >= 0) && (bx >= 0)) {
			return xaBeX64Emit([]any{257, dx, ax, bx, 1}, st)
		} else {
			panic(alCat("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst ", formatSexp(d0Xloc)))
		}
	} else if (alEqual(opstr, "v.extract") &&
		alTruthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl)) &&
		pairp(d0Ty) &&
		alEq(alHead(d0Ty), alSym("vec")) &&
		(xaBeX64VBytes(d0Ty) == 16) &&
		alTruthy(func() any {
			rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
			sx := func() any { if pairp(rem) { return xaBeX64VOpXid(nth(0, rem), locMap, vmap, fr) }; return -1 }()
			k := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpArg1(nth(1, rem)) }; return -1 }()
			return ((sx >= 0) && ((k == 0) || (k == 1)))
		}())) {
		rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
		sx := xaBeX64VOpXid(nth(0, rem), locMap, vmap, fr)
		k := xaAirVOpArg1(nth(1, rem))
		if (k == 0) {
			return xaBeX64StoreXmm(d0Xloc, sx, fr, st)
		} else {
			tx := xaBeX64PickXmmTemp(fr, []any{sx})
			tmp0 := xaBeX64FrTmp0(fr)
			__th_1 := st
			__th_2 := xaBeX64EmitXmmTmpSave(fr, 5, tmp0, tx, __th_1)
			__th_3 := xaBeX64Emit([]any{112, tx, sx, 1}, __th_2)
			__th_4 := xaBeX64StoreXmm(d0Xloc, tx, fr, __th_3)
			return xaBeX64EmitXmmTmpRest(fr, tx, 5, tmp0, __th_4)
		}
	} else if alTruthy(xaBeX64VWideInstP(opstr, args, d0Ty, valtbl)) {
		panic(alCat("x64 SIMD: 256-bit ", alCat(opstr, alCat(" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst ", alCat(formatSexp(d0Xloc), alCat(" args ", formatSexp(args)))))))
	} else if alEqual(opstr, "v.load") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		return xaBeX64EmitVLoad(d0Xloc, d0Ty, rem, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.store") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		vty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return xaAirVOpType(nth(2, rem), valtbl) }()
		return xaBeX64EmitVStore(vty, rem, locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.div")) {
		return xaBeX64EmitVBinop(opstr, d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.sqrt") {
		return xaBeX64EmitVSqrtMem(d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.sdot") {
		return xaBeX64EmitVsdot(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "v.f16.widen") || alEqual(opstr, "v.f16.narrow")) {
		return xaBeX64EmitF16(ins, d0Xloc, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.fma") {
		return xaBeX64EmitVFma(ins, d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.movemask") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		return xaBeX64EmitVMovemask(d0Xloc, srcOp, valtbl, locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "v.pack") || alEqual(opstr, "v.packh")) {
		rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
		return xaBeX64EmitXmmBinopEx(
			func() any { if alEqual(opstr, "v.packh") { return 102 }; return 101 }(),
			d0Xloc,
			nth(0, rem),
			nth(1, rem),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			"f64",
			nil,
			true,
		)
	} else if alEqual(opstr, "v.broadcast") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		return xaBeX64EmitVBroadcast(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.reduce") {
		return xaBeX64EmitVReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
	} else if (alEqual(opstr, "v.or") || alEqual(opstr, "v.and") || alEqual(opstr, "v.xor")) {
		return xaBeX64EmitXmmBinopEx(
			func() any {
				if alEqual(opstr, "v.or") {
					return 83
				} else if alEqual(opstr, "v.and") {
					return 195
				} else {
					return 168
				}
			}(),
			d0Xloc,
			nth(0, args),
			nth(1, args),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
			"i64",
			nil,
			true,
		)
	} else if alEqual(opstr, "v.widen") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
		return xaBeX64EmitVWidenMem(srcOp, d0Xloc, d0Ty, locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "v.extract") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		srcOp := nth(0, rem)
		k := xaAirVOpArg1(nth(1, rem))
		sXloc := func() any { if alEq(xaAirVOpTag(srcOp), alSym("var")) { return xaBeX64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr) }; return nil }()
		sx := func() any { if (sXloc == nil) { return -1 }; return xaBeX64OpXmmId(sXloc) }()
		dx := xaBeX64OpXmmId(d0Xloc)
		f64P := (alEqual(alStr(d0Ty), "f64") && ((k == 0) || (k == 1)))
		if (alTruthy(f64P) && (k == 0) && (sx >= 0)) {
			return xaBeX64StoreXmm(d0Xloc, sx, fr, st)
		} else if (alTruthy(f64P) &&
			pairp(sXloc) &&
			(alEq(alHead(sXloc), alSym("mem")) || alEq(alHead(sXloc), alSym("mem-simd"))) &&
			numberp(alTail(sXloc)) &&
			(dx >= 0)) {
			return xaBeX64Emit([]any{95, dx, 5, alWrap((alTail(sXloc) + alWrap((k * 8))))}, st)
		} else if (alTruthy(f64P) &&
			pairp(sXloc) &&
			(alEq(alHead(sXloc), alSym("mem")) || alEq(alHead(sXloc), alSym("mem-simd"))) &&
			numberp(alTail(sXloc)) &&
			alTruthy(xaBeX64XmmFreeP(fr, 15))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{95, 15, 5, alWrap((alTail(sXloc) + alWrap((k * 8))))}, __th_1)
			return xaBeX64StoreXmm(d0Xloc, 15, fr, __th_2)
		} else if (alTruthy(f64P) && (k == 1) && (sx >= 0) && (dx < 0) && alTruthy(xaBeX64XmmFreeP(fr, 15))) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{152, 15, sx}, __th_1)
			__th_3 := xaBeX64Emit([]any{102, 15, 15}, __th_2)
			return xaBeX64StoreXmm(d0Xloc, 15, fr, __th_3)
		} else {
			return xaBeX64EmitVExtractMem(srcOp, k, d0Xloc, d0Ty, valtbl, locMap, vmap, fr, dataMap, st)
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
func xaBeX64LowerInstOpH(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	if alEqual(opstr, "h.const") {
		return xaBeX64StoreConstXloc(d0Xloc, alHead(args), true, dataMap, st)
	} else if alEqual(opstr, "h.refine") {
		return xaBeX64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
	} else if alEqual(opstr, "h.clo.new") {
		return xaBeX64EmitCloNew(d0Xloc, args, alVecRef(ctx, 0), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "h.mv.call") {
		return xaBeX64EmitCallClo(dsts, args, locMap, vmap, fr, valtbl, dataMap, st)
	} else if alEqual(opstr, "h.arena.enter") {
		return xaBeX64Emit([]any{9, "rt_arena_enter"}, st)
	} else if alEqual(opstr, "h.arena.exit") {
		return xaBeX64EmitArenaExit(dsts, args, ipos, alVecRef(ctx, 5), locMap, vmap, fr, dataMap, st)
	} else if alEqual(opstr, "h.catch.enter") {
		return xaBeX64EmitCatchEnter(args, alVecRef(ctx, 6), alVecRef(ctx, 7), st)
	} else if alEqual(opstr, "h.catch.exit") {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{70, 11, 208}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 11, 11, 0}, __th_2)
		__th_4 := xaBeX64Emit([]any{71, 208, 11}, __th_3)
		return xaBeX64Emit([]any{163, 11, 11}, __th_4)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`.
func xaBeX64ScrubUnusedMvRegs(xlocs any, lives any, mask any, st any) any {
	if (xlocs == nil) {
		st1 := func() any { if ((mask & 2) == 0) { return xaBeX64Emit([]any{163, 1, 1}, st) }; return st }()
		st2 := func() any { if ((mask & 4) == 0) { return xaBeX64Emit([]any{163, 2, 2}, st1) }; return st1 }()
		if ((mask & 256) == 0) {
			return xaBeX64Emit([]any{163, 8, 8}, st2)
		} else {
			return st2
		}
	} else {
		g := func() any { if alTruthy(alHead(lives)) { return xaBeX64OpGprId(alHead(xlocs)) }; return -1 }()
		return xaBeX64ScrubUnusedMvRegs(
			alTail(xlocs),
			alTail(lives),
			func() any { if (g >= 0) { return (mask | alWrap(alShl(1, g))) }; return mask }(),
			st,
		)
	}
}

// `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
// `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
func xaBeX64LowerCallOp(ins any, ctx any, st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any) any {
	rdsts := xaBeX64MvLiveDsts(dsts, alVecRef(ctx, 8))
	if (alEqual(opstr, "call") || alEqual(opstr, "call.u")) {
		cname := xaAirVCalleeName(args)
		flbl := xaBeX64FnLbl(cname, alVecRef(ctx, 0))
		exactP := ((xaListLen(rdsts) > 1) && (!(xaAirVGetAttr(xaAirInstAttrs(ins), "mv-exact") == nil)))
		st0 := func() any { if ((xaListLen(rdsts) > 1) && (!alTruthy(exactP))) { return xaBeX64Emit([]any{150, 224, 0}, st) }; return st }()
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64EmitFixedArgsSetup(alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64Emit([]any{9, flbl}, __th_2)
		}()
		if alTruthy(exactP) {
			return xaBeX64EmitRecvExact(rdsts, locMap, vmap, fr, st1)
		} else {
			return xaBeX64MvPostClear(dsts, rdsts, xaBeX64EmitRecvResults(rdsts, locMap, vmap, fr, st1))
		}
	} else if alEqual(opstr, "call.rt") {
		return xaBeX64MvPostClear(
			dsts,
			rdsts,
			xaBeX64EmitCallRt(rdsts, args, locMap, vmap, fr, valtbl, dataMap, st),
		)
	} else if alEqual(opstr, "call.ext") {
		td := func() any { if (alLen(ctx) > 13) { return alVecRef(ctx, 13) }; return nil }()
		return xaBeX64EmitCallExtTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, td, st)
	} else if alEqual(opstr, "call.ext.raw") {
		td := func() any { if (alLen(ctx) > 13) { return alVecRef(ctx, 13) }; return nil }()
		return xaBeX64EmitCallExtRawTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, td, st)
	} else if alEqual(opstr, "call.clo") {
		return xaBeX64MvPostClear(
			dsts,
			rdsts,
			xaBeX64EmitCallClo(rdsts, args, locMap, vmap, fr, valtbl, dataMap, st),
		)
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_x64: ", opstr))
	}
}

// Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`).
func xaBeX64LfPrepMulCnt(tdag any, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		nd := alVecRef(tdag, i)
		return xaBeX64LfPrepMulCnt(
			tdag,
			alWrap((i + 1)),
			n,
			func() any { if (alEq(alHead(nd), alSym("bin")) && alEq(nth(1, nd), alSym("mul"))) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`.
// local
func xaBeX64LfSc32Lanes(dst any, base any, uIdx any, disp any, lane0 any, j int64, acc any) any {
	if (j >= 4) {
		return acc
	} else {
		return xaBeX64LfSc32Lanes(
			dst,
			base,
			uIdx,
			disp,
			lane0,
			alWrap((j + 1)),
			xaRevPrepend(lane0, alCons([]any{187, dst, base, uIdx, (disp + alWrap((8 * j)))}, acc)),
		)
	}
}

// Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
// Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
func xaBeX64LfBuildSc32(lh any, lf any, uIdx any, exitLive any, origRev any, cmod any) any {
	kind := nth(0, lf)
	cnt := nth(1, lf)
	lim := nth(2, lf)
	idxR := nth(3, lf)
	step := nth(4, lf)
	base := nth(5, lf)
	disp := nth(6, lf)
	dst := nth(15, lf)
	lane0 := nth(16, lf)
	jlrP := alEq(kind, alSym("jl-r"))
	al := xaBeX64AvxAllocLbls(func() any { if alTruthy(jlrP) { return 3 }; return 1 }(), cmod, nil)
	ls := alHead(al)
	cm1 := alTail(al)
	lLp := nth(0, ls)
	lOrig := func() any { if alTruthy(jlrP) { return nth(1, ls) }; return nil }()
	lDone := func() any { if alTruthy(jlrP) { return nth(2, ls) }; return nil }()
	p0 := []any{[]any{0, lh}}
	p1 := func() any { if alTruthy(jlrP) { return alCons([]any{5, "o", lOrig}, alCons([]any{11, uIdx, step}, alCons([]any{1, uIdx, lim}, p0))) }; return p0 }()
	p2 := func() any { if (step == 256) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p1)) }; return alCons([]any{1, uIdx, cnt}, p1) }()
	b0 := alCons([]any{0, lLp}, alCons([]any{191}, p2))
	b1 := xaBeX64LfSc32Lanes(dst, base, uIdx, disp, lane0, 0, b0)
	b2 := alCons([]any{5, "l", lLp}, alCons(func() any { if alTruthy(jlrP) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), alCons([]any{11, cnt, step}, alCons([]any{11, uIdx, 32}, b1))))
	e1 := func() any { if ((idxR >= 0) && (step == 256) && (!((exitLive & alWrap(alShl(1, idxR))) == 0))) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, b2)) }; return b2 }()
	if (!alTruthy(jlrP)) {
		return alCons(reverse(e1), cm1)
	} else {
		sc := alCons([]any{0, lOrig}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lOrig), []any{[]any{0, lDone}}))
		return alCons(xaRevPrepend(alCons([]any{7, lDone}, e1), sc), cm1)
	}
}

// Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
// Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
// local
func xaBeX64St512ScanFops(fops any, ex any, oy any, zy any) any {
	if (fops == nil) {
		return []any{reverse(ex), oy, zy}
	} else {
		f := alHead(fops)
		op := nth(0, f)
		arg := nth(1, f)
		if alEq(op, alSym("not")) {
			return xaBeX64St512ScanFops(alTail(fops), ex, true, zy)
		} else if alEq(op, alSym("neg")) {
			return xaBeX64St512ScanFops(alTail(fops), ex, oy, true)
		} else if (alEq(op, alSym("shl")) || alEq(op, alSym("shr")) || alEq(op, alSym("ror"))) {
			if (numberp(arg) && (!f64p(arg)) && (arg >= 0) && (arg <= 63)) {
				return xaBeX64St512ScanFops(alTail(fops), ex, oy, zy)
			} else {
				return nil
			}
		} else if (alEq(op, alSym("add")) ||
			alEq(op, alSym("sub")) ||
			alEq(op, alSym("xor")) ||
			alEq(op, alSym("and")) ||
			alEq(op, alSym("or")) ||
			alEq(op, alSym("mul"))) {
			if alEq(arg, alSym("k")) {
				return xaBeX64St512ScanFops(alTail(fops), ex, oy, zy)
			} else if (pairp(arg) && (alEq(alHead(arg), alSym("reg")) || alEq(alHead(arg), alSym("imm")))) {
				return xaBeX64St512ScanFops(
					alTail(fops),
					func() any { if alTruthy(member(arg, ex)) { return ex }; return alCons(arg, ex) }(),
					oy,
					zy,
				)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`).
// local
func xaBeX64St512Bin(op any, d any, s1 any, s2 any) any {
	if alEq(op, alSym("mul")) {
		return []any{264, d, s1, s2}
	} else {
		return xaBeX64AvxV256Bin(op, d, s1, s2)
	}
}

// Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`.
// local
func xaBeX64St512Dec(cid any, keepY any, tdag any, rem any, loc any, free any) any {
	r1 := alWrap((alVecRef(rem, cid) - 1))
	rem1 := i64VecSet(rem, cid, r1)
	tag := alHead(alVecRef(tdag, cid))
	if ((!(alEq(tag, alSym("inv")))) &&
		(!(alEq(tag, alSym("iv")))) &&
		(!(alEq(tag, alSym("acc")))) &&
		(r1 == 0) &&
		(!(alVecRef(loc, cid) == keepY))) {
		return alCons(rem1, alCons(alVecRef(loc, cid), free))
	} else {
		return alCons(rem1, free)
	}
}

// True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op.
// local
func xaBeX64St512DiesP(cid any, tdag any, rem any) any {
	tag := alHead(alVecRef(tdag, cid))
	return ((!(alEq(tag, alSym("inv")))) &&
		(!(alEq(tag, alSym("iv")))) &&
		(!(alEq(tag, alSym("acc")))) &&
		(alVecRef(rem, cid) == 1))
}

// Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion.
// local
func xaBeX64St512Dag(i int64, n int64, tdag any, rem any, loc any, invYs any, oy int64, zy int64, free any, acc any) any {
	if (i >= n) {
		return []any{loc, free, acc}
	} else {
		nd := alVecRef(tdag, i)
		tag := alHead(nd)
		if alEq(tag, alSym("inv")) {
			return xaBeX64St512Dag(
				alWrap((i + 1)),
				n,
				tdag,
				rem,
				i64VecSet(loc, i, alVecRef(invYs, nth(1, nd))),
				invYs,
				oy,
				zy,
				free,
				acc,
			)
		} else if alEq(tag, alSym("un")) {
			op := nth(1, nd)
			a := nth(2, nd)
			ra := alVecRef(loc, a)
			ru := xaBeX64St512DiesP(a, tdag, rem)
			if ((!alTruthy(ru)) && (free == nil)) {
				return nil
			} else {
				d := func() any { if alTruthy(ru) { return ra }; return alHead(free) }()
				f1 := func() any { if alTruthy(ru) { return free }; return alTail(free) }()
				ins := func() any { if alEq(op, alSym("not")) { return []any{113, d, ra, oy} }; return []any{249, d, zy, ra} }()
				dr := xaBeX64St512Dec(a, d, tdag, rem, loc, f1)
				return xaBeX64St512Dag(
					alWrap((i + 1)),
					n,
					tdag,
					alHead(dr),
					i64VecSet(loc, i, d),
					invYs,
					oy,
					zy,
					alTail(dr),
					alCons(ins, acc),
				)
			}
		} else if alEq(tag, alSym("sh")) {
			op := nth(1, nd)
			a := nth(2, nd)
			k := nth(3, nd)
			ra := alVecRef(loc, a)
			ru := xaBeX64St512DiesP(a, tdag, rem)
			if ((k < 0) || (k > 63) || ((!alTruthy(ru)) && (free == nil))) {
				return nil
			} else {
				d := func() any { if alTruthy(ru) { return ra }; return alHead(free) }()
				f1 := func() any { if alTruthy(ru) { return free }; return alTail(free) }()
				a1 := func() any {
					if (alEq(op, alSym("ror")) && (k == 0)) {
						if (d == ra) {
							return acc
						} else {
							return alCons([]any{174, d, ra, ra}, acc)
						}
					} else if alEq(op, alSym("ror")) {
						return alCons([]any{265, d, ra, alWrap((64 - k))}, acc)
					} else if alEq(op, alSym("shr")) {
						return alCons([]any{253, d, ra, k}, acc)
					} else {
						return alCons([]any{254, d, ra, k}, acc)
					}
				}()
				dr := xaBeX64St512Dec(a, d, tdag, rem, loc, f1)
				return xaBeX64St512Dag(
					alWrap((i + 1)),
					n,
					tdag,
					alHead(dr),
					i64VecSet(loc, i, d),
					invYs,
					oy,
					zy,
					alTail(dr),
					a1,
				)
			}
		} else if alEq(tag, alSym("bin")) {
			op := nth(1, nd)
			a := nth(2, nd)
			b := nth(3, nd)
			ra := alVecRef(loc, a)
			rb := alVecRef(loc, b)
			raOk := xaBeX64St512DiesP(a, tdag, rem)
			rbOk := alAnd((!alTruthy(raOk)), func() any { return xaBeX64St512DiesP(b, tdag, rem) })
			ru := alOr(raOk, func() any { return rbOk })
			if ((!alTruthy(ru)) && (free == nil)) {
				return nil
			} else {
				d := func() any {
					if alTruthy(raOk) {
						return ra
					} else if alTruthy(rbOk) {
						return rb
					} else {
						return alHead(free)
					}
				}()
				f1 := func() any { if alTruthy(ru) { return free }; return alTail(free) }()
				a1 := alCons(xaBeX64St512Bin(op, d, ra, rb), acc)
				d1 := xaBeX64St512Dec(a, d, tdag, rem, loc, f1)
				d2 := xaBeX64St512Dec(b, d, tdag, alHead(d1), loc, alTail(d1))
				return xaBeX64St512Dag(
					alWrap((i + 1)),
					n,
					tdag,
					alHead(d2),
					i64VecSet(loc, i, d),
					invYs,
					oy,
					zy,
					alTail(d2),
					a1,
				)
			}
		} else {
			return nil
		}
	}
}

// Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`.
// local
func xaBeX64St512Fops(fops any, ymmV int64, resY int64, oy int64, zy int64, fm any, acc any) any {
	if (fops == nil) {
		return acc
	} else {
		f := alHead(fops)
		op := nth(0, f)
		arg := nth(1, f)
		a1 := func() any {
			if alEq(op, alSym("not")) {
				return alCons([]any{113, ymmV, ymmV, oy}, acc)
			} else if alEq(op, alSym("neg")) {
				return alCons([]any{249, ymmV, zy, ymmV}, acc)
			} else if alEq(op, alSym("shl")) {
				return alCons([]any{254, ymmV, ymmV, arg}, acc)
			} else if alEq(op, alSym("shr")) {
				return alCons([]any{253, ymmV, ymmV, arg}, acc)
			} else if alEq(op, alSym("ror")) {
				if (arg == 0) {
					return acc
				} else {
					return alCons([]any{265, ymmV, ymmV, alWrap((64 - arg))}, acc)
				}
			} else if alEq(arg, alSym("k")) {
				return alCons(xaBeX64St512Bin(op, ymmV, ymmV, resY), acc)
			} else {
				return alCons(xaBeX64St512Bin(op, ymmV, ymmV, alGet(fm, arg)), acc)
			}
		}()
		return xaBeX64St512Fops(alTail(fops), ymmV, resY, oy, zy, fm, a1)
	}
}

// Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`.
// local
func xaBeX64St512BcastEx(ex any, y int64, tmp any, fm any, acc any) any {
	if (ex == nil) {
		return []any{fm, acc, y}
	} else {
		ic := alHead(ex)
		a1 := func() any { if alEq(alHead(ic), alSym("reg")) { return alCons([]any{256, y, y}, alCons([]any{259, y, alTail(ic)}, acc)) }; return alCons([]any{256, y, y}, alCons([]any{259, y, tmp}, alCons([]any{4, tmp, alTail(ic)}, acc))) }()
		return xaBeX64St512BcastEx(alTail(ex), alWrap((y + 1)), tmp, alPut(fm, ic, y), a1)
	}
}

// Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`.
// local
func xaBeX64St512Stripes(base any, uIdx any, disp any, ns int64, dagRev any, ymmV int64, resY int64, oy int64, zy int64, fm any, fops any, acc any) any {
	a0 := xaAppendFast(dagRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, acc))
	a1 := xaBeX64St512Fops(fops, ymmV, resY, oy, zy, fm, a0)
	if (ns <= 1) {
		return a1
	} else {
		return xaBeX64St512Stripes(
			base,
			uIdx,
			(disp + 32),
			alWrap((ns - 1)),
			dagRev,
			ymmV,
			resY,
			oy,
			zy,
			fm,
			fops,
			a1,
		)
	}
}

// Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
// using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
func xaBeX64StTryAvx512(lh any, st any, exitLive any, pp any, gTmp any, uIdx any, tdag any, invs any, rtid any, u1 any, needOy0 any, needZy0 any, fops any) any {
	sf := xaBeX64St512ScanFops(fops, nil, needOy0, needZy0)
	if ((sf == nil) || (pp == nil)) {
		return pp
	} else {
		ex := nth(0, sf)
		needOy := nth(1, sf)
		needZy := nth(2, sf)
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
		limR := func() any {
			if alEq(kind, alSym("jl-r")) {
				return lim
			} else if alEq(kind, alSym("jl-m")) {
				return alTail(lim)
			} else {
				return -1
			}
		}()
		ninv := xaListLen(invs)
		nex := xaListLen(ex)
		yEx := alWrap((2 + ninv))
		yOy := alWrap((yEx + nex))
		oy := func() any { if alTruthy(needOy) { return yOy }; return -1 }()
		yZy := func() any { if alTruthy(needOy) { return alWrap((yOy + 1)) }; return yOy }()
		zy := func() any { if alTruthy(needZy) { return yZy }; return -1 }()
		ymmV := func() any { if alTruthy(needZy) { return alWrap((yZy + 1)) }; return yZy }()
		if ((ymmV > 13) || (!(alTruthy(xaBeX64I32Fits((disp + alWrap((32 * alWrap((ns - 1)))))))))) {
			return pp
		} else {
			invYs := xaAirListToVec(xaBeX64St512Seq(2, ninv, nil))
			fys := alTail(xaBeX64AvxFreeList(alWrap((ymmV + 1)), nil))
			loc0 := i64VecSet(i64VecMake(alLen(tdag), -1), 0, 0)
			dr := xaBeX64St512Dag(1, alLen(tdag), tdag, u1, loc0, invYs, oy, zy, fys, nil)
			if (dr == nil) {
				return pp
			} else {
				resY := alVecRef(nth(0, dr), rtid)
				dagRev := nth(2, dr)
				al := xaBeX64AvxAllocLbls(3, alTail(pp), nil)
				ls := alHead(al)
				cm1 := alTail(al)
				l512 := nth(0, ls)
				lAvx2 := nth(1, ls)
				lDone := nth(2, ls)
				a0 := []any{[]any{0, lh}}
				a1 := func() any {
					if alEq(kind, alSym("jl-m")) {
						return alCons([]any{5, "o", lAvx2}, alCons([]any{11, gTmp, step}, alCons([]any{5, "ge", lAvx2}, alCons([]any{22, cnt, gTmp}, alCons([]any{2, gTmp, 5, alHead(lim)}, a0)))))
					} else if alEq(kind, alSym("jl-r")) {
						return alCons([]any{5, "o", lAvx2}, alCons([]any{11, gTmp, step}, alCons([]any{1, gTmp, lim}, alCons([]any{5, "ge", lAvx2}, alCons([]any{22, cnt, lim}, a0)))))
					} else {
						return alCons([]any{5, "ge", lAvx2}, alCons([]any{10, cnt, lim}, a0))
					}
				}()
				a2 := alCons([]any{5, "l", lAvx2}, alCons([]any{10, gTmp, alWrap((4 * step))}, alCons([]any{5, "o", lAvx2}, alCons([]any{24, gTmp, cnt}, alCons(func() any {
					if alEq(kind, alSym("jl-m")) {
						return []any{2, gTmp, 5, alHead(lim)}
					} else if alEq(kind, alSym("jl-r")) {
						return []any{1, gTmp, lim}
					} else {
						return []any{4, gTmp, lim}
					}
				}(), a1)))))
				p0 := alCons([]any{5, "e", lAvx2}, alCons([]any{28, gTmp, gTmp}, alCons([]any{16, gTmp, "rt_has_avx512vl_dq"}, a2)))
				p1 := xaBeX64AvxEmitConsts(invs, 0, invYs, map[any]any{}, uIdx, p0)
				exr := xaBeX64St512BcastEx(ex, yEx, uIdx, map[any]any{}, p1)
				fm := nth(0, exr)
				p2 := xaBeX64AvxEmitV256Masks([]any{nil, nil, oy, zy, nil, nil, nil, nil, nil, nil}, nth(1, exr))
				p3 := alCons([]any{257, ymmV, ymmV, 0, 1}, alCons([]any{252, 0, 0, 1}, alCons([]any{259, 1, nth(3, vs)}, alCons([]any{259, 0, nth(2, vs)}, alCons([]any{252, ymmV, ymmV, 0}, alCons([]any{259, 0, nth(1, vs)}, alCons([]any{259, ymmV, nth(0, vs)}, p2)))))))
				p4 := func() any { if alEq(kind, alSym("jl-m")) { return alCons([]any{2, limR, 5, alHead(lim)}, p3) }; return p3 }()
				p5 := func() any { if alTruthy(tgd) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p4)) }; return alCons([]any{1, uIdx, cnt}, p4) }()
				b0 := alCons([]any{0, l512}, alCons([]any{191}, p5))
				b1 := xaBeX64St512Stripes(base, uIdx, disp, ns, dagRev, ymmV, resY, oy, zy, fm, fops, b0)
				b2 := alCons([]any{5, "l", l512}, alCons(func() any { if alEq(kind, alSym("jl-i")) { return []any{10, cnt, lim} }; return []any{22, cnt, limR} }(), alCons([]any{11, cnt, step}, alCons([]any{11, uIdx, alWrap((32 * ns))}, b1))))
				e0 := alCons([]any{260, nth(3, vs), 1}, alCons([]any{255, 1, 0, 238}, alCons([]any{260, nth(2, vs), 0}, alCons([]any{260, nth(1, vs), 1}, alCons([]any{255, 1, ymmV, 238}, alCons([]any{260, nth(0, vs), ymmV}, alCons([]any{258, 0, ymmV, 1}, b2)))))))
				e1 := alCons([]any{105}, e0)
				e2 := func() any { if ((copyR >= 0) && (!((exitLive & alWrap(alShl(1, copyR))) == 0))) { return alCons([]any{1, copyR, cnt}, e1) }; return e1 }()
				e3 := func() any { if ((idxR >= 0) && (!((exitLive & alWrap(alShl(1, idxR))) == 0))) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e2)) }; return e2 }()
				fb := alCons([]any{0, lAvx2}, xaAppendFast(alTail(alHead(pp)), []any{[]any{0, lDone}}))
				return alCons(xaRevPrepend(alCons([]any{7, lDone}, e3), fb), cm1)
			}
		}
	}
}

// Build sequential integer list `[start, start + cnt)` in forward order.
// local
func xaBeX64St512Seq(start int64, cnt int64, acc any) any {
	if (cnt <= 0) {
		return reverse(acc)
	} else {
		return xaBeX64St512Seq(alWrap((start + 1)), alWrap((cnt - 1)), alCons(start, acc))
	}
}

