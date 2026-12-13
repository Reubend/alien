// [Alien pure view (go) | 236 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Keep function-signature names reserved even in parsed AIR where only block parameters are indexed.
// local
func xaAirH2lReserveParams(ps any, used any) any {
	if (ps == nil) {
		return used
	} else {
		name := alHead(alHead(ps))
		return xaAirH2lReserveParams(
			alTail(ps),
			func() any { if alHas(used, name) { return used }; return xaSbPut(name, true, used) }(),
		)
	}
}

// Shortlist box producers before edge kind propagation. An immediate runtime callee cannot change under SSA substitution.
func xaAirH2lF64SiteP(op any, args any) any {
	return alOr(
		alEqual(op, "h.f64.box"),
		func() any {
			return alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
								func() any {
									return func() any {
										callee := alStr(xaAirVOpArg1(alHead(args)))
										return alOr(
											alEqual(callee, "rt_b_at"),
											func() any {
												return alOr(
													alEqual(callee, "rt_b_f32_vec_ref"),
													func() any {
														return alOr(
															stringEqAt(callee, 0, "rt_b_f64"),
															func() any {
																return alOr(
																	alEqual(callee, "rt_b_bits_to_f64"),
																	func() any {
																		return alOr(
																			alEqual(callee, "rt_ffi_read_f64"),
																			func() any {
																				return alOr(
																					alEqual(callee, "rt_ffi_read_f32"),
																					func() any {
																						return alOr(alEqual(callee, "rt_ffi_f64_dot_ptr"), func() any { return xaWordRtF64P(callee) })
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
								},
							)
						},
					)
				},
			)
		},
	)
}

// Propagate known kinds (fixnum immediates or typed variables) from a single predecessor's branch
// arguments to target block parameters.
func xaAirH2lPropParamKinds(params any, args any, kindMap any) any {
	if ((params == nil) || (args == nil)) {
		return kindMap
	} else {
		pnm := nth(0, alHead(params))
		a := alHead(args)
		ak := func() any {
			if alEq(xaAirVOpTag(a), alSym("imm-i")) {
				return "fix"
			} else if alEq(xaAirVOpTag(a), alSym("var")) {
				return xaSbGetVal(xaAirVOpArg1(a), kindMap)
			} else {
				return nil
			}
		}()
		nkm := func() any { if ((!(ak == nil)) && (xaSbHasP(pnm, kindMap) == nil)) { return xaSbPut(pnm, ak, kindMap) }; return kindMap }()
		return xaAirH2lPropParamKinds(alTail(params), alTail(args), nkm)
	}
}

// Propagate kinds along a non-handler block's only forward edge. Instruction-level targets may have extra edges.
// local
func xaAirH2lPropSinglePred(blocks any, b any, nb any, emap any, irefs any, kindMap any) any {
	if (b >= nb) {
		return kindMap
	} else {
		blk := alVecRef(blocks, b)
		ps := xaAirBlkParams(blk)
		bname := xaAirBlkName(blk)
		edges := func() any { if pairp(ps) { return alGet(emap, bname) }; return nil }()
		edge := func() any { if (pairp(edges) && (alTail(edges) == nil)) { return alHead(edges) }; return nil }()
		nkm := func() any {
			if (pairp(edge) &&
				(alHead(edge) < b) &&
				(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
				(!(alHas(irefs, bname))) &&
				(xaListLen(ps) == xaListLen(alTail(edge)))) {
				return xaAirH2lPropParamKinds(ps, alTail(edge), kindMap)
			} else {
				return kindMap
			}
		}()
		return xaAirH2lPropSinglePred(blocks, alWrap((b + 1)), nb, emap, irefs, nkm)
	}
}

// Record terminator edges as target -> list of (source index . arguments), including repeated switch targets.
// local
func xaAirH2lRecEdgeArgs(ops any, b any, emap any) any {
	if (ops == nil) {
		return emap
	} else {
		opnd := alHead(ops)
		if alEq(xaAirVOpTag(opnd), alSym("blk-ref")) {
			tname := nth(1, opnd)
			return xaAirH2lRecEdgeArgs(
				alTail(ops),
				b,
				alPut(emap, tname, alCons(alCons(b, nth(2, opnd)), alGet(emap, tname))),
			)
		} else if (pairp(opnd) && alEq(alHead(opnd), alSym("sw-arm"))) {
			return xaAirH2lRecEdgeArgs(alCons(nth(2, opnd), alTail(ops)), b, emap)
		} else {
			return xaAirH2lRecEdgeArgs(alTail(ops), b, emap)
		}
	}
}

// Add the blocks named by blk-ref operands (bare or inside sw-arm groups) of one non-terminator instruction (catch
// handlers, h.case arms) to `acc`.
func xaAirH2lMarkInstBlkrefs(ops any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		tag := func() any { if pairp(o) { return alHead(o) }; return nil }()
		if alEq(tag, alSym("blk-ref")) {
			return xaAirH2lMarkInstBlkrefs(alTail(ops), xaSbPut(alHead(alTail(o)), true, acc))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirH2lMarkInstBlkrefs(alCons(nth(2, o), alTail(ops)), acc)
		} else {
			return xaAirH2lMarkInstBlkrefs(alTail(ops), acc)
		}
	}
}

// True iff every recorded edge passes exactly np arguments.
func xaAirH2lMpEdgesArityP(edges any, np any) any {
	if (edges == nil) {
		return true
	} else if (xaListLen(alTail(alHead(edges))) == np) {
		return xaAirH2lMpEdgesArityP(alTail(edges), np)
	} else {
		return nil
	}
}

// Convert recorded edge list `((src . args) ...)` into a list of argument vectors for O(1) param indexing.
func xaAirH2lMpEdgesVecs(edges any, acc any) any {
	if (edges == nil) {
		return reverse(acc)
	} else {
		return xaAirH2lMpEdgesVecs(alTail(edges), alCons(xaAirListToVec(alTail(alHead(edges))), acc))
	}
}

// Param blocks eligible for edge-based kind inference: (bname params edge-vecs) in forward block order for each
// non-entry, non-handler block that no instruction operand names and whose recorded edges all pass one arg per param.
func xaAirH2lMpCands(blocks any, b any, nb any, emap any, irefs any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		ps := xaAirBlkParams(blk)
		edges := xaSbGetVal(bname, emap)
		ok := alAnd(
			pairp(ps),
			func() any {
				return alAnd(
					pairp(edges),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))),
							func() any {
								return alAnd(
									(xaSbGetVal(bname, irefs) == nil),
									func() any {
										return xaAirH2lMpEdgesArityP(edges, xaListLen(ps))
									},
								)
							},
						)
					},
				)
			},
		)
		return xaAirH2lMpCands(
			blocks,
			alWrap((b + 1)),
			nb,
			emap,
			irefs,
			func() any { if alTruthy(ok) { return alCons([]any{bname, ps, xaAirH2lMpEdgesVecs(edges, nil)}, acc) }; return acc }(),
		)
	}
}

// Add the val-typed params of one candidate block that have no kind yet to the candidate set.
func xaAirH2lMpCsetParams(ps any, kindMap any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		pnm := nth(0, alHead(ps))
		return xaAirH2lMpCsetParams(
			alTail(ps),
			kindMap,
			func() any { if (alTruthy(xaSbHasP(pnm, kindMap)) || (!(alEqual(alStr(nth(1, alHead(ps))), "val")))) { return acc }; return xaSbPut(pnm, true, acc) }(),
		)
	}
}

// Set of all not-yet-kinded params of the candidate blocks.
func xaAirH2lMpCset(cands any, kindMap any, acc any) any {
	if (cands == nil) {
		return acc
	} else {
		return xaAirH2lMpCset(
			alTail(cands),
			kindMap,
			xaAirH2lMpCsetParams(nth(1, alHead(cands)), kindMap, acc),
		)
	}
}

// Canonical name of a kind that edge-based param inference propagates (fixnums, boxed `f64`, the list family, the
// vector family, strings, symbols, maps and typed vectors; the `str`/`sym` kind aliases of `h.check` canonicalize),
// else nil. A param every edge feeds a boxed `f64` (an `if`/`cond` join of f64 arms, a loop-carried float) becomes an
// `f64` param: its consumers take the inline unboxed path and `xa-air-h2l-fp-select` may unbox it entirely.
func xaAirH2lMpKind(k any) any {
	if alEqual(k, "str") {
		return "string"
	} else if alEqual(k, "sym") {
		return "symbol"
	} else if (alEqual(k, "fix") ||
		alEqual(k, "bigint") ||
		alEqual(k, "int") ||
		alEqual(k, "number") ||
		alEqual(k, "f64") ||
		alEqual(k, "pair") ||
		alEqual(k, "nil") ||
		alEqual(k, "list") ||
		alEqual(k, "vec") ||
		alEqual(k, "struct") ||
		alEqual(k, "raw-f64-struct") ||
		alEqual(k, "raw-i64-struct") ||
		alEqual(k, "string") ||
		alEqual(k, "symbol") ||
		alEqual(k, "map") ||
		alEqual(k, "future") ||
		alEqual(k, "i64-vec") ||
		alEqual(k, "f64-vec") ||
		alEqual(k, "f32-vec") ||
		alEqual(k, "i32-vec") ||
		alEqual(k, "u8-vec")) {
		return k
	} else {
		return nil
	}
}

// True for the members of the integer family (`fix`, `bigint`, `int`).
func xaAirH2lMpIntFamP(k any) any {
	return (alEqual(k, "fix") || alEqual(k, "bigint") || alEqual(k, "int"))
}

// True for the members of the numeric family (`fix`, `bigint`, `int`, `f64`, `number`).
func xaAirH2lMpNumFamP(k any) any {
	return alOr(xaAirH2lMpIntFamP(k), func() any { return (alEqual(k, "f64") || alEqual(k, "number")) })
}

// True for the members of the list family (`pair`, `nil`, `list`).
func xaAirH2lMpListFamP(k any) any {
	return (alEqual(k, "pair") || alEqual(k, "nil") || alEqual(k, "list"))
}

// True for the members of the vector family (every one a tag-5 object with subtag 104, 120 or 152).
func xaAirH2lMpVecFamP(k any) any {
	return (alEqual(k, "vec") ||
		alEqual(k, "struct") ||
		alEqual(k, "raw-f64-struct") ||
		alEqual(k, "raw-i64-struct"))
}

// Kind of one edge argument under the current assumption: a propagated kind (`xa-air-h2l-mp-kind`; fixnum literals
// count as "fix"), 'top (undecided candidate param) or 'none.
func xaAirH2lMpArgKind(a any, kindMap any, cset any, pk any) any {
	tg := xaAirVOpTag(a)
	if alEq(tg, alSym("imm-i")) {
		if alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a))) {
			return "fix"
		} else {
			return alSym("none")
		}
	} else if alEq(tg, alSym("imm-nil")) {
		return "nil"
	} else if alEq(tg, alSym("var")) {
		vn := xaAirVOpArg1(a)
		k := xaSbGetVal(vn, kindMap)
		if (!(k == nil)) {
			ck := xaAirH2lMpKind(k)
			if (ck == nil) {
				return alSym("none")
			} else {
				return ck
			}
		} else {
			p := xaSbGetVal(vn, pk)
			if (!(p == nil)) {
				return p
			} else if alTruthy(xaSbHasP(vn, cset)) {
				return alSym("top")
			} else {
				return alSym("none")
			}
		}
	} else {
		return alSym("none")
	}
}

// Lattice join of edge kinds: 'top is the identity, 'none absorbs, equal kinds stay, two members of the list or vector
// family widen to `list` or `vec`, and any other pair is 'none.
func xaAirH2lMpMeet(acc any, k any) any {
	if alEq(k, alSym("top")) {
		return acc
	} else if alEq(acc, alSym("top")) {
		return k
	} else if (alEq(acc, alSym("none")) || alEq(k, alSym("none"))) {
		return alSym("none")
	} else if alEqual(acc, k) {
		return acc
	} else if (alTruthy(xaAirH2lMpListFamP(acc)) && alTruthy(xaAirH2lMpListFamP(k))) {
		return "list"
	} else if (alTruthy(xaAirH2lMpVecFamP(acc)) && alTruthy(xaAirH2lMpVecFamP(k))) {
		return "vec"
	} else if (alTruthy(xaAirH2lMpIntFamP(acc)) && alTruthy(xaAirH2lMpIntFamP(k))) {
		return "int"
	} else if (alTruthy(xaAirH2lMpNumFamP(acc)) && alTruthy(xaAirH2lMpNumFamP(k))) {
		return "number"
	} else {
		return alSym("none")
	}
}

// Meet of argument j over every edge argument vector.
func xaAirH2lMpEdgesMeet(edges any, j any, kindMap any, cset any, pk any, acc any) any {
	if ((edges == nil) || alEq(acc, alSym("none"))) {
		return acc
	} else {
		return xaAirH2lMpEdgesMeet(
			alTail(edges),
			j,
			kindMap,
			cset,
			pk,
			xaAirH2lMpMeet(acc, xaAirH2lMpArgKind(alVecRef(alHead(edges), j), kindMap, cset, pk)),
		)
	}
}

// Re-evaluate the candidate params of one block; returns (pk . changed). States only descend (top -> kind -> family
// kind -> none), so params already at `'none` are skipped immediately.
func xaAirH2lMpUpdateParams(ps any, j any, edges any, kindMap any, cset any, pk any, changed any) any {
	if (ps == nil) {
		return alCons(pk, changed)
	} else {
		pnm := nth(0, alHead(ps))
		if (!(alTruthy(xaSbHasP(pnm, cset)))) {
			return xaAirH2lMpUpdateParams(alTail(ps), alWrap((j + 1)), edges, kindMap, cset, pk, changed)
		} else {
			cur0 := xaSbGetVal(pnm, pk)
			if alEq(cur0, alSym("none")) {
				return xaAirH2lMpUpdateParams(alTail(ps), alWrap((j + 1)), edges, kindMap, cset, pk, changed)
			} else {
				cur := func() any { if (cur0 == nil) { return alSym("top") }; return cur0 }()
				nk := xaAirH2lMpEdgesMeet(edges, j, kindMap, cset, pk, alSym("top"))
				if (alEq(nk, alSym("top")) || alEqual(nk, cur)) {
					return xaAirH2lMpUpdateParams(alTail(ps), alWrap((j + 1)), edges, kindMap, cset, pk, changed)
				} else {
					return xaAirH2lMpUpdateParams(
						alTail(ps),
						alWrap((j + 1)),
						edges,
						kindMap,
						cset,
						xaSbPut(pnm, nk, pk),
						true,
					)
				}
			}
		}
	}
}

// One pass over all candidate blocks; returns (pk . changed).
func xaAirH2lMpPass(cands any, kindMap any, cset any, pk any, changed any) any {
	if (cands == nil) {
		return alCons(pk, changed)
	} else {
		c := alHead(cands)
		r := xaAirH2lMpUpdateParams(nth(1, c), 0, nth(2, c), kindMap, cset, pk, changed)
		return xaAirH2lMpPass(alTail(cands), kindMap, cset, alHead(r), alTail(r))
	}
}

// Iterate passes to the greatest fixpoint; a run that has not converged within `iters` passes infers nothing.
func xaAirH2lMpFix(cands any, kindMap any, cset any, pk any, iters any) any {
	r := xaAirH2lMpPass(cands, kindMap, cset, pk, nil)
	if (alTail(r) == nil) {
		return alHead(r)
	} else if (iters <= 0) {
		return map[any]any{}
	} else {
		return xaAirH2lMpFix(cands, kindMap, cset, alHead(r), alWrap((iters - 1)))
	}
}

// Copy the params that settled on a concrete kind into the kind map.
func xaAirH2lMpMerge(ks any, pk any, kindMap any) any {
	if (ks == nil) {
		return kindMap
	} else {
		k := xaSbGetVal(alHead(ks), pk)
		return xaAirH2lMpMerge(
			alTail(ks),
			pk,
			func() any { if stringp(k) { return xaSbPut(alHead(ks), k, kindMap) }; return kindMap }(),
		)
	}
}

// Edge-based kinds for params of multi-predecessor blocks (loop headers, joins): a param gets the join of the kinds
// every incoming terminator edge passes, with params passed around a cycle optimistically assumed to agree until some
// edge disagrees (`sc` is the edge pair from xa-air-h2l-scan-meta). Lets h2l drop tag checks on loop-carried typed counters,
// accumulators and lists (a `list` param tested non-nil is a pair).
func xaAirH2lPropMultiPred(blocks any, nb any, sc any, kindMap any) any {
	cands := xaAirH2lMpCands(blocks, 1, nb, alHead(sc), alTail(sc), nil)
	cset := xaAirH2lMpCset(cands, kindMap, map[any]any{})
	if (alLen(cset) == 0) {
		return kindMap
	} else {
		pk := xaAirH2lMpFix(cands, kindMap, cset, map[any]any{}, alWrap((alWrap((4 * alLen(cset))) + 4)))
		return xaAirH2lMpMerge(mapKeys(pk), pk, kindMap)
	}
}

// Classify an instruction as an inline unboxed-f64 consumer (`'unbox`, `'sqrt` (one f64 operand: `f64sqrt`,
// `f64->bits`, `f64->int` or `int`), `'f64-to-str`, `'f64-set`, `'f64-push` (an inline float append), `'bin` or the
// `f64-vec-axpy` / `f64-vec-scale` scalar kinds of `xa-air-h2l-f64v-sc-site`) that can read `f64-unbox-map` directly.
func xaAirH2lIsF64ConsumerOpP(op any, args any, dsts any, attrs any, valtbl any) any {
	if (alEqual(op, "h.f64.unbox") &&
		(xaListLen(args) == 1) &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		alEqual(xaAirVOpType(nth(0, args), valtbl), "val") &&
		alEqual(xaAirVDstType(alHead(dsts)), "f64")) {
		return alSym("unbox")
	} else if (alEqual(op, "call.rt") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		alTruthy(func() any {
			d0ty := xaAirVDstType(alHead(dsts))
			return ((d0ty == nil) || alEqual(d0ty, "val"))
		}()) &&
		pairp(args) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym"))) {
		cname := alStr(xaAirVOpArg1(nth(0, args)))
		ca := xaAirVGetAttr(attrs, "cap")
		if (((ca == nil) || alEqual(alStr(alTail(ca)), "ffi")) &&
			(alEqual(cname, "rt_ffi_write_f64") || alEqual(cname, "rt_ffi_write_f32")) &&
			(xaListLen(args) == 4) &&
			(!(nth(0, alHead(dsts)) == nil)) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(3, args), valtbl), "val")) {
			return alSym("f64-set")
		} else if (!(ca == nil)) {
			return nil
		} else if (!(xaAirH2lF64vScSite(cname, args, nth(0, alHead(dsts)), valtbl) == nil)) {
			return alHead(xaAirH2lF64vScSite(cname, args, nth(0, alHead(dsts)), valtbl))
		} else if ((!(xaAirH2lF64UnLop(cname) == nil)) &&
			(xaListLen(args) == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("sqrt")
		} else if (alEqual(cname, "rt_b_f64_to_str") &&
			(xaListLen(args) == 2) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
			return alSym("f64-to-str")
		} else if ((alEqual(cname, "rt_fbip_f64_vec_set") || alEqual(cname, "rt_fbip_f32_vec_set")) &&
			(xaListLen(args) == 4) &&
			(!(nth(0, alHead(dsts)) == nil)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(3, args), valtbl), "val")) {
			return alSym("f64-set")
		} else if alTruthy(xaAirH2lWordPushfP(cname, args, valtbl, nth(0, alHead(dsts)))) {
			return alSym("f64-push")
		} else if alTruthy(xaAirH2lWordF2bP(cname, args, valtbl, nth(0, alHead(dsts)))) {
			return alSym("sqrt")
		} else if alTruthy(xaAirH2lF2iP(cname, args, valtbl, nth(0, alHead(dsts)))) {
			return alSym("sqrt")
		} else if (((!(xaAirH2lF64BinLop(cname) == nil)) || (!(xaAirH2lF64CmpPred(cname) == nil))) &&
			(xaListLen(args) == 3) &&
			alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
			alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
			return alSym("bin")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether an instruction produces a boxed `f64` (`h.f64.box`, known-f64 `f64` math/sqrt, `rt_b_f64`, a
// typed `f64-vec` element read, or `f64-vec-sum` / `f64-vec-dot`) eligible for box elision.
func xaAirH2lIsF64BoxCandP(op any, args any, origArgs any, dsts any, attrs any, valtbl any, blocks any, kmap any) any {
	if (!(pairp(dsts) && (alTail(dsts) == nil))) {
		return nil
	} else {
		d0ty := xaAirVDstType(alHead(dsts))
		if (alEqual(op, "h.f64.box") &&
			(xaListLen(args) == 1) &&
			alEqual(xaAirVOpType(nth(0, args), valtbl), "f64") &&
			((d0ty == nil) || alEqual(d0ty, "val")) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("var"))) {
			return true
		} else if (alEqual(op, "call.rt") &&
			((d0ty == nil) || alEqual(d0ty, "val")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(nth(0, args)), alSym("imm-sym"))) {
			cname := alStr(xaAirVOpArg1(nth(0, args)))
			ca := xaAirVGetAttr(attrs, "cap")
			if (((ca == nil) || alEqual(alStr(alTail(ca)), "ffi")) &&
				(alTruthy(xaAirH2lFfiF64ReadP(cname, args, valtbl)) ||
					alTruthy(xaAirH2lFfiF64DotP(cname, args, nth(0, alHead(dsts)), valtbl)))) {
				return true
			} else if (!(ca == nil)) {
				return nil
			} else if alTruthy(xaAirH2lFmaInlineP(cname, args, origArgs, kmap)) {
				return true
			} else if ((!(xaAirH2lF64BinLop(cname) == nil)) &&
				(xaListLen(args) == 3) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val") &&
				alEqual(xaAirVOpType(nth(2, args), valtbl), "val")) {
				return alAnd(
					alOr(
						xaAirH2lOpIsKindP(nth(1, origArgs), kmap, "f64"),
						func() any {
							return xaAirH2lOpIsKindP(nth(1, args), kmap, "f64")
						},
					),
					func() any {
						return alOr(
							xaAirH2lOpIsKindP(nth(2, origArgs), kmap, "f64"),
							func() any {
								return xaAirH2lOpIsKindP(nth(2, args), kmap, "f64")
							},
						)
					},
				)
			} else if ((!(xaAirH2lF64UnLop(cname) == nil)) &&
				(xaListLen(args) == 2) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
				return alOr(
					xaAirH2lOpIsKindP(nth(1, origArgs), kmap, "f64"),
					func() any {
						return xaAirH2lOpIsKindP(nth(1, args), kmap, "f64")
					},
				)
			} else if ((alEqual(cname, "rt_b_f64") || alEqual(cname, "rt_b_f64_i64")) &&
				(xaListLen(args) == 2) &&
				alEqual(xaAirVOpType(nth(1, args), valtbl), "val")) {
				return true
			} else if alTruthy(xaAirH2lTvecFloatP(xaAirH2lTvecRefKind(cname, args, origArgs, dsts, attrs, kmap, valtbl))) {
				return true
			} else if alTruthy(xaAirH2lF64vRedP(cname, args, nth(0, alHead(dsts)), valtbl)) {
				return true
			} else if alTruthy(xaAirH2lWordF64P(cname, args, valtbl)) {
				return true
			} else if alTruthy(xaAirH2lWordB2fP(cname, args, valtbl)) {
				return true
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Boxes of raw f64 parameters may unbox from their dominating parameter in every block.
// local
func xaAirH2lPboxAdd(op any, dst any, args any, valtbl any, pbox any) any {
	if (alEqual(op, "h.f64.box") &&
		pairp(args) &&
		(alTail(args) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
		name := xaAirVOpArg1(alHead(args))
		ve := xaAirVValEntry(name, valtbl)
		if ((!(ve == nil)) && alEqual(alStr(nth(1, ve)), "f64") && alEqual(alStr(nth(5, ve)), "param")) {
			return alPut(pbox, dst, name)
		} else {
			return pbox
		}
	} else {
		return pbox
	}
}

// Confirm post-propagation box-elision candidates and collect raw parameter boxes from the same shortlist.
// local
func xaAirH2lF64Sites(sites any, valtbl any, blocks any, subst any, kmap any, defBlk any, cands any, pbox any) any {
	if (sites == nil) {
		return []any{defBlk, cands, pbox}
	} else {
		site := alHead(sites)
		ins := alTail(site)
		dsts := xaAirInstDsts(ins)
		dst := alHead(alHead(dsts))
		op := alStr(xaAirInstOp(ins))
		origArgs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(origArgs, subst)
		cand := xaAirH2lIsF64BoxCandP(op, args, origArgs, dsts, xaAirInstAttrs(ins), valtbl, blocks, kmap)
		return xaAirH2lF64Sites(
			alTail(sites),
			valtbl,
			blocks,
			subst,
			kmap,
			func() any { if alTruthy(cand) { return alPut(defBlk, dst, alHead(site)) }; return defBlk }(),
			func() any { if alTruthy(cand) { return alCons(dst, cands) }; return cands }(),
			xaAirH2lPboxAdd(op, dst, origArgs, valtbl, pbox),
		)
	}
}

// Mark every SSA variable (and its substitution root) referenced in arbitrary operands or terminators as
// requiring a boxed representation.
func xaAirH2lMarkVarsStk(stk any, subst any, mustBox any) any {
	if (stk == nil) {
		return mustBox
	} else {
		opnd := alHead(stk)
		rem := alTail(stk)
		if (!pairp(opnd)) {
			return xaAirH2lMarkVarsStk(rem, subst, mustBox)
		} else {
			tag := alHead(opnd)
			if alEq(tag, alSym("var")) {
				vn := nth(1, opnd)
				rv := xaAirH2lResolveVar(vn, subst, 0)
				mb1 := xaSbPut(vn, true, mustBox)
				return xaAirH2lMarkVarsStk(
					rem,
					subst,
					func() any { if alEqual(rv, vn) { return mb1 }; return xaSbPut(rv, true, mb1) }(),
				)
			} else if alEq(tag, alSym("blk-ref")) {
				return xaAirH2lMarkVarsStk(xaAppendFast(nth(2, opnd), rem), subst, mustBox)
			} else if alEq(tag, alSym("sw-arm")) {
				return xaAirH2lMarkVarsStk(alCons(nth(2, opnd), rem), subst, mustBox)
			} else {
				return xaAirH2lMarkVarsStk(rem, subst, mustBox)
			}
		}
	}
}

// Mark an f64 consumer operand as `must-box` if it crosses a basic-block boundary, differs from its
// substitution alias, or pairs with a non-f64 sibling.
func xaAirH2lMarkF64Arg(opnd any, origOpnd any, b any, otherOp any, otherOrigOp any, isBin any, defBlk any, kmap any, pbox any, mustBox any) any {
	mb0 := func() any {
		if (alEq(xaAirVOpTag(origOpnd), alSym("var")) &&
			((!(alEq(xaAirVOpTag(opnd), alSym("var")))) ||
				(!(alEqual(xaAirVOpArg1(origOpnd), xaAirVOpArg1(opnd)))))) {
			return xaSbPut(xaAirVOpArg1(origOpnd), true, mustBox)
		} else {
			return mustBox
		}
	}()
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return mb0
	} else {
		vn := xaAirVOpArg1(opnd)
		db := xaSbGetVal(vn, defBlk)
		if (((db == nil) || (db > b)) && (!(alTruthy(xaSbHasP(vn, pbox))))) {
			return xaSbPut(vn, true, mb0)
		} else if (alTruthy(isBin) &&
			(!(alTruthy(xaAirH2lOpIsKindP(otherOrigOp, kmap, "f64")) ||
				alTruthy(xaAirH2lOpIsKindP(otherOp, kmap, "f64"))))) {
			return xaSbPut(vn, true, mb0)
		} else {
			return mb0
		}
	}
}

// Scan a block's instructions to mark every SSA value that escapes an intra-block unboxed f64 consumer
// as `must-box`.
func xaAirH2lScanF64UsesInsts(insts any, i any, n any, b any, valtbl any, subst any, defBlk any, kmap any, pbox any, mustBox any) any {
	if (i >= n) {
		return mustBox
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		origArgs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(origArgs, subst)
		ckind := func() any {
			if (alEqual(op, "h.check") &&
				alTruthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0, args)), nth(1, args), kmap))) {
				return alSym("skip")
			} else if (alEqual(op, "call.rt") &&
				pairp(dsts) &&
				(xaAirVGetAttr(xaAirInstAttrs(ins), "cap") == nil) &&
				alTruthy(xaAirH2lFmaInlineP(xaAirVCalleeName(args), args, origArgs, kmap))) {
				return alSym("fma")
			} else {
				return xaAirH2lIsF64ConsumerOpP(op, args, dsts, xaAirInstAttrs(ins), valtbl)
			}
		}()
		nmb := func() any {
			if alEq(ckind, alSym("skip")) {
				return mustBox
			} else if alEq(ckind, alSym("unbox")) {
				return xaAirH2lMarkF64Arg(
					nth(0, args),
					nth(0, origArgs),
					b,
					nil,
					nil,
					nil,
					defBlk,
					kmap,
					pbox,
					mustBox,
				)
			} else if alEq(ckind, alSym("sqrt")) {
				return xaAirH2lMarkF64Arg(
					nth(1, args),
					nth(1, origArgs),
					b,
					nil,
					nil,
					nil,
					defBlk,
					kmap,
					pbox,
					mustBox,
				)
			} else if alEq(ckind, alSym("f64-to-str")) {
				return xaAirH2lMarkF64Arg(
					nth(1, args),
					nth(1, origArgs),
					b,
					nil,
					nil,
					nil,
					defBlk,
					kmap,
					pbox,
					mustBox,
				)
			} else if alEq(ckind, alSym("f64-set")) {
				mb1 := xaAirH2lMarkVarsStk([]any{nth(1, origArgs), nth(2, origArgs)}, subst, mustBox)
				return xaAirH2lMarkF64Arg(nth(3, args), nth(3, origArgs), b, nil, nil, nil, defBlk, kmap, pbox, mb1)
			} else if alEq(ckind, alSym("f64-push")) {
				mb1 := xaAirH2lMarkVarsStk([]any{nth(1, origArgs)}, subst, mustBox)
				return xaAirH2lMarkF64Arg(nth(2, args), nth(2, origArgs), b, nil, nil, nil, defBlk, kmap, pbox, mb1)
			} else if (alEq(ckind, alSym("f64-sc1")) || alEq(ckind, alSym("f64-sc2"))) {
				si := xaAirH2lF64vScIdx(ckind)
				return xaAirH2lMarkF64Arg(
					nth(si, args),
					nth(si, origArgs),
					b,
					nil,
					nil,
					nil,
					defBlk,
					kmap,
					pbox,
					xaAirH2lMarkVarsStk(xaAirH2lF64vScRest(ckind, origArgs), subst, mustBox),
				)
			} else if alEq(ckind, alSym("fma")) {
				return xaAirH2lMarkFmaArgs(alTail(args), alTail(origArgs), b, defBlk, kmap, pbox, mustBox)
			} else if alEq(ckind, alSym("bin")) {
				mb1 := xaAirH2lMarkF64Arg(
					nth(1, args),
					nth(1, origArgs),
					b,
					nth(2, args),
					nth(2, origArgs),
					true,
					defBlk,
					kmap,
					pbox,
					mustBox,
				)
				return xaAirH2lMarkF64Arg(
					nth(2, args),
					nth(2, origArgs),
					b,
					nth(1, args),
					nth(1, origArgs),
					true,
					defBlk,
					kmap,
					pbox,
					mb1,
				)
			} else {
				return xaAirH2lMarkVarsStk(origArgs, subst, mustBox)
			}
		}()
		return xaAirH2lScanF64UsesInsts(insts, alWrap((i + 1)), n, b, valtbl, subst, defBlk, kmap, pbox, nmb)
	}
}

// Mark the edge arguments of one `blk-ref` as `must-box`, except an argument defined in this block `b` that flows into
// an unboxed f64 parameter (`conv`): its raw value is still in the block's `f64-unbox-map` at the terminator.
func xaAirH2lFpMarkEdgeArgs(args any, qs any, b any, subst any, defBlk any, conv any, mustBox any) any {
	if (args == nil) {
		return mustBox
	} else {
		a := alHead(args)
		q := func() any { if pairp(qs) { return alHead(qs) }; return nil }()
		rv := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirH2lResolveVar(xaAirVOpArg1(a), subst, 0) }; return nil }()
		db := func() any { if (rv == nil) { return nil }; return xaSbGetVal(rv, defBlk) }()
		keep := alAnd(
			(!(rv == nil)),
			func() any {
				return alAnd(
					pairp(q),
					func() any {
						return alAnd(xaSbHasP(nth(0, q), conv), func() any { return ((!(db == nil)) && (db <= b)) })
					},
				)
			},
		)
		return xaAirH2lFpMarkEdgeArgs(
			alTail(args),
			func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
			b,
			subst,
			defBlk,
			conv,
			func() any { if alTruthy(keep) { return mustBox }; return xaAirH2lMarkVarsStk([]any{a}, subst, mustBox) }(),
		)
	}
}

