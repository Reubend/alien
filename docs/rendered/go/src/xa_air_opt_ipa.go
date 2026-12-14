// [Alien pure view (go) | 228 fns, 0 structs | 0 effectful]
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

// True when `fn` carries the `-O2` `loop-opt` attribute.
func xaAirIpaLoopOptP(fn any) any {
	return xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")
}

// True when any block of `blocks` from `b` carries a `handler` attribute.
func xaAirIpaHasHandlerP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return true
	} else {
		return xaAirIpaHasHandlerP(blocks, alWrap((b + 1)), nb)
	}
}

// True when `fn` is eligible as an IPA callee within `max-insts` total instructions.
func xaAirIpaCalleeOkP(fn any, maxInsts int64) any {
	if ((fn == nil) || alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) {
		return nil
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		return ((nb > 0) &&
			(xaListLen(xaAirBlkParams(alVecRef(blks, 0))) == xaListLen(xaAirFnParams(fn))) &&
			(!(alTruthy(xaAirIpaHasHandlerP(blks, 0, nb)))) &&
			(xaAirOptHInlineCountInstsBlks(blks, 0, nb, 0) <= maxInsts))
	}
}

// True when a `call` instruction has no attributes or facts blocking IPA specialization.
func xaAirIpaCallOkP(ins any, vt any) any {
	attrs := xaAirInstAttrs(ins)
	facts := xaAirInstFacts(ins)
	return ((!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "cap")))) &&
		(!(alTruthy(xaAirVHasAttrP(attrs, "caps")))) &&
		(!(alTruthy(xaAirVHasFactP(facts, "unique")))) &&
		(!(alTruthy(xaAirVHasFactP(facts, "consuming")))) &&
		(!(alTruthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt)))))
}

// Returns the originating source function name of `fn`, preserving any existing `ipa-owner` attribute.
func xaAirIpaOriginName(fn any) any {
	a := xaAirVGetAttr(xaAirFnAttrs(fn), "ipa-owner")
	if (pairp(a) && stringp(alTail(a))) {
		return alTail(a)
	} else {
		return xaAirFnName(fn)
	}
}

// Strips `entry`, `ffi-export`, `ipa-owner`, `raw-mv`, `raw-f64-v2`, `closed-world`, and `sv-nomv` attributes from `attrs`
// for a specialized clone (IPA clones emit plain calls without `(attr abi ...)`).
func xaAirIpaStripCloneAttrs(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if alTruthy(func() any {
		a := alHead(attrs)
		return alOr(
			alEqual(a, "entry"),
			func() any {
				return alOr(
					alEqual(a, "ffi-export"),
					func() any {
						return alOr(
							alEqual(a, "sv-nomv"),
							func() any {
								return alOr(
									alEqual(a, "sv-nomv-a64"),
									func() any {
										return alOr(
											alEqual(a, "raw-mv"),
											func() any {
												return alOr(
													alEqual(a, "raw-f64-v2"),
													func() any {
														return alOr(
															alEqual(a, "closed-world"),
															func() any {
																return alOr(
																	alAnd(
																		symbolp(a),
																		func() any {
																			return func() any {
																				s := alStr(a)
																				return (alEqual(s, "raw-mv") ||
																					alEqual(s, "raw-f64-v2") ||
																					alEqual(s, "closed-world") ||
																					alEqual(s, "sv-nomv") ||
																					alEqual(s, "sv-nomv-a64"))
																			}()
																		},
																	),
																	func() any {
																		return alAnd(
																			pairp(a),
																			func() any {
																				return func() any {
																					k := alStr(alHead(a))
																					return (alEqual(k, "entry") ||
																						alEqual(k, "ffi-export") ||
																						alEqual(k, "ipa-owner") ||
																						alEqual(k, "sv-nomv") ||
																						alEqual(k, "sv-nomv-a64") ||
																						alEqual(k, "raw-mv") ||
																						alEqual(k, "raw-f64-v2") ||
																						alEqual(k, "closed-world"))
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
	}()) {
		return xaAirIpaStripCloneAttrs(alTail(attrs), acc)
	} else {
		return xaAirIpaStripCloneAttrs(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Attributes of a W13-C twin of a function with attributes `attrs`: the clone strip, but keeping the W13-B convention
// flags (`raw-mv`, `raw-f64-v2`, `closed-world`), since a twin has the same parameters and reps and its redirected call
// sites keep their `(attr abi ...)` clause.
func xaAirIpaTwinAttrs(attrs any) any {
	a0 := xaAirIpaStripCloneAttrs(attrs, nil)
	a1 := func() any { if alTruthy(xaAirVHasAttrP(attrs, "closed-world")) { return alCons("closed-world", a0) }; return a0 }()
	a2 := func() any { if alTruthy(xaAirVHasAttrP(attrs, "raw-mv")) { return alCons("raw-mv", a1) }; return a1 }()
	if alTruthy(xaAirVHasAttrP(attrs, "raw-f64-v2")) {
		return alCons("raw-f64-v2", a2)
	} else {
		return a2
	}
}

// Builds clone function attributes from `attrs`, `caller-attrs`, and originating source name `own`:
// strips `entry`/`ffi-export`, copies `loop-opt`/`no-loop-vec`/`acr-preempt` from `caller-attrs`, and attaches `ipa-owner`.
func xaAirIpaCloneAttrs(attrs any, callerAttrs any, own any) any {
	base := xaAirIpaStripCloneAttrs(attrs, nil)
	a1 := func() any { if alTruthy(xaAirOptLicmTagP(base, "loop-opt")) { return base }; return alCons("loop-opt", base) }()
	a2 := func() any {
		if (alTruthy(xaAirOptLicmTagP(callerAttrs, "no-loop-vec")) &&
			(!(alTruthy(xaAirOptLicmTagP(a1, "no-loop-vec"))))) {
			return alCons("no-loop-vec", a1)
		} else {
			return a1
		}
	}()
	a3 := func() any {
		if (alTruthy(xaAirOptLicmTagP(callerAttrs, "acr-preempt")) &&
			(!(alTruthy(xaAirOptLicmTagP(a2, "acr-preempt"))))) {
			return alCons("acr-preempt", a2)
		} else {
			return a2
		}
	}()
	return alCons([]any{alSym("ipa-owner"), own}, a3)
}

// Drops any `(bmask ...)` attribute from `attrs` (argument positions change when HOF calls are specialized).
func xaAirIpaDropBmask(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), "bmask")) {
		return xaAirIpaDropBmask(alTail(attrs), acc)
	} else {
		return xaAirIpaDropBmask(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Allocates a fresh ASCII-safe module-private function name `__ipa_<pfx>_<id>` not in `fm`.
func xaAirIpaFreshName(pfx any, id int64, fm any) any {
	cand := alCat("__ipa_", alCat(pfx, alCat("_", alStr(id))))
	if alHas(fm, cand) {
		return xaAirIpaFreshName(pfx, alWrap((id + 1)), fm)
	} else {
		return alCons(cand, alWrap((id + 1)))
	}
}

// True when every operand of `ops` has type `val` in `vt` and carries neither `unique` nor `consuming`.
func xaAirIpaValCapsOkP(ops any, vt any) any {
	if (ops == nil) {
		return true
	} else if (!(alEq(xaAirVOpTag(alHead(ops)), alSym("var")))) {
		return nil
	} else {
		nm := xaAirVOpArg1(alHead(ops))
		ty := xaAirVOpType(alHead(ops), vt)
		fs := xaAirVValFacts(nm, vt)
		if ((!(ty == nil)) &&
			alEqual(alStr(ty), "val") &&
			(!(alTruthy(xaAirVHasFactP(fs, "unique")))) &&
			(!(alTruthy(xaAirVHasFactP(fs, "consuming"))))) {
			return xaAirIpaValCapsOkP(alTail(ops), vt)
		} else {
			return nil
		}
	}
}

// True when every operand of `ops` has type `val` in `vt`.
func xaAirIpaOpsAllValP(ops any, vt any) any {
	if (ops == nil) {
		return true
	} else {
		ty := xaAirVOpType(alHead(ops), vt)
		if ((!(ty == nil)) && alEqual(alStr(ty), "val")) {
			return xaAirIpaOpsAllValP(alTail(ops), vt)
		} else {
			return nil
		}
	}
}

// True when any operand of `ops` references a variable in `vset` (recursing into blk-ref/sw-arm).
func xaAirIpaOpsRefP(ops any, vset any) any {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("var")) {
			if alHas(vset, nth(1, op)) {
				return true
			} else {
				return xaAirIpaOpsRefP(alTail(ops), vset)
			}
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirIpaOpsRefP(xaAppendFast(nth(2, op), alTail(ops)), vset)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirIpaOpsRefP(alCons(nth(2, op), alTail(ops)), vset)
		} else {
			return xaAirIpaOpsRefP(alTail(ops), vset)
		}
	}
}

// True when any operand of `ops` except index `skip` references a variable in `vset`.
func xaAirIpaOpsRefExceptP(ops any, i int64, skip int64, vset any) any {
	if (ops == nil) {
		return nil
	} else if (i == skip) {
		return xaAirIpaOpsRefExceptP(alTail(ops), alWrap((i + 1)), skip, vset)
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alHas(vset, xaAirVOpArg1(alHead(ops)))) {
		return true
	} else {
		return xaAirIpaOpsRefExceptP(alTail(ops), alWrap((i + 1)), skip, vset)
	}
}

// Builds a list of `n` copies of `v`.
func xaAirIpaRepeat(n int64, v any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAirIpaRepeat(alWrap((n - 1)), v, alCons(v, acc))
	}
}

// Gets the integer count for `k` in map `m`, defaulting to 0.
func xaAirIpaGetCnt(m any, k any) any {
	v := alGet(m, k)
	if (v == nil) {
		return 0
	} else {
		return v
	}
}

// Resolves `opnd` to a known local `h.clo.new` closure `(lam-name lam-fn caps k)` in `caller`, or nil.
func xaAirIpaCloOrigin(opnd any, caller any, fm any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		vt := xaAirFnValtbl(caller)
		ve := alGet(vt, xaAirVOpArg1(opnd))
		if ((ve == nil) || (!(alEqual(nth(5, ve), "h.clo.new")))) {
			return nil
		} else {
			ins := alVecRef(xaAirBlkInsts(alVecRef(xaAirFnBlocks(caller), nth(3, ve))), nth(4, ve))
			args := xaAirInstArgs(ins)
			lname := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
			lfn := func() any { if (lname == nil) { return nil }; return alGet(fm, lname) }()
			caps := func() any { if pairp(args) { return alTail(args) }; return nil }()
			nc := xaListLen(caps)
			if ((lfn == nil) ||
				(nc > 4) ||
				(!alTruthy(xaAirSroaLamOkP(lfn))) ||
				(!(alTruthy(xaAirIpaValCapsOkP(caps, vt))))) {
				return nil
			} else {
				lblks := xaAirFnBlocks(lfn)
				lnb := alLen(lblks)
				ok := func() any { if (nc == 0) { return (alLen(xaAirSroaSelfScan(lblks, 0, lnb, map[any]any{})) == 0) }; return (!(alTruthy(xaAirOptHInlineEntryHasPredP(lblks, 0, lnb, xaAirFnBlkidx(lfn))))) }()
				if alTruthy(ok) {
					return []any{lname, lfn, caps, nc}
				} else {
					return nil
				}
			}
		}
	}
}

// Records incoming block-reference argument lists for each target block name into `inc`.
func xaAirIpaAddIncOps(ops any, inc any) any {
	if (ops == nil) {
		return inc
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("blk-ref")) {
			bn := nth(1, op)
			return xaAirIpaAddIncOps(alTail(ops), alPut(inc, bn, alCons(nth(2, op), alGet(inc, bn))))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirIpaAddIncOps(alCons(nth(2, op), alTail(ops)), inc)
		} else {
			return xaAirIpaAddIncOps(alTail(ops), inc)
		}
	}
}

// Collects all incoming edge argument lists per block name across `blocks`.
func xaAirIpaCollectInc(blocks any, b int64, nb int64, inc any) any {
	if (b >= nb) {
		return inc
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirIpaCollectInc(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return inc }; return xaAirIpaAddIncOps(xaAirTermArgs(term), inc) }(),
		)
	}
}

// True when every incoming edge list in `edges` passes a variable in `aset` at index `pos`.
func xaAirIpaEdgesAllInP(edges any, pos int64, aset any) any {
	if (edges == nil) {
		return true
	} else {
		a := nth(pos, alHead(edges))
		if ((!(a == nil)) && alEq(xaAirVOpTag(a), alSym("var")) && alHas(aset, xaAirVOpArg1(a))) {
			return xaAirIpaEdgesAllInP(alTail(edges), pos, aset)
		} else {
			return nil
		}
	}
}

// Seeds candidate alias set with `root` and every non-entry block parameter of type `val`.
func xaAirIpaSeedBp(params any, j int64, bname any, pinfo any, aset any) any {
	if (params == nil) {
		return alCons(pinfo, aset)
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		if alEqual(ty, "val") {
			return xaAirIpaSeedBp(
				alTail(params),
				alWrap((j + 1)),
				bname,
				alPut(pinfo, nm, alCons(bname, j)),
				alPut(aset, nm, true),
			)
		} else {
			return xaAirIpaSeedBp(alTail(params), alWrap((j + 1)), bname, pinfo, aset)
		}
	}
}

// Seeds candidate alias block parameters across blocks `1..nb-1`.
func xaAirIpaSeedBlks(blocks any, b int64, nb int64, pinfo any, aset any) any {
	if (b >= nb) {
		return alCons(pinfo, aset)
	} else {
		blk := alVecRef(blocks, b)
		r := xaAirIpaSeedBp(xaAirBlkParams(blk), 0, xaAirBlkName(blk), pinfo, aset)
		return xaAirIpaSeedBlks(blocks, alWrap((b + 1)), nb, alHead(r), alTail(r))
	}
}

// Prunes one round of candidate block parameters whose incoming edges are not all in `aset`.
func xaAirIpaPruneBp(ks any, pinfo any, inc any, aset any, chg any) any {
	if (ks == nil) {
		return alCons(aset, chg)
	} else {
		nm := alHead(ks)
		pj := alGet(pinfo, nm)
		edges := alGet(inc, alHead(pj))
		ok := alAnd(pairp(edges), func() any { return xaAirIpaEdgesAllInP(edges, alTail(pj), aset) })
		if alTruthy(ok) {
			return xaAirIpaPruneBp(alTail(ks), pinfo, inc, aset, chg)
		} else {
			return xaAirIpaPruneBp(alTail(ks), pinfo, inc, alDel(aset, nm), true)
		}
	}
}

// Greatest-fixed-point computation of block-parameter aliases of entry parameter `root`.
func xaAirIpaAliasGfp(pinfo any, inc any, aset any, fuel int64) any {
	if (fuel <= 0) {
		return aset
	} else {
		r := xaAirIpaPruneBp(mapKeys(pinfo), pinfo, inc, aset, nil)
		if alTruthy(alTail(r)) {
			return xaAirIpaAliasGfp(pinfo, inc, alHead(r), alWrap((fuel - 1)))
		} else {
			return alHead(r)
		}
	}
}

// Computes the alias set of entry parameter `idx` in `hof`, or nil if entry back-edges break it.
func xaAirIpaHofAliases(hof any, idx int64) any {
	blocks := xaAirFnBlocks(hof)
	nb := alLen(blocks)
	e := alVecRef(blocks, 0)
	p := nth(idx, xaAirBlkParams(e))
	if ((p == nil) || (!(alEqual(alStr(xaAirVParamType(p)), "val")))) {
		return nil
	} else {
		root := xaAirVParamName(p)
		inc := xaAirIpaCollectInc(blocks, 0, nb, map[any]any{})
		sd := xaAirIpaSeedBlks(blocks, 1, nb, map[any]any{}, alPut(map[any]any{}, root, true))
		aset := xaAirIpaAliasGfp(alHead(sd), inc, alTail(sd), alWrap((alLen(alHead(sd)) + 2)))
		eEdges := alGet(inc, xaAirBlkName(e))
		if ((eEdges == nil) || alTruthy(xaAirIpaEdgesAllInP(eEdges, idx, aset))) {
			return aset
		} else {
			return nil
		}
	}
}

// Classifies one instruction's uses of `aset` inside `hof`; returns updated `sites` or nil on escape.
func xaAirIpaHofClsInst(ins any, key any, hofName any, hofParams any, hofRets any, idx int64, larity int64, vt any, aset any, sites any) any {
	args := xaAirInstArgs(ins)
	if (!(alTruthy(xaAirIpaOpsRefP(args, aset)))) {
		return sites
	} else {
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		if (alEqual(op, "call.clo") &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alHas(aset, xaAirVOpArg1(alHead(args))) &&
			(!(alTruthy(xaAirIpaOpsRefP(alTail(args), aset)))) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), "val") &&
			alTruthy(xaAirSroaCloAttrsOk(xaAirInstAttrs(ins))) &&
			(xaListLen(alTail(args)) == larity) &&
			alTruthy(xaAirIpaOpsAllValP(alTail(args), vt))) {
			return alPut(sites, key, alSym("clo"))
		} else if (alEqual(op, "call.rt") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEqual(xaAirVCalleeName(args), "rt_b_funcall") &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alHas(aset, xaAirVOpArg1(nth(1, args))) &&
			(!(alTruthy(xaAirIpaOpsRefP(alTail(alTail(args)), aset)))) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(dsts))), "val") &&
			alTruthy(xaAirSroaCloAttrsOk(xaAirInstAttrs(ins))) &&
			(xaListLen(alTail(alTail(args))) == larity) &&
			alTruthy(xaAirIpaOpsAllValP(alTail(alTail(args)), vt))) {
			return alPut(sites, key, alSym("fc"))
		} else if (alEqual(op, "call") &&
			pairp(args) &&
			alEqual(xaAirVCalleeName(args), hofName) &&
			alTruthy(xaAirIpaCallOkP(ins, vt)) &&
			alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), hofParams, vt)) &&
			alTruthy(xaAirOptHInlineDstsMatchP(dsts, hofRets)) &&
			alTruthy(func() any {
				a := nth(idx, alTail(args))
				return ((!(a == nil)) && alEq(xaAirVOpTag(a), alSym("var")) && alHas(aset, xaAirVOpArg1(a)))
			}()) &&
			(!(alTruthy(xaAirIpaOpsRefExceptP(alTail(args), 0, idx, aset))))) {
			return alPut(sites, key, alSym("self"))
		} else {
			return nil
		}
	}
}

// Classifies all instructions of block `b` inside `hof`.
func xaAirIpaHofClsInsts(insts any, i int64, n int64, b int64, hofName any, hofParams any, hofRets any, idx int64, larity int64, vt any, aset any, sites any) any {
	if (sites == nil) {
		return nil
	} else if (i >= n) {
		return sites
	} else {
		ns := xaAirIpaHofClsInst(
			alVecRef(insts, i),
			xaAirSroaKey(b, i),
			hofName,
			hofParams,
			hofRets,
			idx,
			larity,
			vt,
			aset,
			sites,
		)
		return xaAirIpaHofClsInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			hofName,
			hofParams,
			hofRets,
			idx,
			larity,
			vt,
			aset,
			ns,
		)
	}
}

// Checks that every edge argument in `bargs` that belongs to `aset` lands on a target param in `aset`.
func xaAirIpaHofEdgeOkP(bargs any, tparams any, aset any) any {
	if ((bargs == nil) && (tparams == nil)) {
		return true
	} else if ((bargs == nil) || (tparams == nil)) {
		return nil
	} else {
		a := alHead(bargs)
		tp := alHead(tparams)
		if (alEq(xaAirVOpTag(a), alSym("var")) &&
			alHas(aset, xaAirVOpArg1(a)) &&
			(!(alHas(aset, xaAirVParamName(tp))))) {
			return nil
		} else {
			return xaAirIpaHofEdgeOkP(alTail(bargs), alTail(tparams), aset)
		}
	}
}

// Checks all `blk-ref` targets of a jump/br/switch terminator for `aset` escapes.
func xaAirIpaHofBranchOkP(ops any, blocks any, blkidx any, aset any) any {
	if (ops == nil) {
		return true
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("var")) {
			if alHas(aset, nth(1, op)) {
				return nil
			} else {
				return xaAirIpaHofBranchOkP(alTail(ops), blocks, blkidx, aset)
			}
		} else if alEq(tag, alSym("blk-ref")) {
			bi := alGet(blkidx, nth(1, op))
			if ((bi == nil) ||
				(!(alTruthy(xaAirIpaHofEdgeOkP(nth(2, op), xaAirBlkParams(alVecRef(blocks, bi)), aset))))) {
				return nil
			} else {
				return xaAirIpaHofBranchOkP(alTail(ops), blocks, blkidx, aset)
			}
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirIpaHofBranchOkP(alCons(nth(2, op), alTail(ops)), blocks, blkidx, aset)
		} else {
			return xaAirIpaHofBranchOkP(alTail(ops), blocks, blkidx, aset)
		}
	}
}

// Classifies one block's terminator for `aset`; returns updated `tsites` or nil on escape.
func xaAirIpaHofClsTerm(term any, b int64, blocks any, blkidx any, hofName any, hofParams any, hofRets any, idx int64, larity int64, vt any, aset any, tsites any) any {
	if (term == nil) {
		return tsites
	} else {
		args := xaAirTermArgs(term)
		if (!(alTruthy(xaAirIpaOpsRefP(args, aset)))) {
			return tsites
		} else {
			op := alStr(xaAirTermOp(term))
			if (alEqual(op, "jump") || alEqual(op, "br") || alEqual(op, "switch")) {
				if alTruthy(xaAirIpaHofBranchOkP(args, blocks, blkidx, aset)) {
					return tsites
				} else {
					return nil
				}
			} else if (alEqual(op, "tailcall.clo") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(aset, xaAirVOpArg1(alHead(args))) &&
				(!(alTruthy(xaAirIpaOpsRefP(alTail(args), aset)))) &&
				alEqual(hofRets, []any{"val"}) &&
				alTruthy(xaAirSroaCloAttrsOk(xaAirTermAttrs(term))) &&
				(xaListLen(alTail(args)) == larity) &&
				alTruthy(xaAirIpaOpsAllValP(alTail(args), vt))) {
				return alPut(tsites, b, alSym("tail-clo"))
			} else if (alEqual(op, "tailcall") &&
				pairp(args) &&
				alEqual(xaAirVCalleeName(args), hofName) &&
				(xaAirTermAttrs(term) == nil) &&
				alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), hofParams, vt)) &&
				alTruthy(func() any {
					a := nth(idx, alTail(args))
					return ((!(a == nil)) && alEq(xaAirVOpTag(a), alSym("var")) && alHas(aset, xaAirVOpArg1(a)))
				}()) &&
				(!(alTruthy(xaAirIpaOpsRefExceptP(alTail(args), 0, idx, aset))))) {
				return alPut(tsites, b, alSym("tail-self"))
			} else {
				return nil
			}
		}
	}
}

// True when `sites` or `tsites` contains at least one actual closure invocation (`clo`/`fc`/`tail-clo`).
func xaAirIpaHasInvokeP(ks any, m any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		v := alGet(m, alHead(ks))
		return (alEq(v, alSym("clo")) || alEq(v, alSym("fc")) || alEq(v, alSym("tail-clo")))
	}()) {
		return true
	} else {
		return xaAirIpaHasInvokeP(alTail(ks), m)
	}
}

