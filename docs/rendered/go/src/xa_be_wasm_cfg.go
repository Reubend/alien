// [Alien pure view (go) | 214 fns, 0 structs | 5 effectful]
// effects: sys-exec=2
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

// Append unique elements of `xs` onto `acc` (preserving order of first appearance).
// local
func xaBeWasmScfgUniq(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (!(alGet(seen, alHead(xs)) == nil)) {
		return xaBeWasmScfgUniq(alTail(xs), seen, acc)
	} else {
		return xaBeWasmScfgUniq(alTail(xs), alPut(seen, alHead(xs), true), alCons(alHead(xs), acc))
	}
}

// Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`.
// local
func xaBeWasmScfgSuccs(blks any, i any, nb any, bidx any, m any) any {
	if (i >= nb) {
		return m
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		s0 := func() any { if (tm == nil) { return nil }; return xaBeWasmNamesToIdx(xaBeWasmTermSuccs(tm), bidx, nil) }()
		return xaBeWasmScfgSuccs(
			blks,
			alWrap((i + 1)),
			nb,
			bidx,
			alPut(m, i, xaBeWasmScfgUniq(s0, map[any]any{}, nil)),
		)
	}
}

// Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`.
// local
func xaBeWasmScfgDfsKids(u any, kids any, vis any, onStk any, pushRev any, back any) any {
	if (kids == nil) {
		return alCons(pushRev, back)
	} else {
		v := alHead(kids)
		if (!(alGet(onStk, v) == nil)) {
			return xaBeWasmScfgDfsKids(u, alTail(kids), vis, onStk, pushRev, alCons(alCons(u, v), back))
		} else if (alGet(vis, v) == nil) {
			return xaBeWasmScfgDfsKids(
				u,
				alTail(kids),
				vis,
				onStk,
				alCons(alCons(alSym("enter"), v), pushRev),
				back,
			)
		} else {
			return xaBeWasmScfgDfsKids(u, alTail(kids), vis, onStk, pushRev, back)
		}
	}
}

// Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`).
// local
func xaBeWasmScfgPushRev(xs any, ys any) any {
	if (xs == nil) {
		return ys
	} else {
		return xaBeWasmScfgPushRev(alTail(xs), alCons(alHead(xs), ys))
	}
}

// Iterative DFS from block 0 producing `(list rpo vis back-edges)`.
// local
func xaBeWasmScfgDfs(stk any, succs any, vis any, onStk any, rpo any, back any) any {
	if (stk == nil) {
		return []any{rpo, vis, back}
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		u := alTail(top)
		if alEq(tag, alSym("exit")) {
			return xaBeWasmScfgDfs(rem, succs, vis, alPut(onStk, u, nil), alCons(u, rpo), back)
		} else if (!(alGet(vis, u) == nil)) {
			return xaBeWasmScfgDfs(rem, succs, vis, onStk, rpo, back)
		} else {
			vis1 := alPut(vis, u, true)
			on1 := alPut(onStk, u, true)
			kr := xaBeWasmScfgDfsKids(u, alGet(succs, u), vis1, on1, nil, back)
			stk1 := xaBeWasmScfgPushRev(reverse(alHead(kr)), alCons(alCons(alSym("exit"), u), rem))
			return xaBeWasmScfgDfs(stk1, succs, vis1, on1, rpo, alTail(kr))
		}
	}
}

// Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map.
// local
func xaBeWasmScfgRpoPos(rpo any, i any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		return xaBeWasmScfgRpoPos(alTail(rpo), alWrap((i + 1)), alPut(m, alHead(rpo), i))
	}
}

// Remap a single successor list from original block indices to RPO indices.
// local
func xaBeWasmScfgMapIdxs(xs any, rpos any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ri := alGet(rpos, alHead(xs))
		return xaBeWasmScfgMapIdxs(
			alTail(xs),
			rpos,
			func() any { if (ri == nil) { return acc }; return alCons(ri, acc) }(),
		)
	}
}

// Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`.
// local
func xaBeWasmScfgAddPreds(u any, vs any, rpreds any) any {
	if (vs == nil) {
		return rpreds
	} else {
		v := alHead(vs)
		cur := alGet(rpreds, v)
		return xaBeWasmScfgAddPreds(
			u,
			alTail(vs),
			alPut(rpreds, v, alCons(u, func() any { if (cur == nil) { return nil }; return cur }())),
		)
	}
}

// Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`.
// local
func xaBeWasmScfgRgraph(rpo any, ri any, rpos any, succs any, rsuccs any, rpreds any) any {
	if (rpo == nil) {
		return alCons(rsuccs, rpreds)
	} else {
		vs := xaBeWasmScfgMapIdxs(alGet(succs, alHead(rpo)), rpos, nil)
		return xaBeWasmScfgRgraph(
			alTail(rpo),
			alWrap((ri + 1)),
			rpos,
			succs,
			alPut(rsuccs, ri, vs),
			xaBeWasmScfgAddPreds(ri, vs, rpreds),
		)
	}
}

// Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet.
// local
func xaBeWasmScfgDomInter(a any, b any, idom any) any {
	if (a == b) {
		return a
	} else if (a > b) {
		return xaBeWasmScfgDomInter(alGet(idom, a), b, idom)
	} else {
		return xaBeWasmScfgDomInter(a, alGet(idom, b), idom)
	}
}

// Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`.
// local
func xaBeWasmScfgIdomNode(ps any, idom any, cur any) any {
	if (ps == nil) {
		return cur
	} else {
		p := alHead(ps)
		if (alGet(idom, p) == nil) {
			return xaBeWasmScfgIdomNode(alTail(ps), idom, cur)
		} else if (cur == nil) {
			return xaBeWasmScfgIdomNode(alTail(ps), idom, p)
		} else {
			return xaBeWasmScfgIdomNode(alTail(ps), idom, xaBeWasmScfgDomInter(p, cur, idom))
		}
	}
}

// One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`.
// local
func xaBeWasmScfgIdomSweep(i any, nr any, rpreds any, idom any, changed any) any {
	if (i >= nr) {
		return alCons(idom, changed)
	} else {
		ni := xaBeWasmScfgIdomNode(alGet(rpreds, i), idom, nil)
		old := alGet(idom, i)
		ch := ((!(ni == nil)) && (!(alEqual(ni, old))))
		return xaBeWasmScfgIdomSweep(
			alWrap((i + 1)),
			nr,
			rpreds,
			func() any { if alTruthy(ch) { return alPut(idom, i, ni) }; return idom }(),
			alOr(changed, func() any { return ch }),
		)
	}
}

// Iterate dominator sweeps until fixed point.
// local
func xaBeWasmScfgIdomFix(nr any, rpreds any, idom any) any {
	r := xaBeWasmScfgIdomSweep(1, nr, rpreds, idom, nil)
	if alTruthy(alTail(r)) {
		return xaBeWasmScfgIdomFix(nr, rpreds, alHead(r))
	} else {
		return alHead(r)
	}
}

// True when RPO node `a` dominates RPO node `b` in dominator tree `idom`.
// local
func xaBeWasmScfgDomP(a any, b any, idom any) any {
	if (a == b) {
		return true
	} else if ((b < a) || (b == 0)) {
		return nil
	} else {
		return xaBeWasmScfgDomP(a, alGet(idom, b), idom)
	}
}

// Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`.
// local
func xaBeWasmScfgRedP(back any, rpos any, idom any) any {
	if (back == nil) {
		return true
	} else if alTruthy(xaBeWasmScfgDomP(alGet(rpos, alTail(alHead(back))), alGet(rpos, alHead(alHead(back))), idom)) {
		return xaBeWasmScfgRedP(alTail(back), rpos, idom)
	} else {
		return nil
	}
}

// Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`).
// local
func xaBeWasmScfgSplitU(u any, vs any, idom any, dacc any, indeg any, nbacks any) any {
	if (vs == nil) {
		return []any{reverse(dacc), indeg, nbacks}
	} else {
		v := alHead(vs)
		if alTruthy(xaBeWasmScfgDomP(v, u, idom)) {
			return xaBeWasmScfgSplitU(u, alTail(vs), idom, dacc, indeg, alCons(alCons(u, v), nbacks))
		} else {
			c := alGet(indeg, v)
			return xaBeWasmScfgSplitU(
				u,
				alTail(vs),
				idom,
				alCons(v, dacc),
				alPut(indeg, v, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
				nbacks,
			)
		}
	}
}

// Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`.
// local
func xaBeWasmScfgSplitEdges(i any, nr any, rsuccs any, idom any, dsuccs any, indeg any, nbacks any) any {
	if (i >= nr) {
		return []any{dsuccs, indeg, nbacks}
	} else {
		r := xaBeWasmScfgSplitU(i, alGet(rsuccs, i), idom, nil, indeg, nbacks)
		return xaBeWasmScfgSplitEdges(
			alWrap((i + 1)),
			nr,
			rsuccs,
			idom,
			alPut(dsuccs, i, nth(0, r)),
			nth(1, r),
			nth(2, r),
		)
	}
}

// Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`.
// local
func xaBeWasmScfgLoopBfs(wl any, rpreds any, body any) any {
	if (wl == nil) {
		return body
	} else {
		ps := alGet(rpreds, alHead(wl))
		return xaBeWasmScfgLoopBfsPs(ps, alTail(wl), rpreds, body)
	}
}

// Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set.
// local
func xaBeWasmScfgLoopBfsPs(ps any, wl any, rpreds any, body any) any {
	if (ps == nil) {
		return xaBeWasmScfgLoopBfs(wl, rpreds, body)
	} else {
		p := alHead(ps)
		if (alGet(body, p) == nil) {
			return xaBeWasmScfgLoopBfsPs(alTail(ps), alCons(p, wl), rpreds, alPut(body, p, true))
		} else {
			return xaBeWasmScfgLoopBfsPs(alTail(ps), wl, rpreds, body)
		}
	}
}

// Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`.
// local
func xaBeWasmScfgBuildLoops(nbacks any, rpreds any, loops any) any {
	if (nbacks == nil) {
		return loops
	} else {
		u := alHead(alHead(nbacks))
		h := alTail(alHead(nbacks))
		cur := func() any {
			b := alGet(loops, h)
			if (b == nil) {
				return alPut(map[any]any{}, h, true)
			} else {
				return b
			}
		}()
		b1 := func() any { if (alGet(cur, u) == nil) { return xaBeWasmScfgLoopBfs([]any{u}, rpreds, alPut(cur, u, true)) }; return cur }()
		return xaBeWasmScfgBuildLoops(alTail(nbacks), rpreds, alPut(loops, h, b1))
	}
}

// Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level).
// local
func xaBeWasmScfgParentOf(x any, hs any, loops any, best any, bestSz any) any {
	if (hs == nil) {
		return best
	} else {
		h := alHead(hs)
		b := alGet(loops, h)
		sz := alLen(b)
		if ((!(h == x)) && (!(alGet(b, x) == nil)) && (sz < bestSz)) {
			return xaBeWasmScfgParentOf(x, alTail(hs), loops, h, sz)
		} else {
			return xaBeWasmScfgParentOf(x, alTail(hs), loops, best, bestSz)
		}
	}
}

// Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header).
// local
func xaBeWasmScfgParents(i any, nr any, hs any, loops any, m any) any {
	if (i >= nr) {
		return m
	} else {
		return xaBeWasmScfgParents(
			alWrap((i + 1)),
			nr,
			hs,
			loops,
			alPut(m, i, xaBeWasmScfgParentOf(i, hs, loops, -1, 1000000000)),
		)
	}
}

// Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index.
// local
func xaBeWasmScfgPickBest(rq any, cold any, dsuccs any, best any) any {
	if (rq == nil) {
		return best
	} else {
		x := alHead(rq)
		xc := ((!(alGet(cold, x) == nil)) && (alGet(dsuccs, x) == nil))
		bc := func() any { if (best == nil) { return true }; return ((!(alGet(cold, best) == nil)) && (alGet(dsuccs, best) == nil)) }()
		better := alOr(
			(best == nil),
			func() any {
				return alOr(
					alAnd((!alTruthy(xc)), func() any { return bc }),
					func() any {
						return (alEq(xc, bc) && (x < best))
					},
				)
			},
		)
		return xaBeWasmScfgPickBest(
			alTail(rq),
			cold,
			dsuccs,
			func() any { if alTruthy(better) { return x }; return best }(),
		)
	}
}

// Remove element `target` from list `xs`.
// local
func xaBeWasmScfgDel(xs any, target any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alHead(xs) == target) {
		return xaBeWasmScfgPushRev(acc, alTail(xs))
	} else {
		return xaBeWasmScfgDel(alTail(xs), target, alCons(alHead(xs), acc))
	}
}

// Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue.
// local
func xaBeWasmScfgRelease(vs any, indeg any, ready any, parents any) any {
	if (vs == nil) {
		return alCons(indeg, ready)
	} else {
		v := alHead(vs)
		d := alWrap((alGet(indeg, v) - 1))
		ind1 := alPut(indeg, v, d)
		if (d == 0) {
			sc := alGet(parents, v)
			rq := alGet(ready, sc)
			return xaBeWasmScfgRelease(
				alTail(vs),
				ind1,
				alPut(ready, sc, alCons(v, func() any { if (rq == nil) { return nil }; return rq }())),
				parents,
			)
		} else {
			return xaBeWasmScfgRelease(alTail(vs), ind1, ready, parents)
		}
	}
}

// Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`.
// local
func xaBeWasmScfgKahn(active any, ready any, indeg any, dsuccs any, loops any, parents any, cold any, pos any, emitted any, lstart any, lend any) any {
	if (active == nil) {
		return []any{reverse(emitted), lstart, lend}
	} else {
		sc := alHead(active)
		rq := alGet(ready, sc)
		if (rq == nil) {
			return xaBeWasmScfgKahn(
				alTail(active),
				ready,
				indeg,
				dsuccs,
				loops,
				parents,
				cold,
				pos,
				emitted,
				lstart,
				func() any { if (sc >= 0) { return alPut(lend, sc, alWrap((pos - 1))) }; return lend }(),
			)
		} else {
			u := xaBeWasmScfgPickBest(rq, cold, dsuccs, nil)
			rdy0 := alPut(ready, sc, xaBeWasmScfgDel(rq, u, nil))
			rel := xaBeWasmScfgRelease(alGet(dsuccs, u), indeg, rdy0, parents)
			isHdr := (!(alGet(loops, u) == nil))
			return xaBeWasmScfgKahn(
				func() any { if alTruthy(isHdr) { return alCons(u, active) }; return active }(),
				alTail(rel),
				alHead(rel),
				dsuccs,
				loops,
				parents,
				cold,
				alWrap((pos + 1)),
				alCons(u, emitted),
				func() any { if alTruthy(isHdr) { return alPut(lstart, u, pos) }; return lstart }(),
				lend,
			)
		}
	}
}

// Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`.
// local
func xaBeWasmScfgColdMap(rpo any, ri any, blks any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		b := xaAirVBlkAt(blks, alHead(rpo))
		return xaBeWasmScfgColdMap(
			alTail(rpo),
			alWrap((ri + 1)),
			blks,
			func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")) { return alPut(m, ri, true) }; return m }(),
		)
	}
}

// Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`.
// local
func xaBeWasmScfgReorderBlks(ord any, rpoVec any, blks any, acc any) any {
	if (ord == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeWasmScfgReorderBlks(
			alTail(ord),
			rpoVec,
			blks,
			alCons(xaAirVBlkAt(blks, alVecRef(rpoVec, alHead(ord))), acc),
		)
	}
}

// Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`.
// local
func xaBeWasmScfgRemapLoops(hs any, lstart any, lend any, m any) any {
	if (hs == nil) {
		return m
	} else {
		h := alHead(hs)
		s := alGet(lstart, h)
		e := alGet(lend, h)
		return xaBeWasmScfgRemapLoops(
			alTail(hs),
			lstart,
			lend,
			func() any { if ((s == nil) || (e == nil)) { return m }; return alPut(m, s, e) }(),
		)
	}
}

// Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`.
// local
func xaBeWasmScfgCertVs(u any, vs any, lend any) any {
	if (vs == nil) {
		return true
	} else if (alHead(vs) > u) {
		return xaBeWasmScfgCertVs(u, alTail(vs), lend)
	} else if alTruthy(func() any {
		e := alGet(lend, alHead(vs))
		return ((!(e == nil)) && (u <= e))
	}()) {
		return xaBeWasmScfgCertVs(u, alTail(vs), lend)
	} else {
		return nil
	}
}

// Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant.
// local
func xaBeWasmScfgCertEdges(i any, nr any, succs1 any, lend any) any {
	if (i >= nr) {
		return true
	} else if alTruthy(xaBeWasmScfgCertVs(i, alGet(succs1, i), lend)) {
		return xaBeWasmScfgCertEdges(alWrap((i + 1)), nr, succs1, lend)
	} else {
		return nil
	}
}

// Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`).
// local
func xaBeWasmScfgCertPair(h1 any, e1 any, hs any, lend any) any {
	if (hs == nil) {
		return true
	} else {
		h2 := alHead(hs)
		e2 := alGet(lend, h2)
		ok := func() any {
			if (h1 == h2) {
				return true
			} else if (h1 < h2) {
				return ((e1 < h2) || (e2 <= e1))
			} else {
				return ((e2 < h1) || (e1 <= e2))
			}
		}()
		if alTruthy(ok) {
			return xaBeWasmScfgCertPair(h1, e1, alTail(hs), lend)
		} else {
			return nil
		}
	}
}

// Certify all loop intervals in `hs` are properly nested.
// local
func xaBeWasmScfgCertLoops(hs any, allHs any, lend any) any {
	if (hs == nil) {
		return true
	} else if alTruthy(xaBeWasmScfgCertPair(alHead(hs), alGet(lend, alHead(hs)), allHs, lend)) {
		return xaBeWasmScfgCertLoops(alTail(hs), allHs, lend)
	} else {
		return nil
	}
}

// Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins.
// local
func xaBeWasmScfgMarkVs(vs any, minJ any, skipJ any, m any) any {
	if (vs == nil) {
		return m
	} else {
		v := alHead(vs)
		return xaBeWasmScfgMarkVs(
			alTail(vs),
			minJ,
			skipJ,
			func() any { if ((v >= minJ) && (!(alEqual(v, skipJ)))) { return alPut(m, v, true) }; return m }(),
		)
	}
}

// Collect all forward label targets across blocks `i..nr-1` of `blks1`.
// local
func xaBeWasmScfgNeedLbls(blks1 any, succs1 any, inlif any, i any, nr any, m any) any {
	if (i >= nr) {
		return m
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks1, i))
		minJ := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "switch")) { return alWrap((i + 1)) }; return alWrap((i + 2)) }()
		il := alGet(inlif, i)
		is2 := ((!(il == nil)) && pairp(alTail(alTail(alTail(alTail(il))))))
		m1 := func() any {
			if alTruthy(is2) {
				return m
			} else {
				return xaBeWasmScfgMarkVs(
					alGet(succs1, i),
					minJ,
					func() any { if (il == nil) { return nil }; return nth(1, il) }(),
					m,
				)
			}
		}()
		return xaBeWasmScfgNeedLbls(
			blks1,
			succs1,
			inlif,
			func() any { if alTruthy(is2) { return alWrap((i + 3)) }; return alWrap((i + 1)) }(),
			nr,
			m1,
		)
	}
}

// Build a set of block indices that are the closing end of any loop in `lend`.
// local
func xaBeWasmScfgEndSet(hs any, lend any, m any) any {
	if (hs == nil) {
		return m
	} else {
		return xaBeWasmScfgEndSet(alTail(hs), lend, alPut(m, alGet(lend, alHead(hs)), true))
	}
}

// True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`.
// local
func xaBeWasmScfgInlifTmOkP(tm any, bidx1 any, mid any, join any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if (alEqual(op, "trap") || alEqual(op, "ret") || alEqual(op, "unreachable")) {
			return true
		} else if alEqual(op, "jump") {
			return (alGet(bidx1, xaAirVOpArg1(alHead(args))) == join)
		} else if alEqual(op, "br") {
			bt := nth(1, args)
			bf := nth(2, args)
			ti := alGet(bidx1, xaAirVOpArg1(bt))
			fi := alGet(bidx1, xaAirVOpArg1(bf))
			return (((ti == join) && (!(fi == join)) && (!(fi == mid)) && (xaAirVOpArg2(bf) == nil)) ||
				((fi == join) && (!(ti == join)) && (!(ti == mid)) && (xaAirVOpArg2(bt) == nil)))
		} else {
			return nil
		}
	}
}

// Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission.
// local
func xaBeWasmScfgInlifScan(blks1 any, bidx1 any, preds1 any, lend any, ends any, i any, nr any, inlif any, skip any) any {
	if (alWrap((i + 2)) >= nr) {
		return alCons(inlif, skip)
	} else if (!(alGet(skip, i) == nil)) {
		return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, alWrap((i + 1)), nr, inlif, skip)
	} else {
		bi := i
		mid := alWrap((i + 1))
		join := alWrap((i + 2))
		tm := xaAirBlkTerm(xaAirVBlkAt(blks1, bi))
		ok0 := alAnd(
			(!(tm == nil)),
			func() any {
				return alAnd(
					alEqual(alStr(xaAirTermOp(tm)), "br"),
					func() any {
						return alAnd(
							alEqual(alGet(preds1, mid), []any{bi}),
							func() any {
								return alAnd(
									(xaAirBlkParams(xaAirVBlkAt(blks1, mid)) == nil),
									func() any {
										return alAnd(
											(alGet(lend, mid) == nil),
											func() any {
												return alAnd(
													(alGet(lend, join) == nil),
													func() any {
														return alAnd(
															(alGet(ends, bi) == nil),
															func() any {
																return alAnd(
																	(alGet(ends, mid) == nil),
																	func() any {
																		return xaBeWasmScfgInlifTmOkP(xaAirBlkTerm(xaAirVBlkAt(blks1, mid)), bidx1, mid, join)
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
		if (!alTruthy(ok0)) {
			il2 := xaBeWasmScfgInlif2Try(blks1, bidx1, preds1, lend, ends, bi, nr)
			if (!(il2 == nil)) {
				return xaBeWasmScfgInlifScan(
					blks1,
					bidx1,
					preds1,
					lend,
					ends,
					alWrap((i + 3)),
					nr,
					alPut(inlif, bi, il2),
					alPut(alPut(skip, alWrap((bi + 1)), true), alWrap((bi + 2)), true),
				)
			} else {
				return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, alWrap((i + 1)), nr, inlif, skip)
			}
		} else {
			args := xaAirTermArgs(tm)
			bt := nth(1, args)
			bf := nth(2, args)
			ti := alGet(bidx1, xaAirVOpArg1(bt))
			fi := alGet(bidx1, xaAirVOpArg1(bf))
			case1 := ((ti == join) && (fi == mid) && (xaAirVOpArg2(bf) == nil))
			case2 := ((fi == join) && (ti == mid) && (xaAirVOpArg2(bt) == nil))
			if (alTruthy(case1) || alTruthy(case2)) {
				ej := func() any { if alTruthy(case1) { return bt }; return bf }()
				invP := case1
				return xaBeWasmScfgInlifScan(
					blks1,
					bidx1,
					preds1,
					lend,
					ends,
					alWrap((i + 2)),
					nr,
					alPut(inlif, bi, []any{mid, join, ej, invP}),
					alPut(skip, mid, true),
				)
			} else {
				return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, alWrap((i + 1)), nr, inlif, skip)
			}
		}
	}
}

// Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`.
// local
func xaBeWasmScfgInlifPlan(blks1 any, bidx1 any, succs1 any, lend any, nr any) any {
	preds1 := xaBeWasmScfgPredsFromSuccs(0, nr, succs1, map[any]any{})
	ends := xaBeWasmScfgEndSet(mapKeys(lend), lend, map[any]any{})
	return xaBeWasmScfgInlifScan(blks1, bidx1, preds1, lend, ends, 0, nr, map[any]any{}, map[any]any{})
}

// Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`.
// local
func xaBeWasmScfgPredsFromSuccs(i any, nr any, succs any, preds any) any {
	if (i >= nr) {
		return preds
	} else {
		return xaBeWasmScfgPredsFromSuccs(
			alWrap((i + 1)),
			nr,
			succs,
			xaBeWasmScfgAddPreds(i, alGet(succs, i), preds),
		)
	}
}

// Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`.
// local
func xaBeWasmScfgEmitMidTerm(tm any, mid any, join any, fx_2 any, mc any, acc any) any {
	op := alStr(xaAirTermOp(tm))
	args := xaAirTermArgs(tm)
	if alEqual(op, "jump") {
		return xaBeWasmEdgeCopy(alHead(args), join, fx_2, mc, acc)
	} else if alEqual(op, "br") {
		c0 := nth(0, args)
		bt := nth(1, args)
		bf := nth(2, args)
		ti := xaBeWasmEdgeIdx(bt, fx_2)
		other := func() any { if (ti == join) { return bf }; return bt }()
		jedge := func() any { if (ti == join) { return bt }; return bf }()
		r0 := xaBeWasmPushBrCond(c0, (ti == join), fx_2, mc, acc)
		a1 := xaBeWasmBrif(other, mid, 1, fx_2, alHead(r0))
		return xaBeWasmEdgeCopy(jedge, join, fx_2, alTail(r0), a1)
	} else {
		return xaBeWasmLowerTerm(tm, mid, fx_2, mc, acc)
	}
}

// Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`).
func xaBeWasmScfgEmitInlif(blks any, bi any, il any, fx_2 any, mc any, acc any) any {
	if pairp(alTail(alTail(alTail(alTail(il))))) {
		return xaBeWasmScfgEmitInlif2(blks, bi, il, fx_2, mc, acc)
	} else {
		mid := nth(0, il)
		join := nth(1, il)
		ej := nth(2, il)
		invP := nth(3, il)
		b0 := xaAirVBlkAt(blks, bi)
		i0 := xaAirBlkInsts(b0)
		r0 := xaBeWasmEmitInsts(i0, 0, xaAirVNinsts(i0), bi, fx_2, mc, acc)
		bm := xaAirVBlkAt(blks, mid)
		c0 := nth(0, xaAirTermArgs(xaAirBlkTerm(b0)))
		sel := xaBeWasmScfgTrySelect(bm, join, ej, c0, invP, fx_2, alTail(r0), alHead(r0))
		if (!(sel == nil)) {
			return sel
		} else {
			r1 := xaBeWasmEdgeCopy(ej, join, fx_2, alTail(r0), alHead(r0))
			r2 := xaBeWasmPushBrCond(c0, invP, fx_2, alTail(r1), alHead(r1))
			im := xaAirBlkInsts(bm)
			r3 := xaBeWasmEmitInsts(
				im,
				0,
				xaAirVNinsts(im),
				mid,
				alPut(fx_2, "cur-bi", mid),
				alTail(r2),
				xaObjWasmIf(64, alHead(r2)),
			)
			r4 := xaBeWasmScfgEmitMidTerm(
				xaAirBlkTerm(bm),
				mid,
				join,
				alPut(fx_2, "cur-bi", mid),
				alTail(r3),
				alHead(r3),
			)
			return alCons(xaObjWasmEnd(alHead(r4)), alTail(r4))
		}
	}
}

// Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope.
// local
func xaBeWasmScfgOwner(t0 any, hs any, lend any, best any) any {
	if (hs == nil) {
		return best
	} else {
		h := alHead(hs)
		e := alGet(lend, h)
		return xaBeWasmScfgOwner(
			t0,
			alTail(hs),
			lend,
			func() any { if ((h < t0) && (t0 <= e) && (h > best)) { return h }; return best }(),
		)
	}
}

// Insert integer `x` into descending-sorted list `xs`.
// local
func xaBeWasmScfgInsDesc(x any, xs any, acc any) any {
	if (xs == nil) {
		return xaBeWasmScfgPushRev(acc, []any{x})
	} else if (x > alHead(xs)) {
		return xaBeWasmScfgPushRev(acc, alCons(x, xs))
	} else {
		return xaBeWasmScfgInsDesc(x, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost).
// local
func xaBeWasmScfgScopeTgts(ts any, hs any, lend any, m any) any {
	if (ts == nil) {
		return m
	} else {
		t0 := alHead(ts)
		ow := xaBeWasmScfgOwner(t0, hs, lend, -1)
		cur := func() any {
			c := alGet(m, ow)
			if (c == nil) {
				return nil
			} else {
				return c
			}
		}()
		return xaBeWasmScfgScopeTgts(alTail(ts), hs, lend, alPut(m, ow, xaBeWasmScfgInsDesc(t0, cur, nil)))
	}
}

// Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`.
// local
func xaBeWasmScfgInLoopRange(i any, e any, blks1 any, m any) any {
	if (i > e) {
		return m
	} else {
		b := xaAirVBlkAt(blks1, i)
		return xaBeWasmScfgInLoopRange(
			alWrap((i + 1)),
			e,
			blks1,
			func() any { if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")) { return m }; return alPut(m, i, true) }(),
		)
	}
}

// Build set of non-cold loop blocks across all loop headers `hs`.
// local
func xaBeWasmScfgInLoops(hs any, lend any, blks1 any, m any) any {
	if (hs == nil) {
		return m
	} else {
		return xaBeWasmScfgInLoops(
			alTail(hs),
			lend,
			blks1,
			xaBeWasmScfgInLoopRange(alHead(hs), alGet(lend, alHead(hs)), blks1, m),
		)
	}
}

// Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`.
func xaBeWasmScfgPlan(blks any, nb any, hasHnd any) any {
	if (alTruthy(hasHnd) || (nb <= 0)) {
		return nil
	} else {
		bidx0 := xaBeWasmBidxLoop(blks, 0, nb, map[any]any{})
		succs0 := xaBeWasmScfgSuccs(blks, 0, nb, bidx0, map[any]any{})
		dr := xaBeWasmScfgDfs(
			[]any{alCons(alSym("enter"), 0)},
			succs0,
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		rpo := nth(0, dr)
		nr := xaListLen(rpo)
		rpos := xaBeWasmScfgRpoPos(rpo, 0, map[any]any{})
		rg := xaBeWasmScfgRgraph(rpo, 0, rpos, succs0, map[any]any{}, map[any]any{})
		idom := xaBeWasmScfgIdomFix(nr, alTail(rg), alPut(map[any]any{}, 0, 0))
		if (!(alTruthy(xaBeWasmScfgRedP(nth(2, dr), rpos, idom)))) {
			return nil
		} else {
			sp := xaBeWasmScfgSplitEdges(0, nr, alHead(rg), idom, map[any]any{}, map[any]any{}, nil)
			loops := xaBeWasmScfgBuildLoops(nth(2, sp), alTail(rg), map[any]any{})
			hs := mapKeys(loops)
			parents := xaBeWasmScfgParents(0, nr, hs, loops, map[any]any{})
			cold := xaBeWasmScfgColdMap(rpo, 0, blks, map[any]any{})
			kr := xaBeWasmScfgKahn(
				[]any{-1},
				alPut(map[any]any{}, -1, []any{0}),
				nth(1, sp),
				nth(0, sp),
				loops,
				parents,
				cold,
				0,
				nil,
				map[any]any{},
				map[any]any{},
			)
			ord := nth(0, kr)
			if (!((xaListLen(ord) == nr) && pairp(ord) && (alHead(ord) == 0))) {
				return nil
			} else {
				blks1 := xaBeWasmScfgReorderBlks(ord, xaAirListToVec(rpo), blks, nil)
				lend := xaBeWasmScfgRemapLoops(hs, nth(1, kr), nth(2, kr), map[any]any{})
				bidx1 := xaBeWasmBidxLoop(blks1, 0, nr, map[any]any{})
				succs1 := xaBeWasmScfgSuccs(blks1, 0, nr, bidx1, map[any]any{})
				lhs := mapKeys(lend)
				if (alTruthy(xaBeWasmScfgCertEdges(0, nr, succs1, lend)) &&
					alTruthy(xaBeWasmScfgCertLoops(lhs, lhs, lend))) {
					ilp := xaBeWasmScfgInlifPlan(blks1, bidx1, succs1, lend, nr)
					nlbl := xaBeWasmScfgNeedLbls(blks1, succs1, alHead(ilp), 0, nr, map[any]any{})
					stgts := xaBeWasmScfgScopeTgts(mapKeys(nlbl), lhs, lend, map[any]any{})
					ilb := xaBeWasmScfgInLoops(lhs, lend, blks1, map[any]any{})
					return []any{blks1, lend, nlbl, stgts, ilb, alHead(ilp), alTail(ilp)}
				} else {
					return nil
				}
			}
		}
	}
}

// Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`.
func xaBeWasmScfgDepth(kind any, target any, d any, lstack any) any {
	if (lstack == nil) {
		panic(alCat("xa-be-wasm: missing structured label ", alStr(target)))
	} else if (alEq(alHead(alHead(lstack)), kind) && (alTail(alHead(lstack)) == target)) {
		return d
	} else {
		return xaBeWasmScfgDepth(kind, target, alWrap((d + 1)), alTail(lstack))
	}
}

// Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`.
func xaBeWasmScfgOpenBlks(ts any, lstack any, acc any) any {
	if (ts == nil) {
		return alCons(lstack, acc)
	} else {
		return xaBeWasmScfgOpenBlks(
			alTail(ts),
			alCons(alCons(alSym("blk"), alHead(ts)), lstack),
			xaObjWasmBlock(64, acc),
		)
	}
}

// Close any loops on top of `lstack` whose `lend` equals `bi`.
func xaBeWasmScfgCloseLoops(bi any, lend any, lstack any, acc any) any {
	if (pairp(lstack) &&
		alEq(alHead(alHead(lstack)), alSym("loop")) &&
		(alGet(lend, alTail(alHead(lstack))) == bi)) {
		return xaBeWasmScfgCloseLoops(bi, lend, alTail(lstack), xaObjWasmEnd(acc))
	} else {
		return alCons(lstack, acc)
	}
}

// Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`.
// local
func xaBeWasmScfgEmitVlh(blks any, bi any, ve any, ls1 any, a1 any, fx_2 any, mc any) any {
	gr := xaBeWasmVlhEmitGuard(alTail(ve), fx_2, mc, a1)
	lsIf := alCons(alCons(alSym("if"), -1), ls1)
	lsLp := alCons(alCons(alSym("loop"), bi), lsIf)
	aIf := xaObjWasmLoop(64, xaObjWasmIf(64, alHead(gr)))
	fskip := xaBeWasmVlhMergeSkip(mapKeys(alHead(ve)), alHead(ve), alGet(fx_2, "mchk-skip"))
	fxF := alPut(alPut(fx_2, "mchk-skip", fskip), "lstack", lsLp)
	rf0 := xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, alPut(fxF, "cur-bi", bi), alTail(gr), aIf)
	rf1 := xaBeWasmEmitBlk(
		xaAirVBlkAt(blks, alWrap((bi + 1))),
		alWrap((bi + 1)),
		alPut(fxF, "cur-bi", alWrap((bi + 1))),
		alTail(rf0),
		alHead(rf0),
	)
	aEl := xaObjWasmLoop(64, xaObjWasmElse(xaObjWasmEnd(alHead(rf1))))
	fxS := alPut(fx_2, "lstack", lsLp)
	rs0 := xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, alPut(fxS, "cur-bi", bi), alTail(rf1), aEl)
	rs1 := xaBeWasmEmitBlk(
		xaAirVBlkAt(blks, alWrap((bi + 1))),
		alWrap((bi + 1)),
		alPut(fxS, "cur-bi", alWrap((bi + 1))),
		alTail(rs0),
		alHead(rs0),
	)
	return alCons(xaObjWasmEnd(xaObjWasmEnd(alHead(rs1))), alTail(rs1))
}

// Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`.
// local
func xaBeWasmScfgEmitBlks(blks any, bi any, nb any, lend any, nlbl any, stgts any, inlif any, iskip any, lstack any, fx_2 any, mc any, acc any) any {
	if (bi >= nb) {
		if (lstack == nil) {
			return alCons(acc, mc)
		} else {
			panic("xa-be-wasm: unclosed structured CFG labels at end of function")
		}
	} else if (!(alGet(iskip, bi) == nil)) {
		return xaBeWasmScfgEmitBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			lend,
			nlbl,
			stgts,
			inlif,
			iskip,
			lstack,
			fx_2,
			mc,
			acc,
		)
	} else {
		closeB := (pairp(lstack) && alEq(alHead(alHead(lstack)), alSym("blk")) && (alTail(alHead(lstack)) == bi))
		_chk := func() any { if ((!(alGet(nlbl, bi) == nil)) && (!alTruthy(closeB))) { return func() any { panic("xa-be-wasm: misaligned structured block label") }() }; return true }()
		ls1 := func() any { if alTruthy(closeB) { return alTail(lstack) }; return lstack }()
		a1 := func() any { if alTruthy(closeB) { return xaObjWasmEnd(acc) }; return acc }()
		isLp := (!(alGet(lend, bi) == nil))
		sp := func() any { if alTruthy(isLp) { return alGet(fx_2, "mchk-span") }; return nil }()
		gh := func() any {
			if (alTruthy(isLp) && (!(sp == nil)) && (!(alTruthy(xaBeWasmO(mc, "compact"))))) {
				gm := alGet(sp, "ghoist")
				if (gm == nil) {
					return nil
				} else {
					return alGet(gm, bi)
				}
			} else {
				return nil
			}
		}()
		hlst := func() any {
			if (alTruthy(isLp) && (!(sp == nil))) {
				lh := alGet(sp, "lhoist")
				if (lh == nil) {
					return nil
				} else {
					return alGet(lh, bi)
				}
			} else {
				return nil
			}
		}()
		ve := func() any {
			if (alTruthy(isLp) &&
				(gh == nil) &&
				(hlst == nil) &&
				(!(alTruthy(xaBeWasmO(mc, "compact")))) &&
				(!(sp == nil)) &&
				(alGet(inlif, bi) == nil) &&
				(alGet(inlif, alWrap((bi + 1))) == nil) &&
				(alGet(nlbl, alWrap((bi + 1))) == nil)) {
				vlh := alGet(sp, "vlh")
				if (vlh == nil) {
					return nil
				} else {
					return alGet(vlh, bi)
				}
			} else {
				return nil
			}
		}()
		if (!(gh == nil)) {
			le := alGet(lend, bi)
			gr := xaBeWasmScfgEmitGuardedLoop(
				blks,
				bi,
				le,
				lend,
				nlbl,
				stgts,
				inlif,
				iskip,
				gh,
				ls1,
				fx_2,
				mc,
				a1,
			)
			return xaBeWasmScfgEmitBlks(
				blks,
				alWrap((le + 1)),
				nb,
				lend,
				nlbl,
				stgts,
				inlif,
				iskip,
				nth(0, gr),
				fx_2,
				nth(2, gr),
				nth(1, gr),
			)
		} else if (!(ve == nil)) {
			vr := xaBeWasmScfgEmitVlh(blks, bi, ve, ls1, a1, fx_2, mc)
			vcl := xaBeWasmScfgCloseLoops(alWrap((bi + 1)), lend, ls1, alHead(vr))
			return xaBeWasmScfgEmitBlks(
				blks,
				alWrap((bi + 2)),
				nb,
				lend,
				nlbl,
				stgts,
				inlif,
				iskip,
				alHead(vcl),
				fx_2,
				alTail(vr),
				alTail(vcl),
			)
		} else {
			hr := func() any { if (hlst == nil) { return alCons(a1, mc) }; return xaBeWasmLhoistEmitList(hlst, fx_2, mc, a1) }()
			ls2 := func() any { if alTruthy(isLp) { return alCons(alCons(alSym("loop"), bi), ls1) }; return ls1 }()
			a2 := func() any { if alTruthy(isLp) { return xaObjWasmLoop(64, alHead(hr)) }; return alHead(hr) }()
			opn := func() any { if alTruthy(isLp) { return xaBeWasmScfgOpenBlks(alGet(stgts, bi), ls2, a2) }; return alCons(ls2, a2) }()
			fx1 := alPut(alPut(fx_2, "lstack", alHead(opn)), "cur-bi", bi)
			il := alGet(inlif, bi)
			r := func() any { if (il == nil) { return xaBeWasmEmitBlk(xaAirVBlkAt(blks, bi), bi, fx1, alTail(hr), alTail(opn)) }; return xaBeWasmScfgEmitInlif(blks, bi, il, fx1, alTail(hr), alTail(opn)) }()
			cl := xaBeWasmScfgCloseLoops(bi, lend, alHead(opn), alHead(r))
			return xaBeWasmScfgEmitBlks(
				blks,
				alWrap((bi + 1)),
				nb,
				lend,
				nlbl,
				stgts,
				inlif,
				iskip,
				alHead(cl),
				fx_2,
				alTail(r),
				alTail(cl),
			)
		}
	}
}

// Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`).
func xaBeWasmScfgEmitBody(fn any, fx_2 any, mc any) any {
	scfg := alGet(fx_2, "scfg")
	blks := nth(0, scfg)
	lend := nth(1, scfg)
	nlbl := nth(2, scfg)
	stgts := nth(3, scfg)
	inlif := nth(5, scfg)
	iskip := nth(6, scfg)
	a0 := xaBeWasmInitSlotParams(
		fn,
		fx_2,
		xaBeWasmPro(fx_2, mc, xaBeWasmAllocPro(xaAirFnName(fn), mc, nil)),
	)
	a0b := func() any { if alTruthy(alGet(fx_2, "use-tlim8")) { return xaObjWasmLocalSet(alGet(fx_2, "tlim8"), xaObjWasmGlobalGet(xaBeWasmGLim(8), a0)) }; return a0 }()
	opn := xaBeWasmScfgOpenBlks(alGet(stgts, -1), nil, a0b)
	r := xaBeWasmScfgEmitBlks(
		blks,
		0,
		alGet(fx_2, "nb"),
		lend,
		nlbl,
		stgts,
		inlif,
		iskip,
		alHead(opn),
		fx_2,
		mc,
		alTail(opn),
	)
	return alCons(xaObjWasmUnreachable(alHead(r)), alTail(r))
}

// AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback.
// local
func xaBeWasmScfgFixture() any {
	return []any{
		alSym("air-module"),
		alSym("wasmscfg"),
		[]any{
			alSym("func"),
			alSym("nested2"),
			[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("div")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("n"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
				[]any{alSym("jump"), []any{alSym("outer"), []any{alSym("i"), 0}, []any{alSym("i"), 0}}},
			},
			[]any{
				alSym("block"),
				alSym("outer"),
				[]any{[]any{alSym("i"), alSym("i64")}, []any{alSym("acc"), alSym("i64")}},
				[]any{alSym("="), []any{alSym("co"), alSym("b1")}, []any{alSym("l.lt"), alSym("i"), alSym("n")}},
				[]any{
					alSym("br"),
					alSym("co"),
					[]any{alSym("inner"), []any{alSym("i"), 0}, alSym("acc")},
					[]any{alSym("done"), alSym("acc")},
				},
			},
			[]any{
				alSym("block"),
				alSym("inner"),
				[]any{[]any{alSym("j"), alSym("i64")}, []any{alSym("s"), alSym("i64")}},
				[]any{alSym("="), []any{alSym("ci"), alSym("b1")}, []any{alSym("l.lt"), alSym("j"), alSym("m")}},
				[]any{alSym("br"), alSym("ci"), alSym("step"), alSym("next")},
			},
			[]any{
				alSym("block"),
				alSym("step"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("p"), alSym("i64")},
					[]any{alSym("l.mul"), alSym("i"), alSym("j")},
				},
				[]any{
					alSym("="),
					[]any{alSym("s1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("s"), alSym("p")},
				},
				[]any{
					alSym("="),
					[]any{alSym("j1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("j"), []any{alSym("i"), 1}},
				},
				[]any{alSym("jump"), []any{alSym("inner"), alSym("j1"), alSym("s1")}},
			},
			[]any{
				alSym("block"),
				alSym("next"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("i1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("i"), []any{alSym("i"), 1}},
				},
				[]any{alSym("jump"), []any{alSym("outer"), alSym("i1"), alSym("s")}},
			},
			[]any{
				alSym("block"),
				alSym("done"),
				[]any{[]any{alSym("r"), alSym("i64")}},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("func"),
			alSym("irred"),
			[]any{[]any{alSym("c"), alSym("b1")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("div")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("c"), alSym("b1")}, []any{alSym("n"), alSym("i64")}},
				[]any{
					alSym("br"),
					alSym("c"),
					[]any{alSym("ba"), alSym("n"), []any{alSym("i"), 1}},
					[]any{alSym("bb"), alSym("n"), []any{alSym("i"), 2}},
				},
			},
			[]any{
				alSym("block"),
				alSym("ba"),
				[]any{[]any{alSym("ka"), alSym("i64")}, []any{alSym("sa"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("da"), alSym("b1")},
					[]any{alSym("l.le"), alSym("ka"), []any{alSym("i"), 0}},
				},
				[]any{
					alSym("="),
					[]any{alSym("ka1"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("ka"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("="),
					[]any{alSym("sa1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("sa"), []any{alSym("i"), 10}},
				},
				[]any{
					alSym("br"),
					alSym("da"),
					[]any{alSym("exit"), alSym("sa")},
					[]any{alSym("bb"), alSym("ka1"), alSym("sa1")},
				},
			},
			[]any{
				alSym("block"),
				alSym("bb"),
				[]any{[]any{alSym("kb"), alSym("i64")}, []any{alSym("sb"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("db"), alSym("b1")},
					[]any{alSym("l.le"), alSym("kb"), []any{alSym("i"), 0}},
				},
				[]any{
					alSym("="),
					[]any{alSym("kb1"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("kb"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("="),
					[]any{alSym("sb1"), alSym("i64")},
					[]any{alSym("l.add"), alSym("sb"), []any{alSym("i"), 3}},
				},
				[]any{
					alSym("br"),
					alSym("db"),
					[]any{alSym("exit"), alSym("sb")},
					[]any{alSym("ba"), alSym("kb1"), alSym("sb1")},
				},
			},
			[]any{
				alSym("block"),
				alSym("exit"),
				[]any{[]any{alSym("r"), alSym("i64")}},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("func"),
			alSym("phi_swap"),
			[]any{
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("b"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), []any{alSym("effects"), alSym("div")}, []any{alSym("caps")}},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{
					[]any{alSym("n"), alSym("i64")},
					[]any{alSym("a"), alSym("i64")},
					[]any{alSym("b"), alSym("i64")},
				},
				[]any{alSym("jump"), []any{alSym("hdr"), alSym("n"), alSym("a"), alSym("b")}},
			},
			[]any{
				alSym("block"),
				alSym("hdr"),
				[]any{
					[]any{alSym("k"), alSym("i64")},
					[]any{alSym("x"), alSym("i64")},
					[]any{alSym("y"), alSym("i64")},
				},
				[]any{
					alSym("="),
					[]any{alSym("z"), alSym("b1")},
					[]any{alSym("l.le"), alSym("k"), []any{alSym("i"), 0}},
				},
				[]any{alSym("br"), alSym("z"), alSym("done"), alSym("step")},
			},
			[]any{
				alSym("block"),
				alSym("step"),
				nil,
				[]any{
					alSym("="),
					[]any{alSym("k1"), alSym("i64")},
					[]any{alSym("l.sub"), alSym("k"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("="),
					[]any{alSym("ny"), alSym("i64")},
					[]any{alSym("l.add"), alSym("x"), alSym("y")},
				},
				[]any{alSym("jump"), []any{alSym("hdr"), alSym("k1"), alSym("y"), alSym("ny")}},
			},
			[]any{alSym("block"), alSym("done"), nil, []any{alSym("ret"), alSym("x")}},
		},
	}
}

// Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode.
// local
func xaBeWasmScfgFixtureFn(fn any, typeI any, expectScfg any) any {
	mc := alPut(map[any]any{}, "nogc", map[any]any{})
	fx_2 := xaBeWasmMkFx(fn, nil, nil, nil, mc)
	hasScfg := (!(alGet(fx_2, "scfg") == nil))
	hasDisp := (!(alGet(fx_2, "dispatch-depths") == nil))
	_ = func() any { if (alEq(hasScfg, expectScfg) && alEq(hasDisp, (!alTruthy(expectScfg)))) { return true }; return func() any { panic(alCat("scfg fixture mode mismatch for ", alStr(xaAirFnName(fn)))) }() }()
	r := xaBeWasmEmitBody(fn, fx_2, mc)
	pv := xaBeWasmParamVts(xaAirFnParams(fn), nil)
	pp := xaObjWasmPpBody(
		reverse(alHead(r)),
		xaListLen(pv),
		reverse(alGet(fx_2, "ltypes")),
		[]any{126},
		0,
	)
	return []any{typeI, nth(2, pp), xaObjWasmPpFix(nth(0, pp), map[any]any{}, nth(3, pp), nil)}
}

// Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`.
// !caps: (!io !fs)
func xaBeWasmScfgSelftestCli() any {
	av := xaObjCliAfterDd(sysArgv())
	parsed := xaAirParseMod(xaBeWasmScfgFixture())
	m := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	chk := xaAirVerifyModOpts(m, true)
	fs := func() any { if alTruthy(alHead(chk)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, chk), "")) }() }()
	bytes := xaObjWasmEmit(
		[]any{
			alCons(alSym("types"), []any{
				[]any{[]any{126, 126}, []any{126}},
				[]any{[]any{127, 126}, []any{126}},
				[]any{[]any{126, 126, 126}, []any{126}},
			}),
			alCons(alSym("funcs"), []any{
				xaBeWasmScfgFixtureFn(nth(0, fs), 0, true),
				xaBeWasmScfgFixtureFn(nth(1, fs), 1, nil),
				xaBeWasmScfgFixtureFn(nth(2, fs), 2, true),
			}),
			alCons(alSym("memory"), []any{1, 1}),
			alCons(alSym("globals"), xaBeWasmGlobals(61440, 0, 0, map[any]any{})),
			alCons(alSym("exports"), []any{
				[]any{"nested2", 0, 0},
				[]any{"irred", 0, 1},
				[]any{"phi_swap", 0, 2},
				[]any{"memory", 2, 0},
			}),
		},
	)
	xaObjWriteFile(alHead(av), bytes)
	return 0
}

// True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted).
func xaBeWasmMayGrowP(ins any, ng any) any {
	op := alStr(xaAirInstOp(ins))
	if alTruthy(xaBeWasmSafepointP(ins, ng)) {
		return true
	} else if ((alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) &&
		(!(alGet(ng, xaAirVCalleeName(xaAirInstArgs(ins))) == nil))) {
		return nil
	} else if (alEqual(op, "call.ext.raw") ||
		alEqual(op, "l.sys") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.clo")) {
		return true
	} else if alEqual(op, "call.rt") {
		nm := xaAirVCalleeName(xaAirInstArgs(ins))
		return (!(alEqual(nm, "rt_w1d_vec_writable") ||
			alEqual(nm, "rt_w1d_in_nursery") ||
			alEqual(nm, "rt_w1d_hash_seed")))
	} else {
		return nil
	}
}

// Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated).
// local
func xaBeWasmMchkXkey(bnm any, inm any, sc any) any {
	return alCat(alStr(bnm), alCat(bytesByte(0), alCat(alStr(inm), alCat(bytesByte(0), alStr(sc)))))
}

// Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`.
// local
func xaBeWasmMchkAffInst(ins any, aff any) any {
	dsts := xaAirInstDsts(ins)
	if ((dsts == nil) ||
		pairp(alTail(dsts)) ||
		(!alTruthy(xaBeWasmVlhI64TyP(xaAirVDstType(alHead(dsts)))))) {
		return aff
	} else {
		dn := alStr(xaAirVDstName(alHead(dsts)))
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "l.val.bits") ||
			alEqual(op, "l.val.from.i64") ||
			alEqual(op, "l.mov") ||
			(alEqual(op, "l.fix.word") && alTruthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0")))) {
			if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				vn := alStr(xaAirVOpArg1(alHead(args)))
				p := alGet(aff, vn)
				return alPut(aff, dn, func() any { if (p == nil) { return alCons(vn, 0) }; return p }())
			} else {
				return aff
			}
		} else if (alEqual(op, "l.add") || alEqual(op, "l.sub")) {
			if (!(pairp(args) && pairp(alTail(args)))) {
				return aff
			} else {
				a0 := nth(0, args)
				a1 := nth(1, args)
				t0 := xaAirVOpTag(a0)
				t1 := xaAirVOpTag(a1)
				subP := alEqual(op, "l.sub")
				vop := func() any {
					if (alEq(t0, alSym("var")) && alEq(t1, alSym("imm-i"))) {
						return a0
					} else if ((!alTruthy(subP)) && alEq(t0, alSym("imm-i")) && alEq(t1, alSym("var"))) {
						return a1
					} else {
						return nil
					}
				}()
				c0 := func() any {
					if (alEq(t0, alSym("var")) && alEq(t1, alSym("imm-i"))) {
						return xaAirVOpArg1(a1)
					} else if ((!alTruthy(subP)) && alEq(t0, alSym("imm-i")) && alEq(t1, alSym("var"))) {
						return xaAirVOpArg1(a0)
					} else {
						return 0
					}
				}()
				c := func() any { if alTruthy(subP) { return (0 - c0) }; return c0 }()
				if ((!(vop == nil)) && (c >= -4096) && (c <= 4096)) {
					vn := alStr(xaAirVOpArg1(vop))
					p := alGet(aff, vn)
					rn := func() any { if (p == nil) { return vn }; return alHead(p) }()
					d := (func() any { if (p == nil) { return 0 }; return alTail(p) }() + c)
					if ((d >= -4096) && (d <= 4096)) {
						return alPut(aff, dn, alCons(rn, d))
					} else {
						return aff
					}
				} else {
					return aff
				}
			}
		} else {
			return aff
		}
	}
}

// Collect SSA affine index map across instructions `ii..n-1` of a block.
// local
func xaBeWasmMchkAffInsts(insts any, ii any, n any, aff any) any {
	if (ii >= n) {
		return aff
	} else {
		return xaBeWasmMchkAffInsts(
			insts,
			alWrap((ii + 1)),
			n,
			xaBeWasmMchkAffInst(xaAirVInstAt(insts, ii), aff),
		)
	}
}

// Collect SSA affine index map across blocks `bi..nb-1`.
// local
func xaBeWasmMchkAffBlks(blks any, bi any, nb any, aff any) any {
	if (bi >= nb) {
		return aff
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		return xaBeWasmMchkAffBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			xaBeWasmMchkAffInsts(insts, 0, xaAirVNinsts(insts), aff),
		)
	}
}

// Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`.
// local
func xaBeWasmMchkNormIdx(inm0 any, sc any, k0 any, aff any) any {
	ap := func() any { if ((!(aff == nil)) && ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) { return alGet(aff, inm0) }; return nil }()
	if (ap == nil) {
		return alCons(inm0, k0)
	} else {
		return alCons(alHead(ap), (k0 + (alTail(ap) * sc)))
	}
}

// Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`.
// local
func xaBeWasmMchkAccess(ins any, valtbl any, aff any) any {
	op := alStr(xaAirInstOp(ins))
	if (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc")) {
		args := xaAirInstArgs(ins)
		ty := xaBeWasmImmType(args)
		rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
		bop := nth(0, rest)
		off := func() any { if pairp(alTail(rest)) { return nth(1, rest) }; return []any{alSym("imm-i"), 0} }()
		d := alHead(xaAirInstDsts(ins))
		mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
		if (alEq(xaAirVOpTag(bop), alSym("var")) &&
			alEq(xaAirVOpTag(off), alSym("imm-i")) &&
			(xaAirVOpArg1(off) >= -2147483648) &&
			(xaAirVOpArg1(off) <= 2147483647)) {
			k := xaAirVOpArg1(off)
			return []any{alStr(xaAirVOpArg1(bop)), k, xaBeWasmMemWidth(mty), true, k}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.store") || alEqual(op, "l.store.rel") || alEqual(op, "l.store.sc")) {
		args := xaAirInstArgs(ins)
		ty := xaBeWasmImmType(args)
		rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
		bop := nth(0, rest)
		off := nth(1, rest)
		vop := nth(2, rest)
		mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVOpType(vop, valtbl)) }; return ty }()
		if (alEq(xaAirVOpTag(bop), alSym("var")) &&
			alEq(xaAirVOpTag(off), alSym("imm-i")) &&
			(xaAirVOpArg1(off) >= -2147483648) &&
			(xaAirVOpArg1(off) <= 2147483647)) {
			k := xaAirVOpArg1(off)
			return []any{alStr(xaAirVOpArg1(bop)), k, xaBeWasmMemWidth(mty), nil, k}
		} else {
			return nil
		}
	} else if alEqual(op, "l.loadx") {
		args := xaAirInstArgs(ins)
		ty := xaBeWasmImmType(args)
		rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
		bop := nth(0, rest)
		iop := nth(1, rest)
		sop := nth(2, rest)
		off := func() any { if (xaListLen(rest) >= 4) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
		d := alHead(xaAirInstDsts(ins))
		mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
		if (alEq(xaAirVOpTag(bop), alSym("var")) &&
			alEq(xaAirVOpTag(iop), alSym("var")) &&
			alEq(xaAirVOpTag(sop), alSym("imm-i")) &&
			alEq(xaAirVOpTag(off), alSym("imm-i"))) {
			sc := xaAirVOpArg1(sop)
			k0 := xaAirVOpArg1(off)
			nm := xaBeWasmMchkNormIdx(alStr(xaAirVOpArg1(iop)), sc, k0, aff)
			k := alTail(nm)
			if ((k >= -2147483648) && (k <= 2147483647)) {
				return []any{xaBeWasmMchkXkey(xaAirVOpArg1(bop), alHead(nm), sc), k, xaBeWasmMemWidth(mty), true, k0}
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if alEqual(op, "l.storex") {
		args := xaAirInstArgs(ins)
		ty := xaBeWasmImmType(args)
		rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
		n := xaListLen(rest)
		bop := nth(0, rest)
		iop := nth(1, rest)
		sop := nth(2, rest)
		off := func() any { if (n >= 5) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
		vop := nth(alWrap((n - 1)), rest)
		mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVOpType(vop, valtbl)) }; return ty }()
		if (alEq(xaAirVOpTag(bop), alSym("var")) &&
			alEq(xaAirVOpTag(iop), alSym("var")) &&
			alEq(xaAirVOpTag(sop), alSym("imm-i")) &&
			alEq(xaAirVOpTag(off), alSym("imm-i"))) {
			sc := xaAirVOpArg1(sop)
			k0 := xaAirVOpArg1(off)
			nm := xaBeWasmMchkNormIdx(alStr(xaAirVOpArg1(iop)), sc, k0, aff)
			k := alTail(nm)
			if ((k >= -2147483648) && (k <= 2147483647)) {
				return []any{xaBeWasmMchkXkey(xaAirVOpArg1(bop), alHead(nm), sc), k, xaBeWasmMemWidth(mty), nil, k0}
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

// True when offset map `om` (`off -> width`) covers `[k, k + w)`.
// local
func xaBeWasmMchkCoveredP(ks any, om any, k any, w any) any {
	if (ks == nil) {
		return nil
	} else {
		k0 := alHead(ks)
		w0 := alGet(om, k0)
		if ((k0 <= k) && ((k + w) <= (k0 + w0))) {
			return true
		} else {
			return xaBeWasmMchkCoveredP(alTail(ks), om, k, w)
		}
	}
}

// Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`.
// local
func xaBeWasmMchkAdd(cm any, bnm any, k any, w any) any {
	om := func() any {
		v := alGet(cm, bnm)
		if (v == nil) {
			return map[any]any{}
		} else {
			return v
		}
	}()
	old := alGet(om, k)
	return alPut(cm, bnm, alPut(om, k, func() any { if ((old == nil) || (w > old)) { return w }; return old }()))
}

// Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`).
// local
func xaBeWasmMchkInterOm(ks any, om1 any, om2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		w1 := alGet(om1, k)
		w2 := alGet(om2, k)
		return xaBeWasmMchkInterOm(
			alTail(ks),
			om1,
			om2,
			func() any { if (w2 == nil) { return acc }; return alPut(acc, k, func() any { if (w1 < w2) { return w1 }; return w2 }()) }(),
		)
	}
}

// Intersect two base-check maps `cm1` and `cm2`.
// local
func xaBeWasmMchkInter(ks any, cm1 any, cm2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		b := alHead(ks)
		om2 := alGet(cm2, b)
		if (om2 == nil) {
			return xaBeWasmMchkInter(alTail(ks), cm1, cm2, acc)
		} else {
			om := xaBeWasmMchkInterOm(mapKeys(alGet(cm1, b)), alGet(cm1, b), om2, map[any]any{})
			return xaBeWasmMchkInter(
				alTail(ks),
				cm1,
				cm2,
				func() any { if (alLen(om) > 0) { return alPut(acc, b, om) }; return acc }(),
			)
		}
	}
}

// Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`.
// local
func xaBeWasmMchkMeet(ps any, bi any, outs any, found any, cur any) any {
	if (ps == nil) {
		if alTruthy(found) {
			return cur
		} else {
			return map[any]any{}
		}
	} else {
		p := alHead(ps)
		if (p >= bi) {
			return map[any]any{}
		} else {
			om := alGet(outs, p)
			if (om == nil) {
				return map[any]any{}
			} else {
				return xaBeWasmMchkMeet(
					alTail(ps),
					bi,
					outs,
					true,
					func() any { if (!alTruthy(found)) { return om }; return xaBeWasmMchkInter(mapKeys(cur), cur, om, map[any]any{}) }(),
				)
			}
		}
	}
}

// True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base.
// local
func xaBeWasmMchkPureP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	return xaBeWasmStrCase(
		op,
		"h.const"(
			"h.refine",
			"l.mov",
			"l.val.bits",
			"l.fix.word",
			"l.tag",
			"l.untag",
			"l.addr",
			"l.ptr.add",
			"l.i64.to.ptr",
			"l.ptr.to.i64",
			"l.add",
			"l.sub",
			"l.mul",
			"l.and",
			"l.or",
			"l.xor",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.eq",
			"l.ne",
			"l.lt",
			"l.le",
			"l.gt",
			"l.ge",
			"l.ult",
			"l.ule",
			"l.ugt",
			"l.uge",
			"l.select",
			"l.zext",
			"l.sext",
			"l.trunc",
			"l.bitcast",
			"l.not",
			"l.neg",
			"l.clz",
			"l.ctz",
			"l.popcnt",
			"l.bswap",
			"l.fadd",
			"l.fsub",
			"l.fmul",
			"l.fdiv",
			"l.fcmp",
			"l.fmin",
			"l.fmax",
			"l.fsqrt",
			"l.ffloor",
			"l.fceil",
			"l.ftrunc",
			"l.cvt.i64.f64",
			"l.cvt.f64.i64",
			"l.cvt.f32.f64",
			"l.cvt.f64.f32",
			"l.tc.load",
			"l.cpu.has",
		)(true),
		else_(nil),
	)
}

// Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`.
// local
func xaBeWasmMchkSpanAhead(insts any, j any, n any, bnm any, lo any, hi any, cnt any, valtbl any, aff any) any {
	if (j >= n) {
		if ((cnt >= 2) && ((hi - lo) <= 4096)) {
			return alCons(lo, (hi - lo))
		} else {
			return nil
		}
	} else {
		ins := xaAirVInstAt(insts, j)
		acc := xaBeWasmMchkAccess(ins, valtbl, aff)
		if ((!(acc == nil)) && alTruthy(nth(3, acc)) && alEqual(nth(0, acc), bnm)) {
			k := nth(1, acc)
			e := (k + nth(2, acc))
			nlo := func() any { if (k < lo) { return k }; return lo }()
			nhi := func() any { if (e > hi) { return e }; return hi }()
			if ((nhi - nlo) <= 4096) {
				return xaBeWasmMchkSpanAhead(insts, alWrap((j + 1)), n, bnm, nlo, nhi, alWrap((cnt + 1)), valtbl, aff)
			} else if (cnt >= 2) {
				return alCons(lo, (hi - lo))
			} else {
				return nil
			}
		} else if alTruthy(xaBeWasmMchkPureP(ins)) {
			return xaBeWasmMchkSpanAhead(insts, alWrap((j + 1)), n, bnm, lo, hi, cnt, valtbl, aff)
		} else {
			if ((cnt >= 2) && ((hi - lo) <= 4096)) {
				return alCons(lo, (hi - lo))
			} else {
				return nil
			}
		}
	}
}

// Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`).
// local
func xaBeWasmMchkInsts(insts any, ii any, n any, bi any, cur any, skip any, spans any, ng any, valtbl any, aff any) any {
	if (ii >= n) {
		return []any{cur, skip, spans}
	} else {
		ins := xaAirVInstAt(insts, ii)
		if alTruthy(xaBeWasmSafepointP(ins, ng)) {
			return xaBeWasmMchkInsts(
				insts,
				alWrap((ii + 1)),
				n,
				bi,
				xaBeWasmMchkAllocSeed(ins),
				skip,
				spans,
				ng,
				valtbl,
				aff,
			)
		} else {
			acc := xaBeWasmMchkAccess(ins, valtbl, aff)
			if (acc == nil) {
				return xaBeWasmMchkInsts(insts, alWrap((ii + 1)), n, bi, cur, skip, spans, ng, valtbl, aff)
			} else {
				bnm := nth(0, acc)
				k := nth(1, acc)
				w := nth(2, acc)
				isLd := nth(3, acc)
				k0 := nth(4, acc)
				om := alGet(cur, bnm)
				key := alWrap((alWrap((bi * 4294967296)) + ii))
				if (!(alGet(skip, key) == nil)) {
					return xaBeWasmMchkInsts(
						insts,
						alWrap((ii + 1)),
						n,
						bi,
						xaBeWasmMchkAdd(cur, bnm, k, w),
						skip,
						spans,
						ng,
						valtbl,
						aff,
					)
				} else if ((!(om == nil)) && alTruthy(xaBeWasmMchkCoveredP(mapKeys(om), om, k, w))) {
					return xaBeWasmMchkInsts(
						insts,
						alWrap((ii + 1)),
						n,
						bi,
						cur,
						alPut(skip, key, true),
						spans,
						ng,
						valtbl,
						aff,
					)
				} else {
					sp := func() any { if alTruthy(isLd) { return xaBeWasmMchkSpanAhead(insts, alWrap((ii + 1)), n, bnm, k, (k + w), 1, valtbl, aff) }; return nil }()
					if ((!(sp == nil)) && (alTail(sp) > w)) {
						kmin := (k0 + (alHead(sp) - k))
						return xaBeWasmMchkInsts(
							insts,
							alWrap((ii + 1)),
							n,
							bi,
							xaBeWasmMchkAdd(cur, bnm, alHead(sp), alTail(sp)),
							skip,
							alPut(spans, key, alCons(kmin, alTail(sp))),
							ng,
							valtbl,
							aff,
						)
					} else {
						return xaBeWasmMchkInsts(
							insts,
							alWrap((ii + 1)),
							n,
							bi,
							xaBeWasmMchkAdd(cur, bnm, k, w),
							skip,
							spans,
							ng,
							valtbl,
							aff,
						)
					}
				}
			}
		}
	}
}

// Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`.
// local
func xaBeWasmMchkBlks(blks any, bi any, nb any, preds any, lend any, outs any, skip any, spans any, ng any, valtbl any, aff any) any {
	if (bi >= nb) {
		return alCons(skip, spans)
	} else {
		inM := func() any { if ((bi == 0) || (!(alGet(lend, bi) == nil))) { return map[any]any{} }; return xaBeWasmMchkMeet(alGet(preds, bi), bi, outs, nil, map[any]any{}) }()
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		r := xaBeWasmMchkInsts(insts, 0, xaAirVNinsts(insts), bi, inM, skip, spans, ng, valtbl, aff)
		return xaBeWasmMchkBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			preds,
			lend,
			alPut(outs, bi, nth(0, r)),
			nth(1, r),
			nth(2, r),
			ng,
			valtbl,
			aff,
		)
	}
}

// Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops.
// local
func xaBeWasmLhScanInsts(insts any, ii any, n any, ng any, defs any, hasSt any, hasTrap any) any {
	if (ii >= n) {
		return []any{true, defs, hasSt, hasTrap}
	} else {
		ins := xaAirVInstAt(insts, ii)
		op := alStr(xaAirInstOp(ins))
		if (alTruthy(xaBeWasmSafepointP(ins, ng)) || alTruthy(xaBeWasmMayGrowP(ins, ng))) {
			return []any{nil, defs, hasSt, hasTrap}
		} else {
			callP := (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt"))
			st2 := alOr(
				hasSt,
				func() any {
					return alOr(
						callP,
						func() any {
							return (alEqual(op, "l.store") ||
								alEqual(op, "l.store.rel") ||
								alEqual(op, "l.store.sc") ||
								alEqual(op, "l.store.vol") ||
								alEqual(op, "l.storex") ||
								alEqual(op, "v.store") ||
								alEqual(op, "l.tc.store") ||
								alEqual(op, "l.memcpy") ||
								alEqual(op, "l.memset") ||
								alEqual(op, "l.cas") ||
								alEqual(op, "l.xchg") ||
								alEqual(op, "l.xadd") ||
								alEqual(op, "l.hp.set") ||
								alEqual(op, "l.hl.set"))
						},
					)
				},
			)
			tr2 := alOr(
				hasTrap,
				func() any {
					return alOr(
						callP,
						func() any {
							return (alEqual(op, "l.sdiv") ||
								alEqual(op, "l.srem") ||
								alEqual(op, "l.udiv") ||
								alEqual(op, "l.urem"))
						},
					)
				},
			)
			defs2 := xaBeWasmLhAddParams(xaAirInstDsts(ins), defs)
			return xaBeWasmLhScanInsts(insts, alWrap((ii + 1)), n, ng, defs2, st2, tr2)
		}
	}
}

// True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`).
// local
func xaBeWasmLhTermSafeP(tm any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		return (alEqual(op, "jump") ||
			alEqual(op, "br") ||
			alEqual(op, "ret") ||
			alEqual(op, "tailcall") ||
			alEqual(op, "trap") ||
			alEqual(op, "unreachable"))
	}
}

// Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`.
// local
func xaBeWasmLhScanBlks(blks any, bi any, lh any, le any, bidx any, ng any, defs any, hasSt any, hasEarly any, hasTrap any, ninsts any) any {
	if (bi > le) {
		return []any{true, defs, hasSt, hasEarly, hasTrap, ninsts}
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		ni := xaAirVNinsts(insts)
		defs0 := func() any { if (bi == lh) { return defs }; return xaBeWasmLhAddParams(xaAirBlkParams(b), defs) }()
		ir := xaBeWasmLhScanInsts(insts, 0, ni, ng, defs0, hasSt, hasTrap)
		if (!(alTruthy(nth(0, ir)))) {
			return []any{nil, defs, hasSt, hasEarly, hasTrap, ninsts}
		} else {
			tm := xaAirBlkTerm(b)
			safeTm := alOr((bi == lh), func() any { return xaBeWasmLhTermSafeP(tm) })
			if (!alTruthy(safeTm)) {
				return []any{nil, defs, hasSt, hasEarly, hasTrap, ninsts}
			} else {
				early2 := alOr(
					hasEarly,
					func() any {
						return ((!(bi == lh)) && (!(alTruthy(xaBeWasmLhTermInLoopP(tm, lh, le, bidx)))))
					},
				)
				return xaBeWasmLhScanBlks(
					blks,
					alWrap((bi + 1)),
					lh,
					le,
					bidx,
					ng,
					nth(1, ir),
					nth(2, ir),
					early2,
					nth(3, ir),
					alWrap((ninsts + ni)),
				)
			}
		}
	}
}

// Add destination/parameter names `ps` to defined-in-loop map `defs`.
func xaBeWasmLhAddParams(ps any, defs any) any {
	if (ps == nil) {
		return defs
	} else {
		return xaBeWasmLhAddParams(alTail(ps), alPut(defs, alStr(xaAirVDstName(alHead(ps))), true))
	}
}

// Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`.
// local
func xaBeWasmLhTermTgts(tm any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if alEqual(op, "jump") {
			return []any{nth(0, args)}
		} else if alEqual(op, "br") {
			return []any{nth(1, args), nth(2, args)}
		} else {
			return nil
		}
	}
}

// True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit).
// local
func xaBeWasmLhTermInLoopP(tm any, lh any, le any, bidx any) any {
	ts := xaBeWasmLhTermTgts(tm)
	if (ts == nil) {
		return nil
	} else {
		return xaBeWasmLhTgtsInP(ts, lh, le, bidx)
	}
}

// True when every target label in `ts` resolves to a block index in `[lh, le]`.
// local
func xaBeWasmLhTgtsInP(ts any, lh any, le any, bidx any) any {
	if (ts == nil) {
		return true
	} else {
		ti := alGet(bidx, alStr(xaAirVOpArg1(alHead(ts))))
		if ((!(ti == nil)) && (ti >= lh) && (ti <= le)) {
			return xaBeWasmLhTgtsInP(alTail(ts), lh, le, bidx)
		} else {
			return nil
		}
	}
}

// Find index of block parameter named `nm` in `ps`, or -1.
// local
func xaBeWasmLhParamIdx(ps any, nm any, i any) any {
	if (ps == nil) {
		return -1
	} else if alEqual(alStr(xaAirVDstName(alHead(ps))), nm) {
		return i
	} else {
		return xaBeWasmLhParamIdx(alTail(ps), nm, alWrap((i + 1)))
	}
}

// Find instruction defining `nm` in `insts`, or `nil`.
// local
func xaBeWasmLhFindDef(insts any, ii any, n any, nm any) any {
	if (ii >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, ii)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && alEqual(alStr(xaAirVDstName(alHead(ds))), nm)) {
			return ins
		} else {
			return xaBeWasmLhFindDef(insts, alWrap((ii + 1)), n, nm)
		}
	}
}

// True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`).
// local
func xaBeWasmLhStepOkP(st any) any {
	return ((st == 1) || (st == 8) || (st == 16) || (st == 32))
}

// Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`).
// local
func xaBeWasmLhSar3Inst(ins any, aff any, sar3 any) any {
	if (!(alEqual(alStr(xaAirInstOp(ins)), "l.sar"))) {
		return sar3
	} else {
		ds := xaAirInstDsts(ins)
		args := xaAirInstArgs(ins)
		if (!(pairp(ds) &&
			(alTail(ds) == nil) &&
			alTruthy(xaBeWasmVlhI64TyP(xaAirVDstType(alHead(ds)))) &&
			pairp(args) &&
			pairp(alTail(args)))) {
			return sar3
		} else {
			a0 := nth(0, args)
			a1 := nth(1, args)
			if (!(alEq(xaAirVOpTag(a0), alSym("var")) &&
				alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				(xaAirVOpArg1(a1) == 3))) {
				return sar3
			} else {
				dn := alStr(xaAirVDstName(alHead(ds)))
				vn := alStr(xaAirVOpArg1(a0))
				p := alGet(aff, vn)
				if (p == nil) {
					return alPut(sar3, dn, alCons(vn, 0))
				} else if ((alDiv(alTail(p), 8) * 8) == alTail(p)) {
					return alPut(sar3, dn, alCons(alHead(p), alDiv(alTail(p), 8)))
				} else {
					return sar3
				}
			}
		}
	}
}

// Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block.
// local
func xaBeWasmLhSar3Insts(insts any, ii any, n any, aff any, sar3 any) any {
	if (ii >= n) {
		return sar3
	} else {
		return xaBeWasmLhSar3Insts(
			insts,
			alWrap((ii + 1)),
			n,
			aff,
			xaBeWasmLhSar3Inst(xaAirVInstAt(insts, ii), aff, sar3),
		)
	}
}

// Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`.
// local
func xaBeWasmLhSar3Blks(blks any, bi any, nb any, aff any, sar3 any) any {
	if (bi >= nb) {
		return sar3
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		return xaBeWasmLhSar3Blks(
			blks,
			alWrap((bi + 1)),
			nb,
			aff,
			xaBeWasmLhSar3Insts(insts, 0, xaAirVNinsts(insts), aff, sar3),
		)
	}
}

// Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`).
func xaBeWasmLhSar3Zero(ks any, sar3 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		v := alGet(sar3, k)
		return xaBeWasmLhSar3Zero(
			alTail(ks),
			sar3,
			func() any { if (pairp(v) && (alTail(v) == 0)) { return alPut(acc, k, v) }; return acc }(),
		)
	}
}

// Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
// (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
// local
func xaBeWasmLhChkEdge(args any, ivPi any, ivNm any, hps any, aff any, invMap any, wantStep any) any {
	if (ivPi >= xaListLen(args)) {
		return nil
	} else {
		a := nth(ivPi, args)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return nil
		} else {
			ap := alGet(aff, alStr(xaAirVOpArg1(a)))
			if ((!(ap == nil)) &&
				alEqual(alHead(ap), ivNm) &&
				alTruthy(xaBeWasmLhStepOkP(alTail(ap))) &&
				((wantStep == 0) || (alTail(ap) == wantStep))) {
				return alCons(alTail(ap), xaBeWasmLhKeepInv(hps, args, invMap))
			} else {
				return nil
			}
		}
	}
}

// Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var.
// local
func xaBeWasmLhKeepInv(hps any, args any, invMap any) any {
	if ((hps == nil) || (args == nil)) {
		return invMap
	} else {
		pn := alStr(xaAirVDstName(alHead(hps)))
		a := alHead(args)
		same := (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(alStr(xaAirVOpArg1(a)), pn))
		return xaBeWasmLhKeepInv(
			alTail(hps),
			alTail(args),
			func() any { if alTruthy(same) { return invMap }; return alPut(invMap, pn, nil) }(),
		)
	}
}

// Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop).
// local
func xaBeWasmLhBackArgs(blks any, bi any, le any, hlbl any, acc any) any {
	if (bi > le) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		return xaBeWasmLhBackArgs(
			blks,
			alWrap((bi + 1)),
			le,
			hlbl,
			xaBeWasmLhTgtArgs(xaBeWasmLhTermTgts(tm), hlbl, acc),
		)
	}
}

// Append arg lists of targets matching `hlbl`.
// local
func xaBeWasmLhTgtArgs(ts any, hlbl any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		t0 := alHead(ts)
		return xaBeWasmLhTgtArgs(
			alTail(ts),
			hlbl,
			func() any { if alEqual(alStr(xaAirVOpArg1(t0)), hlbl) { return alCons(xaAirVOpArg2(t0), acc) }; return acc }(),
		)
	}
}

// Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges.
// local
func xaBeWasmLhResolveLatch(blks any, lh any, le any, hlbl any, bidx any) any {
	direct := xaBeWasmLhBackArgs(blks, lh, le, hlbl, nil)
	if (!(pairp(direct) && (alTail(direct) == nil))) {
		return direct
	} else {
		latch := xaBeWasmLhFindLatch(blks, lh, le, hlbl)
		if (latch == nil) {
			return direct
		} else {
			lb := xaAirVBlkAt(blks, latch)
			lps := xaAirBlkParams(lb)
			largs := alHead(direct)
			inc := xaBeWasmLhBackArgs(blks, lh, le, alStr(xaAirBlkName(lb)), nil)
			if (inc == nil) {
				return direct
			} else {
				return xaBeWasmLhSubstEdges(inc, lps, largs, nil)
			}
		}
	}
}

// Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`.
// local
func xaBeWasmLhFindLatch(blks any, bi any, le any, hlbl any) any {
	if (bi > le) {
		return nil
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		if ((xaAirVNinsts(xaAirBlkInsts(b)) == 0) &&
			(!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "jump") &&
			alEqual(alStr(xaAirVOpArg1(nth(0, xaAirTermArgs(tm)))), hlbl)) {
			return bi
		} else {
			return xaBeWasmLhFindLatch(blks, alWrap((bi + 1)), le, hlbl)
		}
	}
}

// Substitute latch params `lps` with each incoming edge's args in `largs`.
// local
func xaBeWasmLhSubstEdges(inc any, lps any, largs any, acc any) any {
	if (inc == nil) {
		return acc
	} else {
		pm := xaBeWasmLhZipPm(lps, alHead(inc), map[any]any{})
		return xaBeWasmLhSubstEdges(alTail(inc), lps, largs, alCons(xaBeWasmLhSubstArgs(largs, pm, nil), acc))
	}
}

// Zip latch param names to incoming arg operands.
// local
func xaBeWasmLhZipPm(ps any, xs any, m any) any {
	if ((ps == nil) || (xs == nil)) {
		return m
	} else {
		return xaBeWasmLhZipPm(alTail(ps), alTail(xs), alPut(m, alStr(xaAirVDstName(alHead(ps))), alHead(xs)))
	}
}

// Substitute latch param vars in `args` through `pm`.
// local
func xaBeWasmLhSubstArgs(args any, pm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		rep := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return alGet(pm, alStr(xaAirVOpArg1(a))) }; return nil }()
		return xaBeWasmLhSubstArgs(
			alTail(args),
			pm,
			alCons(func() any { if (rep == nil) { return a }; return rep }(), acc),
		)
	}
}

// Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`.
// local
func xaBeWasmLhChkEdges(edges any, ivPi any, ivNm any, hps any, aff any, invMap any, wantStep any) any {
	if (edges == nil) {
		if (wantStep == 0) {
			return nil
		} else {
			return alCons(wantStep, invMap)
		}
	} else {
		r := xaBeWasmLhChkEdge(alHead(edges), ivPi, ivNm, hps, aff, invMap, wantStep)
		if (r == nil) {
			return nil
		} else {
			return xaBeWasmLhChkEdges(alTail(edges), ivPi, ivNm, hps, aff, alTail(r), alHead(r))
		}
	}
}

// True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`).
func xaBeWasmLhInvP(nm any, defs any, hpm any, invMap any) any {
	if (!(alGet(hpm, nm) == nil)) {
		return (!(alGet(invMap, nm) == nil))
	} else {
		return (alGet(defs, nm) == nil)
	}
}

// Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`).
func xaBeWasmLhMatchIdx(inm any, sc any, offVal any, ivNm any, aff any, sar3 any) any {
	nm := xaBeWasmMchkNormIdx(inm, sc, offVal, aff)
	if alEqual(alHead(nm), ivNm) {
		return alCons(0, alTail(nm))
	} else {
		ap0 := alGet(aff, inm)
		u := func() any { if (ap0 == nil) { return inm }; return alHead(ap0) }()
		du := func() any { if (ap0 == nil) { return 0 }; return alTail(ap0) }()
		sp := alGet(sar3, u)
		if ((!(sp == nil)) && alEqual(alHead(sp), ivNm)) {
			return alCons(3, (offVal + ((alTail(sp) + du) * sc)))
		} else {
			return nil
		}
	}
}

// Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses.
func xaBeWasmLhCollectChain(blks any, cur any, lh any, le any, bidx any, ivNm any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, vpPos any, cands any) any {
	b := xaAirVBlkAt(blks, cur)
	insts := xaAirBlkInsts(b)
	c2 := xaBeWasmLhCollectInsts(
		insts,
		0,
		xaAirVNinsts(insts),
		cur,
		true,
		ivNm,
		defs,
		hpm,
		invMap,
		valtbl,
		aff,
		sar3,
		vpPos,
		cands,
	)
	tm := xaAirBlkTerm(b)
	if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "jump")) {
		nxt := alGet(bidx, alStr(xaAirVOpArg1(nth(0, xaAirTermArgs(tm)))))
		if ((!(nxt == nil)) && (nxt > cur) && (nxt <= le)) {
			return xaBeWasmLhCollectChain(
				blks,
				nxt,
				lh,
				le,
				bidx,
				ivNm,
				defs,
				hpm,
				invMap,
				valtbl,
				aff,
				sar3,
				vpPos,
				c2,
			)
		} else {
			return c2
		}
	} else {
		return c2
	}
}

// Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses.
func xaBeWasmLhCollectInsts(insts any, ii any, n any, bi any, isBody any, ivNm any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, vpPos any, cands any) any {
	if (ii >= n) {
		return cands
	} else {
		ins := xaAirVInstAt(insts, ii)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "v.load") || alEqual(op, "v.store")) {
			vc := xaBeWasmLhMatchVpair(
				insts,
				ii,
				n,
				bi,
				isBody,
				ivNm,
				defs,
				hpm,
				invMap,
				valtbl,
				aff,
				sar3,
				vpPos,
				cands,
			)
			if (!(vc == nil)) {
				return xaBeWasmLhCollectInsts(
					insts,
					alWrap((ii + 2)),
					n,
					bi,
					isBody,
					ivNm,
					defs,
					hpm,
					invMap,
					valtbl,
					aff,
					sar3,
					vpPos,
					vc,
				)
			} else {
				vc1 := xaBeWasmLhMatchV128(ins, ii, bi, isBody, ivNm, defs, hpm, invMap, valtbl, aff, sar3, cands)
				return xaBeWasmLhCollectInsts(
					insts,
					alWrap((ii + 1)),
					n,
					bi,
					isBody,
					ivNm,
					defs,
					hpm,
					invMap,
					valtbl,
					aff,
					sar3,
					vpPos,
					func() any { if (vc1 == nil) { return cands }; return vc1 }(),
				)
			}
		} else if (!(alEqual(op, "l.loadx") || alEqual(op, "l.storex"))) {
			return xaBeWasmLhCollectInsts(
				insts,
				alWrap((ii + 1)),
				n,
				bi,
				isBody,
				ivNm,
				defs,
				hpm,
				invMap,
				valtbl,
				aff,
				sar3,
				vpPos,
				cands,
			)
		} else {
			args := xaAirInstArgs(ins)
			ty := xaBeWasmImmType(args)
			rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
			bop := nth(0, rest)
			iop := nth(1, rest)
			sop := nth(2, rest)
			rn := xaListLen(rest)
			off := func() any {
				if (alEqual(op, "l.loadx") && (rn >= 4)) {
					return nth(3, rest)
				} else if (alEqual(op, "l.storex") && (rn >= 5)) {
					return nth(3, rest)
				} else {
					return []any{alSym("imm-i"), 0}
				}
			}()
			mty := func() any { if (ty == nil) { return func() any { if alEqual(op, "l.loadx") { return xaBeWasmTyname(xaAirVDstType(alHead(xaAirInstDsts(ins)))) }; return xaBeWasmTyname(xaAirVOpType(nth(alWrap((rn - 1)), rest), valtbl)) }() }; return ty }()
			if (!(alEq(xaAirVOpTag(bop), alSym("var")) &&
				alEq(xaAirVOpTag(iop), alSym("var")) &&
				alEq(xaAirVOpTag(sop), alSym("imm-i")) &&
				alEq(xaAirVOpTag(off), alSym("imm-i")))) {
				return xaBeWasmLhCollectInsts(
					insts,
					alWrap((ii + 1)),
					n,
					bi,
					isBody,
					ivNm,
					defs,
					hpm,
					invMap,
					valtbl,
					aff,
					sar3,
					vpPos,
					cands,
				)
			} else {
				bsym := xaAirVOpArg1(bop)
				bnm := alStr(bsym)
				sc := xaAirVOpArg1(sop)
				mt := func() any { if ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)) { return xaBeWasmLhMatchIdx(alStr(xaAirVOpArg1(iop)), sc, xaAirVOpArg1(off), ivNm, aff, sar3) }; return nil }()
				if ((!(mt == nil)) && alTruthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap))) {
					sh := alHead(mt)
					k := alTail(mt)
					e := (k + xaBeWasmMemWidth(mty))
					ck := alCat(bnm, alCat(bytesByte(0), alCat(alStr(sc), alCat(":", alStr(sh)))))
					prev := alGet(cands, ck)
					key := alWrap((alWrap((bi * 4294967296)) + ii))
					ent := func() any {
						if (prev == nil) {
							return []any{bsym, sc, sh, k, e, []any{key}, isBody, nil}
						} else {
							return []any{
								bsym,
								sc,
								sh,
								func() any { if (k < nth(3, prev)) { return k }; return nth(3, prev) }(),
								func() any { if (e > nth(4, prev)) { return e }; return nth(4, prev) }(),
								alCons(key, nth(5, prev)),
								alOr(nth(6, prev), func() any { return isBody }),
								nth(7, prev),
							}
						}
					}()
					return xaBeWasmLhCollectInsts(
						insts,
						alWrap((ii + 1)),
						n,
						bi,
						isBody,
						ivNm,
						defs,
						hpm,
						invMap,
						valtbl,
						aff,
						sar3,
						vpPos,
						alPut(cands, ck, ent),
					)
				} else {
					return xaBeWasmLhCollectInsts(
						insts,
						alWrap((ii + 1)),
						n,
						bi,
						isBody,
						ivNm,
						defs,
						hpm,
						invMap,
						valtbl,
						aff,
						sar3,
						vpPos,
						cands,
					)
				}
			}
		}
	}
}

// Mark all instruction keys in `ks` in `skip`.
func xaBeWasmLhMarkSkip(ks any, skip any) any {
	if (ks == nil) {
		return skip
	} else {
		return xaBeWasmLhMarkSkip(alTail(ks), alPut(skip, alHead(ks), true))
	}
}

// Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`.
// local
func xaBeWasmLhOneLoop(blks any, lh any, le any, allHs any, bidx any, ng any, valtbl any, aff any, sar3 any, vpPos any, skip any, vpSkip any, lhoist any, ghoist any) any {
	hb := xaAirVBlkAt(blks, lh)
	tm := xaAirBlkTerm(hb)
	unch := []any{skip, vpSkip, lhoist, ghoist}
	if ((tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return unch
	} else {
		targs := xaAirTermArgs(tm)
		ti0 := alGet(bidx, alStr(xaAirVOpArg1(nth(1, targs))))
		ti1 := alGet(bidx, alStr(xaAirVOpArg1(nth(2, targs))))
		exit0 := ((!(ti0 == nil)) && ((ti0 < lh) || (ti0 > le)))
		exit1 := ((!(ti1 == nil)) && ((ti1 < lh) || (ti1 > le)))
		in0 := ((!(ti0 == nil)) && (ti0 > lh) && (ti0 <= le))
		in1 := ((!(ti1 == nil)) && (ti1 > lh) && (ti1 <= le))
		exitTrue := alAnd(exit0, func() any { return in1 })
		bodyTrue := alAnd(exit1, func() any { return in0 })
		bodyBi := func() any {
			if alTruthy(exitTrue) {
				return ti1
			} else if alTruthy(bodyTrue) {
				return ti0
			} else {
				return -1
			}
		}()
		if (bodyBi < 0) {
			return unch
		} else {
			hinsts := xaAirBlkInsts(hb)
			ca := alHead(xaAirTermArgs(tm))
			cins := func() any { if ((!(ca == nil)) && alEq(xaAirVOpTag(ca), alSym("var"))) { return xaBeWasmLhFindDef(hinsts, 0, xaAirVNinsts(hinsts), alStr(xaAirVOpArg1(ca))) }; return nil }()
			cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
			ltP := alOr(
				alAnd(exitTrue, func() any { return alEqual(cop, "l.ge") }),
				func() any {
					return alAnd(bodyTrue, func() any { return alEqual(cop, "l.lt") })
				},
			)
			leP := alOr(
				alAnd(exitTrue, func() any { return alEqual(cop, "l.gt") }),
				func() any {
					return alAnd(bodyTrue, func() any { return alEqual(cop, "l.le") })
				},
			)
			if (!(alTruthy(ltP) || alTruthy(leP))) {
				return unch
			} else {
				cargs := xaAirInstArgs(cins)
				lhs := nth(0, cargs)
				limOp := nth(1, cargs)
				ivAp := func() any { if alEq(xaAirVOpTag(lhs), alSym("var")) { return xaBeWasmMchkNormIdx(alStr(xaAirVOpArg1(lhs)), 1, 0, aff) }; return nil }()
				hps := xaAirBlkParams(hb)
				ivNm := func() any { if ((!(ivAp == nil)) && (alTail(ivAp) == 0)) { return alHead(ivAp) }; return nil }()
				ivPi := func() any { if (ivNm == nil) { return -1 }; return xaBeWasmLhParamIdx(hps, ivNm, 0) }()
				if ((ivPi < 0) || (!(alTruthy(xaBeWasmVlhI64TyP(xaAirVDstType(nth(ivPi, hps))))))) {
					return unch
				} else {
					sc := xaBeWasmLhScanBlks(blks, lh, lh, le, bidx, ng, map[any]any{}, nil, nil, nil, 0)
					isWfh := xaAirVHasAttrP(xaAirBlkAttrs(hb), "lv-wfh")
					if (!(alTruthy(nth(0, sc)))) {
						return unch
					} else {
						defs := nth(1, sc)
						hpm := xaBeWasmLhAddParams(hps, map[any]any{})
						edges := xaBeWasmLhResolveLatch(blks, lh, le, alStr(xaAirBlkName(hb)), bidx)
						er := func() any { if (edges == nil) { return nil }; return xaBeWasmLhChkEdges(edges, ivPi, ivNm, hps, aff, hpm, 0) }()
						step := func() any { if (er == nil) { return 0 }; return alHead(er) }()
						invMap := func() any { if (er == nil) { return nil }; return alTail(er) }()
						limNorm := func() any {
							if ((!(invMap == nil)) && alEq(xaAirVOpTag(limOp), alSym("var"))) {
								lnm := alStr(xaAirVOpArg1(limOp))
								lap := alGet(aff, lnm)
								if ((!(lap == nil)) &&
									(alTail(lap) == 0) &&
									alTruthy(xaBeWasmLhInvP(alHead(lap), defs, hpm, invMap))) {
									nm := alHead(lap)
									if (!(alGet(valtbl, nm) == nil)) {
										return []any{alSym("var"), nm}
									} else if (!(alGet(valtbl, alSym(nm)) == nil)) {
										return []any{alSym("var"), alSym(nm)}
									} else {
										return limOp
									}
								} else {
									return limOp
								}
							} else {
								return limOp
							}
						}()
						limOk := alAnd(
							(!(invMap == nil)),
							func() any {
								return alOr(
									alAnd(
										alEq(xaAirVOpTag(limNorm), alSym("imm-i")),
										func() any {
											return alAnd(
												func() any { if alTruthy(leP) { return (xaAirVOpArg1(limNorm) >= -34359738368) }; return (xaAirVOpArg1(limNorm) > -34359738368) }(),
												func() any {
													return (xaAirVOpArg1(limNorm) <= 34359738368)
												},
											)
										},
									),
									func() any {
										return alAnd(
											alEq(xaAirVOpTag(limNorm), alSym("var")),
											func() any {
												return alAnd(
													xaBeWasmVlhI64TyP(xaAirVOpType(limNorm, valtbl)),
													func() any {
														return xaBeWasmLhInvP(alStr(xaAirVOpArg1(limNorm)), defs, hpm, invMap)
													},
												)
											},
										)
									},
								)
							},
						)
						if (!alTruthy(limOk)) {
							return unch
						} else {
							ivSym := xaAirVDstName(nth(ivPi, hps))
							trapOk := alAnd(
								(!(alTruthy(nth(3, sc)))),
								func() any {
									return alAnd(
										(!(alTruthy(nth(4, sc)))),
										func() any {
											return alOr(isWfh, func() any { return (!(alTruthy(nth(2, sc)))) })
										},
									)
								},
							)
							return xaBeWasmLhPlanLoop(
								blks,
								lh,
								le,
								bodyBi,
								bidx,
								allHs,
								ivSym,
								ivNm,
								limNorm,
								step,
								leP,
								trapOk,
								nth(5, sc),
								defs,
								hpm,
								invMap,
								valtbl,
								aff,
								sar3,
								vpPos,
								skip,
								vpSkip,
								lhoist,
								ghoist,
							)
						}
					}
				}
			}
		}
	}
}

// Run loop-invariant indexed bounds-check hoisting across all loops in `lend`.
// local
func xaBeWasmLhAllLoops(hs any, allHs any, blks any, lend any, bidx any, ng any, valtbl any, aff any, sar3 any, vpPos any, skip any, vpSkip any, lhoist any, ghoist any) any {
	if (hs == nil) {
		return []any{skip, vpSkip, lhoist, ghoist}
	} else {
		lh := alHead(hs)
		r := xaBeWasmLhOneLoop(
			blks,
			lh,
			alGet(lend, lh),
			allHs,
			bidx,
			ng,
			valtbl,
			aff,
			sar3,
			vpPos,
			skip,
			vpSkip,
			lhoist,
			ghoist,
		)
		return xaBeWasmLhAllLoops(
			alTail(hs),
			allHs,
			blks,
			lend,
			bidx,
			ng,
			valtbl,
			aff,
			sar3,
			vpPos,
			nth(0, r),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Map block name strings to block indices `0..nb-1`.
// local
func xaBeWasmLhBidx(blks any, bi any, nb any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		return xaBeWasmLhBidx(
			blks,
			alWrap((bi + 1)),
			nb,
			alPut(m, alStr(xaAirBlkName(xaAirVBlkAt(blks, bi))), bi),
		)
	}
}

// Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`.
func xaBeWasmLhoistScale(sc any, sh any, acc any) any {
	a0 := func() any { if (sh == 3) { return xaObjWasmOp(135, xaObjWasmI64Const(3, acc)) }; return acc }()
	if (sc == 1) {
		return a0
	} else if (sc == 2) {
		return xaObjWasmOp(134, xaObjWasmI64Const(1, a0))
	} else if (sc == 4) {
		return xaObjWasmOp(134, xaObjWasmI64Const(2, a0))
	} else {
		return xaObjWasmOp(134, xaObjWasmI64Const(3, a0))
	}
}

// Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`).
func xaBeWasmLhoistPushIvmax(ivOp any, limOp any, step any, leP any, fx_2 any, mc any, acc any) any {
	r0 := xaBeWasmOp(limOp, 126, nil, fx_2, mc, acc)
	a0 := func() any { if alTruthy(leP) { return alHead(r0) }; return xaObjWasmOp(125, xaObjWasmI64Const(1, alHead(r0))) }()
	if (step == 1) {
		return alCons(a0, alTail(r0))
	} else {
		r1 := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r0), a0)
		a1 := func() any { if alTruthy(leP) { return alHead(r1) }; return xaObjWasmOp(125, xaObjWasmI64Const(1, alHead(r1))) }()
		r2 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r1), a1)
		a2 := func() any {
			__th_1 := alHead(r2)
			__th_2 := xaObjWasmOp(125, __th_1)
			__th_3 := xaObjWasmI64Const((step - 1), __th_2)
			__th_4 := xaObjWasmOp(131, __th_3)
			return xaObjWasmOp(125, __th_4)
		}()
		return alCons(a2, alTail(r2))
	}
}

// Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`.
// local
func xaBeWasmLhoistEmitOne(ent any, fx_2 any, mc any, acc any) any {
	baseOp := []any{alSym("var"), nth(0, ent)}
	ivOp := []any{alSym("var"), nth(1, ent)}
	limOp := nth(2, ent)
	sc := nth(3, ent)
	sh := nth(4, ent)
	step := nth(5, ent)
	lo := nth(6, ent)
	hi := nth(7, ent)
	leP := nth(8, ent)
	span := (hi - lo)
	tb := alGet(fx_2, "tb")
	r0 := xaBeWasmOp(ivOp, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(limOp, 126, nil, fx_2, alTail(r0), alHead(r0))
	a1 := xaObjWasmIf(
		64,
		xaObjWasmOp(func() any { if alTruthy(leP) { return 87 }; return 83 }(), alHead(r1)),
	)
	rmx := xaBeWasmLhoistPushIvmax(ivOp, limOp, step, leP, fx_2, alTail(r1), a1)
	amx := xaObjWasmLocalTee(tb, alHead(rmx))
	r2 := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(rmx), amx)
	a2 := func() any {
		__th_1 := alHead(r2)
		__th_2 := xaObjWasmOp(125, __th_1)
		__th_3 := xaObjWasmI64Const(34359738368, __th_2)
		__th_4 := xaObjWasmOp(86, __th_3)
		__th_5 := xaBeWasmOobBr(__th_4)
		__th_6 := xaObjWasmLocalGet(tb, __th_5)
		__th_7 := xaObjWasmI64Const((9223372036854775807 - step), __th_6)
		__th_8 := xaObjWasmOp(85, __th_7)
		return xaBeWasmOobBr(__th_8)
	}()
	r4a := xaBeWasmOp(baseOp, 126, nil, fx_2, alTail(r2), a2)
	r4b := xaBeWasmOp(ivOp, 126, nil, fx_2, alTail(r4a), alHead(r4a))
	a4 := func() any {
		__th_1 := xaBeWasmLhoistScale(sc, sh, alHead(r4b))
		__th_2 := xaObjWasmOp(124, __th_1)
		__th_3 := xaObjWasmI64Const((lo - 4096), __th_2)
		__th_4 := xaObjWasmOp(124, __th_3)
		__th_5 := xaBeWasmChkLimitFx(span, fx_2, __th_4)
		return xaBeWasmOobBr(__th_5)
	}()
	r5 := xaBeWasmOp(baseOp, 126, nil, fx_2, alTail(r4b), a4)
	a6 := func() any {
		__th_1 := xaBeWasmLhoistScale(sc, sh, xaObjWasmLocalGet(tb, alHead(r5)))
		__th_2 := xaObjWasmOp(124, __th_1)
		__th_3 := xaObjWasmI64Const((lo - 4096), __th_2)
		__th_4 := xaObjWasmOp(124, __th_3)
		__th_5 := xaBeWasmChkLimitFx(span, fx_2, __th_4)
		__th_6 := xaBeWasmOobBr(__th_5)
		return xaObjWasmEnd(__th_6)
	}()
	return alCons(a6, alTail(r5))
}

// Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`.
// local
func xaBeWasmLhoistEmitList(hlst any, fx_2 any, mc any, acc any) any {
	if (hlst == nil) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmLhoistEmitOne(alHead(hlst), fx_2, mc, acc)
		return xaBeWasmLhoistEmitList(alTail(hlst), fx_2, alTail(r), alHead(r))
	}
}

// Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function.
func xaBeWasmMchkPlan(blks any, infos any, nb any, scfg any, ng any, valtbl any, vpPos any) any {
	preds := xaBeWasmSsyncPreds(infos, 0, nb, map[any]any{})
	lend := func() any { if (scfg == nil) { return map[any]any{} }; return nth(1, scfg) }()
	lhs := func() any { if ((scfg == nil) || (alLen(lend) == 0)) { return nil }; return mapKeys(lend) }()
	aff := xaBeWasmMchkAffBlks(blks, 0, nb, map[any]any{})
	sar3 := func() any { if (lhs == nil) { return map[any]any{} }; return xaBeWasmLhSar3Blks(blks, 0, nb, aff, map[any]any{}) }()
	lhR := func() any {
		if (lhs == nil) {
			return []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}}
		} else {
			return xaBeWasmLhAllLoops(
				lhs,
				lhs,
				blks,
				lend,
				xaBeWasmLhBidx(blks, 0, nb, map[any]any{}),
				ng,
				valtbl,
				aff,
				sar3,
				vpPos,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
		}
	}()
	res := xaBeWasmMchkBlks(
		blks,
		0,
		nb,
		preds,
		lend,
		map[any]any{},
		nth(0, lhR),
		map[any]any{},
		ng,
		valtbl,
		aff,
	)
	vlh := xaBeWasmVlhPlan(blks, nb, scfg, ng, valtbl, aff)
	sp0 := alTail(res)
	sp1 := func() any { if (alLen(nth(1, lhR)) > 0) { return alPut(sp0, "vp-skip", nth(1, lhR)) }; return sp0 }()
	sp2 := func() any { if (alLen(nth(2, lhR)) > 0) { return alPut(sp1, "lhoist", nth(2, lhR)) }; return sp1 }()
	sp3 := func() any { if (alLen(nth(3, lhR)) > 0) { return alPut(sp2, "ghoist", nth(3, lhR)) }; return sp2 }()
	sp4 := func() any { if (alLen(vlh) > 0) { return alPut(sp3, "vlh", vlh) }; return sp3 }()
	sp5 := func() any { if (alLen(aff) > 0) { return alPut(sp4, "aff", aff) }; return sp4 }()
	return alCons(alHead(res), sp5)
}

// True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls.
func xaBeWasmInlineMemP(bi any, fx_2 any, mc any) any {
	return alAnd(
		(!(alTruthy(xaBeWasmO(mc, "compact")))),
		func() any {
			return alAnd(
				(!(alTruthy(alGet(fx_2, "rt-p")))),
				func() any {
					return alOr(
						func() any {
							ilb := alGet(fx_2, "in-loop-blks")
							return ((!(ilb == nil)) && (!(alGet(ilb, bi) == nil)))
						}(),
						func() any {
							return alAnd(
								alGet(fx_2, "use-tlim8"),
								func() any {
									return func() any {
										scfg := alGet(fx_2, "scfg")
										return ((!(scfg == nil)) &&
											(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(nth(0, scfg), bi)), "cold")))))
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

// Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active.
func xaBeWasmChkLimitFx(nb any, fx_2 any, acc any) any {
	if ((nb == 8) && alTruthy(alGet(fx_2, "use-tlim8"))) {
		return xaObjWasmOp(86, xaObjWasmLocalGet(alGet(fx_2, "tlim8"), acc))
	} else {
		return xaBeWasmChkLimit(nb, xaBeWasmGLim(nb), acc)
	}
}

// Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`).
func xaBeWasmAddrInline(base any, off any, nb any, fx_2 any, mc any, acc any) any {
	ta := alGet(fx_2, "ta")
	if alTruthy(xaBeWasmBiasP(off)) {
		r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
		return alCons(func() any {
			__th_1 := alHead(r0)
			__th_2 := xaObjWasmI64Const((xaAirVOpArg1(off) - 4096), __th_1)
			__th_3 := xaObjWasmOp(124, __th_2)
			__th_4 := xaObjWasmLocalTee(ta, __th_3)
			__th_5 := xaBeWasmChkLimitFx(nb, fx_2, __th_4)
			__th_6 := xaBeWasmOobBr(__th_5)
			__th_7 := xaObjWasmLocalGet(ta, __th_6)
			return xaObjWasmOp(167, __th_7)
		}(), alTail(r0))
	} else {
		r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
		r1 := func() any {
			if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
				return r0
			} else {
				ro := xaBeWasmOp(off, 126, nil, fx_2, alTail(r0), alHead(r0))
				return alCons(alCons(124, alHead(ro)), alTail(ro))
			}
		}()
		return alCons(func() any {
			__th_1 := alHead(r1)
			__th_2 := xaObjWasmLocalTee(ta, __th_1)
			__th_3 := xaObjWasmI64Const(4096, __th_2)
			__th_4 := xaObjWasmOp(125, __th_3)
			__th_5 := xaBeWasmChkLimitFx(nb, fx_2, __th_4)
			__th_6 := xaBeWasmOobBr(__th_5)
			__th_7 := xaObjWasmLocalGet(ta, __th_6)
			return xaObjWasmOp(167, __th_7)
		}(), alTail(r1))
	}
}

// Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset.
func xaBeWasmAddrxInline(base any, idx any, scale any, off any, nb any, fx_2 any, mc any, acc any) any {
	ta := alGet(fx_2, "ta")
	r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(idx, 126, nil, fx_2, alTail(r0), alHead(r0))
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
			rs := xaBeWasmOp(scale, 126, nil, fx_2, alTail(r1), alHead(r1))
			return alCons(alCons(126, alHead(rs)), alTail(rs))
		}
	}()
	a2 := alCons(124, alHead(r2))
	if alTruthy(xaBeWasmBiasP(off)) {
		return alCons(func() any {
			__th_1 := a2
			__th_2 := xaObjWasmI64Const((xaAirVOpArg1(off) - 4096), __th_1)
			__th_3 := xaObjWasmOp(124, __th_2)
			__th_4 := xaObjWasmLocalTee(ta, __th_3)
			__th_5 := xaBeWasmChkLimitFx(nb, fx_2, __th_4)
			__th_6 := xaBeWasmOobBr(__th_5)
			__th_7 := xaObjWasmLocalGet(ta, __th_6)
			return xaObjWasmOp(167, __th_7)
		}(), alTail(r2))
	} else {
		r3 := func() any {
			if (alEq(xaAirVOpTag(off), alSym("imm-i")) && (xaAirVOpArg1(off) == 0)) {
				return alCons(a2, alTail(r2))
			} else {
				ro := xaBeWasmOp(off, 126, nil, fx_2, alTail(r2), a2)
				return alCons(alCons(124, alHead(ro)), alTail(ro))
			}
		}()
		return alCons(func() any {
			__th_1 := alHead(r3)
			__th_2 := xaObjWasmLocalTee(ta, __th_1)
			__th_3 := xaObjWasmI64Const(4096, __th_2)
			__th_4 := xaObjWasmOp(125, __th_3)
			__th_5 := xaBeWasmChkLimitFx(nb, fx_2, __th_4)
			__th_6 := xaBeWasmOobBr(__th_5)
			__th_7 := xaObjWasmLocalGet(ta, __th_6)
			return xaObjWasmOp(167, __th_7)
		}(), alTail(r3))
	}
}

// Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops).
// local
func xaBeWasmUncheckedAddr(base any, k any, fx_2 any, mc any, acc any) any {
	r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
	a1 := xaObjWasmOp(167, alHead(r0))
	return alCons(func() any { if ((k >= 0) && (k <= 4096)) { return a1 }; return xaObjWasmOp(106, xaObjWasmI32Const(k, a1)) }(), alTail(r0))
}

// Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`.
// local
func xaBeWasmUncheckedMoff(k any) any {
	if ((k >= 0) && (k <= 4096)) {
		return k
	} else {
		return 0
	}
}

// Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
// Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
// local
func xaBeWasmUncheckedAddrx(base any, idx any, scale any, k any, fx_2 any, mc any, acc any) any {
	bm := alGet(fx_2, "b32-map")
	bl := func() any { if ((!(bm == nil)) && alEq(xaAirVOpTag(base), alSym("var"))) { return alGet(bm, alStr(xaAirVOpArg1(base))) }; return nil }()
	r0 := func() any {
		if (!(bl == nil)) {
			return alCons(xaObjWasmLocalGet(bl, acc), mc)
		} else {
			rb := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
			return alCons(xaObjWasmOp(167, alHead(rb)), alTail(rb))
		}
	}()
	il := func() any { if ((!(bm == nil)) && alEq(xaAirVOpTag(idx), alSym("var"))) { return alGet(bm, alStr(xaAirVOpArg1(idx))) }; return nil }()
	r1 := func() any {
		if (!(il == nil)) {
			return alCons(xaObjWasmLocalGet(il, alHead(r0)), alTail(r0))
		} else {
			ri := xaBeWasmOp(idx, 126, nil, fx_2, alTail(r0), alHead(r0))
			return alCons(xaObjWasmOp(167, alHead(ri)), alTail(ri))
		}
	}()
	a1 := alHead(r1)
	sk := func() any { if alEq(xaAirVOpTag(scale), alSym("imm-i")) { return xaAirVOpArg1(scale) }; return 0 }()
	a2 := func() any {
		if (sk == 1) {
			return a1
		} else if (sk == 2) {
			return xaObjWasmOp(116, xaObjWasmI32Const(1, a1))
		} else if (sk == 4) {
			return xaObjWasmOp(116, xaObjWasmI32Const(2, a1))
		} else if (sk == 8) {
			return xaObjWasmOp(116, xaObjWasmI32Const(3, a1))
		} else {
			return xaObjWasmOp(108, xaObjWasmI32Const(sk, a1))
		}
	}()
	a3 := xaObjWasmOp(106, a2)
	return alCons(func() any { if ((k >= 0) && (k <= 4096)) { return a3 }; return xaObjWasmOp(106, xaObjWasmI32Const(k, a3)) }(), alTail(r1))
}

// Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`.
// local
func xaBeWasmSpanAddr(base any, kMin any, span any, fx_2 any, mc any, acc any) any {
	ta := alGet(fx_2, "ta")
	r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
	a1 := func() any {
		__th_1 := alHead(r0)
		__th_2 := xaObjWasmI64Const((kMin - 4096), __th_1)
		__th_3 := xaObjWasmOp(124, __th_2)
		__th_4 := xaObjWasmLocalTee(ta, __th_3)
		__th_5 := xaBeWasmChkLimitFx(span, fx_2, __th_4)
		__th_6 := xaBeWasmOobBr(__th_5)
		__th_7 := xaObjWasmLocalGet(ta, __th_6)
		return xaObjWasmOp(167, __th_7)
	}()
	return alCons(a1, alTail(r0))
}

// Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`.
// local
func xaBeWasmSpanAddrx(base any, idx any, scale any, kMin any, span any, fx_2 any, mc any, acc any) any {
	ta := alGet(fx_2, "ta")
	r0 := xaBeWasmOp(base, 126, nil, fx_2, mc, acc)
	r1 := xaBeWasmOp(idx, 126, nil, fx_2, alTail(r0), alHead(r0))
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
			rs := xaBeWasmOp(scale, 126, nil, fx_2, alTail(r1), alHead(r1))
			return alCons(alCons(126, alHead(rs)), alTail(rs))
		}
	}()
	a2 := func() any {
		__th_1 := alCons(124, alHead(r2))
		__th_2 := xaObjWasmI64Const((kMin - 4096), __th_1)
		__th_3 := xaObjWasmOp(124, __th_2)
		__th_4 := xaObjWasmLocalTee(ta, __th_3)
		__th_5 := xaBeWasmChkLimitFx(span, fx_2, __th_4)
		__th_6 := xaBeWasmOobBr(__th_5)
		__th_7 := xaObjWasmLocalGet(ta, __th_6)
		return xaObjWasmOp(167, __th_7)
	}()
	return alCons(a2, alTail(r2))
}

// Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops.
func xaBeWasmEmitLoadOpt(ins any, bi any, ii any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx_2)
	mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
	off := func() any { if pairp(alTail(rest)) { return nth(1, rest) }; return []any{alSym("imm-i"), 0} }()
	key := alWrap((alWrap((bi * 4294967296)) + ii))
	skip := alGet(fx_2, "mchk-skip")
	spans := alGet(fx_2, "mchk-span")
	if ((!(skip == nil)) && (!(alGet(skip, key) == nil))) {
		k := xaAirVOpArg1(off)
		r := xaBeWasmUncheckedAddr(nth(0, rest), k, fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
		return alCons(xaBeWasmSetPre(
			dn,
			sk,
			xaBeWasmMemVt(mty),
			fx_2,
			xaBeWasmLoadTyO(mty, xaBeWasmUncheckedMoff(k), alHead(r)),
		), alTail(r))
	} else if ((!(spans == nil)) && (!(alGet(spans, key) == nil))) {
		sp := alGet(spans, key)
		r := xaBeWasmSpanAddr(nth(0, rest), alHead(sp), alTail(sp), fx_2, mc, xaBeWasmSlotPre(sk, fx_2, acc))
		mo := (4096 + (xaAirVOpArg1(off) - alHead(sp)))
		return alCons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, mo, alHead(r))), alTail(r))
	} else if alTruthy(xaBeWasmInlineMemP(bi, fx_2, mc)) {
		r := xaBeWasmAddrInline(
			nth(0, rest),
			off,
			xaBeWasmMemWidth(mty),
			fx_2,
			mc,
			xaBeWasmSlotPre(sk, fx_2, acc),
		)
		return alCons(xaBeWasmSetPre(
			dn,
			sk,
			xaBeWasmMemVt(mty),
			fx_2,
			xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), alHead(r)),
		), alTail(r))
	} else {
		return xaBeWasmEmitLoad(ins, fx_2, mc, acc)
	}
}

// Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops.
func xaBeWasmEmitStoreOpt(ins any, bi any, ii any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	off := nth(1, rest)
	vop := nth(2, rest)
	mty := func() any { if (ty == nil) { return xaBeWasmOpty(vop, fx_2) }; return ty }()
	key := alWrap((alWrap((bi * 4294967296)) + ii))
	skip := alGet(fx_2, "mchk-skip")
	if ((!(skip == nil)) &&
		(!(alGet(skip, key) == nil)) &&
		(!(alTruthy(xaBeWasmO(mc, "compact")) &&
			(xaBeWasmMemVt(mty) == 126) &&
			(xaBeWasmMemWidth(mty) == 8) &&
			(!(xaBeWasmSt64OffStub(xaAirVOpArg1(off)) == nil))))) {
		k := xaAirVOpArg1(off)
		r0 := xaBeWasmUncheckedAddr(nth(0, rest), k, fx_2, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx_2, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmUncheckedMoff(k), alHead(r1)), alTail(r1))
	} else if alTruthy(xaBeWasmInlineMemP(bi, fx_2, mc)) {
		r0 := xaBeWasmAddrInline(nth(0, rest), off, xaBeWasmMemWidth(mty), fx_2, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx_2, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), alHead(r1)), alTail(r1))
	} else {
		return xaBeWasmEmitStore(ins, fx_2, mc, acc)
	}
}

// Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops.
func xaBeWasmEmitLoadxOpt(ins any, bi any, ii any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	d := alHead(xaAirInstDsts(ins))
	dn := xaAirVDstName(d)
	sk := xaBeWasmSlotOf(dn, fx_2)
	mty := func() any { if (ty == nil) { return xaBeWasmTyname(xaAirVDstType(d)) }; return ty }()
	off := func() any { if (xaListLen(rest) >= 4) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
	key := alWrap((alWrap((bi * 4294967296)) + ii))
	skip := alGet(fx_2, "mchk-skip")
	spans := alGet(fx_2, "mchk-span")
	if ((!(skip == nil)) && (!(alGet(skip, key) == nil))) {
		k := xaAirVOpArg1(off)
		r := xaBeWasmUncheckedAddrx(
			nth(0, rest),
			nth(1, rest),
			nth(2, rest),
			k,
			fx_2,
			mc,
			xaBeWasmSlotPre(sk, fx_2, acc),
		)
		return alCons(xaBeWasmSetPre(
			dn,
			sk,
			xaBeWasmMemVt(mty),
			fx_2,
			xaBeWasmLoadTyO(mty, xaBeWasmUncheckedMoff(k), alHead(r)),
		), alTail(r))
	} else if ((!(spans == nil)) && (!(alGet(spans, key) == nil))) {
		sp := alGet(spans, key)
		r := xaBeWasmSpanAddrx(
			nth(0, rest),
			nth(1, rest),
			nth(2, rest),
			alHead(sp),
			alTail(sp),
			fx_2,
			mc,
			xaBeWasmSlotPre(sk, fx_2, acc),
		)
		mo := (4096 + (xaAirVOpArg1(off) - alHead(sp)))
		return alCons(xaBeWasmSetPre(dn, sk, xaBeWasmMemVt(mty), fx_2, xaBeWasmLoadTyO(mty, mo, alHead(r))), alTail(r))
	} else if alTruthy(xaBeWasmInlineMemP(bi, fx_2, mc)) {
		r := xaBeWasmAddrxInline(
			nth(0, rest),
			nth(1, rest),
			nth(2, rest),
			off,
			xaBeWasmMemWidth(mty),
			fx_2,
			mc,
			xaBeWasmSlotPre(sk, fx_2, acc),
		)
		return alCons(xaBeWasmSetPre(
			dn,
			sk,
			xaBeWasmMemVt(mty),
			fx_2,
			xaBeWasmLoadTyO(mty, xaBeWasmMoff(off), alHead(r)),
		), alTail(r))
	} else {
		return xaBeWasmEmitLoadxDiet(ins, fx_2, mc, acc)
	}
}

// Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops.
func xaBeWasmEmitStorexOpt(ins any, bi any, ii any, fx_2 any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	ty := xaBeWasmImmType(args)
	rest := func() any { if (ty == nil) { return args }; return alTail(args) }()
	n := xaListLen(rest)
	vop := nth(alWrap((n - 1)), rest)
	off := func() any { if (n >= 5) { return nth(3, rest) }; return []any{alSym("imm-i"), 0} }()
	mty := func() any { if (ty == nil) { return xaBeWasmOpty(vop, fx_2) }; return ty }()
	key := alWrap((alWrap((bi * 4294967296)) + ii))
	skip := alGet(fx_2, "mchk-skip")
	if ((!(skip == nil)) && (!(alGet(skip, key) == nil))) {
		k := xaAirVOpArg1(off)
		r0 := xaBeWasmUncheckedAddrx(nth(0, rest), nth(1, rest), nth(2, rest), k, fx_2, mc, acc)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx_2, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmUncheckedMoff(k), alHead(r1)), alTail(r1))
	} else if alTruthy(xaBeWasmInlineMemP(bi, fx_2, mc)) {
		r0 := xaBeWasmAddrxInline(
			nth(0, rest),
			nth(1, rest),
			nth(2, rest),
			off,
			xaBeWasmMemWidth(mty),
			fx_2,
			mc,
			acc,
		)
		r1 := xaBeWasmOp(vop, xaBeWasmMemVt(mty), nil, fx_2, alTail(r0), alHead(r0))
		return alCons(xaBeWasmStoreTyO(mty, xaBeWasmMoff(off), alHead(r1)), alTail(r1))
	} else {
		return xaBeWasmEmitStorexDiet(ins, fx_2, mc, acc)
	}
}

// Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
// Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
func xaBeWasmEmitCallInline(ins any, bi any, fx_2 any, mc any, acc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	nm := xaAirVCalleeName(args)
	ds := xaAirInstDsts(ins)
	vwP := alEqual(nm, "rt_w1d_vec_writable")
	inP := alEqual(nm, "rt_w1d_in_nursery")
	if (alEqual(op, "call.rt") &&
		(alTruthy(vwP) || alTruthy(inP)) &&
		(xaListLen(args) == 2) &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		(!(alTruthy(xaBeWasmO(mc, "compact")))) &&
		(!(alTruthy(alGet(fx_2, "rt-p"))))) {
		ta := alGet(fx_2, "ta")
		tb := alGet(fx_2, "tb")
		b0 := xaBeWasmTcBase()
		ns := (b0 + nth(0, xaAirTcSlotInfo("nursery-start")))
		ab := (b0 + nth(0, xaAirTcSlotInfo("arena-base")))
		ne := (b0 + nth(0, xaAirTcSlotInfo("nursery-end")))
		ad := (b0 + nth(0, xaAirTcSlotInfo("arena-depth")))
		os := (b0 + nth(0, xaAirTcSlotInfo("old-start")))
		ob := (b0 + nth(0, xaAirTcSlotInfo("old-bump")))
		r0 := xaBeWasmOp(nth(1, args), 126, nil, fx_2, mc, acc)
		aNur := xaBeWasmAsm(
			alHead(r0),
			ltee(ta),
			i32(ns),
			mem(41, 3, 0),
			op(90),
			lget(ta),
			i32(ab),
			mem(41, 3, 0),
			ltee(tb),
			op(90),
			op(113),
			lget(ta),
			i32(ne),
			mem(41, 3, 0),
			op(84),
			op(113),
		)
		aRes := func() any {
			if alTruthy(inP) {
				return xaObjWasmOp(173, aNur)
			} else {
				return xaBeWasmAsm(
					aNur,
					if_(126),
					i64(1),
					else_(),
					lget(tb),
					i32(ad),
					mem(41, 3, 0),
					op(132),
					op(80),
					lget(ta),
					i32(os),
					mem(41, 3, 0),
					op(90),
					op(113),
					lget(ta),
					i32(ob),
					mem(41, 3, 0),
					op(84),
					op(113),
					op(173),
					end(),
				)
			}
		}()
		return alCons(xaBeWasmSet(xaAirVDstName(alHead(ds)), 126, fx_2, aRes), alTail(r0))
	} else {
		return nil
	}
}

// Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`.
// local
func xaBeWasmQNeedList(xs any, d any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaBeWasmQNeedList(alTail(xs), d, alCons(alCons(alWrap((d + 1)), alHead(xs)), stk))
	}
}

// Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward.
// local
func xaBeWasmQNeedVec(xs any, k any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaBeWasmQNeedVec(alTail(xs), alWrap((k + 1)), alCons(alCons(k, alHead(xs)), stk))
	}
}

// Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed).
func xaBeWasmQVecFill(revElems any, d any, i any, rest any) any {
	if (revElems == nil) {
		return rest
	} else {
		return xaBeWasmQVecFill(
			alTail(revElems),
			d,
			alWrap((i - 1)),
			alCons([]any{alSym("visit"), alWrap((d + 1)), alHead(revElems)}, alCons([]any{alSym("vset"), d, i}, rest)),
		)
	}
}

// Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity.
func xaBeWasmQCheckCap(nslots any, mc any) any {
	need := alWrap((8 * alWrap((nslots + 2))))
	avail := alWrap((alWrap((xaBeWasmShadowHi(mc) - xaBeWasmShadowSoftMc(mc))) - 16384))
	if (need > avail) {
		panic(alCat("unsupported on wasm32: quoted literal requires ", alStr(nslots), " startup shadow slots (exceeds shadow stack capacity)"))
	} else {
		return true
	}
}

// Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`.
// local
func xaBeWasmQNeedLoop(stk any, mx any) any {
	if (stk == nil) {
		return mx
	} else {
		top := alHead(stk)
		d := alHead(top)
		qv := alTail(top)
		rem := alTail(stk)
		mx1 := func() any { if (alWrap((d + 1)) > mx) { return alWrap((d + 1)) }; return mx }()
		if (pairp(qv) && alEq(alHead(qv), alSym("__xa_vec_lit"))) {
			if (!alTruthy(xaAirProperListP(alTail(qv)))) {
				panic("Malformed vector literal: improper argument list")
			} else {
				n := xaListLen(alTail(qv))
				if (n >= 32) {
					mx2 := func() any { if (alWrap((d + 2)) > mx1) { return alWrap((d + 2)) }; return mx1 }()
					return xaBeWasmQNeedLoop(xaBeWasmQNeedList(alTail(qv), d, rem), mx2)
				} else {
					need := alWrap((alWrap((d + n)) + 1))
					mx2 := func() any { if (need > mx1) { return need }; return mx1 }()
					return xaBeWasmQNeedLoop(xaBeWasmQNeedVec(alTail(qv), alWrap((d + 1)), rem), mx2)
				}
			}
		} else if (pairp(qv) && alEq(alHead(qv), alSym("__xa_map_lit"))) {
			return xaBeWasmQNeedLoop(alCons(alCons(alWrap((d + 1)), alTail(qv)), rem), mx1)
		} else if pairp(qv) {
			sp := xaQpairSplit(qv, nil)
			return xaBeWasmQNeedLoop(alCons(alCons(d, alTail(sp)), xaBeWasmQNeedList(alHead(sp), d, rem)), mx1)
		} else {
			return xaBeWasmQNeedLoop(rem, mx1)
		}
	}
}

// Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`.
func xaBeWasmQNeedSlots(quos any) any {
	return xaBeWasmQNeedAll(quos, 16)
}

// Accumulate peak shadow-slot count across quote entries `quos` into `mx`.
// local
func xaBeWasmQNeedAll(quos any, mx any) any {
	if (quos == nil) {
		return mx
	} else {
		return xaBeWasmQNeedAll(alTail(quos), xaBeWasmQNeedLoop([]any{alCons(0, alTail(alHead(quos)))}, mx))
	}
}

// Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
// `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
// local
func xaBeWasmQsSrcWord(lbl any, tag any, st any) any {
	hit := alGet(alAt(st, 1), lbl)
	if (hit == nil) {
		idx := alAt(st, 3)
		if (idx >= 536870912) {
			panic("xa-be-wasm-qs: source table exceeds 29-bit index limit")
		} else {
			st1 := alPut(alPut(alPut(st, 1, alPut(alAt(st, 1), lbl, idx)), 2, alCons(lbl, alAt(st, 2))), 3, alWrap((idx + 1)))
			return alCons((alWrap(alShl(idx, 3)) | tag), st1)
		}
	} else {
		return alCons((alWrap(alShl(hit, 3)) | tag), st)
	}
}

// Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes.
// local
func xaBeWasmQsWideWord(x any, st any) any {
	hit := alGet(alAt(st, 4), x)
	if (!(hit == nil)) {
		return xaBeWasmQsSrcWord(hit, 2, st)
	} else {
		wi := alAt(st, 6)
		lbl := xaObjSym("xqw_", wi, alAt(st, 0))
		st1 := alPut(alPut(alPut(st, 4, alPut(alAt(st, 4), x, lbl)), 5, alCons(alCons(lbl, (x * 8)), alAt(st, 5))), 6, alWrap((wi + 1)))
		return xaBeWasmQsSrcWord(lbl, 2, st1)
	}
}

// Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`.
// local
func xaBeWasmQsF64Word(x any, st any) any {
	bits := xaBeA64F64ToBits(x)
	hit := alGet(alAt(st, 7), bits)
	if (!(hit == nil)) {
		return xaBeWasmQsSrcWord(hit, 5, st)
	} else {
		fi := alAt(st, 9)
		lbl := xaObjSym("xbw_qsf64_", fi, alAt(st, 0))
		st1 := alPut(alPut(alPut(st, 7, alPut(alAt(st, 7), bits, lbl)), 8, alCons(alCons(lbl, bits), alAt(st, 8))), 9, alWrap((fi + 1)))
		return xaBeWasmQsSrcWord(lbl, 5, st1)
	}
}

// Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`.
// local
func xaBeWasmQsEncAtom(x any, st any) any {
	if (x == nil) {
		return alCons(7, st)
	} else if f64p(x) {
		return xaBeWasmQsF64Word(x, st)
	} else if numberp(x) {
		if ((x >= -268435456) && (x <= 268435455)) {
			w0 := alWrap((x * 8))
			return alCons(func() any { if (w0 < 0) { return (w0 + 4294967296) }; return w0 }(), st)
		} else if alTruthy(xaBeA64FixnumFits(x)) {
			return xaBeWasmQsWideWord(x, st)
		} else {
			pr := xaCmodInternBig(alStr(x), alAt(st, 0))
			return xaBeWasmQsSrcWord(xaObjSym("xbig_", alHead(pr), alTail(pr)), 2, alPut(st, 0, alTail(pr)))
		}
	} else if stringp(x) {
		if (alLen(x) == 0) {
			return xaBeWasmQsSrcWord("rt_val_empty_str", 2, st)
		} else {
			pr := xaCmodInternStr(x, alAt(st, 0))
			return xaBeWasmQsSrcWord(xaObjSym("xstr_", alHead(pr), alTail(pr)), 4, alPut(st, 0, alTail(pr)))
		}
	} else {
		low := stringDowncase(alStr(x))
		if alEqual(low, "t") {
			return xaBeWasmQsSrcWord("rt_val_t", 2, st)
		} else {
			pr := xaCmodInternSym(low, alAt(st, 0))
			return xaBeWasmQsSrcWord(xaObjSym("xsym_", alHead(pr), alTail(pr)), 2, alPut(st, 0, alTail(pr)))
		}
	}
}

// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
func xaBeWasmQsPushCell(carW any, cdrW any, acc any) any {
	if (cdrW < 268435456) {
		return alCons(bytesU64((carW | alWrap(alShl(cdrW, 32)))), acc)
	} else {
		return alCons(bytesU32(cdrW), alCons(bytesU32(carW), acc))
	}
}

// Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`.
// local
func xaBeWasmQsInternPair(carW any, cdrW any, st any) any {
	fastP := ((carW < 1073741824) && (cdrW < 1073741824))
	k := func() any { if alTruthy(fastP) { return (alWrap(alShl(carW, 30)) | cdrW) }; return ((carW * 4294967296) + cdrW) }()
	slot := func() any { if alTruthy(fastP) { return 10 }; return 11 }()
	tbl := alAt(st, slot)
	hit := alGet(tbl, k)
	if (!(hit == nil)) {
		return alCons((alWrap(alShl(hit, 3)) | 1), st)
	} else {
		idx := alAt(st, 13)
		if (idx >= 536870912) {
			panic("xa-be-wasm-qs: static DAG exceeds 29-bit cell limit")
		} else {
			b1 := xaBeWasmQsPushCell(carW, cdrW, alAt(st, 12))
			st1 := alPut(alPut(alPut(st, slot, alPut(tbl, k, idx)), 12, b1), 13, alWrap((idx + 1)))
			return alCons((alWrap(alShl(idx, 3)) | 1), st1)
		}
	}
}

// Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`.
// local
func xaBeWasmQsHcLoop(stk any, wStk any, st any) any {
	if (stk == nil) {
		return alCons(alShr(alHead(wStk), 3), st)
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		if (alHead(top) == 0) {
			x := alTail(top)
			if pairp(x) {
				return xaBeWasmQsHcLoop(
					alCons(alCons(0, alHead(x)), alCons(alCons(0, alTail(x)), alCons(alCons(1, nil), rem))),
					wStk,
					st,
				)
			} else {
				r := xaBeWasmQsEncAtom(x, st)
				return xaBeWasmQsHcLoop(rem, alCons(alHead(r), wStk), alTail(r))
			}
		} else {
			cdrW := alHead(wStk)
			carW := alHead(alTail(wStk))
			r := xaBeWasmQsInternPair(carW, cdrW, st)
			return xaBeWasmQsHcLoop(rem, alCons(alHead(r), alTail(alTail(wStk))), alTail(r))
		}
	}
}

// Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`.
// local
func xaBeWasmQsImagesLoop(sq any, rootsRev any, st any) any {
	if (sq == nil) {
		return alCons(reverse(rootsRev), st)
	} else {
		ent := alHead(sq)
		r := xaBeWasmQsHcLoop([]any{alCons(0, alTail(ent))}, nil, st)
		return xaBeWasmQsImagesLoop(alTail(sq), alCons(alCons(alHead(ent), alHead(r)), rootsRev), alTail(r))
	}
}

// Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`.
// local
func xaBeWasmQsWideItems(ws any, acc any) any {
	if (ws == nil) {
		return acc
	} else {
		w := alHead(ws)
		return xaBeWasmQsWideItems(
			alTail(ws),
			alCons([]any{48, xaQsWordBytes(alTail(w))}, alCons([]any{0, alHead(w)}, acc)),
		)
	}
}

// Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`.
// local
func xaBeWasmQsF64Items(fs any, acc any) any {
	if (fs == nil) {
		return acc
	} else {
		f := alHead(fs)
		return xaBeWasmQsF64Items(
			alTail(fs),
			alCons([]any{46, alTail(f)}, alCons([]any{46, 4312}, alCons([]any{0, alHead(f)}, alCons([]any{50}, acc)))),
		)
	}
}

// Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`.
// local
func xaBeWasmQsRootItems(roots any, mod any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		r := alHead(roots)
		return xaBeWasmQsRootItems(
			alTail(roots),
			mod,
			alCons([]any{47, xaObjSym("xq_", alHead(r), mod)}, alCons([]any{46, alWrap((alWrap((alTail(r) * 24)) + 1))}, acc)),
		)
	}
}

// Build Wasm32 static-quote DAG plan for live quotes `lquos`.
// Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
func xaBeWasmQsBuild(lquos any, mc any) any {
	sq := xaQsStaticQuos(lquos, nil)
	if (sq == nil) {
		return []any{lquos, nil, nil, 0, 0, mc}
	} else {
		sqm := xaBeWasmQsQidMap(sq, map[any]any{})
		equos := xaQsEagerQuos(lquos, sqm, nil)
		st0 := []any{
			alGet(mc, "cmod"),
			map[any]any{},
			nil,
			0,
			map[any]any{},
			nil,
			0,
			map[any]any{},
			nil,
			0,
			map[any]any{},
			map[any]any{},
			nil,
			0,
		}
		res := xaBeWasmQsImagesLoop(sq, nil, st0)
		roots := alHead(res)
		st := alTail(res)
		mod := alAt(st, 0)
		ncells := alAt(st, 13)
		nroots := xaListLen(roots)
		bssBytes := (alWrap((alWrap((ncells * 24)) + 15)) & -16)
		packed := bytesConcat(reverse(alAt(st, 12)))
		qbss := []any{[]any{49, bssBytes}, []any{0, "xa_qs_cells"}, []any{51}}
		qdata := func() any {
			__th_1 := []any{[]any{50}}
			__th_2 := xaBeWasmQsWideItems(reverse(alAt(st, 5)), __th_1)
			__th_3 := xaBeWasmQsF64Items(reverse(alAt(st, 8)), __th_2)
			__th_4 := alCons([]any{50}, __th_3)
			__th_5 := alCons([]any{0, "xa_qs_src"}, __th_4)
			__th_6 := xaQsSrcItems(reverse(alAt(st, 2)), __th_5)
			__th_7 := alCons([]any{0, "xa_qs_roots"}, __th_6)
			__th_8 := xaBeWasmQsRootItems(roots, mod, __th_7)
			__th_9 := alCons([]any{0, "xqp_all"}, __th_8)
			return alCons([]any{48, packed}, __th_9)
		}()
		return []any{equos, qbss, qdata, ncells, nroots, alPut(mc, "cmod", mod)}
	}
}

// Build QID lookup map for static quote entries `sq`.
// local
func xaBeWasmQsQidMap(sq any, m any) any {
	if (sq == nil) {
		return m
	} else {
		return xaBeWasmQsQidMap(alTail(sq), alPut(m, alHead(alHead(sq)), true))
	}
}

// Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
// Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
// local
func xaBeWasmQsUnpackField(srcOff any, dstOff any, acc any) any {
	__th_1 := acc
	__th_2 := xaObjWasmLocalGet(6, __th_1)
	__th_3 := xaObjWasmLocalGet(1, __th_2)
	__th_4 := xaObjWasmMem(40, 2, srcOff, __th_3)
	__th_5 := xaObjWasmLocalTee(7, __th_4)
	__th_6 := xaObjWasmI32Const(7, __th_5)
	__th_7 := xaObjWasmOp(113, __th_6)
	__th_8 := xaObjWasmLocalTee(8, __th_7)
	__th_9 := xaObjWasmI32Const(1, __th_8)
	__th_10 := xaObjWasmOp(70, __th_9)
	__th_11 := xaObjWasmIf(126, __th_10)
	__th_12 := xaObjWasmLocalGet(0, __th_11)
	__th_13 := xaObjWasmLocalGet(7, __th_12)
	__th_14 := xaObjWasmI32Const(3, __th_13)
	__th_15 := xaObjWasmOp(118, __th_14)
	__th_16 := xaObjWasmI32Const(24, __th_15)
	__th_17 := xaObjWasmOp(108, __th_16)
	__th_18 := xaObjWasmOp(106, __th_17)
	__th_19 := xaObjWasmOp(173, __th_18)
	__th_20 := xaObjWasmI64Const(1, __th_19)
	__th_21 := xaObjWasmOp(132, __th_20)
	__th_22 := xaObjWasmElse(__th_21)
	__th_23 := xaObjWasmLocalGet(8, __th_22)
	__th_24 := xaObjWasmI32Const(2, __th_23)
	__th_25 := xaObjWasmOp(70, __th_24)
	__th_26 := xaObjWasmIf(126, __th_25)
	__th_27 := xaObjWasmLocalGet(3, __th_26)
	__th_28 := xaObjWasmLocalGet(7, __th_27)
	__th_29 := xaObjWasmI32Const(-8, __th_28)
	__th_30 := xaObjWasmOp(113, __th_29)
	__th_31 := xaObjWasmOp(106, __th_30)
	__th_32 := xaObjWasmMem(40, 2, 0, __th_31)
	__th_33 := xaObjWasmMem(41, 3, 0, __th_32)
	__th_34 := xaObjWasmElse(__th_33)
	__th_35 := xaObjWasmLocalGet(8, __th_34)
	__th_36 := xaObjWasmI32Const(4, __th_35)
	__th_37 := xaObjWasmOp(70, __th_36)
	__th_38 := xaObjWasmIf(126, __th_37)
	__th_39 := xaObjWasmLocalGet(3, __th_38)
	__th_40 := xaObjWasmLocalGet(7, __th_39)
	__th_41 := xaObjWasmI32Const(-8, __th_40)
	__th_42 := xaObjWasmOp(113, __th_41)
	__th_43 := xaObjWasmOp(106, __th_42)
	__th_44 := xaObjWasmMem(40, 2, 0, __th_43)
	__th_45 := xaObjWasmOp(173, __th_44)
	__th_46 := xaObjWasmI64Const(2, __th_45)
	__th_47 := xaObjWasmOp(132, __th_46)
	__th_48 := xaObjWasmElse(__th_47)
	__th_49 := xaObjWasmLocalGet(8, __th_48)
	__th_50 := xaObjWasmI32Const(5, __th_49)
	__th_51 := xaObjWasmOp(70, __th_50)
	__th_52 := xaObjWasmIf(126, __th_51)
	__th_53 := xaObjWasmLocalGet(3, __th_52)
	__th_54 := xaObjWasmLocalGet(7, __th_53)
	__th_55 := xaObjWasmI32Const(-8, __th_54)
	__th_56 := xaObjWasmOp(113, __th_55)
	__th_57 := xaObjWasmOp(106, __th_56)
	__th_58 := xaObjWasmMem(40, 2, 0, __th_57)
	__th_59 := xaObjWasmOp(173, __th_58)
	__th_60 := xaObjWasmI64Const(5, __th_59)
	__th_61 := xaObjWasmOp(132, __th_60)
	__th_62 := xaObjWasmElse(__th_61)
	__th_63 := xaObjWasmLocalGet(7, __th_62)
	__th_64 := xaObjWasmOp(172, __th_63)
	__th_65 := xaObjWasmEnd(__th_64)
	__th_66 := xaObjWasmEnd(__th_65)
	__th_67 := xaObjWasmEnd(__th_66)
	__th_68 := xaObjWasmEnd(__th_67)
	return xaObjWasmMem(55, 3, dstOff, __th_68)
}

// Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs).
func xaBeWasmQsUnpackBody() any {
	a0 := func() any {
		__th_1 := nil
		__th_2 := xaObjWasmLocalGet(0, __th_1)
		__th_3 := xaObjWasmLocalSet(6, __th_2)
		__th_4 := xaObjWasmLocalGet(2, __th_3)
		__th_5 := xaObjWasmLocalSet(9, __th_4)
		__th_6 := xaObjWasmBlock(64, __th_5)
		__th_7 := xaObjWasmLoop(64, __th_6)
		__th_8 := xaObjWasmLocalGet(9, __th_7)
		__th_9 := xaObjWasmOp(69, __th_8)
		__th_10 := xaObjWasmBrIf(1, __th_9)
		__th_11 := xaObjWasmLocalGet(6, __th_10)
		__th_12 := xaObjWasmI64Const(6152, __th_11)
		return xaObjWasmMem(55, 3, 0, __th_12)
	}()
	a1 := xaBeWasmQsUnpackField(4, 16, xaBeWasmQsUnpackField(0, 8, a0))
	a2 := func() any {
		__th_1 := a1
		__th_2 := xaObjWasmLocalGet(1, __th_1)
		__th_3 := xaObjWasmI32Const(8, __th_2)
		__th_4 := xaObjWasmOp(106, __th_3)
		__th_5 := xaObjWasmLocalSet(1, __th_4)
		__th_6 := xaObjWasmLocalGet(6, __th_5)
		__th_7 := xaObjWasmI32Const(24, __th_6)
		__th_8 := xaObjWasmOp(106, __th_7)
		__th_9 := xaObjWasmLocalSet(6, __th_8)
		__th_10 := xaObjWasmLocalGet(9, __th_9)
		__th_11 := xaObjWasmI32Const(1, __th_10)
		__th_12 := xaObjWasmOp(107, __th_11)
		__th_13 := xaObjWasmLocalSet(9, __th_12)
		__th_14 := xaObjWasmBr(0, __th_13)
		__th_15 := xaObjWasmEnd(__th_14)
		__th_16 := xaObjWasmEnd(__th_15)
		__th_17 := xaObjWasmLocalGet(5, __th_16)
		__th_18 := xaObjWasmLocalSet(9, __th_17)
		__th_19 := xaObjWasmBlock(64, __th_18)
		__th_20 := xaObjWasmLoop(64, __th_19)
		__th_21 := xaObjWasmLocalGet(9, __th_20)
		__th_22 := xaObjWasmOp(69, __th_21)
		__th_23 := xaObjWasmBrIf(1, __th_22)
		__th_24 := xaObjWasmLocalGet(4, __th_23)
		__th_25 := xaObjWasmMem(40, 2, 8, __th_24)
		__th_26 := xaObjWasmLocalGet(0, __th_25)
		__th_27 := xaObjWasmLocalGet(4, __th_26)
		__th_28 := xaObjWasmMem(40, 2, 0, __th_27)
		__th_29 := xaObjWasmOp(106, __th_28)
		__th_30 := xaObjWasmOp(173, __th_29)
		__th_31 := xaObjWasmMem(55, 3, 0, __th_30)
		__th_32 := xaObjWasmLocalGet(4, __th_31)
		__th_33 := xaObjWasmI32Const(16, __th_32)
		__th_34 := xaObjWasmOp(106, __th_33)
		__th_35 := xaObjWasmLocalSet(4, __th_34)
		__th_36 := xaObjWasmLocalGet(9, __th_35)
		__th_37 := xaObjWasmI32Const(1, __th_36)
		__th_38 := xaObjWasmOp(107, __th_37)
		__th_39 := xaObjWasmLocalSet(9, __th_38)
		__th_40 := xaObjWasmBr(0, __th_39)
		__th_41 := xaObjWasmEnd(__th_40)
		return xaObjWasmEnd(__th_41)
	}()
	return []any{[]any{127, 127, 127, 127}, a2}
}

// Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`.
// local
func xaBeWasmDwStr(s any, st any) any {
	hit := alGet(nth(0, st), s)
	if (!(hit == nil)) {
		return alCons(hit, st)
	} else {
		pos := nth(2, st)
		cs := xaDwCstr(s)
		st1 := []any{alPut(nth(0, st), s, pos), alCons(cs, nth(1, st)), alWrap((pos + alLen(cs)))}
		return alCons(pos, st1)
	}
}

// Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set.
// local
func xaBeWasmDwUserSet(i any, end any, remap any, m any) any {
	if (i >= end) {
		return m
	} else {
		ni := alGet(remap, i)
		return xaBeWasmDwUserSet(
			alWrap((i + 1)),
			end,
			remap,
			func() any { if (ni == nil) { return m }; return alPut(m, ni, true) }(),
		)
	}
}

// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved.
// local
func xaBeWasmDwFl(nm any, lmap any) any {
	k := xaDwLineKey(nm)
	h := alGet(lmap, nm)
	if (h == nil) {
		return alGet(lmap, k)
	} else {
		return h
	}
}

// Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions.
// local
func xaBeWasmDwSubs(spans any, names any, drows any, userSet any, lmap any, idx any, acc any) any {
	if (spans == nil) {
		return reverse(acc)
	} else {
		sp := alHead(spans)
		low := alHead(sp)
		sz := alTail(sp)
		nm := func() any { if pairp(names) { return alHead(names) }; return nil }()
		stmts := func() any { if pairp(drows) { return alHead(drows) }; return nil }()
		fl := func() any { if ((!(alGet(userSet, idx) == nil)) && stringp(nm) && (sz > 0)) { return xaBeWasmDwFl(nm, lmap) }; return nil }()
		return xaBeWasmDwSubs(
			alTail(spans),
			func() any { if pairp(names) { return alTail(names) }; return nil }(),
			func() any { if pairp(drows) { return alTail(drows) }; return nil }(),
			userSet,
			lmap,
			alWrap((idx + 1)),
			func() any { if (fl == nil) { return acc }; return alCons([]any{nm, alHead(fl), alTail(fl), low, sz, stmts}, acc) }(),
		)
	}
}

// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
func xaBeWasmDwBounds(subs any, lo any, hi any) any {
	if (subs == nil) {
		return alCons(lo, hi)
	} else {
		s := alHead(subs)
		a := nth(3, s)
		b := alWrap((a + nth(4, s)))
		return xaBeWasmDwBounds(
			alTail(subs),
			func() any { if (a < lo) { return a }; return lo }(),
			func() any { if (b > hi) { return b }; return hi }(),
		)
	}
}

// Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs).
// local
func xaBeWasmDwAbbrev() any {
	return xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU8(17),
			xaDwU8(1),
			xaDwU8(37),
			xaDwU8(14),
			xaDwU8(19),
			xaDwU8(5),
			xaDwU8(3),
			xaDwU8(14),
			xaDwU8(27),
			xaDwU8(14),
			xaDwU8(16),
			xaDwU8(23),
			xaDwU8(17),
			xaDwU8(1),
			xaDwU8(18),
			xaDwU8(6),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(2),
			xaDwU8(46),
			xaDwU8(0),
			xaDwU8(3),
			xaDwU8(14),
			xaDwU8(58),
			xaDwU8(6),
			xaDwU8(59),
			xaDwU8(6),
			xaDwU8(17),
			xaDwU8(1),
			xaDwU8(18),
			xaDwU8(6),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(0),
		},
	)
}

// Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`.
// local
func xaBeWasmDwSubDies(subs any, st any, acc any) any {
	if (subs == nil) {
		return alCons(reverse(acc), st)
	} else {
		s := alHead(subs)
		sr := xaBeWasmDwStr(nth(0, s), st)
		die := xaDwJoin(
			[]any{
				xaDwU8(2),
				xaDwU32(alHead(sr)),
				xaDwU32(nth(1, s)),
				xaDwU32(nth(2, s)),
				xaDwU32(nth(3, s)),
				xaDwU32(nth(4, s)),
			},
		)
		return xaBeWasmDwSubDies(alTail(subs), alTail(sr), alCons(die, acc))
	}
}

// Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list.
// local
func xaBeWasmDwLineStmts(stmts any, sz any, curRel any, curFile any, curLine any, acc any) any {
	if (stmts == nil) {
		return alCons(curRel, acc)
	} else {
		r := alHead(stmts)
		ro := alHead(r)
		src := alTail(r)
		f := xaDwsSrcFile(src)
		l := xaDwsSrcLine(src)
		if ((ro <= curRel) || (ro >= sz) || (f <= 0) || (l <= 0) || ((f == curFile) && (l == curLine))) {
			return xaBeWasmDwLineStmts(alTail(stmts), sz, curRel, curFile, curLine, acc)
		} else {
			a1 := func() any { if (f == curFile) { return acc }; return alCons(xaDwUleb(f), alCons(xaDwU8(4), acc)) }()
			a2 := func() any { if (l == curLine) { return a1 }; return alCons(xaDwSleb(alWrap((l - curLine))), alCons(xaDwU8(3), a1)) }()
			a3 := alCons(xaDwU8(1), alCons(xaDwUleb(alWrap((ro - curRel))), alCons(xaDwU8(2), a2)))
			return xaBeWasmDwLineStmts(alTail(stmts), sz, ro, f, l, a3)
		}
	}
}

// Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
func xaBeWasmDwLineSeqs(subs any, acc any) any {
	if (subs == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		s := alHead(subs)
		f := nth(1, s)
		l := nth(2, s)
		low := nth(3, s)
		sz := nth(4, s)
		stmts := nth(5, s)
		a0 := alCons(xaDwU8(1), alCons(xaDwSleb(alWrap((l - 1))), alCons(xaDwU8(3), alCons(xaDwUleb(f), alCons(xaDwU8(4), alCons(xaDwU32(low), alCons(xaDwU8(2), alCons(xaDwU8(5), alCons(xaDwU8(0), acc)))))))))
		sr := xaBeWasmDwLineStmts(stmts, sz, 0, f, l, a0)
		a1 := alCons(xaDwU8(1), alCons(xaDwU8(1), alCons(xaDwU8(0), alCons(xaDwUleb(alWrap((sz - alHead(sr)))), alCons(xaDwU8(2), alTail(sr))))))
		return xaBeWasmDwLineSeqs(alTail(subs), a1)
	}
}

// Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`.
// local
func xaBeWasmDwLine(subs any, usrcs any) any {
	files := func() any { if (usrcs == nil) { return []any{"<alien>"} }; return usrcs }()
	pro := xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(251),
			xaDwU8(14),
			xaDwU8(13),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(1),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(0),
			xaDwU8(0),
			xaDwU8(1),
			xaDwU8(0),
			xaDwLineFiles(files, nil),
		},
	)
	prog := xaBeWasmDwLineSeqs(subs, nil)
	ulen := alWrap((alWrap((6 + alLen(pro))) + alLen(prog)))
	return xaDwJoin([]any{xaDwU32(ulen), xaDwU16(4), xaDwU32(alLen(pro)), pro, prog})
}

// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
// when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
// !caps: (!fs-ro !try)
func xaBeWasmDwarfCustoms(funcs any, allNames any, dbgRows any, nimp any, uStart any, uEnd any, remap any, dbg any) any {
	if (dbg == nil) {
		return nil
	} else {
		disp := xaDwDisplay(dbg)
		cdir := alAt(disp, 0)
		usrcs := alAt(disp, 1)
		scan := xaDwScanSources(nth(1, dbg))
		lmap := alAt(scan, 0)
		spans := xaObjWasmCodeSpans(funcs)
		kept := xaBeWasmKeepNames(allNames, 0, remap, nil)
		fnames := xaBeWasmDropN(kept, nimp)
		uset := xaBeWasmDwUserSet(uStart, uEnd, remap, map[any]any{})
		subs := xaBeWasmDwSubs(spans, fnames, dbgRows, uset, lmap, nimp, nil)
		bnds := func() any { if (subs == nil) { return alCons(0, 0) }; return xaBeWasmDwBounds(subs, nth(3, alHead(subs)), 0) }()
		cuLo := alHead(bnds)
		cuSz := alWrap((alTail(bnds) - cuLo))
		st0 := []any{alPut(map[any]any{}, "", 0), []any{xaDwU8(0)}, 1}
		p0 := xaBeWasmDwStr(xaDwProducer(), st0)
		p1 := xaBeWasmDwStr(
			func() any { if pairp(usrcs) { return alHead(usrcs) }; return "<alien>" }(),
			alTail(p0),
		)
		p2 := xaBeWasmDwStr(cdir, alTail(p1))
		sd := xaBeWasmDwSubDies(subs, alTail(p2), nil)
		cuDie := xaDwJoin(
			[]any{
				xaDwU8(1),
				xaDwU32(alHead(p0)),
				xaDwU16(xaDwLang()),
				xaDwU32(alHead(p1)),
				xaDwU32(alHead(p2)),
				xaDwU32(0),
				xaDwU32(cuLo),
				xaDwU32(cuSz),
			},
		)
		body := xaDwJoin(alCons(cuDie, xaAppendFast(alHead(sd), []any{xaDwU8(0)})))
		info := xaDwJoin([]any{xaDwU32(alWrap((7 + alLen(body)))), xaDwU16(4), xaDwU32(0), xaDwU8(4), body})
		abbrev := xaBeWasmDwAbbrev()
		line := xaBeWasmDwLine(subs, usrcs)
		dstr := xaDwJoin(reverse(nth(1, alTail(sd))))
		return []any{
			[]any{".debug_abbrev", abbrev},
			[]any{".debug_info", info},
			[]any{".debug_line", line},
			[]any{".debug_str", dstr},
		}
	}
}

// AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses.
// local
func xaBeWasmP4MchkFixture() any {
	return []any{
		alSym("air-module"),
		alSym("wasmp4mchk"),
		[]any{
			alSym("func"),
			alSym("rmw_same"),
			[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				[]any{alSym("effects"), alSym("read"), alSym("write"), alSym("trap")},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("i"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("x"), alSym("i64")},
					[]any{
						alSym("l.loadx"),
						[]any{alSym("type"), alSym("i64")},
						alSym("p"),
						alSym("i"),
						[]any{alSym("i"), 8},
						[]any{alSym("i"), 16},
					},
				},
				[]any{
					alSym("="),
					[]any{alSym("y"), alSym("i64")},
					[]any{alSym("l.add"), alSym("x"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("l.storex"),
					[]any{alSym("type"), alSym("i64")},
					alSym("p"),
					alSym("i"),
					[]any{alSym("i"), 8},
					[]any{alSym("i"), 16},
					alSym("y"),
				},
				[]any{alSym("ret"), alSym("y")},
			},
		},
		[]any{
			alSym("func"),
			alSym("rmw_diff"),
			[]any{
				[]any{alSym("p"), alSym("ptr")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("j"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				[]any{alSym("effects"), alSym("read"), alSym("write"), alSym("trap")},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{
					[]any{alSym("p"), alSym("ptr")},
					[]any{alSym("i"), alSym("i64")},
					[]any{alSym("j"), alSym("i64")},
				},
				[]any{
					alSym("="),
					[]any{alSym("x"), alSym("i64")},
					[]any{
						alSym("l.loadx"),
						[]any{alSym("type"), alSym("i64")},
						alSym("p"),
						alSym("i"),
						[]any{alSym("i"), 8},
						[]any{alSym("i"), 16},
					},
				},
				[]any{
					alSym("="),
					[]any{alSym("y"), alSym("i64")},
					[]any{alSym("l.add"), alSym("x"), []any{alSym("i"), 1}},
				},
				[]any{
					alSym("l.storex"),
					[]any{alSym("type"), alSym("i64")},
					alSym("p"),
					alSym("j"),
					[]any{alSym("i"), 8},
					[]any{alSym("i"), 16},
					alSym("y"),
				},
				[]any{alSym("ret"), alSym("y")},
			},
		},
		[]any{
			alSym("func"),
			alSym("mix_idx"),
			[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				[]any{alSym("effects"), alSym("read"), alSym("write"), alSym("trap")},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("p"), alSym("ptr")}, []any{alSym("i"), alSym("i64")}},
				[]any{
					alSym("="),
					[]any{alSym("b"), alSym("i8")},
					[]any{
						alSym("l.loadx"),
						[]any{alSym("type"), alSym("i8")},
						alSym("p"),
						alSym("i"),
						[]any{alSym("i"), 1},
						[]any{alSym("i"), 16},
					},
				},
				[]any{
					alSym("="),
					[]any{alSym("x"), alSym("i64")},
					[]any{alSym("l.zext"), []any{alSym("type"), alSym("i64")}, alSym("b")},
				},
				[]any{
					alSym("l.storex"),
					[]any{alSym("type"), alSym("i64")},
					alSym("p"),
					alSym("i"),
					[]any{alSym("i"), 1},
					[]any{alSym("i"), 16},
					alSym("x"),
				},
				[]any{alSym("ret"), alSym("x")},
			},
		},
		[]any{
			alSym("func"),
			alSym("mix_fix"),
			[]any{[]any{alSym("p"), alSym("ptr")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{
				alSym("attrs"),
				[]any{alSym("effects"), alSym("read"), alSym("write"), alSym("trap")},
				[]any{alSym("caps")},
			},
			[]any{
				alSym("block"),
				alSym("entry"),
				[]any{[]any{alSym("p"), alSym("ptr")}},
				[]any{
					alSym("="),
					[]any{alSym("b"), alSym("i8")},
					[]any{alSym("l.load"), []any{alSym("type"), alSym("i8")}, alSym("p"), []any{alSym("i"), 16}},
				},
				[]any{
					alSym("="),
					[]any{alSym("x"), alSym("i64")},
					[]any{alSym("l.zext"), []any{alSym("type"), alSym("i64")}, alSym("b")},
				},
				[]any{
					alSym("l.store"),
					[]any{alSym("type"), alSym("i64")},
					alSym("p"),
					[]any{alSym("i"), 16},
					alSym("x"),
				},
				[]any{alSym("ret"), alSym("x")},
			},
		},
	}
}

// Count `mchk-skip` entries for AIR function `fn`.
// local
func xaBeWasmP4SkipCnt(fn any) any {
	mc := alPut(map[any]any{}, "nogc", map[any]any{})
	fx_2 := xaBeWasmMkFx(fn, nil, nil, nil, mc)
	sk := alGet(fx_2, "mchk-skip")
	if (sk == nil) {
		return 0
	} else {
		return alLen(sk)
	}
}

// Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist).
// local
func xaBeWasmP6PeepDedupSelftest() any {
	p1 := xaBeWasmPeepOpt([]any{32, 69, 65, 0, 114, 69, 69, 11}, 70)
	p2 := xaBeWasmPeepOpt([]any{65, 69, 65, 0, 26, 69, 69, 11}, 1)
	p3 := xaBeWasmPeepOpt([]any{32, 0, 40, 2, 80, 65, 0, 106, 69, 69, 11}, 1)
	p4 := xaBeWasmPeepOpt([]any{32, 0, 32, 1, 72, []any{alSym("tbr")}, 69, 69, 11}, 2)
	p5 := xaBeWasmPeepOpt([]any{32, 0, 65, 0, 70, 69, 69, 11}, 1)
	p6 := xaBeWasmPeepOpt([]any{32, 0, 65, 0, 70, []any{alSym("dbg"), 42}, 69, 69, 11}, 1)
	dd := xaBeWasmDedupLoop(
		[]any{
			[]any{50},
			[]any{0, "rt_d_aead_hw_flags"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "rt_d_sha512_hw_flags"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "rt_d_sslot_hdr"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "rt_d_sym_t_obj"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "xbw_dr_0"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "xbw_dr_1"},
			[]any{46, 0},
			[]any{50},
			[]any{0, "xstr_1"},
			[]any{46, 42},
			[]any{50},
			[]any{0, "xstr_2"},
			[]any{46, 42},
			[]any{50},
			[]any{0, "xbw_df64_0"},
			[]any{46, 123},
			[]any{50},
			[]any{0, "xbw_df64_1"},
			[]any{46, 123},
		},
		0,
		map[any]any{},
		map[any]any{},
		nil,
	)
	al := alTail(dd)
	if (!(alEqual(p1, []any{32, 69, 69, 69, 11}))) {
		panic(alCat("p6 peep M1 local.get 69 failed: ", formatSexp(p1)))
	} else if (!(alEqual(p2, []any{65, 69, 69, 69, 11}))) {
		panic(alCat("p6 peep M1 i32.const -59 failed: ", formatSexp(p2)))
	} else if (!(alEqual(p3, []any{32, 0, 40, 2, 80, 69, 69, 11}))) {
		panic(alCat("p6 peep M1 i32.load off=80 failed: ", formatSexp(p3)))
	} else if (!(alEqual(p4, []any{32, 0, 32, 1, 72, []any{alSym("tbr")}, 69, 69, 11}))) {
		panic(alCat("p6 peep M1 tbr failed: ", formatSexp(p4)))
	} else if (!(alEqual(p5, []any{32, 0, 69, 11}))) {
		panic(alCat("p6 peep M1 genuine i32.eq fold failed: ", formatSexp(p5)))
	} else if (!(alEqual(p6, []any{32, 0, 69, []any{alSym("dbg"), 42}, 11}))) {
		panic(alCat("p6 peep M1 dbg fold failed: ", formatSexp(p6)))
	} else if ((!(alGet(al, "rt_d_sha512_hw_flags") == nil)) ||
		(!(alGet(al, "rt_d_sslot_hdr") == nil)) ||
		(!(alGet(al, "rt_d_sym_t_obj") == nil)) ||
		(!(alGet(al, "xbw_dr_1") == nil))) {
		panic(alCat("p6 dedup M2 collapsed mutable data: ", formatSexp(al)))
	} else if (!(alEqual(alGet(al, "xstr_2"), "xstr_1") && alEqual(alGet(al, "xbw_df64_1"), "xbw_df64_0"))) {
		panic(alCat("p6 dedup M2 missed immutable dedup: ", formatSexp(al)))
	} else if (!alTruthy(xaBeWasmWave2Selftest())) {
		panic("wasm wave2 selftest failed")
	} else {
		return true
	}
}

// CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
// compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
// !caps: (!io !try)
func xaBeWasmP4SelftestCli() any {
	parsed := xaAirParseMod(xaBeWasmP4MchkFixture())
	m := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	chk := xaAirVerifyModOpts(m, true)
	fs := func() any { if alTruthy(alHead(chk)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, chk), "")) }() }()
	cSame := xaBeWasmP4SkipCnt(nth(0, fs))
	cDiff := xaBeWasmP4SkipCnt(nth(1, fs))
	cMixi := xaBeWasmP4SkipCnt(nth(2, fs))
	cMixf := xaBeWasmP4SkipCnt(nth(3, fs))
	mcCmp := alPut(map[any]any{}, "wo", alPut(map[any]any{}, "compact", true))
	mcDef := alPut(map[any]any{}, "wo", map[any]any{})
	_1 := func() any { if ((cSame == 1) && (cDiff == 0) && (cMixi == 0) && (cMixf == 0)) { return true }; return func() any { panic(alCat("p4 mchk-skip mismatch: ", formatSexp([]any{cSame, cDiff, cMixi, cMixf}))) }() }()
	_2 := xaBeWasmQCheckCap(16, mcCmp)
	_3 := xaBeWasmQCheckCap(20000, mcDef)
	_4 := xaBeWasmP6PeepDedupSelftest()
	rCmp := xaTry(
		func() any {
			return xaBeWasmQCheckCap(20000, mcCmp)
		},
	)
	rDef := xaTry(
		func() any {
			return xaBeWasmQCheckCap(150000, mcDef)
		},
	)
	if (alEq(alAt(rCmp, 0), alSym("err")) && alEq(alAt(rDef, 0), alSym("err"))) {
		print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test")
		return 0
	} else {
		panic(alCat("p4 shadow-cap guard did not fail closed: ", formatSexp([]any{rCmp, rDef})))
	}
}

// Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil.
// local
func xaBeWasmEnvFind(buf any, pos any, n any, key any, klen any) any {
	if (pos >= n) {
		return nil
	} else {
		z := stringFind(buf, bytesByte(0), pos)
		end := func() any { if (z < 0) { return n }; return z }()
		if ((alWrap((end - pos)) >= klen) && alTruthy(stringEqAt(buf, pos, key))) {
			return alSub(buf, alWrap((pos + klen)), end)
		} else {
			return xaBeWasmEnvFind(buf, alWrap((end + 1)), n, key, klen)
		}
	}
}

// Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65.
// local
func xaBeWasmParseU64Pos(s any, i any, n any, acc any) any {
	if (i >= n) {
		if (n == 0) {
			return -1
		} else {
			return acc
		}
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			nxt := func() any { if (acc > 64) { return 65 }; return alWrap((alWrap((acc * 10)) + alWrap((c - 48)))) }()
			return xaBeWasmParseU64Pos(s, alWrap((i + 1)), n, nxt)
		} else {
			return -1
		}
	}
}

// Strip trailing ASCII whitespace/CR/LF bytes from string `s`.
// local
func xaBeWasmTrimWs(s any) any {
	n := alLen(s)
	if ((n > 0) &&
		alTruthy(func() any {
			c := alAt(s, alWrap((n - 1)))
			return ((c == 10) || (c == 13) || (c == 32) || (c == 9))
		}())) {
		return xaBeWasmTrimWs(alSub(s, 0, alWrap((n - 1))))
	} else {
		return s
	}
}

// Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure).
// !caps: (!fs-ro !exec !try)
func xaBeWasmDetectDarwinCpus() any {
	ci := xaTry(
		func() any {
			return readFile("/proc/cpuinfo")
		},
	)
	if (alEq(alAt(ci, 0), alSym("ok")) && stringp(alAt(ci, 1))) {
		return 0
	} else {
		sr := xaTry(
			func() any {
				return sysExec([]any{"/usr/sbin/sysctl", "-n", "hw.ncpu"}, "")
			},
		)
		if (!(alEq(alAt(sr, 0), alSym("ok")) && (alAt(alAt(sr, 1), 0) == 0))) {
			return 0
		} else {
			s := xaBeWasmTrimWs(alAt(alAt(sr, 1), 1))
			n := xaBeWasmParseU64Pos(s, 0, alLen(s), 0)
			if (n < 1) {
				return 0
			} else if (n > 16) {
				return 16
			} else {
				return n
			}
		}
	}
}

// Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback.
// !caps: (!fs-ro !exec !try)
func xaBeWasmReadParWorkers() any {
	pr := xaTry(
		func() any {
			return readFile("/proc/self/environ")
		},
	)
	v := func() any {
		if (alEq(alAt(pr, 0), alSym("ok")) && stringp(alAt(pr, 1))) {
			return xaBeWasmEnvFind(alAt(pr, 1), 0, alLen(alAt(pr, 1)), "ALIEN_PAR_WORKERS=", 18)
		} else {
			sr := xaTry(
				func() any {
					return sysExec([]any{"/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""}, "")
				},
			)
			if (alEq(alAt(sr, 0), alSym("ok")) && (alAt(alAt(sr, 1), 0) == 0)) {
				return alAt(alAt(sr, 1), 1)
			} else {
				return nil
			}
		}
	}()
	n := func() any { if ((v == nil) || (alLen(v) == 0)) { return 0 }; return xaBeWasmParseU64Pos(v, 0, alLen(v), 0) }()
	if (n > 64) {
		return 64
	} else if (n >= 1) {
		return n
	} else {
		return xaBeWasmDetectDarwinCpus()
	}
}

// Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`.
// local
func xaBeWasmChooseWorkers(n any, mc any) any {
	w := alGet(mc, "par-workers")
	if (numberp(w) && (w == 1)) {
		return 1
	} else if (numberp(w) && (w >= 2)) {
		if (w < n) {
			return w
		} else {
			return n
		}
	} else {
		return xaAirChooseNchunks(n, nil)
	}
}

// Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables.
// local
func xaBeWasmPreinternOp(op any, boxed any, dm any, rtP any, mc any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	if (alEq(tag, alSym("imm-i")) && alTruthy(boxed) && (!alTruthy(xaBeA64FixnumFits(a1)))) {
		return alTail(xaBeWasmIntVal(a1, mc, nil))
	} else if (alEq(tag, alSym("imm-f")) && alTruthy(boxed)) {
		return alTail(xaBeWasmStaticF64Box(xaBeWasmFbits(a1), mc, nil))
	} else if alEq(tag, alSym("imm-sym")) {
		return alTail(xaBeWasmSymConst(alStr(a1), mc, nil))
	} else if alEq(tag, alSym("imm-str")) {
		return alTail(xaBeWasmStrConst(a1, mc, nil))
	} else if alEq(tag, alSym("imm-data")) {
		entry := func() any { if (dm == nil) { return nil }; return alGet(dm, a1) }()
		if (entry == nil) {
			return mc
		} else {
			k := nth(0, entry)
			if (alEqual(k, "u8-vec") || alEqual(k, "i32-vec") || alEqual(k, "i64-vec")) {
				return mc
			} else {
				return alTail(xaBeWasmDataConst(a1, boxed, alPut(alPut(map[any]any{}, "dm", dm), "rt-p", rtP), mc, nil))
			}
		}
	} else {
		return mc
	}
}

// Pre-intern a list of AIR operands into `mc`.
// local
func xaBeWasmPreinternOps(ops any, boxed any, dm any, rtP any, mc any) any {
	if (ops == nil) {
		return mc
	} else {
		return xaBeWasmPreinternOps(
			alTail(ops),
			boxed,
			dm,
			rtP,
			xaBeWasmPreinternOp(alHead(ops), boxed, dm, rtP, mc),
		)
	}
}

// Pre-intern constant operands of block instructions `i..n-1` into `mc`.
// local
func xaBeWasmPreinternInsts(insts any, i any, n any, dm any, rtP any, mc any) any {
	if (i >= n) {
		return mc
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		boxed := (alEqual(op, "h.const") || alEqual(op, "h.box"))
		return xaBeWasmPreinternInsts(
			insts,
			alWrap((i + 1)),
			n,
			dm,
			rtP,
			xaBeWasmPreinternOps(xaAirInstArgs(ins), boxed, dm, rtP, mc),
		)
	}
}

// Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`.
// local
func xaBeWasmPreinternBlks(blks any, bi any, nb any, dm any, rtP any, mc any) any {
	if (bi >= nb) {
		return mc
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		mc1 := xaBeWasmPreinternInsts(insts, 0, xaAirVNinsts(insts), dm, rtP, mc)
		tm := xaAirBlkTerm(b)
		mc2 := func() any { if (tm == nil) { return mc1 }; return xaBeWasmPreinternOps(xaAirTermArgs(tm), nil, dm, rtP, mc1) }()
		return xaBeWasmPreinternBlks(blks, alWrap((bi + 1)), nb, dm, rtP, mc2)
	}
}

// Deterministically pre-intern constant operands across `fns` in module order before parallel lowering.
// local
func xaBeWasmPreinternFns(fns any, dm any, rtP any, mc any) any {
	if (fns == nil) {
		return mc
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaBeWasmPreinternFns(
			alTail(fns),
			dm,
			rtP,
			xaBeWasmPreinternBlks(blks, 0, xaAirVNblks(blks), dm, rtP, mc),
		)
	}
}

// Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`.
// local
func xaBeWasmParCompileLoop(items any, dm any, flm any, rtP any, mc any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		r := xaBeWasmCompileFn(alTail(it), dm, flm, rtP, mc)
		return xaBeWasmParCompileLoop(
			alTail(items),
			dm,
			flm,
			rtP,
			mc,
			alCons(alCons(alHead(it), func() any { if alEq(alTail(r), mc) { return alHead(r) }; return nil }()), acc),
		)
	}
}

// `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records.
func xaBeWasmParCompileChunk(task any) any {
	sh := alTail(task)
	return xaBeWasmParCompileLoop(alHead(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), nil)
}

// Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector.
// local
func xaBeWasmParCollectRuns(resVec any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ps := alVecRef(resVec, i)
		return xaBeWasmParCollectRuns(
			resVec,
			alWrap((i + 1)),
			n,
			func() any { if (ps == nil) { return acc }; return alCons(ps, acc) }(),
		)
	}
}

// Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially.
// local
func xaBeWasmParMergeCompile(pairs any, fnsVec any, dm any, flm any, rtP any, mc any, acc any) any {
	if (pairs == nil) {
		return alCons(acc, mc)
	} else {
		p := alHead(pairs)
		rec := alTail(p)
		if (!(rec == nil)) {
			return xaBeWasmParMergeCompile(alTail(pairs), fnsVec, dm, flm, rtP, mc, alCons(rec, acc))
		} else {
			r := xaBeWasmCompileFn(alVecRef(fnsVec, alHead(p)), dm, flm, rtP, mc)
			return xaBeWasmParMergeCompile(alTail(pairs), fnsVec, dm, flm, rtP, alTail(r), alCons(alHead(r), acc))
		}
	}
}

// Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough.
func xaBeWasmCompileFnsPar(fns any, dm any, flm any, rtP any, mc any) any {
	if (fns == nil) {
		return alCons(nil, mc)
	} else {
		tg := xaAirOptParTagAll(fns, 0, nil, 0)
		n := nth(1, tg)
		tw := nth(2, tg)
		if ((n < 16) || (tw < 160)) {
			return xaBeWasmCompileFns(fns, dm, flm, rtP, mc, nil)
		} else {
			mc1 := xaBeWasmPreinternFns(fns, dm, rtP, mc)
			nw := xaBeWasmChooseWorkers(n, mc1)
			if (nw <= 1) {
				return xaBeWasmCompileFns(fns, dm, flm, rtP, mc1, nil)
			} else {
				buckets := xaAirOptParLptBuckets(nth(0, tg), nw)
				tasks := xaAirOptParMkTasks(buckets, []any{dm, flm, rtP, mc1}, nil)
				resVec := pmapVec(xaBeWasmParCompileChunk, tasks)
				merged := xaAirOptParMergeRunsIdx(xaBeWasmParCollectRuns(resVec, 0, alLen(resVec), nil))
				return xaBeWasmParMergeCompile(merged, xaAirListToVec(fns), dm, flm, rtP, mc1, nil)
			}
		}
	}
}

// True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided.
// local
func xaBeWasmPeepPurePushP(op any) any {
	return ((op == 32) || (op == 35) || ((op >= 65) && (op <= 68)))
}

// Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`.
// local
func xaBeWasmPeepI32z(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (!(pairp(r) && (!pairp(alHead(r))))) {
		return nil
	} else {
		op2 := alHead(r)
		if (op2 == 70) {
			return []any{alTail(r), alSym("eqz"), alCons(69, alTail(sk))}
		} else if ((op2 == 106) ||
			(op2 == 107) ||
			(op2 == 114) ||
			(op2 == 115) ||
			(op2 == 116) ||
			(op2 == 117) ||
			(op2 == 118) ||
			(op2 == 26)) {
			return []any{alTail(r), nil, alTail(sk)}
		} else if (op2 == 71) {
			sk2 := xaObjWasmPpSkipDbg(alTail(r), alTail(sk))
			r2 := alHead(sk2)
			if (pairp(r2) && (!pairp(alHead(r2))) && ((alHead(r2) == 13) || (alHead(r2) == 4))) {
				return []any{r2, nil, alTail(sk2)}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`.
// local
func xaBeWasmPeepI64z(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (!(pairp(r) && (!pairp(alHead(r))))) {
		return nil
	} else {
		op2 := alHead(r)
		if (op2 == 81) {
			return []any{alTail(r), alSym("bool"), alCons(80, alTail(sk))}
		} else if ((op2 == 124) ||
			(op2 == 125) ||
			(op2 == 132) ||
			(op2 == 133) ||
			(op2 == 134) ||
			(op2 == 135) ||
			(op2 == 136) ||
			(op2 == 26)) {
			return []any{alTail(r), nil, alTail(sk)}
		} else if (op2 == 82) {
			sk2 := xaObjWasmPpSkipDbg(alTail(r), alTail(sk))
			r2 := alHead(sk2)
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 69)) {
				return []any{alTail(r2), alSym("bool"), alCons(80, alTail(sk2))}
			} else if (pairp(r2) &&
				(!pairp(alHead(r2))) &&
				(alHead(r2) == 4) &&
				pairp(alTail(r2)) &&
				(!pairp(alHead(alTail(r2))))) {
				sp := xaBeWasmPeepSplitIf(alTail(alTail(r2)), 0, nil, nil, nil)
				if (sp == nil) {
					return []any{alTail(r), alSym("i64ne0"), alCons(82, alCons(0, alCons(66, alTail(sk))))}
				} else {
					reord := xaAppendFast(nth(1, sp), alCons(5, xaAppendFast(nth(0, sp), alCons(11, nth(2, sp)))))
					return []any{alCons(4, alCons(alHead(alTail(r2)), reord)), alSym("bool"), alCons(80, alTail(sk2))}
				}
			} else {
				return []any{alTail(r), alSym("i64ne0"), alCons(82, alCons(0, alCons(66, alTail(sk))))}
			}
		} else {
			return nil
		}
	}
}

// Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers.
// local
func xaBeWasmPeepEqzBool(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 69)) {
		return []any{alTail(r), alSym("bool"), alTail(sk)}
	} else {
		return nil
	}
}

// Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`.
// local
func xaBeWasmPeepEqz2(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (!(pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 69))) {
		return nil
	} else {
		sk2 := xaObjWasmPpSkipDbg(alTail(r), alTail(sk))
		r2 := alHead(sk2)
		if (pairp(r2) && (!pairp(alHead(r2))) && ((alHead(r2) == 13) || (alHead(r2) == 4))) {
			return []any{r2, nil, alTail(sk2)}
		} else {
			return nil
		}
	}
}

// Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`.
// local
func xaBeWasmPeepSplitIf(xs any, d any, hasElse any, aRev any, cur any) any {
	if (xs == nil) {
		return nil
	} else if pairp(alHead(xs)) {
		return xaBeWasmPeepSplitIf(alTail(xs), d, hasElse, aRev, alCons(alHead(xs), cur))
	} else {
		op := alHead(xs)
		if ((d == 0) && (op == 5)) {
			if alTruthy(hasElse) {
				return nil
			} else {
				return xaBeWasmPeepSplitIf(alTail(xs), 0, true, cur, nil)
			}
		} else if ((d == 0) && (op == 11)) {
			if alTruthy(hasElse) {
				return []any{reverse(aRev), reverse(cur), alTail(xs)}
			} else {
				return nil
			}
		} else {
			cp := xaObjWasmPpCopyImm(op, alTail(xs), alCons(op, cur))
			d2 := func() any {
				if ((op == 2) || (op == 3) || (op == 4) || (op == 6)) {
					return alWrap((d + 1))
				} else if ((op == 11) || (op == 24)) {
					return alWrap((d - 1))
				} else {
					return d
				}
			}()
			return xaBeWasmPeepSplitIf(alHead(cp), d2, hasElse, aRev, alTail(cp))
		}
	}
}

// Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity.
// local
func xaBeWasmPeepEqzIf(rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (!(pairp(r) &&
		(!pairp(alHead(r))) &&
		(alHead(r) == 4) &&
		pairp(alTail(r)) &&
		(!pairp(alHead(alTail(r)))))) {
		return nil
	} else {
		sp := xaBeWasmPeepSplitIf(alTail(alTail(r)), 0, nil, nil, nil)
		if (sp == nil) {
			return nil
		} else {
			reord := xaAppendFast(nth(1, sp), alCons(5, xaAppendFast(nth(0, sp), alCons(11, nth(2, sp)))))
			return []any{alCons(4, alCons(alHead(alTail(r)), reord)), nil, alTail(sk)}
		}
	}
}

// True when `prev-op` proves top-of-stack is already a `0`/`1` boolean.
// local
func xaBeWasmPeepBoolP(prevOp any) any {
	return (alEq(prevOp, alSym("bool")) ||
		alEq(prevOp, alSym("eqz")) ||
		alEq(prevOp, alSym("i64ne0")) ||
		(pairp(prevOp) && alEq(alHead(prevOp), alSym("inv"))))
}

// Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes.
// local
func xaBeWasmPeepNextPrev(op any) any {
	if (op == 69) {
		return alSym("eqz")
	} else if (xaObjWasmPpInvCmp(op) >= 0) {
		return alCons(alSym("inv"), op)
	} else if ((op >= 69) && (op <= 102)) {
		return alSym("bool")
	} else if alTruthy(xaObjWasmPpNoreturnP(op)) {
		return alSym("noret")
	} else {
		return nil
	}
}

// Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`.
// local
func xaBeWasmPeepBytes(xs any, prevOp any, cstk any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmPeepBytes(
			alTail(xs),
			func() any { if alEq(alHead(alHead(xs)), alSym("dbg")) { return prevOp }; return nil }(),
			cstk,
			alCons(alHead(xs), acc),
		)
	} else if (alHead(xs) == 1) {
		return xaBeWasmPeepBytes(alTail(xs), prevOp, cstk, acc)
	} else if ((alHead(xs) == 0) && alEq(prevOp, alSym("noret"))) {
		return xaBeWasmPeepBytes(alTail(xs), alSym("noret"), cstk, acc)
	} else {
		op := alHead(xs)
		rest := alTail(xs)
		m := func() any {
			if ((op == 65) && pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 0)) {
				return xaBeWasmPeepI32z(alTail(rest), acc)
			} else if ((op == 65) &&
				pairp(rest) &&
				(!pairp(alHead(rest))) &&
				(((alHead(rest) == 1) && alTruthy(xaBeWasmPeepBoolP(prevOp))) || (alHead(rest) == 127))) {
				return xaBeWasmPeepAndId(
					113,
					func() any { if (alHead(rest) == 1) { return prevOp }; return nil }(),
					alTail(rest),
					acc,
				)
			} else if ((op == 66) && pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 0)) {
				m0 := xaBeWasmPeepI64z(alTail(rest), acc)
				if (!(m0 == nil)) {
					return m0
				} else {
					return xaBeWasmPeepI64Const(rest, acc)
				}
			} else if ((op == 66) && pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 127)) {
				m0 := xaBeWasmPeepAndId(131, nil, alTail(rest), acc)
				if (!(m0 == nil)) {
					return m0
				} else {
					return xaBeWasmPeepI64Const(rest, acc)
				}
			} else if (op == 66) {
				m0 := xaBeWasmPeepI64andNe0(rest, acc)
				if (!(m0 == nil)) {
					return []any{alHead(m0), nil, alTail(m0)}
				} else {
					return xaBeWasmPeepI64Const(rest, acc)
				}
			} else if (op == 167) {
				return xaBeWasmPeepWrapExt(rest, acc)
			} else if ((op == 172) || (op == 173)) {
				m0 := xaBeWasmPeepExtZ(rest, acc)
				if (!(m0 == nil)) {
					return []any{alHead(m0), alHead(alTail(m0)), alTail(alTail(m0))}
				} else {
					m1 := xaBeWasmPeepExtDup(op, rest, acc)
					if (!(m1 == nil)) {
						return m1
					} else {
						return xaBeWasmPeepNarrowUnscale(rest, alCons(op, acc))
					}
				}
			} else if ((op >= 48) && (op <= 53)) {
				return xaBeWasmPeepNarrowLoad(op, rest, acc)
			} else if ((op >= 194) && (op <= 196)) {
				return xaBeWasmPeepExtDup(op, rest, acc)
			} else if ((op == 91) || (op == 92) || (op == 97) || (op == 98)) {
				return xaBeWasmPeepFeqEqz(op, rest, acc)
			} else if (op == 4) {
				return xaBeWasmPeepIfBr(rest, prevOp, acc)
			} else if (op == 13) {
				m0 := xaBeWasmPeepBrif0Br(rest, cstk, prevOp, acc)
				if (m0 == nil) {
					return nil
				} else {
					return []any{alHead(m0), nil, alTail(m0)}
				}
			} else if (op == 69) {
				m0 := func() any { if alTruthy(xaBeWasmPeepBoolP(prevOp)) { return xaBeWasmPeepEqzBool(rest, acc) }; return nil }()
				if (!(m0 == nil)) {
					return m0
				} else {
					m1 := xaBeWasmPeepEqz2(rest, acc)
					if (!(m1 == nil)) {
						return m1
					} else {
						return xaBeWasmPeepEqzIf(rest, acc)
					}
				}
			} else {
				return nil
			}
		}()
		if (!(m == nil)) {
			return xaBeWasmPeepBytes(nth(0, m), nth(1, m), cstk, nth(2, m))
		} else if alTruthy(xaBeWasmPeepPurePushP(op)) {
			after := alHead(xaObjWasmPpCopyImm(op, rest, nil))
			sk := xaObjWasmPpSkipDbg(after, acc)
			r := alHead(sk)
			pd := func() any { if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 26)) { return alCons(alTail(r), alTail(sk)) }; return xaBeWasmPeepPushDrop(after, acc) }()
			if (!(pd == nil)) {
				return xaBeWasmPeepBytes(alHead(pd), nil, cstk, alTail(pd))
			} else {
				cp := xaObjWasmPpCopyImm(op, rest, alCons(op, acc))
				return xaBeWasmPeepBytes(alHead(cp), nil, cstk, alTail(cp))
			}
		} else {
			cp := xaObjWasmPpCopyImm(op, rest, alCons(op, acc))
			cstk2 := func() any {
				if (op == 2) {
					return alCons(func() any { if (pairp(rest) && (!pairp(alHead(rest))) && (alHead(rest) == 64)) { return 0 }; return 2 }(), cstk)
				} else if (op == 3) {
					return alCons(1, cstk)
				} else if ((op == 4) || (op == 6)) {
					return alCons(2, cstk)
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
			return xaBeWasmPeepBytes(alHead(cp), xaBeWasmPeepNextPrev(op), cstk2, alTail(cp))
		}
	}
}

// Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body.
func xaBeWasmPeepOpt(body any, np any) any {
	b0 := xaBeWasmPeepCopyFwd(body, np)
	cnt := xaBeWasmPeepCount(b0, map[any]any{}, map[any]any{}, map[any]any{})
	b1 := xaBeWasmHoistBlkSuf(xaBeWasmPeepDeadRw(b0, np, nth(0, cnt), nth(1, cnt), nth(2, cnt), nil))
	b2 := xaBeWasmPeepBytes(b1, nil, nil, nil)
	return xaBeWasmPeepDeadBlocks(b2)
}

// Map local index `idx + k` -> valtype from declared local type list `locals`.
// local
func xaBeWasmClrLvtMap(locals any, idx any, m any) any {
	if (locals == nil) {
		return m
	} else {
		return xaBeWasmClrLvtMap(alTail(locals), alWrap((idx + 1)), alPut(m, idx, alHead(locals)))
	}
}

// Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`.
// local
func xaBeWasmClrInterLoop(ks any, m1 any, m2 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaBeWasmClrInterLoop(
			alTail(ks),
			m1,
			m2,
			func() any { if (alGet(m2, k) == nil) { return acc }; return alPut(acc, k, true) }(),
		)
	}
}

// Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`).
// local
func xaBeWasmClrInter(m1 any, m2 any) any {
	if alEq(m1, alSym("top")) {
		return m2
	} else if alEq(m2, alSym("top")) {
		return m1
	} else if alEq(m1, m2) {
		return m1
	} else if ((alLen(m1) == 0) || (alLen(m2) == 0)) {
		return map[any]any{}
	} else if (alLen(m1) <= alLen(m2)) {
		return xaBeWasmClrInterLoop(mapKeys(m1), m1, m2, map[any]any{})
	} else {
		return xaBeWasmClrInterLoop(mapKeys(m2), m2, m1, map[any]any{})
	}
}

// Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`.
// local
func xaBeWasmClrBrLoop(stk any, d any, cdef any, prev any) any {
	if ((stk == nil) || (alTail(stk) == nil)) {
		return xaRevPrepend(prev, stk)
	} else if (d == 0) {
		fr := alHead(stk)
		if (nth(0, fr) == 1) {
			return xaRevPrepend(prev, stk)
		} else {
			fr2 := []any{
				nth(0, fr),
				nth(1, fr),
				nth(2, fr),
				nth(3, fr),
				nth(4, fr),
				xaBeWasmClrInter(nth(5, fr), cdef),
				nth(6, fr),
			}
			return xaRevPrepend(prev, alCons(fr2, alTail(stk)))
		}
	} else {
		return xaBeWasmClrBrLoop(alTail(stk), alWrap((d - 1)), cdef, alCons(alHead(stk), prev))
	}
}

// Record a branch targeting depth `d` if current point is reachable (`not cdead`).
// local
func xaBeWasmClrBr(stk any, d any, cdef any, cdead any) any {
	if alTruthy(cdead) {
		return stk
	} else {
		return xaBeWasmClrBrLoop(stk, d, cdef, nil)
	}
}

// Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`.
// local
func xaBeWasmClrBrTable(xs any, rem any, stk any, cdef any, cdead any) any {
	if (rem <= 0) {
		return stk
	} else {
		r := xaObjWasmPpUleb(xs, 0, 1)
		return xaBeWasmClrBrTable(
			alTail(r),
			alWrap((rem - 1)),
			xaBeWasmClrBr(stk, alHead(r), cdef, cdead),
			cdef,
			cdead,
		)
	}
}

// Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`.
// local
func xaBeWasmClrTouch(v any, op any, pos any, cdef any, cdead any, linfo any) any {
	isR := (op == 32)
	isW := ((op == 33) || (op == 34))
	badR := alAnd(isR, func() any { return ((!alTruthy(cdead)) && (alGet(cdef, v) == nil)) })
	prev := alGet(linfo, v)
	li2 := func() any { if (prev == nil) { return alPut(linfo, v, []any{pos, pos, badR}) }; return alPut(linfo, v, []any{nth(0, prev), pos, alOr(nth(2, prev), func() any { return badR })}) }()
	cd2 := func() any { if (alTruthy(isW) && (!alTruthy(cdead))) { return alPut(cdef, v, true) }; return cdef }()
	return alCons(cd2, li2)
}

// Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state.
// local
func xaBeWasmClrAlt(stk any, cdef any, cdead any) any {
	if (alTail(stk) == nil) {
		return []any{stk, cdef, cdead}
	} else {
		top := alHead(stk)
		fdef := func() any { if alTruthy(cdead) { return alSym("top") }; return cdef }()
		top2 := []any{
			nth(0, top),
			nth(1, top),
			nth(2, top),
			nth(3, top),
			xaBeWasmClrInter(nth(4, top), fdef),
			nth(5, top),
			true,
		}
		return []any{alCons(top2, alTail(stk)), nth(2, top), nth(3, top)}
	}
}

// Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans.
// local
func xaBeWasmClrEnd(stk any, pos any, cdef any, cdead any, loops any) any {
	if (alTail(stk) == nil) {
		return []any{stk, cdef, cdead, loops}
	} else {
		top := alHead(stk)
		kind := nth(0, top)
		fdef := func() any { if alTruthy(cdead) { return alSym("top") }; return cdef }()
		loops2 := func() any { if (kind == 1) { return alCons(alCons(nth(1, top), pos), loops) }; return loops }()
		merged := func() any {
			if (kind == 2) {
				td := func() any { if alTruthy(nth(6, top)) { return nth(4, top) }; return fdef }()
				ed := func() any {
					if alTruthy(nth(6, top)) {
						return fdef
					} else if alTruthy(nth(3, top)) {
						return alSym("top")
					} else {
						return nth(2, top)
					}
				}()
				return xaBeWasmClrInter(xaBeWasmClrInter(td, ed), nth(5, top))
			} else if (kind == 3) {
				return xaBeWasmClrInter(xaBeWasmClrInter(nth(4, top), fdef), nth(5, top))
			} else if (kind == 1) {
				return fdef
			} else {
				return xaBeWasmClrInter(fdef, nth(5, top))
			}
		}()
		ndead := alEq(merged, alSym("top"))
		ndef := func() any { if alTruthy(ndead) { return map[any]any{} }; return merged }()
		return []any{alTail(stk), ndef, ndead, loops2}
	}
}

// Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans.
// local
func xaBeWasmClrScan(xs any, np any, pos any, stk any, cdef any, cdead any, loops any, linfo any) any {
	if (xs == nil) {
		return alCons(loops, linfo)
	} else {
		x := alHead(xs)
		if pairp(x) {
			if alEq(alHead(x), alSym("dbg")) {
				return xaBeWasmClrScan(alTail(xs), np, pos, stk, cdef, cdead, loops, linfo)
			} else if alEq(alHead(x), alSym("loc")) {
				v := nth(2, x)
				if (v >= np) {
					tr := xaBeWasmClrTouch(v, nth(1, x), pos, cdef, cdead, linfo)
					return xaBeWasmClrScan(alTail(xs), np, alWrap((pos + 1)), stk, alHead(tr), cdead, loops, alTail(tr))
				} else {
					return xaBeWasmClrScan(alTail(xs), np, alWrap((pos + 1)), stk, cdef, cdead, loops, linfo)
				}
			} else {
				return xaBeWasmClrScan(alTail(xs), np, alWrap((pos + 1)), stk, cdef, cdead, loops, linfo)
			}
		} else {
			rest := alHead(xaObjWasmPpCopyImm(x, alTail(xs), nil))
			if ((x == 2) || (x == 3) || (x == 4) || (x == 6)) {
				kind := func() any {
					if (x == 3) {
						return 1
					} else if (x == 4) {
						return 2
					} else if (x == 6) {
						return 3
					} else {
						return 0
					}
				}()
				sp := func() any { if (x == 3) { return pos }; return -1 }()
				return xaBeWasmClrScan(
					rest,
					np,
					alWrap((pos + 1)),
					alCons([]any{kind, sp, cdef, cdead, alSym("top"), alSym("top"), nil}, stk),
					cdef,
					cdead,
					loops,
					linfo,
				)
			} else if ((x == 5) || (x == 7) || (x == 25)) {
				ar := xaBeWasmClrAlt(stk, cdef, cdead)
				return xaBeWasmClrScan(rest, np, alWrap((pos + 1)), nth(0, ar), nth(1, ar), nth(2, ar), loops, linfo)
			} else if ((x == 11) || (x == 24)) {
				er := xaBeWasmClrEnd(stk, pos, cdef, cdead, loops)
				return xaBeWasmClrScan(
					rest,
					np,
					alWrap((pos + 1)),
					nth(0, er),
					nth(1, er),
					nth(2, er),
					nth(3, er),
					linfo,
				)
			} else if (x == 12) {
				d := alHead(xaObjWasmPpUleb(alTail(xs), 0, 1))
				return xaBeWasmClrScan(
					rest,
					np,
					alWrap((pos + 1)),
					xaBeWasmClrBr(stk, d, cdef, cdead),
					map[any]any{},
					true,
					loops,
					linfo,
				)
			} else if (x == 13) {
				d := alHead(xaObjWasmPpUleb(alTail(xs), 0, 1))
				return xaBeWasmClrScan(
					rest,
					np,
					alWrap((pos + 1)),
					xaBeWasmClrBr(stk, d, cdef, cdead),
					cdef,
					cdead,
					loops,
					linfo,
				)
			} else if (x == 14) {
				rn := xaObjWasmPpUleb(alTail(xs), 0, 1)
				stk2 := xaBeWasmClrBrTable(alTail(rn), alWrap((alHead(rn) + 1)), stk, cdef, cdead)
				return xaBeWasmClrScan(rest, np, alWrap((pos + 1)), stk2, map[any]any{}, true, loops, linfo)
			} else if ((x == 0) || (x == 8) || (x == 9) || (x == 15)) {
				return xaBeWasmClrScan(rest, np, alWrap((pos + 1)), stk, map[any]any{}, true, loops, linfo)
			} else {
				return xaBeWasmClrScan(rest, np, alWrap((pos + 1)), stk, cdef, cdead, loops, linfo)
			}
		}
	}
}

// Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`.
// local
func xaBeWasmClrExtLoops(loops any, s any, e any) any {
	if (loops == nil) {
		return e
	} else {
		lp := alHead(loops)
		ls := alHead(lp)
		le := alTail(lp)
		e2 := func() any { if ((s < ls) && (e >= ls) && (le > e)) { return le }; return e }()
		return xaBeWasmClrExtLoops(alTail(loops), s, e2)
	}
}

// Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype.
// local
func xaBeWasmClrGroupIvs(ks any, linfo any, loops any, lvt any, byVt any) any {
	if (ks == nil) {
		return byVt
	} else {
		v := alHead(ks)
		info := alGet(linfo, v)
		vt := alGet(lvt, v)
		if (vt == nil) {
			return xaBeWasmClrGroupIvs(alTail(ks), linfo, loops, lvt, byVt)
		} else {
			s := func() any { if alTruthy(nth(2, info)) { return -1 }; return nth(0, info) }()
			e := xaBeWasmClrExtLoops(loops, s, nth(1, info))
			key := alWrap((alWrap((alWrap((s + 1)) * 1048576)) + v))
			cur := alGet(byVt, vt)
			return xaBeWasmClrGroupIvs(
				alTail(ks),
				linfo,
				loops,
				lvt,
				alPut(byVt, vt, alCons(alCons(key, []any{s, v, e}), cur)),
			)
		}
	}
}

// Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`.
// local
func xaBeWasmClrAllocOne(s any, v any, e any, buckets any, prev any) any {
	if (buckets == nil) {
		return alCons(v, xaRevPrepend(prev, []any{alCons(e, v)}))
	} else {
		b := alHead(buckets)
		if (alHead(b) < s) {
			return alCons(alTail(b), xaRevPrepend(prev, alCons(alCons(e, alTail(b)), alTail(buckets))))
		} else {
			return xaBeWasmClrAllocOne(s, v, e, alTail(buckets), alCons(b, prev))
		}
	}
}

// Greedy linear-scan local coloring for one valtype's start-sorted interval list.
// local
func xaBeWasmClrAssignVt(ivs any, buckets any, cmap any, changed any) any {
	if (ivs == nil) {
		return alCons(cmap, changed)
	} else {
		iv := alTail(alHead(ivs))
		s := nth(0, iv)
		v := nth(1, iv)
		e := nth(2, iv)
		al := xaBeWasmClrAllocOne(s, v, e, buckets, nil)
		c := alHead(al)
		return xaBeWasmClrAssignVt(
			alTail(ivs),
			alTail(al),
			alPut(cmap, v, c),
			alOr(changed, func() any { return (!(c == v)) }),
		)
	}
}

// Run linear-scan local coloring across all Wasm valtypes.
// local
func xaBeWasmClrAssignAll(vts any, byVt any, cmap any, changed any) any {
	if (vts == nil) {
		return alCons(cmap, changed)
	} else {
		ivs := alGet(byVt, alHead(vts))
		if ((ivs == nil) || (alTail(ivs) == nil)) {
			return xaBeWasmClrAssignAll(alTail(vts), byVt, cmap, changed)
		} else {
			r := xaBeWasmClrAssignVt(xaAirRaSortCar(ivs), nil, cmap, changed)
			return xaBeWasmClrAssignAll(alTail(vts), byVt, alHead(r), alTail(r))
		}
	}
}

// Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged.
// local
func xaBeWasmClrRewrite(rev any, np any, cmap any, acc any) any {
	if (rev == nil) {
		return reverse(acc)
	} else {
		x := alHead(rev)
		if (pairp(x) && alEq(alHead(x), alSym("loc")) && (nth(2, x) >= np)) {
			c := alGet(cmap, nth(2, x))
			return xaBeWasmClrRewrite(
				alTail(rev),
				np,
				cmap,
				alCons(func() any { if (c == nil) { return x }; return []any{alSym("loc"), nth(1, x), c} }(), acc),
			)
		} else {
			return xaBeWasmClrRewrite(alTail(rev), np, cmap, alCons(x, acc))
		}
	}
}

// Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`.
// local
func xaBeWasmColorLocalsMap(bodyRev any, np any, pvts any, locals any) any {
	if ((locals == nil) || ((alTail(locals) == nil) && (pvts == nil))) {
		return alCons(bodyRev, nil)
	} else {
		lvt := xaBeWasmClrLvtMap(locals, np, map[any]any{})
		sc := xaBeWasmClrScan(
			reverse(bodyRev),
			np,
			0,
			[]any{[]any{0, -1, map[any]any{}, nil, alSym("top"), alSym("top"), nil}},
			map[any]any{},
			nil,
			nil,
			map[any]any{},
		)
		linfo := alTail(sc)
		if ((alLen(linfo) == 0) || ((alLen(linfo) <= 1) && (pvts == nil))) {
			return alCons(bodyRev, nil)
		} else {
			pa := xaBeWasmClrScanAff(reverse(bodyRev), np, 0, -1, map[any]any{}, map[any]any{})
			byVt := xaBeWasmClrGroupIvs(mapKeys(linfo), linfo, alHead(sc), lvt, map[any]any{})
			asgn := xaBeWasmClrAssignAff(
				[]any{127, 126, 125, 124, 123},
				byVt,
				pvts,
				alHead(pa),
				alTail(pa),
				alHead(sc),
				np,
				map[any]any{},
				nil,
			)
			if (!alTruthy(alTail(asgn))) {
				return alCons(bodyRev, nil)
			} else {
				return alCons(xaBeWasmClrRewrite(bodyRev, np, alHead(asgn), nil), alHead(asgn))
			}
		}
	}
}

// Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`.
func xaBeWasmColorLocals(bodyRev any, np any, locals any) any {
	return alHead(xaBeWasmColorLocalsMap(bodyRev, np, nil, locals))
}

// Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup.
// local
func xaBeWasmClrComposeLmap(ks any, cmap any, lmap any, np any) any {
	if (ks == nil) {
		return lmap
	} else {
		k := alHead(ks)
		c := alGet(cmap, k)
		f := func() any {
			if (c == nil) {
				return nil
			} else if (c < np) {
				return c
			} else {
				return alGet(lmap, c)
			}
		}()
		return xaBeWasmClrComposeLmap(
			alTail(ks),
			cmap,
			func() any { if (f == nil) { return lmap }; return alPut(lmap, k, f) }(),
			np,
		)
	}
}

// Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal.
// local
func xaBeWasmFinishOne(r any, tidx any, amap any, thunks any, trapFn any, stubM any) any {
	np := xaObjWasmLen(nth(1, r))
	res0 := xaBeWasmPeepOpt(xaBeWasmResolveBody(nth(4, r), amap, thunks, nil), np)
	fnm := nth(0, r)
	res1 := func() any { if (stringp(fnm) && alTruthy(stringEqAt(fnm, 0, "__wasm_"))) { return res0 }; return xaBeWasmPeepStubLoads(res0, stubM, (!(stringp(fnm) && alTruthy(stringEqAt(fnm, 0, "rt_"))))) }()
	rw := xaObjWasmPpBodyRw(res1, np, nth(3, r), nth(2, r), trapFn)
	cp := xaBeWasmColorLocalsMap(alHead(rw), np, nth(1, r), nth(3, r))
	crev := xaBeWasmPcpExt(xaBeWasmPostColorPeep(alHead(cp)), np, stubM)
	cmap := alTail(cp)
	lr := xaBeWasmRelocalFreq(crev, np, nth(3, r))
	nspec := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(r)))))) { return nth(5, r) }; return nil }()
	crev2 := func() any { if (nspec == nil) { return crev }; return xaBeWasmPatchNat(crev, np, xaObjWasmLen(alHead(lr)), nspec) }()
	lmap := func() any { if mapp(cmap) { return xaBeWasmClrComposeLmap(mapKeys(cmap), cmap, alTail(lr), np) }; return alTail(lr) }()
	return []any{tidx, alHead(lr), crev2, alTail(rw), lmap}
}

// Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing.
// local
func xaBeWasmFinishPrep(recs any, idx any, thunkBase any, liveSeen any, mc any, pos any, witems any, liveCnt any, names any) any {
	if (recs == nil) {
		return []any{mc, reverse(names), reverse(witems), liveCnt, pos}
	} else {
		r := alHead(recs)
		if ((idx < thunkBase) && (alGet(liveSeen, idx) == nil)) {
			return xaBeWasmFinishPrep(
				alTail(recs),
				alWrap((idx + 1)),
				thunkBase,
				liveSeen,
				mc,
				alWrap((pos + 1)),
				witems,
				liveCnt,
				alCons(nth(0, r), names),
			)
		} else {
			tr := xaBeWasmTypeIdx(nth(1, r), nth(2, r), mc)
			w := alWrap((1 + xaListLen(nth(4, r))))
			return xaBeWasmFinishPrep(
				alTail(recs),
				alWrap((idx + 1)),
				thunkBase,
				liveSeen,
				alTail(tr),
				alWrap((pos + 1)),
				alCons(alCons(w, []any{pos, alHead(tr), r}), witems),
				alWrap((liveCnt + 1)),
				alCons(nth(0, r), names),
			)
		}
	}
}

// Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items.
// local
func xaBeWasmFinishLoop(items any, amap any, thunks any, trapFn any, stubM any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaBeWasmFinishLoop(
			alTail(items),
			amap,
			thunks,
			trapFn,
			stubM,
			alCons(alCons(nth(0, it), xaBeWasmFinishOne(nth(2, it), nth(1, it), amap, thunks, trapFn, stubM)), acc),
		)
	}
}

// `pmap-vec` worker finishing one LPT chunk of live Wasm functions.
func xaBeWasmFinishChunk(task any) any {
	sh := alTail(task)
	return xaBeWasmFinishLoop(alHead(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), nil)
}

// Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order.
// local
func xaBeWasmFinishAssemble(pos any, total any, livePairs any, acc any) any {
	if (pos >= total) {
		return reverse(acc)
	} else if (pairp(livePairs) && (alHead(alHead(livePairs)) == pos)) {
		return xaBeWasmFinishAssemble(
			alWrap((pos + 1)),
			total,
			alTail(livePairs),
			alCons(alTail(alHead(livePairs)), acc),
		)
	} else {
		return xaBeWasmFinishAssemble(
			alWrap((pos + 1)),
			total,
			livePairs,
			alCons([]any{0, nil, nil, nil, nil}, acc),
		)
	}
}

// Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`).
func xaBeWasmFinishFuncsLivePar(recs any, idx any, thunkBase any, liveSeen any, amap any, mc any) any {
	stubM := xaBeWasmStubPeepMap(mc)
	seen2 := xaBeWasmStubPeepLive(stubM, liveSeen)
	prep := xaBeWasmFinishPrep(recs, idx, thunkBase, seen2, mc, 0, nil, 0, nil)
	mc2 := nth(0, prep)
	names := nth(1, prep)
	witems := nth(2, prep)
	liveCnt := nth(3, prep)
	total := nth(4, prep)
	thunks := alGet(mc2, "thunks")
	trapFn := xaBeWasmFidx("rt_wasm_oob_trap", mc2)
	nw := xaBeWasmChooseWorkers(liveCnt, mc2)
	livePairs := func() any {
		if ((liveCnt < 16) || (nw <= 1)) {
			return xaBeWasmFinishLoop(xaBeWasmStripWeights(witems, nil), amap, thunks, trapFn, stubM, nil)
		} else {
			buckets := xaAirOptParLptBuckets(witems, nw)
			tasks := xaAirOptParMkTasks(buckets, []any{amap, thunks, trapFn, stubM}, nil)
			resVec := pmapVec(xaBeWasmFinishChunk, tasks)
			return xaAirOptParMergeRunsIdx(xaBeWasmParCollectRuns(resVec, 0, alLen(resVec), nil))
		}
	}()
	return []any{xaBeWasmFinishAssemble(0, total, livePairs, nil), mc2, names}
}

// Strip `(weight . item)` wrappers from `witems` while preserving sequential order.
// local
func xaBeWasmStripWeights(witems any, acc any) any {
	if (witems == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmStripWeights(alTail(witems), alCons(alTail(alHead(witems)), acc))
	}
}