// Mark terminator operands as `must-box` (see `xa-air-h2l-fp-mark-edge-args` for edges into unboxed f64 params).
func xaAirH2lFpMarkTerm(ops any, b any, subst any, defBlk any, conv any, bpm any, mustBox any) any {
	if (ops == nil) {
		return mustBox
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			return xaAirH2lFpMarkTerm(
				alTail(ops),
				b,
				subst,
				defBlk,
				conv,
				bpm,
				xaAirH2lFpMarkEdgeArgs(nth(2, o), xaSbGetVal(nth(1, o), bpm), b, subst, defBlk, conv, mustBox),
			)
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirH2lFpMarkTerm(alCons(nth(2, o), alTail(ops)), b, subst, defBlk, conv, bpm, mustBox)
		} else {
			return xaAirH2lFpMarkTerm(
				alTail(ops),
				b,
				subst,
				defBlk,
				conv,
				bpm,
				xaAirH2lMarkVarsStk([]any{o}, subst, mustBox),
			)
		}
	}
}

// Scan all instructions and terminators of a function to compute the complete `must-box` set for f64
// box-elision analysis.
func xaAirH2lScanF64UsesBlks(blocks any, b any, nb any, valtbl any, subst any, defBlk any, kmap any, conv any, bpm any, pbox any, mustBox any) any {
	if (b >= nb) {
		return mustBox
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		mb1 := xaAirH2lScanF64UsesInsts(insts, 0, alLen(insts), b, valtbl, subst, defBlk, kmap, pbox, mustBox)
		term := xaAirBlkTerm(blk)
		mb2 := func() any {
			if (term == nil) {
				return mb1
			} else if (alLen(conv) == 0) {
				return xaAirH2lMarkVarsStk(xaAirTermArgs(term), subst, mb1)
			} else {
				return xaAirH2lFpMarkTerm(xaAirTermArgs(term), b, subst, defBlk, conv, bpm, mb1)
			}
		}()
		return xaAirH2lScanF64UsesBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			subst,
			defBlk,
			kmap,
			conv,
			bpm,
			pbox,
			mb2,
		)
	}
}

// Subtract `must-box` variables from box-elision candidates to form the final `elide-box-set`.
func xaAirH2lBuildElideSet(cands XaAirLStrList, mustBox XaAirLStrSet, acc XaAirLStrSet) XaAirLStrSet {
	if (cands == nil) {
		return acc
	} else {
		v := alHead(cands)
		return xaAirH2lBuildElideSet(
			alTail(cands),
			mustBox,
			func() any { if alHas(mustBox, v) { return acc }; return alPut(acc, v, true) }(),
		)
	}
}

// For converted loop edges, preserve the same-block test even when substitution roots are not box candidates.
// local
func xaAirH2lSingleDefBlocks(blocks any, b any, nb any, insts any, i any, n any, acc any) any {
	if (i < n) {
		ds := xaAirInstDsts(alVecRef(insts, i))
		return xaAirH2lSingleDefBlocks(
			blocks,
			b,
			nb,
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alPut(acc, alHead(alHead(ds)), alWrap((b - 1))) }; return acc }(),
		)
	} else if (b >= nb) {
		return acc
	} else {
		v := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirH2lSingleDefBlocks(blocks, alWrap((b + 1)), nb, v, 0, alLen(v), acc)
	}
}

// Compute the subset of box candidates whose uses can consume their unboxed representations; `mb0` holds the box
// producers that keep their box regardless (one value two box events could share, see `xa-air-h2l-fp-mat-bad`).
// local
func xaAirH2lF64ElideSet(blocks any, nb any, valtbl any, subst any, kmap any, conv any, bpm any, info any, mb0 any) any {
	cands := nth(1, info)
	if (cands == nil) {
		return map[any]any{}
	} else {
		defs := func() any { if (alLen(conv) == 0) { return alHead(info) }; return xaAirH2lSingleDefBlocks(blocks, 0, nb, nil, 0, 0, map[any]any{}) }()
		mb := xaAirH2lScanF64UsesBlks(blocks, 0, nb, valtbl, subst, defs, kmap, conv, bpm, nth(2, info), mb0)
		return xaAirH2lBuildElideSet(cands, mb, map[any]any{})
	}
}

// Drop candidates used by an instruction or terminator of another block.
func xaAirH2lLocalfPrune(blocks any, b any, nb any, cands any) any {
	if (b >= nb) {
		return cands
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		c1 := xaAirH2lLocalfPruneInsts(xaAirBlkInsts(blk), 0, b, cands)
		return xaAirH2lLocalfPrune(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return c1 }; return xaAirH2lLocalfPruneOps(xaAirTermArgs(term), b, c1) }(),
		)
	}
}

// Prune over one block's instruction operands.
func xaAirH2lLocalfPruneInsts(insts any, i any, b any, cands any) any {
	if (i >= alLen(insts)) {
		return cands
	} else {
		return xaAirH2lLocalfPruneInsts(
			insts,
			alWrap((i + 1)),
			b,
			xaAirH2lLocalfPruneOps(xaAirInstArgs(alVecRef(insts, i)), b, cands),
		)
	}
}

// Prune over an operand list (nested `blk-ref`/`sw-arm` arguments included).
func xaAirH2lLocalfPruneOps(ops any, b any, cands any) any {
	if (ops == nil) {
		return cands
	} else {
		o := alHead(ops)
		if (!pairp(o)) {
			return xaAirH2lLocalfPruneOps(alTail(ops), b, cands)
		} else if alEq(alHead(o), alSym("var")) {
			db := xaSbGetVal(nth(1, o), cands)
			return xaAirH2lLocalfPruneOps(
				alTail(ops),
				b,
				func() any { if ((db == nil) || (db == b)) { return cands }; return alDel(cands, nth(1, o)) }(),
			)
		} else if alEq(alHead(o), alSym("blk-ref")) {
			return xaAirH2lLocalfPruneOps(xaAppendFast(nth(2, o), alTail(ops)), b, cands)
		} else if alEq(alHead(o), alSym("sw-arm")) {
			return xaAirH2lLocalfPruneOps(alCons(nth(2, o), alTail(ops)), b, cands)
		} else {
			return xaAirH2lLocalfPruneOps(alTail(ops), b, cands)
		}
	}
}

// Union of two `name -> raw` maps (entries of `b` win).
func xaAirH2lMergeMaps(ks any, b any, a any) any {
	if (ks == nil) {
		return a
	} else {
		return xaAirH2lMergeMaps(alTail(ks), b, xaSbPut(alHead(ks), xaSbGetVal(alHead(ks), b), a))
	}
}

// Map block names to their AIR-H parameter lists (edge positions -> target parameters).
func xaAirH2lFpBparams(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		return xaAirH2lFpBparams(
			blocks,
			alWrap((b + 1)),
			nb,
			xaSbPut(xaAirBlkName(blk), xaAirBlkParams(blk), acc),
		)
	}
}

// True when an operand list holds only SSA variables.
func xaAirH2lFpAllVarsP(ops any) any {
	if (ops == nil) {
		return true
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("var")) {
		return xaAirH2lFpAllVarsP(alTail(ops))
	} else {
		return nil
	}
}

// Every edge passes one variable per parameter. An edge argument is unboxed before its terminator, so a conditional
// edge (`br`/`switch`) loads it even on the untaken path: there, every argument of an `f64` parameter must itself be a
// known `f64` (as edge-based inference proves for a join of f64 arms); an unconditional `jump` may rely on the target
// parameter's own fact.
// local
func xaAirH2lFpEdgesOkP(edges any, ps any, blocks any, kmap any) any {
	if (edges == nil) {
		return true
	} else {
		edge := alHead(edges)
		args := alTail(edge)
		term := xaAirBlkTerm(alVecRef(blocks, alHead(edge)))
		return alAnd(
			(xaListLen(args) == xaListLen(ps)),
			func() any {
				return alAnd(
					xaAirH2lFpAllVarsP(args),
					func() any {
						return alAnd(
							alOr(
								alEqual(alStr(xaAirTermOp(term)), "jump"),
								func() any {
									return xaAirH2lFpArgsKnownP(args, ps, kmap)
								},
							),
							func() any {
								return xaAirH2lFpEdgesOkP(alTail(edges), ps, blocks, kmap)
							},
						)
					},
				)
			},
		)
	}
}

// True when every edge argument bound to an `f64`-kind parameter is a known `f64` variable.
func xaAirH2lFpArgsKnownP(args any, ps any, kmap any) any {
	if ((args == nil) || (ps == nil)) {
		return true
	} else if (alEqual(xaSbGetVal(nth(0, alHead(ps)), kmap), "f64") &&
		(!(alEqual(xaSbGetVal(xaAirVOpArg1(alHead(args)), kmap), "f64")))) {
		return nil
	} else {
		return xaAirH2lFpArgsKnownP(alTail(args), alTail(ps), kmap)
	}
}

// Add a block's `val` parameters whose kind is `f64` to the candidate set.
func xaAirH2lFpCandParams(ps any, kmap any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		return xaAirH2lFpCandParams(
			alTail(ps),
			kmap,
			func() any { if (alEqual(alStr(nth(1, p)), "val") && alEqual(xaSbGetVal(nth(0, p), kmap), "f64")) { return xaSbPut(nth(0, p), true, acc) }; return acc }(),
		)
	}
}