// Walks all blocks of `hof` classifying uses of `aset`; returns `(aset sites tsites)` or nil.
func xaAirIpaHofScanBlks(blocks any, b int64, nb int64, blkidx any, hofName any, hofParams any, hofRets any, idx int64, larity int64, vt any, aset any, sites any, tsites any) any {
	if (b >= nb) {
		if (alTruthy(xaAirIpaHasInvokeP(mapKeys(sites), sites)) ||
			alTruthy(xaAirIpaHasInvokeP(mapKeys(tsites), tsites))) {
			return []any{aset, sites, tsites}
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		s1 := xaAirIpaHofClsInsts(
			insts,
			0,
			alLen(insts),
			b,
			hofName,
			hofParams,
			hofRets,
			idx,
			larity,
			vt,
			aset,
			sites,
		)
		if (s1 == nil) {
			return nil
		} else {
			t1 := xaAirIpaHofClsTerm(
				xaAirBlkTerm(blk),
				b,
				blocks,
				blkidx,
				hofName,
				hofParams,
				hofRets,
				idx,
				larity,
				vt,
				aset,
				tsites,
			)
			if (t1 == nil) {
				return nil
			} else {
				return xaAirIpaHofScanBlks(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					hofName,
					hofParams,
					hofRets,
					idx,
					larity,
					vt,
					aset,
					s1,
					t1,
				)
			}
		}
	}
}

// Analyzes whether `hof` can be specialized for parameter `idx` with a lambda of arity `larity`.
func xaAirIpaHofAnalyze(hof any, idx int64, larity int64) any {
	aset := xaAirIpaHofAliases(hof, idx)
	if (aset == nil) {
		return nil
	} else {
		blocks := xaAirFnBlocks(hof)
		return xaAirIpaHofScanBlks(
			blocks,
			0,
			alLen(blocks),
			xaAirFnBlkidx(hof),
			xaAirFnName(hof),
			xaAirFnParams(hof),
			xaAirFnRets(hof),
			idx,
			larity,
			xaAirFnValtbl(hof),
			aset,
			map[any]any{},
			map[any]any{},
		)
	}
}

// Drops parameters whose names belong to `aset` from `params`.
func xaAirIpaDropAliasParams(params any, aset any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xaAirIpaDropAliasParams(
			alTail(params),
			aset,
			func() any { if alHas(aset, xaAirVParamName(p)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Drops edge arguments corresponding to target block parameters in `aset`.
func xaAirIpaDropAliasArgs(bargs any, tparams any, aset any, acc any) any {
	if ((bargs == nil) || (tparams == nil)) {
		return reverse(acc)
	} else {
		return xaAirIpaDropAliasArgs(
			alTail(bargs),
			alTail(tparams),
			aset,
			func() any { if alHas(aset, xaAirVParamName(alHead(tparams))) { return acc }; return alCons(alHead(bargs), acc) }(),
		)
	}
}

// Rewrites one `blk-ref` operand for a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
func xaAirIpaHofRwBlkRef(op any, blocks any, blkidx any, entryName any, capVars any, aset any) any {
	bn := nth(1, op)
	bi := alGet(blkidx, bn)
	tparams := xaAirBlkParams(alVecRef(blocks, bi))
	kept := xaAirIpaDropAliasArgs(nth(2, op), tparams, aset, nil)
	nargs := func() any { if alEqual(bn, entryName) { return xaAppendFast(capVars, kept) }; return kept }()
	return []any{alSym("blk-ref"), bn, nargs}
}

// Rewrites `blk-ref` / `sw-arm` operands in a cloned HOF terminator: drops alias args and prepends `cap-vars` on entry edges.
func xaAirIpaHofRwTermOps(ops any, blocks any, blkidx any, entryName any, capVars any, aset any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("blk-ref")) {
			return xaAirIpaHofRwTermOps(
				alTail(ops),
				blocks,
				blkidx,
				entryName,
				capVars,
				aset,
				alCons(xaAirIpaHofRwBlkRef(op, blocks, blkidx, entryName, capVars, aset), acc),
			)
		} else if alEq(tag, alSym("sw-arm")) {
			tgt := nth(2, op)
			nr := func() any { if (pairp(tgt) && alEq(alHead(tgt), alSym("blk-ref"))) { return xaAirIpaHofRwBlkRef(tgt, blocks, blkidx, entryName, capVars, aset) }; return tgt }()
			return xaAirIpaHofRwTermOps(
				alTail(ops),
				blocks,
				blkidx,
				entryName,
				capVars,
				aset,
				alCons([]any{alSym("sw-arm"), nth(1, op), nr}, acc),
			)
		} else {
			return xaAirIpaHofRwTermOps(alTail(ops), blocks, blkidx, entryName, capVars, aset, alCons(op, acc))
		}
	}
}

// Rewrites one block's instructions for a specialized HOF clone.
func xaAirIpaHofRwInsts(insts any, i int64, n int64, b int64, sites any, lamTgt any, newName any, capVars any, idx int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		s := alGet(sites, xaAirSroaKey(b, i))
		args := xaAirInstArgs(ins)
		nins := func() any {
			if alEq(s, alSym("clo")) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"call",
					alCons([]any{alSym("imm-sym"), lamTgt}, xaAppendFast(capVars, alTail(args))),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				)
			} else if alEq(s, alSym("fc")) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"call",
					alCons([]any{alSym("imm-sym"), lamTgt}, xaAppendFast(capVars, alTail(alTail(args)))),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					nil,
				)
			} else if alEq(s, alSym("self")) {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					"call",
					alCons([]any{alSym("imm-sym"), newName}, xaAppendFast(capVars, xaAirSroaDropNth(alTail(args), idx, nil))),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirIpaDropBmask(xaAirInstAttrs(ins), nil),
				)
			} else {
				return ins
			}
		}()
		return xaAirIpaHofRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			sites,
			lamTgt,
			newName,
			capVars,
			idx,
			alCons(nins, acc),
		)
	}
}

// Rewrites all blocks of `hof` into its specialized clone body.
func xaAirIpaHofRwBlks(blocks any, b int64, nb int64, blkidx any, entryName any, pre any, capVars any, idx int64, lamTgt any, newName any, aset any, sites any, tsites any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ninsts := xaAirIpaHofRwInsts(insts, 0, alLen(insts), b, sites, lamTgt, newName, capVars, idx, nil)
		bparams0 := xaAirIpaDropAliasParams(xaAirBlkParams(blk), aset, nil)
		nbparams := func() any { if (b == 0) { return xaAppendFast(pre, bparams0) }; return bparams0 }()
		t0 := xaAirBlkTerm(blk)
		ts := alGet(tsites, b)
		nterm := func() any {
			if alEq(ts, alSym("tail-clo")) {
				return xaAirMkTerm(
					"tailcall",
					alCons([]any{alSym("imm-sym"), lamTgt}, xaAppendFast(capVars, alTail(xaAirTermArgs(t0)))),
					xaAirTermSrc(t0),
					nil,
				)
			} else if alEq(ts, alSym("tail-self")) {
				return xaAirMkTerm(
					"tailcall",
					alCons([]any{alSym("imm-sym"), newName}, xaAppendFast(capVars, xaAirSroaDropNth(alTail(xaAirTermArgs(t0)), idx, nil))),
					xaAirTermSrc(t0),
					nil,
				)
			} else if (t0 == nil) {
				return t0
			} else {
				return xaAirMkTerm(
					xaAirTermOp(t0),
					xaAirIpaHofRwTermOps(xaAirTermArgs(t0), blocks, blkidx, entryName, capVars, aset, nil),
					xaAirTermSrc(t0),
					xaAirTermAttrs(t0),
				)
			}
		}()
		return xaAirIpaHofRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			entryName,
			pre,
			capVars,
			idx,
			lamTgt,
			newName,
			aset,
			sites,
			tsites,
			alCons(xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nbparams, ninsts, nterm, xaAirBlkAttrs(blk)), acc),
		)
	}
}

// Clones `hof` specialized for parameter `idx` -> direct calls to `lam-tgt` with `ncaps` leading capture params.
func xaAirIpaHofClone(hof any, idx int64, newName any, lamTgt any, ncaps int64, an any, callerAttrs any) any {
	blocks := xaAirFnBlocks(hof)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(hof)
	entryName := xaAirBlkName(alVecRef(blocks, 0))
	pre := xaAirSroaCapParams(
		ncaps,
		0,
		xaAirSroaDefnames(blocks, 0, nb, map[any]any{}),
		map[any]any{},
		nil,
	)
	capVars := xaAirSroaParamVars(pre, nil)
	nblks := xaAirIpaHofRwBlks(
		blocks,
		0,
		nb,
		blkidx,
		entryName,
		pre,
		capVars,
		idx,
		lamTgt,
		newName,
		nth(0, an),
		nth(1, an),
		nth(2, an),
		nil,
	)
	nparams := xaAppendFast(pre, xaAirSroaDropNth(xaAirFnParams(hof), idx, nil))
	nattrs := xaAirIpaCloneAttrs(xaAirFnAttrs(hof), callerAttrs, xaAirIpaOriginName(hof))
	return xaAirOptRebuildFn(
		xaAirMkFn(
			newName,
			nparams,
			xaAirFnRets(hof),
			xaAirFnEffects(hof),
			xaAirFnCaps(hof),
			nblks,
			map[any]any{},
			nil,
			map[any]any{},
			nattrs,
		),
		nblks,
	)
}

// Finds the first argument index `idx` of `cargs` backed by a known local closure whose HOF parameter is specializable.
// Returns `(idx lam-name lam-fn caps nc an)` or nil.
func xaAirIpaPickHofArg(cargs any, idx int64, caller any, hof any, fm any) any {
	if (cargs == nil) {
		return nil
	} else {
		orig := xaAirIpaCloOrigin(alHead(cargs), caller, fm)
		if (orig == nil) {
			return xaAirIpaPickHofArg(alTail(cargs), alWrap((idx + 1)), caller, hof, fm)
		} else {
			lfn := nth(1, orig)
			hcaps := func() any {
				c := xaAirFnCaps(hof)
				if numberp(c) {
					return c
				} else {
					return 0
				}
			}()
			lcaps := func() any {
				c := xaAirFnCaps(lfn)
				if numberp(c) {
					return c
				} else {
					return 0
				}
			}()
			an := func() any { if alTruthy(xaAirCapAllowedP(lcaps, hcaps)) { return xaAirIpaHofAnalyze(hof, idx, xaListLen(xaAirFnParams(lfn))) }; return nil }()
			if (!(an == nil)) {
				return []any{idx, nth(0, orig), lfn, nth(2, orig), nth(3, orig), an}
			} else {
				return xaAirIpaPickHofArg(alTail(cargs), alWrap((idx + 1)), caller, hof, fm)
			}
		}
	}
}

// Obtains or builds the unpacked lambda target for `(lam-name lfn nc)` in HOF pass state `st`.
// State `st` is `(fm lam-cache hof-cache per-cnt tot-cnt next-id new-fns)`. Returns `(tgt-name . st2)` or nil.
func xaAirIpaGetLamTgt(lname any, lfn any, nc int64, callerAttrs any, st any) any {
	if (nc == 0) {
		return alCons(lname, st)
	} else {
		lcache := nth(1, st)
		lkey := alCat(lname, alCat(":", alStr(nc)))
		hit := alGet(lcache, lkey)
		if (!(hit == nil)) {
			return alCons(hit, st)
		} else {
			fr := xaAirIpaFreshName("lam", nth(5, st), nth(0, st))
			enm := alHead(fr)
			nid := alTail(fr)
			ef0 := xaAirSroaEnvFn(lfn, nc, enm)
			if (ef0 == nil) {
				return nil
			} else {
				ef := xaAirMkFn(
					xaAirFnName(ef0),
					xaAirFnParams(ef0),
					xaAirFnRets(ef0),
					xaAirFnEffects(ef0),
					xaAirFnCaps(ef0),
					xaAirFnBlocks(ef0),
					xaAirFnValtbl(ef0),
					xaAirFnValord(ef0),
					xaAirFnBlkidx(ef0),
					xaAirIpaCloneAttrs(xaAirFnAttrs(ef0), callerAttrs, xaAirIpaOriginName(lfn)),
				)
				st2 := []any{
					alPut(nth(0, st), enm, ef),
					alPut(lcache, lkey, enm),
					nth(2, st),
					nth(3, st),
					nth(4, st),
					nid,
					alCons(ef, nth(6, st)),
				}
				return alCons(enm, st2)
			}
		}
	}
}

// Obtains or builds the specialized HOF clone for `(hof idx lname lfn nc an)` within clone budgets (<=4/callee, <=24/mod).
// Returns `(spec-name . st2)` or nil. The cache key `<idx>:<nc>:<len hname>:<hname><lname>` is injective (decimal
// integers, length-prefixed `hname`), so no function-name text can make two specializations share one clone.
func xaAirIpaGetHofSpec(hof any, idx int64, lname any, lfn any, nc int64, an any, callerAttrs any, st any) any {
	hname := xaAirFnName(hof)
	hcache := nth(2, st)
	hkey := alCat(alStr(idx), alCat(":", alCat(alStr(nc), alCat(":", alCat(alStr(alLen(hname)), alCat(":", alCat(hname, lname)))))))
	hit := alGet(hcache, hkey)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		pc := xaAirIpaGetCnt(nth(3, st), hname)
		tc := nth(4, st)
		if ((pc >= 4) || (tc >= 24)) {
			return nil
		} else {
			lr := xaAirIpaGetLamTgt(lname, lfn, nc, callerAttrs, st)
			if (lr == nil) {
				return nil
			} else {
				ltgt := alHead(lr)
				st1 := alTail(lr)
				fr := xaAirIpaFreshName("hof", nth(5, st1), nth(0, st1))
				snm := alHead(fr)
				nid := alTail(fr)
				sfn := xaAirIpaHofClone(hof, idx, snm, ltgt, nc, an, callerAttrs)
				st2 := []any{
					alPut(nth(0, st1), snm, sfn),
					nth(1, st1),
					alPut(nth(2, st1), hkey, snm),
					alPut(nth(3, st1), hname, alWrap((pc + 1))),
					alWrap((tc + 1)),
					nid,
					alCons(sfn, nth(6, st1)),
				}
				return alCons(snm, st2)
			}
		}
	}
}

// Attempts to specialize one `call` instruction in `caller`; returns `(new-inst st2 changed)`.
func xaAirIpaHofRwCall(ins any, caller any, callerCaps any, st any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	vt := xaAirFnValtbl(caller)
	if (!(alEqual(op, "call") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alTruthy(xaAirIpaCallOkP(ins, vt)))) {
		return []any{ins, st, nil}
	} else {
		hname := alStr(xaAirVOpArg1(alHead(args)))
		hof := func() any { if alEqual(hname, xaAirFnName(caller)) { return nil }; return alGet(nth(0, st), hname) }()
		if ((hof == nil) ||
			(!(alTruthy(xaAirIpaCalleeOkP(hof, 180)))) ||
			(!(alTruthy(xaAirCapAllowedP(
				func() any {
					c := xaAirFnCaps(hof)
					if numberp(c) {
						return c
					} else {
						return 0
					}
				}(),
				callerCaps,
			)))) ||
			(!(alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(hof), vt)))) ||
			(!(alTruthy(xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(hof)))))) {
			return []any{ins, st, nil}
		} else {
			pick := xaAirIpaPickHofArg(alTail(args), 0, caller, hof, nth(0, st))
			if (pick == nil) {
				return []any{ins, st, nil}
			} else {
				sr := xaAirIpaGetHofSpec(
					hof,
					nth(0, pick),
					nth(1, pick),
					nth(2, pick),
					nth(4, pick),
					nth(5, pick),
					xaAirFnAttrs(caller),
					st,
				)
				if (sr == nil) {
					return []any{ins, st, nil}
				} else {
					snm := alHead(sr)
					nargs := alCons([]any{alSym("imm-sym"), snm}, xaAppendFast(nth(3, pick), xaAirSroaDropNth(alTail(args), nth(0, pick), nil)))
					nins := xaAirMkInst(
						xaAirInstDsts(ins),
						"call",
						nargs,
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirIpaDropBmask(xaAirInstAttrs(ins), nil),
					)
					return []any{nins, alTail(sr), true}
				}
			}
		}
	}
}

// Attempts to specialize one `tailcall` terminator in `caller`; returns `(new-term st2 changed)`.
func xaAirIpaHofRwTail(term any, caller any, callerCaps any, st any) any {
	if ((term == nil) ||
		(!(alEqual(alStr(xaAirTermOp(term)), "tailcall"))) ||
		(!(xaAirTermAttrs(term) == nil))) {
		return []any{term, st, nil}
	} else {
		args := xaAirTermArgs(term)
		vt := xaAirFnValtbl(caller)
		if (!(pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))) {
			return []any{term, st, nil}
		} else {
			hname := alStr(xaAirVOpArg1(alHead(args)))
			hof := func() any { if alEqual(hname, xaAirFnName(caller)) { return nil }; return alGet(nth(0, st), hname) }()
			if ((hof == nil) ||
				(!(alTruthy(xaAirIpaCalleeOkP(hof, 180)))) ||
				(!(alTruthy(xaAirCapAllowedP(
					func() any {
						c := xaAirFnCaps(hof)
						if numberp(c) {
							return c
						} else {
							return 0
						}
					}(),
					callerCaps,
				)))) ||
				(!(alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(hof), vt)))) ||
				(!(alEqual(xaAirFnRets(hof), xaAirFnRets(caller))))) {
				return []any{term, st, nil}
			} else {
				pick := xaAirIpaPickHofArg(alTail(args), 0, caller, hof, nth(0, st))
				if (pick == nil) {
					return []any{term, st, nil}
				} else {
					sr := xaAirIpaGetHofSpec(
						hof,
						nth(0, pick),
						nth(1, pick),
						nth(2, pick),
						nth(4, pick),
						nth(5, pick),
						xaAirFnAttrs(caller),
						st,
					)
					if (sr == nil) {
						return []any{term, st, nil}
					} else {
						snm := alHead(sr)
						nargs := alCons([]any{alSym("imm-sym"), snm}, xaAppendFast(nth(3, pick), xaAirSroaDropNth(alTail(args), nth(0, pick), nil)))
						nterm := xaAirMkTerm("tailcall", nargs, xaAirTermSrc(term), nil)
						return []any{nterm, alTail(sr), true}
					}
				}
			}
		}
	}
}

// Rewrites instructions of one caller block for HOF specialization.
func xaAirIpaHofCallerInsts(insts any, i int64, n int64, caller any, callerCaps any, st any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			st,
			chg,
		}
	} else {
		r := xaAirIpaHofRwCall(alVecRef(insts, i), caller, callerCaps, st)
		return xaAirIpaHofCallerInsts(
			insts,
			alWrap((i + 1)),
			n,
			caller,
			callerCaps,
			nth(1, r),
			alCons(nth(0, r), acc),
			alOr(chg, func() any { return nth(2, r) }),
		)
	}
}

// Rewrites all blocks of `caller` for HOF specialization.
func xaAirIpaHofCallerBlks(blocks any, b int64, nb int64, caller any, callerCaps any, st any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(),
			st,
			chg,
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpaHofCallerInsts(insts, 0, alLen(insts), caller, callerCaps, st, nil, nil)
		tr := xaAirIpaHofRwTail(xaAirBlkTerm(blk), caller, callerCaps, nth(1, ir))
		bchg := alOr(nth(2, ir), func() any { return nth(2, tr) })
		nblk := func() any {
			if alTruthy(bchg) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					nth(0, ir),
					nth(0, tr),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirIpaHofCallerBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			caller,
			callerCaps,
			nth(1, tr),
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// Drops unused `h.clo.new` instructions in one block after HOF specialization.
func xaAirIpaDropDeadCloInsts(insts any, i int64, n int64, uses any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		d0 := xaAirSroaDst1(ins)
		dead := ((!(d0 == nil)) && alEqual(alStr(xaAirInstOp(ins)), "h.clo.new") && (!(alHas(uses, d0))))
		return xaAirIpaDropDeadCloInsts(
			insts,
			alWrap((i + 1)),
			n,
			uses,
			func() any { if alTruthy(dead) { return acc }; return alCons(ins, acc) }(),
			alOr(chg, func() any { return dead }),
		)
	}
}

// Drops unused `h.clo.new` instructions across all blocks of a rewritten caller.
func xaAirIpaDropDeadCloBlks(blocks any, b int64, nb int64, uses any, acc any, chg any) any {
	if (b >= nb) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return blocks
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirIpaDropDeadCloInsts(insts, 0, alLen(insts), uses, nil, nil)
		nblk := func() any {
			if alTruthy(alTail(r)) {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					alHead(r),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			} else {
				return blk
			}
		}()
		return xaAirIpaDropDeadCloBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			uses,
			alCons(nblk, acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// True when `fn` is a synthetic one-shot top-level init function (`__air_top_init` or `__air_top_init_<N>`).
func xaAirIpaTopInitP(fn any) any {
	nm := xaAirFnName(fn)
	n := alLen(nm)
	return alOr(
		alEqual(nm, "__air_top_init"),
		func() any {
			return alAnd((n > 15), func() any { return stringEqAt(nm, 0, "__air_top_init_") })
		},
	)
}

// True when a block of `blocks` from `b` makes a closure (`h.clo.new`): every HOF specialization needs a known local
// closure argument (xa-air-ipa-clo-origin), so a caller without one is skipped before any call site is screened.
func xaAirIpaBlksCloNewP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirIpaInstsCloNewP(insts, 0, alLen(insts))
	}()) {
		return true
	} else {
		return xaAirIpaBlksCloNewP(blocks, alWrap((b + 1)), nb)
	}
}

// True when an instruction of `insts` from `i` is an `h.clo.new`.
func xaAirIpaInstsCloNewP(insts any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "h.clo.new") {
		return true
	} else {
		return xaAirIpaInstsCloNewP(insts, alWrap((i + 1)), n)
	}
}

// Specializes HOF call sites inside one `-O2` (`loop-opt`) caller function, skipping one-shot `__air_top_init`.
func xaAirIpaHofCaller(fn any, st any) any {
	if ((!alTruthy(xaAirIpaLoopOptP(fn))) ||
		alTruthy(xaAirIpaTopInitP(fn)) ||
		(!(alTruthy(xaAirIpaBlksCloNewP(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn))))))) {
		return alCons(fn, st)
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		ccaps := func() any {
			c := xaAirFnCaps(fn)
			if numberp(c) {
				return c
			} else {
				return 0
			}
		}()
		r := xaAirIpaHofCallerBlks(blocks, 0, nb, fn, ccaps, st, nil, nil)
		if (!(alTruthy(nth(2, r)))) {
			return alCons(fn, nth(1, r))
		} else {
			b1 := nth(0, r)
			uses := xaAirOptCountUsesBlks(b1, 0, nb, map[any]any{})
			b2 := xaAirIpaDropDeadCloBlks(b1, 0, nb, uses, nil, nil)
			return alCons(xaAirOptRebuildFn(fn, b2), nth(1, r))
		}
	}
}

// Iterates Pass A across all module functions, returning `(funcs . final-st)`.
func xaAirIpaSpecHofLoop(fs any, orig any, st any, acc any, chg any) any {
	if (fs == nil) {
		if (!alTruthy(chg)) {
			return alCons(orig, st)
		} else {
			return alCons(xaAppendFast(reverse(acc), reverse(nth(6, st))), st)
		}
	} else {
		fn := alHead(fs)
		r := xaAirIpaHofCaller(fn, st)
		nfn := alHead(r)
		return xaAirIpaSpecHofLoop(
			alTail(fs),
			orig,
			alTail(r),
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// Pass A entry point: specializes HOF call sites in `-O2` (`loop-opt`) callers (up to 2 rounds, <= 24 HOF clones total).
func xaAirIpaSpecHof(funcs any, dataKinds any) any {
	if ((!alTruthy(xaAirOptParAnyLoopOptP(funcs))) ||
		(pairp(funcs) &&
			(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(funcs)), "opt-size")) ||
				alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(funcs)), "wasm-compact"))))) {
		return funcs
	} else {
		fm := xaAirSroaFnMap(funcs, map[any]any{})
		st := []any{fm, map[any]any{}, map[any]any{}, map[any]any{}, 0, 0, nil}
		p1 := xaAirIpaSpecHofLoop(funcs, funcs, st, nil, nil)
		r1 := alHead(p1)
		st1 := alTail(p1)
		out := func() any {
			if alEq(r1, funcs) {
				return funcs
			} else {
				fm2 := xaAirSroaFnMap(r1, map[any]any{})
				st2 := []any{fm2, nth(1, st1), nth(2, st1), nth(3, st1), nth(4, st1), nth(5, st1), nil}
				return alHead(xaAirIpaSpecHofLoop(r1, r1, st2, nil, nil))
			}
		}()
		return xaAirIpaMarkSvNomv(out)
	}
}

// The callee map of xa-air-opt-h-inline-build-cands over `new`, given the map `cands` it returned for the same-length,
// same-order `old` list: a pass that keeps a function `eq` keeps its candidacy (callee-ok-p reads only the function and
// `data-kinds`, and no pass changes a signature, so the return map is the same), so only rewritten functions are
// screened again. Returns `cands` itself when no function changed.
func xaAirOptHInlineUpdateCands(old any, new_2 any, dataKinds any, retsMap any, cands any) any {
	if ((old == nil) || (new_2 == nil)) {
		return cands
	} else if alEq(alHead(old), alHead(new_2)) {
		return xaAirOptHInlineUpdateCands(alTail(old), alTail(new_2), dataKinds, retsMap, cands)
	} else {
		fn := alHead(new_2)
		nm := xaAirFnName(fn)
		r := xaAirOptHInlineBuildCandsLoop([]any{fn}, dataKinds, retsMap, map[any]any{})
		nc := func() any {
			if alHas(r, nm) {
				return alPut(cands, nm, alGet(r, nm))
			} else if alHas(cands, nm) {
				return alDel(cands, nm)
			} else {
				return cands
			}
		}()
		return xaAirOptHInlineUpdateCands(alTail(old), alTail(new_2), dataKinds, retsMap, nc)
	}
}

// True when a block of `blocks` from `b` holds a direct `call` to a `cand-map` name other than `self`: the only sites
// xa-air-opt-h-inline-insts can splice, so a caller without one skips the RPO walk and name seeding.
func xaAirOptHInlineHasSiteP(blocks any, b int64, nb int64, candMap any, self any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptHInlineInstsSiteP(insts, 0, alLen(insts), candMap, self)
	}()) {
		return true
	} else {
		return xaAirOptHInlineHasSiteP(blocks, alWrap((b + 1)), nb, candMap, self)
	}
}

