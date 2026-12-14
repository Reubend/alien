// [Alien pure view (go) | 248 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }

// Finds the instruction index defining SSA variable `nm` in `insts`, or -1.
func xaAirIpaFindDefIdx(insts any, i int64, n int64, nm any) any {
	if (i >= n) {
		return -1
	} else if alEqual(xaAirSroaDst1(alVecRef(insts, i)), nm) {
		return i
	} else {
		return xaAirIpaFindDefIdx(insts, alWrap((i + 1)), n, nm)
	}
}

// Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil.
func xaAirIpaConstSymOf(opnd any, fn any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		ve := alGet(xaAirFnValtbl(fn), xaAirVOpArg1(opnd))
		if ((ve == nil) || (!(alEqual(nth(5, ve), "h.const")))) {
			return nil
		} else {
			ins := alVecRef(xaAirBlkInsts(alVecRef(xaAirFnBlocks(fn), nth(3, ve))), nth(4, ve))
			args := xaAirInstArgs(ins)
			if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}
	}
}

// Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
// have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
func xaAirIpaScanRawStores(insts any, i int64, end int64, pnm any, nf int64, fty any, fn any, symNm any, slots any, dels any, scnt int64) any {
	if (i >= end) {
		if ((!(symNm == nil)) && (alLen(slots) == nf) && (scnt == alWrap((nf + 1)))) {
			return []any{symNm, slots, dels, scnt}
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		pUsed := xaAirIpaOpsRefP(args, alPut(map[any]any{}, pnm, true))
		if (!alTruthy(pUsed)) {
			return xaAirIpaScanRawStores(insts, alWrap((i + 1)), end, pnm, nf, fty, fn, symNm, slots, dels, scnt)
		} else if (!(alEqual(op, "l.store") &&
			(xaListLen(args) == 4) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, args)), pnm) &&
			(!(alTruthy(xaAirIpaOpsRefP([]any{nth(3, args)}, alPut(map[any]any{}, pnm, true))))))) {
			return nil
		} else {
			sty := xaAirSroaImmType(nth(0, args))
			off := xaAirSroaImmInt(nth(2, args))
			valOp := nth(3, args)
			if (alEqual(sty, "val") && (!(off == nil)) && (off == 8) && (symNm == nil)) {
				sn := xaAirIpaConstSymOf(valOp, fn)
				if (sn == nil) {
					return nil
				} else {
					return xaAirIpaScanRawStores(
						insts,
						alWrap((i + 1)),
						end,
						pnm,
						nf,
						fty,
						fn,
						sn,
						slots,
						alPut(dels, i, true),
						alWrap((scnt + 1)),
					)
				}
			} else if (alEqual(sty, fty) && (!(off == nil)) && (off >= 16) && (alMod(alWrap((off - 16)), 8) == 0)) {
				slot := alWrap(alDiv(alWrap((off - 16)), 8))
				if ((slot < 0) || (slot >= nf) || alHas(slots, slot)) {
					return nil
				} else {
					return xaAirIpaScanRawStores(
						insts,
						alWrap((i + 1)),
						end,
						pnm,
						nf,
						fty,
						fn,
						symNm,
						alPut(slots, slot, valOp),
						alPut(dels, i, true),
						alWrap((scnt + 1)),
					)
				}
			} else {
				return nil
			}
		}
	}
}

// Collects ordered slot operands `0..nf-1` from `slots-map`.
func xaAirIpaSlotsList(slots any, k int64, nf int64, acc any) any {
	if (k >= nf) {
		return reverse(acc)
	} else {
		return xaAirIpaSlotsList(slots, alWrap((k + 1)), nf, alCons(alGet(slots, k), acc))
	}
}

// Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
// `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
func xaAirIpaMatchRawRet(insts any, tagIdx int64, tagIns any, fn any, useCnt any) any {
	targs := xaAirInstArgs(tagIns)
	if (!((xaListLen(targs) == 2) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("var")) &&
		alEqual(xaAirSroaImmInt(nth(1, targs)), 5))) {
		return nil
	} else {
		pnm := xaAirVOpArg1(alHead(targs))
		aidx := xaAirIpaFindDefIdx(insts, 0, tagIdx, pnm)
		if (aidx < 0) {
			return nil
		} else {
			ains := alVecRef(insts, aidx)
			aop := alStr(xaAirInstOp(ains))
			aargs := xaAirInstArgs(ains)
			sz := func() any { if (alEqual(aop, "l.alloc") && (xaListLen(aargs) == 2)) { return xaAirSroaImmInt(nth(0, aargs)) }; return nil }()
			hdr := func() any { if (!(sz == nil)) { return xaAirSroaImmInt(nth(1, aargs)) }; return nil }()
			sub := func() any { if (hdr == nil) { return -1 }; return (hdr & 255) }()
			fty := func() any {
				if (sub == 152) {
					return "i64"
				} else if (sub == 120) {
					return "f64"
				} else {
					return nil
				}
			}()
			nf := func() any { if ((!(sz == nil)) && (sz >= 24) && (alMod(alWrap((sz - 16)), 8) == 0)) { return alWrap(alDiv(alWrap((sz - 16)), 8)) }; return -1 }()
			if ((nf < 1) || (nf > 4) || (fty == nil) || (!(xaAirIpaGetCnt(useCnt, pnm) == alWrap((nf + 2))))) {
				return nil
			} else {
				sr := xaAirIpaScanRawStores(
					insts,
					alWrap((aidx + 1)),
					tagIdx,
					pnm,
					nf,
					fty,
					fn,
					nil,
					map[any]any{},
					alPut(alPut(map[any]any{}, aidx, true), tagIdx, true),
					0,
				)
				if (sr == nil) {
					return nil
				} else {
					return []any{
						alSym("raw"),
						xaAirIpaSlotsList(nth(1, sr), 0, nf, nil),
						fty,
						[]any{sz, hdr, nth(0, sr)},
						nil,
						nth(2, sr),
					}
				}
			}
		}
	}
}

// True when `ops` are exactly `(var p)` of the parameters `ps`, in order.
func xaAirIpaOpsAreParamsP(ops any, ps any) any {
	if ((ops == nil) && (ps == nil)) {
		return true
	} else if ((ops == nil) || (ps == nil)) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(ops)), xaAirVParamName(alHead(ps)))) {
		return xaAirIpaOpsAreParamsP(alTail(ops), alTail(ps))
	} else {
		return nil
	}
}

// Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
// of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
// exactly its parameters to another block), or nil.
func xaAirIpaRjRole(blk any, b int64, n int64) any {
	term := xaAirBlkTerm(blk)
	op := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
	ps := xaAirBlkParams(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((b == 0) ||
		(alLen(xaAirBlkInsts(blk)) > 0) ||
		(!(xaListLen(ps) == n)) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"))) {
		return nil
	} else if alEqual(op, "ret") {
		if alTruthy(xaAirIpaOpsAreParamsP(targs, ps)) {
			return true
		} else {
			return nil
		}
	} else if (alEqual(op, "jump") &&
		pairp(targs) &&
		(alTail(targs) == nil) &&
		alEq(xaAirVOpTag(alHead(targs)), alSym("blk-ref")) &&
		alTruthy(xaAirIpaOpsAreParamsP(xaAirVOpArg2(alHead(targs)), ps))) {
		return xaAirVOpArg1(alHead(targs))
	} else {
		return nil
	}
}

// Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
// `kind` 'j for a `jump` and 'o for any other terminator or instruction).
func xaAirIpaIncOps(ops any, b int64, kind any, inc any) any {
	if (ops == nil) {
		return inc
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) {
		nm := xaAirVOpArg1(alHead(ops))
		return xaAirIpaIncOps(
			alTail(ops),
			b,
			kind,
			alPut(inc, nm, alCons([]any{b, kind, xaAirVOpArg2(alHead(ops))}, alGet(inc, nm))),
		)
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("sw-arm")) {
		return xaAirIpaIncOps(alCons(nth(2, alHead(ops)), alTail(ops)), b, kind, inc)
	} else {
		return xaAirIpaIncOps(alTail(ops), b, kind, inc)
	}
}

// Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
// `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
func xaAirIpaIncBlks(blocks any, b int64, nb int64, inc any) any {
	if (b >= nb) {
		return inc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		k := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "jump")) { return alSym("j") }; return alSym("o") }()
		inc1 := func() any { if (term == nil) { return inc }; return xaAirIpaIncOps(xaAirTermArgs(term), b, k, inc) }()
		return xaAirIpaIncBlks(blocks, alWrap((b + 1)), nb, xaAirIpaIncInsts(xaAirBlkInsts(blk), 0, inc1))
	}
}

// Records the block-reference targets of instruction operands as `(-1 o nil)` edges.
func xaAirIpaIncInsts(insts any, i int64, inc any) any {
	if (i >= alLen(insts)) {
		return inc
	} else {
		return xaAirIpaIncInsts(
			insts,
			alWrap((i + 1)),
			xaAirIpaIncOps(xaAirInstArgs(alVecRef(insts, i)), -1, alSym("o"), inc),
		)
	}
}

// True when every edge of `es` comes from a `jump` terminator.
func xaAirIpaAllJumpsP(es any) any {
	if (es == nil) {
		return true
	} else if (!(alEq(nth(1, alHead(es)), alSym("j")))) {
		return nil
	} else {
		return xaAirIpaAllJumpsP(alTail(es))
	}
}

// Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
// all `jump`s.
func xaAirIpaRjCands(blocks any, b int64, nb int64, n int64, inc any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		role := xaAirIpaRjRole(blk, b, n)
		es := func() any { if (role == nil) { return nil }; return alGet(inc, xaAirBlkName(blk)) }()
		return xaAirIpaRjCands(
			blocks,
			alWrap((b + 1)),
			nb,
			n,
			inc,
			func() any { if ((!(role == nil)) && pairp(es) && alTruthy(xaAirIpaAllJumpsP(es))) { return alPut(acc, xaAirBlkName(blk), role) }; return acc }(),
		)
	}
}

// True when following the parent roles from join `nm` reaches a root within `fuel` steps.
func xaAirIpaRjRootedP(nm any, cands any, fuel int64) any {
	role := alGet(cands, nm)
	if alEq(role, true) {
		return true
	} else if ((role == nil) || (fuel <= 0)) {
		return nil
	} else {
		return xaAirIpaRjRootedP(role, cands, alWrap((fuel - 1)))
	}
}

// The candidate joins of `ks` whose parent chain reaches a root.
func xaAirIpaRjKeep(ks any, cands any, fuel int64, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirIpaRjKeep(
			alTail(ks),
			cands,
			fuel,
			func() any { if alTruthy(xaAirIpaRjRootedP(alHead(ks), cands, fuel)) { return alPut(acc, alHead(ks), alGet(cands, alHead(ks))) }; return acc }(),
		)
	}
}

// Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
// a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
// direct callee), or nil when a path ends in any other terminator.
func xaAirIpaRetSites(blocks any, b int64, nb int64, joins any, sites any, fwds any) any {
	if (b >= nb) {
		return []any{sites, fwds}
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		op := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		jP := alHas(joins, xaAirBlkName(blk))
		if (alEqual(op, "trap") ||
			alEqual(op, "unreachable") ||
			alEqual(op, "br") ||
			alEqual(op, "switch")) {
			return xaAirIpaRetSites(blocks, alWrap((b + 1)), nb, joins, sites, fwds)
		} else if alEqual(op, "jump") {
			tgt := xaAirVOpArg1(alHead(targs))
			return xaAirIpaRetSites(
				blocks,
				alWrap((b + 1)),
				nb,
				joins,
				func() any { if (alHas(joins, tgt) && (!alTruthy(jP))) { return alCons([]any{b, xaAirVOpArg2(alHead(targs))}, sites) }; return sites }(),
				fwds,
			)
		} else if alEqual(op, "ret") {
			return xaAirIpaRetSites(
				blocks,
				alWrap((b + 1)),
				nb,
				joins,
				func() any { if alTruthy(jP) { return sites }; return alCons([]any{b, targs}, sites) }(),
				fwds,
			)
		} else if (alEqual(op, "tailcall") &&
			(xaAirTermAttrs(term) == nil) &&
			pairp(targs) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
			return xaAirIpaRetSites(
				blocks,
				alWrap((b + 1)),
				nb,
				joins,
				sites,
				alCons([]any{b, alStr(xaAirVOpArg1(alHead(targs))), alTail(targs)}, fwds),
			)
		} else {
			return nil
		}
	}
}

// Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
// terminator edge.
func xaAirIpaInc1(ks any, inc any, entry any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		es := alGet(inc, alHead(ks))
		return xaAirIpaInc1(
			alTail(ks),
			inc,
			entry,
			func() any {
				if (pairp(es) &&
					(alTail(es) == nil) &&
					(nth(0, alHead(es)) >= 0) &&
					(!(alEqual(alHead(ks), entry)))) {
					return alPut(acc, alHead(ks), nth(2, alHead(es)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Index of parameter `nm` in `ps`, or -1.
func xaAirIpaParamIdx(ps any, nm any, j int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return j
	} else {
		return xaAirIpaParamIdx(alTail(ps), nm, alWrap((j + 1)))
	}
}

// Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name).
func xaAirIpaDefInst(nm any, vt any, blocks any) any {
	ve := alGet(vt, nm)
	if ((ve == nil) || (!(numberp(nth(4, ve)))) || (nth(4, ve) < 0) || (nth(3, ve) >= alLen(blocks))) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, nth(3, ve)))
		if (nth(4, ve) >= alLen(insts)) {
			return nil
		} else {
			return alVecRef(insts, nth(4, ve))
		}
	}
}

// Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
// (`inc1`) for at most `fuel` steps.
func xaAirIpaResolve(op any, vt any, blocks any, inc1 any, fuel int64) any {
	if ((fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return op
	} else {
		nm := xaAirVOpArg1(op)
		ve := alGet(vt, nm)
		dop := func() any { if (ve == nil) { return "" }; return nth(5, ve) }()
		if alEqual(dop, "param") {
			blk := alVecRef(blocks, nth(3, ve))
			args := alGet(inc1, xaAirBlkName(blk))
			j := func() any { if (args == nil) { return -1 }; return xaAirIpaParamIdx(xaAirBlkParams(blk), nm, 0) }()
			if ((j < 0) || (j >= xaListLen(args))) {
				return op
			} else {
				return xaAirIpaResolve(nth(j, args), vt, blocks, inc1, alWrap((fuel - 1)))
			}
		} else if (alEqual(dop, "h.check") || alEqual(dop, "h.refine")) {
			ins := xaAirIpaDefInst(nm, vt, blocks)
			args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
			src := func() any { if alEqual(dop, "h.check") { return nth(1, args) }; return alHead(args) }()
			if (src == nil) {
				return op
			} else {
				return xaAirIpaResolve(src, vt, blocks, inc1, alWrap((fuel - 1)))
			}
		} else {
			return op
		}
	}
}

// Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
// or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
// 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
func xaAirIpaF64Class(op any, ctx any) any {
	r := xaAirIpaResolve(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), 16)
	if (!(alEq(xaAirVOpTag(r), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(r)
		ve := alGet(nth(0, ctx), nm)
		ins := xaAirIpaDefInst(nm, nth(0, ctx), nth(1, ctx))
		if (ve == nil) {
			return nil
		} else if (ins == nil) {
			if alTruthy(xaAirOptHFactsSatisfyP(nth(2, ve), "f64")) {
				return alSym("f64")
			} else {
				return nil
			}
		} else {
			opstr := alStr(xaAirInstOp(ins))
			args := xaAirInstArgs(ins)
			if (!(alTruthy(xaAirSroaBxDefF64P(ins, opstr, args, nth(3, ctx))))) {
				return nil
			} else if (alEqual(opstr, "h.f64.box") ||
				(alEqual(opstr, "call.rt") && alTruthy(xaAirSroaBxRawDefP(opstr, args, true)))) {
				return xaAirIpaFreshCls(op, ctx)
			} else if alEqual(opstr, "h.const") {
				if alEq(xaAirIpaFreshCls(op, ctx), alSym("fresh")) {
					return alSym("const")
				} else {
					return alSym("f64")
				}
			} else {
				return alSym("f64")
			}
		}
	}
}

// True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
// box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
func xaAirIpaUnboxableP(c any) any {
	return alEq(c, alSym("fresh"))
}

// Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil.
func xaAirIpaConstImm(op any, ctx any) any {
	tag := xaAirVOpTag(op)
	if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t"))) {
		return op
	} else if alEq(tag, alSym("imm-i")) {
		if (xaAirSroaImmInt(op) == nil) {
			return nil
		} else {
			return op
		}
	} else if alEq(tag, alSym("var")) {
		ins := xaAirIpaDefInst(xaAirVOpArg1(op), nth(0, ctx), nth(1, ctx))
		if ((!(ins == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "h.const") &&
			pairp(xaAirInstArgs(ins)) &&
			(!(alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("var"))))) {
			return xaAirIpaConstImm(alHead(xaAirInstArgs(ins)), ctx)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
// `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
// site; `dels` holds the indices of its construction. Nil otherwise.
func xaAirIpaSiteRec(op any, b int64, fn any, useCnt any) any {
	nm := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return xaAirVOpArg1(op) }; return nil }()
	ve := func() any { if (nm == nil) { return nil }; return alGet(xaAirFnValtbl(fn), nm) }()
	if ((ve == nil) ||
		(!(alEqual(nth(3, ve), b))) ||
		(!(numberp(nth(4, ve)))) ||
		(nth(4, ve) < 0) ||
		(!(xaAirIpaGetCnt(useCnt, nm) == 1))) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(xaAirFnBlocks(fn), b))
		didx := nth(4, ve)
		ins := alVecRef(insts, didx)
		opstr := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		na := xaListLen(args)
		if (alEqual(opstr, "h.cons") && (na == 2)) {
			return []any{alSym("pair"), args, nil, nil, nil, alPut(map[any]any{}, didx, true)}
		} else if (alEqual(opstr, "h.vec.new") && (na >= 1) && (na <= 8)) {
			return []any{alSym("vec"), args, nil, nil, nil, alPut(map[any]any{}, didx, true)}
		} else if alEqual(opstr, "l.tag") {
			return xaAirIpaMatchRawRet(insts, didx, ins, fn, useCnt)
		} else {
			return nil
		}
	}
}

// Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
// kind, arity and raw layout.
func xaAirIpaSiteRecs(sites any, fn any, useCnt any, r0 any, acc any) any {
	if (sites == nil) {
		return reverse(acc)
	} else {
		s := alHead(sites)
		ops := nth(1, s)
		r := func() any { if (pairp(ops) && (alTail(ops) == nil)) { return xaAirIpaSiteRec(alHead(ops), nth(0, s), fn, useCnt) }; return nil }()
		if ((r == nil) ||
			((!(r0 == nil)) &&
				(!(alEq(nth(0, r), nth(0, r0)) &&
					(xaListLen(nth(1, r)) == xaListLen(nth(1, r0))) &&
					alEqual(nth(2, r), nth(2, r0)) &&
					alEqual(nth(3, r), nth(3, r0)))))) {
			return nil
		} else {
			return xaAirIpaSiteRecs(
				alTail(sites),
				fn,
				useCnt,
				func() any { if (r0 == nil) { return r }; return r0 }(),
				alCons(r, acc),
			)
		}
	}
}

// Field operands `k` of every site record of `recs`.
func xaAirIpaFieldOps(recs any, k int64, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		return xaAirIpaFieldOps(alTail(recs), k, alCons(nth(k, nth(1, alHead(recs))), acc))
	}
}

// True when every element of `xs` is non-nil and `equal` to `x0`.
func xaAirIpaAllSameP(xs any, x0 any) any {
	if (xs == nil) {
		return true
	} else if ((alHead(xs) == nil) || (!(alEqual(alHead(xs), x0)))) {
		return nil
	} else {
		return xaAirIpaAllSameP(alTail(xs), x0)
	}
}

// True when no element of `xs` is nil.
func xaAirIpaAllSomeP(xs any) any {
	if (xs == nil) {
		return true
	} else if (alHead(xs) == nil) {
		return nil
	} else {
		return xaAirIpaAllSomeP(alTail(xs))
	}
}

// Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`).
func xaAirIpaMapConst(ops any, ctx any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirIpaMapConst(alTail(ops), ctx, alCons(xaAirIpaConstImm(alHead(ops), ctx), acc))
	}
}

// Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil.
func xaAirIpaMapF64(ops any, ctx any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirIpaMapF64(
			alTail(ops),
			ctx,
			alCons(xaAirIpaUnboxableP(xaAirIpaF64Class(alHead(ops), ctx)), acc),
		)
	}
}

// Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
// returns `(ftags . ok)`.
func xaAirIpaMixTags(tags any, fs any, ftags any, vtags any) any {
	if (tags == nil) {
		return alCons(ftags, true)
	} else if (!(alHead(fs) == nil)) {
		if alTruthy(xaAirVInListP(alHead(tags), vtags)) {
			return alCons(nil, nil)
		} else {
			return xaAirIpaMixTags(
				alTail(tags),
				alTail(fs),
				func() any { if alTruthy(xaAirVInListP(alHead(tags), ftags)) { return ftags }; return alCons(alHead(tags), ftags) }(),
				vtags,
			)
		}
	} else {
		if alTruthy(xaAirVInListP(alHead(tags), ftags)) {
			return alCons(nil, nil)
		} else {
			return xaAirIpaMixTags(
				alTail(tags),
				alTail(fs),
				ftags,
				func() any { if alTruthy(xaAirVInListP(alHead(tags), vtags)) { return vtags }; return alCons(alHead(tags), vtags) }(),
			)
		}
	}
}

// Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
// 0, or nil when one is not constant).
func xaAirIpaFieldCls(kind any, k int64, fty any, ops any, tags any, ctx any) any {
	if alEq(kind, alSym("raw")) {
		if alEqual(fty, "i64") {
			return []any{alSym("i64")}
		} else {
			return []any{alSym("rf64")}
		}
	} else {
		cs := xaAirIpaMapConst(ops, ctx, nil)
		fs := xaAirIpaMapF64(ops, ctx, nil)
		if alTruthy(xaAirIpaAllSameP(cs, alHead(cs))) {
			return []any{alSym("const"), alHead(cs)}
		} else if alTruthy(xaAirIpaAllSomeP(fs)) {
			return []any{alSym("f64")}
		} else if (alEq(kind, alSym("vec")) &&
			(k > 0) &&
			alTruthy(xaAirIpaAllSomeP(tags)) &&
			(!(alTruthy(xaAirIpaAllSameP(tags, alHead(tags)))))) {
			mt := xaAirIpaMixTags(tags, fs, nil, nil)
			if (alTruthy(alTail(mt)) && pairp(alHead(mt))) {
				return []any{alSym("mix"), alHead(mt)}
			} else {
				return []any{alSym("val")}
			}
		} else {
			return []any{alSym("val")}
		}
	}
}

// Classes of fields `k..nf-1` of the site records `recs`.
func xaAirIpaFieldsCls(recs any, kind any, k int64, nf int64, fty any, tags any, ctx any, acc any) any {
	if (k >= nf) {
		return reverse(acc)
	} else {
		return xaAirIpaFieldsCls(
			recs,
			kind,
			alWrap((k + 1)),
			nf,
			fty,
			tags,
			ctx,
			alCons(xaAirIpaFieldCls(kind, k, fty, xaAirIpaFieldOps(recs, k, nil), tags, ctx), acc),
		)
	}
}

// Distinct elements of `xs` in first-seen order.
func xaAirIpaDistinct(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaAirVInListP(alHead(xs), acc)) {
		return xaAirIpaDistinct(alTail(xs), acc)
	} else {
		return xaAirIpaDistinct(alTail(xs), alCons(alHead(xs), acc))
	}
}

// True when some field class of `fcls` is `mix`.
func xaAirIpaHasMixP(fcls any) any {
	if (fcls == nil) {
		return nil
	} else if alEq(alHead(alHead(fcls)), alSym("mix")) {
		return true
	} else {
		return xaAirIpaHasMixP(alTail(fcls))
	}
}

// Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`.
func xaAirIpaSpecRets(sp any) any {
	if alEq(alHead(sp), alSym("mv")) {
		return xaAirIpaMvRets(nth(1, sp), nil)
	} else {
		return xaAirIpaAggRets(nth(3, sp), nil)
	}
}

// Lane types of `mv` slot classes.
func xaAirIpaMvRets(cls any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		return xaAirIpaMvRets(
			alTail(cls),
			alCons(func() any { if alEq(alHead(cls), alSym("f64")) { return "f64" }; return "val" }(), acc),
		)
	}
}

// Lane types of aggregate field classes.
func xaAirIpaAggRets(fcls any, acc any) any {
	if (fcls == nil) {
		return reverse(acc)
	} else {
		c := alHead(alHead(fcls))
		return xaAirIpaAggRets(
			alTail(fcls),
			func() any {
				if alEq(c, alSym("const")) {
					return acc
				} else if alEq(c, alSym("mix")) {
					return alCons("f64", alCons("val", acc))
				} else if (alEq(c, alSym("f64")) || alEq(c, alSym("rf64"))) {
					return alCons("f64", acc)
				} else if alEq(c, alSym("i64")) {
					return alCons("i64", acc)
				} else {
					return alCons("val", acc)
				}
			}(),
		)
	}
}

// Number of lanes of type `f64` (`fp` true) or of any other type among `rets`.
func xaAirIpaCountLanes(rets any, fp any, n int64) any {
	if (rets == nil) {
		return n
	} else {
		return xaAirIpaCountLanes(
			alTail(rets),
			fp,
			func() any { if alEq(alEqual(alHead(rets), "f64"), fp) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
// x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
func xaAirIpaLanesOkP(sp any) any {
	rets := xaAirIpaSpecRets(sp)
	return (pairp(rets) &&
		(xaAirIpaCountLanes(rets, nil, 0) <= 4) &&
		(xaAirIpaCountLanes(rets, true, 0) <= 4))
}

// Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
// `mix` field never has to tell two spellings of one symbol apart.
func xaAirIpaFixTags(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if (!(alEq(xaAirVOpTag(alHead(cs)), alSym("imm-i")))) {
		return nil
	} else {
		return xaAirIpaFixTags(alTail(cs), alCons(alHead(cs), acc))
	}
}

// Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return).
func xaAirIpaAggSpec(recs any, ctx any) any {
	r0 := alHead(recs)
	kind := nth(0, r0)
	nf := xaListLen(nth(1, r0))
	tags := func() any { if alEq(kind, alSym("vec")) { return xaAirIpaFixTags(xaAirIpaMapConst(xaAirIpaFieldOps(recs, 0, nil), ctx, nil), nil) }; return nil }()
	fcls := xaAirIpaFieldsCls(recs, kind, 0, nf, nth(2, r0), tags, ctx, nil)
	dtags := func() any { if alTruthy(xaAirIpaHasMixP(fcls)) { return xaAirIpaDistinct(tags, nil) }; return nil }()
	sp := []any{alSym("agg"), kind, nf, fcls, nth(3, r0), dtags}
	if ((xaListLen(dtags) > 4) || (!alTruthy(xaAirIpaLanesOkP(sp)))) {
		return nil
	} else {
		return sp
	}
}

// Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box.
func xaAirIpaMvCls(sites any, j int64, n int64, ctx any, acc any) any {
	if (j >= n) {
		return reverse(acc)
	} else {
		return xaAirIpaMvCls(
			sites,
			alWrap((j + 1)),
			n,
			ctx,
			alCons(func() any { if alTruthy(xaAirIpaSitesFreshP(sites, j, ctx)) { return alSym("f64") }; return alSym("val") }(), acc),
		)
	}
}

// True when slot `j` of every site of `sites` is a fresh `f64` box.
func xaAirIpaSitesFreshP(sites any, j int64, ctx any) any {
	if (sites == nil) {
		return true
	} else if (!(alEq(xaAirIpaF64Class(nth(j, nth(1, alHead(sites))), ctx), alSym("fresh")))) {
		return nil
	} else {
		return xaAirIpaSitesFreshP(alTail(sites), j, ctx)
	}
}

// True when every site of `sites` supplies exactly `n` operands.
func xaAirIpaSitesArityP(sites any, n int64) any {
	if (sites == nil) {
		return true
	} else if (!(xaListLen(nth(1, alHead(sites))) == n)) {
		return nil
	} else {
		return xaAirIpaSitesArityP(alTail(sites), n)
	}
}

// Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
// returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
func xaAirIpaSitesSpec(sites any, n int64, fn any, useCnt any, ctx any) any {
	if (!(alTruthy(xaAirIpaSitesArityP(sites, n)))) {
		return nil
	} else {
		recs := func() any { if (n == 1) { return xaAirIpaSiteRecs(sites, fn, useCnt, nil, nil) }; return nil }()
		if pairp(recs) {
			return xaAirIpaAggSpec(recs, ctx)
		} else {
			cls := xaAirIpaMvCls(sites, 0, n, ctx, nil)
			sp := []any{alSym("mv"), cls}
			if (alTruthy(xaAirVInListP(alSym("f64"), cls)) && alTruthy(xaAirIpaLanesOkP(sp))) {
				return sp
			} else {
				return nil
			}
		}
	}
}

// Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
// do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
// path in an unsupported terminator.
func xaAirIpaRetLocal(fn any, dk any) any {
	rets := xaAirFnRets(fn)
	if ((rets == nil) ||
		(!alTruthy(xaAirIpaAllValP(rets))) ||
		(xaListLen(rets) > 4) ||
		(!(alTruthy(xaAirIpaCalleeOkP(fn, 600))))) {
		return nil
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		n := xaListLen(rets)
		inc := xaAirIpaIncBlks(blocks, 0, nb, map[any]any{})
		rc := xaAirIpaRjCands(blocks, 0, nb, n, inc, map[any]any{})
		joins := xaAirIpaRjKeep(mapKeys(rc), rc, alWrap((alLen(rc) + 1)), map[any]any{})
		sf := xaAirIpaRetSites(blocks, 0, nb, joins, nil, nil)
		if ((sf == nil) || ((nth(0, sf) == nil) && (nth(1, sf) == nil))) {
			return nil
		} else {
			vt := xaAirFnValtbl(fn)
			useCnt := xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{})
			ctx := []any{
				vt,
				blocks,
				xaAirIpaInc1(mapKeys(inc), inc, xaAirBlkName(alVecRef(blocks, 0)), map[any]any{}),
				dk,
				useCnt,
			}
			sp := func() any { if (nth(0, sf) == nil) { return nil }; return xaAirIpaSitesSpec(nth(0, sf), n, fn, useCnt, ctx) }()
			return []any{nth(0, sf), nth(1, sf), joins, sp, ctx, useCnt}
		}
	}
}

// True when every type of `tys` is `val`.
func xaAirIpaAllValP(tys any) any {
	if (tys == nil) {
		return true
	} else if (!(alEqual(alStr(alHead(tys)), "val"))) {
		return nil
	} else {
		return xaAirIpaAllValP(alTail(tys))
	}
}

// Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
// target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
func xaAirIpaFnSpec(nm any, lc any, specs any, fm any, lcs any) any {
	fw := xaAirIpaFwdSpec(nth(1, lc), nm, specs, fm, lcs, nil)
	own := nth(3, lc)
	if alEq(fw, alSym("none")) {
		return alSym("none")
	} else if alEq(fw, alSym("pending")) {
		return alSym("pending")
	} else if (fw == nil) {
		if (own == nil) {
			return alSym("none")
		} else {
			return own
		}
	} else if (nth(0, lc) == nil) {
		return fw
	} else if alEqual(own, fw) {
		return fw
	} else {
		return alSym("none")
	}
}

// Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
// 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
func xaAirIpaFwdSpec(fwds any, nm any, specs any, fm any, lcs any, acc any) any {
	if (fwds == nil) {
		return acc
	} else {
		g := nth(1, alHead(fwds))
		gs := alGet(specs, g)
		gfn := alGet(fm, g)
		if alEqual(g, nm) {
			return xaAirIpaFwdSpec(alTail(fwds), nm, specs, fm, lcs, acc)
		} else if ((gfn == nil) ||
			(alGet(lcs, g) == nil) ||
			alEq(gs, alSym("none")) ||
			(!(alEqual(xaAirFnRets(gfn), xaAirFnRets(alGet(fm, nm))))) ||
			(!(alTruthy(xaAirOptHInlineArgsMatchP(
				nth(2, alHead(fwds)),
				xaAirFnParams(gfn),
				xaAirFnValtbl(alGet(fm, nm)),
			))))) {
			return alSym("none")
		} else if ((gs == nil) || alEq(gs, alSym("pending"))) {
			return alSym("pending")
		} else if ((!(acc == nil)) && (!(alEqual(acc, gs)))) {
			return alSym("none")
		} else {
			return xaAirIpaFwdSpec(alTail(fwds), nm, specs, fm, lcs, gs)
		}
	}
}

// Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites).
func xaAirIpaCalledNames(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		fn := alHead(fs)
		return xaAirIpaCalledNames(
			alTail(fs),
			func() any { if alTruthy(xaAirIpaLoopOptP(fn)) { return xaAirIpaCalledBlks(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), acc) }; return acc }(),
		)
	}
}

// Adds the direct `call` callees of `blocks` from `b` to the set `acc`.
func xaAirIpaCalledBlks(blocks any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirIpaCalledBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirIpaCalledInsts(insts, 0, alLen(insts), acc),
		)
	}
}