// Candidate parameters of non-entry, non-handler blocks (loop headers, and joins of two or more edges: a block with a
// single incoming edge only renames its argument) that no instruction operand names and whose incoming edges all
// pass one variable per parameter (see `xa-air-h2l-fp-edges-ok-p`).
// local
func xaAirH2lFpCands(blocks any, b any, nb any, emap any, irefs any, kmap any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		ps := xaAirBlkParams(blk)
		attrs := xaAirBlkAttrs(blk)
		edges := xaSbGetVal(bname, emap)
		ok := alAnd(
			pairp(ps),
			func() any {
				return alAnd(
					pairp(edges),
					func() any {
						return alAnd(
							alOr(xaAirVHasAttrP(attrs, "loop-header"), func() any { return pairp(alTail(edges)) }),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirVHasAttrP(attrs, "handler")))),
									func() any {
										return alAnd(
											(xaSbGetVal(bname, irefs) == nil),
											func() any {
												return xaAirH2lFpEdgesOkP(edges, ps, blocks, kmap)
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
		return xaAirH2lFpCands(
			blocks,
			alWrap((b + 1)),
			nb,
			emap,
			irefs,
			kmap,
			func() any { if alTruthy(ok) { return xaAirH2lFpCandParams(ps, kmap, acc) }; return acc }(),
		)
	}
}

// Mark every candidate variable occurring anywhere in an operand stack (nested `blk-ref`/`sw-arm` included) as bad.
func xaAirH2lFpBadOps(stk any, cands any, bad any) any {
	if (stk == nil) {
		return bad
	} else {
		o := alHead(stk)
		rem := alTail(stk)
		if (!pairp(o)) {
			return xaAirH2lFpBadOps(rem, cands, bad)
		} else if alEq(alHead(o), alSym("var")) {
			return xaAirH2lFpBadOps(
				rem,
				cands,
				func() any { if alTruthy(xaSbHasP(nth(1, o), cands)) { return xaSbPut(nth(1, o), true, bad) }; return bad }(),
			)
		} else if alEq(alHead(o), alSym("blk-ref")) {
			return xaAirH2lFpBadOps(xaAppendFast(nth(2, o), rem), cands, bad)
		} else if alEq(alHead(o), alSym("sw-arm")) {
			return xaAirH2lFpBadOps(alCons(nth(2, o), rem), cands, bad)
		} else {
			return xaAirH2lFpBadOps(rem, cands, bad)
		}
	}
}

// A candidate operand of a binary f64 op stays raw only when the other operand is known f64 (else the op's cold
// runtime fallback would need the box).
func xaAirH2lFpBinOpnd(opnd any, other any, otherOrig any, cands any, kmap any, bad any) any {
	if (alEq(xaAirVOpTag(opnd), alSym("var")) &&
		alTruthy(xaSbHasP(xaAirVOpArg1(opnd), cands)) &&
		(!(alTruthy(xaAirH2lOpIsKindP(other, kmap, "f64")) ||
			alTruthy(xaAirH2lOpIsKindP(otherOrig, kmap, "f64"))))) {
		return xaSbPut(xaAirVOpArg1(opnd), true, bad)
	} else {
		return bad
	}
}

// Scan one block's instructions: candidates are fine as inline f64 consumer operands, bad anywhere else (a refinement
// the H->L substitution collapses is no use; a narrowing one stays an instruction reading the box).
func xaAirH2lFpScanInsts(insts any, i any, n any, subst any, valtbl any, cands any, kmap any, bad any) any {
	if (i >= n) {
		return bad
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		origArgs := xaAirInstArgs(ins)
		args := xaAirH2lSubstOps(origArgs, subst)
		ck := func() any {
			if (alEqual(op, "h.check") &&
				alTruthy(xaAirH2lCheckKnownP(xaAirVOpArg1(nth(0, args)), nth(1, args), kmap))) {
				return alSym("skip")
			} else if (!(alEqual(op, "h.refine"))) {
				return xaAirH2lIsF64ConsumerOpP(op, args, xaAirInstDsts(ins), xaAirInstAttrs(ins), valtbl)
			} else if alTruthy(xaAirH2lRefineNarrowsP(origArgs, kmap)) {
				return nil
			} else {
				return alSym("skip")
			}
		}()
		nbad := func() any {
			if (alEq(ck, alSym("skip")) ||
				alEq(ck, alSym("unbox")) ||
				alEq(ck, alSym("sqrt")) ||
				alEq(ck, alSym("f64-to-str"))) {
				return bad
			} else if alEq(ck, alSym("f64-set")) {
				return xaAirH2lFpBadOps([]any{nth(1, args), nth(2, args)}, cands, bad)
			} else if (alEq(ck, alSym("f64-sc1")) || alEq(ck, alSym("f64-sc2"))) {
				return xaAirH2lFpBadOps(xaAirH2lF64vScRest(ck, args), cands, bad)
			} else if alEq(ck, alSym("bin")) {
				return xaAirH2lFpBinOpnd(
					nth(2, args),
					nth(1, args),
					nth(1, origArgs),
					cands,
					kmap,
					xaAirH2lFpBinOpnd(nth(1, args), nth(2, args), nth(2, origArgs), cands, kmap, bad),
				)
			} else {
				return xaAirH2lFpBadOps(args, cands, bad)
			}
		}()
		return xaAirH2lFpScanInsts(insts, alWrap((i + 1)), n, subst, valtbl, cands, kmap, nbad)
	}
}

// Record the edge uses of one `blk-ref`: a candidate passed to a candidate parameter depends on it, to anything
// else it is bad. Returns `(bad . deps)`.
func xaAirH2lFpEdgeUses(args any, qs any, cands any, bad any, deps any) any {
	if (args == nil) {
		return alCons(bad, deps)
	} else {
		a := alHead(args)
		q := func() any { if pairp(qs) { return alHead(qs) }; return nil }()
		v := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
		if ((v == nil) || (!(alTruthy(xaSbHasP(v, cands))))) {
			return xaAirH2lFpEdgeUses(
				alTail(args),
				func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
				cands,
				bad,
				deps,
			)
		} else if (pairp(q) && alTruthy(xaSbHasP(nth(0, q), cands))) {
			return xaAirH2lFpEdgeUses(
				alTail(args),
				alTail(qs),
				cands,
				bad,
				xaSbPut(v, alCons(nth(0, q), xaSbGetVal(v, deps)), deps),
			)
		} else {
			return xaAirH2lFpEdgeUses(
				alTail(args),
				func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
				cands,
				xaSbPut(v, true, bad),
				deps,
			)
		}
	}
}

// Scan terminator operands: edges via `xa-air-h2l-fp-edge-uses`, a lone candidate under `ret` is fine, anything else
// bad. Returns `(bad . deps)`.
func xaAirH2lFpScanTerm(ops any, cands any, bpm any, bad any, deps any) any {
	if (ops == nil) {
		return alCons(bad, deps)
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			r := xaAirH2lFpEdgeUses(nth(2, o), xaSbGetVal(nth(1, o), bpm), cands, bad, deps)
			return xaAirH2lFpScanTerm(alTail(ops), cands, bpm, alHead(r), alTail(r))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirH2lFpScanTerm(alCons(nth(2, o), alTail(ops)), cands, bpm, bad, deps)
		} else {
			return xaAirH2lFpScanTerm(alTail(ops), cands, bpm, xaAirH2lFpBadOps([]any{o}, cands, bad), deps)
		}
	}
}

// True for a terminator that leaves the function (`ret`, `tailcall`, `trap`).
func xaAirH2lFpExitOpP(top any) any {
	return (alEqual(top, "ret") || alEqual(top, "tailcall") || alEqual(top, "trap"))
}

// Names of the blocks a terminator's operands branch to (`blk-ref`, also inside `sw-arm`).
func xaAirH2lFpTermSuccs(ops any, acc any) any {
	if (ops == nil) {
		return acc
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("blk-ref"))) {
		return xaAirH2lFpTermSuccs(alTail(ops), alCons(nth(1, alHead(ops)), acc))
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("sw-arm"))) {
		return xaAirH2lFpTermSuccs(alCons(nth(2, alHead(ops)), alTail(ops)), acc)
	} else {
		return xaAirH2lFpTermSuccs(alTail(ops), acc)
	}
}

// Successor names of a block (its terminator's branch targets).
func xaAirH2lFpBlkSuccs(blk any) any {
	term := xaAirBlkTerm(blk)
	if (term == nil) {
		return nil
	} else {
		return xaAirH2lFpTermSuccs(xaAirTermArgs(term), nil)
	}
}

// One backward pass adding to the final region `er` each block that leaves the function or (unless `exits-only`)
// only branches into `er`. Returns `(er . changed)`.
func xaAirH2lFpErPass(blocks any, b any, exitsOnly any, er any, changed any) any {
	if (b < 0) {
		return alCons(er, changed)
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		inP := alAnd(
			(!(term == nil)),
			func() any {
				return alAnd(
					(!(alTruthy(xaSbHasP(bname, er)))),
					func() any {
						return alOr(
							xaAirH2lFpExitOpP(top),
							func() any {
								return alAnd(
									(!alTruthy(exitsOnly)),
									func() any {
										return alAnd(
											(alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")),
											func() any {
												return xaAirH2lFpAllInP(xaAirH2lFpBlkSuccs(blk), er)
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
		return xaAirH2lFpErPass(
			blocks,
			alWrap((b - 1)),
			exitsOnly,
			func() any { if alTruthy(inP) { return xaSbPut(bname, true, er) }; return er }(),
			alOr(changed, func() any { return inP }),
		)
	}
}

// Final region: the blocks from which every path leaves the function without re-entering a cycle (least fixpoint of
// `xa-air-h2l-fp-er-pass`), so each runs at most once per call. With instruction-level edges (`irefs`: `h.case` arms)
// the terminators miss successors, so only the exit blocks themselves qualify.
func xaAirH2lFpEr(blocks any, nb any, irefs any, er any) any {
	r := xaAirH2lFpErPass(blocks, alWrap((nb - 1)), (alLen(irefs) > 0), er, nil)
	if (alTruthy(alTail(r)) && (alLen(irefs) == 0)) {
		return xaAirH2lFpEr(blocks, nb, irefs, alHead(r))
	} else {
		return alHead(r)
	}
}

// The final-region blocks reachable from the names of `stk`, as a set.
func xaAirH2lFpErReach(stk any, blocks any, bidx any, er any, seen any) any {
	if (stk == nil) {
		return seen
	} else if (alTruthy(xaSbHasP(alHead(stk), seen)) ||
		(!(alTruthy(xaSbHasP(alHead(stk), er)))) ||
		(alGet(bidx, alHead(stk)) == nil)) {
		return xaAirH2lFpErReach(alTail(stk), blocks, bidx, er, seen)
	} else {
		return xaAirH2lFpErReach(
			xaRevPrepend(xaAirH2lFpBlkSuccs(alVecRef(blocks, alGet(bidx, alHead(stk)))), alTail(stk)),
			blocks,
			bidx,
			er,
			xaSbPut(alHead(stk), true, seen),
		)
	}
}

// Box events of block `b`: the candidates its top re-boxes (`mat`) and the candidate its single-value `ret` returns
// (`r1`). Each event boxes its value afresh when the value's memo is `nil` (its box was elided).
func xaAirH2lFpEvs(b any, mat any, r1 any) any {
	ms := xaSbGetVal(b, mat)
	rv := xaSbGetVal(b, r1)
	if ((rv == nil) || alTruthy(xaAirH2lFpNameInP(rv, ms))) {
		return ms
	} else {
		return alCons(rv, ms)
	}
}

// Box events of every block of `bs`, prepended to `acc`.
func xaAirH2lFpEvsOf(bs any, mat any, r1 any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaAirH2lFpEvsOf(alTail(bs), mat, r1, xaAppendFast(xaAirH2lFpEvs(alHead(bs), mat, r1), acc))
	}
}

// Keep one box per value on every path: resolve each two box events of one path (two of one block, or one of block
// `u` and one of a final-region block `u` reaches; `us` are the event blocks) that may box one elided value. `anc`
// maps each event candidate to its final-region ancestry and `al` holds the loop-region may-alias facts. Returns
// `acc`, `(bad . mbox)`.
func xaAirH2lFpMatBad(us any, mat any, r1 any, anc any, al any, cands any, ercs any, blocks any, bidx any, er any, acc any) any {
	if (us == nil) {
		return acc
	} else {
		evs := xaAirH2lFpEvs(alHead(us), mat, r1)
		rs := mapKeys(
			xaAirH2lFpErReach(
				xaAirH2lFpBlkSuccs(alVecRef(blocks, alGet(bidx, alHead(us)))),
				blocks,
				bidx,
				er,
				map[any]any{},
			),
		)
		return xaAirH2lFpMatBad(
			alTail(us),
			mat,
			r1,
			anc,
			al,
			cands,
			ercs,
			blocks,
			bidx,
			er,
			xaAirH2lFpPairBad(evs, evs, xaAirH2lFpEvsOf(rs, mat, r1, nil), anc, al, cands, ercs, acc),
		)
	}
}

// Resolve each event of `ps` against every other event of its block (`evs`) and every event of a later block
// (`later`, where the same candidate counts too).
func xaAirH2lFpPairBad(ps any, evs any, later any, anc any, al any, cands any, ercs any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaAirH2lFpPairBad(
			alTail(ps),
			evs,
			later,
			anc,
			al,
			cands,
			ercs,
			xaAirH2lFpClashAll(
				alHead(ps),
				xaAirH2lFpDropName(alHead(ps), evs, later),
				anc,
				al,
				cands,
				ercs,
				acc,
			),
		)
	}
}

// Resolve the events of `p` and of each name of `qs`.
func xaAirH2lFpClashAll(p any, qs any, anc any, al any, cands any, ercs any, acc any) any {
	if (qs == nil) {
		return acc
	} else {
		return xaAirH2lFpClashAll(
			p,
			alTail(qs),
			anc,
			al,
			cands,
			ercs,
			xaAirH2lFpClash(p, alHead(qs), anc, al, cands, ercs, acc),
		)
	}
}

// Resolve two box events of `p` and `q`: when `q` is `p` the candidate stays boxed (`bad`, as before), else the
// shared final-region ancestry and the origins of each loop-region alias between an ancestor of each keep their box
// (`xa-air-h2l-fp-resolve`).
func xaAirH2lFpClash(p any, q any, anc any, al any, cands any, ercs any, acc any) any {
	pm := xaSbGetVal(p, anc)
	ap := func() any { if (pm == nil) { return []any{p} }; return mapKeys(pm) }()
	aq := func() any { if (xaSbGetVal(q, anc) == nil) { return xaSbPut(q, true, map[any]any{}) }; return xaSbGetVal(q, anc) }()
	if alEqual(p, q) {
		return alCons(xaSbPut(p, true, alHead(acc)), alTail(acc))
	} else {
		return xaAirH2lFpAlClash(
			ap,
			mapKeys(aq),
			al,
			cands,
			ercs,
			xaAirH2lFpResolve(xaAirH2lFpInter(ap, aq, nil), cands, ercs, acc),
		)
	}
}

// Resolve the origins of each loop-region alias between a name of `us` and a name of `vs`.
func xaAirH2lFpAlClash(us any, vs any, al any, cands any, ercs any, acc any) any {
	if (us == nil) {
		return acc
	} else {
		return xaAirH2lFpAlClash(
			alTail(us),
			vs,
			al,
			cands,
			ercs,
			xaAirH2lFpAlClash1(alHead(us), vs, al, cands, ercs, acc),
		)
	}
}

// Resolve the origins of each loop-region alias between `u` and a name of `vs`.
func xaAirH2lFpAlClash1(u any, vs any, al any, cands any, ercs any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		os := xaAirH2lFpAlGet(al, u, alHead(vs))
		return xaAirH2lFpAlClash1(
			u,
			alTail(vs),
			al,
			cands,
			ercs,
			func() any { if (os == nil) { return acc }; return xaAirH2lFpResolve(mapKeys(os), cands, ercs, acc) }(),
		)
	}
}

// Give a box to each possible origin of a shared elided value among `xs`: a box producer keeps its box (`mbox`) and
// a candidate defined outside the final region stays boxed (`bad`); a final-region candidate needs nothing, since
// its own origins are among `xs` and it then carries their box as its memo. `acc` is `(bad . mbox)`.
func xaAirH2lFpResolve(xs any, cands any, ercs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if (!(alTruthy(xaSbHasP(alHead(xs), cands)))) {
		return xaAirH2lFpResolve(
			alTail(xs),
			cands,
			ercs,
			alCons(alHead(acc), xaSbPut(alHead(xs), true, alTail(acc))),
		)
	} else if alTruthy(xaSbHasP(alHead(xs), ercs)) {
		return xaAirH2lFpResolve(alTail(xs), cands, ercs, acc)
	} else {
		return xaAirH2lFpResolve(
			alTail(xs),
			cands,
			ercs,
			alCons(xaSbPut(alHead(xs), true, alHead(acc)), alTail(acc)),
		)
	}
}

// The names of `xs` that set `m` holds, prepended to `acc`.
func xaAirH2lFpInter(xs any, m any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alTruthy(xaSbHasP(alHead(xs), m)) {
		return xaAirH2lFpInter(alTail(xs), m, alCons(alHead(xs), acc))
	} else {
		return xaAirH2lFpInter(alTail(xs), m, acc)
	}
}

// The names of `xs` other than `p`, prepended to `acc`.
func xaAirH2lFpDropName(p any, xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if alEqual(p, alHead(xs)) {
		return xaAirH2lFpDropName(p, alTail(xs), acc)
	} else {
		return xaAirH2lFpDropName(p, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Map each name of `ps` to its ancestor set along the reverse nil-flow edges `rdeps` (itself included).
func xaAirH2lFpAncMap(ps any, rdeps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alTruthy(xaSbHasP(alHead(ps), acc)) {
		return xaAirH2lFpAncMap(alTail(ps), rdeps, acc)
	} else {
		return xaAirH2lFpAncMap(
			alTail(ps),
			rdeps,
			xaSbPut(alHead(ps), xaAirH2lFpAnc([]any{alHead(ps)}, rdeps, map[any]any{}), acc),
		)
	}
}

// The names reachable from the names of `stk` along `rdeps`, as a set.
func xaAirH2lFpAnc(stk any, rdeps any, seen any) any {
	if (stk == nil) {
		return seen
	} else if alTruthy(xaSbHasP(alHead(stk), seen)) {
		return xaAirH2lFpAnc(alTail(stk), rdeps, seen)
	} else {
		return xaAirH2lFpAnc(
			xaRevPrepend(xaSbGetVal(alHead(stk), rdeps), alTail(stk)),
			rdeps,
			xaSbPut(alHead(stk), true, seen),
		)
	}
}

// Edge records `(src dst args)` of the function: source and target block names and the argument operands after
// `subst`.
func xaAirH2lFpEdges(blocks any, b any, nb any, subst any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		return xaAirH2lFpEdges(
			blocks,
			alWrap((b + 1)),
			nb,
			subst,
			func() any { if (term == nil) { return acc }; return xaAirH2lFpEdgesOps(xaAirH2lSubstOps(xaAirTermArgs(term), subst), xaAirBlkName(blk), acc) }(),
		)
	}
}

// Add the edges of a terminator's `blk-ref`/`sw-arm` operands leaving block `sn`.
func xaAirH2lFpEdgesOps(ops any, sn any, acc any) any {
	if (ops == nil) {
		return acc
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("blk-ref"))) {
		return xaAirH2lFpEdgesOps(
			alTail(ops),
			sn,
			alCons([]any{sn, nth(1, alHead(ops)), nth(2, alHead(ops))}, acc),
		)
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("sw-arm"))) {
		return xaAirH2lFpEdgesOps(alCons(nth(2, alHead(ops)), alTail(ops)), sn, acc)
	} else {
		return xaAirH2lFpEdgesOps(alTail(ops), sn, acc)
	}
}

// `(param . arg)` pairs of one edge for the target parameters `ps` that are candidates with a variable argument,
// prepended to `acc`.
func xaAirH2lFpEdgePairs(ps any, args any, cands any, acc any) any {
	if ((ps == nil) || (args == nil)) {
		return acc
	} else {
		return xaAirH2lFpEdgePairs(
			alTail(ps),
			alTail(args),
			cands,
			func() any { if (alTruthy(xaSbHasP(nth(0, alHead(ps)), cands)) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) { return alCons(alCons(nth(0, alHead(ps)), xaAirVOpArg1(alHead(args))), acc) }; return acc }(),
		)
	}
}

// Reverse nil-flow edges into final-region blocks, `q -> (v ...)`: a value `v` that may carry a `nil` memo (`ncap`:
// a candidate or an elidable box producer) passed to candidate parameter `q`, unless the source block re-boxes `v`
// first (it then passes that box as the memo). These blocks run at most once per call, so the edges are exact.
func xaAirH2lFpRdeps(es any, bpm any, er any, cands any, ncap any, mat any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		e := alHead(es)
		return xaAirH2lFpRdeps(
			alTail(es),
			bpm,
			er,
			cands,
			ncap,
			mat,
			func() any {
				if alTruthy(xaSbHasP(nth(1, e), er)) {
					return xaAirH2lFpRdepsPairs(
						xaAirH2lFpEdgePairs(xaSbGetVal(nth(1, e), bpm), nth(2, e), cands, nil),
						ncap,
						xaSbGetVal(nth(0, e), mat),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Add the nil-flow `(param . arg)` pairs of one edge (`rb`: the candidates its source block re-boxes).
func xaAirH2lFpRdepsPairs(prs any, ncap any, rb any, acc any) any {
	if (prs == nil) {
		return acc
	} else if (alTruthy(xaSbHasP(alTail(alHead(prs)), ncap)) &&
		(!(alTruthy(xaAirH2lFpNameInP(alTail(alHead(prs)), rb))))) {
		return xaAirH2lFpRdepsPairs(
			alTail(prs),
			ncap,
			rb,
			xaSbPut(
				alHead(alHead(prs)),
				alCons(alTail(alHead(prs)), xaSbGetVal(alHead(alHead(prs)), acc)),
				acc,
			),
		)
	} else {
		return xaAirH2lFpRdepsPairs(alTail(prs), ncap, rb, acc)
	}
}

// Origin set recorded for the may-alias fact of `x` and `y` in `al`, or nil.
func xaAirH2lFpAlGet(al any, x any, y any) any {
	return xaSbGetVal(y, xaSbGetVal(x, al))
}

// Add origin set `os` to the symmetric may-alias fact of `x` and `y`; returns `(al . changed)`.
func xaAirH2lFpAlAdd(al any, x any, y any, os any) any {
	old := xaAirH2lFpAlGet(al, x, y)
	nw := xaAirH2lFpSetAdd(
		mapKeys(os),
		func() any { if (old == nil) { return map[any]any{} }; return old }(),
	)
	if ((!(old == nil)) && (alLen(nw) == alLen(old))) {
		return alCons(al, nil)
	} else {
		al1 := xaSbPut(x, xaSbPut(y, nw, xaSbGetVal(x, al)), al)
		return alCons(xaSbPut(y, xaSbPut(x, nw, xaSbGetVal(y, al1)), al1), true)
	}
}

// One pass of the loop-region may-alias analysis over the edges `es` into non-final blocks. Values that may carry a
// `nil` memo alias (hold one elided box at once) as follows: two candidate parameters of the target when their edge
// arguments are one value or alias, and a parameter and a value live at the target (defined in a strict dominator,
// `dmap`) when its argument is or aliases that value. A fresh box producer of the loop body aliases nothing older,
// so a parameter shifted into another one (the previous best kept as runner-up) is not an alias. Each fact records
// the origins of the shared box. Returns `(al . changed)`.
func xaAirH2lFpAlPass(es any, bpm any, er any, cands any, ncap any, dmap any, blkidx any, idom any, al any, changed any) any {
	if (es == nil) {
		return alCons(al, changed)
	} else {
		tn := nth(1, alHead(es))
		prs := func() any { if alTruthy(xaSbHasP(tn, er)) { return nil }; return xaAirH2lFpEdgePairs(xaSbGetVal(tn, bpm), nth(2, alHead(es)), cands, nil) }()
		r := xaAirH2lFpAlEdge(prs, prs, ncap, dmap, alGet(blkidx, tn), idom, al, nil)
		return xaAirH2lFpAlPass(
			alTail(es),
			bpm,
			er,
			cands,
			ncap,
			dmap,
			blkidx,
			idom,
			alHead(r),
			alOr(changed, func() any { return alTail(r) }),
		)
	}
}

// Apply both alias rules to each `(param . arg)` pair of `ps` (`prs`: all pairs of the edge into block index `ti`).
func xaAirH2lFpAlEdge(ps any, prs any, ncap any, dmap any, ti any, idom any, al any, changed any) any {
	if (ps == nil) {
		return alCons(al, changed)
	} else {
		y := alHead(alHead(ps))
		a := alTail(alHead(ps))
		r1 := xaAirH2lFpAlR1(y, a, prs, ncap, al, changed)
		am := xaSbGetVal(a, alHead(r1))
		zs := func() any {
			if (!(alTruthy(xaSbHasP(a, ncap)))) {
				return nil
			} else if (am == nil) {
				return []any{a}
			} else {
				return alCons(a, mapKeys(am))
			}
		}()
		r2 := xaAirH2lFpAlR2(y, a, zs, prs, dmap, ti, idom, alHead(r1), alTail(r1))
		return xaAirH2lFpAlEdge(alTail(ps), prs, ncap, dmap, ti, idom, alHead(r2), alTail(r2))
	}
}

// Rule 1: parameter `y` (argument `a`) aliases each other parameter of the edge whose argument is `a` or aliases it.
func xaAirH2lFpAlR1(y any, a any, qs any, ncap any, al any, changed any) any {
	if (qs == nil) {
		return alCons(al, changed)
	} else {
		a2 := alTail(alHead(qs))
		os := func() any {
			if alEqual(y, alHead(alHead(qs))) {
				return nil
			} else if alEqual(a, a2) {
				if alTruthy(xaSbHasP(a, ncap)) {
					return xaSbPut(a, true, map[any]any{})
				} else {
					return nil
				}
			} else {
				return xaAirH2lFpAlGet(al, a, a2)
			}
		}()
		r := func() any { if (os == nil) { return alCons(al, nil) }; return xaAirH2lFpAlAdd(al, y, alHead(alHead(qs)), os) }()
		return xaAirH2lFpAlR1(
			y,
			a,
			alTail(qs),
			ncap,
			alHead(r),
			alOr(changed, func() any { return alTail(r) }),
		)
	}
}

// Rule 2: parameter `y` (argument `a`) aliases each value of `zs` (`a` itself, then the values aliasing it) that is
// live at the target: not one of its parameters (`prs`) and defined in a strict dominator of block index `ti`.
func xaAirH2lFpAlR2(y any, a any, zs any, prs any, dmap any, ti any, idom any, al any, changed any) any {
	if (zs == nil) {
		return alCons(al, changed)
	} else {
		z := alHead(zs)
		d := xaSbGetVal(z, dmap)
		os := func() any {
			if ((d == nil) ||
				(ti == nil) ||
				(d == ti) ||
				(!(alTruthy(xaAirVDomP(d, ti, idom)))) ||
				alTruthy(xaAirH2lFpPairNameP(z, prs))) {
				return nil
			} else if alEqual(z, a) {
				return xaSbPut(a, true, map[any]any{})
			} else {
				return xaAirH2lFpAlGet(al, a, z)
			}
		}()
		r := func() any { if (os == nil) { return alCons(al, nil) }; return xaAirH2lFpAlAdd(al, y, z, os) }()
		return xaAirH2lFpAlR2(
			y,
			a,
			alTail(zs),
			prs,
			dmap,
			ti,
			idom,
			alHead(r),
			alOr(changed, func() any { return alTail(r) }),
		)
	}
}

// True when `z` is the parameter of some `(param . arg)` pair of `prs`.
func xaAirH2lFpPairNameP(z any, prs any) any {
	if (prs == nil) {
		return nil
	} else if alEqual(z, alHead(alHead(prs))) {
		return true
	} else {
		return xaAirH2lFpPairNameP(z, alTail(prs))
	}
}

// The loop-region may-alias facts: `xa-air-h2l-fp-al-pass` iterated to its fixpoint (facts and origins only grow).
func xaAirH2lFpAlFix(es any, bpm any, er any, cands any, ncap any, dmap any, blkidx any, idom any, al any) any {
	r := xaAirH2lFpAlPass(es, bpm, er, cands, ncap, dmap, blkidx, idom, al, nil)
	if alTruthy(alTail(r)) {
		return xaAirH2lFpAlFix(es, bpm, er, cands, ncap, dmap, blkidx, idom, alHead(r))
	} else {
		return alHead(r)
	}
}

// Block index of each candidate parameter, added to `dmap` (which holds the box producers' blocks), and the set of
// candidates whose block is in the final region. Returns `(dmap . ercs)`.
func xaAirH2lFpCandBlks(blocks any, b any, nb any, cands any, er any, dmap any, ercs any) any {
	if (b >= nb) {
		return alCons(dmap, ercs)
	} else {
		blk := alVecRef(blocks, b)
		r := xaAirH2lFpCandBlkPs(xaAirBlkParams(blk), b, xaSbHasP(xaAirBlkName(blk), er), cands, dmap, ercs)
		return xaAirH2lFpCandBlks(blocks, alWrap((b + 1)), nb, cands, er, alHead(r), alTail(r))
	}
}

// Record the candidates among one block's parameters `ps` (block index `b`, final region when `in-er`).
func xaAirH2lFpCandBlkPs(ps any, b any, inEr any, cands any, dmap any, ercs any) any {
	if (ps == nil) {
		return alCons(dmap, ercs)
	} else if alTruthy(xaSbHasP(nth(0, alHead(ps)), cands)) {
		return xaAirH2lFpCandBlkPs(
			alTail(ps),
			b,
			inEr,
			cands,
			xaSbPut(nth(0, alHead(ps)), b, dmap),
			func() any { if alTruthy(inEr) { return xaSbPut(nth(0, alHead(ps)), true, ercs) }; return ercs }(),
		)
	} else {
		return xaAirH2lFpCandBlkPs(alTail(ps), b, inEr, cands, dmap, ercs)
	}
}

// Resolve the box events of the event blocks `us` (`xa-air-h2l-fp-mat-bad`); `pdef` maps each elidable box producer to
// its block. Returns `(bad . mbox)`: `bad` extended with the candidates that stay boxed, and the producers that keep
// their box.
func xaAirH2lFpEvBad(us any, mat any, r1 any, blocks any, nb any, blkidx any, bpm any, er any, subst any, cands any, pdef any, bad any) any {
	es := xaAirH2lFpEdges(blocks, 0, nb, subst, nil)
	ncap := xaAirH2lFpSetAdd(mapKeys(pdef), xaAirH2lFpSetAdd(mapKeys(cands), map[any]any{}))
	cb := xaAirH2lFpCandBlks(
		blocks,
		0,
		nb,
		cands,
		er,
		xaAirH2lMergeMaps(mapKeys(pdef), pdef, map[any]any{}),
		map[any]any{},
	)
	anc := xaAirH2lFpAncMap(
		xaAirH2lFpEvsOf(us, mat, r1, nil),
		xaAirH2lFpRdeps(es, bpm, er, cands, ncap, mat, map[any]any{}),
		map[any]any{},
	)
	al := xaAirH2lFpAlFix(
		es,
		bpm,
		er,
		cands,
		ncap,
		alHead(cb),
		blkidx,
		nth(2, xaAirOptBlksPri(blocks, blkidx)),
		map[any]any{},
	)
	return xaAirH2lFpMatBad(
		us,
		mat,
		r1,
		anc,
		al,
		cands,
		alTail(cb),
		blocks,
		blkidx,
		er,
		alCons(bad, map[any]any{}),
	)
}

// True when name `p` occurs in list `xs`.
func xaAirH2lFpNameInP(p any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(p, alHead(xs)) {
		return true
	} else {
		return xaAirH2lFpNameInP(p, alTail(xs))
	}
}

// Scan every block for candidate uses, returning `(bad deps rets mat r1)`: `rets` holds the candidates a single-value
// `ret` returns, `r1` maps each such block to the candidate it returns, and `mat` maps each final-region (`er`) block
// to the candidates it uses boxed. Such a block runs at most once per call, so it re-boxes the raw value there (once,
// reusing the memo) instead of keeping the parameter boxed on every iteration.
func xaAirH2lFpScanBlks(blocks any, b any, nb any, subst any, valtbl any, cands any, kmap any, bpm any, er any, bad any, deps any, rets any, mat any, r1 any) any {
	if (b >= nb) {
		return []any{bad, deps, rets, mat, r1}
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirH2lSubstOps(xaAirTermArgs(term), subst) }()
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		exitP := xaSbHasP(xaAirBlkName(blk), er)
		bad1 := xaAirH2lFpScanInsts(
			insts,
			0,
			alLen(insts),
			subst,
			valtbl,
			cands,
			kmap,
			func() any { if alTruthy(exitP) { return map[any]any{} }; return bad }(),
		)
		ret1 := (alEqual(top, "ret") &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("var")))
		rv := func() any { if alTruthy(ret1) { return xaAirVOpArg1(alHead(targs)) }; return nil }()
		r := func() any {
			if (term == nil) {
				return alCons(bad1, deps)
			} else if alTruthy(ret1) {
				return alCons(bad1, deps)
			} else if (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) {
				return xaAirH2lFpScanTerm(targs, cands, bpm, bad1, deps)
			} else {
				return alCons(xaAirH2lFpBadOps(targs, cands, bad1), deps)
			}
		}()
		bm := func() any { if alTruthy(exitP) { return alHead(r) }; return nil }()
		return xaAirH2lFpScanBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			subst,
			valtbl,
			cands,
			kmap,
			bpm,
			er,
			func() any { if alTruthy(exitP) { return bad }; return alHead(r) }(),
			alTail(r),
			func() any { if alTruthy(ret1) { return xaSbPut(rv, true, rets) }; return rets }(),
			func() any { if ((bm == nil) || (alLen(bm) == 0)) { return mat }; return xaSbPut(xaAirBlkName(blk), mapKeys(bm), mat) }(),
			func() any { if (alTruthy(ret1) && alTruthy(xaSbHasP(rv, cands))) { return xaSbPut(xaAirBlkName(blk), rv, r1) }; return r1 }(),
		)
	}
}

// Add every candidate some exit block re-boxes to the set `acc` (those parameters carry a memo).
func xaAirH2lFpMatCands(ks any, mat any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirH2lFpMatCands(alTail(ks), mat, xaAirH2lFpSetAdd(xaSbGetVal(alHead(ks), mat), acc))
	}
}

// Add the names of a list to a set.
func xaAirH2lFpSetAdd(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirH2lFpSetAdd(alTail(xs), xaSbPut(alHead(xs), true, acc))
	}
}

// Candidates that are neither bad nor (transitively) passed to a dropped candidate parameter.
func xaAirH2lFpKeep(names any, bad any, deps any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirH2lFpKeep(
			alTail(names),
			bad,
			deps,
			func() any { if alTruthy(xaSbHasP(alHead(names), bad)) { return acc }; return xaSbPut(alHead(names), true, acc) }(),
		)
	}
}

// Drop every kept candidate with a dependency outside the kept set; returns `(set . changed)`.
func xaAirH2lFpPrune(names any, deps any, keep any, changed any) any {
	if (names == nil) {
		return alCons(keep, changed)
	} else {
		v := alHead(names)
		ds := xaSbGetVal(v, deps)
		ok := xaAirH2lFpAllInP(ds, keep)
		if (alTruthy(ok) || (!(alTruthy(xaSbHasP(v, keep))))) {
			return xaAirH2lFpPrune(alTail(names), deps, keep, changed)
		} else {
			return xaAirH2lFpPrune(alTail(names), deps, alDel(keep, v), true)
		}
	}
}

// True when every name of a list is in set `m`.
func xaAirH2lFpAllInP(xs any, m any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaSbHasP(alHead(xs), m)) {
		return xaAirH2lFpAllInP(alTail(xs), m)
	} else {
		return nil
	}
}

// Iterate `xa-air-h2l-fp-prune` to its fixpoint (each pass removes at least one name, so it terminates).
func xaAirH2lFpPruneFix(deps any, keep any) any {
	r := xaAirH2lFpPrune(mapKeys(keep), deps, keep, nil)
	if alTruthy(alTail(r)) {
		return xaAirH2lFpPruneFix(deps, alHead(r))
	} else {
		return alHead(r)
	}
}

// Selected parameters that need a memo: those returned by a `ret`, and (transitively) those passed to one that does.
func xaAirH2lFpMemoFix(names any, deps any, keep any, memo any) any {
	r := xaAirH2lFpMemoPass(names, deps, keep, memo, nil)
	if alTruthy(alTail(r)) {
		return xaAirH2lFpMemoFix(names, deps, keep, alHead(r))
	} else {
		return alHead(r)
	}
}

// One propagation pass of `xa-air-h2l-fp-memo-fix`; returns `(memo . changed)`.
func xaAirH2lFpMemoPass(names any, deps any, keep any, memo any, changed any) any {
	if (names == nil) {
		return alCons(memo, changed)
	} else {
		v := alHead(names)
		if (alTruthy(xaSbHasP(v, memo)) ||
			(!(alTruthy(xaSbHasP(v, keep)))) ||
			(!(alTruthy(xaAirH2lFpAnyInP(xaSbGetVal(v, deps), memo))))) {
			return xaAirH2lFpMemoPass(alTail(names), deps, keep, memo, changed)
		} else {
			return xaAirH2lFpMemoPass(alTail(names), deps, keep, xaSbPut(v, true, memo), true)
		}
	}
}

// True when some name of a list is in set `m`.
func xaAirH2lFpAnyInP(xs any, m any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaSbHasP(alHead(xs), m)) {
		return true
	} else {
		return xaAirH2lFpAnyInP(alTail(xs), m)
	}
}

// Kept members of a candidate set.
func xaAirH2lFpOnlyKept(names any, keep any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirH2lFpOnlyKept(
			alTail(names),
			keep,
			func() any { if alTruthy(xaSbHasP(alHead(names), keep)) { return xaSbPut(alHead(names), true, acc) }; return acc }(),
		)
	}
}

// The f64 block parameters to unbox, the subset needing a memo (returned or re-boxed by an exit block), the
// block-parameter index, the exit-block re-box map and the box producers that must keep their box (see
// `xa-air-h2l-fp-mat-bad`; `pdef` maps each elidable producer to its block). Build the index only when at least one
// candidate needs edge-use analysis, and run the box-event analysis only when some block boxes a candidate (`us`).
// local
func xaAirH2lFpSelect(blocks any, nb any, blkidx any, escan any, kmap any, subst any, valtbl any, pdef any) any {
	cands := xaAirH2lFpCands(blocks, 1, nb, alHead(escan), alTail(escan), kmap, map[any]any{})
	if (alLen(cands) == 0) {
		return []any{cands, map[any]any{}, nil, map[any]any{}, map[any]any{}}
	} else {
		bpm := xaAirH2lFpBparams(blocks, 0, nb, map[any]any{})
		er := xaAirH2lFpEr(blocks, nb, alTail(escan), map[any]any{})
		r := xaAirH2lFpScanBlks(
			blocks,
			0,
			nb,
			subst,
			valtbl,
			cands,
			kmap,
			bpm,
			er,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		deps := nth(1, r)
		mat := nth(3, r)
		r1 := nth(4, r)
		us := mapKeys(xaAirH2lFpSetAdd(mapKeys(r1), xaAirH2lFpSetAdd(mapKeys(mat), map[any]any{})))
		bm := func() any { if (us == nil) { return alCons(nth(0, r), map[any]any{}) }; return xaAirH2lFpEvBad(us, mat, r1, blocks, nb, blkidx, bpm, er, subst, cands, pdef, nth(0, r)) }()
		keep := xaAirH2lFpPruneFix(deps, xaAirH2lFpKeep(mapKeys(cands), alHead(bm), deps, map[any]any{}))
		names := mapKeys(keep)
		need := xaAirH2lFpMatCands(mapKeys(mat), mat, nth(2, r))
		return []any{
			keep,
			xaAirH2lFpMemoFix(names, deps, keep, xaAirH2lFpOnlyKept(mapKeys(need), keep, map[any]any{})),
			bpm,
			mat,
			alTail(bm),
		}
	}
}

// Assign fresh raw `f64` names (and memo `val` names where `memo` asks) to each selected parameter: returns
// `((conv . seed) . st)` with `conv`: name -> (raw . memo-or-nil) and `seed`: name -> raw (the `f64-unbox-map` every
// block starts with).
func xaAirH2lFpNames(names any, memo any, conv any, seed any, st any) any {
	if (names == nil) {
		return alCons(alCons(conv, seed), st)
	} else {
		rr := xaAirH2lFreshVal(st)
		mr := func() any { if alTruthy(xaSbHasP(alHead(names), memo)) { return xaAirH2lFreshVal(alTail(rr)) }; return alCons(nil, alTail(rr)) }()
		return xaAirH2lFpNames(
			alTail(names),
			memo,
			xaSbPut(alHead(names), alCons(alHead(rr), alHead(mr)), conv),
			xaSbPut(alHead(names), alHead(rr), seed),
			alTail(mr),
		)
	}
}

// Rewrite a block's parameters: each selected one becomes its raw `f64` parameter, and the memo `val` parameters are
// appended in order.
func xaAirH2lFpBlockParams(ps any, conv any, pacc any, macc any) any {
	if (ps == nil) {
		return xaAppendFast(reverse(pacc), reverse(macc))
	} else {
		p := alHead(ps)
		c := xaSbGetVal(nth(0, p), conv)
		if (c == nil) {
			return xaAirH2lFpBlockParams(alTail(ps), conv, alCons(p, pacc), macc)
		} else {
			return xaAirH2lFpBlockParams(
				alTail(ps),
				conv,
				alCons([]any{alHead(c), "f64", nil}, pacc),
				func() any { if (alTail(c) == nil) { return macc }; return alCons([]any{alTail(c), "val", nil}, macc) }(),
			)
		}
	}
}

// Raw f64 operand and (when `want-memo`) memo operand for edge argument `a` into a selected parameter: a selected
// parameter forwards its own pair; a value with a live unboxed register passes it (memo `nil` when its box was elided,
// else the box); any other (known f64) value is loaded. Returns `((raw . memo) . st)`.
func xaAirH2lFpEdgeArg(a any, conv any, wantMemo any, st any) any {
	v := xaAirVOpArg1(a)
	c := xaSbGetVal(v, conv)
	uv := xaSbGetVal(v, xaAirH2lStF64map(st))
	if (!(c == nil)) {
		return alCons(alCons([]any{alSym("var"), alHead(c)}, func() any { if alTruthy(wantMemo) { return []any{alSym("var"), alTail(c)} }; return nil }()), st)
	} else if ((!(uv == nil)) && alTruthy(xaSbHasP(v, xaAirH2lStElidebox(st)))) {
		if alTruthy(wantMemo) {
			nr := xaAirH2lEmitFresh("val", "h.const", []any{[]any{alSym("imm-nil")}}, st)
			return alCons(alCons([]any{alSym("var"), uv}, []any{alSym("var"), alHead(nr)}), alTail(nr))
		} else {
			return alCons(alCons([]any{alSym("var"), uv}, nil), st)
		}
	} else if (!(uv == nil)) {
		return alCons(alCons([]any{alSym("var"), uv}, a), st)
	} else {
		lr := xaAirH2lEmitFresh(
			"f64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "f64"}, a, []any{alSym("imm-i"), 3}},
			st,
		)
		return alCons(alCons([]any{alSym("var"), alHead(lr)}, a), alTail(lr))
	}
}

// Rewrite the arguments of one edge into a block with selected parameters (memo arguments appended in order).
// Returns `(args . st)`.
func xaAirH2lFpEdgeArgs(args any, qs any, conv any, racc any, macc any, st any) any {
	if (args == nil) {
		return alCons(xaAppendFast(reverse(racc), reverse(macc)), st)
	} else {
		a := alHead(args)
		q := func() any { if pairp(qs) { return alHead(qs) }; return nil }()
		if (pairp(q) && alTruthy(xaSbHasP(nth(0, q), conv))) {
			wm := (!(alTail(xaSbGetVal(nth(0, q), conv)) == nil))
			r := xaAirH2lFpEdgeArg(a, conv, wm, st)
			return xaAirH2lFpEdgeArgs(
				alTail(args),
				alTail(qs),
				conv,
				alCons(alHead(alHead(r)), racc),
				func() any { if alTruthy(wm) { return alCons(alTail(alHead(r)), macc) }; return macc }(),
				alTail(r),
			)
		} else {
			return xaAirH2lFpEdgeArgs(
				alTail(args),
				func() any { if pairp(qs) { return alTail(qs) }; return nil }(),
				conv,
				alCons(a, racc),
				macc,
				st,
			)
		}
	}
}

// Rewrite the `blk-ref`/`sw-arm` operands of a terminator for targets with selected parameters. Returns `(ops . st)`.
func xaAirH2lFpTermOps(ops any, conv any, bpm any, acc any, st any) any {
	if (ops == nil) {
		return alCons(reverse(acc), st)
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			r := xaAirH2lFpEdgeArgs(nth(2, o), xaSbGetVal(nth(1, o), bpm), conv, nil, nil, st)
			return xaAirH2lFpTermOps(
				alTail(ops),
				conv,
				bpm,
				alCons([]any{alSym("blk-ref"), nth(1, o), alHead(r)}, acc),
				alTail(r),
			)
		} else if (pairp(o) &&
			alEq(alHead(o), alSym("sw-arm")) &&
			pairp(nth(2, o)) &&
			alEq(alHead(nth(2, o)), alSym("blk-ref"))) {
			b := nth(2, o)
			r := xaAirH2lFpEdgeArgs(nth(2, b), xaSbGetVal(nth(1, b), bpm), conv, nil, nil, st)
			return xaAirH2lFpTermOps(
				alTail(ops),
				conv,
				bpm,
				alCons([]any{alSym("sw-arm"), nth(1, o), []any{alSym("blk-ref"), nth(1, b), alHead(r)}}, acc),
				alTail(r),
			)
		} else {
			return xaAirH2lFpTermOps(alTail(ops), conv, bpm, alCons(o, acc), st)
		}
	}
}

// Close the current block with a (substituted) terminator, unboxing edges into selected parameters; a `ret` of a
// selected parameter returns its memo box when present and boxes the raw value otherwise.
func xaAirH2lFpClose(term any, conv any, bpm any, st any) any {
	top := alStr(xaAirTermOp(term))
	targs := xaAirTermArgs(term)
	src := xaAirTermSrc(term)
	tattrs := xaAirTermAttrs(term)
	c := func() any {
		if (alEqual(top, "ret") &&
			pairp(targs) &&
			(alTail(targs) == nil) &&
			alEq(xaAirVOpTag(alHead(targs)), alSym("var"))) {
			return xaSbGetVal(xaAirVOpArg1(alHead(targs)), conv)
		} else {
			return nil
		}
	}()
	if (!(c == nil)) {
		wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alTail(c)}}, st)
		cr := xaAirH2lEmitFresh(
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		brb := xaAirH2lFreshBlk(alTail(cr))
		brr := xaAirH2lFreshBlk(alTail(brb))
		st1 := xaAirH2lCloseBlk(
			xaAirH2lBrTerm(alHead(cr), alHead(brb), nil, alHead(brr), nil, src),
			alTail(brr),
		)
		st2 := xaAirH2lCloseBlk(
			xaAirMkTerm("ret", []any{[]any{alSym("var"), alTail(c)}}, src, tattrs),
			xaAirH2lOpenBlk(alHead(brr), nil, nil, st1),
		)
		bxr := xaAirH2lBoxF64To(alHead(c), nil, nil, nil, xaAirH2lOpenBlk(alHead(brb), nil, nil, st2))
		return xaAirH2lCloseBlk(
			xaAirMkTerm("ret", []any{[]any{alSym("var"), alHead(bxr)}}, src, tattrs),
			alTail(bxr),
		)
	} else if (alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) {
		r := xaAirH2lFpTermOps(targs, conv, bpm, nil, st)
		return xaAirH2lCloseBlk(xaAirMkTerm(xaAirTermOp(term), alHead(r), src, tattrs), alTail(r))
	} else {
		return xaAirH2lCloseBlk(term, st)
	}
}

// Re-box, at the top of an exit block, each unboxed parameter of `ps` it uses boxed (see `xa-air-h2l-fp-mat-one`).
func xaAirH2lFpMatBlk(ps any, conv any, st any) any {
	if (ps == nil) {
		return st
	} else if alTruthy(xaSbHasP(alHead(ps), conv)) {
		return xaAirH2lFpMatBlk(
			alTail(ps),
			conv,
			xaAirH2lFpMatOne(alHead(ps), xaSbGetVal(alHead(ps), conv), st),
		)
	} else {
		return xaAirH2lFpMatBlk(alTail(ps), conv, st)
	}
}

// Re-box unboxed parameter `p` (`c` = `(raw . memo-or-nil)`) once: its non-nil memo (the original box, keeping its
// identity) or else a fresh box. The block's boxed uses of `p` read the box through the substitution map, and f64
// consumers keep the raw register through `f64-unbox-map`.
func xaAirH2lFpMatOne(p any, c any, st any) any {
	src := xaAirH2lStSrc(st)
	r := func() any {
		if (alTail(c) == nil) {
			return xaAirH2lBoxF64To(alHead(c), nil, nil, nil, st)
		} else {
			wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{[]any{alSym("var"), alTail(c)}}, st)
			cr := xaAirH2lEmitFresh(
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
				alTail(wr),
			)
			brb := xaAirH2lFreshBlk(alTail(cr))
			brj := xaAirH2lFreshBlk(alTail(brb))
			jv := xaAirH2lFreshVal(alTail(brj))
			st1 := xaAirH2lCloseBlk(
				xaAirH2lBrTerm(alHead(cr), alHead(brb), nil, alHead(brj), []any{alTail(c)}, src),
				alTail(jv),
			)
			bxr := xaAirH2lBoxF64To(alHead(c), nil, nil, nil, xaAirH2lOpenBlk(alHead(brb), nil, nil, st1))
			st2 := xaAirH2lCloseBlk(xaAirH2lJumpTerm(alHead(brj), []any{alHead(bxr)}, src), alTail(bxr))
			return alCons(alHead(jv), xaAirH2lOpenBlk(alHead(brj), []any{[]any{alHead(jv), "val", nil}}, nil, st2))
		}
	}()
	st3 := alTail(r)
	st4 := xaAirH2lStSetKinds(st3, xaSbPut(alHead(r), "f64", xaAirH2lStKmap(st3)), xaAirH2lStDkmap(st3))
	return xaAirH2lStSetF64map(
		xaAirH2lStSetSubst(st4, xaSbPut(p, alHead(r), xaAirH2lStSubst(st4))),
		xaSbPut(alHead(r), alHead(c), xaAirH2lStF64map(st4)),
	)
}

// Lower all AIR-H instructions in a block's instruction vector sequentially into AIR-L.
func xaAirH2lInstsLoop(insts any, i any, n any, valtbl any, blocks any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins0 := alVecRef(insts, i)
		op0 := func() any { if vecp(ins0) { return alVecRef(ins0, 2) }; return xaAirInstOp(ins0) }()
		ins := func() any { if (alEqual(op0, "call.rt") || alEq(op0, alSym("call.rt"))) { return xaAirH2lMaybeFxuseInst(ins0, insts, i, n, valtbl, blocks, st) }; return ins0 }()
		return xaAirH2lInstsLoop(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			xaAirH2lInst(ins, valtbl, blocks, st),
		)
	}
}

// Lower every basic block of a function from AIR-H to AIR-L, resetting `f64-unbox-map` per block (to the raw
// registers of unboxed f64 parameters, `fp` = `(conv seed bpm mat)` or nil) and substituting terminator operands. An
// exit block first re-boxes the unboxed parameters it uses boxed (`mat`, see `xa-air-h2l-fp-mat-one`).
func xaAirH2lBlksLoop(blocks any, b any, nb any, valtbl any, fp any, up any, seed any, st any) any {
	if (b >= nb) {
		return st
	} else {
		blk := alVecRef(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		bs := xaWordU64BlkSetup(bname, xaAirBlkParams(blk), xaAirBlkAttrs(blk), b, fp, up, seed, valtbl, st)
		st1 := nth(0, bs)
		bvt := nth(1, bs)
		vs1 := xaAirH2lStVs(st1)
		fz := func() any { if (vs1 == nil) { return nil }; return xaSbGetVal(b, alVecRef(vs1, 7)) }()
		if (!(fz == nil)) {
			return xaAirH2lBlksLoop(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				fp,
				up,
				seed,
				xaAirH2lStSetSubst(
					xaAirH2lEmitIsBr(
						fz,
						xaAirH2lVsLeave(b, xaAirH2lInstsLoop(insts, 0, alWrap((alLen(insts) - 1)), bvt, blocks, st1)),
					),
					xaAirH2lStSubst(st),
				),
			)
		} else {
			return xaAirH2lBlksLoopTerm(blocks, b, nb, valtbl, bvt, fp, up, seed, insts, term, st1, st)
		}
	}
}

// Value table for one exit block's instructions: each re-boxed parameter's box (its substitute) borrows the
// parameter's own entry (a boxed `val` with its `f64` facts), so type and fact queries on the box still answer.
func xaAirH2lFpMatVt(ps any, subst any, valtbl any) any {
	if (ps == nil) {
		return valtbl
	} else if alTruthy(xaSbHasP(alHead(ps), subst)) {
		return xaAirH2lFpMatVt(
			alTail(ps),
			subst,
			alPut(valtbl, xaSbGetVal(alHead(ps), subst), alGet(valtbl, alHead(ps))),
		)
	} else {
		return xaAirH2lFpMatVt(alTail(ps), subst, valtbl)
	}
}

// Lower block `b`'s instructions and its own terminator (the unfused path of `xa-air-h2l-blks-loop`), then continue;
// `bvt` is the value table for this block's instructions (`valtbl` plus any re-boxed parameter).
func xaAirH2lBlksLoopTerm(blocks any, b any, nb any, valtbl any, bvt any, fp any, up any, seed any, insts any, term any, st1 any, st any) any {
	st2 := xaAirH2lVsLeave(b, xaAirH2lInstsLoop(insts, 0, alLen(insts), bvt, blocks, st1))
	sub2 := xaAirH2lStSubst(st2)
	nterm := func() any {
		if (term == nil) {
			return nil
		} else if (alLen(sub2) == 0) {
			return term
		} else {
			targs := xaAirTermArgs(term)
			ntargs := xaAirH2lSubstOps(targs, sub2)
			if alEq(ntargs, targs) {
				return term
			} else {
				return xaAirMkTerm(xaAirTermOp(term), ntargs, xaAirTermSrc(term), xaAirTermAttrs(term))
			}
		}
	}()
	return xaAirH2lBlksLoop(
		blocks,
		alWrap((b + 1)),
		nb,
		valtbl,
		fp,
		up,
		seed,
		xaAirH2lStSetSubst(xaWordU64CloseBoth(nterm, fp, up, valtbl, blocks, st2), xaAirH2lStSubst(st)),
	)
}

// Append all deferred per-function shared cold trap blocks at the end of the lowered function.
func xaAirH2lEmitSharedTrapBlks(ents any, st any) any {
	if (ents == nil) {
		return st
	} else {
		e := alHead(ents)
		return xaAirH2lEmitSharedTrapBlks(
			alTail(ents),
			xaAirH2lEmitTrapBlk(alHead(alTail(e)), alHead(e), alTail(alTail(e)), st),
		)
	}
}

// Root SSA name of a `var` operand through the refine/check substitution map, else nil.
func xaAirH2lVsRoot(op any, subst any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaAirH2lResolveVar(xaAirVOpArg1(op), subst, 0)
	} else {
		return nil
	}
}

// Constant non-negative index `k` of an element-read index operand (a raw `i64` immediate or a constant fixnum).
func xaAirH2lVsConstIdx(io any, valtbl any, blocks any) any {
	isI64 := alEqual(xaAirVOpType(io, valtbl), "i64")
	return xaAirH2lConstNonnegIdx(
		io,
		isI64,
		func() any { if alTruthy(isI64) { return nil }; return xaAirH2lConstFixnum(io, valtbl, blocks) }(),
		268435454,
	)
}

// True for the runtime length routines of a vector family whose result is the element count the header stores at
// +3: exactly the quantity `vec-len`/`len` return and every element bounds check compares against.
func xaAirH2lVsTlenRtP(cn any) any {
	return (alEqual(cn, "rt_b_vec_len") ||
		alEqual(cn, "rt_b_f64_vec_len") ||
		alEqual(cn, "rt_b_i64_vec_len") ||
		alEqual(cn, "rt_b_f32_vec_len") ||
		alEqual(cn, "rt_b_i32_vec_len") ||
		alEqual(cn, "rt_b_u8_vec_len"))
}

// Kind a length routine verifies before returning the count, as the short tag the length keys carry: "gen" for
// polymorphic `len` (which accepts strings, lists and maps and verifies no vector kind at all) and one tag per
// vector family. Nil for anything that is not a length routine. Keys are partitioned by this tag so a length a
// dominating read produced under one kind never stands in for a read that must still verify a different one.
func xaAirH2lVsLenKt(cn any) any {
	if alEqual(cn, "rt_b_len") {
		return "gen"
	} else if alEqual(cn, "rt_b_vec_len") {
		return "vec"
	} else if alEqual(cn, "rt_b_f64_vec_len") {
		return "f64v"
	} else if alEqual(cn, "rt_b_i64_vec_len") {
		return "i64v"
	} else if alEqual(cn, "rt_b_f32_vec_len") {
		return "f32v"
	} else if alEqual(cn, "rt_b_i32_vec_len") {
		return "i32v"
	} else if alEqual(cn, "rt_b_u8_vec_len") {
		return "u8v"
	} else if alEqual(cn, "rt_b_string_length") {
		return "str"
	} else {
		return nil
	}
}

// Verified kind of a length-read descriptor tag, else nil for the element-read and `h.vec.new` tags. `h.vec.len`
// ("L") verifies the plain vector kind exactly as `rt_b_vec_len` ("Nvec") does, so both carry "vec".
func xaAirH2lVsTagKt(tag any) any {
	if alEqual(tag, "L") {
		return "vec"
	} else if alEqual(tag, "Ngen") {
		return "gen"
	} else if alEqual(tag, "Nvec") {
		return "vec"
	} else if alEqual(tag, "Nf64v") {
		return "f64v"
	} else if alEqual(tag, "Ni64v") {
		return "i64v"
	} else if alEqual(tag, "Nf32v") {
		return "f32v"
	} else if alEqual(tag, "Ni32v") {
		return "i32v"
	} else if alEqual(tag, "Nu8v") {
		return "u8v"
	} else if alEqual(tag, "Nstr") {
		return "str"
	} else {
		return nil
	}
}

// Kind tags of the typed length families, in key order: the facts a polymorphic `len` may soundly reuse, since
// each one was established by a routine that proved its container kind before returning the element/byte count.
func xaAirH2lVsKindTags() any {
	return []any{"vec", "f64v", "i64v", "f32v", "i32v", "u8v", "str"}
}

// True for the runtime element-read routines of a typed vector: a completed read proves the stored count
// exceeds the index (unlike `rt_b_at` on a list, which yields nil past the end).
func xaAirH2lVsTrefRtP(cn any) any {
	return (alEqual(cn, "rt_b_f64_vec_ref") ||
		alEqual(cn, "rt_b_i64_vec_ref") ||
		alEqual(cn, "rt_b_f32_vec_ref") ||
		alEqual(cn, "rt_b_i32_vec_ref") ||
		alEqual(cn, "rt_b_u8_vec_ref"))
}

// Constant negative index `k` (`-1` = last element) of an element-read index operand, else nil. Only `vec-ref`
// and the typed `*-vec-ref` routines resolve a negative index against the length, so only they use this.
func xaAirH2lVsNegIdx(io any, valtbl any, blocks any) any {
	isI64 := alEqual(xaAirVOpType(io, valtbl), "i64")
	k := func() any {
		if (alTruthy(isI64) && alEq(xaAirVOpTag(io), alSym("imm-i"))) {
			return xaAirVOpArg1(io)
		} else if alTruthy(isI64) {
			return nil
		} else {
			c := xaAirH2lConstFixnum(io, valtbl, blocks)
			if pairp(c) {
				return alTail(c)
			} else {
				return nil
			}
		}
	}()
	if (numberp(k) && (f64p(k) == nil) && (k < 0) && (k > -268435454)) {
		return k
	} else {
		return nil
	}
}

// Vector-read descriptor `(tag root k)` of a single-destination AIR-H instruction: "L" `h.vec.len`, "N<kind>" a
// length routine tagged with the kind it verifies ("Ngen" polymorphic `rt_b_len`, "Nvec", "Nf64v", "Ni64v",
// "Nf32v", "Ni32v", "Nu8v"), "R" constant-index `h.vec.ref`, "A" constant-index `rt_b_at`, "T" constant-index
// typed `rt_b_*_vec_ref`, "G" negative constant-index `vec-ref` / typed `*-vec-ref`, "V" `h.vec.new`
// (root = its result, k = its length).
func xaAirH2lVsDesc(op any, ins any, subst any, valtbl any, blocks any) any {
	if (!(alEqual(op, "call.rt") || alEqual(op, "h.str.len") || alTruthy(stringEqAt(op, 0, "h.vec.")))) {
		return nil
	} else {
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		if ((!pairp(dsts)) || pairp(alTail(dsts)) || (!(alEqual(xaAirVDstType(alHead(dsts)), "val")))) {
			return nil
		} else if alEqual(op, "h.vec.len") {
			r := func() any { if pairp(args) { return xaAirH2lVsRoot(alHead(args), subst) }; return nil }()
			if (r == nil) {
				return nil
			} else {
				return []any{"L", r, nil}
			}
		} else if alEqual(op, "h.str.len") {
			r := func() any { if pairp(args) { return xaAirH2lVsRoot(alHead(args), subst) }; return nil }()
			if (r == nil) {
				return nil
			} else {
				return []any{"Nstr", r, nil}
			}
		} else if alEqual(op, "h.vec.ref") {
			if (pairp(args) && pairp(alTail(args))) {
				r := xaAirH2lVsRoot(alHead(args), subst)
				k := xaAirH2lVsConstIdx(nth(1, args), valtbl, blocks)
				if (r == nil) {
					return nil
				} else if (!(k == nil)) {
					return []any{"R", r, k}
				} else {
					nk := xaAirH2lVsNegIdx(nth(1, args), valtbl, blocks)
					if (nk == nil) {
						return nil
					} else {
						return []any{"G", r, nk}
					}
				}
			} else {
				return nil
			}
		} else if alEqual(op, "h.vec.new") {
			return []any{"V", alHead(alHead(dsts)), xaListLen(args)}
		} else if (alEqual(op, "call.rt") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			cn := alStr(xaAirVOpArg1(alHead(args)))
			if ((!(xaAirH2lVsLenKt(cn) == nil)) && (xaListLen(args) == 2)) {
				r := xaAirH2lVsRoot(nth(1, args), subst)
				if (r == nil) {
					return nil
				} else {
					return []any{alCat("N", xaAirH2lVsLenKt(cn)), r, nil}
				}
			} else if (alEqual(cn, "rt_b_at") && (xaListLen(args) == 3)) {
				r := xaAirH2lVsRoot(nth(1, args), subst)
				k := xaAirH2lVsConstIdx(nth(2, args), valtbl, blocks)
				if ((r == nil) || (k == nil)) {
					return nil
				} else {
					return []any{"A", r, k}
				}
			} else if (alTruthy(xaAirH2lVsTrefRtP(cn)) && (xaListLen(args) == 3)) {
				r := xaAirH2lVsRoot(nth(1, args), subst)
				k := xaAirH2lVsConstIdx(nth(2, args), valtbl, blocks)
				if (r == nil) {
					return nil
				} else if (!(k == nil)) {
					return []any{"T", r, k}
				} else {
					nk := xaAirH2lVsNegIdx(nth(2, args), valtbl, blocks)
					if (nk == nil) {
						return nil
					} else {
						return []any{"G", r, nk}
					}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// In-place FBIP updates disable vector read reuse, but not length facts or header-subtag checks.
func xaAirH2lVsFbipP(op any, args any) any {
	return alOr(
		alAnd((alLen(op) >= 6), func() any { return stringEqAt(op, alWrap((alLen(op) - 6)), ".reuse") }),
		func() any {
			return alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
								func() any {
									return stringEqAt(alStr(xaAirVOpArg1(alHead(args))), 0, "rt_fbip_")
								},
							)
						},
					)
				},
			)
		},
	)
}

// Read-key string of descriptor tag `tag` on `root` (with constant index `k` for element reads).
func xaAirH2lVsKey(tag any, root any, k any) any {
	if (k == nil) {
		return xaCat3(tag, "|", root)
	} else {
		return xaCat5(tag, "|", root, "|", alStr(k))
	}
}

// Defining AIR-H instruction of SSA value `vn` (via the value table), or nil for parameters and unknown values.
func xaAirH2lVsDefInst(vn any, valtbl any, blocks any) any {
	ve := xaAirVValEntry(vn, valtbl)
	if (!pairp(ve)) {
		return nil
	} else {
		t3 := alTail(alTail(alTail(ve)))
		vb := alHead(t3)
		vi := alHead(alTail(t3))
		if ((!numberp(vb)) || (!numberp(vi)) || (vb < 0) || (vi < 0) || (vb >= alLen(blocks))) {
			return nil
		} else {
			insts := xaAirBlkInsts(alVecRef(blocks, vb))
			if (vi >= alLen(insts)) {
				return nil
			} else {
				return alVecRef(insts, vi)
			}
		}
	}
}

// Relation of a comparison opcode on fixnums as 'ge/'gt/'le/'lt/'eq, else nil.
func xaAirH2lVsRel(op any) any {
	if (alEqual(op, "h.fx.ge") || alEqual(op, "h.ge")) {
		return alSym("ge")
	} else if (alEqual(op, "h.fx.gt") || alEqual(op, "h.gt")) {
		return alSym("gt")
	} else if (alEqual(op, "h.fx.le") || alEqual(op, "h.le")) {
		return alSym("le")
	} else if (alEqual(op, "h.fx.lt") || alEqual(op, "h.lt")) {
		return alSym("lt")
	} else if (alEqual(op, "h.fx.eq") || alEqual(op, "h.num.eq") || alEqual(op, "h.eq")) {
		return alSym("eq")
	} else {
		return nil
	}
}

// Relation with its operands swapped.
func xaAirH2lVsFlip(rel any) any {
	if alEq(rel, alSym("ge")) {
		return alSym("le")
	} else if alEq(rel, alSym("gt")) {
		return alSym("lt")
	} else if alEq(rel, alSym("le")) {
		return alSym("ge")
	} else if alEq(rel, alSym("lt")) {
		return alSym("gt")
	} else {
		return rel
	}
}

// Raise the proven minimum length of `root` in `ml` to `n` (bounds below 1 prove nothing).
func xaAirH2lVsRaise(root any, n any, ml any) any {
	old := xaSbGetVal(root, ml)
	if ((n < 1) || ((!(old == nil)) && (old >= n))) {
		return ml
	} else {
		return xaSbPut(root, n, ml)
	}
}

// Key of the exact-length fact of `root` under verified kind `kt` in the length-fact map (`E|<kt>|<root>`): the
// length read of `root` on this edge is exactly `N`, not merely at least `N`, and the routine that proved it
// verified kind `kt`. Partitioning by kind keeps a fact a polymorphic `len` (or one vector family) established
// from folding a read that must still verify a different kind. `P|` and `A|` (`at` reads) share the same map.
func xaAirH2lVsExactKey(root any, kt any) any {
	return xaCat4("E|", kt, "|", root)
}

// Record `length(root) == n` as verified under kind `kt` (a `len == N` branch edge, or the exact size of an
// `h.vec.new`). A later contradictory fact of the same kind simply replaces this one: it dominates, and two
// different exact lengths of one value make the code holding both unreachable.
func xaAirH2lVsSetExact(root any, kt any, n any, ml any) any {
	if ((root == nil) || (kt == nil) || (n < 0)) {
		return ml
	} else {
		return xaSbPut(xaAirH2lVsExactKey(root, kt), n, ml)
	}
}

// Exact length proven for `root` under verified kind `kt`, else nil.
func xaAirH2lVsExactGet(root any, kt any, ml any) any {
	if ((root == nil) || (kt == nil)) {
		return nil
	} else {
		return xaSbGetVal(xaAirH2lVsExactKey(root, kt), ml)
	}
}

// Exact length proven for `root` under any kind in `kts`, else nil. Only a read whose own verification is implied
// by the fact's kind may use this: a fact of any vector family proves both the kind and the element count a
// polymorphic `len` would return, and every negative constant index resolves against that same count once the
// read's own kind check has passed.
func xaAirH2lVsExactAny(root any, kts any, ml any) any {
	if ((root == nil) || (kts == nil)) {
		return nil
	} else {
		v := xaAirH2lVsExactGet(root, alHead(kts), ml)
		if (v == nil) {
			return xaAirH2lVsExactAny(root, alTail(kts), ml)
		} else {
			return v
		}
	}
}

// Exact length of `root` proven under any kind: the polymorphic fact first, then each vector family's. Only a read
// whose own verification the fact's kind implies may use it: every family's fact proves both the kind and the
// element count `len` returns, and a negative constant index resolves against that count once the read's own kind
// check has passed.
func xaAirH2lVsExactAnyKind(root any, ml any) any {
	g := xaAirH2lVsExactGet(root, "gen", ml)
	if (g == nil) {
		return xaAirH2lVsExactAny(root, xaAirH2lVsKindTags(), ml)
	} else {
		return g
	}
}

// Minimum length implied by `len REL k` having truth value `truth` (nil when it bounds nothing from below).
func xaAirH2lVsBound(rel any, truth any, k any) any {
	if (alTruthy(truth) && (alEq(rel, alSym("ge")) || alEq(rel, alSym("eq")))) {
		return k
	} else if (alTruthy(truth) && alEq(rel, alSym("gt"))) {
		return alWrap((k + 1))
	} else if ((!alTruthy(truth)) && alEq(rel, alSym("lt"))) {
		return k
	} else if ((!alTruthy(truth)) && alEq(rel, alSym("le"))) {
		return alWrap((k + 1))
	} else {
		return nil
	}
}

// Add the length facts of branch condition `c-op` taking value `truth`: a comparison of a length read (`lenof` maps
// length-read results to `(root . kind)`, the value read and the kind that read verified) with a fixnum constant
// raises the minimum length, and a true `len == N` edge also pins the exact length under that kind (which folds
// later length reads verifying the same kind, and proves constant indices in bounds).
func xaAirH2lVsCondFact(cOp any, truth any, valtbl any, blocks any, lenof any, ml any) any {
	ins := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks) }; return nil }()
	if (ins == nil) {
		return ml
	} else {
		rel := xaAirH2lVsRel(alStr(xaAirInstOp(ins)))
		args := xaAirInstArgs(ins)
		if ((rel == nil) || (!(xaListLen(args) == 2))) {
			return ml
		} else {
			a := nth(0, args)
			b := nth(1, args)
			ra := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaSbGetVal(xaAirVOpArg1(a), lenof) }; return nil }()
			rb := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaSbGetVal(xaAirVOpArg1(b), lenof) }; return nil }()
			kb := func() any { if (ra == nil) { return nil }; return xaAirH2lConstFixnum(b, valtbl, blocks) }()
			ka := func() any { if ((!(ra == nil)) || (rb == nil)) { return nil }; return xaAirH2lConstFixnum(a, valtbl, blocks) }()
			rp := func() any { if (kb == nil) { return rb }; return ra }()
			root := func() any { if (rp == nil) { return nil }; return alHead(rp) }()
			kt := func() any { if (rp == nil) { return nil }; return alTail(rp) }()
			rel2 := func() any { if (kb == nil) { return xaAirH2lVsFlip(rel) }; return rel }()
			kc := func() any { if (kb == nil) { return ka }; return kb }()
			k := func() any { if (kc == nil) { return nil }; return alTail(kc) }()
			n := func() any { if (k == nil) { return nil }; return xaAirH2lVsBound(rel2, truth, k) }()
			ml1 := func() any { if ((n == nil) || (root == nil)) { return ml }; return xaAirH2lVsRaise(root, n, ml) }()
			if (alTruthy(truth) && alEq(rel2, alSym("eq")) && (!(k == nil)) && (k >= 0)) {
				return xaAirH2lVsSetExact(root, kt, k, ml1)
			} else {
				return ml1
			}
		}
	}
}

