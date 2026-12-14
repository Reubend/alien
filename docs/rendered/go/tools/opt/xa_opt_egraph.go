// [Alien pure view (go) | 122 fns, 0 structs | 0 effectful]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// Construct an empty 8-slot HAMT-backed e-graph state vector.
func xaoEgEmpty() any {
	return []any{
		0,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		nil,
		map[any]any{},
		map[any]any{},
	}
}

// Return the next fresh e-node ID counter from an e-graph.
func xaoEgNext(eg []any) int64 {
	return alAt(eg, 0)
}

// Return the union-find parent HAMT from an e-graph.
func xaoEgUf(eg []any) XaoIntMap {
	return alAt(eg, 1)
}

// Return the node-ID to node-data HAMT from an e-graph.
func xaoEgRaw(eg []any) XaoRawTable {
	return alAt(eg, 2)
}

// Return the canonical e-node hash-consing HAMT from an e-graph.
func xaoEgHcons(eg []any) XaoHconsMap {
	return alAt(eg, 3)
}

// Return the root class-ID to member node-ID list HAMT from an e-graph.
func xaoEgClasses(eg []any) XaoClassMap {
	return alAt(eg, 4)
}

// Return the accumulated proof-edge list recording every union and congruence merge.
func xaoEgPedges(eg []any) [][]any {
	return alAt(eg, 5)
}

// Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking).
func xaoEgReduced(eg []any) XaoIntSet {
	return alAt(eg, 6)
}

// Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching.
func xaoEgOpnids(eg []any) XaoOpnidsMap {
	return alAt(eg, 7)
}

// Return the (leaf ...) or (app op args) e-node shape from a node-data record.
func xaoNdEnode(nd []any) any {
	return alAt(nd, 0)
}

// Return the concrete representative S-expression stored in a node-data record.
func xaoNdExpr(nd []any) any {
	return alAt(nd, 1)
}

// Return the cached AST size stored in a node-data record.
func xaoNdSize(nd []any) int64 {
	return alAt(nd, 2)
}

// Return the cached purity flag stored in a node-data record.
func xaoNdPure(nd []any) any {
	return alAt(nd, 3)
}

// Follow union-find parent links in the HAMT to find an e-class's canonical root ID.
func xaoFind(cid int64, uf XaoIntMap) int64 {
	par := alGet(uf, cid)
	if (par == nil) {
		return cid
	} else {
		return xaoFind(par, uf)
	}
}

// Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching.
func xaoListLenEqFast(xs any, n int64) bool {
	if (n == 2) {
		return (pairp(xs) && pairp(alTail(xs)) && (alTail(alTail(xs)) == nil))
	} else if (n == 1) {
		return (pairp(xs) && (alTail(xs) == nil))
	} else if (n == 3) {
		return (pairp(xs) &&
			pairp(alTail(xs)) &&
			pairp(alTail(alTail(xs))) &&
			(alTail(alTail(alTail(xs))) == nil))
	} else if (n == 0) {
		return (xs == nil)
	} else {
		return xaoListLenEq(xs, n)
	}
}

// Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation.
func xaoCanonArgsSameP(args XaoIntList, uf XaoIntMap) bool {
	if (args == nil) {
		return true
	} else if (!(alHas(uf, alHead(args)))) {
		return xaoCanonArgsSameP(alTail(args), uf)
	} else {
		return nil
	}
}

// Canonicalize a list of child e-node IDs via union-find lookup.
func xaoCanonArgsLoop(args XaoIntList, uf XaoIntMap, acc XaoIntList) XaoIntList {
	if (args == nil) {
		return reverse(acc)
	} else {
		return xaoCanonArgsLoop(alTail(args), uf, alCons(xaoFind(alHead(args), uf), acc))
	}
}

// Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes.
func xaoCanonEnode(enode any, uf XaoIntMap) any {
	if (alEq(alHead(enode), alSym("leaf")) || (alLen(uf) == 0)) {
		return enode
	} else {
		args := alHead(alTail(alTail(enode)))
		if (args == nil) {
			return enode
		} else if (alTail(args) == nil) {
			a := alHead(args)
			r := xaoFind(a, uf)
			if (a == r) {
				return enode
			} else {
				return []any{alSym("app"), alHead(alTail(enode)), []any{r}}
			}
		} else if (alTail(alTail(args)) == nil) {
			a := alHead(args)
			b := alHead(alTail(args))
			ra := xaoFind(a, uf)
			rb := xaoFind(b, uf)
			if ((a == ra) && (b == rb)) {
				return enode
			} else {
				return []any{alSym("app"), alHead(alTail(enode)), []any{ra, rb}}
			}
		} else if alTruthy(xaoCanonArgsSameP(args, uf)) {
			return enode
		} else {
			return []any{alSym("app"), alHead(alTail(enode)), xaoCanonArgsLoop(args, uf, nil)}
		}
	}
}

// Reconstruct argument expressions, total AST size, and combined purity from child node IDs.
func xaoBuildExprArgs(cids XaoIntList, rawtbl XaoRawTable, accExprs []any, accSz int64, allPure any) ([]any, int64, any) {
	if (cids == nil) {
		return reverse(accExprs), accSz, allPure
	} else {
		nd := alGet(rawtbl, alHead(cids))
		nsz := xaoNdSize(nd)
		np := xaoNdPure(nd)
		nextSz := func() any { if ((accSz < 0) || (nsz < 0)) { return -1 }; return alWrap((accSz + nsz)) }()
		nextP := func() any {
			if ((allPure == nil) || (np == nil)) {
				return nil
			} else if (alEq(allPure, alSym("lazy")) || alEq(np, alSym("lazy"))) {
				return alSym("lazy")
			} else {
				return true
			}
		}()
		return xaoBuildExprArgs(alTail(cids), rawtbl, alCons(xaoNdExpr(nd), accExprs), nextSz, nextP)
	}
}

// Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node.
func xaoEnodeToNdata(enode any, rawtbl XaoRawTable, impureFns any, shadow XaoShadowSet) []any {
	if alEq(alHead(enode), alSym("leaf")) {
		v := alTail(enode)
		if (!pairp(v)) {
			return []any{enode, v, 1, true}
		} else {
			return []any{enode, v, -1, alSym("lazy")}
		}
	} else {
		op := nth(1, enode)
		cids := nth(2, enode)
		aexprs, asz, apure := xaoBuildExprArgs(cids, rawtbl, nil, 1, true)
		expr := alCons(op, aexprs)
		opPure := alAnd(
			(!(apure == nil)),
			func() any {
				return alAnd(
					(!(alHas(shadow, op))),
					func() any {
						return alAnd(
							(!((!(impureFns == nil)) && alHas(impureFns, op))),
							func() any {
								return alOr(
									xaoPureOpP(op),
									func() any {
										return alAnd(
											(alEq(op, alSym("/")) || alEq(op, alSym("mod"))),
											func() any {
												return alAnd(
													xaoListLenEqFast(aexprs, 2),
													func() any {
														return xaoNonzeroIntLitP(alHead(alTail(aexprs)))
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
		pure := func() any { if alTruthy(opPure) { return apure }; return nil }()
		return []any{enode, expr, asz, pure}
	}
}

// Register a newly interned operator application node ID in the op-indexed HAMT.
func xaoAddOpnid(op AlSym, nid int64, opNids XaoOpnidsMap) XaoOpnidsMap {
	old := alMapGetOr(opNids, op, nil)
	return alNarrow[XaoOpnidsMap](alPut(opNids, op, alCons(nid, old)))
}

// Linear-map variant registering an operator node ID during congruence-closure rebuild.
func xaoAddOpnidLin(op AlSym, nid int64, opNids XaoUniqOpnidsMap) XaoUniqOpnidsMap {
	old := alMapGetOr(opNids, op, nil)
	return alNarrow[XaoUniqOpnidsMap](alPut(opNids, op, alCons(nid, old)))
}

// Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match.
func xaoInternFresh(enode any, cn any, eg []any, impureFns any, shadow XaoShadowSet) (int64, []any) {
	nid := xaoEgNext(eg)
	nd := xaoEnodeToNdata(enode, xaoEgRaw(eg), impureFns, shadow)
	nraw := alPut(xaoEgRaw(eg), nid, nd)
	nhc := alPut(xaoEgHcons(eg), cn, nid)
	ncls := alPut(xaoEgClasses(eg), nid, []any{nid})
	nop := func() any { if alEq(alHead(enode), alSym("app")) { return xaoAddOpnid(nth(1, enode), nid, xaoEgOpnids(eg)) }; return xaoEgOpnids(eg) }()
	neg := []any{alWrap((nid + 1)), xaoEgUf(eg), nraw, nhc, ncls, xaoEgPedges(eg), xaoEgReduced(eg), nop}
	return nid, neg
}

// Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge.
func xaoInternExisting(enode any, oldnid int64, eg []any, impureFns any, shadow XaoShadowSet) (int64, []any) {
	if alEq(alHead(enode), alSym("leaf")) {
		return oldnid, eg
	} else {
		rawtbl := xaoEgRaw(eg)
		oldnd := alGet(rawtbl, oldnid)
		if alEqual(xaoNdEnode(oldnd), enode) {
			return oldnid, eg
		} else {
			nd := xaoEnodeToNdata(enode, rawtbl, impureFns, shadow)
			if alEqual(xaoNdExpr(oldnd), xaoNdExpr(nd)) {
				return oldnid, eg
			} else {
				nid := xaoEgNext(eg)
				uf := xaoEgUf(eg)
				root := xaoFind(oldnid, uf)
				nuf := alPut(uf, nid, root)
				nraw := alPut(rawtbl, nid, nd)
				edge := []any{nid, oldnid, alSym("cong"), nil, nil}
				npf := alCons(edge, xaoEgPedges(eg))
				neg := []any{
					alWrap((nid + 1)),
					nuf,
					nraw,
					xaoEgHcons(eg),
					xaoEgClasses(eg),
					npf,
					xaoEgReduced(eg),
					xaoEgOpnids(eg),
				}
				return nid, neg
			}
		}
	}
}

// Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ.
func xaoInternRaw(enode any, eg []any, impureFns any, shadow XaoShadowSet) (int64, []any) {
	cn := xaoCanonEnode(enode, xaoEgUf(eg))
	hit := alMapGetOr(xaoEgHcons(eg), cn, -1)
	if (hit >= 0) {
		return xaoInternExisting(enode, hit, eg, impureFns, shadow)
	} else {
		return xaoInternFresh(enode, cn, eg, impureFns, shadow)
	}
}

// Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph.
func xaoSpecialOpaqueHeadP(sym any) any {
	__xar_case_k := sym
	switch __xar_case_k {
	case alSym("quote"):
		return true
	case alSym("quasiquote"):
		return true
	case alSym("unquote"):
		return true
	case alSym("unquote-splicing"):
		return true
	case alSym("let"):
		return true
	case alSym("par-let"):
		return true
	case alSym("let*"):
		return true
	case alSym("->>"):
		return true
	case alSym("pack-dyn"):
		return true
	case alSym("future"):
		return true
	case alSym("lambda"):
		return true
	case alSym("mv-let"):
		return true
	case alSym("bind"):
		return true
	case alSym("match"):
		return true
	case alSym("recv-match"):
		return true
	case alSym("if-some"):
		return true
	case alSym("when-some"):
		return true
	case alSym("if-match"):
		return true
	case alSym("when-match"):
		return true
	case alSym("with-arena"):
		return true
	case alSym("module"):
		return true
	case alSym("import"):
		return true
	case alSym("cond"):
		return true
	case alSym("case"):
		return true
	case alSym("progn"):
		return true
	case alSym("while"):
		return true
	case alSym("catch-return"):
		return true
	case alSym("return-val"):
		return true
	case alSym("setq"):
		return true
	case alSym("defvar"):
		return true
	default:
		return nil
	}
}

// Recursively intern a list of argument expressions into the e-graph.
func xaoAddExprList(args any, eg any, impureFns any, shadow any, acc any) (any, any) {
	if (args == nil) {
		return reverse(acc), eg
	} else {
		cid, eg1 := xaoAddExpr(alHead(args), eg, impureFns, shadow)
		return xaoAddExprList(alTail(args), eg1, impureFns, shadow, alCons(cid, acc))
	}
}

// Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads.
func xaoAddExpr(expr any, eg any, impureFns any, shadow any) any {
	if ((!pairp(expr)) ||
		(!symbolp(alHead(expr))) ||
		(!alTruthy(xaoProperListP(expr))) ||
		alTruthy(xaoSpecialOpaqueHeadP(alHead(expr))) ||
		alHas(shadow, alHead(expr))) {
		return xaoInternRaw(alCons(alSym("leaf"), expr), eg, impureFns, shadow)
	} else {
		op := alHead(expr)
		args := alTail(expr)
		cids, eg1 := xaoAddExprList(args, eg, impureFns, shadow, nil)
		return xaoInternRaw([]any{alSym("app"), op, cids}, eg1, impureFns, shadow)
	}
}

// Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID.
func xaoUnionRoots(r1 int64, r2 int64, edge any, eg []any) []any {
	uf := xaoEgUf(eg)
	nuf := func() any { if (r1 < r2) { return alPut(uf, r2, r1) }; return alPut(uf, r1, r2) }()
	npf := alCons(edge, xaoEgPedges(eg))
	return []any{
		xaoEgNext(eg),
		nuf,
		xaoEgRaw(eg),
		xaoEgHcons(eg),
		xaoEgClasses(eg),
		npf,
		xaoEgReduced(eg),
		xaoEgOpnids(eg),
	}
}

// Merge congruent nodes unless an earlier merge in the same batch already linked their roots.
func xaoUnion(u int64, v int64, edge any, eg []any) []any {
	uf := xaoEgUf(eg)
	r1 := xaoFind(u, uf)
	r2 := xaoFind(v, uf)
	if (r1 == r2) {
		return eg
	} else {
		return xaoUnionRoots(r1, r2, edge, eg)
	}
}

// Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
// Compress all union-find parent pointers directly to their canonical roots after congruence closure.
func xaoFlattenUfLoop(keys XaoIntList, uf XaoIntMap, acc XaoUniqIntMap) XaoUniqIntMap {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		r := xaoFind(k, uf)
		if (k == r) {
			return xaoFlattenUfLoop(alTail(keys), uf, acc)
		} else {
			return xaoFlattenUfLoop(alTail(keys), uf, alPut(acc, k, r))
		}
	}
}

// Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes.
func xaoMaybeQueueMerge(kept int64, dup int64, uf XaoIntMap, merges []struct{ Head int64; Tail int64 }) []struct{ Head int64; Tail int64 } {
	r1 := xaoFind(kept, uf)
	r2 := xaoFind(dup, uf)
	if (r1 == r2) {
		return merges
	} else {
		return alCons(alCons(kept, dup), merges)
	}
}

// Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
// Resolving a previously resolved child is equivalent because unions only link roots.
func xaoRebuildScanLoop(keys []any, oldhc XaoHconsMap, uf XaoIntMap, newhc XaoUniqHconsMap, merges []struct{ Head int64; Tail int64 }, red XaoIntSet) (XaoHconsMap, []struct{ Head int64; Tail int64 }, XaoIntSet) {
	if (keys == nil) {
		return newhc, merges, red
	} else {
		k := alHead(keys)
		nid := alGet(oldhc, k)
		cn := xaoCanonEnode(k, uf)
		hit := alGet(newhc, cn)
		if (hit == nil) {
			return xaoRebuildScanLoop(alTail(keys), oldhc, uf, alPut(newhc, cn, nid), merges, red)
		} else if (nid < hit) {
			var newhc2 XaoUniqHconsMap = alPut(newhc, cn, nid)
			nred := func() any { if alHas(red, hit) { return alPut(red, nid, true) }; return red }()
			nmerges := xaoMaybeQueueMerge(nid, hit, uf, merges)
			return xaoRebuildScanLoop(alTail(keys), oldhc, uf, newhc2, nmerges, nred)
		} else {
			nred := func() any { if alHas(red, nid) { return alPut(red, hit, true) }; return red }()
			nmerges := xaoMaybeQueueMerge(hit, nid, uf, merges)
			return xaoRebuildScanLoop(alTail(keys), oldhc, uf, newhc, nmerges, nred)
		}
	}
}

// Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge.
func xaoApplyCongMerges(merges []struct{ Head int64; Tail int64 }, eg []any) []any {
	if (merges == nil) {
		return eg
	} else {
		mp := alHead(merges)
		u := alHead(mp)
		v := alTail(mp)
		edge := []any{u, v, alSym("cong"), nil, nil}
		eg1 := xaoUnion(u, v, edge, eg)
		return xaoApplyCongMerges(alTail(merges), eg1)
	}
}

// Rebuild class and operator buckets directly from canonical keys, keeping their member order.
func xaoBuildClassesLoop(keys []any, hc XaoHconsMap, uf XaoIntMap, cls XaoUniqClassMap, opnids XaoUniqOpnidsMap) (XaoClassMap, XaoOpnidsMap) {
	if (keys == nil) {
		return cls, opnids
	} else {
		k := alHead(keys)
		nid := alGet(hc, k)
		cid := xaoFind(nid, uf)
		oldC := alGet(cls, cid)
		var ncls XaoUniqClassMap = alPut(cls, cid, alCons(nid, oldC))
		var nop XaoUniqOpnidsMap = func() any { if alEq(alHead(k), alSym("app")) { return xaoAddOpnidLin(alHead(alTail(k)), nid, opnids) }; return opnids }()
		return xaoBuildClassesLoop(alTail(keys), hc, uf, ncls, nop)
	}
}

// Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur.
func xaoRebuild(eg []any) []any {
	uf := xaoEgUf(eg)
	hc := xaoEgHcons(eg)
	rawtbl := xaoEgRaw(eg)
	newhc, merges, nred := xaoRebuildScanLoop(mapKeys(hc), hc, uf, map[any]any{}, nil, xaoEgReduced(eg))
	eg1 := []any{
		xaoEgNext(eg),
		uf,
		rawtbl,
		newhc,
		xaoEgClasses(eg),
		xaoEgPedges(eg),
		nred,
		xaoEgOpnids(eg),
	}
	if (!(merges == nil)) {
		return xaoRebuild(xaoApplyCongMerges(merges, eg1))
	} else {
		flatuf := xaoFlattenUfLoop(mapKeys(uf), uf, map[any]any{})
		ncls, nop := xaoBuildClassesLoop(mapKeys(newhc), newhc, flatuf, map[any]any{}, map[any]any{})
		return []any{xaoEgNext(eg1), flatuf, rawtbl, newhc, ncls, xaoEgPedges(eg1), nred, nop}
	}
}

// E-matching (op-indexed via HAMT op-nids!)
// Bind or unify a pattern variable against an e-class ID during e-matching.
func xaoEmatchPvar(v AlSym, cid int64, env XaoSymIntMap) []XaoSymIntMap {
	hit := alGet(env, v)
	if (hit == nil) {
		return []any{alPut(env, v, cid)}
	} else if (hit == cid) {
		return []any{env}
	} else {
		return nil
	}
}

// Match a literal leaf pattern against an e-class via hash-cons lookup.
func xaoEmatchPlit(val any, cid int64, env XaoSymIntMap, eg []any) []XaoSymIntMap {
	hit := alMapGetOr(xaoEgHcons(eg), alCons(alSym("leaf"), val), -1)
	if (hit < 0) {
		return nil
	} else if (xaoFind(hit, xaoEgUf(eg)) == cid) {
		return []any{env}
	} else {
		return nil
	}
}

// Extend a list of partial match environments against one argument pattern and child e-class.
func xaoEmatchArgEnvs(pat any, cid int64, envs []XaoSymIntMap, eg []any, acc []XaoSymIntMap) []XaoSymIntMap {
	if (envs == nil) {
		return acc
	} else {
		hits := xaoEmatchPat(pat, cid, alHead(envs), eg)
		return xaoEmatchArgEnvs(pat, cid, alTail(envs), eg, xaoRevAppend(hits, acc))
	}
}

// E-match a sequence of argument patterns against an e-node's child e-classes.
func xaoEmatchArgs(pats []any, cids XaoIntList, envs []XaoSymIntMap, eg []any) []XaoSymIntMap {
	if ((pats == nil) && (cids == nil)) {
		return envs
	} else if ((pats == nil) || (cids == nil) || (envs == nil)) {
		return nil
	} else if (alTail(envs) == nil) {
		pat := alHead(pats)
		tag := alHead(pat)
		env := alHead(envs)
		uf := xaoEgUf(eg)
		rc := xaoFind(alHead(cids), uf)
		if alEq(tag, alSym("pvar")) {
			v := alTail(pat)
			hit := alGet(env, v)
			if (hit == nil) {
				return xaoEmatchArgs(alTail(pats), alTail(cids), []any{alPut(env, v, rc)}, eg)
			} else if (hit == rc) {
				return xaoEmatchArgs(alTail(pats), alTail(cids), envs, eg)
			} else {
				return nil
			}
		} else if alEq(tag, alSym("plit")) {
			hit := alMapGetOr(xaoEgHcons(eg), alCons(alSym("leaf"), alTail(pat)), -1)
			if ((hit >= 0) && (xaoFind(hit, uf) == rc)) {
				return xaoEmatchArgs(alTail(pats), alTail(cids), envs, eg)
			} else {
				panic("non-exhaustive")
			}
		} else {
			nenvs := xaoEmatchPat(pat, rc, env, eg)
			return xaoEmatchArgs(alTail(pats), alTail(cids), nenvs, eg)
		}
	} else {
		rc := xaoFind(alHead(cids), xaoEgUf(eg))
		nenvs := xaoEmatchArgEnvs(alHead(pats), rc, envs, eg, nil)
		return xaoEmatchArgs(alTail(pats), alTail(cids), nenvs, eg)
	}
}

// Scan member e-nodes of an e-class matching a nested operator application pattern.
func xaoEmatchAppNids(op AlSym, pargs []any, parglen int64, nids XaoIntList, env XaoSymIntMap, eg []any, acc []XaoSymIntMap) []XaoSymIntMap {
	if (nids == nil) {
		return acc
	} else {
		nid := alHead(nids)
		enode := xaoNdEnode(alGet(xaoEgRaw(eg), nid))
		if (alEq(alHead(enode), alSym("app")) &&
			alEq(nth(1, enode), op) &&
			alTruthy(xaoListLenEqFast(nth(2, enode), parglen))) {
			hits := xaoEmatchArgs(pargs, nth(2, enode), []any{env}, eg)
			return xaoEmatchAppNids(op, pargs, parglen, alTail(nids), env, eg, xaoRevAppend(hits, acc))
		} else {
			return xaoEmatchAppNids(op, pargs, parglen, alTail(nids), env, eg, acc)
		}
	}
}

// E-match a compiled pattern node against an e-class, returning all consistent variable bindings.
func xaoEmatchPat(pat any, cid int64, env XaoSymIntMap, eg []any) []XaoSymIntMap {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		return xaoEmatchPvar(alTail(pat), cid, env)
	} else if alEq(tag, alSym("plit")) {
		return xaoEmatchPlit(alTail(pat), cid, env, eg)
	} else if alEq(tag, alSym("papp")) {
		op := alHead(alTail(pat))
		pargs := alHead(alTail(alTail(pat)))
		nids := alMapGetOr(xaoEgClasses(eg), cid, nil)
		if (nids == nil) {
			return nil
		} else {
			return xaoEmatchAppNids(op, pargs, xaoProperListLen(pargs), nids, env, eg, nil)
		}
	} else {
		return nil
	}
}

// Look up existing canonical e-class IDs for every argument of a candidate RHS pattern.
func xaoRhsResolveArgs(pats []any, env XaoSymIntMap, eg []any, acc XaoIntList) struct{ Head bool; Tail XaoIntList } {
	if (pats == nil) {
		return struct{ Head bool; Tail XaoIntList }{Head: true, Tail: reverse(acc)}
	} else {
		rc := xaoRhsResolve(alHead(pats), env, eg)
		if (rc == nil) {
			return struct{ Head bool; Tail XaoIntList }{Head: nil, Tail: nil}
		} else {
			return xaoRhsResolveArgs(alTail(pats), env, eg, alCons(rc, acc))
		}
	}
}

// Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped.
func xaoRhsResolve(repl any, env XaoSymIntMap, eg []any) any {
	tag := alHead(repl)
	if alEq(tag, alSym("pvar")) {
		c := alMapGetOr(env, alTail(repl), -1)
		if (c < 0) {
			return nil
		} else {
			return xaoFind(c, xaoEgUf(eg))
		}
	} else if alEq(tag, alSym("plit")) {
		hit := alMapGetOr(xaoEgHcons(eg), alCons(alSym("leaf"), alTail(repl)), -1)
		if (hit < 0) {
			return nil
		} else {
			return xaoFind(hit, xaoEgUf(eg))
		}
	} else if alEq(tag, alSym("papp")) {
		ra := xaoRhsResolveArgs(nth(2, repl), env, eg, nil)
		if (alHead(ra) == nil) {
			return nil
		} else {
			hit := alMapGetOr(xaoEgHcons(eg), []any{alSym("app"), nth(1, repl), alTail(ra)}, -1)
			if (hit < 0) {
				return nil
			} else {
				return xaoFind(hit, xaoEgUf(eg))
			}
		}
	} else {
		return nil
	}
}

// Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs)
func xaoQueueEnvs(envs any, cid any, pat any, repl any, rname any, dir any, isBidi any, pureVars any, reqs any, eg any, acc any) any {
	if (envs == nil) {
		return acc
	} else {
		env := alHead(envs)
		rcid := xaoRhsResolve(repl, env, eg)
		if ((!(rcid == nil)) && (rcid == cid)) {
			return xaoQueueEnvs(alTail(envs), cid, pat, repl, rname, dir, isBidi, pureVars, reqs, eg, acc)
		} else {
			m := []any{cid, env, pat, repl, rname, dir, isBidi, pureVars, reqs}
			return xaoQueueEnvs(
				alTail(envs),
				cid,
				pat,
				repl,
				rname,
				dir,
				isBidi,
				pureVars,
				reqs,
				eg,
				alCons(m, acc),
			)
		}
	}
}

// Run e-matching from every op-indexed root e-node matching a law's top-level operator.
func xaoEmatchRootNids(nids any, pargs any, parglen any, pat any, repl any, rname any, dir any, isBidi any, pureVars any, reqs any, emptyEnv any, eg any, acc any) any {
	if (nids == nil) {
		return acc
	} else {
		nid := alHead(nids)
		enode := xaoNdEnode(alGet(xaoEgRaw(eg), nid))
		args := alHead(alTail(alTail(enode)))
		if alTruthy(xaoListLenEqFast(args, parglen)) {
			cid := xaoFind(nid, xaoEgUf(eg))
			envs := xaoEmatchArgs(pargs, args, []any{emptyEnv}, eg)
			nacc := xaoQueueEnvs(envs, cid, pat, repl, rname, dir, isBidi, pureVars, reqs, eg, acc)
			return xaoEmatchRootNids(
				alTail(nids),
				pargs,
				parglen,
				pat,
				repl,
				rname,
				dir,
				isBidi,
				pureVars,
				reqs,
				emptyEnv,
				eg,
				nacc,
			)
		} else {
			return xaoEmatchRootNids(
				alTail(nids),
				pargs,
				parglen,
				pat,
				repl,
				rname,
				dir,
				isBidi,
				pureVars,
				reqs,
				emptyEnv,
				eg,
				acc,
			)
		}
	}
}

// Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes.
func xaoEmatchRuleDir(dr []any, emptyEnv XaoSymIntMap, eg []any, shadow XaoShadowSet) [][]any {
	pat := alAt(dr, 2)
	tag := alHead(pat)
	hc := xaoEgHcons(eg)
	repl := alAt(dr, 3)
	if alEq(tag, alSym("papp")) {
		nids := alGet(xaoEgOpnids(eg), alHead(alTail(pat)))
		if ((nids == nil) ||
			(!(alTruthy(xaoAllMatchLiteralsP(alAt(dr, 10), hc)))) ||
			(!(alTruthy(xaoMatchHeadsPresentP(alAt(dr, 11), xaoEgOpnids(eg))))) ||
			alTruthy(xaoPatUsesShadowP(pat, shadow)) ||
			alTruthy(xaoPatUsesShadowP(repl, shadow))) {
			return nil
		} else {
			return xaoEmatchRootNids(
				nids,
				alHead(alTail(alTail(pat))),
				alAt(dr, 9),
				pat,
				repl,
				alAt(dr, 4),
				alAt(dr, 5),
				alAt(dr, 6),
				alAt(dr, 7),
				alAt(dr, 8),
				emptyEnv,
				eg,
				nil,
			)
		}
	} else if alEq(tag, alSym("plit")) {
		hit := alGet(hc, alCons(alSym("leaf"), alTail(pat)))
		if ((hit == nil) ||
			alTruthy(xaoPatUsesShadowP(pat, shadow)) ||
			alTruthy(xaoPatUsesShadowP(repl, shadow))) {
			return nil
		} else {
			cid := xaoFind(hit, xaoEgUf(eg))
			return xaoQueueEnvs(
				[]any{emptyEnv},
				cid,
				pat,
				repl,
				alAt(dr, 4),
				alAt(dr, 5),
				alAt(dr, 6),
				alAt(dr, 7),
				alAt(dr, 8),
				eg,
				nil,
			)
		}
	} else {
		return nil
	}
}

// Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching.
func xaoCommSwapP(lhs any, rhs any) bool {
	if (!(alEq(alHead(lhs), alSym("papp")) &&
		alEq(alHead(rhs), alSym("papp")) &&
		alEq(nth(1, lhs), nth(1, rhs)))) {
		return nil
	} else {
		la := nth(2, lhs)
		ra := nth(2, rhs)
		return (alTruthy(xaoListLenEqFast(la, 2)) &&
			alTruthy(xaoListLenEqFast(ra, 2)) &&
			alEq(alHead(nth(0, la)), alSym("pvar")) &&
			alEq(alHead(nth(1, la)), alSym("pvar")) &&
			alEqual(nth(0, la), nth(1, ra)) &&
			alEqual(nth(1, la), nth(0, ra)))
	}
}

// Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
// eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
func xaoRuleTier(isBidi bool, lsz int64, rsz int64) int64 {
	if (!alTruthy(isBidi)) {
		return 1
	} else if (rsz <= lsz) {
		return 2
	} else {
		return 3
	}
}

// Record cheap atomic literal keys that must exist before an application pattern can match.
// Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
func xaoDirLiteralKeys(pats []any, acc []any) []any {
	if (pats == nil) {
		return acc
	} else {
		p := alHead(pats)
		__xar_case_k := alHead(p)
		switch __xar_case_k {
		case alSym("plit"):
			v := alTail(p)
			return xaoDirLiteralKeys(
				alTail(pats),
				func() any { if (symbolp(v) || numberp(v) || (v == nil) || alEq(v, true)) { return alCons(alCons(alSym("leaf"), v), acc) }; return acc }(),
			)
		case alSym("papp"):
			return xaoDirLiteralKeys(alTail(pats), xaoDirLiteralKeys(alHead(alTail(alTail(p))), acc))
		default:
			return xaoDirLiteralKeys(alTail(pats), acc)
		}
	}
}

// A missing literal prevents all matches; present literals still need the normal class and shadow checks.
func xaoAllMatchLiteralsP(keys []any, hc XaoHconsMap) bool {
	return ((keys == nil) || (alHas(hc, alHead(keys)) && alTruthy(xaoAllMatchLiteralsP(alTail(keys), hc))))
}

// Record operators required by nested application patterns, not heads from the replacement.
// local
func xaoDirMatchHeads(pats []any, acc XaoSymList) XaoSymList {
	if (pats == nil) {
		return acc
	} else {
		p := alHead(pats)
		if alEq(alHead(p), alSym("papp")) {
			return xaoDirMatchHeads(
				alTail(pats),
				xaoDirMatchHeads(alHead(alTail(alTail(p))), alCons(alHead(alTail(p)), acc)),
			)
		} else {
			return xaoDirMatchHeads(alTail(pats), acc)
		}
	}
}

// A nested application cannot match unless its head occurs in some canonical e-node.
// local
func xaoMatchHeadsPresentP(heads XaoSymList, opnids XaoOpnidsMap) bool {
	return ((heads == nil) ||
		(alHas(opnids, alHead(heads)) && alTruthy(xaoMatchHeadsPresentP(alTail(heads), opnids))))
}

// Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads.
func xaoMakeDirRule(ridx int64, tier int64, pat any, repl any, rname AlSym, dir AlSym, isBidi bool, pureVars XaoSymList, reqs XaoReqList) []any {
	pargs := func() any { if alEq(alHead(pat), alSym("papp")) { return alHead(alTail(alTail(pat))) }; return nil }()
	return []any{
		ridx,
		tier,
		pat,
		repl,
		rname,
		dir,
		isBidi,
		pureVars,
		reqs,
		xaoProperListLen(pargs),
		xaoDirLiteralKeys(pargs, nil),
		xaoDirMatchHeads(pargs, nil),
	}
}

// Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant.
func xaoIndexAddDr(dr []any, opRules XaoOpRulesMap, litRules [][]any, relOps XaoSymSet) (XaoOpRulesMap, [][]any, XaoSymSet) {
	pat := alAt(dr, 2)
	tag := alHead(pat)
	if alEq(tag, alSym("papp")) {
		op := nth(1, pat)
		old := alMapGetOr(opRules, op, nil)
		return alPut(opRules, op, alCons(dr, old)), litRules, alPut(relOps, op, true)
	} else if alEq(tag, alSym("plit")) {
		return opRules, alCons(dr, litRules), relOps
	} else {
		return opRules, litRules, relOps
	}
}

// Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order.
// !unique: dst: (!map k (list v)), -> (!map k (list v))
func xaoReverseMapLists[K any, V any](ks []K, src map[K][]V, dst map[K][]V) map[K][]V {
	if (ks == nil) {
		return dst
	} else {
		key := alHead(ks)
		return xaoReverseMapLists(alTail(ks), src, alPut(dst, key, reverse(alMapGetOr(src, key, nil))))
	}
}

// Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
// arithmetic always enters the e-graph.
func xaoAddCfOps(m XaoSymSet) XaoSymSet {
	return alNarrow[XaoSymSet](alPut(alPut(alPut(m, alSym("fx+"), true), alSym("fx-"), true), alSym("fx*"), true))
}

// Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name.
func xaoBuildLawIndexLoop(laws [][]any, ridx int64, opRules XaoOpRulesMap, litRules [][]any, relOps XaoSymSet, lawMap XaoUniqLawMap) []any {
	if (laws == nil) {
		revOp := xaoReverseMapLists(mapKeys(opRules), opRules, map[any]any{})
		return []any{alSym("law-idx"), revOp, reverse(litRules), xaoAddCfOps(relOps), lawMap, map[any]any{}}
	} else {
		law := alHead(laws)
		rname := xaoLawName(law)
		isBidi := xaoLawBidi(law)
		lhs := xaoLawLhs(law)
		rhs := xaoLawRhs(law)
		lsz := xaoLawLhsSz(law)
		rsz := xaoLawRhsSz(law)
		var lm1 XaoUniqLawMap = alPut(lawMap, rname, law)
		drFwd := xaoMakeDirRule(
			ridx,
			xaoRuleTier(isBidi, lsz, rsz),
			lhs,
			rhs,
			rname,
			alSym("fwd"),
			isBidi,
			xaoLawFwdPure(law),
			xaoLawFwdReqs(law),
		)
		or1, lr1, ro1 := xaoIndexAddDr(drFwd, opRules, litRules, relOps)
		if (alTruthy(isBidi) && (!(alTruthy(xaoCommSwapP(lhs, rhs))))) {
			drBwd := xaoMakeDirRule(
				alWrap((ridx + 1)),
				xaoRuleTier(true, rsz, lsz),
				rhs,
				lhs,
				rname,
				alSym("bwd"),
				true,
				xaoLawBwdPure(law),
				xaoLawBwdReqs(law),
			)
			or2, lr2, ro2 := xaoIndexAddDr(drBwd, or1, lr1, ro1)
			return xaoBuildLawIndexLoop(alTail(laws), alWrap((ridx + 2)), or2, lr2, ro2, lm1)
		} else {
			return xaoBuildLawIndexLoop(alTail(laws), alWrap((ridx + 2)), or1, lr1, ro1, lm1)
		}
	}
}

// Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name.
func xaoBuildLawIndex(laws [][]any) []any {
	return xaoBuildLawIndexLoop(laws, 0, map[any]any{}, nil, map[any]any{}, map[any]any{})
}

// Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand.
func xaoEnsureLawIndex(laws any) []any {
	if (vecp(laws) && alEq(alAt(laws, 0), alSym("law-idx"))) {
		return laws
	} else {
		return xaoBuildLawIndex(laws)
	}
}

// Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators.
func xaoMergeTwoDr(a [][]any, b [][]any, acc [][]any) [][]any {
	if (a == nil) {
		return xaoRevAppend(acc, b)
	} else if (b == nil) {
		return xaoRevAppend(acc, a)
	} else if (alAt(alHead(a), 0) < alAt(alHead(b), 0)) {
		return xaoMergeTwoDr(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaoMergeTwoDr(a, alTail(b), alCons(alHead(b), acc))
	}
}

// K-way fold that merges active per-operator directed-rule lists into one index-ordered stream.
func xaoMergeDrLists(lists [][][]any, acc [][]any) [][]any {
	if (lists == nil) {
		return acc
	} else {
		return xaoMergeDrLists(alTail(lists), xaoMergeTwoDr(acc, alHead(lists), nil))
	}
}

// Gather directed-rule buckets for unshadowed operators actually present in the current e-graph.
func xaoCollectActiveDrLists(ops XaoSymList, opRules XaoOpRulesMap, shadow XaoShadowSet, acc [][][]any) [][][]any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		if alHas(shadow, op) {
			return xaoCollectActiveDrLists(alTail(ops), opRules, shadow, acc)
		} else {
			rs := alMapGetOr(opRules, op, nil)
			if (rs == nil) {
				return xaoCollectActiveDrLists(alTail(ops), opRules, shadow, acc)
			} else {
				return xaoCollectActiveDrLists(alTail(ops), opRules, shadow, alCons(rs, acc))
			}
		}
	}
}

// Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues.
func xaoMatchActiveDrs(drs any, emptyEnv any, eg any, shadow any, t1 any, t2 any, t3 any) any {
	if (drs == nil) {
		if ((t1 == nil) && (t2 == nil) && (t3 == nil)) {
			return nil
		} else {
			return xaoRevAppend(t1, xaoRevAppend(t2, reverse(t3)))
		}
	} else {
		dr := alHead(drs)
		tier := alAt(dr, 1)
		hits := xaoEmatchRuleDir(dr, emptyEnv, eg, shadow)
		if (hits == nil) {
			return xaoMatchActiveDrs(alTail(drs), emptyEnv, eg, shadow, t1, t2, t3)
		} else if (tier == 1) {
			return xaoMatchActiveDrs(alTail(drs), emptyEnv, eg, shadow, xaoRevAppend(hits, t1), t2, t3)
		} else if (tier == 2) {
			return xaoMatchActiveDrs(alTail(drs), emptyEnv, eg, shadow, t1, xaoRevAppend(hits, t2), t3)
		} else {
			return xaoMatchActiveDrs(alTail(drs), emptyEnv, eg, shadow, t1, t2, xaoRevAppend(hits, t3))
		}
	}
}

// Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`.
func xaoCollectMatchesIndexed(lawIdx any, eg any, shadow any) any {
	opRules := alAt(lawIdx, 1)
	litRules := alAt(lawIdx, 2)
	emptyEnv := alAt(lawIdx, 5)
	rlists0 := func() any { if (litRules == nil) { return nil }; return []any{litRules} }()
	rlists := xaoCollectActiveDrLists(mapKeys(xaoEgOpnids(eg)), opRules, shadow, rlists0)
	if (rlists == nil) {
		return nil
	} else if (alTail(rlists) == nil) {
		return xaoMatchActiveDrs(alHead(rlists), emptyEnv, eg, shadow, nil, nil, nil)
	} else {
		merged := xaoMergeDrLists(alTail(rlists), alHead(rlists))
		return xaoMatchActiveDrs(merged, emptyEnv, eg, shadow, nil, nil, nil)
	}
}

// Concretize matched env vars -> smallest AST-size nid in each e-class
func xaoNdSizeEval(nd any) any {
	sz := xaoNdSize(nd)
	if (sz >= 0) {
		return sz
	} else {
		return xaoAstSize(xaoNdExpr(nd))
	}
}

// Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID).
func xaoScanMinNid(nids XaoIntList, bnid int64, bsz int64, rawtbl XaoRawTable) int64 {
	if (nids == nil) {
		return bnid
	} else {
		n := alHead(nids)
		sz := xaoNdSizeEval(alGet(rawtbl, n))
		if ((sz < bsz) || ((sz == bsz) && (n < bnid))) {
			return xaoScanMinNid(alTail(nids), n, sz, rawtbl)
		} else {
			return xaoScanMinNid(alTail(nids), bnid, bsz, rawtbl)
		}
	}
}

// Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation.
func xaoPickMinNid(cid int64, eg []any) int64 {
	rcid := xaoFind(cid, xaoEgUf(eg))
	nids := alMapGetOr(xaoEgClasses(eg), rcid, nil)
	if (nids == nil) {
		return rcid
	} else if (alTail(nids) == nil) {
		return alHead(nids)
	} else {
		rawtbl := xaoEgRaw(eg)
		n0 := alHead(nids)
		return xaoScanMinNid(alTail(nids), n0, xaoNdSizeEval(alGet(rawtbl, n0)), rawtbl)
	}
}

// Map every matched pattern variable from its e-class ID to a minimal concrete node ID.
func xaoConcretizeEnvLoop(keys XaoSymList, env XaoSymIntMap, eg []any, acc XaoUniqSymIntMap) XaoUniqSymIntMap {
	if (keys == nil) {
		return acc
	} else {
		v := alHead(keys)
		cid := alGet(env, v)
		nid := xaoPickMinNid(cid, eg)
		return xaoConcretizeEnvLoop(alTail(keys), env, eg, alPut(acc, v, nid))
	}
}

// Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`.
func xaoCheckCenvPureCtx(pvars XaoSymList, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, impureFns any, tctx any) bool {
	if (pvars == nil) {
		return true
	} else {
		v := alHead(pvars)
		nid := alMapGetOr(cenv, v, -1)
		if (nid < 0) {
			return nil
		} else {
			nd := alGet(rawtbl, nid)
			p := xaoNdPure(nd)
			if alEq(p, true) {
				return xaoCheckCenvPureCtx(alTail(pvars), cenv, rawtbl, shadow, impureFns, tctx)
			} else if ((p == nil) && (tctx == nil)) {
				return nil
			} else if alTruthy(xaoPureExprShCtxP(xaoNdExpr(nd), shadow, impureFns, tctx)) {
				return xaoCheckCenvPureCtx(alTail(pvars), cenv, rawtbl, shadow, impureFns, tctx)
			} else {
				return nil
			}
		}
	}
}

// Verify cached purity of all concretized pattern variables required pure by a rewrite rule.
func xaoCheckCenvPure(pvars XaoSymList, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, impureFns any) bool {
	return xaoCheckCenvPureCtx(pvars, cenv, rawtbl, shadow, impureFns, nil)
}

// Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`.
func xaoCheckCenvReqsCtx(reqs XaoReqList, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap, tctx any) bool {
	if (reqs == nil) {
		return true
	} else {
		rq := alHead(reqs)
		v := alHead(rq)
		kind := alTail(rq)
		nid := alMapGetOr(cenv, v, -1)
		if (nid < 0) {
			return nil
		} else {
			nd := alGet(rawtbl, nid)
			if (nd == nil) {
				return nil
			} else if alTruthy(xaoExprSatisfiesReqCtxP(xaoNdExpr(nd), kind, shadow, intVars, tctx)) {
				return xaoCheckCenvReqsCtx(alTail(reqs), cenv, rawtbl, shadow, intVars, tctx)
			} else {
				return nil
			}
		}
	}
}

// Verify type and totality guards on the concrete expressions chosen for a matched rewrite.
func xaoCheckCenvReqs(reqs XaoReqList, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap) bool {
	return xaoCheckCenvReqsCtx(reqs, cenv, rawtbl, shadow, intVars, nil)
}

// Concrete expression of every bound law variable of a concretized e-match.
func xaoCenvExprs(ks any, cenv XaoSymIntMap, rawtbl XaoRawTable, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		nd := alGet(rawtbl, alGet(cenv, alHead(ks)))
		return xaoCenvExprs(
			alTail(ks),
			cenv,
			rawtbl,
			func() any { if (nd == nil) { return acc }; return alPut(acc, alHead(ks), xaoNdExpr(nd)) }(),
		)
	}
}

// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
func xaoCenvHasNonIntCtxP(ks any, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap, tctx any) bool {
	if (ks == nil) {
		return nil
	} else {
		nd := alGet(rawtbl, alGet(cenv, alHead(ks)))
		if ((!(nd == nil)) && alTruthy(xaoExprMayBeNonIntCtxP(xaoNdExpr(nd), shadow, intVars, tctx))) {
			return true
		} else {
			return xaoCenvHasNonIntCtxP(alTail(ks), cenv, rawtbl, shadow, intVars, tctx)
		}
	}
}

// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`.
func xaoCenvHasNonIntP(ks any, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap) bool {
	return xaoCenvHasNonIntCtxP(ks, cenv, rawtbl, shadow, intVars, nil)
}

// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
func xaoCenvHasNonfixTypedCtxP(ks any, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap, tctx any) bool {
	if (ks == nil) {
		return nil
	} else {
		nd := alGet(rawtbl, alGet(cenv, alHead(ks)))
		if ((!(nd == nil)) && alTruthy(xaoExprHasNonfixTypedCtxP(xaoNdExpr(nd), shadow, intVars, tctx))) {
			return true
		} else {
			return xaoCenvHasNonfixTypedCtxP(alTail(ks), cenv, rawtbl, shadow, intVars, tctx)
		}
	}
}

// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value.
func xaoCenvHasNonfixTypedP(ks any, cenv XaoSymIntMap, rawtbl XaoRawTable, intVars XaoSymAnyMap) bool {
	return xaoCenvHasNonfixTypedCtxP(ks, cenv, rawtbl, map[any]any{}, intVars, nil)
}

// E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
// fail-closed T11 exact-int gate in front of the i64 guard.
func xaoMatchTypeOkCtxP(rname any, repl any, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap, k any, tctx any) bool {
	if ((!alTruthy(xaoExactIntSafeLawP(rname))) &&
		alTruthy(xaoCenvHasNonfixTypedCtxP(mapKeys(cenv), cenv, rawtbl, shadow, intVars, tctx))) {
		return nil
	} else if (alTruthy(xaoI64LawP(rname)) &&
		alTruthy(xaoCenvHasNonIntCtxP(mapKeys(cenv), cenv, rawtbl, shadow, intVars, tctx))) {
		return nil
	} else if (alTruthy(xaoTypeNarrowingLawP(rname)) && (k == nil)) {
		return nil
	} else if (alTruthy(xaoTypeNarrowingLawP(rname)) ||
		alEq(rname, alSym("if-true")) ||
		alEq(rname, alSym("if-false"))) {
		xenv := xaoCenvExprs(mapKeys(cenv), cenv, rawtbl, map[any]any{})
		res := xaoSubstSexp(repl, xenv)
		return (alTruthy(alHead(res)) &&
			alTruthy(xaoLawTypeOkKCtxP(rname, xenv, alTail(res), shadow, intVars, k, tctx)))
	} else {
		return true
	}
}

// E-graph form of xao-law-type-ok-k-p without extra effect/alias context.
func xaoMatchTypeOkP(rname any, repl any, cenv XaoSymIntMap, rawtbl XaoRawTable, shadow XaoShadowSet, intVars XaoSymAnyMap, k any) bool {
	return xaoMatchTypeOkCtxP(rname, repl, cenv, rawtbl, shadow, intVars, k, nil)
}

// Recursively intern substituted argument patterns into the e-graph.
func xaoInternSubstList(pats []any, cenv XaoSymIntMap, eg []any, impureFns any, shadow XaoShadowSet, acc XaoIntList) (XaoIntList, []any) {
	if (pats == nil) {
		return reverse(acc), eg
	} else {
		cid, eg1 := xaoInternSubst(alHead(pats), cenv, eg, impureFns, shadow)
		return xaoInternSubstList(alTail(pats), cenv, eg1, impureFns, shadow, alCons(cid, acc))
	}
}

// Instantiate and intern a compiled pattern under a concrete node-ID substitution.
func xaoInternSubst(pat any, cenv XaoSymIntMap, eg []any, impureFns any, shadow XaoShadowSet) (int64, []any) {
	tag := alHead(pat)
	if alEq(tag, alSym("pvar")) {
		return alGet(cenv, alTail(pat)), eg
	} else if alEq(tag, alSym("plit")) {
		return xaoInternRaw(alCons(alSym("leaf"), alTail(pat)), eg, impureFns, shadow)
	} else if alEq(tag, alSym("papp")) {
		cids, eg1 := xaoInternSubstList(nth(2, pat), cenv, eg, impureFns, shadow, nil)
		return xaoInternRaw([]any{alSym("app"), nth(1, pat), cids}, eg1, impureFns, shadow)
	} else {
		return 0, eg
	}
}

// Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties.
func xaoMarkReduced(nid int64, eg []any) []any {
	nd := alGet(xaoEgRaw(eg), nid)
	cn := xaoCanonEnode(xaoNdEnode(nd), xaoEgUf(eg))
	target := alMapGetOr(xaoEgHcons(eg), cn, nid)
	return []any{
		xaoEgNext(eg),
		xaoEgUf(eg),
		xaoEgRaw(eg),
		xaoEgHcons(eg),
		xaoEgClasses(eg),
		xaoEgPedges(eg),
		alPut(xaoEgReduced(eg), target, true),
		xaoEgOpnids(eg),
	}
}

// Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`.
func xaoApplyOneMatchCtx(m any, nodeCap any, eg any, impureFns any, shadow any, intVars any, rctx any, tctx any) (any, any) {
	hardcap := alWrap((nodeCap * 4))
	if ((nodeCap <= 0) || (xaoEgNext(eg) >= hardcap)) {
		return nil, eg
	} else {
		cid := xaoFind(alAt(m, 0), xaoEgUf(eg))
		env := alAt(m, 1)
		pat := alAt(m, 2)
		repl := alAt(m, 3)
		rname := alAt(m, 4)
		dir := alAt(m, 5)
		isBidi := alAt(m, 6)
		pvars := alAt(m, 7)
		reqs := alAt(m, 8)
		rcid := xaoRhsResolve(repl, env, eg)
		if ((!(rcid == nil)) && (rcid == cid)) {
			return nil, eg
		} else if ((rcid == nil) && (alLen(xaoEgHcons(eg)) >= nodeCap)) {
			return nil, eg
		} else {
			cenv := xaoConcretizeEnvLoop(mapKeys(env), env, eg, map[any]any{})
			if (!(alTruthy(xaoCheckCenvPureCtx(pvars, cenv, xaoEgRaw(eg), shadow, impureFns, tctx)) &&
				alTruthy(xaoCheckCenvReqsCtx(reqs, cenv, xaoEgRaw(eg), shadow, intVars, tctx)) &&
				alTruthy(xaoMatchTypeOkCtxP(
					rname,
					repl,
					cenv,
					xaoEgRaw(eg),
					shadow,
					intVars,
					func() any { if ((!(rctx == nil)) && (cid == xaoFind(alHead(rctx), xaoEgUf(eg)))) { return alTail(rctx) }; return nil }(),
					tctx,
				)))) {
				return nil, eg
			} else {
				nidl, eg1 := xaoInternSubst(pat, cenv, eg, impureFns, shadow)
				nidr, eg2 := xaoInternSubst(repl, cenv, eg1, impureFns, shadow)
				eg3 := func() any { if alTruthy(isBidi) { return eg2 }; return xaoMarkReduced(nidl, eg2) }()
				rl := xaoFind(nidl, xaoEgUf(eg3))
				rr := xaoFind(nidr, xaoEgUf(eg3))
				if (rl == rr) {
					return nil, eg3
				} else {
					edge := []any{nidl, nidr, alSym("rule"), rname, dir}
					return true, xaoUnionRoots(rl, rr, edge, eg3)
				}
			}
		}
	}
}

// Guard-check, concretize, intern, and union one e-match without extra effect/alias context.
func xaoApplyOneMatch(m any, nodeCap any, eg any, impureFns any, shadow any, intVars any, rctx any) any {
	return xaoApplyOneMatchCtx(m, nodeCap, eg, impureFns, shadow, intVars, rctx, nil)
}

// Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred.
func xaoApplyMatchesLoopCtx(matches any, nodeCap any, eg any, impureFns any, shadow any, intVars any, rctx any, tctx any, chg any) (any, any) {
	if (matches == nil) {
		return chg, eg
	} else {
		schg, eg1 := xaoApplyOneMatchCtx(alHead(matches), nodeCap, eg, impureFns, shadow, intVars, rctx, tctx)
		return xaoApplyMatchesLoopCtx(
			alTail(matches),
			nodeCap,
			eg1,
			impureFns,
			shadow,
			intVars,
			rctx,
			tctx,
			alOr(chg, func() any { return schg }),
		)
	}
}

// Apply a batch of tiered e-matches to the e-graph and report whether any union occurred.
func xaoApplyMatchesLoop(matches any, nodeCap any, eg any, impureFns any, shadow any, intVars any, rctx any, chg any) any {
	return xaoApplyMatchesLoopCtx(matches, nodeCap, eg, impureFns, shadow, intVars, rctx, nil, chg)
}

// Safe constant folding pass inside e-graph saturation
// Find an exact integer literal leaf node inside an e-class for constant folding.
func xaoFindNumNid(nids XaoIntList, rawtbl XaoRawTable) any {
	if (nids == nil) {
		return nil
	} else {
		nid := alHead(nids)
		enode := xaoNdEnode(alGet(rawtbl, nid))
		if (alEq(alHead(enode), alSym("leaf")) && alTruthy(xaoIntLitP(alTail(enode)))) {
			return nid
		} else {
			return xaoFindNumNid(alTail(nids), rawtbl)
		}
	}
}

// Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals.
func xaoTryFoldNid(op AlSym, nid int64, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet) (bool, []any) {
	return xaoTryFoldNidG(op, nid, nodeCap, eg, impureFns, shadow, nil)
}

// Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one.
func xaoTryFoldNidG(op AlSym, nid int64, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet, gen any) (bool, []any) {
	if ((nodeCap <= 0) || alHas(shadow, op) || (xaoEgNext(eg) >= alWrap((nodeCap * 4)))) {
		return nil, eg
	} else {
		enode := xaoNdEnode(alGet(xaoEgRaw(eg), nid))
		args := nth(2, enode)
		if (!(alTruthy(xaoListLenEq(args, 2)))) {
			return nil, eg
		} else {
			uf := xaoEgUf(eg)
			cls := xaoEgClasses(eg)
			rawtbl := xaoEgRaw(eg)
			c1 := xaoFind(nth(0, args), uf)
			c2 := xaoFind(nth(1, args), uf)
			n1 := xaoFindNumNid(alMapGetOr(cls, c1, nil), rawtbl)
			n2 := xaoFindNumNid(alMapGetOr(cls, c2, nil), rawtbl)
			if ((n1 == nil) || (n2 == nil)) {
				return nil, eg
			} else {
				v1 := xaoNdExpr(alGet(rawtbl, n1))
				v2 := xaoNdExpr(alGet(rawtbl, n2))
				ev := func() any { if alTruthy(gen) { return xaoEvalGenericFold(op, v1, v2) }; return xaoEvalConstFold(op, v1, v2) }()
				if (alHead(ev) == nil) {
					return nil, eg
				} else {
					res := alTail(ev)
					rcid := xaoFind(nid, uf)
					hit := alMapGetOr(xaoEgHcons(eg), alCons(alSym("leaf"), res), -1)
					if ((hit >= 0) && (xaoFind(hit, uf) == rcid)) {
						return nil, eg
					} else if ((hit < 0) && (alLen(xaoEgHcons(eg)) >= nodeCap)) {
						return nil, eg
					} else {
						nidl, eg1 := xaoInternRaw([]any{alSym("app"), op, []any{n1, n2}}, eg, impureFns, shadow)
						nidr, eg2 := xaoInternRaw(alCons(alSym("leaf"), res), eg1, impureFns, shadow)
						eg3 := xaoMarkReduced(nidl, eg2)
						rl := xaoFind(nidl, xaoEgUf(eg3))
						rr := xaoFind(nidr, xaoEgUf(eg3))
						if (rl == rr) {
							return nil, eg3
						} else {
							edge := []any{nidl, nidr, alSym("const-fold"), alSym("const-fold"), alSym("fwd")}
							return true, xaoUnionRoots(rl, rr, edge, eg3)
						}
					}
				}
			}
		}
	}
}

// Attempt constant folding across all e-nodes indexed under one arithmetic operator.
func xaoFoldOpNids(op AlSym, nids XaoIntList, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet, chg bool) (bool, []any) {
	if (nids == nil) {
		return chg, eg
	} else {
		schg, eg1 := xaoTryFoldNid(op, alHead(nids), nodeCap, eg, impureFns, shadow)
		return xaoFoldOpNids(
			op,
			alTail(nids),
			nodeCap,
			eg1,
			impureFns,
			shadow,
			alOr(chg, func() any { return schg }),
		)
	}
}

// Run constant folding across all foldable unshadowed arithmetic operators.
func xaoConstFoldOpsLoop(ops XaoSymList, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet, chg bool) (bool, []any) {
	if (ops == nil) {
		return chg, eg
	} else {
		op := alHead(ops)
		nids := func() any { if alHas(shadow, op) { return nil }; return alMapGetOr(xaoEgOpnids(eg), op, nil) }()
		if (nids == nil) {
			return xaoConstFoldOpsLoop(alTail(ops), nodeCap, eg, impureFns, shadow, chg)
		} else {
			schg, eg1 := xaoFoldOpNids(op, nids, nodeCap, eg, impureFns, shadow, nil)
			return xaoConstFoldOpsLoop(
				alTail(ops),
				nodeCap,
				eg1,
				impureFns,
				shadow,
				alOr(chg, func() any { return schg }),
			)
		}
	}
}

// Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p).
func xaoConstFoldPass(nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet) (bool, []any) {
	return xaoConstFoldOpsLoop(
		[]any{alSym("fx+"), alSym("fx-"), alSym("fx*")},
		nodeCap,
		eg,
		impureFns,
		shadow,
		nil,
	)
}

// Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64.
func xaoRootFoldPass(rctx any, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet) (bool, []any) {
	if ((rctx == nil) || (!(alEq(alTail(rctx), alSym("i64"))))) {
		return nil, eg
	} else {
		return xaoRootFoldOps(
			[]any{alSym("+"), alSym("-"), alSym("*")},
			alHead(rctx),
			nodeCap,
			eg,
			impureFns,
			shadow,
			nil,
		)
	}
}

// Fold the root-class nodes of each unshadowed generic op in turn.
func xaoRootFoldOps(ops any, rootNid int64, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet, chg bool) (bool, []any) {
	if (ops == nil) {
		return chg, eg
	} else {
		nids := func() any { if alHas(shadow, alHead(ops)) { return nil }; return alMapGetOr(xaoEgOpnids(eg), alHead(ops), nil) }()
		schg, eg1 := xaoRootFoldNids(alHead(ops), nids, rootNid, nodeCap, eg, impureFns, shadow, nil)
		return xaoRootFoldOps(
			alTail(ops),
			rootNid,
			nodeCap,
			eg1,
			impureFns,
			shadow,
			alOr(chg, func() any { return schg }),
		)
	}
}

// Fold only those nodes of one generic op that sit in the root e-class.
func xaoRootFoldNids(op AlSym, nids XaoIntList, rootNid int64, nodeCap int64, eg []any, impureFns any, shadow XaoShadowSet, chg bool) (bool, []any) {
	if (nids == nil) {
		return chg, eg
	} else if (xaoFind(alHead(nids), xaoEgUf(eg)) == xaoFind(rootNid, xaoEgUf(eg))) {
		schg, eg1 := xaoTryFoldNidG(op, alHead(nids), nodeCap, eg, impureFns, shadow, true)
		return xaoRootFoldNids(
			op,
			alTail(nids),
			rootNid,
			nodeCap,
			eg1,
			impureFns,
			shadow,
			alOr(chg, func() any { return schg }),
		)
	} else {
		return xaoRootFoldNids(op, alTail(nids), rootNid, nodeCap, eg, impureFns, shadow, chg)
	}
}

// Check if an e-class already contains an unreduced leaf node (minimum possible cost).
func xaoRootConstOptLoop(nids XaoIntList, rawtbl XaoRawTable, red XaoIntSet) bool {
	if (nids == nil) {
		return nil
	} else {
		nid := alHead(nids)
		enode := xaoNdEnode(alGet(rawtbl, nid))
		if (alEq(alHead(enode), alSym("leaf")) && (!(alHas(red, nid)))) {
			return true
		} else {
			return xaoRootConstOptLoop(alTail(nids), rawtbl, red)
		}
	}
}

// Short-circuit saturation early once the root e-class contains an irreducible leaf.
func xaoRootOptimalP(rootNid int64, eg []any) bool {
	rcid := xaoFind(rootNid, xaoEgUf(eg))
	nids := alMapGetOr(xaoEgClasses(eg), rcid, nil)
	return xaoRootConstOptLoop(nids, xaoEgRaw(eg), xaoEgReduced(eg))
}

// Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap.
func xaoSatLoopCtx(eg any, rootNid any, lawIdx any, iter any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, rctx any, tctx any) any {
	if ((maxIters <= 0) || (nodeCap <= 0) || (iter >= maxIters)) {
		return alValues(iter, eg)
	} else if alTruthy(xaoRootOptimalP(rootNid, eg)) {
		return alValues(iter, eg)
	} else {
		matches := xaoCollectMatchesIndexed(lawIdx, eg, shadow)
		fchg0, eg0 := xaoConstFoldPass(nodeCap, eg, impureFns, shadow)
		gchg, eg1 := xaoRootFoldPass(rctx, nodeCap, eg0, impureFns, shadow)
		mchg, eg2 := xaoApplyMatchesLoopCtx(matches, nodeCap, eg1, impureFns, shadow, intVars, rctx, tctx, nil)
		if (!(alTruthy(fchg0) || alTruthy(gchg) || alTruthy(mchg))) {
			return alValues(iter, eg2)
		} else {
			eg3 := xaoRebuild(eg2)
			return xaoSatLoopCtx(
				eg3,
				rootNid,
				lawIdx,
				alWrap((iter + 1)),
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				rctx,
				tctx,
			)
		}
	}
}

// Drive equality saturation without extra effect/alias context.
func xaoSatLoop(eg any, rootNid any, lawIdx any, iter any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, rctx any) any {
	return xaoSatLoopCtx(
		eg,
		rootNid,
		lawIdx,
		iter,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		rctx,
		nil,
	)
}

// Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
//   leaf/constants: 10 (1)
//   fxshl/fxshr:    10 (1)
//   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
//   general calls:  30 (3)
//   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
func xaoOpCost(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fxshl"), alSym("fxshr"):
		return 10
	case alSym("+"), alSym("-"), alSym("fx+"), alSym("fx-"), alSym("fxand"), alSym("fxor"), alSym("fxxor"), alSym("not"), alSym("car"), alSym("cdr"):
		return 20
	case alSym("fx*"), alSym("*"), alSym("/"), alSym("mod"), alSym("fx/"), alSym("fxmod"), alSym("reverse"), alSym("append"):
		return 40
	default:
		return 30
	}
}

// Generate packed and sparse relaxation from one class/member traversal.
// Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
// macro
func xaoDefineCostRelax(name any, costType any, packed any) any {
	skip := alQuasiquote(alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alSym("nids"), alSym("cid"), 0, nil, -1, alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), alSym("chg"), alSym("lim")))
	total := func() any {
		if alTruthy(packed) {
			return []any{
				[]any{alSym("cost"), []any{alSym("at"), alSym("costs"), []any{alSym("fx*"), alSym("rc"), 2}}},
				[]any{alSym("sum"), []any{alSym("fx+"), alSym("cur-acc"), alSym("cost")}},
			}
		} else {
			return []any{
				[]any{alSym("entry"), []any{alSym("get"), alSym("costs"), alSym("rc")}},
				[]any{
					alSym("sum"),
					[]any{
						alSym("if"),
						[]any{alSym("null"), alSym("entry")},
						-1,
						[]any{alSym("fx+"), alSym("cur-acc"), []any{alSym("car"), alSym("entry")}},
					},
				},
			}
		}
	}()
	best := func() any {
		if alTruthy(packed) {
			return []any{
				[]any{alSym("slot"), []any{alSym("fx*"), alSym("cid"), 2}},
				[]any{alSym("cur"), []any{alSym("at"), alSym("costs"), alSym("slot")}},
				[]any{alSym("best-slot"), []any{alSym("fx+"), alSym("slot"), 1}},
			}
		} else {
			return []any{[]any{alSym("cur"), []any{alSym("get"), alSym("costs"), alSym("cid")}}}
		}
	}()
	return alQuasiquote(alList(alSym("def"), alUnquote(name), alList(alList(alSym("all-ckeys"), alSym("xao-int-list")), alList(alSym("ckeys"), alSym("xao-int-list")), alList(alSym("nids"), alSym("xao-int-list")), alList(alSym("cid"), alSym("i64")), alList(alSym("cur-nid"), alSym("i64")), alList(alSym("cur-args"), alSym("xao-int-list")), alList(alSym("cur-acc"), alSym("i64")), alList(alSym("cls"), alSym("xao-class-map")), alList(alSym("costs"), alUnquote(costType)), alList(alSym("uf"), alSym("xao-int-map")), alList(alSym("rawtbl"), alSym("xao-raw-table")), alList(alSym("red"), alSym("xao-int-set")), alList(alSym("chg"), alSym("bool")), alList(alSym("lim"), alSym("i64"))), alSym("->"), alUnquote(costType), alList(alSym("cond"), alList(alList(alSym("not"), alList(alSym("null"), alSym("cur-args"))), alList(alSym("let*"), alList(alList(alSym("rc"), alList(alSym("xao-find"), alList(alSym("car"), alSym("cur-args")), alSym("uf"))), alUnquoteSplice(total)), alList(alSym("if"), alUnquote(func() any { if alTruthy(packed) { return []any{alSym("or"), []any{alSym("fx<"), alSym("cost"), 0}, []any{alSym("fx<"), alSym("sum"), 0}} }; return []any{alSym("fx<"), alSym("sum"), 0} }()), alUnquote(skip), alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alSym("nids"), alSym("cid"), alSym("cur-nid"), alList(alSym("cdr"), alSym("cur-args")), alSym("sum"), alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), alSym("chg"), alSym("lim"))))), alList(alList(alSym("fx>="), alSym("cur-acc"), 0), alList(alSym("let*"), alUnquote(best), alList(alSym("if"), alUnquote(func() any {
		if alTruthy(packed) {
			return []any{
				alSym("or"),
				[]any{alSym("fx<"), alSym("cur"), 0},
				[]any{alSym("fx<"), alSym("cur-acc"), alSym("cur")},
				[]any{
					alSym("and"),
					[]any{alSym("fx="), alSym("cur-acc"), alSym("cur")},
					[]any{alSym("fx<"), alSym("cur-nid"), []any{alSym("at"), alSym("costs"), alSym("best-slot")}},
				},
			}
		} else {
			return []any{
				alSym("or"),
				[]any{alSym("null"), alSym("cur")},
				[]any{alSym("fx<"), alSym("cur-acc"), []any{alSym("car"), alSym("cur")}},
				[]any{
					alSym("and"),
					[]any{alSym("fx="), alSym("cur-acc"), []any{alSym("car"), alSym("cur")}},
					[]any{alSym("fx<"), alSym("cur-nid"), []any{alSym("cdr"), alSym("cur")}},
				},
			}
		}
	}()), alUnquote(func() any { if alTruthy(packed) { return alQuasiquote(alList(alSym("let"), alList(alList(alList(alSym("c1"), alSym("!i64-vec")), alList(alSym("put"), alSym("costs"), alSym("slot"), alSym("cur-acc")))), alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alSym("nids"), alSym("cid"), 0, nil, -1, alSym("cls"), alList(alSym("put"), alSym("c1"), alSym("best-slot"), alSym("cur-nid")), alSym("uf"), alSym("rawtbl"), alSym("red"), true, alSym("lim")))) }; return alQuasiquote(alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alSym("nids"), alSym("cid"), 0, nil, -1, alSym("cls"), alList(alSym("put"), alSym("costs"), alSym("cid"), alList(alSym("cons"), alSym("cur-acc"), alSym("cur-nid"))), alSym("uf"), alSym("rawtbl"), alSym("red"), true, alSym("lim"))) }()), alUnquote(skip)))), alList(alList(alSym("not"), alList(alSym("null"), alSym("nids"))), alList(alSym("let*"), alList(alList(alSym("nid"), alList(alSym("car"), alSym("nids"))), alList(alSym("enode"), alList(alSym("xao-nd-enode"), alList(alSym("get"), alSym("rawtbl"), alSym("nid")))), alList(alSym("pen"), alList(alSym("if"), alList(alSym("has"), alSym("red"), alSym("nid")), 1, 0))), alList(alSym("if"), alList(alSym("eq"), alList(alSym("car"), alSym("enode")), alList(alSym("quote"), alSym("leaf"))), alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alList(alSym("cdr"), alSym("nids")), alSym("cid"), alSym("nid"), nil, alList(alSym("fx+"), 10, alSym("pen")), alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), alSym("chg"), alSym("lim")), alList(alSym("let"), alList(alList(alSym("base"), alList(alSym("fx+"), alList(alSym("xao-op-cost"), alList(alSym("cadr"), alSym("enode"))), alSym("pen")))), alList(alUnquote(name), alSym("all-ckeys"), alSym("ckeys"), alList(alSym("cdr"), alSym("nids")), alSym("cid"), alSym("nid"), alList(alSym("car"), alList(alSym("cddr"), alSym("enode"))), alSym("base"), alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), alSym("chg"), alSym("lim")))))), alList(alList(alSym("not"), alList(alSym("null"), alSym("ckeys"))), alList(alSym("let"), alList(alList(alSym("ncid"), alList(alSym("car"), alSym("ckeys")))), alList(alUnquote(name), alSym("all-ckeys"), alList(alSym("cdr"), alSym("ckeys")), alList(alSym("get"), alSym("cls"), alSym("ncid")), alSym("ncid"), 0, nil, -1, alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), alSym("chg"), alSym("lim")))), alList(alList(alSym("or"), alList(alSym("null"), alSym("chg")), alList(alSym("fx<="), alSym("lim"), 1)), alSym("costs")), alList(true, alList(alUnquote(name), alSym("all-ckeys"), alSym("all-ckeys"), nil, 0, 0, nil, -1, alSym("cls"), alSym("costs"), alSym("uf"), alSym("rawtbl"), alSym("red"), nil, alList(alSym("fx-"), alSym("lim"), 1))))))
}