// Adds the direct `call` callees of `insts` from `i` to the set `acc`.
func xaAirIpaCalledInsts(insts any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		return xaAirIpaCalledInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if (alEqual(alStr(xaAirInstOp(ins)), "call") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
					return alPut(acc, alStr(xaAirVOpArg1(alHead(args))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
// (absent when ineligible). `seen` bounds the walk.
func xaAirIpaRetLocals(work any, fm any, dk any, seen any, acc any) any {
	if (work == nil) {
		return acc
	} else if alHas(seen, alHead(work)) {
		return xaAirIpaRetLocals(alTail(work), fm, dk, seen, acc)
	} else {
		nm := alHead(work)
		fn := alGet(fm, nm)
		lc := func() any { if (fn == nil) { return nil }; return xaAirIpaRetLocal(fn, dk) }()
		return xaAirIpaRetLocals(
			func() any { if (lc == nil) { return alTail(work) }; return xaAirIpaFwdNames(nth(1, lc), alTail(work)) }(),
			fm,
			dk,
			alPut(seen, nm, true),
			func() any { if (lc == nil) { return acc }; return alPut(acc, nm, lc) }(),
		)
	}
}

// Pushes the forwarding target names of `fwds` onto `work`.
func xaAirIpaFwdNames(fwds any, work any) any {
	if (fwds == nil) {
		return work
	} else {
		return xaAirIpaFwdNames(alTail(fwds), alCons(nth(1, alHead(fwds)), work))
	}
}

// One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`.
func xaAirIpaSpecRound(ks any, lcs any, specs any, fm any, chg any) any {
	if (ks == nil) {
		return alCons(specs, chg)
	} else {
		nm := alHead(ks)
		cur := alGet(specs, nm)
		if ((!(cur == nil)) && (!(alEq(cur, alSym("pending"))))) {
			return xaAirIpaSpecRound(alTail(ks), lcs, specs, fm, chg)
		} else {
			sp := xaAirIpaFnSpec(nm, alGet(lcs, nm), specs, fm, lcs)
			return xaAirIpaSpecRound(
				alTail(ks),
				lcs,
				alPut(specs, nm, sp),
				fm,
				alOr(chg, func() any { return (!(alEqual(sp, cur))) }),
			)
		}
	}
}

// Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none.
func xaAirIpaSpecFix(ks any, lcs any, specs any, fm any, fuel int64) any {
	r := xaAirIpaSpecRound(ks, lcs, specs, fm, nil)
	if (alTruthy(alTail(r)) && (fuel > 0)) {
		return xaAirIpaSpecFix(ks, lcs, alHead(r), fm, alWrap((fuel - 1)))
	} else {
		return xaAirIpaSpecSettle(ks, alHead(r))
	}
}

// Replaces every 'pending spec of `ks` by 'none.
func xaAirIpaSpecSettle(ks any, specs any) any {
	if (ks == nil) {
		return specs
	} else if alEq(alGet(specs, alHead(ks)), alSym("pending")) {
		return xaAirIpaSpecSettle(alTail(ks), alPut(specs, alHead(ks), alSym("none")))
	} else {
		return xaAirIpaSpecSettle(alTail(ks), specs)
	}
}

// Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`.
func xaAirIpaFresh(base any, vt any, taken any) any {
	nm := xaAirOptLicmFresh(base, "", 0, vt, taken)
	return alCons(nm, alPut(taken, nm, true))
}

// Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`.
func xaAirIpaUnboxLane(op any, src any, vt any, taken any, acc any) any {
	fr := xaAirIpaFresh("ipa_u", vt, taken)
	return []any{
		[]any{alSym("var"), alHead(fr)},
		alCons(xaAirMkInst([]any{[]any{alHead(fr), "f64"}}, "h.f64.unbox", []any{op}, nil, src, nil), acc),
		alTail(fr),
	}
}

// Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
// taken)`.
func xaAirIpaZeroLane(src any, vt any, taken any, acc any) any {
	fr := xaAirIpaFresh("ipa_z", vt, taken)
	return []any{
		[]any{alSym("var"), alHead(fr)},
		alCons(xaAirMkInst(
			[]any{[]any{alHead(fr), "f64"}},
			"l.bitcast",
			[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("imm-i"), 0}},
			nil,
			src,
			nil,
		), acc),
		alTail(fr),
	}
}

// Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`.
func xaAirIpaMvLanes(cls any, ops any, src any, vt any, taken any, lanes any, acc any) any {
	if (cls == nil) {
		return []any{lanes, acc, taken}
	} else if alEq(alHead(cls), alSym("f64")) {
		u := xaAirIpaUnboxLane(alHead(ops), src, vt, taken, acc)
		return xaAirIpaMvLanes(
			alTail(cls),
			alTail(ops),
			src,
			vt,
			nth(2, u),
			alCons(nth(0, u), lanes),
			nth(1, u),
		)
	} else {
		return xaAirIpaMvLanes(alTail(cls), alTail(ops), src, vt, taken, alCons(alHead(ops), lanes), acc)
	}
}

// Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
// operand's lane). Returns `(lanes-rev insts-rev taken)`.
func xaAirIpaAggLanes(fcls any, fops any, ctx any, src any, vt any, taken any, lanes any, acc any) any {
	if (fcls == nil) {
		return []any{lanes, acc, taken}
	} else {
		c := alHead(alHead(fcls))
		o := alHead(fops)
		if alEq(c, alSym("const")) {
			return xaAirIpaAggLanes(alTail(fcls), alTail(fops), ctx, src, vt, taken, lanes, acc)
		} else if alEq(c, alSym("f64")) {
			u := xaAirIpaUnboxLane(o, src, vt, taken, acc)
			return xaAirIpaAggLanes(
				alTail(fcls),
				alTail(fops),
				ctx,
				src,
				vt,
				nth(2, u),
				alCons(nth(0, u), lanes),
				nth(1, u),
			)
		} else if alEq(c, alSym("mix")) {
			if (!(alTruthy(xaAirIpaUnboxableP(xaAirIpaF64Class(o, ctx))))) {
				z := xaAirIpaZeroLane(src, vt, taken, acc)
				return xaAirIpaAggLanes(
					alTail(fcls),
					alTail(fops),
					ctx,
					src,
					vt,
					nth(2, z),
					alCons(nth(0, z), alCons(o, lanes)),
					nth(1, z),
				)
			} else {
				u := xaAirIpaUnboxLane(o, src, vt, taken, acc)
				return xaAirIpaAggLanes(
					alTail(fcls),
					alTail(fops),
					ctx,
					src,
					vt,
					nth(2, u),
					alCons(nth(0, u), alCons([]any{alSym("imm-nil")}, lanes)),
					nth(1, u),
				)
			}
		} else {
			return xaAirIpaAggLanes(alTail(fcls), alTail(fops), ctx, src, vt, taken, alCons(o, lanes), acc)
		}
	}
}

// Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
// terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
func xaAirIpaCloneSite(blk any, b int64, ops any, sp any, lc any, fn any, taken any) any {
	vt := xaAirFnValtbl(fn)
	term := xaAirBlkTerm(blk)
	src := xaAirTermSrc(term)
	aggP := alEq(alHead(sp), alSym("agg"))
	rec := func() any { if alTruthy(aggP) { return xaAirIpaSiteRec(alHead(ops), b, fn, nth(5, lc)) }; return nil }()
	lr := func() any { if alTruthy(aggP) { return xaAirIpaAggLanes(nth(3, sp), nth(1, rec), nth(4, lc), src, vt, taken, nil, nil) }; return xaAirIpaMvLanes(nth(1, sp), ops, src, vt, taken, nil, nil) }()
	insts := xaAirBlkInsts(blk)
	kept := func() any { if alTruthy(aggP) { return xaAirIpaDropInstIdxs(insts, 0, alLen(insts), nth(5, rec), nil) }; return insts }()
	ninsts := xaAirListToVec(xaAppendFast(xaAirOptLicmVecToList(kept, alWrap((alLen(kept) - 1)), nil), reverse(nth(1, lr))))
	lanes := reverse(nth(0, lr))
	targs := xaAirTermArgs(term)
	nterm := func() any {
		if alEqual(alStr(xaAirTermOp(term)), "ret") {
			return xaAirMkTerm("ret", lanes, src, nil)
		} else {
			return xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), xaAirVOpArg1(alHead(targs)), lanes}},
				src,
				nil,
			)
		}
	}()
	return alCons(xaAirMkBlk(
		xaAirBlkId(blk),
		xaAirBlkName(blk),
		xaAirBlkParams(blk),
		ninsts,
		nterm,
		xaAirBlkAttrs(blk),
	), nth(2, lr))
}

// Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`.
func xaAirIpaJoinParams(tys any, vt any, taken any, ps any, vs any) any {
	if (tys == nil) {
		return []any{reverse(ps), reverse(vs), taken}
	} else {
		fr := xaAirIpaFresh("ipa_j", vt, taken)
		return xaAirIpaJoinParams(
			alTail(tys),
			vt,
			alTail(fr),
			alCons([]any{alHead(fr), alHead(tys)}, ps),
			alCons([]any{alSym("var"), alHead(fr)}, vs),
		)
	}
}

// Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`.
func xaAirIpaCloneJoin(blk any, role any, tys any, vt any, taken any) any {
	jp := xaAirIpaJoinParams(tys, vt, taken, nil, nil)
	src := xaAirTermSrc(xaAirBlkTerm(blk))
	nterm := func() any { if alEq(role, true) { return xaAirMkTerm("ret", nth(1, jp), src, nil) }; return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), role, nth(1, jp)}}, src, nil) }()
	return alCons(xaAirMkBlk(
		xaAirBlkId(blk),
		xaAirBlkName(blk),
		nth(0, jp),
		xaAirBlkInsts(blk),
		nterm,
		xaAirBlkAttrs(blk),
	), nth(2, jp))
}

// Map of the blocks of `xs` (`(b ...)` records) by block index.
func xaAirIpaByBlk(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirIpaByBlk(alTail(xs), alPut(acc, nth(0, alHead(xs)), alHead(xs)))
	}
}

// Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
// (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
func xaAirIpaCloneBlks(blocks any, b int64, nb int64, fn any, sp any, lc any, sm any, fwm any, names any, tys any, taken any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		site := alGet(sm, b)
		fwd := alGet(fwm, b)
		role := alGet(nth(2, lc), xaAirBlkName(blk))
		r := func() any {
			if (!(site == nil)) {
				return xaAirIpaCloneSite(blk, b, nth(1, site), sp, lc, fn, taken)
			} else if (!(role == nil)) {
				return xaAirIpaCloneJoin(blk, role, tys, xaAirFnValtbl(fn), taken)
			} else if (!(fwd == nil)) {
				t0 := xaAirBlkTerm(blk)
				return alCons(xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirMkTerm(
						"tailcall",
						alCons([]any{alSym("imm-sym"), alGet(names, nth(1, fwd))}, nth(2, fwd)),
						xaAirTermSrc(t0),
						nil,
					),
					xaAirBlkAttrs(blk),
				), taken)
			} else {
				return alCons(blk, taken)
			}
		}()
		return xaAirIpaCloneBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			fn,
			sp,
			lc,
			sm,
			fwm,
			names,
			tys,
			alTail(r),
			alCons(alHead(r), acc),
		)
	}
}

// Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
// target the clones named in `names` (original name -> clone name).
func xaAirIpaRetClone(fn any, newName any, sp any, lc any, names any, callerAttrs any) any {
	blocks := xaAirFnBlocks(fn)
	tys := xaAirIpaSpecRets(sp)
	nblks := xaAirIpaCloneBlks(
		blocks,
		0,
		alLen(blocks),
		fn,
		sp,
		lc,
		xaAirIpaByBlk(nth(0, lc), map[any]any{}),
		xaAirIpaByBlk(nth(1, lc), map[any]any{}),
		names,
		tys,
		map[any]any{},
		nil,
	)
	nattrs := xaAirIpaCloneAttrs(xaAirFnAttrs(fn), callerAttrs, xaAirIpaOriginName(fn))
	return xaAirOptRebuildFn(
		xaAirMkFn(
			newName,
			xaAirFnParams(fn),
			tys,
			func() any { if alTruthy(xaAirIpaSpecUnboxP(sp)) { return (xaAirFnEffects(fn) | xaAirEffBit("trap")) }; return xaAirFnEffects(fn) }(),
			xaAirFnCaps(fn),
			nblks,
			map[any]any{},
			nil,
			map[any]any{},
			nattrs,
		),
		nblks,
	)
}

// True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
// effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
func xaAirIpaSpecUnboxP(sp any) any {
	if alEq(alHead(sp), alSym("mv")) {
		return (!(xaAirIpaMemqSym(alSym("f64"), nth(1, sp)) == nil))
	} else {
		return xaAirIpaFclsUnboxP(nth(3, sp))
	}
}

// True when a field class of `fcls` is `f64` or `mix`.
func xaAirIpaFclsUnboxP(fcls any) any {
	if (fcls == nil) {
		return nil
	} else if (alEq(alHead(alHead(fcls)), alSym("f64")) || alEq(alHead(alHead(fcls)), alSym("mix"))) {
		return true
	} else {
		return xaAirIpaFclsUnboxP(alTail(fcls))
	}
}

// Tail of `xs` starting at the symbol `x`, or nil.
func xaAirIpaMemqSym(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(xs), x) {
		return xs
	} else {
		return xaAirIpaMemqSym(x, alTail(xs))
	}
}

// Drops instruction indices in `dels` from `insts`.
func xaAirIpaDropInstIdxs(insts any, i int64, n int64, dels any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirIpaDropInstIdxs(
			insts,
			alWrap((i + 1)),
			n,
			dels,
			func() any { if alHas(dels, i) { return acc }; return alCons(alVecRef(insts, i), acc) }(),
		)
	}
}

// Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order.
func xaAirIpaCloneClosure(work any, lcs any, rc any, seen any, acc any) any {
	if (work == nil) {
		return reverse(acc)
	} else if (alHas(seen, alHead(work)) || alHas(rc, alHead(work))) {
		return xaAirIpaCloneClosure(alTail(work), lcs, rc, seen, acc)
	} else {
		lc := alGet(lcs, alHead(work))
		return xaAirIpaCloneClosure(
			xaAirIpaFwdNames(nth(1, lc), alTail(work)),
			lcs,
			rc,
			alPut(seen, alHead(work), true),
			alCons(alHead(work), acc),
		)
	}
}

// Total instruction count of the functions named by `ns`.
func xaAirIpaNamesInsts(ns any, fm any, acc int64) any {
	if (ns == nil) {
		return acc
	} else {
		blks := xaAirFnBlocks(alGet(fm, alHead(ns)))
		return xaAirIpaNamesInsts(
			alTail(ns),
			fm,
			alWrap((acc + xaAirOptHInlineCountInstsBlks(blks, 0, alLen(blks), 0))),
		)
	}
}

// Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`.
func xaAirIpaAllocNames(ns any, fm any, names any, id int64) any {
	if (ns == nil) {
		return alCons(names, id)
	} else {
		fr := xaAirIpaFreshName("ret", id, fm)
		return xaAirIpaAllocNames(
			alTail(ns),
			alPut(fm, alHead(fr), true),
			alPut(names, alHead(ns), alHead(fr)),
			alTail(fr),
		)
	}
}

// Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`.
func xaAirIpaBuildClones(ns any, st any, names any, callerAttrs any, fm any, newFns any) any {
	if (ns == nil) {
		return alCons(fm, newFns)
	} else {
		nm := alHead(ns)
		cf := xaAirIpaRetClone(
			alGet(nth(0, st), nm),
			alGet(names, nm),
			alGet(nth(1, st), nm),
			alGet(nth(7, st), nm),
			names,
			callerAttrs,
		)
		return xaAirIpaBuildClones(
			alTail(ns),
			st,
			names,
			callerAttrs,
			alPut(fm, xaAirFnName(cf), cf),
			alCons(cf, newFns),
		)
	}
}

// Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
// `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
// Returns `(clone-name . st2)` or nil.
func xaAirIpaGetRetSpec(hname any, callerAttrs any, st any) any {
	hit := alGet(nth(2, st), hname)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		ns := xaAirIpaCloneClosure([]any{hname}, nth(7, st), nth(2, st), map[any]any{}, nil)
		ni := xaAirIpaNamesInsts(ns, nth(0, st), 0)
		if ((alWrap((nth(3, st) + xaListLen(ns))) > 64) || (alWrap((nth(4, st) + ni)) > 24000)) {
			return nil
		} else {
			an := xaAirIpaAllocNames(ns, nth(0, st), nth(2, st), nth(5, st))
			bc := xaAirIpaBuildClones(ns, st, alHead(an), callerAttrs, nth(0, st), nth(6, st))
			return alCons(alGet(alHead(an), hname), []any{
				alHead(bc),
				nth(1, st),
				alHead(an),
				alWrap((nth(3, st) + xaListLen(ns))),
				alWrap((nth(4, st) + ni)),
				alTail(an),
				alTail(bc),
				nth(7, st),
			})
		}
	}
}

// True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`).
func xaAirIpaVarEscapesInstsP(insts any, i int64, n int64, vset any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if ((alEqual(op, "call") ||
				alEqual(op, "call.u") ||
				alEqual(op, "call.rt") ||
				alEqual(op, "call.clo") ||
				alEqual(op, "h.mv.call") ||
				alEqual(op, "h.eq")) &&
			alTruthy(xaAirIpaOpsRefP(xaAirInstArgs(ins), vset))) {
			return true
		} else {
			return xaAirIpaVarEscapesInstsP(insts, alWrap((i + 1)), n, vset)
		}
	}
}

// True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`).
func xaAirIpaVarEscapesP(blocks any, b int64, nb int64, vset any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		coldP := xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		if ((!alTruthy(coldP)) &&
			(alTruthy(xaAirIpaVarEscapesInstsP(insts, 0, alLen(insts), vset)) ||
				((alEqual(top, "ret") ||
						alEqual(top, "tailcall") ||
						alEqual(top, "tailcall.u") ||
						alEqual(top, "tailcall.clo")) &&
					alTruthy(xaAirIpaOpsRefP(xaAirTermArgs(term), vset))))) {
			return true
		} else {
			return xaAirIpaVarEscapesP(blocks, alWrap((b + 1)), nb, vset)
		}
	}
}

// Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`.
func xaAirIpaFreshDsts(ftys any, used any, cnt int64, dsts any, vars any) any {
	if (ftys == nil) {
		return []any{reverse(dsts), reverse(vars), used, cnt}
	} else {
		fr := xaAirOptFreshVar("ipa_f", cnt, used)
		nm := alHead(fr)
		ncnt := alTail(fr)
		return xaAirIpaFreshDsts(
			alTail(ftys),
			alPut(used, nm, true),
			ncnt,
			alCons([]any{nm, alHead(ftys)}, dsts),
			alCons([]any{alSym("var"), nm}, vars),
		)
	}
}

// Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
// Returns `(elem lanes-rest insts-rev used cnt)`.
func xaAirIpaReconElem(c any, lanes any, src any, used any, cnt int64, acc any) any {
	k := alHead(c)
	if alEq(k, alSym("const")) {
		fr := xaAirOptFreshVar("ipa_s", cnt, used)
		return []any{
			[]any{alSym("var"), alHead(fr)},
			lanes,
			alCons(xaAirMkInst([]any{[]any{alHead(fr), "val"}}, "h.const", []any{nth(1, c)}, nil, src, nil), acc),
			alPut(used, alHead(fr), true),
			alTail(fr),
		}
	} else if alEq(k, alSym("f64")) {
		fr := xaAirOptFreshVar("ipa_b", cnt, used)
		return []any{
			[]any{alSym("var"), alHead(fr)},
			alTail(lanes),
			alCons(xaAirMkInst(
				[]any{[]any{alHead(fr), "val"}},
				"h.f64.box",
				[]any{alHead(lanes)},
				[]any{[]any{"kind", "f64"}},
				src,
				nil,
			), acc),
			alPut(used, alHead(fr), true),
			alTail(fr),
		}
	} else {
		return []any{alHead(lanes), alTail(lanes), acc, used, cnt}
	}
}

// Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
// nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
func xaAirIpaReconElems(fcls any, lanes any, tag any, src any, used any, cnt int64, elems any, acc any) any {
	if (fcls == nil) {
		return []any{reverse(elems), acc, used, cnt}
	} else {
		c := alHead(fcls)
		mixP := alEq(alHead(c), alSym("mix"))
		r := func() any {
			if (!alTruthy(mixP)) {
				return xaAirIpaReconElem(c, lanes, src, used, cnt, acc)
			} else if alTruthy(xaAirVInListP(tag, nth(1, c))) {
				return xaAirIpaReconElem([]any{alSym("f64")}, alTail(lanes), src, used, cnt, acc)
			} else {
				return []any{alHead(lanes), alTail(alTail(lanes)), acc, used, cnt}
			}
		}()
		return xaAirIpaReconElems(
			alTail(fcls),
			nth(1, r),
			tag,
			src,
			nth(3, r),
			nth(4, r),
			alCons(nth(0, r), elems),
			nth(2, r),
		)
	}
}

// Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`.
func xaAirIpaEmitRawStores(fvars any, pvar any, k int64, fty any, src any, acc any) any {
	if (fvars == nil) {
		return acc
	} else {
		return xaAirIpaEmitRawStores(
			alTail(fvars),
			pvar,
			alWrap((k + 1)),
			fty,
			src,
			alCons(xaAirMkInst(
				nil,
				"l.store",
				[]any{
					[]any{alSym("imm-type"), fty},
					pvar,
					[]any{alSym("imm-i"), alWrap((16 + alWrap((k * 8))))},
					alHead(fvars),
				},
				nil,
				src,
				nil,
			), acc),
		)
	}
}

// Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
// `(insts-rev used cnt)`.
func xaAirIpaReconRec(sp any, rDst any, elems any, src any, used any, cnt int64, acc any) any {
	kind := nth(1, sp)
	if alEq(kind, alSym("pair")) {
		return []any{alCons(xaAirMkInst([]any{rDst}, "h.cons", elems, nil, src, nil), acc), used, cnt}
	} else if alEq(kind, alSym("vec")) {
		return []any{alCons(xaAirMkInst([]any{rDst}, "h.vec.new", elems, nil, src, nil), acc), used, cnt}
	} else {
		ri := nth(4, sp)
		f1 := xaAirOptFreshVar("ipa_s", cnt, used)
		u1 := alPut(used, alHead(f1), true)
		f2 := xaAirOptFreshVar("ipa_p", alTail(f1), u1)
		pvar := []any{alSym("var"), alHead(f2)}
		fty := func() any { if alEq(alHead(alHead(nth(3, sp))), alSym("i64")) { return "i64" }; return "f64" }()
		cins := xaAirMkInst(
			[]any{[]any{alHead(f1), "val"}},
			"h.const",
			[]any{[]any{alSym("imm-sym"), nth(2, ri)}},
			nil,
			src,
			nil,
		)
		ains := xaAirMkInst(
			[]any{[]any{alHead(f2), "ptr"}},
			"l.alloc",
			[]any{[]any{alSym("imm-i"), nth(0, ri)}, []any{alSym("imm-i"), nth(1, ri)}},
			nil,
			src,
			nil,
		)
		s0 := xaAirMkInst(
			nil,
			"l.store",
			[]any{
				[]any{alSym("imm-type"), "val"},
				pvar,
				[]any{alSym("imm-i"), 8},
				[]any{alSym("var"), alHead(f1)},
			},
			nil,
			src,
			nil,
		)
		acc1 := xaAirIpaEmitRawStores(elems, pvar, 0, fty, src, alCons(s0, alCons(ains, alCons(cins, acc))))
		return []any{
			alCons(xaAirMkInst([]any{rDst}, "l.tag", []any{pvar, []any{alSym("imm-i"), 5}}, nil, src, nil), acc1),
			alPut(u1, alHead(f2), true),
			alTail(f2),
		}
	}
}

// Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
// of those slots. Returns `(dsts insts-rev used cnt)`.
func xaAirIpaMvDsts(cls any, dsts any, src any, used any, cnt int64, nd any, acc any) any {
	if (cls == nil) {
		return []any{reverse(nd), acc, used, cnt}
	} else if alEq(alHead(cls), alSym("f64")) {
		fr := xaAirOptFreshVar("ipa_f", cnt, used)
		return xaAirIpaMvDsts(
			alTail(cls),
			alTail(dsts),
			src,
			alPut(used, alHead(fr), true),
			alTail(fr),
			alCons([]any{alHead(fr), "f64"}, nd),
			alCons(xaAirMkInst(
				[]any{[]any{xaAirVDstName(alHead(dsts)), "val"}},
				"h.f64.box",
				[]any{[]any{alSym("var"), alHead(fr)}},
				[]any{[]any{"kind", "f64"}},
				src,
				nil,
			), acc),
		)
	} else {
		return xaAirIpaMvDsts(alTail(cls), alTail(dsts), src, used, cnt, alCons(alHead(dsts), nd), acc)
	}
}

// Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
// than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
func xaAirIpaSiteSpec(ins any, caller any, vt any, ccaps any, st any) any {
	args := xaAirInstArgs(ins)
	hname := func() any {
		if (alEqual(alStr(xaAirInstOp(ins)), "call") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return alStr(xaAirVOpArg1(alHead(args)))
		} else {
			return nil
		}
	}()
	sp := func() any { if ((hname == nil) || alEqual(hname, xaAirFnName(caller))) { return nil }; return alGet(nth(1, st), hname) }()
	hfn := func() any { if ((!pairp(sp)) || alEq(sp, alSym("none")) || alEq(sp, alSym("pending"))) { return nil }; return alGet(nth(0, st), hname) }()
	if ((!(hfn == nil)) &&
		alTruthy(xaAirIpaCallOkP(ins, vt)) &&
		alTruthy(xaAirCapAllowedP(
			func() any {
				c := xaAirFnCaps(hfn)
				if numberp(c) {
					return c
				} else {
					return 0
				}
			}(),
			ccaps,
		)) &&
		alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(hfn), vt)) &&
		alTruthy(xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(hfn)))) {
		return []any{hname, sp}
	} else {
		return nil
	}
}