// Length facts on entry to block `b` from its single predecessor `p`'s `br` terminator: the constant length bounds of
// `xa-air-h2l-vs-cond-fact`, then the relational facts of `xa-air-h2l-bce-cond-fact`.
func xaAirH2lVsEdgeFact(p any, b any, blocks any, subst any, valtbl any, lenof any, ml any) any {
	term := xaAirBlkTerm(alVecRef(blocks, p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((term == nil) ||
		(!(alEqual(alStr(xaAirTermOp(term)), "br"))) ||
		(!(xaListLen(targs) == 3)) ||
		(!(alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")))) ||
		(!(alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))))) {
		return ml
	} else {
		bname := xaAirBlkName(alVecRef(blocks, b))
		tn := nth(1, nth(1, targs))
		fname := nth(1, nth(2, targs))
		truth := func() any {
			if (alEqual(tn, bname) && (!(alEqual(fname, bname)))) {
				return true
			} else if (alEqual(fname, bname) && (!(alEqual(tn, bname)))) {
				return alSym("f")
			} else {
				return nil
			}
		}()
		if (truth == nil) {
			return ml
		} else {
			tv := alEq(truth, true)
			return xaAirH2lBceCondFact(
				nth(0, targs),
				tv,
				subst,
				valtbl,
				blocks,
				lenof,
				xaAirH2lVsCondFact(nth(0, targs), tv, valtbl, blocks, lenof, ml),
			)
		}
	}
}

// Truth of comparison `ins` (a length read against a fixnum constant, either operand order) implied by the proven
// minimum lengths `ml` (lengths are never negative): 't, 'f, or nil when undecided. Only plain `ml` keys count: the
// `A|` keys that `at` reads raise do not bound list lengths (`at` past a list's end yields nil).
func xaAirH2lVsCmpTruth(op any, ins any, valtbl any, blocks any, lenof any, ml any) any {
	rel := xaAirH2lVsRel(op)
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if ((rel == nil) ||
		(!(xaListLen(args) == 2)) ||
		(!pairp(dsts)) ||
		pairp(alTail(dsts)) ||
		(!(alEqual(xaAirVDstType(alHead(dsts)), "b1")))) {
		return nil
	} else {
		a := nth(0, args)
		b := nth(1, args)
		ra := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaSbGetVal(xaAirVOpArg1(a), lenof) }; return nil }()
		rb := func() any { if ((ra == nil) && alEq(xaAirVOpTag(b), alSym("var"))) { return xaSbGetVal(xaAirVOpArg1(b), lenof) }; return nil }()
		kc := func() any {
			if (!(ra == nil)) {
				return xaAirH2lConstFixnum(b, valtbl, blocks)
			} else if (!(rb == nil)) {
				return xaAirH2lConstFixnum(a, valtbl, blocks)
			} else {
				return nil
			}
		}()
		if (kc == nil) {
			return nil
		} else {
			r := func() any { if (ra == nil) { return xaAirH2lVsFlip(rel) }; return rel }()
			m0 := xaSbGetVal(alHead(func() any { if (ra == nil) { return rb }; return ra }()), ml)
			m := func() any { if (m0 == nil) { return 0 }; return m0 }()
			k := alTail(kc)
			if (alEq(r, alSym("ge")) && (m >= k)) {
				return true
			} else if (alEq(r, alSym("gt")) && (m > k)) {
				return true
			} else if (alEq(r, alSym("lt")) && (m >= k)) {
				return alSym("f")
			} else if (alEq(r, alSym("le")) && (m > k)) {
				return alSym("f")
			} else if (alEq(r, alSym("eq")) && (m > k)) {
				return alSym("f")
			} else {
				return nil
			}
		}
	}
}

