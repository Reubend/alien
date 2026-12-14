// [Alien pure view (go) | 150 fns, 0 structs | 0 effectful]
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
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

// Leader flags of v[i, n): index 0, every label and every instruction after a branch, return or trap.
// local
func xavA64CspLeaders(v []any, i int64, n int64, prevBr bool, acc []any) []any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ld := alOr(
			(i == 0),
			func() any {
				return alOr(prevBr, func() any { return alEq(alHead(alAt(v, i)), alSym("lbl")) })
			},
		)
		return xavA64CspLeaders(
			v,
			alWrap((i + 1)),
			n,
			xavA64CspBrP(alAt(v, i)),
			func() any { if alTruthy(ld) { return alCons(i, acc) }; return acc }(),
		)
	}
}

// Machine CFG of `v`: `(vec starts ends block-of-index succs preds refs)` over the basic blocks starting at the leaders
// (successors: fallthrough, local branch targets, and for `br` the arm labels of its jump table among the entry's
// manifests `jl`, xav-a64-csp-br-table); `refs` is the set of every atom an instruction operand or a jump table names
// (the labels a block without predecessors may still be entered through).
// local
func xavA64CspCfg(v []any, jl any) []any {
	n := alLen(v)
	sv := alApply(vec, xavA64CspLeaders(v, 0, n, nil, nil))
	nb := alLen(sv)
	ev := alApply(vec, xavA64CspEnds(sv, 1, nb, n, nil))
	bo := xavA64CspRangeVec(xavA64CspBlkRanges(sv, ev, alWrap((nb - 1)), nil), n)
	lm := xavA64CspLblMap(v, 0, n, map[any]any{})
	su := alApply(vec, xavA64CspSuccList(v, sv, ev, bo, lm, jl, 0, nb, nil))
	return []any{
		sv,
		ev,
		bo,
		su,
		alApply(vec, xavA64CspMapList(xavA64CspPreds(su, 0, nb, map[any]any{}), alWrap((nb - 1)), nil, nil)),
		xavA64CspAtoms(jl, xavA64CspOpAtoms(v, 0, n, map[any]any{})),
	}
}

// `m` with every atom of the operands of the non-label instructions of v[i, n).
// local
func xavA64CspOpAtoms(v []any, i int64, n int64, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else if alEq(alHead(alAt(v, i)), alSym("lbl")) {
		return xavA64CspOpAtoms(v, alWrap((i + 1)), n, m)
	} else {
		return xavA64CspOpAtoms(v, alWrap((i + 1)), n, xavA64CspAtoms(alTail(alAt(v, i)), m))
	}
}

// `m` with every string and fixnum atom of the tree `x`.
// local
func xavA64CspAtoms(x any, m map[any]any) map[any]any {
	if (stringp(x) || alTruthy(fixnump(x))) {
		return alNarrow[map[any]any](alPut(m, x, true))
	} else if pairp(x) {
		return xavA64CspAtoms(alTail(x), xavA64CspAtoms(alHead(x), m))
	} else {
		return m
	}
}

// Block end indices (exclusive): the next leader, `n` for the last block.
// local
func xavA64CspEnds(sv []any, i int64, nb int64, n int64, acc []any) []any {
	if (i > nb) {
		return reverse(acc)
	} else {
		return xavA64CspEnds(
			sv,
			alWrap((i + 1)),
			nb,
			n,
			alCons(func() any { if (i < nb) { return alAt(sv, i) }; return n }(), acc),
		)
	}
}

// Ascending `(start end bid)` ranges of the blocks 0 .. `b`, onto `acc` (for the block-of-index vector).
// local
func xavA64CspBlkRanges(sv []any, ev []any, b int64, acc []any) []any {
	if (b < 0) {
		return acc
	} else {
		return xavA64CspBlkRanges(sv, ev, alWrap((b - 1)), alCons([]any{alAt(sv, b), alAt(ev, b), b}, acc))
	}
}

// Successor lists of blocks [b, nb).
// local
func xavA64CspSuccList(v []any, sv []any, ev []any, bo []any, lm map[any]any, jl any, b int64, nb int64, acc []any) []any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		li := alAt(v, alWrap((alAt(ev, b) - 1)))
		tgt := xavA64CspBrTgt(li)
		ti := func() any { if (tgt == nil) { return -1 }; return alMapGetOr(lm, tgt, -1) }()
		s1 := func() any { if (alTruthy(xavA64CspUncondP(li)) || (alWrap((b + 1)) >= nb)) { return nil }; return []any{alWrap((b + 1))} }()
		s2 := func() any { if (ti >= 0) { return alCons(alAt(bo, ti), s1) }; return s1 }()
		s3 := func() any {
			if alEq(alHead(li), alSym("br")) {
				return xavListFold(
					func(a []any, l any) []any {
						if alHas(lm, l) {
							return alCons(alAt(bo, alGet(lm, l)), a)
						} else {
							return a
						}
					},
					s2,
					xavA64CspBrTable(v, alWrap((alAt(ev, b) - 2)), alAt(sv, b), jl),
				)
			} else {
				return s2
			}
		}()
		return xavA64CspSuccList(v, sv, ev, bo, lm, jl, alWrap((b + 1)), nb, alCons(s3, acc))
	}
}

// Arm labels of the jump table a `br` dispatches through: the table named by the nearest `adr-lbl` of a jump-table
// label in its block (v[j] back to the block start `s`), every label of every table `jl` when none is found.
// local
func xavA64CspBrTable(v []any, j int64, s int64, jl any) []any {
	if (j < s) {
		return xavA64CspJtLbls(jl, nil)
	} else if (alTruthy(member(alHead(alAt(v, j)), []any{alSym("adr-lbl"), alSym("adr-lbl-add")})) &&
		stringp(xavI2(alAt(v, j)))) {
		t1 := xavListFold(
			func(acc any, tb any) any {
				if ((acc == nil) && pairp(tb) && alEqual(alHead(tb), xavI2(alAt(v, j)))) {
					return tb
				} else {
					return acc
				}
			},
			nil,
			func() any { if pairp(jl) { return jl }; return nil }(),
		)
		if pairp(t1) {
			return xavA64CspJtLbls(alTail(t1), nil)
		} else {
			return xavA64CspJtLbls(jl, nil)
		}
	} else {
		return xavA64CspBrTable(v, alWrap((j - 1)), s, jl)
	}
}

// Predecessor lists (a `bid -> list` map) from the successor lists.
// local
func xavA64CspPreds(su []any, b int64, nb int64, pm map[any]any) map[any]any {
	if (b >= nb) {
		return pm
	} else {
		return xavA64CspPreds(
			su,
			alWrap((b + 1)),
			nb,
			xavListFold(
				func(p map[any]any, s any) map[any]any {
					return alNarrow[map[any]any](alPut(p, s, alCons(b, alMapGetOr(p, s, nil))))
				},
				pm,
				alAt(su, b),
			),
		)
	}
}

// Local labels named by the entry's jump-table manifests (any string inside them).
// local
func xavA64CspJtLbls(x any, acc []any) []any {
	if stringp(x) {
		return alCons(x, acc)
	} else if pairp(x) {
		return xavA64CspJtLbls(alTail(x), xavA64CspJtLbls(alHead(x), acc))
	} else {
		return acc
	}
}

// Rename alists, in application order, for the CFG edge ending at index `j - 1` (owner `o`) into the start of AIR block
// `bid` (`ax` = `(vec af fparams-layout owners aliases hot-map machine-vector param-registers tc-params gc-names consts)`): the edge
// arguments of the owner block's edge to `bid`
// become the block's parameters when the owner is its terminator or the last of its instructions with code, through a
// chain of codeless blocks when the owner block reaches `bid` only through them (their code fused away, so the machine
// edge skips them). When the owner block reaches `bid` by no such path but has a single successor and the edge leaves the
// owner's range (target owner `tw`), the edge goes to that successor (a pass may own its entry label by another block,
// such as a shrink-wrapped loop header). From the prologue into the entry block the function parameters' entry
// registers become the parameters.
// local
func xavA64CspEdgeRen(ax []any, o any, bid int64, tw any) []any {
	af := alAt(ax, 0)
	if ((o == nil) && (bid == 0)) {
		return []any{alAt(ax, 1)}
	} else if (o == nil) {
		ch := xavA64CspEdgePath(ax, 0, bid, 4)
		if alEq(ch, alSym("none")) {
			return nil
		} else {
			return ch
		}
	} else if (!(vecp(o) &&
		(!(alTruthy(alAt(o, 3)))) &&
		alTruthy(func() any {
			ni := alLen(alAt(alAt(alAt(af, 10), alAt(o, 0)), 6))
			return alOr(
				(!(alAt(o, 0) == bid)),
				func() any {
					return alOr(
						(alAt(o, 1) == ni),
						func() any {
							return xavA64CspEmptyBetweenP(alAt(ax, 4), alAt(o, 0), alWrap((alAt(o, 1) + 1)), alWrap((ni + 1)))
						},
					)
				},
			)
		}()))) {
		return nil
	} else {
		ch := xavA64CspEdgePath(ax, alAt(o, 0), bid, 4)
		es := alAt(alAt(af, 7), alAt(o, 0))
		one := (alEq(ch, alSym("none")) && pairp(es) && (alTail(es) == nil) && (!(alEqual(tw, o))))
		if (!(alEq(ch, alSym("none")))) {
			return ch
		} else if alTruthy(one) {
			c2 := xavA64CspEdgePath(ax, alAt(o, 0), alHead(alHead(es)), 4)
			if alEq(c2, alSym("none")) {
				return nil
			} else {
				return c2
			}
		} else {
			return xavA64CspPredEdgeRen(ax, alAt(o, 0), bid)
		}
	}
}

// Rename alists of the AIR path from block `x` to block `bid`: the direct edge, else the shortest path through codeless
// blocks (breadth first, each block once), or `none`.
// local
func xavA64CspEdgePath(ax []any, x int64, bid int64, fuel int64) any {
	return xavA64CspEdgePaths(ax, x, bid)
}

// True when the hot ranges of block `bid` from position `i` through its terminator hold labels and unconditional
// branches only (`ax` slot 5: the machine vector): a block whose code a pass threaded or fused away, or whose only code
// is the jump a threaded branch skips (no data effect lies on the skipped path).
// local
func xavA64CspCodelessP(ax []any, bid int64, i int64) bool {
	ni := alLen(alAt(alAt(alAt(alAt(ax, 0), 10), bid), 6))
	h := alMapGetOr(alAt(ax, 4), xavA64CspPk(bid, i), nil)
	if (i > ni) {
		return true
	} else if (pairp(h) && (!(alTruthy(xavA64CspLblsOnlyP(alAt(ax, 5), nth(0, h), nth(1, h)))))) {
		return nil
	} else {
		return xavA64CspCodelessP(ax, bid, alWrap((i + 1)))
	}
}

// True when v[s, e) holds labels and unconditional `b` branches only.
// local
func xavA64CspLblsOnlyP(v []any, s int64, e int64) bool {
	if (s >= e) {
		return true
	} else if (!(alTruthy(member(alHead(alAt(v, s)), []any{alSym("lbl"), alSym("b")})))) {
		return nil
	} else {
		return xavA64CspLblsOnlyP(v, alWrap((s + 1)), e)
	}
}

// Rename alist of the edges `es` into block `bid`: the first edge's, plus the register-specific pairs of every further
// edge to `bid` (a two-way branch into one block with different arguments: the register holding an argument decides, or
// a fresh word there, the branchless select of the two, `(sel . 0)`).
// local
func xavA64CspEdgesRen(ax []any, es []any, bid int64) []any {
	ps := alAt(alAt(alAt(alAt(ax, 0), 10), bid), 2)
	n := xavA64CspEdgesTo(es, bid, 0)
	al := alHead(xavListFold(
		func(acc any, e any) any {
			if (!(alHead(e) == bid)) {
				return acc
			} else if (!alTruthy(alTail(acc))) {
				return alCons(xavA64CspArgRen(alTail(e), ps, alHead(acc), ax, (n == 1)), true)
			} else {
				return alCons(xavA64CspArgRen(alTail(e), ps, alHead(acc), ax, nil), true)
			}
		},
		alCons(nil, nil),
		es,
	))
	if (n > 1) {
		return xavA64CspAddSelPairs(al)
	} else {
		return al
	}
}

// Number of the edges of `es` into block `bid`, plus `k`.
// local
func xavA64CspEdgesTo(es []any, bid int64, k int64) int64 {
	if (es == nil) {
		return k
	} else if (alHead(alHead(es)) == bid) {
		return xavA64CspEdgesTo(alTail(es), bid, alWrap((k + 1)))
	} else {
		return xavA64CspEdgesTo(alTail(es), bid, k)
	}
}

// Rename chain from the search root to block `u` (parents `par`), followed by the alists `tail`.
// local
func xavA64CspEdgeChain(ax []any, par map[any]any, u int64, tail []any) []any {
	p := alMapGetOr(par, u, alCons(-1, nil))
	if (alHead(p) < 0) {
		return tail
	} else {
		return xavA64CspEdgeChain(
			ax,
			par,
			alHead(p),
			alCons(xavA64CspEdgesRen(ax, alAt(alAt(alAt(ax, 0), 7), alHead(p)), u), tail),
		)
	}
}

// `st` renamed by each alist of `chain` in turn (xav-a64-csp-rename).
// local
func xavA64CspRenameChain(st []any, chain []any, gcs map[any]any) []any {
	return xavListFold(
		func(s1 []any, pairs any) []any {
			return xavA64CspRename(s1, pairs, gcs)
		},
		st,
		chain,
	)
}

// `((v . arg) . (v . param))` pairs of edge arguments `as` and block parameters `ps` (variable arguments only, each
// argument through the alias map, `ax` slot 3), as `(slot . pair)` for a parameter whose entry register the binding
// records (`ax` slot 6, xav-a64-csp-param-locs): that register takes the parameter's name, and every other copy of the
// argument too when the edge is the only one from its block into the target (`uniq`; of a two-way branch into one
// block with different arguments only the register can tell which edge ran); a constant argument (`ax` slot 9) of a
// GC-safe parameter (slot 8) also matches a register holding any GC-safe word.
// local
func xavA64CspArgRen(as any, ps []any, acc []any, ax []any, uniq bool) []any {
	if ((!pairp(as)) || (ps == nil)) {
		return acc
	} else {
		return xavA64CspArgRen(
			alTail(as),
			alTail(ps),
			func() any {
				if symbolp(alHead(as)) {
					al := alAt(ax, 3)
					fa := xavA64CspRoot(al, alStr(alHead(as)), 16)
					tp := xavA64CspRoot(al, alHead(alHead(ps)), 16)
					sl := alMapGetOr(alAt(ax, 6), alHead(alHead(ps)), -1)
					kw := alMapGetOr(alAt(ax, 9), fa, nil)
					acc0 := func() any { if alTruthy(fixnump(kw)) { return alCons(func() any { if (!(sl == -1)) { return alCons(sl, alCons(alCons(alSym("k"), kw), alCons(alSym("w"), tp))) }; return alCons(alCons(alSym("k"), kw), alCons(alSym("w"), tp)) }(), acc) }; return acc }()
					if ((!(sl == -1)) && alHas(alAt(ax, 8), tp)) {
						gt := alGet(alAt(ax, 8), tp)
						ck := func() any {
							if alEq(gt, alSym("tag0")) {
								return alSym("c0")
							} else if alEq(gt, alSym("b1")) {
								return alSym("cf")
							} else {
								return alSym("c")
							}
						}()
						a1 := alCons(alCons(sl, alCons(alCons(ck, alAt(ax, 8)), alCons(alSym("w"), tp))), alCons(alCons(sl, alCons(alCons(alSym("v"), fa), alCons(alSym("v"), tp))), alCons(alCons(sl, alCons(alCons(alSym("w"), fa), alCons(alSym("w"), tp))), acc0)))
						if alTruthy(uniq) {
							return alCons(alCons(alCons(alSym("v"), fa), alCons(alSym("v"), tp)), alCons(alCons(alCons(alSym("w"), fa), alCons(alSym("w"), tp)), a1))
						} else {
							return a1
						}
					} else if (!(sl == -1)) {
						a1 := alCons(alCons(sl, alCons(alCons(alSym("v"), fa), alCons(alSym("v"), tp))), alCons(alCons(sl, alCons(alCons(alSym("w"), fa), alCons(alSym("w"), tp))), acc0))
						if alTruthy(uniq) {
							return alCons(alCons(alCons(alSym("v"), fa), alCons(alSym("v"), tp)), alCons(alCons(alCons(alSym("w"), fa), alCons(alSym("w"), tp)), a1))
						} else {
							return a1
						}
					} else {
						return alCons(alCons(alCons(alSym("v"), fa), alCons(alSym("v"), tp)), alCons(alCons(alCons(alSym("w"), fa), alCons(alSym("w"), tp)), acc0))
					}
				} else if (pairp(alHead(as)) &&
					alEq(alHead(alHead(as)), alSym("i")) &&
					pairp(alTail(alHead(as))) &&
					alTruthy(fixnump(alHead(alTail(alHead(as)))))) {
					al := alAt(ax, 3)
					pty := alTail(alHead(ps))
					n := alHead(alTail(alHead(as)))
					kw := func() any {
						if alEqual(pty, "val") {
							s := alWrap(alShl(n, 3))
							if (alShr(s, 3) == n) {
								return s
							} else {
								return nil
							}
						} else if alTruthy(member(pty, []any{"i64", "i32", "i16", "i8", "b1"})) {
							return n
						} else {
							return nil
						}
					}()
					tp := xavA64CspRoot(al, alHead(alHead(ps)), 16)
					sl := alMapGetOr(alAt(ax, 6), alHead(alHead(ps)), -1)
					a0 := func() any { if (alTruthy(uniq) && alTruthy(fixnump(kw))) { return alCons(alCons(alCons(alSym("k"), kw), alCons(alSym("w"), tp)), acc) }; return acc }()
					if ((!(sl == -1)) && alTruthy(fixnump(kw))) {
						return alCons(alCons(sl, alCons(alCons(alSym("k"), kw), alCons(alSym("v"), tp))), a0)
					} else {
						return a0
					}
				} else {
					return acc
				}
			}(),
			ax,
			uniq,
		)
	}
}

// Entry rename of the function parameters `fparams`: GPR-class parameters arrive in `x0..x7`, `f64`/`f32` ones in
// `d0..d7` (0..7) and `d16..d23` (8..15, raw-f64-v2 ABI), in order (others stay unbound or on the caller stack).
// local
func xavA64CspParamRen(ps []any, g int64, f int64, acc []any, eqv map[any]any) []any {
	if (ps == nil) {
		return acc
	} else {
		ty := alTail(alHead(ps))
		fpP := member(ty, []any{"f64", "f32"})
		vecP := alEqual(ty, "vec")
		slot := func() any {
			if alTruthy(vecP) {
				return -1
			} else if alTruthy(fpP) {
				if (f < 8) {
					return alWrap((32 + f))
				} else if (f < 16) {
					return alWrap((40 + f))
				} else {
					return -1
				}
			} else {
				if (g < 8) {
					return g
				} else {
					return -1
				}
			}
		}()
		return xavA64CspParamRen(
			alTail(ps),
			func() any { if (alTruthy(fpP) || alTruthy(vecP)) { return g }; return alWrap((g + 1)) }(),
			func() any { if (alTruthy(fpP) || alTruthy(vecP)) { return alWrap((f + 1)) }; return f }(),
			func() any { if (slot >= 0) { return alCons(alCons(alCons(alSym("e"), slot), alCons(alSym("v"), xavA64CspRoot(eqv, alHead(alHead(ps)), 16))), acc) }; return acc }(),
			eqv,
		)
	}
}