// True when an instruction of `insts` from `i` is a direct `call` to a `cand-map` name other than `self`.
func xaAirOptHInlineInstsSiteP(insts any, i int64, n int64, candMap any, self any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		cn := func() any { if alEqual(alStr(xaAirInstOp(ins)), "call") { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
		if (stringp(cn) && alHas(candMap, cn) && (!(alEqual(cn, self)))) {
			return true
		} else {
			return xaAirOptHInlineInstsSiteP(insts, alWrap((i + 1)), n, candMap, self)
		}
	}
}

// Runtime routines that read only the `f64` payload of their `val` arguments, never their identity.
func xaAirSroaBxRtP(rtn any) any {
	return (alEqual(rtn, "rt_b_f64_add") ||
		alEqual(rtn, "rt_b_f64_sub") ||
		alEqual(rtn, "rt_b_f64_mul") ||
		alEqual(rtn, "rt_b_f64_div") ||
		alEqual(rtn, "rt_b_f64_lt") ||
		alEqual(rtn, "rt_b_f64_gt") ||
		alEqual(rtn, "rt_b_f64_eq") ||
		alEqual(rtn, "rt_b_f64_sqrt") ||
		alEqual(rtn, "rt_b_f64_floor") ||
		alEqual(rtn, "rt_b_f64_ceil") ||
		alEqual(rtn, "rt_b_f64_trunc") ||
		alEqual(rtn, "rt_b_f64_to_bits") ||
		alEqual(rtn, "rt_b_f64_to_int") ||
		alEqual(rtn, "rt_b_f64_to_str"))
}

// Identity class of an instruction's variable operands: 'value when each is read only for its numeric value or kind,
// 'alias for `h.check` / `h.refine` (whose result is the operand itself), 'load for an `f64` payload read at tagged
// offset 3, 'lane for a packed f64/f32 setter (its lane value stored raw), or nil when an operand may escape.
func xaAirSroaBxUseClass(opstr any, args any) any {
	if (alEqual(opstr, "h.f64.unbox") ||
		alEqual(opstr, "h.is") ||
		alEqual(opstr, "h.null?") ||
		alEqual(opstr, "h.add") ||
		alEqual(opstr, "h.sub") ||
		alEqual(opstr, "h.mul") ||
		alEqual(opstr, "h.div") ||
		alEqual(opstr, "h.lt") ||
		alEqual(opstr, "h.le") ||
		alEqual(opstr, "h.gt") ||
		alEqual(opstr, "h.ge")) {
		return alSym("value")
	} else if (alEqual(opstr, "call.rt") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alTruthy(xaAirSroaBxRtP(alStr(xaAirVOpArg1(alHead(args)))))) {
		return alSym("value")
	} else if (alEqual(opstr, "call.rt") &&
		(xaListLen(args) == 4) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alTruthy(xaAirOptFsetRtP(alStr(xaAirVOpArg1(alHead(args)))))) {
		return alSym("lane")
	} else if (alEqual(opstr, "h.check") || alEqual(opstr, "h.refine")) {
		return alSym("alias")
	} else if (alEqual(opstr, "l.load") &&
		(xaListLen(args) == 3) &&
		alEqual(xaAirSroaImmType(nth(0, args)), "f64") &&
		alEqual(xaAirSroaImmInt(nth(2, args)), 3)) {
		return alSym("load")
	} else {
		return nil
	}
}

// True when an instruction's single result is a proven `f64`: by its facts, by its defining operation, or as an
// `h.const` of a datum that the module data kinds `dk` (label -> kind, or nil) declare `f64`.
func xaAirSroaBxDefF64P(ins any, opstr any, args any, dk any) any {
	return alOr(
		xaAirOptHFactsSatisfyP(xaAirInstFacts(ins), "f64"),
		func() any {
			return alOr(
				func() any {
					pf := xaAirOptHDefProvenFact(opstr, args)
					return alAnd((!(pf == nil)), func() any { return xaAirOptHFactSatisfyP(pf, "f64") })
				}(),
				func() any {
					return (alEqual(opstr, "h.const") &&
						mapp(dk) &&
						pairp(args) &&
						alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) &&
						alEqual(alGet(dk, alStr(xaAirVOpArg1(alHead(args)))), "f64"))
				},
			)
		},
	)
}

// True for an op that opens or closes a catch or arena region (the pass leaves such functions alone: values live into a
// handler or across an arena exit keep the representation the region lowering expects).
func xaAirSroaBxRegionOpP(opstr any) any {
	return (alEqual(opstr, "h.catch.enter") ||
		alEqual(opstr, "h.catch.exit") ||
		alEqual(opstr, "h.arena.enter") ||
		alEqual(opstr, "h.arena.exit"))
}

// Adds the parameters whose facts prove `f64` to the set `fs`.
func xaAirSroaBxParamF64s(ps any, fs any) any {
	if (ps == nil) {
		return fs
	} else if (pairp(alTail(alHead(ps))) &&
		pairp(alTail(alTail(alHead(ps)))) &&
		alTruthy(xaAirOptHFactsSatisfyP(nth(2, alHead(ps)), "f64"))) {
		return xaAirSroaBxParamF64s(alTail(ps), alPut(fs, nth(0, alHead(ps)), true))
	} else {
		return xaAirSroaBxParamF64s(alTail(ps), fs)
	}
}

// Adds every parameter of `ps` (a non-entry block's: H-to-L keeps an `f64` join or loop parameter unboxed, while a
// boxed function argument is reloaded) to the raw-available set `ra`.
func xaAirSroaBxParamNames(ps any, ra any) any {
	if (ps == nil) {
		return ra
	} else {
		return xaAirSroaBxParamNames(alTail(ps), alPut(ra, nth(0, alHead(ps)), true))
	}
}

// True when an instruction's result is a value whose raw payload H-to-L keeps in a register wherever it is used: an
// `h.const`, an `h.f64.box`, or a proven `f64` result of an `f64` arithmetic or `f64` / `f32` vector read routine
// (the box producers H-to-L may elide).
func xaAirSroaBxRawDefP(opstr any, args any, f64P any) any {
	return alOr(
		alEqual(opstr, "h.const"),
		func() any {
			return alOr(
				alEqual(opstr, "h.f64.box"),
				func() any {
					return alAnd(
						f64P,
						func() any {
							return alAnd(
								alEqual(opstr, "call.rt"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
												func() any {
													return func() any {
														rtn := alStr(xaAirVOpArg1(alHead(args)))
														return alOr(stringEqAt(rtn, 0, "rt_b_f64"), func() any { return stringEqAt(rtn, 0, "rt_b_f32_vec") })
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
}

// Scan over one block's instructions: `h.f64.box` operands `bx` (box -> raw operand), `h.f64.unbox` operands `ub`, alias
// sources `al` (`h.check` / `h.refine` result -> operand), proven `f64` results `fs`, whether a region op occurs, and
// the raw-available results `ra`. Returns `(bx ub al fs region ra)`.
func xaAirSroaBxScanInsts(insts any, i any, n any, dk any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := alVecRef(insts, i)
		d0 := xaAirSroaDst1(ins)
		opstr := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		a0 := func() any { if pairp(args) { return xaAirSroaVname(alHead(args)) }; return nil }()
		a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return xaAirSroaVname(nth(1, args)) }; return nil }()
		one := ((!(a0 == nil)) && (alTail(args) == nil))
		rg := alOr(nth(4, st), func() any { return xaAirSroaBxRegionOpP(opstr) })
		f64P := alAnd((!(d0 == nil)), func() any { return xaAirSroaBxDefF64P(ins, opstr, args, dk) })
		return xaAirSroaBxScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			dk,
			func() any {
				if (d0 == nil) {
					return []any{nth(0, st), nth(1, st), nth(2, st), nth(3, st), rg, nth(5, st)}
				} else {
					return []any{
						func() any { if (alTruthy(one) && alEqual(opstr, "h.f64.box")) { return alPut(nth(0, st), d0, a0) }; return nth(0, st) }(),
						func() any { if (alTruthy(one) && alEqual(opstr, "h.f64.unbox")) { return alPut(nth(1, st), d0, a0) }; return nth(1, st) }(),
						func() any {
							if (alEqual(opstr, "h.refine") && (!(a0 == nil))) {
								return alPut(nth(2, st), d0, a0)
							} else if (alEqual(opstr, "h.check") && (!(a1 == nil))) {
								return alPut(nth(2, st), d0, a1)
							} else {
								return nth(2, st)
							}
						}(),
						func() any { if alTruthy(f64P) { return alPut(nth(3, st), d0, true) }; return nth(3, st) }(),
						rg,
						func() any { if alTruthy(xaAirSroaBxRawDefP(opstr, args, f64P)) { return alPut(nth(5, st), d0, true) }; return nth(5, st) }(),
					}
				}
			}(),
		)
	}
}

// Scan over all blocks (a handler block counts as a region). Returns `(bx ub al fs region bps ra)`, `bps` mapping each
// block name to its parameter list.
func xaAirSroaBxScan(blocks any, b any, nb any, dk any, st any, bps any) any {
	if (b >= nb) {
		return []any{nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), bps, nth(5, st)}
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		insts := xaAirBlkInsts(blk)
		st1 := []any{
			nth(0, st),
			nth(1, st),
			nth(2, st),
			xaAirSroaBxParamF64s(ps, nth(3, st)),
			alOr(nth(4, st), func() any { return xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler") }),
			func() any { if (b == 0) { return nth(5, st) }; return xaAirSroaBxParamNames(ps, nth(5, st)) }(),
		}
		return xaAirSroaBxScan(
			blocks,
			alWrap((b + 1)),
			nb,
			dk,
			xaAirSroaBxScanInsts(insts, 0, alLen(insts), dk, st1),
			alPut(bps, xaAirBlkName(blk), ps),
		)
	}
}

// Marks every variable of `ops` (block-reference arguments included) in the set `bad`.
func xaAirSroaBxBadOps(ops any, bad any) any {
	if (ops == nil) {
		return bad
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("var")) {
			return xaAirSroaBxBadOps(alTail(ops), alPut(bad, nth(1, op), true))
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirSroaBxBadOps(xaAppendFast(nth(2, op), alTail(ops)), bad)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirSroaBxBadOps(alCons(nth(2, op), alTail(ops)), bad)
		} else {
			return xaAirSroaBxBadOps(alTail(ops), bad)
		}
	}
}

// Adds `n` to the dependents of `m` in `deps` (`n` stays value-only only while `m` does).
func xaAirSroaBxDep(deps any, m any, n any) any {
	return alPut(deps, m, alCons(n, alGet(deps, m)))
}

// True when `facts` pin the identity of their value (`unique` or `young`): the verifier requires every edge into such a
// parameter to pass a matching value, so neither the value nor what flows into it may be replaced.
func xaAirSroaBxPinnedP(facts any) any {
	return alOr(xaAirVHasFactP(facts, "unique"), func() any { return xaAirVHasFactP(facts, "young") })
}

// Marks the parameters of `ps` with pinned facts in the set `bad`.
func xaAirSroaBxPinnedParams(ps any, bad any) any {
	if (ps == nil) {
		return bad
	} else if (pairp(alTail(alHead(ps))) &&
		pairp(alTail(alTail(alHead(ps)))) &&
		alTruthy(xaAirSroaBxPinnedP(nth(2, alHead(ps))))) {
		return xaAirSroaBxPinnedParams(alTail(ps), alPut(bad, nth(0, alHead(ps)), true))
	} else {
		return xaAirSroaBxPinnedParams(alTail(ps), bad)
	}
}

// Use scan over one block's instructions. `st` is `(bad . deps)`: `bad` holds the names some use may observe by
// identity (and results with pinned facts), `deps` maps a name to the names that depend on it (alias sources on their
// results).
func xaAirSroaBxUseInsts(insts any, i any, n any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := alVecRef(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		cls := xaAirSroaBxUseClass(opstr, args)
		d0 := xaAirSroaDst1(ins)
		w := func() any {
			if (!(alEq(cls, alSym("alias")))) {
				return nil
			} else if alEqual(opstr, "h.refine") {
				return xaAirSroaVname(alHead(args))
			} else {
				return xaAirSroaVname(nth(1, args))
			}
		}()
		st1 := func() any {
			if (alEq(cls, alSym("value")) || alEq(cls, alSym("load"))) {
				return st
			} else if alEq(cls, alSym("lane")) {
				return alCons(xaAirSroaBxBadOps([]any{nth(1, args), nth(2, args)}, alHead(st)), alTail(st))
			} else if (alEq(cls, alSym("alias")) && (!(d0 == nil)) && (!(w == nil))) {
				return alCons(alHead(st), xaAirSroaBxDep(alTail(st), d0, w))
			} else {
				return alCons(xaAirSroaBxBadOps(args, alHead(st)), alTail(st))
			}
		}()
		return xaAirSroaBxUseInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if ((!(d0 == nil)) && alTruthy(xaAirSroaBxPinnedP(xaAirInstFacts(ins)))) { return alCons(alPut(alHead(st1), d0, true), alTail(st1)) }; return st1 }(),
		)
	}
}

// One edge's arguments against its target's parameters `ps`: a variable argument depends on its parameter, and one
// without a parameter is marked in `bad`.
func xaAirSroaBxUseEdge(args any, ps any, st any) any {
	if (args == nil) {
		return st
	} else {
		an := xaAirSroaVname(alHead(args))
		rest := func() any { if pairp(ps) { return alTail(ps) }; return nil }()
		if (an == nil) {
			return xaAirSroaBxUseEdge(alTail(args), rest, st)
		} else if (!pairp(ps)) {
			return xaAirSroaBxUseEdge(alTail(args), nil, alCons(alPut(alHead(st), an, true), alTail(st)))
		} else {
			return xaAirSroaBxUseEdge(
				alTail(args),
				rest,
				alCons(alHead(st), xaAirSroaBxDep(alTail(st), nth(0, alHead(ps)), an)),
			)
		}
	}
}

// Use scan over a terminator's operands: edge arguments depend on the target parameters (`bps`), every other variable
// operand (a `ret` or tail-call value, a branch condition) is marked in `bad`.
func xaAirSroaBxUseTerm(ops any, bps any, st any) any {
	if (ops == nil) {
		return st
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("var")) {
			return xaAirSroaBxUseTerm(alTail(ops), bps, alCons(alPut(alHead(st), nth(1, op), true), alTail(st)))
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirSroaBxUseTerm(alTail(ops), bps, xaAirSroaBxUseEdge(nth(2, op), alGet(bps, nth(1, op)), st))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirSroaBxUseTerm(alCons(nth(2, op), alTail(ops)), bps, st)
		} else {
			return xaAirSroaBxUseTerm(alTail(ops), bps, st)
		}
	}
}

// Use scan over all blocks (parameters with pinned facts are bad). Returns `(bad . deps)`.
func xaAirSroaBxUses(blocks any, b any, nb any, bps any, st any) any {
	if (b >= nb) {
		return st
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		st0 := alCons(xaAirSroaBxPinnedParams(xaAirBlkParams(blk), alHead(st)), alTail(st))
		st1 := xaAirSroaBxUseInsts(insts, 0, alLen(insts), st0)
		term := xaAirBlkTerm(blk)
		return xaAirSroaBxUses(
			blocks,
			alWrap((b + 1)),
			nb,
			bps,
			func() any { if (term == nil) { return st1 }; return xaAirSroaBxUseTerm(xaAirTermArgs(term), bps, st1) }(),
		)
	}
}

// Closes `bad` under the dependencies: every dependent of a bad name is bad. `work` queues bad names whose dependents
// are still to visit and `ns` holds the dependents of the name being visited. Linear in the dependency edges.
func xaAirSroaBxClose(work any, ns any, bad any, deps any) any {
	if pairp(ns) {
		if alHas(bad, alHead(ns)) {
			return xaAirSroaBxClose(work, alTail(ns), bad, deps)
		} else {
			return xaAirSroaBxClose(alCons(alHead(ns), work), alTail(ns), alPut(bad, alHead(ns), true), deps)
		}
	} else if (work == nil) {
		return bad
	} else {
		return xaAirSroaBxClose(alTail(work), alGet(deps, alHead(work)), bad, deps)
	}
}

// The names among `ks` that `bad` holds (the seeds of the closure).
func xaAirSroaBxSeeds(ks any, bad any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alHas(bad, alHead(ks)) {
		return xaAirSroaBxSeeds(alTail(ks), bad, alCons(alHead(ks), acc))
	} else {
		return xaAirSroaBxSeeds(alTail(ks), bad, acc)
	}
}

// Source of `w` through `h.check` / `h.refine` aliases (bounded walk).
func xaAirSroaBxRoot(w any, al any, fuel int64) any {
	s := alGet(al, w)
	if ((s == nil) || (fuel <= 0)) {
		return w
	} else {
		return xaAirSroaBxRoot(s, al, alWrap((fuel - 1)))
	}
}

// True when `w` (or the source it aliases) is a proven `f64`.
func xaAirSroaBxProvenP(w any, ctx any) any {
	return ((!(w == nil)) &&
		(alHas(nth(3, ctx), w) || alHas(nth(3, ctx), xaAirSroaBxRoot(w, nth(2, ctx), 16))))
}

// True when the source of `w` is raw-available (`ra`, ctx index 6): reading it in any block costs no reload.
func xaAirSroaBxRawP(w any, ctx any) any {
	return ((!(w == nil)) && alHas(nth(6, ctx), xaAirSroaBxRoot(w, nth(2, ctx), 16)))
}

// Forwarding target of an unbox of `b`: `(raw . x)` when `b` resolves through aliases to a box of a raw value `x` that is
// not itself an unbox result, `(op . w)` when that chain of boxes of unboxes ends at a value `w` the unbox can read
// instead, or nil when `b` is no box. `hit` says a box was already passed.
func xaAirSroaBxChase(b any, ctx any, hit any, fuel int64) any {
	x := alGet(nth(0, ctx), xaAirSroaBxRoot(b, nth(2, ctx), 16))
	if (x == nil) {
		if alTruthy(hit) {
			return alCons(alSym("op"), b)
		} else {
			return nil
		}
	} else if ((fuel <= 0) || (!(alHas(nth(1, ctx), x)))) {
		return alCons(alSym("raw"), x)
	} else {
		return xaAirSroaBxChase(alGet(nth(1, ctx), x), ctx, true, alWrap((fuel - 1)))
	}
}

// Plans the unboxes `us`: one whose box chain ends at a raw value is replaced by that value (`subst`), one whose chain
// ends at a raw-available boxed value reads that value instead (`uop`, unbox -> new operand name). Returns
// `(subst . uop)`.
func xaAirSroaBxPlanUb(us any, ctx any, subst any, uop any) any {
	if (us == nil) {
		return alCons(subst, uop)
	} else {
		f := xaAirSroaBxChase(alGet(nth(1, ctx), alHead(us)), ctx, nil, 16)
		return xaAirSroaBxPlanUb(
			alTail(us),
			ctx,
			func() any { if (pairp(f) && alEq(alHead(f), alSym("raw"))) { return alPut(subst, alHead(us), []any{alSym("var"), alTail(f)}) }; return subst }(),
			func() any { if (pairp(f) && alEq(alHead(f), alSym("op")) && alTruthy(xaAirSroaBxRawP(alTail(f), ctx))) { return alPut(uop, alHead(us), alTail(f)) }; return uop }(),
		)
	}
}

// Replaces each value-only box of `bs` that re-boxes the unbox of a proven, raw-available `f64` value by that value.
func xaAirSroaBxPlanBx(bs any, ctx any, bad any, subst any) any {
	if (bs == nil) {
		return subst
	} else {
		w := alGet(nth(1, ctx), alGet(nth(0, ctx), alHead(bs)))
		return xaAirSroaBxPlanBx(
			alTail(bs),
			ctx,
			bad,
			func() any {
				if ((!(w == nil)) &&
					(!(alHas(bad, alHead(bs)))) &&
					alTruthy(xaAirSroaBxProvenP(w, ctx)) &&
					alTruthy(xaAirSroaBxRawP(w, ctx))) {
					return alPut(subst, alHead(bs), []any{alSym("var"), w})
				} else {
					return subst
				}
			}(),
		)
	}
}

// Maps every name of `path` to the operand `op` in `out`.
func xaAirSroaBxFlatPut(path any, op any, out any) any {
	if (path == nil) {
		return out
	} else {
		return xaAirSroaBxFlatPut(alTail(path), op, alPut(out, alHead(path), op))
	}
}

// Follows the substitution chain from name `k` (`path` holds the names walked) to its first operand that is not
// substituted, or to a name `out` already resolved, and maps the whole path there (`fuel` bounds the walk).
func xaAirSroaBxFlatOne(k any, subst any, out any, path any, fuel int64) any {
	op := alGet(subst, k)
	nm := xaAirSroaVname(op)
	if alHas(out, k) {
		return xaAirSroaBxFlatPut(path, alGet(out, k), out)
	} else if ((nm == nil) || (!(alHas(subst, nm))) || (fuel <= 0)) {
		return xaAirSroaBxFlatPut(alCons(k, path), op, out)
	} else {
		return xaAirSroaBxFlatOne(nm, subst, out, alCons(k, path), alWrap((fuel - 1)))
	}
}

// `subst` with every chain resolved to its final operand (SSA keeps the chains acyclic), so each rewrite and use count
// reads one step however long a chain of re-boxes is. Linear in the substituted names.
func xaAirSroaBxFlatten(ks any, subst any, out any) any {
	if (ks == nil) {
		return out
	} else {
		return xaAirSroaBxFlatten(
			alTail(ks),
			subst,
			xaAirSroaBxFlatOne(alHead(ks), subst, out, nil, alLen(subst)),
		)
	}
}

// Collects base variable names of `f64` payload loads (`l.load (type f64) base (i 3)`) in `insts` from `i`.
func xaAirSroaBxLoadsInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		bn := func() any { if alEq(xaAirSroaBxUseClass(alStr(xaAirInstOp(ins)), args), alSym("load")) { return xaAirSroaVname(nth(1, args)) }; return nil }()
		return xaAirSroaBxLoadsInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (bn == nil) { return acc }; return alCons(bn, acc) }(),
		)
	}
}

// Collects base variable names of all `f64` payload loads across `blocks` from `b` to `nb`.
func xaAirSroaBxLoads(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirSroaBxLoads(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirSroaBxLoadsInsts(insts, 0, alLen(insts), acc),
		)
	}
}

// True when verifier kind/tag facts `(kf, tf)` permit an 8-byte `f64` payload load at tagged offset 3 on a `val` base,
// matching `xa-air-v-offset-window` and `xa-air-v-check-const-offset`.
func xaAirSroaBxWinOkP(kf any, tf any) any {
	if (kf == nil) {
		return true
	} else {
		ki := xaAirKindInfo(alTail(kf))
		if (ki == nil) {
			return true
		} else {
			tg := func() any { if (tf == nil) { return nil }; return alTail(tf) }()
			return (((!numberp(tg)) || (tg == nth(1, ki))) &&
				(nth(2, ki) <= 3) &&
				((!(nth(4, ki) == nil)) || (11 <= alWrap((nth(3, ki) + 8)))))
		}
	}
}

// Walks `cur`'s `h.refine` chain under flattened substitution `subst` (up to 64 steps, cycle-guarded), matching
// `xa-air-v-chain-get-fact-loop` for both `"kind"` (`kf`) and `"tag"` (`tf`), and recording every substituted box name
// crossed in `crossed` (deepest first). Returns `(kf tf crossed)`.
func xaAirSroaBxWalk(cur any, vt any, blocks any, subst any, kf any, tf any, crossed any, vis any, steps any) any {
	if ((cur == nil) || (steps >= 64) || alTruthy(xaSbHasP(cur, vis))) {
		return []any{kf, tf, crossed}
	} else {
		vf := xaAirVValFacts(cur, vt)
		kf1 := func() any { if (kf == nil) { return xaAirVGetFact(vf, "kind") }; return kf }()
		tf1 := func() any { if (tf == nil) { return xaAirVGetFact(vf, "tag") }; return tf }()
		if ((!(kf1 == nil)) && (!(tf1 == nil))) {
			return []any{kf1, tf1, crossed}
		} else {
			ri := xaAirVRefineInfo(cur, vt, blocks)
			if (ri == nil) {
				ve := func() any { if (kf1 == nil) { return xaAirVValEntry(cur, vt) }; return nil }()
				return []any{
					func() any { if ((!(ve == nil)) && alEqual(alStr(nth(5, ve)), "h.f64.box")) { return alCons(true, "f64") }; return kf1 }(),
					tf1,
					crossed,
				}
			} else {
				rf := alTail(ri)
				rfs := func() any { if (rf == nil) { return nil }; return []any{rf} }()
				kf2 := func() any { if ((kf1 == nil) && (!(rfs == nil))) { return xaAirVGetFact(rfs, "kind") }; return kf1 }()
				tf2 := func() any { if ((tf1 == nil) && (!(rfs == nil))) { return xaAirVGetFact(rfs, "tag") }; return tf1 }()
				if ((!(kf2 == nil)) && (!(tf2 == nil))) {
					return []any{kf2, tf2, crossed}
				} else {
					p := alHead(ri)
					hit := ((!(p == nil)) && alHas(subst, p))
					nxt := func() any { if alTruthy(hit) { return xaAirSroaVname(alGet(subst, p)) }; return p }()
					cr1 := func() any { if alTruthy(hit) { return alCons(p, crossed) }; return crossed }()
					return xaAirSroaBxWalk(
						nxt,
						vt,
						blocks,
						subst,
						kf2,
						tf2,
						cr1,
						xaSbPut(cur, true, vis),
						alWrap((steps + 1)),
					)
				}
			}
		}
	}
}

// Checks every payload load base in `lds` under flattened `subst`; drops the deepest crossed box from `subst0` for each
// load whose rewritten offset window fails. Returns `(subst0 . changed-p)`.
func xaAirSroaBxCheckLoads(lds any, vt any, blocks any, subst any, subst0 any, chg any) any {
	if (lds == nil) {
		return alCons(subst0, chg)
	} else {
		bn := alHead(lds)
		hit := alHas(subst, bn)
		cur := func() any { if alTruthy(hit) { return xaAirSroaVname(alGet(subst, bn)) }; return bn }()
		cr0 := func() any { if alTruthy(hit) { return []any{bn} }; return nil }()
		res := xaAirSroaBxWalk(cur, vt, blocks, subst, nil, nil, cr0, map[any]any{}, 0)
		cr := nth(2, res)
		if (pairp(cr) && (!(alTruthy(xaAirSroaBxWinOkP(nth(0, res), nth(1, res)))))) {
			return xaAirSroaBxCheckLoads(alTail(lds), vt, blocks, subst, alDel(subst0, alHead(cr)), true)
		} else {
			return xaAirSroaBxCheckLoads(alTail(lds), vt, blocks, subst, subst0, chg)
		}
	}
}

// Iteratively flattens `subst0` and drops any box forwarding whose rewritten payload-load offset window breaks
// `xa-air-v-check-const-offset`, until every payload load verifies or no offending box substitution remains.
func xaAirSroaBxPruneLoop(lds any, vt any, blocks any, subst0 any) any {
	subst := xaAirSroaBxFlatten(mapKeys(subst0), subst0, map[any]any{})
	chk := xaAirSroaBxCheckLoads(lds, vt, blocks, subst, subst0, nil)
	if alTruthy(alTail(chk)) {
		return xaAirSroaBxPruneLoop(lds, vt, blocks, alHead(chk))
	} else {
		return subst
	}
}