// Extract the `var` operand when `c-op` is `l.eq (l.and (l.load i64 v -5) 248) 104`, proving `v` is a plain
// tag-5 boxed vector (subtag 104); returns its resolved root name or nil.
func xaAirH2lVsPlainCondRoot(cOp any, subst any, valtbl any, blocks any) any {
	cins := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks) }; return nil }()
	if ((cins == nil) ||
		(!(alEqual(alStr(xaAirInstOp(cins)), "l.eq"))) ||
		(!(xaListLen(xaAirInstArgs(cins)) == 2))) {
		return nil
	} else {
		ca := xaAirInstArgs(cins)
		subOp := func() any {
			if (alEq(xaAirVOpTag(nth(1, ca)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, ca)), 104)) {
				return nth(0, ca)
			} else if (alEq(xaAirVOpTag(nth(0, ca)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(0, ca)), 104)) {
				return nth(1, ca)
			} else {
				return nil
			}
		}()
		sins := func() any { if ((!(subOp == nil)) && alEq(xaAirVOpTag(subOp), alSym("var"))) { return xaAirH2lVsDefInst(xaAirVOpArg1(subOp), valtbl, blocks) }; return nil }()
		if ((sins == nil) ||
			(!(alEqual(alStr(xaAirInstOp(sins)), "l.and"))) ||
			(!(xaListLen(xaAirInstArgs(sins)) == 2))) {
			return nil
		} else {
			sa := xaAirInstArgs(sins)
			hdrOp := func() any {
				if (alEq(xaAirVOpTag(nth(1, sa)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, sa)), 248)) {
					return nth(0, sa)
				} else if (alEq(xaAirVOpTag(nth(0, sa)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(0, sa)), 248)) {
					return nth(1, sa)
				} else {
					return nil
				}
			}()
			hins := func() any { if ((!(hdrOp == nil)) && alEq(xaAirVOpTag(hdrOp), alSym("var"))) { return xaAirH2lVsDefInst(xaAirVOpArg1(hdrOp), valtbl, blocks) }; return nil }()
			if ((!(hins == nil)) &&
				alEqual(alStr(xaAirInstOp(hins)), "l.load") &&
				(xaListLen(xaAirInstArgs(hins)) == 3) &&
				alTruthy(func() any {
					ha := xaAirInstArgs(hins)
					return (alEq(xaAirVOpTag(nth(0, ha)), alSym("imm-type")) &&
						alEqual(alStr(xaAirVOpArg1(nth(0, ha))), "i64") &&
						alEq(xaAirVOpTag(nth(2, ha)), alSym("imm-i")) &&
						alEqual(xaAirVOpArg1(nth(2, ha)), -5))
				}())) {
				return xaAirH2lVsRoot(nth(1, xaAirInstArgs(hins)), subst)
			} else {
				return nil
			}
		}
	}
}

// Plain-vector (`subtag 104`) edge facts on entry to block `b` from its single predecessor `p`'s `br` terminator.
func xaAirH2lVsEdgePlain(p any, b any, blocks any, subst any, valtbl any, plain any) any {
	term := xaAirBlkTerm(alVecRef(blocks, p))
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((term == nil) ||
		(!(alEqual(alStr(xaAirTermOp(term)), "br"))) ||
		(!(xaListLen(targs) == 3)) ||
		(!(alEq(xaAirVOpTag(nth(1, targs)), alSym("blk-ref")))) ||
		(!(alEq(xaAirVOpTag(nth(2, targs)), alSym("blk-ref"))))) {
		return plain
	} else {
		bname := xaAirBlkName(alVecRef(blocks, b))
		tn := nth(1, nth(1, targs))
		fname := nth(1, nth(2, targs))
		if (alEqual(tn, bname) && (!(alEqual(fname, bname)))) {
			pr := xaAirH2lVsPlainCondRoot(nth(0, targs), subst, valtbl, blocks)
			if (pr == nil) {
				return plain
			} else {
				return xaSbPut(pr, true, plain)
			}
		} else {
			return plain
		}
	}
}

// Extract vector root for dynamic-index `h.vec.ref` / `rt_b_at` (for recording plain-vec reads).
func xaAirH2lVsDynVecRoot(ins any, subst any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if ((!pairp(dsts)) || pairp(alTail(dsts)) || (!(alEqual(xaAirVDstType(alHead(dsts)), "val")))) {
		return nil
	} else if (alEqual(op, "h.vec.ref") && pairp(args)) {
		return xaAirH2lVsRoot(alHead(args), subst)
	} else if (alEqual(op, "call.rt") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_at")) {
		return xaAirH2lVsRoot(nth(1, args), subst)
	} else {
		return nil
	}
}

// Collect resolved SSA variable names of `h.vec.new` arguments (<= 12 elements, all `'var`), or nil.
func xaAirH2lVsVnArgs(args any, subst any, cse any, acc any) any {
	if (args == nil) {
		return xaAirListToVec(reverse(acc))
	} else if (!(alEq(xaAirVOpTag(alHead(args)), alSym("var")))) {
		return nil
	} else {
		r0 := xaAirH2lResolveVar(xaAirVOpArg1(alHead(args)), subst, 0)
		r1 := xaAirH2lResolveVar(r0, cse, 0)
		return xaAirH2lVsVnArgs(alTail(args), subst, cse, alCons(r1, acc))
	}
}

// Recognize `(l.load (imm-type "val") v (imm-i off))` at a plain-vector element slot (`off = 11 + 8*k`, `k >= 0`),
// returning `(root . k)` or nil.
func xaAirH2lVsVloadSlot(ins any, subst any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	if (alEqual(op, "l.load") &&
		pairp(dsts) &&
		(alTail(dsts) == nil) &&
		alEqual(xaAirVDstType(alHead(dsts)), "val") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(nth(0, args))), "val") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(2, args)), alSym("imm-i"))) {
		off := xaAirVOpArg1(nth(2, args))
		if (numberp(off) && (!f64p(off)) && (off >= 11) && ((alWrap((off - 11)) & 7) == 0)) {
			return alCons(xaAirH2lVsRoot(nth(1, args), subst), alShr(alWrap((off - 11)), 3))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when a call, raw write, volatile read or fence invalidates heap-vector forwarding.
func xaAirH2lVsCallClobbersP(ins any) any {
	op0 := xaAirInstOp(ins)
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	if (alEqual(op, "call") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "call.u") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.fence")) {
		return true
	} else if alEqual(op, "call.rt") {
		args := xaAirInstArgs(ins)
		cn := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return "" }()
		return (!(alEqual(cn, "rt_b_at") ||
			alEqual(cn, "rt_b_len") ||
			alEqual(cn, "rt_b_vec_len") ||
			alEqual(cn, "rt_b_vec_ref") ||
			alEqual(cn, "rt_b_string_length") ||
			alEqual(cn, "rt_b_char_code_at")))
	} else {
		return nil
	}
}

// Look up an intra-block forwarded element variable from `vne` (`root -> elem-vec`) for slot `k`, else nil.
func xaAirH2lVsVneGet(root any, k any, vne any) any {
	if ((alLen(vne) == 0) || (root == nil) || (k == nil) || (k < 0)) {
		return nil
	} else {
		ev := xaSbGetVal(root, vne)
		if ((!(ev == nil)) && (k < alLen(ev))) {
			return alVecRef(ev, k)
		} else {
			return nil
		}
	}
}

// Walk one block's instructions with the reads available (`avail`: key -> result), length bounds (`ml`),
// proven plain-vector (`subtag 104`) set (`plain`), and intra-block `h.vec.new` elements (`vne`).
// `acc` is `(vec cse inb lenof cmpk plain-insts)`. Returns `((list avail ml plain) . acc)`.
// True when element read `tag` on `root` may stand in for a dominated identical read: never for `at` ("A": each read
// of a packed float or wide i64 element boxes afresh), and for `h.vec.ref` ("R") only on a vector this function built
// with `h.vec.new` (marked `P|root` in `ml`: its slots hold values, whereas a raw f64 struct field boxes afresh).
func xaAirH2lVsReuseP(tag any, root any, ml any) any {
	return (alEqual(tag, "R") && (!(xaSbGetVal(alCat("P|", root), ml) == nil)))
}

// Result of a dominating length read of `root` that a polymorphic `len` read may stand down for: any typed
// family's read, which verified its kind and returned the same element count `len` would. The reverse never
// holds, so a typed read only ever reuses its own kind's key.
func xaAirH2lVsGenPrev(root any, kts any, avail any) any {
	if (kts == nil) {
		return nil
	} else {
		v := xaSbGetVal(xaAirH2lVsKey(alCat("N", alHead(kts)), root, nil), avail)
		if (v == nil) {
			return xaAirH2lVsGenPrev(root, alTail(kts), avail)
		} else {
			return v
		}
	}
}

// Walk block instructions in order, recording verified vector shapes and redundant reads.
func xaAirH2lVsInsts(insts any, i any, n any, subst any, valtbl any, blocks any, dataMap any, cseOk any, avail any, ml any, plain any, vne any, acc any) any {
	if (i >= n) {
		return alCons([]any{avail, ml, plain}, acc)
	} else {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		d := func() any {
			if (((c0 == 99) && alEqual(op, "call.rt")) ||
				((c0 == 104) &&
					(alLen(op) >= 6) &&
					(alTruthy(stringEqAt(op, 0, "h.vec.")) || alEqual(op, "h.str.len")))) {
				return xaAirH2lVsDesc(op, ins, subst, valtbl, blocks)
			} else {
				return nil
			}
		}()
		if (d == nil) {
			vl := func() any { if (alTruthy(cseOk) && (alLen(vne) > 0)) { return xaAirH2lVsVloadSlot(ins, subst) }; return nil }()
			fwd := func() any { if (vl == nil) { return nil }; return xaAirH2lVsVneGet(alHead(vl), alTail(vl), vne) }()
			if (!(fwd == nil)) {
				dsts := func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }()
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					avail,
					ml,
					plain,
					vne,
					[]any{
						xaSbPut(alHead(alHead(dsts)), fwd, alVecRef(acc, 0)),
						alVecRef(acc, 1),
						alVecRef(acc, 2),
						alVecRef(acc, 3),
						alVecRef(acc, 4),
						alVecRef(acc, 5),
						alVecRef(acc, 6),
					},
				)
			} else {
				lenof := alVecRef(acc, 2)
				ct := func() any { if (alLen(lenof) == 0) { return nil }; return xaAirH2lVsCmpTruth(op, ins, valtbl, blocks, lenof, ml) }()
				isHc := ((c0 == 104) && alEqual(op, "h.const"))
				isConstVec := alAnd(
					isHc,
					func() any {
						return func() any {
							dsts := func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }()
							args := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
							return (pairp(dsts) &&
								(alTail(dsts) == nil) &&
								pairp(args) &&
								alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) &&
								alEqual(xaSbGetVal(alStr(xaAirVOpArg1(alHead(args))), dataMap), "vec"))
						}()
					},
				)
				nplain := func() any {
					if alTruthy(isConstVec) {
						return xaSbPut(
							alHead(alHead(func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }())),
							true,
							plain,
						)
					} else {
						return plain
					}
				}()
				nvne := func() any { if ((alLen(vne) > 0) && alTruthy(xaAirH2lVsCallClobbersP(ins))) { return map[any]any{} }; return vne }()
				dr := func() any { if (alLen(nplain) == 0) { return nil }; return xaAirH2lVsDynVecRoot(ins, subst) }()
				pi := func() any {
					if ((!(dr == nil)) && alTruthy(xaSbHasP(dr, nplain))) {
						return xaSbPut(
							alHead(alHead(func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }())),
							true,
							alVecRef(acc, 4),
						)
					} else {
						return alVecRef(acc, 4)
					}
				}()
				nacc := func() any {
					if ((ct == nil) && alEq(pi, alVecRef(acc, 4))) {
						return acc
					} else {
						return []any{
							alVecRef(acc, 0),
							alVecRef(acc, 1),
							alVecRef(acc, 2),
							func() any {
								if (ct == nil) {
									return alVecRef(acc, 3)
								} else {
									return xaSbPut(
										alHead(alHead(func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }())),
										ct,
										alVecRef(acc, 3),
									)
								}
							}(),
							pi,
							alVecRef(acc, 5),
							alVecRef(acc, 6),
						}
					}
				}()
				if ((c0 == 104) && (alEqual(op, "h.fx.add") || alEqual(op, "h.add"))) {
					ml1 := xaAirWproofLinAddOff(
						op,
						ins,
						subst,
						valtbl,
						blocks,
						xaAirH2lBceAddFact(op, ins, subst, valtbl, blocks, ml),
					)
					return xaAirH2lVsInsts(
						insts,
						alWrap((i + 1)),
						n,
						subst,
						valtbl,
						blocks,
						dataMap,
						cseOk,
						avail,
						ml1,
						nplain,
						nvne,
						nacc,
					)
				} else if (((c0 == 104) && (alEqual(op, "h.vec.ref") || alEqual(op, "h.str.byte"))) ||
					((c0 == 99) && alEqual(op, "call.rt"))) {
					vr := xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks)
					nacc2 := func() any {
						if ((!(vr == nil)) && alTruthy(xaAirH2lBceInbP(alHead(vr), alTail(vr), ml))) {
							return vecSet(
								nacc,
								1,
								xaSbPut(
									alHead(alHead(func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }())),
									true,
									alVecRef(nacc, 1),
								),
							)
						} else {
							return nacc
						}
					}()
					return xaAirH2lVsInsts(
						insts,
						alWrap((i + 1)),
						n,
						subst,
						valtbl,
						blocks,
						dataMap,
						cseOk,
						avail,
						ml,
						nplain,
						nvne,
						nacc2,
					)
				} else {
					return xaAirH2lVsInsts(
						insts,
						alWrap((i + 1)),
						n,
						subst,
						valtbl,
						blocks,
						dataMap,
						cseOk,
						avail,
						ml,
						nplain,
						nvne,
						nacc,
					)
				}
			}
		} else {
			tag := nth(0, d)
			root := nth(1, d)
			k := nth(2, d)
			kt := xaAirH2lVsTagKt(tag)
			dst := alHead(alHead(xaAirInstDsts(ins)))
			key := xaAirH2lVsKey(tag, root, k)
			fwd := func() any { if (alTruthy(cseOk) && (alEqual(tag, "R") || alEqual(tag, "A"))) { return xaAirH2lVsVneGet(root, k, vne) }; return nil }()
			prev := func() any {
				if (!(fwd == nil)) {
					return fwd
				} else if ((!alTruthy(cseOk)) ||
					alEqual(tag, "V") ||
					alEqual(tag, "A") ||
					alEqual(tag, "T") ||
					alEqual(tag, "G") ||
					(alEqual(tag, "R") && (!(alTruthy(xaAirH2lVsReuseP(tag, root, ml)))))) {
					return nil
				} else if (!(xaSbGetVal(key, avail) == nil)) {
					return xaSbGetVal(key, avail)
				} else if alEqual(tag, "Ngen") {
					return xaAirH2lVsGenPrev(root, xaAirH2lVsKindTags(), avail)
				} else {
					return nil
				}
			}()
			lenof := func() any { if (kt == nil) { return alVecRef(acc, 2) }; return xaSbPut(dst, alCons(root, kt), alVecRef(acc, 2)) }()
			pi := func() any { if ((!(alEqual(tag, "V"))) && alTruthy(xaSbHasP(root, plain))) { return xaSbPut(dst, true, alVecRef(acc, 4)) }; return alVecRef(acc, 4) }()
			if alEqual(tag, "V") {
				vargs := xaAirInstArgs(ins)
				ev := func() any { if (alTruthy(cseOk) && (k <= 12)) { return xaAirH2lVsVnArgs(vargs, subst, alVecRef(acc, 0), nil) }; return nil }()
				nvne := func() any { if (ev == nil) { return vne }; return xaSbPut(root, ev, vne) }()
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					avail,
					xaSbPut(alCat("P|", root), 1, xaAirH2lVsSetExact(root, "vec", k, xaAirH2lVsRaise(root, k, ml))),
					xaSbPut(root, true, plain),
					nvne,
					acc,
				)
			} else if ((!(prev == nil)) &&
				((kt == nil) || (xaAirH2lBceLenExact(kt, root, ins, valtbl, blocks, ml) == nil))) {
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					avail,
					ml,
					plain,
					vne,
					[]any{
						xaSbPut(dst, prev, alVecRef(acc, 0)),
						alVecRef(acc, 1),
						lenof,
						alVecRef(acc, 3),
						pi,
						alVecRef(acc, 5),
						alVecRef(acc, 6),
					},
				)
			} else if (!(kt == nil)) {
				ex := xaAirH2lBceLenExact(kt, root, ins, valtbl, blocks, ml)
				lenk := func() any { if (ex == nil) { return alVecRef(acc, 5) }; return xaSbPut(dst, ex, alVecRef(acc, 5)) }()
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					func() any { if alTruthy(cseOk) { return xaSbPut(key, dst, avail) }; return avail }(),
					ml,
					plain,
					vne,
					[]any{alVecRef(acc, 0), alVecRef(acc, 1), lenof, alVecRef(acc, 3), pi, lenk, alVecRef(acc, 6)},
				)
			} else if alEqual(tag, "G") {
				ex := xaAirH2lVsExactAnyKind(root, ml)
				nk := func() any { if (ex == nil) { return nil }; return alWrap((ex + k)) }()
				ok := ((!(nk == nil)) && (nk >= 0))
				inb := func() any { if alTruthy(ok) { return xaSbPut(dst, true, alVecRef(acc, 1)) }; return alVecRef(acc, 1) }()
				negk := func() any { if alTruthy(ok) { return xaSbPut(dst, nk, alVecRef(acc, 6)) }; return alVecRef(acc, 6) }()
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					avail,
					ml,
					plain,
					vne,
					[]any{alVecRef(acc, 0), inb, lenof, alVecRef(acc, 3), pi, alVecRef(acc, 5), negk},
				)
			} else {
				akey := alCat("A|", root)
				h0 := xaAirH2lBceMinlen(root, ml)
				h1 := xaSbGetVal(akey, ml)
				have := func() any {
					if (h1 == nil) {
						return h0
					} else if (h0 == nil) {
						return h1
					} else if (h1 > h0) {
						return h1
					} else {
						return h0
					}
				}()
				inb := func() any { if ((!(have == nil)) && (have > k)) { return xaSbPut(dst, true, alVecRef(acc, 1)) }; return alVecRef(acc, 1) }()
				return xaAirH2lVsInsts(
					insts,
					alWrap((i + 1)),
					n,
					subst,
					valtbl,
					blocks,
					dataMap,
					cseOk,
					func() any { if (alTruthy(cseOk) && alTruthy(xaAirH2lVsReuseP(tag, root, ml))) { return xaSbPut(key, dst, avail) }; return avail }(),
					xaAirH2lVsRaise(
						func() any { if alEqual(tag, "A") { return akey }; return root }(),
						alWrap((k + 1)),
						ml,
					),
					plain,
					vne,
					[]any{alVecRef(acc, 0), inb, lenof, alVecRef(acc, 3), pi, alVecRef(acc, 5), alVecRef(acc, 6)},
				)
			}
		}
	}
}