// Block under construction `(name params attrs insts-rev)` with `ins` appended.
func xaAirIpaRcPush(cur any, ins any) any {
	return []any{nth(0, cur), nth(1, cur), nth(2, cur), alCons(ins, nth(3, cur))}
}

// Block under construction with the reversed instructions `insts-rev` appended.
func xaAirIpaRcPushAll(cur any, instsRev any) any {
	return []any{nth(0, cur), nth(1, cur), nth(2, cur), xaAppendFast(instsRev, nth(3, cur))}
}

// Finished block of `cur` ending in `term` (the rebuild renumbers ids).
func xaAirIpaRcClose(cur any, term any) any {
	return xaAirMkBlk(0, nth(0, cur), nth(1, cur), xaAirListToVec(reverse(nth(3, cur))), term, nth(2, cur))
}

// Fresh block names for `k` blocks. Returns `(names used cnt)`.
func xaAirIpaFreshBlks(k int64, used any, cnt int64, acc any) any {
	if (k <= 0) {
		return []any{reverse(acc), used, cnt}
	} else {
		fr := xaAirOptFreshVar("ipa_rb", cnt, used)
		return xaAirIpaFreshBlks(
			alWrap((k - 1)),
			alPut(used, alHead(fr), true),
			alTail(fr),
			alCons(alHead(fr), acc),
		)
	}
}

// Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
// to `kname` with it. Returns `(block used cnt)`.
func xaAirIpaRcArm(sp any, tag any, lanes any, aname any, kname any, src any, attrs any, used any, cnt int64) any {
	er := xaAirIpaReconElems(
		alCons([]any{alSym("const"), tag}, alTail(nth(3, sp))),
		alTail(lanes),
		tag,
		src,
		used,
		cnt,
		nil,
		nil,
	)
	fr := xaAirOptFreshVar("ipa_r", nth(3, er), nth(2, er))
	rr := xaAirIpaReconRec(
		sp,
		[]any{alHead(fr), "val"},
		nth(0, er),
		src,
		alPut(nth(2, er), alHead(fr), true),
		alTail(fr),
		nth(1, er),
	)
	term := xaAirMkTerm(
		"jump",
		[]any{[]any{alSym("blk-ref"), kname, []any{[]any{alSym("var"), alHead(fr)}}}},
		src,
		nil,
	)
	return []any{xaAirIpaRcClose([]any{aname, nil, attrs, nth(0, rr)}, term), nth(1, rr), nth(2, rr)}
}

// Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
// Returns `(insts-rev term used cnt)`.
func xaAirIpaRcTest(tag any, tagLane any, then any, els any, src any, used any, cnt int64, acc any) any {
	f1 := xaAirOptFreshVar("ipa_k", cnt, used)
	u1 := alPut(used, alHead(f1), true)
	f2 := xaAirOptFreshVar("ipa_q", alTail(f1), u1)
	return []any{
		alCons(xaAirMkInst(
			[]any{[]any{alHead(f2), "b1"}},
			"h.eq",
			[]any{tagLane, []any{alSym("var"), alHead(f1)}},
			nil,
			src,
			nil,
		), alCons(xaAirMkInst([]any{[]any{alHead(f1), "val"}}, "h.const", []any{tag}, nil, src, nil), acc)),
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(f2)},
				[]any{alSym("blk-ref"), then, nil},
				[]any{alSym("blk-ref"), els, nil},
			},
			src,
			nil,
		),
		alPut(u1, alHead(f2), true),
		alTail(f2),
	}
}

// Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
// the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
func xaAirIpaRcChain(sp any, tags any, anames any, tnames any, lanes any, kname any, cur any, out any, src any, attrs any, used any, cnt int64) any {
	ar := xaAirIpaRcArm(sp, alHead(tags), lanes, alHead(anames), kname, src, attrs, used, cnt)
	if (alTail(tags) == nil) {
		return []any{
			alCons(nth(0, ar), alCons(xaAirIpaRcClose(
				cur,
				xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), alHead(anames), nil}}, src, nil),
			), out)),
			nth(1, ar),
			nth(2, ar),
		}
	} else {
		els := func() any { if (alTail(alTail(tags)) == nil) { return alHead(alTail(anames)) }; return alHead(tnames) }()
		tr := xaAirIpaRcTest(
			alHead(tags),
			alHead(lanes),
			alHead(anames),
			els,
			src,
			nth(1, ar),
			nth(2, ar),
			nth(3, cur),
		)
		closed := xaAirIpaRcClose([]any{nth(0, cur), nth(1, cur), nth(2, cur), nth(0, tr)}, nth(1, tr))
		out1 := alCons(nth(0, ar), alCons(closed, out))
		if (alTail(alTail(tags)) == nil) {
			lr := xaAirIpaRcArm(
				sp,
				alHead(alTail(tags)),
				lanes,
				alHead(alTail(anames)),
				kname,
				src,
				attrs,
				nth(2, tr),
				nth(3, tr),
			)
			return []any{alCons(nth(0, lr), out1), nth(1, lr), nth(2, lr)}
		} else {
			return xaAirIpaRcChain(
				sp,
				alTail(tags),
				alTail(anames),
				alTail(tnames),
				lanes,
				kname,
				[]any{alHead(tnames), nil, attrs, nil},
				out1,
				src,
				attrs,
				nth(2, tr),
				nth(3, tr),
			)
		}
	}
}

// Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
// site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
// `(cur out used cnt)`.
func xaAirIpaRcSite(ins any, snm any, sp any, cur any, out any, attrs any, used any, cnt int64) any {
	dsts := xaAirInstDsts(ins)
	src := xaAirInstSrc(ins)
	tys := xaAirIpaSpecRets(sp)
	cattrs := func() any { if (xaListLen(tys) >= 2) { return []any{[]any{"mv-exact", true}} }; return nil }()
	cargs := alCons([]any{alSym("imm-sym"), snm}, alTail(xaAirInstArgs(ins)))
	if alEq(alHead(sp), alSym("mv")) {
		md := xaAirIpaMvDsts(nth(1, sp), dsts, src, used, cnt, nil, nil)
		cins := xaAirMkInst(nth(0, md), "call", cargs, nil, src, cattrs)
		return []any{
			xaAirIpaRcPushAll(cur, xaAppendFast(nth(1, md), []any{cins})),
			out,
			nth(2, md),
			nth(3, md),
		}
	} else {
		fd := xaAirIpaFreshDsts(tys, used, cnt, nil, nil)
		cins := xaAirMkInst(nth(0, fd), "call", cargs, nil, src, cattrs)
		cur1 := xaAirIpaRcPush(cur, cins)
		if (nth(5, sp) == nil) {
			er := xaAirIpaReconElems(nth(3, sp), nth(1, fd), nil, src, nth(2, fd), nth(3, fd), nil, nil)
			rr := xaAirIpaReconRec(sp, alHead(dsts), nth(0, er), src, nth(2, er), nth(3, er), nth(1, er))
			return []any{xaAirIpaRcPushAll(cur1, nth(0, rr)), out, nth(1, rr), nth(2, rr)}
		} else {
			m := xaListLen(nth(5, sp))
			bn := xaAirIpaFreshBlks(alWrap((alWrap((m + alWrap((m - 2)))) + 1)), nth(2, fd), nth(3, fd), nil)
			names := nth(0, bn)
			kname := alHead(names)
			anames := xaAirIpaTake(alTail(names), m, nil)
			tnames := xaAirIpaDrop(alTail(names), m)
			cr := xaAirIpaRcChain(
				sp,
				nth(5, sp),
				anames,
				tnames,
				nth(1, fd),
				kname,
				cur1,
				out,
				src,
				attrs,
				nth(1, bn),
				nth(2, bn),
			)
			return []any{
				[]any{kname, []any{[]any{xaAirVDstName(alHead(dsts)), "val"}}, attrs, nil},
				nth(0, cr),
				nth(1, cr),
				nth(2, cr),
			}
		}
	}
}

// First `k` elements of `xs`.
func xaAirIpaTake(xs any, k int64, acc any) any {
	if ((k <= 0) || (xs == nil)) {
		return reverse(acc)
	} else {
		return xaAirIpaTake(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// `xs` without its first `k` elements.
func xaAirIpaDrop(xs any, k int64) any {
	if ((k <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaAirIpaDrop(alTail(xs), alWrap((k - 1)))
	}
}

// True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
// the record must not escape, and a `mix` site needs a caller whose blocks may be split.
func xaAirIpaAggSiteOkP(sp any, r any, cx any) any {
	return alAnd(
		(!(alTruthy(xaAirIpaVarEscapesP(nth(2, cx), 0, nth(3, cx), alPut(map[any]any{}, r, true))))),
		func() any {
			return alOr((nth(5, sp) == nil), func() any { return nth(5, cx) })
		},
	)
}

// Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
// split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
// (reversed). Returns `(out st used cnt chg)`.
func xaAirIpaRcInsts(insts any, i int64, n int64, blk any, cx any, cur any, out any, st any, used any, cnt int64, chg any) any {
	if (i >= n) {
		return []any{alCons(xaAirIpaRcClose(cur, xaAirBlkTerm(blk)), out), st, used, cnt, chg}
	} else {
		ins := alVecRef(insts, i)
		ss := func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) { return nil }; return xaAirIpaSiteSpec(ins, nth(0, cx), nth(4, cx), nth(1, cx), st) }()
		sp := func() any { if (ss == nil) { return nil }; return nth(1, ss) }()
		ok := alAnd(
			(!(sp == nil)),
			func() any {
				return alOr(
					alEq(alHead(sp), alSym("mv")),
					func() any {
						return xaAirIpaAggSiteOkP(sp, xaAirVDstName(alHead(xaAirInstDsts(ins))), cx)
					},
				)
			},
		)
		sr := func() any { if alTruthy(ok) { return xaAirIpaGetRetSpec(nth(0, ss), xaAirFnAttrs(nth(0, cx)), st) }; return nil }()
		if (sr == nil) {
			return xaAirIpaRcInsts(
				insts,
				alWrap((i + 1)),
				n,
				blk,
				cx,
				xaAirIpaRcPush(cur, ins),
				out,
				st,
				used,
				cnt,
				chg,
			)
		} else {
			r := xaAirIpaRcSite(
				ins,
				alHead(sr),
				sp,
				cur,
				out,
				func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")) { return []any{"cold"} }; return nil }(),
				used,
				cnt,
			)
			return xaAirIpaRcInsts(
				insts,
				alWrap((i + 1)),
				n,
				blk,
				cx,
				nth(0, r),
				nth(1, r),
				alTail(sr),
				nth(2, r),
				nth(3, r),
				true,
			)
		}
	}
}

// Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`.
func xaAirIpaRcBlks(blocks any, b int64, nb int64, cx any, st any, used any, cnt int64, acc any, chg any) any {
	if (b >= nb) {
		return []any{acc, st, used, cnt, chg}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirIpaRcInsts(
			insts,
			0,
			alLen(insts),
			blk,
			cx,
			[]any{xaAirBlkName(blk), xaAirBlkParams(blk), xaAirBlkAttrs(blk), nil},
			nil,
			st,
			used,
			cnt,
			nil,
		)
		return xaAirIpaRcBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			cx,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			func() any { if alTruthy(nth(4, r)) { return xaAppendFast(nth(0, r), acc) }; return alCons(blk, acc) }(),
			alOr(chg, func() any { return nth(4, r) }),
		)
	}
}

// True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op.
func xaAirIpaSplitOkP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return true
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return nil
	} else if alTruthy(xaAirIpaRegionInstsP(xaAirBlkInsts(alVecRef(blocks, b)), 0)) {
		return nil
	} else {
		return xaAirIpaSplitOkP(blocks, alWrap((b + 1)), nb)
	}
}

// True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`.
func xaAirIpaRegionInstsP(insts any, i int64) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alTruthy(func() any {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		return alOr(xaAirSroaBxRegionOpP(op), func() any { return alEqual(op, "h.case") })
	}()) {
		return true
	} else {
		return xaAirIpaRegionInstsP(insts, alWrap((i + 1)))
	}
}

// Adds every block name of `blocks` from `b` to the name set `used`.
func xaAirIpaBlkNames(blocks any, b int64, nb int64, used any) any {
	if (b >= nb) {
		return used
	} else {
		return xaAirIpaBlkNames(
			blocks,
			alWrap((b + 1)),
			nb,
			alPut(used, xaAirBlkName(alVecRef(blocks, b)), true),
		)
	}
}

// Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller.
func xaAirIpaRetCaller(fn any, st any) any {
	if (!alTruthy(xaAirIpaLoopOptP(fn))) {
		return alCons(fn, st)
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		vt := xaAirFnValtbl(fn)
		ccaps := func() any {
			c := xaAirFnCaps(fn)
			if numberp(c) {
				return c
			} else {
				return 0
			}
		}()
		cx := []any{fn, ccaps, blocks, nb, vt, xaAirIpaSplitOkP(blocks, 0, nb)}
		used := xaAirIpaBlkNames(
			blocks,
			0,
			nb,
			func() any { if mapp(vt) { return vt }; return map[any]any{} }(),
		)
		r := xaAirIpaRcBlks(blocks, 0, nb, cx, st, used, 0, nil, nil)
		if alTruthy(nth(4, r)) {
			return alCons(xaAirOptRebuildFn(fn, xaAirListToVec(reverse(nth(0, r)))), nth(1, r))
		} else {
			return alCons(fn, nth(1, r))
		}
	}
}

// True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop).
func xaAirIpaLoopFnP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")) {
		return true
	} else {
		return xaAirIpaLoopFnP(blocks, alWrap((b + 1)), nb)
	}
}

// One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
// budget goes to the call sites that repeat). Returns `(funcs st changed)`.
func xaAirIpaRetSroaLoop(fs any, loops any, st any, acc any, chg any) any {
	if (fs == nil) {
		return []any{reverse(acc), st, chg}
	} else {
		fn := alHead(fs)
		blks := xaAirFnBlocks(fn)
		r := func() any { if alEq(loops, xaAirIpaLoopFnP(blks, 0, alLen(blks))) { return xaAirIpaRetCaller(fn, st) }; return alCons(fn, st) }()
		nfn := alHead(r)
		return xaAirIpaRetSroaLoop(
			alTail(fs),
			loops,
			alTail(r),
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// True when some name of `ks` has a spec in `specs`.
func xaAirIpaAnySpecP(ks any, specs any) any {
	if (ks == nil) {
		return nil
	} else if pairp(alGet(specs, alHead(ks))) {
		return true
	} else {
		return xaAirIpaAnySpecP(alTail(ks), specs)
	}
}

// Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
// `data-kinds` name the `f64` literals).
func xaAirIpaRetSroa(funcs any, dataKinds any) any {
	if (pairp(funcs) && alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(funcs)), "wasm-compact"))) {
		return funcs
	} else {
		fm := xaAirSroaFnMap(funcs, map[any]any{})
		lcs := xaAirIpaRetLocals(
			mapKeys(xaAirIpaCalledNames(funcs, map[any]any{})),
			fm,
			dataKinds,
			map[any]any{},
			map[any]any{},
		)
		if (alLen(lcs) == 0) {
			return funcs
		} else {
			specs := xaAirIpaSpecFix(mapKeys(lcs), lcs, map[any]any{}, fm, alWrap((alLen(lcs) + 1)))
			if (!(alTruthy(xaAirIpaAnySpecP(mapKeys(specs), specs)))) {
				return funcs
			} else {
				p1 := xaAirIpaRetSroaLoop(funcs, true, []any{fm, specs, map[any]any{}, 0, 0, 0, nil, lcs}, nil, nil)
				p2 := xaAirIpaRetSroaLoop(nth(0, p1), nil, nth(1, p1), nil, nil)
				c1 := reverse(nth(6, nth(1, p2)))
				st2 := xaAirIpaStNewFns(nth(1, p2), nil)
				p3 := xaAirIpaRetSroaLoop(c1, true, st2, nil, nil)
				p4 := xaAirIpaRetSroaLoop(nth(0, p3), nil, nth(1, p3), nil, nil)
				if (alTruthy(nth(2, p1)) || alTruthy(nth(2, p2))) {
					return xaAppendFast(nth(0, p2), xaAppendFast(nth(0, p4), reverse(nth(6, nth(1, p4)))))
				} else {
					return funcs
				}
			}
		}
	}
}

// Pass B state `st` with its list of new clones replaced by `fns`.
func xaAirIpaStNewFns(st any, fns any) any {
	return []any{nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st), fns, nth(7, st)}
}

// Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil.
func xaAirSroaTtImm(op any) any {
	tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
	if alEq(tag, alSym("imm-i")) {
		if (xaAirSroaImmInt(op) == nil) {
			return nil
		} else {
			return op
		}
	} else if (alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t"))) {
		return op
	} else {
		return nil
	}
}

// Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
// 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
func xaAirSroaTtVal(op any, env any, cvm any) any {
	nm := xaAirSroaVname(op)
	v0 := func() any { if ((!(nm == nil)) && alHas(env, nm)) { return alGet(env, nm) }; return op }()
	v := func() any { if (pairp(v0) && alEq(alHead(v0), alSym("cst"))) { return nth(1, v0) }; return v0 }()
	vn := func() any { if symbolp(v) { return nil }; return xaAirSroaVname(v) }()
	if ((!(vn == nil)) && alHas(cvm, vn)) {
		return alGet(cvm, vn)
	} else {
		return v
	}
}

// Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
// symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
func xaAirSroaTtEq(a any, b any) any {
	ia := func() any { if symbolp(a) { return nil }; return xaAirSroaTtImm(a) }()
	ib := func() any { if symbolp(b) { return nil }; return xaAirSroaTtImm(b) }()
	if ((ia == nil) || (ib == nil)) {
		return nil
	} else {
		r := xaAirOptHEvalEq(ia, ib, map[any]any{})
		if (r == nil) {
			return nil
		} else if alTruthy(alTail(r)) {
			return alSym("true")
		} else {
			return alSym("false")
		}
	}
}

// Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
// immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
// word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
// stops before such a block).
func xaAirSroaTtInsts(insts any, i any, n any, env any, cvm any) any {
	if (i >= n) {
		return env
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		d := xaAirSroaDst1(ins)
		args := xaAirInstArgs(ins)
		if ((d == nil) || (!pairp(args))) {
			return nil
		} else if alEqual(op, "h.const") {
			c := xaAirSroaTtImm(alHead(args))
			return xaAirSroaTtInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(env, d, func() any { if (c == nil) { return []any{alSym("var"), d} }; return []any{alSym("cst"), c} }()),
				cvm,
			)
		} else if ((alEqual(op, "h.eq") || alEqual(op, "h.ne")) && pairp(alTail(args))) {
			r := xaAirSroaTtEq(xaAirSroaTtVal(nth(0, args), env, cvm), xaAirSroaTtVal(nth(1, args), env, cvm))
			return xaAirSroaTtInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(env, d, func() any {
					if (r == nil) {
						return []any{alSym("var"), d}
					} else if alEqual(op, "h.eq") {
						return r
					} else if alEq(r, alSym("true")) {
						return alSym("false")
					} else {
						return alSym("true")
					}
				}()),
				cvm,
			)
		} else {
			return nil
		}
	}
}

// Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
// region-local, name, which the safety check then rejects).
func xaAirSroaTtArgs(args any, env any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		nm := xaAirSroaVname(a)
		v := func() any { if ((!(nm == nil)) && alHas(env, nm)) { return alGet(env, nm) }; return a }()
		return xaAirSroaTtArgs(
			alTail(args),
			env,
			alCons(func() any { if (symbolp(v) || alEq(alHead(v), alSym("cst"))) { return a }; return v }(), acc),
		)
	}
}

// Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
// whose condition the walk decided. Nil for any other terminator or an undecided `br`.
func xaAirSroaTtNext(term any, env any) any {
	op := alStr(xaAirTermOp(term))
	args := xaAirTermArgs(term)
	c := func() any { if (alEqual(op, "br") && pairp(args)) { return xaAirSroaTtVal(alHead(args), env, map[any]any{}) }; return nil }()
	e := func() any {
		if alEqual(op, "jump") {
			return alHead(args)
		} else if alEq(c, alSym("true")) {
			return nth(1, args)
		} else if alEq(c, alSym("false")) {
			return nth(2, args)
		} else {
			return nil
		}
	}()
	if alEq(xaAirVOpTag(e), alSym("blk-ref")) {
		return []any{nth(1, e), xaAirSroaTtArgs(nth(2, e), env, nil), (!(alEqual(op, "jump")))}
	} else {
		return nil
	}
}

// Binds block parameters to the walk values of their edge arguments.
func xaAirSroaTtBind(ps any, args any, env any) any {
	if ((ps == nil) || (args == nil)) {
		return env
	} else {
		return xaAirSroaTtBind(alTail(ps), alTail(args), alPut(env, xaAirVParamName(alHead(ps)), alHead(args)))
	}
}

// Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
// join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
// predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
// the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
// chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
// cycle without one.
func xaAirSroaTtWalk(name any, args any, env any, cx any, steps int64, decided any, region any) any {
	bi := alGet(nth(1, cx), name)
	blk := func() any { if (bi == nil) { return nil }; return alVecRef(nth(0, cx), bi) }()
	first := (alLen(region) == 0)
	if ((blk == nil) ||
		alHas(nth(3, cx), name) ||
		alHas(region, name) ||
		(steps <= 0) ||
		alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "loop-header")) ||
		(!(xaListLen(xaAirBlkParams(blk)) == xaListLen(args)))) {
		return nil
	} else {
		single := alOr(first, func() any { return (xaListLen(alGet(nth(2, cx), name)) == 1) })
		insts := xaAirBlkInsts(blk)
		env1 := xaAirSroaTtBind(xaAirBlkParams(blk), args, env)
		env2 := func() any { if alTruthy(single) { return xaAirSroaTtInsts(insts, 0, alLen(insts), env1, nth(4, cx)) }; return nil }()
		nx := func() any { if (env2 == nil) { return nil }; return xaAirSroaTtNext(xaAirBlkTerm(blk), env2) }()
		if (!(nx == nil)) {
			return xaAirSroaTtWalk(
				nth(0, nx),
				nth(1, nx),
				env2,
				cx,
				alWrap((steps - 1)),
				alOr(decided, func() any { return nth(2, nx) }),
				alPut(region, name, true),
			)
		} else if alTruthy(first) {
			return nil
		} else {
			return []any{name, args, decided, region}
		}
	}
}

// Adds the parameters and destinations of the region blocks `names` to the set `s`.
func xaAirSroaTtDefs(names any, cx any, s any) any {
	if (names == nil) {
		return s
	} else {
		blk := alVecRef(nth(0, cx), alGet(nth(1, cx), alHead(names)))
		return xaAirSroaTtDefs(
			alTail(names),
			cx,
			xaAirSroaDefsInsts(
				xaAirBlkInsts(blk),
				0,
				alLen(xaAirBlkInsts(blk)),
				xaAirSroaDefsDsts(xaAirBlkParams(blk), s),
			),
		)
	}
}

// True when an operand of `ops` (block-reference arguments included) names a member of `rn`.
func xaAirSroaTtOpsUseP(ops any, rn any) any {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if (alEq(tag, alSym("var")) && alHas(rn, nth(1, op))) {
			return true
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirSroaTtOpsUseP(xaAppendFast(nth(2, op), alTail(ops)), rn)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirSroaTtOpsUseP(alCons(nth(2, op), alTail(ops)), rn)
		} else {
			return xaAirSroaTtOpsUseP(alTail(ops), rn)
		}
	}
}

// True when a `len-of` fact of `facts` names a member of `rn`.
func xaAirSroaTtFactsUseP(facts any, rn any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alHead(alHead(facts)), "len-of") &&
		alHas(rn, nth(1, alHead(facts)))) {
		return true
	} else {
		return xaAirSroaTtFactsUseP(alTail(facts), rn)
	}
}

// True when an instruction of `insts` from `i` reads a member of `rn`.
func xaAirSroaTtInstsUseP(insts any, i any, n any, rn any) any {
	if (i >= n) {
		return nil
	} else if (alTruthy(xaAirSroaTtOpsUseP(xaAirInstArgs(alVecRef(insts, i)), rn)) ||
		alTruthy(xaAirSroaTtFactsUseP(xaAirInstFacts(alVecRef(insts, i)), rn))) {
		return true
	} else {
		return xaAirSroaTtInstsUseP(insts, alWrap((i + 1)), n, rn)
	}
}

// True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact).
func xaAirSroaTtParamsUseP(ps any, rn any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(xaAirSroaTtFactsUseP(
		func() any { if (pairp(alTail(alHead(ps))) && pairp(alTail(alTail(alHead(ps))))) { return nth(2, alHead(ps)) }; return nil }(),
		rn,
	)) {
		return true
	} else {
		return xaAirSroaTtParamsUseP(alTail(ps), rn)
	}
}

// Worklist search from the thread target: true when a block reachable without entering the region reads a region
// name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
func xaAirSroaTtUnsafeP(work any, cx any, region any, rn any, seen any) any {
	if (work == nil) {
		return nil
	} else {
		nm := alHead(work)
		bi := alGet(nth(1, cx), nm)
		if (alHas(seen, nm) || alHas(region, nm) || (bi == nil)) {
			return xaAirSroaTtUnsafeP(alTail(work), cx, region, rn, seen)
		} else {
			blk := alVecRef(nth(0, cx), bi)
			insts := xaAirBlkInsts(blk)
			if (alTruthy(xaAirSroaTtInstsUseP(insts, 0, alLen(insts), rn)) ||
				alTruthy(xaAirSroaTtParamsUseP(xaAirBlkParams(blk), rn)) ||
				alTruthy(xaAirSroaTtOpsUseP(xaAirTermArgs(xaAirBlkTerm(blk)), rn))) {
				return true
			} else {
				return xaAirSroaTtUnsafeP(
					xaAppendFast(xaAirSroaSuccNames(blk, map[any]any{}), alTail(work)),
					cx,
					region,
					rn,
					alPut(seen, nm, true),
				)
			}
		}
	}
}

// Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
// ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
// block it reaches without re-entering the region may read a region name.
func xaAirSroaTtEdge(e any, pname any, cx any) any {
	w := func() any { if alEq(xaAirVOpTag(e), alSym("blk-ref")) { return xaAirSroaTtWalk(nth(1, e), nth(2, e), map[any]any{}, cx, 12, nil, map[any]any{}) }; return nil }()
	if ((w == nil) || (!(alTruthy(nth(2, w)))) || alEqual(nth(0, w), pname) || alHas(nth(3, w), pname)) {
		return nil
	} else {
		tb := alVecRef(nth(0, cx), alGet(nth(1, cx), nth(0, w)))
		rn := xaAirSroaTtDefs(mapKeys(nth(3, w)), cx, map[any]any{})
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(tb), "loop-header")) ||
			alTruthy(xaAirSroaTtOpsUseP(nth(1, w), rn)) ||
			alTruthy(xaAirSroaTtUnsafeP([]any{nth(0, w)}, cx, nth(3, w), rn, map[any]any{}))) {
			return nil
		} else {
			return []any{alSym("blk-ref"), nth(0, w), nth(1, w)}
		}
	}
}

// Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`.
func xaAirSroaTtTermOps(ops any, pname any, cx any, acc any) any {
	if (ops == nil) {
		return alCons(reverse(acc), nil)
	} else {
		ne := xaAirSroaTtEdge(alHead(ops), pname, cx)
		if (ne == nil) {
			return xaAirSroaTtTermOps(alTail(ops), pname, cx, alCons(alHead(ops), acc))
		} else {
			return alCons(xaAppendFast(reverse(acc), alCons(ne, alTail(ops))), true)
		}
	}
}

// Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads.
func xaAirSroaTtScan(blocks any, b int64, nb int64, cx any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		op := alStr(xaAirTermOp(term))
		r := func() any { if (alEqual(op, "jump") || alEqual(op, "br")) { return xaAirSroaTtTermOps(xaAirTermArgs(term), xaAirBlkName(blk), cx, nil) }; return nil }()
		if ((r == nil) || (!alTruthy(alTail(r)))) {
			return xaAirSroaTtScan(blocks, alWrap((b + 1)), nb, cx)
		} else {
			return xaAirOptHMergeBlks(
				blocks,
				0,
				nb,
				alPut(map[any]any{}, b, xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirBlkInsts(blk),
					xaAirMkTerm(op, alHead(r), xaAirTermSrc(term), xaAirTermAttrs(term)),
					xaAirBlkAttrs(blk),
				)),
				nil,
			)
		}
	}
}

// Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads.
func xaAirSroaTtLoop(blocks any, nb int64, blkidx any, cvm any, fuel int64, chg any) any {
	if (fuel <= 0) {
		if alTruthy(chg) {
			return blocks
		} else {
			return nil
		}
	} else {
		cfg := xaAirSroaCfgLoop(blocks, 0, nb, map[any]any{}, map[any]any{})
		r := xaAirSroaTtScan(blocks, 0, nb, []any{blocks, blkidx, alHead(cfg), alTail(cfg), cvm})
		if (r == nil) {
			if alTruthy(chg) {
				return blocks
			} else {
				return nil
			}
		} else {
			return xaAirSroaTtLoop(r, nb, blkidx, cvm, alWrap((fuel - 1)), true)
		}
	}
}

// Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads).
func xaAirSroaTtFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 3) || (nb > 600) || alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return fn
	} else {
		r := xaAirSroaTtLoop(
			blocks,
			nb,
			xaAirSroaBlkidx(blocks, 0, nb, map[any]any{}),
			xaAirSroaCvScan(blocks, 0, nb, map[any]any{}),
			8,
			nil,
		)
		if (r == nil) {
			return fn
		} else {
			return xaAirOptRebuildFn(fn, r)
		}
	}
}

// Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
// to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
func xaAirSroaF1Params(ps any, args any, j int64, bname any, acc any) any {
	if ((ps == nil) || (args == nil)) {
		return acc
	} else {
		p := alHead(ps)
		a := alHead(args)
		ok := ((func() any { if (pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return nth(2, p) }; return nil }() == nil) &&
			(!(xaAirSroaVname(a) == nil)) &&
			(!(alEqual(xaAirSroaVname(a), xaAirVParamName(p)))))
		return xaAirSroaF1Params(
			alTail(ps),
			alTail(args),
			alWrap((j + 1)),
			bname,
			func() any { if alTruthy(ok) { return alCons(alPut(alHead(acc), xaAirVParamName(p), a), alPut(alTail(acc), bname, alCons(j, alGet(alTail(acc), bname)))) }; return acc }(),
		)
	}
}

// Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
// lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
func xaAirSroaF1Plan(blocks any, b int64, nb int64, inc any, badt any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		nm := xaAirBlkName(blk)
		es := alGet(inc, nm)
		return xaAirSroaF1Plan(
			blocks,
			alWrap((b + 1)),
			nb,
			inc,
			badt,
			func() any { if ((xaAirBlkParams(blk) == nil) || alHas(badt, nm) || (!pairp(es)) || (!(alTail(es) == nil))) { return acc }; return xaAirSroaF1Params(xaAirBlkParams(blk), alHead(es), 0, nm, acc) }(),
		)
	}
}

// Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
// them (a cycle).
func xaAirSroaF1Final(op any, subst any, fuel int64) any {
	nm := xaAirSroaVname(op)
	rep := func() any { if (nm == nil) { return nil }; return alGet(subst, nm) }()
	if (rep == nil) {
		return op
	} else if (fuel <= 0) {
		return nil
	} else {
		return xaAirSroaF1Final(rep, subst, alWrap((fuel - 1)))
	}
}

// `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
// keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
// single-predecessor parameters would exceed and leave a dropped parameter in use.
func xaAirSroaF1Flatten(keys any, subst any, out any) any {
	if (keys == nil) {
		return out
	} else {
		fin := xaAirSroaF1Final(alGet(subst, alHead(keys)), subst, alLen(subst))
		if (fin == nil) {
			return nil
		} else {
			return xaAirSroaF1Flatten(alTail(keys), subst, alPut(out, alHead(keys), fin))
		}
	}
}

// Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
// itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
func xaAirSroaF1Fn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	cfg := xaAirSroaCfgLoop(blocks, 0, nb, map[any]any{}, map[any]any{})
	pl := xaAirSroaF1Plan(blocks, 1, nb, alHead(cfg), alTail(cfg), alCons(map[any]any{}, map[any]any{}))
	flat := func() any { if (alLen(alHead(pl)) == 0) { return nil }; return xaAirSroaF1Flatten(mapKeys(alHead(pl)), alHead(pl), map[any]any{}) }()
	if (flat == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(
			fn,
			xaAirSroaRwBlocks(
				blocks,
				0,
				nb,
				xaAirSroaBlkidx(blocks, 0, nb, map[any]any{}),
				map[any]any{},
				[]any{map[any]any{}, flat, map[any]any{}, alTail(pl), map[any]any{}, nil},
				nil,
			),
		)
	}
}

// Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
// the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
func xaAirSroaTtSettle(fn any, fuel int64) any {
	f1 := xaAirSroaF1Fn(fn)
	cf := xaAirOptHCfold(f1)
	pr := xaAirOptPruneUnreachable(cf)
	if ((fuel <= 0) || (alEq(f1, fn) && alEq(cf, f1) && alEq(pr, cf))) {
		return pr
	} else {
		return xaAirSroaTtSettle(pr, alWrap((fuel - 1)))
	}
}

// Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads.
func xaAirSroaTtClean(fn any) any {
	t1 := xaAirSroaTtFn(fn)
	if alEq(t1, fn) {
		return fn
	} else {
		return xaAirSroaTtSettle(xaAirOptPruneUnreachable(t1), 4)
	}
}

// Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
// `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
func xaAirIpaRetStSrcA() any {
	lo := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	return alCat("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n", lo, "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n", "  (func use_rmv ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n", "  (func rv2_loop ((a f64) (b f64)) -> (val)\n", lo, "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n", "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n", "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n", "      (= (z f64) (l.fadd x y))\n      (ret z)))\n")
}

// Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
// a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
// record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
func xaAirIpaRetStSrcB() any {
	lo := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	return alCat("  (func rres_loop ((a f64) (n i64)) -> (val)\n", lo, "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n", "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n", "    (block lp2 ()\n      (jump lp x k1))\n", "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (e val) (h.vec.new te m))\n      (ret e))\n", "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n", "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n", "  (func use_rres ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n", "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n", "  (func use_rres_esc ((a f64)) -> (val)\n", lo, "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n", "  (func tt_join ((a f64) (f b1)) -> (f64)\n", lo, "    (block entry ((a f64) (f b1))\n      (br f ok er))\n", "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n", "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n", "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n", "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n", "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n", "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n", "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n", "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n", "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n")
}

// Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
// threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
// threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
func xaAirIpaRetStSrcC() any {
	lo := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	return alCat("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val))\n      (ret x)))\n", "  (func tt_hdr ((k val) (tag val)) -> (val)\n", lo, "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n", "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n", "      (= (c b1) (h.eq tv g))\n      (br c th el))\n", "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n", "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n", "    (block dn ()\n      (ret r))\n", "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n", "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n", "  (func tt_lenf ((x val) (c b1)) -> (val)\n", lo, "    (block entry ((x val) (c b1))\n      (br c pa pb))\n", "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n", "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n", "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n", "      (br e (tg x) (ot x)))\n", "    (block tg ((w val ((len-of v))))\n      (ret w))\n", "    (block ot ((u val))\n      (ret u)))\n", "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n", "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n", "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n", "      (ret bx by)))\n", "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n", lo, "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n", "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n")
}

// Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it.
func xaAirIpaRetStChainBlks(k int64, n int64, acc any) any {
	if (k > n) {
		return acc
	} else {
		ks := alStr(k)
		hdr := alCat("    (block c", alCat(ks, alCat(" ((p", alCat(ks, " val))\n"))))
		term := func() any { if (k == n) { return alCat("      (ret p", alCat(ks, ")))\n")) }; return alCat("      (jump c", alCat(alStr(alWrap((k + 1))), alCat(" p", alCat(ks, "))\n")))) }()
		return xaAirIpaRetStChainBlks(alWrap((k + 1)), n, alCat(acc, alCat(hdr, term)))
	}
}

// Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
// the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
func xaAirIpaRetStChainSrc(n int64) any {
	return alCat("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n", alCat("    (block entry ((x val))\n      (jump c1 x))\n", xaAirIpaRetStChainBlks(1, n, "")))
}

// First block-reference target of the terminator of block `bname` in `fn`, or nil.
func xaAirIpaRetStTarget(fn any, bname any) any {
	blocks := xaAirFnBlocks(fn)
	bi := alGet(xaAirSroaBlkidx(blocks, 0, alLen(blocks), map[any]any{}), bname)
	ops := func() any { if (bi == nil) { return nil }; return xaAirTermArgs(xaAirBlkTerm(alVecRef(blocks, bi))) }()
	ref := xaAirIpaRetStFirstRef(ops)
	if (ref == nil) {
		return nil
	} else {
		return nth(1, ref)
	}
}

// First block reference among the terminator operands `ops`, or nil.
func xaAirIpaRetStFirstRef(ops any) any {
	if (ops == nil) {
		return nil
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("blk-ref")) {
		return alHead(ops)
	} else {
		return xaAirIpaRetStFirstRef(alTail(ops))
	}
}

// Operand returned by the last block of `fn`.
func xaAirIpaRetStLastRet(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return alHead(xaAirTermArgs(xaAirBlkTerm(alVecRef(blocks, alWrap((alLen(blocks) - 1))))))
}

// Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
// threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
// declares the trap effect. Returns the failing check names consed onto `acc`.
func xaAirIpaRetSelftestB(acc any) any {
	pr := xaAirParseStr(alCat("(air-module st_ipa_ret_b\n", alCat(xaAirIpaRetStSrcC(), alCat(xaAirIpaRetStChainSrc(75), ")\n"))))
	if alTruthy(xaAirErrP(pr)) {
		return alCons(alCat("ipa-ret-b-parse: ", alStr(alTail(pr))), acc)
	} else {
		m0 := alTail(pr)
		ch := xaAirSroaF1Fn(xaAirOptLicmStFindFn(m0, "f1_chain"))
		hd := xaAirSroaTtClean(xaAirOptLicmStFindFn(m0, "tt_hdr"))
		lf := xaAirSroaTtClean(xaAirOptLicmStFindFn(m0, "tt_lenf"))
		f1 := xaAirIpaRetSroa(xaAirModFuncs(m0), map[any]any{})
		nt := xaAirIpaRetStClone(f1, "rmv_nt")
		v0 := xaAirVerifyMod(m0)
		v1 := xaAirVerifyMod(xaAirIpaRetStMod(m0, []any{xaAirOptLicmStFindFn(m0, "tt_work"), ch, hd, lf}))
		v2 := xaAirVerifyMod(xaAirIpaRetStMod(m0, f1))
		return xaAppendFast(
			xaAirOptLicmStFails(
				[]any{
					xaAirOptLicmStCheck((!(alHead(v0) == nil)), "ipa-ret-b-fixture-verify"),
					xaAirOptLicmStCheck(
						alEqual(xaAirIpaRetStLastRet(ch), []any{alSym("var"), "x"}),
						"ipa-ret-f1-chain75-flattened",
					),
					xaAirOptLicmStCheck((!(alHead(v1) == nil)), "ipa-ret-f1-thread-verify"),
					xaAirOptLicmStCheck(
						alEqual(xaAirIpaRetStTarget(hd, "bk"), "hd"),
						"ipa-ret-thread-keeps-loop-header",
					),
					xaAirOptLicmStCheck(
						alEqual(xaAirIpaRetStTarget(lf, "pa"), "jn"),
						"ipa-ret-thread-param-fact-use",
					),
					xaAirOptLicmStCheck(
						((!(nt == nil)) && (!((xaAirFnEffects(nt) & xaAirEffBit("trap")) == 0))),
						"ipa-ret-clone-trap-effect",
					),
					xaAirOptLicmStCheck((!(alHead(v2) == nil)), "ipa-ret-b-out-verify"),
				},
				nil,
			),
			acc,
		)
	}
}

// Module `m0` with its functions replaced by `fs`.
func xaAirIpaRetStMod(m0 any, fs any) any {
	return xaAirMkMod(xaAirModName(m0), xaAirModData(m0), fs, xaAirModAttrs(m0))
}

// First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil.
func xaAirIpaRetStClone(fns any, owner any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(xaAirVGetAttr(xaAirFnAttrs(alHead(fns)), "ipa-owner"), alCons(true, owner)) {
		return alHead(fns)
	} else {
		return xaAirIpaRetStClone(alTail(fns), owner)
	}
}

// Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil.
func xaAirIpaRetStRets(fns any, owner any) any {
	if (fns == nil) {
		return nil
	} else if alEqual(xaAirVGetAttr(xaAirFnAttrs(alHead(fns)), "ipa-owner"), alCons(true, owner)) {
		return xaAirFnRets(alHead(fns))
	} else {
		return xaAirIpaRetStRets(alTail(fns), owner)
	}
}

// Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
// after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
// every result. Returns nil on success or a list of failing check names.
func xaAirIpaRetSelftest() any {
	pr := xaAirParseStr(alCat("(air-module st_ipa_ret\n", alCat(xaAirIpaRetStSrcA(), xaAirIpaRetStSrcB())))
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("ipa-ret-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		f1 := xaAirIpaRetSroa(xaAirModFuncs(m0), map[any]any{})
		f2 := xaAirSroaStMap(f1, nil)
		mb := xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f1, xaAirModAttrs(m0))
		m := xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f2, xaAirModAttrs(m0))
		tj := xaAirOptHFnDk(xaAirOptLicmStFindFn(m0, "tt_join"), map[any]any{})
		mt := xaAirMkMod(xaAirModName(m0), xaAirModData(m0), []any{tj}, xaAirModAttrs(m0))
		v0 := xaAirVerifyMod(m0)
		v1 := xaAirVerifyMod(m)
		v2 := xaAirVerifyMod(mt)
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck((!(alHead(v0) == nil)), "ipa-ret-fixture-verify"),
				xaAirOptLicmStCheck((!(alHead(v1) == nil)), "ipa-ret-out-verify"),
				xaAirOptLicmStCheck(
					alEqual(xaAirIpaRetStRets(f1, "rmv_loop"), []any{"f64", "f64"}),
					"ipa-ret-mv-f64-lanes",
				),
				xaAirOptLicmStCheck(
					alEqual(xaAirIpaRetStRets(f1, "rmv_fwd"), []any{"f64", "f64"}),
					"ipa-ret-mv-forwarder",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "use_rmv", "call") == 1) && (xaAirSroaStN(m, "use_rmv", "h.f64.box") == 0)),
					"ipa-ret-mv-caller-unboxed",
				),
				xaAirOptLicmStCheck(
					alEqual(xaAirIpaRetStRets(f1, "rv2_loop"), []any{"f64", "f64"}),
					"ipa-ret-raw-f64-lanes",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "use_rv2", "l.alloc") == 0), "ipa-ret-raw-f64-zero-alloc"),
				xaAirOptLicmStCheck(
					alEqual(xaAirIpaRetStRets(f1, "rres_loop"), []any{"val", "val", "f64"}),
					"ipa-ret-mix-lanes",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(mb, "use_rres", "h.vec.new") == 2) &&
						(xaAirSroaStN(mb, "use_rres", "h.eq") == 1)),
					"ipa-ret-mix-tag-dispatch",
				),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "use_rres", "h.vec.new") == 0), "ipa-ret-mix-record-gone"),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(mb, "use_rres_esc", "h.vec.new") == 0) &&
						alEq(xaAirOptLicmStFindFn(mb, "use_rres_esc"), xaAirOptLicmStFindFn(m0, "use_rres_esc"))),
					"ipa-ret-mix-escape-not-rewritten",
				),
				xaAirOptLicmStCheck((!(alHead(v2) == nil)), "ipa-ret-thread-verify"),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(mt, "tt_join", "h.f64.box") == 0) &&
						(xaAirSroaStN(mt, "tt_join", "h.vec.new") == 0)),
					"ipa-ret-thread-box-gone",
				),
			},
			xaAirOptLlSbSelftest(xaAirIpaRetSelftestB(nil)),
		)
	}
}

// AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`).
// local
func xaAirOptSbStFwdSrc() any {
	return alCat("(air-module st_sb_fwd\n", "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n", "    (attrs (effects read trap noreturn) loop-opt)\n", "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n", "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n", "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n", "    (block pre2 () (jump (fwd n)))\n", "    (block fwd ((r13 val)) (jump (join r13)))\n", "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n", "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n", "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n", "    (block hot () (ret r13))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done ((rv val)) (ret rv))))\n")
}

// AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards.
// local
func xaAirOptLlStGuardSrc() any {
	return alCat("(air-module st_ll_guard\n", "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n", "    (attrs (effects read div) loop-opt)\n", "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n", "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n", "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n", "    (attrs (effects read trap div) loop-opt)\n", "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n", "  (func leaf_tot ((n i64)) -> (val)\n", "    (attrs (effects read) total loop-opt)\n", "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n", "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n", "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n", "  (func c_nodiv () -> (val)\n", "    (attrs (effects read trap) loop-opt)\n", "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n")
}

// Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance).
// local
func xaAirOptLlSbSelftest(acc any) any {
	ps := xaAirParseStr(xaAirOptSbStFwdSrc())
	ms := func() any { if alTruthy(alHead(ps)) { return alTail(ps) }; return nil }()
	fs1 := func() any { if alTruthy(ms) { return xaAirOptLStrBypassFn(alHead(xaAirModFuncs(ms))) }; return nil }()
	ms1 := func() any { if alTruthy(fs1) { return xaAirMkMod(xaAirModName(ms), xaAirModData(ms), []any{fs1}, xaAirModAttrs(ms)) }; return nil }()
	pl := xaAirParseStr(xaAirOptLlStGuardSrc())
	ml := func() any { if alTruthy(alHead(pl)) { return alTail(pl) }; return nil }()
	fl1 := func() any { if alTruthy(ml) { return xaAirOptHInlineLeafLoopsFns(xaAirModFuncs(ml), map[any]any{}) }; return nil }()
	ml1 := func() any { if alTruthy(fl1) { return xaAirMkMod(xaAirModName(ml), xaAirModData(ml), fl1, xaAirModAttrs(ml)) }; return nil }()
	fc1 := func() any { if alTruthy(ml1) { return xaAirOptLicmStFindFn(ml1, "c_lenof") }; return nil }()
	fc2 := func() any { if alTruthy(ml1) { return xaAirOptLicmStFindFn(ml1, "c_nodiv") }; return nil }()
	return xaAirOptLicmStFails(
		[]any{
			xaAirOptLicmStCheck(
				((!(ms1 == nil)) && (!(alHead(xaAirVerifyMod(ms1)) == nil))),
				"sb-peel-fwd-dom",
			),
			xaAirOptLicmStCheck(
				((!(ml1 == nil)) && (!(alHead(xaAirVerifyMod(ml1)) == nil))),
				"ll-guard-verify",
			),
			xaAirOptLicmStCheck(((!(fc1 == nil)) && (alLen(xaAirFnBlocks(fc1)) == 1)), "ll-lenof-reject"),
			xaAirOptLicmStCheck(
				((!(fc2 == nil)) && (!((xaAirFnEffects(fc2) & 64) == 0))),
				"ll-div-eff-prop",
			),
		},
		acc,
	)
}

// True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact.
func xaAirOptLlParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else {
		fs := xaAirVParamFacts(alHead(ps))
		if (alTruthy(xaAirVHasFactP(fs, "unique")) ||
			alTruthy(xaAirVHasFactP(fs, "young")) ||
			alTruthy(xaAirVHasFactP(fs, "consuming")) ||
			alTruthy(xaAirVHasFactP(fs, "noescape")) ||
			alTruthy(xaAirVHasFactP(fs, "len-of"))) {
			return nil
		} else {
			return xaAirOptLlParamsOkP(alTail(ps))
		}
	}
}

// local
func xaAirOptLlPureRtP(rtn any) any {
	return (alEqual(rtn, "rt_b_i64_vec_ref") ||
		alEqual(rtn, "rt_b_i32_vec_ref") ||
		alEqual(rtn, "rt_b_i64_vec_set") ||
		alEqual(rtn, "rt_b_i32_vec_set") ||
		alEqual(rtn, "rt_fbip_i64_vec_set") ||
		alEqual(rtn, "rt_fbip_i32_vec_set") ||
		alEqual(rtn, "rt_b_i64_vec_len") ||
		alEqual(rtn, "rt_b_i32_vec_len"))
}