// Flattens `subst0` and prunes box forwardings that would violate a payload load's verifier offset window (including
// through `h.refine` chains). Functions without `f64` payload loads skip the walk and return the flattened plan directly.
func xaAirSroaBxPruneLoads(blocks any, nb any, vt any, subst0 any) any {
	if ((alLen(subst0) == 0) || (!mapp(vt))) {
		return xaAirSroaBxFlatten(mapKeys(subst0), subst0, map[any]any{})
	} else {
		lds := xaAirSroaBxLoads(blocks, 0, nb, nil)
		if (lds == nil) {
			return xaAirSroaBxFlatten(mapKeys(subst0), subst0, map[any]any{})
		} else {
			return xaAirSroaBxPruneLoop(lds, vt, blocks, subst0)
		}
	}
}

// Remaining use count of `nm` in `cnt` (0 when absent).
func xaAirSroaBxNuse(nm any, cnt any) any {
	c := alGet(cnt, nm)
	if (c == nil) {
		return 0
	} else {
		return c
	}
}

// Adds one use to `cnt` for the substituted name of each variable of `ops` (block-reference arguments included).
func xaAirSroaBxCountOps(ops any, subst any, cnt any) any {
	if (ops == nil) {
		return cnt
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("var")) {
			nm := xaAirSroaVname(xaAirSroaResolve(op, subst, 64))
			return xaAirSroaBxCountOps(
				alTail(ops),
				subst,
				func() any { if (nm == nil) { return cnt }; return alPut(cnt, nm, alWrap((xaAirSroaBxNuse(nm, cnt) + 1))) }(),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirSroaBxCountOps(xaAppendFast(nth(2, op), alTail(ops)), subst, cnt)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirSroaBxCountOps(alCons(nth(2, op), alTail(ops)), subst, cnt)
		} else {
			return xaAirSroaBxCountOps(alTail(ops), subst, cnt)
		}
	}
}

// Operands an instruction reads after the rewrite (before substitution): a re-targeted unbox (`uop`, ctx index 5)
// reads its new operand.
func xaAirSroaBxInstArgs(ins any, d0 any, ctx any) any {
	w := func() any { if (d0 == nil) { return nil }; return alGet(nth(5, ctx), d0) }()
	if (w == nil) {
		return xaAirInstArgs(ins)
	} else {
		return []any{[]any{alSym("var"), w}}
	}
}

// Use counts after substitution over one block's surviving instructions (`dd` holds the deleted results).
func xaAirSroaBxCountInsts(insts any, i any, n any, ctx any, subst any, dd any, cnt any) any {
	if (i >= n) {
		return cnt
	} else {
		ins := alVecRef(insts, i)
		d0 := xaAirSroaDst1(ins)
		return xaAirSroaBxCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			ctx,
			subst,
			dd,
			func() any { if ((!(d0 == nil)) && alHas(dd, d0)) { return cnt }; return xaAirSroaBxCountOps(xaAirSroaBxInstArgs(ins, d0, ctx), subst, cnt) }(),
		)
	}
}

// Use counts after substitution over all blocks, terminators included.
func xaAirSroaBxCount(blocks any, b any, nb any, ctx any, subst any, dd any, cnt any) any {
	if (b >= nb) {
		return cnt
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		c1 := xaAirSroaBxCountInsts(insts, 0, alLen(insts), ctx, subst, dd, cnt)
		term := xaAirBlkTerm(blk)
		return xaAirSroaBxCount(
			blocks,
			alWrap((b + 1)),
			nb,
			ctx,
			subst,
			dd,
			func() any { if (term == nil) { return c1 }; return xaAirSroaBxCountOps(xaAirTermArgs(term), subst, c1) }(),
		)
	}
}

// Substituted operand name of a box or unbox `nm` after the rewrite.
func xaAirSroaBxSrc(nm any, ctx any, subst any) any {
	s := func() any {
		if alHas(nth(0, ctx), nm) {
			return alGet(nth(0, ctx), nm)
		} else if alHas(nth(5, ctx), nm) {
			return alGet(nth(5, ctx), nm)
		} else {
			return alGet(nth(1, ctx), nm)
		}
	}()
	if (s == nil) {
		return nil
	} else {
		return xaAirSroaVname(xaAirSroaResolve([]any{alSym("var"), s}, subst, 64))
	}
}

// True when `nm` is a box, or an unbox of a proven `f64` value (it cannot trap), that is not yet deleted.
func xaAirSroaBxDeletableP(nm any, ctx any, subst any, dd any) any {
	return alAnd(
		(!(nm == nil)),
		func() any {
			return alAnd(
				(!(alHas(dd, nm))),
				func() any {
					return alOr(
						alHas(nth(0, ctx), nm),
						func() any {
							return alAnd(
								alHas(nth(1, ctx), nm),
								func() any {
									return xaAirSroaBxProvenP(xaAirSroaBxSrc(nm, ctx, subst), ctx)
								},
							)
						},
					)
				},
			)
		},
	)
}

// The names among `ks` that are deletable and have no uses left in `cnt`.
func xaAirSroaBxDeadSeeds(ks any, ctx any, subst any, dd any, cnt any, acc any) any {
	if (ks == nil) {
		return acc
	} else if ((xaAirSroaBxNuse(alHead(ks), cnt) == 0) &&
		alTruthy(xaAirSroaBxDeletableP(alHead(ks), ctx, subst, dd))) {
		return xaAirSroaBxDeadSeeds(alTail(ks), ctx, subst, dd, cnt, alCons(alHead(ks), acc))
	} else {
		return xaAirSroaBxDeadSeeds(alTail(ks), ctx, subst, dd, cnt, acc)
	}
}

// Deletes the dead boxes and unboxes queued in `work`, releasing one use of each operand and queueing an operand that
// is left deletable and unused. Returns the deleted set.
func xaAirSroaBxDead(work any, ctx any, subst any, dd any, cnt any) any {
	if (work == nil) {
		return dd
	} else if alHas(dd, alHead(work)) {
		return xaAirSroaBxDead(alTail(work), ctx, subst, dd, cnt)
	} else {
		nm := alHead(work)
		dd1 := alPut(dd, nm, true)
		s := xaAirSroaBxSrc(nm, ctx, subst)
		c1 := func() any { if (s == nil) { return 0 }; return alWrap((xaAirSroaBxNuse(s, cnt) - 1)) }()
		return xaAirSroaBxDead(
			func() any { if ((c1 == 0) && (!(s == nil)) && alTruthy(xaAirSroaBxDeletableP(s, ctx, subst, dd1))) { return alCons(s, alTail(work)) }; return alTail(work) }(),
			ctx,
			subst,
			dd1,
			func() any { if (s == nil) { return cnt }; return alPut(cnt, s, func() any { if (c1 < 0) { return 0 }; return c1 }()) }(),
		)
	}
}

// The deleted set: every substituted name, then the boxes and unboxes left without uses.
func xaAirSroaBxDels(blocks any, nb any, ctx any, subst any) any {
	del0 := xaAirSroaBxFlatPut(mapKeys(subst), true, map[any]any{})
	cnt := xaAirSroaBxCount(blocks, 0, nb, ctx, subst, del0, map[any]any{})
	ks := xaAppendFast(mapKeys(nth(0, ctx)), mapKeys(nth(1, ctx)))
	return xaAirSroaBxDead(xaAirSroaBxDeadSeeds(ks, ctx, subst, del0, cnt, nil), ctx, subst, del0, cnt)
}

// Rewrites one block's instructions: deleted results are dropped, every operand is substituted under the plan `tb`
// (`xa-air-sroa-subst-ops`), and a re-targeted unbox reads its new operand without the `k0` attribute of the old one.
func xaAirSroaBxRwInsts(insts any, i any, n any, ctx any, tb any, dd any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		d0 := xaAirSroaDst1(ins)
		re := ((!(d0 == nil)) && alHas(nth(5, ctx), d0))
		return xaAirSroaBxRwInsts(
			insts,
			alWrap((i + 1)),
			n,
			ctx,
			tb,
			dd,
			func() any {
				if ((!(d0 == nil)) && alHas(dd, d0)) {
					return acc
				} else {
					return alCons(xaAirMkInst(
						xaAirInstDsts(ins),
						xaAirInstOp(ins),
						xaAirSroaSubstOps(xaAirSroaBxInstArgs(ins, d0, ctx), tb, nil),
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						func() any { if alTruthy(re) { return xaAirOptAttrsDel(xaAirInstAttrs(ins), "k0") }; return xaAirInstAttrs(ins) }(),
					), acc)
				}
			}(),
		)
	}
}

// Rewrites every block under the plan `tb`.
func xaAirSroaBxRwBlocks(blocks any, b any, nb any, ctx any, tb any, dd any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		nterm := func() any {
			if (term == nil) {
				return term
			} else {
				return xaAirMkTerm(
					xaAirTermOp(term),
					xaAirSroaSubstOps(xaAirTermArgs(term), tb, nil),
					xaAirTermSrc(term),
					xaAirTermAttrs(term),
				)
			}
		}()
		return xaAirSroaBxRwBlocks(
			blocks,
			alWrap((b + 1)),
			nb,
			ctx,
			tb,
			dd,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirSroaBxRwInsts(insts, 0, alLen(insts), ctx, tb, dd, nil),
				nterm,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Plans and applies the forwarding to a function whose scan `sc` found boxes and no region; `ctx` is
// `(bx ub al fs bps uop ra)`, `fs` also holding each reachable join or loop parameter every reachable edge feeds a
// proven `f64` (xa-air-opt-edge-fed-params). Prunes any box forwarding whose rewritten `f64` payload load (including
// through `h.refine` chains) would break `xa-air-v-check-const-offset`. Returns `fn` itself when nothing changes.
func xaAirSroaBxApply(fn any, blocks any, nb any, sc any) any {
	us := xaAirSroaBxUses(blocks, 0, nb, nth(5, sc), alCons(map[any]any{}, map[any]any{}))
	bad := xaAirSroaBxClose(
		xaAirSroaBxSeeds(mapKeys(alTail(us)), alHead(us), nil),
		nil,
		alHead(us),
		alTail(us),
	)
	fs := xaAirOptEdgeFedParams(blocks, nb, nth(5, sc), nth(3, sc))
	ctx0 := []any{nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), map[any]any{}, nth(6, sc)}
	pu := xaAirSroaBxPlanUb(mapKeys(nth(1, sc)), ctx0, map[any]any{}, map[any]any{})
	ctx := []any{nth(0, sc), nth(1, sc), nth(2, sc), fs, nth(5, sc), alTail(pu), nth(6, sc)}
	subst0 := xaAirSroaBxPlanBx(mapKeys(nth(0, sc)), ctx, bad, alHead(pu))
	subst := xaAirSroaBxPruneLoads(blocks, nb, xaAirFnValtbl(fn), subst0)
	dd := xaAirSroaBxDels(blocks, nb, ctx, subst)
	if ((alLen(dd) == 0) && (alLen(alTail(pu)) == 0)) {
		return fn
	} else {
		return xaAirOptRebuildFn(
			fn,
			xaAirSroaBxRwBlocks(
				blocks,
				0,
				nb,
				ctx,
				[]any{map[any]any{}, subst, map[any]any{}, map[any]any{}, map[any]any{}, nil},
				dd,
				nil,
			),
		)
	}
}

// True when an instruction of `insts` from `i` is an `h.f64.box`.
func xaAirSroaBxHasBoxInsts(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "h.f64.box") {
		return true
	} else {
		return xaAirSroaBxHasBoxInsts(insts, alWrap((i + 1)), n)
	}
}

// True when a block of `blocks` from `b` holds an `h.f64.box` (the allocation-free gate in front of the scan).
func xaAirSroaBxHasBoxP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirSroaBxHasBoxInsts(insts, 0, alLen(insts))
	}()) {
		return true
	} else {
		return xaAirSroaBxHasBoxP(blocks, alWrap((b + 1)), nb)
	}
}

// Raw `f64` operand an instruction triple from `i` boxes with H-to-L's own inline sequence (`l.alloc (i 16) (i 4312)`,
// the payload stored at offset 8, `l.tag` 5, as a raw-struct field read emits it) when the pointer has no other use,
// or nil.
func xaAirSroaBxRawBoxOp(insts any, i int64, n int64, uses any) any {
	if (alWrap((i + 2)) >= n) {
		return nil
	} else {
		a := alVecRef(insts, i)
		s := alVecRef(insts, alWrap((i + 1)))
		t2 := alVecRef(insts, alWrap((i + 2)))
		aa := xaAirInstArgs(a)
		sa := xaAirInstArgs(s)
		ta := xaAirInstArgs(t2)
		p := xaAirSroaDst1(a)
		if ((!(p == nil)) &&
			alEqual(alStr(xaAirInstOp(a)), "l.alloc") &&
			alEqual(xaAirSroaImmInt(nth(0, aa)), 16) &&
			alEqual(xaAirSroaImmInt(nth(1, aa)), 4312) &&
			(xaAirIpaGetCnt(uses, p) == 2) &&
			alEqual(alStr(xaAirInstOp(s)), "l.store") &&
			(xaListLen(sa) == 4) &&
			alEqual(xaAirSroaImmType(nth(0, sa)), "f64") &&
			alEqual(xaAirSroaVname(nth(1, sa)), p) &&
			alEqual(xaAirSroaImmInt(nth(2, sa)), 8) &&
			alEqual(alStr(xaAirInstOp(t2)), "l.tag") &&
			(!(xaAirSroaDst1(t2) == nil)) &&
			(xaListLen(ta) == 2) &&
			alEqual(xaAirSroaVname(nth(0, ta)), p) &&
			alEqual(xaAirSroaImmInt(nth(1, ta)), 5)) {
			return nth(3, sa)
		} else {
			return nil
		}
	}
}

// Instructions of one block from `i` with every inline raw box triple folded into one `h.f64.box`. Returns
// `(insts-rev . changed)`.
func xaAirSroaBxCanonInsts(insts any, i int64, n int64, uses any, acc any, chg any) any {
	if (i >= n) {
		return alCons(acc, chg)
	} else {
		x := xaAirSroaBxRawBoxOp(insts, i, n, uses)
		if (x == nil) {
			return xaAirSroaBxCanonInsts(insts, alWrap((i + 1)), n, uses, alCons(alVecRef(insts, i), acc), chg)
		} else {
			t2 := alVecRef(insts, alWrap((i + 2)))
			return xaAirSroaBxCanonInsts(
				insts,
				alWrap((i + 3)),
				n,
				uses,
				alCons(xaAirMkInst(
					xaAirInstDsts(t2),
					"h.f64.box",
					[]any{x},
					[]any{[]any{"kind", "f64"}},
					xaAirInstSrc(t2),
					nil,
				), acc),
				true,
			)
		}
	}
}

// Blocks from `b` with their inline raw `f64` boxes folded (`xa-air-sroa-bx-canon-insts`), or nil when none folds.
func xaAirSroaBxCanonBlks(blocks any, b int64, nb int64, uses any, acc any, chg any) any {
	if (b >= nb) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirSroaBxCanonInsts(insts, 0, alLen(insts), uses, nil, nil)
		return xaAirSroaBxCanonBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			uses,
			alCons(func() any {
				if alTruthy(alTail(r)) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirListToVec(reverse(alHead(r))),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				} else {
					return blk
				}
			}(), acc),
			alOr(chg, func() any { return alTail(r) }),
		)
	}
}

// `fn` with the inline raw `f64` boxes of its field reads written as `h.f64.box`, so forwarding can drop them.
func xaAirSroaBxCanon(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	r := xaAirSroaBxCanonBlks(
		blocks,
		0,
		nb,
		xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{}),
		nil,
		nil,
	)
	if (r == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, r)
	}
}

// f64 box forwarding over one function, with module data kinds `dk` (label -> kind, or nil), after folding its inline
// raw `f64` boxes into `h.f64.box` (`xa-air-sroa-bx-canon`). Returns `fn0` itself when it has no box, has a catch or
// arena region or a handler block, or nothing changes.
func xaAirSroaBxFn(fn0 any, dk any) any {
	fn := xaAirSroaBxCanon(fn0)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (!(alTruthy(xaAirSroaBxHasBoxP(blocks, 0, nb)))) {
		return fn0
	} else {
		sc := xaAirSroaBxScan(
			blocks,
			0,
			nb,
			dk,
			[]any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, nil, map[any]any{}},
			map[any]any{},
		)
		if ((alLen(nth(0, sc)) == 0) || alTruthy(nth(4, sc))) {
			return fn0
		} else {
			return xaAirSroaBxApply(fn, blocks, nb, sc)
		}
	}
}

// Self-test IR fixture part 1: looping HOF called with a capturing lambda (specialized), a zero-capture
// function (specialized), a non-`loop-opt` caller (untouched), and a wrong-arity HOF (untouched).
func xaAirIpaStSrcA() any {
	lo := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	nolo := "    (attrs (effects read write alloc move hp trap div))\n"
	return alCat("  (func hof_loop ((f val) (n i64) (acc val)) -> (val)\n", lo, "    (block entry ((f val) (n i64) (acc val))\n      (jump hd f (i 0) acc))\n", "    (block hd ((fp val) (i i64) (a val))\n      (attrs loop-header)\n", "      (= (c b1) (l.lt i n))\n      (br c bd ex))\n", "    (block bd ()\n      (= (iv val) (l.fix.word i))\n", "      (= (r val) (call.rt (sym rt_b_funcall) fp a iv))\n", "      (= (i1 i64) (l.add i (i 1)))\n      (jump hd fp i1 r))\n", "    (block ex ()\n      (ret a)))\n", "  (func hof_bad_arity ((f val) (a val)) -> (val)\n", lo, "    (block entry ((f val) (a val))\n      (= (r val) (call.rt (sym rt_b_funcall) f a a))\n      (ret r)))\n", "  (func lam_cap ((a val) (x val)) -> (val)\n    (attrs (effects read trap))\n", "    (block entry ((a val) (x val))\n      (= (s val) (l.clo.self))\n", "      (= (k val) (l.load (type val) s (i 36)))\n      (= (m val) (h.fx.mul x k))\n", "      (= (y val) (h.fx.add a m))\n      (ret y)))\n", "  (func fn_add ((a val) (x val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val) (x val))\n      (= (y val) (h.fx.add a x))\n      (ret y)))\n", "  (func fn_one ((a val)) -> (val)\n    (attrs (effects trap))\n", "    (block entry ((a val))\n      (ret a)))\n", "  (func call_hof_cap ((n i64) (k val)) -> (val)\n", lo, "    (block entry ((n i64) (k val))\n      (= (c val) (h.clo.new (sym lam_cap) k))\n", "      (= (z val) (h.const (i 0)))\n      (tailcall (sym hof_loop) c n z)))\n", "  (func call_hof_fn ((n i64)) -> (val)\n", lo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_noattr ((n i64)) -> (val)\n", nolo, "    (block entry ((n i64))\n      (= (c val) (h.clo.new (sym fn_add)))\n", "      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym hof_loop) c n z))\n      (ret r)))\n", "  (func call_hof_arity ((a val)) -> (val)\n", lo, "    (block entry ((a val))\n      (= (c val) (h.clo.new (sym fn_one)))\n", "      (= (r val) (call (sym hof_bad_arity) c a))\n      (ret r)))\n")
}

// Self-test IR fixture part 2: cyclic fresh-aggregate returners (raw-i64-struct and pair), a mixed-shape
// returner (kept), a `-O2` loop consumer (0 alloc after SROA), an escaping caller (kept), and non-`loop-opt` (kept).
func xaAirIpaStSrcB() any {
	lo := "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
	nolo := "    (attrs (effects read write alloc move hp trap div))\n"
	return alCat("  (func mk_pt_loop ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (jump lp a b (i 2)))\n", "    (block lp ((x i64) (y i64) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (x1 i64) (l.add x (i 1)))\n      (= (y1 i64) (l.add y (i 2)))\n", "      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y1 k1))\n", "    (block dn ()\n      (= (s val) (h.const (sym __struct_pt)))\n", "      (= (p ptr) (l.alloc (i 32) (i 8344)))\n      (l.store (type val) p (i 8) s)\n", "      (l.store (type i64) p (i 16) x)\n      (l.store (type i64) p (i 24) y)\n", "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n", "  (func mk_pair_loop ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (jump lp a b (i 1)))\n", "    (block lp ((x val) (y val) (k i64))\n      (attrs loop-header)\n", "      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n", "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp y x k1))\n", "    (block dn ()\n      (= (c val) (h.cons x y))\n      (ret c)))\n", "  (func mk_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (br f t1 t2))\n", "    (block t1 ()\n      (= (c val) (h.cons a b))\n      (ret c))\n", "    (block t2 ()\n      (= (v val) (h.vec.new a b))\n      (ret v)))\n", "  (func use_pt ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (y i64) (l.load (type i64) r (i 19)))\n", "      (= (z i64) (l.add x y))\n      (= (zv val) (l.fix.word z))\n      (ret zv)))\n", "  (func use_pair ((a val) (b val)) -> (val)\n", lo, "    (block entry ((a val) (b val))\n      (= (r val) (call (sym mk_pair_loop) a b))\n", "      (= (x val) (h.car r))\n      (ret x)))\n", "  (func use_pt_esc ((a i64) (b i64)) -> (val)\n", lo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n      (ret r)))\n", "  (func use_pt_noattr ((a i64) (b i64)) -> (val)\n", nolo, "    (block entry ((a i64) (b i64))\n      (= (r val) (call (sym mk_pt_loop) a b))\n", "      (= (x i64) (l.load (type i64) r (i 11)))\n      (= (xv val) (l.fix.word x))\n      (ret xv)))\n", "  (func use_mixed ((f b1) (a val) (b val)) -> (val)\n", lo, "    (block entry ((f b1) (a val) (b val))\n      (= (r val) (call (sym mk_mixed) f a b))\n      (ret r))))\n")
}

// Runs the IPA self-test: checks HOF specialization, return-value SROA, gating, arity safety, `ipa-owner`,
// mode-attr propagation (`no-loop-vec`, `acr-preempt`), `bmask` stripping, and AIR verifier, then the return-slot
// fixtures (`xa-air-ipa-ret-selftest`). Returns nil on success or a list of failing check names.
func xaAirIpaSelftest() any {
	pr := xaAirParseStr(alCat("(air-module st_ipa\n", alCat(xaAirIpaStSrcA(), xaAirIpaStSrcB())))
	if alTruthy(xaAirErrP(pr)) {
		return []any{alCat("ipa-parse: ", alStr(alTail(pr)))}
	} else {
		m0 := alTail(pr)
		f1 := xaAirIpaSpecHof(xaAirModFuncs(m0), map[any]any{})
		f2 := xaAirIpaRetSroa(f1, map[any]any{})
		f3 := xaAirSroaStMap(f2, nil)
		m := xaAirMkMod(xaAirModName(m0), xaAirModData(m0), f3, xaAirModAttrs(m0))
		v0 := xaAirVerifyMod(m0)
		v1 := xaAirVerifyMod(m)
		h1 := xaAirOptLicmStFindFn(m, "__ipa_hof_1")
		l0 := xaAirOptLicmStFindFn(m, "__ipa_lam_0")
		r0 := xaAirOptLicmStFindFn(m, "__ipa_ret_0")
		ma := xaAirIpaCloneAttrs([]any{"entry"}, []any{"loop-opt", "no-loop-vec", "acr-preempt"}, "orig_fn")
		bm := xaAirIpaDropBmask([]any{[]any{"bmask", 3}, []any{"pure", true}}, nil)
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck((!(alHead(v0) == nil)), "ipa-fixture-verify"),
				xaAirOptLicmStCheck((!(alHead(v1) == nil)), "ipa-out-verify"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "call_hof_cap", "h.clo.new") == 0), "ipa-hof-cap-clo-gone"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "call_hof_fn", "h.clo.new") == 0), "ipa-hof-fn-clo-gone"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "__ipa_hof_1", "call.rt") == 0), "ipa-hof-spec1-direct"),
				xaAirOptLicmStCheck((xaAirSroaStN(m, "__ipa_hof_2", "call.rt") == 0), "ipa-hof-spec2-direct"),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "call_hof_noattr", "h.clo.new") == 1),
					"ipa-hof-noattr-kept",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "call_hof_arity", "h.clo.new") == 1),
					"ipa-hof-wrong-arity-kept",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "use_pt", "l.alloc") == 0) &&
						(xaAirSroaStN(m, "__ipa_ret_0", "l.alloc") == 0)),
					"ipa-ret-pt-zero-alloc",
				),
				xaAirOptLicmStCheck(
					((xaAirSroaStN(m, "use_pair", "h.cons") == 0) &&
						(xaAirSroaStN(m, "__ipa_ret_1", "h.cons") == 0)),
					"ipa-ret-pair-zero-alloc",
				),
				xaAirOptLicmStCheck(
					(xaAirSroaStN(m, "use_pt_esc", "l.alloc") == 0),
					"ipa-ret-esc-not-rewritten",
				),
				xaAirOptLicmStCheck(
					alEq(xaAirOptLicmStFindFn(m, "use_pt_noattr"), xaAirOptLicmStFindFn(m0, "use_pt_noattr")),
					"ipa-ret-noattr-untouched",
				),
				xaAirOptLicmStCheck((xaAirOptLicmStFindFn(m, "__ipa_ret_2") == nil), "ipa-ret-mixed-not-cloned"),
				xaAirOptLicmStCheck(
					((!(h1 == nil)) &&
						alEqual(xaAirVGetAttr(xaAirFnAttrs(h1), "ipa-owner"), alCons(true, "hof_loop")) &&
						(!(l0 == nil)) &&
						alEqual(xaAirVGetAttr(xaAirFnAttrs(l0), "ipa-owner"), alCons(true, "lam_cap")) &&
						(!(r0 == nil)) &&
						alEqual(xaAirVGetAttr(xaAirFnAttrs(r0), "ipa-owner"), alCons(true, "mk_pt_loop"))),
					"ipa-owner-attrs",
				),
				xaAirOptLicmStCheck(
					alAnd(
						xaAirOptLicmTagP(ma, "loop-opt"),
						func() any {
							return alAnd(
								xaAirOptLicmTagP(ma, "no-loop-vec"),
								func() any {
									return alAnd(
										xaAirOptLicmTagP(ma, "acr-preempt"),
										func() any {
											return ((!(alTruthy(xaAirOptLicmTagP(ma, "entry")))) &&
												alEqual(xaAirVGetAttr(ma, "ipa-owner"), alCons(true, "orig_fn")))
										},
									)
								},
							)
						},
					),
					"ipa-clone-mode-attrs",
				),
				xaAirOptLicmStCheck(
					((xaAirVGetAttr(bm, "bmask") == nil) && (!(xaAirVGetAttr(bm, "pure") == nil))),
					"ipa-drop-bmask",
				),
			},
			xaAirIpaRetSelftest(),
		)
	}
}