// Member test on a list of SSA name strings.
func xaAirH2lBceMemP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xaAirH2lBceMemP(s, alTail(xs))
	}
}

// True when some name of `xs` is a member of `ys`.
func xaAirH2lBceAnyMemP(xs any, ys any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaAirH2lBceMemP(alHead(xs), ys)) {
		return true
	} else {
		return xaAirH2lBceAnyMemP(alTail(xs), ys)
	}
}

// Union of two name lists: `xs` plus every name of `ys` it lacks.
func xaAirH2lBceUnion(xs any, ys any) any {
	if (ys == nil) {
		return xs
	} else if alTruthy(xaAirH2lBceMemP(alHead(ys), xs)) {
		return xaAirH2lBceUnion(xs, alTail(ys))
	} else {
		return xaAirH2lBceUnion(alCons(alHead(ys), xs), alTail(ys))
	}
}

// Equal-length class of `r`, which always contains `r` itself.
func xaAirH2lBceClass(r any, ml any) any {
	q := xaSbGetVal(alCat("Q|", r), ml)
	if (q == nil) {
		return []any{r}
	} else {
		return q
	}
}

// Publish class `cls` under the `Q|` key of every member in `ms`, so the relation stays symmetric.
func xaAirH2lBcePutClass(ms any, cls any, ml any) any {
	if (ms == nil) {
		return ml
	} else {
		return xaAirH2lBcePutClass(alTail(ms), cls, xaSbPut(alCat("Q|", alHead(ms)), cls, ml))
	}
}

// Record `len ra == len rb` by merging both classes; a class past 16 members is not grown (the fact is dropped).
func xaAirH2lBceEqlen(ra any, rb any, ml any) any {
	if ((ra == nil) || (rb == nil) || alEqual(ra, rb)) {
		return ml
	} else {
		cls := xaAirH2lBceUnion(xaAirH2lBceClass(ra, ml), xaAirH2lBceClass(rb, ml))
		if (xaListLen(cls) > 16) {
			return ml
		} else {
			return xaAirH2lBcePutClass(cls, cls, ml)
		}
	}
}

// Largest positive minimum length `ml` proves for a member of `ms`, else `best`.
func xaAirH2lBceMinlenLoop(ms any, ml any, best any) any {
	if (ms == nil) {
		return best
	} else {
		v := xaSbGetVal(alHead(ms), ml)
		return xaAirH2lBceMinlenLoop(
			alTail(ms),
			ml,
			func() any { if (numberp(v) && (v > best)) { return v }; return best }(),
		)
	}
}

// Proven minimum length of `r` through its equal-length class, or nil when none is positive.
func xaAirH2lBceMinlen(r any, ml any) any {
	m := xaAirH2lBceMinlenLoop(xaAirH2lBceClass(r, ml), ml, 0)
	if (m > 0) {
		return m
	} else {
		return nil
	}
}

// Record `i < len r` and propagate through dominating H2L-local ` lin:` length relations.
func xaAirH2lBceAddUb(i any, r any, ml any) any {
	cur := xaSbGetVal(alCat("B|", i), ml)
	ml1 := func() any { if alTruthy(xaAirH2lBceMemP(r, cur)) { return ml }; return xaSbPut(alCat("B|", i), alCons(r, cur), ml) }()
	return xaAirLinUbClosure(i, r, ml1)
}

// Record `i < k`, keeping the tightest bound; bounds outside `1 .. 2^28` are not recorded.
func xaAirH2lBceAddKb(i any, k any, ml any) any {
	cur := xaSbGetVal(alCat("K|", i), ml)
	if ((k < 1) || (k > 268435454) || (numberp(cur) && (cur <= k))) {
		return ml
	} else {
		return xaSbPut(alCat("K|", i), k, ml)
	}
}

// Record `i >= 0`.
func xaAirH2lBceAddGe0(i any, ml any) any {
	if (i == nil) {
		return ml
	} else {
		return xaSbPut(alCat("Z|", i), true, ml)
	}
}

// Fixnum value of an operand defined by a fixnum `h.const`, else nil (AIR-H comparisons take `val` operands only).
func xaAirH2lBceConst(op any, valtbl any, blocks any) any {
	c := xaAirH2lConstFixnum(op, valtbl, blocks)
	if pairp(c) {
		return alTail(c)
	} else {
		return nil
	}
}

// True when operand `op` is proven non-negative: a non-negative fixnum constant, or a value with a `Z|` fact.
func xaAirH2lBceGe0P(op any, subst any, valtbl any, blocks any, ml any) any {
	k := xaAirH2lBceConst(op, valtbl, blocks)
	if (!(k == nil)) {
		return (k >= 0)
	} else {
		r := xaAirH2lVsRoot(op, subst)
		return ((!(r == nil)) && (!(xaSbGetVal(alCat("Z|", r), ml) == nil)))
	}
}

// True when value `r` is bounded above by a length or a constant.
func xaAirH2lBceBoundedP(r any, ml any) any {
	return ((!(xaSbGetVal(alCat("B|", r), ml) == nil)) || (!(xaSbGetVal(alCat("K|", r), ml) == nil)))
}

// Interval `(lo . hi)` (inclusive lower and exclusive upper bound, nil when open) that `i REL k` having value
// `truth` implies for `i`, or nil.
func xaAirH2lBceCint(rel any, truth any, k any) any {
	if (alTruthy(truth) && alEq(rel, alSym("lt"))) {
		return alCons(nil, k)
	} else if (alTruthy(truth) && alEq(rel, alSym("le"))) {
		return alCons(nil, alWrap((k + 1)))
	} else if (alTruthy(truth) && alEq(rel, alSym("gt"))) {
		return alCons(alWrap((k + 1)), nil)
	} else if (alTruthy(truth) && alEq(rel, alSym("ge"))) {
		return alCons(k, nil)
	} else if (alTruthy(truth) && alEq(rel, alSym("eq"))) {
		return alCons(k, alWrap((k + 1)))
	} else if alTruthy(truth) {
		return nil
	} else if alEq(rel, alSym("lt")) {
		return alCons(k, nil)
	} else if alEq(rel, alSym("le")) {
		return alCons(alWrap((k + 1)), nil)
	} else if alEq(rel, alSym("gt")) {
		return alCons(nil, alWrap((k + 1)))
	} else if alEq(rel, alSym("ge")) {
		return alCons(nil, k)
	} else {
		return nil
	}
}

// Facts of `i REL k` for index root `i` and fixnum constant `k`: a lower bound of at least 0 gives `Z|i`, an upper
// bound gives `K|i`.
func xaAirH2lBceIdxConst(i any, rel any, truth any, k any, ml any) any {
	iv := xaAirH2lBceCint(rel, truth, k)
	if ((i == nil) || (iv == nil)) {
		return ml
	} else {
		ml1 := func() any { if ((!(alHead(iv) == nil)) && (alHead(iv) >= 0)) { return xaAirH2lBceAddGe0(i, ml) }; return ml }()
		if (alTail(iv) == nil) {
			return ml1
		} else {
			return xaAirH2lBceAddKb(i, alTail(iv), ml1)
		}
	}
}

// Facts of `i REL len r`: only `i < len r` (a true `<` or a false `>=`) bounds an index.
func xaAirH2lBceIdxLen(i any, rel any, truth any, r any, ml any) any {
	if ((!(i == nil)) &&
		(!(r == nil)) &&
		((alTruthy(truth) && alEq(rel, alSym("lt"))) || ((!alTruthy(truth)) && alEq(rel, alSym("ge"))))) {
		return xaAirH2lBceAddUb(i, r, ml)
	} else {
		return ml
	}
}

// Relational facts of branch condition `c-op` taking value `truth`: compound exact linear relations, equality of
// two length reads, length read against index, and constant against index. `lenof` maps length reads to `(root . kind)`.
func xaAirH2lBceCondFact(cOp any, truth any, subst any, valtbl any, blocks any, lenof any, ml any) any {
	ins := func() any { if alEq(xaAirVOpTag(cOp), alSym("var")) { return xaAirH2lVsDefInst(xaAirVOpArg1(cOp), valtbl, blocks) }; return nil }()
	if (ins == nil) {
		return ml
	} else {
		op := alStr(xaAirInstOp(ins))
		rel := xaAirH2lVsRel(op)
		args := xaAirInstArgs(ins)
		if ((rel == nil) || (!(xaListLen(args) == 2))) {
			return ml
		} else {
			return xaAirH2lBceCmpFact(op, rel, truth, nth(0, args), nth(1, args), subst, valtbl, blocks, lenof, ml)
		}
	}
}

// Dispatch of `xa-air-h2l-bce-cond-fact` on the shapes of the two comparison operands `a REL b`.
func xaAirH2lBceCmpFact(op any, rel any, truth any, a any, b any, subst any, valtbl any, blocks any, lenof any, ml any) any {
	la := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaSbGetVal(xaAirVOpArg1(a), lenof) }; return nil }()
	lb := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaSbGetVal(xaAirVOpArg1(b), lenof) }; return nil }()
	ka := func() any { if (la == nil) { return xaAirH2lBceConst(a, valtbl, blocks) }; return nil }()
	kb := func() any { if (lb == nil) { return xaAirH2lBceConst(b, valtbl, blocks) }; return nil }()
	lp := xaAirLinCmpPair(op, a, b, la, lb, ka, kb, subst, valtbl, blocks, lenof)
	ml1 := func() any { if (lp == nil) { return ml }; return xaAirLinCmpFact(op, rel, truth, alHead(lp), alTail(lp), ml) }()
	if ((!(la == nil)) && (!(lb == nil))) {
		if (alTruthy(truth) && alEq(rel, alSym("eq"))) {
			return xaAirH2lBceEqlen(alHead(la), alHead(lb), ml1)
		} else {
			return ml1
		}
	} else if (!(la == nil)) {
		if (kb == nil) {
			return xaAirH2lBceIdxLen(xaAirH2lVsRoot(b, subst), xaAirH2lVsFlip(rel), truth, alHead(la), ml1)
		} else {
			return ml1
		}
	} else if (!(lb == nil)) {
		if (ka == nil) {
			return xaAirH2lBceIdxLen(xaAirH2lVsRoot(a, subst), rel, truth, alHead(lb), ml1)
		} else {
			return ml1
		}
	} else if ((ka == nil) && (!(kb == nil))) {
		return xaAirH2lBceIdxConst(xaAirH2lVsRoot(a, subst), rel, truth, kb, ml1)
	} else if ((kb == nil) && (!(ka == nil))) {
		return xaAirH2lBceIdxConst(xaAirH2lVsRoot(b, subst), xaAirH2lVsFlip(rel), truth, ka, ml1)
	} else {
		return ml1
	}
}

// `Z|` fact for the result of `x + c` (`0 <= c <= 1024`, either operand order) when `x` is non-negative and bounded
// above by a length or a constant, so the fixnum sum can neither wrap nor go negative.
func xaAirH2lBceAddFact(op any, ins any, subst any, valtbl any, blocks any, ml any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if (!((alEqual(op, "h.fx.add") || alEqual(op, "h.add")) &&
		(xaListLen(args) == 2) &&
		pairp(dsts) &&
		(alTail(dsts) == nil))) {
		return ml
	} else {
		kb := xaAirH2lBceConst(nth(1, args), valtbl, blocks)
		k := func() any { if (kb == nil) { return xaAirH2lBceConst(nth(0, args), valtbl, blocks) }; return kb }()
		x := func() any { if (kb == nil) { return nth(1, args) }; return nth(0, args) }()
		xr := xaAirH2lVsRoot(x, subst)
		if ((!(k == nil)) &&
			(k >= 0) &&
			(k <= 1024) &&
			(!(xr == nil)) &&
			alTruthy(xaAirH2lBceGe0P(x, subst, valtbl, blocks, ml)) &&
			alTruthy(xaAirH2lBceBoundedP(xr, ml))) {
			return xaAirH2lBceAddGe0(alHead(alHead(dsts)), ml)
		} else {
			return ml
		}
	}
}

// `(root . index-root)` of an element read with a variable `val` index: `h.vec.ref` or a typed `rt_b_*_vec_ref`
// reader. Constant indices take the `R`/`T` descriptor path instead, so they yield nil here.
func xaAirH2lBceVarRead(op any, ins any, subst any, valtbl any, blocks any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	if (!(pairp(dsts) && (alTail(dsts) == nil))) {
		return nil
	} else if ((alEqual(op, "h.vec.ref") || alEqual(op, "h.str.byte")) && (xaListLen(args) == 2)) {
		return xaAirH2lBceVarReadOps(nth(0, args), nth(1, args), subst, valtbl, blocks)
	} else if (alEqual(op, "call.rt") &&
		(xaListLen(args) == 3) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
		alTruthy(xaAirH2lVsTrefRtP(alStr(xaAirVOpArg1(alHead(args)))))) {
		return xaAirH2lBceVarReadOps(nth(1, args), nth(2, args), subst, valtbl, blocks)
	} else {
		return nil
	}
}

// Roots of a read's vector and `val` index operands, nil for an immediate or constant index.
func xaAirH2lBceVarReadOps(vOp any, iOp any, subst any, valtbl any, blocks any) any {
	r := xaAirH2lVsRoot(vOp, subst)
	ir := xaAirH2lVsRoot(iOp, subst)
	if ((r == nil) ||
		(ir == nil) ||
		(!(alEqual(xaAirVOpType(iOp, valtbl), "val"))) ||
		(!(xaAirH2lBceConst(iOp, valtbl, blocks) == nil))) {
		return nil
	} else {
		return alCons(r, ir)
	}
}

// True when index root `i` is proven within `[0, len r)`: non-negative, and below the length of a member of `r`'s
// class (directly or via ` lin:` relations) or below a constant that the class's proven minimum length reaches.
func xaAirH2lBceInbP(r any, i any, ml any) any {
	return alAnd(
		(!(xaSbGetVal(alCat("Z|", i), ml) == nil)),
		func() any {
			return func() any {
				bi := xaSbGetVal(alCat("B|", i), ml)
				cls := xaAirH2lBceClass(r, ml)
				return alOr(
					xaAirH2lBceAnyMemP(bi, cls),
					func() any {
						return alOr(
							alAnd(
								pairp(bi),
								func() any {
									return alAnd(
										(!(xaSbGetVal(alCat(" lin?|", r), ml) == nil)),
										func() any {
											return xaAirLinBfs(bi, nil, cls, ml, map[any]any{}, 32)
										},
									)
								},
							),
							func() any {
								return func() any {
									k := xaSbGetVal(alCat("K|", i), ml)
									m := xaAirH2lBceMinlen(r, ml)
									return (numberp(k) && numberp(m) && (k <= m))
								}()
							},
						)
					},
				)
			}()
		},
	)
}

// Relational step of one non-descriptor instruction: record a non-negative sum and mark a variable-index read proven
// in bounds in the `inb` slot of `acc`. Returns `(ml . acc)`.
func xaAirH2lBceInst(op any, ins any, subst any, valtbl any, blocks any, ml any, acc any) any {
	ml1 := xaAirWproofLinAddOff(
		op,
		ins,
		subst,
		valtbl,
		blocks,
		xaAirH2lBceAddFact(op, ins, subst, valtbl, blocks, ml),
	)
	vr := xaAirH2lBceVarRead(op, ins, subst, valtbl, blocks)
	if ((!(vr == nil)) && alTruthy(xaAirH2lBceInbP(alHead(vr), alTail(vr), ml1))) {
		return alCons(ml1, vecSet(acc, 1, xaSbPut(alHead(alHead(xaAirInstDsts(ins))), true, alVecRef(acc, 1))))
	} else {
		return alCons(ml1, acc)
	}
}

// Loop-header induction for block `b`: proves `ge0` obligations `(pred param arg)` and exact-unchanged-SSA linear
// relation obligations `('lin pred param src fwd arg)` checked by `xa-air-h2l-bce-obl-fail`; `deny` blocks retries.
func xaAirH2lBceInduct(b any, blocks any, predsM any, subst any, valtbl any, ends any, deny any, ml any, obl any) any {
	blk := alVecRef(blocks, b)
	ps := xaAirBlkParams(blk)
	preds := xaSbGetVal(b, predsM)
	if ((ps == nil) || (preds == nil) || alEq(deny, true)) {
		return alCons(ml, obl)
	} else {
		return xaAirH2lBceInductParams(
			ps,
			0,
			xaAirBlkName(blk),
			preds,
			blocks,
			subst,
			valtbl,
			ends,
			deny,
			ml,
			obl,
		)
	}
}

// Induction over block parameters `ps` (parameter index `j` onward) of the block named `bname`.
func xaAirH2lBceInductParams(ps any, j any, bname any, preds any, blocks any, subst any, valtbl any, ends any, deny any, ml any, obl any) any {
	if (ps == nil) {
		return alCons(ml, obl)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		vp := ((!(pn == nil)) && alEqual(alStr(xaAirVParamType(p)), "val"))
		r := func() any { if ((!alTruthy(vp)) || alTruthy(xaSbHasP(pn, deny))) { return alCons(nil, nil) }; return xaAirH2lBceInductEdges(preds, j, pn, bname, blocks, subst, valtbl, ends, nil) }()
		ml1 := func() any { if alTruthy(alHead(r)) { return xaAirH2lBceAddGe0(pn, ml) }; return ml }()
		obl1 := func() any { if alTruthy(alHead(r)) { return xaAppendFast(alTail(r), obl) }; return obl }()
		lr := func() any { if ((!alTruthy(vp)) || alTruthy(xaSbHasP(alCat("L|", pn), deny))) { return alCons(ml1, obl1) }; return xaAirLinInductParam(preds, j, pn, bname, blocks, subst, ends, ml1, obl1) }()
		return xaAirH2lBceInductParams(
			alTail(ps),
			alWrap((j + 1)),
			bname,
			preds,
			blocks,
			subst,
			valtbl,
			ends,
			deny,
			alHead(lr),
			alTail(lr),
		)
	}
}

// Check parameter `j` (`pn`) on every edge into `bname` from the blocks `preds`: `(ok . obligations)`.
func xaAirH2lBceInductEdges(preds any, j any, pn any, bname any, blocks any, subst any, valtbl any, ends any, acc any) any {
	if (preds == nil) {
		return alCons(true, acc)
	} else {
		pd := alHead(preds)
		term := xaAirBlkTerm(alVecRef(blocks, pd))
		eds := func() any { if (term == nil) { return nil }; return xaSbGetVal(bname, xaAirH2lRecEdgeArgs(xaAirTermArgs(term), pd, map[any]any{})) }()
		r := func() any { if (eds == nil) { return alCons(nil, nil) }; return xaAirH2lBceInductArgs(eds, j, pn, xaSbGetVal(pd, ends), subst, valtbl, blocks, acc) }()
		if alTruthy(alHead(r)) {
			return xaAirH2lBceInductEdges(alTail(preds), j, pn, bname, blocks, subst, valtbl, ends, alTail(r))
		} else {
			return alCons(nil, nil)
		}
	}
}