func init() {
	xaoDefineCostRelax(xaoCostRelaxAll, Bangi64Vec, true)
}

func init() {
	xaoDefineCostRelax(xaoCostRelaxSparse, xaoUniqSparseCosts, nil)
}

// Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs.
func xaoComputeCosts(eg []any) any {
	cls := xaoEgClasses(eg)
	ckeys := mapKeys(cls)
	lim := alWrap((alLen(cls) + 2))
	n := xaoEgNext(eg)
	uf := xaoEgUf(eg)
	raw := xaoEgRaw(eg)
	red := xaoEgReduced(eg)
	if (n > 65536) {
		return xaoCostRelaxSparse(ckeys, ckeys, nil, 0, 0, nil, -1, cls, map[any]any{}, uf, raw, red, nil, lim)
	} else {
		var costs []int64 = i64VecMake(alWrap((n * 2)), -1) // !unique
		return xaoCostRelaxAll(ckeys, ckeys, nil, 0, 0, nil, -1, cls, costs, uf, raw, red, nil, lim)
	}
}

// Read the chosen node from either representation, or -1 when no candidate resolved.
func xaoCostBestNid(costs any, cid int64) int64 {
	if i64Vecp(costs) {
		slot := alWrap((alWrap((cid * 2)) + 1))
		if (slot < alLen(costs)) {
			return alAt(costs, slot)
		} else {
			return -1
		}
	} else {
		entry := alGet(costs, cid)
		if (entry == nil) {
			return -1
		} else {
			return alTail(entry)
		}
	}
}

// Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
// Recursively extract optimal concrete child node IDs for an extracted operator application.
func xaoExtractArgsLoop(args XaoIntList, costs any, eg []any, vis XaoIntSet, impureFns any, shadow XaoShadowSet, acc XaoIntList) (XaoIntList, []any) {
	if (args == nil) {
		return reverse(acc), eg
	} else {
		bcid, eg1 := xaoExtractBest(alHead(args), costs, eg, vis, impureFns, shadow)
		return xaoExtractArgsLoop(alTail(args), costs, eg1, vis, impureFns, shadow, alCons(bcid, acc))
	}
}

// Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation.
func xaoExtractBest(cid int64, costs any, eg []any, vis XaoIntSet, impureFns any, shadow XaoShadowSet) (int64, []any) {
	rcid := xaoFind(cid, xaoEgUf(eg))
	bnid := xaoCostBestNid(costs, rcid)
	if ((bnid < 0) || alHas(vis, rcid)) {
		return xaoPickMinNid(rcid, eg), eg
	} else {
		nd := alGet(xaoEgRaw(eg), bnid)
		if (nd == nil) {
			return xaoPickMinNid(rcid, eg), eg
		} else {
			enode := xaoNdEnode(nd)
			if alEq(alHead(enode), alSym("leaf")) {
				return bnid, eg
			} else {
				vis2 := alPut(vis, rcid, true)
				bcids, eg1 := xaoExtractArgsLoop(nth(2, enode), costs, eg, vis2, impureFns, shadow, nil)
				return xaoInternRaw([]any{alSym("app"), nth(1, enode), bcids}, eg1, impureFns, shadow)
			}
		}
	}
}

// Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
// Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
func xaoFlipDir(dir AlSym) AlSym {
	if alEq(dir, alSym("fwd")) {
		return alSym("bwd")
	} else {
		return alSym("fwd")
	}
}

// Add a directed edge entry to the proof-graph adjacency map.
func xaoAddAdj(u int64, v int64, fwdP bool, edge []any, adj XaoAdjMap) XaoAdjMap {
	old := alMapGetOr(adj, u, nil)
	return alNarrow[XaoAdjMap](alPut(adj, u, alCons([]any{v, fwdP, edge}, old)))
}

// Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table.
func xaoAddAdjLin(u int64, v int64, fwdP bool, edge []any, adj XaoUniqAdjMap) XaoUniqAdjMap {
	old := alMapGetOr(adj, u, nil)
	return alNarrow[XaoUniqAdjMap](alPut(adj, u, alCons([]any{v, fwdP, edge}, old)))
}

// Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges.
func xaoBuildAdjLoop(pf [][]any, adj XaoUniqAdjMap) XaoUniqAdjMap {
	if (pf == nil) {
		return adj
	} else {
		edge := alHead(pf)
		u := alAt(edge, 0)
		v := alAt(edge, 1)
		var adj1 XaoUniqAdjMap = xaoAddAdjLin(u, v, true, edge, adj)
		var adj2 XaoUniqAdjMap = xaoAddAdjLin(v, u, nil, edge, adj1)
		return xaoBuildAdjLoop(alTail(pf), adj2)
	}
}