// Blocks of `rpo` (in order) passing the cheap tests both sandbox peelings (try-split-loop / -hdr) require: non-entry,
// `sb == nil` entry state, >= 2 non-handler preds mixing `sb` states (pred-sb-mix), <= 8 insts ending in `br`. Both
// skip every other block, so walking only these finds the same first match without per-block name-clash scans.
func xaAirOptLSbposSplitCands(rpo any, blocks any, preds any, inM any, outM any, blkidx any, info any, acc any) any {
	if (rpo == nil) {
		return reverse(acc)
	} else {
		b := alHead(rpo)
		st := alGet(inM, b)
		ps := alGet(preds, b)
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		ok := ((!(b == 0)) &&
			(!(st == nil)) &&
			(!(alTruthy(nth(0, st)))) &&
			(!(alEq(ps, alSym("handler")))) &&
			pairp(ps) &&
			pairp(alTail(ps)) &&
			(alLen(xaAirBlkInsts(blk)) <= 8) &&
			(!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			(!(xaAirOptLSbposPredSbMix(ps, b, blocks, outM, blkidx, info, nil, nil) == nil)))
		return xaAirOptLSbposSplitCands(
			alTail(rpo),
			blocks,
			preds,
			inM,
			outM,
			blkidx,
			info,
			func() any { if alTruthy(ok) { return alCons(b, acc) }; return acc }(),
		)
	}
}

// Fast check whether any function carries `loop-opt` (avoids building whole-module maps on `-O1` modules).
func xaAirOptParAnyLoopOptP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(xaAirIpaLoopOptP(alHead(fns))) {
		return true
	} else {
		return xaAirOptParAnyLoopOptP(alTail(fns))
	}
}