// Check argument `j` on each edge `(pred . args)` of `eds` from one predecessor whose end facts are `pend` (nil when
// that block is not walked yet): `(ok . obligations)`.
func xaAirH2lBceInductArgs(eds any, j any, pn any, pend any, subst any, valtbl any, blocks any, acc any) any {
	if (eds == nil) {
		return alCons(true, acc)
	} else {
		ed := alHead(eds)
		args := alTail(ed)
		a := func() any { if (j < xaListLen(args)) { return nth(j, args) }; return nil }()
		if (a == nil) {
			return alCons(nil, nil)
		} else if (!(pend == nil)) {
			if alTruthy(xaAirH2lBceGe0P(a, subst, valtbl, blocks, nth(1, pend))) {
				return xaAirH2lBceInductArgs(alTail(eds), j, pn, pend, subst, valtbl, blocks, acc)
			} else {
				return alCons(nil, nil)
			}
		} else if alTruthy(xaAirH2lBceBackArgP(a, pn, subst, valtbl, blocks)) {
			return xaAirH2lBceInductArgs(
				alTail(eds),
				j,
				pn,
				pend,
				subst,
				valtbl,
				blocks,
				alCons([]any{alHead(ed), pn, a}, acc),
			)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Back-edge argument shape worth assuming for parameter `pn`: the parameter itself, a non-negative constant, or a
// value an `h.fx.add`/`h.add` defines (the obligation check still proves it).
func xaAirH2lBceBackArgP(a any, pn any, subst any, valtbl any, blocks any) any {
	k := xaAirH2lBceConst(a, valtbl, blocks)
	r := xaAirH2lVsRoot(a, subst)
	if (!(k == nil)) {
		return (k >= 0)
	} else if (r == nil) {
		return nil
	} else if alEqual(r, pn) {
		return true
	} else {
		ins := xaAirH2lVsDefInst(r, valtbl, blocks)
		return alAnd(
			(!(ins == nil)),
			func() any {
				return func() any {
					op := alStr(xaAirInstOp(ins))
					return (alEqual(op, "h.fx.add") || alEqual(op, "h.add"))
				}()
			},
		)
	}
}

// Parameters (as a name set extending `acc`) whose back-edge obligations the finished walk does not discharge:
// `ge0` obligations require non-negativity, `'lin` obligations require the exact unchanged dominating SSA value.
func xaAirH2lBceOblFail(obl any, subst any, valtbl any, blocks any, ends any, acc any) any {
	if (obl == nil) {
		return acc
	} else {
		o := alHead(obl)
		isLin := alEq(alHead(o), alSym("lin"))
		pend := xaSbGetVal(nth(func() any { if alTruthy(isLin) { return 1 }; return 0 }(), o), ends)
		ok := alAnd(
			(!(pend == nil)),
			func() any {
				return func() any {
					if alTruthy(isLin) {
						return ((alEqual(nth(5, o), nth(2, o)) || alEqual(nth(5, o), nth(4, o))) &&
							(!(xaSbGetVal(alCat(" lin?|", nth(3, o)), nth(1, pend)) == nil)))
					} else {
						return xaAirH2lBceGe0P(nth(2, o), subst, valtbl, blocks, nth(1, pend))
					}
				}()
			},
		)
		return xaAirH2lBceOblFail(
			alTail(obl),
			subst,
			valtbl,
			blocks,
			ends,
			func() any {
				if alTruthy(ok) {
					return acc
				} else {
					return xaSbPut(
						func() any { if alTruthy(isLin) { return alCat("L|", nth(2, o)) }; return nth(1, o) }(),
						true,
						acc,
					)
				}
			}(),
		)
	}
}

// True when `n` is an exact integer within the H2L linear arithmetic budget.
func xaAirLinOkP(n any) any {
	return (numberp(n) && (!f64p(n)) && (n >= -268435454) && (n <= 268435454))
}

// Add `sc * len(root)` into term alist `ts` (removing zero entries); returns `'bad` on overflow or > 16 terms.
func xaAirLinAddTerm(root any, sc any, ts any, acc any) any {
	if (sc == 0) {
		return xaRevPrepend(acc, ts)
	} else if (ts == nil) {
		if (xaListLen(acc) >= 16) {
			return alSym("bad")
		} else {
			return alCons(alCons(root, sc), reverse(acc))
		}
	} else if alEqual(alHead(alHead(ts)), root) {
		nc := (alTail(alHead(ts)) + sc)
		if (!alTruthy(xaAirLinOkP(nc))) {
			return alSym("bad")
		} else if (nc == 0) {
			return xaRevPrepend(acc, alTail(ts))
		} else {
			return xaRevPrepend(acc, alCons(alCons(root, nc), alTail(ts)))
		}
	} else {
		return xaAirLinAddTerm(root, sc, alTail(ts), alCons(alHead(ts), acc))
	}
}

// Exact promoting binary arithmetic `(kind a0 a1)` of `ins` (`h.add`/`h.sub`/`h.mul` or `rt_b_add`/`sub`/`mul`), else nil.
// local
func xaAirLinArithOp(ins any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	n := xaListLen(args)
	if ((n == 2) && (alEqual(op, "h.add") || alEqual(op, "h.sub") || alEqual(op, "h.mul"))) {
		return []any{
			func() any {
				if alEqual(op, "h.add") {
					return alSym("add")
				} else if alEqual(op, "h.sub") {
					return alSym("sub")
				} else {
					return alSym("mul")
				}
			}(),
			nth(0, args),
			nth(1, args),
		}
	} else if ((n == 3) && alEqual(op, "call.rt") && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
		cn := alStr(xaAirVOpArg1(alHead(args)))
		if alEqual(cn, "rt_b_add") {
			return []any{alSym("add"), nth(1, args), nth(2, args)}
		} else if alEqual(cn, "rt_b_sub") {
			return []any{alSym("sub"), nth(1, args), nth(2, args)}
		} else if alEqual(cn, "rt_b_mul") {
			return []any{alSym("mul"), nth(1, args), nth(2, args)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tail-recursively resolve worklist `stk` of `(scale operand depth)` into `(c0 . terms)` over exact promoting arithmetic.
func xaAirLinEvalStk(stk any, c0 any, ts any, steps any, subst any, valtbl any, blocks any, lenof any) any {
	if (stk == nil) {
		return alCons(c0, ts)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		sc := nth(0, it)
		op := nth(1, it)
		dp := nth(2, it)
		if ((dp > 8) || (steps >= 32)) {
			return nil
		} else {
			k := xaAirH2lBceConst(op, valtbl, blocks)
			if (!(k == nil)) {
				nc := (c0 + (sc * k))
				if (alTruthy(xaAirLinOkP(k)) && alTruthy(xaAirLinOkP(nc))) {
					return xaAirLinEvalStk(rem, nc, ts, alWrap((steps + 1)), subst, valtbl, blocks, lenof)
				} else {
					return nil
				}
			} else if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
				return nil
			} else {
				vn := xaAirVOpArg1(op)
				lo0 := xaSbGetVal(vn, lenof)
				rv := func() any { if (lo0 == nil) { return xaAirH2lResolveVar(vn, subst, 0) }; return vn }()
				lo := func() any { if (lo0 == nil) { return xaSbGetVal(rv, lenof) }; return lo0 }()
				if (!(lo == nil)) {
					nt := xaAirLinAddTerm(alHead(lo), sc, ts, nil)
					if alEq(nt, alSym("bad")) {
						return nil
					} else {
						return xaAirLinEvalStk(rem, c0, nt, alWrap((steps + 1)), subst, valtbl, blocks, lenof)
					}
				} else {
					ins := xaAirH2lVsDefInst(rv, valtbl, blocks)
					ao := func() any { if (ins == nil) { return nil }; return xaAirLinArithOp(ins) }()
					dp1 := alWrap((dp + 1))
					if (ao == nil) {
						return nil
					} else if alEq(alHead(ao), alSym("add")) {
						return xaAirLinEvalStk(
							alCons([]any{sc, nth(1, ao), dp1}, alCons([]any{sc, nth(2, ao), dp1}, rem)),
							c0,
							ts,
							alWrap((steps + 1)),
							subst,
							valtbl,
							blocks,
							lenof,
						)
					} else if alEq(alHead(ao), alSym("sub")) {
						nsc := (0 - sc)
						if alTruthy(xaAirLinOkP(nsc)) {
							return xaAirLinEvalStk(
								alCons([]any{sc, nth(1, ao), dp1}, alCons([]any{nsc, nth(2, ao), dp1}, rem)),
								c0,
								ts,
								alWrap((steps + 1)),
								subst,
								valtbl,
								blocks,
								lenof,
							)
						} else {
							return nil
						}
					} else {
						k0 := xaAirH2lBceConst(nth(1, ao), valtbl, blocks)
						mc := func() any { if (k0 == nil) { return xaAirH2lBceConst(nth(2, ao), valtbl, blocks) }; return k0 }()
						arg := func() any { if (k0 == nil) { return nth(1, ao) }; return nth(2, ao) }()
						nsc := func() any { if ((!(mc == nil)) && alTruthy(xaAirLinOkP(mc))) { return (sc * mc) }; return nil }()
						if ((!(nsc == nil)) && alTruthy(xaAirLinOkP(nsc))) {
							return xaAirLinEvalStk(
								alCons([]any{nsc, arg, dp1}, rem),
								c0,
								ts,
								alWrap((steps + 1)),
								subst,
								valtbl,
								blocks,
								lenof,
							)
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// Subtract every `(r . c)` of `bts` from `ts`; returns `'bad` on overflow or > 16 terms.
func xaAirLinSubTs(bts any, ts any) any {
	if ((bts == nil) || alEq(ts, alSym("bad"))) {
		return ts
	} else {
		nc := (0 - alTail(alHead(bts)))
		if alTruthy(xaAirLinOkP(nc)) {
			return xaAirLinSubTs(alTail(bts), xaAirLinAddTerm(alHead(alHead(bts)), nc, ts, nil))
		} else {
			return alSym("bad")
		}
	}
}

// Compute `ea - eb - cshift` as `(c0 . terms)`, or nil on missing operand or budget overflow.
func xaAirLinSub(ea any, eb any, cshift any) any {
	if ((ea == nil) || (eb == nil)) {
		return nil
	} else {
		c0 := ((alHead(ea) - alHead(eb)) - cshift)
		ts := func() any { if alTruthy(xaAirLinOkP(c0)) { return xaAirLinSubTs(alTail(eb), alTail(ea)) }; return alSym("bad") }()
		if alEq(ts, alSym("bad")) {
			return nil
		} else {
			return alCons(c0, ts)
		}
	}
}

// Partition term alist `ts` into `(pos . neg)` with positive magnitudes on both sides.
// local
func xaAirLinSplit(ts any, pos any, neg any) any {
	if (ts == nil) {
		return alCons(pos, neg)
	} else if (alTail(alHead(ts)) > 0) {
		return xaAirLinSplit(alTail(ts), alCons(alHead(ts), pos), neg)
	} else {
		return xaAirLinSplit(
			alTail(ts),
			pos,
			alCons(alCons(alHead(alHead(ts)), (0 - alTail(alHead(ts)))), neg),
		)
	}
}

// Record `len(p) >= len(q)` in H2L-local ` lin:` state (capped at 16 peers per key) and mark both roots.
// local
func xaAirLinPutGe(p any, q any, ml any) any {
	if ((p == nil) || (q == nil) || alEqual(p, q)) {
		return ml
	} else {
		k := alCat(" lin:", q)
		cur := xaSbGetVal(k, ml)
		ml1 := func() any { if (alTruthy(xaAirH2lBceMemP(p, cur)) || (xaListLen(cur) >= 16)) { return ml }; return xaSbPut(k, alCons(p, cur), ml) }()
		return xaSbPut(alCat(" lin?|", p), true, xaSbPut(alCat(" lin?|", q), true, ml1))
	}
}

// Derive `len(p) >= len(q)` (and minimum length transfer) for each `(q . dq)` in `neg` with `dq >= cp` and `c >= 0`.
// local
func xaAirLinRecNeg(p any, cp any, c any, neg any, ml any) any {
	if (neg == nil) {
		return ml
	} else {
		it := alHead(neg)
		q := alHead(it)
		dq := alTail(it)
		ml1 := func() any {
			if ((dq >= cp) && (!(alEqual(p, q)))) {
				ml0 := xaAirWproofLinPutOff(
					p,
					q,
					func() any { if (cp == 1) { return c }; return 0 }(),
					xaAirLinPutGe(p, q, ml),
				)
				mq := xaAirH2lBceMinlen(q, ml0)
				mp := func() any { if (mq == nil) { return nil }; return (mq + alWrap(alDiv(c, cp))) }()
				if ((!(mp == nil)) && alTruthy(xaAirLinOkP(mp))) {
					return xaAirH2lVsRaise(p, mp, ml0)
				} else {
					return ml0
				}
			} else {
				return ml
			}
		}()
		return xaAirLinRecNeg(p, cp, c, alTail(neg), ml1)
	}
}

// Record bounds from exact inequality `c0 + sum(ci * len(ri)) >= 0`: single positive term and non-negative offset only.
func xaAirLinRecordGe(diff any, ml any) any {
	if (diff == nil) {
		return ml
	} else {
		c := (0 - alHead(diff))
		sp := xaAirLinSplit(alTail(diff), nil, nil)
		pos := alHead(sp)
		if ((c < 0) || (pos == nil) || (!(alTail(pos) == nil))) {
			return ml
		} else {
			p := alHead(alHead(pos))
			cp := alTail(alHead(pos))
			minp := func() any { if (c > 0) { return alWrap(alDiv((c + (cp - 1)), cp)) }; return 0 }()
			ml1 := func() any { if ((minp > 0) && alTruthy(xaAirLinOkP(minp))) { return xaAirH2lVsRaise(p, minp, ml) }; return ml }()
			return xaAirLinRecNeg(p, cp, c, alTail(sp), ml1)
		}
	}
}

// Evaluated pair `(ea . eb)` when `a REL b` is a qualifying exact promoting linear length comparison, else nil.
// local
func xaAirLinCmpPair(op any, a any, b any, la any, lb any, ka any, kb any, subst any, valtbl any, blocks any, lenof any) any {
	if (!(alEqual(op, "h.num.eq") ||
		alEqual(op, "h.ge") ||
		alEqual(op, "h.gt") ||
		alEqual(op, "h.le") ||
		alEqual(op, "h.lt"))) {
		return nil
	} else if (alEqual(op, "h.num.eq") && (!(la == nil)) && (!(lb == nil))) {
		return nil
	} else if (((!(la == nil)) && (!(kb == nil))) ||
		((!(lb == nil)) && (!(ka == nil))) ||
		((!(ka == nil)) && (!(kb == nil)))) {
		return nil
	} else {
		ea := xaAirLinEvalStk([]any{[]any{1, a, 0}}, 0, nil, 0, subst, valtbl, blocks, lenof)
		eb := func() any { if (ea == nil) { return nil }; return xaAirLinEvalStk([]any{[]any{1, b, 0}}, 0, nil, 0, subst, valtbl, blocks, lenof) }()
		if ((!(eb == nil)) && (pairp(alTail(ea)) || pairp(alTail(eb)))) {
			return alCons(ea, eb)
		} else {
			return nil
		}
	}
}

// Record exact linear length relations on the taken edge of `op` (`ea REL eb` with truth value `truth`).
// local
func xaAirLinCmpFact(op any, rel any, truth any, ea any, eb any, ml any) any {
	if alEqual(op, "h.num.eq") {
		if alTruthy(truth) {
			return xaAirLinRecordGe(xaAirLinSub(eb, ea, 0), xaAirLinRecordGe(xaAirLinSub(ea, eb, 0), ml))
		} else {
			return ml
		}
	} else if ((alTruthy(truth) && alEq(rel, alSym("ge"))) || ((!alTruthy(truth)) && alEq(rel, alSym("lt")))) {
		return xaAirLinRecordGe(xaAirLinSub(ea, eb, 0), ml)
	} else if ((alTruthy(truth) && alEq(rel, alSym("gt"))) || ((!alTruthy(truth)) && alEq(rel, alSym("le")))) {
		return xaAirLinRecordGe(xaAirLinSub(ea, eb, 1), ml)
	} else if ((alTruthy(truth) && alEq(rel, alSym("le"))) || ((!alTruthy(truth)) && alEq(rel, alSym("gt")))) {
		return xaAirLinRecordGe(xaAirLinSub(eb, ea, 0), ml)
	} else if ((alTruthy(truth) && alEq(rel, alSym("lt"))) || ((!alTruthy(truth)) && alEq(rel, alSym("ge")))) {
		return xaAirLinRecordGe(xaAirLinSub(eb, ea, 1), ml)
	} else {
		return ml
	}
}

// Bounded BFS over `Q|` and ` lin:`: when `i` is non-nil records into `B|i` (returning `ml`), else tests `targets` hit.
// local
func xaAirLinBfs(stk any, i any, targets any, ml any, seen any, steps any) any {
	if ((stk == nil) || (steps <= 0)) {
		if (i == nil) {
			return nil
		} else {
			return ml
		}
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaSbHasP(x, seen)) {
			return xaAirLinBfs(rem, i, targets, ml, seen, steps)
		} else if ((i == nil) && alTruthy(xaAirH2lBceMemP(x, targets))) {
			return true
		} else {
			cur := func() any { if (i == nil) { return nil }; return xaSbGetVal(alCat("B|", i), ml) }()
			ml1 := func() any { if ((i == nil) || alTruthy(xaAirH2lBceMemP(x, cur)) || (xaListLen(cur) >= 32)) { return ml }; return xaSbPut(alCat("B|", i), alCons(x, cur), ml) }()
			s1 := xaAppendFast(xaAirH2lBceClass(x, ml1), xaAppendFast(xaSbGetVal(alCat(" lin:", x), ml1), rem))
			return xaAirLinBfs(s1, i, targets, ml1, xaSbPut(x, true, seen), alWrap((steps - 1)))
		}
	}
}

// Propagate `i < len(r)` to every `p` with `len(p) >= len(r) + C` (`C >= 0`) via H2L-local ` lin:` relations.
// local
func xaAirLinUbClosure(i any, r any, ml any) any {
	if ((xaSbGetVal(alCat(" lin?|", r), ml) == nil) && (xaSbGetVal(alCat("Q|", r), ml) == nil)) {
		return ml
	} else {
		return xaAirLinBfs(xaAirH2lBceClass(r, ml), i, nil, ml, map[any]any{}, 32)
	}
}

// Scan edges `eds` from one predecessor for parameter `j` (`pn`) linear invariance: returns `(ok fwd bargs)`.
// local
func xaAirLinInductArgs(eds any, j any, pn any, pend any, subst any, ml any, fwd any, bargs any) any {
	if (eds == nil) {
		return []any{true, fwd, bargs}
	} else {
		ed := alHead(eds)
		args := alTail(ed)
		a := func() any { if (j < xaListLen(args)) { return nth(j, args) }; return nil }()
		if ((a == nil) || (!(alEq(xaAirVOpTag(a), alSym("var"))))) {
			return []any{nil, nil, nil}
		} else {
			anm := xaAirVOpArg1(a)
			if (!(pend == nil)) {
				sk := xaAirH2lResolveVar(anm, subst, 0)
				if ((!(alEqual(anm, pn))) &&
					(!(xaSbGetVal(alCat(" lin?|", sk), ml) == nil)) &&
					((fwd == nil) || alEqual(fwd, anm))) {
					return xaAirLinInductArgs(alTail(eds), j, pn, pend, subst, ml, anm, bargs)
				} else {
					return []any{nil, nil, nil}
				}
			} else {
				return xaAirLinInductArgs(
					alTail(eds),
					j,
					pn,
					pend,
					subst,
					ml,
					fwd,
					alCons(alCons(alHead(ed), anm), bargs),
				)
			}
		}
	}
}

// Collect forward dominating SSA value `fwd` and unwalked back-edge args across all predecessors `preds`.
// local
func xaAirLinInductEdges(preds any, j any, pn any, bname any, blocks any, subst any, ends any, ml any, fwd any, bargs any) any {
	if (preds == nil) {
		return []any{true, fwd, bargs}
	} else {
		pd := alHead(preds)
		term := xaAirBlkTerm(alVecRef(blocks, pd))
		eds := func() any { if (term == nil) { return nil }; return xaSbGetVal(bname, xaAirH2lRecEdgeArgs(xaAirTermArgs(term), pd, map[any]any{})) }()
		r := func() any { if (eds == nil) { return []any{nil, nil, nil} }; return xaAirLinInductArgs(eds, j, pn, xaSbGetVal(pd, ends), subst, ml, fwd, bargs) }()
		if alTruthy(alHead(r)) {
			return xaAirLinInductEdges(alTail(preds), j, pn, bname, blocks, subst, ends, ml, nth(1, r), nth(2, r))
		} else {
			return []any{nil, nil, nil}
		}
	}
}

// Verify every back-edge arg is the exact raw SSA name `pn` or `fwd` (no alias equivalence); returns `(ok . obls)`.
// local
func xaAirLinInductBacks(bargs any, pn any, fwd any, src any, acc any) any {
	if (bargs == nil) {
		return alCons(true, acc)
	} else if (alEqual(alTail(alHead(bargs)), pn) || alEqual(alTail(alHead(bargs)), fwd)) {
		return xaAirLinInductBacks(
			alTail(bargs),
			pn,
			fwd,
			src,
			alCons([]any{alSym("lin"), alHead(alHead(bargs)), pn, src, fwd, alTail(alHead(bargs))}, acc),
		)
	} else {
		return alCons(nil, nil)
	}
}

// Carry H2L-local linear relations onto block parameter `pn` only when every back edge passes the exact unchanged SSA value.
// local
func xaAirLinInductParam(preds any, j any, pn any, bname any, blocks any, subst any, ends any, ml any, obl any) any {
	r := xaAirLinInductEdges(preds, j, pn, bname, blocks, subst, ends, ml, nil, nil)
	fwd := nth(1, r)
	if ((alHead(r) == nil) || (fwd == nil)) {
		return alCons(ml, obl)
	} else {
		src := xaAirH2lResolveVar(fwd, subst, 0)
		br := xaAirLinInductBacks(nth(2, r), pn, fwd, src, nil)
		if (alHead(br) == nil) {
			return alCons(ml, obl)
		} else {
			return alCons(xaAirLinPutGe(src, pn, xaAirLinPutGe(pn, src, ml)), xaAppendFast(alTail(br), obl))
		}
	}
}

// Seed the relational facts that block parameters `ps` import from the `-O2` inter-procedural analysis
// (`xa-o2-bce-*`, attached by `xa-air-l-bce-apply`): `(range LO HI)` with `LO >= 0` gives `Z|p`, `(len-is K)` the exact
// length `K` (any kind, as a polymorphic `len` would return it), and parameters sharing one `(len-class ID)` merge into
// one equal-length class; a certified `(cert FACT)` (xa-air-wproof-gate) seeds its relation. `cls` accumulates `(ID . first-param)`.
func xaAirH2lBceParamFacts(ps any, cls any, ml any) any {
	if (ps == nil) {
		return ml
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		r := func() any { if stringp(pn) { return xaAirH2lBceParamFactList(xaAirVParamFacts(p), pn, cls, ml) }; return alCons(cls, ml) }()
		return xaAirH2lBceParamFacts(alTail(ps), alHead(r), alTail(r))
	}
}

// Facts of one parameter `pn` (see `xa-air-h2l-bce-param-facts`). Returns `(cls . ml)`.
func xaAirH2lBceParamFactList(fs any, pn any, cls any, ml any) any {
	if (fs == nil) {
		return alCons(cls, ml)
	} else {
		f := alHead(fs)
		hd := func() any { if pairp(f) { return alStr(alHead(f)) }; return "" }()
		n := func() any { if pairp(f) { return xaListLen(f) }; return 0 }()
		if (alEqual(hd, "range") && (n == 3) && numberp(nth(1, f)) && (nth(1, f) >= 0)) {
			return xaAirH2lBceParamFactList(alTail(fs), pn, cls, xaAirH2lBceAddGe0(pn, ml))
		} else if (alEqual(hd, "len-is") && (n == 2) && numberp(nth(1, f)) && (nth(1, f) >= 0)) {
			return xaAirH2lBceParamFactList(
				alTail(fs),
				pn,
				cls,
				xaAirH2lVsSetExact(pn, "gen", nth(1, f), xaAirH2lVsRaise(pn, nth(1, f), ml)),
			)
		} else if (alEqual(hd, "cert") && (n == 2)) {
			return xaAirH2lBceParamFactList(alTail(fs), pn, cls, xaAirWproofSeedCert(pn, nth(1, f), ml))
		} else if (alEqual(hd, "len-class") && (n == 2)) {
			id := alStr(nth(1, f))
			hit := xaSbGetVal(id, cls)
			if (hit == nil) {
				return xaAirH2lBceParamFactList(alTail(fs), pn, xaSbPut(id, pn, cls), ml)
			} else {
				return xaAirH2lBceParamFactList(alTail(fs), pn, cls, xaAirH2lBceEqlen(hit, pn, ml))
			}
		} else {
			return xaAirH2lBceParamFactList(alTail(fs), pn, cls, ml)
		}
	}
}

// Exact length a length read verifying kind tag `kt` of `root` may fold to: any family's exact fact for a polymorphic
// `len`; for a typed family, a fact under that family, or any family's fact when the read's operand is already proven
// to be of that family (by an `h.refine` kind fact or a parameter kind fact), so folding drops no check that could
// fail. Nil when nothing applies.
func xaAirH2lBceLenExact(kt any, root any, ins any, valtbl any, blocks any, ml any) any {
	if alEqual(kt, "gen") {
		return xaAirH2lVsExactAnyKind(root, ml)
	} else if (!(xaAirH2lVsExactGet(root, kt, ml) == nil)) {
		return xaAirH2lVsExactGet(root, kt, ml)
	} else if alTruthy(xaAirH2lBceKindProvenP(xaAirH2lBceKtKind(kt), ins, valtbl, blocks)) {
		return xaAirH2lVsExactAnyKind(root, ml)
	} else {
		return nil
	}
}

// Packed vector kind a typed length tag verifies, else nil (the plain-vector tag spans several subtags).
func xaAirH2lBceKtKind(kt any) any {
	if alEqual(kt, "f64v") {
		return "f64-vec"
	} else if alEqual(kt, "i64v") {
		return "i64-vec"
	} else if alEqual(kt, "f32v") {
		return "f32-vec"
	} else if alEqual(kt, "i32v") {
		return "i32-vec"
	} else if alEqual(kt, "u8v") {
		return "u8-vec"
	} else {
		return nil
	}
}

// True when the operand of length routine call `ins` carries kind `k`: a parameter or value fact, or an `h.refine` of
// that kind defining it.
func xaAirH2lBceKindProvenP(k any, ins any, valtbl any, blocks any) any {
	args := xaAirInstArgs(ins)
	op := func() any { if (stringp(k) && (xaListLen(args) == 2)) { return nth(1, args) }; return nil }()
	vn := func() any { if ((!(op == nil)) && alEq(xaAirVOpTag(op), alSym("var"))) { return xaAirVOpArg1(op) }; return nil }()
	kf := []any{"kind", k}
	if (vn == nil) {
		return nil
	} else if alTruthy(xaAirH2lBceMemFactP(kf, xaAirVValFacts(vn, valtbl))) {
		return true
	} else {
		d := xaAirH2lVsDefInst(vn, valtbl, blocks)
		return alAnd(
			(!(d == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirInstOp(d)), "h.refine"),
					func() any {
						return func() any {
							ra := xaAirInstArgs(d)
							return ((xaListLen(ra) == 2) &&
								alEq(xaAirVOpTag(nth(1, ra)), alSym("imm-fact")) &&
								alEqual(xaAirVOpArg1(nth(1, ra)), kf))
						}()
					},
				)
			},
		)
	}
}

// Member test of a fact in a fact list (`equal`).
func xaAirH2lBceMemFactP(f any, fs any) any {
	if (fs == nil) {
		return nil
	} else if alEqual(alHead(fs), f) {
		return true
	} else {
		return xaAirH2lBceMemFactP(f, alTail(fs))
	}
}

// Add every key of `bad` to the name set `deny`.
func xaAirH2lBceDenyAdd(ks any, deny any) any {
	if (ks == nil) {
		return deny
	} else {
		return xaAirH2lBceDenyAdd(alTail(ks), xaSbPut(alHead(ks), true, deny))
	}
}

// True when block `x`, which `d` (the immediate dominator of `b`) dominates, is dominated by `b`: `b` then lies on the
// `idom` chain from `x` below `d`, so the walk stops at `d` instead of climbing to the entry (bounded by `n` steps).
func xaAirH2lVsDomBelowP(x any, b any, d any, idom any, n any) any {
	if (x == b) {
		return true
	} else if ((x == d) || (n <= 0)) {
		return nil
	} else {
		i := xaSbGetVal(x, idom)
		if (i == nil) {
			return nil
		} else {
			return xaAirH2lVsDomBelowP(i, b, d, idom, alWrap((n - 1)))
		}
	}
}

// True when the predecessor list `ps` of block `b` is one edge from its immediate dominator `d` plus back edges from
// blocks `b` dominates. Every path into `b` then crosses that edge first, and back edges change no value defined
// before `b`, so the edge's facts (about such values) hold throughout `b`, as for a single-predecessor block. `d`
// dominates every predecessor, so each dominance walk ends at `d` (`xa-air-h2l-vs-dom-below-p`), never at the entry.
func xaAirH2lVsFwdEdgeP(ps any, d any, b any, idom any, seenD any) any {
	if (ps == nil) {
		return seenD
	} else if (alHead(ps) == d) {
		if alTruthy(seenD) {
			return nil
		} else {
			return xaAirH2lVsFwdEdgeP(alTail(ps), d, b, idom, true)
		}
	} else if alTruthy(xaAirH2lVsDomBelowP(alHead(ps), b, d, idom, 100000)) {
		return xaAirH2lVsFwdEdgeP(alTail(ps), d, b, idom, seenD)
	} else {
		return nil
	}
}

// Seed `(ml . plain)` at block 0 from certified `wproof-body` twin `shape` facts (`tag5` + `sub:104`, and `w:3:i:K` count),
// so folding plain-struct guards never causes H2L to re-emit subtag or bounds traps in the guard-free twin.
// local
func xaAirH2lVsTwinSeed(efs any, ps any, ml any, plain any) any {
	if (efs == nil) {
		return alCons(ml, plain)
	} else {
		ef := alHead(efs)
		idx := func() any { if pairp(ef) { return alHead(ef) }; return -1 }()
		cn := func() any { if pairp(ef) { return alTail(ef) }; return nil }()
		p := func() any { if (numberp(idx) && (idx >= 0) && (idx < xaListLen(ps))) { return nth(idx, ps) }; return nil }()
		pn := func() any { if (p == nil) { return nil }; return xaAirVParamName(p) }()
		as := func() any { if (stringp(pn) && alTruthy(xaAirWproofShapeP(cn))) { return alTail(alTail(cn)) }; return nil }()
		isP104 := alAnd(
			pairp(as),
			func() any {
				return alAnd(xaAirWproofAtomMemP("tag5", as), func() any { return xaAirWproofAtomMemP("sub:104", as) })
			},
		)
		k := func() any { if alTruthy(isP104) { return xaAirWproofVecCount(as) }; return nil }()
		return xaAirH2lVsTwinSeed(
			alTail(efs),
			ps,
			func() any { if (k == nil) { return ml }; return xaAirH2lVsSetExact(pn, "vec", k, xaAirH2lVsRaise(pn, k, ml)) }(),
			func() any { if alTruthy(isP104) { return xaSbPut(pn, true, plain) }; return plain }(),
		)
	}
}

// Walk the reachable blocks in reverse postorder, starting each from the facts at the end of its immediate dominator
// plus its single-predecessor edge facts and its loop-header induction facts (entry seeds any certified twin shape).
// Returns `(acc obligations ends)`.
func xaAirH2lVsWalk(rpo any, blocks any, idom any, predsM any, subst any, valtbl any, dataMap any, cseOk any, ends any, acc any, deny any, obl any, twSeed any) any {
	if (rpo == nil) {
		return []any{acc, obl, ends}
	} else {
		b := alHead(rpo)
		d := func() any { if (b == 0) { return nil }; return xaSbGetVal(b, idom) }()
		base := func() any { if (d == nil) { return nil }; return xaSbGetVal(d, ends) }()
		avail0 := func() any { if (base == nil) { return map[any]any{} }; return nth(0, base) }()
		ml0 := func() any {
			if (!(base == nil)) {
				return nth(1, base)
			} else if ((b == 0) && (!(twSeed == nil))) {
				return alHead(twSeed)
			} else {
				return map[any]any{}
			}
		}()
		plain0 := func() any {
			if (!(base == nil)) {
				return nth(2, base)
			} else if ((b == 0) && (!(twSeed == nil))) {
				return alTail(twSeed)
			} else {
				return map[any]any{}
			}
		}()
		ps := func() any { if (base == nil) { return nil }; return xaSbGetVal(b, predsM) }()
		singleP := alAnd(pairp(ps), func() any { return xaAirH2lVsFwdEdgeP(ps, d, b, idom, nil) })
		ml1 := func() any { if alTruthy(singleP) { return xaAirH2lVsEdgeFact(d, b, blocks, subst, valtbl, alVecRef(acc, 2), ml0) }; return ml0 }()
		mlp := xaAirH2lBceParamFacts(xaAirBlkParams(alVecRef(blocks, b)), nil, ml1)
		ir := func() any { if (b == 0) { return alCons(mlp, obl) }; return xaAirH2lBceInduct(b, blocks, predsM, subst, valtbl, ends, deny, mlp, obl) }()
		plain1 := func() any { if alTruthy(singleP) { return xaAirH2lVsEdgePlain(d, b, blocks, subst, valtbl, plain0) }; return plain0 }()
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirH2lVsInsts(
			insts,
			0,
			alLen(insts),
			subst,
			valtbl,
			blocks,
			dataMap,
			cseOk,
			avail0,
			alHead(ir),
			plain1,
			map[any]any{},
			acc,
		)
		return xaAirH2lVsWalk(
			alTail(rpo),
			blocks,
			idom,
			predsM,
			subst,
			valtbl,
			dataMap,
			cseOk,
			xaSbPut(b, alHead(r), ends),
			alTail(r),
			deny,
			alTail(ir),
			twSeed,
		)
	}
}

// Walk until every loop-header induction assumption is discharged: a round whose obligations fail reruns with the
// failing parameters denied, and after 8 rounds induction is switched off altogether. Returns the walk's `acc`.
func xaAirH2lVsFixWalk(rpo any, blocks any, idom any, predsM any, subst any, valtbl any, dataMap any, cseOk any, deny any, round any, twSeed any) any {
	w := xaAirH2lVsWalk(
		rpo,
		blocks,
		idom,
		predsM,
		subst,
		valtbl,
		dataMap,
		cseOk,
		map[any]any{},
		[]any{
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		},
		deny,
		nil,
		twSeed,
	)
	bad := func() any { if (nth(1, w) == nil) { return map[any]any{} }; return xaAirH2lBceOblFail(nth(1, w), subst, valtbl, blocks, nth(2, w), map[any]any{}) }()
	if (alLen(bad) == 0) {
		return alHead(w)
	} else if (round >= 8) {
		return xaAirH2lVsFixWalk(rpo, blocks, idom, predsM, subst, valtbl, dataMap, cseOk, true, round, twSeed)
	} else {
		return xaAirH2lVsFixWalk(
			rpo,
			blocks,
			idom,
			predsM,
			subst,
			valtbl,
			dataMap,
			cseOk,
			xaAirH2lBceDenyAdd(mapKeys(bad), deny),
			alWrap((round + 1)),
			twSeed,
		)
	}
}

// Vector shape facts of a region-free AIR-H function: `(cse . vs)` where `cse` maps each skipped read's result to the
// reused one (merged into the substitution map) and `vs` is the 9-slot H->L state vector
// `(vec skip inb hdr-cur hdr-ends idom cmpk edge-hdrs fuse plain-insts)`; nil when the function has no vector reads.
func xaAirH2lVsAnalyze(fn any, subst any, valtbl any, dataMap any, cls any) any {
	if alEq(cls, alSym("none")) {
		return nil
	} else {
		blocks := xaAirFnBlocks(fn)
		cr := xaAirOptBlksPri(blocks, xaAirFnBlkidx(fn))
		predsM := nth(0, cr)
		idom := nth(2, cr)
		twEfs := xaAirWproofTwinFacts(fn)
		twSeed := func() any { if (twEfs == nil) { return nil }; return xaAirH2lVsTwinSeed(twEfs, xaAirFnParams(fn), map[any]any{}, map[any]any{}) }()
		vsubst := func() any {
			if (twSeed == nil) {
				return subst
			} else {
				return xaAirWproofParamAlias(
					blocks,
					1,
					alLen(blocks),
					xaAirWproofLEdges(blocks, 0, alLen(blocks), map[any]any{}),
					subst,
				)
			}
		}()
		acc := xaAirH2lVsFixWalk(
			nth(1, cr),
			blocks,
			idom,
			predsM,
			vsubst,
			valtbl,
			dataMap,
			alEq(cls, alSym("ok")),
			map[any]any{},
			0,
			twSeed,
		)
		cse := alVecRef(acc, 0)
		return alCons(cse, []any{
			cse,
			alVecRef(acc, 1),
			map[any]any{},
			map[any]any{},
			idom,
			alVecRef(acc, 3),
			map[any]any{},
			map[any]any{},
			alVecRef(acc, 4),
			alVecRef(acc, 5),
			alVecRef(acc, 6),
		})
	}
}

// True when vector read `dst` operates on a value proven to be a plain subtag-104 boxed vector.
func xaAirH2lVsPlainP(dst any, st any) any {
	vs := xaAirH2lStVs(st)
	return alAnd(
		(!(vs == nil)),
		func() any {
			return alAnd((!(dst == nil)), func() any { return xaSbHasP(dst, alVecRef(vs, 8)) })
		},
	)
}

// Published header subtag of vector root `v-op` visible in the current block, or nil.
func xaAirH2lVsHdrGet(vOp any, st any) any {
	vs := xaAirH2lStVs(st)
	if ((vs == nil) || (!(alEq(xaAirVOpTag(vOp), alSym("var"))))) {
		return nil
	} else {
		return xaSbGetVal(xaAirVOpArg1(vOp), alVecRef(vs, 2))
	}
}

// Header subtag of known vector `v-op`: the published subtag, else a fresh header load and mask whose subtag is
// published for the reads this one dominates (only the masked subtag, so the full header word never stays live
// across later safepoints). Returns `(sub . st)`.
func xaAirH2lVsHdr(vOp any, st any) any {
	hit := xaAirH2lVsHdrGet(vOp, st)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		hdrr := xaAirH2lEmitFresh(
			"i64",
			"l.load",
			[]any{[]any{alSym("imm-type"), "i64"}, vOp, []any{alSym("imm-i"), -5}},
			st,
		)
		subr := xaAirH2lEmitFresh(
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 248}},
			alTail(hdrr),
		)
		vs := xaAirH2lStVs(alTail(subr))
		return alCons(alHead(subr), func() any {
			if ((vs == nil) || (!(alEq(xaAirVOpTag(vOp), alSym("var"))))) {
				return alTail(subr)
			} else {
				return xaAirH2lStSetVs(
					alTail(subr),
					xaAirH2lVsWith(vs, 2, xaSbPut(xaAirVOpArg1(vOp), alHead(subr), alVecRef(vs, 2))),
				)
			}
		}())
	}
}

// Exact constant length a dominating fact proved for the vector whose length read produced `dst`, else nil:
// the length folds to that constant instead of reloading the header count.
func xaAirH2lVsLenKnown(dst any, st any) any {
	vs := xaAirH2lStVs(st)
	if ((vs == nil) || (dst == nil)) {
		return nil
	} else {
		return xaSbGetVal(dst, alVecRef(vs, 9))
	}
}

// Non-negative index a negative constant index normalized to (`E + k` for a value of proven exact length
// `E`), else nil: the read lowers as that constant index, with no runtime index resolution.
func xaAirH2lVsNegk(dst any, st any) any {
	vs := xaAirH2lStVs(st)
	if ((vs == nil) || (dst == nil)) {
		return nil
	} else {
		return xaSbGetVal(dst, alVecRef(vs, 10))
	}
}

// True when element read `dst` was proven in bounds of the plain-vector length.
func xaAirH2lVsInbP(dst any, st any) any {
	vs := xaAirH2lStVs(st)
	return alAnd(
		(!(vs == nil)),
		func() any {
			return alAnd((!(dst == nil)), func() any { return xaSbHasP(dst, alVecRef(vs, 1)) })
		},
	)
}

// Start lowering block `b`: the published headers are those at the end of its immediate dominator when that block
// was already lowered (blocks lower in index order), else none; plus the subtag a fused vector test published for its
// true edge into `b` (`xa-air-h2l-emit-is-br`).
func xaAirH2lVsEnter(b any, st any) any {
	vs := xaAirH2lStVs(st)
	if (vs == nil) {
		return st
	} else {
		d := func() any { if (b == 0) { return nil }; return xaSbGetVal(b, alVecRef(vs, 4)) }()
		cur0 := func() any { if (d == nil) { return nil }; return xaSbGetVal(d, alVecRef(vs, 3)) }()
		cur1 := func() any { if (cur0 == nil) { return map[any]any{} }; return cur0 }()
		eh := xaSbGetVal(b, alVecRef(vs, 6))
		return xaAirH2lStSetVs(
			st,
			xaAirH2lVsWith(
				vs,
				2,
				func() any { if (eh == nil) { return cur1 }; return xaSbPut(alHead(eh), alTail(eh), cur1) }(),
			),
		)
	}
}

// Blocks whose `br` terminator only tests the vector-family `h.is` the block computes last: block index ->
// `(cvar x-op subtags t-name f-name t-idx src)`. The test result has no other use, neither target takes arguments, and the
// true target has no other predecessor (nor an instruction operand naming it), so the subtag the fused test loads
// dominates that target (`xa-air-h2l-emit-is-br`).
func xaAirH2lFuseBlocks(blocks any, nb any, blkidx any, emap any, irefs any) any {
	cands := xaAirH2lFuseCands(blocks, 0, nb, blkidx, emap, irefs, map[any]any{})
	if (alLen(cands) == 0) {
		return cands
	} else {
		ks := mapKeys(cands)
		uses := xaAirH2lFuseUses(blocks, 0, nb, xaAirH2lFuseCvars(ks, cands, map[any]any{}), map[any]any{})
		return xaAirH2lFuseKeep(ks, cands, uses, map[any]any{})
	}
}

// Collect `xa-air-h2l-fuse-cand` entries of blocks `b..nb-1` into `acc`.
func xaAirH2lFuseCands(blocks any, b any, nb any, blkidx any, emap any, irefs any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		c := xaAirH2lFuseCand(alVecRef(blocks, b), blkidx, emap, irefs)
		return xaAirH2lFuseCands(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			emap,
			irefs,
			func() any { if (c == nil) { return acc }; return xaSbPut(b, c, acc) }(),
		)
	}
}

// Fusion entry of one block (see `xa-air-h2l-fuse-blocks`; the single-use check comes later), else nil.
func xaAirH2lFuseCand(blk any, blkidx any, emap any, irefs any) any {
	term := xaAirBlkTerm(blk)
	insts := xaAirBlkInsts(blk)
	n := alLen(insts)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((term == nil) ||
		(n == 0) ||
		(!(alEqual(alStr(xaAirTermOp(term)), "br"))) ||
		(!(xaListLen(targs) == 3))) {
		return nil
	} else {
		cop := nth(0, targs)
		tref := nth(1, targs)
		fref := nth(2, targs)
		ins := alVecRef(insts, alWrap((n - 1)))
		dsts := xaAirInstDsts(ins)
		iargs := xaAirInstArgs(ins)
		kd := func() any { if ((xaListLen(iargs) == 2) && alEq(xaAirVOpTag(nth(0, iargs)), alSym("imm-kind"))) { return alStr(xaAirVOpArg1(nth(0, iargs))) }; return nil }()
		if (alEq(xaAirVOpTag(cop), alSym("var")) &&
			alEq(xaAirVOpTag(tref), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(fref), alSym("blk-ref")) &&
			(nth(2, tref) == nil) &&
			(nth(2, fref) == nil) &&
			(!(alEqual(nth(1, tref), nth(1, fref)))) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(alHead(alHead(dsts)), xaAirVOpArg1(cop)) &&
			alEqual(alStr(xaAirInstOp(ins)), "h.is") &&
			(!(kd == nil)) &&
			alTruthy(xaAirH2lMpVecFamP(kd)) &&
			alEq(xaAirVOpTag(nth(1, iargs)), alSym("var")) &&
			alTruthy(func() any {
				edges := alGet(emap, nth(1, tref))
				return (pairp(edges) && (alTail(edges) == nil))
			}()) &&
			(xaSbGetVal(nth(1, tref), irefs) == nil) &&
			alTruthy(xaSbHasP(nth(1, tref), blkidx))) {
			return []any{
				xaAirVOpArg1(cop),
				nth(1, iargs),
				alTail(xaAirH2lKindSpec(kd)),
				nth(1, tref),
				nth(1, fref),
				xaSbGetVal(nth(1, tref), blkidx),
				xaAirInstSrc(ins),
			}
		} else {
			return nil
		}
	}
}

// Set of the candidates' test result names.
func xaAirH2lFuseCvars(ks any, cands any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirH2lFuseCvars(alTail(ks), cands, xaSbPut(alHead(xaSbGetVal(alHead(ks), cands)), true, acc))
	}
}

// Count the operand uses of the names in `cset` across every instruction and terminator of blocks `b..nb-1`.
func xaAirH2lFuseUses(blocks any, b any, nb any, cset any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		a1 := xaAirH2lFuseUsesInsts(insts, 0, alLen(insts), cset, acc)
		return xaAirH2lFuseUses(
			blocks,
			alWrap((b + 1)),
			nb,
			cset,
			func() any { if (term == nil) { return a1 }; return xaAirH2lFuseCountOps(xaAirTermArgs(term), cset, a1) }(),
		)
	}
}

// Count candidate uses in the operands of instructions `i..n-1`.
func xaAirH2lFuseUsesInsts(insts any, i any, n any, cset any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirH2lFuseUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			cset,
			xaAirH2lFuseCountOps(xaAirInstArgs(alVecRef(insts, i)), cset, acc),
		)
	}
}

// Count candidate `var` operands, including those inside `blk-ref` argument lists and `sw-arm` groups.
func xaAirH2lFuseCountOps(ops any, cset any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		if (!pairp(o)) {
			return xaAirH2lFuseCountOps(alTail(ops), cset, acc)
		} else if alEq(alHead(o), alSym("var")) {
			nm := nth(1, o)
			return xaAirH2lFuseCountOps(
				alTail(ops),
				cset,
				func() any {
					if alTruthy(xaSbHasP(nm, cset)) {
						return xaSbPut(
							nm,
							alWrap((1 + func() any { if alTruthy(xaSbHasP(nm, acc)) { return xaSbGetVal(nm, acc) }; return 0 }())),
							acc,
						)
					} else {
						return acc
					}
				}(),
			)
		} else if alEq(alHead(o), alSym("blk-ref")) {
			return xaAirH2lFuseCountOps(xaAppendFast(nth(2, o), alTail(ops)), cset, acc)
		} else if alEq(alHead(o), alSym("sw-arm")) {
			return xaAirH2lFuseCountOps(alCons(nth(2, o), alTail(ops)), cset, acc)
		} else {
			return xaAirH2lFuseCountOps(alTail(ops), cset, acc)
		}
	}
}

// Keep the candidates whose test result is used exactly once (by their own `br`).
func xaAirH2lFuseKeep(ks any, cands any, uses any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		c := xaSbGetVal(alHead(ks), cands)
		return xaAirH2lFuseKeep(
			alTail(ks),
			cands,
			uses,
			func() any { if alEqual(xaSbGetVal(alHead(c), uses), 1) { return xaSbPut(alHead(ks), c, acc) }; return acc }(),
		)
	}
}