// Thread-context and Tier-2 stack words `(key . token)` of the overflow parameters `ps`: GPR parameters past the eighth
// travel in `[x28 + 512 + 8 eidx]` (xav-a64-csp-tc-key); `f64`/`f32` parameters past the sixteenth travel on the caller
// stack at `[x29 + 16 + 8*(f - 16)]`.
// local
func xavA64CspParamTc(ps []any, g int64, f int64, e int64, acc []any, eqv map[any]any) []any {
	if (ps == nil) {
		return acc
	} else {
		ty := alTail(alHead(ps))
		fpP := member(ty, []any{"f64", "f32"})
		vecP := alEqual(ty, "vec")
		fpv := alOr(fpP, func() any { return vecP })
		overTc := func() any {
			if alTruthy(fpP) {
				return nil
			} else if alTruthy(vecP) {
				return (f >= 8)
			} else {
				return (g >= 8)
			}
		}()
		tk := alCons(alSym("v"), xavA64CspRoot(eqv, alHead(alHead(ps)), 16))
		acc1 := func() any {
			if (alTruthy(fpP) && (f >= 16)) {
				return alCons(alCons(alWrap((16 + alWrap((8 * alWrap((f - 16)))))), tk), acc)
			} else if (alTruthy(overTc) && (!alTruthy(vecP))) {
				return alCons(alCons(xavA64CspTcKey(alWrap((512 + alWrap((8 * e))))), tk), acc)
			} else {
				return acc
			}
		}()
		return xavA64CspParamTc(
			alTail(ps),
			func() any { if alTruthy(fpv) { return g }; return alWrap((g + 1)) }(),
			func() any { if alTruthy(fpv) { return alWrap((f + 1)) }; return f }(),
			func() any { if alTruthy(overTc) { return alWrap((e + func() any { if alTruthy(vecP) { return 2 }; return 1 }())) }; return e }(),
			acc1,
			eqv,
		)
	}
}

// The thread-context and caller incoming stack-argument words of frame map `fm` (a frame push or pop starts a new frame,
// while the thread context and caller Tier-2 stack-argument window `[x29 + 16 ..)` stay).
// local
func xavA64CspTcWords(fm map[any]any) map[any]any {
	return alMapFold(func(m map[any]any, k int64, t1 any) map[any]any {
		if ((k >= 1000000) || (k >= 16)) {
			return alNarrow[map[any]any](alPut(m, k, t1))
		} else {
			return m
		}
	}, map[any]any{}, fm)
}

// Frame-map key of the thread-context word `[x28 + off]` of the extra-argument area (offsets 512 up to 8704; a call
// clobbers them), or -1.
// local
func xavA64CspTcKey(off int64) int64 {
	if ((off >= 512) && (off < 8704) && ((off & 7) == 0)) {
		return alWrap((1000000 + off))
	} else {
		return -1
	}
}

// In-state of machine block `b`: the join of its predecessors' out-states (each renamed on an edge into the AIR block
// that `b` starts or lies in, xav-a64-csp-edge-ren: a pass may place a block's entry label, such as a shrink-wrapped
// loop header, inside its range), the entry state for block 0 (its parameter registers already holding the parameters' tokens,
// so a prologue spill of a parameter stores its token), nil while no predecessor has a state.
// local
func xavA64CspInState(b int64, cfg []any, outs map[any]any, ax []any, bstart map[any]any, v []any) any {
	s := alAt(alAt(cfg, 0), b)
	e := alAt(alAt(cfg, 1), b)
	ov := alAt(ax, 2)
	tw := alAt(ov, s)
	bid := func() any {
		if alHas(bstart, s) {
			return alGet(bstart, s)
		} else if ((e == alWrap((s + 1))) && alEq(alHead(alAt(v, s)), alSym("lbl")) && alHas(bstart, e)) {
			return alGet(bstart, e)
		} else if vecp(tw) {
			return alAt(tw, 0)
		} else {
			return -1
		}
	}()
	return xavListFold(
		func(acc any, p any) any {
			o := alMapGetOr(outs, p, nil)
			if (o == nil) {
				return acc
			} else {
				o1 := xavA64CspEdgeRefine(o, v, cfg, p, b, ax, bid)
				ps := alAt(alAt(cfg, 0), p)
				pe := alAt(alAt(cfg, 1), p)
				dupLbl := (alHas(bstart, s) &&
					(!(alHas(bstart, ps))) &&
					(pe == s) &&
					(pe == alWrap((ps + 1))) &&
					alEq(alHead(alAt(v, ps)), alSym("lbl")))
				ch := func() any { if ((bid >= 0) && (!alTruthy(dupLbl))) { return xavA64CspEdgeRen(ax, xavA64CspEdgeOwner(cfg, ov, p, 4), bid, tw) }; return nil }()
				r0 := func() any { if pairp(ch) { return xavA64CspBadSelClob(o1, xavA64CspRenameChain(o1, ch, alAt(ax, 8)), v, cfg, p, ch, alAt(ax, 8)) }; return o1 }()
				r := func() any { if (bid >= 0) { return xavA64CspEdgeMovSync(r0, v, cfg, p) }; return r0 }()
				if (acc == nil) {
					return r
				} else {
					return xavA64CspStJoin(acc, r, alAt(ax, 8))
				}
			}
		},
		func() any {
			if (b == 0) {
				s0 := xavA64CspRename(xavA64CspStEntry(), alAt(ax, 1), alAt(ax, 8))
				return alPut(s0, 64, xavListFold(
					func(m map[any]any, kt any) map[any]any {
						return alNarrow[map[any]any](alPut(m, alHead(kt), alTail(kt)))
					},
					alAt(s0, 64),
					alAt(ax, 7),
				))
			} else {
				return nil
			}
		}(),
		alAt(alAt(cfg, 4), b),
	)
}

// AIR owner of the edge leaving machine block `p`: the owner of its last instruction with one, else (a block of prologue
// code only, such as a shrink-wrap bridge pushing the frame) the edge owner of its single predecessor (`k` such steps at
// most), else nil (the prologue).
// local
func xavA64CspEdgeOwner(cfg []any, ov []any, p int64, k int64) any {
	o := xavA64CspLastOwner(ov, alWrap((alAt(alAt(cfg, 1), p) - 1)), alAt(alAt(cfg, 0), p))
	ps := alAt(alAt(cfg, 4), p)
	if vecp(o) {
		return o
	} else if ((k > 0) && pairp(ps) && (alTail(ps) == nil)) {
		return xavA64CspEdgeOwner(cfg, ov, alHead(ps), alWrap((k - 1)))
	} else {
		return nil
	}
}

// The owner of the last instruction of ov[s, j] with an AIR owner, or nil.
// local
func xavA64CspLastOwner(ov []any, j int64, s int64) any {
	if (j < s) {
		return nil
	} else if vecp(alAt(ov, j)) {
		return alAt(ov, j)
	} else {
		return xavA64CspLastOwner(ov, alWrap((j - 1)), s)
	}
}

// Apply a mid-block AIR edge rename from `j - 1` into AIR block `bid` at `j`, clobbering any wrong-operand `csel`.
// local
func xavA64CspMidRen(st []any, v []any, j int64, bid int64, ax []any) []any {
	ch := xavA64CspEdgeRen(ax, alAt(alAt(ax, 2), alWrap((j - 1))), bid, alAt(alAt(ax, 2), j))
	if pairp(ch) {
		return xavA64CspBadSelClobIns(
			st,
			xavA64CspRenameChain(st, ch, alAt(ax, 8)),
			alAt(v, alWrap((j - 1))),
			ch,
			alAt(ax, 8),
		)
	} else {
		return st
	}
}

// Out-state of block `b` from in-state `st` (mid-block AIR block starts renamed from the previous owner, a wrong-operand
// `csel` before the start clobbered on both arms, including the `csneg` arm that renames after its step).
// local
func xavA64CspRunBlk(v []any, j int64, e int64, st []any, cx []any, ax []any, bstart map[any]any, s int64) []any {
	if (j >= e) {
		return st
	} else {
		bid := func() any { if (j > s) { return alMapGetOr(bstart, j, -1) }; return -1 }()
		ins := alAt(v, j)
		if ((bid >= 0) && alEq(alHead(ins), alSym("csneg"))) {
			st1 := xavA64CspStep(st, ins, j, cx)
			ch := xavA64CspEdgeRen(ax, alAt(alAt(ax, 2), alWrap((j - 1))), bid, alAt(alAt(ax, 2), j))
			st2 := xavA64CspRenameChain(st1, ch, alAt(ax, 8))
			st3 := func() any { if pairp(ch) { return xavA64CspBadSelClobIns(st1, st2, alAt(v, alWrap((j - 1))), ch, alAt(ax, 8)) }; return st2 }()
			return xavA64CspRunBlk(v, alWrap((j + 1)), e, st3, cx, ax, bstart, s)
		} else {
			st1 := func() any { if (bid >= 0) { return xavA64CspMidRen(st, v, j, bid, ax) }; return st }()
			return xavA64CspRunBlk(v, alWrap((j + 1)), e, xavA64CspStep(st1, ins, j, cx), cx, ax, bstart, s)
		}
	}
}

// Sweep budget of the token fixpoint: far above the loop nesting depth plus the lattice height that bound the sweeps
// of a monotone run.
// local
func xavA64CspFixSweeps() int64 {
	return 4096
}

// Worklist fixpoint of block in/out states: `(vec ins outs)` (vectors over the blocks), nil when it needs more than
// `fuel` sweeps; blocks without a reaching predecessor get the unknown state (handler and address-taken entries) once
// the worklist drains. The states live in `bid -> state` maps and the pending blocks in a set swept in block order
// (the emission order, close to a reverse postorder), so each step costs no copy of the block table.
// local
func xavA64CspFix(v []any, cfg []any, cx []any, ax []any, bstart map[any]any, wl []any, ins map[any]any, outs map[any]any, fuel int64) any {
	nb := alLen(alAt(cfg, 0))
	return xavA64CspFixRun(v, cfg, cx, ax, bstart, xavA64CspSetOf(wl), 0, ins, outs, fuel, nb, 0)
}

// Set of the elements of `xs`.
// local
func xavA64CspSetOf(xs []any) map[any]any {
	return xavListFold(
		func(m map[any]any, x any) map[any]any {
			return alNarrow[map[any]any](alPut(m, x, true))
		},
		map[any]any{},
		xs,
	)
}

// First pending block of `pend` in [b, nb), or -1.
// local
func xavA64CspNextPend(pend map[any]any, b int64, nb int64) int64 {
	if (b >= nb) {
		return -1
	} else if alHas(pend, b) {
		return b
	} else {
		return xavA64CspNextPend(pend, alWrap((b + 1)), nb)
	}
}

// Sweep loop of xav-a64-csp-fix from block `c` over the pending set `pend`; `u0` is the first block that may still
// lack an in-state, `fuel` the sweeps left.
// local
func xavA64CspFixRun(v []any, cfg []any, cx []any, ax []any, bstart map[any]any, pend map[any]any, c int64, ins map[any]any, outs map[any]any, fuel int64, nb int64, u0 int64) any {
	b := func() any { if (alLen(pend) == 0) { return -1 }; return xavA64CspNextPend(pend, c, nb) }()
	if (fuel <= 0) {
		return nil
	} else if ((b < 0) && (alLen(pend) > 0)) {
		return xavA64CspFixRun(v, cfg, cx, ax, bstart, pend, 0, ins, outs, alWrap((fuel - 1)), nb, u0)
	} else if (b < 0) {
		u := xavA64CspFirstNull(ins, u0, nb, v, cfg)
		if (u < 0) {
			return []any{
				alApply(vec, xavA64CspMapList(ins, alWrap((nb - 1)), nil, nil)),
				alApply(vec, xavA64CspMapList(outs, alWrap((nb - 1)), nil, nil)),
			}
		} else {
			return xavA64CspFixRun(
				v,
				cfg,
				cx,
				ax,
				bstart,
				alPut(map[any]any{}, u, true),
				u,
				alPut(ins, u, xavA64CspStUnknown()),
				outs,
				fuel,
				nb,
				alWrap((u + 1)),
			)
		}
	} else {
		rest := alDel(pend, b)
		in0 := func() any { if ((b > 0) && (alAt(alAt(cfg, 4), b) == nil)) { return alMapGetOr(ins, b, nil) }; return xavA64CspInState(b, cfg, outs, ax, bstart, v) }()
		if (in0 == nil) {
			return xavA64CspFixRun(v, cfg, cx, ax, bstart, rest, b, ins, outs, fuel, nb, u0)
		} else {
			o1 := xavA64CspRunBlk(
				v,
				alAt(alAt(cfg, 0), b),
				alAt(alAt(cfg, 1), b),
				in0,
				cx,
				ax,
				bstart,
				alAt(alAt(cfg, 0), b),
			)
			o0 := alMapGetOr(outs, b, nil)
			o := func() any { if (o0 == nil) { return o1 }; return xavA64CspStJoin(o0, o1, alAt(ax, 8)) }()
			if ((!(o0 == nil)) && alTruthy(xavA64CspStEqP(o, o0))) {
				return xavA64CspFixRun(v, cfg, cx, ax, bstart, rest, b, alPut(ins, b, in0), outs, fuel, nb, u0)
			} else {
				return xavA64CspFixRun(
					v,
					cfg,
					cx,
					ax,
					bstart,
					xavListFold(
						func(m map[any]any, s any) map[any]any {
							return alNarrow[map[any]any](alPut(m, s, true))
						},
						rest,
						alAt(alAt(cfg, 3), b),
					),
					b,
					alPut(ins, b, in0),
					alPut(outs, b, o),
					fuel,
					nb,
					u0,
				)
			}
		}
	}
}

// First block in [i, nb) of `ins` without an in-state that may still be entered (it begins with a label some operand or
// jump table names), or -1: a block nothing reaches (code a pass left behind an unconditional branch) gets no state
// and is never checked, since it never runs.
// local
func xavA64CspFirstNull(ins map[any]any, i int64, nb int64, v []any, cfg []any) int64 {
	if (i >= nb) {
		return -1
	} else if ((!(alHas(ins, i))) &&
		(alAt(alAt(cfg, 4), i) == nil) &&
		alTruthy(func() any {
			l0 := alAt(v, alAt(alAt(cfg, 0), i))
			return (alEq(alHead(l0), alSym("lbl")) && stringp(xavI1(l0)) && alHas(alAt(cfg, 5), xavI1(l0)))
		}())) {
		return i
	} else {
		return xavA64CspFirstNull(ins, alWrap((i + 1)), nb, v, cfg)
	}
}

// Slot of a register location name ("x3" -> 3, "d5" -> 37), or -1.
// local
func xavA64CspLocSlot(s string) int64 {
	rg := xavA64CspReg(s)
	if (rg == nil) {
		return -1
	} else if alEqual(alHead(rg), "x") {
		if (alTail(rg) < 31) {
			return alTail(rg)
		} else {
			return -1
		}
	} else {
		return alWrap((32 + alTail(rg)))
	}
}

// `(kind . num)` of a register name ("x3" -> (x . 3), "d16" -> (d . 16)), or nil.
// local
func xavA64CspReg(s string) any {
	if (alLen(s) < 2) {
		return nil
	} else {
		k := alSub(s, 0, 1)
		ds := alSub(s, 1, alLen(s))
		if ((alEqual(k, "x") || alEqual(k, "d")) && (alLen(ds) <= 2) && alTruthy(xavA64CspDigitsP(ds, 0))) {
			return alCons(k, alInt(ds))
		} else {
			return nil
		}
	}
}

// True when `s` from `i` holds only decimal digits.
// local
func xavA64CspDigitsP(s string, i int64) bool {
	if (i >= alLen(s)) {
		return true
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xavA64CspDigitsP(s, alWrap((i + 1)))
	} else {
		return nil
	}
}

// Diagnostic for a store outside every prologue region at `i` (frame span `fs`, count `nn`) whose bytes touch the count
// header or the GC footprint, or nil: no store writes the header; a footprint store is an aligned 8-byte X store whose
// every footprint word receives nil, a `val` token or a value of unknown provenance, never a raw AIR value, a frame
// address or a clobbered register.
// local
func xavA64CspBodyStoreErr(st []any, ins []any, i int64, nn int64, fs any, vt any, vr map[any]any) *string {
	op := alHead(ins)
	if ((alHead(fs) < 0) && (alTail(fs) > -8)) {
		return alCat("@", alStr(i), ": store to the count header [x29 - 8] outside the prologue")
	} else if (!((nn > 0) && (alHead(fs) < -8) && (alTail(fs) > alWrap((-8 * alWrap((nn + 1))))))) {
		return nil
	} else if (!(alTruthy(xavA64CspXstoreP(op)) && ((alWrap((0 - alHead(fs))) & 7) == 0))) {
		return alCat("@", alStr(i), ": ", alStr(op), " writes a raw, partial or misaligned word into the GC slot footprint")
	} else {
		bad := xavListFold(
			func(acc any, w any) any {
				if ((!(acc == nil)) || (!(alTruthy(xavA64CspInFpP(alHead(w), nn))))) {
					return acc
				} else {
					return xavA64CspGcWordBad(alTail(w), vt, vr)
				}
			},
			nil,
			xavA64CspXstoreWords(st, ins, alHead(fs)),
		)
		if (bad == nil) {
			return nil
		} else {
			return alCat("@", alStr(i), ": ", alStr(op), " stores ", bad, " into a GC slot")
		}
	}
}

// `(off . token)` words an aligned X store `ins` of span start `lo` writes.
// local
func xavA64CspXstoreWords(st []any, ins []any, lo int64) []any {
	if alEq(alHead(ins), alSym("stp-off")) {
		return []any{
			alCons(lo, xavA64CspGtok(st, xavI1(ins), nil)),
			alCons(alWrap((lo + 8)), xavA64CspGtok(st, xavI2(ins), nil)),
		}
	} else {
		return []any{alCons(lo, xavA64CspGtok(st, xavI1(ins), nil))}
	}
}

// Description of a token no GC slot may hold, or nil. A GC slot word is nil or a fixnum constant (low 3 bits clear),
// the token of a `val` value (strong or weak, by its identity class, xav-a64-csp-val-roots), or a `b1` value (0, or 1,
// whose tag-1 word points into page 0, outside every heap, so the collector skips it); any other token (a raw `i64`,
// `ptr`, `f64` or vector value, a frame address, a fresh or unknown word, an entry or clobbered register, a raw
// constant) is rejected. An AIR-free dump (`vt` nil) has no value tokens: only constants, frame addresses and
// clobbered registers are judged.
// local
func xavA64CspGcWordBad(x any, vt any, vr map[any]any) *string {
	ty := func() any { if (pairp(xavA64CspTnames(x)) && mapp(vt)) { return alMapGetOr(vt, alHead(xavA64CspTnames(x)), "?") }; return "" }()
	if alTruthy(xavA64CspFrameTokP(x)) {
		return "a frame address"
	} else if alEq(x, alSym("clob")) {
		return "a clobbered register"
	} else if (alEq(x, alSym("gcok")) ||
		alEq(x, alSym("fxk")) ||
		alEq(x, alSym("tag0")) ||
		alEq(x, alSym("eroot"))) {
		return nil
	} else if (pairp(x) && alEq(alHead(x), alSym("f0"))) {
		return nil
	} else if (pairp(x) && alEq(alHead(x), alSym("e")) && (alTail(x) >= 19) && (alTail(x) <= 22)) {
		return nil
	} else if (pairp(x) && alEq(alHead(x), alSym("csel"))) {
		return alOr(
			xavA64CspGcWordBad(nth(1, x), vt, vr),
			func() any {
				return xavA64CspGcWordBad(nth(2, x), vt, vr)
			},
		)
	} else if (pairp(x) && alEq(alHead(x), alSym("k"))) {
		if ((alTail(x) == 7) || (alTail(x) == 15) || ((alTail(x) & 7) == 0)) {
			return nil
		} else {
			return alCat("the raw constant ", alStr(alTail(x)))
		}
	} else if (!mapp(vt)) {
		return nil
	} else if pairp(xavA64CspTnames(x)) {
		if alTruthy(xavListFold(
			func(acc bool, nm any) bool {
				return (alTruthy(acc) ||
					alTruthy(member(alMapGetOr(vt, nm, "?"), []any{"val", "b1"})) ||
					alHas(vr, nm))
			},
			nil,
			xavA64CspTnames(x),
		)) {
			return nil
		} else {
			return alCat("the raw ", ty, " value ", alHead(xavA64CspTnames(x)))
		}
	} else {
		return alCat("a word of unproven type ", alStr(x))
	}
}