// Merge two `(idx . val)` lists sorted strictly ascending by fixnum `car`.
// local
func xaAirOptParMergeIdx2(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(a)) <= alHead(alHead(b))) {
		return xaAirOptParMergeIdx2(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirOptParMergeIdx2(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Pairwise merge pass for bottom-up `idx`-ascending merge sort and k-way merge.
// local
func xaAirOptParPassIdx(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaAirOptParPassIdx(
			alTail(alTail(runs)),
			alCons(xaAirOptParMergeIdx2(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Reduce `idx`-ascending lists into one `idx`-ascending list in O(n log k).
func xaAirOptParMergeRunsIdx(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirOptParMergeRunsIdx(xaAirOptParPassIdx(runs, nil))
	}
}

// Split list into singleton runs for bottom-up `idx`-ascending merge sort.
// local
func xaAirOptParSingletons(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptParSingletons(alTail(xs), alCons([]any{alHead(xs)}, acc))
	}
}

// Stable deterministic sort of `(idx . payload)` pairs ascending by `idx`.
// local
func xaAirOptParIsortAsc(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaAirOptParMergeRunsIdx(xaAirOptParSingletons(xs, nil))
	}
}

// Sort each LPT bucket of `(idx . item)` pairs ascending by `idx` for O(n log k) ordered merge.
// local
func xaAirOptParSortBuckets(buckets any, acc any) any {
	if (buckets == nil) {
		return reverse(acc)
	} else {
		return xaAirOptParSortBuckets(alTail(buckets), alCons(xaAirOptParIsortAsc(alHead(buckets)), acc))
	}
}

// Partition `(weight . (idx . item))` into up to `nchunks` heaviest-first LPT buckets via `xa-air-lpt-partition`,
// with each bucket internally sorted ascending by `idx` for O(n log k) order restoration.
func xaAirOptParLptBuckets(witems any, nchunks int64) any {
	return xaAirOptParSortBuckets(xaAirLptPartition(witems, nchunks), nil)
}

// Collect `(chg . idx-sorted-pairs)` results from `pmap-vec` vector `res-vec` and return `(any-chg . runs)`.
// local
func xaAirOptParCollectRes(resVec any, i int64, n int64, chg any, runs any) any {
	if (i >= n) {
		return alCons(chg, reverse(runs))
	} else {
		r := alVecRef(resVec, i)
		ps := alTail(r)
		return xaAirOptParCollectRes(
			resVec,
			alWrap((i + 1)),
			n,
			alOr(chg, func() any { return alHead(r) }),
			func() any { if (ps == nil) { return runs }; return alCons(ps, runs) }(),
		)
	}
}

// Merge `pmap-vec` results `res-vec` of `(chg . idx-sorted-pairs)` into `(any-chg . all-sorted-pairs)`.
func xaAirOptParMergeRes(resVec any) any {
	c := xaAirOptParCollectRes(resVec, 0, alLen(resVec), nil, nil)
	return alCons(alHead(c), xaAirOptParMergeRunsIdx(alTail(c)))
}

// Strip `(idx . fn)` indices from a full `0..n-1` sorted list to recover module function order.
func xaAirOptParStripIdx(pairs any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		return xaAirOptParStripIdx(alTail(pairs), alCons(alTail(alHead(pairs)), acc))
	}
}

// Tag every function in `fns` as `(weight . (idx . fn))` using `xa-air-hfn-weight` and return `(witems count total-weight)`.
func xaAirOptParTagAll(fns any, idx int64, acc any, tw int64) any {
	if (fns == nil) {
		return []any{reverse(acc), idx, tw}
	} else {
		fn := alHead(fns)
		w := xaAirHfnWeight(fn)
		return xaAirOptParTagAll(
			alTail(fns),
			alWrap((idx + 1)),
			alCons(alCons(w, alCons(idx, fn)), acc),
			alWrap((tw + w)),
		)
	}
}

// Pack buckets with shared payload `sh` into a vector of `(bucket . sh)` tasks for `pmap-vec`.
func xaAirOptParMkTasks(buckets any, sh any, acc any) any {
	if (buckets == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptParMkTasks(alTail(buckets), sh, alCons(alCons(alHead(buckets), sh), acc))
	}
}

// Worker inner loop running `xa-air-opt-h-fn-dk-lit` on one LPT bucket of `(idx . fn)` pairs.
// local
func xaAirOptParHLoop(items any, dk any, literals any, acc any, chg any) any {
	if (items == nil) {
		return alCons(chg, reverse(acc))
	} else {
		it := alHead(items)
		fn := alTail(it)
		nfn := xaAirOptHFnDkLit(fn, dk, literals)
		return xaAirOptParHLoop(
			alTail(items),
			dk,
			literals,
			alCons(alCons(alHead(it), nfn), acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// `pmap-vec` worker for per-function AIR-H optimization.
func xaAirOptParHWorker(task any) any {
	sh := alTail(task)
	return xaAirOptParHLoop(alHead(task), alHead(sh), alTail(sh), nil, nil)
}

// Deterministic LPT parallel AIR-H function optimization with configurable threshold (`min-n`, `min-w`).
func xaAirOptParHFnsOpts(fns any, literals any, dk any, minN int64, minW int64) any {
	if (fns == nil) {
		return nil
	} else {
		tg := xaAirOptParTagAll(fns, 0, nil, 0)
		n := nth(1, tg)
		tw := nth(2, tg)
		if ((n < minN) || (tw < minW)) {
			return xaAirOptHFnsLoop(fns, literals, dk, nil)
		} else {
			buckets := xaAirOptParLptBuckets(nth(0, tg), xaAirChooseNchunks(n, nil))
			tasks := xaAirOptParMkTasks(buckets, alCons(dk, literals), nil)
			m := xaAirOptParMergeRes(pmapVec(xaAirOptParHWorker, tasks))
			if alTruthy(alHead(m)) {
				return xaAirOptParStripIdx(alTail(m), nil)
			} else {
				return fns
			}
		}
	}
}

// Deterministic LPT parallel AIR-H per-function pass (sequential below 24 functions or 200 inst weight).
func xaAirOptParHFns(fns any, literals any, dk any) any {
	return xaAirOptParHFnsOpts(fns, literals, dk, 24, 200)
}

// Worker inner loop running `xa-air-opt-l-fn` on one LPT bucket of `(idx . fn)` pairs.
// local
func xaAirOptParLLoop(items any, acc any, chg any) any {
	if (items == nil) {
		return alCons(chg, reverse(acc))
	} else {
		it := alHead(items)
		fn := alTail(it)
		nfn := xaAirOptLFn(fn)
		return xaAirOptParLLoop(
			alTail(items),
			alCons(alCons(alHead(it), nfn), acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// `pmap-vec` worker for per-function AIR-L optimization (zero shared IPC payload).
func xaAirOptParLWorker(bucket any) any {
	return xaAirOptParLLoop(bucket, nil, nil)
}

// Deterministic LPT parallel AIR-L function optimization with configurable threshold (`min-n`, `min-w`).
func xaAirOptParLFnsOpts(fns any, minN int64, minW int64) any {
	if (fns == nil) {
		return nil
	} else {
		tg := xaAirOptParTagAll(fns, 0, nil, 0)
		n := nth(1, tg)
		tw := nth(2, tg)
		if ((n < minN) || (tw < minW)) {
			return xaAirOptLFnsLoop(fns, nil)
		} else {
			buckets := xaAirOptParLptBuckets(nth(0, tg), xaAirChooseNchunks(n, nil))
			m := xaAirOptParMergeRes(pmapVec(xaAirOptParLWorker, xaAirListToVec(buckets)))
			if alTruthy(alHead(m)) {
				return xaAirOptParStripIdx(alTail(m), nil)
			} else {
				return fns
			}
		}
	}
}

// Deterministic LPT parallel AIR-L per-function pass (sequential below 24 functions or 200 inst weight).
func xaAirOptParLFns(fns any) any {
	return xaAirOptParLFnsOpts(fns, 24, 200)
}

// Zero-alloc check whether `blocks[b..nb-1]` has any `tailcall`/`tailcall.u` into `cand-map` (excluding `self`).
// local
func xaAirOptParHasTcSiteP(blocks any, b int64, nb int64, candMap any, self any) any {
	if (b >= nb) {
		return nil
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, b))
		cn := func() any {
			if ((!(term == nil)) &&
				alTruthy(func() any {
					op := alStr(xaAirTermOp(term))
					return (alEqual(op, "tailcall") || alEqual(op, "tailcall.u"))
				}())) {
				return xaAirVCalleeName(xaAirTermArgs(term))
			} else {
				return nil
			}
		}()
		if (stringp(cn) && (!(alEqual(cn, self))) && alHas(candMap, cn)) {
			return true
		} else {
			return xaAirOptParHasTcSiteP(blocks, alWrap((b + 1)), nb, candMap, self)
		}
	}
}

// Tailcall devirtualization across `fns` skipping functions with no eligible tailcall (zero alloc on misses).
// local
func xaAirOptParTcdFastLoop(fns any, orig any, candMap any, acc any, chg any) any {
	if (fns == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nfn := func() any { if alTruthy(xaAirOptParHasTcSiteP(blks, 0, alLen(blks), candMap, xaAirFnName(fn))) { return xaAirOptHTcDevirtFn(fn, candMap) }; return fn }()
		return xaAirOptParTcdFastLoop(
			alTail(fns),
			orig,
			candMap,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// Fast sparse tailcall-devirt driver preserving list identity when unchanged.
func xaAirOptParTcDevirtFns(fns any, orig any, candMap any) any {
	return xaAirOptParTcdFastLoop(fns, orig, candMap, nil, nil)
}

// Zero-alloc check whether `insts[i..n-1]` has any `call.clo` or `rt_b_funcall` site.
// local
func xaAirOptParHasKcloInstsP(insts any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		if (alEqual(op, "call.clo") ||
			(alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_b_funcall"))) {
			return true
		} else {
			return xaAirOptParHasKcloInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

// Zero-alloc check whether `blocks[b..nb-1]` has any known-closure or guarded scalar-tail site.
// local
func xaAirOptParHasKcloBlksP(blocks any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return xaAirTermOp(term) }()
		if (alEqual(top, "tailcall.clo") ||
			((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				alEqual(xaAirTermAttrs(term), []any{[]any{"ret-guard", "any"}})) ||
			alTruthy(xaAirOptParHasKcloInstsP(insts, 0, alLen(insts)))) {
			return true
		} else {
			return xaAirOptParHasKcloBlksP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Known-closure specialization across `funcs` skipping functions with no closure or guarded-tail site.
// local
func xaAirOptParKcloFastLoop(funcs any, orig any, targets any, acc any, chg any) any {
	if (funcs == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return orig
		}
	} else {
		fn := alHead(funcs)
		blks := xaAirFnBlocks(fn)
		nfn := func() any { if alTruthy(xaAirOptParHasKcloBlksP(blks, 0, alLen(blks))) { return xaAirOptHKnownCloFn(fn, targets) }; return fn }()
		return xaAirOptParKcloFastLoop(
			alTail(funcs),
			orig,
			targets,
			alCons(nfn, acc),
			alOr(chg, func() any { return (!(alEq(nfn, fn))) }),
		)
	}
}

// Fast sparse known-closure driver preserving list identity when unchanged.
func xaAirOptParKnownCloFns(funcs any, targets any) any {
	return xaAirOptParKcloFastLoop(funcs, funcs, targets, nil, nil)
}

// Fast-skip check whether any function has both `loop-opt` and at least one `h.clo.new` instruction.
// local
func xaAirOptParAnySroaCloP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(func() any {
		fn := alHead(fns)
		return alAnd(
			xaAirIpaLoopOptP(fn),
			func() any {
				return xaAirIpaBlksCloNewP(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)))
			},
		)
	}()) {
		return true
	} else {
		return xaAirOptParAnySroaCloP(alTail(fns))
	}
}

// Closure-devirtualization module driver that skips building `fn-map` when no `loop-opt` function allocates a closure.
func xaAirOptParSroaCloFns(fns any, dk any) any {
	if (!alTruthy(xaAirOptParAnySroaCloP(fns))) {
		return fns
	} else {
		return xaAirSroaCloFnsLoop(
			fns,
			fns,
			xaAirSroaFnMap(fns, map[any]any{}),
			func() any { if (dk == nil) { return map[any]any{} }; return dk }(),
			nil,
			nil,
		)
	}
}

// Determinism self-check entry: compare sequential vs forced-parallel AIR-H, fused H->L, and AIR-L passes.
func xaAirOptParDetCheckStr(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alCat("ERR:parse:", alStr(alTail(pr)))
	} else {
		hmod := alTail(pr)
		mname := xaAirModName(hmod)
		mdata := xaAirModData(hmod)
		mattrs := xaAirModAttrs(hmod)
		dk := xaAirH2lBuildDataKinds(mdata, map[any]any{})
		kinds := xaAirOptHInlineBuildDataKinds(mdata, map[any]any{})
		lits := alGet(kinds, alSym("literal-vecs"))
		hfns := xaAirModFuncs(hmod)
		hsS := xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHFnsLoop(hfns, lits, dk, nil), mattrs))
		hp := xaAirOptParHFnsOpts(hfns, lits, dk, 2, 1)
		hpS := xaAirPrintMod(xaAirMkMod(mname, mdata, hp, mattrs))
		hlsS := xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHlFnsOpts(hfns, dk, mdata, 999999, 999999), mattrs))
		hlpS := xaAirPrintMod(xaAirMkMod(mname, mdata, xaAirOptHlFnsOpts(hfns, dk, mdata, 2, 1), mattrs))
		hlr := xaAirH2lMod(xaAirMkMod(mname, mdata, hp, mattrs))
		if (!(alEqual(hsS, hpS))) {
			return "ERR:airh-mismatch"
		} else if (!(alEqual(hlsS, hlpS))) {
			return "ERR:hl-mismatch"
		} else if alTruthy(xaAirErrP(hlr)) {
			return alCat("ERR:h2l:", alStr(alTail(hlr)))
		} else {
			lmod := alTail(hlr)
			lfns := xaAirModFuncs(lmod)
			lsS := xaAirPrintMod(
				xaAirMkMod(
					xaAirModName(lmod),
					xaAirModData(lmod),
					xaAirOptLFnsLoop(lfns, nil),
					xaAirModAttrs(lmod),
				),
			)
			lpS := xaAirPrintMod(
				xaAirMkMod(
					xaAirModName(lmod),
					xaAirModData(lmod),
					xaAirOptParLFnsOpts(lfns, 2, 1),
					xaAirModAttrs(lmod),
				),
			)
			if alEqual(lsS, lpS) {
				return "OK"
			} else {
				return "ERR:airl-mismatch"
			}
		}
	}
}

// Resolves an SSA `val` name through `ref-m` (`h.refine` alias root map) to its underlying root name.
func xaAirOptGvnRefRoot(v any, refM any) any {
	r := func() any { if (alLen(refM) == 0) { return nil }; return alGet(refM, v) }()
	if (r == nil) {
		return v
	} else {
		return r
	}
}

// Rewrites a `'var` operand through `ref-m` for GVN key lookup without altering emitted instruction operands.
// local
func xaAirOptGvnRefOp(a any, refM any) any {
	if (alEq(xaAirVOpTag(a), alSym("var")) && (alLen(refM) > 0)) {
		r := alGet(refM, xaAirVOpArg1(a))
		if (r == nil) {
			return a
		} else {
			return []any{alSym("var"), r}
		}
	} else {
		return a
	}
}

// Computes the GVN key of an instruction while canonicalizing `h.refine`-aliased `val` bases in AIR-L.
func xaAirOptGvnKeyRef(op any, args any, attrs any, hi any, valtbl any, refM any) any {
	if (alTruthy(hi) || (alLen(refM) == 0)) {
		return xaAirOptGvnKey(op, args, attrs, hi, valtbl)
	} else if (alEqual(op, "l.val.bits") && pairp(args)) {
		a0 := alHead(args)
		na0 := xaAirOptGvnRefOp(alHead(args), refM)
		return xaAirOptGvnKey(
			op,
			func() any { if alEq(na0, a0) { return args }; return alCons(na0, alTail(args)) }(),
			attrs,
			hi,
			valtbl,
		)
	} else if ((alEqual(op, "l.load") || alEqual(op, "l.load.imm")) && pairp(args) && pairp(alTail(args))) {
		b0 := alHead(alTail(args))
		nb0 := xaAirOptGvnRefOp(alHead(alTail(args)), refM)
		return xaAirOptGvnKey(
			op,
			func() any { if alEq(nb0, b0) { return args }; return alCons(alHead(args), alCons(nb0, alTail(alTail(args)))) }(),
			attrs,
			hi,
			valtbl,
		)
	} else {
		return xaAirOptGvnKey(op, args, attrs, hi, valtbl)
	}
}

// Updates `(list ref-m vb-m vt-m vtests)` from an AIR-L instruction defining `d0` (`h.refine`, `l.val.bits`, or `l.and _ 7`).
func xaAirOptGvnTrackVdef(op any, args any, d0 any, facts any, valtbl any, vstate any) any {
	refM := nth(0, vstate)
	vbM := nth(1, vstate)
	vtM := nth(2, vstate)
	vtst := nth(3, vstate)
	if (alEqual(op, "h.refine") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		((facts == nil) ||
			((!(alTruthy(xaAirOptTagsHasP(facts, "unique")))) &&
				(!(alTruthy(xaAirOptTagsHasP(facts, "young")))))) &&
		alTruthy(xaAirVTypeIsP(xaAirVOpType(alHead(args), valtbl), "val"))) {
		return []any{alPut(refM, d0, xaAirOptGvnRefRoot(xaAirVOpArg1(alHead(args)), refM)), vbM, vtM, vtst}
	} else if (alEqual(op, "l.val.bits") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alTruthy(xaAirVTypeIsP(xaAirVOpType(alHead(args), valtbl), "val"))) {
		return []any{refM, alPut(vbM, d0, xaAirOptGvnRefRoot(xaAirVOpArg1(alHead(args)), refM)), vtM, vtst}
	} else if (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args)) && (alLen(vbM) > 0)) {
		a := alHead(args)
		b := alHead(alTail(args))
		ta := xaAirVOpTag(a)
		tb := xaAirVOpTag(b)
		vn := func() any {
			if (alEq(ta, alSym("var")) && alEq(tb, alSym("imm-i")) && alEqual(xaAirVOpArg1(b), 7)) {
				return xaAirVOpArg1(a)
			} else if (alEq(tb, alSym("var")) && alEq(ta, alSym("imm-i")) && alEqual(xaAirVOpArg1(a), 7)) {
				return xaAirVOpArg1(b)
			} else {
				return nil
			}
		}()
		vr := func() any { if (vn == nil) { return nil }; return alGet(vbM, vn) }()
		if (vr == nil) {
			return vstate
		} else {
			return []any{refM, vbM, alPut(vtM, d0, vr), vtst}
		}
	} else {
		return vstate
	}
}

// Classifies an unattributed AIR-L `l.eq`/`l.ne` on a tracked `val` tag or nil test as `(vtag v k eq-p)` or `(vnil v eq-p)`.
func xaAirOptGvnVpredInfo(op any, args any, attrs any, vstate any) any {
	if ((!(attrs == nil)) ||
		(!(alEqual(op, "l.eq") || alEqual(op, "l.ne"))) ||
		(!(pairp(args) && pairp(alTail(args))))) {
		return nil
	} else {
		vbM := nth(1, vstate)
		vtM := nth(2, vstate)
		a := alHead(args)
		b := alHead(alTail(args))
		ta := xaAirVOpTag(a)
		tb := xaAirVOpTag(b)
		vn := func() any {
			if (alEq(ta, alSym("var")) && alEq(tb, alSym("imm-i"))) {
				return xaAirVOpArg1(a)
			} else if (alEq(tb, alSym("var")) && alEq(ta, alSym("imm-i"))) {
				return xaAirVOpArg1(b)
			} else {
				return nil
			}
		}()
		kv := func() any {
			if (alEq(ta, alSym("var")) && alEq(tb, alSym("imm-i"))) {
				return xaAirVOpArg1(b)
			} else if (alEq(tb, alSym("var")) && alEq(ta, alSym("imm-i"))) {
				return xaAirVOpArg1(a)
			} else {
				return nil
			}
		}()
		eqP := alEqual(op, "l.eq")
		if ((vn == nil) || (!numberp(kv)) || f64p(kv)) {
			return nil
		} else {
			tv := func() any { if ((alLen(vtM) > 0) && (kv >= 0) && (kv <= 7)) { return alGet(vtM, vn) }; return nil }()
			if (!(tv == nil)) {
				return []any{alSym("vtag"), tv, kv, eqP}
			} else if ((kv == 7) && (alLen(vbM) > 0)) {
				bv := alGet(vbM, vn)
				if (bv == nil) {
					return nil
				} else {
					return []any{alSym("vnil"), bv, eqP}
				}
			} else {
				return nil
			}
		}
	}
}

// Resolves a `vtag`/`vnil` predicate against barrier-safe `av-m` facts, returning `'true`, `'false`, or `nil`.
func xaAirOptGvnVpredLookup(vinfo any, avM any) any {
	if ((vinfo == nil) || (alLen(avM) == 0)) {
		return nil
	} else {
		kind := alHead(vinfo)
		v := nth(1, vinfo)
		if alEq(kind, alSym("vtag")) {
			k := nth(2, vinfo)
			eqP := nth(3, vinfo)
			tk := alGet(avM, alCat("?vtagk:", v))
			if pairp(tk) {
				if alEq((nth(3, tk) == k), eqP) {
					return alSym("true")
				} else {
					return alSym("false")
				}
			} else {
				tf := alGet(avM, alCat("?vtag:", alStr(k), ":", v))
				if (pairp(tf) && alEq(nth(3, tf), alSym("false"))) {
					if alTruthy(eqP) {
						return alSym("false")
					} else {
						return alSym("true")
					}
				} else {
					return nil
				}
			}
		} else {
			eqP := nth(2, vinfo)
			tn := alGet(avM, alCat("?vnil:", v))
			if pairp(tn) {
				if alEq(alEq(nth(3, tn), alSym("true")), eqP) {
					return alSym("true")
				} else {
					return alSym("false")
				}
			} else {
				tk := alGet(avM, alCat("?vtagk:", v))
				if (pairp(tk) && (!(nth(3, tk) == 7))) {
					if alTruthy(eqP) {
						return alSym("false")
					} else {
						return alSym("true")
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Records barrier-safe immutable `val` tag/nil edge facts into GVN state `av` for a branch edge.
func xaAirOptGvnVpredEdge(av any, vinfo any, edgeTrue any) any {
	if (vinfo == nil) {
		return av
	} else {
		kind := alHead(vinfo)
		v := nth(1, vinfo)
		if alEq(kind, alSym("vtag")) {
			k := nth(2, vinfo)
			isK := alEq(edgeTrue, nth(3, vinfo))
			if alTruthy(isK) {
				return xaAirOptGvnAvPut(av, alCat("?vtagk:", v), []any{"", "b1", nil, k})
			} else {
				return xaAirOptGvnAvPut(av, alCat("?vtag:", alStr(k), ":", v), []any{"", "b1", nil, alSym("false")})
			}
		} else {
			isNil := alEq(edgeTrue, nth(2, vinfo))
			av1 := xaAirOptGvnAvPut(
				av,
				alCat("?vnil:", v),
				[]any{
					"",
					"b1",
					nil,
					func() any { if alTruthy(isNil) { return alSym("true") }; return alSym("false") }(),
				},
			)
			if alTruthy(isNil) {
				return xaAirOptGvnAvPut(av1, alCat("?vtagk:", v), []any{"", "b1", nil, 7})
			} else {
				return av1
			}
		}
	}
}

// True when GVN key `k` is a dominance-free immutable `val` predicate (`?vtagk:`, `?vtag:`, or `?vnil:`).
// local
func xaAirOptGvnVpredKeyP(k string) any {
	return (stringp(k) &&
		(alLen(k) >= 6) &&
		(alAt(k, 0) == 63) &&
		(alAt(k, 1) == 118) &&
		(((alAt(k, 2) == 116) && (alAt(k, 3) == 97) && (alAt(k, 4) == 103)) ||
			((alAt(k, 2) == 110) && (alAt(k, 3) == 105) && (alAt(k, 4) == 108) && (alAt(k, 5) == 58))))
}

// Copies only `?vtag*:`/`?vnil:` keys from `m` into `acc` (dominance-free constant-folding facts across pruned edges).
// local
func xaAirOptGvnKeepVpredsLoop(ks any, m any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaAirOptGvnKeepVpredsLoop(
			alTail(ks),
			m,
			func() any { if alTruthy(xaAirOptGvnVpredKeyP(k)) { return xaAirOptGvnAvPut(acc, k, alGet(m, k)) }; return acc }(),
		)
	}
}

// Retains only dominance-free `?vtag*:`/`?vnil:` facts from GVN state `av` (used when dead preds were skipped).
func xaAirOptGvnOnlyVpreds(av any) any {
	m := alVecRef(av, 0)
	if (alLen(m) == 0) {
		return av
	} else {
		return xaAirOptGvnKeepVpredsLoop(mapKeys(m), m, xaAirOptGvnAvEmpty())
	}
}

// True when predecessor exit state `st` represents a dead edge into block `bname`.
func xaAirOptGvnEdgeDeadP(st any, bname any) any {
	return (pairp(st) &&
		(alEq(alTail(st), alSym("dead")) ||
			(pairp(alTail(st)) &&
				alEq(alHead(alTail(st)), alSym("only")) &&
				(!(alEqual(alTail(alTail(st)), bname))))))
}

// Partitions `preds` relative to `bname`: returns `'unknown` if any pred is unvisited, else `(live-preds . had-dead)`.
func xaAirOptGvnLivePreds(preds any, exitM any, bname any, live any, hadDead any) any {
	if (preds == nil) {
		return alCons(live, hadDead)
	} else {
		st := alGet(exitM, alHead(preds))
		if (st == nil) {
			return alSym("unknown")
		} else if alTruthy(xaAirOptGvnEdgeDeadP(st, bname)) {
			return xaAirOptGvnLivePreds(alTail(preds), exitM, bname, live, true)
		} else {
			return xaAirOptGvnLivePreds(alTail(preds), exitM, bname, alCons(alHead(preds), live), hadDead)
		}
	}
}

// Intersects available definitions at a CFG join. An unvisited predecessor (including a backedge)
// supplies no facts. Equality of the defining SSA name ensures every retained value dominates.
func xaAirOptGvnInRest(preds any, exitM any, bname any, av any) any {
	if ((preds == nil) || (alLen(alVecRef(av, 0)) == 0)) {
		return av
	} else {
		state := alGet(exitM, alHead(preds))
		if (state == nil) {
			return xaAirOptGvnAvEmpty()
		} else {
			return xaAirOptGvnInRest(
				alTail(preds),
				exitM,
				bname,
				xaAirOptGvnAvInter(av, xaAirOptGvnInEdge(state, bname)),
			)
		}
	}
}

// Fast zero-alloc pre-check for multi-predecessor GVN joins: nil if any predecessor is unvisited or carries an empty
// exit state with no branch-edge fact (in which case the join is guaranteed empty, skipping all LCA/HAMT intersections).
func xaAirOptGvnPredsOkP(preds any, exitM any) bool {
	if (preds == nil) {
		return true
	} else {
		st := alGet(exitM, alHead(preds))
		if ((st == nil) ||
			(((!pairp(alTail(st))) || alEq(alHead(alTail(st)), alSym("only"))) &&
				(alVecRef(alHead(st), 2) == 0))) {
			return nil
		} else {
			return xaAirOptGvnPredsOkP(alTail(preds), exitM)
		}
	}
}

// Zero-alloc check: true if any predecessor in `preds` is folded-dead or an `'only` jump to another block.
// local
func xaAirOptGvnAnyDeadP(preds any, exitM any, bname any) bool {
	if (preds == nil) {
		return nil
	} else {
		st := alGet(exitM, alHead(preds))
		if ((!(st == nil)) && alTruthy(xaAirOptGvnEdgeDeadP(st, bname))) {
			return true
		} else {
			return xaAirOptGvnAnyDeadP(alTail(preds), exitM, bname)
		}
	}
}

// Resolves multi-predecessor GVN join in `xa-air-opt-gvn-in`, using zero-alloc fast path when no predecessor is folded-dead.
func xaAirOptGvnInMulti(preds any, exitM any, bname any) any {
	if (!(alTruthy(xaAirOptGvnAnyDeadP(preds, exitM, bname)))) {
		s0 := alGet(exitM, alHead(preds))
		if (s0 == nil) {
			return xaAirOptGvnAvEmpty()
		} else if (((!pairp(alTail(s0))) || alEq(alHead(alTail(s0)), alSym("only"))) &&
			(alVecRef(alHead(s0), 2) == 0)) {
			return xaAirOptGvnAvEmpty()
		} else if (!(alTruthy(xaAirOptGvnPredsOkP(alTail(preds), exitM)))) {
			return xaAirOptGvnAvEmpty()
		} else {
			return xaAirOptGvnInRest(alTail(preds), exitM, bname, xaAirOptGvnInEdge(s0, bname))
		}
	} else {
		lp := xaAirOptGvnLivePreds(preds, exitM, bname, nil, nil)
		if alEq(lp, alSym("unknown")) {
			return xaAirOptGvnAvEmpty()
		} else if (alHead(lp) == nil) {
			return alSym("dead")
		} else {
			lps := alHead(lp)
			s0 := alGet(exitM, alHead(lps))
			av0 := func() any {
				if (alTail(lps) == nil) {
					return xaAirOptGvnInEdge(s0, bname)
				} else if (((!pairp(alTail(s0))) || alEq(alHead(alTail(s0)), alSym("only"))) &&
					(alVecRef(alHead(s0), 2) == 0)) {
					return xaAirOptGvnAvEmpty()
				} else if (!(alTruthy(xaAirOptGvnPredsOkP(alTail(lps), exitM)))) {
					return xaAirOptGvnAvEmpty()
				} else {
					return xaAirOptGvnInRest(alTail(lps), exitM, bname, xaAirOptGvnInEdge(s0, bname))
				}
			}()
			if alTruthy(alTail(lp)) {
				return xaAirOptGvnOnlyVpreds(av0)
			} else {
				return av0
			}
		}
	}
}

// True when `facts` carries `(kind <str>)` with `<str>` matching `k` or any typed-vec/strbuf kind (`k` = nil).
// local
func xaAirOptSrKindMatchP(facts any, wantStr any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) && alEqual(alHead(alHead(facts)), "kind") && pairp(alTail(alHead(facts)))) {
		k := nth(1, alHead(facts))
		if alTruthy(func() any {
			if alTruthy(wantStr) {
				return alEqual(k, "string")
			} else {
				return (alEqual(k, "i64-vec") ||
					alEqual(k, "f64-vec") ||
					alEqual(k, "i32-vec") ||
					alEqual(k, "f32-vec") ||
					alEqual(k, "u8-vec") ||
					alEqual(k, "strbuf"))
			}
		}()) {
			return true
		} else {
			return xaAirOptSrKindMatchP(alTail(facts), wantStr)
		}
	} else {
		return xaAirOptSrKindMatchP(alTail(facts), wantStr)
	}
}

// True when an `l.load` reads a `val`-typed string byte length (offset 6) or packed-vec/strbuf length (offset 3), proving fit61.
func xaAirOptLSrLenLoadFit61P(args any, valtbl any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				pairp(alTail(args)),
				func() any {
					return alAnd(
						pairp(alTail(alTail(args))),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i")),
								func() any {
									return func() any {
										off := xaAirVOpArg1(nth(2, args))
										return alAnd(
											(alEqual(off, 6) || alEqual(off, 3)),
											func() any {
												return alAnd(
													alEq(xaAirVOpTag(alHead(alTail(args))), alSym("var")),
													func() any {
														return alAnd(
															alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")),
															func() any {
																return alAnd(
																	xaAirVTypeIsP(xaAirVOpArg1(alHead(args)), "i64"),
																	func() any {
																		return func() any {
																			ve := xaAirVValEntry(xaAirVOpArg1(alHead(alTail(args))), valtbl)
																			return alAnd(
																				(!(ve == nil)),
																				func() any {
																					return alAnd(
																						xaAirVTypeIsP(nth(1, ve), "val"),
																						func() any {
																							return xaAirOptSrKindMatchP(nth(2, ve), alEqual(off, 6))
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

// True when comparison `attrs` contains only nil or `(k0/k1 ...)` hint pairs (excluding CT-taint or special attrs).
func xaAirOptLSrCmpAttrsOkP(attrs any) any {
	if (attrs == nil) {
		return true
	} else if (!pairp(attrs)) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		alTruthy(func() any {
			k := alStr(alHead(alHead(attrs)))
			return (alEqual(k, "k0") || alEqual(k, "k1"))
		}())) {
		return xaAirOptLSrCmpAttrsOkP(alTail(attrs))
	} else {
		return nil
	}
}

// Collects single-result `(l.shl _ (i 3))` dst vars in `insts[i..n)` into `shl-m` (tests `(i 3)` before `str`).
// local
func xaAirOptShl3DefsInsts(insts []any, i int64, n int64, shlM any) any {
	if (i >= n) {
		return shlM
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		return xaAirOptShl3DefsInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if (pairp(args) &&
					pairp(alTail(args)) &&
					(alTail(alTail(args)) == nil) &&
					alEq(xaAirVOpTag(alHead(alTail(args))), alSym("imm-i")) &&
					(xaAirVOpArg1(alHead(alTail(args))) == 3) &&
					alTruthy(func() any {
						op0 := xaAirInstOp(ins)
						return alEqual(func() any { if stringp(op0) { return op0 }; return alStr(op0) }(), "l.shl")
					}()) &&
					pairp(xaAirInstDsts(ins)) &&
					(alTail(xaAirInstDsts(ins)) == nil)) {
					d := xaAirVDstName(alHead(xaAirInstDsts(ins)))
					return alPut(shlM, d, d)
				} else {
					return shlM
				}
			}(),
		)
	}
}

// Collects all `(l.shl _ (i 3))` dst vars across `blocks[b..nb)` into `shl-m` (empty map => zero further work).
// local
func xaAirOptShl3DefsBlks(blocks []any, b int64, nb int64, shlM any) any {
	if (b >= nb) {
		return shlM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptShl3DefsBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			xaAirOptShl3DefsInsts(insts, 0, alLen(insts), shlM),
		)
	}
}

// Collects `(l.fix.word (var s))` dsts where `s` is in `shl-m` into `fw-m` (`fw -> s`).
// local
func xaAirOptShl3FwInsts(insts []any, i int64, n int64, shlM any, fwM any) any {
	if (i >= n) {
		return fwM
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		return xaAirOptShl3FwInsts(
			insts,
			alWrap((i + 1)),
			n,
			shlM,
			func() any {
				if (pairp(args) &&
					(alTail(args) == nil) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
					alHas(shlM, xaAirVOpArg1(alHead(args))) &&
					alTruthy(func() any {
						op0 := xaAirInstOp(ins)
						return alEqual(func() any { if stringp(op0) { return op0 }; return alStr(op0) }(), "l.fix.word")
					}()) &&
					pairp(xaAirInstDsts(ins)) &&
					(alTail(xaAirInstDsts(ins)) == nil)) {
					return alPut(fwM, xaAirVDstName(alHead(xaAirInstDsts(ins))), xaAirVOpArg1(alHead(args)))
				} else {
					return fwM
				}
			}(),
		)
	}
}

// Walks `blocks[b..nb)` collecting `l.fix.word` wrappers of watched `l.shl _ 3` vars.
// local
func xaAirOptShl3FwBlks(blocks []any, b int64, nb int64, shlM any, fwM any) any {
	if (b >= nb) {
		return fwM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptShl3FwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			shlM,
			xaAirOptShl3FwInsts(insts, 0, alLen(insts), shlM, fwM),
		)
	}
}

// Collects `(l.val.bits (var fw))` dsts where `fw` is in `fw-m` into `watch-m` (`vb -> shl-root`).
// local
func xaAirOptShl3VbInsts(insts []any, i int64, n int64, fwM any, watchM any) any {
	if (i >= n) {
		return watchM
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		return xaAirOptShl3VbInsts(
			insts,
			alWrap((i + 1)),
			n,
			fwM,
			func() any {
				if (pairp(args) &&
					(alTail(args) == nil) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
					alHas(fwM, xaAirVOpArg1(alHead(args))) &&
					alTruthy(func() any {
						op0 := xaAirInstOp(ins)
						return alEqual(func() any { if stringp(op0) { return op0 }; return alStr(op0) }(), "l.val.bits")
					}()) &&
					pairp(xaAirInstDsts(ins)) &&
					(alTail(xaAirInstDsts(ins)) == nil)) {
					return alPut(watchM, xaAirVDstName(alHead(xaAirInstDsts(ins))), alGet(fwM, xaAirVOpArg1(alHead(args))))
				} else {
					return watchM
				}
			}(),
		)
	}
}

// Walks `blocks[b..nb)` adding `l.val.bits` results of `fw-m` into `watch-m`.
// local
func xaAirOptShl3VbBlks(blocks []any, b int64, nb int64, fwM any, watchM any) any {
	if (b >= nb) {
		return watchM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptShl3VbBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			fwM,
			xaAirOptShl3VbInsts(insts, 0, alLen(insts), fwM, watchM),
		)
	}
}

// Merges `ks` from `src-m` into `dst-m`.
// local
func xaAirOptShl3MergeM(ks any, srcM any, dstM any) any {
	if (ks == nil) {
		return dstM
	} else {
		return xaAirOptShl3MergeM(alTail(ks), srcM, alPut(dstM, alHead(ks), alGet(srcM, alHead(ks))))
	}
}

// Marks `bad[watch[v]] = t` for any watched `(var v)` in flat operand list `ops`.
// local
func xaAirOptShl3TaintFlat(ops any, watchM any, bad any) any {
	if (ops == nil) {
		return bad
	} else {
		a := alHead(ops)
		return xaAirOptShl3TaintFlat(
			alTail(ops),
			watchM,
			func() any {
				if alEq(xaAirVOpTag(a), alSym("var")) {
					root := alGet(watchM, xaAirVOpArg1(a))
					if (root == nil) {
						return bad
					} else {
						return alPut(bad, root, true)
					}
				} else {
					return bad
				}
			}(),
		)
	}
}

// Marks `bad[watch[v]] = t` for any watched variable in `ops` (including `blk-ref`/`sw-arm` args).
// local
func xaAirOptShl3TaintOps(ops any, watchM any, bad any) any {
	if (ops == nil) {
		return bad
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		return xaAirOptShl3TaintOps(
			alTail(ops),
			watchM,
			func() any {
				if alEq(tg, alSym("var")) {
					root := alGet(watchM, xaAirVOpArg1(a))
					if (root == nil) {
						return bad
					} else {
						return alPut(bad, root, true)
					}
				} else if alEq(tg, alSym("blk-ref")) {
					return xaAirOptShl3TaintFlat(xaAirVOpArg2(a), watchM, bad)
				} else if (alEq(tg, alSym("sw-arm")) && pairp(xaAirVOpArg2(a))) {
					return xaAirOptShl3TaintFlat(xaAirVOpArg2(xaAirVOpArg2(a)), watchM, bad)
				} else {
					return bad
				}
			}(),
		)
	}
}

// True when operand list `ops` (including nested `blk-ref`/`sw-arm` args) mentions any key of `watch-m`.
// local
func xaAirOptShl3AnyWatchedFlatP(ops any, watchM any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alHas(watchM, xaAirVOpArg1(alHead(ops)))) {
		return true
	} else {
		return xaAirOptShl3AnyWatchedFlatP(alTail(ops), watchM)
	}
}

// Checks flat and `blk-ref`/`sw-arm` instruction operands against `watch-m`.
// local
func xaAirOptShl3AnyWatchedP(ops any, watchM any) any {
	if (ops == nil) {
		return nil
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if (alEq(tg, alSym("var")) && alHas(watchM, xaAirVOpArg1(a))) {
			return true
		} else if (alEq(tg, alSym("blk-ref")) && alTruthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(a), watchM))) {
			return true
		} else if (alEq(tg, alSym("sw-arm")) &&
			pairp(xaAirVOpArg2(a)) &&
			alTruthy(xaAirOptShl3AnyWatchedFlatP(xaAirVOpArg2(xaAirVOpArg2(a)), watchM))) {
			return true
		} else {
			return xaAirOptShl3AnyWatchedP(alTail(ops), watchM)
		}
	}
}

// Taints any watched `shl3` root that has a live non-comparison use in `insts[i..n)` (fast-skips unwatched insts).
// local
func xaAirOptShl3BadInsts(insts []any, i int64, n int64, shlM any, watchM any, fwM any, bad any) any {
	if (i >= n) {
		return bad
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirOptShl3AnyWatchedP(args, watchM)))) {
			return xaAirOptShl3BadInsts(insts, alWrap((i + 1)), n, shlM, watchM, fwM, bad)
		} else {
			op0 := xaAirInstOp(ins)
			op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
			ds := xaAirInstDsts(ins)
			if ((alEqual(op, "l.eq") ||
					alEqual(op, "l.ne") ||
					alEqual(op, "l.lt") ||
					alEqual(op, "l.le") ||
					alEqual(op, "l.gt") ||
					alEqual(op, "l.ge")) &&
				alTruthy(xaAirOptLSrCmpAttrsOkP(xaAirInstAttrs(ins)))) {
				return xaAirOptShl3BadInsts(
					insts,
					alWrap((i + 1)),
					n,
					shlM,
					watchM,
					fwM,
					func() any { if (alLen(fwM) == 0) { return bad }; return xaAirOptShl3TaintFlat(args, fwM, bad) }(),
				)
			} else if (alEqual(op, "l.fix.word") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				pairp(args) &&
				(alTail(args) == nil) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(shlM, xaAirVOpArg1(alHead(args)))) {
				return xaAirOptShl3BadInsts(insts, alWrap((i + 1)), n, shlM, watchM, fwM, bad)
			} else if (alEqual(op, "l.val.bits") &&
				pairp(ds) &&
				(alTail(ds) == nil) &&
				pairp(args) &&
				(alTail(args) == nil) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(fwM, xaAirVOpArg1(alHead(args)))) {
				return xaAirOptShl3BadInsts(insts, alWrap((i + 1)), n, shlM, watchM, fwM, bad)
			} else {
				return xaAirOptShl3BadInsts(
					insts,
					alWrap((i + 1)),
					n,
					shlM,
					watchM,
					fwM,
					xaAirOptShl3TaintOps(args, watchM, bad),
				)
			}
		}
	}
}

// Walks `blocks[b..nb)` tainting watched `shl3` roots that have any non-comparison live use.
// local
func xaAirOptShl3BadBlks(blocks []any, b int64, nb int64, shlM any, watchM any, fwM any, bad any) any {
	if (b >= nb) {
		return bad
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		b1 := func() any { if (tm == nil) { return bad }; return xaAirOptShl3TaintOps(xaAirTermArgs(tm), watchM, bad) }()
		insts := xaAirBlkInsts(blk)
		return xaAirOptShl3BadBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			shlM,
			watchM,
			fwM,
			xaAirOptShl3BadInsts(insts, 0, alLen(insts), shlM, watchM, fwM, b1),
		)
	}
}

// Builds the compact O(1) `shl3` bad-use map once per function (returns `(cons t bad-m)` or nil when no `l.shl _ 3`).
func xaAirOptShl3BuildBad(blocks []any) any {
	nb := alLen(blocks)
	shlM := xaAirOptShl3DefsBlks(blocks, 0, nb, map[any]any{})
	if (alLen(shlM) == 0) {
		return nil
	} else {
		fwM := xaAirOptShl3FwBlks(blocks, 0, nb, shlM, map[any]any{})
		w0 := func() any { if (alLen(fwM) == 0) { return shlM }; return xaAirOptShl3MergeM(mapKeys(fwM), fwM, shlM) }()
		watchM := func() any { if (alLen(fwM) == 0) { return w0 }; return xaAirOptShl3VbBlks(blocks, 0, nb, fwM, w0) }()
		return alCons(true, xaAirOptShl3BadBlks(blocks, 0, nb, shlM, watchM, fwM, map[any]any{}))
	}
}

// O(1) check: true when `vn` has zero live non-comparison uses in `bad` (`(cons t bad-m)`).
// local
func xaAirOptShl3OkP(bad any, vn any) any {
	return (pairp(bad) && (!(alHas(alTail(bad), vn))))
}

// Checks whether an operand is `(l.shl x 3)` in `def-m` (returns `(list vn x)` or nil; zero block scans).
// local
func xaAirOptLSrShl3Cand(opnd any, defM any, valtbl any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		vn := xaAirVOpArg1(opnd)
		d := alGet(defM, vn)
		if (pairp(d) &&
			alEq(alHead(d), alSym("shl")) &&
			(nth(2, d) == 3) &&
			alTruthy(xaAirVTypeIsP(xaAirVOpType(nth(1, d), valtbl), "i64"))) {
			return []any{vn, nth(1, d)}
		} else {
			return nil
		}
	}
}

// Exact mathematical `floor(c / 8)` for any 64-bit signed integer `c`, independent of `/` truncation direction.
// local
func xaAirOptFloorDiv8(c any) any {
	q := alDiv(c, 8)
	if ((q * 8) > c) {
		return (q - 1)
	} else {
		return q
	}
}

// Evaluates `(l.cmp (l.shl x 3) C)` or `(l.cmp (l.shl x 3) (l.shl y 3))` once `bad` is resolved.
// local
func xaAirOptLSrCmpShl3Eval(opstr any, c0 any, c1 any, ca any, cb any, fit61M any, valtbl any, bad any) any {
	s0 := func() any { if ((!(c0 == nil)) && alTruthy(xaAirOptShl3OkP(bad, alHead(c0)))) { return alCons(alHead(alTail(c0)), xaAirOptLOpFit61P(alHead(alTail(c0)), fit61M, valtbl)) }; return nil }()
	s1 := func() any { if ((!(c1 == nil)) && alTruthy(xaAirOptShl3OkP(bad, alHead(c1)))) { return alCons(alHead(alTail(c1)), xaAirOptLOpFit61P(alHead(alTail(c1)), fit61M, valtbl)) }; return nil }()
	if ((!(s0 == nil)) &&
		(!(cb == nil)) &&
		numberp(alTail(cb)) &&
		(!f64p(alTail(cb))) &&
		alTruthy(xaAirOptKbWordP(alTail(cb)))) {
		c := alTail(cb)
		if (!(alMod(c, 8) == 0)) {
			q := xaAirOptFloorDiv8(c)
			if alEqual(opstr, "l.eq") {
				return alCons(alSym("const"), nil)
			} else if alEqual(opstr, "l.ne") {
				return alCons(alSym("const"), true)
			} else if (!alTruthy(alTail(s0))) {
				return nil
			} else if (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le")) {
				return []any{alSym("cmp"), "l.le", alHead(s0), []any{alSym("imm-i"), q}}
			} else {
				return []any{alSym("cmp"), "l.gt", alHead(s0), []any{alSym("imm-i"), q}}
			}
		} else if alTruthy(alTail(s0)) {
			return []any{alSym("cmp"), opstr, alHead(s0), []any{alSym("imm-i"), alDiv(c, 8)}}
		} else {
			return nil
		}
	} else if ((!(s1 == nil)) &&
		(!(ca == nil)) &&
		numberp(alTail(ca)) &&
		(!f64p(alTail(ca))) &&
		alTruthy(xaAirOptKbWordP(alTail(ca)))) {
		c := alTail(ca)
		if (!(alMod(c, 8) == 0)) {
			q := xaAirOptFloorDiv8(c)
			if alEqual(opstr, "l.eq") {
				return alCons(alSym("const"), nil)
			} else if alEqual(opstr, "l.ne") {
				return alCons(alSym("const"), true)
			} else if (!alTruthy(alTail(s1))) {
				return nil
			} else if (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le")) {
				return []any{alSym("cmp"), "l.lt", []any{alSym("imm-i"), q}, alHead(s1)}
			} else {
				return []any{alSym("cmp"), "l.ge", []any{alSym("imm-i"), q}, alHead(s1)}
			}
		} else if alTruthy(alTail(s1)) {
			return []any{alSym("cmp"), opstr, []any{alSym("imm-i"), alDiv(c, 8)}, alHead(s1)}
		} else {
			return nil
		}
	} else if ((!(s0 == nil)) && alTruthy(alTail(s0)) && (!(s1 == nil)) && alTruthy(alTail(s1))) {
		return []any{alSym("cmp"), opstr, alHead(s0), alHead(s1)}
	} else {
		return nil
	}
}

// Lazily builds `shl3` bad-use table ONLY when a signed/equality compare actually has an `(l.shl x 3)` operand,
// returning `nil` (no hit, zero scans) or `(cons ndef res)` with `"!shl3!"` cached in `ndef`.
func xaAirOptLSrCmpShl3(opstr any, a0 any, a1 any, ca any, cb any, attrs any, defM any, fit61M any, valtbl any, blocks any) any {
	c0 := xaAirOptLSrShl3Cand(a0, defM, valtbl)
	c1 := xaAirOptLSrShl3Cand(a1, defM, valtbl)
	if (((c0 == nil) && (c1 == nil)) ||
		((cb == nil) && (ca == nil) && ((c0 == nil) || (c1 == nil))) ||
		(!alTruthy(xaAirOptLSrCmpAttrsOkP(attrs))) ||
		(!(alEqual(opstr, "l.eq") ||
			alEqual(opstr, "l.ne") ||
			alEqual(opstr, "l.lt") ||
			alEqual(opstr, "l.le") ||
			alEqual(opstr, "l.gt") ||
			alEqual(opstr, "l.ge")))) {
		return nil
	} else {
		bad0 := alGet(defM, "!shl3!")
		bad := func() any { if (bad0 == nil) { return xaAirOptShl3BuildBad(blocks) }; return bad0 }()
		ndef := func() any { if ((bad0 == nil) && (!(bad == nil))) { return alPut(defM, "!shl3!", bad) }; return defM }()
		res := func() any { if (bad == nil) { return nil }; return xaAirOptLSrCmpShl3Eval(opstr, c0, c1, ca, cb, fit61M, valtbl, bad) }()
		if ((res == nil) && alEq(ndef, defM)) {
			return nil
		} else {
			return alCons(ndef, res)
		}
	}
}

// Collapses a `br` terminator whose true and false `blk-ref` targets are identical into `(jump target)`.
func xaAirOptCollapseSameBr(term any) any {
	if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "br")) {
		args := xaAirTermArgs(term)
		if (pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args))) &&
			alEqual(nth(1, args), nth(2, args))) {
			return xaAirMkTerm("jump", []any{nth(1, args)}, xaAirTermSrc(term), xaAirTermAttrs(term))
		} else {
			return term
		}
	} else {
		return term
	}
}

// True when `srng` proves `i64` variable `vn` lies within signed 61-bit range `[-2^60, 2^60 - 1]`.
func xaAirOptDpSrngFit61P(vn any, srng any) any {
	r := alGet(srng, vn)
	return (pairp(r) &&
		(!(alHead(r) == nil)) &&
		(!(alTail(r) == nil)) &&
		(alHead(r) >= -1152921504606846976) &&
		(alTail(r) <= 1152921504606846975))
}

// Matches `shl3` comparison rewrite inside dom-prop using `ptr-m` (`shl3:` entries), lazily building `bad` on first hit.
func xaAirOptDpCmpShl3(op any, a0 any, a1 any, attrs any, ptrM any, blocks any) any {
	if ((alLen(ptrM) == 0) ||
		(!(alLen(op) == 4)) ||
		(!alTruthy(xaAirOptLSrCmpAttrsOkP(attrs))) ||
		(!(alEqual(op, "l.eq") ||
			alEqual(op, "l.ne") ||
			alEqual(op, "l.lt") ||
			alEqual(op, "l.le") ||
			alEqual(op, "l.gt") ||
			alEqual(op, "l.ge")))) {
		return nil
	} else {
		v0 := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaAirVOpArg1(a0) }; return nil }()
		v1 := func() any { if alEq(xaAirVOpTag(a1), alSym("var")) { return xaAirVOpArg1(a1) }; return nil }()
		x0 := func() any { if (v0 == nil) { return nil }; return alGet(ptrM, alCat("shl3:", v0)) }()
		x1 := func() any { if (v1 == nil) { return nil }; return alGet(ptrM, alCat("shl3:", v1)) }()
		if ((x0 == nil) && (x1 == nil)) {
			return nil
		} else {
			bad0 := alGet(ptrM, "!shl3!")
			bad := func() any { if (bad0 == nil) { return xaAirOptShl3BuildBad(blocks) }; return bad0 }()
			if ((!(x0 == nil)) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				alTruthy(func() any {
					c := xaAirVOpArg1(a1)
					return alAnd(
						numberp(c),
						func() any {
							return alAnd(
								(!f64p(c)),
								func() any {
									return alAnd(xaAirOptKbWordP(c), func() any { return (alMod(c, 8) == 0) })
								},
							)
						},
					)
				}()) &&
				alTruthy(xaAirOptShl3OkP(bad, v0))) {
				return []any{op, []any{alSym("var"), x0}, []any{alSym("imm-i"), alDiv(xaAirVOpArg1(a1), 8)}}
			} else if ((!(x1 == nil)) &&
				alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				alTruthy(func() any {
					c := xaAirVOpArg1(a0)
					return alAnd(
						numberp(c),
						func() any {
							return alAnd(
								(!f64p(c)),
								func() any {
									return alAnd(xaAirOptKbWordP(c), func() any { return (alMod(c, 8) == 0) })
								},
							)
						},
					)
				}()) &&
				alTruthy(xaAirOptShl3OkP(bad, v1))) {
				return []any{op, []any{alSym("imm-i"), alDiv(xaAirVOpArg1(a0), 8)}, []any{alSym("var"), x1}}
			} else if ((!(x0 == nil)) &&
				(!(x1 == nil)) &&
				alTruthy(xaAirOptShl3OkP(bad, v0)) &&
				alTruthy(xaAirOptShl3OkP(bad, v1))) {
				return []any{op, []any{alSym("var"), x0}, []any{alSym("var"), x1}}
			} else {
				return nil
			}
		}
	}
}

// Tracks `hdr:`, `sub:`, `shl3:` keys in dom-prop `ptr-m` and `val`-typed length-load `[0, 2^60-1]` intervals in `srng`.
func xaAirOptDpTrackI64(d0 any, op any, args any, valtbl any, ptrM any, srng any) any {
	if (alEqual(op, "l.load") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "i64") &&
		alEq(xaAirVOpTag(alHead(alTail(args))), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i"))) {
		v := xaAirVOpArg1(alHead(alTail(args)))
		rv := xaAirOptDpRefGet(v, ptrM)
		off := xaAirVOpArg1(nth(2, args))
		if (!(alTruthy(xaAirVTypeIsP(xaAirVValType(v, valtbl), "val")))) {
			return nil
		} else if alEqual(off, -5) {
			return alCons(alPut(ptrM, alCat("hdr:", d0), rv), srng)
		} else if (alEqual(off, 3) &&
			(((alLen(ptrM) > 0) && (alHas(ptrM, alCat("s104:", v)) || alHas(ptrM, alCat("s104:", rv)))) ||
				alTruthy(xaAirOptLSrLenLoadFit61P(args, valtbl)))) {
			return alCons(ptrM, alPut(srng, d0, alCons(0, 1152921504606846975)))
		} else if (alEqual(off, 6) && alTruthy(xaAirOptLSrLenLoadFit61P(args, valtbl))) {
			return alCons(ptrM, alPut(srng, d0, alCons(0, 1152921504606846975)))
		} else {
			return nil
		}
	} else if (alEqual(op, "l.and") && (alLen(ptrM) > 0) && pairp(args) && pairp(alTail(args))) {
		a := alHead(args)
		b := alHead(alTail(args))
		ta := xaAirVOpTag(a)
		tb := xaAirVOpTag(b)
		hn := func() any {
			if (alEq(ta, alSym("var")) && alEq(tb, alSym("imm-i")) && alEqual(xaAirVOpArg1(b), 248)) {
				return xaAirVOpArg1(a)
			} else if (alEq(tb, alSym("var")) && alEq(ta, alSym("imm-i")) && alEqual(xaAirVOpArg1(a), 248)) {
				return xaAirVOpArg1(b)
			} else {
				return nil
			}
		}()
		v := func() any { if (hn == nil) { return nil }; return alGet(ptrM, alCat("hdr:", hn)) }()
		if (v == nil) {
			return nil
		} else {
			return alCons(alPut(ptrM, alCat("sub:", d0), v), srng)
		}
	} else if (alEqual(op, "l.shl") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEq(xaAirVOpTag(alHead(alTail(args))), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(alHead(alTail(args))), 3) &&
		alTruthy(xaAirOptDpSrngFit61P(xaAirVOpArg1(alHead(args)), srng))) {
		return alCons(alPut(ptrM, alCat("shl3:", d0), xaAirVOpArg1(alHead(args))), srng)
	} else {
		return nil
	}
}

// Records `s104:<v>` in dom-prop `ptr-m` along the edge where `(hdr & 248)` equals a fixed-length vector subtag.
func xaAirOptDpSub104Edge(cinfo any, ptrM any) any {
	if ((alLen(ptrM) == 0) || (!pairp(cinfo))) {
		return ptrM
	} else {
		a := nth(1, cinfo)
		b := nth(2, cinfo)
		ta := xaAirVOpTag(a)
		tb := xaAirVOpTag(b)
		sn := func() any {
			if (alEq(ta, alSym("var")) &&
				alEq(tb, alSym("imm-i")) &&
				alTruthy(xaAirOptDpVecSubtagP(xaAirVOpArg1(b)))) {
				return xaAirVOpArg1(a)
			} else if (alEq(tb, alSym("var")) &&
				alEq(ta, alSym("imm-i")) &&
				alTruthy(xaAirOptDpVecSubtagP(xaAirVOpArg1(a)))) {
				return xaAirVOpArg1(b)
			} else {
				return nil
			}
		}()
		v := func() any { if (sn == nil) { return nil }; return alGet(ptrM, alCat("sub:", sn)) }()
		if (v == nil) {
			return ptrM
		} else {
			return alPut(ptrM, alCat("s104:", v), true)
		}
	}
}

// True when `blks[b..nb)` has a post-DCE empty `(jump _)` passthrough or same-target `(br _ T T)` worth cascading.
func xaAirOptLCanCascadeP(blks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) &&
			alTruthy(func() any {
				top := alStr(xaAirTermOp(tm))
				return alOr(
					((alLen(xaAirBlkInsts(blk)) == 0) && alEqual(top, "jump")),
					func() any {
						return alAnd(
							alEqual(top, "br"),
							func() any {
								return func() any {
									as := xaAirTermArgs(tm)
									return (pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as))) && alEqual(nth(1, as), nth(2, as)))
								}()
							},
						)
					},
				)
			}())) {
			return true
		} else {
			return xaAirOptLCanCascadeP(blks, alWrap((b + 1)), nb)
		}
	}
}