// Lower a fused vector-family test and `br` (`xa-air-h2l-fuse-blocks` entry `fz`) into tag-5 and header-subtag
// branches straight to the targets, publishing the loaded subtag for the true target, whose only predecessor this
// test is: its first vector read reuses the subtag instead of reloading the header.
func xaAirH2lEmitIsBr(fz any, st any) any {
	xOp := xaAirH2lSubstOp(nth(1, fz), xaAirH2lStSubst(st))
	subtags := nth(2, fz)
	tblk := nth(3, fz)
	fblk := nth(4, fz)
	src := nth(6, fz)
	st0 := xaAirH2lStSetSrc(st, src)
	wr := xaAirH2lEmitFresh("i64", "l.val.bits", []any{xOp}, st0)
	tr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
		alTail(wr),
	)
	t5r := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(tr)}, []any{alSym("imm-i"), 5}},
		alTail(tr),
	)
	brh := xaAirH2lFreshBlk(alTail(t5r))
	hblk := alHead(brh)
	st1 := func() any {
		__th_1 := alTail(brh)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(t5r), hblk, nil, fblk, nil, src), __th_1)
		return xaAirH2lOpenBlk(hblk, nil, nil, __th_2)
	}()
	hr := xaAirH2lEmitFresh(
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, xOp, []any{alSym("imm-i"), -5}},
		st1,
	)
	sr := xaAirH2lEmitFresh(
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(hr)}, []any{alSym("imm-i"), 248}},
		alTail(hr),
	)
	st2 := xaAirH2lEmitSubtagBr(alHead(sr), subtags, tblk, fblk, src, alTail(sr))
	vs := xaAirH2lStVs(st2)
	if ((vs == nil) || (!(alEq(xaAirVOpTag(xOp), alSym("var"))))) {
		return st2
	} else {
		return xaAirH2lStSetVs(
			st2,
			xaAirH2lVsWith(
				vs,
				6,
				xaSbPut(nth(5, fz), alCons(xaAirVOpArg1(xOp), alHead(sr)), alVecRef(vs, 6)),
			),
		)
	}
}

// Branch on masked subtag `subv`: each listed subtag jumps to `tblk`, and a mismatch of the last one to `fblk`.
func xaAirH2lEmitSubtagBr(subv any, subtags any, tblk any, fblk any, src any, st any) any {
	cr := xaAirH2lEmitFresh(
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), subv}, []any{alSym("imm-i"), alHead(subtags)}},
		st,
	)
	if (alTail(subtags) == nil) {
		return xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(cr), tblk, nil, fblk, nil, src), alTail(cr))
	} else {
		brn := xaAirH2lFreshBlk(alTail(cr))
		__th_1 := alTail(brn)
		__th_2 := xaAirH2lCloseBlk(xaAirH2lBrTerm(alHead(cr), tblk, nil, alHead(brn), nil, src), __th_1)
		__th_3 := xaAirH2lOpenBlk(alHead(brn), nil, nil, __th_2)
		return xaAirH2lEmitSubtagBr(subv, alTail(subtags), tblk, fblk, src, __th_3)
	}
}

// Copy of the 9-slot vector shape state `vs` with slot `i` replaced by `v`.
func xaAirH2lVsWith(vs any, i any, v any) any {
	return []any{
		func() any { if (i == 0) { return v }; return alVecRef(vs, 0) }(),
		func() any { if (i == 1) { return v }; return alVecRef(vs, 1) }(),
		func() any { if (i == 2) { return v }; return alVecRef(vs, 2) }(),
		func() any { if (i == 3) { return v }; return alVecRef(vs, 3) }(),
		func() any { if (i == 4) { return v }; return alVecRef(vs, 4) }(),
		func() any { if (i == 5) { return v }; return alVecRef(vs, 5) }(),
		func() any { if (i == 6) { return v }; return alVecRef(vs, 6) }(),
		func() any { if (i == 7) { return v }; return alVecRef(vs, 7) }(),
		func() any { if (i == 8) { return v }; return alVecRef(vs, 8) }(),
		func() any { if (i == 9) { return v }; return alVecRef(vs, 9) }(),
		func() any { if (i == 10) { return v }; return alVecRef(vs, 10) }(),
	}
}

// Add each skipped read's `result -> reused result` pair to the refine/check substitution map.
func xaAirH2lVsMergeSubst(ks any, cse any, subst any) any {
	if (ks == nil) {
		return subst
	} else {
		return xaAirH2lVsMergeSubst(alTail(ks), cse, xaSbPut(alHead(ks), xaSbGetVal(alHead(ks), cse), subst))
	}
}

// Finish lowering block `b`: remember its published headers for the blocks it dominates.
func xaAirH2lVsLeave(b any, st any) any {
	vs := xaAirH2lStVs(st)
	if (vs == nil) {
		return st
	} else {
		return xaAirH2lStSetVs(st, xaAirH2lVsWith(vs, 3, xaSbPut(b, alVecRef(vs, 2), alVecRef(vs, 3))))
	}
}

// Legalize one AIR-H function into AIR-L using module data kinds: check the consumed-builder freeze sites
// (xa-air-sbf-fn), peel small block-0 u64 loops when Pass B unboxes at least one param, seed kinds/substs,
// compute f64/u64 box elision, lower all blocks, and rebuild indices.
func xaAirH2lFnWithData(fn0 any, dataMap any) any {
	fnBase := xaAirSbfFn(xaAirWproofGate(fn0, dataMap))
	fnPeeled := xaWordU64PeelEntry(fnBase, dataMap)
	return xaAirH2lFnCore(fnPeeled, fnBase, dataMap)
}

func xaAirH2lFnCore(fn any, fnBase any, dataMap any) any {
	fparams := xaAirFnParams(fn)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	valtbl := xaAirFnValtbl(fn)
	blkidx := xaAirFnBlkidx(fn)
	sr := xaAirH2lSeedBlksU(
		blocks,
		0,
		nb,
		fparams,
		nil,
		0,
		0,
		map[any]any{},
		map[any]any{},
		nil,
		map[any]any{},
		0,
		dataMap,
	)
	meta := xaAirH2lScanMetaU(
		blocks,
		0,
		nb,
		nil,
		0,
		0,
		alHead(sr),
		valtbl,
		map[any]any{},
		map[any]any{},
		nil,
		alSym("none"),
	)
	escan := alHead(meta)
	kmap1 := func() any {
		if (nb <= 1) {
			return nth(1, sr)
		} else {
			return xaAirH2lPropMultiPred(
				blocks,
				nb,
				escan,
				xaAirH2lPropSinglePred(blocks, 1, nb, alHead(escan), alTail(escan), nth(1, sr)),
			)
		}
	}()
	hasReg := nth(1, meta)
	hasF64 := nth(4, sr)
	hasClaim := alOr(nth(5, sr), func() any { return (!(xaAirWproofTbl(dataMap) == nil)) })
	vsr := func() any { if (alTruthy(hasReg) || (alLen(alTail(escan)) > 0)) { return nil }; return xaAirH2lVsAnalyze(fn, alHead(sr), valtbl, dataMap, nth(2, meta)) }()
	subst0 := func() any { if (vsr == nil) { return alHead(sr) }; return xaAirH2lVsMergeSubst(mapKeys(alHead(vsr)), alHead(vsr), alHead(sr)) }()
	em0 := map[any]any{}
	finfo := func() any {
		if (nth(2, sr) == nil) {
			return []any{em0, nil, em0}
		} else {
			return xaAirH2lF64Sites(
				reverse(nth(2, sr)),
				valtbl,
				blocks,
				subst0,
				kmap1,
				map[any]any{},
				nil,
				map[any]any{},
			)
		}
	}()
	fsel := func() any { if (alTruthy(hasReg) || (!alTruthy(hasF64)) || (nb <= 1)) { return []any{em0, em0, nil, em0, em0} }; return xaAirH2lFpSelect(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, alHead(finfo)) }()
	conv0 := alHead(fsel)
	bpm := nth(2, fsel)
	pbox := nth(2, finfo)
	elideM := func() any { if (nth(1, finfo) == nil) { return em0 }; return xaAirH2lF64ElideSet(blocks, nb, valtbl, subst0, kmap1, conv0, bpm, finfo, nth(4, fsel)) }()
	o2P := alAnd(
		xaAirVHasAttrP(xaAirFnAttrs(fn), "loop-opt"),
		func() any {
			return (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "wasm-compact"))))
		},
	)
	uvals0 := func() any { if alTruthy(nth(6, sr)) { return xaAirH2lReserveParams(fparams, valtbl) }; return nil }()
	st0a := xaAirH2lStSetO2(
		xaAirH2lStSetElidebox(
			xaAirH2lStSetKinds(xaAirH2lMkSt(uvals0, blkidx, subst0), kmap1, dataMap),
			elideM,
		),
		o2P,
	)
	lc := nth(3, sr)
	st0l := xaAirH2lStSetLocalf(
		st0a,
		func() any { if (alLen(lc) == 0) { return lc }; return xaAirH2lLocalfPrune(blocks, 0, nb, lc) }(),
	)
	st0v := func() any {
		if (vsr == nil) {
			return st0l
		} else {
			return xaAirH2lStSetVs(
				st0l,
				xaAirH2lVsWith(
					alTail(vsr),
					7,
					xaAirH2lFuseBlocks(blocks, nb, blkidx, alHead(escan), alTail(escan)),
				),
			)
		}
	}()
	st0b := func() any { if alTruthy(hasReg) { return xaAirH2lStSetTraptype(st0v, alSym("no-share")) }; return st0v }()
	fpn := func() any { if (alLen(conv0) == 0) { return nil }; return xaAirH2lFpNames(mapKeys(conv0), nth(1, fsel), map[any]any{}, map[any]any{}, st0b) }()
	fp := func() any { if (fpn == nil) { return nil }; return []any{alHead(alHead(fpn)), alTail(alHead(fpn)), bpm, nth(3, fsel)} }()
	st0f := func() any { if (fpn == nil) { return st0b }; return alTail(fpn) }()
	ur := xaWordU64Init(blocks, nb, blkidx, escan, kmap1, subst0, valtbl, dataMap, hasReg, conv0, st0f)
	up := alHead(ur)
	st0 := alTail(ur)
	if ((up == nil) && (!(alEq(fn, fnBase)))) {
		return xaAirH2lFnCore(fnBase, fnBase, dataMap)
	} else {
		seed := func() any {
			if (alLen(pbox) == 0) {
				if (fp == nil) {
					return em0
				} else {
					return nth(1, fp)
				}
			} else if (fp == nil) {
				return pbox
			} else {
				return xaAirH2lMergeMaps(mapKeys(pbox), pbox, nth(1, fp))
			}
		}()
		st1 := xaAirH2lBlksLoop(blocks, 0, nb, valtbl, fp, up, seed, st0)
		tt := xaAirH2lStTraptype(st1)
		st2 := func() any { if pairp(tt) { return xaAirH2lEmitSharedTrapBlks(tt, st1) }; return st1 }()
		rblks0 := reverse(xaAirH2lStFblks(st2))
		rawBlks := func() any { if alTruthy(hasClaim) { return xaAirWproofStripRaw(rblks0) }; return rblks0 }()
		bi := xaAirLBuildBlksLoop(rawBlks, 0, nil, nil, nil, em0, nil, 0, em0)
		return xaAirH2lContractFn(
			xaAirMkFn(
				xaAirFnName(fn),
				func() any { if alTruthy(hasClaim) { return xaAirWproofStripPs(fparams) }; return fparams }(),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirListToVec(nth(0, bi)),
				nth(1, bi),
				nth(2, bi),
				nth(3, bi),
				xaDwsH2lRemapLocals(xaAirFnAttrs(fn), xaAirH2lStF64map(st2)),
			),
		)
	}
}

// Legalize a standalone AIR-H function into AIR-L with an empty module data-kind map.
func xaAirH2lFn(fn any) any {
	return xaAirH2lFnWithData(fn, map[any]any{})
}

// Legalize every function in a module from AIR-H to AIR-L in order.
func xaAirH2lFnsLoop(fns any, dataMap any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirH2lFnsLoop(alTail(fns), dataMap, alCons(xaAirH2lFnWithData(alHead(fns), dataMap), acc))
	}
}

// Legalize an entire AIR-H module into AIR-L and recompute exact interprocedural effect summaries on the
// lowered functions.
func xaAirH2lMod(hmod any) any {
	wcr := xaAirWproofCertifyFns(
		xaAirModFuncs(hmod),
		xaAirH2lBuildDataKinds(xaAirModData(hmod), map[any]any{}),
	)
	fns1 := xaAirH2lFnsLoop(alHead(wcr), alTail(wcr), nil)
	privP := xaAirVHasAttrP(xaAirModAttrs(hmod), "privileged")
	fns := xaAirLFixEffectsOpts(fns1, privP)
	return xaAirOk(xaAirMkMod(xaAirModName(hmod), xaAirModData(hmod), fns, xaAirModAttrs(hmod)))
}

// Public API: lower module forms to AIR-H, verify, legalize to AIR-L, and verify the resulting AIR-L module.
func xaAirLowerToLModForms(modName any, forms any, topFnName any) any {
	hr := xaAirLowerModForms(modName, forms, topFnName)
	if alTruthy(xaAirErrP(hr)) {
		return hr
	} else {
		hmod := alTail(hr)
		privP := xaAirVHasAttrP(xaAirModAttrs(hmod), "privileged")
		vr1 := xaAirVerifyModOpts(hmod, privP)
		if (alHead(vr1) == nil) {
			return xaAirErr(xaAirLJoinErrs(nth(1, vr1), ""))
		} else {
			lr := xaAirH2lMod(hmod)
			if alTruthy(xaAirErrP(lr)) {
				return lr
			} else {
				lmod := alTail(lr)
				vr2 := xaAirVerifyModOpts(lmod, privP)
				if (alHead(vr2) == nil) {
					return xaAirErr(xaAirLJoinErrs(nth(1, vr2), ""))
				} else {
					return xaAirOk(lmod)
				}
			}
		}
	}
}

// Public API: lower module forms to verified AIR-L using the default `xa_main` entry function name.
func xaAirLowerToLForms(modName any, forms any) any {
	return xaAirLowerToLModForms(modName, forms, "xa_main")
}

// Public API: parse an ALIEN source string, lower and verify to AIR-L, and pretty-print as AIR text.
func xaAirLowerToLText(modName any, src any) any {
	if (!stringp(src)) {
		return xaAirErr("air-lower: expected string source")
	} else {
		forms := xaStdParseLisp(src)
		lr := xaAirLowerToLForms(modName, forms)
		if alTruthy(xaAirErrP(lr)) {
			return lr
		} else {
			return xaAirOk(xaAirPrintMod(alTail(lr)))
		}
	}
}