// True when a register of `regs` or a frame word of `st` admitted by `ok-w` holds a token naming `name`.
// local
func xavA64CspHeldP(st []any, name string, regs []any, okW func(int64) bool) bool {
	return (alTruthy(xavListFold(
			func(acc bool, r any) bool {
				return (alTruthy(acc) || alTruthy(xavA64CspTokHasP(alAt(st, r), name)))
			},
			nil,
			regs,
		)) ||
		alTruthy(alMapFold(func(acc bool, k int64, t1 any) bool {
			return (alTruthy(acc) || (alTruthy(xavA64CspTokHasP(t1, name)) && alTruthy(okW(k))))
		}, nil, alAt(st, 64))))
}

// Register slot lists of xav-a64-csp-held-p: every slot, the root registers, the raw callee-saved ones.
// local
func xavA64CspAllSlots(r int64, acc []any) []any {
	if (r < 0) {
		return acc
	} else {
		return xavA64CspAllSlots(
			alWrap((r - 1)),
			func() any { if (r == 31) { return acc }; return alCons(r, acc) }(),
		)
	}
}

// A-CSP-2/3: diagnostic for the values `L(c)` (`(name . type)`) at a safepoint call `j` (pre-state `st`), or nil: no
// `ptr` or vector is live across it (P1); every `val` of `L(c)` that some location holds by name is held in a root
// register `x19..x22` or a counted GC slot (never only in a raw callee-saved register, a raw slot or a caller-saved
// register). The call's token semantics then make every other copy, and every GC-relevant word of unknown name outside
// the roots (`gcok`), stale, so no later instruction may read them (xav-a64-csp-stale).
// local
func xavA64CspR1Err(st []any, j int64, lc []any, nn int64, pl map[any]any, gcs map[any]any, fp map[any]any) *string {
	return alOr(
		xavListFold(
			func(acc any, nt any) any {
				sl := alMapGetOr(pl, alHead(nt), -1)
				if (!(acc == nil)) {
					return acc
				} else if alTruthy(member(alTail(nt), []any{"ptr", "vec"})) {
					return alCat("@", alStr(j), ": ", alTail(nt), " value ", alHead(nt), " is live across a cold safepoint")
				} else if (alEqual(alTail(nt), "val") &&
					(alTruthy(xavA64CspHeldP(
							st,
							alHead(nt),
							xavA64CspAllSlots(63, nil),
							func(k int64) bool {
								return true
							},
						)) ||
						(alHas(fp, alHead(nt)) &&
							(sl >= 19) &&
							(sl <= 22) &&
							(!(alTruthy(xavA64CspGcSafeP(alAt(st, sl), gcs)))))) &&
					(!(alTruthy(xavA64CspHeldP(
						st,
						alHead(nt),
						[]any{19, 20, 21, 22},
						func(k int64) bool {
							return xavA64CspInFpP(k, nn)
						},
					))))) {
					return alCat("@", alStr(j), ": val ", alHead(nt), " live across a cold safepoint is in no root register or GC slot")
				} else {
					return nil
				}
			},
			nil,
			lc,
		),
		func() any {
			return nil
		},
	)
}

// A-CSP-5: diagnostic for a value of `names` whose token no register or frame word holds at `j`, or nil.
// local
func xavA64CspAvailErr(st []any, j int64, names []any) *string {
	return xavListFold(
		func(acc any, nm any) any {
			if (!(acc == nil)) {
				return acc
			} else if alTruthy(xavA64CspHeldP(
				st,
				nm,
				xavA64CspAllSlots(63, nil),
				func(k int64) bool {
					return true
				},
			)) {
				return nil
			} else {
				return alCat("@", alStr(j), ": AIR value ", nm, " used after a cold safepoint is no longer held anywhere (missing or wrong", " reload)")
			}
		},
		nil,
		names,
	)
}

// Address-index mask of a frame store `ins` (the stored registers themselves may hold anything: a store of a clobbered
// register into the frame is caught where its word is used, the GC footprint rejecting it outright).
// local
func xavA64CspStoreSrcMask(ins []any) int64 {
	d := xavA64DynIndex(ins)
	if (alTruthy(fixnump(d)) && (d >= 0) && (d < 31)) {
		return xavBit(d)
	} else {
		return 0
	}
}

// Diagnostic for a read of a clobbered or stale register by `ins` at `j` (pre-state `st`), or nil: a value source of a
// computation, compare, branch or call, an address base, or the stored register of any store outside the x29 frame
// (only a frame store's token travels into a word the checks follow). A push through `sp` of a clobbered scratch
// register (the Typed Alien-S `l.cas` lowering) is exempt only in an AIR-free dump (`air-p` nil).
// local
func xavA64CspClobReadErr(st []any, ins []any, j int64, airP bool, v []any) *string {
	ss := xavA64CspStoreSpan(ins)
	frameP := (pairp(ss) &&
		pairp(xavA64CspGtok(st, alHead(ss), true)) &&
		alEq(alHead(xavA64CspGtok(st, alHead(ss), true)), alSym("f")))
	gm0 := (xavA64CspGprReads(ins) | func() any { if alEq(alHead(ins), alSym("ret")) { return (xavBit(30) | alWrap(alShl(127, 19))) }; return 0 }())
	gm := func() any {
		if alTruthy(frameP) {
			return (xavA64CspStoreSrcMask(ins) | func() any { if (alHead(ss) < 31) { return xavBit(alHead(ss)) }; return 0 }())
		} else if ((!alTruthy(airP)) && alTruthy(xavA64CspSpPushP(ins))) {
			return 0
		} else if alTruthy(xavA64CspFarX16SaveP(v, j)) {
			return 0
		} else if alTruthy(xavA64CspArenaUwPushP(v, j)) {
			return 0
		} else {
			return gm0
		}
	}()
	fm := func() any { if alTruthy(frameP) { return 0 }; return xavA64CspFpReads(ins) }()
	g := xavA64CspFirstClob(st, gm, 0, 31, 0)
	f := xavA64CspFirstClob(st, fm, 0, 32, 32)
	if (g >= 0) {
		return alCat("@", alStr(j), ": x", alStr(g), " read after a call clobbered it (live across the call or a label)")
	} else if (f >= 0) {
		return alCat("@", alStr(j), ": d", alStr(f), " read after a call clobbered it")
	} else if (xavA64CspFirstStale(st, gm, 0, 31, 0) >= 0) {
		return alCat("@", alStr(j), ": x", alStr(xavA64CspFirstStale(st, gm, 0, 31, 0)), " read after a safepoint left it stale (a GC word outside the roots)")
	} else if (xavA64CspFirstStale(st, fm, 0, 32, 32) >= 0) {
		return alCat("@", alStr(j), ": d", alStr(xavA64CspFirstStale(st, fm, 0, 32, 32)), " read after a safepoint left it stale (a GC word outside the roots)")
	} else {
		return nil
	}
}

// True when `v[j]` is one of the 5 `stp-pre` saves of the exact 13-instruction `h.catch-ret` `rt_arena_unwind_to`
// save/restore bracket (xav-a64-arena-uw-bracket-p): `stp-pre`/`ldp-post` preserves any clobbered tokens verbatim.
// local
func xavA64CspArenaUwPushP(v []any, j int64) bool {
	n := alLen(v)
	return ((j >= 0) &&
		(j < n) &&
		alEq(alHead(alAt(v, j)), alSym("stp-pre")) &&
		(alTruthy(xavA64ArenaUwBracketP(v, j, n)) ||
			((j >= 1) && alTruthy(xavA64ArenaUwBracketP(v, alWrap((j - 1)), n))) ||
			((j >= 2) && alTruthy(xavA64ArenaUwBracketP(v, alWrap((j - 2)), n))) ||
			((j >= 3) && alTruthy(xavA64ArenaUwBracketP(v, alWrap((j - 3)), n))) ||
			((j >= 4) && alTruthy(xavA64ArenaUwBracketP(v, alWrap((j - 4)), n)))))
}

// True for an X store or pair store through `sp` (a register push below the frame, as the Typed Alien-S `l.cas`
// lowering saves its scratch registers): the pushed registers' values travel into the stack, not into a computation.
// local
func xavA64CspSpPushP(ins []any) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("stp-pre"), alSym("stp-off"):
		return alEqual(xavI3(ins), 31)
	case alSym("str-x"), alSym("stur-x"), alSym("str-pre"):
		return alEqual(xavI2(ins), 31)
	default:
		return nil
	}
}

// First register `r < lim` of mask `m` whose slot `base + r` is stale (a GC word a safepoint left outside the roots),
// or -1.
// local
func xavA64CspFirstStale(st []any, m int64, r int64, lim int64, base int64) int64 {
	if ((r >= lim) || (m == 0)) {
		return -1
	} else if ((!((m & xavBit(r)) == 0)) && alEq(alAt(st, alWrap((base + r))), alSym("stale"))) {
		return r
	} else {
		return xavA64CspFirstStale(st, m, alWrap((r + 1)), lim, base)
	}
}

// First register `r < lim` of mask `m` whose slot `base + r` is clobbered, or -1.
// local
func xavA64CspFirstClob(st []any, m int64, r int64, lim int64, base int64) int64 {
	if ((r >= lim) || (m == 0)) {
		return -1
	} else if ((!((m & xavBit(r)) == 0)) && alEq(alAt(st, alWrap((base + r))), alSym("clob"))) {
		return r
	} else {
		return xavA64CspFirstClob(st, m, alWrap((r + 1)), lim, base)
	}
}