// Runs up to `rem` quick post-DCE jump-thread/prune/DCE cleanup rounds to cascade collapsed dead-branch blocks.
func xaAirOptLPostDceCascade(blks any, blkidx any, chg any, hasHnd any, hasHcase any, rem int64) any {
	if (rem <= 0) {
		return []any{blks, blkidx, chg}
	} else {
		tr := xaAirOptLJumpThreadCoreOpt(blks, hasHcase)
		if (alTail(tr) == nil) {
			return []any{blks, blkidx, chg}
		} else {
			pr := xaAirOptPruneUnreachableWithRpo(alHead(tr), blkidx, nil)
			dr := xaAirOptDceAfterPrune(pr, alOr(hasHnd, func() any { return hasHcase }))
			return xaAirOptLPostDceCascade(alHead(dr), nth(1, pr), true, hasHnd, hasHcase, alWrap((rem - 1)))
		}
	}
}

// True when `v` is an exact signed 32-bit integer immediate encodable in x86-64 `tc_store_imm` (op 150).
// local
func xaBeX64OvfI32P(v any) any {
	return (numberp(v) && (!f64p(v)) && (v >= -2147483648) && (v <= 2147483647))
}

// Delete any `[rbp+k]` entry in `m` whose 8-byte range overlaps `[off, off+8)`.
// local
func xaBeX64OvfDelOverlap(keys any, off any, m any) any {
	if (keys == nil) {
		return m
	} else {
		k := alHead(keys)
		d := alWrap((k - off))
		return xaBeX64OvfDelOverlap(
			alTail(keys),
			off,
			func() any { if ((d > -8) && (d < 8)) { return alDel(m, k) }; return m }(),
		)
	}
}

// Collect all local label definitions `(0 lbl)` in `xs` into map `defs`.
// local
func xaBeX64OvfCollectDefs(xs any, defs any) any {
	if (xs == nil) {
		return defs
	} else {
		ins := alHead(xs)
		return xaBeX64OvfCollectDefs(
			alTail(xs),
			func() any { if (alHead(ins) == 0) { return alPut(defs, nth(1, ins), true) }; return defs }(),
		)
	}
}

// True when `(7 tgt)` or `(9 tgt)` targets an external symbol that never reads `r11` as a live input.
func xaBeX64R11ExtClobberP(tgt any, defs any) any {
	return (stringp(tgt) &&
		(!(alHas(defs, tgt))) &&
		(!(alEqual(tgt, "rt_tail_guard"))) &&
		(!(alEqual(tgt, "rt_tail_guard_chk"))) &&
		(stringFind(tgt, "_r11", 0) < 0))
}

// True when `r11` (scratch reg 11) is provably dead at the head of `xs` (overwritten or clobbered before any read).
// local
func xaBeX64R11DeadAtP(xs any, defs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 2) && (nth(1, ins) == 11) && (!(nth(2, ins) == 11))) {
			return true
		} else if ((op == 1) && (nth(1, ins) == 11) && (!(nth(2, ins) == 11))) {
			return true
		} else if (((op == 4) || (op == 70)) && (nth(1, ins) == 11)) {
			return true
		} else if (op == 21) {
			return true
		} else if ((op == 9) || (op == 7)) {
			return xaBeX64R11ExtClobberP(nth(1, ins), defs)
		} else if ((op == 150) ||
			((op == 1) && (!(nth(2, ins) == 11))) ||
			((op == 2) && (!(nth(1, ins) == 11)) && (!(nth(2, ins) == 11))) ||
			((op == 4) && (!(nth(1, ins) == 11))) ||
			((op == 70) && (!(nth(1, ins) == 11))) ||
			((op == 71) && (!(nth(2, ins) == 11))) ||
			((op == 3) && (!(nth(1, ins) == 11)) && (!(nth(3, ins) == 11))) ||
			((op == 137) && (!(nth(1, ins) == 11))) ||
			((op == 31) && (!(nth(1, ins) == 11))) ||
			((op == 10) && (!(nth(1, ins) == 11)))) {
			return xaBeX64R11DeadAtP(alTail(xs), defs)
		} else {
			return nil
		}
	}
}

// Collect consecutive `(71 tc-off 11)` stores into `tc[512..]` at the head of `xs`, returning `(rev-offs . rest)`.
// local
func xaBeX64OvfTakeR11Tcstores(xs any, acc any) any {
	if (pairp(xs) &&
		alTruthy(func() any {
			ins := alHead(xs)
			return ((alHead(ins) == 71) && (nth(1, ins) >= 512) && (nth(2, ins) == 11))
		}())) {
		return xaBeX64OvfTakeR11Tcstores(alTail(xs), alCons(nth(1, alHead(xs)), acc))
	} else {
		return alCons(acc, xs)
	}
}

// Emit `(150 tc-off imm)` for each offset in reversed `offs`, prepending onto `acc`.
// local
func xaBeX64OvfEmitImm150s(offs any, imm any, acc any) any {
	if (offs == nil) {
		return acc
	} else {
		return xaBeX64OvfEmitImm150s(alTail(offs), imm, alCons([]any{150, alHead(offs), imm}, acc))
	}
}

// Fail-closed check: true only when `ins` cannot modify `rbp` (reg 5), escape a frame address, or store into `[rbp-k]`.
// local
func xaBeX64OvfSlotSafeP(op any, ins any) any {
	u := xaBeX64LvScRwMask(ins, 0)
	if ((op == 2) && (nth(2, ins) == 5)) {
		return (!(nth(1, ins) == 5))
	} else if ((u >= 0) && ((u & 32) == 0)) {
		return true
	} else if ((op == 75) ||
		(op == 82) ||
		(op == 83) ||
		(op == 85) ||
		(op == 86) ||
		(op == 87) ||
		(op == 88) ||
		(op == 89) ||
		(op == 90) ||
		(op == 91) ||
		(op == 94) ||
		(op == 99) ||
		(op == 100) ||
		(op == 101) ||
		(op == 102) ||
		(op == 116) ||
		(op == 117) ||
		(op == 118) ||
		(op == 119) ||
		(op == 152) ||
		(op == 168) ||
		(op == 179) ||
		(op == 180) ||
		(op == 181) ||
		(op == 184) ||
		(op == 185) ||
		(op == 186) ||
		(op == 191) ||
		(op == 192) ||
		(op == 193) ||
		(op == 194) ||
		(op == 195) ||
		((op >= 198) && (op <= 206)) ||
		(op == 208) ||
		(op == 209) ||
		((op >= 212) && (op <= 226)) ||
		(op == 262) ||
		(op == 264) ||
		(op == 265)) {
		return true
	} else if ((op == 79) || (op == 81) || (op == 92) || (op == 95) || (op == 97) || (op == 114)) {
		return (!(nth(2, ins) == 5))
	} else if ((op == 57) ||
		(op == 58) ||
		(op == 63) ||
		(op == 64) ||
		(op == 65) ||
		(op == 66) ||
		(op == 67) ||
		(op == 80) ||
		(op == 84) ||
		(op == 93) ||
		(op == 137) ||
		(op == 138) ||
		(op == 183) ||
		(op == 207) ||
		(op == 238)) {
		return (!(nth(1, ins) == 5))
	} else {
		return nil
	}
}

// Straight-line scan folding caller `(2 11 5 off); (71 tc-off 11)+` directly into `(150 tc-off imm)+` when `[rbp+off]` holds `imm`.
// local
func xaBeX64FwdImmOvfLoop(xs any, safeSlotMin any, defs any, regM any, slotM any, acc any, chg any) any {
	if (xs == nil) {
		return alCons(func() any { if alTruthy(chg) { return reverse(acc) }; return nil }(), chg)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 2) && (nth(1, ins) == 11) && (nth(2, ins) == 5) && alHas(slotM, nth(3, ins))) {
			imm := alGet(slotM, nth(3, ins))
			tk := xaBeX64OvfTakeR11Tcstores(r1, nil)
			offs := alHead(tk)
			rest := alTail(tk)
			if (pairp(offs) && alTruthy(xaBeX64R11DeadAtP(rest, defs))) {
				return xaBeX64FwdImmOvfLoop(
					rest,
					safeSlotMin,
					defs,
					alDel(regM, 11),
					slotM,
					xaBeX64OvfEmitImm150s(reverse(offs), imm, acc),
					true,
				)
			} else {
				return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, alPut(regM, 11, imm), slotM, alCons(ins, acc), chg)
			}
		} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < 0) && (nth(2, ins) >= safeSlotMin)) {
			off := nth(2, ins)
			imm := nth(3, ins)
			sm0 := xaBeX64OvfDelOverlap(mapKeys(slotM), off, slotM)
			sm1 := func() any { if alTruthy(xaBeX64OvfI32P(imm)) { return alPut(sm0, off, imm) }; return sm0 }()
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, sm1, alCons(ins, acc), chg)
		} else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0) && (nth(2, ins) >= safeSlotMin)) {
			off := nth(2, ins)
			src := nth(3, ins)
			sm0 := xaBeX64OvfDelOverlap(mapKeys(slotM), off, slotM)
			sm1 := func() any { if alHas(regM, src) { return alPut(sm0, off, alGet(regM, src)) }; return sm0 }()
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, sm1, alCons(ins, acc), chg)
		} else if ((op == 4) && (!(nth(1, ins) == 4)) && (!(nth(1, ins) == 5))) {
			r := nth(1, ins)
			imm := nth(2, ins)
			rm1 := func() any { if alTruthy(xaBeX64OvfI32P(imm)) { return alPut(regM, r, imm) }; return alDel(regM, r) }()
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, rm1, slotM, alCons(ins, acc), chg)
		} else if ((op == 163) && (nth(1, ins) == nth(2, ins)) && (!(nth(1, ins) == 4)) && (!(nth(1, ins) == 5))) {
			return xaBeX64FwdImmOvfLoop(
				r1,
				safeSlotMin,
				defs,
				alPut(regM, nth(1, ins), 0),
				slotM,
				alCons(ins, acc),
				chg,
			)
		} else if ((op == 71) || (op == 150) || (((op == 3) || (op == 142)) && (!(nth(1, ins) == 5)))) {
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, regM, slotM, alCons(ins, acc), chg)
		} else if alTruthy(xaBeX64OvfSlotSafeP(op, ins)) {
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, map[any]any{}, slotM, alCons(ins, acc), chg)
		} else {
			return xaBeX64FwdImmOvfLoop(r1, safeSlotMin, defs, map[any]any{}, map[any]any{}, alCons(ins, acc), chg)
		}
	}
}

// Fold caller spilled-immediate overflow-arg loads directly into `(150 tc-off imm)` before dead-slot-stores runs.
func xaBeX64FwdImmOvfStores(ir any, safeSlotMin any) any {
	if ((ir == nil) || (safeSlotMin >= 0)) {
		return ir
	} else {
		defs := xaBeX64OvfCollectDefs(ir, map[any]any{})
		r := xaBeX64FwdImmOvfLoop(ir, safeSlotMin, defs, map[any]any{}, map[any]any{}, nil, nil)
		if alTruthy(alTail(r)) {
			return alHead(r)
		} else {
			return ir
		}
	}
}

// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `tc[512..]`.
// local
func xaBeX64TcOvfNoreturnP(lbl any) any {
	return (stringp(lbl) &&
		(!(alEqual(lbl, "rt_err_i64_msg"))) &&
		(((alLen(lbl) > 7) && alEqual(alSub(lbl, 0, 7), "rt_err_")) ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_prim_oob_val") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_fatal_str") ||
			alEqual(lbl, "rt_b_error")))
}

// Fail-closed allowlist: returns nil only when `ins` either leaves `rbp` (reg 5) untouched or accesses it via
// canonical prologue/epilogue (`push`/`pop`/`mov rbp,rsp`/`mov rsp,rbp`) or aligned 64-bit `[rbp-k]` load/store.
// local
func xaBeX64TcOvfBadRbpOpP(op any, ins any) any {
	u := xaBeX64LvScRwMask(ins, 0)
	return (!(alTruthy(func() any {
		if (alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			alEqual(ins, []any{1, 4, 5})) {
			return true
		} else if ((op == 2) && (nth(2, ins) == 5)) {
			return ((!(nth(1, ins) == 5)) && (nth(3, ins) < 0) && ((nth(3, ins) & 7) == 0))
		} else if ((op == 3) && (nth(1, ins) == 5)) {
			return ((!(nth(3, ins) == 5)) && (nth(2, ins) < 0) && ((nth(2, ins) & 7) == 0))
		} else if ((op == 142) && (nth(1, ins) == 5)) {
			return ((nth(2, ins) < 0) && ((nth(2, ins) & 7) == 0))
		} else if ((u >= 0) && ((u & 32) == 0)) {
			return true
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 20) ||
			(op == 21) ||
			(op == 51) ||
			(op == 52) ||
			(op == 54) ||
			(op == 55) ||
			(op == 68) ||
			(op == 75) ||
			(op == 82) ||
			(op == 83) ||
			(op == 85) ||
			(op == 86) ||
			(op == 87) ||
			(op == 88) ||
			(op == 89) ||
			(op == 90) ||
			(op == 91) ||
			(op == 94) ||
			(op == 99) ||
			(op == 100) ||
			(op == 101) ||
			(op == 102) ||
			(op == 116) ||
			(op == 117) ||
			(op == 118) ||
			(op == 119) ||
			(op == 152) ||
			(op == 168) ||
			(op == 179) ||
			(op == 180) ||
			(op == 181) ||
			(op == 184) ||
			(op == 185) ||
			(op == 186) ||
			(op == 191) ||
			(op == 192) ||
			(op == 193) ||
			(op == 194) ||
			(op == 195) ||
			((op >= 198) && (op <= 206)) ||
			(op == 208) ||
			(op == 209) ||
			((op >= 212) && (op <= 226)) ||
			(op == 243) ||
			(op == 244) ||
			(op == 262) ||
			(op == 264) ||
			(op == 265)) {
			return true
		} else if ((op == 18) ||
			(op == 19) ||
			(op == 57) ||
			(op == 58) ||
			(op == 63) ||
			(op == 64) ||
			(op == 65) ||
			(op == 66) ||
			(op == 67) ||
			(op == 80) ||
			(op == 84) ||
			(op == 93) ||
			(op == 96) ||
			(op == 98) ||
			(op == 115) ||
			(op == 137) ||
			(op == 138) ||
			(op == 151) ||
			(op == 183) ||
			(op == 207) ||
			(op == 238)) {
			return (!(nth(1, ins) == 5))
		} else if ((op == 17) ||
			(op == 79) ||
			(op == 81) ||
			(op == 92) ||
			(op == 95) ||
			(op == 97) ||
			(op == 114)) {
			return (!(nth(2, ins) == 5))
		} else if ((op == 29) || (op == 30) || (op == 69) || (op == 78) || (op == 139) || (op == 189)) {
			return ((!(nth(1, ins) == 5)) && (!(nth(2, ins) == 5)))
		} else {
			return nil
		}
	}())))
}

// Build CFG adjacency map `lbl -> succ-lbls` for local labels in `ir` to prove true acyclicity (cold-to-epilogue jumps ok).
// local
func xaBeX64TcOvfCfgBuild(xs any, curLbl any, defs any, succsM any) any {
	if (xs == nil) {
		return succsM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 0) {
			nlbl := nth(1, ins)
			sm1 := func() any { if (curLbl == nil) { return succsM }; return alPut(succsM, curLbl, alCons(nlbl, alGet(succsM, curLbl))) }()
			return xaBeX64TcOvfCfgBuild(r1, nlbl, defs, sm1)
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			sm1 := func() any { if ((!(curLbl == nil)) && alHas(defs, tgt)) { return alPut(succsM, curLbl, alCons(tgt, alGet(succsM, curLbl))) }; return succsM }()
			return xaBeX64TcOvfCfgBuild(r1, curLbl, defs, sm1)
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			sm1 := func() any { if ((!(curLbl == nil)) && alHas(defs, tgt)) { return alPut(succsM, curLbl, alCons(tgt, alGet(succsM, curLbl))) }; return succsM }()
			return xaBeX64TcOvfCfgBuild(r1, nil, defs, sm1)
		} else if ((op == 21) || (op == 9)) {
			return xaBeX64TcOvfCfgBuild(r1, nil, defs, succsM)
		} else {
			return xaBeX64TcOvfCfgBuild(r1, curLbl, defs, succsM)
		}
	}
}