// Reconstruct the shortest proof-edge path from BFS parent pointers.
func xaoTraceBfs(node int64, par XaoBfsParMap, acc []struct{ Head bool; Tail []any }) []struct{ Head bool; Tail []any } {
	hit := alGet(par, node)
	if (hit == nil) {
		return acc
	} else {
		return xaoTraceBfs(alHead(hit), par, alCons(alTail(hit), acc))
	}
}

// Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node.
func xaoBfsStep(nbrs [][]any, cur int64, qfront XaoIntList, qback XaoIntList, dst int64, adj XaoAdjMap, vis XaoUniqIntSet, par XaoUniqBfsParMap) []struct{ Head bool; Tail []any } {
	if (!(nbrs == nil)) {
		rec := alHead(nbrs)
		nb := alAt(rec, 0)
		if alHas(vis, nb) {
			return xaoBfsStep(alTail(nbrs), cur, qfront, qback, dst, adj, vis, par)
		} else {
			var nvis XaoUniqIntSet = alPut(vis, nb, true)
			steprec := alCons(cur, alCons(alAt(rec, 1), alAt(rec, 2)))
			var npar XaoUniqBfsParMap = alPut(par, nb, steprec)
			if (nb == dst) {
				return xaoTraceBfs(dst, npar, nil)
			} else {
				return xaoBfsStep(alTail(nbrs), cur, qfront, alCons(nb, qback), dst, adj, nvis, npar)
			}
		}
	} else if (!(qfront == nil)) {
		ncur := alHead(qfront)
		return xaoBfsStep(alMapGetOr(adj, ncur, nil), ncur, alTail(qfront), qback, dst, adj, vis, par)
	} else if (!(qback == nil)) {
		nf := reverse(qback)
		return xaoBfsStep(alMapGetOr(adj, alHead(nf), nil), alHead(nf), alTail(nf), nil, dst, adj, vis, par)
	} else {
		return nil
	}
}