// Diagnostic for instruction `ins` at `j` in pre-state `st`, or nil (`k` = `(vec nn pro-map v vt watch gc-names)`, `vt`
// nil for an AIR-free dump): clobbered reads, stores through an unknown x29-derived address, prologue and body
// footprint stores, loads of a frame word below x29 that no path to the load wrote (GC or raw slot), and the root and
// availability watches of the safepoint calls.
// local
func xavA64CspInsErr(st []any, ins []any, j int64, k []any) *string {
	nn := alAt(k, 0)
	ss := xavA64CspStoreSpan(ins)
	bt := func() any { if pairp(ss) { return xavA64CspGtok(st, alHead(ss), true) }; return nil }()
	fs := func() any { if (pairp(bt) && alEq(alHead(bt), alSym("f"))) { return alCons(alWrap((alTail(bt) + alHead(alTail(ss)))), alWrap((alTail(bt) + alTail(alTail(ss))))) }; return nil }()
	ls := func() any { if pairp(ss) { return nil }; return xavA64CspLoadSpan(ins) }()
	lt := func() any { if pairp(ls) { return xavA64CspGtok(st, alHead(ls), true) }; return nil }()
	lw := func() any { if (pairp(lt) && alEq(alHead(lt), alSym("f"))) { return alWrap((alTail(lt) + alHead(alTail(ls)))) }; return nil }()
	pro := alAt(alAt(k, 1), j)
	return alOr(
		xavA64CspClobReadErr(st, ins, j, (!(alAt(k, 3) == nil)), alAt(k, 2)),
		func() any {
			return alOr(
				xavA64CspDynAddrErr(st, ins, j),
				func() any {
					return alOr(
						xavA64CspPpErr(st, ins, j, nn),
						func() any {
							return alOr(
								func() any {
									if (alEq(bt, alSym("fpu")) && (!(alTruthy(xavA64CspFarX16SaveP(alAt(k, 2), j))))) {
										return alCat("@", alStr(j), ": store through an x29-derived register of unknown offset")
									} else if (alEq(lt, alSym("fpu")) && (!(alTruthy(xavA64CspFarX16ReloadP(alAt(k, 2), j))))) {
										return alCat("@", alStr(j), ": load through an x29-derived register of unknown offset")
									} else if alEq(lt, alSym("tcu")) {
										return alCat("@", alStr(j), ": load through a thread-context register of unknown offset")
									} else if (pairp(fs) && (pro >= 0)) {
										return xavA64CspProStoreErr(alAt(k, 2), pro, j, nn, fs)
									} else if pairp(fs) {
										return xavA64CspBodyStoreErr(st, ins, j, nn, fs, alAt(k, 3), alAt(k, 5))
									} else if (alTruthy(fixnump(lw)) &&
										(lw < 0) &&
										alEq(alMapGetOr(alAt(st, 64), lw, alAt(st, 65)), alSym("undef"))) {
										return alCat("@", alStr(j), ": load of ", func() any { if alTruthy(xavA64CspInFpP(lw, nn)) { return "a GC" }; return "a raw" }(), " frame slot [x29 - ", alStr(alWrap((0 - lw))), "] that no store on some path to it writes")
									} else {
										return nil
									}
								}(),
								func() any {
									return xavListFold(
										func(acc any, w any) any {
											if (!(acc == nil)) {
												return acc
											} else if alEq(alHead(w), alSym("r1")) {
												return xavA64CspR1Err(st, j, alTail(w), nn, alAt(k, 6), alAt(k, 5), alAt(k, 7))
											} else {
												return xavA64CspAvailErr(st, j, alTail(w))
											}
										},
										nil,
										alMapGetOr(alAt(k, 4), j, nil),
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

// Check pass over blocks [b, nb) from their fixpoint in-states: the first diagnostic, or nil; records the x29 frame
// span of every store and load on `spans` (`j -> (lo . hi)` / `j -> (lo . w)`).
// local
func xavA64CspCheckBlks(v []any, cfg []any, insV []any, cx []any, ax []any, bstart map[any]any, k []any, b int64, nb int64) *string {
	if (b >= nb) {
		return nil
	} else {
		st := alAt(insV, b)
		if (st == nil) {
			return xavA64CspCheckBlks(v, cfg, insV, cx, ax, bstart, k, alWrap((b + 1)), nb)
		} else {
			e := xavA64CspCheckRun(
				v,
				alAt(alAt(cfg, 0), b),
				alAt(alAt(cfg, 1), b),
				st,
				cx,
				ax,
				bstart,
				k,
				alAt(alAt(cfg, 0), b),
			)
			if (!(e == nil)) {
				return e
			} else {
				return xavA64CspCheckBlks(v, cfg, insV, cx, ax, bstart, k, alWrap((b + 1)), nb)
			}
		}
	}
}

// xav-a64-csp-check-blks over one block's instructions v[j, e) (block start `s`): each instruction's pre-state checks,
// then the post-instruction availability watches of xav-a64-csp-watches on its post-state.
// local
func xavA64CspCheckRun(v []any, j int64, e int64, st []any, cx []any, ax []any, bstart map[any]any, k []any, s int64) *string {
	if (j >= e) {
		return nil
	} else {
		bid := func() any { if (j > s) { return alMapGetOr(bstart, j, -1) }; return -1 }()
		st1 := func() any { if (bid >= 0) { return xavA64CspMidRen(st, v, j, bid, ax) }; return st }()
		err := xavA64CspInsErr(st1, alAt(v, j), j, k)
		st2 := func() any { if (err == nil) { return xavA64CspStep(st1, alAt(v, j), j, cx) }; return st1 }()
		pw := func() any { if (err == nil) { return alMapGetOr(alAt(k, 4), alWrap((-2 - j)), nil) }; return nil }()
		err2 := func() any {
			if (pw == nil) {
				return nil
			} else {
				return xavListFold(
					func(acc any, w any) any {
						if (acc == nil) {
							return xavA64CspAvailErr(st2, j, alTail(w))
						} else {
							return acc
						}
					},
					nil,
					pw,
				)
			}
		}()
		if (!(err == nil)) {
			return err
		} else if (!(err2 == nil)) {
			return err2
		} else {
			return xavA64CspCheckRun(v, alWrap((j + 1)), e, st2, cx, ax, bstart, k, s)
		}
	}
}

// Straight-line x29 span vectors of `v`: `(vec stores loads)` with `stores[j] = (lo . hi)` and `loads[j] = (lo . w)`
// for frame accesses through x29 or an adjacent x29-derived address register (xav-a64-csp-xb-step, reset at labels).
// local
func xavA64CspSpans(v []any, j int64, n int64, xb any, kb any, sa []any, la []any) []any {
	if (j >= n) {
		return []any{alApply(vec, reverse(sa)), alApply(vec, reverse(la))}
	} else {
		ins := alAt(v, j)
		fs := xavA64CspFspan(ins, xb)
		ls := xavA64CspLoadSpan(ins)
		lb := func() any { if pairp(ls) { return xavA64CspFb(alHead(ls), xb) }; return nil }()
		lsp := func() any { if alTruthy(fixnump(lb)) { return alCons(alWrap((lb + alHead(alTail(ls)))), alTail(alTail(ls))) }; return nil }()
		lblP := alEq(alHead(ins), alSym("lbl"))
		return xavA64CspSpans(
			v,
			alWrap((j + 1)),
			n,
			func() any { if alTruthy(lblP) { return nil }; return xavA64CspXbStep(ins, xb, kb) }(),
			func() any { if alTruthy(lblP) { return nil }; return xavA64CspKbStep(ins, kb) }(),
			alCons(func() any { if pairp(fs) { return fs }; return nil }(), sa),
			alCons(lsp, la),
		)
	}
}

// True for a multi-value receiver label or branch (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks across.
// local
func xavA64CspMvCutP(ins []any) bool {
	l := func() any { if alEq(alHead(ins), alSym("lbl")) { return xavI1(ins) }; return xavA64CspBrTgt(ins) }()
	return (stringp(l) &&
		(alTruthy(xavStrStartsWithP(l, ".Lmvsng_")) ||
			alTruthy(xavStrStartsWithP(l, ".Lmvdon_")) ||
			alTruthy(xavStrStartsWithP(l, ".Lmv8n_"))))
}

// True for an instruction that ends a site scan: a cut other than a multi-value receiver label or branch, or an
// epilogue callee-saved restore `(ldp-off 20 19 29 -3)`.
// local
func xavA64CspSiteCutP(ins []any) bool {
	return ((alTruthy(xavA64CspCutP(ins)) && (!alTruthy(xavA64CspMvCutP(ins)))) ||
		alEqual(ins, []any{alSym("ldp-off"), 20, 19, 29, -3}))
}

// True for a caller-saved register a cold-safepoint plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
// local
func xavA64CspCsRegP(rg any) bool {
	return (pairp(rg) &&
		alTruthy(fixnump(alTail(rg))) &&
		(alTail(rg) >= 0) &&
		alTruthy(func() any { if alEqual(alHead(rg), "x") { return (alTail(rg) <= 15) }; return ((alTail(rg) <= 31) && ((alTail(rg) <= 7) || (alTail(rg) >= 16))) }()))
}

// `(rg off)` entries of the 8-byte caller-saved register frame access at `j` (`ld-p`: loads, else stores), from the
// span vectors `sp`.
// local
func xavA64CspAccEnts(v []any, sp []any, j int64, ldP bool) []any {
	ins := alAt(v, j)
	op := alHead(ins)
	s := func() any { if alTruthy(ldP) { return alAt(alAt(sp, 1), j) }; return alAt(alAt(sp, 0), j) }()
	lo := func() any { if pairp(s) { return alHead(s) }; return 0 }()
	raw := func() any {
		if (!pairp(s)) {
			return nil
		} else if alTruthy(member(
			op,
			func() any { if alTruthy(ldP) { return []any{alSym("ldur-x"), alSym("ldr-x")} }; return []any{alSym("stur-x"), alSym("str-x")} }(),
		)) {
			return []any{[]any{alCons("x", xavI1(ins)), lo}}
		} else if alTruthy(member(
			op,
			func() any { if alTruthy(ldP) { return []any{alSym("ldur-d"), alSym("ldr-d")} }; return []any{alSym("stur-d"), alSym("str-d")} }(),
		)) {
			return []any{[]any{alCons("d", xavI1(ins)), lo}}
		} else if alEq(op, func() any { if alTruthy(ldP) { return alSym("ldp-off") }; return alSym("stp-off") }()) {
			return []any{[]any{alCons("x", xavI1(ins)), lo}, []any{alCons("x", xavI2(ins)), alWrap((lo + 8))}}
		} else if alEq(op, func() any { if alTruthy(ldP) { return alSym("ldp-d-off") }; return alSym("stp-d-off") }()) {
			return []any{[]any{alCons("d", xavI1(ins)), lo}, []any{alCons("d", xavI2(ins)), alWrap((lo + 8))}}
		} else {
			return nil
		}
	}()
	return xavListFold(
		func(acc []any, e any) []any {
			if alTruthy(xavA64CspCsRegP(nth(0, e))) {
				return alCons(e, acc)
			} else {
				return acc
			}
		},
		nil,
		raw,
	)
}

// First index of the run containing `k` (just after the previous site cut).
// local
func xavA64CspRunStart(v []any, k int64) int64 {
	if ((k < 0) || alTruthy(xavA64CspSiteCutP(alAt(v, k)))) {
		return alWrap((k + 1))
	} else {
		return xavA64CspRunStart(v, alWrap((k - 1)))
	}
}

// True when the span `s` (`(lo . hi)` or `(lo . w)` when `w-p`) overlaps the word `[off, off + 8)`.
// local
func xavA64CspSpanHitsP(s any, off int64, wP bool) bool {
	return (pairp(s) &&
		(alHead(s) < alWrap((off + 8))) &&
		(func() any { if alTruthy(wP) { return alWrap((alHead(s) + alTail(s))) }; return alTail(s) }() > off))
}

// Index of the last store to the word `off` in v[s, j], or -1 (scanning back from `j`).
// local
func xavA64CspLastStore(sp []any, j int64, s int64, off int64) int64 {
	if (j < s) {
		return -1
	} else if alTruthy(xavA64CspSpanHitsP(alAt(alAt(sp, 0), j), off, nil)) {
		return j
	} else {
		return xavA64CspLastStore(sp, alWrap((j - 1)), s, off)
	}
}

// True when no load in v(i, k) reads the word `off`.
// local
func xavA64CspNoLoadP(sp []any, i int64, k int64, off int64) bool {
	if (i >= k) {
		return true
	} else if alTruthy(xavA64CspSpanHitsP(alAt(alAt(sp, 1), i), off, true)) {
		return nil
	} else {
		return xavA64CspNoLoadP(sp, alWrap((i + 1)), k, off)
	}
}

// Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
// local
func xavA64CspFirstTouch(v []any, sp []any, j int64, n int64, off int64, anyP bool) int64 {
	if ((j >= n) || alTruthy(xavA64CspSiteCutP(alAt(v, j)))) {
		return -1
	} else if ((alTruthy(anyP) && alTruthy(xavA64CspSpanHitsP(alAt(alAt(sp, 1), j), off, true))) ||
		alTruthy(xavA64CspSpanHitsP(alAt(alAt(sp, 0), j), off, nil))) {
		return j
	} else {
		return xavA64CspFirstTouch(v, sp, alWrap((j + 1)), n, off, anyP)
	}
}

// Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
// local
func xavA64CspWordSrc(v []any, sp []any, j int64, off int64) int64 {
	ins := alAt(v, j)
	s := alAt(alAt(sp, 0), j)
	if (!pairp(s)) {
		return -1
	} else if (alTruthy(member(alHead(ins), []any{alSym("stur-x"), alSym("str-x")})) && (alHead(s) == off)) {
		return xavI1(ins)
	} else if (alEq(alHead(ins), alSym("stp-off")) && (alHead(s) == off)) {
		return xavI1(ins)
	} else if (alEq(alHead(ins), alSym("stp-off")) && (alWrap((alHead(s) + 8)) == off)) {
		return xavI2(ins)
	} else {
		return -1
	}
}

// True when GPR `r` holds nil at the scrub store after `lo`: scanning back from `j`, a `(movz r 7 0)` comes before any
// instruction other than a store or a frame address computation that names `r`.
// local
func xavA64CspNilSrcP(v []any, j int64, lo int64, r int64) bool {
	if (j <= lo) {
		return nil
	} else if alEqual(alAt(v, j), []any{alSym("movz"), r, 7, 0}) {
		return true
	} else if pairp(xavA64CspStoreSpan(alAt(v, j))) {
		return xavA64CspNilSrcP(v, alWrap((j - 1)), lo, r)
	} else if (!((xavA64GprWriteMask(alAt(v, j)) & xavBit(r)) == 0)) {
		return nil
	} else {
		return xavA64CspNilSrcP(v, alWrap((j - 1)), lo, r)
	}
}

// Reload index of save entry `e` = `(rg off)` of the `bl` at `k` (run start `s`), or -1 when it is no save/reload pair:
// the word's last store before the call is the save of `rg` and no load reads it before the call, and the first access
// after the call is the reload of `rg`.
// local
func xavA64CspSaveReload(v []any, sp []any, k int64, s int64, e []any) int64 {
	off := nth(1, e)
	si := xavA64CspLastStore(sp, alWrap((k - 1)), s, off)
	ri := func() any {
		if ((si >= 0) &&
			(!(member(e, xavA64CspAccEnts(v, sp, si, nil)) == nil)) &&
			alTruthy(xavA64CspNoLoadP(sp, alWrap((si + 1)), k, off))) {
			return xavA64CspFirstTouch(v, sp, alWrap((k + 1)), alLen(v), off, true)
		} else {
			return -1
		}
	}()
	if ((ri >= 0) && (!(member(e, xavA64CspAccEnts(v, sp, ri, true)) == nil))) {
		return ri
	} else {
		return -1
	}
}

// True when the GC slot `off` reloaded at `ri` is next stored with the nil scrub from `x16` / `x17` (set to nil after the
// call at `k`).
// local
func xavA64CspScrubbedP(v []any, sp []any, ri int64, off int64, k int64) bool {
	sc := xavA64CspFirstTouch(v, sp, alWrap((ri + 1)), alLen(v), off, nil)
	return ((sc >= 0) &&
		alTruthy(func() any {
			r := xavA64CspWordSrc(v, sp, sc, off)
			return alAnd(
				((r == 16) || (r == 17)),
				func() any {
					return xavA64CspNilSrcP(v, alWrap((sc - 1)), k, r)
				},
			)
		}()))
}

// Class of a plan entry: `fp` for a D register, `val` for a GC slot, `raw` otherwise.
// local
func xavA64CspClass(rg any, off int64, nn int64) string {
	if alEqual(alHead(rg), "d") {
		return "fp"
	} else if alTruthy(xavA64CspInFpP(off, nn)) {
		return "val"
	} else {
		return "raw"
	}
}

// `(plan . unscrubbed)` of the `bl` at `k`: the save/reload pairs of caller-saved registers in its run (GC slots
// only when scrubbed with nil after the reload) as `(rg class off)`, and the GC slot pairs left unscrubbed.
func xavA64CspRecognize(v []any, sp []any, k int64, nn int64) any {
	s := xavA64CspRunStart(v, alWrap((k - 1)))
	ss := xavListFold(
		func(acc []any, j any) []any {
			return append(xavA64CspAccEnts(v, sp, j, nil), acc)
		},
		nil,
		xavA64CspRange(s, k, nil),
	)
	return xavListFold(
		func(acc any, e any) any {
			cls := xavA64CspClass(nth(0, e), nth(1, e), nn)
			ent := []any{nth(0, e), cls, nth(1, e)}
			ri := func() any { if alTruthy(member(ent, alHead(acc))) { return -1 }; return xavA64CspSaveReload(v, sp, k, s, e) }()
			if (ri < 0) {
				return acc
			} else if ((!(alEqual(cls, "val"))) || alTruthy(xavA64CspScrubbedP(v, sp, ri, nth(1, e), k))) {
				return alCons(alCons(ent, alHead(acc)), alTail(acc))
			} else {
				return alCons(alHead(acc), alCons(ent, alTail(acc)))
			}
		},
		alCons(nil, nil),
		ss,
	)
}

// Indices [s, e) as a list.
// local
func xavA64CspRange(s int64, e int64, acc []any) []any {
	if (s >= e) {
		return reverse(acc)
	} else {
		return xavA64CspRange(alWrap((s + 1)), e, alCons(s, acc))
	}
}

// True when the entry lists `a` and `b` hold the same members.
// local
func xavA64CspSetEqP(a []any, b []any) bool {
	return ((xavListLen(a) == xavListLen(b)) &&
		alTruthy(xavListFold(
			func(ok bool, x any) bool {
				return (alTruthy(ok) && (!(member(x, b) == nil)))
			},
			true,
			a,
		)))
}

// True when `ins` writes plan register `rg`.
// local
func xavA64CspWritesP(ins []any, rg any) bool {
	if alEqual(alHead(rg), "x") {
		return (!((xavA64GprWriteMask(ins) & xavBit(alTail(rg))) == 0))
	} else {
		return (alTruthy(member(alHead(ins), []any{alSym("bl"), alSym("blr")})) ||
			(!((xavA64FpDestMask(ins) & xavBit(alTail(rg))) == 0)))
	}
}

// A-CSP-5: between the call at `k` and the reload at `ri`, a saved register (an ABI result register `x0..x7` / `d0..d7`
// included: a result is captured by reading it, never by writing the saved register) is never written, except by the
// far-offset address `sub Xr, x29, #k` of its own `ldr Xr, [Xr]` reload.
// local
func xavA64CspReloadErr(v []any, j int64, ri int64, rg any) *string {
	if (j >= ri) {
		return nil
	} else if (alEqual(alHead(rg), "x") &&
		alEqual(xavI2(alAt(v, ri)), alTail(rg)) &&
		alTruthy(xavA64CspAddrChainP(v, j, ri, alTail(rg)))) {
		return nil
	} else if (alEqual(alHead(rg), "x") &&
		(alTail(rg) >= 1) &&
		(alTail(rg) <= 7) &&
		alEqual(alAt(v, j), []any{alSym("csel"), alTail(rg), alTail(rg), 16, "gt"}) &&
		(j > 0) &&
		alEq(alHead(alAt(v, alWrap((j - 1)))), alSym("ccmp-i"))) {
		return xavA64CspReloadErr(v, alWrap((j + 1)), ri, rg)
	} else if alTruthy(xavA64CspWritesP(alAt(v, j), rg)) {
		return alCat("@", alStr(j), ": saved ", alHead(rg), alStr(alTail(rg)), " written between the call and its reload")
	} else {
		return xavA64CspReloadErr(v, alWrap((j + 1)), ri, rg)
	}
}

// True when v[j, ri) is the far-offset address chain of register `r` for its reload at `ri`: immediate adds and
// subtracts into `r`, the first from x29, the others from `r`.
// local
func xavA64CspAddrChainP(v []any, j int64, ri int64, r int64) bool {
	if (j >= ri) {
		return true
	} else if alTruthy(func() any {
		ins := alAt(v, j)
		return alAnd(
			member(alHead(ins), []any{alSym("sub-i"), alSym("sub-i12"), alSym("add-i"), alSym("add-i12")}),
			func() any {
				return (alEqual(xavI1(ins), r) && (alEqual(xavI2(ins), 29) || alEqual(xavI2(ins), r)))
			},
		)
	}()) {
		return xavA64CspAddrChainP(v, alWrap((j + 1)), ri, r)
	} else {
		return nil
	}
}

// All per-entry site rules for the plan `ents` of the `bl` at `k` (`nn` the counted slot count): the save area matches
// the class and no saved register is overwritten before its reload.
// local
func xavA64CspSiteEntsErr(v []any, sp []any, k int64, ents []any, nn int64) *string {
	if (ents == nil) {
		return nil
	} else {
		e := alHead(ents)
		off := nth(2, e)
		valP := alEqual(nth(1, e), "val")
		s := xavA64CspRunStart(v, alWrap((k - 1)))
		ri := xavA64CspSaveReload(v, sp, k, s, []any{nth(0, e), off})
		areaOk := func() any { if alTruthy(valP) { return xavA64CspInFpP(off, nn) }; return (alWrap((off + 8)) <= alWrap((-8 * alWrap((nn + 1))))) }()
		re := func() any { if (alTruthy(areaOk) && (ri >= 0)) { return xavA64CspReloadErr(v, alWrap((k + 1)), ri, nth(0, e)) }; return nil }()
		if (!alTruthy(areaOk)) {
			return alCat("plan entry ", alStr(e), " save slot does not match its class")
		} else if (ri < 0) {
			return alCat("plan entry ", alStr(e), " is not saved and reloaded around its call")
		} else if (!(re == nil)) {
			return re
		} else {
			return xavA64CspSiteEntsErr(v, sp, k, alTail(ents), nn)
		}
	}
}

// Normalized `(rg class off)` of a parsed plan entry, or nil when its register name is invalid.
// local
func xavA64CspNormEnt(e []any) any {
	rg := xavA64CspReg(nth(0, e))
	if (rg == nil) {
		return nil
	} else {
		return []any{rg, xavA64CspAtom(nth(1, e)), nth(2, e)}
	}
}

// Map `idx -> normalized plan` of the claimed sites, or a diagnostic (duplicate index, bad register name).
// local
func xavA64CspSitesMap(sites any, m map[any]any) any {
	if (sites == nil) {
		return m
	} else {
		s := alHead(sites)
		pl := xavListFold(
			func(acc any, e any) any {
				if (stringp(acc) || (xavA64CspNormEnt(e) == nil)) {
					return "bad"
				} else {
					return alCons(xavA64CspNormEnt(e), acc)
				}
			},
			nil,
			alTail(nth(2, s)),
		)
		if alHas(m, nth(1, s)) {
			return alCat("duplicate site record at ", alStr(nth(1, s)))
		} else if stringp(pl) {
			return alCat("site ", alStr(nth(1, s)), " names an invalid plan register")
		} else {
			return xavA64CspSitesMap(
				alTail(sites),
				alPut(m, nth(1, s), func() any { if (pl == nil) { return alSym("empty") }; return pl }()),
			)
		}
	}
}

// True for a call origin whose cold path may carry a cold-safepoint save plan: an allocation slow path `(rt alloc)` or
// an unbound origin (a hot backend call such as a write-barrier `rt_rem_slot` keeps its spilled values in GC slots,
// which are roots, and needs no scrub).
// local
func xavA64CspColdCapableP(o any) bool {
	h := xavA64CspHead(o)
	return (alEqual(h, "none") ||
		(alEqual(h, "rt") && pairp(alTail(o)) && alEqual(xavA64CspAtom(nth(1, o)), "alloc")))
}

// local
func xavA64CspSitesLoop(v []any, sp []any, i int64, n int64, nn int64, sm map[any]any, k int64, cm map[any]any, skip map[any]any) *string {
	if (i >= n) {
		if (k == alLen(sm)) {
			return nil
		} else {
			return "site record names an instruction that is no bl"
		}
	} else if ((!(alEq(alHead(alAt(v, i)), alSym("bl")))) || (alHas(skip, i) && (!(alHas(sm, i))))) {
		return xavA64CspSitesLoop(v, sp, alWrap((i + 1)), n, nn, sm, k, cm, skip)
	} else {
		rr := xavA64CspRecognize(v, sp, i, nn)
		rec := alHead(rr)
		cl0 := alMapGetOr(sm, i, nil)
		cl := func() any { if alEq(cl0, alSym("empty")) { return nil }; return cl0 }()
		if (pairp(alTail(rr)) &&
			(nth(2, alMapGetOr(cm, i, []any{i, []any{alSym("none")}, 1})) == 1) &&
			((!(cl0 == nil)) ||
				alTruthy(xavA64CspColdCapableP(nth(1, alMapGetOr(cm, i, []any{i, []any{alSym("none")}, 1})))))) {
			return alCat("@", alStr(i), ": GC slot saved and reloaded around the call without a nil scrub: ", alStr(alTail(rr)))
		} else if ((rec == nil) && (cl0 == nil)) {
			return xavA64CspSitesLoop(v, sp, alWrap((i + 1)), n, nn, sm, k, cm, skip)
		} else if (cl0 == nil) {
			return alCat("@", alStr(i), ": bl saves and reloads caller-saved registers but has no site record")
		} else if (alTail(xavA64CspOrigin(v, i, n)) == 0) {
			return alCat("@", alStr(i), ": site record on a noreturn trap call")
		} else if (!(alTruthy(xavA64CspSetEqP(cl, rec)))) {
			return alCat("@", alStr(i), ": site plan ", alStr(cl), " differs from the machine saves and reloads ", alStr(rec))
		} else {
			ee := xavA64CspSiteEntsErr(v, sp, i, cl, nn)
			if stringp(ee) {
				return alCat("@", alStr(i), ": ", ee)
			} else {
				return xavA64CspSitesLoop(v, sp, alWrap((i + 1)), n, nn, sm, alWrap((k + 1)), cm, skip)
			}
		}
	}
}

// Set of the call indices whose record is an `(air ...)` origin of an AIR call that is no eligible cold safepoint: an
// ordinary call, whose frame stores and loads around it are spills, not a save plan.
// local
func xavA64CspOrdinary(prep []any, af any, cm map[any]any) map[any]any {
	if (!vecp(af)) {
		return map[any]any{}
	} else {
		return alMapFold(func(m map[any]any, j int64, r any) map[any]any {
			o := nth(1, r)
			if (alEqual(xavA64CspHead(o), "air") &&
				(xavListLen(o) == 4) &&
				alTruthy(fixnump(nth(1, o))) &&
				alTruthy(fixnump(nth(2, o))) &&
				(!(alTruthy(xavA64CspEligibleP(prep, af, nth(1, o), nth(2, o)))))) {
				return alNarrow[map[any]any](alPut(m, j, true))
			} else {
				return m
			}
		}, map[any]any{}, cm)
	}
}

// A-CSP-1 eligibility in both directions: a site record on an AIR call is on the main-path call of an eligible one (a
// backend call of an AIR instruction's lowering, such as an `(rt alloc)` slow path, keeps its machine-checked save
// plan), and every eligible AIR call's machine call has a site record.
// local
func xavA64CspEligErr(prep []any, af []any, cm map[any]any, sm map[any]any, bound map[any]any, ov []any) *string {
	return alOr(
		alMapFold(func(acc any, j int64, pl any) any {
			if (!(acc == nil)) {
				return acc
			} else {
				rec := alMapGetOr(cm, j, nil)
				o := func() any { if pairp(rec) { return nth(1, rec) }; return nil }()
				ow := func() any { if (j < alLen(ov)) { return alAt(ov, j) }; return nil }()
				if (alEqual(xavA64CspHead(o), "air") &&
					alEqual(xavA64CspPath(nth(3, o)), "main") &&
					alTruthy(xavA64CspEligibleP(prep, af, nth(1, o), nth(2, o)))) {
					return nil
				} else if alEqual(xavA64CspHead(o), "air") {
					return alCat("@", alStr(j), ": site record on a call that is no eligible cold safepoint")
				} else if (vecp(ow) || alEq(ow, alSym("any"))) {
					return nil
				} else {
					return alCat("@", alStr(j), ": site record on a call outside every AIR instruction")
				}
			}
		}, nil, sm),
		func() any {
			return alMapFold(func(acc any, key int64, cs any) any {
				if (!(acc == nil)) {
					return acc
				} else {
					bid := alWrap((alShr(key, 16) - 1))
					idx := alWrap(((key & 65535) - 1))
					m := xavA64CspAlistV("main", cs)
					if (pairp(m) && alTruthy(xavA64CspEligibleP(prep, af, bid, idx)) && (!(alHas(sm, alHead(m))))) {
						return alCat("@", alStr(alHead(m)), ": eligible cold safepoint call (", alStr(bid), " ", alStr(idx), ") has no site record")
					} else {
						return nil
					}
				}
			}, nil, bound)
		},
	)
}

// Map `value name -> (bid idx pos)` of every instruction destination of `af`.
// local
func xavA64CspDefSites(af []any) map[any]any {
	return xavListFold(
		func(m map[any]any, b any) map[any]any {
			return alHead(xavListFold(
				func(acc any, pi any) any {
					return alCons(alHead(xavListFold(
						func(a any, d any) any {
							return alCons(alPut(alHead(a), alHead(d), []any{alAt(b, 0), alTail(acc), alTail(a)}), alWrap((alTail(a) + 1)))
						},
						alCons(alHead(acc), 0),
						nth(0, pi),
					)), alWrap((alTail(acc) + 1)))
				},
				alCons(m, 0),
				alAt(b, 3),
			))
		},
		map[any]any{},
		alAt(af, 1),
	)
}

// Diagnostic for one def anchor `(path j res)` of value `nm` at `(bid idx pos)` with location `loc`, or nil: the
// anchor lies in the instruction's range for its path, carries the value's result position, and writes the location
// in a role of the op: an AIR call's result is written by its bound machine call (`x0`, `d0` for an `f64` / `f32`),
// any other result by an instruction writing the register (a backend runtime call of the op's lowering: its `x0`),
// never by the machine call of another AIR call.
// local
func xavA64CspAnchorErr(af []any, v []any, ov []any, bound map[any]any, sp []any, nm string, ds []any, a []any, loc string, hm map[any]any, cm map[any]any) *string {
	if alTruthy(xavA64CspDupAnchorP(a)) {
		return xavA64CspDupAnchorErr(af, v, ov, nm, ds, a)
	} else {
		return xavA64CspMainAnchorErr(af, v, ov, bound, sp, nm, ds, a, loc, hm, cm)
	}
}

// Diagnostic for a duplicate-range anchor `(dup J POS LOC)` of value `nm` at `(bid idx pos)`, or nil: index J lies in
// a duplicate range of the value's AIR instruction, which is no call or identity copy, result position 0, and writes
// register LOC.
// local
func xavA64CspDupAnchorErr(af []any, v []any, ov []any, nm string, ds []any, a []any) *string {
	j := nth(1, a)
	ow := func() any { if ((j >= 0) && (j < alLen(v))) { return alAt(ov, j) }; return nil }()
	pi := xavA64CspAirIns(af, nth(0, ds), nth(1, ds))
	slot := xavA64CspLocSlot(nth(3, a))
	if (!(vecp(ow) &&
		alEqual(alAt(ow, 2), "dup") &&
		(alAt(ow, 0) == nth(0, ds)) &&
		(alAt(ow, 1) == nth(1, ds)))) {
		return alCat("duplicate def anchor of ", nm, " lies outside the duplicates of its AIR instruction")
	} else if ((pi == nil) ||
		alTruthy(xavA64CspCallOpP(nth(1, pi))) ||
		alTruthy(xavA64CspCopyOpP(nth(1, pi))) ||
		(!(nth(2, a) == 0)) ||
		(!(nth(2, ds) == 0))) {
		return alCat("duplicate def anchor of ", nm, " on no computed result")
	} else if (slot < 0) {
		return alCat("def location ", nth(3, a), " of ", nm, " is no register")
	} else if alTruthy(func() any { if (slot < 32) { return ((xavA64GprWriteMask(alAt(v, j)) & xavBit(slot)) == 0) }; return ((xavA64FpDestMask(alAt(v, j)) & xavBit(alWrap((slot - 32)))) == 0) }()) {
		return alCat("duplicate def anchor of ", nm, " does not write ", nth(3, a))
	} else {
		return nil
	}
}

// xav-a64-csp-anchor-err of a main, fast, slow or cold path anchor.
// local
func xavA64CspMainAnchorErr(af []any, v []any, ov []any, bound map[any]any, sp []any, nm string, ds []any, a []any, loc string, hm map[any]any, cm map[any]any) *string {
	path := xavA64CspPath(nth(0, a))
	j := nth(1, a)
	pi := xavA64CspAirIns(af, nth(0, ds), nth(1, ds))
	op := nth(1, pi)
	slot := xavA64CspLocSlot(loc)
	ow := func() any { if ((j >= 0) && (j < alLen(v))) { return alAt(ov, j) }; return nil }()
	ins := func() any { if vecp(ow) { return alAt(v, j) }; return nil }()
	fpP := member(alMapGetOr(alAt(af, 3), nm, "val"), []any{"f64", "f32"})
	if alTruthy(xavStrStartsWithP(loc, "=")) {
		return xavA64CspAliasErr(af, v, hm, nm, ds, a, alSub(loc, 1, alLen(loc)))
	} else if (!(vecp(ow) &&
		(alAt(ow, 0) == nth(0, ds)) &&
		alEqual(alAt(ow, 2), path) &&
		((alAt(ow, 1) == nth(1, ds)) ||
			alTruthy(xavA64CspFusedIntoP(hm, v, nth(0, ds), nth(1, ds), alAt(ow, 1)))))) {
		return alCat("def anchor of ", nm, " lies outside the ", path, " range of its AIR instruction")
	} else if (!(nth(2, a) == nth(2, ds))) {
		return alCat("def anchor of ", nm, " names result position ", alStr(nth(2, a)))
	} else if (slot < 0) {
		return alCat("def location ", loc, " of ", nm, " is no register")
	} else if (alTruthy(xavA64CspCallOpP(op)) && (nth(2, ds) == 0)) {
		if (alEqual(xavA64CspAlistV(path, alMapGetOr(bound, xavA64CspPk(nth(0, ds), nth(1, ds)), nil)), alCons(j, path)) &&
			alEqual(loc, func() any { if alTruthy(fpP) { return "d0" }; return "x0" }())) {
			return nil
		} else {
			return alCat("def of call result ", nm, " is not its machine call writing ", func() any { if alTruthy(fpP) { return "d0" }; return "x0" }())
		}
	} else if (alTruthy(xavA64CspCallOpP(op)) &&
		alEqual(xavA64CspAlistV(path, alMapGetOr(bound, xavA64CspPk(nth(0, ds), nth(1, ds)), nil)), alCons(j, path))) {
		if alEqual(loc, xavA64CspAbiRes(nth(0, pi), nth(2, ds), 0, 0, 0)) {
			return nil
		} else {
			return alCat("def of call result ", nm, " at its call is not its ABI result register")
		}
	} else if (alTruthy(member(alHead(ins), []any{alSym("bl"), alSym("blr")})) &&
		alEqual(xavA64CspHead(nth(1, alMapGetOr(cm, j, []any{j, []any{alSym("air")}, 0}))), "air")) {
		return alCat("def of ", nm, " is bound to the call of another AIR instruction")
	} else if (alTruthy(member(alHead(ins), []any{alSym("bl"), alSym("blr")})) && (!(alEqual(loc, "x0")))) {
		return alCat("def of ", nm, " at a backend call is not its result x0")
	} else if alTruthy(func() any { if (slot < 32) { return ((xavA64GprWriteMask(ins) & xavBit(slot)) == 0) }; return ((xavA64FpDestMask(ins) & xavBit(alWrap((slot - 32)))) == 0) }()) {
		return alCat("def anchor of ", nm, " does not write ", loc)
	} else {
		return nil
	}
}

// ABI register of result `pos` of the destinations `ds` (`(name . type)`) of a multi-result call: `x<g>` / `d<f>` with
// `g` / `f` the GPR and FP results before it (from position `i`), "" past the eighth of its class.
// local
func xavA64CspAbiRes(ds []any, pos int64, i int64, g int64, f int64) string {
	fpP := alAnd(pairp(ds), func() any { return member(alTail(alHead(ds)), []any{"f64", "f32"}) })
	if (ds == nil) {
		return ""
	} else if (i == pos) {
		if (func() any { if alTruthy(fpP) { return f }; return g }() >= 8) {
			return ""
		} else if alTruthy(fpP) {
			return alCat("d", alStr(f))
		} else {
			return alCat("x", alStr(g))
		}
	} else {
		return xavA64CspAbiRes(
			alTail(ds),
			pos,
			alWrap((i + 1)),
			func() any { if alTruthy(fpP) { return g }; return alWrap((g + 1)) }(),
			func() any { if alTruthy(fpP) { return alWrap((f + 1)) }; return f }(),
		)
	}
}

// True for the one-operand AIR-L identity ops (same-width bit reinterpretations, moves and refinements), whose result
// holds its operand's bits (a load is no identity: it reads memory at its operand).
// local
func xavA64CspCopyOpP(op string) bool {
	return member(
		op,
		[]any{"l.val.bits", "l.bits.val", "l.bitcast", "l.mov", "h.refine", "l.ptr.val", "l.val.ptr"},
	)
}

// True when no instruction of v[s, e) writes a register other than the scratch `x16` / `x17` (stores and compares
// only: RA glue of a copy).
// local
func xavA64CspNoRegWriteP(v []any, s int64, e int64) bool {
	if (s >= e) {
		return true
	} else if alEqual(alAt(v, s), []any{alSym("mov-rr"), 29, 31}) {
		return xavA64CspNoRegWriteP(v, alWrap((s + 1)), e)
	} else if (!((xavA64GprWriteMask(alAt(v, s)) & alWrap((alWrap((2147483647 - 65536)) - 131072))) == 0)) {
		return nil
	} else if (!(xavA64FpDestMask(alAt(v, s)) == 0)) {
		return nil
	} else {
		return xavA64CspNoRegWriteP(v, alWrap((s + 1)), e)
	}
}

// Diagnostic for a copy binding `(main -1 0)` / `=SRC` of value `nm` at `(bid idx pos)`, or nil: an identity AIR
// instruction (xav-a64-csp-copy-op-p, or `l.fix.word` of a tag-0 word) whose range writes no register and whose only
// operand is `src` (the result shares its operand's token).
// local
func xavA64CspAliasErr(af []any, v []any, hm map[any]any, nm string, ds []any, a []any, src string) *string {
	pi := xavA64CspAirIns(af, nth(0, ds), nth(1, ds))
	h := alMapGetOr(hm, xavA64CspPk(nth(0, ds), nth(1, ds)), nil)
	op := nth(1, pi)
	if ((nth(1, a) == -1) &&
		(nth(2, a) == 0) &&
		pairp(h) &&
		alTruthy(xavA64CspNoRegWriteP(v, nth(0, h), nth(1, h))) &&
		alEqual(xavA64CspUses(pi, nil), []any{src}) &&
		(alTruthy(xavA64CspCopyOpP(op)) ||
			(alEqual(op, "l.fix.word") && alTruthy(xavAirClausesHasAttrP(nth(3, pi), "tag0"))))) {
		return nil
	} else {
		return alCat("copy binding of ", nm, " to ", src, " is no codeless identity instruction")
	}
}

// True when AIR instruction `(bid, idx)` has a hot range of no code (empty, or its block's label only) and `i2` is the
// nearest instruction of its block with code after it or before it (the neighbour its lowering was merged into).
// local
func xavA64CspFusedIntoP(hm map[any]any, v []any, bid int64, idx int64, i2 int64) bool {
	h := alMapGetOr(hm, xavA64CspPk(bid, idx), nil)
	return (pairp(h) &&
		alTruthy(xavA64CspNocodeP(v, nth(0, h), nth(1, h))) &&
		(((i2 > idx) && alTruthy(xavA64CspNocodeBetweenP(hm, v, bid, alWrap((idx + 1)), i2))) ||
			((i2 < idx) && alTruthy(xavA64CspNocodeBetweenP(hm, v, bid, alWrap((i2 + 1)), idx)))))
}

// True when v[s, e) holds no instruction but labels.
// local
func xavA64CspNocodeP(v []any, s int64, e int64) bool {
	if (s >= e) {
		return true
	} else if (!(alEq(alHead(alAt(v, s)), alSym("lbl")))) {
		return nil
	} else {
		return xavA64CspNocodeP(v, alWrap((s + 1)), e)
	}
}

// True when the hot ranges of instructions [i, k) of block `bid` hold no code (xav-a64-csp-nocode-p).
// local
func xavA64CspNocodeBetweenP(hm map[any]any, v []any, bid int64, i int64, k int64) bool {
	if (i >= k) {
		return true
	} else if alTruthy(func() any {
		h := alMapGetOr(hm, xavA64CspPk(bid, i), nil)
		return (pairp(h) && (!(alTruthy(xavA64CspNocodeP(v, nth(0, h), nth(1, h))))))
	}()) {
		return nil
	} else {
		return xavA64CspNocodeBetweenP(hm, v, bid, alWrap((i + 1)), k)
	}
}

// True when the hot ranges of instructions [i, k) of block `bid` are all empty.
// local
func xavA64CspEmptyBetweenP(hm map[any]any, bid int64, i int64, k int64) bool {
	if (i >= k) {
		return true
	} else if alTruthy(func() any {
		h := alMapGetOr(hm, xavA64CspPk(bid, i), nil)
		return (pairp(h) && (nth(0, h) < nth(1, h)))
	}()) {
		return nil
	} else {
		return xavA64CspEmptyBetweenP(hm, bid, alWrap((i + 1)), k)
	}
}

// A-CSP-0 def check: `(values err defmap aliases)` with `defmap` mapping each anchor index to its `(name . slot)` writes
// (and -2 to the parameter register map of xav-a64-csp-param-locs); every record names an AIR value once, every anchor
// checks (xav-a64-csp-anchor-err) and no two values share an anchor.
// local
func xavA64CspDefsCheck(af []any, v []any, ov []any, bound map[any]any, sp []any, ds0 []any, hm map[any]any, cm map[any]any) (*string, map[any]any, map[any]any) {
	dsites := xavA64CspDefSites(af)
	prmP := func(d any) bool {
		return alEqual(nth(1, d), []any{[]any{alSym("main"), -2, 0}})
	}
	ds := xavListFold(
		func(a []any, d any) []any {
			if alTruthy(prmP(d)) {
				return a
			} else {
				return append(a, []any{d})
			}
		},
		nil,
		ds0,
	)
	pl := xavA64CspParamLocs(
		af,
		xavListFold(
			func(a []any, d any) []any {
				if alTruthy(prmP(d)) {
					return alCons(d, a)
				} else {
					return a
				}
			},
			nil,
			ds0,
		),
	)
	r := func() any { if stringp(pl) { return []any{pl, map[any]any{}} }; return xavA64CspDefsFold(af, v, ov, bound, sp, ds, dsites, hm, cm) }()
	return nth(0, r), func() any { if stringp(pl) { return nth(1, r) }; return alPut(nth(1, r), -2, pl) }(), xavListFold(
		func(m map[any]any, d any) map[any]any {
			if alTruthy(xavStrStartsWithP(nth(2, d), "=")) {
				return alNarrow[map[any]any](alPut(m, nth(0, d), alSub(nth(2, d), 1, alLen(nth(2, d)))))
			} else {
				return m
			}
		},
		map[any]any{},
		ds,
	)
}

// Map `parameter -> register slot` of the block-parameter records `ps` (`(NAME ((main -2 0)) LOC)`: the register a block
// parameter takes at its block's entry), or a diagnostic (no block parameter of `af`, a duplicate, no register).
// local
func xavA64CspParamLocs(af []any, ps []any) any {
	all := xavListFold(
		func(m map[any]any, b any) map[any]any {
			return xavListFold(
				func(m2 map[any]any, p any) map[any]any {
					return alNarrow[map[any]any](alPut(m2, alHead(p), true))
				},
				m,
				alAt(b, 2),
			)
		},
		map[any]any{},
		alAt(af, 1),
	)
	return xavListFold(
		func(acc any, d any) any {
			if stringp(acc) {
				return acc
			} else if (!(alHas(all, nth(0, d)))) {
				return alCat("parameter record names no block parameter: ", nth(0, d))
			} else if alHas(acc, nth(0, d)) {
				return alCat("duplicate parameter record of ", nth(0, d))
			} else if (xavA64CspParamLocSlot(nth(2, d)) == -1) {
				return alCat("parameter location ", nth(2, d), " of ", nth(0, d), " is no register")
			} else {
				return alPut(acc, nth(0, d), xavA64CspParamLocSlot(nth(2, d)))
			}
		},
		map[any]any{},
		ps,
	)
}

// Fold of xav-a64-csp-defs-check over the def records `ds`: `(err defmap seen)`.
// local
func xavA64CspDefsFold(af []any, v []any, ov []any, bound map[any]any, sp []any, ds []any, dsites map[any]any, hm map[any]any, cm map[any]any) []any {
	return xavListFold(
		func(acc any, d any) any {
			err := nth(0, acc)
			dm := nth(1, acc)
			seen := nth(2, acc)
			if (!(err == nil)) {
				return acc
			} else if alHas(seen, nth(0, d)) {
				return []any{alCat("duplicate def record of ", nth(0, d)), dm, seen}
			} else if (!(alHas(dsites, nth(0, d)))) {
				return []any{alCat("def record names no AIR-L value: ", nth(0, d)), dm, seen}
			} else {
				ae := xavListFold(
					func(e any, a any) any {
						if (e == nil) {
							return xavA64CspAnchorErr(
								af,
								v,
								ov,
								bound,
								sp,
								nth(0, d),
								alGet(dsites, nth(0, d)),
								a,
								nth(2, d),
								hm,
								cm,
							)
						} else {
							return e
						}
					},
					nil,
					nth(1, d),
				)
				if (!(ae == nil)) {
					return []any{ae, dm, seen}
				} else if ((!(alTruthy(xavStrStartsWithP(nth(2, d), "=")))) &&
					alTruthy(xavListFold(
						func(acc2 bool, a any) bool {
							return (alTruthy(acc2) ||
								alTruthy(xavListFold(
									func(x bool, w any) bool {
										return (alTruthy(x) || alEqual(nth(1, w), xavA64CspLocSlot(xavA64CspAnchorLoc(a, nth(2, d)))))
									},
									nil,
									alMapGetOr(dm, nth(1, a), nil),
								)))
						},
						nil,
						nth(1, d),
					))) {
					return []any{alCat("two values share the def anchor of ", nth(0, d)), dm, seen}
				} else {
					return []any{
						nil,
						func() any {
							if alTruthy(xavStrStartsWithP(nth(2, d), "=")) {
								return dm
							} else {
								return xavListFold(
									func(m map[any]any, a any) map[any]any {
										return alNarrow[map[any]any](alPut(m, nth(1, a), alCons([]any{
											nth(0, d),
											xavA64CspLocSlot(xavA64CspAnchorLoc(a, nth(2, d))),
											alOr(
												xavA64CspDupAnchorP(a),
												func() any {
													return xavA64CspInOwnP(hm, alGet(dsites, nth(0, d)), nth(1, a))
												},
											),
										}, alMapGetOr(m, nth(1, a), nil))))
									},
									dm,
									nth(1, d),
								)
							}
						}(),
						alPut(seen, nth(0, d), true),
					}
				}
			}
		},
		[]any{nil, map[any]any{}, map[any]any{}},
		ds,
	)
}

// Watch map `j -> ((r1 . names) | (avail . names) ...)` of the site calls `sites` (`(j bid idx held)`, `held` the names
// some register or frame word holds just before the call): no `ptr` or vector live across the call and every `val` of
// `L(c)` rooted (xav-a64-csp-r1-err), and every value of `L(c)` held before the call and every result of the call still
// available after the call, at every later instruction of the call's block that reads it and,
// when it is live out, where the call's straight-line run ends or at the block's terminator, or after the block's last
// instruction when the terminator has no code of its own (key `-2 - j`, checked once instruction `j` ran) (A-CSP-5: a
// missing or wrong reload, or a reload overwriting a result before its capture, loses a token).
// local
func xavA64CspWatches(af []any, li []any, hm map[any]any, cmCold map[any]any, sites []any, w map[any]any, al map[any]any, v []any, cs map[any]any, gcs map[any]any) map[any]any {
	if (sites == nil) {
		return w
	} else {
		s := alHead(sites)
		j := nth(0, s)
		bid := nth(1, s)
		idx := nth(2, s)
		la := xavA64CspLiveAcross(af, li, bid, idx)
		lc0 := xavListFold(
			func(a []any, nm any) []any {
				if alHas(cs, nm) {
					return a
				} else {
					return alCons(xavA64CspRoot(al, nm, 16), a)
				}
			},
			nil,
			la,
		)
		lty := xavListFold(
			func(m map[any]any, nm any) map[any]any {
				if alHas(cs, nm) {
					return m
				} else {
					r := xavA64CspRoot(al, nm, 16)
					ty := func() any { if alTruthy(member(alMapGetOr(gcs, r, nil), []any{alSym("b1"), alSym("tag0")})) { return "i64" }; return alMapGetOr(alAt(af, 3), nm, "val") }()
					if alEqual(alMapGetOr(m, r, ""), "val") {
						return m
					} else {
						return alNarrow[map[any]any](alPut(m, r, ty))
					}
				}
			},
			map[any]any{},
			la,
		)
		lc := xavListFold(
			func(a []any, nm any) []any {
				if alHas(nth(3, s), nm) {
					return alCons(nm, a)
				} else {
					return a
				}
			},
			nil,
			lc0,
		)
		pi := xavA64CspAirIns(af, bid, idx)
		res := func() any {
			if alTruthy(xavA64CspCallOpP(nth(1, pi))) {
				return xavListFold(
					func(a []any, d any) []any {
						return alCons(xavA64CspRoot(al, alHead(d), 16), a)
					},
					nil,
					nth(0, pi),
				)
			} else {
				return nil
			}
		}()
		ni := alLen(alAt(alAt(alAt(af, 10), bid), 6))
		w1 := alPut(w, j, alCons(alCons(alSym("r1"), alMapFold(func(a []any, nm any, ty any) []any {
			return alCons(alCons(nm, ty), a)
		}, nil, lty)), alMapGetOr(w, j, nil)))
		tr := alMapGetOr(hm, xavA64CspPk(bid, ni), nil)
		lt := xavA64CspLiveBefore(af, li, bid, alWrap((ni - 1)))
		lco := xavListFold(
			func(a []any, nm any) []any {
				if alTruthy(xavA64CspLiveRootP(lt, al, nm)) {
					return alCons(nm, a)
				} else {
					return a
				}
			},
			nil,
			append(res, lc),
		)
		tj0 := func() any {
			if (!pairp(tr)) {
				return -1
			} else if (nth(0, tr) < nth(1, tr)) {
				return nth(0, tr)
			} else {
				return alWrap((xavA64CspBlkLastEnd(hm, bid, ni, -1) - 1))
			}
		}()
		cut := xavA64CspFirstCut(v, alWrap((j + 1)), tj0)
		lblCutP := (((cut >= 0) && alEq(alHead(alAt(v, cut)), alSym("lbl"))) ||
			((cut < 0) && (tj0 > j) && alEq(alHead(alAt(v, tj0)), alSym("lbl"))))
		tj := func() any {
			if ((cut >= 0) && alEq(alHead(alAt(v, cut)), alSym("lbl"))) {
				return alWrap((cut - 1))
			} else if (cut >= 0) {
				return cut
			} else if alTruthy(lblCutP) {
				return alWrap((tj0 - 1))
			} else {
				return tj0
			}
		}()
		postP := alOr(lblCutP, func() any { return ((cut < 0) && pairp(tr) && (nth(0, tr) >= nth(1, tr))) })
		wk := func() any { if alTruthy(postP) { return alWrap((-2 - tj)) }; return tj }()
		w2 := func() any { if ((tj > j) || (alTruthy(postP) && (tj == j))) { return alPut(w1, wk, alCons(alCons(alSym("avail"), lco), alMapGetOr(w1, wk, nil))) }; return w1 }()
		iv := alAt(alAt(alAt(af, 10), bid), 6)
		w3 := xavA64CspColdWatch(v, cmCold, bid, idx, j, lc, res, lco, iv, ni, al, w2)
		return xavA64CspWatches(
			af,
			li,
			hm,
			cmCold,
			alTail(sites),
			xavA64CspBlkWatches(
				iv,
				alWrap((idx + 1)),
				ni,
				hm,
				bid,
				idx,
				j,
				tj,
				al,
				xavA64CspSetOf(append(res, lc)),
				w3,
			),
			al,
			v,
			cs,
			gcs,
		)
	}
}

// Watch point of a use at position `u` of block `bid` (hot range start `s0`) after the call at `j` (position `idx`):
// `s0` when the use's range has code, else the start of the nearest earlier position's non-empty range after `j` (its
// lowering merged into that code, which may read the value first), else `s0`.
// local
func xavA64CspUsePoint(hm map[any]any, bid int64, u int64, idx int64, j int64, s0 int64) int64 {
	h := alMapGetOr(hm, xavA64CspPk(bid, u), nil)
	if (pairp(h) && (nth(0, h) < nth(1, h))) {
		if (nth(0, h) > j) {
			return nth(0, h)
		} else {
			return s0
		}
	} else if (u <= alWrap((idx + 1))) {
		return s0
	} else {
		p := xavA64CspUsePoint(hm, bid, alWrap((u - 1)), idx, j, s0)
		if (p > j) {
			return p
		} else {
			return s0
		}
	}
}

// Set of the constant values of `af`: `h.const` results and the one-operand identities of no variable (a constant `f64`
// bit pattern), whose words the collector never moves, so they need no root and the register allocator rebuilds them at
// their uses.
// local
func xavA64CspConsts(af []any) map[any]any {
	return xavListFold(
		func(m map[any]any, b any) map[any]any {
			return xavListFold(
				func(m2 map[any]any, pi []any) map[any]any {
					ds := nth(0, pi)
					if (pairp(ds) &&
						(alTail(ds) == nil) &&
						pairp(alHead(ds)) &&
						(xavA64CspUses(pi, nil) == nil) &&
						(alEqual(nth(1, pi), "h.const") || alTruthy(xavA64CspCopyOpP(nth(1, pi))))) {
						return alNarrow[map[any]any](alPut(m2, alHead(alHead(ds)), xavA64CspConstWord(pi)))
					} else {
						return m2
					}
				},
				m,
				alAt(b, 3),
			)
		},
		map[any]any{},
		alAt(af, 1),
	)
}

// Set of the value names state `st` holds (a register or frame word with its strong or weak token), nil: none.
// local
func xavA64CspHeldNames(st any) map[any]any {
	if (!vecp(st)) {
		return map[any]any{}
	} else {
		add := func(m map[any]any, x any) map[any]any {
			return xavListFold(
				func(m2 map[any]any, nm any) map[any]any {
					return alNarrow[map[any]any](alPut(m2, nm, true))
				},
				m,
				xavA64CspTnames(x),
			)
		}
		return alMapFold(func(m map[any]any, k int64, x any) map[any]any {
			return add(m, x)
		}, xavListFold(
			func(m map[any]any, r any) map[any]any {
				return add(m, alAt(st, r))
			},
			map[any]any{},
			xavA64CspAllSlots(63, nil),
		), alAt(st, 64))
	}
}

// Index of the first instruction of v[i, e) that ends a site scan (xav-a64-csp-site-cut-p), or -1: where the straight
// line after a site call leaves it (code a pass duplicated after the call stays inside its owner's range).
// local
func xavA64CspFirstCut(v []any, i int64, e int64) int64 {
	if (i >= e) {
		return -1
	} else if alTruthy(xavA64CspSiteCutP(alAt(v, i))) {
		return i
	} else {
		return xavA64CspFirstCut(v, alWrap((i + 1)), e)
	}
}

// End of the last non-empty hot range of block `bid` among its positions [0, i] (`best`: the largest so far), or -1.
// local
func xavA64CspBlkLastEnd(hm map[any]any, bid int64, i int64, best int64) int64 {
	if (i < 0) {
		return best
	} else {
		h := alMapGetOr(hm, xavA64CspPk(bid, i), nil)
		return xavA64CspBlkLastEnd(
			hm,
			bid,
			alWrap((i - 1)),
			func() any { if (pairp(h) && (nth(0, h) < nth(1, h)) && (nth(1, h) > best)) { return nth(1, h) }; return best }(),
		)
	}
}

// `(vec af ranges)` of the imap section `im` under prepared module `prep`: the bound AIR function (nil for an AIR-free
// dump or an `a64-aead-hw` leaf) and the range entries, or a diagnostic string.
// local
func xavA64CspBindFn(prep []any, im any, ds any) any {
	fnf := func() any { if pairp(alTail(im)) { return nth(1, im) }; return nil }()
	named := (pairp(fnf) && alEqual(xavA64CspHead(fnf), "fn") && (xavListLen(fnf) == 2))
	nm := func() any { if alTruthy(named) { return xavA64CspAtom(nth(1, fnf)) }; return "" }()
	af := func() any { if alTruthy(named) { return alMapGetOr(alAt(prep, 2), nm, nil) }; return nil }()
	if (alAt(prep, 1) == nil) {
		if ((alTail(im) == nil) && (ds == nil)) {
			return []any{nil, nil}
		} else {
			return "imap/def bindings in a dump without AIR-L"
		}
	} else if (!alTruthy(named)) {
		return "csp-v1 imap does not name its AIR-L function"
	} else if (af == nil) {
		return alCat("csp-v1 imap names no AIR-L function of the dump: ", nm)
	} else if alTruthy(xavAirListHasIdP(alAt(af, 5), "a64-aead-hw")) {
		if ((alTail(alTail(im)) == nil) && (ds == nil)) {
			return []any{nil, nil}
		} else {
			return "an a64-aead-hw leaf carries no AIR binding"
		}
	} else {
		return []any{af, alTail(alTail(im))}
	}
}

// Diagnostic for the `(ev 1 ...)` element `ev` of entry `fent` over machine vector `v` (prepared module `prep`), or nil
// when every csp-v1 record checks.
func xavA64CspCheckEv(prep []any, fent []any, ev any, v []any) *string {
	sec := func() any { if (pairp(ev) && (xavListLen(ev) >= 3)) { return xavA64CspFindSec(alTail(alTail(ev)), nil) }; return "malformed evidence" }()
	okShape := alAnd(
		pairp(sec),
		func() any {
			return alAnd(
				(xavListLen(sec) >= 7),
				func() any {
					return alAnd(
						fixnump(nth(1, sec)),
						func() any {
							return alAnd(
								fixnump(nth(2, sec)),
								func() any {
									return ((nth(1, sec) >= 0) &&
										(nth(2, sec) >= -1) &&
										alEqual(xavA64CspHead(nth(3, sec)), "imap") &&
										alEqual(xavA64CspHead(nth(4, sec)), "def") &&
										alEqual(nth(5, sec), []any{alSym("use")}) &&
										alEqual(xavA64CspHead(nth(6, sec)), "calls"))
								},
							)
						},
					)
				},
			)
		},
	)
	if stringp(sec) {
		return sec
	} else if (!alTruthy(okShape)) {
		return "malformed (csp-v1 N PEND (imap ...) (def ...) (use) (calls ...) site ...) section"
	} else if (!(xavA64CspCallsShapeErr(alTail(nth(6, sec))) == nil)) {
		return xavA64CspCallsShapeErr(alTail(nth(6, sec)))
	} else if (!(xavA64CspSitesShapeErr(xavA64CspDrop(sec, 7)) == nil)) {
		return xavA64CspSitesShapeErr(xavA64CspDrop(sec, 7))
	} else if (!(xavA64CspDefShapeErr(alTail(nth(4, sec))) == nil)) {
		return xavA64CspDefShapeErr(alTail(nth(4, sec)))
	} else {
		bf := xavA64CspBindFn(prep, nth(3, sec), alTail(nth(4, sec)))
		if stringp(bf) {
			return bf
		} else if (!(xavA64CspImapShapeErr(alAt(bf, 1)) == nil)) {
			return xavA64CspImapShapeErr(alAt(bf, 1))
		} else {
			return xavA64CspCheckBody(prep, fent, sec, alAt(bf, 0), alAt(bf, 1), v)
		}
	}
}

// Frame, binding and call checks of a well-formed csp-v1 section `sec` bound to `af` (nil: AIR-free).
// local
func xavA64CspCheckBody(prep []any, fent []any, sec []any, af any, es []any, v []any) *string {
	n := alLen(v)
	nn := nth(1, sec)
	fr := xavA64CspFrame(v)
	cm := xavA64CspCallsMap(alTail(nth(6, sec)), map[any]any{})
	sm := xavA64CspSitesMap(xavA64CspDrop(sec, 7), map[any]any{})
	if (!((alHead(fr) == nn) && (alTail(fr) == nth(2, sec)))) {
		return alCat("csp-v1 frame (N ", alStr(nn), ", PEND ", alStr(nth(2, sec)), ") differs from the prologue (N ", alStr(alHead(fr)), ", PEND ", alStr(alTail(fr)), ")")
	} else if ((nn > 0) && (!(alEqual(nth(1, fent), nn)))) {
		return alCat("csp-v1 N ", alStr(nn), " differs from the entry's counted slots ", alStr(nth(1, fent)))
	} else if stringp(cm) {
		return cm
	} else if stringp(sm) {
		return sm
	} else if (af == nil) {
		return xavA64CspCheckFull(prep, nil, v, cm, sm, nil, alTail(nth(4, sec)), nn, fent)
	} else {
		e1, b := xavA64CspImapCheck(es, af, v)
		if (!(e1 == nil)) {
			return e1
		} else {
			return xavA64CspCheckFull(prep, af, v, cm, sm, b, alTail(nth(4, sec)), nn, fent)
		}
	}
}

// Call inventory, eligibility, def anchors and the site and token checks of an entry (`af` nil: AIR-free). Every
// AIR-bearing function takes the full binding (no binding-free fallback): an imap, call or def record the machine code
// does not match is a rejection.
// local
func xavA64CspCheckFull(prep []any, af any, v []any, cm map[any]any, sm map[any]any, b any, ds []any, nn int64, fent []any) *string {
	n := alLen(v)
	ov := func() any { if vecp(b) { return alAt(b, 0) }; return alApply(vec, xavA64CspNils(n, nil)) }()
	e2, bound := xavA64CspCallsLoop(prep, af, v, 0, n, cm, ov, 0, map[any]any{})
	sp := xavA64CspSpans(v, 0, n, nil, nil, nil, nil)
	e2m := func() any { if ((e2 == nil) && vecp(af)) { return xavA64CspMissingCalls(prep, af, v, alAt(b, 1), alAt(b, 2), bound, 0) }; return nil }()
	if (!(e2 == nil)) {
		return e2
	} else if (!(e2m == nil)) {
		return e2m
	} else if (vecp(af) && alTruthy(xavA64CspEligErr(prep, af, cm, sm, bound, ov))) {
		return xavA64CspEligErr(prep, af, cm, sm, bound, ov)
	} else if alTruthy(xavA64CspSitesLoop(v, sp, 0, n, nn, sm, 0, cm, xavA64CspOrdinary(prep, af, cm))) {
		return xavA64CspSitesLoop(v, sp, 0, n, nn, sm, 0, cm, xavA64CspOrdinary(prep, af, cm))
	} else if (af == nil) {
		return xavA64CspTokens(
			prep,
			nil,
			v,
			cm,
			sm,
			nil,
			map[any]any{},
			map[any]any{},
			nn,
			fent,
			sp,
			map[any]any{},
		)
	} else {
		e3, dm, al := xavA64CspDefsCheck(af, v, ov, bound, sp, ds, alAt(b, 1), cm)
		if (!(e3 == nil)) {
			return e3
		} else {
			return xavA64CspTokens(prep, af, v, cm, sm, b, bound, dm, nn, fent, sp, al)
		}
	}
}

// Map `j -> raw roots` over the safepoint calls of `cm` with an AIR owner in `ov`: the identity-class roots (`eqv`)
// whose members live across the owner's instruction are all raw (an `l.val.bits` copy of a `val`, no `val` member) or
// whose class is pointer-free anywhere (a `b1` or a fixnum, mapped to `b1` in the GC names `gcs`): the call leaves
// their words alone (xav-a64-csp-stale).
// local
func xavA64CspRawRoots(af []any, cm map[any]any, ov []any, eqv map[any]any, gcs map[any]any) map[any]any {
	li := xavA64CspLiveIn(af)
	pf := alMapFold(func(a map[any]any, nm any, ty any) map[any]any {
		if alTruthy(member(alMapGetOr(gcs, xavA64CspRoot(eqv, nm, 16), nil), []any{alSym("b1"), alSym("tag0")})) {
			return alNarrow[map[any]any](alPut(a, nm, true))
		} else {
			return a
		}
	}, map[any]any{}, alAt(af, 3))
	return alMapFold(func(m map[any]any, j int64, r any) map[any]any {
		ow := func() any { if ((j >= 0) && (j < alLen(ov))) { return alAt(ov, j) }; return nil }()
		if (vecp(ow) && (nth(2, r) == 1)) {
			ty := xavListFold(
				func(t1 map[any]any, nm any) map[any]any {
					rt := xavA64CspRoot(eqv, nm, 16)
					if alEqual(alMapGetOr(t1, rt, ""), "val") {
						return t1
					} else {
						return alNarrow[map[any]any](alPut(t1, rt, alMapGetOr(alAt(af, 3), nm, "val")))
					}
				},
				map[any]any{},
				xavA64CspLiveAcross(af, li, alAt(ow, 0), alAt(ow, 1)),
			)
			return alNarrow[map[any]any](alPut(m, j, alMapFold(func(a map[any]any, rt any, t2 any) map[any]any {
				if (alEqual(t2, "val") &&
					(!(alTruthy(member(alMapGetOr(gcs, rt, nil), []any{alSym("b1"), alSym("tag0")}))))) {
					return a
				} else {
					return alNarrow[map[any]any](alPut(a, rt, true))
				}
			}, pf, ty)))
		} else {
			return m
		}
	}, map[any]any{}, cm)
}

// Spec list `((v . root) ...)` / `((k . word) ...)` for one `l.select` arm `arg`, or `'skip` for non-scalar constants.
// local
func xavA64CspLselArmSpecs(arg any, eqv map[any]any, consts map[any]any) any {
	if (arg == nil) {
		return []any{alCons(alSym("k"), 7)}
	} else if alEq(arg, true) {
		return []any{alCons(alSym("k"), 15)}
	} else if symbolp(arg) {
		v := xavA64CspAtom(arg)
		r := xavA64CspRoot(eqv, v, 16)
		if alHas(consts, v) {
			cw := alGet(consts, v)
			if alTruthy(fixnump(cw)) {
				return []any{alCons(alSym("v"), r), alCons(alSym("k"), cw)}
			} else {
				return alSym("skip")
			}
		} else {
			return []any{alCons(alSym("v"), r)}
		}
	} else if (pairp(arg) && alEqual(xavA64CspHead(arg), "i") && alTruthy(fixnump(nth(1, arg)))) {
		return []any{alCons(alSym("k"), alWrap(alShl(nth(1, arg), 3)))}
	} else {
		return alSym("skip")
	}
}

// Map `root -> arm-specs` for heap-pointer `val`-typed `l.select` instructions in `af` with trackable arm operands.
// local
func xavA64CspLselMap(af []any, eqv map[any]any, gcs map[any]any, consts map[any]any) map[any]any {
	return xavListFold(
		func(m map[any]any, b any) map[any]any {
			return xavListFold(
				func(m2 map[any]any, pi []any) map[any]any {
					ds := nth(0, pi)
					args := nth(2, pi)
					if (alEqual(nth(1, pi), "l.select") && pairp(ds) && (alTail(ds) == nil) && (xavListLen(args) == 3)) {
						rt := xavA64CspRoot(eqv, alHead(alHead(ds)), 16)
						if (!(alTruthy(member(alMapGetOr(gcs, rt, nil), []any{true, alSym("tag0")})))) {
							return m2
						} else {
							s1 := xavA64CspLselArmSpecs(nth(1, args), eqv, consts)
							s2 := xavA64CspLselArmSpecs(nth(2, args), eqv, consts)
							if (alEq(s1, alSym("skip")) || alEq(s2, alSym("skip"))) {
								return m2
							} else {
								return alNarrow[map[any]any](alPut(m2, rt, append(s1, s2)))
							}
						}
					} else {
						return m2
					}
				},
				m,
				alAt(b, 3),
			)
		},
		map[any]any{},
		alAt(af, 1),
	)
}

// Refine `r` (and unmodified inputs of a preceding `orr-r`, skipping pure stores) to tag0, honoring GPR write mask `wr`.
// local
func xavA64CspRefineTag0PairWr(st []any, v []any, ps int64, idx int64, r int64, wr int64, gcs map[any]any) []any {
	s1 := xavA64CspRefineTag0(st, r, gcs)
	j0 := func() any {
		if ((idx > alWrap((ps + 1))) &&
			alTruthy(member(
				alHead(alAt(v, alWrap((idx - 1)))),
				[]any{alSym("stur-x"), alSym("str-x"), alSym("stp-off")},
			))) {
			return alWrap((idx - 2))
		} else {
			return alWrap((idx - 1))
		}
	}()
	if (j0 >= ps) {
		p2 := alAt(v, j0)
		if (alEq(alHead(p2), alSym("orr-r")) &&
			alEqual(xavI1(p2), r) &&
			alTruthy(fixnump(xavI2(p2))) &&
			alTruthy(fixnump(xavI3(p2)))) {
			a := xavI2(p2)
			b := xavI3(p2)
			s2 := func() any { if ((a >= 0) && (a < 31) && ((wr & xavBit(a)) == 0)) { return xavA64CspRefineTag0(s1, a, gcs) }; return s1 }()
			if ((b >= 0) && (b < 31) && ((wr & xavBit(b)) == 0)) {
				return xavA64CspRefineTag0(s2, b, gcs)
			} else {
				return s2
			}
		} else {
			return s1
		}
	} else {
		return s1
	}
}

// Scan backward in basic block `v[ps, idx]` for `(and-bm r src 0 2)` defining `r` before a zero-branch on `r`,
// tracking GPRs written after the candidate in `wr` (stopping on calls or any other write to `r`); if found and
// `src` was not overwritten in `(idx, branch)`, refine `src` (and unmodified `orr-r` inputs) to `tag0`.
// local
func xavA64CspRefineAndBmZero(st []any, v []any, ps int64, idx int64, r int64, wr int64, gcs map[any]any) []any {
	if ((idx < ps) || (r < 0) || (r >= 31)) {
		return st
	} else {
		ins := alAt(v, idx)
		op := alHead(ins)
		if alTruthy(member(op, []any{alSym("bl"), alSym("blr"), alSym("hvc"), alSym("smc"), alSym("svc")})) {
			return st
		} else if (alEq(op, alSym("and-bm")) &&
			alEqual(xavI1(ins), r) &&
			alTruthy(fixnump(xavI2(ins))) &&
			alEqual(xavI3(ins), 0) &&
			alEqual(xavI4(ins), 2)) {
			src := xavI2(ins)
			if ((src >= 0) && (src < 31) && ((wr & xavBit(src)) == 0)) {
				return xavA64CspRefineTag0PairWr(st, v, ps, idx, src, wr, gcs)
			} else {
				return st
			}
		} else {
			wm := xavA64GprWriteMask(ins)
			if (!((wm & xavBit(r)) == 0)) {
				return st
			} else {
				return xavA64CspRefineAndBmZero(st, v, ps, alWrap((idx - 1)), r, (wr | wm), gcs)
			}
		}
	}
}

// Token abstract interpretation entry point (A-CSP-2..6) for one entry.
// local
func xavA64CspTokens(prep []any, af any, v []any, cm map[any]any, sm map[any]any, b any, bound map[any]any, dm map[any]any, nn int64, fent []any, sp []any, al map[any]any) *string {
	n := alLen(v)
	ov := func() any { if vecp(b) { return alAt(b, 0) }; return alApply(vec, xavA64CspNils(n, nil)) }()
	cfg := xavA64CspCfg(v, func() any { if (xavListLen(fent) >= 6) { return nth(5, fent) }; return nil }())
	nb := alLen(alAt(cfg, 0))
	facts := alMapFold(func(m map[any]any, j int64, r any) map[any]any {
		return alNarrow[map[any]any](alPut(m, j, xavA64CspCallFact(af, r)))
	}, map[any]any{}, cm)
	eqv := xavA64CspEqv(af, al)
	gcs := xavA64CspGcNames(eqv, af, alAt(prep, 7))
	consts := func() any { if vecp(af) { return xavA64CspConsts(af) }; return map[any]any{} }()
	cdm0 := xavA64CspCanonDefs(func() any { if alHas(dm, -2) { return alDel(dm, -2) }; return dm }(), eqv)
	cdm := func() any { if vecp(af) { return xavA64CspDupValDefs(af, v, ov, eqv, cdm0, 0, n) }; return cdm0 }()
	smap := func() any { if vecp(af) { return xavA64CspLselMap(af, eqv, gcs, consts) }; return map[any]any{} }()
	cx0 := []any{
		cdm,
		facts,
		func() any { if vecp(af) { return alAt(af, 3) }; return nil }(),
		nn,
		map[any]any{},
		func() any { if vecp(af) { return xavA64CspRawRoots(af, cm, ov, eqv, gcs) }; return map[any]any{} }(),
		gcs,
		smap,
	}
	li := func() any { if vecp(af) { return xavA64CspLiveIn(af) }; return nil }()
	ax := []any{
		af,
		func() any { if vecp(af) { return xavA64CspParamRen(alAt(af, 4), 0, 0, nil, eqv) }; return nil }(),
		ov,
		eqv,
		func() any { if vecp(b) { return alAt(b, 1) }; return map[any]any{} }(),
		v,
		alMapGetOr(dm, -2, map[any]any{}),
		func() any { if vecp(af) { return xavA64CspParamTc(alAt(af, 4), 0, 0, 0, nil, eqv) }; return nil }(),
		gcs,
		consts,
		li,
	}
	bstart := func() any { if vecp(b) { return xavA64CspDupStarts(ov, 1, n, xavA64CspBstarts(af, alAt(b, 1))) }; return map[any]any{} }()
	fx0 := xavA64CspFix(
		v,
		cfg,
		cx0,
		ax,
		bstart,
		[]any{0},
		map[any]any{},
		map[any]any{},
		xavA64CspFixSweeps(),
	)
	sg := func() any { if vecp(fx0) { return xavA64CspMoveNames(v, cfg, alAt(fx0, 0), cx0, ax, bstart) }; return map[any]any{} }()
	cx := func() any { if (alLen(sg) == 0) { return cx0 }; return alPut(cx0, 4, sg) }()
	fx_2 := func() any {
		if (alLen(sg) == 0) {
			return fx0
		} else {
			return xavA64CspFix(
				v,
				cfg,
				cx,
				ax,
				bstart,
				[]any{0},
				map[any]any{},
				map[any]any{},
				xavA64CspFixSweeps(),
			)
		}
	}()
	sites := func() any {
		if vecp(fx_2) {
			return alMapFold(func(acc []any, j int64, r any) []any {
				ow := alAt(ov, j)
				if (vecp(ow) && (nth(2, r) == 1)) {
					return alCons([]any{
						j,
						alAt(ow, 0),
						alAt(ow, 1),
						xavA64CspHeldNames(xavA64CspStateAt(v, cfg, alAt(fx_2, 0), cx, ax, bstart, j)),
					}, acc)
				} else {
					return acc
				}
			}, nil, cm)
		} else {
			return nil
		}
	}()
	watch := func() any { if vecp(af) { return xavA64CspWatches(af, li, alAt(b, 1), alAt(b, 2), sites, map[any]any{}, eqv, v, alAt(ax, 9), gcs) }; return map[any]any{} }()
	k := []any{nn, xavA64CspProMap(v, 0, n, nil, -1, -1), v, cx, watch}
	if (!vecp(fx_2)) {
		return "the token fixpoint does not converge"
	} else {
		return xavA64CspCheckBlks(
			v,
			cfg,
			alAt(fx_2, 0),
			cx,
			ax,
			bstart,
			[]any{
				nn,
				alAt(k, 1),
				v,
				alAt(cx, 2),
				watch,
				func() any { if vecp(af) { return alAt(ax, 8) }; return map[any]any{} }(),
				alAt(ax, 6),
				func() any {
					if vecp(af) {
						return xavListFold(
							func(m map[any]any, p any) map[any]any {
								return alNarrow[map[any]any](alPut(m, xavA64CspRoot(eqv, alHead(p), 16), true))
							},
							map[any]any{},
							alAt(af, 4),
						)
					} else {
						return map[any]any{}
					}
				}(),
			},
			0,
			nb,
		)
	}
}

// Fresh-word names `J -> ((fresh . token) ...)` from the def anchors on register moves and frame reloads (first
// fixpoint `ins`): the fresh word `(i . n)` an anchored copy copies is the anchored value's word wherever it flows (its instruction `J = n / 64`
// computes it), so the second fixpoint names it where `J` writes it (xav-a64-csp-step).
// local
func xavA64CspMoveNames(v []any, cfg []any, ins []any, cx []any, ax []any, bstart map[any]any) map[any]any {
	return alMapFold(func(m map[any]any, j int64, ws any) map[any]any {
		op := alHead(alAt(v, j))
		st := func() any {
			if alTruthy(member(
				op,
				[]any{
					alSym("mov-rr"),
					alSym("fmov-dd"),
					alSym("v-mov"),
					alSym("fmov-xd"),
					alSym("fmov-dx"),
					alSym("ldur-x"),
					alSym("ldr-x"),
					alSym("ldur-d"),
					alSym("ldr-d"),
				},
			)) {
				return xavA64CspStateAt(v, cfg, ins, cx, ax, bstart, j)
			} else {
				return nil
			}
		}()
		t0 := func() any {
			if (st == nil) {
				return nil
			} else {
				return xavA64CspCopySrc(
					st,
					alAt(v, j),
					func() any { if pairp(ws) { return alHead(alTail(alHead(ws))) }; return -1 }(),
				)
			}
		}()
		if (pairp(t0) && alEq(alHead(t0), alSym("i")) && pairp(ws)) {
			jj := alShr(alTail(t0), 6)
			return alNarrow[map[any]any](alPut(m, jj, alCons(alCons(t0, alHead(alHead(ws))), alMapGetOr(m, jj, nil))))
		} else {
			return m
		}
	}, map[any]any{}, alAt(cx, 0))
}

// The state just before instruction `j` (its block's fixpoint in-state run up to `j`), or nil when unreached.
// local
func xavA64CspStateAt(v []any, cfg []any, ins []any, cx []any, ax []any, bstart map[any]any, j int64) any {
	b := alAt(alAt(cfg, 2), j)
	s0 := func() any { if (b == nil) { return nil }; return alAt(ins, b) }()
	if (s0 == nil) {
		return nil
	} else {
		return xavA64CspRunBlk(v, alAt(alAt(cfg, 0), b), j, s0, cx, ax, bstart, alAt(alAt(cfg, 0), b))
	}
}

// Mark `call`/`call.u`/`call.rt` destination lanes `dsts[i]` whose lane `i < 8` is proven fixnum in `air-fix` / `rt-fix` as `tag0`.
// local
func xavA64CspCallTag0(eqv map[any]any, dsts []any, i int64, cm int64, m map[any]any) map[any]any {
	if ((!pairp(dsts)) || (i >= 8) || (cm == 0)) {
		return m
	} else {
		d := alHead(dsts)
		hit := (pairp(d) && stringp(alHead(d)) && alEqual(alTail(d), "val") && (!((cm & xavBit(i)) == 0)))
		return xavA64CspCallTag0(
			eqv,
			alTail(dsts),
			alWrap((i + 1)),
			cm,
			func() any { if alTruthy(hit) { return alPut(m, xavA64CspRoot(eqv, alHead(d), 16), alSym("tag0")) }; return m }(),
		)
	}
}

// GC-safe value names of xav-a64-csp-gc-safe-p: the `val` identity-class roots (xav-a64-csp-val-roots), every `b1`
// value (0, or 1: a tag-1 word into page 0, outside every heap; mapped to `b1`) and the root of every class holding an
// `l.fix.word` of a tag-0 word, a verified-GFP fixnum call result (`air-fix`), or a declared fixnum (xav-a64-csp-fix-names).
// local
func xavA64CspGcNames(eqv map[any]any, af any, airFix map[any]any) map[any]any {
	if vecp(af) {
		return xavA64CspTag0Prop(
			af,
			eqv,
			xavA64CspEntryFixNames(
				af,
				eqv,
				0,
				16,
				xavListFold(
					func(m map[any]any, b any) map[any]any {
						return xavListFold(
							func(m2 map[any]any, pi []any) map[any]any {
								op := nth(1, pi)
								dsts := nth(0, pi)
								if (pairp(dsts) &&
									pairp(alHead(dsts)) &&
									((alEqual(op, "l.fix.word") && alTruthy(xavAirClausesHasAttrP(nth(3, pi), "tag0"))) ||
										alTruthy(xavA64CspAirTag0P(pi)))) {
									return alNarrow[map[any]any](alPut(m2, xavA64CspRoot(eqv, alHead(alHead(dsts)), 16), alSym("tag0")))
								} else if (pairp(dsts) && alTruthy(member(op, []any{"call", "call.u"}))) {
									cm := alMapGetOr(airFix, xavA64CspCallee(nth(2, pi)), 0)
									if (cm > 0) {
										return xavA64CspCallTag0(eqv, dsts, 0, cm, m2)
									} else {
										return m2
									}
								} else if (pairp(dsts) &&
									alEqual(op, "call.rt") &&
									alTruthy(xavA64GcRtFixRetP(xavA64CspCallee(nth(2, pi))))) {
									return xavA64CspCallTag0(eqv, dsts, 0, 1, m2)
								} else {
									return m2
								}
							},
							m,
							alAt(b, 3),
						)
					},
					alMapFold(func(m map[any]any, nm string, x any) map[any]any {
						return alNarrow[map[any]any](alPut(m, xavA64CspRoot(eqv, nm, 16), alSym("tag0")))
					}, alMapFold(func(m map[any]any, nm string, ty any) map[any]any {
						if alEqual(ty, "b1") {
							return alNarrow[map[any]any](alPut(m, nm, alSym("b1")))
						} else {
							return m
						}
					}, xavA64CspValRoots(eqv, alAt(af, 3)), alAt(af, 3)), alAt(af, 11)),
					alAt(af, 1),
				),
			),
			3,
		)
	} else {
		return map[any]any{}
	}
}

// Token names a GC slot may hold: the identity-class root (xav-a64-csp-eqv) of every `val`-typed value (an
// `l.fix.word` of a tag-0 word or a re-typing copy reuses its operand's bits).
// local
func xavA64CspValRoots(eqv map[any]any, vt any) map[any]any {
	if mapp(vt) {
		return alMapFold(func(m map[any]any, nm string, ty any) map[any]any {
			if alEqual(ty, "val") {
				return alNarrow[map[any]any](alPut(m, xavA64CspRoot(eqv, nm, 16), true))
			} else {
				return m
			}
		}, map[any]any{}, vt)
	} else {
		return map[any]any{}
	}
}

// Identity classes of `af`: every destination of a one-operand identity instruction (xav-a64-csp-copy-op-p, or
// `l.fix.word` of a tag-0 word) maps to its operand, extended with the producer's copy bindings `al`; a value's
// class root (xav-a64-csp-root) names its token.
// local
func xavA64CspEqv(af any, al map[any]any) map[any]any {
	if (!vecp(af)) {
		return al
	} else {
		return xavListFold(
			func(m map[any]any, b any) map[any]any {
				return xavListFold(
					func(m2 map[any]any, pi any) map[any]any {
						vs := xavA64CspUses(pi, nil)
						if (pairp(nth(0, pi)) &&
							(alTail(nth(0, pi)) == nil) &&
							(xavListLen(vs) == 1) &&
							(alTruthy(xavA64CspCopyOpP(nth(1, pi))) ||
								(alEqual(nth(1, pi), "l.fix.word") && alTruthy(xavAirClausesHasAttrP(nth(3, pi), "tag0"))))) {
							return alNarrow[map[any]any](alPut(m2, alHead(alHead(nth(0, pi))), alHead(vs)))
						} else {
							return m2
						}
					},
					m,
					alAt(b, 3),
				)
			},
			al,
			alAt(af, 1),
		)
	}
}

// Def map `dm` (`j -> ((name slot strong-p) ...)`) as the token writes `j -> ((token slot . root-p) ...)`: `(v . ROOT)` for an
// anchor inside its instruction's own range, the weak `(w . ROOT)` for one in a neighbour its lowering merged into (a
// weak token proves availability but carries no type), ROOT the name's identity-class root.
// local
func xavA64CspCanonDefs(dm map[any]any, eqv map[any]any) map[any]any {
	return alMapFold(func(m map[any]any, j int64, ws any) map[any]any {
		return alNarrow[map[any]any](alPut(m, j, xavListFold(
			func(a []any, w any) []any {
				return alCons(alCons(alCons(func() any { if alTruthy(nth(2, w)) { return alSym("v") }; return alSym("w") }(), xavA64CspRoot(eqv, nth(0, w), 16)), alCons(nth(1, w), alEqual(xavA64CspRoot(eqv, nth(0, w), 16), nth(0, w)))), a)
			},
			nil,
			ws,
		)))
	}, map[any]any{}, dm)
}

// True when anchor index `j` lies inside the own hot range of the AIR position `ds` = `(bid idx pos)` and the next
// position of the block has code of its own (an empty next range means a two-instruction fusion whose code, owned by
// this position, computes the next instruction's result: the binding is then weak).
// local
func xavA64CspInOwnP(hm map[any]any, ds []any, j int64) bool {
	h := alMapGetOr(hm, xavA64CspPk(nth(0, ds), nth(1, ds)), nil)
	h2 := alMapGetOr(hm, xavA64CspPk(nth(0, ds), alWrap((nth(1, ds) + 1))), nil)
	return (pairp(h) &&
		(j >= nth(0, h)) &&
		(j < nth(1, h)) &&
		(!(pairp(h2) && (nth(0, h2) == nth(1, h2)))))
}

// True when some value of the live set `live` has `nm` as its alias root.
// local
func xavA64CspLiveRootP(live map[any]any, al map[any]any, nm string) bool {
	return alMapFold(func(acc bool, k string, x any) bool {
		return (alTruthy(acc) || alEqual(xavA64CspRoot(al, k, 16), nm))
	}, nil, live)
}

// `(g f sp-p)` call fact of call record `r`: result registers kept fresh (one GPR and one FP result for a single-result
// AIR call, all eight of each otherwise) and whether the call is a safepoint.
// local
func xavA64CspCallFact(af any, r []any) []any {
	o := nth(1, r)
	if (vecp(af) && alEqual(xavA64CspHead(o), "air")) {
		pi := xavA64CspAirIns(af, nth(1, o), nth(2, o))
		if (pairp(pi) && (xavListLen(nth(0, pi)) <= 1)) {
			return []any{1, 1, (nth(2, r) == 1)}
		} else {
			return []any{8, 8, (nth(2, r) == 1)}
		}
	} else {
		return []any{8, 8, (nth(2, r) == 1)}
	}
}

// Root of value name `nm` through the alias map `al` (at most 16 steps).
// local
func xavA64CspRoot(al map[any]any, nm string, k int64) string {
	if ((k <= 0) || (!(alHas(al, nm)))) {
		return nm
	} else {
		return xavA64CspRoot(al, alGet(al, nm), alWrap((k - 1)))
	}
}

// `m` with the start of every duplicate run of the owners ov[j, n) (an instruction owned by a `dup` range whose
// predecessor is no duplicate of the same block) mapped to its block: control entering the copy enters that block (its
// edge renames apply there, a pass placed the copy after other code without a label).
// local
func xavA64CspDupStarts(ov []any, j int64, n int64, m map[any]any) map[any]any {
	if (j >= n) {
		return m
	} else {
		o := alAt(ov, j)
		p := alAt(ov, alWrap((j - 1)))
		return xavA64CspDupStarts(
			ov,
			alWrap((j + 1)),
			n,
			func() any {
				if (vecp(o) &&
					alEqual(alAt(o, 2), "dup") &&
					(!(vecp(p) && alEqual(alAt(p, 2), "dup") && (alAt(p, 0) == alAt(o, 0)))) &&
					(!(alHas(m, j)))) {
					return alPut(m, j, alAt(o, 0))
				} else {
					return m
				}
			}(),
		)
	}
}

// Map `index -> bid` of the start of every AIR block whose hot ranges hold code (the rename points of the token pass).
// local
func xavA64CspBstarts(af []any, hm map[any]any) map[any]any {
	return xavListFold(
		func(m map[any]any, b any) map[any]any {
			bid := alAt(b, 0)
			h0 := alMapGetOr(hm, xavA64CspPk(bid, 0), nil)
			ht := alMapGetOr(hm, xavA64CspPk(bid, alLen(alAt(b, 6))), nil)
			if (pairp(h0) && pairp(ht) && (nth(0, h0) < nth(1, ht)) && (!(alHas(m, nth(0, h0))))) {
				return alNarrow[map[any]any](alPut(m, nth(0, h0), bid))
			} else {
				return m
			}
		},
		map[any]any{},
		alAt(af, 1),
	)
}

// Check one verified AArch64 MIR entry `fent` (instruction vector `imap`, liveness CFG `cfg` or nil) against the cold
// safepoint rules under the prepared dump module `lmod` (xav-a64-csp-prep): (values ok msg). A `-v2` dump rejects an
// entry without its 7th evidence element before this shard runs, and a `-v1` dump reaches it only with `--legacy-dump`.
func xavA64CspCheck(fent []any, imap any, cfg any, lmod any) (bool, string) {
	if (!(xavListLen(fent) == 7)) {
		return true, "OK"
	} else {
		prep := func() any { if (vecp(lmod) && (alLen(lmod) > 1) && alEq(alAt(lmod, 0), alSym("csp-prep"))) { return lmod }; return xavA64CspPrep(lmod, nil, nil) }()
		ev := nth(6, fent)
		if (alTruthy(alAt(prep, 4)) &&
			pairp(ev) &&
			(xavListLen(ev) >= 3) &&
			alEqual(xavA64CspFindSec(alTail(alTail(ev)), nil), "evidence lacks its (csp-v1 ...) section")) {
			return true, "OK"
		} else {
			err := xavA64CspCheckEv(
				prep,
				fent,
				ev,
				func() any { if vecp(imap) { return imap }; return alApply(vec, nth(4, fent)) }(),
			)
			if (err == nil) {
				return true, "OK"
			} else {
				return nil, alCat(alStr(nth(0, fent)), ": [A-CSP] ", err)
			}
		}
	}
}

// Lexicographical `<` on two strings for canonical 2-way Tier-2 phi tokens.
// local
func xavT2PhiLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return (na < nb)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return true
		} else if (ca > cb) {
			return nil
		} else {
			return xavT2PhiLtLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// True when `tok` is a non-nested Tier-2 base token (`param:*` or `call:*`) eligible for 2-way loop-phi joining.
func xavT2PhiBaseP(tok any) bool {
	return (stringp(tok) &&
		(alTruthy(xavStrStartsWithP(tok, "param:")) || alTruthy(xavStrStartsWithP(tok, "call:"))))
}

// True when canonical 2-way `"(phi A B)"` token `phi` contains exact constituent `base`.
func xavT2PhiHasP(phi string, base string) bool {
	pre := alCat("(phi ", base, " ")
	suf := alCat(" ", base, ")")
	return (alTruthy(xavStrStartsWithP(phi, pre)) ||
		((alLen(phi) >= alLen(suf)) &&
			alTruthy(stringEqAt(phi, alWrap((alLen(phi) - alLen(suf))), suf))))
}

// True when `ld1` is `"(load (phi ...) OFF)"` and `ld2` is `"(load BASE OFF)"` with the same `OFF` and `BASE` in `phi`.
// local
func xavT2LoadPhiSubP(ld1 string, ld2 string) bool {
	if (alTruthy(xavStrStartsWithP(ld1, "(load (phi ")) && alTruthy(xavStrStartsWithP(ld2, "(load "))) {
		p1 := stringFind(ld1, ") ", 11)
		p2 := stringFind(ld2, " ", 6)
		return ((p1 > 11) &&
			(p2 > 6) &&
			alEqual(alSub(ld1, alWrap((p1 + 2)), alLen(ld1)), alSub(ld2, alWrap((p2 + 1)), alLen(ld2))) &&
			alTruthy(func() any {
				phi := alSub(ld1, 6, alWrap((p1 + 1)))
				base := alSub(ld2, 6, p2)
				return alAnd(xavT2PhiBaseP(base), func() any { return xavT2PhiHasP(phi, base) })
			}()))
	} else {
		panic("non-exhaustive")
	}
}

// Finite-height (height 3) semilattice meet of two Tier-2 tokens: equal, 2-way `"(phi A B)"` of base tokens,
// monotone `(load BASE OFF) <= (load (phi A B) OFF)` subsumption, or nil.
func xavT2PhiMeet(va any, vb any) any {
	if ((!stringp(va)) || (!stringp(vb))) {
		return nil
	} else if alEqual(va, vb) {
		return va
	} else if (alTruthy(xavT2PhiBaseP(va)) && alTruthy(xavT2PhiBaseP(vb))) {
		if alTruthy(xavT2PhiLtLoop(vb, va, 0, alLen(vb), alLen(va))) {
			return alCat("(phi ", vb, " ", va, ")")
		} else {
			return alCat("(phi ", va, " ", vb, ")")
		}
	} else if (alTruthy(xavStrStartsWithP(va, "(phi ")) &&
		alTruthy(xavT2PhiBaseP(vb)) &&
		alTruthy(xavT2PhiHasP(va, vb))) {
		return va
	} else if (alTruthy(xavStrStartsWithP(vb, "(phi ")) &&
		alTruthy(xavT2PhiBaseP(va)) &&
		alTruthy(xavT2PhiHasP(vb, va))) {
		return vb
	} else if alTruthy(xavT2LoadPhiSubP(va, vb)) {
		return va
	} else if alTruthy(xavT2LoadPhiSubP(vb, va)) {
		return vb
	} else {
		return nil
	}
}

// True when `k` is a Tier-2 register/spill value key (`g:*`, `f:*`, `m:*`, or `tc:*`).
func xavT2ValKeyP(k any) bool {
	return (stringp(k) &&
		(alTruthy(xavStrStartsWithP(k, "g:")) ||
			alTruthy(xavStrStartsWithP(k, "f:")) ||
			alTruthy(xavStrStartsWithP(k, "m:")) ||
			alTruthy(xavStrStartsWithP(k, "tc:"))))
}

// True when any value slot in `m` holds token `tok`.
// local
func xavT2TmapHasTokP(ks any, m any, tok string) bool {
	if (!pairp(ks)) {
		return nil
	} else if (alTruthy(xavT2ValKeyP(alHead(ks))) && alEqual(alGet(m, alHead(ks)), tok)) {
		return true
	} else {
		return xavT2TmapHasTokP(alTail(ks), m, tok)
	}
}

// True when neither `m1` nor `m2` already carries `phi` in a heap-dirty state (without `"pc:<phi>"`).
func xavT2PhiCanMintP(m1 any, m2 any, phi string) bool {
	pk := alCat("pc:", phi)
	return ((!((!(alHas(m1, pk))) && alTruthy(xavT2TmapHasTokP(mapKeys(m1), m1, phi)))) &&
		(!((!(alHas(m2, pk))) && alTruthy(xavT2TmapHasTokP(mapKeys(m2), m2, phi)))))
}

// Drop any value slot in `tmap` whose token contains `sub` (invalidating prior-iteration copies of a loop call result).
func xavT2DropTokSub(ks any, sub string, tmap any) any {
	if (!pairp(ks)) {
		return tmap
	} else {
		k := alHead(ks)
		if (alTruthy(xavT2ValKeyP(k)) &&
			stringp(alGet(tmap, k)) &&
			(stringFind(alGet(tmap, k), sub, 0) >= 0)) {
			return xavT2DropTokSub(alTail(ks), sub, alDel(tmap, k))
		} else {
			return xavT2DropTokSub(alTail(ks), sub, tmap)
		}
	}
}

// Remove `"hclean"` and all `"pc:*"` per-phi heap-clean epoch markers from `tmap` on any heap write.
func xavT2DropHclean(tmap any) any {
	return xavT2DropPcLoop(mapKeys(tmap), alDel(tmap, "hclean"))
}

// Tail loop dropping every `"pc:*"` key from `tmap`.
// local
func xavT2DropPcLoop(ks any, tmap any) any {
	if (!pairp(ks)) {
		return tmap
	} else {
		k := alHead(ks)
		return xavT2DropPcLoop(
			alTail(ks),
			func() any { if (stringp(k) && alTruthy(xavStrStartsWithP(k, "pc:"))) { return alDel(tmap, k) }; return tmap }(),
		)
	}
}

// Meet two per-callee single-site sets (`nil < site-id < "!"`), returning updated map `acc`.
func xavT2UsMeet(m1 any, m2 any) any {
	s1 := alMapFold(func(acc any, k any, v1 any) any {
		if alHas(m2, k) {
			v2 := alGet(m2, k)
			return alPut(acc, k, func() any { if (alEqual(v1, v2) && (!(alEqual(v1, "!")))) { return v1 }; return "!" }())
		} else {
			return alPut(acc, k, v1)
		}
	}, map[any]any{}, m1)
	return alMapFold(func(acc any, k any, v2 any) any {
		if alHas(s1, k) {
			return acc
		} else {
			return alPut(acc, k, v2)
		}
	}, s1, m2)
}

// True when two `us` maps have identical keys and equal values.
// local
func xavT2UsEqP(ks any, m1 any, m2 any) bool {
	if (!pairp(ks)) {
		return true
	} else if (alHas(m2, alHead(ks)) && alEqual(alGet(m1, alHead(ks)), alGet(m2, alHead(ks)))) {
		return xavT2UsEqP(alTail(ks), m1, m2)
	} else {
		return nil
	}
}

// Step single-site call map `us` across one AIR-L block body `forms` in block `bnm` from statement index `i`.
// local
func xavT2AirUsBody(forms any, bnm string, i int64, us any) any {
	if (!pairp(forms)) {
		return us
	} else {
		f := alHead(forms)
		isEq := (pairp(f) && alEqual(xavAirId(alHead(f)), "=") && (xavListLen(f) >= 3))
		rhs := func() any { if alTruthy(isEq) { return nth(2, f) }; return f }()
		op := func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return "" }()
		if ((alEqual(op, "call") || alEqual(op, "call.dir") || alEqual(op, "l.call.dir")) &&
			(xavListLen(rhs) >= 2)) {
			c0 := nth(1, rhs)
			cn := func() any {
				if (pairp(c0) && (xavListLen(c0) >= 2) && alEqual(xavAirId(alHead(c0)), "sym")) {
					return xavAirId(nth(1, c0))
				} else if (!pairp(c0)) {
					return xavAirId(c0)
				} else {
					return nil
				}
			}()
			sid := alCat(bnm, ":", alStr(i))
			us1 := func() any {
				if (stringp(cn) && (alLen(cn) > 0)) {
					pv := alMapGetOr(us, cn, nil)
					return alPut(us, cn, func() any {
						if (pv == nil) {
							return sid
						} else if alEqual(pv, sid) {
							return sid
						} else {
							return "!"
						}
					}())
				} else {
					return us
				}
			}()
			return xavT2AirUsBody(alTail(forms), bnm, alWrap((i + 1)), us1)
		} else {
			return xavT2AirUsBody(alTail(forms), bnm, alWrap((i + 1)), us)
		}
	}
}

// Compute per-AIR-block entry single-site call map (`bnm -> (map cname -> site-id | "!")`) via CFG fixpoint.
func xavT2AirUsFix(entry any, bmap any, succsFn any) any {
	if (entry == nil) {
		return map[any]any{}
	} else {
		return xavT2AirUsWl(
			bmap,
			alPut(map[any]any{}, entry, map[any]any{}),
			[]any{entry},
			succsFn,
			alWrap((32 * alWrap((2 + alLen(bmap))))),
		)
	}
}

// Worklist loop for `xav-t2-air-us-fix`.
// local
func xavT2AirUsWl(bmap any, inM any, wl any, succsFn any, steps int64) any {
	if ((!pairp(wl)) || (steps <= 0)) {
		return inM
	} else {
		b := alHead(wl)
		body := alMapGetOr(bmap, b, nil)
		if (!pairp(body)) {
			return xavT2AirUsWl(bmap, inM, alTail(wl), succsFn, alWrap((steps - 1)))
		} else {
			outUs := xavT2AirUsBody(body, b, 0, alMapGetOr(inM, b, map[any]any{}))
			succs := succsFn(alHead(reverse(body)))
			in1, wl1 := xavT2AirUsSuccs(succs, outUs, inM, alTail(wl))
			return xavT2AirUsWl(bmap, in1, wl1, succsFn, alWrap((steps - 1)))
		}
	}
}

// Propagate `out-us` into CFG successors `succs`, returning `(values in-m wl)`.
// local
func xavT2AirUsSuccs(succs any, outUs any, inM any, wl any) (any, any) {
	if (!pairp(succs)) {
		return inM, wl
	} else {
		s := alHead(succs)
		if (!(alHas(inM, s))) {
			return xavT2AirUsSuccs(alTail(succs), outUs, alPut(inM, s, outUs), alCons(s, wl))
		} else {
			old := alGet(inM, s)
			nv := xavT2UsMeet(old, outUs)
			if (!((alLen(nv) == alLen(old)) && alTruthy(xavT2UsEqP(mapKeys(nv), nv, old)))) {
				return xavT2AirUsSuccs(alTail(succs), outUs, alPut(inM, s, nv), alCons(s, wl))
			} else {
				return xavT2AirUsSuccs(alTail(succs), outUs, inM, wl)
			}
		}
	}
}

// True when `k` is a per-callee single-site tracker key `"us:<cname>"`.
func xavT2UsKeyP(k any) bool {
	return (stringp(k) && alTruthy(xavStrStartsWithP(k, "us:")))
}

// Copy one-sided `"us:*"` keys from `m2` into `acc` during `xav-t2-tmap-meet`.
func xavT2TmapMeetUs2(ks any, m1 any, m2 any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		return xavT2TmapMeetUs2(
			alTail(ks),
			m1,
			m2,
			func() any { if (alTruthy(xavT2UsKeyP(k)) && (!(alHas(m1, k)))) { return alPut(acc, k, alGet(m2, k)) }; return acc }(),
		)
	}
}

// Build per-block seed map (`bnm -> (map phi-tok -> t)`) for blocks defining `(phi ...)` block parameters.
// local
func xavT2AirPcSeeds(bks any, bparams any, airToks any, acc any) any {
	if (!pairp(bks)) {
		return acc
	} else {
		b := alHead(bks)
		s := xavListFold(
			func(m any, pn any) any {
				tk := alMapGetOr(airToks, pn, nil)
				if (stringp(tk) && alTruthy(xavStrStartsWithP(tk, "(phi "))) {
					return alPut(m, tk, true)
				} else {
					return m
				}
			},
			map[any]any{},
			alGet(bparams, b),
		)
		return xavT2AirPcSeeds(
			alTail(bks),
			bparams,
			airToks,
			func() any { if (alLen(s) > 0) { return alPut(acc, b, s) }; return acc }(),
		)
	}
}

// Intersect two `phi-tok -> t` sets and union with block seed `sd`.
// local
func xavT2PcMeetSeed(m1 any, m2 any, sd any) any {
	inter := alMapFold(func(acc any, k any, _v any) any {
		if alHas(m2, k) {
			return alPut(acc, k, true)
		} else {
			return acc
		}
	}, map[any]any{}, m1)
	return alMapFold(func(acc any, k any, _v any) any {
		return alPut(acc, k, true)
	}, inter, sd)
}

// Compute per-AIR-block entry clean phi-token set `bnm -> (map phi-tok -> t)` via fixed-point intersection.
func xavT2AirPcFix(entry any, bmap any, bparams any, airToks any, writesFn any, succsFn any) any {
	seeds := xavT2AirPcSeeds(mapKeys(bparams), bparams, airToks, map[any]any{})
	if ((entry == nil) || (alLen(seeds) == 0)) {
		return map[any]any{}
	} else {
		return xavT2AirPcWl(
			bmap,
			seeds,
			alPut(map[any]any{}, entry, alMapGetOr(seeds, entry, map[any]any{})),
			[]any{entry},
			writesFn,
			succsFn,
			alWrap((32 * alWrap((2 + alLen(bmap))))),
		)
	}
}

// Worklist loop for `xav-t2-air-pc-fix`.
// local
func xavT2AirPcWl(bmap any, seeds any, inM any, wl any, writesFn any, succsFn any, steps int64) any {
	if ((!pairp(wl)) || (steps <= 0)) {
		return inM
	} else {
		b := alHead(wl)
		body := alMapGetOr(bmap, b, nil)
		if (!pairp(body)) {
			return xavT2AirPcWl(bmap, seeds, inM, alTail(wl), writesFn, succsFn, alWrap((steps - 1)))
		} else {
			outPc := func() any { if alTruthy(writesFn(body)) { return map[any]any{} }; return alMapGetOr(inM, b, map[any]any{}) }()
			succs := succsFn(alHead(reverse(body)))
			in1, wl1 := xavT2AirPcSuccs(succs, outPc, seeds, inM, alTail(wl))
			return xavT2AirPcWl(bmap, seeds, in1, wl1, writesFn, succsFn, alWrap((steps - 1)))
		}
	}
}

// Propagate `out-pc` into CFG successors `succs`, returning `(values in-m wl)`.
// local
func xavT2AirPcSuccs(succs any, outPc any, seeds any, inM any, wl any) (any, any) {
	if (!pairp(succs)) {
		return inM, wl
	} else {
		s := alHead(succs)
		sd := alMapGetOr(seeds, s, map[any]any{})
		if (!(alHas(inM, s))) {
			nv := alMapFold(func(acc any, k any, _v any) any {
				return alPut(acc, k, true)
			}, outPc, sd)
			return xavT2AirPcSuccs(alTail(succs), outPc, seeds, alPut(inM, s, nv), alCons(s, wl))
		} else {
			old := alGet(inM, s)
			nv := xavT2PcMeetSeed(old, outPc, sd)
			if (alLen(nv) < alLen(old)) {
				return xavT2AirPcSuccs(alTail(succs), outPc, seeds, alPut(inM, s, nv), alCons(s, wl))
			} else {
				return xavT2AirPcSuccs(alTail(succs), outPc, seeds, inM, wl)
			}
		}
	}
}

