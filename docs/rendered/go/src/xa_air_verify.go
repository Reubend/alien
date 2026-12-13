// [Alien pure view (go) | 126 fns, 0 structs | 0 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors.
func xaAirVCheckFactsList(facts any, fnName any, blkName any, src any, ctx any, errs any) any {
	if (facts == nil) {
		return errs
	} else {
		f := alHead(facts)
		if alTruthy(xaAirFactValidP(f)) {
			return xaAirVCheckFactsList(alTail(facts), fnName, blkName, src, ctx, errs)
		} else {
			return xaAirVCheckFactsList(
				alTail(facts),
				fnName,
				blkName,
				src,
				ctx,
				xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Invalid fact ", formatSexp(f), " on ", ctx)),
			)
		}
	}
}

// Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts.
func xaAirVCheckFnParams(params any, seen any, fnName any, errs any) any {
	if (params == nil) {
		return errs
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		facts := xaAirVParamFacts(p)
		e0 := func() any { if (!(alTruthy(xaSbHasP(nm, seen)))) { return errs }; return xaAirVPushErr(errs, fnName, nil, nil, alCat("Duplicate function param ", alStr(nm))) }()
		e1 := func() any {
			if alTruthy(xaAirTypeValidP(ty)) {
				return e0
			} else {
				return xaAirVPushErr(
					e0,
					fnName,
					nil,
					nil,
					xaCat4("Invalid type on function param ", alStr(nm), ": ", formatSexp(ty)),
				)
			}
		}()
		e2 := xaAirVCheckFactsList(facts, fnName, nil, nil, alCat("function param ", alStr(nm)), e1)
		e3 := func() any {
			if alTruthy(xaAirVHasFactP(facts, "young")) {
				return xaAirVPushErr(
					e2,
					fnName,
					nil,
					nil,
					alCat("Function param ", alCat(alStr(nm), " cannot carry imported young fact")),
				)
			} else {
				return e2
			}
		}()
		e4 := func() any {
			if alTruthy(xaAirVHasFactP(facts, "unique")) {
				return xaAirVPushErr(
					e3,
					fnName,
					nil,
					nil,
					alCat("Function param ", alCat(alStr(nm), " cannot carry imported unique fact")),
				)
			} else {
				return e3
			}
		}()
		return xaAirVCheckFnParams(alTail(params), xaSbPut(nm, true, seen), fnName, e4)
	}
}

// Validates that every declared return type in a function signature is a well-formed AIR type.
func xaAirVCheckFnRets(rets any, idx any, fnName any, errs any) any {
	if (rets == nil) {
		return errs
	} else {
		ty := alHead(rets)
		e1 := func() any {
			if alTruthy(xaAirTypeValidP(ty)) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					nil,
					nil,
					xaCat4("Invalid return type #", alStr(idx), ": ", formatSexp(ty)),
				)
			}
		}()
		return xaAirVCheckFnRets(alTail(rets), alWrap((idx + 1)), fnName, e1)
	}
}

// Checks whether every refinement fact in the first list is structurally present in the second.
func xaAirVFactSetEqLoop(fs any, other any) any {
	if (fs == nil) {
		return true
	} else if alTruthy(xaAirVInListP(alHead(fs), other)) {
		return xaAirVFactSetEqLoop(alTail(fs), other)
	} else {
		return nil
	}
}

// Tests order-independent set equality between two refinement fact lists.
func xaAirVFactsEqP(f1 any, f2 any) any {
	return alAnd(xaAirVFactSetEqLoop(f1, f2), func() any { return xaAirVFactSetEqLoop(f2, f1) })
}

// Verifies that the entry block's parameters match the function signature in count, names, types, and facts.
func xaAirVCheckEntryParamsLoop(fparams any, eparams any, idx any, fnName any, blkName any, errs any) any {
	if ((fparams == nil) && (eparams == nil)) {
		return errs
	} else if ((fparams == nil) || (eparams == nil)) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			nil,
			"Entry block parameter count does not match function parameter count",
		)
	} else {
		fp := alHead(fparams)
		ep := alHead(eparams)
		fnm := xaAirVParamName(fp)
		fty := xaAirVParamType(fp)
		ffacts := xaAirVParamFacts(fp)
		enm := xaAirVParamName(ep)
		ety := xaAirVParamType(ep)
		efacts := xaAirVParamFacts(ep)
		e1 := func() any {
			if alEqual(fnm, enm) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					nil,
					xaCat4(
						"Entry block param #",
						alStr(idx),
						" name ",
						xaCat3(alStr(enm), " does not match function param ", alStr(fnm)),
					),
				)
			}
		}()
		e2 := func() any {
			if (alTruthy(xaAirTypeValidP(fty)) &&
				alTruthy(xaAirTypeValidP(ety)) &&
				alTruthy(xaAirTypeEqP(fty, ety))) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					nil,
					xaCat4(
						"Entry block param ",
						alStr(enm),
						" type ",
						xaCat3(formatSexp(ety), " does not match function param type ", formatSexp(fty)),
					),
				)
			}
		}()
		e3 := func() any {
			if alTruthy(xaAirVFactsEqP(ffacts, efacts)) {
				return e2
			} else {
				return xaAirVPushErr(
					e2,
					fnName,
					blkName,
					nil,
					alCat("Entry block param ", alCat(alStr(enm), " facts do not match function param facts")),
				)
			}
		}()
		return xaAirVCheckEntryParamsLoop(
			alTail(fparams),
			alTail(eparams),
			alWrap((idx + 1)),
			fnName,
			blkName,
			e3,
		)
	}
}

// Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG.
func xaAirVCheckValtblEntries(vnames any, valtbl any, seenDefs any, fnName any, errs any) any {
	if (vnames == nil) {
		return errs
	} else {
		vn := alHead(vnames)
		e := xaAirVValEntry(vn, valtbl)
		if (e == nil) {
			return xaAirVCheckValtblEntries(
				alTail(vnames),
				valtbl,
				seenDefs,
				fnName,
				xaAirVPushErr(errs, fnName, nil, nil, alCat("Missing valtbl entry for ", alStr(vn))),
			)
		} else {
			ty := nth(1, e)
			facts := nth(2, e)
			e1 := func() any {
				if alTruthy(xaAirTypeValidP(ty)) {
					return errs
				} else {
					return xaAirVPushErr(
						errs,
						fnName,
						nil,
						nil,
						xaCat4("Invalid valtbl type for ", alStr(vn), ": ", formatSexp(ty)),
					)
				}
			}()
			e2 := xaAirVCheckFactsList(facts, fnName, nil, nil, alCat("value ", alStr(vn)), e1)
			e3 := func() any {
				if (!(alTruthy(xaSbHasP(vn, seenDefs)))) {
					return xaAirVPushErr(
						e2,
						fnName,
						nil,
						nil,
						alCat("Orphan valtbl entry without defining site: ", alStr(vn)),
					)
				} else {
					return e2
				}
			}()
			return xaAirVCheckValtblEntries(alTail(vnames), valtbl, seenDefs, fnName, e3)
		}
	}
}

// Checks block-argument arity and type compatibility along a CFG edge into a target block.
func xaAirVCheckEdgeArgs(argOps any, bparams any, idx any, bname any, blocks any, blkidx any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if ((argOps == nil) && (bparams == nil)) {
		return errs
	} else if ((argOps == nil) || (bparams == nil)) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			xaCat4(
				"Block-param arity mismatch on edge to block ",
				alStr(bname),
				xaCat3(" (got ", alStr(alWrap((idx + xaListLen(argOps)))), ", expected "),
				alCat(alStr(alWrap((idx + xaListLen(bparams)))), ")"),
			),
		)
	} else {
		aop := alHead(argOps)
		bp := alHead(bparams)
		pty := xaAirVParamType(bp)
		aty := xaAirVOpType(aop, valtbl)
		e1 := func() any {
			if ((aty == nil) ||
				(pty == nil) ||
				(!alTruthy(xaAirTypeValidP(pty))) ||
				alTruthy(xaAirTypeEqP(aty, pty))) {
				if ((aty == nil) && (!(alEq(xaAirVOpTag(aop), alSym("var"))))) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat4(
							"Invalid operand on edge to ",
							alStr(bname),
							alCat(" param ", alStr(xaAirVParamName(bp))),
							alCat(" for expected type ", formatSexp(pty)),
						),
					)
				} else {
					return errs
				}
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(
						"Block-param type mismatch on edge to ",
						alStr(bname),
						xaCat3(" param ", alStr(xaAirVParamName(bp)), ": expected "),
						xaCat3(formatSexp(pty), ", got ", formatSexp(aty)),
					),
				)
			}
		}()
		return xaAirVCheckEdgeArgs(
			alTail(argOps),
			alTail(bparams),
			alWrap((idx + 1)),
			bname,
			blocks,
			blkidx,
			valtbl,
			fnName,
			blkName,
			src,
			e1,
		)
	}
}

// Tests whether every parameter of a block has type val (required for omitted-arg catch handlers).
func xaAirVAllValParamsP(bparams any) any {
	if (bparams == nil) {
		return true
	} else if alEqual(xaAirVParamType(alHead(bparams)), "val") {
		return xaAirVAllValParamsP(alTail(bparams))
	} else {
		return nil
	}
}

// Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules.
func xaAirVCheckBlkref(bname any, argOps any, blocks any, blkidx any, valtbl any, fnName any, blkName any, src any, allowHandlerOmitP any, errs any) any {
	tid := xaSbGetVal(bname, blkidx)
	if (tid == nil) {
		return xaAirVPushErr(errs, fnName, blkName, src, alCat("Unknown target block ", alStr(bname)))
	} else {
		tblk := xaAirVBlkAt(blocks, tid)
		bparams := xaAirBlkParams(tblk)
		isHnd := xaAirVHasAttrP(xaAirBlkAttrs(tblk), "handler")
		if alTruthy(allowHandlerOmitP) {
			if (!alTruthy(isHnd)) {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("h.catch.enter target block must carry (attrs handler): ", alStr(bname)),
				)
			} else if ((argOps == nil) && alTruthy(xaAirVAllValParamsP(bparams))) {
				return errs
			} else {
				return xaAirVCheckEdgeArgs(
					argOps,
					bparams,
					0,
					bname,
					blocks,
					blkidx,
					valtbl,
					fnName,
					blkName,
					src,
					errs,
				)
			}
		} else {
			return xaAirVCheckEdgeArgs(
				argOps,
				bparams,
				0,
				bname,
				blocks,
				blkidx,
				valtbl,
				fnName,
				blkName,
				src,
				errs,
			)
		}
	}
}

// Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs).
func xaAirVCheckOpList(ops any, blocks any, blkidx any, valtbl any, dataMap any, fnName any, blkName any, src any, allowHandlerOmitP any, errs any) any {
	if (ops == nil) {
		return errs
	} else {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("var")) {
			vn := xaAirVOpArg1(op)
			if (!(alTruthy(xaSbHasP(vn, valtbl)))) {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Undefined variable ", alStr(vn))),
				)
			} else {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					errs,
				)
			}
		} else if alEq(tag, alSym("imm-type")) {
			ty := xaAirVOpArg1(op)
			if (xaAirTypeValidP(ty) == nil) {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Invalid imm-type ", formatSexp(ty))),
				)
			} else {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					errs,
				)
			}
		} else if alEq(tag, alSym("imm-fact")) {
			f := xaAirVOpArg1(op)
			if (xaAirFactValidP(f) == nil) {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Invalid imm-fact ", formatSexp(f))),
				)
			} else {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					errs,
				)
			}
		} else if alEq(tag, alSym("imm-data")) {
			lbl := alStr(xaAirVOpArg1(op))
			if (!(alTruthy(xaSbHasP(lbl, dataMap)))) {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Unknown data label ", lbl)),
				)
			} else {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					allowHandlerOmitP,
					errs,
				)
			}
		} else if alEq(tag, alSym("blk-ref")) {
			bname := xaAirVOpArg1(op)
			argOps := xaAirVOpArg2(op)
			e1 := xaAirVCheckBlkref(
				bname,
				argOps,
				blocks,
				blkidx,
				valtbl,
				fnName,
				blkName,
				src,
				allowHandlerOmitP,
				errs,
			)
			return xaAirVCheckOpList(
				xaAppendFast(argOps, alTail(ops)),
				blocks,
				blkidx,
				valtbl,
				dataMap,
				fnName,
				blkName,
				src,
				nil,
				e1,
			)
		} else if alEq(tag, alSym("sw-arm")) {
			bref := xaAirVOpArg2(op)
			if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
				bname := xaAirVOpArg1(bref)
				argOps := xaAirVOpArg2(bref)
				e1 := xaAirVCheckBlkref(bname, argOps, blocks, blkidx, valtbl, fnName, blkName, src, nil, errs)
				return xaAirVCheckOpList(
					xaAppendFast(argOps, alTail(ops)),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					nil,
					e1,
				)
			} else {
				return xaAirVCheckOpList(
					alTail(ops),
					blocks,
					blkidx,
					valtbl,
					dataMap,
					fnName,
					blkName,
					src,
					nil,
					xaAirVPushErr(errs, fnName, blkName, src, "Invalid sw-arm target (expected blk-ref)"),
				)
			}
		} else {
			return xaAirVCheckOpList(
				alTail(ops),
				blocks,
				blkidx,
				valtbl,
				dataMap,
				fnName,
				blkName,
				src,
				allowHandlerOmitP,
				errs,
			)
		}
	}
}

// Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact.
func xaAirVUniqueAllocOpP(opstr any) any {
	return (alEqual(opstr, "h.cons") ||
		alEqual(opstr, "h.vec.new") ||
		alEqual(opstr, "h.vec.set") ||
		alEqual(opstr, "h.vec.set.reuse") ||
		alEqual(opstr, "h.map.put") ||
		alEqual(opstr, "h.map.put.reuse") ||
		alEqual(opstr, "h.rev.reuse") ||
		alEqual(opstr, "h.str.cat") ||
		alEqual(opstr, "h.struct.new") ||
		alEqual(opstr, "h.clo.new") ||
		alEqual(opstr, "h.f64.box") ||
		alEqual(opstr, "l.alloc") ||
		alEqual(opstr, "l.alloc.fill") ||
		alEqual(opstr, "l.tag"))
}

// Fresh-allocating runtime calls (results never alias an input)
func xaAirVUniqueAllocRtP(cname any) any {
	return (alEqual(cname, "rt_b_map_put") ||
		alEqual(cname, "rt_b_vec_set") ||
		alEqual(cname, "rt_b_vec") ||
		alEqual(cname, "rt_b_vec_make") ||
		alEqual(cname, "rt_b_vecx_append") ||
		alEqual(cname, "rt_b_vecx_push") ||
		alEqual(cname, "rt_b_vecx_sub") ||
		alEqual(cname, "rt_b_vecx_take") ||
		alEqual(cname, "rt_b_vecx_drop") ||
		alEqual(cname, "rt_b_vecx_tail") ||
		alEqual(cname, "rt_b_list_to_vec") ||
		alEqual(cname, "rt_b_f64_vec_make") ||
		alEqual(cname, "rt_str_append2") ||
		alEqual(cname, "rt_b_string_append") ||
		alEqual(cname, "rt_f64_box"))
}

// In-place FBIP runtime calls: may only produce unique when marked consuming (reuse)
func xaAirVFbipRtP(cname any) any {
	return (alEqual(cname, "rt_fbip_map_put") ||
		alEqual(cname, "rt_fbip_vec_set") ||
		alEqual(cname, "rt_fbip_reverse"))
}

// Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse.
func xaAirVReuseAttrP(attrs any) any {
	rattr := xaAirVGetAttr(attrs, "reuse")
	return alOr(
		((!(rattr == nil)) && (!(alTail(rattr) == nil))),
		func() any {
			return alOr(xaAirVInListP("reuse", attrs), func() any { return xaAirVInListP(alSym("reuse"), attrs) })
		},
	)
}

// Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result.
func xaAirVUniqueAllocInstP(opstr any, args any, attrs any) any {
	return alOr(
		xaAirVUniqueAllocOpP(opstr),
		func() any {
			return alAnd(
				alEqual(opstr, "call.rt"),
				func() any {
					return func() any {
						cn := xaAirVCalleeName(args)
						return alAnd(
							stringp(cn),
							func() any {
								return alOr(
									xaAirVUniqueAllocRtP(cn),
									func() any {
										return alAnd(xaAirVFbipRtP(cn), func() any { return xaAirVReuseAttrP(attrs) })
									},
								)
							},
						)
					}()
				},
			)
		},
	)
}

// Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation.
func xaAirVUniqueDefOkP(e any, blocks any) any {
	defOp := alStr(nth(5, e))
	if alTruthy(xaAirVUniqueAllocOpP(defOp)) {
		return true
	} else if (alEqual(defOp, "call.rt") && (!(blocks == nil))) {
		b := nth(3, e)
		i := nth(4, e)
		if ((b >= 0) && (b < xaAirVNblks(blocks))) {
			insts := xaAirBlkInsts(xaAirVBlkAt(blocks, b))
			if ((i >= 0) && (i < xaAirVNinsts(insts))) {
				ins := xaAirVInstAt(insts, i)
				return xaAirVUniqueAllocInstP(defOp, xaAirInstArgs(ins), xaAirInstAttrs(ins))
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

// Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops.
func xaAirVCheckUniqueConstValtblBlks(vnames any, valtbl any, blocks any, fnName any, errs any) any {
	if (vnames == nil) {
		return errs
	} else {
		vn := alHead(vnames)
		e := xaAirVValEntry(vn, valtbl)
		if (e == nil) {
			return xaAirVCheckUniqueConstValtblBlks(alTail(vnames), valtbl, blocks, fnName, errs)
		} else {
			facts := nth(2, e)
			defOp := alStr(nth(5, e))
			if alTruthy(xaAirVHasFactP(facts, "unique")) {
				if (alEqual(defOp, "h.const") || alEqual(defOp, "imm-data") || alEqual(defOp, "h.refine")) {
					return xaAirVCheckUniqueConstValtblBlks(
						alTail(vnames),
						valtbl,
						blocks,
						fnName,
						xaAirVPushErr(
							errs,
							fnName,
							nil,
							nil,
							xaCat3("Illegal unique fact on ", defOp, alCat(" value ", alStr(vn))),
						),
					)
				} else if alEqual(defOp, "param") {
					if (nth(3, e) <= 0) {
						return xaAirVCheckUniqueConstValtblBlks(
							alTail(vnames),
							valtbl,
							blocks,
							fnName,
							xaAirVPushErr(errs, fnName, nil, nil, alCat("Illegal unique fact on param value ", alStr(vn))),
						)
					} else {
						return xaAirVCheckUniqueConstValtblBlks(alTail(vnames), valtbl, blocks, fnName, errs)
					}
				} else if (!(alTruthy(xaAirVUniqueDefOkP(e, blocks)))) {
					return xaAirVCheckUniqueConstValtblBlks(
						alTail(vnames),
						valtbl,
						blocks,
						fnName,
						xaAirVPushErr(
							errs,
							fnName,
							nil,
							nil,
							xaCat3("Illegal unique fact on non-allocating op ", defOp, alCat(" value ", alStr(vn))),
						),
					)
				} else {
					return xaAirVCheckUniqueConstValtblBlks(alTail(vnames), valtbl, blocks, fnName, errs)
				}
			} else {
				return xaAirVCheckUniqueConstValtblBlks(alTail(vnames), valtbl, blocks, fnName, errs)
			}
		}
	}
}

// Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup.
func xaAirVCheckUniqueConstValtbl(vnames any, valtbl any, fnName any, errs any) any {
	return xaAirVCheckUniqueConstValtblBlks(vnames, valtbl, nil, fnName, errs)
}

// Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking.
func xaAirVMemOpP(opstr any) any {
	return (alEqual(opstr, "l.load") ||
		alEqual(opstr, "l.load.imm") ||
		alEqual(opstr, "l.load.vol") ||
		alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.store.wb") ||
		alEqual(opstr, "v.load") ||
		alEqual(opstr, "v.store") ||
		alEqual(opstr, "l.load.acq") ||
		alEqual(opstr, "l.load.sc") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd"))
}

// Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type.
func xaAirVMemOperands(args any) any {
	if (args == nil) {
		return []any{nil, nil, nil, nil}
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) {
		return []any{
			xaAirVOpArg1(alHead(args)),
			func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }(),
			func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
			func() any { if pairp(alTail(alTail(alTail(args)))) { return nth(3, args) }; return nil }(),
		}
	} else {
		return []any{
			nil,
			alHead(args),
			func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }(),
			func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
		}
	}
}

// Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
// refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
// disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
// reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
// contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
// no layout is known.
func xaAirVOffsetWindow(bname any, valtbl any, blocks any) any {
	kf := xaAirVChainGetFactLoop(bname, "kind", valtbl, blocks, map[any]any{}, 0)
	if (kf == nil) {
		return nil
	} else {
		kname := alTail(kf)
		kinfo := xaAirKindInfo(kname)
		if (kinfo == nil) {
			return nil
		} else {
			tf := xaAirVChainGetFactLoop(bname, "tag", valtbl, blocks, map[any]any{}, 0)
			tg := func() any { if (tf == nil) { return nil }; return alTail(tf) }()
			if ((!numberp(tg)) || (tg == nth(1, kinfo))) {
				return []any{kname, nth(1, kinfo), nth(2, kinfo), nth(3, kinfo), nth(4, kinfo)}
			} else if ((tg >= 1) && (tg <= 6)) {
				return []any{alCat(kname, alCat(" refined to tag ", alStr(tg))), tg, (0 - tg), (0 - tg), nil}
			} else {
				return []any{alCat(kname, alCat(" refined to non-pointer tag ", alStr(tg))), tg, 0, -8, nil}
			}
		}
	}
}

// Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width.
func xaAirVCheckConstOffset(opstr any, args any, valtbl any, blocks any, fnName any, blkName any, src any, errs any) any {
	if (xaAirVMemOpP(opstr) == nil) {
		return errs
	} else {
		mops := xaAirVMemOperands(args)
		mty := nth(0, mops)
		baseOp := nth(1, mops)
		offOp := nth(2, mops)
		if (alEq(xaAirVOpTag(baseOp), alSym("var")) && alEq(xaAirVOpTag(offOp), alSym("imm-i"))) {
			bname := xaAirVOpArg1(baseOp)
			bty := xaAirVValType(bname, valtbl)
			off := xaAirVOpArg1(offOp)
			win := xaAirVOffsetWindow(bname, valtbl, blocks)
			if (win == nil) {
				return errs
			} else {
				kname := nth(0, win)
				tag := nth(1, win)
				minOff := nth(2, win)
				maxOff := nth(3, win)
				varP := nth(4, win)
				tb := func() any { if (mty == nil) { return 8 }; return xaAirTypeBytes(mty) }()
				w := func() any { if (tb > 0) { return tb }; return 8 }()
				lo := func() any { if alTruthy(xaAirVTypeIsP(bty, "ptr")) { return (minOff + tag) }; return minOff }()
				hiEnd := func() any { if alTruthy(xaAirVTypeIsP(bty, "ptr")) { return ((maxOff + tag) + 8) }; return (maxOff + 8) }()
				if ((off < lo) || ((varP == nil) && ((off + w) > hiEnd))) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat5(
							"Constant offset ",
							alStr(off),
							" (width ",
							alStr(w),
							xaCat5(
								") out of bounds for kind ",
								alStr(kname),
								" [",
								alStr(lo),
								alCat("..", alCat(alStr((hiEnd - w)), "]")),
							),
						),
					)
				} else {
					return errs
				}
			}
		} else {
			return errs
		}
	}
}

// Extracts the thread-context slot name string from a symbol, string, or kind immediate operand.
func xaAirVTcSlotName(slotOp any) any {
	stag := xaAirVOpTag(slotOp)
	if (alEq(stag, alSym("imm-sym")) || alEq(stag, alSym("imm-str")) || alEq(stag, alSym("imm-kind"))) {
		return alStr(xaAirVOpArg1(slotOp))
	} else if (stringp(slotOp) || symbolp(slotOp)) {
		return alStr(slotOp)
	} else {
		return nil
	}
}

// Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index).
func xaAirVCheckTcIdx(idxOp any, opstr any, sname any, qwords any, privP any, valtbl any, fnName any, blkName any, src any, errs any) any {
	ity := xaAirVOpType(idxOp, valtbl)
	e0 := func() any { if alTruthy(xaAirVTypeIsP(ity, "i64")) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " index must have type i64")) }()
	if (qwords == 1) {
		return xaAirVPushErr(
			e0,
			fnName,
			blkName,
			src,
			alCat(opstr, alCat(" indexed form not allowed on scalar slot ", sname)),
		)
	} else if alEq(xaAirVOpTag(idxOp), alSym("imm-i")) {
		k := xaAirVOpArg1(idxOp)
		if ((k < 0) || (k >= qwords)) {
			return xaAirVPushErr(
				e0,
				fnName,
				blkName,
				src,
				xaCat4(opstr, " index out of bounds for TC slot ", sname, alCat(": ", alStr(k))),
			)
		} else {
			return e0
		}
	} else if (privP == nil) {
		return xaAirVPushErr(
			e0,
			fnName,
			blkName,
			src,
			alCat(opstr, " dynamic TC index requires privileged module"),
		)
	} else {
		return e0
	}
}

// Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads).
func xaAirVPtrMemLoadOpP(opstr any) any {
	return (alEqual(opstr, "l.load") ||
		alEqual(opstr, "l.load.imm") ||
		alEqual(opstr, "l.load.vol") ||
		alEqual(opstr, "l.load.acq") ||
		alEqual(opstr, "l.load.sc") ||
		alEqual(opstr, "l.loadx") ||
		alEqual(opstr, "l.tc.load") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd"))
}

// Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores).
func xaAirVPtrMemStoreOpP(opstr any) any {
	return (alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.storex") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.tc.store") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd"))
}

// Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty.
func xaAirVLastArg(args any) any {
	if (!pairp(args)) {
		return nil
	} else if (alTail(args) == nil) {
		return alHead(args)
	} else {
		return xaAirVLastArg(alTail(args))
	}
}

// True when any instruction destination is declared with type `ptr`.
func xaAirVAnyPtrDstP(dsts any) any {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xaAirVTypeIsP(xaAirVDstType(alHead(dsts)), "ptr")) {
		return true
	} else {
		return xaAirVAnyPtrDstP(alTail(dsts))
	}
}

// Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
// outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
func xaAirVCheckPtrMem(opstr any, args any, dsts any, valtbl any, privP any, fnName any, blkName any, src any, errs any) any {
	if (alTruthy(privP) ||
		(!(alTruthy(xaAirVPtrMemLoadOpP(opstr)) || alTruthy(xaAirVPtrMemStoreOpP(opstr))))) {
		return errs
	} else {
		mty := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		ldPtr := alAnd(xaAirVPtrMemLoadOpP(opstr), func() any { return xaAirVAnyPtrDstP(dsts) })
		stPtr := alAnd(
			xaAirVPtrMemStoreOpP(opstr),
			func() any {
				return xaAirVTypeIsP(xaAirVOpType(xaAirVLastArg(args), valtbl), "ptr")
			},
		)
		if (alTruthy(xaAirVTypeIsP(mty, "ptr")) || alTruthy(ldPtr) || alTruthy(stPtr)) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				alCat(opstr, " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)"),
			)
		} else {
			return errs
		}
	}
}

// Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
// Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
func xaAirVCheckTcOp(opstr any, args any, dsts any, valtbl any, privP any, fnName any, blkName any, src any, errs any) any {
	if (!(alEqual(opstr, "l.tc.load") || alEqual(opstr, "l.tc.store"))) {
		return errs
	} else {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		slotOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		sname := xaAirVTcSlotName(slotOp)
		sinfo := func() any { if (sname == nil) { return nil }; return xaAirTcSlotInfo(sname) }()
		if (sinfo == nil) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				alCat("Unknown or invalid TC slot in ", alCat(opstr, alCat(": ", formatSexp(slotOp)))),
			)
		} else {
			scannedP := nth(1, sinfo)
			qwords := xaAirTcSlotQwords(sname)
			nrem := xaListLen(rem)
			readSandboxP := alAnd(
				alEqual(sname, "sandbox"),
				func() any {
					return alAnd(
						alEqual(opstr, "l.tc.load"),
						func() any {
							return alAnd(
								(nrem == 1),
								func() any {
									return alAnd(pairp(dsts), func() any { return xaAirVTypeIsP(xaAirVDstType(alHead(dsts)), "i64") })
								},
							)
						},
					)
				},
			)
			ep := func() any {
				if ((privP == nil) && (xaAirTcSlotPublicP(sname) == nil) && (readSandboxP == nil)) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						alCat("l.tc.load/store on privileged TC slot requires privileged module: ", sname),
					)
				} else {
					return errs
				}
			}()
			if alEqual(opstr, "l.tc.load") {
				e1 := func() any { if alEqual(xaListLen(dsts), 1) { return ep }; return xaAirVPushErr(ep, fnName, blkName, src, "l.tc.load must have 1 dst") }()
				e2 := func() any {
					if pairp(dsts) {
						dty := xaAirVDstType(alHead(dsts))
						ea := func() any { if ((!(alTruthy(xaAirVTypeIsP(dty, "ptr")))) && ((mty == nil) || alTruthy(xaAirTypeEqP(dty, mty)))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.tc.load dst type mismatches imm-type") }()
						if (alTruthy(scannedP) && (xaAirVTypeIsP(dty, "val") == nil)) {
							return xaAirVPushErr(
								ea,
								fnName,
								blkName,
								src,
								alCat("GC-scanned TC slot ", alCat(sname, " requires val dst")),
							)
						} else {
							return ea
						}
					} else {
						return e1
					}
				}()
				if (nrem == 1) {
					return e2
				} else if (nrem == 2) {
					return xaAirVCheckTcIdx(nth(1, rem), opstr, sname, qwords, privP, valtbl, fnName, blkName, src, e2)
				} else {
					return xaAirVPushErr(e2, fnName, blkName, src, "Malformed l.tc.load operands")
				}
			} else {
				e0 := func() any { if (dsts == nil) { return ep }; return xaAirVPushErr(ep, fnName, blkName, src, "l.tc.store cannot have dsts") }()
				if (nrem == 2) {
					valOp := nth(1, rem)
					vty := xaAirVOpType(valOp, valtbl)
					e1 := func() any {
						if ((!(vty == nil)) &&
							(!(alTruthy(xaAirVTypeIsP(vty, "ptr")))) &&
							((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) {
							return e0
						} else {
							return xaAirVPushErr(e0, fnName, blkName, src, "l.tc.store value type mismatches imm-type")
						}
					}()
					if (alTruthy(scannedP) && ((vty == nil) || (xaAirVTypeIsP(vty, "val") == nil))) {
						return xaAirVPushErr(
							e1,
							fnName,
							blkName,
							src,
							xaCat4("Cannot store non-val type ", formatSexp(vty), " into GC-scanned TC slot ", sname),
						)
					} else {
						return e1
					}
				} else if (nrem == 3) {
					idxOp := nth(1, rem)
					valOp := nth(2, rem)
					vty := xaAirVOpType(valOp, valtbl)
					e1 := xaAirVCheckTcIdx(idxOp, opstr, sname, qwords, privP, valtbl, fnName, blkName, src, e0)
					e2 := func() any {
						if ((!(vty == nil)) &&
							(!(alTruthy(xaAirVTypeIsP(vty, "ptr")))) &&
							((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) {
							return e1
						} else {
							return xaAirVPushErr(e1, fnName, blkName, src, "l.tc.store value type mismatches imm-type")
						}
					}()
					if (alTruthy(scannedP) && ((vty == nil) || (xaAirVTypeIsP(vty, "val") == nil))) {
						return xaAirVPushErr(
							e2,
							fnName,
							blkName,
							src,
							xaCat4("Cannot store non-val type ", formatSexp(vty), " into GC-scanned TC slot ", sname),
						)
					} else {
						return e2
					}
				} else {
					return xaAirVPushErr(e0, fnName, blkName, src, "Malformed l.tc.store operands")
				}
			}
		}
	}
}

// Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op.
func xaAirVAtomicOrdBadP(opstr any, ostr any) any {
	if alTruthy(xaAirIoOrdP(ostr)) {
		return (!(alEqual(opstr, "l.fence")))
	} else if alEqual(opstr, "l.load.acq") {
		return (alEqual(ostr, "rel") ||
			alEqual(ostr, "release") ||
			alEqual(ostr, "acqrel") ||
			alEqual(ostr, "acq_rel") ||
			alEqual(ostr, "rlx") ||
			alEqual(ostr, "relaxed"))
	} else if alEqual(opstr, "l.load.sc") {
		return (alEqual(ostr, "rel") ||
			alEqual(ostr, "release") ||
			alEqual(ostr, "acqrel") ||
			alEqual(ostr, "acq_rel") ||
			alEqual(ostr, "acq") ||
			alEqual(ostr, "acquire") ||
			alEqual(ostr, "rlx") ||
			alEqual(ostr, "relaxed"))
	} else if alEqual(opstr, "l.store.rel") {
		return (alEqual(ostr, "acq") ||
			alEqual(ostr, "acquire") ||
			alEqual(ostr, "acqrel") ||
			alEqual(ostr, "acq_rel") ||
			alEqual(ostr, "rlx") ||
			alEqual(ostr, "relaxed"))
	} else if alEqual(opstr, "l.store.sc") {
		return (alEqual(ostr, "acq") ||
			alEqual(ostr, "acquire") ||
			alEqual(ostr, "acqrel") ||
			alEqual(ostr, "acq_rel") ||
			alEqual(ostr, "rel") ||
			alEqual(ostr, "release") ||
			alEqual(ostr, "rlx") ||
			alEqual(ostr, "relaxed"))
	} else if alEqual(opstr, "l.fence") {
		return (alEqual(ostr, "rlx") || alEqual(ostr, "relaxed"))
	} else {
		return nil
	}
}

// Extracts the byte-offset operand from an atomic memory instruction's remaining arguments.
func xaAirVAtomicOffOp(opstr any, rem any) any {
	n := xaListLen(rem)
	if (alEqual(opstr, "l.load.acq") || alEqual(opstr, "l.load.sc")) {
		if (n >= 2) {
			return nth(1, rem)
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd")) {
		if (n >= 3) {
			return nth(1, rem)
		} else {
			return nil
		}
	} else if alEqual(opstr, "l.cas") {
		if (n >= 4) {
			return nth(1, rem)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause.
func xaAirVAtomicNeedsOrdP(opstr any) any {
	return (alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd") ||
		alEqual(opstr, "l.fence"))
}

// Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain.
func xaAirVValTagNum(bname any, valtbl any, blocks any) any {
	th := xaAirVChainGetFactLoop(bname, "tag", valtbl, blocks, map[any]any{}, 0)
	if (!(th == nil)) {
		return alTail(th)
	} else {
		kh := xaAirVChainGetFactLoop(bname, "kind", valtbl, blocks, map[any]any{}, 0)
		if (kh == nil) {
			return nil
		} else {
			ki := xaAirKindInfo(alTail(kh))
			if (ki == nil) {
				return nil
			} else {
				return nth(1, ki)
			}
		}
	}
}

// Resolves the order attribute or the legacy positional fence operand, returning an attribute pair.
func xaAirVExplicitOrd(opstr any, args any, attrs any) any {
	oa1 := xaAirVGetAttr(attrs, "ord")
	oa2 := func() any { if (oa1 == nil) { return xaAirVGetAttr(attrs, "ordering") }; return oa1 }()
	if ((oa2 == nil) &&
		alEqual(opstr, "l.fence") &&
		pairp(args) &&
		(alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) ||
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-str")))) {
		return alCons(true, xaAirVOpArg1(alHead(args)))
	} else {
		return oa2
	}
}

// Returns the hardware I/O fence order for both canonical attributes and positional spelling.
func xaAirVIoFenceOrd(args any, attrs any) any {
	oa := xaAirVExplicitOrd("l.fence", args, attrs)
	ord := func() any { if (oa == nil) { return nil }; return alStr(alTail(oa)) }()
	if alTruthy(xaAirIoOrdP(ord)) {
		return ord
	} else {
		return nil
	}
}

// Count both spellings so extra ordering clauses cannot be silently ignored.
func xaAirVOrdAttrCount(attrs any) any {
	return alWrap((xaAirVCountTag(attrs, "ord", 0) + xaAirVCountTag(attrs, "ordering", 0)))
}

// Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers).
func xaAirVCheckAtomic(opstr any, flags any, args any, attrs any, valtbl any, blocks any, fnName any, blkName any, src any, errs any) any {
	if ((flags & 8) == 0) {
		if (pairp(attrs) && (xaAirVOrdAttrCount(attrs) > 0)) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				"Ordering attributes are only valid on atomic ops and l.fence",
			)
		} else {
			return errs
		}
	} else {
		ordCnt := xaAirVOrdAttrCount(attrs)
		e0 := func() any {
			if (ordCnt > 1) {
				return xaAirVPushErr(errs, fnName, blkName, src, alCat("Duplicate ord attribute on atomic op ", opstr))
			} else if (alEqual(opstr, "l.fence") && pairp(args) && (ordCnt > 0)) {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					"l.fence cannot mix a positional ordering and an ordering attribute",
				)
			} else {
				return errs
			}
		}()
		oa := xaAirVExplicitOrd(opstr, args, attrs)
		e1 := func() any {
			if (oa == nil) {
				if alTruthy(xaAirVAtomicNeedsOrdP(opstr)) {
					return xaAirVPushErr(
						e0,
						fnName,
						blkName,
						src,
						alCat("Atomic op ", alCat(opstr, " requires explicit ordering (ord ...)")),
					)
				} else {
					return e0
				}
			} else {
				ord := alTail(oa)
				if (xaAirOrdValidP(ord) == nil) {
					return xaAirVPushErr(e0, fnName, blkName, src, alCat("Invalid atomic ordering ", formatSexp(ord)))
				} else if alTruthy(xaAirVAtomicOrdBadP(opstr, alStr(ord))) {
					return xaAirVPushErr(
						e0,
						fnName,
						blkName,
						src,
						xaCat4("Illegal ordering ", alStr(ord), " for atomic op ", opstr),
					)
				} else {
					return e0
				}
			}
		}()
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		tb := func() any { if (mty == nil) { return 8 }; return xaAirTypeBytes(mty) }()
		align := func() any { if (tb > 0) { return tb }; return 8 }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		baseOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		offOp := xaAirVAtomicOffOp(opstr, rem)
		if (alEq(xaAirVOpTag(baseOp), alSym("var")) && alEq(xaAirVOpTag(offOp), alSym("imm-i"))) {
			bname := xaAirVOpArg1(baseOp)
			bty := xaAirVValType(bname, valtbl)
			off := xaAirVOpArg1(offOp)
			if alTruthy(xaAirVTypeIsP(bty, "ptr")) {
				if (!(alMod(off, align) == 0)) {
					return xaAirVPushErr(
						e1,
						fnName,
						blkName,
						src,
						xaCat5(
							"Misaligned atomic offset ",
							alStr(off),
							" (align ",
							alStr(align),
							alCat(") on ptr in ", opstr),
						),
					)
				} else {
					return e1
				}
			} else if alTruthy(xaAirVTypeIsP(bty, "val")) {
				tg := xaAirVValTagNum(bname, valtbl, blocks)
				if (tg == nil) {
					return xaAirVPushErr(
						e1,
						fnName,
						blkName,
						src,
						alCat("Atomic op on val base without known tag/kind in ", opstr),
					)
				} else if (!(alMod((off + tg), align) == 0)) {
					return xaAirVPushErr(
						e1,
						fnName,
						blkName,
						src,
						xaCat5(
							"Misaligned atomic offset ",
							alStr(off),
							" (tag ",
							alStr(tg),
							alCat(", align ", alCat(alStr(align), alCat(") on val in ", opstr))),
						),
					)
				} else {
					return e1
				}
			} else {
				return e1
			}
		} else {
			return e1
		}
	}
}

// Verifies that every operand in a list has the exact expected AIR type.
func xaAirVCheckAllArgsType(args any, expected any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (args == nil) {
		return errs
	} else {
		aty := xaAirVOpType(alHead(args), valtbl)
		if ((!(aty == nil)) && alTruthy(xaAirTypeEqP(aty, expected))) {
			return xaAirVCheckAllArgsType(alTail(args), expected, valtbl, fnName, blkName, src, opstr, errs)
		} else {
			return xaAirVCheckAllArgsType(
				alTail(args),
				expected,
				valtbl,
				fnName,
				blkName,
				src,
				opstr,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat5(opstr, " expects arg of type ", formatSexp(expected), ", got ", formatSexp(aty)),
				),
			)
		}
	}
}

// Verifies that every operand in a list has an unboxed raw integer type (i8..i64).
func xaAirVCheckAllArgsRawInt(args any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (args == nil) {
		return errs
	} else {
		aty := xaAirVOpType(alHead(args), valtbl)
		if ((!(aty == nil)) && alTruthy(xaAirVRawIntTypeP(aty))) {
			return xaAirVCheckAllArgsRawInt(alTail(args), valtbl, fnName, blkName, src, opstr, errs)
		} else {
			return xaAirVCheckAllArgsRawInt(
				alTail(args),
				valtbl,
				fnName,
				blkName,
				src,
				opstr,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " expects raw integer arg, got ", formatSexp(aty), ""),
				),
			)
		}
	}
}

// Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons.
func xaAirVCheckAllArgsIntOrPtr(args any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (args == nil) {
		return errs
	} else {
		aty := xaAirVOpType(alHead(args), valtbl)
		if ((!(aty == nil)) && (alTruthy(xaAirVRawIntTypeP(aty)) || alTruthy(xaAirVTypeIsP(aty, "ptr")))) {
			return xaAirVCheckAllArgsIntOrPtr(alTail(args), valtbl, fnName, blkName, src, opstr, errs)
		} else {
			return xaAirVCheckAllArgsIntOrPtr(
				alTail(args),
				valtbl,
				fnName,
				blkName,
				src,
				opstr,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " expects raw integer or ptr arg, got ", formatSexp(aty), ""),
				),
			)
		}
	}
}

// Checks direct call argument count and types against the callee function's declared parameters.
func xaAirVCheckCallSigArgs(cargs any, fparams any, idx any, cname any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if ((cargs == nil) && (fparams == nil)) {
		return errs
	} else if ((cargs == nil) || (fparams == nil)) {
		return xaAirVPushErr(errs, fnName, blkName, src, xaCat4(opstr, " to ", cname, " arity mismatch"))
	} else {
		aty := xaAirVOpType(alHead(cargs), valtbl)
		pty := xaAirVParamType(alHead(fparams))
		e1 := func() any {
			if ((!(aty == nil)) && (!(pty == nil)) && alTruthy(xaAirTypeEqP(aty, pty))) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat5(
						opstr,
						" to ",
						cname,
						" arg #",
						xaCat3(alStr(idx), " type mismatch: expected ", formatSexp(pty)),
					),
				)
			}
		}()
		return xaAirVCheckCallSigArgs(
			alTail(cargs),
			alTail(fparams),
			alWrap((idx + 1)),
			cname,
			valtbl,
			fnName,
			blkName,
			src,
			opstr,
			e1,
		)
	}
}

// Checks direct call destination count and types against the callee function's declared return types.
func xaAirVCheckCallSigRets(dsts any, frets any, idx any, cname any, fnName any, blkName any, src any, opstr any, errs any) any {
	if ((dsts == nil) && (frets == nil)) {
		return errs
	} else if ((dsts == nil) || (frets == nil)) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			xaCat4(opstr, " to ", cname, " return arity mismatch"),
		)
	} else {
		dty := xaAirVDstType(alHead(dsts))
		rty := alHead(frets)
		e1 := func() any {
			if ((!(dty == nil)) && (!(rty == nil)) && alTruthy(xaAirTypeEqP(dty, rty))) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat5(
						opstr,
						" to ",
						cname,
						" ret #",
						xaCat3(alStr(idx), " type mismatch: expected ", formatSexp(rty)),
					),
				)
			}
		}()
		return xaAirVCheckCallSigRets(
			alTail(dsts),
			alTail(frets),
			alWrap((idx + 1)),
			cname,
			fnName,
			blkName,
			src,
			opstr,
			e1,
		)
	}
}

// Verifies that a tail-callee's return type list matches the enclosing caller's return signature.
func xaAirVCheckTypeListsMatch(t1 any, t2 any, idx any, cname any, fnName any, blkName any, src any, opstr any, errs any) any {
	if ((t1 == nil) && (t2 == nil)) {
		return errs
	} else if ((t1 == nil) || (t2 == nil)) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			xaCat4(opstr, " to ", cname, " return arity does not match caller"),
		)
	} else {
		e1 := func() any {
			if alTruthy(xaAirTypeEqP(alHead(t1), alHead(t2))) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat5(opstr, " to ", cname, " ret #", alCat(alStr(idx), " does not match caller return type")),
				)
			}
		}()
		return xaAirVCheckTypeListsMatch(
			alTail(t1),
			alTail(t2),
			alWrap((idx + 1)),
			cname,
			fnName,
			blkName,
			src,
			opstr,
			e1,
		)
	}
}