// True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
// loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
// local
func xaAirOptLlInstOkP(ins any, valtbl any, dataKinds any, cname any, vecOk any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	info := xaAirOpInfo(op)
	as := xaAirInstArgs(ins)
	at := xaAirInstAttrs(ins)
	sF64Ok := alAnd(
		vecOk,
		func() any {
			return alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						pairp(as),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")),
								func() any {
									return xaAirOptLlPureRtP(alStr(xaAirVOpArg1(alHead(as))))
								},
							)
						},
					)
				},
			)
		},
	)
	return alAnd(
		(!(info == nil)),
		func() any {
			return func() any {
				if alTruthy(sF64Ok) {
					return alAnd(
						(!alTruthy(xaAirVIsConsumingP(ins))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(at, "ret-guard")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(at, "handler")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(at, "noinline")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(at, "caps")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(at, "safepoint")))),
																func() any {
																	return alAnd(
																		(xaAirVGetAttr(at, "cap") == nil),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))),
																				func() any {
																					return alAnd(
																						(!(alTruthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), valtbl)))),
																						func() any {
																							return xaAirOptHInlineDataOkP(as, dataKinds)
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
				} else {
					return alAnd(
						(!alTruthy(xaAirVAnyCallOpP(op))),
						func() any {
							return alAnd(
								(!(alEqual(op, "h.cons"))),
								func() any {
									return alAnd(
										(!(alEqual(op, "h.vec.new"))),
										func() any {
											return alAnd(
												(!(alEqual(op, "h.f64.box"))),
												func() any {
													return alAnd(
														(!(alEqual(op, "h.clo.new"))),
														func() any {
															return alAnd(
																(!(alEqual(op, "h.vec.make"))),
																func() any {
																	return alAnd(
																		(!(alEqual(op, "h.pvec.new"))),
																		func() any {
																			return alAnd(
																				(!(alEqual(op, "l.alloc"))),
																				func() any {
																					return alAnd(
																						(!(alEqual(op, "l.store"))),
																						func() any {
																							return alAnd(
																								(!(alEqual(op, "l.storex"))),
																								func() any {
																									return alAnd(
																										(!(alEqual(op, "l.store.wb"))),
																										func() any {
																											return alAnd(
																												(!(alEqual(op, "l.tc.store"))),
																												func() any {
																													return alAnd(
																														(!(alEqual(op, "l.alloca"))),
																														func() any {
																															return alAnd(
																																((nth(4, info) & 158) == 0),
																																func() any {
																																	return alAnd(
																																		((nth(5, info) & 193) == 0),
																																		func() any {
																																			return xaAirOptHInlineInstOkP(ins, valtbl, dataKinds, true, cname)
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
				}
			}()
		},
	)
}

// Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H.
func xaAirOptLlInstsOkP(insts []any, i int64, n int64, valtbl any, dataKinds any, cname any, singleP any) any {
	if (i >= n) {
		return true
	} else if (!(alTruthy(xaAirOptLlInstOkP(alVecRef(insts, i), valtbl, dataKinds, cname, singleP)))) {
		return nil
	} else {
		return xaAirOptLlInstsOkP(insts, alWrap((i + 1)), n, valtbl, dataKinds, cname, singleP)
	}
}

// Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject.
// local
func xaAirOptLlBlksOk(blocks []any, b int64, nb int64, valtbl any, blkidx any, dataKinds any, cname any, singleP any, ni int64, nret int64, maxI int64) any {
	if (b >= nb) {
		if (nret >= 1) {
			return ni
		} else {
			return -1
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		k := alLen(insts)
		ni1 := alWrap((ni + k))
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		tmOk := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					xaAirOptHInlineDataOkP(tas, dataKinds),
					func() any {
						return alAnd(
							xaAirOptHInlineTermRefsValidP(tas, blkidx),
							func() any {
								return alAnd(
									(xaAirTermAttrs(tm) == nil),
									func() any {
										return alOr(
											alEqual(top, "jump"),
											func() any {
												return alOr(
													alEqual(top, "br"),
													func() any {
														return alOr(
															alEqual(top, "switch"),
															func() any {
																return alOr(
																	xaAirOptNonuserTrapP(top, tas),
																	func() any {
																		return alAnd(
																			alEqual(top, "ret"),
																			func() any {
																				return alAnd((xaListLen(tas) == 1), func() any { return xaAirOptLicmVarP(alHead(tas)) })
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
		if ((ni1 <= maxI) &&
			alTruthy(tmOk) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), valtbl)) &&
			alTruthy(xaAirOptLlParamsOkP(xaAirBlkParams(blk))) &&
			alTruthy(xaAirOptLlInstsOkP(insts, 0, k, valtbl, dataKinds, cname, singleP))) {
			return xaAirOptLlBlksOk(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				blkidx,
				dataKinds,
				cname,
				singleP,
				ni1,
				func() any { if alEqual(top, "ret") { return alWrap((nret + 1)) }; return nret }(),
				maxI,
			)
		} else {
			return -1
		}
	}
}

// Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module.
// local
func xaAirOptLlCntInsts(insts []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		return xaAirOptLlCntInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) {
					nm := alStr(xaAirVOpArg1(alHead(as)))
					old := alGet(acc, nm)
					return alPut(acc, nm, func() any { if (old == nil) { return 1 }; return alWrap((old + 1)) }())
				} else {
					return acc
				}
			}(),
		)
	}
}

// Counts direct calls across blocks `b..nb-1` of one function.
// local
func xaAirOptLlCntBlks(blocks []any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		a1 := xaAirOptLlCntInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), acc)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		a2 := func() any {
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(tas) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
				nm := alStr(xaAirVOpArg1(alHead(tas)))
				old := alGet(a1, nm)
				return alPut(a1, nm, func() any { if (old == nil) { return 1 }; return alWrap((old + 1)) }())
			} else {
				return a1
			}
		}()
		return xaAirOptLlCntBlks(blocks, alWrap((b + 1)), nb, a2)
	}
}

func xaAirOptLlCntFns(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaAirOptLlCntFns(alTail(fns), xaAirOptLlCntBlks(blks, 0, alLen(blks), acc))
	}
}

// local
func xaAirOptLlOneLhP(blocks []any, b int64, nb int64, cnt int64) any {
	if (cnt > 1) {
		return nil
	} else if (b >= nb) {
		return true
	} else {
		return xaAirOptLlOneLhP(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "loop-header")) { return alWrap((cnt + 1)) }; return cnt }(),
		)
	}
}

// Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
// `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
// local
func xaAirOptLlBuildCands(fns any, dataKinds any, cnts any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		attrs := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		sites := func() any {
			c := alGet(cnts, nm)
			if (c == nil) {
				return 0
			} else {
				return c
			}
		}()
		sizeP := alOr(
			xaAirVHasAttrP(attrs, "opt-size"),
			func() any {
				return xaAirVHasAttrP(attrs, "wasm-compact")
			},
		)
		singleP := ((sites == 1) &&
			(!(alTruthy(xaAirVHasAttrP(attrs, "entry")))) &&
			(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))))
		vecOk := alAnd(
			singleP,
			func() any {
				return ((alGet(dataKinds, alSym("keep-frames")) == nil) && (!alTruthy(sizeP)))
			},
		)
		ok0 := alAnd(
			xaAirOptLicmTagP(attrs, "loop-opt"),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-body")))),
					func() any {
						return alAnd(
							(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))),
							func() any {
								return alAnd(
									alEqual(xaAirFnCaps(fn), 0),
									func() any {
										return alAnd(
											(xaListLen(xaAirFnRets(fn)) == 1),
											func() any {
												return alAnd(
													(nb >= 2),
													func() any {
														return alAnd(
															(nb <= func() any { if (alTruthy(singleP) && alTruthy(vecOk)) { return 14 }; return 8 }()),
															func() any {
																return alAnd(
																	func() any { if alTruthy(sizeP) { return (sites == 1) }; return (sites >= 1) }(),
																	func() any {
																		return alAnd(
																			(xaListLen(xaAirBlkParams(alVecRef(blocks, 0))) == xaListLen(xaAirFnParams(fn))),
																			func() any {
																				return alAnd(
																					xaAirOptLlOneLhP(blocks, 0, nb, 0),
																					func() any {
																						return (!(alTruthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn)))))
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
		ni := func() any {
			if alTruthy(ok0) {
				return xaAirOptLlBlksOk(
					blocks,
					0,
					nb,
					xaAirFnValtbl(fn),
					xaAirFnBlkidx(fn),
					alPut(dataKinds, alSym("trap-ok"), true),
					nm,
					vecOk,
					0,
					0,
					func() any { if alTruthy(singleP) { return func() any { if alTruthy(vecOk) { return 32 }; return 24 }() }; return 16 }(),
				)
			} else {
				return -1
			}
		}()
		return xaAirOptLlBuildCands(
			alTail(fns),
			dataKinds,
			cnts,
			func() any { if (ni >= 0) { return alPut(acc, nm, alCons(fn, ni)) }; return acc }(),
		)
	}
}

// Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact.
// local
func xaAirOptLlArgFacts(opnd any, valtbl any, blocks any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		if alTruthy(xaAirLFixnumFits(xaAirVOpArg1(opnd))) {
			return []any{"fix"}
		} else {
			return nil
		}
	} else if alEq(tg, alSym("imm-nil")) {
		return []any{[]any{"tag", 7}}
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		ve := xaAirVValEntry(vn, valtbl)
		fs := func() any { if (ve == nil) { return nil }; return nth(2, ve) }()
		b := func() any { if (ve == nil) { return -1 }; return nth(3, ve) }()
		idx := func() any { if (ve == nil) { return -1 }; return nth(4, ve) }()
		if (numberp(b) && (b >= 0) && numberp(idx) && (idx >= 0)) {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), idx)
			op := xaAirOptLicmOpstr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			pf := func() any {
				if (alEqual(op, "call.rt") && pairp(as) && alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym"))) {
					rn := alStr(xaAirVOpArg1(alHead(as)))
					if (alEqual(rn, "rt_b_bytes_find_byte") ||
						alEqual(rn, "rt_b_bytes_skip_ws") ||
						alEqual(rn, "rt_b_bytes_scan_atom") ||
						alEqual(rn, "rt_b_bytes_find_json_special")) {
						return "fix"
					} else if (alEqual(rn, "rt_fbip_f64_vec_set") || alEqual(rn, "rt_b_f64_vec_set")) {
						return []any{"kind", "f64-vec"}
					} else if (alEqual(rn, "rt_fbip_f32_vec_set") || alEqual(rn, "rt_b_f32_vec_set")) {
						return []any{"kind", "f32-vec"}
					} else if (alEqual(rn, "rt_fbip_i64_vec_set") || alEqual(rn, "rt_b_i64_vec_set")) {
						return []any{"kind", "i64-vec"}
					} else if (alEqual(rn, "rt_fbip_i32_vec_set") || alEqual(rn, "rt_b_i32_vec_set")) {
						return []any{"kind", "i32-vec"}
					} else if (alEqual(rn, "rt_fbip_u8_vec_set") || alEqual(rn, "rt_b_u8_vec_set")) {
						return []any{"kind", "u8-vec"}
					} else {
						return xaAirOptHDefProvenFact(op, as)
					}
				} else if (alEqual(op, "h.const") &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
					alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(as))))) {
					return []any{"range", xaAirVOpArg1(alHead(as)), xaAirVOpArg1(alHead(as))}
				} else if (alEqual(op, "l.fix.word") &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("imm-i")) &&
					alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(as)))) &&
					((xaAirVOpArg1(alHead(as)) & 7) == 0) &&
					alTruthy(xaAirLFixnumFits(alDiv(xaAirVOpArg1(alHead(as)), 8)))) {
					kv := alDiv(xaAirVOpArg1(alHead(as)), 8)
					return []any{"range", kv, kv}
				} else if (alEqual(op, "l.fix.word") &&
					pairp(as) &&
					alEq(xaAirVOpTag(alHead(as)), alSym("var")) &&
					alTruthy(xaAirOptR16FixwordI32P(xaAirVOpArg1(alHead(as)), valtbl, blocks))) {
					return []any{"range", -2147483648, 2147483647}
				} else if alTruthy(xaAirOptR16FixwordTag0P(ins)) {
					return "fix"
				} else {
					return xaAirOptHDefProvenFact(op, as)
				}
			}()
			fs1 := func() any { if (pf == nil) { return fs }; return xaAirOptFactsAdd(fs, pf) }()
			if (pairp(pf) && alEqual(alHead(pf), "range")) {
				return xaAirOptFactsAdd(fs1, "fix")
			} else {
				return fs1
			}
		} else {
			return fs
		}
	} else {
		return nil
	}
}

func xaAirOptLlFactsCoverP(need any, have any) any {
	if (need == nil) {
		return true
	} else if alTruthy(xaAirOptLicmFactsSubP([]any{alHead(need)}, have)) {
		return xaAirOptLlFactsCoverP(alTail(need), have)
	} else if (pairp(alHead(need)) &&
		alEqual(alStr(alHead(alHead(need))), "range") &&
		(xaListLen(alHead(need)) == 3)) {
		hr := xaAirOptBwRangeFact(have)
		if ((!(hr == nil)) && (nth(1, alHead(need)) <= alHead(hr)) && (alTail(hr) <= nth(2, alHead(need)))) {
			return xaAirOptLlFactsCoverP(alTail(need), have)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

func xaAirOptLlArgsOkP(cargs any, cparams any, valtbl any, blocks any) any {
	if ((cargs == nil) && (cparams == nil)) {
		return true
	} else if ((cargs == nil) || (cparams == nil)) {
		return nil
	} else {
		a := alHead(cargs)
		p := alHead(cparams)
		aty := xaAirVOpType(a, valtbl)
		pfs := xaAirVParamFacts(p)
		if ((!(aty == nil)) &&
			alTruthy(xaAirTypeEqP(aty, xaAirVParamType(p))) &&
			((pfs == nil) || alTruthy(xaAirOptLlFactsCoverP(pfs, xaAirOptLlArgFacts(a, valtbl, blocks))))) {
			return xaAirOptLlArgsOkP(alTail(cargs), alTail(cparams), valtbl, blocks)
		} else {
			return nil
		}
	}
}

// local
func xaAirOptLlRetsCoverP(cblocks []any, b int64, nb int64, cvaltbl any, needFacts any) any {
	if ((needFacts == nil) || (b >= nb)) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(cblocks, b))
		if ((!(tm == nil)) && alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "ret")) {
			if alTruthy(xaAirOptLlFactsCoverP(
				needFacts,
				xaAirOptLlArgFacts(alHead(xaAirTermArgs(tm)), cvaltbl, cblocks),
			)) {
				return xaAirOptLlRetsCoverP(cblocks, alWrap((b + 1)), nb, cvaltbl, needFacts)
			} else {
				return nil
			}
		} else {
			return xaAirOptLlRetsCoverP(cblocks, alWrap((b + 1)), nb, cvaltbl, needFacts)
		}
	}
}

// Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
// local
func xaAirOptLlFindFree(k int64, usedM any) any {
	pfx := alCat("ll", alStr(k), "#")
	if alHas(usedM, pfx) {
		return xaAirOptLlFindFree(alWrap((k + 1)), usedM)
	} else {
		return pfx
	}
}

func xaAirOptLlPickPfx(k int64, blkidx any, valtbl any) any {
	return xaAirOptLlFindFree(k, xaAirR5LlUsedPfx(valtbl, xaAirR5LlUsedPfx(blkidx, map[any]any{})))
}

// Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`.
func xaAirOptLlRenMaps(cblocks []any, b int64, nb int64, pfx any, vren any, bren any) any {
	if (b >= nb) {
		return alCons(vren, bren)
	} else {
		blk := alVecRef(cblocks, b)
		v1 := xaAirOptLlRenPs(xaAirBlkParams(blk), pfx, vren)
		v2 := xaAirOptLlRenIs(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), pfx, v1)
		return xaAirOptLlRenMaps(
			cblocks,
			alWrap((b + 1)),
			nb,
			pfx,
			v2,
			alPut(bren, xaAirBlkName(blk), alCat(pfx, xaAirBlkName(blk))),
		)
	}
}

// local
func xaAirOptLlRenPs(ps any, pfx any, vren any) any {
	if (ps == nil) {
		return vren
	} else {
		nm := alHead(alHead(ps))
		return xaAirOptLlRenPs(alTail(ps), pfx, alPut(vren, nm, []any{alSym("var"), alCat(pfx, nm)}))
	}
}

// local
func xaAirOptLlRenIs(insts []any, i int64, n int64, pfx any, vren any) any {
	if (i >= n) {
		return vren
	} else {
		return xaAirOptLlRenIs(
			insts,
			alWrap((i + 1)),
			n,
			pfx,
			xaAirOptLlRenPs(xaAirInstDsts(alVecRef(insts, i)), pfx, vren),
		)
	}
}

// Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`.
func xaAirOptLlPrepArgs(cargs any, cparams any, pfx any, j int64, src any, opsAcc any, insAcc any) any {
	if (cargs == nil) {
		return alCons(reverse(opsAcc), reverse(insAcc))
	} else {
		a := alHead(cargs)
		pty := alStr(xaAirVParamType(alHead(cparams)))
		if ((!alTruthy(xaAirOptLicmVarP(a))) && alEqual(pty, "val")) {
			tn := alCat(pfx, "a", alStr(j))
			pf := xaAirOptHDefProvenFact("h.const", []any{a})
			ci := xaAirMkInst(
				[]any{[]any{tn, "val"}},
				"h.const",
				[]any{a},
				func() any { if (pf == nil) { return nil }; return []any{pf} }(),
				src,
				nil,
			)
			return xaAirOptLlPrepArgs(
				alTail(cargs),
				alTail(cparams),
				pfx,
				alWrap((j + 1)),
				src,
				alCons([]any{alSym("var"), tn}, opsAcc),
				alCons(ci, insAcc),
			)
		} else {
			return xaAirOptLlPrepArgs(
				alTail(cargs),
				alTail(cparams),
				pfx,
				alWrap((j + 1)),
				src,
				alCons(a, opsAcc),
				insAcc,
			)
		}
	}
}

// Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty.
// local
func xaAirOptLlCloneBlks(cblocks []any, b int64, nb int64, vren any, bren any, postName any, callSrc any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(cblocks, b)
		tm := xaAirBlkTerm(blk)
		top := xaAirOptLicmOpstr(xaAirTermOp(tm))
		tsrc := func() any {
			s := xaAirTermSrc(tm)
			if (s == nil) {
				return callSrc
			} else {
				return s
			}
		}()
		ntm := func() any {
			if (alEqual(top, "ret") && (alLen(postName) > 0)) {
				rv := xaAirOptBwRenOp(alHead(xaAirTermArgs(tm)), vren, bren)
				return xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), postName, []any{rv}}}, tsrc, nil)
			} else {
				return xaAirOptBwRenTerm(tm, vren, bren, "", nil)
			}
		}()
		nblk := xaAirMkBlk(
			-1,
			alGet(bren, xaAirBlkName(blk)),
			xaAirOptBwRenDefs(xaAirBlkParams(blk), vren, nil),
			xaAirOptBwRenInsts(xaAirBlkInsts(blk), 0, vren, bren, nil),
			ntm,
			xaAirBlkAttrs(blk),
		)
		return xaAirOptLlCloneBlks(
			cblocks,
			alWrap((b + 1)),
			nb,
			vren,
			bren,
			postName,
			callSrc,
			alCons(nblk, acc),
		)
	}
}

// Copies instructions `insts[i..end)` into a fresh vector.
// local
func xaAirOptLlVecSlice(insts []any, i int64, end int64, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptLlVecSlice(insts, alWrap((i + 1)), end, alCons(alVecRef(insts, i), acc))
	}
}

// Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`).
func xaAirOptLlMergeEff(fn any, cfn any) any {
	fe := func() any {
		e := xaAirFnEffects(fn)
		if numberp(e) {
			return e
		} else {
			return 0
		}
	}()
	ce := func() any {
		e := xaAirFnEffects(cfn)
		if numberp(e) {
			return e
		} else {
			return 0
		}
	}()
	dv := func() any { if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "total")) { return 0 }; return 64 }()
	ne := (fe | (ce | dv))
	if (ne == fe) {
		return fn
	} else {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			ne,
			xaAirFnCaps(fn),
			xaAirFnBlocks(fn),
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirFnAttrs(fn),
		)
	}
}

// Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
// every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
// local
func xaAirOptLlEffOkP(cfn any, ceff int64) any {
	e := func() any {
		v := xaAirFnEffects(cfn)
		if numberp(v) {
			return v
		} else {
			return 0
		}
	}()
	return (((e & 30) == 0) || ((e & ceff) == e))
}

// Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
// Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
// local
func xaAirOptLlFindInBlk(b int64, callerNm any, callerRets any, ceff int64, blocks []any, valtbl any, cands any, budget int64, nb int64, maxNb int64) any {
	blk := alVecRef(blocks, b)
	insts := xaAirBlkInsts(blk)
	hit := xaAirOptLlFindInst(
		insts,
		0,
		alLen(insts),
		b,
		callerNm,
		ceff,
		blocks,
		valtbl,
		cands,
		budget,
		nb,
		maxNb,
	)
	if (!(hit == nil)) {
		return hit
	} else {
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) || (!(xaAirTermAttrs(tm) == nil))) {
			return nil
		} else {
			top := xaAirOptLicmOpstr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(tas) &&
				alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
				cnm := alStr(xaAirVOpArg1(alHead(tas)))
				cent := func() any { if alEqual(cnm, callerNm) { return nil }; return alGet(cands, cnm) }()
				if ((!(cent == nil)) &&
					(alTail(cent) <= budget) &&
					alTruthy(xaAirOptLlEffOkP(alHead(cent), ceff)) &&
					(alWrap((nb + alLen(xaAirFnBlocks(alHead(cent))))) <= maxNb) &&
					alEqual(callerRets, xaAirFnRets(alHead(cent))) &&
					alTruthy(xaAirOptLlArgsOkP(alTail(tas), xaAirFnParams(alHead(cent)), valtbl, blocks))) {
					return []any{alSym("tc"), b, -1, alHead(cent), alTail(cent)}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`.
// local
func xaAirOptLlFindInst(insts []any, i int64, n int64, b int64, callerNm any, ceff int64, blocks []any, valtbl any, cands any, budget int64, nb int64, maxNb int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			(xaAirVGetAttr(xaAirInstAttrs(ins), "abi") == nil) &&
			alTruthy(xaAirIpaCallOkP(ins, valtbl))) {
			cnm := alStr(xaAirVOpArg1(alHead(as)))
			cent := func() any { if alEqual(cnm, callerNm) { return nil }; return alGet(cands, cnm) }()
			cfn := func() any { if (cent == nil) { return nil }; return alHead(cent) }()
			cblks := func() any { if (cfn == nil) { return nil }; return xaAirFnBlocks(cfn) }()
			if ((!(cfn == nil)) &&
				(alTail(cent) <= budget) &&
				alTruthy(xaAirOptLlEffOkP(cfn, ceff)) &&
				(alWrap((nb + alWrap((alLen(cblks) + 1)))) <= maxNb) &&
				alTruthy(xaAirOptHInlineDstsMatchP(ds, xaAirFnRets(cfn))) &&
				alTruthy(xaAirOptLlParamsOkP([]any{[]any{xaAirVDstName(alHead(ds)), xaAirVDstType(alHead(ds)), xaAirInstFacts(ins)}})) &&
				alTruthy(xaAirOptLlArgsOkP(alTail(as), xaAirFnParams(cfn), valtbl, blocks)) &&
				alTruthy(xaAirR19llRetsCoverP(cfn, cblks, alTail(as), valtbl, blocks, xaAirInstFacts(ins)))) {
				return []any{alSym("call"), b, i, cfn, alTail(cent)}
			} else {
				return xaAirOptLlFindInst(
					insts,
					alWrap((i + 1)),
					n,
					b,
					callerNm,
					ceff,
					blocks,
					valtbl,
					cands,
					budget,
					nb,
					maxNb,
				)
			}
		} else {
			return xaAirOptLlFindInst(
				insts,
				alWrap((i + 1)),
				n,
				b,
				callerNm,
				ceff,
				blocks,
				valtbl,
				cands,
				budget,
				nb,
				maxNb,
			)
		}
	}
}

// Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap.
func xaAirOptLlFindSiteEx(b int64, nb int64, callerNm any, callerRets any, ceff int64, blocks []any, valtbl any, cands any, budget int64, maxNb int64, hotOnlyP any) any {
	if (b >= nb) {
		return nil
	} else {
		hit := func() any { if (alTruthy(hotOnlyP) && alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "cold"))) { return nil }; return xaAirOptLlFindInBlk(b, callerNm, callerRets, ceff, blocks, valtbl, cands, budget, nb, maxNb) }()
		if (!(hit == nil)) {
			return hit
		} else {
			return xaAirOptLlFindSiteEx(
				alWrap((b + 1)),
				nb,
				callerNm,
				callerRets,
				ceff,
				blocks,
				valtbl,
				cands,
				budget,
				maxNb,
				hotOnlyP,
			)
		}
	}
}

// Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout.
func xaAirOptLlSpliceBlks(blocks []any, i int64, nb int64, b int64, newB any, extra any, acc any) any {
	if (i >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if (i == b) {
		return xaAirOptLlSpliceBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			b,
			newB,
			extra,
			xaAirOptBwRevOnto(extra, alCons(newB, acc)),
		)
	} else {
		return xaAirOptLlSpliceBlks(
			blocks,
			alWrap((i + 1)),
			nb,
			b,
			newB,
			extra,
			alCons(alVecRef(blocks, i), acc),
		)
	}
}

// Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function.
func xaAirOptLlApplyPub(fn any, hit any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	valtbl := xaAirFnValtbl(fn)
	kind := nth(0, hit)
	b := nth(1, hit)
	k := nth(2, hit)
	cfn := nth(3, hit)
	cblocks := xaAirFnBlocks(cfn)
	cnb := alLen(cblocks)
	blk := alVecRef(blocks, b)
	insts := xaAirBlkInsts(blk)
	pfx := xaAirOptLlPickPfx(0, blkidx, valtbl)
	rm := xaAirOptLlRenMaps(cblocks, 0, cnb, pfx, map[any]any{}, map[any]any{})
	vren := alHead(rm)
	bren := alTail(rm)
	centry := alGet(bren, xaAirBlkName(alVecRef(cblocks, 0)))
	if alEq(kind, alSym("tc")) {
		tm := xaAirBlkTerm(blk)
		tsrc := xaAirTermSrc(tm)
		pa := xaAirOptLlPrepArgs(alTail(xaAirTermArgs(tm)), xaAirFnParams(cfn), pfx, 0, tsrc, nil, nil)
		ninsts := func() any { if (alTail(pa) == nil) { return insts }; return xaAirOptLicmVecAppend(insts, 0, alLen(insts), alTail(pa), nil) }()
		ntm := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), centry, alHead(pa)}}, tsrc, nil)
		nblk := xaAirMkBlk(-1, xaAirBlkName(blk), xaAirBlkParams(blk), ninsts, ntm, xaAirBlkAttrs(blk))
		cblks := xaAirOptLlCloneBlks(cblocks, 0, cnb, vren, bren, "", tsrc, nil)
		return xaAirOptLlMergeEff(
			xaAirOptRebuildFn(fn, xaAirOptLlSpliceBlks(blocks, 0, nb, b, nblk, cblks, nil)),
			cfn,
		)
	} else {
		ins := alVecRef(insts, k)
		csrc := xaAirInstSrc(ins)
		d0 := alHead(xaAirInstDsts(ins))
		dfacts := xaAirInstFacts(ins)
		pdef := func() any { if (dfacts == nil) { return []any{xaAirVDstName(d0), xaAirVDstType(d0)} }; return []any{xaAirVDstName(d0), xaAirVDstType(d0), dfacts} }()
		pa := xaAirOptLlPrepArgs(alTail(xaAirInstArgs(ins)), xaAirFnParams(cfn), pfx, 0, csrc, nil, nil)
		pre0 := xaAirOptLlVecSlice(insts, 0, k, nil)
		prei := func() any { if (alTail(pa) == nil) { return pre0 }; return xaAirOptLicmVecAppend(pre0, 0, alLen(pre0), alTail(pa), nil) }()
		postNm := alCat(pfx, "post")
		preBlk := xaAirMkBlk(
			-1,
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			prei,
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), centry, alHead(pa)}}, csrc, nil),
			xaAirBlkAttrs(blk),
		)
		postBlk := xaAirMkBlk(
			-1,
			postNm,
			[]any{pdef},
			xaAirOptLlVecSlice(insts, alWrap((k + 1)), alLen(insts), nil),
			xaAirBlkTerm(blk),
			nil,
		)
		cblks := xaAirOptLlCloneBlks(cblocks, 0, cnb, vren, bren, postNm, csrc, nil)
		return xaAirOptLlMergeEff(
			xaAirOptRebuildFn(
				fn,
				xaAirOptLlSpliceBlks(blocks, 0, nb, b, preBlk, xaAppendFast(cblks, []any{postBlk}), nil),
			),
			cfn,
		)
	}
}

func xaAirOptLlFnLoop(fn any, cands any, rem int64, budget int64) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	ceff := func() any {
		v := xaAirFnEffects(fn)
		if numberp(v) {
			return v
		} else {
			return 0
		}
	}()
	if ((rem <= 0) || (budget <= 0) || (nb > 190)) {
		return fn
	} else {
		hit := xaAirOptLlFindSiteEx(
			0,
			nb,
			xaAirFnName(fn),
			xaAirFnRets(fn),
			ceff,
			blocks,
			xaAirFnValtbl(fn),
			cands,
			budget,
			220,
			nil,
		)
		if (hit == nil) {
			return fn
		} else {
			return xaAirOptLlFnLoop(
				xaAirOptLlApplyPub(fn, hit),
				cands,
				alWrap((rem - 1)),
				alWrap((budget - nth(4, hit))),
			)
		}
	}
}

func xaAirOptLlMapFns(fns any, cands any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		attrs := xaAirFnAttrs(fn)
		blocks := xaAirFnBlocks(fn)
		nfn := func() any {
			if (alTruthy(xaAirOptLicmTagP(attrs, "loop-opt")) &&
				(!alTruthy(xaAirIpaTopInitP(fn))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "wproof-body")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "pure")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "noalloc")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "total")))) &&
				(!(alTruthy(xaAirOptHasHandlerP(blocks, 0, alLen(blocks)))))) {
				return xaAirOptLlFnLoop(fn, cands, 8, 140)
			} else {
				return fn
			}
		}()
		return xaAirOptLlMapFns(alTail(fns), cands, alCons(nfn, acc))
	}
}

// Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!).
// local
func xaAirOptLlCntLiveFns(fns any, refM any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		live := alOr(
			alHas(refM, nm),
			func() any {
				return alOr(
					xaAirVHasAttrP(at, "entry"),
					func() any {
						return alOr(
							xaAirVHasAttrP(at, "ffi-export"),
							func() any {
								return ((!(alTruthy(xaAirVHasAttrP(at, "mod-local")))) &&
									(!(alTruthy(xaAirVHasAttrP(at, "closed-world")))))
							},
						)
					},
				)
			},
		)
		return xaAirOptLlCntLiveFns(
			alTail(fns),
			refM,
			func() any {
				if alTruthy(live) {
					blks := xaAirFnBlocks(fn)
					return xaAirOptLlCntBlks(blks, 0, alLen(blks), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// local
func xaAirOptLlRound(fns any, dataKinds any) any {
	refM := xaAirR7mRefFns(fns, map[any]any{})
	cnts := xaAirOptLlCntLiveFns(fns, refM, map[any]any{})
	cands := xaAirOptLlBuildCands(fns, dataKinds, cnts, map[any]any{})
	if (alLen(cands) == 0) {
		return fns
	} else {
		return xaAirOptLlMapFns(fns, cands, nil)
	}
}

func xaAirOptHInlineLeafLoopsFns(fns any, dataKinds any) any {
	f1 := xaAirOptLlRound(fns, dataKinds)
	f2 := func() any { if alEq(f1, fns) { return fns }; return xaAirOptLlRound(f1, dataKinds) }()
	return xaAirOptHFuseMutualTcFns(f2, dataKinds)
}

// Recognizes a plain scalar instruction whose only destination is the requested SSA name.
// local
func xaAirOptLGuardDefP(ins any, name any, op any, ty any) any {
	ds := xaAirInstDsts(ins)
	return (pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(xaAirVDstName(alHead(ds)), name) &&
		alEqual(xaAirVDstType(alHead(ds)), ty) &&
		alEqual(xaAirInstOp(ins), op) &&
		(xaAirInstFacts(ins) == nil) &&
		(xaAirInstAttrs(ins) == nil))
}

// Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user.
// local
func xaAirOptLPairFirstRewrite(b any, p any, pi any, pn any, pa any, n any, s any, si any, st any, blocks any, blkidx any, valtbl any, nilTest any) any {
	sn := alLen(si)
	ma := alAt(si, alWrap((sn - 2)))
	te := alAt(si, alWrap((sn - 1)))
	sa := xaAirTermArgs(st)
	m := xaAirOptLKgfVarImm(xaAirInstArgs(ma))
	c := xaAirOptLKgfVarImm(xaAirInstArgs(te))
	err := nth(2, sa)
	errId := alGet(blkidx, xaAirVOpArg1(err))
	if (pairp(m) &&
		alEqual(alTail(m), 7) &&
		pairp(c) &&
		alEqual(alTail(c), 1) &&
		alTruthy(func() any {
			if (sn == 2) {
				return alEqual(alHead(m), alHead(n))
			} else {
				v := alAt(si, 0)
				pv := alAt(pi, alWrap((pn - 2)))
				return alAnd(
					xaAirOptLGuardDefP(v, alHead(m), "l.val.bits", "i64"),
					func() any {
						return alAnd(
							xaAirOptLGuardDefP(pv, alHead(n), "l.val.bits", "i64"),
							func() any {
								return alEqual(xaAirInstArgs(v), xaAirInstArgs(pv))
							},
						)
					},
				)
			}
		}()) &&
		alEqual(xaAirVValType(alHead(n), valtbl), "i64") &&
		alTruthy(xaAirOptLGuardDefP(ma, alHead(c), "l.and", "i64")) &&
		alEq(xaAirVOpTag(alHead(sa)), alSym("var")) &&
		alTruthy(xaAirOptLGuardDefP(te, xaAirVOpArg1(alHead(sa)), "l.eq", "b1")) &&
		(!(errId == nil)) &&
		(errId > 0) &&
		(!(errId == b)) &&
		(!(alEqual(xaAirVOpArg1(nth(1, sa)), xaAirVOpArg1(err)))) &&
		alTruthy(func() any {
			eb := alAt(blocks, errId)
			return ((alLen(xaAirBlkInsts(eb)) == 0) &&
				alEqual(xaAirTermOp(xaAirBlkTerm(eb)), "trap") &&
				alEqual(xaAirTermArgs(xaAirBlkTerm(eb)), []any{[]any{alSym("imm-sym"), "pair"}}))
		}()) &&
		alTruthy(func() any {
			name := xaAirVOpArg1(alHead(pa))
			return alEqual(alGet(xaAirOptLFdCountWant(blocks, 0, alLen(blocks), alPut(map[any]any{}, name, true), map[any]any{}), name), 1)
		}())) {
		src := xaAirTermSrc(st)
		si1 := []any{nilTest}
		pi1 := xaAirListToVec(reverse(xaAirOptVecToRevList(si, 0, sn, xaAirOptVecToRevList(pi, 0, alWrap((pn - 1)), nil))))
		pt1 := xaAirMkTerm("br", []any{alHead(sa), nth(1, sa), nth(2, pa)}, src, nil)
		st1 := xaAirMkTerm("br", []any{alHead(pa), nth(1, pa), err}, src, nil)
		p1 := xaAirMkBlk(b, xaAirBlkName(p), xaAirBlkParams(p), pi1, pt1, xaAirBlkAttrs(p))
		s1 := xaAirMkBlk(xaAirBlkId(s), xaAirBlkName(s), nil, si1, st1, []any{"cold"})
		return []any{p1, xaAirBlkId(s), s1}
	} else {
		return nil
	}
}

// Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil.
// local
func xaAirOptLPairFirstBlk(b any, blocks any, blkidx any, inCnt any, valtbl any) any {
	p := alAt(blocks, b)
	pi := xaAirBlkInsts(p)
	pn := alLen(pi)
	pt := xaAirBlkTerm(p)
	if ((pn >= 2) &&
		alEqual(xaAirTermOp(pt), "br") &&
		(xaAirTermAttrs(pt) == nil) &&
		alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(p), "loop-header"))) {
		pa := xaAirTermArgs(pt)
		nilTest := alAt(pi, alWrap((pn - 1)))
		n := func() any {
			if (alEq(xaAirVOpTag(alHead(pa)), alSym("var")) &&
				alTruthy(xaAirOptLGuardDefP(nilTest, xaAirVOpArg1(alHead(pa)), "l.eq", "b1"))) {
				return xaAirOptLKgfVarImm(xaAirInstArgs(nilTest))
			} else {
				return nil
			}
		}()
		second := nth(2, pa)
		sid := func() any {
			if (pairp(n) &&
				alEqual(alTail(n), 7) &&
				(xaAirVOpArg2(second) == nil) &&
				(!(alEqual(xaAirVOpArg1(nth(1, pa)), xaAirVOpArg1(second))))) {
				return alGet(blkidx, xaAirVOpArg1(second))
			} else {
				return nil
			}
		}()
		if ((!(sid == nil)) && (sid > 0) && (!(sid == b)) && alEqual(alGet(inCnt, sid), 1)) {
			s := alAt(blocks, sid)
			si := xaAirBlkInsts(s)
			st := xaAirBlkTerm(s)
			if (((alLen(si) == 2) || (alLen(si) == 3)) &&
				(xaAirBlkParams(s) == nil) &&
				(xaAirBlkAttrs(s) == nil) &&
				alEqual(xaAirTermOp(st), "br") &&
				(xaAirTermAttrs(st) == nil)) {
				return xaAirOptLPairFirstRewrite(b, p, pi, pn, pa, n, s, si, st, blocks, blkidx, valtbl, nilTest)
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

// Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`.
// local
func xaAirOptLPairFirstLoop(b any, nb any, blocks any, blkidx any, inCnt any, valtbl any, acc any) any {
	if (b >= nb) {
		if (alLen(acc) == 0) {
			return nil
		} else {
			return acc
		}
	} else {
		r := func() any { if alHas(acc, b) { return nil }; return xaAirOptLPairFirstBlk(b, blocks, blkidx, inCnt, valtbl) }()
		return xaAirOptLPairFirstLoop(
			alWrap((b + 1)),
			nb,
			blocks,
			blkidx,
			inCnt,
			valtbl,
			func() any { if ((!(r == nil)) && (!(alHas(acc, nth(1, r))))) { return alPut(alPut(acc, b, nth(0, r)), nth(1, r), nth(2, r)) }; return acc }(),
		)
	}
}

// Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first.
func xaAirOptLPairFirst(blocks any, blkidx any, inCnt any, valtbl any) any {
	return xaAirOptLPairFirstLoop(0, alLen(blocks), blocks, blkidx, inCnt, valtbl, map[any]any{})
}

// Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`.
// local
func xaAirOptSbDefsIs(insts []any, i int64, n int64, b int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		return xaAirOptSbDefsIs(
			insts,
			alWrap((i + 1)),
			n,
			b,
			func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(acc, xaAirVDstName(alHead(ds)), alCons(b, ins)) }; return acc }(),
		)
	}
}

// Walks blocks `b..nb-1` collecting single-result instruction definitions.
// local
func xaAirOptSbDefsBs(blocks []any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptSbDefsBs(blocks, alWrap((b + 1)), nb, xaAirOptSbDefsIs(insts, 0, alLen(insts), b, acc))
	}
}

// True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`.
// local
func xaAirOptSbStrLenP(ln any, sNm any, defM any) any {
	e := alGet(defM, ln)
	if (e == nil) {
		return nil
	} else {
		ins := alTail(e)
		as := xaAirInstArgs(ins)
		return alAnd(
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.load"),
			func() any {
				return alAnd(
					(xaListLen(as) == 3),
					func() any {
						return alAnd(
							pairp(nth(0, as)),
							func() any {
								return alAnd(
									alEq(alHead(nth(0, as)), alSym("imm-type")),
									func() any {
										return alAnd(
											alEqual(alStr(nth(1, nth(0, as))), "i64"),
											func() any {
												return alAnd(
													xaAirOptLicmVarP(nth(1, as)),
													func() any {
														return (alEqual(nth(1, nth(1, as)), sNm) && alEqual(xaAirOptLoopImm(nth(2, as)), 6))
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
	}
}

// True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length.
// local
func xaAirOptSbUltLenP(cn any, idxNm any, sNm any, defM any) any {
	e := alGet(defM, cn)
	if (e == nil) {
		return nil
	} else {
		ins := alTail(e)
		as := xaAirInstArgs(ins)
		return alAnd(
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.ult"),
			func() any {
				return alAnd(
					(xaListLen(as) == 2),
					func() any {
						return alAnd(
							xaAirOptLicmVarP(nth(0, as)),
							func() any {
								return alAnd(
									alEqual(nth(1, nth(0, as)), idxNm),
									func() any {
										return alAnd(
											xaAirOptLicmVarP(nth(1, as)),
											func() any {
												return xaAirOptSbStrLenP(nth(1, nth(1, as)), sNm, defM)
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
	}
}

// True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`.
// local
func xaAirOptSbFixChkP(cn any, bitsNm any, defM any) any {
	e := alGet(defM, cn)
	if (e == nil) {
		return nil
	} else {
		ins := alTail(e)
		as := xaAirInstArgs(ins)
		return alAnd(
			alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq"),
			func() any {
				return alAnd(
					(xaListLen(as) == 2),
					func() any {
						return alAnd(
							xaAirOptLicmVarP(nth(0, as)),
							func() any {
								return alAnd(
									alEqual(xaAirOptLoopImm(nth(1, as)), 0),
									func() any {
										return func() any {
											me := alGet(defM, nth(1, nth(0, as)))
											return alAnd(
												(!(me == nil)),
												func() any {
													return alAnd(
														alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(me))), "l.and"),
														func() any {
															return func() any {
																mas := xaAirInstArgs(alTail(me))
																return alAnd(
																	(xaListLen(mas) == 2),
																	func() any {
																		return alAnd(
																			xaAirOptLicmVarP(nth(0, mas)),
																			func() any {
																				return (alEqual(nth(1, nth(0, mas)), bitsNm) && alEqual(xaAirOptLoopImm(nth(1, mas)), 7))
																			},
																		)
																	},
																)
															}()
														},
													)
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
	}
}

// True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`).
// local
func xaAirOptSbDomTrueP(b int64, blocks []any, blkidx any, predsM any, idom any, defM any, kind any, a any, bArg any, steps int64) any {
	p := alGet(idom, b)
	if ((p == nil) || (p == b) || (steps <= 0)) {
		return nil
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, p))
		hit := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"),
					func() any {
						return alAnd(
							alEqual(alGet(predsM, b), []any{p}),
							func() any {
								return func() any {
									tas := xaAirTermArgs(tm)
									c := nth(0, tas)
									tr := nth(1, tas)
									fr := nth(2, tas)
									return alAnd(
										xaAirOptLicmVarP(c),
										func() any {
											return alAnd(
												xaAirOptLoopRefP(tr),
												func() any {
													return alAnd(
														xaAirOptLoopRefP(fr),
														func() any {
															return alAnd(
																alEqual(alGet(blkidx, nth(1, tr)), b),
																func() any {
																	return alAnd(
																		(!(alEqual(alGet(blkidx, nth(1, fr)), b))),
																		func() any {
																			return func() any { if alEq(kind, alSym("ult")) { return xaAirOptSbUltLenP(nth(1, c), a, bArg, defM) }; return xaAirOptSbFixChkP(nth(1, c), a, defM) }()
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
							},
						)
					},
				)
			},
		)
		if alTruthy(hit) {
			return true
		} else {
			return xaAirOptSbDomTrueP(p, blocks, blkidx, predsM, idom, defM, kind, a, bArg, alWrap((steps - 1)))
		}
	}
}

// True when `vn` is proven a fixnum at block `b`.
// local
func xaAirOptSbProvenFixP(vn any, bitsNm any, b int64, blocks []any, blkidx any, predsM any, idom any, defM any, valtbl any) any {
	return alOr(
		xaAirVHasFactP(xaAirOptLicmFactsOf(vn, valtbl), "fix"),
		func() any {
			return xaAirOptSbDomTrueP(b, blocks, blkidx, predsM, idom, defM, alSym("fix"), bitsNm, nil, 8)
		},
	)
}

// Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil.
// local
func xaAirOptSbMatchIdx(argNm any, idxNm any, b int64, blocks []any, blkidx any, predsM any, idom any, defM any, valtbl any) any {
	ie := alGet(defM, idxNm)
	if (ie == nil) {
		return nil
	} else {
		iins := alTail(ie)
		iop := xaAirOptLicmOpstr(xaAirInstOp(iins))
		ias := xaAirInstArgs(iins)
		if (alEqual(iop, "l.sar") &&
			(xaListLen(ias) == 2) &&
			alTruthy(xaAirOptLicmVarP(nth(0, ias))) &&
			alEqual(xaAirOptLoopImm(nth(1, ias)), 3)) {
			bnm := nth(1, nth(0, ias))
			be := alGet(defM, bnm)
			if ((!(be == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(be))), "l.val.bits") &&
				alTruthy(func() any {
					bas := xaAirInstArgs(alTail(be))
					return alAnd(
						(xaListLen(bas) == 1),
						func() any {
							return alAnd(
								xaAirOptLicmVarP(alHead(bas)),
								func() any {
									return alAnd(
										alEqual(nth(1, alHead(bas)), argNm),
										func() any {
											return xaAirOptSbProvenFixP(argNm, bnm, b, blocks, blkidx, predsM, idom, defM, valtbl)
										},
									)
								},
							)
						},
					)
				}())) {
				return bnm
			} else {
				return nil
			}
		} else if (alEqual(iop, "l.add") &&
			(xaListLen(ias) == 2) &&
			alTruthy(xaAirOptLicmVarP(nth(0, ias))) &&
			alTruthy(func() any {
				d := xaAirOptLoopImm(nth(1, ias))
				return (numberp(d) && (d >= 1) && (d <= 8))
			}())) {
			d := xaAirOptLoopImm(nth(1, ias))
			s0e := alGet(defM, nth(1, nth(0, ias)))
			ae := alGet(defM, argNm)
			if ((s0e == nil) ||
				(ae == nil) ||
				(!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(s0e))), "l.sar"))) ||
				(!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(ae))), "l.fix.word")))) {
				return nil
			} else {
				s0as := xaAirInstArgs(alTail(s0e))
				aas := xaAirInstArgs(alTail(ae))
				sumnm := func() any { if ((xaListLen(aas) == 1) && alTruthy(xaAirOptLicmVarP(alHead(aas)))) { return nth(1, alHead(aas)) }; return nil }()
				sume := func() any { if (sumnm == nil) { return nil }; return alGet(defM, sumnm) }()
				if ((sume == nil) ||
					(!(xaListLen(s0as) == 2)) ||
					(!(alEqual(xaAirOptLoopImm(nth(1, s0as)), 3))) ||
					(!(alTruthy(xaAirOptLicmVarP(nth(0, s0as))))) ||
					(!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(sume))), "l.add")))) {
					return nil
				} else {
					bnm := nth(1, nth(0, s0as))
					sumas := xaAirInstArgs(alTail(sume))
					be := alGet(defM, bnm)
					if ((xaListLen(sumas) == 2) &&
						alTruthy(xaAirOptLicmVarP(nth(0, sumas))) &&
						alEqual(nth(1, nth(0, sumas)), bnm) &&
						alEqual(xaAirOptLoopImm(nth(1, sumas)), alWrap((d * 8))) &&
						(!(be == nil)) &&
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(be))), "l.val.bits") &&
						alTruthy(func() any {
							bas := xaAirInstArgs(alTail(be))
							return alAnd(
								(xaListLen(bas) == 1),
								func() any {
									return alAnd(
										xaAirOptLicmVarP(alHead(bas)),
										func() any {
											return xaAirOptSbProvenFixP(nth(1, alHead(bas)), bnm, b, blocks, blkidx, predsM, idom, defM, valtbl)
										},
									)
								},
							)
						}())) {
						return sumnm
					} else {
						return nil
					}
				}
			}
		} else {
			return nil
		}
	}
}

// Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`.
// local
func xaAirOptSbScanPre(insts []any, i int64, n int64, sNm any, argNm any, p int64, blocks []any, blkidx any, predsM any, idom any, defM any, valtbl any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (alEqual(op, "l.zext") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			(xaListLen(as) == 2) &&
			pairp(nth(0, as)) &&
			alEqual(alStr(nth(1, nth(0, as))), "i64") &&
			alTruthy(xaAirOptLicmVarP(nth(1, as)))) {
			le := alGet(defM, nth(1, nth(1, as)))
			if ((!(le == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(le))), "l.loadx")) {
				las := xaAirInstArgs(alTail(le))
				idxNm := func() any {
					if ((xaListLen(las) == 5) &&
						pairp(nth(0, las)) &&
						alEqual(alStr(nth(1, nth(0, las))), "i8") &&
						alTruthy(xaAirOptLicmVarP(nth(1, las))) &&
						alEqual(nth(1, nth(1, las)), sNm) &&
						alTruthy(xaAirOptLicmVarP(nth(2, las))) &&
						alEqual(xaAirOptLoopImm(nth(3, las)), 1) &&
						alEqual(xaAirOptLoopImm(nth(4, las)), 14)) {
						return nth(1, nth(2, las))
					} else {
						return nil
					}
				}()
				bv := func() any {
					if ((!(idxNm == nil)) &&
						alTruthy(xaAirOptSbDomTrueP(p, blocks, blkidx, predsM, idom, defM, alSym("ult"), idxNm, sNm, 6))) {
						return xaAirOptSbMatchIdx(argNm, idxNm, p, blocks, blkidx, predsM, idom, defM, valtbl)
					} else {
						return nil
					}
				}()
				if (!(bv == nil)) {
					return alCons(xaAirVDstName(alHead(ds)), bv)
				} else {
					return xaAirOptSbScanPre(
						insts,
						alWrap((i + 1)),
						n,
						sNm,
						argNm,
						p,
						blocks,
						blkidx,
						predsM,
						idom,
						defM,
						valtbl,
					)
				}
			} else {
				return xaAirOptSbScanPre(
					insts,
					alWrap((i + 1)),
					n,
					sNm,
					argNm,
					p,
					blocks,
					blkidx,
					predsM,
					idom,
					defM,
					valtbl,
				)
			}
		} else {
			return xaAirOptSbScanPre(
				insts,
				alWrap((i + 1)),
				n,
				sNm,
				argNm,
				p,
				blocks,
				blkidx,
				predsM,
				idom,
				defM,
				valtbl,
			)
		}
	}
}

// Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`.
// local
func xaAirOptSbFindPre(cur int64, p int64, sNm any, argNm any, blocks []any, blkidx any, predsM any, idom any, defM any, valtbl any, steps int64) any {
	insts := xaAirBlkInsts(alVecRef(blocks, cur))
	hit := xaAirOptSbScanPre(
		insts,
		0,
		alLen(insts),
		sNm,
		argNm,
		p,
		blocks,
		blkidx,
		predsM,
		idom,
		defM,
		valtbl,
	)
	if (!(hit == nil)) {
		return hit
	} else {
		par := alGet(idom, cur)
		if ((par == nil) || (par == cur) || (steps <= 0)) {
			return nil
		} else {
			return xaAirOptSbFindPre(
				par,
				p,
				sNm,
				argNm,
				blocks,
				blkidx,
				predsM,
				idom,
				defM,
				valtbl,
				alWrap((steps - 1)),
			)
		}
	}
}

// Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
// only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
// local
func xaAirOptSbPeelFwd(b int64, blocks []any, blkidx any) any {
	blk := alVecRef(blocks, b)
	ps := xaAirBlkParams(blk)
	tm := xaAirBlkTerm(blk)
	if ((b > 0) &&
		(alLen(xaAirBlkInsts(blk)) == 0) &&
		(xaAirBlkAttrs(blk) == nil) &&
		pairp(ps) &&
		(alTail(ps) == nil) &&
		(!(tm == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "jump") &&
		alTruthy(func() any {
			ref := alHead(xaAirTermArgs(tm))
			eas := func() any { if alTruthy(xaAirOptLoopRefP(ref)) { return nth(2, ref) }; return nil }()
			pnm := xaAirVParamName(alHead(ps))
			return alAnd(
				pairp(eas),
				func() any {
					return alAnd(
						(alTail(eas) == nil),
						func() any {
							return alAnd(
								xaAirOptLicmVarP(alHead(eas)),
								func() any {
									return (alEqual(nth(1, alHead(eas)), pnm) &&
										alEqual(alGet(xaAirOptLFdCountWant(blocks, 0, alLen(blocks), alPut(map[any]any{}, pnm, true), map[any]any{}), pnm), 1))
								},
							)
						},
					)
				},
			)
		}())) {
		tid := alGet(blkidx, nth(1, alHead(xaAirTermArgs(tm))))
		if (numberp(tid) && (!(tid == b))) {
			return tid
		} else {
			return b
		}
	} else {
		return b
	}
}

// Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
// Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
// local
func xaAirOptSbMatchLoad(bLoad int64, sNm any, idxV any, trArgs any, blocks []any, blkidx any) any {
	lblk := alVecRef(blocks, bLoad)
	lps := xaAirBlkParams(lblk)
	linsts := xaAirBlkInsts(lblk)
	ni := alLen(linsts)
	tm := xaAirBlkTerm(lblk)
	idxRef := func() any {
		if (lps == nil) {
			return idxV
		} else if (pairp(lps) &&
			(alTail(lps) == nil) &&
			alEqual(alStr(xaAirVParamType(alHead(lps))), "i64") &&
			pairp(trArgs) &&
			(alTail(trArgs) == nil) &&
			alTruthy(xaAirOptLicmVarP(alHead(trArgs))) &&
			alEqual(nth(1, alHead(trArgs)), idxV)) {
			return xaAirVParamName(alHead(lps))
		} else {
			return nil
		}
	}()
	if ((idxRef == nil) ||
		(ni < 3) ||
		(ni > 5) ||
		(tm == nil) ||
		(!(alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br"))) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(lblk), "handler")) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(lblk), "loop-header"))) {
		return nil
	} else {
		i0 := alVecRef(linsts, 0)
		i1 := alVecRef(linsts, 1)
		iCmp := alVecRef(linsts, alWrap((ni - 1)))
		d0 := xaAirInstDsts(i0)
		a0 := xaAirInstArgs(i0)
		d1 := xaAirInstDsts(i1)
		a1 := xaAirInstArgs(i1)
		b8 := func() any {
			if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.loadx") &&
				pairp(d0) &&
				(alTail(d0) == nil) &&
				(xaListLen(a0) == 5) &&
				pairp(nth(0, a0)) &&
				alEqual(alStr(nth(1, nth(0, a0))), "i8") &&
				alTruthy(xaAirOptLicmVarP(nth(1, a0))) &&
				alEqual(nth(1, nth(1, a0)), sNm) &&
				alTruthy(xaAirOptLicmVarP(nth(2, a0))) &&
				alEqual(nth(1, nth(2, a0)), idxRef) &&
				alEqual(xaAirOptLoopImm(nth(3, a0)), 1) &&
				alEqual(xaAirOptLoopImm(nth(4, a0)), 14)) {
				return xaAirVDstName(alHead(d0))
			} else {
				return nil
			}
		}()
		bz := func() any {
			if ((!(b8 == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.zext") &&
				pairp(d1) &&
				(alTail(d1) == nil) &&
				(xaListLen(a1) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(1, a1))) &&
				alEqual(nth(1, nth(1, a1)), b8)) {
				return xaAirVDstName(alHead(d1))
			} else {
				return nil
			}
		}()
		bsh := func() any {
			if ((!(bz == nil)) && (ni >= 4)) {
				i2 := alVecRef(linsts, 2)
				d2 := xaAirInstDsts(i2)
				a2 := xaAirInstArgs(i2)
				if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i2)), "l.shl") &&
					pairp(d2) &&
					(alTail(d2) == nil) &&
					(xaListLen(a2) == 2) &&
					alTruthy(xaAirOptLicmVarP(nth(0, a2))) &&
					alEqual(nth(1, nth(0, a2)), bz) &&
					alEqual(xaAirOptLoopImm(nth(1, a2)), 3)) {
					return xaAirVDstName(alHead(d2))
				} else {
					return alSym("bad")
				}
			} else {
				return nil
			}
		}()
		bval := func() any {
			if ((!(bsh == nil)) && (!(alEq(bsh, alSym("bad")))) && (ni == 5)) {
				i3 := alVecRef(linsts, 3)
				d3 := xaAirInstDsts(i3)
				a3 := xaAirInstArgs(i3)
				if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i3)), "l.fix.word") &&
					pairp(d3) &&
					(alTail(d3) == nil) &&
					(xaListLen(a3) == 1) &&
					alTruthy(xaAirOptLicmVarP(alHead(a3))) &&
					alEqual(nth(1, alHead(a3)), bsh)) {
					return xaAirVDstName(alHead(d3))
				} else {
					return alSym("bad")
				}
			} else {
				return nil
			}
		}()
		dc := xaAirInstDsts(iCmp)
		ac := xaAirInstArgs(iCmp)
		tas := xaAirTermArgs(tm)
		cvar := func() any {
			if ((!(bz == nil)) &&
				(!(alEq(bsh, alSym("bad")))) &&
				(!(alEq(bval, alSym("bad")))) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(iCmp)), "l.eq") &&
				pairp(dc) &&
				(alTail(dc) == nil) &&
				(xaListLen(ac) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, ac))) &&
				alTruthy(xaAirOptLicmVarP(nth(0, tas))) &&
				alEqual(nth(1, nth(0, tas)), xaAirVDstName(alHead(dc)))) {
				return nth(1, nth(0, ac))
			} else {
				return nil
			}
		}()
		kv := func() any {
			imm := func() any { if (cvar == nil) { return nil }; return xaAirOptLoopImm(nth(1, ac)) }()
			if ((!(bsh == nil)) &&
				alEqual(cvar, bsh) &&
				numberp(imm) &&
				(imm >= 0) &&
				(imm <= 2040) &&
				(alMod(imm, 8) == 0)) {
				return alShr(imm, 3)
			} else if (alEqual(cvar, bz) && numberp(imm) && (imm >= 0) && (imm <= 255)) {
				return imm
			} else {
				return nil
			}
		}()
		if (numberp(kv) &&
			alTruthy(xaAirOptLoopRefP(nth(1, tas))) &&
			alTruthy(xaAirOptLoopRefP(nth(2, tas)))) {
			return []any{bLoad, kv, nth(1, tas), nth(2, tas), bval, bz, bsh}
		} else {
			return nil
		}
	}
}

// Collects all blocks reachable from `wl` without entering `stop-b` into `vis`.
// local
func xaAirOptSbReach(wl any, stopB int64, blocks []any, blkidx any, vis any) any {
	if (wl == nil) {
		return vis
	} else if ((alHead(wl) == stopB) || alHas(vis, alHead(wl))) {
		return xaAirOptSbReach(alTail(wl), stopB, blocks, blkidx, vis)
	} else {
		ss := xaAirOptBlkSuccs(alVecRef(blocks, alHead(wl)), blkidx)
		return xaAirOptSbReach(
			xaAppendFast(ss, alTail(wl)),
			stopB,
			blocks,
			blkidx,
			alPut(vis, alHead(wl), true),
		)
	}
}

// True when no block in `bids` reads any SSA variable in `def-set`.
// local
func xaAirOptSbCleanReadsP(bids any, blocks []any, defSet any) any {
	if (bids == nil) {
		return true
	} else {
		blk := alVecRef(blocks, alHead(bids))
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirOptSbReadsInstsP(insts, 0, alLen(insts), defSet)) ||
			((!(tm == nil)) && alTruthy(xaAirOptSbReadsOpsP(xaAirTermArgs(tm), defSet)))) {
			return nil
		} else {
			return xaAirOptSbCleanReadsP(alTail(bids), blocks, defSet)
		}
	}
}

// True when any instruction in `insts[i..n)` reads a variable in `def-set`.
// local
func xaAirOptSbReadsInstsP(insts []any, i int64, n int64, defSet any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirOptSbReadsOpsP(xaAirInstArgs(alVecRef(insts, i)), defSet)) {
		return true
	} else {
		return xaAirOptSbReadsInstsP(insts, alWrap((i + 1)), n, defSet)
	}
}

// True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`.
// local
func xaAirOptSbReadsOpsP(ops any, defSet any) any {
	if (!pairp(ops)) {
		return nil
	} else {
		o := alHead(ops)
		if (alTruthy(xaAirOptLicmVarP(o)) && alHas(defSet, nth(1, o))) {
			return true
		} else if alTruthy(xaAirOptLoopRefP(o)) {
			return xaAirOptSbReadsOpsP(xaAppendFast(nth(2, o), alTail(ops)), defSet)
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirOptSbReadsOpsP(xaAppendFast(alTail(alTail(o)), alTail(ops)), defSet)
		} else {
			return xaAirOptSbReadsOpsP(alTail(ops), defSet)
		}
	}
}

// Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`.
// local
func xaAirOptSbCollectDefs(bids any, blocks []any, acc any) any {
	if (bids == nil) {
		return acc
	} else {
		blk := alVecRef(blocks, alHead(bids))
		a1 := xaAirOptSbAddPs(xaAirBlkParams(blk), acc)
		insts := xaAirBlkInsts(blk)
		return xaAirOptSbCollectDefs(alTail(bids), blocks, xaAirOptSbAddIs(insts, 0, alLen(insts), a1))
	}
}

// Adds param/dst names in `ps` to set `acc`.
// local
func xaAirOptSbAddPs(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirOptSbAddPs(alTail(ps), alPut(acc, alHead(alHead(ps)), true))
	}
}

// Adds instruction dst names in `insts[i..n)` to set `acc`.
// local
func xaAirOptSbAddIs(insts []any, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptSbAddIs(
			insts,
			alWrap((i + 1)),
			n,
			xaAirOptSbAddPs(xaAirInstDsts(alVecRef(insts, i)), acc),
		)
	}
}

// Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
// Returns `(s-nm load-match)` or nil.
// local
func xaAirOptSbMatchChk(bChk int64, bitsV any, j int64, blocks []any, blkidx any, predCnt any, idom any, defM any, valtbl any) any {
	blk := alVecRef(blocks, bChk)
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	tm := xaAirBlkTerm(blk)
	if ((!(alEqual(alGet(predCnt, bChk), 1))) ||
		pairp(xaAirBlkParams(blk)) ||
		(!(xaAirBlkAttrs(blk) == nil)) ||
		(ni < 2) ||
		(ni > 3) ||
		(tm == nil) ||
		(!(alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		tas := xaAirTermArgs(tm)
		c := nth(0, tas)
		tr := nth(1, tas)
		i0 := alVecRef(insts, 0)
		d0 := xaAirInstDsts(i0)
		a0 := xaAirInstArgs(i0)
		idxV := func() any {
			if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.sar") &&
				pairp(d0) &&
				(alTail(d0) == nil) &&
				(xaListLen(a0) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, a0))) &&
				alEqual(nth(1, nth(0, a0)), bitsV) &&
				alEqual(xaAirOptLoopImm(nth(1, a0)), 3)) {
				return xaAirVDstName(alHead(d0))
			} else {
				return nil
			}
		}()
		iu := alVecRef(insts, alWrap((ni - 1)))
		du := xaAirInstDsts(iu)
		au := xaAirInstArgs(iu)
		okU := alAnd(
			(!(idxV == nil)),
			func() any {
				return alAnd(
					pairp(du),
					func() any {
						return alAnd(
							(alTail(du) == nil),
							func() any {
								return alAnd(
									alEqual(xaAirOptLicmOpstr(xaAirInstOp(iu)), "l.ult"),
									func() any {
										return alAnd(
											(xaListLen(au) == 2),
											func() any {
												return alAnd(
													xaAirOptLicmVarP(nth(0, au)),
													func() any {
														return alAnd(
															alEqual(nth(1, nth(0, au)), idxV),
															func() any {
																return alAnd(
																	xaAirOptLicmVarP(nth(1, au)),
																	func() any {
																		return alAnd(
																			xaAirOptLicmVarP(c),
																			func() any {
																				return alAnd(alEqual(nth(1, c), xaAirVDstName(alHead(du))), func() any { return xaAirOptLoopRefP(tr) })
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
		sle := func() any { if alTruthy(okU) { return alGet(defM, nth(1, nth(1, au))) }; return nil }()
		sNm := func() any {
			if ((!(sle == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(sle))), "l.load")) {
				las := xaAirInstArgs(alTail(sle))
				if ((xaListLen(las) == 3) &&
					pairp(nth(0, las)) &&
					alEqual(alStr(nth(1, nth(0, las))), "i64") &&
					alTruthy(xaAirOptLicmVarP(nth(1, las))) &&
					alEqual(xaAirOptLoopImm(nth(2, las)), 6)) {
					return nth(1, nth(1, las))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		se := func() any { if (sNm == nil) { return nil }; return xaAirVValEntry(sNm, valtbl) }()
		midOk := alOr(
			(ni == 2),
			func() any {
				return func() any {
					i1 := alVecRef(insts, 1)
					a1 := xaAirInstArgs(i1)
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirInstOp(i1)), "l.load"),
						func() any {
							return alAnd(
								(xaListLen(a1) == 3),
								func() any {
									return alAnd(
										pairp(nth(0, a1)),
										func() any {
											return alAnd(
												alEqual(alStr(nth(1, nth(0, a1))), "i64"),
												func() any {
													return alAnd(
														xaAirOptLicmVarP(nth(1, a1)),
														func() any {
															return (alEqual(nth(1, nth(1, a1)), sNm) && alEqual(xaAirOptLoopImm(nth(2, a1)), 6))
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
			},
		)
		bLoad := func() any { if alTruthy(okU) { return alGet(blkidx, nth(1, tr)) }; return nil }()
		if ((sNm == nil) ||
			(se == nil) ||
			(!alTruthy(midOk)) ||
			(bLoad == nil) ||
			(bLoad == j) ||
			(bLoad == bChk) ||
			(!(alTruthy(xaAirOptLicmStrKindP(nth(2, se))))) ||
			(!(numberp(nth(3, se)) && alTruthy(xaAirVDomP(nth(3, se), j, idom))))) {
			return nil
		} else {
			lm := xaAirOptSbMatchLoad(bLoad, sNm, idxV, nth(2, tr), blocks, blkidx)
			if (lm == nil) {
				return nil
			} else {
				return alCons(sNm, lm)
			}
		}
	}
}

// Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`.
// local
func xaAirOptSbRngInfo(rblk any, bitsV any, bChkNm any, j int64, idom any, defM any, valtbl any) any {
	tm := xaAirBlkTerm(rblk)
	tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	ce := func() any {
		if ((!(tm == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
			alTruthy(xaAirOptLicmVarP(nth(0, tas))) &&
			alTruthy(xaAirOptLoopRefP(nth(1, tas))) &&
			alTruthy(xaAirOptLoopRefP(nth(2, tas)))) {
			return alGet(defM, nth(1, nth(0, tas)))
		} else {
			return nil
		}
	}()
	if (ce == nil) {
		return nil
	} else {
		cins := alTail(ce)
		cop := xaAirOptLicmOpstr(xaAirInstOp(cins))
		cas := xaAirInstArgs(cins)
		trIsChk := alEqual(nth(1, nth(1, tas)), bChkNm)
		frIsChk := alEqual(nth(1, nth(2, tas)), bChkNm)
		if ((alEqual(cop, "l.lt") || alEqual(cop, "l.ge") || alEqual(cop, "l.le") || alEqual(cop, "l.gt")) &&
			(alTruthy(trIsChk) || alTruthy(frIsChk)) &&
			(!(alTruthy(trIsChk) && alTruthy(frIsChk))) &&
			(xaListLen(cas) == 2) &&
			alTruthy(xaAirOptLicmVarP(nth(0, cas))) &&
			alEqual(nth(1, nth(0, cas)), bitsV) &&
			alTruthy(xaAirOptLicmVarP(nth(1, cas)))) {
			lbe := alGet(defM, nth(1, nth(1, cas)))
			limV := func() any {
				if ((!(lbe == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(alTail(lbe))), "l.val.bits")) {
					las := xaAirInstArgs(alTail(lbe))
					if ((xaListLen(las) == 1) && alTruthy(xaAirOptLicmVarP(alHead(las)))) {
						return nth(1, alHead(las))
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			le := func() any { if (limV == nil) { return nil }; return xaAirVValEntry(limV, valtbl) }()
			if ((!(le == nil)) &&
				numberp(nth(3, le)) &&
				(!(nth(3, le) == j)) &&
				alTruthy(xaAirVDomP(nth(3, le), j, idom))) {
				return []any{cop, limV, trIsChk}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect).
// local
func xaAirOptSbPureInstsP(insts []any, i int64, n int64, valtbl any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ok := alOr(
			alEqual(op, "l.val.bits"),
			func() any {
				return alOr(
					alEqual(op, "l.and"),
					func() any {
						return alOr(
							alEqual(op, "l.eq"),
							func() any {
								return alOr(
									alEqual(op, "l.ne"),
									func() any {
										return alOr(
											alEqual(op, "l.lt"),
											func() any {
												return alOr(
													alEqual(op, "l.le"),
													func() any {
														return alOr(
															alEqual(op, "l.gt"),
															func() any {
																return alOr(
																	alEqual(op, "l.ge"),
																	func() any {
																		return alAnd(
																			alEqual(op, "l.load"),
																			func() any {
																				return xaAirOptLicmVecLenArgsP(xaAirInstArgs(ins), valtbl)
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
			return xaAirOptSbPureInstsP(insts, alWrap((i + 1)), n, valtbl)
		} else {
			return nil
		}
	}
}

// True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`.
// local
func xaAirOptSbArgsDomP(eas any, p0 any, bval any, b int64, valtbl any, idom any) any {
	if (eas == nil) {
		return true
	} else {
		a := alHead(eas)
		if (alTruthy(xaAirOptLicmVarP(a)) &&
			(!(alEqual(nth(1, a), p0))) &&
			(!(stringp(bval) && alEqual(nth(1, a), bval)))) {
			e := xaAirVValEntry(nth(1, a), valtbl)
			if ((!(e == nil)) && numberp(nth(3, e)) && alTruthy(xaAirVDomP(nth(3, e), b, idom))) {
				return xaAirOptSbArgsDomP(alTail(eas), p0, bval, b, valtbl, idom)
			} else {
				return nil
			}
		} else {
			return xaAirOptSbArgsDomP(alTail(eas), p0, bval, b, valtbl, idom)
		}
	}
}

// Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
// Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
// local
func xaAirOptSbPlanJoin(j int64, blocks []any, blkidx any, predCnt any, idom any, defM any, valtbl any) any {
	jblk := alVecRef(blocks, j)
	jps := xaAirBlkParams(jblk)
	jinsts := xaAirBlkInsts(jblk)
	jni := alLen(jinsts)
	jtm := xaAirBlkTerm(jblk)
	if ((j <= 0) ||
		(!pairp(jps)) ||
		(!(alTail(jps) == nil)) ||
		(!(alEqual(alStr(xaAirVParamType(alHead(jps))), "val"))) ||
		(!alTruthy(xaAirOptLlParamsOkP(jps))) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(jblk), "handler")) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(jblk), "loop-header")) ||
		(jni < 2) ||
		(jtm == nil) ||
		(!(alEqual(xaAirOptLicmOpstr(xaAirTermOp(jtm)), "br"))) ||
		(!(alTruthy(xaAirOptSbPureInstsP(jinsts, 0, jni, valtbl))))) {
		return nil
	} else {
		p0 := xaAirVParamName(alHead(jps))
		i0 := alVecRef(jinsts, 0)
		d0 := xaAirInstDsts(i0)
		a0 := xaAirInstArgs(i0)
		bitsV := func() any {
			if (alEqual(xaAirOptLicmOpstr(xaAirInstOp(i0)), "l.val.bits") &&
				pairp(d0) &&
				(alTail(d0) == nil) &&
				(xaListLen(a0) == 1) &&
				alTruthy(xaAirOptLicmVarP(alHead(a0))) &&
				alEqual(nth(1, alHead(a0)), p0)) {
				return xaAirVDstName(alHead(d0))
			} else {
				return nil
			}
		}()
		jtas := xaAirTermArgs(jtm)
		tid := func() any { if ((!(bitsV == nil)) && alTruthy(xaAirOptLoopRefP(nth(1, jtas))) && (nth(2, nth(1, jtas)) == nil)) { return alGet(blkidx, nth(1, nth(1, jtas))) }; return nil }()
		fid := func() any { if ((!(bitsV == nil)) && alTruthy(xaAirOptLoopRefP(nth(2, jtas))) && (nth(2, nth(2, jtas)) == nil)) { return alGet(blkidx, nth(1, nth(2, jtas))) }; return nil }()
		if (bitsV == nil) {
			return nil
		} else {
			caT := func() any { if numberp(tid) { return xaAirOptSbMatchChk(tid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl) }; return nil }()
			caF := func() any { if ((caT == nil) && numberp(fid)) { return xaAirOptSbMatchChk(fid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl) }; return nil }()
			found := func() any {
				if (!(caT == nil)) {
					return []any{
						-1,
						tid,
						caT,
						xaAirOptSbRngInfo(jblk, bitsV, xaAirBlkName(alVecRef(blocks, tid)), j, idom, defM, valtbl),
					}
				} else if (!(caF == nil)) {
					return []any{
						-1,
						fid,
						caF,
						xaAirOptSbRngInfo(jblk, bitsV, xaAirBlkName(alVecRef(blocks, fid)), j, idom, defM, valtbl),
					}
				} else if ((jni >= 3) &&
					alTruthy(xaAirOptLicmVarP(nth(0, jtas))) &&
					alTruthy(xaAirOptSbFixChkP(nth(1, nth(0, jtas)), bitsV, defM)) &&
					numberp(tid) &&
					alEqual(alGet(predCnt, tid), 1)) {
					rblk := alVecRef(blocks, tid)
					rinsts := xaAirBlkInsts(rblk)
					rtm := xaAirBlkTerm(rblk)
					rtas := func() any {
						if ((!(rtm == nil)) &&
							alEqual(xaAirOptLicmOpstr(xaAirTermOp(rtm)), "br") &&
							alTruthy(xaAirOptSbPureInstsP(rinsts, 0, alLen(rinsts), valtbl))) {
							return xaAirTermArgs(rtm)
						} else {
							return nil
						}
					}()
					rtid := func() any { if ((!(rtas == nil)) && alTruthy(xaAirOptLoopRefP(nth(1, rtas))) && (nth(2, nth(1, rtas)) == nil)) { return alGet(blkidx, nth(1, nth(1, rtas))) }; return nil }()
					rfid := func() any { if ((!(rtas == nil)) && alTruthy(xaAirOptLoopRefP(nth(2, rtas))) && (nth(2, nth(2, rtas)) == nil)) { return alGet(blkidx, nth(1, nth(2, rtas))) }; return nil }()
					cbT := func() any { if numberp(rtid) { return xaAirOptSbMatchChk(rtid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl) }; return nil }()
					cbF := func() any { if ((cbT == nil) && numberp(rfid)) { return xaAirOptSbMatchChk(rfid, bitsV, j, blocks, blkidx, predCnt, idom, defM, valtbl) }; return nil }()
					if (!(cbT == nil)) {
						return []any{
							tid,
							rtid,
							cbT,
							xaAirOptSbRngInfo(rblk, bitsV, xaAirBlkName(alVecRef(blocks, rtid)), j, idom, defM, valtbl),
						}
					} else if (!(cbF == nil)) {
						return []any{
							tid,
							rfid,
							cbF,
							xaAirOptSbRngInfo(rblk, bitsV, xaAirBlkName(alVecRef(blocks, rfid)), j, idom, defM, valtbl),
						}
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			if ((found == nil) || (nth(3, found) == nil)) {
				return nil
			} else {
				return xaAirOptSbPickHot(
					j,
					p0,
					nth(0, found),
					nth(1, found),
					nth(2, found),
					nth(3, found),
					blocks,
					blkidx,
				)
			}
		}
	}
}

// Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil.
// local
func xaAirOptSbPickHot(j int64, p0 any, bRng int64, bChk int64, chkm any, rngInfo any, blocks []any, blkidx any) any {
	sNm := alHead(chkm)
	lm := alTail(chkm)
	bLoad := nth(0, lm)
	kVal := nth(1, lm)
	tref := nth(2, lm)
	fref := nth(3, lm)
	bval := nth(4, lm)
	sbids := func() any { if (bRng >= 0) { return []any{j, bRng, bChk, bLoad} }; return []any{j, bChk, bLoad} }()
	spineM := xaAirOptSbListSet(sbids, map[any]any{})
	defSet := xaAirOptSbCollectDefs(sbids, blocks, map[any]any{})
	rf := xaAirOptSbArmOk(fref, j, p0, bval, defSet, blocks, blkidx)
	rt := func() any { if (!(rf == nil)) { return nil }; return xaAirOptSbArmOk(tref, j, p0, bval, defSet, blocks, blkidx) }()
	if (!(rf == nil)) {
		return []any{j, p0, sNm, rngInfo, bLoad, kVal, nil, fref, rf, bval, spineM}
	} else if (!(rt == nil)) {
		return []any{j, p0, sNm, rngInfo, bLoad, kVal, true, tref, rt, bval, spineM}
	} else {
		return nil
	}
}

// Builds a membership map from integer list `xs`.
// local
func xaAirOptSbListSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptSbListSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil.
// local
func xaAirOptSbArmOk(hotRef any, j int64, p0 any, bval any, defSet any, blocks []any, blkidx any) any {
	tid := alGet(blkidx, nth(1, hotRef))
	eas := nth(2, hotRef)
	if ((tid == nil) ||
		(tid == j) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, tid)), "cold")) ||
		alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, tid)), "handler")) ||
		(!(alTruthy(xaAirOptSbHotArgsOkP(eas, p0, bval, defSet))))) {
		return nil
	} else {
		reach := xaAirOptSbReach([]any{tid}, j, blocks, blkidx, map[any]any{})
		if alTruthy(xaAirOptSbCleanReadsP(mapKeys(reach), blocks, defSet)) {
			return tid
		} else {
			return nil
		}
	}
}

// True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`.
// local
func xaAirOptSbHotArgsOkP(eas any, p0 any, bval any, defSet any) any {
	if (eas == nil) {
		return true
	} else {
		a := alHead(eas)
		if (alTruthy(xaAirOptLicmVarP(a)) &&
			alHas(defSet, nth(1, a)) &&
			(!(alEqual(nth(1, a), p0))) &&
			(!(stringp(bval) && alEqual(nth(1, a), bval)))) {
			return nil
		} else {
			return xaAirOptSbHotArgsOkP(alTail(eas), p0, bval, defSet)
		}
	}
}

// Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`.
// local
func xaAirOptSbFindEdges(blocks []any, b int64, nb int64, plan any, blkidx any, predsM any, idom any, defM any, valtbl any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		if ((tm == nil) ||
			alHas(alAt(plan, 10), b) ||
			alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), "cold"))) {
			return xaAirOptSbFindEdges(blocks, alWrap((b + 1)), nb, plan, blkidx, predsM, idom, defM, valtbl, acc)
		} else {
			top := xaAirOptLicmOpstr(xaAirTermOp(tm))
			tas := xaAirTermArgs(tm)
			if (alEqual(top, "jump") && (xaListLen(tas) == 1)) {
				hit := xaAirOptSbEdgeMatch(b, 0, alHead(tas), plan, blocks, blkidx, predsM, idom, defM, valtbl)
				return xaAirOptSbFindEdges(
					blocks,
					alWrap((b + 1)),
					nb,
					plan,
					blkidx,
					predsM,
					idom,
					defM,
					valtbl,
					func() any { if (hit == nil) { return acc }; return alCons(hit, acc) }(),
				)
			} else if (alEqual(top, "br") && (xaListLen(tas) == 3)) {
				h1 := xaAirOptSbEdgeMatch(b, 1, nth(1, tas), plan, blocks, blkidx, predsM, idom, defM, valtbl)
				a1 := func() any { if (h1 == nil) { return acc }; return alCons(h1, acc) }()
				h2 := xaAirOptSbEdgeMatch(b, 2, nth(2, tas), plan, blocks, blkidx, predsM, idom, defM, valtbl)
				return xaAirOptSbFindEdges(
					blocks,
					alWrap((b + 1)),
					nb,
					plan,
					blkidx,
					predsM,
					idom,
					defM,
					valtbl,
					func() any { if (h2 == nil) { return a1 }; return alCons(h2, a1) }(),
				)
			} else {
				return xaAirOptSbFindEdges(blocks, alWrap((b + 1)), nb, plan, blkidx, predsM, idom, defM, valtbl, acc)
			}
		}
	}
}

// True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass.
// local
func xaAirOptSbHotPfactsOkP(eas any, hps any, p0 any, bval any, anm any, valtbl any) any {
	if ((eas == nil) || (hps == nil)) {
		return true
	} else {
		a := alHead(eas)
		pfs := xaAirVParamFacts(alHead(hps))
		ok := func() any {
			if (pfs == nil) {
				return true
			} else if (alTruthy(xaAirOptLicmVarP(a)) && alEqual(nth(1, a), p0)) {
				return xaAirOptLicmFactsSubP(pfs, xaAirOptFactsAdd(xaAirOptLicmFactsOf(anm, valtbl), "fix"))
			} else if (alTruthy(xaAirOptLicmVarP(a)) && stringp(bval) && alEqual(nth(1, a), bval)) {
				return xaAirOptLicmFactsSubP(pfs, []any{"fix"})
			} else {
				return true
			}
		}()
		if alTruthy(ok) {
			return xaAirOptSbHotPfactsOkP(alTail(eas), alTail(hps), p0, bval, anm, valtbl)
		} else {
			return nil
		}
	}
}

// Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`.
// local
func xaAirOptSbEdgeMatch(b int64, slot int64, ref any, plan any, blocks []any, blkidx any, predsM any, idom any, defM any, valtbl any) any {
	if (!(alTruthy(xaAirOptLoopRefP(ref)) &&
		pairp(nth(2, ref)) &&
		(alTail(nth(2, ref)) == nil) &&
		alTruthy(xaAirOptLicmVarP(alHead(nth(2, ref)))))) {
		return nil
	} else {
		j := alAt(plan, 0)
		sNm := alAt(plan, 2)
		limV := nth(1, alAt(plan, 3))
		rawTid := alGet(blkidx, nth(1, ref))
		tgt := func() any { if numberp(rawTid) { return xaAirOptSbPeelFwd(rawTid, blocks, blkidx) }; return -1 }()
		se := xaAirVValEntry(sNm, valtbl)
		le := xaAirVValEntry(limV, valtbl)
		anm := nth(1, alHead(nth(2, ref)))
		htgt := alAt(plan, 8)
		if ((!(tgt == j)) ||
			(se == nil) ||
			(le == nil) ||
			(!(numberp(nth(3, se)) && alTruthy(xaAirVDomP(nth(3, se), b, idom)))) ||
			(!(numberp(nth(3, le)) && alTruthy(xaAirVDomP(nth(3, le), b, idom)))) ||
			(!(alTruthy(xaAirOptSbArgsDomP(nth(2, alAt(plan, 7)), alAt(plan, 1), alAt(plan, 9), b, valtbl, idom)))) ||
			(!(alTruthy(xaAirOptSbHotPfactsOkP(
				nth(2, alAt(plan, 7)),
				xaAirBlkParams(alVecRef(blocks, htgt)),
				alAt(plan, 1),
				alAt(plan, 9),
				anm,
				valtbl,
			))))) {
			return nil
		} else {
			pre := xaAirOptSbFindPre(b, b, sNm, anm, blocks, blkidx, predsM, idom, defM, valtbl, 6)
			if (pre == nil) {
				return nil
			} else {
				return []any{b, slot, anm, alHead(pre), alTail(pre), ref}
			}
		}
	}
}

// Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`.
// local
func xaAirOptSbMapHotArgs(eas any, p0 any, bval any, argNm any, bvalNew any, acc any) any {
	if (eas == nil) {
		return reverse(acc)
	} else {
		a := alHead(eas)
		return xaAirOptSbMapHotArgs(
			alTail(eas),
			p0,
			bval,
			argNm,
			bvalNew,
			alCons(func() any {
				if (alTruthy(xaAirOptLicmVarP(a)) && alEqual(nth(1, a), p0)) {
					return []any{alSym("var"), argNm}
				} else if (alTruthy(xaAirOptLicmVarP(a)) && stringp(bval) && alEqual(nth(1, a), bval)) {
					return []any{alSym("var"), bvalNew}
				} else {
					return a
				}
			}(), acc),
		)
	}
}

// Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
// Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
// local
func xaAirOptSbMkBypass(ed any, idx int64, plan any, pfx any) any {
	p0 := alAt(plan, 1)
	rng := alAt(plan, 3)
	kVal := alAt(plan, 5)
	hotT := alAt(plan, 6)
	hotRef := alAt(plan, 7)
	bval := alAt(plan, 9)
	anm := nth(2, ed)
	bvar := nth(3, ed)
	bitsv := nth(4, ed)
	origRef := nth(5, ed)
	epfx := alCat(pfx, "e", alStr(idx), "_")
	b0Nm := alCat(epfx, "r")
	b1Nm := alCat(epfx, "c")
	b2Nm := alCat(epfx, "v")
	fbNm := alCat(epfx, "fb")
	nbV := alCat(epfx, "nb")
	rcV := alCat(epfx, "rc")
	ccV := alCat(epfx, "cc")
	shV := alCat(epfx, "sh")
	fvV := alCat(epfx, "fv")
	fbRef := []any{alSym("blk-ref"), fbNm, nil}
	fbBlk := xaAirMkBlk(-1, fbNm, nil, []any{}, xaAirMkTerm("jump", []any{origRef}, nil, nil), []any{"cold"})
	iNb := xaAirMkInst(
		[]any{[]any{nbV, "i64"}},
		"l.val.bits",
		[]any{[]any{alSym("var"), nth(1, rng)}},
		nil,
		nil,
		nil,
	)
	iRc := xaAirMkInst(
		[]any{[]any{rcV, "b1"}},
		nth(0, rng),
		[]any{[]any{alSym("var"), bitsv}, []any{alSym("var"), nbV}},
		nil,
		nil,
		nil,
	)
	rTr := func() any { if alTruthy(nth(2, rng)) { return []any{alSym("blk-ref"), b1Nm, nil} }; return fbRef }()
	rFr := func() any { if alTruthy(nth(2, rng)) { return fbRef }; return []any{alSym("blk-ref"), b1Nm, nil} }()
	blk0 := xaAirMkBlk(
		-1,
		b0Nm,
		nil,
		[]any{iNb, iRc},
		xaAirMkTerm("br", []any{[]any{alSym("var"), rcV}, rTr, rFr}, nil, nil),
		nil,
	)
	needV := alAnd(stringp(bval), func() any { return xaAirOptSbHotArgsUsesP(nth(2, hotRef), bval) })
	hargs := xaAirOptSbMapHotArgs(nth(2, hotRef), p0, bval, anm, fvV, nil)
	hrefNew := []any{alSym("blk-ref"), nth(1, hotRef), hargs}
	iCc := xaAirMkInst(
		[]any{[]any{ccV, "b1"}},
		"l.eq",
		[]any{[]any{alSym("var"), bvar}, []any{alSym("imm-i"), kVal}},
		nil,
		nil,
		nil,
	)
	needB2 := alOr(needV, func() any { return pairp(hargs) })
	htgt := func() any { if alTruthy(needB2) { return []any{alSym("blk-ref"), b2Nm, nil} }; return hrefNew }()
	cTr := func() any { if alTruthy(hotT) { return htgt }; return fbRef }()
	cFr := func() any { if alTruthy(hotT) { return fbRef }; return htgt }()
	blk1 := xaAirMkBlk(
		-1,
		b1Nm,
		nil,
		[]any{iCc},
		xaAirMkTerm("br", []any{[]any{alSym("var"), ccV}, cTr, cFr}, nil, nil),
		nil,
	)
	if alTruthy(needV) {
		iSh := xaAirMkInst(
			[]any{[]any{shV, "i64"}},
			"l.shl",
			[]any{[]any{alSym("var"), bvar}, []any{alSym("imm-i"), 3}},
			nil,
			nil,
			nil,
		)
		iFv := xaAirMkInst(
			[]any{[]any{fvV, "val"}},
			"l.fix.word",
			[]any{[]any{alSym("var"), shV}},
			[]any{"fix"},
			nil,
			[]any{[]any{"tag0", true}},
		)
		blk2 := xaAirMkBlk(-1, b2Nm, nil, []any{iSh, iFv}, xaAirMkTerm("jump", []any{hrefNew}, nil, nil), nil)
		return alCons(b0Nm, []any{blk0, blk1, blk2, fbBlk})
	} else if alTruthy(needB2) {
		return alCons(b0Nm, []any{
			blk0,
			blk1,
			xaAirMkBlk(-1, b2Nm, nil, []any{}, xaAirMkTerm("jump", []any{hrefNew}, nil, nil), nil),
			fbBlk,
		})
	} else {
		return alCons(b0Nm, []any{blk0, blk1, fbBlk})
	}
}

// True when operand list `eas` references `vn`.
// local
func xaAirOptSbHotArgsUsesP(eas any, vn any) any {
	if (eas == nil) {
		return nil
	} else if (alTruthy(xaAirOptLicmVarP(alHead(eas))) && alEqual(nth(1, alHead(eas)), vn)) {
		return true
	} else {
		return xaAirOptSbHotArgsUsesP(alTail(eas), vn)
	}
}

// Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred.
// local
func xaAirOptSbBuildBypasses(edges any, idx int64, plan any, pfx any, redirM any, blksM any) any {
	if (edges == nil) {
		return alCons(redirM, blksM)
	} else {
		ed := alHead(edges)
		pb := nth(0, ed)
		slot := nth(1, ed)
		mk := xaAirOptSbMkBypass(ed, idx, plan, pfx)
		oldR := alGet(redirM, pb)
		oldB := alGet(blksM, pb)
		return xaAirOptSbBuildBypasses(
			alTail(edges),
			alWrap((idx + 1)),
			plan,
			pfx,
			alPut(redirM, pb, alCons(alCons(slot, alHead(mk)), func() any { if (oldR == nil) { return nil }; return oldR }())),
			alPut(blksM, pb, xaAppendFast(func() any { if (oldB == nil) { return nil }; return oldB }(), alTail(mk))),
		)
	}
}

// Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`.
// local
func xaAirOptSbRedirTerm(tm any, rlist any) any {
	top := xaAirOptLicmOpstr(xaAirTermOp(tm))
	tas := xaAirTermArgs(tm)
	if alEqual(top, "jump") {
		h := assoc(0, rlist)
		if (h == nil) {
			return tm
		} else {
			return xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), alTail(h), nil}},
				xaAirTermSrc(tm),
				xaAirTermAttrs(tm),
			)
		}
	} else if alEqual(top, "br") {
		h1 := assoc(1, rlist)
		h2 := assoc(2, rlist)
		nt := func() any { if (h1 == nil) { return nth(1, tas) }; return []any{alSym("blk-ref"), alTail(h1), nil} }()
		nf := func() any { if (h2 == nil) { return nth(2, tas) }; return []any{alSym("blk-ref"), alTail(h2), nil} }()
		return xaAirMkTerm("br", []any{nth(0, tas), nt, nf}, xaAirTermSrc(tm), xaAirTermAttrs(tm))
	} else {
		return tm
	}
}

// Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`.
// local
func xaAirOptSbApply(fn any, plan any, edges any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	pfx := xaAirOptSbPickPfx(0, xaAirFnBlkidx(fn), xaAirFnValtbl(fn))
	built := xaAirOptSbBuildBypasses(edges, 0, plan, pfx, map[any]any{}, map[any]any{})
	nblks := xaAirOptSbEmitBlks(blocks, 0, nb, alHead(built), alTail(built), nil)
	return xaAirOptLFnCore(xaAirOptRebuildFn(fn, xaAirListToVec(nblks)))
}

// Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`.
// local
func xaAirOptSbPickPfx(k int64, blkidx any, valtbl any) any {
	pfx := alCat("bp", alStr(k), "#")
	if (alTruthy(xaAirOptBwPfxFreeM(blkidx, pfx)) && alTruthy(xaAirOptBwPfxFreeM(valtbl, pfx))) {
		return pfx
	} else {
		return xaAirOptSbPickPfx(alWrap((k + 1)), blkidx, valtbl)
	}
}

// Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality.
// local
func xaAirOptSbEmitBlks(blocks []any, b int64, nb int64, redirM any, blksM any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		tm0 := xaAirBlkTerm(blk)
		rlist := alGet(redirM, b)
		tm1 := func() any { if ((!(rlist == nil)) && (!(tm0 == nil))) { return xaAirOptSbRedirTerm(tm0, rlist) }; return tm0 }()
		nblk := xaAirMkBlk(
			-1,
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirBlkInsts(blk),
			tm1,
			xaAirBlkAttrs(blk),
		)
		extra := alGet(blksM, b)
		acc1 := func() any { if (extra == nil) { return alCons(nblk, acc) }; return xaAirOptBwRevOnto(extra, alCons(nblk, acc)) }()
		return xaAirOptSbEmitBlks(blocks, alWrap((b + 1)), nb, redirM, blksM, acc1)
	}
}

// Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil.
// local
func xaAirOptSbTryRpo(fn any, rpo any, blocks []any, blkidx any, predsM any, predCnt any, idom any, defM any, valtbl any, doneJ any) any {
	if (rpo == nil) {
		return nil
	} else {
		j := alHead(rpo)
		jnm := xaAirBlkName(alVecRef(blocks, j))
		plan := func() any { if alHas(doneJ, jnm) { return nil }; return xaAirOptSbPlanJoin(j, blocks, blkidx, predCnt, idom, defM, valtbl) }()
		if (plan == nil) {
			return xaAirOptSbTryRpo(fn, alTail(rpo), blocks, blkidx, predsM, predCnt, idom, defM, valtbl, doneJ)
		} else {
			edges := xaAirOptSbFindEdges(blocks, 0, alLen(blocks), plan, blkidx, predsM, idom, defM, valtbl, nil)
			if (edges == nil) {
				return xaAirOptSbTryRpo(fn, alTail(rpo), blocks, blkidx, predsM, predCnt, idom, defM, valtbl, doneJ)
			} else {
				return alCons(xaAirOptSbApply(fn, plan, edges), jnm)
			}
		}
	}
}

// Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges).
// local
func xaAirOptSbRounds(fn any, rem int64, doneJ any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	if ((rem <= 0) ||
		(nb < 5) ||
		(blkidx == nil) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks))) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, blkidx)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		res := xaAirOptSbTryRpo(
			fn,
			nth(1, pri),
			blocks,
			blkidx,
			nth(0, pri),
			predCnt,
			nth(2, pri),
			xaAirOptSbDefsBs(blocks, 0, nb, map[any]any{}),
			xaAirFnValtbl(fn),
			doneJ,
		)
		if (res == nil) {
			return fn
		} else {
			return xaAirOptSbRounds(alHead(res), alWrap((rem - 1)), alPut(doneJ, alTail(res), true))
		}
	}
}

// Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions.
func xaAirOptLStrBypassFn(fn any) any {
	attrs := xaAirFnAttrs(fn)
	if ((!(alTruthy(xaAirOptLicmTagP(attrs, "loop-opt")))) ||
		alTruthy(xaAirVHasAttrP(attrs, "wproof-body"))) {
		return fn
	} else {
		return xaAirOptSbRounds(fn, 4, map[any]any{})
	}
}

// True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules).
// local
func xaAirIpaHrelAnyHP(fns any) any {
	if (fns == nil) {
		return nil
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		nb := alLen(blks)
		if alTruthy(xaAirIpaHrelAnyBlks(blks, 0, nb)) {
			return true
		} else {
			return xaAirIpaHrelAnyHP(alTail(fns))
		}
	}
}

// Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA.
// local
func xaAirIpaHrelAnyBlks(blks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		is := xaAirBlkInsts(alVecRef(blks, b))
		if alTruthy(xaAirIpaHrelAnyIs(is, 0, alLen(is))) {
			return true
		} else {
			return xaAirIpaHrelAnyBlks(blks, alWrap((b + 1)), nb)
		}
	}
}

// Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes.
// local
func xaAirIpaHrelAnyIs(is any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		op := alStr(xaAirInstOp(alVecRef(is, i)))
		if (alEqual(op, "h.str.len") || alEqual(op, "h.fx.sub")) {
			return true
		} else {
			return xaAirIpaHrelAnyIs(is, alWrap((i + 1)), n)
		}
	}
}

// Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil.
// local
func xaAirIpaHrelCmp(op any) any {
	if alEqual(op, "h.fx.gt") {
		return "l.gt"
	} else if alEqual(op, "h.fx.ge") {
		return "l.ge"
	} else if alEqual(op, "h.fx.lt") {
		return "l.lt"
	} else if alEqual(op, "h.fx.le") {
		return "l.le"
	} else if alEqual(op, "h.fx.eq") {
		return "l.eq"
	} else if alEqual(op, "h.fx.ne") {
		return "l.ne"
	} else {
		return nil
	}
}

// Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags).
// local
func xaAirIpaHrelMergeArgs(tgt any, blkEdgeP any, args any, ps any, idx int64, vrm any, nprng any, widenP any, chg any) any {
	if (ps == nil) {
		return alCons(nprng, chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		pfs := xaAirVParamFacts(p)
		k := alCat(tgt, ":", alStr(idx))
		hasA := pairp(args)
		a := func() any { if alTruthy(hasA) { return alHead(args) }; return nil }()
		selfId := alAnd(
			blkEdgeP,
			func() any {
				return alAnd(
					hasA,
					func() any {
						return (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), pn))
					},
				)
			},
		)
		oldR := alGet(nprng, k)
		newR := func() any {
			if alTruthy(selfId) {
				return oldR
			} else if (alEqual(pty, "val") && (alTruthy(blkEdgeP) || alTruthy(xaAirVHasFactP(pfs, "fix")))) {
				return xaAirIpaLrRngJoin(
					oldR,
					func() any { if alTruthy(hasA) { return xaAirIpaLrValRng(a, vrm) }; return alSym("top") }(),
					widenP,
				)
			} else {
				return alSym("top")
			}
		}()
		rChg := (!(alEqual(oldR, newR)))
		return xaAirIpaHrelMergeArgs(
			tgt,
			blkEdgeP,
			func() any { if alTruthy(hasA) { return alTail(args) }; return nil }(),
			alTail(ps),
			alWrap((idx + 1)),
			vrm,
			func() any { if alTruthy(rChg) { return alPut(nprng, k, newR) }; return nprng }(),
			widenP,
			alOr(chg, func() any { return rChg }),
		)
	}
}

// Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA.
// local
func xaAirIpaHrelMergeSite(tgt any, args any, cands any, vrm any, nprng any, widenP any, chg any) any {
	cfn := alGet(cands, tgt)
	r1 := func() any { if (cfn == nil) { return alCons(nprng, chg) }; return xaAirIpaHrelMergeArgs(tgt, nil, args, xaAirFnParams(cfn), 0, vrm, nprng, widenP, chg) }()
	pt := xaAirWproofPartner(tgt)
	pfn := func() any { if (pt == nil) { return nil }; return alGet(cands, pt) }()
	if (pfn == nil) {
		return r1
	} else {
		return xaAirIpaHrelMergeArgs(pt, nil, args, xaAirFnParams(pfn), 0, vrm, alHead(r1), widenP, alTail(r1))
	}
}

// Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA.
// local
func xaAirIpaHrelInsts(insts any, i int64, n int64, valtbl any, cands any, vrm any, st any, cm any, nprng any, nrel any, widenP any, chg any) any {
	if (i >= n) {
		return []any{vrm, st, cm, nprng, nrel, chg}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		one := (pairp(dsts) && (alTail(dsts) == nil))
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		isCall := ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
		tgt := func() any { if alTruthy(isCall) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		mr := func() any { if (tgt == nil) { return alCons(nprng, chg) }; return xaAirIpaHrelMergeSite(tgt, alTail(args), cands, vrm, nprng, widenP, chg) }()
		lr := func() any { if (tgt == nil) { return alCons(nrel, alTail(mr)) }; return xaAirIpaLsubSite(tgt, alTail(args), cands, st, nrel, alTail(mr)) }()
		rtn := func() any { if (alEqual(op, "call.rt") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
		pvlenP := alOr(
			alEqual(rtn, "rt_b_i32_vec_len"),
			func() any {
				return alOr(
					alEqual(rtn, "rt_b_i64_vec_len"),
					func() any {
						return alOr(
							alEqual(rtn, "rt_b_u8_vec_len"),
							func() any {
								return alOr(
									alEqual(rtn, "rt_b_f64_vec_len"),
									func() any {
										return alOr(
											alEqual(rtn, "rt_b_f32_vec_len"),
											func() any {
												return alAnd(
													alEqual(rtn, "rt_b_len"),
													func() any {
														return alAnd(
															pairp(alTail(args)),
															func() any {
																return alAnd(
																	alEq(xaAirVOpTag(nth(1, args)), alSym("var")),
																	func() any {
																		return func() any {
																			fs := xaAirVValFacts(xaAirVOpArg1(nth(1, args)), valtbl)
																			return alOr(xaAirOptLicmStrKindP(fs), func() any { return xaAirOptLicmPvecKindP(fs) })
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
		ctzP := (alEqual(rtn, "rt_b_i64_ctz") ||
			alEqual(rtn, "rt_b_i64_clz") ||
			alEqual(rtn, "rt_b_i64_popcnt") ||
			alEqual(rtn, "rt_b_u64_ctz") ||
			alEqual(rtn, "rt_b_u64_clz") ||
			alEqual(rtn, "rt_b_u64_popcnt"))
		vrm1 := func() any {
			if (!alTruthy(one)) {
				return vrm
			} else if (alEqual(op, "h.const") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-i"))) {
				k := xaAirVOpArg1(alHead(args))
				if (alTruthy(xaAirOptKbWordP(k)) && (k >= -1152921504606846976) && (k <= 1152921504606846975)) {
					return alPut(vrm, d0, alCons(k, k))
				} else {
					return vrm
				}
			} else if (alEqual(op, "h.str.len") || alTruthy(pvlenP)) {
				return alPut(vrm, d0, alCons(0, 1152921504606846975))
			} else if alTruthy(ctzP) {
				return alPut(vrm, d0, alCons(0, 64))
			} else if alEqual(rtn, "rt_b_i32_vec_ref") {
				return alPut(vrm, d0, alCons(-2147483648, 2147483647))
			} else if (alEqual(rtn, "rt_b_u8_vec_ref") ||
				alEqual(rtn, "rt_b_char_code_at") ||
				alEqual(rtn, "rt_b_bytes_u8_at")) {
				return alPut(vrm, d0, alCons(0, 255))
			} else if alEqual(rtn, "rt_b_bytes_u16_at") {
				return alPut(vrm, d0, alCons(0, 65535))
			} else if alEqual(rtn, "rt_b_bytes_u32_at") {
				return alPut(vrm, d0, alCons(0, 4294967295))
			} else if (alEqual(op, "h.refine") && pairp(args)) {
				r := xaAirIpaLrValRng(alHead(args), vrm)
				if (alEq(r, alSym("bot")) || pairp(r)) {
					return alPut(vrm, d0, r)
				} else {
					return vrm
				}
			} else if ((alEqual(op, "h.fx.add") || alEqual(op, "h.fx.sub")) && pairp(args) && pairp(alTail(args))) {
				ra := xaAirIpaLrValRng(nth(0, args), vrm)
				rb := xaAirIpaLrValRng(nth(1, args), vrm)
				if (alEq(ra, alSym("bot")) || alEq(rb, alSym("bot"))) {
					return alPut(vrm, d0, alSym("bot"))
				} else if (pairp(ra) &&
					pairp(rb) &&
					(!(alHead(ra) == nil)) &&
					(!(alTail(ra) == nil)) &&
					(!(alHead(rb) == nil)) &&
					(!(alTail(rb) == nil))) {
					sp := alEqual(op, "h.fx.sub")
					lo0 := func() any { if alTruthy(sp) { return (alHead(ra) - alTail(rb)) }; return (alHead(ra) + alHead(rb)) }()
					hi0 := func() any { if alTruthy(sp) { return (alTail(ra) - alHead(rb)) }; return (alTail(ra) + alTail(rb)) }()
					if ((lo0 >= -1152921504606846976) && (hi0 <= 1152921504606846975)) {
						return alPut(vrm, d0, alCons(lo0, hi0))
					} else {
						return vrm
					}
				} else {
					return vrm
				}
			} else if (alEqual(op, "h.fx.shr") && pairp(args) && pairp(alTail(args))) {
				ra := xaAirIpaLrValRng(nth(0, args), vrm)
				rb := xaAirIpaLrValRng(nth(1, args), vrm)
				if (alEq(ra, alSym("bot")) || alEq(rb, alSym("bot"))) {
					return alPut(vrm, d0, alSym("bot"))
				} else if (pairp(ra) &&
					pairp(rb) &&
					(!(alHead(rb) == nil)) &&
					alEqual(alHead(rb), alTail(rb)) &&
					(alHead(rb) >= 0) &&
					(alHead(rb) <= 60)) {
					lo0 := func() any { if (alHead(ra) == nil) { return nil }; return xaAirDpSarExact(alHead(ra), alHead(rb)) }()
					hi0 := func() any { if (alTail(ra) == nil) { return nil }; return xaAirDpSarExact(alTail(ra), alHead(rb)) }()
					if alTruthy(xaAirIpaLrRngOkP(lo0, hi0)) {
						return alPut(vrm, d0, alCons(lo0, hi0))
					} else {
						return vrm
					}
				} else {
					return vrm
				}
			} else if (alEqual(op, "h.fx.and") && pairp(args) && pairp(alTail(args))) {
				r0 := xaAirIpaLrValRng(nth(0, args), vrm)
				r1 := xaAirIpaLrValRng(nth(1, args), vrm)
				nn0 := (pairp(r0) && (!(alHead(r0) == nil)) && (alHead(r0) >= 0))
				nn1 := (pairp(r1) && (!(alHead(r1) == nil)) && (alHead(r1) >= 0))
				hi0 := func() any { if (alTruthy(nn0) && (!(alTail(r0) == nil))) { return alTail(r0) }; return nil }()
				hi1 := func() any { if (alTruthy(nn1) && (!(alTail(r1) == nil))) { return alTail(r1) }; return nil }()
				nhi := func() any {
					if ((!(hi0 == nil)) && (!(hi1 == nil))) {
						if (hi0 < hi1) {
							return hi0
						} else {
							return hi1
						}
					} else if (!(hi0 == nil)) {
						return hi0
					} else {
						return hi1
					}
				}()
				if (alTruthy(nn0) || alTruthy(nn1)) {
					return alPut(vrm, d0, alCons(0, nhi))
				} else {
					return vrm
				}
			} else {
				return vrm
			}
		}()
		st1 := func() any {
			if (!alTruthy(one)) {
				return st
			} else if (alEqual(op, "h.str.len") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				return alPut(st, alCat("lbv:", d0), alCons(xaAirOptDpRefGet(xaAirVOpArg1(alHead(args)), st), 0))
			} else if (alTruthy(pvlenP) && pairp(alTail(args)) && alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
				return alPut(st, alCat("lbv:", d0), alCons(xaAirOptDpRefGet(xaAirVOpArg1(nth(1, args)), st), 0))
			} else if (alEqual(op, "h.refine") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				av := xaAirVOpArg1(alHead(args))
				s1 := alPut(st, alCat("ref:", d0), xaAirOptDpRefGet(av, st))
				lb := alGet(st, alCat("lbv:", av))
				if (lb == nil) {
					return s1
				} else {
					return alPut(s1, alCat("lbv:", d0), lb)
				}
			} else if (alEqual(op, "h.fx.sub") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("var"))) {
				lb := alGet(st, alCat("lbv:", xaAirVOpArg1(nth(0, args))))
				ra := xaAirIpaLrValRng(nth(0, args), vrm)
				rb := xaAirIpaLrValRng(nth(1, args), vrm)
				k := func() any { if (pairp(rb) && (!(alHead(rb) == nil)) && alEqual(alHead(rb), alTail(rb))) { return alHead(rb) }; return nil }()
				noWrap := ((!(k == nil)) &&
					pairp(ra) &&
					(!(alHead(ra) == nil)) &&
					((alHead(ra) - k) >= -1152921504606846976) &&
					((k >= 0) || ((!(alTail(ra) == nil)) && ((alTail(ra) - k) <= 1152921504606846975))))
				if (pairp(lb) && alTruthy(noWrap) && ((alTail(lb) + k) >= 0) && ((alTail(lb) + k) <= 64)) {
					return alPut(st, alCat("lbv:", d0), alCons(alHead(lb), (alTail(lb) + k)))
				} else {
					return st
				}
			} else {
				return st
			}
		}()
		cop := func() any { if (alTruthy(one) && pairp(args) && pairp(alTail(args))) { return xaAirIpaHrelCmp(op) }; return nil }()
		cm1 := func() any { if (cop == nil) { return cm }; return alPut(cm, d0, []any{cop, nth(0, args), nth(1, args)}) }()
		return xaAirIpaHrelInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			cands,
			vrm1,
			st1,
			cm1,
			alHead(mr),
			alHead(lr),
			widenP,
			alTail(lr),
		)
	}
}

// Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!).
// local
func xaAirIpaHrelPush(nm any, op any, blkidx any, blks any, cands any, vrm any, st any, nprng any, nbrng any, nrel any, pst any, widenP any, chg any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("blk-ref")))) {
		return []any{nprng, nbrng, nrel, pst, chg}
	} else {
		tbn := alStr(xaAirVOpArg1(op))
		tbi := alGet(blkidx, tbn)
		if (tbi == nil) {
			return []any{nprng, nbrng, nrel, pst, chg}
		} else {
			ea := xaAirVOpArg2(op)
			bps := xaAirBlkParams(alVecRef(blks, tbi))
			b0C := ((tbi == 0) && alHas(cands, nm))
			mr := func() any { if alTruthy(b0C) { return xaAirIpaHrelMergeArgs(nm, true, ea, bps, 0, vrm, nprng, widenP, chg) }; return xaAirIpaHrelMergeArgs(alCat(nm, ":", tbn), true, ea, bps, 0, vrm, nbrng, widenP, chg) }()
			lr := func() any { if alTruthy(b0C) { return xaAirIpaLsubSite(nm, ea, cands, st, nrel, alTail(mr)) }; return alCons(nrel, alTail(mr)) }()
			old := alGet(pst, tbi)
			pst1 := func() any {
				if (old == nil) {
					return alPut(pst, tbi, alCons(vrm, st))
				} else if alEq(old, alSym("multi")) {
					return pst
				} else {
					return alPut(pst, tbi, alSym("multi"))
				}
			}()
			return []any{
				func() any { if alTruthy(b0C) { return alHead(mr) }; return nprng }(),
				func() any { if alTruthy(b0C) { return nbrng }; return alHead(mr) }(),
				alHead(lr),
				pst1,
				alTail(lr),
			}
		}
	}
}

// Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`.
// local
func xaAirIpaHrelPushSw(ops any, nm any, blkidx any, blks any, cands any, vr1 any, st1 any, np1 any, nbrng any, nr1 any, pst any, widenP any, ch1 any) any {
	if (ops == nil) {
		return []any{np1, nbrng, nr1, pst, ch1}
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		tgt := func() any {
			if alEq(tg, alSym("sw-arm")) {
				return nth(2, op)
			} else if alEq(tg, alSym("blk-ref")) {
				return op
			} else {
				return nil
			}
		}()
		if (tgt == nil) {
			return xaAirIpaHrelPushSw(
				alTail(ops),
				nm,
				blkidx,
				blks,
				cands,
				vr1,
				st1,
				np1,
				nbrng,
				nr1,
				pst,
				widenP,
				ch1,
			)
		} else {
			e := xaAirIpaHrelPush(nm, tgt, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widenP, ch1)
			return xaAirIpaHrelPushSw(
				alTail(ops),
				nm,
				blkidx,
				blks,
				cands,
				vr1,
				st1,
				nth(0, e),
				nth(1, e),
				nth(2, e),
				nth(3, e),
				widenP,
				nth(4, e),
			)
		}
	}
}

// Transfer one AIR-H function in RPO during one IPA round.
// local
func xaAirIpaHrelRpo(fn any, rpo any, pi any, cands any, prng any, brng any, relM any, pst any, ex any, nprng any, nbrng any, nrel any, widenP any, chg any) any {
	if (rpo == nil) {
		return []any{nprng, nbrng, nrel, chg}
	} else {
		b := alHead(rpo)
		nm := alStr(xaAirFnName(fn))
		blks := xaAirFnBlocks(fn)
		blk := alVecRef(blks, b)
		bn := alStr(xaAirBlkName(blk))
		idom := nth(1, pi)
		beM := nth(2, pi)
		it := nth(3, pi)
		isBe := alHas(beM, b)
		bad := alOr(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"), func() any { return alHas(it, bn) })
		p0 := alGet(pst, b)
		inh := func() any {
			if alTruthy(bad) {
				return nil
			} else if ((!alTruthy(isBe)) && pairp(p0)) {
				return p0
			} else if (b > 0) {
				d := alGet(idom, b)
				if (d == nil) {
					return nil
				} else {
					return alGet(ex, d)
				}
			} else {
				return nil
			}
		}()
		v0 := func() any { if pairp(inh) { return alHead(inh) }; return map[any]any{} }()
		s0 := func() any { if pairp(inh) { return alTail(inh) }; return map[any]any{} }()
		v1 := func() any {
			if (b == 0) {
				return alTail(xaAirIpaLrLoadEntry(
					nm,
					(alHas(cands, nm) && (!alTruthy(bad))),
					xaAirBlkParams(blk),
					0,
					map[any]any{},
					prng,
					map[any]any{},
					v0,
				))
			} else if alTruthy(isBe) {
				return alTail(xaAirIpaLrLoadBp(
					alCat(nm, ":", alCat(bn, ":")),
					bad,
					xaAirBlkParams(blk),
					0,
					map[any]any{},
					brng,
					map[any]any{},
					v0,
				))
			} else {
				return alTail(xaAirIpaLrLoadBp(
					alCat(nm, ":", alCat(bn, ":")),
					bad,
					xaAirBlkParams(blk),
					0,
					map[any]any{},
					nbrng,
					map[any]any{},
					v0,
				))
			}
		}()
		s1 := func() any { if ((b == 0) && alHas(cands, nm) && (!alTruthy(bad))) { return xaAirIpaLsubSeedPs(nm, xaAirBlkParams(blk), 0, xaAirBlkParams(blk), relM, true, s0) }; return s0 }()
		ir := xaAirIpaHrelInsts(
			xaAirBlkInsts(blk),
			0,
			alLen(xaAirBlkInsts(blk)),
			xaAirFnValtbl(fn),
			cands,
			v1,
			s1,
			map[any]any{},
			nprng,
			nrel,
			widenP,
			chg,
		)
		vr1 := nth(0, ir)
		st1 := nth(1, ir)
		cm1 := nth(2, ir)
		np1 := nth(3, ir)
		nr1 := nth(4, ir)
		ch1 := nth(5, ir)
		ex1 := alPut(ex, b, alCons(vr1, st1))
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		if (alEqual(top, "br") && pairp(tas) && pairp(alTail(tas)) && pairp(alTail(alTail(tas)))) {
			ci := func() any { if alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) { return alGet(cm1, xaAirVOpArg1(nth(0, tas))) }; return nil }()
			vt := xaAirIpaLrEdgeRm(ci, true, vr1, map[any]any{})
			vf := xaAirIpaLrEdgeRm(ci, nil, vr1, map[any]any{})
			e1 := xaAirIpaHrelPush(
				nm,
				nth(1, tas),
				xaAirFnBlkidx(fn),
				blks,
				cands,
				vt,
				st1,
				np1,
				nbrng,
				nr1,
				pst,
				widenP,
				ch1,
			)
			e2 := xaAirIpaHrelPush(
				nm,
				nth(2, tas),
				xaAirFnBlkidx(fn),
				blks,
				cands,
				vf,
				st1,
				nth(0, e1),
				nth(1, e1),
				nth(2, e1),
				nth(3, e1),
				widenP,
				nth(4, e1),
			)
			return xaAirIpaHrelRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				prng,
				brng,
				relM,
				nth(3, e2),
				ex1,
				nth(0, e2),
				nth(1, e2),
				nth(2, e2),
				widenP,
				nth(4, e2),
			)
		} else if (alEqual(top, "jump") && pairp(tas)) {
			e1 := xaAirIpaHrelPush(
				nm,
				nth(0, tas),
				xaAirFnBlkidx(fn),
				blks,
				cands,
				vr1,
				st1,
				np1,
				nbrng,
				nr1,
				pst,
				widenP,
				ch1,
			)
			return xaAirIpaHrelRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				prng,
				brng,
				relM,
				nth(3, e1),
				ex1,
				nth(0, e1),
				nth(1, e1),
				nth(2, e1),
				widenP,
				nth(4, e1),
			)
		} else if (alEqual(top, "switch") && pairp(tas)) {
			e1 := xaAirIpaHrelPushSw(
				alTail(tas),
				nm,
				xaAirFnBlkidx(fn),
				blks,
				cands,
				vr1,
				st1,
				np1,
				nbrng,
				nr1,
				pst,
				widenP,
				ch1,
			)
			return xaAirIpaHrelRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				prng,
				brng,
				relM,
				nth(3, e1),
				ex1,
				nth(0, e1),
				nth(1, e1),
				nth(2, e1),
				widenP,
				nth(4, e1),
			)
		} else if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
			pairp(tas) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("imm-sym"))) {
			tgt := alStr(xaAirVOpArg1(alHead(tas)))
			mr := xaAirIpaHrelMergeSite(tgt, alTail(tas), cands, vr1, np1, widenP, ch1)
			lr := xaAirIpaLsubSite(tgt, alTail(tas), cands, st1, nr1, alTail(mr))
			return xaAirIpaHrelRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				prng,
				brng,
				relM,
				pst,
				ex1,
				alHead(mr),
				nbrng,
				alHead(lr),
				widenP,
				alTail(lr),
			)
		} else {
			return xaAirIpaHrelRpo(
				fn,
				alTail(rpo),
				pi,
				cands,
				prng,
				brng,
				relM,
				pst,
				ex1,
				np1,
				nbrng,
				nr1,
				widenP,
				ch1,
			)
		}
	}
}

// Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`.
// local
func xaAirIpaHrelRound(fns any, pris any, cands any, prng any, brng any, relM any, nprng any, nbrng any, nrel any, widenP any, chg any) any {
	if (fns == nil) {
		return []any{nprng, nbrng, nrel, chg}
	} else {
		fn := alHead(fns)
		pi := alGet(pris, alStr(xaAirFnName(fn)))
		r := func() any {
			if (pi == nil) {
				return []any{nprng, nbrng, nrel, chg}
			} else {
				return xaAirIpaHrelRpo(
					fn,
					nth(0, pi),
					pi,
					cands,
					prng,
					brng,
					relM,
					map[any]any{},
					map[any]any{},
					nprng,
					nbrng,
					nrel,
					widenP,
					chg,
				)
			}
		}()
		return xaAirIpaHrelRound(
			alTail(fns),
			pris,
			cands,
			prng,
			brng,
			relM,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			widenP,
			nth(3, r),
		)
	}
}

// Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds.
// local
func xaAirIpaHrelNarrow(fns any, pris any, cands any, prng any, brng any, relM any, rem int64) any {
	if (rem <= 0) {
		return alCons(prng, relM)
	} else {
		nr := xaAirIpaHrelRound(
			fns,
			pris,
			cands,
			prng,
			brng,
			relM,
			map[any]any{},
			map[any]any{},
			relM,
			nil,
			nil,
		)
		pr1 := xaAirIpaLrNarrowInter(mapKeys(prng), prng, nth(0, nr), map[any]any{})
		br1 := func() any { if (pr1 == nil) { return nil }; return xaAirIpaLrNarrowInter(mapKeys(brng), brng, nth(1, nr), map[any]any{}) }()
		if ((pr1 == nil) || (br1 == nil)) {
			return alCons(map[any]any{}, relM)
		} else {
			return xaAirIpaHrelNarrow(fns, pris, cands, pr1, br1, relM, alWrap((rem - 1)))
		}
	}
}

// Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows.
// local
func xaAirIpaHrelFp(fns any, pris any, cands any, prng any, brng any, relM any, rnd int64) any {
	if (rnd >= 36) {
		return nil
	} else {
		r := xaAirIpaHrelRound(fns, pris, cands, prng, brng, relM, prng, brng, relM, (rnd >= 12), nil)
		if alTruthy(nth(3, r)) {
			return xaAirIpaHrelFp(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), alWrap((rnd + 1)))
		} else {
			return xaAirIpaHrelNarrow(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), 8)
		}
	}
}

// Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil).
func xaAirIpaHrelMod(fns any, data any) any {
	if ((fns == nil) || (!alTruthy(xaAirIpaHrelAnyHP(fns)))) {
		return nil
	} else {
		sc := xaAirIpa2ScanFns(fns, xaAirIpa2ScanData(data, map[any]any{}), map[any]any{})
		cands := xaAirIpa2BuildCands(fns, alHead(sc), alTail(sc), map[any]any{})
		if (alLen(cands) == 0) {
			return nil
		} else {
			res := xaAirIpaHrelFp(
				fns,
				xaAirIpaLrPris(fns, map[any]any{}),
				cands,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				0,
			)
			if ((res == nil) || ((alLen(alHead(res)) == 0) && (alLen(alTail(res)) == 0))) {
				return nil
			} else {
				return res
			}
		}
	}
}

// Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped).
// local
func xaAirIpaHrelLoopFp(fns any, pris any, blen any, brng any, rnd int64) any {
	if (rnd >= 24) {
		return nil
	} else {
		r := xaAirIpaLrRound(
			fns,
			pris,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			blen,
			map[any]any{},
			brng,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			blen,
			map[any]any{},
			brng,
			map[any]any{},
			(rnd >= 8),
			nil,
		)
		if alTruthy(nth(6, r)) {
			return xaAirIpaHrelLoopFp(fns, pris, nth(2, r), nth(4, r), alWrap((rnd + 1)))
		} else {
			return nth(
				4,
				xaAirIpaLrNarrow(
					fns,
					pris,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					nth(2, r),
					map[any]any{},
					nth(4, r),
					map[any]any{},
					6,
				),
			)
		}
	}
}

// Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate.
// local
func xaAirIpaHrelStampLoops(fn any) any {
	nm := alStr(xaAirFnName(fn))
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	pris := xaAirIpaLrPris([]any{fn}, map[any]any{})
	pi := alGet(pris, nm)
	if ((pi == nil) || (alLen(nth(2, pi)) == 0)) {
		return fn
	} else {
		brng := xaAirIpaHrelLoopFp([]any{fn}, pris, map[any]any{}, map[any]any{}, 0)
		if ((brng == nil) || (alLen(brng) == 0)) {
			return fn
		} else {
			ed := xaAirIpaLrStampBlks(
				nm,
				blks,
				1,
				nb,
				true,
				nth(3, pi),
				map[any]any{},
				map[any]any{},
				map[any]any{},
				brng,
				map[any]any{},
			)
			if (alLen(ed) == 0) {
				return fn
			} else {
				return xaAirOptRebuildFn(fn, xaAirOptHMergeBlks(blks, 0, nb, ed, nil))
			}
		}
	}
}

// Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`.
func xaAirIpaHrelApplyOne(fn any, knm any, hrel any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((nb == 0) || (!alTruthy(xaAirOptLoopEnabledP(fn)))) {
		return fn
	} else {
		b0 := alVecRef(blks, 0)
		b0n := alStr(xaAirBlkName(b0))
		it := xaAirDbpInstTgtsBlks(blks, 0, nb, map[any]any{})
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b0), "handler")) || alHas(it, b0n)) {
			return fn
		} else {
			prng := alHead(hrel)
			relM := alTail(hrel)
			fpR := xaAirIpaLrStampPs(xaAirFnParams(fn), knm, 0, map[any]any{}, prng, nil, nil)
			bpR := xaAirIpaLrStampPs(xaAirBlkParams(b0), knm, 0, map[any]any{}, prng, nil, nil)
			rseed := xaAirIpaLsubSeedPs(knm, alHead(bpR), 0, alHead(bpR), relM, nil, map[any]any{})
			hasRel := (alLen(rseed) > 0)
			if ((!alTruthy(alTail(fpR))) && (!alTruthy(alTail(bpR))) && (!alTruthy(hasRel))) {
				return fn
			} else {
				nb0 := func() any {
					if alTruthy(alTail(bpR)) {
						return xaAirMkBlk(
							0,
							xaAirBlkName(b0),
							alHead(bpR),
							xaAirBlkInsts(b0),
							xaAirBlkTerm(b0),
							xaAirBlkAttrs(b0),
						)
					} else {
						return b0
					}
				}()
				nblks := func() any { if alTruthy(alTail(bpR)) { return xaAirOptHMergeBlks(blks, 0, nb, alPut(map[any]any{}, 0, nb0), nil) }; return blks }()
				fn1 := func() any {
					if (alTruthy(alTail(fpR)) || alTruthy(alTail(bpR))) {
						return xaAirOptRebuildFn(
							xaAirMkFn(
								xaAirFnName(fn),
								alHead(fpR),
								xaAirFnRets(fn),
								xaAirFnEffects(fn),
								xaAirFnCaps(fn),
								nblks,
								map[any]any{},
								nil,
								map[any]any{},
								xaAirFnAttrs(fn),
							),
							nblks,
						)
					} else {
						return fn
					}
				}()
				fn2 := func() any { if (nb > 1) { return xaAirIpaHrelStampLoops(fn1) }; return fn1 }()
				if alTruthy(hasRel) {
					return xaAirOptLicmFn(xaAirOptLDomPropCoreRel(xaAirOptLSr(fn2), rseed))
				} else if (alTruthy(alTail(fpR)) || alTruthy(alTail(bpR))) {
					return xaAirOptLicmFn(xaAirOptLDomPropCore(xaAirOptLSr(fn2)))
				} else {
					return fn2
				}
			}
		}
	}
}