// Find a shortest sequence of proof edges connecting two node IDs in the proof forest.
func xaoBfsPath(src int64, dst int64, adj XaoAdjMap) []struct{ Head bool; Tail []any } {
	if (src == dst) {
		return nil
	} else {
		var v0 XaoUniqIntSet = alPut(map[any]any{}, src, true)
		return xaoBfsStep(alMapGetOr(adj, src, nil), src, nil, nil, dst, adj, v0, map[any]any{})
	}
}

// Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting.
func xaoExprsOfNids(nids any, rawtbl any, acc any) any {
	if (nids == nil) {
		return reverse(acc)
	} else {
		return xaoExprsOfNids(alTail(nids), rawtbl, alCons(xaoNdExpr(alGet(rawtbl, alHead(nids))), acc))
	}
}

// Lift sub-expression rewrite steps into an enclosing N-ary operator application context.
func xaoLiftArgSteps(op any, revPrefix any, suffix any, steps any, acc any) any {
	if (steps == nil) {
		return reverse(acc)
	} else {
		st := alHead(steps)
		sfrom := nth(0, st)
		sto := nth(1, st)
		srule := nth(2, st)
		sdir := nth(3, st)
		nfrom := alCons(op, xaoRevAppend(revPrefix, alCons(sfrom, suffix)))
		nto := alCons(op, xaoRevAppend(revPrefix, alCons(sto, suffix)))
		return xaoLiftArgSteps(
			op,
			revPrefix,
			suffix,
			alTail(steps),
			alCons([]any{nfrom, nto, srule, sdir}, acc),
		)
	}
}