// Verifies that syscall arguments passed to l.sys are all i64 or ptr.
func xaAirVCheckAllArgsI64OrPtr(args any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (args == nil) {
		return errs
	} else {
		aty := xaAirVOpType(alHead(args), valtbl)
		if ((!(aty == nil)) &&
			(alTruthy(xaAirVTypeIsP(aty, "i64")) || alTruthy(xaAirVTypeIsP(aty, "ptr")))) {
			return xaAirVCheckAllArgsI64OrPtr(alTail(args), valtbl, fnName, blkName, src, opstr, errs)
		} else {
			return xaAirVCheckAllArgsI64OrPtr(
				alTail(args),
				valtbl,
				fnName,
				blkName,
				src,
				opstr,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " expects i64 or ptr arg, got ", formatSexp(aty), ""),
				),
			)
		}
	}
}

// Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions.
func xaAirVKnownSysP(sname any) any {
	return (alEqual(sname, "read") ||
		alEqual(sname, "write") ||
		alEqual(sname, "open") ||
		alEqual(sname, "close") ||
		alEqual(sname, "stat") ||
		alEqual(sname, "fstat") ||
		alEqual(sname, "lstat") ||
		alEqual(sname, "poll") ||
		alEqual(sname, "lseek") ||
		alEqual(sname, "mmap") ||
		alEqual(sname, "mprotect") ||
		alEqual(sname, "munmap") ||
		alEqual(sname, "madvise") ||
		alEqual(sname, "mlock") ||
		alEqual(sname, "brk") ||
		alEqual(sname, "rt_sigaction") ||
		alEqual(sname, "ioctl") ||
		alEqual(sname, "pread64") ||
		alEqual(sname, "pwrite64") ||
		alEqual(sname, "pipe") ||
		alEqual(sname, "sched_yield") ||
		alEqual(sname, "dup") ||
		alEqual(sname, "dup2") ||
		alEqual(sname, "nanosleep") ||
		alEqual(sname, "getpid") ||
		alEqual(sname, "socket") ||
		alEqual(sname, "connect") ||
		alEqual(sname, "accept") ||
		alEqual(sname, "sendto") ||
		alEqual(sname, "recvfrom") ||
		alEqual(sname, "shutdown") ||
		alEqual(sname, "bind") ||
		alEqual(sname, "listen") ||
		alEqual(sname, "setsockopt") ||
		alEqual(sname, "getsockopt") ||
		alEqual(sname, "clone") ||
		alEqual(sname, "fork") ||
		alEqual(sname, "execve") ||
		alEqual(sname, "exit") ||
		alEqual(sname, "wait4") ||
		alEqual(sname, "waitid") ||
		alEqual(sname, "kill") ||
		alEqual(sname, "setpgid") ||
		alEqual(sname, "fcntl") ||
		alEqual(sname, "flock") ||
		alEqual(sname, "fsync") ||
		alEqual(sname, "fdatasync") ||
		alEqual(sname, "ftruncate") ||
		alEqual(sname, "fallocate") ||
		alEqual(sname, "getcwd") ||
		alEqual(sname, "chdir") ||
		alEqual(sname, "rename") ||
		alEqual(sname, "mkdir") ||
		alEqual(sname, "rmdir") ||
		alEqual(sname, "unlink") ||
		alEqual(sname, "readlink") ||
		alEqual(sname, "chmod") ||
		alEqual(sname, "umask") ||
		alEqual(sname, "getrlimit") ||
		alEqual(sname, "getuid") ||
		alEqual(sname, "getgid") ||
		alEqual(sname, "geteuid") ||
		alEqual(sname, "getegid") ||
		alEqual(sname, "getppid") ||
		alEqual(sname, "arch_prctl") ||
		alEqual(sname, "gettid") ||
		alEqual(sname, "futex") ||
		alEqual(sname, "getdents64") ||
		alEqual(sname, "clock_gettime") ||
		alEqual(sname, "exit_group") ||
		alEqual(sname, "openat") ||
		alEqual(sname, "mkdirat") ||
		alEqual(sname, "newfstatat") ||
		alEqual(sname, "unlinkat") ||
		alEqual(sname, "readlinkat") ||
		alEqual(sname, "renameat") ||
		alEqual(sname, "fchmodat") ||
		alEqual(sname, "ppoll") ||
		alEqual(sname, "dup3") ||
		alEqual(sname, "pipe2") ||
		alEqual(sname, "renameat2") ||
		alEqual(sname, "getrandom") ||
		alEqual(sname, "statx") ||
		alEqual(sname, "prctl") ||
		alEqual(sname, "accept4") ||
		alEqual(sname, "prlimit64") ||
		alEqual(sname, "seccomp") ||
		alEqual(sname, "close_range") ||
		alEqual(sname, "fchmod") ||
		alEqual(sname, "io_uring_setup") ||
		alEqual(sname, "io_uring_enter"))
}

// Checks whether an operand refers to static imm-data or an immutable SSA value.
func xaAirVOpImmutableP(op any, valtbl any, blocks any) any {
	return alOr(
		alEq(xaAirVOpTag(op), alSym("imm-data")),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(op), alSym("var")),
				func() any {
					return xaAirVValImmutableP(xaAirVOpArg1(op), valtbl, blocks)
				},
			)
		},
	)
}

// Selects the memory typing checker for loads, stores, and barriered stores.
func xaAirVTypingMemOpP(opstr any) bool {
	return (alEqual(opstr, "l.load") ||
		alEqual(opstr, "l.load.imm") ||
		alEqual(opstr, "l.load.vol") ||
		alEqual(opstr, "l.load.acq") ||
		alEqual(opstr, "l.load.sc") ||
		alEqual(opstr, "l.loadx") ||
		alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.storex") ||
		alEqual(opstr, "l.store.wb"))
}