// Iterative three-color DFS (1=gray, 2=black) verifying a local IR CFG has zero cycles.
// local
func xaBeX64TcOvfDfs(stk any, color any, succsM any) any {
	if (stk == nil) {
		return alCons(true, color)
	} else {
		top := alHead(stk)
		u := alHead(top)
		rem := alTail(top)
		if (rem == nil) {
			return xaBeX64TcOvfDfs(alTail(stk), alPut(color, u, 2), succsM)
		} else {
			v := alHead(rem)
			nstk := alCons(alCons(u, alTail(rem)), alTail(stk))
			vc := alGet(color, v)
			if alEqual(vc, 1) {
				return alCons(nil, color)
			} else if alEqual(vc, 2) {
				return xaBeX64TcOvfDfs(nstk, color, succsM)
			} else {
				return xaBeX64TcOvfDfs(alCons(alCons(v, alGet(succsM, v)), nstk), alPut(color, v, 1), succsM)
			}
		}
	}
}

// Run three-color cycle detection across all local labels in `ks`.
// local
func xaBeX64TcOvfAcyclicP(ks any, color any, succsM any) any {
	if (ks == nil) {
		return true
	} else if (!(alGet(color, alHead(ks)) == nil)) {
		return xaBeX64TcOvfAcyclicP(alTail(ks), color, succsM)
	} else {
		u := alHead(ks)
		r := xaBeX64TcOvfDfs([]any{alCons(u, alGet(succsM, u))}, alPut(color, u, 1), succsM)
		if (alHead(r) == nil) {
			return nil
		} else {
			return xaBeX64TcOvfAcyclicP(alTail(ks), alTail(r), succsM)
		}
	}
}

// Whole-function safety scan for acyclic call-free uncounted direct-TC overflow-arg reads; returns `(defs ref-lbls wr-cnt bad-slot)` or nil.
// local
func xaBeX64TcOvfScan(xs any, seenLbls any, refLbls any, wrCnt any, badSlot any, hasOvf any) any {
	if (xs == nil) {
		if alTruthy(hasOvf) {
			return []any{seenLbls, refLbls, wrCnt, badSlot}
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 53) || (op == 59) || (op == 60) || (op == 177) || (op == 178)) {
			return nil
		} else if ((op == 9) && (!(alTruthy(xaBeX64TcOvfNoreturnP(nth(1, ins)))))) {
			return nil
		} else if (((op == 71) || (op == 150)) && (nth(1, ins) >= 512)) {
			return nil
		} else if ((op == 70) && (nth(2, ins) == 0)) {
			return nil
		} else if alTruthy(xaBeX64TcOvfBadRbpOpP(op, ins)) {
			return nil
		} else if (op == 0) {
			return xaBeX64TcOvfScan(
				alTail(xs),
				alPut(seenLbls, nth(1, ins), true),
				refLbls,
				wrCnt,
				badSlot,
				hasOvf,
			)
		} else if ((op == 5) || (op == 6)) {
			return xaBeX64TcOvfScan(
				alTail(xs),
				seenLbls,
				alPut(refLbls, nth(2, ins), true),
				wrCnt,
				badSlot,
				hasOvf,
			)
		} else if ((op == 7) || (op == 8)) {
			return xaBeX64TcOvfScan(
				alTail(xs),
				seenLbls,
				alPut(refLbls, nth(1, ins), true),
				wrCnt,
				badSlot,
				hasOvf,
			)
		} else if ((op == 70) && (nth(2, ins) >= 512)) {
			return xaBeX64TcOvfScan(alTail(xs), seenLbls, refLbls, wrCnt, badSlot, true)
		} else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
			disp := nth(2, ins)
			if (!((disp & 7) == 0)) {
				return nil
			} else {
				prev := alGet(wrCnt, disp)
				return xaBeX64TcOvfScan(
					alTail(xs),
					seenLbls,
					refLbls,
					alPut(wrCnt, disp, func() any { if (prev == nil) { return 1 }; return alWrap((prev + 1)) }()),
					badSlot,
					hasOvf,
				)
			}
		} else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) < 0)) {
			if (!((nth(3, ins) & 7) == 0)) {
				return nil
			} else {
				return xaBeX64TcOvfScan(alTail(xs), seenLbls, refLbls, wrCnt, badSlot, hasOvf)
			}
		} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
			return xaBeX64TcOvfScan(
				alTail(xs),
				seenLbls,
				refLbls,
				wrCnt,
				alPut(badSlot, nth(2, ins), true),
				hasOvf,
			)
		} else {
			return xaBeX64TcOvfScan(alTail(xs), seenLbls, refLbls, wrCnt, badSlot, hasOvf)
		}
	}
}

// Walk the straight-line entry dominator prefix to map single-write `[rbp+disp]` overflow-arg spill slots to `tc[off]`.
// local
func xaBeX64TcOvfFindSlots(xs any, refLbls any, wrCnt any, badSlot any, regM any, slotM any) any {
	if (xs == nil) {
		return slotM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 7) || (op == 8) || (op == 9) || (op == 21)) {
			return slotM
		} else if ((op == 0) && alHas(refLbls, nth(1, ins))) {
			return slotM
		} else if ((op == 70) && (nth(2, ins) >= 512)) {
			return xaBeX64TcOvfFindSlots(
				alTail(xs),
				refLbls,
				wrCnt,
				badSlot,
				alPut(regM, nth(1, ins), nth(2, ins)),
				slotM,
			)
		} else if ((op == 2) && (nth(2, ins) == 5) && alHas(slotM, nth(3, ins))) {
			return xaBeX64TcOvfFindSlots(
				alTail(xs),
				refLbls,
				wrCnt,
				badSlot,
				alPut(regM, nth(1, ins), alGet(slotM, nth(3, ins))),
				slotM,
			)
		} else if (op == 1) {
			dst := nth(1, ins)
			src := nth(2, ins)
			rm1 := func() any { if alHas(regM, src) { return alPut(regM, dst, alGet(regM, src)) }; return alDel(regM, dst) }()
			return xaBeX64TcOvfFindSlots(alTail(xs), refLbls, wrCnt, badSlot, rm1, slotM)
		} else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) < 0)) {
			disp := nth(2, ins)
			src := nth(3, ins)
			sm1 := func() any { if ((!(alHas(badSlot, disp))) && alEqual(alGet(wrCnt, disp), 1) && alHas(regM, src)) { return alPut(slotM, disp, alGet(regM, src)) }; return slotM }()
			return xaBeX64TcOvfFindSlots(alTail(xs), refLbls, wrCnt, badSlot, regM, sm1)
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 10) ||
			(op == 22) ||
			(op == 28) ||
			(op == 150) ||
			(op == 71) ||
			(op == 18) ||
			(op == 20) ||
			(op == 142) ||
			(op == 3)) {
			return xaBeX64TcOvfFindSlots(alTail(xs), refLbls, wrCnt, badSlot, regM, slotM)
		} else if ((op == 2) ||
			(op == 4) ||
			(op == 11) ||
			(op == 12) ||
			(op == 16) ||
			(op == 70) ||
			((op >= 23) && (op <= 27)) ||
			((op >= 31) && (op <= 36)) ||
			(op == 137) ||
			(op == 163)) {
			return xaBeX64TcOvfFindSlots(alTail(xs), refLbls, wrCnt, badSlot, alDel(regM, nth(1, ins)), slotM)
		} else {
			return xaBeX64TcOvfFindSlots(alTail(xs), refLbls, wrCnt, badSlot, map[any]any{}, slotM)
		}
	}
}

// Drop single-write entry copies into `slot-m` and rewrite every `[rbp+disp]` read directly to `(70 dst off)`.
// local
func xaBeX64TcOvfRewrite(xs any, slotM any, lblM any, defs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 70) &&
			(nth(1, ins) == 11) &&
			(nth(2, ins) >= 512) &&
			pairp(r1) &&
			alTruthy(func() any {
				n1 := alHead(r1)
				return ((alHead(n1) == 3) && (nth(1, n1) == 5) && (nth(3, n1) == 11) && alHas(slotM, nth(2, n1)))
			}()) &&
			(alTruthy(xaBeX64R11DeadAtP(alTail(r1), defs)) ||
				alTruthy(xaBeX64R11DeadCfgP(alTail(r1), lblM, defs)))) {
			return xaBeX64TcOvfRewrite(alTail(r1), slotM, lblM, defs, acc)
		} else if ((op == 3) && (nth(1, ins) == 5) && alHas(slotM, nth(2, ins))) {
			return xaBeX64TcOvfRewrite(r1, slotM, lblM, defs, acc)
		} else if ((op == 2) && (nth(2, ins) == 5) && alHas(slotM, nth(3, ins))) {
			return xaBeX64TcOvfRewrite(
				r1,
				slotM,
				lblM,
				defs,
				alCons([]any{70, nth(1, ins), alGet(slotM, nth(3, ins))}, acc),
			)
		} else {
			return xaBeX64TcOvfRewrite(r1, slotM, lblM, defs, alCons(ins, acc))
		}
	}
}

// Eliminate eager `tc[512..] -> [rbp-k]` prologue/entry copies in acyclic call-free uncounted functions via direct `tc_load` (op 70).
func xaBeX64TcOvfLeafFwd(ir any) any {
	if (ir == nil) {
		return ir
	} else {
		sc := xaBeX64TcOvfScan(ir, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, nil)
		if (sc == nil) {
			return ir
		} else {
			defs := nth(0, sc)
			succsM := xaBeX64TcOvfCfgBuild(ir, nil, defs, map[any]any{})
			if (!(alTruthy(xaBeX64TcOvfAcyclicP(mapKeys(defs), map[any]any{}, succsM)))) {
				return ir
			} else {
				slotM := xaBeX64TcOvfFindSlots(ir, nth(1, sc), nth(2, sc), nth(3, sc), map[any]any{}, map[any]any{})
				if (alLen(slotM) == 0) {
					return ir
				} else {
					return xaBeX64TcOvfRewrite(ir, slotM, xaBeX64TcOvfLblTails(ir), defs, nil)
				}
			}
		}
	}
}

// Map each entry parameter name of `params` to its 0-based index (excluding params already annotated `"fix"`).
// local
func xaAirIpaFixPidxMap(params any, idx int64, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := alStr(xaAirVParamType(p))
		pf := xaAirVParamFacts(p)
		return xaAirIpaFixPidxMap(
			alTail(params),
			alWrap((idx + 1)),
			func() any { if (alEqual(ty, "val") && (!(alTruthy(xaAirVHasFactP(pf, "fix"))))) { return alPut(acc, nm, idx) }; return acc }(),
		)
	}
}

// Scan entry block instructions for `(h.check (kind fix) (var p))` guards, returning map `param-idx -> t`.
// local
func xaAirIpaFixScanEntry(insts any, i int64, n int64, pidxM any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		nacc := func() any {
			if (alEqual(op, "h.check") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind")) &&
				alEqual(xaAirVOpArg1(alHead(args)), "fix") &&
				alEq(xaAirVOpTag(alHead(alTail(args))), alSym("var"))) {
				idx := alGet(pidxM, xaAirVOpArg1(alHead(alTail(args))))
				if (idx == nil) {
					return acc
				} else {
					return alPut(acc, idx, true)
				}
			} else {
				return acc
			}
		}()
		return xaAirIpaFixScanEntry(insts, alWrap((i + 1)), n, pidxM, nacc)
	}
}

// Collect pure single-return candidates with `>= 2` entry `h.check fix` param guards and zero entry predecessors into `fn-name -> (fn . fix-idx-m)`.
// local
func xaAirIpaFixCands(funcs any, acc any) any {
	if (funcs == nil) {
		return acc
	} else {
		fn := alHead(funcs)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		blkidx := xaAirFnBlkidx(fn)
		nacc := func() any {
			if (alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt")) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "opt-size")))) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact")))) &&
				(xaListLen(xaAirFnRets(fn)) == 1) &&
				(nb >= 1) &&
				(!(blkidx == nil)) &&
				(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
				(!(alTruthy(xaAirIpaHasHandlerP(blks, 0, nb)))) &&
				(!(alTruthy(xaAirOptHInlineEntryHasPredP(blks, 0, nb, blkidx))))) {
				blk0 := alVecRef(blks, 0)
				pidxM := xaAirIpaFixPidxMap(xaAirBlkParams(blk0), 0, map[any]any{})
				minFix := func() any { if (alLen(pidxM) > 6) { return 1 }; return 2 }()
				insts := xaAirBlkInsts(blk0)
				fm := func() any { if (alLen(pidxM) < minFix) { return map[any]any{} }; return xaAirIpaFixScanEntry(insts, 0, alLen(insts), pidxM, map[any]any{}) }()
				if (alLen(fm) >= minFix) {
					return alPut(acc, xaAirFnName(fn), alCons(fn, fm))
				} else {
					return acc
				}
			} else {
				return acc
			}
		}()
		return xaAirIpaFixCands(alTail(funcs), nacc)
	}
}

// Check whether every incoming edge operand in `edges` at param slot `pos` satisfies `xa-air-ipa-fix-op-p`.
// local
func xaAirIpaFixEdgesOkP(edges any, pos int64, blks any, vt any, incM any, fuel int64) any {
	if (edges == nil) {
		return true
	} else if alTruthy(func() any {
		args := alHead(edges)
		return alAnd(
			(pos < xaListLen(args)),
			func() any {
				return xaAirIpaFixOpP(nth(pos, args), blks, vt, incM, fuel)
			},
		)
	}()) {
		return xaAirIpaFixEdgesOkP(alTail(edges), pos, blks, vt, incM, fuel)
	} else {
		return nil
	}
}

// Find 0-based index of `nm` in block parameter list `bparams`, or -1 if absent.
// local
func xaAirIpaFixBpPos(bparams any, nm any, i int64) any {
	if (bparams == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(bparams)), nm) {
		return i
	} else {
		return xaAirIpaFixBpPos(alTail(bparams), nm, alWrap((i + 1)))
	}
}

// True when `opnd` is provably `"fix"` in `caller` (fixnum immediate, `"fix"` fact, fix-producing op, or all-fix phi).
// local
func xaAirIpaFixOpP(opnd any, blks any, vt any, incM any, fuel int64) any {
	tag := xaAirVOpTag(opnd)
	if alEq(tag, alSym("imm-i")) {
		v := xaAirVOpArg1(opnd)
		return alAnd(
			numberp(v),
			func() any {
				return alAnd((!f64p(v)), func() any { return xaAirLFixnumFits(v) })
			},
		)
	} else if alEq(tag, alSym("var")) {
		vn := xaAirVOpArg1(opnd)
		ve := alGet(vt, vn)
		if (ve == nil) {
			return nil
		} else if alTruthy(xaAirVHasFactP(nth(2, ve), "fix")) {
			return true
		} else if ((nth(3, ve) >= 0) && (nth(4, ve) >= 0)) {
			ins := alVecRef(xaAirBlkInsts(alVecRef(blks, nth(3, ve))), nth(4, ve))
			op := alStr(xaAirInstOp(ins))
			args := xaAirInstArgs(ins)
			return (alEqual(xaAirOptHDefProvenFact(op, args), "fix") ||
				(alEqual(op, "h.check") &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-kind")) &&
					alEqual(xaAirVOpArg1(alHead(args)), "fix")))
		} else if ((fuel > 0) && (nth(3, ve) > 0) && (nth(4, ve) < 0)) {
			blk := alVecRef(blks, nth(3, ve))
			pos := xaAirIpaFixBpPos(xaAirBlkParams(blk), vn, 0)
			eds := alGet(incM, xaAirBlkName(blk))
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
				func() any {
					return alAnd(
						(pos >= 0),
						func() any {
							return alAnd(
								pairp(eds),
								func() any {
									return xaAirIpaFixEdgesOkP(eds, pos, blks, vt, incM, alWrap((fuel - 1)))
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when every argument index in `fix-idx-m` of `cargs` is provably `"fix"` in `caller`.
func xaAirIpaFixArgsOkP(cargs any, idx int64, fixIdxM any, blks any, vt any, incM any) any {
	if (cargs == nil) {
		return true
	} else if (alHas(fixIdxM, idx) && (!(alTruthy(xaAirIpaFixOpP(alHead(cargs), blks, vt, incM, 2))))) {
		return nil
	} else {
		return xaAirIpaFixArgsOkP(alTail(cargs), alWrap((idx + 1)), fixIdxM, blks, vt, incM)
	}
}

// Annotate entry parameters whose index is in `fix-idx-m` with `"fix"` fact.
// local
func xaAirIpaFixAddPfacts(params any, idx int64, fixIdxM any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		pf := xaAirVParamFacts(p)
		np := func() any { if (alHas(fixIdxM, idx) && (!(alTruthy(xaAirVHasFactP(pf, "fix"))))) { return []any{nm, ty, alCons("fix", pf)} }; return p }()
		return xaAirIpaFixAddPfacts(alTail(params), alWrap((idx + 1)), fixIdxM, alCons(np, acc))
	}
}

// Allocate a readable fixnum-specialized worker name `<base>__fx` (or `<base>__fx_<id>` on collision in `fm`).
func xaAirIpaFixFreshName(base any, id int64, fm any) any {
	cand := func() any { if (id == 0) { return alCat(base, "__fx") }; return alCat(base, alCat("__fx_", alStr(id))) }()
	if alHas(fm, cand) {
		return xaAirIpaFixFreshName(base, alWrap((id + 1)), fm)
	} else {
		return cand
	}
}

// Clone `fn` into a private specialized worker `new-name` with `"fix"` facts on all checked entry parameters.
func xaAirIpaFixMakeClone(fn any, fixIdxM any, newName any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	blk0 := alVecRef(blks, 0)
	nparams := xaAirIpaFixAddPfacts(xaAirBlkParams(blk0), 0, fixIdxM, nil)
	nblk0 := xaAirMkBlk(
		0,
		xaAirBlkName(blk0),
		nparams,
		xaAirBlkInsts(blk0),
		xaAirBlkTerm(blk0),
		xaAirBlkAttrs(blk0),
	)
	nblks := xaAirOptHMergeBlks(blks, 0, nb, alPut(map[any]any{}, 0, nblk0), nil)
	nattrs := alCons([]any{alSym("ipa-owner"), xaAirIpaOriginName(fn)}, xaAirIpaStripCloneAttrs(xaAirFnAttrs(fn), nil))
	cfn := xaAirMkFn(
		newName,
		nparams,
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		nblks,
		xaAirFnValtbl(fn),
		xaAirFnValord(fn),
		xaAirFnBlkidx(fn),
		nattrs,
	)
	return xaAirOptRebuildFn(cfn, nblks)
}

// Rewrite eligible direct `call` instructions in one block to target `"fix"`-specialized clones (cap 64 clones/module).
// local
func xaAirIpaFixRwInsts(insts any, i int64, n int64, callerNm any, blks any, vt any, incM any, cands any, st any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			st,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		cn := func() any {
			if (alEqual(op, "call") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "noinline")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "ret-guard")))) &&
				(!(alTruthy(xaAirVHasAttrP(attrs, "unique"))))) {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}()
		ent := func() any { if ((cn == nil) || alEqual(cn, callerNm)) { return nil }; return alGet(cands, cn) }()
		if ((!(ent == nil)) &&
			(xaListLen(alTail(args)) == xaListLen(xaAirFnParams(alHead(ent)))) &&
			alTruthy(xaAirIpaFixArgsOkP(alTail(args), 0, alTail(ent), blks, vt, incM))) {
			clM := nth(0, st)
			fm := nth(1, st)
			clones := nth(2, st)
			cnt := nth(3, st)
			existing := alGet(clM, cn)
			if (!(existing == nil)) {
				nins := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					alCons([]any{alSym("imm-sym"), existing}, alTail(args)),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					attrs,
				)
				return xaAirIpaFixRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerNm,
					blks,
					vt,
					incM,
					cands,
					st,
					alCons(nins, acc),
					true,
				)
			} else if (cnt >= 64) {
				return xaAirIpaFixRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerNm,
					blks,
					vt,
					incM,
					cands,
					st,
					alCons(ins, acc),
					chg,
				)
			} else {
				newNm := xaAirIpaFixFreshName(cn, 0, fm)
				cfn := xaAirIpaFixMakeClone(alHead(ent), alTail(ent), newNm)
				nst := []any{alPut(clM, cn, newNm), alPut(fm, newNm, cfn), alCons(cfn, clones), alWrap((cnt + 1))}
				nins := xaAirMkInst(
					xaAirInstDsts(ins),
					op,
					alCons([]any{alSym("imm-sym"), newNm}, alTail(args)),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					attrs,
				)
				return xaAirIpaFixRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					callerNm,
					blks,
					vt,
					incM,
					cands,
					nst,
					alCons(nins, acc),
					true,
				)
			}
		} else {
			return xaAirIpaFixRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				callerNm,
				blks,
				vt,
				incM,
				cands,
				st,
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Rewrite all blocks of one caller function for `xa-air-ipa-spec-fixnum`.
// local
func xaAirIpaFixRwBlks(blks any, b int64, nb int64, callerNm any, vt any, incM any, cands any, st any, acc any, chg any) any {
	if (b >= nb) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blks }(),
			st,
			chg,
		}
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirIpaFixRwInsts(insts, 0, alLen(insts), callerNm, blks, vt, incM, cands, st, nil, nil)
		rt := xaAirIpaFixRwTerm(xaAirBlkTerm(blk), callerNm, blks, vt, incM, cands, nth(1, r))
		bchg := alOr(nth(2, r), func() any { return nth(2, rt) })
		nblk := func() any { if alTruthy(bchg) { return xaAirMkBlk(b, xaAirBlkName(blk), xaAirBlkParams(blk), nth(0, r), nth(0, rt), xaAirBlkAttrs(blk)) }; return blk }()
		return xaAirIpaFixRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			callerNm,
			vt,
			incM,
			cands,
			nth(1, rt),
			alCons(nblk, acc),
			alOr(chg, func() any { return bchg }),
		)
	}
}

// True when `blks[b..nb)` contains any direct `call` or `tailcall` targeting a candidate in `cands`.
// local
func xaAirIpaFixHasSiteP(blks any, b int64, nb int64, callerNm any, cands any) any {
	if (b >= nb) {
		return nil
	} else if (alTruthy(xaAirOptHInlineInstsSiteP(
			xaAirBlkInsts(alVecRef(blks, b)),
			0,
			alLen(xaAirBlkInsts(alVecRef(blks, b))),
			cands,
			callerNm,
		)) ||
		alTruthy(xaAirIpaFixTermSiteP(xaAirBlkTerm(alVecRef(blks, b)), cands, callerNm))) {
		return true
	} else {
		return xaAirIpaFixHasSiteP(blks, alWrap((b + 1)), nb, callerNm, cands)
	}
}

// Loop over all module functions rewriting provably-`"fix"` calls to specialized clones.
// local
func xaAirIpaFixFnsLoop(fns any, cands any, st any, acc any, chg any) any {
	if (fns == nil) {
		return []any{reverse(acc), st, chg}
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		nm := xaAirFnName(fn)
		if (!(alTruthy(xaAirIpaFixHasSiteP(blks, 0, nb, nm, cands)))) {
			return xaAirIpaFixFnsLoop(alTail(fns), cands, st, alCons(fn, acc), chg)
		} else {
			incM := xaAirIpaCollectInc(blks, 0, nb, map[any]any{})
			r := xaAirIpaFixRwBlks(blks, 0, nb, nm, xaAirFnValtbl(fn), incM, cands, st, nil, nil)
			nfn := func() any { if alTruthy(nth(2, r)) { return xaAirOptRebuildFn(fn, nth(0, r)) }; return fn }()
			return xaAirIpaFixFnsLoop(
				alTail(fns),
				cands,
				nth(1, r),
				alCons(nfn, acc),
				alOr(chg, func() any { return nth(2, r) }),
			)
		}
	}
}

// Count how many call-site operands in `cargs` are compile-time constants (`h.const` / imm) in `vt`.
func xaAirOptHInlineConstArgs(cargs any, vt any, acc int64) any {
	if (cargs == nil) {
		return acc
	} else {
		op := alHead(cargs)
		tag := xaAirVOpTag(op)
		isC := func() any {
			if (alEq(tag, alSym("imm-i")) || alEq(tag, alSym("imm-nil")) || alEq(tag, alSym("imm-t"))) {
				return true
			} else if alEq(tag, alSym("var")) {
				ve := alGet(vt, xaAirVOpArg1(op))
				return ((!(ve == nil)) && alEqual(nth(5, ve), "h.const"))
			} else {
				return nil
			}
		}()
		return xaAirOptHInlineConstArgs(
			alTail(cargs),
			vt,
			func() any { if alTruthy(isC) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Whole-program `-O2` IPA specialization: clones pure functions with `>= 2` entry `h.check fix` param guards into
// private `<orig>__fx` workers with `"fix"` param facts for direct call sites passing provably-`"fix"` arguments.
func xaAirIpaSpecFixnum(funcs any) any {
	cands := xaAirIpaFixCands(funcs, map[any]any{})
	if (alLen(cands) == 0) {
		return xaAirIpaMarkSvNomv(funcs)
	} else {
		fm := xaAirSroaFnMap(funcs, map[any]any{})
		r := xaAirIpaFixFnsLoop(funcs, cands, []any{map[any]any{}, fm, nil, 0}, nil, nil)
		out := func() any { if (!(alTruthy(nth(2, r)))) { return funcs }; return xaAppendFast(nth(0, r), reverse(nth(2, nth(1, r)))) }()
		return xaAirIpaMarkSvNomv(out)
	}
}