// Lift only changed arguments, carrying a reversed output list so each lifted step is appended once.
func xaoExpandCongArgs(op any, aRem any, bRem any, revPrefix any, adj any, rawtbl any, depth any, revSteps any) any {
	if ((aRem == nil) || (bRem == nil)) {
		return reverse(revSteps)
	} else {
		ai := alHead(aRem)
		bi := alHead(bRem)
		tailA := alTail(aRem)
		tailB := alTail(bRem)
		sub := xaoExplainNodes(ai, bi, adj, rawtbl, alWrap((depth - 1)))
		next := func() any {
			if (sub == nil) {
				return revSteps
			} else {
				return xaoRevAppend(
					xaoLiftArgSteps(op, revPrefix, xaoExprsOfNids(tailA, rawtbl, nil), sub, nil),
					revSteps,
				)
			}
		}()
		bexpr := xaoNdExpr(alGet(rawtbl, bi))
		return xaoExpandCongArgs(op, tailA, tailB, alCons(bexpr, revPrefix), adj, rawtbl, depth, next)
	}
}

// Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion).
func xaoExpandOneEdge(fwdP any, edge any, adj any, rawtbl any, depth any) any {
	kind := alAt(edge, 2)
	u := alAt(edge, 0)
	v := alAt(edge, 1)
	if (alEq(kind, alSym("rule")) || alEq(kind, alSym("const-fold"))) {
		src := func() any { if alTruthy(fwdP) { return u }; return v }()
		dst := func() any { if alTruthy(fwdP) { return v }; return u }()
		rname := alAt(edge, 3)
		dir := func() any { if alTruthy(fwdP) { return alAt(edge, 4) }; return xaoFlipDir(alAt(edge, 4)) }()
		tu := xaoNdExpr(alGet(rawtbl, src))
		tv := xaoNdExpr(alGet(rawtbl, dst))
		if alEqual(tu, tv) {
			return nil
		} else {
			return []any{[]any{tu, tv, rname, dir}}
		}
	} else {
		n1 := func() any { if alTruthy(fwdP) { return u }; return v }()
		n2 := func() any { if alTruthy(fwdP) { return v }; return u }()
		e1 := xaoNdEnode(alGet(rawtbl, n1))
		e2 := xaoNdEnode(alGet(rawtbl, n2))
		if (alEq(alHead(e1), alSym("app")) && alEq(alHead(e2), alSym("app"))) {
			return xaoExpandCongArgs(nth(1, e1), nth(2, e1), nth(2, e2), nil, adj, rawtbl, depth, nil)
		} else {
			return nil
		}
	}
}

// Flatten proof edges in order without re-copying the accumulated prefix on each edge.
func xaoExpandPath(path any, adj any, rawtbl any, depth any, revSteps any) any {
	if (path == nil) {
		return reverse(revSteps)
	} else {
		rec := alHead(path)
		sub := xaoExpandOneEdge(alHead(rec), alTail(rec), adj, rawtbl, depth)
		return xaoExpandPath(alTail(path), adj, rawtbl, depth, xaoRevAppend(sub, revSteps))
	}
}

// Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap.
func xaoExplainNodes(u any, v any, adj any, rawtbl any, depth any) any {
	if ((u == v) || (depth <= 0)) {
		return nil
	} else {
		tu := xaoNdExpr(alGet(rawtbl, u))
		tv := xaoNdExpr(alGet(rawtbl, v))
		if alEqual(tu, tv) {
			return nil
		} else {
			path := xaoBfsPath(u, v, adj)
			return xaoExpandPath(path, adj, rawtbl, depth, nil)
		}
	}
}

// Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning.
// local
func xaoIndexStepTails(steps any, idx int64, acc any) any {
	if (steps == nil) {
		return acc
	} else {
		st := alHead(steps)
		return xaoIndexStepTails(
			alTail(steps),
			alWrap((idx + 1)),
			alPut(acc, nth(1, st), alCons(idx, alTail(steps))),
		)
	}
}

// Single-pass O(K) loop excision jumping directly past the last step that returns to `src`.
// local
func xaoPruneStepsIndexed(steps any, idx int64, lastTail any, acc any) any {
	if (steps == nil) {
		return reverse(acc)
	} else {
		st := alHead(steps)
		hit := alMapGetOr(lastTail, nth(0, st), nil)
		if ((!(hit == nil)) && (alHead(hit) >= idx)) {
			return xaoPruneStepsIndexed(alTail(hit), alWrap((alHead(hit) + 1)), lastTail, acc)
		} else {
			return xaoPruneStepsIndexed(alTail(steps), alWrap((idx + 1)), lastTail, alCons(st, acc))
		}
	}
}

// Excise redundant rewrite loops from a generated proof step chain in O(K) time.
func xaoPruneSteps(steps any, acc any) any {
	if (steps == nil) {
		return reverse(acc)
	} else {
		return xaoPruneStepsIndexed(steps, 0, xaoIndexStepTails(steps, 0, map[any]any{}), acc)
	}
}

// Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes.
func xaoExplain(src any, dst any, eg any) any {
	adj := xaoBuildAdjLoop(xaoEgPedges(eg), map[any]any{})
	rawsteps := xaoExplainNodes(src, dst, adj, xaoEgRaw(eg), 64)
	return xaoPruneSteps(rawsteps, nil)
}