// Memory loads, stores, and write-barrier stores.
func xaAirVCheckInstTypingMem(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if (alEqual(opstr, "l.load") ||
		alEqual(opstr, "l.load.imm") ||
		alEqual(opstr, "l.load.vol") ||
		alEqual(opstr, "l.load.acq") ||
		alEqual(opstr, "l.load.sc")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		baseOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		offOp := func() any { if (pairp(rem) && pairp(alTail(rem))) { return nth(1, rem) }; return nil }()
		bty := xaAirVOpType(baseOp, valtbl)
		oty := xaAirVOpType(offOp, valtbl)
		e1 := func() any { if (ndsts == 1) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " requires 1 dst")) }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " dst type mismatches imm-type")) }()
		e3 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e2
			} else {
				return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " base must be val or ptr"))
			}
		}()
		e4 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e3 }; return xaAirVPushErr(e3, fnName, blkName, src, alCat(opstr, " offset must be i64")) }()
		if alEqual(opstr, "l.load.imm") {
			if (alEq(xaAirVOpTag(baseOp), alSym("var")) &&
				alTruthy(xaAirVValImmutableP(xaAirVOpArg1(baseOp), valtbl, blocks))) {
				return e4
			} else if alEq(xaAirVOpTag(baseOp), alSym("imm-data")) {
				return e4
			} else {
				return xaAirVPushErr(e4, fnName, blkName, src, "l.load.imm requires immutable or constant base")
			}
		} else {
			return e4
		}
	} else if alEqual(opstr, "l.loadx") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(alHead(rem), valtbl) }; return nil }()
		ity := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 1) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.loadx requires 1 dst") }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.loadx dst type mismatches imm-type") }()
		e3 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e2
			} else {
				return xaAirVPushErr(e2, fnName, blkName, src, "l.loadx base must be val or ptr")
			}
		}()
		return xaAirVCheckIdxTail(
			rem,
			nil,
			valtbl,
			fnName,
			blkName,
			src,
			"l.loadx",
			func() any { if ((!(ity == nil)) && alTruthy(xaAirVTypeIsP(ity, "i64"))) { return e3 }; return xaAirVPushErr(e3, fnName, blkName, src, "l.loadx index must be i64") }(),
		)
	} else if (alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bop := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(bop, valtbl) }; return nil }()
		oty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		vop := func() any { if (pairp(rem) && pairp(alTail(alTail(rem)))) { return nth(2, rem) }; return nil }()
		vty := xaAirVOpType(vop, valtbl)
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " cannot have dsts")) }()
		e2 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " base must be val or ptr"))
			}
		}()
		e3 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " offset must be i64")) }()
		e4 := xaAirVCheckMutBase(
			bop,
			privP,
			fnName,
			blkName,
			src,
			opstr,
			func() any { if ((!(vty == nil)) && ((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) { return e3 }; return xaAirVPushErr(e3, fnName, blkName, src, alCat(opstr, " stored value mismatches imm-type")) }(),
		)
		if (alTruthy(xaAirVTypeIsP(mty, "val")) && (!(alTruthy(xaAirVOpIsValP(vop, valtbl, dataMap))))) {
			return xaAirVPushErr(e4, fnName, blkName, src, alCat(opstr, " val store requires tagged val operand"))
		} else {
			return e4
		}
	} else if alEqual(opstr, "l.storex") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bop := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(bop, valtbl) }; return nil }()
		ity := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		vop := func() any { if pairp(rem) { return alHead(reverse(rem)) }; return nil }()
		vty := xaAirVOpType(vop, valtbl)
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.storex cannot have dsts") }()
		e2 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, "l.storex base must be val or ptr")
			}
		}()
		e3 := xaAirVCheckIdxTail(
			rem,
			true,
			valtbl,
			fnName,
			blkName,
			src,
			"l.storex",
			func() any { if ((!(ity == nil)) && alTruthy(xaAirVTypeIsP(ity, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, "l.storex index must be i64") }(),
		)
		e4 := xaAirVCheckMutBase(
			bop,
			privP,
			fnName,
			blkName,
			src,
			"l.storex",
			func() any { if ((!(vty == nil)) && ((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) { return e3 }; return xaAirVPushErr(e3, fnName, blkName, src, "l.storex stored value mismatches imm-type") }(),
		)
		if (alTruthy(xaAirVTypeIsP(mty, "val")) && (!(alTruthy(xaAirVOpIsValP(vop, valtbl, dataMap))))) {
			return xaAirVPushErr(e4, fnName, blkName, src, "l.storex val store requires tagged val operand")
		} else {
			return e4
		}
	} else if alEqual(opstr, "l.store.wb") {
		mops := xaAirVMemOperands(args)
		mty := nth(0, mops)
		baseOp := nth(1, mops)
		offOp := nth(2, mops)
		valOp := nth(3, mops)
		bty := xaAirVOpType(baseOp, valtbl)
		oty := xaAirVOpType(offOp, valtbl)
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.store.wb cannot have dsts") }()
		e2 := func() any { if ((mty == nil) || alTruthy(xaAirVTypeIsP(mty, "val"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.store.wb imm-type must be val") }()
		e3 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e2
			} else {
				return xaAirVPushErr(e2, fnName, blkName, src, "l.store.wb base must be val or ptr")
			}
		}()
		e4 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e3 }; return xaAirVPushErr(e3, fnName, blkName, src, "l.store.wb offset must be i64") }()
		e5 := func() any { if alTruthy(xaAirVOpIsValP(valOp, valtbl, dataMap)) { return e4 }; return xaAirVPushErr(e4, fnName, blkName, src, "l.store.wb value must have tagged val type") }()
		if (alEq(xaAirVOpTag(baseOp), alSym("imm-data")) ||
			(alEq(xaAirVOpTag(baseOp), alSym("var")) &&
				alTruthy(xaAirVValImmutableP(xaAirVOpArg1(baseOp), valtbl, blocks)))) {
			return xaAirVPushErr(e5, fnName, blkName, src, "l.store.wb illegal on immutable or constant base")
		} else {
			return e5
		}
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-conv.
func xaAirVTypingConvOpP(opstr any) bool {
	return (alEqual(opstr, "l.bitcast") ||
		alEqual(opstr, "l.val.bits") ||
		alEqual(opstr, "l.fix.word") ||
		alEqual(opstr, "l.alloc") ||
		alEqual(opstr, "l.alloc.fill") ||
		alEqual(opstr, "l.tag") ||
		alEqual(opstr, "l.addr") ||
		alEqual(opstr, "l.add") ||
		alEqual(opstr, "l.sub") ||
		alEqual(opstr, "l.mul") ||
		alEqual(opstr, "l.and") ||
		alEqual(opstr, "l.or") ||
		alEqual(opstr, "l.xor") ||
		alEqual(opstr, "l.shl") ||
		alEqual(opstr, "l.shr") ||
		alEqual(opstr, "l.sar") ||
		alEqual(opstr, "l.sdiv") ||
		alEqual(opstr, "l.udiv") ||
		alEqual(opstr, "l.srem") ||
		alEqual(opstr, "l.urem") ||
		alEqual(opstr, "l.mulh") ||
		alEqual(opstr, "l.umulh") ||
		alEqual(opstr, "l.not") ||
		alEqual(opstr, "l.neg") ||
		alEqual(opstr, "l.popcnt") ||
		alEqual(opstr, "l.clz") ||
		alEqual(opstr, "l.ctz") ||
		alEqual(opstr, "l.bswap") ||
		alEqual(opstr, "l.rotr32") ||
		alEqual(opstr, "l.zext") ||
		alEqual(opstr, "l.sext") ||
		alEqual(opstr, "l.trunc") ||
		alEqual(opstr, "l.add.ovf") ||
		alEqual(opstr, "l.sub.ovf") ||
		alEqual(opstr, "l.mul.ovf") ||
		alEqual(opstr, "l.add.c") ||
		alEqual(opstr, "l.sub.c"))
}

// Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops.
func xaAirVCheckInstTypingConv(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "l.bitcast") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		srcOp := func() any { if alTruthy(hasTy) { return func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }() }; return alHead(args) }()
		sty := xaAirVOpType(srcOp, valtbl)
		e1 := func() any { if (ndsts == 1) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.bitcast requires 1 dst") }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.bitcast dst type mismatches imm-type") }()
		badD := alOr(
			(d0ty == nil),
			func() any {
				return alOr(
					xaAirVTypeIsP(d0ty, "val"),
					func() any {
						return alOr(
							xaAirVTypeIsP(d0ty, "ptr"),
							func() any {
								return alOr(xaAirVTypeIsP(d0ty, "b1"), func() any { return xaAirVVecTypeP(d0ty) })
							},
						)
					},
				)
			},
		)
		badS := alOr(
			(sty == nil),
			func() any {
				return alOr(
					xaAirVTypeIsP(sty, "val"),
					func() any {
						return alOr(
							xaAirVTypeIsP(sty, "ptr"),
							func() any {
								return alOr(xaAirVTypeIsP(sty, "b1"), func() any { return xaAirVVecTypeP(sty) })
							},
						)
					},
				)
			},
		)
		if (alTruthy(badD) || alTruthy(badS) || (!(xaAirTypeBytes(d0ty) == xaAirTypeBytes(sty)))) {
			return xaAirVPushErr(
				e2,
				fnName,
				blkName,
				src,
				xaCat4("Illegal l.bitcast between ", formatSexp(sty), " and ", formatSexp(d0ty)),
			)
		} else {
			return e2
		}
	} else if alEqual(opstr, "l.val.bits") {
		vty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.val.bits must produce 1 i64 dst") }()
		if ((!(vty == nil)) && alTruthy(xaAirVTypeIsP(vty, "val"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.val.bits arg0 must have type val")
		}
	} else if alEqual(opstr, "l.fix.word") {
		wty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.fix.word must produce 1 val dst") }()
		if ((!(wty == nil)) && alTruthy(xaAirVTypeIsP(wty, "i64"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.fix.word arg0 must have type i64")
		}
	} else if (alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")) {
		nty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		hty := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "ptr"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 ptr dst")) }()
		e2 := func() any { if ((!(nty == nil)) && alTruthy(xaAirVTypeIsP(nty, "i64"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " size must be i64")) }()
		e3 := func() any { if ((!(hty == nil)) && alTruthy(xaAirVTypeIsP(hty, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " header must be i64")) }()
		if alEqual(opstr, "l.alloc.fill") {
			fty := func() any { if (pairp(args) && pairp(alTail(alTail(args)))) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
			if ((fty == nil) || alTruthy(xaAirVVecTypeP(fty)) || alTruthy(xaAirVTypeIsP(fty, "ptr"))) {
				return xaAirVPushErr(
					e3,
					fnName,
					blkName,
					src,
					"l.alloc.fill fill operand must be a non-ptr scalar or val",
				)
			} else {
				return e3
			}
		} else {
			return e3
		}
	} else if alEqual(opstr, "l.tag") {
		pty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		tOp := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.tag must produce 1 val dst") }()
		e2 := func() any { if ((!(pty == nil)) && alTruthy(xaAirVTypeIsP(pty, "ptr"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.tag arg0 must have type ptr") }()
		if alEq(xaAirVOpTag(tOp), alSym("imm-i")) {
			tg := xaAirVOpArg1(tOp)
			if ((tg >= 1) && (tg <= 6)) {
				return e2
			} else {
				return xaAirVPushErr(
					e2,
					fnName,
					blkName,
					src,
					alCat("l.tag immediate tag must be in 1..6, got ", alStr(tg)),
				)
			}
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "l.tag arg1 must be imm-i in 1..6")
		}
	} else if alEqual(opstr, "l.addr") {
		vty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "ptr"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.addr must produce 1 ptr dst") }()
		if ((!(vty == nil)) && alTruthy(xaAirVTypeIsP(vty, "val"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.addr arg0 must have type val")
		}
	} else if (alEqual(opstr, "l.add") ||
		alEqual(opstr, "l.sub") ||
		alEqual(opstr, "l.mul") ||
		alEqual(opstr, "l.and") ||
		alEqual(opstr, "l.or") ||
		alEqual(opstr, "l.xor") ||
		alEqual(opstr, "l.shl") ||
		alEqual(opstr, "l.shr") ||
		alEqual(opstr, "l.sar") ||
		alEqual(opstr, "l.sdiv") ||
		alEqual(opstr, "l.udiv") ||
		alEqual(opstr, "l.srem") ||
		alEqual(opstr, "l.urem") ||
		alEqual(opstr, "l.mulh") ||
		alEqual(opstr, "l.umulh") ||
		alEqual(opstr, "l.not") ||
		alEqual(opstr, "l.neg") ||
		alEqual(opstr, "l.popcnt") ||
		alEqual(opstr, "l.clz") ||
		alEqual(opstr, "l.ctz") ||
		alEqual(opstr, "l.bswap") ||
		alEqual(opstr, "l.rotr32")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVRawIntTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 raw integer dst")) }()
		return xaAirVCheckAllArgsRawInt(args, valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "l.zext") || alEqual(opstr, "l.sext") || alEqual(opstr, "l.trunc")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		srcOp := func() any { if alTruthy(hasTy) { return func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }() }; return alHead(args) }()
		sty := xaAirVOpType(srcOp, valtbl)
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVRawIntTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 raw integer dst")) }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " dst type mismatches imm-type")) }()
		if ((!(sty == nil)) &&
			(alTruthy(xaAirVRawIntTypeP(sty)) ||
				(alEqual(opstr, "l.zext") && alTruthy(xaAirVTypeIsP(sty, "b1"))))) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " invalid source type ", formatSexp(sty)))
		}
	} else if (alEqual(opstr, "l.add.ovf") ||
		alEqual(opstr, "l.sub.ovf") ||
		alEqual(opstr, "l.mul.ovf") ||
		alEqual(opstr, "l.add.c") ||
		alEqual(opstr, "l.sub.c")) {
		e1 := func() any {
			if ((ndsts == 2) &&
				alTruthy(xaAirVTypeIsP(xaAirVDstType(nth(0, dsts)), "i64")) &&
				alTruthy(xaAirVTypeIsP(xaAirVDstType(nth(1, dsts)), "b1"))) {
				return errs
			} else {
				return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must have dsts (i64 b1)"))
			}
		}()
		return xaAirVCheckAllArgsType(args, "i64", valtbl, fnName, blkName, src, opstr, e1)
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-cmp.
func xaAirVTypingCmpOpP(opstr any) bool {
	return (alEqual(opstr, "l.eq") ||
		alEqual(opstr, "l.ne") ||
		alEqual(opstr, "l.lt") ||
		alEqual(opstr, "l.le") ||
		alEqual(opstr, "l.gt") ||
		alEqual(opstr, "l.ge") ||
		alEqual(opstr, "l.ult") ||
		alEqual(opstr, "l.ule") ||
		alEqual(opstr, "l.ugt") ||
		alEqual(opstr, "l.uge") ||
		alEqual(opstr, "l.fcmp") ||
		alEqual(opstr, "l.select") ||
		alEqual(opstr, "l.fadd") ||
		alEqual(opstr, "l.fsub") ||
		alEqual(opstr, "l.fmul") ||
		alEqual(opstr, "l.fdiv") ||
		alEqual(opstr, "l.fsqrt") ||
		alEqual(opstr, "l.ffloor") ||
		alEqual(opstr, "l.fceil") ||
		alEqual(opstr, "l.ftrunc") ||
		alEqual(opstr, "l.fma") ||
		alEqual(opstr, "l.fmsub") ||
		alEqual(opstr, "l.fmin") ||
		alEqual(opstr, "l.fmax") ||
		alEqual(opstr, "l.cvt.i64.f64") ||
		alEqual(opstr, "l.cvt.f64.i64") ||
		alEqual(opstr, "l.cvt.f32.f64") ||
		alEqual(opstr, "l.cvt.f64.f32") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "l.xadd"))
}

// Comparisons, float arithmetic, conversions, and atomic compare-exchange ops.
func xaAirVCheckInstTypingCmp(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if (alEqual(opstr, "l.eq") ||
		alEqual(opstr, "l.ne") ||
		alEqual(opstr, "l.lt") ||
		alEqual(opstr, "l.le") ||
		alEqual(opstr, "l.gt") ||
		alEqual(opstr, "l.ge") ||
		alEqual(opstr, "l.ult") ||
		alEqual(opstr, "l.ule") ||
		alEqual(opstr, "l.ugt") ||
		alEqual(opstr, "l.uge")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "b1"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 b1 dst")) }()
		return xaAirVCheckAllArgsIntOrPtr(args, valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.fcmp") {
		return xaAirVCheckFcmp(args, ndsts, d0ty, valtbl, fnName, blkName, src, errs)
	} else if alEqual(opstr, "l.select") {
		cty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		t1 := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		t2 := func() any { if (pairp(args) && pairp(alTail(alTail(args)))) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 1) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.select requires 1 dst") }()
		e2 := func() any { if ((!(cty == nil)) && alTruthy(xaAirVTypeIsP(cty, "b1"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.select cond must be b1") }()
		if ((!(d0ty == nil)) &&
			(!(t1 == nil)) &&
			(!(t2 == nil)) &&
			alTruthy(xaAirTypeEqP(d0ty, t1)) &&
			alTruthy(xaAirTypeEqP(d0ty, t2))) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "l.select arm types must match dst type")
		}
	} else if (alEqual(opstr, "l.fadd") ||
		alEqual(opstr, "l.fsub") ||
		alEqual(opstr, "l.fmul") ||
		alEqual(opstr, "l.fdiv") ||
		alEqual(opstr, "l.fsqrt") ||
		alEqual(opstr, "l.fma") ||
		alEqual(opstr, "l.fmsub")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVFloatTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 float dst")) }()
		return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "l.fmin") ||
		alEqual(opstr, "l.fmax") ||
		alEqual(opstr, "l.ffloor") ||
		alEqual(opstr, "l.fceil") ||
		alEqual(opstr, "l.ftrunc")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "f64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 f64 dst")) }()
		return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.cvt.i64.f64") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.i64.f64 must produce i64") }()
		return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.cvt.f64.i64") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "f64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f64.i64 must produce f64") }()
		return xaAirVCheckAllArgsType(args, "i64", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.cvt.f32.f64") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "f32"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f32.f64 must produce f32") }()
		return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.cvt.f64.f32") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "f64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.cvt.f64.f32 must produce f64") }()
		return xaAirVCheckAllArgsType(args, "f32", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "l.cas") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(nth(0, rem), valtbl) }; return nil }()
		oty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		oldty := func() any { if (pairp(rem) && pairp(alTail(alTail(rem)))) { return xaAirVOpType(nth(2, rem), valtbl) }; return nil }()
		newty := func() any { if (pairp(rem) && pairp(alTail(alTail(alTail(rem))))) { return xaAirVOpType(nth(3, rem), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) || (ndsts == 2)) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.cas must have 1 or 2 dsts") }()
		e2 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, "l.cas base must be val or ptr")
			}
		}()
		e3 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, "l.cas offset must be i64") }()
		e3b := xaAirVCheckMutBase(
			func() any { if pairp(rem) { return nth(0, rem) }; return nil }(),
			privP,
			fnName,
			blkName,
			src,
			"l.cas",
			e3,
		)
		if ((!(mty == nil)) &&
			(!(oldty == nil)) &&
			(!(newty == nil)) &&
			alTruthy(xaAirTypeEqP(oldty, mty)) &&
			alTruthy(xaAirTypeEqP(newty, mty))) {
			return e3b
		} else {
			return xaAirVPushErr(e3b, fnName, blkName, src, "l.cas old/new types must match imm-type")
		}
	} else if (alEqual(opstr, "l.xchg") || alEqual(opstr, "l.xadd")) {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(nth(0, rem), valtbl) }; return nil }()
		oty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		vty := func() any { if (pairp(rem) && pairp(alTail(alTail(rem)))) { return xaAirVOpType(nth(2, rem), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && ((mty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty)))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " dst must match imm-type")) }()
		e2 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " base must be val or ptr"))
			}
		}()
		e3 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " offset must be i64")) }()
		e3b := xaAirVCheckMutBase(
			func() any { if pairp(rem) { return nth(0, rem) }; return nil }(),
			privP,
			fnName,
			blkName,
			src,
			opstr,
			e3,
		)
		if ((!(vty == nil)) && ((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) {
			return e3b
		} else {
			return xaAirVPushErr(e3b, fnName, blkName, src, alCat(opstr, " value must match imm-type"))
		}
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-h.
func xaAirVTypingHOpP(opstr any) bool {
	return (alEqual(opstr, "h.refine") ||
		alEqual(opstr, "h.f64.unbox") ||
		alEqual(opstr, "h.f64.box") ||
		alEqual(opstr, "h.is") ||
		alEqual(opstr, "h.null?") ||
		alEqual(opstr, "h.fx.eq") ||
		alEqual(opstr, "h.fx.lt") ||
		alEqual(opstr, "h.fx.le") ||
		alEqual(opstr, "h.fx.gt") ||
		alEqual(opstr, "h.fx.ge") ||
		alEqual(opstr, "h.num.eq") ||
		alEqual(opstr, "h.lt") ||
		alEqual(opstr, "h.le") ||
		alEqual(opstr, "h.gt") ||
		alEqual(opstr, "h.ge") ||
		alEqual(opstr, "h.eq") ||
		alEqual(opstr, "h.ne") ||
		alEqual(opstr, "h.equal") ||
		alEqual(opstr, "h.const") ||
		alEqual(opstr, "h.check") ||
		alEqual(opstr, "h.add") ||
		alEqual(opstr, "h.sub") ||
		alEqual(opstr, "h.mul") ||
		alEqual(opstr, "h.div") ||
		alEqual(opstr, "h.mod") ||
		alEqual(opstr, "h.fx.add") ||
		alEqual(opstr, "h.fx.sub") ||
		alEqual(opstr, "h.fx.mul") ||
		alEqual(opstr, "h.fx.div") ||
		alEqual(opstr, "h.fx.mod") ||
		alEqual(opstr, "h.fx.and") ||
		alEqual(opstr, "h.fx.or") ||
		alEqual(opstr, "h.fx.xor") ||
		alEqual(opstr, "h.fx.shl") ||
		alEqual(opstr, "h.fx.shr") ||
		alEqual(opstr, "h.cons") ||
		alEqual(opstr, "h.car") ||
		alEqual(opstr, "h.cdr") ||
		alEqual(opstr, "h.vec.new") ||
		alEqual(opstr, "h.vec.len") ||
		alEqual(opstr, "h.str.len") ||
		alEqual(opstr, "h.str.cat") ||
		alEqual(opstr, "h.map.get") ||
		alEqual(opstr, "h.map.put") ||
		alEqual(opstr, "h.map.put.reuse") ||
		alEqual(opstr, "h.rev.reuse") ||
		alEqual(opstr, "h.vec.ref") ||
		alEqual(opstr, "h.vec.set") ||
		alEqual(opstr, "h.vec.set.reuse") ||
		alEqual(opstr, "h.str.byte") ||
		alEqual(opstr, "h.arena.exit"))
}

// AIR-H value, unboxing, checked, vector, and arena-exit ops.
func xaAirVCheckInstTypingH(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "h.refine") {
		a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
		a0ty := xaAirVOpType(a0, valtbl)
		e1 := func() any { if ((ndsts == 1) && (!(a0ty == nil)) && alTruthy(xaAirTypeEqP(d0ty, a0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "h.refine dst type must match input type") }()
		if (alEq(xaAirVOpTag(a1), alSym("imm-fact")) && alTruthy(xaAirFactDynP(xaAirVOpArg1(a1)))) {
			return e1
		} else {
			return xaAirVPushErr(
				e1,
				fnName,
				blkName,
				src,
				"h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)",
			)
		}
	} else if alEqual(opstr, "h.f64.unbox") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "f64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "h.f64.unbox must produce f64") }()
		return xaAirVCheckAllArgsType(args, "val", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "h.f64.box") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "h.f64.box must produce val") }()
		return xaAirVCheckAllArgsType(args, "f64", valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "h.is") ||
		alEqual(opstr, "h.null?") ||
		alEqual(opstr, "h.fx.eq") ||
		alEqual(opstr, "h.fx.lt") ||
		alEqual(opstr, "h.fx.le") ||
		alEqual(opstr, "h.fx.gt") ||
		alEqual(opstr, "h.fx.ge") ||
		alEqual(opstr, "h.num.eq") ||
		alEqual(opstr, "h.lt") ||
		alEqual(opstr, "h.le") ||
		alEqual(opstr, "h.gt") ||
		alEqual(opstr, "h.ge") ||
		alEqual(opstr, "h.eq") ||
		alEqual(opstr, "h.ne") ||
		alEqual(opstr, "h.equal")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "b1"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce b1")) }()
		vargs := func() any { if (alEqual(opstr, "h.is") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind"))) { return alTail(args) }; return args }()
		return xaAirVCheckAllArgsType(vargs, "val", valtbl, fnName, blkName, src, opstr, e1)
	} else if alEqual(opstr, "h.const") {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "h.const must produce 1 val dst") }()
		a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
		if ((privP == nil) && alEq(xaAirVOpTag(a0), alSym("imm-data"))) {
			dk := xaSbGetVal(xaAirVOpArg1(a0), dataMap)
			if (alTruthy(xaAirVDataKindValP(dk)) || alEqual(dk, "f64")) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat("h.const cannot load non-val data kind ", alStr(dk)),
				)
			}
		} else {
			return e1
		}
	} else if (alEqual(opstr, "h.check") ||
		alEqual(opstr, "h.add") ||
		alEqual(opstr, "h.sub") ||
		alEqual(opstr, "h.mul") ||
		alEqual(opstr, "h.div") ||
		alEqual(opstr, "h.mod") ||
		alEqual(opstr, "h.fx.add") ||
		alEqual(opstr, "h.fx.sub") ||
		alEqual(opstr, "h.fx.mul") ||
		alEqual(opstr, "h.fx.div") ||
		alEqual(opstr, "h.fx.mod") ||
		alEqual(opstr, "h.fx.and") ||
		alEqual(opstr, "h.fx.or") ||
		alEqual(opstr, "h.fx.xor") ||
		alEqual(opstr, "h.fx.shl") ||
		alEqual(opstr, "h.fx.shr") ||
		alEqual(opstr, "h.cons") ||
		alEqual(opstr, "h.car") ||
		alEqual(opstr, "h.cdr") ||
		alEqual(opstr, "h.vec.new") ||
		alEqual(opstr, "h.vec.len") ||
		alEqual(opstr, "h.str.len") ||
		alEqual(opstr, "h.str.cat") ||
		alEqual(opstr, "h.map.get") ||
		alEqual(opstr, "h.map.put") ||
		alEqual(opstr, "h.map.put.reuse") ||
		alEqual(opstr, "h.rev.reuse")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 val dst")) }()
		vargs := func() any { if (alEqual(opstr, "h.check") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind"))) { return alTail(args) }; return args }()
		return xaAirVCheckAllArgsType(vargs, "val", valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "h.vec.ref") ||
		alEqual(opstr, "h.vec.set") ||
		alEqual(opstr, "h.vec.set.reuse") ||
		alEqual(opstr, "h.str.byte")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 val dst")) }()
		a0ty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		a1ty := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		e2 := func() any { if ((!(a0ty == nil)) && alTruthy(xaAirVTypeIsP(a0ty, "val"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " arg0 must be val")) }()
		e3 := func() any {
			if ((!(a1ty == nil)) &&
				(alTruthy(xaAirVTypeIsP(a1ty, "val")) || alTruthy(xaAirVTypeIsP(a1ty, "i64")))) {
				return e2
			} else {
				return xaAirVPushErr(e2, fnName, blkName, src, alCat(opstr, " index must be val or i64"))
			}
		}()
		if (alEqual(opstr, "h.vec.set") || alEqual(opstr, "h.vec.set.reuse")) {
			a2ty := func() any { if (pairp(args) && pairp(alTail(alTail(args)))) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
			if ((!(a2ty == nil)) && alTruthy(xaAirVTypeIsP(a2ty, "val"))) {
				return e3
			} else {
				return xaAirVPushErr(e3, fnName, blkName, src, alCat(opstr, " elem must be val"))
			}
		} else {
			return e3
		}
	} else if alEqual(opstr, "h.arena.exit") {
		e1 := func() any { if (ndsts == xaListLen(args)) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "h.arena.exit dst count must equal arg count") }()
		return xaAirVCheckAllArgsType(args, "val", valtbl, fnName, blkName, src, opstr, e1)
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-vec-a.
func xaAirVTypingVecAOpP(opstr any) bool {
	return (alEqual(opstr, "v.load") ||
		alEqual(opstr, "v.store") ||
		alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		alEqual(opstr, "v.fma") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.or") ||
		alEqual(opstr, "v.and") ||
		alEqual(opstr, "v.xor") ||
		alEqual(opstr, "v.broadcast") ||
		alEqual(opstr, "v.pack") ||
		alEqual(opstr, "v.packh") ||
		alEqual(opstr, "v.widen") ||
		alEqual(opstr, "v.div") ||
		alEqual(opstr, "v.sqrt"))
}

// SIMD loads, stores, arithmetic, broadcast, and widen ops.
func xaAirVCheckInstTypingVecA(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "v.load") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(nth(0, rem), valtbl) }; return nil }()
		oty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVVecTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.load must produce vec dst") }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "v.load dst mismatches imm-type") }()
		e3 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e2
			} else {
				return xaAirVPushErr(e2, fnName, blkName, src, "v.load base must be val or ptr")
			}
		}()
		if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) {
			return e3
		} else {
			return xaAirVPushErr(e3, fnName, blkName, src, "v.load offset must be i64")
		}
	} else if alEqual(opstr, "v.store") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		bty := func() any { if pairp(rem) { return xaAirVOpType(nth(0, rem), valtbl) }; return nil }()
		oty := func() any { if (pairp(rem) && pairp(alTail(rem))) { return xaAirVOpType(nth(1, rem), valtbl) }; return nil }()
		vty := func() any { if (pairp(rem) && pairp(alTail(alTail(rem)))) { return xaAirVOpType(nth(2, rem), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.store cannot have dsts") }()
		e2 := func() any {
			if ((!(bty == nil)) &&
				(alTruthy(xaAirVTypeIsP(bty, "val")) || alTruthy(xaAirVTypeIsP(bty, "ptr")))) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, "v.store base must be val or ptr")
			}
		}()
		e3 := func() any { if ((!(oty == nil)) && alTruthy(xaAirVTypeIsP(oty, "i64"))) { return e2 }; return xaAirVPushErr(e2, fnName, blkName, src, "v.store offset must be i64") }()
		e3b := xaAirVCheckMutBase(
			func() any { if pairp(rem) { return nth(0, rem) }; return nil }(),
			privP,
			fnName,
			blkName,
			src,
			"v.store",
			e3,
		)
		if (alTruthy(xaAirVVecTypeP(vty)) && ((mty == nil) || alTruthy(xaAirTypeEqP(vty, mty)))) {
			return e3b
		} else {
			return xaAirVPushErr(e3b, fnName, blkName, src, "v.store value must be vec matching imm-type")
		}
	} else if (alEqual(opstr, "v.add") ||
		alEqual(opstr, "v.sub") ||
		alEqual(opstr, "v.mul") ||
		alEqual(opstr, "v.min") ||
		alEqual(opstr, "v.max") ||
		alEqual(opstr, "v.fma") ||
		alEqual(opstr, "v.cmpeq") ||
		alEqual(opstr, "v.cmpgt") ||
		alEqual(opstr, "v.or") ||
		alEqual(opstr, "v.and") ||
		alEqual(opstr, "v.xor")) {
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVVecTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce vec dst")) }()
		return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "v.div") || alEqual(opstr, "v.sqrt")) {
		e1 := func() any {
			if ((ndsts == 1) &&
				alTruthy(xaAirVVecTypeP(d0ty)) &&
				alEqual(alStr(nth(1, d0ty)), "f64") &&
				(alEqual(nth(2, d0ty), 2) || alEqual(nth(2, d0ty), 4))) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat(opstr, " must produce one (vec f64 2) or (vec f64 4) dst"),
				)
			}
		}()
		return xaAirVCheckAllArgsType(args, d0ty, valtbl, fnName, blkName, src, opstr, e1)
	} else if (alEqual(opstr, "v.pack") || alEqual(opstr, "v.packh")) {
		return xaAirVCheckPack(opstr, ndsts, d0ty, args, valtbl, fnName, blkName, src, errs)
	} else if alEqual(opstr, "v.broadcast") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		srcOp := func() any { if alTruthy(hasTy) { return func() any { if pairp(alTail(args)) { return nth(1, args) }; return nil }() }; return alHead(args) }()
		sty := xaAirVOpType(srcOp, valtbl)
		ety := func() any { if alTruthy(xaAirVVecTypeP(d0ty)) { return nth(1, d0ty) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVVecTypeP(d0ty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.broadcast must produce vec dst") }()
		if ((!(ety == nil)) &&
			(!(sty == nil)) &&
			(alTruthy(xaAirTypeEqP(sty, ety)) ||
				(alTruthy(xaAirVTypeIsP(sty, "i64")) &&
					(alEqual(ety, "i8") || alEqual(ety, "i16") || alEqual(ety, "i32"))) ||
				(alEqual(ety, "f32") && alEq(xaAirVOpTag(srcOp), alSym("imm-f"))))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "v.broadcast arg must match vec element type")
		}
	} else if alEqual(opstr, "v.widen") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		srcOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		sty := xaAirVOpType(srcOp, valtbl)
		pairOk := alAnd(
			xaAirVVecTypeP(sty),
			func() any {
				return alAnd(
					xaAirVVecTypeP(d0ty),
					func() any {
						return (((alEqual(nth(1, sty), "f32") && alEqual(nth(1, d0ty), "f64")) ||
								(alEqual(nth(1, sty), "i32") && alEqual(nth(1, d0ty), "i64"))) &&
							(nth(2, sty) >= nth(2, d0ty)))
					},
				)
			},
		)
		e0 := func() any { if (pairp(rem) && (alTail(rem) == nil)) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.widen expects exactly 1 vector operand") }()
		e1 := func() any { if (ndsts == 1) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, "v.widen must produce one vec dst") }()
		e2 := func() any { if ((mty == nil) || (d0ty == nil) || alTruthy(xaAirTypeEqP(d0ty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "v.widen dst mismatches imm-type") }()
		if alTruthy(pairOk) {
			return e2
		} else {
			return xaAirVPushErr(
				e2,
				fnName,
				blkName,
				src,
				"v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N",
			)
		}
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-vec-b.
func xaAirVTypingVecBOpP(opstr any) bool {
	return (alEqual(opstr, "v.extract") ||
		alEqual(opstr, "v.zeroupper") ||
		alEqual(opstr, "v.movemask") ||
		alEqual(opstr, "v.reduce"))
}

// SIMD extract, zeroupper, movemask, and reduce ops.
func xaAirVCheckInstTypingVecB(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "v.extract") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		srcOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		kOp := func() any { if (pairp(rem) && pairp(alTail(rem))) { return nth(1, rem) }; return nil }()
		sty := xaAirVOpType(srcOp, valtbl)
		k := func() any { if ((!(kOp == nil)) && alEq(xaAirVOpTag(kOp), alSym("imm-i"))) { return xaAirVOpArg1(kOp) }; return -1 }()
		e0 := func() any { if (alTruthy(hasTy) && (ndsts == 1) && (!(d0ty == nil)) && alTruthy(xaAirTypeEqP(d0ty, mty))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.extract needs one dst of its imm-type") }()
		e1 := func() any { if (pairp(rem) && pairp(alTail(rem)) && (alTail(alTail(rem)) == nil) && (k >= 0)) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, "v.extract expects a vector and an immediate index") }()
		if (!alTruthy(xaAirVVecTypeP(sty))) {
			return xaAirVPushErr(e1, fnName, blkName, src, "v.extract arg must be vec")
		} else if alTruthy(xaAirVVecTypeP(d0ty)) {
			if (alEqual(nth(1, d0ty), nth(1, sty)) &&
				(alWrap((nth(2, d0ty) * alWrap((k + 1)))) <= nth(2, sty)) &&
				alTruthy(xaAirVExtractPartBytesOkP(d0ty))) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					"v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes",
				)
			}
		} else if ((!(d0ty == nil)) && alTruthy(xaAirTypeEqP(d0ty, nth(1, sty))) && (k < nth(2, sty))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "v.extract lane out of range or element mismatch")
		}
	} else if alEqual(opstr, "v.zeroupper") {
		if ((ndsts == 0) && (args == nil)) {
			return errs
		} else {
			return xaAirVPushErr(errs, fnName, blkName, src, "v.zeroupper takes no operands and no dsts")
		}
	} else if alEqual(opstr, "v.movemask") {
		hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
		srcOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		sty := xaAirVOpType(srcOp, valtbl)
		e0 := func() any { if (pairp(rem) && (alTail(rem) == nil)) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.movemask expects exactly 1 vector operand") }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, "v.movemask must produce i64 dst") }()
		e2 := func() any { if ((mty == nil) || (sty == nil) || alTruthy(xaAirTypeEqP(sty, mty))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "v.movemask arg mismatches imm-type") }()
		if alTruthy(xaAirVVecTypeP(sty)) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "v.movemask arg must be vec")
		}
	} else if alEqual(opstr, "v.reduce") {
		hasRop := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		rop := func() any { if alTruthy(hasRop) { return stringDowncase(xaAirVOpArg1(alHead(args))) }; return "add" }()
		rem0 := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
		hasTy := (pairp(rem0) && alEq(xaAirVOpTag(alHead(rem0)), alSym("imm-type")))
		mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(rem0)) }; return nil }()
		rem := func() any { if alTruthy(hasTy) { return alTail(rem0) }; return rem0 }()
		srcOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
		sty := xaAirVOpType(srcOp, valtbl)
		e0 := func() any { if (pairp(rem) && (alTail(rem) == nil)) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "v.reduce expects exactly 1 vector operand") }()
		e1 := func() any { if ((mty == nil) || (sty == nil) || alTruthy(xaAirTypeEqP(sty, mty))) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, "v.reduce arg mismatches imm-type") }()
		ety := func() any { if alTruthy(xaAirVVecTypeP(sty)) { return nth(1, sty) }; return nil }()
		ropOk := func() any {
			if (alEqual(rop, "add") || alEqual(rop, "mul") || alEqual(rop, "min") || alEqual(rop, "max")) {
				return true
			} else if (alEqual(rop, "and") || alEqual(rop, "or") || alEqual(rop, "xor")) {
				return (!alTruthy(xaAirVFloatTypeP(ety)))
			} else {
				return nil
			}
		}()
		e2 := func() any {
			if ((ety == nil) || alTruthy(ropOk)) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					xaCat4("v.reduce invalid reduction op ", rop, " for element type ", alStr(ety)),
				)
			}
		}()
		if ((ndsts == 1) && alTruthy(xaAirVVecTypeP(sty)) && alTruthy(xaAirTypeEqP(d0ty, ety))) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "v.reduce dst must match vec element type")
		}
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-misc.
func xaAirVTypingMiscOpP(opstr any) bool {
	return (alEqual(opstr, "l.clo.self") ||
		alEqual(opstr, "l.ptr.to.i64") ||
		alEqual(opstr, "l.i64.to.ptr") ||
		alEqual(opstr, "l.ptr.add") ||
		alEqual(opstr, "l.val.from.i64") ||
		alEqual(opstr, "l.hp.get") ||
		alEqual(opstr, "l.hl.get") ||
		alEqual(opstr, "l.fp.get") ||
		alEqual(opstr, "l.hp.set") ||
		alEqual(opstr, "l.hl.set") ||
		alEqual(opstr, "l.sym.addr") ||
		alEqual(opstr, "l.alloca") ||
		alEqual(opstr, "l.icache.flush") ||
		alEqual(opstr, "l.isa"))
}

// Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops.
func xaAirVCheckInstTypingMisc(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "l.clo.self") {
		if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) {
			return errs
		} else {
			return xaAirVPushErr(errs, fnName, blkName, src, "l.clo.self must produce 1 val dst")
		}
	} else if alEqual(opstr, "l.ptr.to.i64") {
		pty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.ptr.to.i64 must produce 1 i64 dst") }()
		if ((!(pty == nil)) && alTruthy(xaAirVTypeIsP(pty, "ptr"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.ptr.to.i64 arg0 must have type ptr")
		}
	} else if alEqual(opstr, "l.i64.to.ptr") {
		ity := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "ptr"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.i64.to.ptr must produce 1 ptr dst") }()
		if ((!(ity == nil)) && alTruthy(xaAirVTypeIsP(ity, "i64"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.i64.to.ptr arg0 must have type i64")
		}
	} else if alEqual(opstr, "l.ptr.add") {
		pty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		ity := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "ptr"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.ptr.add must produce 1 ptr dst") }()
		e2 := func() any { if ((!(pty == nil)) && alTruthy(xaAirVTypeIsP(pty, "ptr"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.ptr.add arg0 must have type ptr") }()
		if ((!(ity == nil)) && alTruthy(xaAirVTypeIsP(ity, "i64"))) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "l.ptr.add arg1 must have type i64")
		}
	} else if alEqual(opstr, "l.val.from.i64") {
		wty := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "val"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.val.from.i64 must produce 1 val dst") }()
		if ((!(wty == nil)) && alTruthy(xaAirVTypeIsP(wty, "i64"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.val.from.i64 arg0 must have type i64")
		}
	} else if (alEqual(opstr, "l.hp.get") || alEqual(opstr, "l.hl.get") || alEqual(opstr, "l.fp.get")) {
		if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) {
			return errs
		} else {
			return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " must produce 1 i64 dst"))
		}
	} else if (alEqual(opstr, "l.hp.set") || alEqual(opstr, "l.hl.set")) {
		ity := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " cannot have dsts")) }()
		if ((!(ity == nil)) && alTruthy(xaAirVTypeIsP(ity, "i64"))) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " arg0 must have type i64"))
		}
	} else if alEqual(opstr, "l.sym.addr") {
		a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.sym.addr must produce 1 i64 dst") }()
		if alEq(xaAirVOpTag(a0), alSym("imm-sym")) {
			return e1
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.sym.addr arg0 must be (sym LABEL)")
		}
	} else if alEqual(opstr, "l.alloca") {
		a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "ptr"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.alloca must produce 1 ptr dst") }()
		if alEq(xaAirVOpTag(a0), alSym("imm-i")) {
			n := xaAirVOpArg1(a0)
			if (numberp(n) && (!f64p(n)) && (n >= 1) && (n <= 65536)) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat("l.alloca size must be in 1..65536, got ", alStr(n)),
				)
			}
		} else {
			return xaAirVPushErr(e1, fnName, blkName, src, "l.alloca arg0 must be (i N) in 1..65536")
		}
	} else if alEqual(opstr, "l.icache.flush") {
		t0 := func() any { if pairp(args) { return xaAirVOpType(nth(0, args), valtbl) }; return nil }()
		t1 := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.icache.flush cannot have dsts") }()
		e2 := func() any { if ((!(t0 == nil)) && alTruthy(xaAirVTypeIsP(t0, "i64"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.icache.flush arg0 must have type i64") }()
		if ((!(t1 == nil)) && alTruthy(xaAirVTypeIsP(t1, "i64"))) {
			return e2
		} else {
			return xaAirVPushErr(e2, fnName, blkName, src, "l.icache.flush arg1 must have type i64")
		}
	} else if alEqual(opstr, "l.isa") {
		return xaAirVCheckIsaInst(inst, valtbl, fnName, blkName, errs)
	} else {
		return errs
	}
}

// True for opcodes handled by xa-air-v-check-inst-typing-sys.
func xaAirVTypingSysOpP(opstr any) bool {
	return (alEqual(opstr, "l.sys") ||
		alEqual(opstr, "l.memcpy") ||
		alEqual(opstr, "l.memset") ||
		alTruthy(xaAirVAnyCallOpP(opstr)))
}

// System, memory-copy, memory-set, and call ops.
func xaAirVCheckInstTypingSys(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	args := xaAirInstArgs(inst)
	dsts := xaAirInstDsts(inst)
	src := xaAirInstSrc(inst)
	ndsts := xaListLen(dsts)
	d0ty := func() any { if pairp(dsts) { return xaAirVDstType(alHead(dsts)) }; return nil }()
	if alEqual(opstr, "l.sys") {
		a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		e1 := func() any { if ((ndsts == 1) && alTruthy(xaAirVTypeIsP(d0ty, "i64"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.sys must produce 1 i64 dst") }()
		e2 := func() any {
			if (!(alEq(xaAirVOpTag(a0), alSym("imm-sym")))) {
				return xaAirVPushErr(e1, fnName, blkName, src, "l.sys arg0 must be syscall symbol")
			} else if (!alTruthy(xaAirVKnownSysP(alStr(xaAirVOpArg1(a0))))) {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat("Unknown syscall name in l.sys: ", alStr(xaAirVOpArg1(a0))),
				)
			} else {
				return e1
			}
		}()
		if pairp(args) {
			return xaAirVCheckAllArgsI64OrPtr(alTail(args), valtbl, fnName, blkName, src, opstr, e2)
		} else {
			return e2
		}
	} else if alEqual(opstr, "l.memcpy") {
		dstOp := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		srcOp := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
		dty := xaAirVOpType(dstOp, valtbl)
		sty := xaAirVOpType(srcOp, valtbl)
		nty := func() any { if (pairp(args) && pairp(alTail(alTail(args)))) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.memcpy cannot have dsts") }()
		e2 := func() any { if ((!(dty == nil)) && alTruthy(xaAirVTypeIsP(dty, "ptr"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.memcpy dst must be ptr") }()
		e2b := func() any { if alTruthy(xaAirVOpImmutableP(dstOp, valtbl, blocks)) { return xaAirVPushErr(e2, fnName, blkName, src, "l.memcpy dst cannot be immutable or constant") }; return e2 }()
		e3 := func() any { if ((!(sty == nil)) && alTruthy(xaAirVTypeIsP(sty, "ptr"))) { return e2b }; return xaAirVPushErr(e2b, fnName, blkName, src, "l.memcpy src must be ptr") }()
		if ((!(nty == nil)) && alTruthy(xaAirVTypeIsP(nty, "i64"))) {
			return e3
		} else {
			return xaAirVPushErr(e3, fnName, blkName, src, "l.memcpy size must be i64")
		}
	} else if alEqual(opstr, "l.memset") {
		dstOp := func() any { if pairp(args) { return nth(0, args) }; return nil }()
		dty := xaAirVOpType(dstOp, valtbl)
		bty := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirVOpType(nth(1, args), valtbl) }; return nil }()
		nty := func() any { if (pairp(args) && pairp(alTail(alTail(args)))) { return xaAirVOpType(nth(2, args), valtbl) }; return nil }()
		e1 := func() any { if (ndsts == 0) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, "l.memset cannot have dsts") }()
		e2 := func() any { if ((!(dty == nil)) && alTruthy(xaAirVTypeIsP(dty, "ptr"))) { return e1 }; return xaAirVPushErr(e1, fnName, blkName, src, "l.memset dst must be ptr") }()
		e2b := func() any { if alTruthy(xaAirVOpImmutableP(dstOp, valtbl, blocks)) { return xaAirVPushErr(e2, fnName, blkName, src, "l.memset dst cannot be immutable or constant") }; return e2 }()
		e3 := func() any { if ((!(bty == nil)) && (alTruthy(xaAirVTypeIsP(bty, "i64")) || alTruthy(xaAirVTypeIsP(bty, "i8")))) { return e2b }; return xaAirVPushErr(e2b, fnName, blkName, src, "l.memset byte must be i64 or i8") }()
		if ((!(nty == nil)) && alTruthy(xaAirVTypeIsP(nty, "i64"))) {
			return e3
		} else {
			return xaAirVPushErr(e3, fnName, blkName, src, "l.memset size must be i64")
		}
	} else if alTruthy(xaAirVAnyCallOpP(opstr)) {
		if (alEqual(opstr, "call.ext") || alEqual(opstr, "call.ext.raw")) {
			return xaAirVCheckInstTypesCallExtHook(opstr, args, dsts, valtbl, fnName, blkName, src, errs)
		} else {
			mvc := xaAirVCountMvDsts(dsts, 0, 0)
			e0 := xaAirVCheckMvCounts(
				alHead(mvc),
				alTail(mvc),
				alCat(opstr, " result"),
				fnName,
				blkName,
				src,
				errs,
			)
			xargs := func() any {
				if alEqual(opstr, "call.rt") {
					if (alEqual(xaAirVCalleeName(args), "rt_b_funcall") && pairp(args) && pairp(alTail(args))) {
						return alTail(alTail(args))
					} else {
						return nil
					}
				} else if pairp(args) {
					return alTail(args)
				} else {
					return nil
				}
			}()
			exqw := func() any { if (xargs == nil) { return 0 }; return xaAirVExtraQwordsOps(xargs, valtbl, 0, 0, 0) }()
			e1 := xaAirVCheckExtraArgs(exqw, opstr, fnName, blkName, src, e0)
			if (alEqual(opstr, "call") || alEqual(opstr, "call.u")) {
				cname := xaAirVCalleeName(args)
				callee := func() any { if (cname == nil) { return nil }; return xaSbGetVal(cname, fnMap) }()
				if (callee == nil) {
					return e1
				} else {
					e2 := xaAirVCheckCallSigArgs(
						alTail(args),
						xaAirFnParams(callee),
						0,
						cname,
						valtbl,
						fnName,
						blkName,
						src,
						opstr,
						e1,
					)
					return xaAirVCheckCallSigRets(dsts, xaAirFnRets(callee), 0, cname, fnName, blkName, src, opstr, e2)
				}
			} else {
				return e1
			}
		}
	} else {
		return errs
	}
}

// Check that a uniform-result operation defines only values of the requested type.
func xaAirVUniformDstsP(dsts any, ty any) any {
	if (dsts == nil) {
		return true
	} else if alTruthy(xaAirVTypeIsP(xaAirVDstType(alHead(dsts)), ty)) {
		return xaAirVUniformDstsP(alTail(dsts), ty)
	} else {
		return nil
	}
}

// Validate operands before they cross a boxed ABI, including the kind of static-data references.
func xaAirVOperandsTypedP(args any, ty any, valtbl any, dataMap any) any {
	if (args == nil) {
		return true
	} else if alTruthy(func() any { if alEqual(ty, "val") { return xaAirVOpIsValP(alHead(args), valtbl, dataMap) }; return xaAirVTypeIsP(xaAirVOpType(alHead(args), valtbl), ty) }()) {
		return xaAirVOperandsTypedP(alTail(args), ty, valtbl, dataMap)
	} else {
		return nil
	}
}

// Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass.
// local
func xaAirVAcrCloTargetP(name any) any {
	return alAnd(
		stringEqAt(name, 0, "__acr_b_"),
		func() any {
			return func() any {
				s := alSub(name, 8, alLen(name))
				return (alEqual(s, "self") ||
					alEqual(s, "spawn") ||
					alEqual(s, "send") ||
					alEqual(s, "recv") ||
					alEqual(s, "recv_timeout") ||
					alEqual(s, "recv_mbox_raw") ||
					alEqual(s, "monitor") ||
					alEqual(s, "read_file") ||
					alEqual(s, "write_file") ||
					alEqual(s, "append_file") ||
					alEqual(s, "bytes_write_file") ||
					alEqual(s, "fd_flock") ||
					alEqual(s, "fd_fdatasync") ||
					alEqual(s, "fd_fsync_dir") ||
					alEqual(s, "sys_stat") ||
					alEqual(s, "sys_mkdir") ||
					alEqual(s, "sys_rename") ||
					alEqual(s, "sys_unlink") ||
					alEqual(s, "read_line") ||
					alEqual(s, "sys_exec") ||
					alEqual(s, "proc_spawn") ||
					alEqual(s, "proc_write") ||
					alEqual(s, "proc_read_line") ||
					alEqual(s, "proc_wait") ||
					alEqual(s, "sys_lstat") ||
					alEqual(s, "sys_readlink") ||
					alEqual(s, "sys_getcwd") ||
					alEqual(s, "sys_readdir") ||
					alEqual(s, "unix_listen") ||
					alEqual(s, "unix_connect") ||
					alEqual(s, "unix_accept") ||
					alEqual(s, "unix_read_line") ||
					alEqual(s, "unix_read_line_bounded") ||
					alEqual(s, "unix_write") ||
					alEqual(s, "unix_write_bounded") ||
					alEqual(s, "unix_close") ||
					alEqual(s, "future") ||
					alEqual(s, "force") ||
					alEqual(s, "pmap") ||
					alEqual(s, "pmap_vec") ||
					alEqual(s, "pfold") ||
					alEqual(s, "par_run") ||
					alEqual(s, "node_listen") ||
					alEqual(s, "node_connect") ||
					alEqual(s, "shm_ring_call"))
			}()
		},
	)
}

// Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling.
func xaAirVBoxedCloTargetP(args any, fnMap any) any {
	name := xaAirVOpArg1(alHead(args))
	if (!stringp(name)) {
		return nil
	} else {
		alias := stringEqAt(name, 0, "__xa_b_")
		fn := xaAirVCloLocal(name, fnMap)
		if (fn == nil) {
			return alAnd(
				(alTail(args) == nil),
				func() any {
					return alOr(
						xaAirVAcrCloTargetP(name),
						func() any {
							return alOr(
								(!(xaAirVCloExt(name, fnMap) == nil)),
								func() any {
									return func() any {
										bi := xaBuiltinInfo(func() any { if alTruthy(alias) { return alSub(name, 7, alLen(name)) }; return name }())
										return (pairp(bi) && (!(nth(2, bi) == nil)))
									}()
								},
							)
						},
					)
				},
			)
		} else {
			return true
		}
	}
}

// Resolve an explicit struct layout to the ABI type of its fields.
func xaAirVStructFieldType(op any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-kind")) {
		k := xaAirVOpArg1(op)
		if alEqual(k, "raw-i64-struct") {
			return "i64"
		} else if alEqual(k, "raw-f64-struct") {
			return "f64"
		} else if (alEqual(k, "struct") || alEqual(k, "vec")) {
			return "val"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match construction and field access to the tagged or raw struct layout.
func xaAirVStructTypingP(op any, args any, dsts any, valtbl any, dataMap any) any {
	newP := alEqual(op, "h.struct.new")
	kindP := func() any { if alTruthy(newP) { return alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind")) }; return (xaListLen(args) == 3) }()
	field := func() any { if alTruthy(kindP) { return xaAirVStructFieldType(alHead(args)) }; return "val" }()
	rem := func() any { if alTruthy(kindP) { return alTail(args) }; return args }()
	return alAnd(
		(!(field == nil)),
		func() any {
			return alAnd(
				pairp(dsts),
				func() any {
					return alAnd(
						(alTail(dsts) == nil),
						func() any {
							return alAnd(
								xaAirVUniformDstsP(dsts, func() any { if alTruthy(newP) { return "val" }; return field }()),
								func() any {
									return func() any {
										if alTruthy(newP) {
											return xaAirVOperandsTypedP(rem, field, valtbl, dataMap)
										} else {
											return alAnd(
												pairp(rem),
												func() any {
													return alAnd(
														pairp(alTail(rem)),
														func() any {
															return alAnd(
																(alTail(alTail(rem)) == nil),
																func() any {
																	return alAnd(
																		xaAirVOpIsValP(alHead(rem), valtbl, dataMap),
																		func() any {
																			return func() any {
																				idx := xaAirVOpType(nth(1, rem), valtbl)
																				return alOr(xaAirVTypeIsP(idx, "val"), func() any { return xaAirVTypeIsP(idx, "i64") })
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

// Match boxed closure ABI, structured control results, and machine intrinsic types.
// Generic instruction validation also checks opcode arity and operand shape.
func xaAirVExtraTypingP(op any, args any, dsts any, valtbl any, dataMap any, fnMap any) any {
	if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					xaAirVUniformDstsP(dsts, "val"),
					func() any {
						return xaAirVOperandsTypedP(args, "val", valtbl, dataMap)
					},
				)
			},
		)
	} else if alEqual(op, "h.clo.new") {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
					func() any {
						return alAnd(
							pairp(dsts),
							func() any {
								return alAnd(
									(alTail(dsts) == nil),
									func() any {
										return alAnd(
											xaAirVUniformDstsP(dsts, "val"),
											func() any {
												return alAnd(
													xaAirVOperandsTypedP(alTail(args), "val", valtbl, dataMap),
													func() any {
														return xaAirVBoxedCloTargetP(args, fnMap)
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
	} else if (alEqual(op, "h.struct.new") || alEqual(op, "h.struct.get")) {
		return xaAirVStructTypingP(op, args, dsts, valtbl, dataMap)
	} else if alEqual(op, "h.case") {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					xaAirVOpIsValP(alHead(args), valtbl, dataMap),
					func() any {
						return xaAirVUniformDstsP(dsts, "val")
					},
				)
			},
		)
	} else if alEqual(op, "h.catch.enter") {
		return ((dsts == nil) &&
			pairp(args) &&
			(alTail(args) == nil) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")))
	} else if alEqual(op, "h.catch.exit") {
		return alAnd((dsts == nil), func() any { return xaAirVOperandsTypedP(args, "val", valtbl, dataMap) })
	} else if alEqual(op, "h.fuel") {
		return alAnd(
			(dsts == nil),
			func() any {
				return alOr(
					(args == nil),
					func() any {
						return xaAirVTypeIsP(xaAirVOpType(alHead(args), valtbl), "i64")
					},
				)
			},
		)
	} else if (alEqual(op, "h.arena.enter") || alEqual(op, "l.spin-hint")) {
		return ((dsts == nil) && (args == nil))
	} else if alEqual(op, "l.cycles") {
		return alAnd(
			(args == nil),
			func() any {
				return alAnd(
					pairp(dsts),
					func() any {
						return alAnd((alTail(dsts) == nil), func() any { return xaAirVUniformDstsP(dsts, "i64") })
					},
				)
			},
		)
	} else if alEqual(op, "l.cpu.has") {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
					func() any {
						return alAnd(
							pairp(dsts),
							func() any {
								return alAnd(
									(alTail(dsts) == nil),
									func() any {
										return func() any {
											ty := xaAirVDstType(alHead(dsts))
											return alOr(xaAirVTypeIsP(ty, "b1"), func() any { return xaAirVRawIntTypeP(ty) })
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

// Identify the boxed control and machine operations checked by the extra typing rules.
func xaAirVExtraTypingOpP(op any) any {
	return (alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "h.struct.new") ||
		alEqual(op, "h.struct.get") ||
		alEqual(op, "h.case") ||
		alEqual(op, "h.catch.enter") ||
		alEqual(op, "h.catch.exit") ||
		alEqual(op, "h.fuel") ||
		alEqual(op, "h.arena.enter") ||
		alEqual(op, "l.spin-hint") ||
		alEqual(op, "l.cycles") ||
		alEqual(op, "l.cpu.has"))
}

// Dispatch operand, result and call-signature checks, rejecting operations without a typing rule.
func xaAirVCheckInstTyping(inst any, valtbl any, blocks any, dataMap any, fnMap any, privP any, fnName any, blkName any, errs any) any {
	opstr := alStr(xaAirInstOp(inst))
	if alEqual(opstr, "l.fence") {
		if (xaAirInstDsts(inst) == nil) {
			return errs
		} else {
			return xaAirVPushErr(errs, fnName, blkName, xaAirInstSrc(inst), "l.fence cannot have dsts")
		}
	} else if alTruthy(xaAirVTypingMemOpP(opstr)) {
		return xaAirVCheckInstTypingMem(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingConvOpP(opstr)) {
		return xaAirVCheckInstTypingConv(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingCmpOpP(opstr)) {
		return xaAirVCheckInstTypingCmp(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingHOpP(opstr)) {
		return xaAirVCheckInstTypingH(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingVecAOpP(opstr)) {
		return xaAirVCheckInstTypingVecA(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingVecBOpP(opstr)) {
		return xaAirVCheckInstTypingVecB(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingMiscOpP(opstr)) {
		return xaAirVCheckInstTypingMisc(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else if alTruthy(xaAirVTypingW13OpP(opstr)) {
		return xaAirVCheckInstTypingW13(inst, valtbl, fnName, blkName, errs)
	} else if (alEqual(opstr, "l.tc.load") || alEqual(opstr, "l.tc.store")) {
		return xaAirVCheckTcOp(
			opstr,
			xaAirInstArgs(inst),
			xaAirInstDsts(inst),
			valtbl,
			privP,
			fnName,
			blkName,
			xaAirInstSrc(inst),
			errs,
		)
	} else if alTruthy(xaAirVExtraTypingOpP(opstr)) {
		if alTruthy(xaAirVExtraTypingP(opstr, xaAirInstArgs(inst), xaAirInstDsts(inst), valtbl, dataMap, fnMap)) {
			if alTruthy(xaAirVAnyCallOpP(opstr)) {
				return xaAirVCheckInstTypingSys(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
			} else {
				return errs
			}
		} else {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				xaAirInstSrc(inst),
				alCat("Invalid operands or destinations for ", opstr),
			)
		}
	} else if alTruthy(xaAirVTypingSysOpP(opstr)) {
		return xaAirVCheckInstTypingSys(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, errs)
	} else {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			xaAirInstSrc(inst),
			alCat("No typing rule for AIR opcode ", opstr),
		)
	}
}

// Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64).
func xaAirVCheckExtArgs(cargs any, idx any, nfixed any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (cargs == nil) {
		return errs
	} else {
		a := alHead(cargs)
		aty := xaAirVOpType(a, valtbl)
		rawOk := alAnd(
			(!(aty == nil)),
			func() any {
				return alOr(
					xaAirVTypeIsP(aty, "i64"),
					func() any {
						return alOr(
							xaAirVTypeIsP(aty, "ptr"),
							func() any {
								return alOr(xaAirVTypeIsP(aty, "f64"), func() any { return xaAirVTypeIsP(aty, "f32") })
							},
						)
					},
				)
			},
		)
		e1 := func() any {
			if alTruthy(rawOk) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat(opstr, " arg must be raw i64/ptr/f64/f32 (never val)"),
				)
			}
		}()
		e2 := func() any {
			if ((nfixed > 0) && (idx >= nfixed) && (!(aty == nil)) && alTruthy(xaAirVTypeIsP(aty, "f32"))) {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat(opstr, " variadic arg must be promoted (i64/ptr/f64, not f32)"),
				)
			} else {
				return e1
			}
		}()
		return xaAirVCheckExtArgs(
			alTail(cargs),
			alWrap((idx + 1)),
			nfixed,
			valtbl,
			fnName,
			blkName,
			src,
			opstr,
			e2,
		)
	}
}

// Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return.
func xaAirVCheckExtCall(args any, dsts any, valtbl any, fnName any, blkName any, src any, opstr any, errs any) any {
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	e0 := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("imm-sym"))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat(opstr, " arg0 must be (sym C_NAME)")) }()
	nfOk := ((!(a1 == nil)) &&
		alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(a1)) &&
		(xaAirVOpArg1(a1) >= 0))
	nfixed := func() any { if alTruthy(nfOk) { return xaAirVOpArg1(a1) }; return 0 }()
	e1 := func() any { if alTruthy(nfOk) { return e0 }; return xaAirVPushErr(e0, fnName, blkName, src, alCat(opstr, " arg1 must be non-negative (i nfixed)")) }()
	e2 := func() any {
		if (pairp(dsts) && pairp(alTail(dsts))) {
			return xaAirVPushErr(e1, fnName, blkName, src, alCat(opstr, " supports at most 1 return value"))
		} else if pairp(dsts) {
			rty := xaAirVDstType(alHead(dsts))
			if (alTruthy(xaAirVTypeIsP(rty, "i64")) ||
				alTruthy(xaAirVTypeIsP(rty, "ptr")) ||
				alTruthy(xaAirVTypeIsP(rty, "f64")) ||
				alTruthy(xaAirVTypeIsP(rty, "f32"))) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat(opstr, " return must be raw i64/ptr/f64/f32 (never val)"),
				)
			}
		} else {
			return e1
		}
	}()
	cargs := func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }()
	return xaAirVCheckExtArgs(cargs, 0, nfixed, valtbl, fnName, blkName, src, opstr, e2)
}

// Verifies instruction operand/result types across arithmetic, memory, control, and call operations.
func xaAirVCheckInstTypesCallExtHook(opstr any, args any, dsts any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if (alEqual(opstr, "call.ext") || alEqual(opstr, "call.ext.raw")) {
		return xaAirVCheckExtCall(args, dsts, valtbl, fnName, blkName, src, opstr, errs)
	} else {
		return errs
	}
}

// Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes.
func xaAirVParamsFeatMask(params any, valtbl any, mask any) any {
	if (params == nil) {
		return mask
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		facts := xaAirVParamFacts(p)
		vty := xaAirVValType(nm, valtbl)
		vfacts := xaAirVValFacts(nm, valtbl)
		b2 := func() any { if (alTruthy(xaAirVTypeIsP(ty, "ptr")) || alTruthy(xaAirVTypeIsP(vty, "ptr"))) { return 2 }; return 0 }()
		b4 := func() any { if (alTruthy(xaAirVHasFactP(facts, "young")) || alTruthy(xaAirVHasFactP(vfacts, "young"))) { return 4 }; return 0 }()
		b16 := func() any { if (alTruthy(xaAirVHasFactP(facts, "unique")) || alTruthy(xaAirVHasFactP(vfacts, "unique"))) { return 16 }; return 0 }()
		return xaAirVParamsFeatMask(alTail(params), valtbl, (mask | ((b2 | b4) | b16)))
	}
}

// Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans.
func xaAirVRegCheckBlkParams(params any, b any, valtbl any, seenDefs any, fmask any, fnName any, blkName any, errs any) any {
	if (params == nil) {
		return []any{seenDefs, errs, fmask}
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		facts := xaAirVParamFacts(p)
		e0 := func() any { if (!(alTruthy(xaSbHasP(nm, seenDefs)))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, nil, alCat("Duplicate SSA definition of ", alStr(nm))) }()
		ns := func() any { if (!(alTruthy(xaSbHasP(nm, seenDefs)))) { return xaSbPut(nm, []any{ty, b, -1}, seenDefs) }; return seenDefs }()
		e1 := func() any {
			if alTruthy(xaAirTypeValidP(ty)) {
				return e0
			} else {
				return xaAirVPushErr(
					e0,
					fnName,
					blkName,
					nil,
					xaCat4("Invalid block param type on ", alStr(nm), ": ", formatSexp(ty)),
				)
			}
		}()
		e2 := xaAirVCheckFactsList(facts, fnName, blkName, nil, alCat("block param ", alStr(nm)), e1)
		ve := xaAirVValEntry(nm, valtbl)
		e2u := func() any {
			if ((b == 0) &&
				(alTruthy(xaAirVHasFactP(facts, "unique")) ||
					((!(ve == nil)) && alTruthy(xaAirVHasFactP(nth(2, ve), "unique"))))) {
				return xaAirVPushErr(
					e2,
					fnName,
					blkName,
					nil,
					alCat("Entry block param ", alCat(alStr(nm), " cannot carry imported unique fact")),
				)
			} else {
				return e2
			}
		}()
		e3 := func() any {
			if (ve == nil) {
				return xaAirVPushErr(e2u, fnName, blkName, nil, alCat("Block param missing from valtbl: ", alStr(nm)))
			} else if (((!alTruthy(xaAirTypeValidP(ty))) ||
					(!(alTruthy(xaAirTypeValidP(nth(1, ve))))) ||
					alTruthy(xaAirTypeEqP(ty, nth(1, ve)))) &&
				(nth(3, ve) == b) &&
				((nth(4, ve) < 0) || alEqual(alStr(nth(5, ve)), "param"))) {
				return e2u
			} else {
				return xaAirVPushErr(
					e2u,
					fnName,
					blkName,
					nil,
					alCat("valtbl metadata mismatch for block param ", alStr(nm)),
				)
			}
		}()
		b2 := func() any {
			if (alTruthy(xaAirVTypeIsP(ty, "ptr")) ||
				((!(ve == nil)) && alTruthy(xaAirVTypeIsP(nth(1, ve), "ptr")))) {
				return 2
			} else {
				return 0
			}
		}()
		b4 := func() any {
			if (alTruthy(xaAirVHasFactP(facts, "young")) ||
				((!(ve == nil)) && alTruthy(xaAirVHasFactP(nth(2, ve), "young")))) {
				return 4
			} else {
				return 0
			}
		}()
		b16 := func() any {
			if (alTruthy(xaAirVHasFactP(facts, "unique")) ||
				((!(ve == nil)) && alTruthy(xaAirVHasFactP(nth(2, ve), "unique")))) {
				return 16
			} else {
				return 0
			}
		}()
		nmask := (fmask | ((b2 | b4) | b16))
		return xaAirVRegCheckBlkParams(alTail(params), b, valtbl, ns, nmask, fnName, blkName, e3)
	}
}

// Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags.
func xaAirVRegCheckDsts(dsts any, b any, i any, valtbl any, seenDefs any, fmask any, fnName any, blkName any, src any, errs any) any {
	if (dsts == nil) {
		return []any{seenDefs, errs, fmask}
	} else {
		d := alHead(dsts)
		nm := xaAirVDstName(d)
		ty := xaAirVDstType(d)
		e0 := func() any { if (!(alTruthy(xaSbHasP(nm, seenDefs)))) { return errs }; return xaAirVPushErr(errs, fnName, blkName, src, alCat("Duplicate SSA definition of ", alStr(nm))) }()
		ns := func() any { if (!(alTruthy(xaSbHasP(nm, seenDefs)))) { return xaSbPut(nm, []any{ty, b, i}, seenDefs) }; return seenDefs }()
		e1 := func() any {
			if alTruthy(xaAirTypeValidP(ty)) {
				return e0
			} else {
				return xaAirVPushErr(
					e0,
					fnName,
					blkName,
					src,
					xaCat4("Invalid dst type on ", alStr(nm), ": ", formatSexp(ty)),
				)
			}
		}()
		ve := xaAirVValEntry(nm, valtbl)
		e2 := func() any {
			if (ve == nil) {
				return xaAirVPushErr(e1, fnName, blkName, src, alCat("Dst variable missing from valtbl: ", alStr(nm)))
			} else if (((!alTruthy(xaAirTypeValidP(ty))) ||
					(!(alTruthy(xaAirTypeValidP(nth(1, ve))))) ||
					alTruthy(xaAirTypeEqP(ty, nth(1, ve)))) &&
				(nth(3, ve) == b) &&
				(nth(4, ve) == i)) {
				return e1
			} else {
				return xaAirVPushErr(e1, fnName, blkName, src, alCat("valtbl metadata mismatch for dst ", alStr(nm)))
			}
		}()
		b2 := func() any {
			if (alTruthy(xaAirVTypeIsP(ty, "ptr")) ||
				((!(ve == nil)) && alTruthy(xaAirVTypeIsP(nth(1, ve), "ptr")))) {
				return 2
			} else {
				return 0
			}
		}()
		b4 := func() any { if ((!(ve == nil)) && alTruthy(xaAirVHasFactP(nth(2, ve), "young"))) { return 4 }; return 0 }()
		b16 := func() any { if ((!(ve == nil)) && alTruthy(xaAirVHasFactP(nth(2, ve), "unique"))) { return 16 }; return 0 }()
		nmask := (fmask | ((b2 | b4) | b16))
		return xaAirVRegCheckDsts(alTail(dsts), b, i, valtbl, ns, nmask, fnName, blkName, src, e2)
	}
}

// Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations.
func xaAirVCheckUniqueConstDsts(dsts any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if (dsts == nil) {
		return errs
	} else {
		nm := xaAirVDstName(alHead(dsts))
		facts := xaAirVValFacts(nm, valtbl)
		if alTruthy(xaAirVHasFactP(facts, "unique")) {
			return xaAirVCheckUniqueConstDsts(
				alTail(dsts),
				valtbl,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Illegal unique fact on constant/refined value ", alStr(nm)),
				),
			)
		} else {
			return xaAirVCheckUniqueConstDsts(alTail(dsts), valtbl, fnName, blkName, src, errs)
		}
	}
}

// Rejects unique facts attached to destinations of non-allocating instructions.
func xaAirVCheckUniqueNonallocDsts(dsts any, opstr any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if (dsts == nil) {
		return errs
	} else {
		nm := xaAirVDstName(alHead(dsts))
		facts := xaAirVValFacts(nm, valtbl)
		if alTruthy(xaAirVHasFactP(facts, "unique")) {
			return xaAirVCheckUniqueNonallocDsts(
				alTail(dsts),
				opstr,
				valtbl,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Illegal unique fact on non-allocating op ", opstr, " value ", alStr(nm)),
				),
			)
		} else {
			return xaAirVCheckUniqueNonallocDsts(alTail(dsts), opstr, valtbl, fnName, blkName, src, errs)
		}
	}
}

// Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing.
func xaAirVCheckInstsStruct(insts any, i any, n any, b any, seenNonRefine any, blocks any, blkidx any, valtbl any, dataMap any, fnMap any, seenDefs any, fmask any, fnName any, blkName any, privP any, errs any) any {
	if (i >= n) {
		return []any{seenDefs, errs, fmask}
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		args := xaAirInstArgs(inst)
		dsts := xaAirInstDsts(inst)
		facts := xaAirInstFacts(inst)
		attrs := xaAirInstAttrs(inst)
		src := xaAirInstSrc(inst)
		info := xaAirOpInfo(op)
		nargs := xaListLen(args)
		e1 := func() any {
			if (info == nil) {
				return xaAirVPushErr(errs, fnName, blkName, src, alCat("Unknown instruction op ", opstr))
			} else {
				catstr := alStr(nth(1, info))
				minA := nth(2, info)
				maxA := nth(3, info)
				ea := func() any {
					if alEqual(catstr, "op") {
						return errs
					} else {
						return xaAirVPushErr(
							errs,
							fnName,
							blkName,
							src,
							xaCat4("Expected op category \"op\" for ", opstr, ", got ", catstr),
						)
					}
				}()
				eb := func() any {
					if ((nargs >= minA) && ((maxA == nil) || (maxA < 0) || (nargs <= maxA))) {
						return ea
					} else {
						return xaAirVPushErr(
							ea,
							fnName,
							blkName,
							src,
							xaCat5(
								"Arg count mismatch for ",
								opstr,
								": got ",
								alStr(nargs),
								xaCat5(", expected [", alStr(minA), "..", alStr(maxA), "]"),
							),
						)
					}
				}()
				return eb
			}
		}()
		flags := xaAirVOpFlags(info)
		isRefine := (alEqual(opstr, "h.refine") || (!((flags & 4) == 0)))
		e2 := func() any {
			if (alTruthy(isRefine) && alTruthy(seenNonRefine)) {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat("Pinned op ", opstr, " must appear only in the leading prefix of block"),
				)
			} else {
				return e1
			}
		}()
		nextNonRefine := func() any { if alTruthy(isRefine) { return seenNonRefine }; return true }()
		dres := xaAirVRegCheckDsts(dsts, b, i, valtbl, seenDefs, fmask, fnName, blkName, src, e2)
		ns := nth(0, dres)
		e3 := nth(1, dres)
		fmask1 := nth(2, dres)
		isCatchEnt := ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter"))
		b32 := func() any { if alTruthy(isCatchEnt) { return 32 }; return 0 }()
		b64 := func() any { if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) { return 64 }; return 0 }()
		b1 := func() any { if ((!((flags & 96) == 0)) || alEqual(opstr, "h.arena.enter") || alEqual(opstr, "h.arena.exit")) { return 1 }; return 0 }()
		isPtrOp := (alEqual(opstr, "l.alloc") ||
			alEqual(opstr, "l.alloc.fill") ||
			alEqual(opstr, "l.addr") ||
			alEqual(opstr, "l.tag"))
		b2 := func() any { if alTruthy(isPtrOp) { return 2 }; return 0 }()
		b4 := func() any {
			if (alTruthy(isPtrOp) ||
				alTruthy(xaAirVWbOpP(opstr)) ||
				alTruthy(xaAirVHasFactP(facts, "young")) ||
				(alEqual(opstr, "h.refine") && alTruthy(xaAirVArgsHaveYoungFactP(args)))) {
				return 4
			} else {
				return 0
			}
		}()
		b8 := func() any { if alTruthy(xaAirVConsumingOpP(opstr, flags, attrs)) { return 8 }; return 0 }()
		uniqueFactP := xaAirVHasFactP(facts, "unique")
		b16 := func() any { if alTruthy(uniqueFactP) { return 16 }; return 0 }()
		nmask := (fmask1 | ((b1 | b2) | ((b4 | b8) | (b16 | (b32 | b64)))))
		e4a := func() any { if (facts == nil) { return e3 }; return xaAirVCheckFactsList(facts, fnName, blkName, src, alCat("inst ", opstr), e3) }()
		e4 := func() any {
			if (xaAirVGetAttr(attrs, "ret-guard") == nil) {
				return e4a
			} else {
				return xaAirVPushErr(
					e4a,
					fnName,
					blkName,
					src,
					alCat("ret-guard attribute is only valid on tailcall terminators, not ", opstr),
				)
			}
		}()
		e5 := xaAirVCheckOpList(args, blocks, blkidx, valtbl, dataMap, fnName, blkName, src, isCatchEnt, e4)
		e6 := func() any {
			if (alEqual(opstr, "h.const") ||
				alEqual(opstr, "h.refine") ||
				(alTruthy(xaAirVHasImmDataArgP(args)) &&
					(alEqual(opstr, "l.addr") || alEqual(opstr, "l.tag") || alEqual(opstr, "l.copy")))) {
				ea := xaAirVCheckUniqueConstDsts(dsts, valtbl, fnName, blkName, src, e5)
				if alTruthy(uniqueFactP) {
					return xaAirVPushErr(ea, fnName, blkName, src, alCat("Illegal unique fact on ", opstr))
				} else {
					return ea
				}
			} else if (!(alTruthy(xaAirVUniqueAllocInstP(opstr, args, attrs)))) {
				ea := xaAirVCheckUniqueNonallocDsts(dsts, opstr, valtbl, fnName, blkName, src, e5)
				if alTruthy(uniqueFactP) {
					return xaAirVPushErr(
						ea,
						fnName,
						blkName,
						src,
						alCat("Illegal unique fact on non-allocating op ", opstr),
					)
				} else {
					return ea
				}
			} else {
				return e5
			}
		}()
		__th_1 := func() any {
			if alTruthy(isCatchEnt) {
				if ((nargs == 1) && alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref"))) {
					return e6
				} else {
					return xaAirVPushErr(
						e6,
						fnName,
						blkName,
						src,
						"h.catch.enter requires exactly 1 (blk HANDLER) argument",
					)
				}
			} else {
				return e6
			}
		}()
		__th_2 := xaAirVCheckPtrMem(opstr, args, dsts, valtbl, privP, fnName, blkName, src, __th_1)
		__th_3 := xaAirVCheckConstOffset(opstr, args, valtbl, blocks, fnName, blkName, src, __th_2)
		__th_4 := xaAirVCheckAtomic(opstr, flags, args, attrs, valtbl, blocks, fnName, blkName, src, __th_3)
		__th_5 := xaAirVCheckInstTyping(inst, valtbl, blocks, dataMap, fnMap, privP, fnName, blkName, __th_4)
		return xaAirVCheckInstsStruct(
			insts,
			alWrap((i + 1)),
			n,
			b,
			nextNonRefine,
			blocks,
			blkidx,
			valtbl,
			dataMap,
			fnMap,
			ns,
			nmask,
			fnName,
			blkName,
			privP,
			__th_5,
		)
	}
}

// Returns true when every element of a return/parameter type list is tagged `val`.
func xaAirVAllValTypesP(ts any) any {
	if (ts == nil) {
		return true
	} else if alTruthy(xaAirVTypeIsP(alHead(ts), "val")) {
		return xaAirVAllValTypesP(alTail(ts))
	} else {
		return nil
	}
}

// Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes.
func xaAirVRetGuardKindValidP(k any) any {
	return (stringp(k) &&
		(alEqual(k, "any") ||
			alEqual(k, "fix") ||
			alEqual(k, "f64") ||
			alEqual(k, "string") ||
			alEqual(k, "symbol") ||
			alEqual(k, "pair") ||
			alEqual(k, "list") ||
			alEqual(k, "vec") ||
			alEqual(k, "map") ||
			alEqual(k, "closure") ||
			alEqual(k, "slice") ||
			alEqual(k, "pid") ||
			alEqual(k, "i64-vec") ||
			alEqual(k, "f64-vec") ||
			alEqual(k, "f32-vec") ||
			alEqual(k, "i32-vec") ||
			alEqual(k, "u8-vec") ||
			alEqual(k, "number") ||
			alEqual(k, "bigint") ||
			alEqual(k, "future") ||
			alEqual(k, "raw-f64-struct") ||
			alEqual(k, "raw-i64-struct") ||
			alEqual(k, "ext-bytes") ||
			alEqual(k, "mut-bytes")))
}

// Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results.
func xaAirVRtReturnsValP(cname any, fnMap any) any {
	callee := func() any { if (cname == nil) { return nil }; return xaSbGetVal(cname, fnMap) }()
	if (!(callee == nil)) {
		return xaAirVAllValTypesP(xaAirFnRets(callee))
	} else if (!stringp(cname)) {
		return nil
	} else if (alEqual(cname, "rt_call_clo") || alEqual(cname, "rt_call_clo_vec")) {
		return true
	} else if ((alLen(cname) >= 5) && alEqual(alSub(cname, 0, 5), "rt_b_")) {
		return true
	} else {
		return nil
	}
}

// Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
// guard kind and the caller must return exactly one `val` (not var-results).
func xaAirVCheckTailcallRg(rk any, opstr any, fnMap any, fnRets any, fnName any, blkName any, src any, errs any) any {
	curFn := xaSbGetVal(fnName, fnMap)
	vrP := func() any { if (curFn == nil) { return nil }; return xaAirVHasAttrP(xaAirFnAttrs(curFn), "var-results") }()
	if (!alTruthy(xaAirVRetGuardKindValidP(rk))) {
		return xaAirVPushErr(errs, fnName, blkName, src, alCat("Invalid ret-guard kind on ", opstr))
	} else if (alTruthy(vrP) ||
		(!(pairp(fnRets) && (alTail(fnRets) == nil) && alTruthy(xaAirVTypeIsP(alHead(fnRets), "val"))))) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			alCat(opstr, " ret-guard requires single val return signature"),
		)
	} else {
		return errs
	}
}

// Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
// hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
func xaAirVCheckTailcallRets(cname any, creTs any, fnRets any, fnName any, blkName any, src any, opstr any, errs any) any {
	if (alTruthy(xaAirVAllValTypesP(creTs)) &&
		alTruthy(xaAirVAllValTypesP(fnRets)) &&
		(xaListLen(creTs) <= xaListLen(fnRets))) {
		return errs
	} else {
		return xaAirVCheckTypeListsMatch(creTs, fnRets, 0, cname, fnName, blkName, src, opstr, errs)
	}
}

// Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
// hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
func xaAirVCheckTailcallDirect(cname any, callee any, args any, rgA any, valtbl any, fnRets any, fnName any, blkName any, src any, opstr any, errs any) any {
	eb := xaAirVCheckCallSigArgs(
		alTail(args),
		xaAirFnParams(callee),
		0,
		cname,
		valtbl,
		fnName,
		blkName,
		src,
		opstr,
		errs,
	)
	creTs := xaAirFnRets(callee)
	if (!(rgA == nil)) {
		if alTruthy(xaAirVAllValTypesP(creTs)) {
			return eb
		} else {
			return xaAirVPushErr(
				eb,
				fnName,
				blkName,
				src,
				xaCat4(opstr, " to ", cname, " ret-guard callee must return val results"),
			)
		}
	} else {
		return xaAirVCheckTailcallRets(cname, creTs, fnRets, fnName, blkName, src, opstr, eb)
	}
}

// True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
// dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
func xaAirVRtTaggedValNameP(cname any) any {
	return (stringp(cname) &&
		(!(alEqual(cname, "rt_b_error"))) &&
		(alEqual(cname, "rt_call_clo") ||
			alEqual(cname, "rt_call_clo_vec") ||
			((alLen(cname) >= 5) && alEqual(alSub(cname, 0, 5), "rt_b_"))))
}

// Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s.
func xaAirVTailcallValRetMsg(head any, fnRets any) any {
	return alCat(head, func() any { if (fnRets == nil) { return " requires an all-val caller return signature (the caller returns no values)" }; return " requires an all-val caller return signature" }())
}

// Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
// callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
// unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
func xaAirVCheckTailcallTerm(term any, opstr any, args any, valtbl any, fnMap any, fnRets any, fnName any, blkName any, src any, errs any) any {
	xargs := func() any {
		if alEqual(opstr, "tailcall.rt") {
			if (alEqual(xaAirVCalleeName(args), "rt_b_funcall") && pairp(args) && pairp(alTail(args))) {
				return alTail(alTail(args))
			} else {
				return nil
			}
		} else if pairp(args) {
			return alTail(args)
		} else {
			return nil
		}
	}()
	exqw := func() any { if (xargs == nil) { return 0 }; return xaAirVExtraQwordsOps(xargs, valtbl, 0, 0, 0) }()
	ea0 := xaAirVCheckExtraArgs(exqw, opstr, fnName, blkName, src, errs)
	rgA := xaAirVGetAttr(xaAirTermAttrs(term), "ret-guard")
	ea := func() any { if (rgA == nil) { return ea0 }; return xaAirVCheckTailcallRg(alTail(rgA), opstr, fnMap, fnRets, fnName, blkName, src, ea0) }()
	cname := xaAirVCalleeName(args)
	callee := func() any { if (cname == nil) { return nil }; return xaSbGetVal(cname, fnMap) }()
	if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
		if (callee == nil) {
			return ea
		} else {
			return xaAirVCheckTailcallDirect(
				cname,
				callee,
				args,
				rgA,
				valtbl,
				fnRets,
				fnName,
				blkName,
				src,
				opstr,
				ea,
			)
		}
	} else if (alEqual(opstr, "tailcall.rt") && (!(rgA == nil))) {
		if alTruthy(xaAirVRtReturnsValP(cname, fnMap)) {
			return ea
		} else {
			return xaAirVPushErr(
				ea,
				fnName,
				blkName,
				src,
				alCat("tailcall.rt ret-guard target must return tagged val: ", alStr(cname)),
			)
		}
	} else if (alEqual(opstr, "tailcall.rt") && (!(callee == nil))) {
		return xaAirVCheckTailcallRets(cname, xaAirFnRets(callee), fnRets, fnName, blkName, src, opstr, ea)
	} else if ((!(rgA == nil)) || (pairp(fnRets) && alTruthy(xaAirVAllValTypesP(fnRets)))) {
		return ea
	} else if alEqual(opstr, "tailcall.clo") {
		return xaAirVPushErr(ea, fnName, blkName, src, xaAirVTailcallValRetMsg("tailcall.clo", fnRets))
	} else if (alEqual(opstr, "tailcall.rt") && alTruthy(xaAirVRtTaggedValNameP(cname))) {
		return xaAirVPushErr(
			ea,
			fnName,
			blkName,
			src,
			xaAirVTailcallValRetMsg(alCat("tailcall.rt to ", cname), fnRets),
		)
	} else {
		return ea
	}
}

// Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs.
func xaAirVCheckTermStruct(term any, blocks any, blkidx any, valtbl any, dataMap any, fnMap any, fnRets any, fnName any, blkName any, allowLeafBailP any, errs any) any {
	if (term == nil) {
		return xaAirVPushErr(errs, fnName, blkName, nil, "Block is missing a terminator")
	} else {
		op := xaAirTermOp(term)
		opstr := alStr(op)
		args := xaAirTermArgs(term)
		src := xaAirTermSrc(term)
		info := xaAirOpInfo(op)
		nargs := xaListLen(args)
		e1 := func() any {
			if (info == nil) {
				return xaAirVPushErr(errs, fnName, blkName, src, alCat("Unknown terminator op ", opstr))
			} else {
				catstr := alStr(nth(1, info))
				minA := nth(2, info)
				maxA := nth(3, info)
				ea := func() any {
					if alEqual(catstr, "term") {
						return errs
					} else {
						return xaAirVPushErr(
							errs,
							fnName,
							blkName,
							src,
							xaCat4("Expected term category \"term\" for ", opstr, ", got ", catstr),
						)
					}
				}()
				eb := func() any {
					if ((nargs >= minA) && ((maxA == nil) || (maxA < 0) || (nargs <= maxA))) {
						return ea
					} else {
						return xaAirVPushErr(
							ea,
							fnName,
							blkName,
							src,
							xaCat5(
								"Terminator arg count mismatch for ",
								opstr,
								": got ",
								alStr(nargs),
								xaCat5(", expected [", alStr(minA), "..", alStr(maxA), "]"),
							),
						)
					}
				}()
				return eb
			}
		}()
		attrs := xaAirTermAttrs(term)
		e1a := func() any { if (pairp(attrs) && (xaAirVOrdAttrCount(attrs) > 0)) { return xaAirVPushErr(e1, fnName, blkName, src, "Ordering attributes are not valid on terminators") }; return e1 }()
		e2a := xaAirVCheckOpList(args, blocks, blkidx, valtbl, dataMap, fnName, blkName, src, nil, e1a)
		e2 := func() any {
			if ((!alTruthy(xaAirVTailcallOpP(opstr))) &&
				(!(xaAirVGetAttr(xaAirTermAttrs(term), "ret-guard") == nil))) {
				return xaAirVPushErr(
					e2a,
					fnName,
					blkName,
					src,
					alCat("ret-guard attribute is only valid on tailcall terminators, not ", opstr),
				)
			} else {
				return e2a
			}
		}()
		e3 := func() any {
			if alEqual(opstr, "ret") {
				mvc := xaAirVCountMvOps(args, valtbl, 0, 0)
				ea := xaAirVCheckMvCounts(alHead(mvc), alTail(mvc), "ret", fnName, blkName, src, e2)
				return xaAirVCheckRetTypes(
					args,
					fnRets,
					xaAirVHasAttrP(xaAirFnAttrs(xaSbGetVal(fnName, fnMap)), "var-results"),
					0,
					fnName,
					blkName,
					src,
					valtbl,
					ea,
				)
			} else if alEqual(opstr, "h.catch-ret") {
				mvc := xaAirVCountMvOps(args, valtbl, 0, 0)
				ea := xaAirVCheckMvCounts(alHead(mvc), 0, "h.catch-ret", fnName, blkName, src, e2)
				if (alTail(mvc) > 0) {
					return xaAirVPushErr(ea, fnName, blkName, src, "h.catch-ret does not support FP/SIMD operands")
				} else {
					return ea
				}
			} else if alEqual(opstr, "jump") {
				if ((nargs == 1) && alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref"))) {
					return e2
				} else {
					return xaAirVPushErr(e2, fnName, blkName, src, "jump requires single blk-ref argument")
				}
			} else if alEqual(opstr, "br") {
				ea := func() any {
					if (nargs == 3) {
						cty := xaAirVOpType(alHead(args), valtbl)
						if ((!(cty == nil)) && alTruthy(xaAirVTypeIsP(cty, "b1"))) {
							return e2
						} else {
							return xaAirVPushErr(
								e2,
								fnName,
								blkName,
								src,
								alCat("br condition must have type b1, got ", formatSexp(cty)),
							)
						}
					} else {
						return e2
					}
				}()
				if ((nargs == 3) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("blk-ref")) &&
					alEq(xaAirVOpTag(nth(2, args)), alSym("blk-ref"))) {
					return ea
				} else {
					return xaAirVPushErr(ea, fnName, blkName, src, "br requires two blk-ref targets")
				}
			} else if alEqual(opstr, "switch") {
				if pairp(args) {
					sty := xaAirVOpType(alHead(args), valtbl)
					ea := func() any {
						if ((!(sty == nil)) && (alTruthy(xaAirVTypeIsP(sty, "val")) || alTruthy(xaAirVRawIntTypeP(sty)))) {
							return e2
						} else {
							return xaAirVPushErr(
								e2,
								fnName,
								blkName,
								src,
								alCat("switch scrutinee must be val or raw integer, got ", formatSexp(sty)),
							)
						}
					}()
					return xaAirVCheckSwitchArms(alTail(args), map[any]any{}, fnName, blkName, src, ea)
				} else {
					return e2
				}
			} else if alEqual(opstr, "trap") {
				return xaAirVCheckTrapTerm(args, fnName, blkName, src, allowLeafBailP, e2)
			} else if alTruthy(xaAirVTailcallOpP(opstr)) {
				return xaAirVCheckTailcallTerm(term, opstr, args, valtbl, fnMap, fnRets, fnName, blkName, src, e2)
			} else {
				return e2
			}
		}()
		return e3
	}
}

// Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
// `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
func xaAirVCheckBlksStruct(blocks any, b any, nb any, blkidx any, valtbl any, dataMap any, fnMap any, fnRets any, seenDefs any, fmask any, fnName any, privP any, allowLeafBailP any, errs any) any {
	if (b >= nb) {
		return []any{seenDefs, errs, fmask}
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		bid0 := xaSbGetVal(bname, blkidx)
		e1 := func() any { if ((bid0 == nil) || (!(bid0 == b))) { return xaAirVPushErr(errs, fnName, bname, nil, "Block index mismatch in blkidx") }; return errs }()
		pres := xaAirVRegCheckBlkParams(xaAirBlkParams(blk), b, valtbl, seenDefs, fmask, fnName, bname, e1)
		ns1 := nth(0, pres)
		e2 := nth(1, pres)
		fm1 := nth(2, pres)
		ires := xaAirVCheckInstsStruct(
			insts,
			0,
			xaAirVNinsts(insts),
			b,
			nil,
			blocks,
			blkidx,
			valtbl,
			dataMap,
			fnMap,
			ns1,
			fm1,
			fnName,
			bname,
			privP,
			e2,
		)
		ns2 := nth(0, ires)
		fm2 := nth(2, ires)
		__th_1 := ires
		__th_2 := nth(1, __th_1)
		__th_3 := xaAirVCheckTermStruct(
			xaAirBlkTerm(blk),
			blocks,
			blkidx,
			valtbl,
			dataMap,
			fnMap,
			fnRets,
			fnName,
			bname,
			allowLeafBailP,
			__th_2,
		)
		return xaAirVCheckBlksStruct(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			valtbl,
			dataMap,
			fnMap,
			fnRets,
			ns2,
			fm2,
			fnName,
			privP,
			allowLeafBailP,
			__th_3,
		)
	}
}

// Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities.
func xaAirVCapsToMask(caps any, acc any, fnName any, blkName any, src any, errs any) any {
	if (caps == nil) {
		return alCons(acc, errs)
	} else {
		c := alHead(caps)
		if numberp(c) {
			return xaAirVCapsToMask(alTail(caps), (acc | c), fnName, blkName, src, errs)
		} else {
			b := xaAirCapBit(alStr(c))
			if (numberp(b) && (!(b == 0))) {
				return xaAirVCapsToMask(alTail(caps), (acc | b), fnName, blkName, src, errs)
			} else {
				return xaAirVCapsToMask(
					alTail(caps),
					acc,
					fnName,
					blkName,
					src,
					xaAirVPushErr(errs, fnName, blkName, src, alCat("Unknown capability ", alStr(c))),
				)
			}
		}
	}
}

// Verifies each required capability in a list against a function's allowed capability set.
func xaAirVCheckReqCapList(reqs any, allowed any, fnName any, blkName any, src any, ctx any, errs any) any {
	if (reqs == nil) {
		return errs
	} else {
		r := alHead(reqs)
		if numberp(r) {
			if ((r == 0) || alTruthy(xaAirCapAllowedP(r, allowed))) {
				return xaAirVCheckReqCapList(alTail(reqs), allowed, fnName, blkName, src, ctx, errs)
			} else {
				return xaAirVCheckReqCapList(
					alTail(reqs),
					allowed,
					fnName,
					blkName,
					src,
					ctx,
					xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat4("Capability violation in ", ctx, ": requires ", alStr(r)),
					),
				)
			}
		} else if (xaAirCapBit(alStr(r)) == 0) {
			return xaAirVCheckReqCapList(
				alTail(reqs),
				allowed,
				fnName,
				blkName,
				src,
				ctx,
				xaAirVPushErr(errs, fnName, blkName, src, xaCat4("Unknown capability ", alStr(r), " in ", ctx)),
			)
		} else if alTruthy(xaAirCapAllowedP(alStr(r), allowed)) {
			return xaAirVCheckReqCapList(alTail(reqs), allowed, fnName, blkName, src, ctx, errs)
		} else {
			return xaAirVCheckReqCapList(
				alTail(reqs),
				allowed,
				fnName,
				blkName,
				src,
				ctx,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Capability violation in ", ctx, ": requires ", alStr(r)),
				),
			)
		}
	}
}

// Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities.
func xaAirVCheckCapAllowed(req any, allowed any, fnName any, blkName any, src any, ctx any, errs any) any {
	if ((req == nil) || alEqual(req, 0)) {
		return errs
	} else if numberp(allowed) {
		if numberp(req) {
			if ((req == 0) || alTruthy(xaAirCapAllowedP(req, allowed))) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Capability violation in ", ctx, ": requires ", formatSexp(req)),
				)
			}
		} else if pairp(req) {
			mr := xaAirVCapsToMask(req, 0, fnName, blkName, src, errs)
			rmask := alHead(mr)
			e1 := alTail(mr)
			if ((rmask == 0) || alTruthy(xaAirCapAllowedP(rmask, allowed))) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					xaCat4("Capability violation in ", ctx, ": requires ", formatSexp(req)),
				)
			}
		} else {
			rmask := xaAirCapBit(alStr(req))
			if ((rmask == nil) || (rmask == 0)) {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Unknown capability ", alStr(req), " in ", ctx),
				)
			} else if alTruthy(xaAirCapAllowedP(rmask, allowed)) {
				return errs
			} else {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Capability violation in ", ctx, ": requires ", alStr(req)),
				)
			}
		}
	} else if pairp(req) {
		return xaAirVCheckReqCapList(req, allowed, fnName, blkName, src, ctx, errs)
	} else {
		if (xaAirCapBit(alStr(req)) == 0) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				xaCat4("Unknown capability ", alStr(req), " in ", ctx),
			)
		} else if alTruthy(xaAirCapAllowedP(alStr(req), allowed)) {
			return errs
		} else {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				xaCat4("Capability violation in ", ctx, ": requires ", alStr(req)),
			)
		}
	}
}

// Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities.
func xaAirVCheckAttrCaps(attrs any, allowed any, fnName any, blkName any, src any, opstr any, errs any, hasCap any) any {
	if (attrs == nil) {
		return alCons(hasCap, errs)
	} else {
		a := alHead(attrs)
		if (pairp(a) && alEqual(alStr(alHead(a)), "cap") && pairp(alTail(a))) {
			e1 := xaAirVCheckCapAllowed(nth(1, a), allowed, fnName, blkName, src, opstr, errs)
			return xaAirVCheckAttrCaps(alTail(attrs), allowed, fnName, blkName, src, opstr, e1, true)
		} else if (pairp(a) && alEqual(alStr(alHead(a)), "caps")) {
			e1 := xaAirVCheckCapAllowed(alTail(a), allowed, fnName, blkName, src, opstr, errs)
			return xaAirVCheckAttrCaps(
				alTail(attrs),
				allowed,
				fnName,
				blkName,
				src,
				opstr,
				e1,
				alOr(hasCap, func() any { return (!(alTail(a) == nil)) }),
			)
		} else {
			return xaAirVCheckAttrCaps(alTail(attrs), allowed, fnName, blkName, src, opstr, errs, hasCap)
		}
	}
}

// `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
// target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
// no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
func xaAirVEffAdd(acc any, op any, args any, attrs any, fnMap any) any {
	if alEq(acc, alSym("unk")) {
		return acc
	} else {
		opstr := alStr(op)
		cn := xaAirVCalleeName(args)
		dep := xaAirVEffDep(opstr, args, fnMap)
		pa := xaAirVGetAttr(attrs, "pure")
		am := xaAirVCapMinus(xaAirVAttrsReqMask(attrs, 0), xaAirVCloDeclMask(opstr, args, fnMap))
		ext := func() any { if (alEqual(opstr, "h.clo.new") && (!alTruthy(xaAirVDynThunkP(cn)))) { return xaAirVCloExt(cn, fnMap) }; return nil }()
		if ((dep == nil) && alTruthy(xaAirVCallOpP(opstr)) && stringp(cn)) {
			return alSym("unk")
		} else {
			return alCons(((alHead(acc) | xaAirVReqMask(xaAirVOpExtraCap(xaAirOpInfo(op)), 0)) | ((am | xaAirVReqMask(func() any { if (ext == nil) { return nil }; return nth(2, ext) }(), 0)) | func() any {
				if ((alEqual(opstr, "call.clo") || alEqual(opstr, "tailcall.clo") || alEqual(opstr, "h.mv.call")) &&
					((pa == nil) || (alTail(pa) == nil))) {
					return 256
				} else {
					return 0
				}
			}())), func() any { if (dep == nil) { return alTail(acc) }; return alCons(dep, alTail(acc)) }())
		}
	}
}

// `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add).
func xaAirVEffInsts(insts any, i any, n any, fnMap any, acc any) any {
	if (alEq(acc, alSym("unk")) || (i >= n)) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaAirVEffInsts(
			insts,
			alWrap((i + 1)),
			n,
			fnMap,
			xaAirVEffAdd(acc, xaAirInstOp(ins), xaAirInstArgs(ins), xaAirInstAttrs(ins), fnMap),
		)
	}
}

// `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk.
func xaAirVEffBlks(blocks any, b any, nb any, fnMap any, acc any) any {
	if (alEq(acc, alSym("unk")) || (b >= nb)) {
		return acc
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		a1 := xaAirVEffInsts(insts, 0, xaAirVNinsts(insts), fnMap, acc)
		tm := xaAirBlkTerm(blk)
		return xaAirVEffBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			fnMap,
			func() any { if (tm == nil) { return a1 }; return xaAirVEffAdd(a1, xaAirTermOp(tm), xaAirTermArgs(tm), xaAirTermAttrs(tm), fnMap) }(),
		)
	}
}

// Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask.
func xaAirVCheckOpCapsEff(op any, args any, attrs any, src any, privP any, fnCaps any, fnMap any, fnName any, blkName any, usedEff any, errs any) any {
	opstr := alStr(op)
	info := xaAirOpInfo(op)
	opEff := xaAirVOpEff(info)
	opFlags := xaAirVOpFlags(info)
	aeres := xaAirVAttrEffMask(attrs, 0, nil)
	hasAttrEff := alHead(aeres)
	attrEff := alTail(aeres)
	extraCap := xaAirVOpExtraCap(info)
	ffiI2pP := func() any {
		ca := xaAirVGetAttr(attrs, "cap")
		return alAnd(
			(!(ca == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(alTail(ca)), "ffi"),
					func() any {
						return alOr(
							alEqual(opstr, "l.i64.to.ptr"),
							func() any {
								return alOr(
									alEqual(opstr, "call.ext"),
									func() any {
										return alAnd(
											alEqual(opstr, "l.sym.addr"),
											func() any {
												return alAnd(
													pairp(args),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
															func() any {
																return func() any {
																	sn := alStr(xaAirVOpArg1(alHead(args)))
																	return alAnd((alLen(sn) >= 11), func() any { return stringEqAt(sn, 0, "__alien_cb_") })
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
	}()
	e0 := func() any {
		if ((privP == nil) && (ffiI2pP == nil) && (!((opFlags & 1024) == 0))) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				alCat("Privileged op ", alCat(opstr, " requires privileged module")),
			)
		} else {
			return errs
		}
	}()
	e1 := func() any {
		if alTruthy(privP) {
			return e0
		} else {
			ea := xaAirVCheckCapAllowed(extraCap, fnCaps, fnName, blkName, src, opstr, e0)
			cr := xaAirVCheckAttrCaps(
				attrs,
				xaAirVAttrAllowed(opstr, args, fnCaps, fnMap),
				fnName,
				blkName,
				src,
				opstr,
				ea,
				nil,
			)
			hasCap := alHead(cr)
			eb := alTail(cr)
			ec := func() any {
				if (alEqual(opstr, "l.sys") && (hasCap == nil)) {
					return xaAirVPushErr(
						eb,
						fnName,
						blkName,
						src,
						"l.sys requires explicit (cap ...) attribute in non-privileged module",
					)
				} else {
					return eb
				}
			}()
			if (alEqual(opstr, "call.clo") || alEqual(opstr, "tailcall.clo") || alEqual(opstr, "h.mv.call")) {
				pa := xaAirVGetAttr(attrs, "pure")
				if ((!(pa == nil)) && (!(alTail(pa) == nil))) {
					return ec
				} else {
					return xaAirVCheckCapAllowed("dyn", fnCaps, fnName, blkName, src, opstr, ec)
				}
			} else if alEqual(opstr, "h.clo.new") {
				cname := xaAirVCalleeName(args)
				local := xaAirVCloLocal(cname, fnMap)
				ext := xaAirVCloExt(cname, fnMap)
				if ((alTruthy(local) || alTruthy(ext)) && (!alTruthy(xaAirVDynThunkP(cname)))) {
					return xaAirVCheckCapAllowed(
						func() any { if alTruthy(local) { return xaAirVFnEffCaps(cname, local, fnMap) }; return nth(2, ext) }(),
						fnCaps,
						fnName,
						blkName,
						src,
						xaCat3(opstr, " ", cname),
						ec,
					)
				} else {
					return ec
				}
			} else {
				return ec
			}
		}
	}()
	rgA := xaAirVGetAttr(attrs, "ret-guard")
	rgTrap := func() any { if ((!(rgA == nil)) && (!(alEqual(alTail(rgA), "any")))) { return 32 }; return 0 }()
	if alTruthy(xaAirVCallOpP(opstr)) {
		cname := xaAirVCalleeName(args)
		isNontail := (alEqual(opstr, "call") || alEqual(opstr, "call.u"))
		callTrap := (func() any { if alTruthy(isNontail) { return 32 }; return 0 }() | rgTrap)
		callee := func() any { if (cname == nil) { return nil }; return xaSbGetVal(cname, fnMap) }()
		recDiv := func() any { if alEqual(cname, fnName) { return 64 }; return 0 }()
		if (callee == nil) {
			return alCons((((usedEff | opEff) | attrEff) | callTrap), e1)
		} else {
			ceff := func() any {
				ce := xaAirFnEffects(callee)
				if (ce == nil) {
					return 0
				} else {
					return ce
				}
			}()
			u2 := ((((usedEff | ceff) | attrEff) | callTrap) | recDiv)
			e2 := func() any {
				if alTruthy(privP) {
					return e1
				} else {
					return xaAirVCheckCapAllowed(
						xaAirVFnEffCaps(cname, callee, fnMap),
						fnCaps,
						fnName,
						blkName,
						src,
						xaCat3(opstr, " ", cname),
						e1,
					)
				}
			}()
			return alCons(u2, e2)
		}
	} else if (alEqual(opstr, "call.rt") || alEqual(opstr, "tailcall.rt")) {
		callTrap := (func() any { if alEqual(opstr, "call.rt") { return 32 }; return 0 }() | rgTrap)
		u1 := func() any { if (alTruthy(privP) && alTruthy(hasAttrEff)) { return ((usedEff | attrEff) | callTrap) }; return (((usedEff | opEff) | attrEff) | callTrap) }()
		return alCons(u1, e1)
	} else if (alEqual(opstr, "call.clo") || alEqual(opstr, "h.mv.call")) {
		return alCons((((usedEff | opEff) | attrEff) | 32), e1)
	} else {
		return alCons((((usedEff | opEff) | attrEff) | rgTrap), e1)
	}
}

// Accumulates effect masks and checks privilege/capability rules across all instructions in a block.
func xaAirVCapsEffInsts(insts any, i any, n any, privP any, fnCaps any, fnMap any, fnName any, blkName any, usedEff any, errs any) any {
	if (i >= n) {
		return alCons(usedEff, errs)
	} else {
		inst := xaAirVInstAt(insts, i)
		res := xaAirVCheckOpCapsEff(
			xaAirInstOp(inst),
			xaAirInstArgs(inst),
			xaAirInstAttrs(inst),
			xaAirInstSrc(inst),
			privP,
			fnCaps,
			fnMap,
			fnName,
			blkName,
			usedEff,
			errs,
		)
		return xaAirVCapsEffInsts(
			insts,
			alWrap((i + 1)),
			n,
			privP,
			fnCaps,
			fnMap,
			fnName,
			blkName,
			alHead(res),
			alTail(res),
		)
	}
}

// Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators.
func xaAirVCapsEffBlks(blocks any, b any, nb any, privP any, fnCaps any, fnMap any, fnName any, usedEff any, errs any) any {
	if (b >= nb) {
		return alCons(usedEff, errs)
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		r1 := xaAirVCapsEffInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			privP,
			fnCaps,
			fnMap,
			fnName,
			bname,
			usedEff,
			errs,
		)
		term := xaAirBlkTerm(blk)
		r2 := func() any {
			if (term == nil) {
				return r1
			} else {
				return xaAirVCheckOpCapsEff(
					xaAirTermOp(term),
					xaAirTermArgs(term),
					xaAirTermAttrs(term),
					xaAirTermSrc(term),
					privP,
					fnCaps,
					fnMap,
					fnName,
					bname,
					alHead(r1),
					alTail(r1),
				)
			}
		}()
		return xaAirVCapsEffBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			privP,
			fnCaps,
			fnMap,
			fnName,
			alHead(r2),
			alTail(r2),
		)
	}
}

// Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge).
func xaAirVHasBackEdgeSuccs(succs any, predRpo any, rpoNum any) any {
	if (succs == nil) {
		return nil
	} else {
		srpo := xaSbGetVal(alHead(succs), rpoNum)
		if ((!(srpo == nil)) && (srpo <= predRpo)) {
			return true
		} else {
			return xaAirVHasBackEdgeSuccs(alTail(succs), predRpo, rpoNum)
		}
	}
}

// Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total).
func xaAirVHasBackEdgeP(rpo any, succsM any, rpoNum any) any {
	if (rpo == nil) {
		return nil
	} else {
		b := alHead(rpo)
		brpo := xaSbGetVal(b, rpoNum)
		succs := xaSbGetVal(b, succsM)
		if ((!(succs == nil)) && alTruthy(xaAirVHasBackEdgeSuccs(succs, brpo, rpoNum))) {
			return true
		} else {
			return xaAirVHasBackEdgeP(alTail(rpo), succsM, rpoNum)
		}
	}
}

// Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold.
func xaAirVCheckCapsAndEffects(fn any, modAttrs any, allowPrivP any, fnMap any, rpo any, succsM any, rpoNum any, errs any) any {
	fnName := xaAirFnName(fn)
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	privP := alAnd(allowPrivP, func() any { return xaAirVHasAttrP(modAttrs, "privileged") })
	fnCaps := xaAirFnCaps(fn)
	declEff := func() any {
		de := xaAirFnEffects(fn)
		if (de == nil) {
			return 0
		} else {
			return de
		}
	}()
	res := xaAirVCapsEffBlks(blocks, 0, nb, privP, fnCaps, fnMap, fnName, 0, errs)
	loopDiv := func() any {
		if ((xaAirVHasAttrP(xaAirFnAttrs(fn), "total") == nil) &&
			alTruthy(xaAirVHasBackEdgeP(rpo, succsM, rpoNum))) {
			return 64
		} else {
			return 0
		}
	}()
	usedEff := (alHead(res) | loopDiv)
	e1 := alTail(res)
	if ((usedEff & declEff) == usedEff) {
		return e1
	} else {
		missing := alWrap(((usedEff | declEff) - declEff))
		return xaAirVPushErr(
			e1,
			fnName,
			nil,
			nil,
			xaCat4(
				"Effect summary mismatch: declared mask ",
				alStr(declEff),
				" does not cover used effects ",
				alCat(alStr(usedEff), alCat(" (missing bits ", alCat(alStr(missing), ")"))),
			),
		)
	}
}

// Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
// Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
func xaAirVVerifyFnOpts(fn any, modAttrs any, fnMap any, dataMap any, allowPrivP any) any {
	return xaAirVVerifyFnOpts2(fn, modAttrs, fnMap, dataMap, allowPrivP, nil)
}

// Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
// `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
func xaAirVVerifyFnOpts2(fn any, modAttrs any, fnMap any, dataMap any, allowPrivP any, allowLeafBailP any) any {
	fnName := xaAirFnName(fn)
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	valtbl := xaAirFnValtbl(fn)
	blkidx := xaAirFnBlkidx(fn)
	fparams := xaAirFnParams(fn)
	frets := xaAirFnRets(fn)
	orderedVars := xaAirVOrderedVars(fn)
	privP := alAnd(allowPrivP, func() any { return xaAirVHasAttrP(modAttrs, "privileged") })
	fattrs := xaAirFnAttrs(fn)
	e0 := xaAirVCheckFnParams(fparams, map[any]any{}, fnName, nil)
	e0p := xaAirVCheckExtraArgs(
		xaAirVExtraQwordsParams(fparams, 0, 0, 0),
		"Function parameters",
		fnName,
		nil,
		nil,
		e0,
	)
	e0a := func() any { if ((privP == nil) && alTruthy(xaAirVHasAttrP(fattrs, "noguard"))) { return xaAirVPushErr(e0p, fnName, nil, nil, "Function attr noguard requires privileged module") }; return e0p }()
	e0t := func() any { if ((privP == nil) && alTruthy(xaAirVHasAttrP(fattrs, "no-tc"))) { return xaAirVPushErr(e0a, fnName, nil, nil, "Function attr no-tc requires privileged module") }; return e0a }()
	e0b := func() any { if ((privP == nil) && alTruthy(xaAirVHasAttrP(fattrs, "entry"))) { return xaAirVPushErr(e0t, fnName, nil, nil, "Function attr entry requires privileged module") }; return e0t }()
	e0c := func() any {
		if ((privP == nil) &&
			(alTruthy(xaAirVHasAttrP(fattrs, "hw-sha1")) || alTruthy(xaAirVHasAttrP(fattrs, "a64-aead-hw")))) {
			return xaAirVPushErr(
				e0b,
				fnName,
				nil,
				nil,
				"Function attr hw-sha1/a64-aead-hw requires privileged module",
			)
		} else {
			return e0b
		}
	}()
	e1a := xaAirVCheckFnRets(frets, 0, fnName, e0c)
	rmvc := xaAirVCountMvTypes(frets, 0, 0)
	e1b := func() any {
		if (alTruthy(xaAirVHasAttrP(fattrs, "var-results")) &&
			(!(alEqual(frets, []any{"val", "val", "val", "val", "val", "val", "val", "val"})))) {
			return xaAirVPushErr(
				e1a,
				fnName,
				nil,
				nil,
				"Function attr var-results requires eight val result slots",
			)
		} else {
			return e1a
		}
	}()
	e1 := xaAirVCheckMvCounts(
		alHead(rmvc),
		alTail(rmvc),
		"Function return signature",
		fnName,
		nil,
		nil,
		e1b,
	)
	if (nb <= 0) {
		errs := reverse(xaAirVPushErr(e1, fnName, nil, nil, "Function has no basic blocks"))
		return []any{(errs == nil), errs}
	} else {
		blk0 := xaAirVBlkAt(blocks, 0)
		e2 := xaAirVCheckEntryParamsLoop(fparams, xaAirBlkParams(blk0), 0, fnName, xaAirBlkName(blk0), e1)
		featMask0 := xaAirVParamsFeatMask(fparams, valtbl, 0)
		sres := xaAirVCheckBlksStruct(
			blocks,
			0,
			nb,
			blkidx,
			valtbl,
			dataMap,
			fnMap,
			frets,
			map[any]any{},
			featMask0,
			fnName,
			privP,
			allowLeafBailP,
			e2,
		)
		seenDefs := nth(0, sres)
		e3 := nth(1, sres)
		featMask := nth(2, sres)
		e4 := xaAirVCheckValtblEntries(orderedVars, valtbl, seenDefs, fnName, e3)
		e5 := xaAirVCheckUniqueConstValtblBlks(orderedVars, valtbl, blocks, fnName, e4)
		cfg := xaAirVBuildCfgOpts(
			blocks,
			0,
			nb,
			blkidx,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			(!((featMask & 32) == 0)),
		)
		edgesM := nth(0, cfg)
		succsM := nth(1, cfg)
		predsM := nth(2, cfg)
		inEdgesM := nth(3, cfg)
		htargetsM := nth(4, cfg)
		s0 := xaSbGetVal(0, succsM)
		rpo := xaAirVDfsRpoLoop([]any{alCons(0, s0)}, xaSbPut(0, true, map[any]any{}), nil, succsM)
		rpoNum := xaAirVBuildRpoNum(rpo, 0, map[any]any{})
		idom := xaAirVComputeIdomLoop(rpo, predsM, xaSbPut(0, 0, map[any]any{}), rpoNum)
		e6 := xaAirVCheckDomBlks(blocks, 0, nb, rpoNum, valtbl, idom, htargetsM, fnName, e5)
		usesM := func() any { if (!((featMask & 24) == 0)) { return xaAirVCountFnUses(blocks, 0, nb, valtbl, map[any]any{}) }; return map[any]any{} }()
		e7 := xaAirVCheckUniqueBlksUses(blocks, 0, nb, inEdgesM, valtbl, usesM, fnName, e6)
		rres := func() any { if ((e7 == nil) && ((featMask & 97) == 0)) { return alCons(map[any]any{}, e7) }; return xaAirVCheckRegionsCfg(fn, orderedVars, (!((featMask & 1) == 0)), succsM, e7) }()
		rstackM := alHead(rres)
		e8 := alTail(rres)
		doYoungWb := alOr(allowPrivP, func() any { return (!((featMask & 4) == 0)) })
		doP1 := alOr(allowPrivP, func() any { return (!((featMask & 2) == 0)) })
		hptrs := func() any { if alTruthy(doYoungWb) { return xaAirVComputeHeapPtrs(blocks, edgesM) }; return map[any]any{} }()
		e9 := func() any { if alTruthy(doYoungWb) { return xaAirVCheckYoungAndWb(fn, rpo, rpoNum, succsM, inEdgesM, hptrs, fnMap, privP, orderedVars, e8) }; return e8 }()
		e10 := xaAirVCheckP1AndAllocExt(
			fn,
			rpoNum,
			rstackM,
			dataMap,
			fnMap,
			privP,
			orderedVars,
			doP1,
			doYoungWb,
			e9,
		)
		e11 := func() any { if (!((featMask & 8) == 0)) { return xaAirVCheckConsumeUses(fn, rpoNum, rstackM, orderedVars, usesM, e10) }; return e10 }()
		e12 := xaAirVCheckCapsAndEffects(fn, modAttrs, allowPrivP, fnMap, rpo, succsM, rpoNum, e11)
		errs := reverse(e12)
		return []any{(errs == nil), errs}
	}
}

// Verifies a single AIR function with privileged mode enabled and an empty static data map.
func xaAirVerifyFn(fn any, modAttrs any, fnMap any) any {
	return xaAirVVerifyFnOpts(fn, modAttrs, fnMap, map[any]any{}, true)
}

// Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads.
func xaAirVBuildDataMapOpts(dataList any, dataMap any, privP any, errs any) any {
	if (dataList == nil) {
		return alCons(dataMap, errs)
	} else {
		d := alHead(dataList)
		lbl := alStr(nth(0, d))
		kind := alStr(nth(1, d))
		hasPl := (pairp(alTail(d)) && pairp(alTail(alTail(d))))
		payload := func() any { if alTruthy(hasPl) { return nth(2, d) }; return nil }()
		e1 := func() any { if (!(alTruthy(xaSbHasP(lbl, dataMap)))) { return errs }; return xaAirVPushErr(errs, "<module>", nil, nil, alCat("Duplicate data label ", lbl)) }()
		e2 := func() any { if (alTruthy(xaAirDataKindValidP(kind)) || alTruthy(xaAirTypeValidP(kind))) { return e1 }; return xaAirVPushErr(e1, "<module>", nil, nil, xaCat4("Invalid data kind ", kind, " on ", lbl)) }()
		e3 := func() any { if ((hasPl == nil) || alTruthy(xaAirVDataPayloadOkP(kind, payload))) { return e2 }; return xaAirVPushErr(e2, "<module>", nil, nil, xaCat4("Invalid ", kind, " data payload on ", lbl)) }()
		e4 := func() any {
			if ((privP == nil) && alEqual(kind, "raw")) {
				return xaAirVPushErr(
					e3,
					"<module>",
					nil,
					nil,
					alCat("Raw data section requires privileged module on ", lbl),
				)
			} else {
				return e3
			}
		}()
		return xaAirVBuildDataMapOpts(alTail(dataList), xaSbPut(lbl, kind, dataMap), privP, e4)
	}
}

// Builds the module static-data kind map with privileged data kinds enabled by default.
func xaAirVBuildDataMap(dataList any, dataMap any, errs any) any {
	return xaAirVBuildDataMapOpts(dataList, dataMap, true, errs)
}

// Builds the module's function lookup table while rejecting duplicate function names.
func xaAirVBuildFnMap(funcs any, fnMap any, errs any) any {
	if (funcs == nil) {
		return alCons(fnMap, errs)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		if (!(alTruthy(xaSbHasP(nm, fnMap)))) {
			return xaAirVBuildFnMap(alTail(funcs), xaSbPut(nm, fn, fnMap), errs)
		} else {
			return xaAirVBuildFnMap(
				alTail(funcs),
				fnMap,
				xaAirVPushErr(errs, nm, nil, nil, "Duplicate function name in module"),
			)
		}
	}
}

// Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases.
func xaAirVReservedEntryLblP(lbl any) any {
	return (alEqual(lbl, "_start") || alEqual(lbl, "rt_gc_entry") || alEqual(lbl, "xa_init_program"))
}

// Validates exported (entry ...) alias names against duplicates, function names, and reserved labels.
func xaAirVCheckEntryNamesLoop(xs any, fnName any, fnMap any, seenAliases any, errs any) any {
	if (xs == nil) {
		return alCons(seenAliases, errs)
	} else {
		x := alHead(xs)
		if (stringp(x) || symbolp(x)) {
			anm := func() any { if stringp(x) { return x }; return alStr(x) }()
			e1 := func() any { if (!(alTruthy(xaSbHasP(anm, seenAliases)))) { return errs }; return xaAirVPushErr(errs, fnName, nil, nil, alCat("Duplicate entry alias ", anm)) }()
			e2 := func() any { if (!(alTruthy(xaSbHasP(anm, fnMap)))) { return e1 }; return xaAirVPushErr(e1, fnName, nil, nil, alCat("Entry alias collides with function name ", anm)) }()
			e3 := func() any { if (xaAirVReservedEntryLblP(anm) == nil) { return e2 }; return xaAirVPushErr(e2, fnName, nil, nil, alCat("Entry alias collides with reserved label ", anm)) }()
			nsa := func() any { if (!(alTruthy(xaSbHasP(anm, seenAliases)))) { return xaSbPut(anm, true, seenAliases) }; return seenAliases }()
			return xaAirVCheckEntryNamesLoop(alTail(xs), fnName, fnMap, nsa, e3)
		} else if (pairp(x) && alTruthy(xaAirProperListP(x))) {
			return xaAirVCheckEntryNamesLoop(xaAppendFast(x, alTail(xs)), fnName, fnMap, seenAliases, errs)
		} else {
			return xaAirVCheckEntryNamesLoop(alTail(xs), fnName, fnMap, seenAliases, errs)
		}
	}
}

// Scans a function's attribute list to verify all (entry ...) alias declarations.
func xaAirVCheckFnEntryAliases(attrs any, fnName any, fnMap any, seenAliases any, errs any) any {
	if (attrs == nil) {
		return alCons(seenAliases, errs)
	} else {
		it := alHead(attrs)
		if (pairp(it) && alEqual(stringDowncase(alStr(alHead(it))), "entry") && pairp(alTail(it))) {
			res := xaAirVCheckEntryNamesLoop(alTail(it), fnName, fnMap, seenAliases, errs)
			return xaAirVCheckFnEntryAliases(alTail(attrs), fnName, fnMap, alHead(res), alTail(res))
		} else {
			return xaAirVCheckFnEntryAliases(alTail(attrs), fnName, fnMap, seenAliases, errs)
		}
	}
}

// Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module.
func xaAirVCheckAllEntryAliases(funcs any, fnMap any, seenAliases any, errs any) any {
	if (funcs == nil) {
		return errs
	} else {
		fn := alHead(funcs)
		res := xaAirVCheckFnEntryAliases(xaAirFnAttrs(fn), xaAirFnName(fn), fnMap, seenAliases, errs)
		return xaAirVCheckAllEntryAliases(alTail(funcs), fnMap, alHead(res), alTail(res))
	}
}

// Verifies every function in a module sequentially and accumulates all verifier diagnostics.
func xaAirVVerifyFuncsLoop(funcs any, modAttrs any, fnMap any, dataMap any, allowPrivP any, accErrs any) any {
	if (funcs == nil) {
		return accErrs
	} else {
		res := xaAirVVerifyFnOpts(alHead(funcs), modAttrs, fnMap, dataMap, allowPrivP)
		ferrs := nth(1, res)
		return xaAirVVerifyFuncsLoop(
			alTail(funcs),
			modAttrs,
			fnMap,
			dataMap,
			allowPrivP,
			xaRevPrepend(ferrs, accErrs),
		)
	}
}

// Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance.
func xaAirVerifyModOpts(mod any, allowPrivP any) any {
	return xaAirVerifyModExtOpts(mod, allowPrivP, nil)
}

// Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
// backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
func xaAirVerifyModExtOpts(mod any, allowPrivP any, extSigs any) any {
	funcs := xaAirModFuncs(mod)
	modAttrs := xaAirModAttrs(mod)
	dataList := xaAirModData(mod)
	ep := func() any { if ((allowPrivP == nil) && alTruthy(xaAirVHasAttrP(modAttrs, "privileged"))) { return []any{alCat("[AIR verify] ", alCat(alStr(xaAirModName(mod)), ": Module declares privileged attr without allow-privileged-p"))} }; return nil }()
	modPrivP := alAnd(allowPrivP, func() any { return xaAirVHasAttrP(modAttrs, "privileged") })
	dmRes := xaAirVBuildDataMapOpts(dataList, map[any]any{}, modPrivP, ep)
	dataMap := alHead(dmRes)
	e0 := alTail(dmRes)
	fmRes := xaAirVBuildFnMap(funcs, map[any]any{}, e0)
	fnMap0 := func() any { if alTruthy(extSigs) { return alPut(alHead(fmRes), alSym("xa-verify-extern-sigs"), extSigs) }; return alHead(fmRes) }()
	fnMap := xaAirVAttachEffCaps(funcs, fnMap0, modPrivP)
	e1 := alTail(fmRes)
	e1b := xaAirVCheckAllEntryAliases(funcs, fnMap, map[any]any{}, e1)
	e2 := xaAirWproofVerifyMod(
		funcs,
		xaAirVVerifyFuncsLoop(funcs, modAttrs, fnMap, dataMap, allowPrivP, e1b),
	)
	abiErr := xaAirW13bVerifyAbiMod(mod)
	e3 := func() any { if (abiErr == nil) { return e2 }; return alCons(alCat("[AIR verify] ", alCat(alStr(xaAirModName(mod)), alCat(": ", abiErr))), e2) }()
	errs := reverse(e3)
	return []any{(errs == nil), errs}
}

// Public entry point verifying an unprivileged air-mod record.
func xaAirVerifyMod(mod any) any {
	return xaAirVerifyModOpts(mod, nil)
}

// Parses and verifies textual AIR source as an unprivileged module.
func xaAirVerifyStr(src any) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		return []any{nil, []any{alTail(pr)}}
	} else {
		return xaAirVerifyMod(alTail(pr))
	}
}

// Parses and verifies textual AIR source with privileged module features permitted.
func xaAirVerifyStrPriv(src any) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		return []any{nil, []any{alTail(pr)}}
	} else {
		return xaAirVerifyModOpts(alTail(pr), true)
	}
}

// True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol).
// local
func xaAirR12fsTag0StrIv(iv []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		at := xaAirInstAttrs(alVecRef(iv, i))
		bad := alAnd(
			xaAirVHasAttrP(at, "tag0"),
			func() any {
				return (pairp(alHead(at)) && (!stringp(alHead(alHead(at)))))
			},
		)
		if alTruthy(bad) {
			return nil
		} else {
			return xaAirR12fsTag0StrIv(iv, alWrap((i + 1)), n)
		}
	}
}

// Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests.
func xaAirOptR12UnboxFixSelText(src string) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		f := alHead(xaAirModFuncs(m))
		f1 := xaAirOptR12UnboxFixSelFn(f)
		m1 := xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{f1}, xaAirModAttrs(m))
		vr := xaAirVerifyMod(m1)
		b0 := alVecRef(xaAirFnBlocks(f1), 0)
		iv := xaAirBlkInsts(b0)
		return []any{alHead(vr), xaAirR12fsTag0StrIv(iv, 0, alLen(iv)), xaAirPrintMod(m1)}
	}
}

// Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`.
// local
func xaAirR7mTagMl(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		return xaAirR7mTagMl(
			alTail(fns),
			alCons(xaAirMkFn(
				xaAirFnName(f),
				xaAirFnParams(f),
				xaAirFnRets(f),
				xaAirFnEffects(f),
				xaAirFnCaps(f),
				xaAirFnBlocks(f),
				xaAirFnValtbl(f),
				xaAirFnValord(f),
				xaAirFnBlkidx(f),
				alCons("mod-local", xaAirFnAttrs(f)),
			), acc),
		)
	}
}

// Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`.
func xaAirR7mDeadPtwText(src string) any {
	pr := xaAirParseStr(src)
	if (alHead(pr) == nil) {
		panic(alTail(pr))
	} else {
		m := alTail(pr)
		fns := xaAirR7mTagMl(xaAirModFuncs(m), nil)
		ptwM := xaAirR3PtwTwinsMap(fns)
		wrM := xaAirR7mPtwWrappers(mapKeys(ptwM), ptwM, map[any]any{})
		dm := xaAirR7mDeadPtwMapData(fns, ptwM, xaAirModData(m))
		return []any{mapKeys(wrM), mapKeys(dm)}
	}
}

