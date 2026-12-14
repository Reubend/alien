// [Alien pure view (go) | 229 fns, 0 structs | 0 effectful]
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

// List of integer basic-block IDs (e.g., RPO orderings and CFG successor lists).
type XaAirOptIntList = []int64

// List of SSA variable names used across DCE and fact-propagation passes.
type XaAirOptStrList = []string

// SSA variable live use-count map (`vname -> refcount`) for backward DCE.
type XaAirOptUseMap = map[string]int64

// String/SSA-name membership set used by persistent-LCA join intersections.
type XaAirOptStrSet = map[string]bool

// Basic-block ID membership set used by RPO and CFG reachability traversals.
type XaAirOptIntSet = map[int64]bool

// String-to-string lookup map alias for optimizer metadata passes.
type XaAirOptStrMap = map[string]string

// Wraps an integer modulo 2^61 into the signed 61-bit fixnum range [-2^60, 2^60-1].
// Used by AIR-H constant folding to preserve wrapping h.fx.* arithmetic semantics.
func xaAirOptFxWrap(n any) int64 {
	if alTruthy(xaAirLFixnumFits(n)) {
		return n
	} else {
		m := 2305843009213693952
		r := alMod(n, m)
		if (r >= 1152921504606846976) {
			return (r - m)
		} else {
			return r
		}
	}
}

// Tail-recursive helper searching for an exact power-of-two exponent in 1..60, or -1.
func xaAirOptPow2ExpLoop(n any, p any, k int64) int64 {
	if (k > 60) {
		return -1
	} else if (n == p) {
		return k
	} else if (n < p) {
		return -1
	} else {
		return xaAirOptPow2ExpLoop(n, (p * 2), alWrap((k + 1)))
	}
}

// Returns the base-2 exponent for exact powers of two up to 2^60, or -1 otherwise.
// Used by AIR-L strength reduction to lower constant l.mul into l.shl.
func xaAirOptPow2Exp(n any) int64 {
	if ((!numberp(n)) || (n < 2)) {
		return -1
	} else {
		return xaAirOptPow2ExpLoop(n, 2, 1)
	}
}

// Computes 2^k via tail-recursive doubling for AIR-L constant left-shift folding.
func xaAirOptPow2Val(k int64, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaAirOptPow2Val(alWrap((k - 1)), (acc * 2))
	}
}

// Unsigned 64-bit less-than comparison on signed two's-complement integers.
// Used to constant-fold AIR-L unsigned comparisons (l.ult/l.ule/l.ugt/l.uge).
func xaAirOptU64Lt(a any, b any) bool {
	if ((a >= 0) && (b < 0)) {
		return true
	} else if ((a < 0) && (b >= 0)) {
		return nil
	} else {
		return (a < b)
	}
}

// Structural (equal) membership check over a list for fact deduplication and CFG queries.
func xaAirOptListHasEqP(xs []any, item any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), item) {
		return true
	} else {
		return xaAirOptListHasEqP(alTail(xs), item)
	}
}

// Inserts a non-nil fact into a deduplicated fact list, leaving duplicates unchanged.
func xaAirOptFactsAdd(facts []any, f any) []any {
	if (f == nil) {
		return facts
	} else if alTruthy(xaAirOptListHasEqP(facts, f)) {
		return facts
	} else {
		return alCons(f, facts)
	}
}

// Unions two fact lists into a single deduplicated fact list.
func xaAirOptFactsMerge(base []any, extra []any) []any {
	if (extra == nil) {
		return base
	} else {
		return xaAirOptFactsMerge(xaAirOptFactsAdd(base, alHead(extra)), alTail(extra))
	}
}

// Tail-recursive filter removing attribute or fact entries matching a key (bare or pair).
func xaAirOptAttrsDelLoop(attrs []any, key string, acc []any) []any {
	if (attrs == nil) {
		return reverse(acc)
	} else {
		it := alHead(attrs)
		if alTruthy(func() any {
			if pairp(it) {
				return alOr(
					alEqual(alStr(alHead(it)), key),
					func() any {
						return alAnd(
							(alLen(key) > 0),
							func() any {
								return alAnd(
									func() any {
										c := alAt(key, 0)
										return ((c == 40) || (c == 39))
									}(),
									func() any {
										return alEqual(alStr(it), key)
									},
								)
							},
						)
					},
				)
			} else {
				return alEqual(alStr(it), key)
			}
		}()) {
			return xaAirOptAttrsDelLoop(alTail(attrs), key, acc)
		} else {
			return xaAirOptAttrsDelLoop(alTail(attrs), key, alCons(it, acc))
		}
	}
}

// Replaces or prepends a (key val) entry in an attribute list, dropping any prior binding.
func xaAirOptAttrsSet(attrs []any, key string, val any) []any {
	return alCons([]any{key, val}, xaAirOptAttrsDelLoop(attrs, key, nil))
}

// Deletes all entries matching a key from an instruction or block attribute list.
func xaAirOptAttrsDel(attrs []any, key string) []any {
	return xaAirOptAttrsDelLoop(attrs, key, nil)
}

// Persistent-LCA fact-map: (vec hamt log depth)
// log node: (vec key hamt-at-node prev-log) or nil when depth == 0.
// Strictly monotonic updates allow O(|delta1| + |delta2|) exact join-point intersection.
func xaAirOptFmapEmpty() []any {
	return []any{map[any]any{}, nil, 0}
}

// Looks up the proven fact list recorded for an SSA value name in a fact-map.
func xaAirOptFmapGet(fm []any, vn string) []any {
	return alNarrow[[]any](alGet(alVecRef(fm, 0), vn))
}

// Stores a non-empty fact list in a fact-map while maintaining deterministic key order.
func xaAirOptFmapPut(fm []any, vn string, flist []any) []any {
	if (flist == nil) {
		return fm
	} else {
		m := alVecRef(fm, 0)
		nm := alPut(m, vn, flist)
		nlog := []any{vn, nm, alVecRef(fm, 1)}
		return []any{nm, nlog, alWrap((alVecRef(fm, 2) + 1))}
	}
}

// Records a non-empty fact list for an SSA value only if no entry already exists.
func xaAirOptFmapPutOnce(fm []any, vn string, flist []any) []any {
	if ((flist == nil) || alHas(alVecRef(fm, 0), vn)) {
		return fm
	} else {
		return xaAirOptFmapPut(fm, vn, flist)
	}
}

// Adds a single fact to an SSA value's entry in a fact-map without introducing duplicates.
func xaAirOptFmapAdd(fm []any, vn any, f any) []any {
	if ((vn == nil) || (f == nil)) {
		return fm
	} else {
		cur := xaAirOptFmapGet(fm, vn)
		nfl := xaAirOptFactsAdd(cur, f)
		if alEq(nfl, cur) {
			return fm
		} else {
			return xaAirOptFmapPut(fm, vn, nfl)
		}
	}
}

// Merges every fact from a list into an SSA value's entry in a fact-map.
func xaAirOptFmapAddList(fm []any, vn any, flist []any) []any {
	if (flist == nil) {
		return fm
	} else {
		return xaAirOptFmapAddList(xaAirOptFmapAdd(fm, vn, alHead(flist)), vn, alTail(flist))
	}
}

// Computes the set intersection of two fact lists for conservative CFG join-point merging.
func xaAirOptFactsInterLoop(fl1 []any, fl2 []any, acc []any) []any {
	if (fl1 == nil) {
		return reverse(acc)
	} else {
		f := alHead(fl1)
		if alTruthy(xaAirOptListHasEqP(fl2, f)) {
			return xaAirOptFactsInterLoop(alTail(fl1), fl2, alCons(f, acc))
		} else {
			return xaAirOptFactsInterLoop(alTail(fl1), fl2, acc)
		}
	}
}

// Walks keys in deterministic order to intersect fact lists common to both predecessor maps.
// Intersects two fact maps via unordered `map-fold` over `m1` (key-disjoint, order-independent).
// local
func xaAirOptFmapInterFold(m1 map[any]any, m2 map[any]any) []any {
	return alMapFold(func(acc any, vn any, fl1 any) any {
		fl2 := alGet(m2, vn)
		if ((fl1 == nil) || (fl2 == nil)) {
			return acc
		} else {
			common := xaAirOptFactsInterLoop(fl1, fl2, nil)
			if (common == nil) {
				return acc
			} else {
				return xaAirOptFmapPut(acc, vn, common)
			}
		}
	}, xaAirOptFmapEmpty(), m1)
}

// Walk two persistent update logs down to their lowest common ancestor (bounded step cap), collecting `l2` keys in a
// plain list to avoid HAMT allocations on ancestor or tiny-delta joins.
func xaAirOptLcaWalk(l1 any, d1 int64, l2 any, d2 int64, k1s XaAirOptStrList, k2s XaAirOptStrList, steps int64) []any {
	if alEq(l1, l2) {
		return []any{true, l1, d1, k1s, k2s}
	} else if (steps >= 512) {
		return []any{nil, nil, 0, nil, nil}
	} else if (d1 > d2) {
		return xaAirOptLcaWalk(
			alVecRef(l1, 2),
			alWrap((d1 - 1)),
			l2,
			d2,
			alCons(alVecRef(l1, 0), k1s),
			k2s,
			alWrap((steps + 1)),
		)
	} else if (d2 > d1) {
		return xaAirOptLcaWalk(
			l1,
			d1,
			alVecRef(l2, 2),
			alWrap((d2 - 1)),
			k1s,
			alCons(alVecRef(l2, 0), k2s),
			alWrap((steps + 1)),
		)
	} else {
		return xaAirOptLcaWalk(
			alVecRef(l1, 2),
			alWrap((d1 - 1)),
			alVecRef(l2, 2),
			alWrap((d2 - 1)),
			alCons(alVecRef(l1, 0), k1s),
			alCons(alVecRef(l2, 0), k2s),
			alWrap((steps + 1)),
		)
	}
}

// Linear membership test for tiny LCA delta lists (<= 4 keys), avoiding map allocation on common if/else joins.
// local
func xaAirOptLcaMemP(k string, xs any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), k) {
		return true
	} else {
		return xaAirOptLcaMemP(k, alTail(xs))
	}
}

// Builds a `!map` membership set from `xs` in place when an LCA delta list exceeds the linear scan threshold.
// local
// !unique: acc: !map, -> !map
func xaAirOptLcaToSet(xs any, acc map[any]any) map[any]any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirOptLcaToSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Returns `k2s` unchanged for <= 4 keys (linear scan), else a `!map` set for O(1) lookup.
// local
func xaAirOptLcaK2(k2s any) any {
	t1 := func() any { if pairp(k2s) { return alTail(k2s) }; return nil }()
	t2 := func() any { if pairp(t1) { return alTail(t1) }; return nil }()
	t3 := func() any { if pairp(t2) { return alTail(t2) }; return nil }()
	t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
	if (t4 == nil) {
		return k2s
	} else {
		return xaAirOptLcaToSet(k2s, map[any]any{})
	}
}

// Membership test against either a tiny delta list or a hash set produced by `xa-air-opt-lca-k2`.
// local
func xaAirOptLcaHasP(k string, k2 any) bool {
	if mapp(k2) {
		return alHas(k2, k)
	} else {
		return xaAirOptLcaMemP(k, k2)
	}
}

// Intersects only the delta keys modified since the LCA of two persistent fact-maps.
// !unique: seen: !map
func xaAirOptFmapInterDelta(k1s XaAirOptStrList, k2 any, seen map[any]any, m1 map[any]any, m2 map[any]any, acc []any) []any {
	if (k1s == nil) {
		return acc
	} else {
		vn := alHead(k1s)
		if ((!(alTruthy(xaAirOptLcaHasP(vn, k2)))) || alHas(seen, vn)) {
			return xaAirOptFmapInterDelta(alTail(k1s), k2, seen, m1, m2, acc)
		} else {
			fl1 := alGet(m1, vn)
			fl2 := alGet(m2, vn)
			if ((fl1 == nil) || (fl2 == nil)) {
				return xaAirOptFmapInterDelta(alTail(k1s), k2, alPut(seen, vn, true), m1, m2, acc)
			} else {
				common := xaAirOptFactsInterLoop(fl1, fl2, nil)
				cur := xaAirOptFmapGet(acc, vn)
				if ((common == nil) || alEqual(common, cur)) {
					return xaAirOptFmapInterDelta(alTail(k1s), k2, alPut(seen, vn, true), m1, m2, acc)
				} else {
					return xaAirOptFmapInterDelta(
						alTail(k1s),
						k2,
						alPut(seen, vn, true),
						m1,
						m2,
						xaAirOptFmapPut(acc, vn, common),
					)
				}
			}
		}
	}
}

// Fallback cap only when two maps share no common ancestor within 512 log steps.
func xaAirOptJoinLimit() int64 {
	return 1536
}

// Intersects two predecessor fact-maps at a CFG join, dropping all facts above xa-air-opt-join-limit.
func xaAirOptFmapInter(fm1 []any, fm2 []any) []any {
	if alEq(fm1, fm2) {
		return fm1
	} else {
		d1 := alVecRef(fm1, 2)
		d2 := alVecRef(fm2, 2)
		if ((d1 == 0) || (d2 == 0)) {
			return xaAirOptFmapEmpty()
		} else {
			m1 := alVecRef(fm1, 0)
			m2 := alVecRef(fm2, 0)
			if alEq(m1, m2) {
				return fm1
			} else {
				lca := xaAirOptLcaWalk(alVecRef(fm1, 1), d1, alVecRef(fm2, 1), d2, nil, nil, 0)
				if alTruthy(nth(0, lca)) {
					blog := nth(1, lca)
					bd := nth(2, lca)
					k1s := nth(3, lca)
					k2s := nth(4, lca)
					if ((k1s == nil) && alEq(blog, alVecRef(fm1, 1))) {
						return fm1
					} else if ((k2s == nil) && alEq(blog, alVecRef(fm2, 1))) {
						return fm2
					} else if ((k1s == nil) || (k2s == nil)) {
						if (blog == nil) {
							return xaAirOptFmapEmpty()
						} else {
							return []any{alVecRef(blog, 1), blog, bd}
						}
					} else if (alTail(k1s) == nil) {
						k := alHead(k1s)
						base := func() any { if (blog == nil) { return xaAirOptFmapEmpty() }; return []any{alVecRef(blog, 1), blog, bd} }()
						if alTruthy(xaAirOptLcaMemP(k, k2s)) {
							fl1 := alGet(m1, k)
							fl2 := alGet(m2, k)
							if ((fl1 == nil) || (fl2 == nil)) {
								return base
							} else {
								common := xaAirOptFactsInterLoop(fl1, fl2, nil)
								if ((common == nil) || alEqual(common, xaAirOptFmapGet(base, k))) {
									return base
								} else {
									return xaAirOptFmapPut(base, k, common)
								}
							}
						} else {
							return base
						}
					} else {
						return xaAirOptFmapInterDelta(
							k1s,
							xaAirOptLcaK2(k2s),
							map[any]any{},
							m1,
							m2,
							func() any { if (blog == nil) { return xaAirOptFmapEmpty() }; return []any{alVecRef(blog, 1), blog, bd} }(),
						)
					}
				} else {
					n1 := alLen(m1)
					n2 := alLen(m2)
					if ((n1 > xaAirOptJoinLimit()) || (n2 > xaAirOptJoinLimit())) {
						return xaAirOptFmapEmpty()
					} else if (n1 <= n2) {
						return xaAirOptFmapInterFold(m1, m2)
					} else {
						return xaAirOptFmapInterFold(m2, m1)
					}
				}
			}
		}
	}
}

// Persistent-LCA scalar map (for cint-m / shr1-m SSA metadata)
func xaAirOptPmapEmpty() []any {
	return []any{map[any]any{}, nil, 0}
}

// Looks up a key in a persistent-LCA scalar map, returning `(t . val)` or `nil`.
func xaAirOptPmapGet(pm []any, k string) any {
	return xaSbGet(k, alVecRef(pm, 0))
}

// Tests whether a key is bound in a persistent-LCA scalar map.
func xaAirOptPmapHasP(pm []any, k string) bool {
	return alHas(alVecRef(pm, 0), k)
}

// Inserts a key-value entry into a persistent-LCA scalar map if absent, recording a log node.
func xaAirOptPmapPut(pm []any, k string, v any) []any {
	if alHas(alVecRef(pm, 0), k) {
		return pm
	} else {
		return xaAirOptPmapAdd(pm, k, v)
	}
}

// Extends a persistent scalar map when the caller already proved the key absent.
func xaAirOptPmapAdd(pm []any, k string, v any) []any {
	nm := alPut(alVecRef(pm, 0), k, v)
	nlog := []any{k, nm, alVecRef(pm, 1)}
	return []any{nm, nlog, alWrap((alVecRef(pm, 2) + 1))}
}

// Intersects delta keys modified since the LCA of two persistent scalar maps.
// !unique: seen: !map
func xaAirOptPmapInterDelta(k1s XaAirOptStrList, k2 any, seen map[any]any, m1 map[any]any, m2 map[any]any, acc []any) []any {
	if (k1s == nil) {
		return acc
	} else {
		k := alHead(k1s)
		if ((!(alTruthy(xaAirOptLcaHasP(k, k2)))) || alHas(seen, k)) {
			return xaAirOptPmapInterDelta(alTail(k1s), k2, seen, m1, m2, acc)
		} else {
			h1 := xaSbGet(k, m1)
			h2 := xaSbGet(k, m2)
			if ((!(h1 == nil)) && (!(h2 == nil)) && alEqual(alTail(h1), alTail(h2))) {
				return xaAirOptPmapInterDelta(
					alTail(k1s),
					k2,
					alPut(seen, k, true),
					m1,
					m2,
					xaAirOptPmapPut(acc, k, alTail(h1)),
				)
			} else {
				return xaAirOptPmapInterDelta(alTail(k1s), k2, alPut(seen, k, true), m1, m2, acc)
			}
		}
	}
}

// Intersects two scalar maps via unordered `map-fold` over `m1` when LCA fallback triggers.
// local
func xaAirOptPmapInterFold(m1 map[any]any, m2 map[any]any) []any {
	return alMapFold(func(acc any, k any, v1 any) any {
		h2 := xaSbGet(k, m2)
		if ((!(h2 == nil)) && alEqual(v1, alTail(h2))) {
			return xaAirOptPmapAdd(acc, k, v1)
		} else {
			return acc
		}
	}, xaAirOptPmapEmpty(), m1)
}

// Intersects two persistent-LCA scalar maps at a CFG join point.
func xaAirOptPmapInter(pm1 []any, pm2 []any) []any {
	if alEq(pm1, pm2) {
		return pm1
	} else {
		d1 := alVecRef(pm1, 2)
		d2 := alVecRef(pm2, 2)
		if ((d1 == 0) || (d2 == 0)) {
			return xaAirOptPmapEmpty()
		} else {
			m1 := alVecRef(pm1, 0)
			m2 := alVecRef(pm2, 0)
			if alEq(m1, m2) {
				return pm1
			} else {
				lca := xaAirOptLcaWalk(alVecRef(pm1, 1), d1, alVecRef(pm2, 1), d2, nil, nil, 0)
				if alTruthy(nth(0, lca)) {
					blog := nth(1, lca)
					bd := nth(2, lca)
					k1s := nth(3, lca)
					k2s := nth(4, lca)
					if ((k1s == nil) && alEq(blog, alVecRef(pm1, 1))) {
						return pm1
					} else if ((k2s == nil) && alEq(blog, alVecRef(pm2, 1))) {
						return pm2
					} else if ((k1s == nil) || (k2s == nil)) {
						if (blog == nil) {
							return xaAirOptPmapEmpty()
						} else {
							return []any{alVecRef(blog, 1), blog, bd}
						}
					} else if (alTail(k1s) == nil) {
						k := alHead(k1s)
						base := func() any { if (blog == nil) { return xaAirOptPmapEmpty() }; return []any{alVecRef(blog, 1), blog, bd} }()
						if alTruthy(xaAirOptLcaMemP(k, k2s)) {
							v1 := alGet(m1, k)
							if alEqual(v1, alGet(m2, k)) {
								return xaAirOptPmapAdd(base, k, v1)
							} else {
								return base
							}
						} else {
							return base
						}
					} else {
						return xaAirOptPmapInterDelta(
							k1s,
							xaAirOptLcaK2(k2s),
							map[any]any{},
							m1,
							m2,
							func() any { if (blog == nil) { return xaAirOptPmapEmpty() }; return []any{alVecRef(blog, 1), blog, bd} }(),
						)
					}
				} else {
					n1 := alLen(m1)
					n2 := alLen(m2)
					if ((n1 > xaAirOptJoinLimit()) || (n2 > xaAirOptJoinLimit())) {
						return xaAirOptPmapEmpty()
					} else if (n1 <= n2) {
						return xaAirOptPmapInterFold(m1, m2)
					} else {
						return xaAirOptPmapInterFold(m2, m1)
					}
				}
			}
		}
	}
}

// Generic operand substitution (subst maps vname -> operand)
// Transitively resolves a 'var operand through a substitution map (capped at 64 hops against cycles).
func xaAirOptSubstResolve(opnd any, subst any, steps any) any {
	if ((steps >= 64) || (!pairp(opnd)) || (!(alEq(alHead(opnd), alSym("var"))))) {
		return opnd
	} else {
		rep := alGet(subst, nth(1, opnd))
		if (rep == nil) {
			return opnd
		} else {
			return xaAirOptSubstResolve(rep, subst, alWrap((steps + 1)))
		}
	}
}

// Rewrites a target's edge arguments only when an actual copy substitution is present.
func xaAirOptSubstBlkref(opnd any, subst any) any {
	if (pairp(opnd) && alEq(alHead(opnd), alSym("blk-ref"))) {
		args := nth(2, opnd)
		nargs := xaAirOptSubstOpsIfChanged(args, args, subst)
		if alEq(args, nargs) {
			return opnd
		} else {
			return []any{alSym("blk-ref"), nth(1, opnd), nargs}
		}
	} else {
		return opnd
	}
}

// Rewrites a single operand ('var, 'blk-ref, or 'sw-arm) through a value-substitution map.
func xaAirOptSubstOp(opnd any, subst any) any {
	if (!pairp(opnd)) {
		return opnd
	} else {
		tag := alHead(opnd)
		if alEq(tag, alSym("var")) {
			return xaAirOptSubstResolve(opnd, subst, 0)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirOptSubstBlkref(opnd, subst)
		} else if alEq(tag, alSym("sw-arm")) {
			r0 := xaAirOptSubstBlkref(nth(2, opnd), subst)
			if alEq(r0, nth(2, opnd)) {
				return opnd
			} else {
				return []any{alSym("sw-arm"), nth(1, opnd), r0}
			}
		} else {
			return opnd
		}
	}
}

// Copies the known-unchanged prefix onto a reversed operand accumulator without looking up any substitutions.
// local
func xaAirOptSubstOpsPrefixRev(ops any, until any, acc any) any {
	if alEq(ops, until) {
		return acc
	} else {
		return xaAirOptSubstOpsPrefixRev(alTail(ops), until, alCons(alHead(ops), acc))
	}
}

// Reuses unchanged operands, copying the prefix only at the first replacement.
// local
func xaAirOptSubstOpsIfChanged(ops any, orig any, subst any) any {
	if (ops == nil) {
		return orig
	} else {
		op := alHead(ops)
		next := xaAirOptSubstOp(op, subst)
		if alEq(op, next) {
			return xaAirOptSubstOpsIfChanged(alTail(ops), orig, subst)
		} else {
			return xaAirOptSubstOps(alTail(ops), subst, alCons(next, xaAirOptSubstOpsPrefixRev(orig, ops, nil)))
		}
	}
}

// Applies operand substitution across an instruction or terminator operand list in order.
func xaAirOptSubstOps(ops any, subst any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptSubstOps(alTail(ops), subst, alCons(xaAirOptSubstOp(alHead(ops), subst), acc))
	}
}

// True when any `(C P)` term of a `len-lin` fact references a variable in `subst`.
// local
func xaAirOptSubstLlNeedP(terms any, subst any) any {
	if (terms == nil) {
		return nil
	} else if (pairp(alHead(terms)) && pairp(alTail(alHead(terms))) && alHas(subst, nth(1, alHead(terms)))) {
		return true
	} else {
		return xaAirOptSubstLlNeedP(alTail(terms), subst)
	}
}

// Rewrite `(C P)` terms of a `len-lin` fact through `subst`, returning `'drop` if any peer folds to a non-var.
// local
func xaAirOptSubstLlTerms(terms any, subst any, acc any) any {
	if (terms == nil) {
		return reverse(acc)
	} else {
		tm := alHead(terms)
		p := nth(1, tm)
		rep := func() any { if alHas(subst, p) { return xaAirOptSubstResolve([]any{alSym("var"), p}, subst, 0) }; return []any{alSym("var"), p} }()
		if (pairp(rep) && alEq(alHead(rep), alSym("var"))) {
			return xaAirOptSubstLlTerms(alTail(terms), subst, alCons([]any{nth(0, tm), alHead(alTail(rep))}, acc))
		} else {
			return alSym("drop")
		}
	}
}

// Checks whether any fact in a list is a `len-of` or `len-lin` referencing a variable in subst.
func xaAirOptSubstFactsNeedP(facts any, subst any) any {
	if (facts == nil) {
		return nil
	} else if (pairp(alHead(facts)) &&
		alEqual(alHead(alHead(facts)), "len-of") &&
		pairp(alTail(alHead(facts))) &&
		alHas(subst, nth(1, alHead(facts)))) {
		return true
	} else if (pairp(alHead(facts)) &&
		alEqual(alHead(alHead(facts)), "len-lin") &&
		pairp(alTail(alHead(facts))) &&
		alTruthy(xaAirOptSubstLlNeedP(alTail(alTail(alHead(facts))), subst))) {
		return true
	} else {
		return xaAirOptSubstFactsNeedP(alTail(facts), subst)
	}
}

// Rewrites `len-of` and `len-lin` peer references inside a fact list through subst (dropping non-var rewrites).
func xaAirOptSubstFacts(facts any, subst any, acc any) any {
	if (facts == nil) {
		return reverse(acc)
	} else {
		f := alHead(facts)
		if (pairp(f) && alEqual(alHead(f), "len-of") && pairp(alTail(f)) && alHas(subst, nth(1, f))) {
			rep := xaAirOptSubstResolve([]any{alSym("var"), nth(1, f)}, subst, 0)
			return xaAirOptSubstFacts(
				alTail(facts),
				subst,
				func() any { if (pairp(rep) && alEq(alHead(rep), alSym("var"))) { return alCons([]any{"len-of", alHead(alTail(rep))}, acc) }; return acc }(),
			)
		} else if (pairp(f) &&
			alEqual(alHead(f), "len-lin") &&
			pairp(alTail(f)) &&
			alTruthy(xaAirOptSubstLlNeedP(alTail(alTail(f)), subst))) {
			nts := xaAirOptSubstLlTerms(alTail(alTail(f)), subst, nil)
			return xaAirOptSubstFacts(
				alTail(facts),
				subst,
				func() any { if alEq(nts, alSym("drop")) { return acc }; return alCons(alCons("len-lin", alCons(nth(1, f), nts)), acc) }(),
			)
		} else {
			return xaAirOptSubstFacts(alTail(facts), subst, alCons(f, acc))
		}
	}
}

// Rewrites an instruction's operands and ("len-of" v) facts via a substitution map, keeping h.refine's first arg a 'var
// so verifier invariants hold when a refined value folds to a constant.
func xaAirOptSubstInst(ins any, subst any) any {
	if (alLen(subst) == 0) {
		return ins
	} else {
		args := xaAirInstArgs(ins)
		facts := xaAirInstFacts(ins)
		nargs := xaAirOptSubstOpsIfChanged(args, args, subst)
		nfacts := func() any { if (pairp(facts) && alTruthy(xaAirOptSubstFactsNeedP(facts, subst))) { return xaAirOptSubstFacts(facts, subst, nil) }; return facts }()
		if (alEq(nargs, args) && alEq(nfacts, facts)) {
			return ins
		} else {
			op := xaAirInstOp(ins)
			keptArgs := func() any {
				if ((!(alEq(args, nargs))) &&
					pairp(nargs) &&
					(alEqual(op, "h.refine") || alEq(op, alSym("h.refine"))) &&
					(!(alEq(xaAirVOpTag(alHead(nargs)), alSym("var"))))) {
					return alCons(alHead(args), alTail(nargs))
				} else {
					return nargs
				}
			}()
			return xaAirMkInst(xaAirInstDsts(ins), op, keptArgs, nfacts, xaAirInstSrc(ins), xaAirInstAttrs(ins))
		}
	}
}

// Applies operand substitution to every instruction in a block's instruction vector.
func xaAirOptSubstInstsLoop(insts any, i any, n any, subst any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirOptSubstInstsLoop(
			insts,
			alWrap((i + 1)),
			n,
			subst,
			alCons(xaAirOptSubstInst(alVecRef(insts, i), subst), acc),
		)
	}
}

// Applies operand substitution to all operands and block-reference args of a block terminator.
func xaAirOptSubstTerm(term any, subst any) any {
	if ((term == nil) || (alLen(subst) == 0)) {
		return term
	} else {
		args := xaAirTermArgs(term)
		nargs := xaAirOptSubstOpsIfChanged(args, args, subst)
		if alEq(nargs, args) {
			return term
		} else {
			return xaAirMkTerm(xaAirTermOp(term), nargs, xaAirTermSrc(term), xaAirTermAttrs(term))
		}
	}
}

// Reuses unchanged instruction vectors without re-analyzing the unchanged prefix when an edit is found.
func xaAirOptSubstInstsIfChanged(insts []any, i int64, n int64, subst any) any {
	if (i >= n) {
		return insts
	} else {
		ins := alVecRef(insts, i)
		next := xaAirOptSubstInst(ins, subst)
		if alEq(ins, next) {
			return xaAirOptSubstInstsIfChanged(insts, alWrap((i + 1)), n, subst)
		} else {
			return xaAirOptSubstInstsLoop(
				insts,
				alWrap((i + 1)),
				n,
				subst,
				alCons(next, xaAirOptGvnPrefix(insts, 0, i, nil)),
			)
		}
	}
}

// True when some block parameter carries a `len-of` fact naming a substituted value.
func xaAirOptSubstParamsNeedP(ps any, subst any) any {
	if (ps == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		pairp(alTail(alTail(alHead(ps)))) &&
		alTruthy(xaAirOptSubstFactsNeedP(nth(2, alHead(ps)), subst))) {
		return true
	} else {
		return xaAirOptSubstParamsNeedP(alTail(ps), subst)
	}
}

// Block parameters with their `len-of` facts rewritten through subst (the same list when none needs it), so an
// eliminated or renamed referent never leaves a dangling parameter fact.
func xaAirOptSubstParams(ps any, subst any) any {
	if (!(alTruthy(xaAirOptSubstParamsNeedP(ps, subst)))) {
		return ps
	} else {
		return xaAirOptSubstParamsLoop(ps, subst, nil)
	}
}

// Tail-recursive list loop backing xa-air-opt-subst-params.
func xaAirOptSubstParamsLoop(ps any, subst any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaAirOptSubstParamsLoop(
			alTail(ps),
			subst,
			alCons(func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return []any{nth(0, p), nth(1, p), xaAirOptSubstFacts(nth(2, p), subst, nil)} }; return p }(), acc),
		)
	}
}

// Finalizes deferred copy/elision substitutions across every instruction, terminator and block-parameter `len-of`
// fact in a block vector.
func xaAirOptApplySubstBlks(blocks any, b any, nb any, subst any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		ninsts := xaAirOptSubstInstsIfChanged(insts, 0, alLen(insts), subst)
		nterm := xaAirOptSubstTerm(term, subst)
		params := xaAirBlkParams(blk)
		nparams := xaAirOptSubstParams(params, subst)
		nblk := func() any { if (alEq(ninsts, insts) && alEq(nterm, term) && alEq(nparams, params)) { return blk }; return xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), nparams, ninsts, nterm, xaAirBlkAttrs(blk)) }()
		return xaAirOptApplySubstBlks(blocks, alWrap((b + 1)), nb, subst, alCons(nblk, acc))
	}
}

// Copies all entries of `src` (key list `ks`) into a fresh unique `!map` `dst`.
// !unique: dst: !map, -> !map
func xaAirCopyToUmap(ks any, src any, dst map[any]any) map[any]any {
	if (ks == nil) {
		return dst
	} else {
		return xaAirCopyToUmap(alTail(ks), src, alPut(dst, alHead(ks), alGet(src, alHead(ks))))
	}
}

// Unified in-place `!map` builder for `xa-air-opt-rebuild-blks-loop` and `xa-air-opt-rebuild-vt-loop` (`full-p`:
// renumber blocks + build `blkidx`, else check `bid == b` and return `(valtbl valord)` or `nil`).
// local
// !unique: valtbl: !map, blkidx: !map
func xaAirOptRebuildU(blocks []any, b int64, nb int64, fullP any, blkAcc any, bparams any, curB int64, insts any, i int64, ni int64, dsts any, iop any, ifacts any, valtbl map[any]any, valordRev any, vid int64, blkidx map[any]any) any {
	if pairp(dsts) {
		d := alHead(dsts)
		return xaAirOptRebuildU(
			blocks,
			b,
			nb,
			fullP,
			blkAcc,
			nil,
			curB,
			insts,
			i,
			ni,
			alTail(dsts),
			iop,
			ifacts,
			alPut(valtbl, alHead(d), []any{vid, alHead(alTail(d)), ifacts, curB, alWrap((i - 1)), iop}),
			alCons(alHead(d), valordRev),
			alWrap((vid + 1)),
			blkidx,
		)
	} else if pairp(bparams) {
		p := alHead(bparams)
		return xaAirOptRebuildU(
			blocks,
			b,
			nb,
			fullP,
			blkAcc,
			alTail(bparams),
			curB,
			insts,
			i,
			ni,
			nil,
			nil,
			nil,
			alPut(valtbl, alHead(p), []any{vid, alHead(alTail(p)), nth(2, p), curB, -1, "param"}),
			alCons(alHead(p), valordRev),
			alWrap((vid + 1)),
			blkidx,
		)
	} else if (i < ni) {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (ds == nil) {
			return xaAirOptRebuildU(
				blocks,
				b,
				nb,
				fullP,
				blkAcc,
				nil,
				curB,
				insts,
				alWrap((i + 1)),
				ni,
				nil,
				nil,
				nil,
				valtbl,
				valordRev,
				vid,
				blkidx,
			)
		} else {
			op := xaAirInstOp(ins)
			facts := xaAirInstFacts(ins)
			d0 := alHead(ds)
			if (alTail(ds) == nil) {
				return xaAirOptRebuildU(
					blocks,
					b,
					nb,
					fullP,
					blkAcc,
					nil,
					curB,
					insts,
					alWrap((i + 1)),
					ni,
					nil,
					nil,
					nil,
					alPut(valtbl, alHead(d0), []any{vid, alHead(alTail(d0)), facts, curB, i, op}),
					alCons(alHead(d0), valordRev),
					alWrap((vid + 1)),
					blkidx,
				)
			} else {
				return xaAirOptRebuildU(
					blocks,
					b,
					nb,
					fullP,
					blkAcc,
					nil,
					curB,
					insts,
					alWrap((i + 1)),
					ni,
					ds,
					op,
					facts,
					valtbl,
					valordRev,
					vid,
					blkidx,
				)
			}
		}
	} else if (b >= nb) {
		if alTruthy(fullP) {
			return []any{xaAirListToVec(reverse(blkAcc)), valtbl, reverse(valordRev), blkidx}
		} else {
			return []any{valtbl, reverse(valordRev)}
		}
	} else {
		blk0 := alVecRef(blocks, b)
		bid := xaAirBlkId(blk0)
		if ((!alTruthy(fullP)) && (!(alEqual(bid, b)))) {
			return nil
		} else {
			bname := xaAirBlkName(blk0)
			bps := xaAirBlkParams(blk0)
			is := xaAirBlkInsts(blk0)
			nblk := func() any { if ((!alTruthy(fullP)) || (bid == b)) { return blk0 }; return xaAirMkBlk(b, bname, bps, is, xaAirBlkTerm(blk0), xaAirBlkAttrs(blk0)) }()
			return xaAirOptRebuildU(
				blocks,
				alWrap((b + 1)),
				nb,
				fullP,
				func() any { if alTruthy(fullP) { return alCons(nblk, blkAcc) }; return nil }(),
				bps,
				b,
				is,
				0,
				alLen(is),
				nil,
				nil,
				nil,
				valtbl,
				valordRev,
				vid,
				func() any { if alTruthy(fullP) { return alPut(blkidx, bname, b) }; return blkidx }(),
			)
		}
	}
}

// Renumbers blocks contiguously from 0 while rebuilding blkidx, valtbl, and valord.
func xaAirOptRebuildBlksLoop(blocks any, b any, nb any, blkAcc any, valtbl any, valordRev any, vid any, blkidx any) any {
	return xaAirOptRebuildU(
		blocks,
		b,
		nb,
		true,
		blkAcc,
		nil,
		b,
		nil,
		0,
		0,
		nil,
		nil,
		nil,
		func() any { if (alLen(valtbl) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(valtbl), valtbl, map[any]any{}) }(),
		valordRev,
		vid,
		func() any { if (alLen(blkidx) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(blkidx), blkidx, map[any]any{}) }(),
	)
}

// Reconstructs an AIR function record with fresh valtbl, valord, and blkidx after IR rewrites.
func xaAirOptRebuildFn(fn any, blocks any) any {
	bi := xaAirOptRebuildU(
		blocks,
		0,
		alLen(blocks),
		true,
		nil,
		nil,
		0,
		nil,
		0,
		0,
		nil,
		nil,
		nil,
		map[any]any{},
		nil,
		0,
		map[any]any{},
	)
	return xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		xaAirFnRets(fn),
		xaAirFnEffects(fn),
		xaAirFnCaps(fn),
		nth(0, bi),
		nth(1, bi),
		nth(2, bi),
		nth(3, bi),
		xaAirFnAttrs(fn),
	)
}

// The valtbl and valord walk of xa-air-opt-rebuild-blks-loop for blocks already numbered by position; returns
// `(valtbl valord)`, or nil as soon as a block's id differs from its index.
func xaAirOptRebuildVtLoop(blocks any, b int64, nb int64, valtbl any, valordRev any, vid int64) any {
	return xaAirOptRebuildU(
		blocks,
		b,
		nb,
		nil,
		nil,
		nil,
		b,
		nil,
		0,
		0,
		nil,
		nil,
		nil,
		func() any { if (alLen(valtbl) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(valtbl), valtbl, map[any]any{}) }(),
		valordRev,
		vid,
		map[any]any{},
	)
}

// xa-air-opt-rebuild-fn for blocks whose `blkidx` (name -> index) is already known, as after pruning: rebuilds only
// valtbl and valord, falling back to the full rebuild when a block id does not match its position.
func xaAirOptRebuildFnBi(fn any, blocks any, blkidx any) any {
	vr := xaAirOptRebuildU(
		blocks,
		0,
		alLen(blocks),
		nil,
		nil,
		nil,
		0,
		nil,
		0,
		0,
		nil,
		nil,
		nil,
		map[any]any{},
		nil,
		0,
		map[any]any{},
	)
	if (vr == nil) {
		return xaAirOptRebuildFn(fn, blocks)
	} else {
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			blocks,
			nth(0, vr),
			nth(1, vr),
			blkidx,
			xaAirFnAttrs(fn),
		)
	}
}

// Fast RPO-only CFG helper (skips preds, in-edges, htargets, and idom)
// Fast fixnum membership check over a short list of block IDs.
func xaAirOptIntInListP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == x) {
		return true
	} else {
		return xaAirOptIntInListP(x, alTail(xs))
	}
}

// Populates a hash set from a list of block IDs when a block exceeds the linear dedup threshold.
func xaAirOptIntsToMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaAirOptIntsToMap(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Scans terminator or h.catch.enter operands for blk-ref and sw-arm targets, deduplicating in first-seen order.
func xaAirOptBlkSuccsArgs(args any, blkidx any, acc any, seen any, cnt any) any {
	if (args == nil) {
		return []any{acc, seen, cnt}
	} else {
		a := alHead(args)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		bid := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return alGet(blkidx, nth(1, a))
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, a)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					return alGet(blkidx, nth(1, bref))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (bid == nil) {
			return xaAirOptBlkSuccsArgs(alTail(args), blkidx, acc, seen, cnt)
		} else if (seen == nil) {
			if alTruthy(xaAirOptIntInListP(bid, acc)) {
				return xaAirOptBlkSuccsArgs(alTail(args), blkidx, acc, nil, cnt)
			} else {
				nacc := alCons(bid, acc)
				ncnt := alWrap((cnt + 1))
				nseen := func() any { if (ncnt >= 8) { return xaAirOptIntsToMap(nacc, map[any]any{}) }; return nil }()
				return xaAirOptBlkSuccsArgs(alTail(args), blkidx, nacc, nseen, ncnt)
			}
		} else if alHas(seen, bid) {
			return xaAirOptBlkSuccsArgs(alTail(args), blkidx, acc, seen, cnt)
		} else {
			return xaAirOptBlkSuccsArgs(
				alTail(args),
				blkidx,
				alCons(bid, acc),
				alPut(seen, bid, true),
				alWrap((cnt + 1)),
			)
		}
	}
}

// Scans block instructions for h.catch.enter and h.case targets without allocating per-block maps.
func xaAirOptBlkSuccsInsts(insts any, i any, n any, blkidx any, acc any, seen any, cnt any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		if (alEqual(op, "h.catch.enter") ||
			alEq(op, alSym("h.catch.enter")) ||
			alEqual(op, "h.case") ||
			alEq(op, alSym("h.case"))) {
			res := xaAirOptBlkSuccsArgs(xaAirInstArgs(ins), blkidx, acc, seen, cnt)
			return xaAirOptBlkSuccsInsts(insts, alWrap((i + 1)), n, blkidx, nth(0, res), nth(1, res), nth(2, res))
		} else {
			return xaAirOptBlkSuccsInsts(insts, alWrap((i + 1)), n, blkidx, acc, seen, cnt)
		}
	}
}

// Checks whether any instruction in insts[i..n) is an h.case body-level dispatch.
// local
func xaAirOptInstsHasHcaseP(insts []any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		op := xaAirInstOp(alVecRef(insts, i))
		if (alEqual(op, "h.case") || alEq(op, alSym("h.case"))) {
			return true
		} else {
			return xaAirOptInstsHasHcaseP(insts, alWrap((i + 1)), n)
		}
	}
}

// Checks whether any block in `rpo` contains an h.case instruction whose arm targets must remain live.
func xaAirOptRpoHasHcaseP(rpo any, blocks []any) bool {
	if (rpo == nil) {
		return nil
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		if alTruthy(xaAirOptInstsHasHcaseP(insts, 0, alLen(insts))) {
			return true
		} else {
			return xaAirOptRpoHasHcaseP(alTail(rpo), blocks)
		}
	}
}

// True for a packed `f64` / `f32` vector setter routine (in place or copying): it reads only the `f64` payload of its
// lane value (the third argument) and stores it raw.
func xaAirOptFsetRtP(rtn any) any {
	return (alEqual(rtn, "rt_fbip_f64_vec_set") ||
		alEqual(rtn, "rt_b_f64_vec_set") ||
		alEqual(rtn, "rt_fbip_f32_vec_set") ||
		alEqual(rtn, "rt_b_f32_vec_set") ||
		alEqual(rtn, "rt_ffi_write_f64") ||
		alEqual(rtn, "rt_ffi_write_f32"))
}

// The set `ok` of value names plus every `val` parameter of a reachable non-entry block that each reachable incoming
// terminator edge feeds a name of the result: the greatest fixpoint over the reachable parameter graph, so a
// loop-carried parameter fed only by itself and `ok` names joins it while unreachable blocks and dead cycles never do.
// `bps` maps block names to parameter lists. A function with an `h.case` or `h.catch.enter` (whose targets take values
// outside terminator edges) or a `handler` block gets `ok` unchanged.
func xaAirOptEdgeFedParams(blocks any, nb any, bps any, ok any) any {
	if ((nb <= 1) ||
		alTruthy(xaAirOptEfpBailP(blocks, 0, nb)) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb))) {
		return ok
	} else {
		rpo := xaAirOptRpoDense(blocks, xaAirOptEfpBidx(blocks, 0, nb, map[any]any{}), nil, nil)
		cs := xaAirOptEfpCands(rpo, blocks, ok, map[any]any{})
		if (alLen(cs) == 0) {
			return ok
		} else {
			inc := xaAirOptEfpIncoming(rpo, blocks, bps, map[any]any{})
			return xaAirOptEfpMerge(mapKeys(cs), xaAirOptEfpFix(mapKeys(cs), cs, inc, ok, nil), ok)
		}
	}
}

// Block-name to index map over `blocks` from `b` to `nb`.
// local
func xaAirOptEfpBidx(blocks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptEfpBidx(blocks, alWrap((b + 1)), nb, alPut(acc, xaAirBlkName(alVecRef(blocks, b)), b))
	}
}

// True when a block of `blocks` from `b` holds an `h.case` or `h.catch.enter`.
// local
func xaAirOptEfpBailP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(func() any {
		ins := xaAirBlkInsts(alVecRef(blocks, b))
		return alOr(
			xaAirOptInstsHasHcaseP(ins, 0, alLen(ins)),
			func() any {
				return xaAirOptEfpCatchP(ins, 0)
			},
		)
	}()) {
		return true
	} else {
		return xaAirOptEfpBailP(blocks, alWrap((b + 1)), nb)
	}
}

// True when an instruction of `ins` from `i` is an `h.catch.enter`.
// local
func xaAirOptEfpCatchP(ins any, i any) any {
	if (i >= alLen(ins)) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(alVecRef(ins, i))), "h.catch.enter") {
		return true
	} else {
		return xaAirOptEfpCatchP(ins, alWrap((i + 1)))
	}
}

// The `val` parameters of reachable non-entry blocks in `rpo` not in `ok`, as a set.
// local
func xaAirOptEfpCands(rpo any, blocks any, ok any, acc any) any {
	if (rpo == nil) {
		return acc
	} else if (alHead(rpo) == 0) {
		return xaAirOptEfpCands(alTail(rpo), blocks, ok, acc)
	} else {
		return xaAirOptEfpCands(
			alTail(rpo),
			blocks,
			ok,
			xaAirOptEfpCandPs(xaAirBlkParams(alVecRef(blocks, alHead(rpo))), ok, acc),
		)
	}
}

// xa-air-opt-efp-cands over one parameter list.
// local
func xaAirOptEfpCandPs(ps any, ok any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (alEqual(alStr(nth(1, alHead(ps))), "val") && (!(alHas(ok, nth(0, alHead(ps)))))) {
		return xaAirOptEfpCandPs(alTail(ps), ok, alPut(acc, nth(0, alHead(ps)), true))
	} else {
		return xaAirOptEfpCandPs(alTail(ps), ok, acc)
	}
}

// Map of each parameter to the operands the terminator edges of reachable blocks `rpo` pass it (`bps`: block parameters).
// local
func xaAirOptEfpIncoming(rpo any, blocks any, bps any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		term := xaAirBlkTerm(alVecRef(blocks, alHead(rpo)))
		return xaAirOptEfpIncoming(
			alTail(rpo),
			blocks,
			bps,
			func() any { if (term == nil) { return acc }; return xaAirOptEfpOps(xaAirTermArgs(term), bps, acc) }(),
		)
	}
}

// Adds the edges of a terminator operand list `ops` (`blk-ref`, also inside `sw-arm`) to the incoming map `acc`.
// local
func xaAirOptEfpOps(ops any, bps any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		o := alHead(ops)
		if (pairp(o) && alEq(alHead(o), alSym("blk-ref"))) {
			return xaAirOptEfpOps(alTail(ops), bps, xaAirOptEfpEdge(nth(2, o), alGet(bps, nth(1, o)), acc))
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirOptEfpOps(alCons(nth(2, o), alTail(ops)), bps, acc)
		} else {
			return xaAirOptEfpOps(alTail(ops), bps, acc)
		}
	}
}

// Adds each edge argument of `args` to the incoming operands of its parameter in `ps`; a parameter left without an
// argument gets a nil operand, which no name matches.
// local
func xaAirOptEfpEdge(args any, ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		p := nth(0, alHead(ps))
		return xaAirOptEfpEdge(
			func() any { if pairp(args) { return alTail(args) }; return nil }(),
			alTail(ps),
			alPut(acc, p, alCons(func() any { if pairp(args) { return alHead(args) }; return nil }(), alGet(acc, p))),
		)
	}
}

// True when every operand of `ops` is a variable named in `ok` or in the candidate set `cs`.
// local
func xaAirOptEfpAllP(ops any, cs any, ok any) any {
	if (ops == nil) {
		return true
	} else if (pairp(alHead(ops)) &&
		alEq(alHead(alHead(ops)), alSym("var")) &&
		(alHas(ok, nth(1, alHead(ops))) || alHas(cs, nth(1, alHead(ops))))) {
		return xaAirOptEfpAllP(alTail(ops), cs, ok)
	} else {
		return nil
	}
}

// Greatest fixpoint: drops from `cs` each candidate of `ks` without incoming edges or with an incoming operand outside
// `ok` and `cs`, rescanning until a pass drops nothing (`chg`). Returns the final candidate set.
// local
func xaAirOptEfpFix(ks any, cs any, inc any, ok any, chg any) any {
	if (ks == nil) {
		if alTruthy(chg) {
			return xaAirOptEfpFix(mapKeys(cs), cs, inc, ok, nil)
		} else {
			return cs
		}
	} else if alTruthy(func() any {
		ops := alGet(inc, alHead(ks))
		return alAnd(pairp(ops), func() any { return xaAirOptEfpAllP(ops, cs, ok) })
	}()) {
		return xaAirOptEfpFix(alTail(ks), cs, inc, ok, chg)
	} else {
		return xaAirOptEfpFix(alTail(ks), alDel(cs, alHead(ks)), inc, ok, true)
	}
}

// `ok` plus the names of `ks` that the final candidate set `cs` holds.
// local
func xaAirOptEfpMerge(ks any, cs any, ok any) any {
	if (ks == nil) {
		return ok
	} else if alHas(cs, alHead(ks)) {
		return xaAirOptEfpMerge(alTail(ks), cs, alPut(ok, alHead(ks), true))
	} else {
		return xaAirOptEfpMerge(alTail(ks), cs, ok)
	}
}

// Checks in O(B) whether any block carries the "handler" attribute (required for h.catch.enter targets).
func xaAirOptHasHandlerP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else if alTruthy(xaAirOptTagsHasP(xaAirBlkAttrs(alVecRef(blocks, b)), "handler")) {
		return true
	} else {
		return xaAirOptHasHandlerP(blocks, alWrap((b + 1)), nb)
	}
}

// Successor IDs of terminator operands with at most two distinct `blk-ref` targets (the `jump` / `br` shapes),
// exactly as xa-air-opt-blk-succs-args lists them, without its bookkeeping tuple; 'slow for a `sw-arm` or a third
// distinct target.
func xaAirOptBlkSuccs2(args any, blkidx any, s1 any, s2 any) any {
	if (args == nil) {
		if (s1 == nil) {
			return nil
		} else if (s2 == nil) {
			return []any{s1}
		} else {
			return []any{s1, s2}
		}
	} else {
		a := alHead(args)
		tag := func() any { if pairp(a) { return alHead(a) }; return nil }()
		if alEq(tag, alSym("blk-ref")) {
			bid := alGet(blkidx, nth(1, a))
			if (bid == nil) {
				return xaAirOptBlkSuccs2(alTail(args), blkidx, s1, s2)
			} else if (s1 == nil) {
				return xaAirOptBlkSuccs2(alTail(args), blkidx, bid, nil)
			} else if (bid == s1) {
				return xaAirOptBlkSuccs2(alTail(args), blkidx, s1, s2)
			} else if (s2 == nil) {
				return xaAirOptBlkSuccs2(alTail(args), blkidx, s1, bid)
			} else if (bid == s2) {
				return xaAirOptBlkSuccs2(alTail(args), blkidx, s1, s2)
			} else {
				return alSym("slow")
			}
		} else if alEq(tag, alSym("sw-arm")) {
			return alSym("slow")
		} else {
			return xaAirOptBlkSuccs2(alTail(args), blkidx, s1, s2)
		}
	}
}

// Collects a block's deduplicated successor IDs from its terminator and (only when scan-insts-p) h.catch.enter ops.
func xaAirOptBlkSuccsOpt(blk any, blkidx any, scanInstsP any) any {
	term := func() any { if alTruthy(scanInstsP) { return nil }; return xaAirBlkTerm(blk) }()
	fast := func() any { if (alTruthy(scanInstsP) || (blkidx == nil) || (term == nil)) { return alSym("slow") }; return xaAirOptBlkSuccs2(xaAirTermArgs(term), blkidx, nil, nil) }()
	if (!(alEq(fast, alSym("slow")))) {
		return fast
	} else {
		return xaAirOptBlkSuccsGen(blk, blkidx, scanInstsP)
	}
}

// General case of xa-air-opt-blk-succs-opt.
func xaAirOptBlkSuccsGen(blk any, blkidx any, scanInstsP any) any {
	if (blkidx == nil) {
		return nil
	} else {
		term := xaAirBlkTerm(blk)
		tres := func() any { if (term == nil) { return nil }; return xaAirOptBlkSuccsArgs(xaAirTermArgs(term), blkidx, nil, nil, 0) }()
		acc0 := func() any { if (tres == nil) { return nil }; return nth(0, tres) }()
		seen0 := func() any { if (tres == nil) { return nil }; return nth(1, tres) }()
		cnt0 := func() any { if (tres == nil) { return 0 }; return nth(2, tres) }()
		acc := func() any {
			if alTruthy(scanInstsP) {
				insts := xaAirBlkInsts(blk)
				return xaAirOptBlkSuccsInsts(insts, 0, alLen(insts), blkidx, acc0, seen0, cnt0)
			} else {
				return acc0
			}
		}()
		if ((acc == nil) || (alTail(acc) == nil)) {
			return acc
		} else {
			return reverse(acc)
		}
	}
}

// Collects a block's deduplicated successor IDs directly from its terminator and any h.catch.enter ops.
func xaAirOptBlkSuccs(blk any, blkidx any) any {
	return xaAirOptBlkSuccsOpt(blk, blkidx, true)
}

// Maps each reachable block ID in an RPO list to its 0-based RPO rank using direct map updates.
// !unique: m: !map, -> !map
func xaAirOptBuildRpoNum(rpo any, idx any, m map[any]any) map[any]any {
	if (rpo == nil) {
		return m
	} else {
		return xaAirOptBuildRpoNum(alTail(rpo), alWrap((idx + 1)), alPut(m, alHead(rpo), idx))
	}
}

// Fills a dense RPO rank table in place: slot `b` holds block `b`'s rank (-1 when unreachable) and the last slot the
// number of reachable blocks.
// local
// !unique: v: !i64-vec, -> !i64-vec
func xaAirOptRnFill(rpo any, idx int64, v []int64) []int64 {
	if (rpo == nil) {
		return i64VecSet(v, alWrap((alLen(v) - 1)), idx)
	} else {
		return xaAirOptRnFill(alTail(rpo), alWrap((idx + 1)), i64VecSet(v, alHead(rpo), idx))
	}
}

// RPO rank table of the reachable blocks `rpo` of an `nb`-block CFG: the dense table of xa-air-opt-rn-fill up to the
// dense cap, else the block -> rank map. Read it only through xa-air-opt-rn-get, -has and -count.
func xaAirOptRpoRank(rpo any, nb int64) any {
	if (nb <= xaAirOptDenseCap()) {
		return xaAirOptRnFill(rpo, 0, i64VecMake(alWrap((nb + 1)), -1))
	} else {
		return xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
	}
}

// RPO rank of block `b` in a rank table, or nil when `b` is unreachable or not a block of the table's CFG.
func xaAirOptRnGet(rn any, b any) any {
	if i64Vecp(rn) {
		if (numberp(b) && (b >= 0) && (b < alWrap((alLen(rn) - 1)))) {
			r := alVecRef(rn, b)
			if (r < 0) {
				return nil
			} else {
				return r
			}
		} else {
			return nil
		}
	} else {
		return alGet(rn, b)
	}
}

// True when block `b` is reachable in a rank table.
func xaAirOptRnHas(rn any, b any) any {
	if i64Vecp(rn) {
		return (!(xaAirOptRnGet(rn, b) == nil))
	} else {
		return alHas(rn, b)
	}
}

// Number of reachable blocks recorded in a rank table.
func xaAirOptRnCount(rn any) any {
	if i64Vecp(rn) {
		return alVecRef(rn, alWrap((alLen(rn) - 1)))
	} else {
		return alLen(rn)
	}
}

// The block -> rank map of a rank table, for consumers outside this module (dominator construction).
func xaAirOptRnMap(rpo any, rn any) any {
	if i64Vecp(rn) {
		return xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
	} else {
		return rn
	}
}

// Successor list of block `s`: computed from the block when `succs` is nil, else read from the precomputed table (a
// vector of successor lists indexed by block id, or a block -> successors map).
func xaAirOptSuccsAt(succs any, s any, blocks any, blkidx any, scanInstsP any) any {
	if (succs == nil) {
		return xaAirOptBlkSuccsOpt(alVecRef(blocks, s), blkidx, scanInstsP)
	} else if vecp(succs) {
		return alVecRef(succs, s)
	} else {
		return alGet(succs, s)
	}
}

// Iterative postorder DFS with dense visitation marks. The current cursor stays in arguments;
// a saved frame whose last successor is being visited needs only its block ID.
// local
// !unique: seen: !i64-vec
func xaAirOptRpoDfsDense(b any, edges any, parents any, seen []int64, post any, blocks any, blkidx any, scanInstsP any, succs any) any {
	if (edges == nil) {
		next := alCons(b, post)
		if (parents == nil) {
			return next
		} else {
			frame := alHead(parents)
			if pairp(frame) {
				return xaAirOptRpoDfsDense(
					alHead(frame),
					alTail(frame),
					alTail(parents),
					seen,
					next,
					blocks,
					blkidx,
					scanInstsP,
					succs,
				)
			} else {
				return xaAirOptRpoDfsDense(frame, nil, alTail(parents), seen, next, blocks, blkidx, scanInstsP, succs)
			}
		}
	} else {
		s := alHead(edges)
		more := alTail(edges)
		if (alVecRef(seen, s) == 0) {
			ss := xaAirOptSuccsAt(succs, s, blocks, blkidx, scanInstsP)
			return xaAirOptRpoDfsDense(
				s,
				ss,
				alCons(func() any { if (more == nil) { return b }; return alCons(b, more) }(), parents),
				i64VecSet(seen, s, 1),
				post,
				blocks,
				blkidx,
				scanInstsP,
				succs,
			)
		} else {
			return xaAirOptRpoDfsDense(b, more, parents, seen, post, blocks, blkidx, scanInstsP, succs)
		}
	}
}

// For large CFGs, build a sparse successor table instead of copying a large visitation vector in Stage 0.
// local
func xaAirOptRpoSuccs(blocks any, b any, nb any, blkidx any, scanInstsP any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		ss := xaAirOptBlkSuccsOpt(alVecRef(blocks, b), blkidx, scanInstsP)
		return xaAirOptRpoSuccs(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			scanInstsP,
			func() any { if (ss == nil) { return acc }; return alPut(acc, b, ss) }(),
		)
	}
}

// Largest block or value count given a dense in-place `!i64-vec` scratch table: 4000 slots (32000 bytes) stay below the
// 32 KiB young-generation object limit, and bound the whole-vector copy each `i64-vec-set` makes in the Stage-0 VM.
func xaAirOptDenseCap() int64 {
	return 4000
}

// Start RPO at entry, with bounded dense scratch space and a sparse fallback for larger CFGs.
func xaAirOptRpoDense(blocks any, blkidx any, scanInstsP any, succs any) any {
	nb := alLen(blocks)
	if (nb <= 0) {
		return nil
	} else {
		s0 := xaAirOptSuccsAt(succs, 0, blocks, blkidx, scanInstsP)
		if (s0 == nil) {
			return []any{0}
		} else if (nb <= xaAirOptDenseCap()) {
			return xaAirOptRpoDfsDense(
				0,
				s0,
				nil,
				i64VecSet(i64VecMake(nb, 0), 0, 1),
				nil,
				blocks,
				blkidx,
				scanInstsP,
				succs,
			)
		} else {
			sm := func() any { if (succs == nil) { return xaAirOptRpoSuccs(blocks, 1, nb, blkidx, scanInstsP, alPut(map[any]any{}, 0, s0)) }; return succs }()
			return xaAirVDfsRpoLoop([]any{alCons(0, s0)}, alPut(map[any]any{}, 0, true), nil, sm)
		}
	}
}

// Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0, skipping instruction scans when no handler exists.
func xaAirOptBlksRpoOpt(blocks any, blkidx any, hasHnd any) any {
	rpo := xaAirOptRpoDense(blocks, blkidx, hasHnd, nil)
	return alCons(rpo, xaAirOptRpoRank(rpo, alLen(blocks)))
}

// Computes reachable RPO ordering and block-to-RPO-rank map from entry block 0 without full CFG/idom.
func xaAirOptBlksRpo(blocks any, blkidx any) any {
	hasHnd := xaAirOptHasHandlerP(blocks, 0, alLen(blocks))
	return xaAirOptBlksRpoOpt(blocks, blkidx, hasHnd)
}

// Returns the reachable RPO block list and RPO rank map for an AIR function.
func xaAirOptFnRpo(fn any) any {
	return xaAirOptBlksRpo(xaAirFnBlocks(fn), xaAirFnBlkidx(fn))
}

// Builds full CFG tables (succs, preds, in-edges), reachable RPO order, and immediate dominators.
func xaAirOptBlksCfgRpo(blocks any, blkidx any) any {
	nb := alLen(blocks)
	cfg := xaAirVBuildCfgLoop(
		blocks,
		0,
		nb,
		blkidx,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	succsM := nth(1, cfg)
	predsM := nth(2, cfg)
	s0 := alGet(succsM, 0)
	rpo := xaAirVDfsRpoLoop([]any{alCons(0, s0)}, alPut(map[any]any{}, 0, true), nil, succsM)
	rpoNum := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
	idom := xaAirVComputeIdomLoop(rpo, predsM, alPut(map[any]any{}, 0, 0), rpoNum)
	return []any{cfg, rpo, rpoNum, idom}
}

// Successor-list vector and predecessor map of blocks `b` down to 0 using `!map`, skipping catch scans without handlers.
// !unique: predsM: !map
func xaAirOptPriLoop(blocks any, b int64, blkidx any, hasHnd any, succAcc any, predsM map[any]any) any {
	if (b < 0) {
		return alCons(xaAirListToVec(succAcc), predsM)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		alledges := func() any {
			if alTruthy(hasHnd) {
				insts := xaAirBlkInsts(blk)
				cres := xaAirVCatchEdgesInsts(insts, 0, xaAirVNinsts(insts), blkidx, nil, nil)
				if (cres == nil) {
					return tedges
				} else {
					return xaAppendFast(tedges, alHead(cres))
				}
			} else {
				return tedges
			}
		}()
		succs := xaAirVEdgesToSuccs(alledges, nil)
		return xaAirOptPriLoop(
			blocks,
			alWrap((b - 1)),
			blkidx,
			hasHnd,
			alCons(succs, succAcc),
			xaAirOptAddPredsU(b, succs, predsM),
		)
	}
}

// `(preds-m rpo idom)` of xa-air-opt-blks-cfg-rpo (its `(nth 2 (nth 0 r))`, `(nth 1 r)` and `(nth 3 r)`), without the
// edge, incoming-edge and handler-target tables, and with a dense RPO walk up to the dense cap.
func xaAirOptBlksPri(blocks any, blkidx any) any {
	nb := alLen(blocks)
	if (nb > xaAirOptDenseCap()) {
		cr := xaAirOptBlksCfgRpo(blocks, blkidx)
		return []any{nth(2, nth(0, cr)), nth(1, cr), nth(3, cr)}
	} else {
		hasHnd := xaAirOptHasHandlerP(blocks, 0, nb)
		sp := xaAirOptPriLoop(blocks, alWrap((nb - 1)), blkidx, hasHnd, nil, map[any]any{})
		predsM := alTail(sp)
		rpo := xaAirOptRpoDense(blocks, blkidx, hasHnd, alHead(sp))
		idom := xaAirOptIdomDense(rpo, predsM, nb, xaAirOptRpoRank(rpo, nb))
		return []any{predsM, rpo, idom}
	}
}

// Returns full CFG, RPO, and immediate-dominator tables for an AIR function.
func xaAirOptFnCfgRpo(fn any) any {
	return xaAirOptBlksCfgRpo(xaAirFnBlocks(fn), xaAirFnBlkidx(fn))
}

// Remaps an RPO list of old block IDs through an old-to-new ID table (a map, or the dense table of
// xa-air-opt-idm-fill), dropping omitted blocks in O(B).
func xaAirOptRemapRpo(rpo any, idMap any, acc any) any {
	if (rpo == nil) {
		return reverse(acc)
	} else if i64Vecp(idMap) {
		nid := alVecRef(idMap, alHead(rpo))
		return xaAirOptRemapRpo(
			alTail(rpo),
			idMap,
			func() any { if (nid < 0) { return acc }; return alCons(nid, acc) }(),
		)
	} else {
		nid := alGet(idMap, alHead(rpo))
		return xaAirOptRemapRpo(
			alTail(rpo),
			idMap,
			func() any { if (nid == nil) { return acc }; return alCons(nid, acc) }(),
		)
	}
}

// Fills the dense old -> new block ID table of a compaction that keeps block 0 and every reachable block not in
// `absorbed` (nil for none), numbering kept blocks contiguously in index order; -1 marks a dropped block.
// local
// !unique: v: !i64-vec, -> !i64-vec
func xaAirOptIdmFill(b int64, nb int64, rpoNum any, absorbed any, next int64, v []int64) []int64 {
	if (b >= nb) {
		return v
	} else if (((b == 0) || alTruthy(xaAirOptRnHas(rpoNum, b))) &&
		((absorbed == nil) || (!(alHas(absorbed, b))))) {
		return xaAirOptIdmFill(
			alWrap((b + 1)),
			nb,
			rpoNum,
			absorbed,
			alWrap((next + 1)),
			i64VecSet(v, b, next),
		)
	} else {
		return xaAirOptIdmFill(alWrap((b + 1)), nb, rpoNum, absorbed, next, v)
	}
}

// Old -> new block ID table for a compaction (see xa-air-opt-idm-fill): dense up to the dense cap, else the map the
// renumbering loop built.
func xaAirOptIdmTable(nb int64, rpoNum any, absorbed any, idMap any) any {
	if (nb <= xaAirOptDenseCap()) {
		return xaAirOptIdmFill(0, nb, rpoNum, absorbed, 0, i64VecMake(nb, -1))
	} else {
		return idMap
	}
}

// Initial old -> new ID map of a renumbering loop: none when xa-air-opt-idm-table rebuilds a dense table afterwards.
func xaAirOptIdmInit(nb int64) any {
	if (nb <= xaAirOptDenseCap()) {
		return nil
	} else {
		return map[any]any{}
	}
}

// Retains entry block 0 and reachable blocks while renumbering contiguously and recording old-to-new IDs in one pass
// (only into a non-nil `id-map`).
func xaAirOptPruneRenumLoop(blocks any, b any, nb any, rpoNum any, nextId any, blkAcc any, blkidx any, idMap any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(blkAcc)), blkidx, idMap}
	} else if ((b == 0) || alTruthy(xaAirOptRnHas(rpoNum, b))) {
		blk0 := alVecRef(blocks, b)
		bname := xaAirBlkName(blk0)
		nblk := func() any {
			if (b == nextId) {
				return blk0
			} else {
				return xaAirMkBlk(
					nextId,
					bname,
					xaAirBlkParams(blk0),
					xaAirBlkInsts(blk0),
					xaAirBlkTerm(blk0),
					xaAirBlkAttrs(blk0),
				)
			}
		}()
		return xaAirOptPruneRenumLoop(
			blocks,
			alWrap((b + 1)),
			nb,
			rpoNum,
			alWrap((nextId + 1)),
			alCons(nblk, blkAcc),
			alPut(blkidx, bname, nextId),
			func() any { if (idMap == nil) { return nil }; return alPut(idMap, b, nextId) }(),
		)
	} else {
		return xaAirOptPruneRenumLoop(blocks, alWrap((b + 1)), nb, rpoNum, nextId, blkAcc, blkidx, idMap)
	}
}

// Drops CFG-unreachable blocks via RPO reachability and renumbers surviving blocks in-place, preserving mapped RPO.
func xaAirOptPruneUnreachableWithRpo(blocks any, blkidx any, rrOpt any) any {
	nb := alLen(blocks)
	if (nb <= 1) {
		return []any{blocks, blkidx, nil, func() any { if (nb == 1) { return []any{0} }; return nil }()}
	} else {
		rr0 := func() any { if (rrOpt == nil) { return xaAirOptBlksRpo(blocks, blkidx) }; return rrOpt }()
		rr := func() any { if ((xaAirOptRnCount(alTail(rr0)) < nb) && alTruthy(xaAirOptRpoHasHcaseP(alHead(rr0), blocks))) { return xaAirOptBlksRpoOpt(blocks, blkidx, true) }; return rr0 }()
		rpo := alHead(rr)
		rpoNum := alTail(rr)
		if (xaAirOptRnCount(rpoNum) == nb) {
			return []any{blocks, blkidx, nil, rpo}
		} else {
			pr := xaAirOptPruneRenumLoop(blocks, 0, nb, rpoNum, 0, nil, map[any]any{}, xaAirOptIdmInit(nb))
			nrpo := xaAirOptRemapRpo(rpo, xaAirOptIdmTable(nb, rpoNum, nil, nth(2, pr)), nil)
			return []any{nth(0, pr), nth(1, pr), true, nrpo}
		}
	}
}

// Prunes unreachable blocks without a precomputed RPO, returning `(blocks blkidx changed-p)`.
func xaAirOptPruneUnreachableCore(blocks any, blkidx any) any {
	pr := xaAirOptPruneUnreachableWithRpo(blocks, blkidx, nil)
	return []any{nth(0, pr), nth(1, pr), nth(2, pr)}
}

// Prunes unreachable blocks from an AIR function and rebuilds metadata when blocks are removed.
func xaAirOptPruneUnreachable(fn any) any {
	blocks := xaAirFnBlocks(fn)
	pr := xaAirOptPruneUnreachableCore(blocks, xaAirFnBlkidx(fn))
	if (nth(2, pr) == nil) {
		return fn
	} else {
		return xaAirOptRebuildFn(fn, nth(0, pr))
	}
}

// Effect-safe DCE (shared between H and L)
// Computes an instruction's effects using the descriptor already looked up by the caller.
func xaAirOptInstEffWithInfo(inst any, info []any) int64 {
	attrs := xaAirInstAttrs(inst)
	opEff := xaAirVOpEff(info)
	if (attrs == nil) {
		return opEff
	} else {
		return (opEff | alTail(xaAirVAttrEffMask(attrs, 0, nil)))
	}
}

// Computes base and explicit effects; unknown opcodes conservatively have every effect.
func xaAirOptInstEffMask(inst any) int64 {
	info := xaAirOpInfo(xaAirInstOp(inst))
	if (info == nil) {
		return 511
	} else {
		return xaAirOptInstEffWithInfo(inst, info)
	}
}

// Identifies scoping/tagging ops (l.tag, catch/arena enter/exit, h.fuel) that DCE must never remove.
func xaAirOptProtectedOpP(opstr string) bool {
	return (alEqual(opstr, "l.tag") ||
		alEqual(opstr, "h.catch.enter") ||
		alEqual(opstr, "h.catch.exit") ||
		alEqual(opstr, "h.arena.enter") ||
		alEqual(opstr, "h.arena.exit") ||
		alEqual(opstr, "h.fuel"))
}

// Fast-path predicate for 0-effect, non-protected AIR-H/AIR-L ops that DCE may drop when unused and unattributed.
func xaAirOptDcePureFastP(opstr any) any {
	if (alLen(opstr) < 3) {
		return nil
	} else {
		c0 := alAt(opstr, 0)
		c2 := alAt(opstr, 2)
		if (c0 == 104) {
			return (((c2 == 99) && alEqual(opstr, "h.const")) ||
				((c2 == 105) && alEqual(opstr, "h.is")) ||
				((c2 == 110) && alEqual(opstr, "h.null?")))
		} else if (!(c0 == 108)) {
			return nil
		} else if (c2 == 97) {
			return (alEqual(opstr, "l.add") || alEqual(opstr, "l.and"))
		} else if (c2 == 101) {
			return alEqual(opstr, "l.eq")
		} else if (c2 == 102) {
			return alEqual(opstr, "l.fix.word")
		} else if (c2 == 103) {
			return (alEqual(opstr, "l.gt") || alEqual(opstr, "l.ge"))
		} else if (c2 == 108) {
			return (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le"))
		} else if (c2 == 109) {
			return alEqual(opstr, "l.mul")
		} else if (c2 == 110) {
			return (alEqual(opstr, "l.ne") || alEqual(opstr, "l.neg") || alEqual(opstr, "l.not"))
		} else if (c2 == 111) {
			return alEqual(opstr, "l.or")
		} else if (c2 == 115) {
			return (alEqual(opstr, "l.sub") ||
				alEqual(opstr, "l.shl") ||
				alEqual(opstr, "l.shr") ||
				alEqual(opstr, "l.sar") ||
				alEqual(opstr, "l.select") ||
				alEqual(opstr, "l.sext"))
		} else if (c2 == 117) {
			return (alEqual(opstr, "l.ult") ||
				alEqual(opstr, "l.ule") ||
				alEqual(opstr, "l.ugt") ||
				alEqual(opstr, "l.uge"))
		} else if (c2 == 118) {
			return alEqual(opstr, "l.val.bits")
		} else if (c2 == 120) {
			return alEqual(opstr, "l.xor")
		} else if (c2 == 122) {
			return alEqual(opstr, "l.zext")
		} else {
			return nil
		}
	}
}

// Tests effects only after all destinations are known dead; retain every original DCE exclusion.
// local
func xaAirOptDceDeadEffectsP(inst any, single any) any {
	op := xaAirInstOp(inst)
	opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
	return alOr(
		alAnd(
			single,
			func() any {
				return alAnd((xaAirInstAttrs(inst) == nil), func() any { return xaAirOptDcePureFastP(opstr) })
			},
		),
		func() any {
			return ((!alTruthy(xaAirOptProtectedOpP(opstr))) && ((xaAirOptInstEffMask(inst) & 510) == 0))
		},
	)
}

// Checks whether an instruction is dead and effect-safe to drop: non-protected, no non-read
// effects (mask & 510 == 0), at least one destination, and zero remaining destination uses.
func xaAirOptDceDroppableP(inst any, usesM XaAirOptUseMap) bool {
	dsts := xaAirInstDsts(inst)
	if (dsts == nil) {
		return nil
	} else if (alTail(dsts) == nil) {
		return ((!(alHas(usesM, alHead(alHead(dsts))))) && alTruthy(xaAirOptDceDeadEffectsP(inst, true)))
	} else {
		return (alTruthy(xaAirOptAllDstsUnusedP(dsts, usesM)) && alTruthy(xaAirOptDceDeadEffectsP(inst, nil)))
	}
}

// Verifies that none of an instruction's destination SSA names appear in the live use-count map.
func xaAirOptAllDstsUnusedP(dsts []any, usesM XaAirOptUseMap) bool {
	if (dsts == nil) {
		return true
	} else if alHas(usesM, xaAirVDstName(alHead(dsts))) {
		return nil
	} else {
		return xaAirOptAllDstsUnusedP(alTail(dsts), usesM)
	}
}

// Counts uses directly from a worklist, without projecting a second list of SSA names.
func xaAirOptCountUsesOps(wl []any, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (wl == nil) {
		return usesM
	} else {
		op := alHead(wl)
		rem := alTail(wl)
		if (!pairp(op)) {
			return xaAirOptCountUsesOps(rem, usesM)
		} else {
			tag := alHead(op)
			if alEq(tag, alSym("var")) {
				v := alHead(alTail(op))
				c0 := alGet(usesM, v)
				return xaAirOptCountUsesOps(
					rem,
					alPut(usesM, v, func() any { if (c0 == nil) { return 1 }; return alWrap((c0 + 1)) }()),
				)
			} else if alEq(tag, alSym("blk-ref")) {
				args := nth(2, op)
				return xaAirOptCountUsesOps(
					func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
					usesM,
				)
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, op)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					args := nth(2, bref)
					return xaAirOptCountUsesOps(
						func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
						usesM,
					)
				} else {
					return xaAirOptCountUsesOps(rem, usesM)
				}
			} else {
				return xaAirOptCountUsesOps(rem, usesM)
			}
		}
	}
}

// Increments use counts in the live use-count map for each SSA variable referenced by an op.
func xaAirOptIncVarsUses(vars XaAirOptStrList, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (vars == nil) {
		return usesM
	} else {
		v := alHead(vars)
		c0 := alGet(usesM, v)
		c := func() any { if (c0 == nil) { return 1 }; return alWrap((c0 + 1)) }()
		return xaAirOptIncVarsUses(alTail(vars), alPut(usesM, v, c))
	}
}

// Decrements operand use counts when DCE drops an instruction, deleting entries that hit zero
// so newly dead upstream definitions are exposed within the same backward sweep.
func xaAirOptDecVarsUses(vars XaAirOptStrList, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (vars == nil) {
		return usesM
	} else {
		v := alHead(vars)
		c := alGet(usesM, v)
		if (c == nil) {
			return xaAirOptDecVarsUses(alTail(vars), usesM)
		} else {
			return xaAirOptDecVarsUses(
				alTail(vars),
				func() any { if (c <= 1) { return alDel(usesM, v) }; return alPut(usesM, v, alWrap((c - 1))) }(),
			)
		}
	}
}

// Accumulates SSA variable use counts across all instructions in a basic block without intermediate list allocation.
func xaAirOptCountUsesInsts(insts []any, i int64, n int64, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (i >= n) {
		return usesM
	} else {
		return xaAirOptCountUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaAirOptCountUsesOps(xaAirInstArgs(alVecRef(insts, i)), usesM),
		)
	}
}

// Computes whole-function SSA variable use counts across all instructions and terminators.
func xaAirOptCountUsesBlks(blocks []any, b int64, nb int64, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (b >= nb) {
		return usesM
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		u1 := xaAirOptCountUsesInsts(insts, 0, alLen(insts), usesM)
		u2 := func() any { if (term == nil) { return u1 }; return xaAirOptCountUsesOps(xaAirTermArgs(term), u1) }()
		return xaAirOptCountUsesBlks(blocks, alWrap((b + 1)), nb, u2)
	}
}

// Decrements SSA variable use counts directly from an operand worklist (descending into blk-ref and sw-arm args)
// without allocating an intermediate var list, deleting entries that hit zero to expose upstream dead ops immediately.
func xaAirOptDecUsesOps(wl []any, usesM XaAirOptUseMap) XaAirOptUseMap {
	if (wl == nil) {
		return usesM
	} else {
		op := alHead(wl)
		rem := alTail(wl)
		if (!pairp(op)) {
			return xaAirOptDecUsesOps(rem, usesM)
		} else {
			tag := alHead(op)
			if alEq(tag, alSym("var")) {
				v := alHead(alTail(op))
				c := alGet(usesM, v)
				if (c == nil) {
					return xaAirOptDecUsesOps(rem, usesM)
				} else {
					return xaAirOptDecUsesOps(
						rem,
						func() any { if (c <= 1) { return alDel(usesM, v) }; return alPut(usesM, v, alWrap((c - 1))) }(),
					)
				}
			} else if alEq(tag, alSym("blk-ref")) {
				args := nth(2, op)
				return xaAirOptDecUsesOps(
					func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
					usesM,
				)
			} else if alEq(tag, alSym("sw-arm")) {
				bref := nth(2, op)
				if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) {
					args := nth(2, bref)
					return xaAirOptDecUsesOps(
						func() any { if (rem == nil) { return args }; return xaRevPrepend(args, rem) }(),
						usesM,
					)
				} else {
					return xaAirOptDecUsesOps(rem, usesM)
				}
			} else {
				return xaAirOptDecUsesOps(rem, usesM)
			}
		}
	}
}

// Sweeps a block's instructions backwards, deleting dead effect-safe ops and updating use counts.
// Skips the untouched suffix until the first deletion, then builds only the shortened vector.
func xaAirOptDceFilterRev(insts []any, i int64, usesM XaAirOptUseMap, acc []any, changed bool) []any {
	if (i < 0) {
		return []any{
			func() any { if alTruthy(changed) { return xaAirListToVec(acc) }; return insts }(),
			usesM,
			changed,
		}
	} else {
		ins := alVecRef(insts, i)
		if alTruthy(xaAirOptDceDroppableP(ins, usesM)) {
			return xaAirOptDceFilterRev(
				insts,
				alWrap((i - 1)),
				xaAirOptDecUsesOps(xaAirInstArgs(ins), usesM),
				func() any { if alTruthy(changed) { return acc }; return xaAirOptDceCopySuffix(insts, alWrap((i + 1)), alWrap((alLen(insts) - 1)), nil) }(),
				true,
			)
		} else {
			return xaAirOptDceFilterRev(
				insts,
				alWrap((i - 1)),
				usesM,
				func() any { if alTruthy(changed) { return alCons(ins, acc) }; return nil }(),
				changed,
			)
		}
	}
}

// Copies the already-checked suffix only when a DCE deletion requires a new vector.
func xaAirOptDceCopySuffix(insts []any, start int64, i int64, acc []any) []any {
	if (i < start) {
		return acc
	} else {
		return xaAirOptDceCopySuffix(insts, start, alWrap((i - 1)), alCons(alVecRef(insts, i), acc))
	}
}

// Runs one reverse-RPO backward DCE sweep over blocks so cascading dead chains collapse in one pass.
func xaAirOptDceRevRpoBlks(revRpo XaAirOptIntList, blocks []any, usesM XaAirOptUseMap, blksM map[any]any, changed bool) []any {
	if (revRpo == nil) {
		return []any{blksM, usesM, changed}
	} else {
		b := alHead(revRpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		if (n == 0) {
			return xaAirOptDceRevRpoBlks(alTail(revRpo), blocks, usesM, blksM, changed)
		} else {
			fr := xaAirOptDceFilterRev(insts, alWrap((n - 1)), usesM, nil, nil)
			ninsts := nth(0, fr)
			uses1 := nth(1, fr)
			bchg := nth(2, fr)
			nblksM := func() any {
				if (bchg == nil) {
					return blksM
				} else {
					return alPut(blksM, b, xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						ninsts,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					))
				}
			}()
			return xaAirOptDceRevRpoBlks(
				alTail(revRpo),
				blocks,
				uses1,
				nblksM,
				alOr(changed, func() any { return bchg }),
			)
		}
	}
}

// Runs one backward DCE sweep in reverse block-index order, rebuilding the block vector directly.
func xaAirOptDceRevIdxBlks(blocks []any, b int64, usesM XaAirOptUseMap, acc []any, changed bool) AlPair {
	if (b < 0) {
		return alCons(xaAirListToVec(acc), changed)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		if (n == 0) {
			return xaAirOptDceRevIdxBlks(blocks, alWrap((b - 1)), usesM, alCons(blk, acc), changed)
		} else {
			fr := xaAirOptDceFilterRev(insts, alWrap((n - 1)), usesM, nil, nil)
			ninsts := nth(0, fr)
			uses1 := nth(1, fr)
			bchg := nth(2, fr)
			nblk := func() any {
				if (bchg == nil) {
					return blk
				} else {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						ninsts,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				}
			}()
			return xaAirOptDceRevIdxBlks(
				blocks,
				alWrap((b - 1)),
				uses1,
				alCons(nblk, acc),
				alOr(changed, func() any { return bchg }),
			)
		}
	}
}

// Iterates reverse-index DCE up to a fixed pass limit until reaching a fixed point.
func xaAirOptDceLoopSt(blocks []any, remIters int64, anyChanged bool) AlPair {
	if (remIters <= 0) {
		return alCons(blocks, anyChanged)
	} else {
		nb := alLen(blocks)
		usesM := xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{})
		pr := xaAirOptDceRevIdxBlks(blocks, alWrap((nb - 1)), usesM, nil, nil)
		if (alTail(pr) == nil) {
			return alCons(blocks, anyChanged)
		} else {
			return xaAirOptDceLoopSt(alHead(pr), alWrap((remIters - 1)), true)
		}
	}
}

// Runs bounded reverse-index DCE and returns only the resulting block vector.
func xaAirOptDceLoop(blocks []any, remIters int64) []any {
	return alHead(xaAirOptDceLoopSt(blocks, remIters, nil))
}

// Fact matching & disjointness helpers shared by AIR-H, GVN and AIR-L.
// Converts an AIR-H check kind name into its canonical fact form ("fix" or ("kind" k)).
func xaAirOptHKindToFact(k any) any {
	if alEqual(k, "fix") {
		return "fix"
	} else if (!(xaAirKindInfo(k) == nil)) {
		return []any{"kind", k}
	} else {
		return nil
	}
}

// Extracts the low-3-bit runtime value tag (0..7) implied by a single fact, or -1 if unknown.
func xaAirOptHFactTag(f any) any {
	if alEqual(f, "fix") {
		return 0
	} else if (pairp(f) && alEqual(alHead(f), "tag")) {
		return nth(1, f)
	} else if (pairp(f) && alEqual(alHead(f), "kind")) {
		ki := xaAirKindInfo(nth(1, f))
		if (ki == nil) {
			return -1
		} else {
			return nth(1, ki)
		}
	} else {
		return -1
	}
}

// Returns the first concrete runtime value tag implied by a fact list, or -1 if none.
func xaAirOptHFactsKnownTag(flist any) any {
	if (flist == nil) {
		return -1
	} else {
		tg := xaAirOptHFactTag(alHead(flist))
		if (tg >= 0) {
			return tg
		} else {
			return xaAirOptHFactsKnownTag(alTail(flist))
		}
	}
}

// Extracts the first explicit ("kind" k) entry from a fact list, or nil if absent.
func xaAirOptHFactsKnownKind(flist any) any {
	if (flist == nil) {
		return nil
	} else {
		f := alHead(flist)
		if (pairp(f) && alEqual(alHead(f), "kind")) {
			return nth(1, f)
		} else {
			return xaAirOptHFactsKnownKind(alTail(flist))
		}
	}
}

// Normalizes shorthand AIR-H kind aliases (str/sym/clo/struct) to canonical kind names.
func xaAirOptHKindNorm(k any) any {
	if alEqual(k, "str") {
		return "string"
	} else if alEqual(k, "sym") {
		return "symbol"
	} else if alEqual(k, "clo") {
		return "closure"
	} else if alEqual(k, "struct") {
		return "vec"
	} else {
		return k
	}
}

// Checks whether a kind belongs to the vec family (vec, raw-f64-struct, or raw-i64-struct).
func xaAirOptHVecSubkindP(k any) any {
	kn := xaAirOptHKindNorm(k)
	return (alEqual(kn, "vec") || alEqual(kn, "raw-f64-struct") || alEqual(kn, "raw-i64-struct"))
}

// Maps a normalized AIR-H kind name to its runtime 3-bit value tag, or -1 if union/unknown.
func xaAirOptHKindTag(k any) any {
	kn := xaAirOptHKindNorm(k)
	if alEqual(kn, "fix") {
		return 0
	} else if alEqual(kn, "nil") {
		return 7
	} else {
		ki := xaAirKindInfo(kn)
		if (ki == nil) {
			return -1
		} else {
			return nth(1, ki)
		}
	}
}

// Verifies that a kind name is recognized (concrete tag or number/list union) before claiming disjointness.
func xaAirOptHKnownKindP(k any) any {
	kn := xaAirOptHKindNorm(k)
	return (alEqual(kn, "number") || alEqual(kn, "list") || (xaAirOptHKindTag(kn) >= 0))
}

// Tests whether a proven kind satisfies a target kind check, respecting vec/list/number subkinds.
func xaAirOptHKindSatisfyP(kk any, kind any) any {
	k1 := xaAirOptHKindNorm(kk)
	k2 := xaAirOptHKindNorm(kind)
	if alEqual(k1, k2) {
		return true
	} else if alEqual(k2, "vec") {
		return xaAirOptHVecSubkindP(k1)
	} else if alEqual(k2, "list") {
		return (alEqual(k1, "pair") || alEqual(k1, "nil"))
	} else if alEqual(k2, "number") {
		return (alEqual(k1, "fix") || alEqual(k1, "bigint") || alEqual(k1, "f64"))
	} else {
		return nil
	}
}

// Tests whether a single proven fact ("fix", tag, or kind) entails a target kind check.
func xaAirOptHFactSatisfyP(f any, kind any) any {
	k2 := xaAirOptHKindNorm(kind)
	if alEqual(f, "fix") {
		return (alEqual(k2, "fix") || alEqual(k2, "number"))
	} else if (pairp(f) && alEqual(alHead(f), "tag")) {
		tg := nth(1, f)
		if (tg == 0) {
			return (alEqual(k2, "fix") || alEqual(k2, "number"))
		} else if (tg == 1) {
			return (alEqual(k2, "pair") || alEqual(k2, "list"))
		} else if (tg == 2) {
			return alEqual(k2, "string")
		} else if (tg == 3) {
			return alEqual(k2, "symbol")
		} else if (tg == 4) {
			return alEqual(k2, "closure")
		} else if (tg == 6) {
			return (alEqual(k2, "bigint") || alEqual(k2, "number"))
		} else if (tg == 7) {
			return (alEqual(k2, "list") || alEqual(k2, "nil"))
		} else {
			return nil
		}
	} else if (pairp(f) && alEqual(alHead(f), "kind")) {
		return xaAirOptHKindSatisfyP(nth(1, f), k2)
	} else {
		return nil
	}
}

// Checks if any fact on a value proves a target kind, enabling h.check elision and h.is true-folding.
func xaAirOptHFactsSatisfyP(flist any, kind any) any {
	if (flist == nil) {
		return nil
	} else if alTruthy(xaAirOptHFactSatisfyP(alHead(flist), kind)) {
		return true
	} else {
		return xaAirOptHFactsSatisfyP(alTail(flist), kind)
	}
}

// Tests whether two recognized AIR-H kinds are provably disjoint (handling union kinds and tag-5 subkinds)
// so h.is can safely fold to false.
func xaAirOptHKindDisjointP(kk any, kind any) any {
	k1 := xaAirOptHKindNorm(kk)
	k2 := xaAirOptHKindNorm(kind)
	if ((!alTruthy(xaAirOptHKnownKindP(k1))) || (!alTruthy(xaAirOptHKnownKindP(k2)))) {
		return nil
	} else if alEqual(k1, k2) {
		return nil
	} else if alEqual(k2, "vec") {
		return (!alTruthy(xaAirOptHVecSubkindP(k1)))
	} else if alEqual(k1, "vec") {
		return (!alTruthy(xaAirOptHVecSubkindP(k2)))
	} else if alEqual(k2, "number") {
		return (!(alEqual(k1, "fix") || alEqual(k1, "bigint") || alEqual(k1, "f64")))
	} else if alEqual(k1, "number") {
		return (!(alEqual(k2, "fix") || alEqual(k2, "bigint") || alEqual(k2, "f64")))
	} else if alEqual(k2, "list") {
		return (!(alEqual(k1, "pair") || alEqual(k1, "nil")))
	} else if alEqual(k1, "list") {
		return (!(alEqual(k2, "pair") || alEqual(k2, "nil")))
	} else {
		tg1 := xaAirOptHKindTag(k1)
		tg2 := xaAirOptHKindTag(k2)
		if ((tg1 < 0) || (tg2 < 0)) {
			return nil
		} else if (!(tg1 == tg2)) {
			return true
		} else if (tg1 == 5) {
			return (!(alEqual(k1, k2)))
		} else {
			return nil
		}
	}
}

// Tests whether a single fact rules out a queried kind while keeping generic tag-5 heap objects conservative.
func xaAirOptHFactDisjointP(f any, kind any) any {
	k2 := xaAirOptHKindNorm(kind)
	if alEqual(f, "fix") {
		return xaAirOptHKindDisjointP("fix", k2)
	} else if (pairp(f) && alEqual(alHead(f), "kind")) {
		return xaAirOptHKindDisjointP(nth(1, f), k2)
	} else if (pairp(f) && alEqual(alHead(f), "tag")) {
		tg := nth(1, f)
		if (tg == 0) {
			return xaAirOptHKindDisjointP("fix", k2)
		} else if (tg == 1) {
			return xaAirOptHKindDisjointP("pair", k2)
		} else if (tg == 2) {
			return xaAirOptHKindDisjointP("string", k2)
		} else if (tg == 3) {
			return xaAirOptHKindDisjointP("symbol", k2)
		} else if (tg == 4) {
			return xaAirOptHKindDisjointP("closure", k2)
		} else if (tg == 6) {
			return xaAirOptHKindDisjointP("bigint", k2)
		} else if (tg == 7) {
			return xaAirOptHKindDisjointP("nil", k2)
		} else if (tg == 5) {
			if alEqual(k2, "list") {
				return true
			} else if alEqual(k2, "number") {
				return nil
			} else {
				ktg := xaAirOptHKindTag(k2)
				return ((ktg >= 0) && (!(ktg == 5)))
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when masked header subtag `k` denotes a fixed-length vector whose element count lives at byte offset +3.
func xaAirOptDpVecSubtagP(k any) any {
	return (alEqual(k, 104) ||
		alEqual(k, 248) ||
		alEqual(k, 136) ||
		alEqual(k, 56) ||
		alEqual(k, 88) ||
		alEqual(k, 184))
}

// Keep only GC-/call-invariant entries (`s104:`, `ref:`, and `shl3:`) from dom-prop `ptr-m` across merges and calls.
func xaAirOptDpKeepPtrInv(ks any, ptrM any, out any) any {
	if (ks == nil) {
		return out
	} else {
		k := alHead(ks)
		return xaAirOptDpKeepPtrInv(
			alTail(ks),
			ptrM,
			func() any {
				if (stringp(k) &&
					(((alLen(k) >= 5) &&
							(alTruthy(stringEqAt(k, 0, "s104:")) || alTruthy(stringEqAt(k, 0, "shl3:")))) ||
						((alLen(k) >= 4) && alTruthy(stringEqAt(k, 0, "ref:"))))) {
					return alPut(out, k, alGet(ptrM, k))
				} else {
					return out
				}
			}(),
		)
	}
}

// Retain immutable `"vl:"` (fixed-length vector element count) keys across dominator merges without extending `"vb:"` live ranges across loops.
func xaAirOptDpKeepVl(addM any) any {
	return alMapFold(func(out any, k any, v any) any {
		if (stringp(k) &&
			(alLen(k) >= 3) &&
			(alTruthy(stringEqAt(k, 0, "vl:")) || alTruthy(stringEqAt(k, 0, "vb:")))) {
			return alPut(out, k, v)
		} else {
			return out
		}
	}, map[any]any{}, addM)
}

// Propagate non-negative `srng` bounds from `(l.shl base 3)` (`"shl3:<v>" -> base` in `ptr-m`) back to `base`.
// Sound because `"shl3:"` is recorded only for fit61 `base` (`base * 8` cannot wrap signed i64).
func xaAirOptLDpSrngUnshl3Var(opnd any, ptrM any, srng any) any {
	if ((alLen(ptrM) == 0) || (!(alEq(xaAirVOpTag(opnd), alSym("var"))))) {
		return srng
	} else {
		vn := xaAirVOpArg1(opnd)
		base := alGet(ptrM, alCat("shl3:", vn))
		rv := func() any { if (base == nil) { return nil }; return alGet(srng, vn) }()
		if (rv == nil) {
			return srng
		} else {
			lo := alHead(rv)
			hi := alTail(rv)
			blo := func() any { if ((!(lo == nil)) && (lo >= 0) && (lo <= 1152921504606846968)) { return alShr(alWrap((lo + 7)), 3) }; return nil }()
			bhi := func() any { if ((!(hi == nil)) && (hi >= 0) && (hi <= 1152921504606846975)) { return alShr(hi, 3) }; return nil }()
			if ((blo == nil) && (bhi == nil)) {
				return srng
			} else {
				return xaAirOptLDpSrngTighten(srng, base, blo, bhi)
			}
		}
	}
}

// Apply `xa-air-opt-l-dp-srng-edge` and project any tightened `shl3:` bounds back to their unshifted base vars.
func xaAirOptLDpSrngEdgeShl(cinfo any, pol any, valtbl any, ptrM any, srng any) any {
	s1 := xaAirOptLDpSrngEdge(cinfo, pol, valtbl, srng)
	if (alEq(s1, srng) || (alLen(ptrM) == 0)) {
		return s1
	} else {
		return xaAirOptLDpSrngUnshl3Var(nth(2, cinfo), ptrM, xaAirOptLDpSrngUnshl3Var(nth(1, cinfo), ptrM, s1))
	}
}

// True when runtime routine `rtn` returns a packed fixed-length vector with identical subtag and element count as arg 0.
// Plain `rt_{fbip,b}_vec_set` are excluded because `rt_vec_set_raw` converts raw structs (subtags 120/152) to subtag 104.
func xaAirOptDpLenPresRtP(rtn any) any {
	return (stringp(rtn) &&
		(alEqual(rtn, "rt_fbip_u8_vec_set") ||
			alEqual(rtn, "rt_b_u8_vec_set") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u16") ||
			alEqual(rtn, "rt_b_u8_vec_set_u16") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u32") ||
			alEqual(rtn, "rt_b_u8_vec_set_u32") ||
			alEqual(rtn, "rt_fbip_u8_vec_set_u56") ||
			alEqual(rtn, "rt_b_u8_vec_set_u56") ||
			alEqual(rtn, "rt_fbip_u8_vec_copy") ||
			alEqual(rtn, "rt_b_u8_vec_copy") ||
			alEqual(rtn, "rt_fbip_u8_vec_fill") ||
			alEqual(rtn, "rt_b_u8_vec_fill") ||
			alEqual(rtn, "rt_fbip_u8_vec_copy_str") ||
			alEqual(rtn, "rt_b_u8_vec_copy_str") ||
			alEqual(rtn, "rt_fbip_i64_vec_set") ||
			alEqual(rtn, "rt_b_i64_vec_set") ||
			alEqual(rtn, "rt_fbip_f64_vec_set") ||
			alEqual(rtn, "rt_b_f64_vec_set") ||
			alEqual(rtn, "rt_fbip_i32_vec_set") ||
			alEqual(rtn, "rt_b_i32_vec_set") ||
			alEqual(rtn, "rt_fbip_f32_vec_set") ||
			alEqual(rtn, "rt_b_f32_vec_set")))
}

// Resolve `v` through `ref:` in `pm` (returns `v` when absent).
func xaAirOptDpRefGet(v any, pm any) any {
	r := func() any { if (alLen(pm) > 0) { return alGet(pm, alCat("ref:", v)) }; return nil }()
	if (r == nil) {
		return v
	} else {
		return r
	}
}

// Sole `blk-ref` edge argument list from block `pid` to block named `tname`, else nil.
func xaAirOptDpPredEargs(pid any, tname any, blocks any) any {
	tm := xaAirBlkTerm(alVecRef(blocks, pid))
	op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (alEqual(op, "jump") &&
		pairp(as) &&
		alEq(xaAirVOpTag(alHead(as)), alSym("blk-ref")) &&
		alEqual(xaAirVOpArg1(alHead(as)), tname)) {
		return xaAirVOpArg2(alHead(as))
	} else if (alEqual(op, "br") && pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as)))) {
		t1 := nth(1, as)
		f1 := nth(2, as)
		mt := (alEq(xaAirVOpTag(t1), alSym("blk-ref")) && alEqual(xaAirVOpArg1(t1), tname))
		mf := (alEq(xaAirVOpTag(f1), alSym("blk-ref")) && alEqual(xaAirVOpArg1(f1), tname))
		if (alTruthy(mt) && (!alTruthy(mf))) {
			return xaAirVOpArg2(t1)
		} else if (alTruthy(mf) && (!alTruthy(mt))) {
			return xaAirVOpArg2(f1)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Common dominating `ref:` root for parameter index `j` across all predecessors `ps` (using `exit-m`), or nil.
func xaAirOptDpJoinParamRoot(ps any, j any, tname any, blocks any, exitM any, root any) any {
	if (ps == nil) {
		return root
	} else {
		pid := alHead(ps)
		est := alGet(exitM, pid)
		ea := func() any { if (est == nil) { return nil }; return xaAirOptDpPredEargs(pid, tname, blocks) }()
		arg := func() any { if (pairp(ea) && (j < xaListLen(ea))) { return nth(j, ea) }; return nil }()
		if (!(pairp(arg) && alEq(xaAirVOpTag(arg), alSym("var")))) {
			return nil
		} else {
			r := xaAirOptDpRefGet(xaAirVOpArg1(arg), alAt(est, 4))
			if ((root == nil) || alEqual(root, r)) {
				return xaAirOptDpJoinParamRoot(alTail(ps), j, tname, blocks, exitM, r)
			} else {
				return nil
			}
		}
	}
}

// Bind `ref:<param> -> root` in `pm` for `val` parameters of DAG join `blk` whose preds agree on a known `st0` root.
func xaAirOptDpJoinRefs(params any, j any, ps any, tname any, blocks any, exitM any, pm any, am any) any {
	if (params == nil) {
		return pm
	} else {
		p := alHead(params)
		ty := alStr(xaAirVParamType(p))
		r := func() any { if alEqual(ty, "val") { return xaAirOptDpJoinParamRoot(ps, j, tname, blocks, exitM, nil) }; return nil }()
		ok := ((!(r == nil)) && (alHas(pm, alCat("s104:", r)) || alHas(am, alCat("vl:", r))))
		return xaAirOptDpJoinRefs(
			alTail(params),
			alWrap((j + 1)),
			ps,
			tname,
			blocks,
			exitM,
			func() any { if alTruthy(ok) { return alPut(pm, alCat("ref:", xaAirVParamName(p)), r) }; return pm }(),
			am,
		)
	}
}

// Bind `ref:<param> -> root(arg)` in `pm` for single-predecessor `val` block parameters.
func xaAirOptDpBindParamRefs(params any, ea any, pm any) any {
	if ((params == nil) || (ea == nil)) {
		return pm
	} else {
		p := alHead(params)
		a := alHead(ea)
		return xaAirOptDpBindParamRefs(
			alTail(params),
			alTail(ea),
			func() any { if (alEqual(alStr(xaAirVParamType(p)), "val") && alEq(xaAirVOpTag(a), alSym("var"))) { return alPut(pm, alCat("ref:", xaAirVParamName(p)), xaAirOptDpRefGet(xaAirVOpArg1(a), pm)) }; return pm }(),
		)
	}
}

// True when `ins` is a pure, non-trapping, non-pinned, GC-free instruction safe to clone inside a PWF store chain.
// local
func xaAirPwfChainInstP(ins any) any {
	op := xaAirPwfOp(ins)
	ds := xaAirInstDsts(ins)
	return alAnd(
		xaAirPwfSafeOpP(op),
		func() any {
			return ((!alTruthy(xaAirR1PinnedInstP(ins))) &&
				(!(alEqual(op, "l.sdiv") ||
					alEqual(op, "l.srem") ||
					alEqual(op, "l.udiv") ||
					alEqual(op, "l.urem"))) &&
				((ds == nil) || (alTail(ds) == nil)))
		},
	)
}

// True when every instruction in `insts[i..n)` satisfies `xa-air-pwf-chain-inst-p`.
// local
func xaAirPwfChainInstsOkP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaAirPwfChainInstP(xaAirVInstAt(insts, i))) {
		return xaAirPwfChainInstsOkP(insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Target `(tid . args)` of unconditional `(jump (blk-ref name args))` with exact arity `nargs`, else nil.
// local
func xaAirPwfJumpTgt(blk any, blkidx any, nargs any) any {
	tm := xaAirBlkTerm(blk)
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if ((!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		(xaListLen(ta) == 1) &&
		alEq(xaAirVOpTag(alHead(ta)), alSym("blk-ref")) &&
		(xaListLen(xaAirVOpArg2(alHead(ta))) == nargs)) {
		return alCons(alGet(blkidx, xaAirVOpArg1(alHead(ta))), xaAirVOpArg2(alHead(ta)))
	} else {
		return nil
	}
}

// Fast-store tail `(j-id . p-extra-or-nil)` of site `s`: accepts 1-block `P -> J(v)` or 2-block `P -> P2 -> J(v)`.
// local
func xaAirPwfPTail(p any, v any, blocks any, blkidx any, preds any, irr any) any {
	jp1 := xaAirPwfJumpTgt(alVecRef(blocks, p), blkidx, 1)
	if (pairp(jp1) && numberp(alHead(jp1)) && alEqual(xaAirPwfVar(alHead(alTail(jp1))), v)) {
		return alCons(alHead(jp1), nil)
	} else {
		jp0 := xaAirPwfJumpTgt(alVecRef(blocks, p), blkidx, 0)
		p2 := func() any { if (pairp(jp0) && numberp(alHead(jp0))) { return alHead(jp0) }; return nil }()
		ep := func() any { if ((p2 == nil) || alHas(irr, p2)) { return nil }; return xaAirPwfSolePred(preds, p2) }()
		b2 := func() any { if (pairp(ep) && (nth(0, ep) == p)) { return alVecRef(blocks, p2) }; return nil }()
		jp2 := func() any { if (b2 == nil) { return nil }; return xaAirPwfJumpTgt(b2, blkidx, 1) }()
		if (pairp(jp2) &&
			numberp(alHead(jp2)) &&
			alEqual(xaAirPwfVar(alHead(alTail(jp2))), v) &&
			(xaAirBlkParams(b2) == nil) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(b2), "handler")))) &&
			alTruthy(xaAirPwfChainInstsOkP(xaAirBlkInsts(b2), 0, xaAirVNinsts(xaAirBlkInsts(b2))))) {
			return alCons(alHead(jp2), p2)
		} else {
			return nil
		}
	}
}

// Join info `(j-id j-param p-extra-or-nil)` of site `s` when `P` (1 or 2 blocks) and `F` join into 2-pred val-param `J`.
// local
func xaAirPwfSiteJoin(s any, blocks any, blkidx any, preds any, irr any) any {
	p := nth(2, s)
	f := nth(3, s)
	v := nth(4, s)
	pt := xaAirPwfPTail(p, v, blocks, blkidx, preds, irr)
	jf := xaAirPwfJumpTgt(alVecRef(blocks, f), blkidx, 1)
	if (pairp(pt) && pairp(jf) && numberp(alHead(jf)) && alEqual(alHead(pt), alHead(jf))) {
		j := alHead(pt)
		jb := alVecRef(blocks, j)
		ps := xaAirBlkParams(jb)
		es := alGet(preds, j)
		if ((xaListLen(ps) == 1) &&
			alEqual(alStr(xaAirVParamType(alHead(ps))), "val") &&
			(xaListLen(es) == 2) &&
			(!(alHas(irr, j))) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(jb), "handler"))))) {
			return []any{j, xaAirVParamName(alHead(ps)), alTail(pt)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Next site `(s2 j-in j-out p2-extra-or-nil)` linked after `s` through `J` (and optional `J -> H2`), else nil.
// local
func xaAirPwfChainNext(s any, blocks any, blkidx any, preds any, irr any, uses any, hsite any) any {
	jn := xaAirPwfSiteJoin(s, blocks, blkidx, preds, irr)
	if (jn == nil) {
		return nil
	} else {
		j := nth(0, jn)
		vj := nth(1, jn)
		jb := alVecRef(blocks, j)
		ji := xaAirBlkInsts(jb)
		jni := xaAirVNinsts(ji)
		s2a := alGet(hsite, j)
		h2 := func() any {
			if (!(s2a == nil)) {
				return j
			} else if alTruthy(xaAirPwfChainInstsOkP(ji, 0, jni)) {
				jt := xaAirPwfJumpTgt(jb, blkidx, 0)
				t0 := func() any { if pairp(jt) { return alHead(jt) }; return nil }()
				ep := func() any { if (numberp(t0) && (!(alHas(irr, t0)))) { return xaAirPwfSolePred(preds, t0) }; return nil }()
				if (numberp(t0) &&
					(!(alGet(hsite, t0) == nil)) &&
					pairp(ep) &&
					(nth(0, ep) == j) &&
					(xaAirBlkParams(alVecRef(blocks, t0)) == nil) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, t0)), "handler"))))) {
					return t0
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		s2 := func() any { if (h2 == nil) { return nil }; return alGet(hsite, h2) }()
		if ((s2 == nil) ||
			(h2 == nth(0, s)) ||
			(!(alEqual(nth(4, s2), vj))) ||
			(!(alEq(nth(5, s2), nth(5, s)))) ||
			alHas(irr, nth(2, s2)) ||
			alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(blocks, nth(2, s2))), "handler"))) {
			return nil
		} else {
			jn2 := xaAirPwfSiteJoin(s2, blocks, blkidx, preds, irr)
			hb2 := alVecRef(blocks, h2)
			hi2 := xaAirBlkInsts(hb2)
			hn2 := xaAirVNinsts(hi2)
			k2 := xaAirPwfSbTail(hi2, xaAirPwfVar(alHead(xaAirTermArgs(xaAirBlkTerm(hb2)))), uses)
			pi2 := xaAirBlkInsts(alVecRef(blocks, nth(2, s2)))
			if ((!(jn2 == nil)) &&
				(!(nth(0, jn2) == j)) &&
				alTruthy(xaAirPwfChainInstsOkP(hi2, 0, alWrap((hn2 - k2)))) &&
				alTruthy(xaAirPwfChainInstsOkP(pi2, 0, xaAirVNinsts(pi2)))) {
				return []any{s2, j, nth(0, jn2), nth(2, jn2)}
			} else {
				return nil
			}
		}
	}
}

// Map `h -> site` for all sites.
// local
func xaAirPwfHsiteMap(sites any, m any) any {
	if (sites == nil) {
		return m
	} else {
		return xaAirPwfHsiteMap(alTail(sites), alPut(m, nth(0, alHead(sites)), alHead(sites)))
	}
}

// Build edge maps `(next-m . prev-m)` over `sites` keyed by site `h`.
// local
func xaAirPwfChainEdges(sites any, blocks any, blkidx any, preds any, irr any, uses any, hsite any, nm any, pm any) any {
	if (sites == nil) {
		return alCons(nm, pm)
	} else {
		s := alHead(sites)
		nx := xaAirPwfChainNext(s, blocks, blkidx, preds, irr, uses, hsite)
		if (nx == nil) {
			return xaAirPwfChainEdges(alTail(sites), blocks, blkidx, preds, irr, uses, hsite, nm, pm)
		} else {
			return xaAirPwfChainEdges(
				alTail(sites),
				blocks,
				blkidx,
				preds,
				irr,
				uses,
				hsite,
				alPut(nm, nth(0, s), nx),
				alPut(pm, nth(0, alHead(nx)), true),
			)
		}
	}
}

// Follow chain links from `s` into `((s j-in j-out p2-extra) ...)`, returning list in order.
// local
func xaAirPwfChainWalk(s any, nm any, seen any, acc any) any {
	nx := alGet(nm, nth(0, s))
	if ((nx == nil) || alHas(seen, nth(0, alHead(nx)))) {
		return reverse(acc)
	} else {
		return xaAirPwfChainWalk(alHead(nx), nm, alPut(seen, nth(0, alHead(nx)), true), alCons(nx, acc))
	}
}

// Block IDs belonging to tail steps `steps` (`((s_i j_prev j_out p_extra) ...)`), deduplicated for local-use counting.
// local
func xaAirPwfChainBlks(steps any, acc any) any {
	if (steps == nil) {
		return acc
	} else {
		st := alHead(steps)
		s := nth(0, st)
		jp := nth(1, st)
		px := nth(3, st)
		h := nth(0, s)
		acc0 := func() any { if (px == nil) { return acc }; return alCons(px, acc) }()
		acc1 := alCons(h, alCons(nth(1, s), alCons(nth(2, s), alCons(nth(3, s), acc0))))
		acc2 := func() any { if (jp == h) { return acc1 }; return alCons(jp, acc1) }()
		return xaAirPwfChainBlks(alTail(steps), xaRevPrepend(nth(6, s), acc2))
	}
}

// True when every dst defined in `insts[i..n)` has all function uses inside `lu`.
// local
func xaAirPwfChainNoescInsts(insts any, i any, n any, uses any, lu any) any {
	if (i >= n) {
		return true
	} else {
		d := xaAirPwfDst(xaAirVInstAt(insts, i))
		if ((!(d == nil)) && (!(alEqual(alGet(uses, d), alGet(lu, d))))) {
			return nil
		} else {
			return xaAirPwfChainNoescInsts(insts, alWrap((i + 1)), n, uses, lu)
		}
	}
}

// True when no SSA value defined in cloned `J_prev`/`H_i`/`P_i`/`P_extra` of `steps` escapes outside `lu`.
// local
func xaAirPwfChainNoescP(steps any, blocks any, uses any, lu any) any {
	if (steps == nil) {
		return true
	} else {
		st := alHead(steps)
		s := nth(0, st)
		jp := nth(1, st)
		px := nth(3, st)
		h := nth(0, s)
		ji := func() any { if (jp == h) { return nil }; return xaAirBlkInsts(alVecRef(blocks, jp)) }()
		hb := alVecRef(blocks, h)
		hi := xaAirBlkInsts(hb)
		hn := xaAirVNinsts(hi)
		k := xaAirPwfSbTail(hi, xaAirPwfVar(alHead(xaAirTermArgs(xaAirBlkTerm(hb)))), uses)
		pi := xaAirBlkInsts(alVecRef(blocks, nth(2, s)))
		pxi := func() any { if (px == nil) { return nil }; return xaAirBlkInsts(alVecRef(blocks, px)) }()
		if (alEqual(alGet(uses, nth(4, s)), alGet(lu, nth(4, s))) &&
			((ji == nil) || alTruthy(xaAirPwfChainNoescInsts(ji, 0, xaAirVNinsts(ji), uses, lu))) &&
			alTruthy(xaAirPwfChainNoescInsts(hi, 0, alWrap((hn - k)), uses, lu)) &&
			alTruthy(xaAirPwfChainNoescInsts(pi, 0, xaAirVNinsts(pi), uses, lu)) &&
			((pxi == nil) || alTruthy(xaAirPwfChainNoescInsts(pxi, 0, xaAirVNinsts(pxi), uses, lu)))) {
			return xaAirPwfChainNoescP(alTail(steps), blocks, uses, lu)
		} else {
			return nil
		}
	}
}

// Clone `insts[i..n)` with fresh `pfc_*` destinations, operand map `sub`, and rewritten `len-of` facts, returning `(rev-acc sub fl)`.
// local
func xaAirPwfCloneInsts(insts any, i any, n any, sub any, fl any, acc any) any {
	if (i >= n) {
		return []any{acc, sub, fl}
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		nargs := xaAirOptSubstOps(xaAirInstArgs(ins), sub, nil)
		fs := xaAirInstFacts(ins)
		nfs := func() any { if (pairp(fs) && alTruthy(xaAirOptSubstFactsNeedP(fs, sub))) { return xaAirOptSubstFacts(fs, sub, nil) }; return fs }()
		if (ds == nil) {
			return xaAirPwfCloneInsts(
				insts,
				alWrap((i + 1)),
				n,
				sub,
				fl,
				alCons(xaAirMkInst(nil, xaAirInstOp(ins), nargs, nfs, xaAirInstSrc(ins), xaAirInstAttrs(ins)), acc),
			)
		} else {
			d0 := alHead(ds)
			old := xaAirVDstName(d0)
			fr := xaAirPwfFresh("pfc_", fl)
			nw := alHead(fr)
			ni := xaAirMkInst(
				[]any{[]any{nw, xaAirVDstType(d0)}},
				xaAirInstOp(ins),
				nargs,
				nfs,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaAirPwfCloneInsts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(sub, old, []any{alSym("var"), nw}),
				alTail(fr),
				alCons(ni, acc),
			)
		}
	}
}

// Append cloned `J_prev`/`H_i`/`P_i`/`P_extra` instructions of `steps` onto `acc` (reversed), mapping `v_i -> v0`.
// local
func xaAirPwfFuseSteps(steps any, blocks any, uses any, v0 any, sub any, fl any, acc any, lastJ any) any {
	if (steps == nil) {
		return []any{acc, fl, lastJ}
	} else {
		st := alHead(steps)
		s := nth(0, st)
		jp := nth(1, st)
		px := nth(3, st)
		h := nth(0, s)
		sub0 := alPut(sub, nth(4, s), []any{alSym("var"), v0})
		r0 := func() any {
			if (jp == h) {
				return []any{acc, sub0, fl}
			} else {
				ji := xaAirBlkInsts(alVecRef(blocks, jp))
				return xaAirPwfCloneInsts(ji, 0, xaAirVNinsts(ji), sub0, fl, acc)
			}
		}()
		hb := alVecRef(blocks, h)
		hi := xaAirBlkInsts(hb)
		hn := xaAirVNinsts(hi)
		k := xaAirPwfSbTail(hi, xaAirPwfVar(alHead(xaAirTermArgs(xaAirBlkTerm(hb)))), uses)
		r1 := xaAirPwfCloneInsts(hi, 0, alWrap((hn - k)), nth(1, r0), nth(2, r0), nth(0, r0))
		pi := xaAirBlkInsts(alVecRef(blocks, nth(2, s)))
		r2 := xaAirPwfCloneInsts(pi, 0, xaAirVNinsts(pi), nth(1, r1), nth(2, r1), nth(0, r1))
		r3 := func() any {
			if (px == nil) {
				return r2
			} else {
				pxi := xaAirBlkInsts(alVecRef(blocks, px))
				return xaAirPwfCloneInsts(pxi, 0, xaAirVNinsts(pxi), nth(1, r2), nth(2, r2), nth(0, r2))
			}
		}()
		return xaAirPwfFuseSteps(
			alTail(steps),
			blocks,
			uses,
			v0,
			nth(1, r3),
			nth(2, r3),
			nth(0, r3),
			nth(2, st),
		)
	}
}

// Fuse straight-line chains (`>= 3` sites) in `sites` into single check-free fast-path blocks (`(hmap . fl)`).
// local
func xaAirPwfFuseLoop(sites any, blocks any, blkidx any, preds any, irr any, uses any, nm any, pm any, hmap any, fl any) any {
	if (sites == nil) {
		return alCons(hmap, fl)
	} else {
		s := alHead(sites)
		h := nth(0, s)
		if (alHas(pm, h) || (!(alHas(nm, h)))) {
			return xaAirPwfFuseLoop(alTail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
		} else {
			steps := xaAirPwfChainWalk(s, nm, alPut(map[any]any{}, h, true), nil)
			if (xaListLen(steps) < 2) {
				return xaAirPwfFuseLoop(alTail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
			} else {
				cbs := xaAirPwfChainBlks(steps, nil)
				lu := xaAirPwfLocalUses(blocks, cbs, map[any]any{})
				jn1 := xaAirPwfSiteJoin(s, blocks, blkidx, preds, irr)
				if ((jn1 == nil) || (!(alTruthy(xaAirPwfChainNoescP(steps, blocks, uses, lu))))) {
					return xaAirPwfFuseLoop(alTail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hmap, fl)
				} else {
					p1 := func() any { if (nth(2, jn1) == nil) { return nth(2, s) }; return nth(2, jn1) }()
					pb1 := alVecRef(blocks, p1)
					pi1 := xaAirBlkInsts(pb1)
					v0 := nth(4, s)
					initAcc := xaAirOptLicmVecToList(pi1, alWrap((xaAirVNinsts(pi1) - 1)), nil)
					fr := xaAirPwfFuseSteps(steps, blocks, uses, v0, map[any]any{}, fl, reverse(initAcc), -1)
					jk := nth(2, fr)
					nterm := xaAirMkTerm(
						"jump",
						[]any{[]any{alSym("blk-ref"), xaAirBlkName(alVecRef(blocks, jk)), []any{[]any{alSym("var"), v0}}}},
						xaAirTermSrc(xaAirBlkTerm(pb1)),
						nil,
					)
					np1 := xaAirMkBlk(
						p1,
						xaAirBlkName(pb1),
						xaAirBlkParams(pb1),
						xaAirListToVec(reverse(nth(0, fr))),
						nterm,
						xaAirBlkAttrs(pb1),
					)
					hm1 := alPut(xaAirPwfColdIds(cbs, blocks, hmap), p1, np1)
					return xaAirPwfFuseLoop(alTail(sites), blocks, blkidx, preds, irr, uses, nm, pm, hm1, nth(1, fr))
				}
			}
		}
	}
}

// Fuse straight-line chains of `>= 3` inline FBIP updates on one container into a single check-free fast block
// (slow path falls through the untouched original chain, marked `"pwf-cold"`). Returns `fn` unchanged if none match.
func xaAirPwfFuseChains(fn any, blocks any, nb any, blkidx any, preds any, irr any, uses any, sites any) any {
	hsite := xaAirPwfHsiteMap(sites, map[any]any{})
	ep := xaAirPwfChainEdges(sites, blocks, blkidx, preds, irr, uses, hsite, map[any]any{}, map[any]any{})
	if (alLen(alHead(ep)) == 0) {
		return fn
	} else {
		fr := xaAirPwfFuseLoop(
			sites,
			blocks,
			blkidx,
			preds,
			irr,
			uses,
			alHead(ep),
			alTail(ep),
			map[any]any{},
			[]any{0, nil, xaAirFnValtbl(fn), blkidx, map[any]any{}},
		)
		if (alLen(alHead(fr)) == 0) {
			return fn
		} else {
			return xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirPwfAssemble(blocks, 0, nb, alHead(fr), nil, nil)))
		}
	}
}

// Loop BCE fixtures: a tagged-IV vector loop (versioned), a loop-varying vector (kept), a long exit continuation
// reading header values (exit repair), and a shared exit path (cloned with the header's dominator subtree).
func xaAirOptLoopStBceSrc() any {
	return alCat("  (func lp_bce ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) (jump (hdr i acc)))\n", "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header) (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.lt x lim)) (br c body done)) (block body ()\n", "      (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t)) (= (ix i64) (l.sar x (i 3)))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ix ln)) (br ok rd oob)) (block rd ()\n", "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11))) (= (ws i64) (l.shl w (i 3)))\n", "      (= (ab i64) (l.val.bits ba)) (= (s i64) (l.add ab ws)) (= (na val) (l.fix.word s) (attr tag0 t))\n", "      (jump (hdr nx na))) (block oob () (attrs cold) (trap (sym bounds))) (block done () (ret ba)))\n", "  (func lp_var ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0) v)))\n", "    (block hdr ((i i64) (acc i64) (cv val ((kind i64-vec)))) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) cv (i 3))) (= (ok b1) (l.ult i ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) cv i (i 8) (i 11)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2 w))) (block oob () (attrs cold)\n", "      (trap (sym bounds))) (block done () (ret acc)))\n", "  (func lp_exit ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln)) (br ok rd oob)) (block rd ()\n", "      (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (= (r i64) (l.add acc i)) (jump (lc0 r)))\n", xaAirOptLoopStChain(0, 44, ""), "    (block fin ((r2 i64)) (ret r2))) (func lp_pass ((v val ((kind i64-vec))) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult i ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v i (i 8) (i 11))) (= (z b1) (l.eq e (i 0)))\n", "      (br z pass cont)) (block pass () (jump done)) (block cont () (= (a2 i64) (l.add acc e))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done ()\n", "      (ret acc)))\n")
}

// A chain of `n` pass-through blocks `lc<k>` forwarding one `i64` to `fin`, so the exit continuation of `lp_exit` is
// too large to clone and the exit-parameter repair runs instead.
func xaAirOptLoopStChain(k int64, n int64, acc any) any {
	if (k >= n) {
		return acc
	} else {
		nxt := func() any { if (alWrap((k + 1)) == n) { return "fin" }; return alCat("lc", alStr(alWrap((k + 1)))) }()
		return xaAirOptLoopStChain(
			alWrap((k + 1)),
			n,
			alCat(acc, alCat("    (block lc", alCat(alStr(k), alCat(" ((x", alCat(alStr(k), alCat(" i64))\n      (jump (", alCat(nxt, alCat(" x", alCat(alStr(k), ")))\n"))))))))),
		)
	}
}

// Strength-reduction and unrolling fixtures: `i * 24` beside a store (reduced, not unrolled), the variant `i * i`
// beside a store (kept), a tiny pure loop (unrolled 4x), and a zero-step loop (untouched).
func xaAirOptLoopStSrSrc() any {
	return alCat("  (func lp_lsr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (tm i64) (l.mul i (i 24))) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_sqr ((p ptr) (n i64)) -> (i64) (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((p ptr) (n i64)) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (tm i64) (l.mul i i)) (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2)\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_unroll ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block done () (ret acc)))\n", "  (func lp_step0 ((n i64)) -> (i64) (attrs (effects div) loop-opt) (block entry ((n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (sq i64) (l.mul i i)) (= (a2 i64) (l.add acc sq))\n", "      (= (i2 i64) (l.add i (i 0))) (jump (hdr i2 a2))) (block done ()\n", "      (ret acc)))\n")
}

// Writable-versioning fixtures (inverted `l.ge` guards): an f64 fill through an inline setter site on a
// loop-carried vector (versioned, its sandbox, ownership and bounds checks forced in the fast clone), the same fill
// with an allocation in the body (bounds versioned, ownership checks kept), the fill over constant bounds 0..100 with
// a loop-invariant `l.fadd` (the short-trip test folds, so LICM hoists the invariant into the dispatch's second block,
// which ACR revocation must keep), and an i64 IV read loop with `j + 2` and `m - i` indices (both checks versioned).
func xaAirOptLoopStWfSrc() any {
	return alCat(xaAirOptLoopStFill(
		"lp_wf",
		"(v val ((kind f64-vec))) (i val (fix)) (n val (fix))",
		"(jump (hdr v i))",
		"(= (lim i64) (l.val.bits n))",
		"lim",
		"(= (fv f64) (l.cvt.f64.i64 ix))",
		"",
	), xaAirOptLoopStFill(
		"lp_wfa",
		"(v val ((kind f64-vec))) (i val (fix)) (n val (fix))",
		"(jump (hdr v i))",
		"(= (lim i64) (l.val.bits n))",
		"lim",
		"(= (fv f64) (l.cvt.f64.i64 ix))",
		"(= (junk ptr) (l.alloc (i 16) (i 4312))) (l.store (type f64) junk (i 8) fv) (= (jv val) (l.tag junk (i 5)))",
	), xaAirOptLoopStFill(
		"lp_const",
		"(v val ((kind f64-vec))) (scale f64)",
		"(= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr v z))",
		"",
		"(i 100)",
		"(= (fv0 f64) (l.cvt.f64.i64 ix)) (= (fv1 f64) (l.fadd scale (f 1.25))) (= (fv f64) (l.fmul fv0 fv1))",
		"",
	), xaAirOptLoopStScaledSrc(), xaAirOptLoopStR4Src(), "  (func lp_off ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind i64-vec))) (m i64) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.ge i n))\n", "      (br c done body)) (block body () (= (j i64) (l.add i (i 2))) (= (ln i64) (l.load (type i64) v (i 3)))\n", "      (= (ok b1) (l.ult j ln)) (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v j (i 8) (i 11)))\n", "      (= (k i64) (l.sub m i)) (= (ok2 b1) (l.ult k ln)) (br ok2 rd2 oob)) (block rd2 ()\n", "      (= (e2 i64) (l.loadx (type i64) v k (i 8) (i 11))) (= (a2 i64) (l.add acc e)) (= (a3 i64) (l.add a2 e2))\n", "      (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a3))) (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc))) (func lp_big ((p ptr) (n i64)) -> (i64)\n", "    (attrs (effects read write trap div noreturn) loop-opt) (block entry ((p ptr) (n i64))\n", "      (jump (hdr (i 0) (i 0)))) (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n))\n", "      (br c body done)) (block body () (= (tm i64) (l.mul i (i -8116567392432202711)))\n", "      (= (a2 i64) (l.add acc tm)) (l.store (type i64) p (i 0) a2) (= (i2 i64) (l.add i (i 1)))\n", "      (jump (hdr i2 a2))) (block done ()\n", "      (ret acc)))\n")
}

// f64 fill fixture `name` (xa-air-opt-loop-st-wf-src) through an inline setter site: parameters `ps`, entry text
// `ent`, header limit operand `lim` defined by `ld`, value text `fv` defining `fv`, and extra in-place block text `st`.
func xaAirOptLoopStFill(name any, ps any, ent any, ld any, lim any, fv any, st any) any {
	return alCat("  (func ", name, " (", ps, ") -> (val)\n", "    (attrs (effects read write alloc move hp trap div) loop-opt)\n", "    (block entry (", ps, ")\n      ", ent, ")\n", "    (block hdr ((out val ((kind f64-vec))) (bi val (fix))) (attrs loop-header)\n", "      (= (x i64) (l.val.bits bi)) ", ld, "\n", "      (= (c b1) (l.ge x ", lim, "))\n", "      (br c done body))\n", "    (block body ()\n", "      (= (ix i64) (l.sar x (i 3))) ", fv, "\n", "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n", "      (= (sok b1) (l.ne sb (i 2)))\n", "      (br sok probe slow))\n", "    (block probe ()\n", "      (= (vw i64) (l.val.bits out))\n", "      (= (ob i64) (l.sub vw (i 5)))\n", "      (= (own i64) (call.rt (sym rt_w1d_vec_writable) ob))\n", "      (= (wok b1) (l.ne own (i 0)))\n", "      (br wok bnd slow))\n", "    (block bnd ()\n", "      (= (ln i64) (l.load (type i64) out (i 3)))\n", "      (= (inb b1) (l.ult ix ln))\n", "      (br inb st slow))\n", "    (block st ()\n      ", st, "\n", "      (l.storex (type f64) out ix (i 8) (i 11) fv)\n", "      (jump (join out)))\n", "    (block slow () (attrs cold)\n", "      (= (bx ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type f64) bx (i 8) fv)\n", "      (= (bv val) (l.tag bx (i 5)))\n", "      (= (r val) (call.rt (sym rt_fbip_f64_vec_set) out bi bv))\n", "      (jump (join r)))\n", "    (block join ((o2 val))\n", "      (= (x8 i64) (l.add x (i 8)))\n", "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (jump (hdr o2 nx)))\n", "    (block done ()\n", "      (ret out)))\n")
}

// A read checked on its raw tagged index against the length shifted left by 3, as packed reads lower: still versioned.
func xaAirOptLoopStScaledSrc() any {
	return alCat("  (func lp_scaled ((v val ((kind f64-vec))) (n val (fix))) -> (f64)\n", "    (attrs (effects read trap div noreturn) loop-opt) (block entry ((v val ((kind f64-vec))) (n val (fix)))\n", "      (= (z val) (l.fix.word (i 0)) (attr tag0 t)) (jump (hdr z (f 0.0))))\n", "    (block hdr ((bi val (fix)) (acc f64)) (attrs loop-header) (= (x i64) (l.val.bits bi))\n", "      (= (lim i64) (l.val.bits n)) (= (c b1) (l.ge x lim)) (br c done body)) (block body ()\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ln8 i64) (l.shl ln (i 3))) (= (ok b1) (l.ult x ln8))\n", "      (br ok rd oob)) (block rd () (= (e f64) (l.loadx (type f64) v x (i 1) (i 11)))\n", "      (= (a2 f64) (l.fadd acc e)) (= (x8 i64) (l.add x (i 8))) (= (nx val) (l.fix.word x8) (attr tag0 t))\n", "      (jump (hdr nx a2))) (block oob () (attrs cold) (trap (sym bounds))) (block done ()\n", "      (ret acc)))\n")
}

// Guard-form fixtures: a two-latch radix-4-style loop (separated inner loop, IV guard below an invariant spine exit,
// nested invariant offsets `b + j + q`, invariant stride `3 * j * s`), an `l.eq` guard with an invariant index, and an
// inclusive offset guard `i + 2 <= n` over two coalesced reads: all versioned.
func xaAirOptLoopStR4Src() any {
	return alCat("  (func lp_r4 ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (w val ((kind i64-vec))) (n i64) (q i64) (s i64))\n", "      (jump (hdr (i 0) (i 0) (i 0))))\n", "    (block hdr ((b i64) (j i64) (acc i64)) (attrs loop-header) (= (c0 b1) (l.ge b n)) (br c0 done sp))\n", "    (block sp () (= (c1 b1) (l.lt j q)) (br c1 body nxt))\n", "    (block body () (= (i0 i64) (l.add b j)) (= (i1 i64) (l.add i0 q)) (= (i2 i64) (l.add i1 q))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok0 b1) (l.ult i0 ln)) (br ok0 r0 oob))\n", "    (block r0 () (= (e0 i64) (l.loadx (type i64) v i0 (i 8) (i 11))) (= (ok1 b1) (l.ult i1 ln)) (br ok1 r1 oob))\n", "    (block r1 () (= (e1 i64) (l.loadx (type i64) v i1 (i 8) (i 11))) (= (ok2 b1) (l.ult i2 ln)) (br ok2 r2 oob))\n", "    (block r2 () (= (e2 i64) (l.loadx (type i64) v i2 (i 8) (i 11))) (= (k i64) (l.mul j s))\n", "      (= (k3 i64) (l.mul k (i 3))) (= (lw i64) (l.load (type i64) w (i 3))) (= (ok3 b1) (l.ult k3 lw)) (br ok3 r3 oob))\n", "    (block r3 () (= (e3 i64) (l.loadx (type i64) w k3 (i 8) (i 11))) (= (a1 i64) (l.add acc e0))\n", "      (= (a2 i64) (l.add a1 e1)) (= (a3 i64) (l.add a2 e2)) (= (a4 i64) (l.add a3 e3)) (= (j2 i64) (l.add j (i 1)))\n", "      (jump (hdr b j2 a4)))\n", "    (block nxt () (= (b2 i64) (l.add b q)) (jump (hdr b2 (i 0) acc)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n", xaAirOptLoopStG2(
		"lp_eq",
		"(= (c b1) (l.eq i n)) (br c done body)",
		"m",
		"(= (i2 i64) (l.add i (i 1)))",
		"(i 0)",
	), xaAirOptLoopStG2(
		"lp_inc",
		"(= (i2 i64) (l.add i (i 2))) (= (c b1) (l.le i2 n)) (br c body done)",
		"i",
		"",
		"(i 0)",
	), xaAirOptLoopStG2(
		"lp_lmax",
		"(= (c b1) (l.le i (i 1152921504606846975))) (br c body done)",
		"i",
		"(= (i2 i64) (l.add i (i 1)))",
		"m",
	), xaAirOptLoopStG2(
		"lp_lmin",
		"(= (i2 i64) (l.add i (i 1))) (= (c b1) (l.le i2 (i -1152921504606846976))) (br c body done)",
		"i",
		"",
		"m",
	), "  (func lp_tagent ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) -> (i64)\n", "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n", "    (block entry ((a val) (v val ((kind i64-vec))) (base i64) (n i64)) (attrs loop-header)\n", "      (= (ab i64) (l.val.bits a)) (= (at i64) (l.and ab (i 7))) (= (isfix b1) (l.eq at (i 0)))\n", "      (br isfix (entry a v base n) (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n", "    (block body () (= (bits i64) (l.val.bits a)) (= (off i64) (l.sub bits base)) (= (idx i64) (l.add i off))\n", "      (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult idx ln)) (br ok rd oob))\n", "    (block rd () (= (e i64) (l.loadx (type i64) v idx (i 8) (i 11))) (= (junk ptr) (l.alloc (i 16) (i 4312)))\n", "      (l.store (type i64) junk (i 8) e) (= (jv val) (l.tag junk (i 5)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n")
}

// i64 read loop `name` of xa-air-opt-loop-st-r4-src from IV value `i0`: header text `hd`, reads at `ia` and `ia + 1`,
// and the latch passing `i2` (defined by `nx` unless the header defines it).
func xaAirOptLoopStG2(name any, hd any, ia any, nx any, i0 any) any {
	return alCat("  (func ", name, " ((v val ((kind i64-vec))) (m i64) (n i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (m i64) (n i64)) (jump (hdr ", i0, " (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) ", hd, ")\n", "    (block body () (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ", ia, " ln)) (br ok rd oob))\n", "    (block rd () (= (e i64) (l.loadx (type i64) v ", ia, " (i 8) (i 11))) (= (j i64) (l.add ", ia, " (i 1)))\n", "      (= (ok2 b1) (l.ult j ln)) (br ok2 rd2 oob))\n", "    (block rd2 () (= (e2 i64) (l.loadx (type i64) v j (i 8) (i 11))) (= (a2 i64) (l.add acc e))\n", "      (= (a3 i64) (l.add a2 e2)) ", nx, " (jump (hdr i2 a3)))\n", "    (block oob () (attrs cold) (trap (sym bounds)))\n", "    (block done () (ret acc)))\n")
}

// Number of instructions with opcode `op` in insts[i..n).
func xaAirOptLoopStNopInsts(insts any, i int64, n int64, op any, acc int64) any {
	if (i >= n) {
		return acc
	} else if alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, i))), op) {
		return xaAirOptLoopStNopInsts(insts, alWrap((i + 1)), n, op, alWrap((acc + 1)))
	} else {
		return xaAirOptLoopStNopInsts(insts, alWrap((i + 1)), n, op, acc)
	}
}

// Number of instructions with opcode `op` (a string) or blocks with attribute `op` (a symbol) in blocks b..nb-1.
func xaAirOptLoopStCount(blocks any, b int64, nb int64, op any, acc int64) any {
	if (b >= nb) {
		return acc
	} else {
		return xaAirOptLoopStCount(
			blocks,
			alWrap((b + 1)),
			nb,
			op,
			xaAirOptLoopStBlkCount(alVecRef(blocks, b), op, acc),
		)
	}
}

// Adds one block's share of xa-air-opt-loop-st-count to a count.
func xaAirOptLoopStBlkCount(blk any, op any, acc int64) any {
	if stringp(op) {
		return xaAirOptLoopStNopInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), op, acc)
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(blk), alStr(op))) {
		return alWrap((acc + 1))
	} else {
		return acc
	}
}

// Count of `op` (see xa-air-opt-loop-st-count) in function `fname` of module `m`, or -1 when it is missing.
func xaAirOptLoopStN(m any, fname any, op any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	if (fn == nil) {
		return -1
	} else {
		return xaAirOptLoopStCount(xaAirFnBlocks(fn), 0, alLen(xaAirFnBlocks(fn)), op, 0)
	}
}

// P9 loop-v2 fixtures: nested loop `kind`+`len-of` propagation, affine reverse scan `n-1-i`, and direct `f64-vec` sub map.
func xaAirOptLoopStV2Src() any {
	return alCat("  (func lp_nested ((v val ((kind i64-vec))) (rows i64) (cols i64)) -> (i64)\n", "    (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (rows i64) (cols i64))\n", "      (= (ln0 i64) (l.load (type i64) v (i 3)) (facts (len-of v))) (jump (ohdr (i 0) (i 0) v ln0)))\n", "    (block ohdr ((r i64) (acc i64) (ov val) (oln i64)) (attrs loop-header) (= (oc b1) (l.lt r rows))\n", "      (br oc op_in odone)) (block op_in () (= (base i64) (l.mul r cols)) (jump (ihdr (i 0) acc ov oln)))\n", "    (block ihdr ((c i64) (iacc i64) (iv val) (iln i64)) (attrs loop-header) (= (ic b1) (l.lt c cols))\n", "      (br ic ibody idon)) (block ibody () (= (idx i64) (l.add base c)) (= (ok b1) (l.ult idx iln))\n", "      (br ok ird ioob)) (block ird () (= (e i64) (l.loadx (type i64) iv idx (i 8) (i 11)))\n", "      (= (ia2 i64) (l.add iacc e)) (= (c2 i64) (l.add c (i 1))) (jump (ihdr c2 ia2 iv iln)))\n", "    (block ioob () (attrs cold) (trap (sym bounds))) (block idon () (= (r2 i64) (l.add r (i 1)))\n", "      (jump (ohdr r2 iacc ov oln))) (block odone () (ret acc)))\n", "  (func lp_rev ((v val ((kind i64-vec))) (n i64)) -> (i64) (attrs (effects read trap div noreturn) loop-opt)\n", "    (block entry ((v val ((kind i64-vec))) (n i64)) (= (nm1 i64) (l.sub n (i 1))) (jump (hdr (i 0) (i 0))))\n", "    (block hdr ((i i64) (acc i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done)) (block body ()\n", "      (= (ri i64) (l.sub nm1 i)) (= (ln i64) (l.load (type i64) v (i 3))) (= (ok b1) (l.ult ri ln))\n", "      (br ok rd oob)) (block rd () (= (e i64) (l.loadx (type i64) v ri (i 8) (i 11)))\n", "      (= (a2 i64) (l.add acc e)) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2 a2))) (block oob () (attrs cold)\n", "      (trap (sym bounds))) (block done () (ret acc)))\n", "  (func lp_fsub ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n", "    (attrs (effects read write trap div noreturn) loop-opt)\n", "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n", "      (jump (hdr (i 0)))) (block hdr ((i i64)) (attrs loop-header) (= (c b1) (l.lt i n)) (br c body done))\n", "    (block body () (= (xa f64) (l.loadx (type f64) a i (i 8) (i 11)))\n", "      (= (xb f64) (l.loadx (type f64) b i (i 8) (i 11))) (= (df f64) (l.fsub xa xb))\n", "      (l.storex (type f64) d i (i 8) (i 11) df) (= (i2 i64) (l.add i (i 1))) (jump (hdr i2))) (block done ()\n", "      (ret d)))\n")
}

// Parses the fixtures, runs the loop pass and verifies both modules: returns (m0 m verify-in verify-out), or the
// parse error message.
func xaAirOptLoopStMod() any {
	src := alCat("(air-module loop_st (attrs privileged)\n", alCat(xaAirOptLoopStBceSrc(), alCat(xaAirOptLoopStSrSrc(), alCat(xaAirOptLoopStV2Src(), alCat(xaAirOptLoopStWfSrc(), alCat(xaAirOptLvStSrc(), ")\n"))))))
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alTail(pr)
	} else {
		m := xaAirOptLoopMod(alTail(pr))
		v0 := xaAirVerifyModOpts(alTail(pr), true)
		v1 := xaAirVerifyModOpts(m, true)
		return []any{alTail(pr), m, (!(alHead(v0) == nil)), (!(alHead(v1) == nil))}
	}
}

// Debugging entry (`alien-compiler --call xa-air-opt-loop-dump --file-arg f.air`): the loop pass applied to an AIR
// module text, printed back, or the parse error.
func xaAirOptLoopDump(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alTail(pr)
	} else {
		return xaAirPrintMod(xaAirOptLoopMod(alTail(pr)))
	}
}

// The `lp_bce` fixture without its `loop-opt` attribute is returned unchanged.
func xaAirOptLoopStNoattr(m0 any) any {
	fn := xaAirOptLicmStFindFn(m0, "lp_bce")
	bare := func() any {
		if (fn == nil) {
			return nil
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirFnBlocks(fn),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				nil,
			)
		}
	}()
	return ((!(bare == nil)) && alEq(xaAirOptLoopFn(bare), bare))
}

// True when adding `extra-attr` to fixture `fname` prevents `xa-air-opt-loop-fn` from emitting `op`.
func xaAirOptLoopStAttrNovec(m0 any, fname any, extraAttr any, op any) any {
	fn := xaAirOptLicmStFindFn(m0, fname)
	fn1 := func() any {
		if (fn == nil) {
			return nil
		} else {
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirFnBlocks(fn),
				xaAirFnValtbl(fn),
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				alCons(extraAttr, xaAirFnAttrs(fn)),
			)
		}
	}()
	out := func() any { if (fn1 == nil) { return nil }; return xaAirOptLoopFn(fn1) }()
	return ((!(out == nil)) &&
		(xaAirOptLoopStCount(xaAirFnBlocks(out), 0, alLen(xaAirFnBlocks(out)), op, 0) == 0))
}

// Runs the loop-pass self-test: versioned, reduced and unrolled fixtures change as expected, the negative ones stay,
// and the transformed module passes the privileged AIR verifier. Returns nil on success or the failing check names.
func xaAirOptLoopSelftest() any {
	r := xaAirOptLoopStMod()
	if (!pairp(r)) {
		return []any{alCat("loop-parse: ", alStr(r))}
	} else {
		m0 := nth(0, r)
		m := nth(1, r)
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptLicmStCheck(nth(2, r), "loop-fixture-verify"),
				xaAirOptLicmStCheck(nth(3, r), "loop-out-verify"),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_bce", "l.ult") == 1), "loop-bce-check-gone"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_bce", alSym("loop-header")) == 3),
					"loop-bce-versioned-unrolled",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_bce", "v.add") == 1), "loop-bce-vec-add"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_var", alSym("loop-header")) == 1),
					"loop-bce-variant-vec",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_exit", "l.ult") == 1), "loop-bce-exit-repair"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_exit", alSym("loop-header")) == 3),
					"loop-bce-exit-versioned",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_exit", "v.add") == 1), "loop-bce-exit-vec-add"),
				xaAirOptLicmStCheck(xaAirOptLoopStNoattr(m0), "loop-no-attr"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_pass", alSym("loop-header")) == 2),
					"loop-bce-shared-exit-cloned",
				),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_pass", "l.ult") == 1),
					"loop-bce-shared-exit-check-gone",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_lsr", "l.mul") == 0), "loop-lsr-mul-reduced"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_lsr", alSym("loop-header")) == 1),
					"loop-lsr-no-unroll",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_sqr", "l.mul") == 1), "loop-lsr-variant-kept"),
				xaAirOptLicmStCheck(
					(xaAirOptLoopStN(m, "lp_unroll", alSym("loop-header")) == 5),
					"loop-unroll-4x",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_unroll", "l.mul") == 5), "loop-unroll-body"),
				xaAirOptLicmStCheck(
					alEq(xaAirOptLicmStFindFn(m, "lp_step0"), xaAirOptLicmStFindFn(m0, "lp_step0")),
					"loop-step0-untouched",
				),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_nested", "l.ult") == 1), "loop-nested-len-prop-bce"),
				xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_rev", "l.ult") == 1), "loop-affine-rev-bce"),
				xaAirOptLicmStCheck(
					alAnd(
						(xaAirOptLoopStN(m, "lp_fsub", "v.sub") == 2),
						func() any {
							return xaAirOptLvStDualOk(m, "lp_fsub", 2, 1)
						},
					),
					"loop-vec-fsub",
				),
				xaAirOptLicmStCheck(
					xaAirOptLoopStAttrNovec(m0, "lp_bce", "no-loop-vec", "v.add"),
					"loop-novec-red",
				),
				xaAirOptLicmStCheck(
					xaAirOptLoopStAttrNovec(m0, "lp_fsub", "no-loop-vec", "v.sub"),
					"loop-novec-map",
				),
				xaAirOptLicmStCheck(
					xaAirOptLoopStAttrNovec(m0, "lp_fsub", "acr-preempt", "v.sub"),
					"loop-acr-nomap",
				),
				xaAirOptLoopStWfChecks(m),
				xaAirOptLvStChecks(m),
			},
			nil,
		)
	}
}

// Writable-versioning, offset-index and BigInt-immediate checks over the transformed fixtures, plus the ACR
// revocation of the versioned fill: nil when all pass, else the failure list.
func xaAirOptLoopStWfChecks(m any) any {
	wf := xaAirOptLicmStFindFn(m, "lp_wf")
	uf := func() any { if (wf == nil) { return nil }; return xaAirOptLoopUnforceFn(wf) }()
	um := func() any { if (uf == nil) { return nil }; return xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{uf}, xaAirModAttrs(m)) }()
	cf := xaAirOptLicmStFindFn(m, "lp_const")
	ucf := func() any { if (cf == nil) { return nil }; return xaAirOptLoopUnforceFn(cf) }()
	ucm := func() any { if (ucf == nil) { return nil }; return xaAirMkMod(xaAirModName(m), xaAirModData(m), []any{ucf}, xaAirModAttrs(m)) }()
	return xaAirOptLicmStFails(
		[]any{
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wf", alSym("lv-wdisp")) == 1), "loop-wf-dispatch"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wf", alSym("lv-wfh")) == 1), "loop-wf-fast-header"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wf", "l.ult") == 1), "loop-wf-bounds-forced"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wf", "call.rt") == 3), "loop-wf-probe-forced"),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_wfa", alSym("lv-wdisp")) == 0),
				"loop-wf-alloc-kept",
			),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wfa", "l.ult") == 1), "loop-wf-alloc-bounds-forced"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_wfa", "call.rt") == 4), "loop-wf-alloc-probes-kept"),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_off", "l.ult") == 2), "loop-bce-offset-forms"),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_off", alSym("loop-header")) >= 2),
				"loop-bce-offset-versioned",
			),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_big", "l.mul") == 1), "loop-lsr-bigint-imm-kept"),
			xaAirOptLicmStCheck(
				((xaAirOptLoopStN(m, "lp_r4", "l.ult") == 4) &&
					(xaAirOptLoopStN(m, "lp_r4", alSym("loop-header")) == 2)),
				"loop-bce-r4-split-spine",
			),
			xaAirOptLicmStCheck(
				((xaAirOptLoopStN(m, "lp_eq", "l.ult") == 2) &&
					(xaAirOptLoopStN(m, "lp_eq", alSym("loop-header")) == 2)),
				"loop-bce-eq-guard",
			),
			xaAirOptLicmStCheck(
				((xaAirOptLoopStN(m, "lp_inc", "l.ult") == 2) &&
					(xaAirOptLoopStN(m, "lp_inc", alSym("loop-header")) == 2)),
				"loop-bce-incl-offset-guard",
			),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_lmax", alSym("loop-header")) == 1),
				"loop-bce-limit-max-no-wrap",
			),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_lmin", alSym("loop-header")) == 1),
				"loop-bce-limit-min-no-wrap",
			),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_tagent", alSym("loop-header")) == 2),
				"loop-entry-tag-test-not-proof",
			),
			xaAirOptLicmStCheck(
				((!(um == nil)) &&
					(xaAirOptLoopStN(um, "lp_wf", alSym("lv-wfh")) == 0) &&
					(xaAirOptLoopStN(um, "lp_wf", "call.rt") == 2) &&
					(!(alHead(xaAirVerifyModOpts(um, true)) == nil))),
				"loop-wf-acr-revoked",
			),
			xaAirOptLicmStCheck((xaAirOptLoopStN(m, "lp_scaled", "l.ult") == 1), "loop-bce-scaled-form"),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_scaled", alSym("loop-header")) >= 2),
				"loop-bce-scaled-versioned",
			),
			xaAirOptLicmStCheck(
				(xaAirOptLoopStN(m, "lp_const", alSym("lv-wdisp")) == 1),
				"loop-wf-const-dispatch",
			),
			xaAirOptLicmStCheck(
				((!(ucm == nil)) &&
					(xaAirOptLoopStN(ucm, "lp_const", alSym("lv-wfh")) == 0) &&
					(xaAirOptLoopStN(ucm, "lp_const", "l.fadd") == 1) &&
					(!(alHead(xaAirVerifyModOpts(ucm, true)) == nil))),
				"loop-wf-const-acr-revoked",
			),
		},
		nil,
	)
}

// Build local `vname -> ins` map over instructions `insts[i..n)` of one block.
// local
func xaAirOptLicmBlkDmap(insts any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		return xaAirOptLicmBlkDmap(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return alPut(m, nth(0, alHead(dsts)), ins) }; return m }(),
		)
	}
}

// Worklist walk over `l.and` / `l.zext` / `l.ne 0` conjunction terms in `dmap`, returning `(ge0 . ltm)`.
// local
func xaAirOptLicmConjFacts(wl any, dmap any, ge0 any, ltm any, steps int64) any {
	if ((wl == nil) || (steps <= 0)) {
		return alCons(ge0, ltm)
	} else {
		vn := alHead(wl)
		rest := alTail(wl)
		if (!(alHas(dmap, vn))) {
			return xaAirOptLicmConjFacts(rest, dmap, ge0, ltm, alWrap((steps - 1)))
		} else {
			ins := alGet(dmap, vn)
			op := xaAirOptLicmOpstr(xaAirInstOp(ins))
			as := xaAirInstArgs(ins)
			if (alEqual(op, "l.ne") &&
				(xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alEqual(xaAirOptLoopImm(nth(1, as)), 0)) {
				return xaAirOptLicmConjFacts(alCons(nth(1, nth(0, as)), rest), dmap, ge0, ltm, alWrap((steps - 1)))
			} else if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alTruthy(xaAirOptLicmVarP(nth(1, as)))) {
				return xaAirOptLicmConjFacts(alCons(nth(1, nth(1, as)), rest), dmap, ge0, ltm, alWrap((steps - 1)))
			} else if (alEqual(op, "l.and") &&
				(xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alTruthy(xaAirOptLicmVarP(nth(1, as)))) {
				return xaAirOptLicmConjFacts(
					alCons(nth(1, nth(0, as)), alCons(nth(1, nth(1, as)), rest)),
					dmap,
					ge0,
					ltm,
					alWrap((steps - 1)),
				)
			} else if (alEqual(op, "l.ge") &&
				(xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alTruthy(func() any {
					k := xaAirOptLoopImm(nth(1, as))
					return (numberp(k) && (k >= 0))
				}())) {
				return xaAirOptLicmConjFacts(
					rest,
					dmap,
					alPut(ge0, nth(1, nth(0, as)), true),
					ltm,
					alWrap((steps - 1)),
				)
			} else if (alEqual(op, "l.lt") &&
				(xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alTruthy(func() any {
					k := xaAirOptLoopImm(nth(1, as))
					return (numberp(k) && (k > 0))
				}())) {
				v := nth(1, nth(0, as))
				k := xaAirOptLoopImm(nth(1, as))
				old := alGet(ltm, v)
				return xaAirOptLicmConjFacts(
					rest,
					dmap,
					ge0,
					alPut(ltm, v, func() any { if (numberp(old) && (old < k)) { return old }; return k }()),
					alWrap((steps - 1)),
				)
			} else if (alEqual(op, "l.ult") &&
				(xaListLen(as) == 2) &&
				alTruthy(xaAirOptLicmVarP(nth(0, as))) &&
				alTruthy(func() any {
					k := xaAirOptLoopImm(nth(1, as))
					return (numberp(k) && (k > 0))
				}())) {
				v := nth(1, nth(0, as))
				k := xaAirOptLoopImm(nth(1, as))
				old := alGet(ltm, v)
				return xaAirOptLicmConjFacts(
					rest,
					dmap,
					alPut(ge0, v, true),
					alPut(ltm, v, func() any { if (numberp(old) && (old < k)) { return old }; return k }()),
					alWrap((steps - 1)),
				)
			} else {
				return xaAirOptLicmConjFacts(rest, dmap, ge0, ltm, alWrap((steps - 1)))
			}
		}
	}
}

// Intersect `ge0` and `ltm` into `v -> K` (strictly proven `0 <= v < K`).
// local
func xaAirOptLicmIbJoin(ks any, ge0 any, ltm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		v := alHead(ks)
		return xaAirOptLicmIbJoin(
			alTail(ks),
			ge0,
			ltm,
			func() any { if alHas(ge0, v) { return alPut(acc, v, alGet(ltm, v)) }; return acc }(),
		)
	}
}

// Extract `idx-vname -> K` (`0 <= idx < K`) proven on the sole true-arm predecessor edge entering non-entry `pre`.
// local
func xaAirOptLicmCstrIbPre(pre any, predsM any, blocks any, bm any) any {
	if (!(numberp(pre) && (pre > 0))) {
		return nil
	} else {
		ps := alGet(predsM, pre)
		if (!(pairp(ps) && (alTail(ps) == nil))) {
			return nil
		} else {
			dp := alHead(ps)
			preNm := xaAirBlkName(alVecRef(blocks, pre))
			dblk := alVecRef(blocks, dp)
			term := xaAirBlkTerm(dblk)
			targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
			if (!((!(dp == pre)) &&
				(!(term == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br") &&
				(xaListLen(targs) == 3) &&
				alTruthy(xaAirOptLicmVarP(nth(0, targs))) &&
				alEqual(nth(1, nth(1, targs)), preNm) &&
				(!(alEqual(nth(1, nth(2, targs)), preNm))))) {
				return nil
			} else {
				dins := alGet(bm, dp)
				dmap := xaAirOptLicmBlkDmap(dins, 0, alLen(dins), map[any]any{})
				gl := xaAirOptLicmConjFacts([]any{nth(1, nth(0, targs))}, dmap, map[any]any{}, map[any]any{}, 64)
				ib := xaAirOptLicmIbJoin(mapKeys(alTail(gl)), alHead(gl), alTail(gl), map[any]any{})
				if (alLen(ib) == 0) {
					return nil
				} else {
					return ib
				}
			}
		}
	}
}

// Collect immutable constant string `(attr slen K)` definitions in `insts[i..n)` into `s-vname -> K`.
// local
func xaAirOptLicmCstrSlensInsts(insts any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		sl := func() any { if alTruthy(xaAirOptLicmDconstP(ins)) { return xaAirOptKbAttrInt(xaAirInstAttrs(ins), "slen") }; return nil }()
		return xaAirOptLicmCstrSlensInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (numberp(sl) && (sl > 0)) { return alPut(m, nth(0, alHead(xaAirInstDsts(ins))), sl) }; return m }(),
		)
	}
}

// Collect immutable constant string lengths across loop blocks `bids`.
// local
func xaAirOptLicmCstrSlensBlks(bids any, bm any, m any) any {
	if (bids == nil) {
		return m
	} else {
		insts := alGet(bm, alHead(bids))
		return xaAirOptLicmCstrSlensBlks(
			alTail(bids),
			bm,
			xaAirOptLicmCstrSlensInsts(insts, 0, alLen(insts), m),
		)
	}
}

// Build `(cons ib-m slen-m)` when `pre` has proven constant-bound index guards and loop uses immutable const strings.
func xaAirOptLicmCstrCtx(pre any, bids any, predsM any, blocks any, bm any) any {
	ib := xaAirOptLicmCstrIbPre(pre, predsM, blocks, bm)
	if (ib == nil) {
		return nil
	} else {
		sl0 := xaAirOptLicmCstrSlensBlks(bids, bm, map[any]any{})
		sl1 := func() any { if numberp(pre) { return xaAirOptLicmCstrSlensBlks([]any{pre}, bm, sl0) }; return sl0 }()
		if (alLen(sl1) == 0) {
			return nil
		} else {
			return alCons(ib, sl1)
		}
	}
}

// True when `(l.loadx (type i8) s idx (i 1) (i 14))` reads an immutable constant string at a preheader-proven in-bounds index.
func xaAirOptLicmCstrLoadxOkP(args any, cx any) any {
	ccx := alVecRef(cx, 12)
	if ((ccx == nil) || (!(xaListLen(args) == 5))) {
		return nil
	} else {
		ty := nth(0, args)
		s := nth(1, args)
		ix := nth(2, args)
		sc := nth(3, args)
		off := nth(4, args)
		if (!(pairp(ty) &&
			alEq(alHead(ty), alSym("imm-type")) &&
			alEqual(nth(1, ty), "i8") &&
			alTruthy(xaAirOptLicmVarP(s)) &&
			alTruthy(xaAirOptLicmVarP(ix)) &&
			alEqual(xaAirOptLoopImm(sc), 1) &&
			alEqual(xaAirOptLoopImm(off), 14))) {
			return nil
		} else {
			slen := alGet(alTail(ccx), xaAirOptLicmResolve(nth(1, s), alVecRef(cx, 8), 0))
			k := alGet(alHead(ccx), xaAirOptLicmResolve(nth(1, ix), alVecRef(cx, 8), 0))
			return (numberp(slen) && numberp(k) && (k > 0) && (k <= slen))
		}
	}
}

// True when `v` has a `(kind strbuf)` fact in `valtbl`.
// local
func xaAirSbbStrbufP(v any, valtbl any) any {
	return xaAirSbbHasKindP(xaAirVValFacts(v, valtbl), "strbuf")
}

// local
func xaAirSbbHasKindP(fs any, k any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "kind") &&
		pairp(alTail(alHead(fs))) &&
		alEqual(alStr(nth(1, alHead(fs))), k)) {
		return true
	} else {
		return xaAirSbbHasKindP(alTail(fs), k)
	}
}

// Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
// Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
// local
func xaAirSbbMatchCap(cblk any, blkidx any, valtbl any, needSbP any) any {
	insts := xaAirBlkInsts(cblk)
	tm := xaAirBlkTerm(cblk)
	if ((!(alLen(insts) == 4)) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
		return nil
	} else {
		i0 := alVecRef(insts, 0)
		i1 := alVecRef(insts, 1)
		i2 := alVecRef(insts, 2)
		i3 := alVecRef(insts, 3)
		a0 := xaAirInstArgs(i0)
		a1 := xaAirInstArgs(i1)
		a2 := xaAirInstArgs(i2)
		a3 := xaAirInstArgs(i3)
		d0 := xaAirInstDsts(i0)
		d1 := xaAirInstDsts(i1)
		d2 := xaAirInstDsts(i2)
		d3 := xaAirInstDsts(i3)
		tas := xaAirTermArgs(tm)
		if (!(alEqual(alStr(xaAirInstOp(i0)), "l.load") &&
			alEqual(alStr(xaAirInstOp(i1)), "l.load") &&
			alEqual(alStr(xaAirInstOp(i2)), "l.add") &&
			alEqual(alStr(xaAirInstOp(i3)), "l.ule") &&
			pairp(d0) &&
			pairp(d1) &&
			pairp(d2) &&
			pairp(d3) &&
			(xaListLen(a0) == 3) &&
			(xaListLen(a1) == 3) &&
			(xaListLen(a2) == 2) &&
			(xaListLen(a3) == 2) &&
			alEq(xaAirVOpTag(nth(0, a0)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, a0))), "i64") &&
			alEq(xaAirVOpTag(nth(0, a1)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, a1))), "i64") &&
			alEq(xaAirVOpTag(nth(1, a0)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a0)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a0)), 3) &&
			alEq(xaAirVOpTag(nth(1, a1)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, a1)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a1)), 11) &&
			alEqual(xaAirVOpArg1(nth(1, a0)), xaAirVOpArg1(nth(1, a1))) &&
			((!alTruthy(needSbP)) || alTruthy(xaAirSbbStrbufP(xaAirVOpArg1(nth(1, a0)), valtbl))) &&
			alEq(xaAirVOpTag(nth(0, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a2)), xaAirVDstName(alHead(d0))) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(nth(1, a2))) &&
			alEq(xaAirVOpTag(nth(0, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, a3)), xaAirVDstName(alHead(d2))) &&
			alEq(xaAirVOpTag(nth(1, a3)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a3)), xaAirVDstName(alHead(d1))) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, tas)), xaAirVDstName(alHead(d3))) &&
			alEq(xaAirVOpTag(nth(1, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(1, tas)) == nil) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil))) {
			return nil
		} else {
			fid := alGet(blkidx, xaAirVOpArg1(nth(1, tas)))
			a := xaAirVOpArg1(nth(1, a2))
			if ((!(fid == nil)) && (a >= 1) && (a <= 8)) {
				return []any{
					xaAirBlkId(cblk),
					xaAirVOpArg1(nth(1, a0)),
					xaAirVDstName(alHead(d0)),
					xaAirVDstName(alHead(d1)),
					a,
					fid,
					xaAirVOpArg1(nth(2, tas)),
					xaAirVDstName(alHead(d2)),
					xaAirVDstName(alHead(d3)),
				}
			} else {
				return nil
			}
		}
	}
}

// True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
// local
func xaAirSbbImmStrP(v any, valtbl any) any {
	return xaAirOptLicmStrKindP(xaAirVValFacts(v, valtbl))
}

// True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
// local
func xaAirSbbUsesNoneP(as any, forbid any) any {
	if (as == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(as)), alSym("var")) && alHas(forbid, xaAirVOpArg1(alHead(as)))) {
		return nil
	} else {
		return xaAirSbbUsesNoneP(alTail(as), forbid)
	}
}

// Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
// or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
// local
func xaAirSbbMatchFast(fblk any, cap_2 any, blkidx any, valtbl any, extraForb any) any {
	sb := alVecRef(cap_2, 1)
	ln := alVecRef(cap_2, 2)
	f0 := func() any { if (extraForb == nil) { return map[any]any{} }; return extraForb }()
	forb := alPut(alPut(alPut(alPut(alPut(f0, sb, true), ln, true), alVecRef(cap_2, 3), true), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
	insts := xaAirBlkInsts(fblk)
	n := alLen(insts)
	tm := xaAirBlkTerm(fblk)
	if ((n < 3) || (tm == nil) || (!(alEqual(alStr(xaAirTermOp(tm)), "jump")))) {
		return nil
	} else {
		sx := alVecRef(insts, alWrap((n - 3)))
		ad := alVecRef(insts, alWrap((n - 2)))
		st := alVecRef(insts, alWrap((n - 1)))
		sxa := xaAirInstArgs(sx)
		ada := xaAirInstArgs(ad)
		sta := xaAirInstArgs(st)
		add := xaAirInstDsts(ad)
		tas := xaAirTermArgs(tm)
		jref := func() any { if (pairp(tas) && (alTail(tas) == nil) && alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref"))) { return alHead(tas) }; return nil }()
		jargs := func() any { if (jref == nil) { return nil }; return xaAirVOpArg2(jref) }()
		jn := xaListLen(jargs)
		if (!(alEqual(alStr(xaAirInstOp(sx)), "l.storex") &&
			(xaListLen(sxa) == 6) &&
			alEq(xaAirVOpTag(nth(1, sxa)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, sxa)), sb) &&
			alEq(xaAirVOpTag(nth(2, sxa)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(2, sxa)), ln) &&
			alEq(xaAirVOpTag(nth(3, sxa)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(3, sxa)), 1) &&
			alEq(xaAirVOpTag(nth(4, sxa)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(4, sxa)), 19) &&
			alTruthy(xaAirSbbUsesNoneP([]any{nth(5, sxa)}, forb)) &&
			alEqual(alStr(xaAirInstOp(ad)), "l.add") &&
			pairp(add) &&
			(xaListLen(ada) == 2) &&
			alEq(xaAirVOpTag(nth(0, ada)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, ada)), ln) &&
			alEq(xaAirVOpTag(nth(1, ada)), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(nth(1, ada))) &&
			alEqual(alStr(xaAirInstOp(st)), "l.store") &&
			(xaListLen(sta) == 4) &&
			alEq(xaAirVOpTag(nth(0, sta)), alSym("imm-type")) &&
			alEqual(alStr(xaAirVOpArg1(nth(0, sta))), "i64") &&
			alEq(xaAirVOpTag(nth(1, sta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, sta)), sb) &&
			alEq(xaAirVOpTag(nth(2, sta)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, sta)), 3) &&
			alEq(xaAirVOpTag(nth(3, sta)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(3, sta)), xaAirVDstName(alHead(add))) &&
			(!(jref == nil)) &&
			((jn == 1) || (jn == 2)) &&
			alEq(xaAirVOpTag(nth(0, jargs)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(0, jargs)), sb) &&
			((jn == 1) ||
				(alEq(xaAirVOpTag(nth(1, jargs)), alSym("imm-i")) && alEqual(xaAirVOpArg1(nth(1, jargs)), 1))) &&
			alTruthy(xaAirSbbPureSliceP(insts, 0, alWrap((n - 3)), forb, valtbl)))) {
			return nil
		} else {
			jid := alGet(blkidx, xaAirVOpArg1(jref))
			w := xaAirVOpArg1(nth(1, ada))
			if ((!(jid == nil)) && (w >= 1) && (w <= 8)) {
				return []any{
					reverse(xaAirOptGvnPrefix(insts, 0, alWrap((n - 3)), nil)),
					sx,
					w,
					jid,
					(jn == 2),
					tm,
					xaAirVDstName(alHead(add)),
				}
			} else {
				return nil
			}
		}
	}
}

// True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
// that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
// local
func xaAirSbbPureSliceP(insts []any, i int64, n int64, forbid any, valtbl any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		okOp := func() any {
			if (alEqual(op, "l.add") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.mul") ||
				alEqual(op, "l.and") ||
				alEqual(op, "l.or") ||
				alEqual(op, "l.xor") ||
				alEqual(op, "l.shl") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.zext") ||
				alEqual(op, "l.sext") ||
				alEqual(op, "l.trunc") ||
				alEqual(op, "l.bswap") ||
				alEqual(op, "l.val.bits") ||
				alEqual(op, "l.fix.word") ||
				alEqual(op, "h.const")) {
				return true
			} else if (alEqual(op, "l.loadx") &&
				pairp(as) &&
				pairp(alTail(as)) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
				(!(alTruthy(xaAirOptLicmTagP(xaAirInstAttrs(ins), "volatile")))) &&
				alTruthy(xaAirSbbImmStrP(xaAirVOpArg1(nth(1, as)), valtbl))) {
				return true
			} else {
				return nil
			}
		}()
		if (alTruthy(okOp) && alTruthy(xaAirSbbUsesNoneP(as, forbid))) {
			return xaAirSbbPureSliceP(insts, alWrap((i + 1)), n, forbid, valtbl)
		} else {
			return nil
		}
	}
}

// Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
// to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
// local
func xaAirSbbMatchJoin(jblk any, pwfP any, blkidx any, valtbl any, extraForb any) any {
	ps := xaAirBlkParams(jblk)
	insts := xaAirBlkInsts(jblk)
	n := alLen(insts)
	tm := xaAirBlkTerm(jblk)
	if ((tm == nil) || (!(xaListLen(ps) == func() any { if alTruthy(pwfP) { return 2 }; return 1 }()))) {
		return nil
	} else {
		sbP := xaAirVDstName(nth(0, ps))
		pwfNm := func() any { if alTruthy(pwfP) { return xaAirVDstName(nth(1, ps)) }; return nil }()
		f0 := func() any { if (extraForb == nil) { return map[any]any{} }; return extraForb }()
		forb := func() any { if (pwfNm == nil) { return alPut(f0, sbP, true) }; return alPut(alPut(f0, sbP, true), pwfNm, true) }()
		top := alStr(xaAirTermOp(tm))
		tas := xaAirTermArgs(tm)
		if (alTruthy(pwfP) &&
			alEqual(top, "br") &&
			(n >= 1) &&
			(xaListLen(tas) == 3) &&
			alEq(xaAirVOpTag(nth(0, tas)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(2, tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(nth(2, tas)) == nil)) {
			last := alVecRef(insts, alWrap((n - 1)))
			la := xaAirInstArgs(last)
			ld := xaAirInstDsts(last)
			c2id := alGet(blkidx, xaAirVOpArg1(nth(2, tas)))
			if ((!(c2id == nil)) &&
				alEqual(alStr(xaAirInstOp(last)), "l.eq") &&
				pairp(ld) &&
				alEqual(xaAirVDstName(alHead(ld)), xaAirVOpArg1(nth(0, tas))) &&
				(xaListLen(la) == 2) &&
				alEq(xaAirVOpTag(nth(0, la)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, la)), pwfNm) &&
				alEq(xaAirVOpTag(nth(1, la)), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(nth(1, la)), 0) &&
				alTruthy(xaAirSbbPureSliceP(insts, 0, alWrap((n - 1)), forb, valtbl))) {
				return []any{
					xaAirBlkId(jblk),
					sbP,
					reverse(xaAirOptGvnPrefix(insts, 0, alWrap((n - 1)), nil)),
					c2id,
					xaAirVDstName(alHead(ld)),
					pwfNm,
				}
			} else {
				return nil
			}
		} else if (alEqual(top, "jump") &&
			(xaListLen(tas) == 1) &&
			alEq(xaAirVOpTag(alHead(tas)), alSym("blk-ref")) &&
			(xaAirVOpArg2(alHead(tas)) == nil) &&
			alTruthy(xaAirSbbPureSliceP(insts, 0, n, forb, valtbl))) {
			c2id := alGet(blkidx, xaAirVOpArg1(alHead(tas)))
			if (c2id == nil) {
				return nil
			} else {
				return []any{xaAirBlkId(jblk), sbP, reverse(xaAirOptGvnPrefix(insts, 0, n, nil)), c2id, nil, pwfNm}
			}
		} else {
			return nil
		}
	}
}

// Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
// local
func xaAirSbbChain(cid any, expSb any, blocks any, blkidx any, predCnt any, valtbl any, cforb any, seen any, rem int64, acc any) any {
	if ((rem <= 0) || alHas(seen, cid)) {
		return reverse(acc)
	} else {
		cap_2 := xaAirSbbMatchCap(alVecRef(blocks, cid), blkidx, valtbl, (expSb == nil))
		if ((cap_2 == nil) || ((!(expSb == nil)) && (!(alEqual(alVecRef(cap_2, 1), expSb))))) {
			return reverse(acc)
		} else {
			fid := alVecRef(cap_2, 5)
			cf1 := alPut(alPut(func() any { if (cforb == nil) { return map[any]any{} }; return cforb }(), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
			cf2 := func() any { if (expSb == nil) { return cf1 }; return alPut(alPut(cf1, alVecRef(cap_2, 2), true), alVecRef(cap_2, 3), true) }()
			fst := func() any { if alEqual(alGet(predCnt, fid), 1) { return xaAirSbbMatchFast(alVecRef(blocks, fid), cap_2, blkidx, valtbl, cf2) }; return nil }()
			if (fst == nil) {
				return reverse(acc)
			} else {
				jid := alVecRef(fst, 3)
				cf3 := alPut(cf2, alVecRef(fst, 6), true)
				jn := func() any { if (rem > 1) { return xaAirSbbMatchJoin(alVecRef(blocks, jid), alVecRef(fst, 4), blkidx, valtbl, cf3) }; return nil }()
				if (jn == nil) {
					return reverse(alCons([]any{cap_2, fst, nil}, acc))
				} else {
					c2 := nth(3, jn)
					if (xaAirSbbMatchCap(alVecRef(blocks, c2), blkidx, valtbl, nil) == nil) {
						return reverse(alCons([]any{cap_2, fst, nil}, acc))
					} else {
						return xaAirSbbChain(
							c2,
							nth(1, jn),
							blocks,
							blkidx,
							predCnt,
							valtbl,
							cf3,
							alPut(seen, cid, true),
							alWrap((rem - 1)),
							alCons([]any{cap_2, fst, jn}, acc),
						)
					}
				}
			}
		}
	}
}

// Add all defs from instruction list `is` into set `m`.
// local
func xaAirSbbAddDefs(is any, m any) any {
	if (is == nil) {
		return m
	} else {
		ds := xaAirInstDsts(alHead(is))
		return xaAirSbbAddDefs(
			alTail(is),
			func() any { if pairp(ds) { return alPut(m, xaAirVDstName(alHead(ds)), true) }; return m }(),
		)
	}
}

// Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
// before `J_k`) and internal defined SSA vars of chain `ch`.
// local
func xaAirSbbAddCold(blk any, blkidx any, bset any, depth int64) any {
	if ((depth <= 0) || (blk == nil)) {
		return bset
	} else {
		id := xaAirBlkId(blk)
		if alHas(bset, id) {
			return bset
		} else {
			b1 := alPut(bset, id, true)
			tm := xaAirBlkTerm(blk)
			op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			tas := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
			if ((alEqual(op, "jump") || alEqual(op, "br")) && pairp(tas)) {
				return xaAirSbbAddColdRefs(tas, blkidx, b1, alWrap((depth - 1)))
			} else {
				return b1
			}
		}
	}
}

// local
func xaAirSbbAddColdRefs(tas any, blkidx any, bset any, depth int64) any {
	if (tas == nil) {
		return bset
	} else {
		a := alHead(tas)
		tid := func() any { if alEq(xaAirVOpTag(a), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(a)) }; return nil }()
		return xaAirSbbAddColdRefs(
			alTail(tas),
			blkidx,
			func() any { if ((tid == nil) || alHas(bset, tid)) { return bset }; return alPut(bset, tid, true) }(),
			depth,
		)
	}
}

// local
func xaAirSbbChainSets(ch any, blocks any, blkidx any, bset any, dset any, firstP any) any {
	if (ch == nil) {
		return alCons(bset, dset)
	} else {
		e := alHead(ch)
		cap_2 := nth(0, e)
		fst := nth(1, e)
		jn := nth(2, e)
		b1 := alPut(bset, alVecRef(cap_2, 5), true)
		d0 := alPut(alPut(alPut(dset, alVecRef(fst, 6), true), alVecRef(cap_2, 7), true), alVecRef(cap_2, 8), true)
		d0b := func() any { if alTruthy(firstP) { return d0 }; return alPut(alPut(d0, alVecRef(cap_2, 2), true), alVecRef(cap_2, 3), true) }()
		d1 := xaAirSbbAddDefs(alVecRef(fst, 0), d0b)
		if ((jn == nil) || (alTail(ch) == nil)) {
			return xaAirSbbChainSets(alTail(ch), blocks, blkidx, b1, d1, nil)
		} else {
			jid := nth(0, jn)
			jblk := alVecRef(blocks, jid)
			jtm := xaAirBlkTerm(jblk)
			jtas := func() any { if (jtm == nil) { return nil }; return xaAirTermArgs(jtm) }()
			pwfId := func() any {
				if (alEqual(alStr(xaAirTermOp(jtm)), "br") &&
					(xaListLen(jtas) == 3) &&
					alEq(xaAirVOpTag(nth(1, jtas)), alSym("blk-ref"))) {
					return alGet(blkidx, xaAirVOpArg1(nth(1, jtas)))
				} else {
					return nil
				}
			}()
			c2 := nth(0, alHead(alTail(ch)))
			c2id := alVecRef(c2, 0)
			g2id := alGet(blkidx, alVecRef(c2, 6))
			b2 := alPut(alPut(b1, jid, true), c2id, true)
			b3 := func() any { if (g2id == nil) { return b2 }; return alPut(b2, g2id, true) }()
			b4 := func() any { if (pwfId == nil) { return b3 }; return xaAirSbbAddCold(alVecRef(blocks, pwfId), blkidx, b3, 2) }()
			peq := nth(4, jn)
			pnm := nth(5, jn)
			d1b := alPut(d1, nth(1, jn), true)
			d1c := func() any { if (pnm == nil) { return d1b }; return alPut(d1b, pnm, true) }()
			d2 := xaAirSbbAddDefs(
				nth(2, jn),
				func() any { if (peq == nil) { return d1c }; return alPut(d1c, peq, true) }(),
			)
			return xaAirSbbChainSets(alTail(ch), blocks, blkidx, b4, d2, nil)
		}
	}
}

// Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
// local
func xaAirSbbCloneInsts(is any, pfx any, vm any, valtbl any, taken any, acc any) any {
	if (is == nil) {
		return []any{acc, vm, taken}
	} else {
		ins := alHead(is)
		ds := xaAirInstDsts(ins)
		nargs := xaAirOptSubstOps(xaAirInstArgs(ins), vm, nil)
		hasD := (pairp(ds) && (alTail(ds) == nil))
		onm := func() any { if alTruthy(hasD) { return xaAirVDstName(alHead(ds)) }; return nil }()
		nnm := func() any { if alTruthy(hasD) { return xaAirOptLoopFreshBlk(alCat(pfx, onm), "_", 0, valtbl, taken) }; return nil }()
		tk1 := func() any { if alTruthy(hasD) { return alPut(taken, nnm, true) }; return taken }()
		nds := func() any { if alTruthy(hasD) { return []any{[]any{nnm, xaAirVDstType(alHead(ds))}} }; return ds }()
		nins := xaAirMkInst(
			nds,
			xaAirInstOp(ins),
			nargs,
			xaAirInstFacts(ins),
			xaAirInstSrc(ins),
			xaAirInstAttrs(ins),
		)
		return xaAirSbbCloneInsts(
			alTail(is),
			pfx,
			func() any { if alTruthy(hasD) { return alPut(vm, onm, []any{alSym("var"), nnm}) }; return vm }(),
			valtbl,
			tk1,
			alCons(nins, acc),
		)
	}
}

// Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
// local
func xaAirSbbBuildBody(ch any, sb any, ln any, off int64, need int64, pfx any, vm any, valtbl any, taken any, acc any) any {
	e := alHead(ch)
	cap_2 := nth(0, e)
	fst := nth(1, e)
	jn := nth(2, e)
	cl1 := xaAirSbbCloneInsts(alVecRef(fst, 0), pfx, vm, valtbl, taken, acc)
	vm1 := nth(1, cl1)
	tk1 := nth(2, cl1)
	sx := alVecRef(fst, 1)
	sxa := xaAirInstArgs(sx)
	vop := alHead(xaAirOptSubstOps([]any{nth(5, sxa)}, vm1, nil))
	nsx := xaAirMkInst(
		nil,
		"l.storex",
		[]any{
			nth(0, sxa),
			[]any{alSym("var"), sb},
			[]any{alSym("var"), ln},
			[]any{alSym("imm-i"), 1},
			[]any{alSym("imm-i"), alWrap((19 + off))},
			vop,
		},
		xaAirInstFacts(sx),
		xaAirInstSrc(sx),
		xaAirInstAttrs(sx),
	)
	a := alVecRef(cap_2, 4)
	w := alVecRef(fst, 2)
	need1 := func() any {
		c := alWrap((off + a))
		if (c > need) {
			return c
		} else {
			return need
		}
	}()
	off1 := alWrap((off + w))
	acc1 := alCons(nsx, nth(0, cl1))
	if (alTail(ch) == nil) {
		lnEnd := xaAirOptLoopFreshBlk(alCat(pfx, "ln_end"), "_", 0, valtbl, tk1)
		tk2 := alPut(tk1, lnEnd, true)
		iad := xaAirMkInst(
			[]any{[]any{lnEnd, "i64"}},
			"l.add",
			[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), off1}},
			nil,
			nil,
			nil,
		)
		ist := xaAirMkInst(
			nil,
			"l.store",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), sb},
				[]any{alSym("imm-i"), 3},
				[]any{alSym("var"), lnEnd},
			},
			nil,
			nil,
			nil,
		)
		ltm := alVecRef(fst, 5)
		jref := alHead(xaAirTermArgs(ltm))
		njargs := xaAirOptSubstOps(xaAirVOpArg2(jref), vm1, nil)
		ntm := xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), xaAirVOpArg1(jref), njargs}},
			xaAirTermSrc(ltm),
			xaAirTermAttrs(ltm),
		)
		return []any{alCons(ist, alCons(iad, acc1)), off1, need1, ntm, tk2}
	} else {
		vm2 := alPut(vm1, nth(1, jn), []any{alSym("var"), sb})
		cl2 := xaAirSbbCloneInsts(nth(2, jn), pfx, vm2, valtbl, tk1, acc1)
		return xaAirSbbBuildBody(
			alTail(ch),
			sb,
			ln,
			off1,
			need1,
			pfx,
			nth(1, cl2),
			valtbl,
			nth(2, cl2),
			nth(0, cl2),
		)
	}
}

// Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
// local
func xaAirSbbScan(blocks []any, b int64, nb int64, blkidx any, predCnt any, valtbl any, taken any, skipM any, edits any, extra any, seq int64) any {
	if (b >= nb) {
		return []any{edits, reverse(extra)}
	} else if alHas(skipM, b) {
		return xaAirSbbScan(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			predCnt,
			valtbl,
			taken,
			skipM,
			edits,
			extra,
			seq,
		)
	} else {
		ch := xaAirSbbChain(b, nil, blocks, blkidx, predCnt, valtbl, nil, map[any]any{}, 16, nil)
		if (xaListLen(ch) < 2) {
			return xaAirSbbScan(
				blocks,
				alWrap((b + 1)),
				nb,
				blkidx,
				predCnt,
				valtbl,
				taken,
				skipM,
				edits,
				extra,
				seq,
			)
		} else {
			lastJid := alVecRef(nth(1, alHead(reverse(ch))), 3)
			sets := xaAirSbbChainSets(ch, blocks, blkidx, alPut(map[any]any{}, b, true), map[any]any{}, true)
			bset := alDel(alHead(sets), lastJid)
			if (!(alTruthy(xaAirSbbNoEscapeP(blocks, 0, nb, bset, alTail(sets))))) {
				return xaAirSbbScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					valtbl,
					taken,
					skipM,
					edits,
					extra,
					seq,
				)
			} else {
				c0 := nth(0, alHead(ch))
				sb := alVecRef(c0, 1)
				ln := alVecRef(c0, 2)
				cp := alVecRef(c0, 3)
				cblk := alVecRef(blocks, b)
				cinsts := xaAirBlkInsts(cblk)
				pfx := alCat(xaAirOptLoopFreshBlk("sbb", "_", seq, valtbl, taken), "_")
				bfNm := xaAirOptLoopFreshBlk("sbb_f", "", seq, blkidx, taken)
				bsNm := xaAirOptLoopFreshBlk("sbb_s", "", seq, blkidx, alPut(taken, bfNm, true))
				tk2 := alPut(alPut(taken, bfNm, true), bsNm, true)
				bd := xaAirSbbBuildBody(ch, sb, ln, 0, 0, pfx, map[any]any{}, valtbl, tk2, nil)
				need := alVecRef(bd, 2)
				tk3 := alVecRef(bd, 4)
				leNm := xaAirOptLoopFreshBlk(alCat(pfx, "le"), "_", 0, valtbl, tk3)
				rmNm := xaAirOptLoopFreshBlk(alCat(pfx, "rm"), "_", 0, valtbl, alPut(tk3, leNm, true))
				okNm := xaAirOptLoopFreshBlk(
					alCat(pfx, "ok"),
					"_",
					0,
					valtbl,
					alPut(alPut(tk3, leNm, true), rmNm, true),
				)
				c1Nm := xaAirOptLoopFreshBlk(
					"sbb_c",
					"",
					seq,
					blkidx,
					alPut(alPut(alPut(tk3, leNm, true), rmNm, true), okNm, true),
				)
				tk4 := alPut(alPut(alPut(alPut(tk3, leNm, true), rmNm, true), okNm, true), c1Nm, true)
				ncInsts := xaAirListToVec(
					[]any{
						alVecRef(cinsts, 0),
						alVecRef(cinsts, 1),
						xaAirMkInst(
							[]any{[]any{leNm, "b1"}},
							"l.ule",
							[]any{[]any{alSym("var"), ln}, []any{alSym("var"), cp}},
							nil,
							nil,
							nil,
						),
					},
				)
				ncBlk := xaAirMkBlk(
					b,
					xaAirBlkName(cblk),
					xaAirBlkParams(cblk),
					ncInsts,
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), leNm},
							[]any{alSym("blk-ref"), c1Nm, nil},
							[]any{alSym("blk-ref"), bsNm, nil},
						},
						nil,
						nil,
					),
					xaAirBlkAttrs(cblk),
				)
				c1Blk := xaAirMkBlk(
					-1,
					c1Nm,
					nil,
					xaAirListToVec(
						[]any{
							xaAirMkInst(
								[]any{[]any{rmNm, "i64"}},
								"l.sub",
								[]any{[]any{alSym("var"), cp}, []any{alSym("var"), ln}},
								nil,
								nil,
								nil,
							),
							xaAirMkInst(
								[]any{[]any{okNm, "b1"}},
								"l.ule",
								[]any{[]any{alSym("imm-i"), need}, []any{alSym("var"), rmNm}},
								nil,
								nil,
								nil,
							),
						},
					),
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), okNm},
							[]any{alSym("blk-ref"), bfNm, nil},
							[]any{alSym("blk-ref"), bsNm, nil},
						},
						nil,
						nil,
					),
					nil,
				)
				bfBlk := xaAirMkBlk(-1, bfNm, nil, xaAirListToVec(reverse(alVecRef(bd, 0))), alVecRef(bd, 3), nil)
				bsBlk := xaAirMkBlk(
					-1,
					bsNm,
					nil,
					xaAirListToVec([]any{alVecRef(cinsts, 2), alVecRef(cinsts, 3)}),
					xaAirBlkTerm(cblk),
					[]any{"cold"},
				)
				skip1 := xaAirSbbMarkChain(ch, skipM)
				return xaAirSbbScan(
					blocks,
					alWrap((b + 1)),
					nb,
					blkidx,
					predCnt,
					valtbl,
					tk4,
					skip1,
					alPut(edits, b, ncBlk),
					alCons(bsBlk, alCons(bfBlk, alCons(c1Blk, extra))),
					alWrap((seq + 1)),
				)
			}
		}
	}
}

// local
func xaAirSbbMarkChain(ch any, m any) any {
	if (ch == nil) {
		return m
	} else {
		return xaAirSbbMarkChain(alTail(ch), alPut(m, alVecRef(nth(0, alHead(ch)), 0), true))
	}
}

// Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
func xaAirOptSbBatchFn(fn any) any {
	attrs := xaAirFnAttrs(fn)
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 6) ||
		alTruthy(xaAirVHasAttrP(attrs, "opt-size")) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn)))) {
		return xaAirOptSar3CancelFn(fn)
	} else {
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		predCnt := xaAirOptLDpPredCounts(blocks, 0, nb, blkidx, map[any]any{})
		res := xaAirSbbScan(
			blocks,
			0,
			nb,
			blkidx,
			predCnt,
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			0,
		)
		edits := nth(0, res)
		extra := nth(1, res)
		if (extra == nil) {
			return xaAirOptSar3CancelFn(fn)
		} else {
			merged := xaAirOptHMergeBlks(blocks, 0, nb, edits, nil)
			return xaAirOptSar3CancelFn(xaAirOptDceFn(xaAirOptRebuildFn(fn, xaAirOptLAppendBlks(merged, 0, nb, extra, nil))))
		}
	}
}

// Pure zero-alloc zero-fuel read-only runtime callees safe inside read-only PWF/PTW helpers (`ro-fns`).
func xaAirPwfRoRtOkP(rtn any) any {
	return alAnd(
		stringp(rtn),
		func() any {
			return alOr(
				stringEqAt(rtn, 0, "rt_err_"),
				func() any {
					return alOr(
						stringEqAt(rtn, 0, "rt_prim_oob"),
						func() any {
							return alOr(
								stringEqAt(rtn, 0, "rt_w1d_err_"),
								func() any {
									return (alEqual(rtn, "rt_sb_stack_err") ||
										alEqual(rtn, "rt_b_u8_vec_ref") ||
										alEqual(rtn, "rt_b_i32_vec_ref") ||
										alEqual(rtn, "rt_b_u8_vec_u16_at") ||
										alEqual(rtn, "rt_b_u8_vec_u32_at") ||
										alEqual(rtn, "rt_b_u8_vec_u56_at") ||
										alEqual(rtn, "rt_b_u8_vec_len") ||
										alEqual(rtn, "rt_b_i32_vec_len") ||
										alEqual(rtn, "rt_b_i64_vec_len") ||
										alEqual(rtn, "rt_b_f64_vec_len") ||
										alEqual(rtn, "rt_b_f32_vec_len"))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Scan block instructions for strict zero-store zero-alloc read-only purity; returns `(ok . callees)`.
func xaAirPwfRoScanInsts(insts any, i any, n any, cs any) any {
	if (i >= n) {
		return alCons(true, cs)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		if alTruthy(xaAirPwfRoOpP(op)) {
			return xaAirPwfRoScanInsts(insts, alWrap((i + 1)), n, cs)
		} else if (alEqual(op, "call.rt") && pairp(args) && alTruthy(xaAirPwfRoRtOkP(xaAirVCalleeName(args)))) {
			return xaAirPwfRoScanInsts(insts, alWrap((i + 1)), n, cs)
		} else if (alEqual(op, "call") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return xaAirPwfRoScanInsts(insts, alWrap((i + 1)), n, alCons(alStr(xaAirVOpArg1(alHead(args))), cs))
		} else {
			return alCons(nil, nil)
		}
	}
}

// Scan all blocks of a function for zero-store zero-alloc read-only purity; returns `(ok . callees)`.
func xaAirPwfRoScanBlks(blocks any, b any, nb any, cs any) any {
	if (b >= nb) {
		return alCons(true, cs)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
			return alCons(nil, nil)
		} else {
			ir := xaAirPwfRoScanInsts(xaAirBlkInsts(blk), 0, xaAirVNinsts(xaAirBlkInsts(blk)), cs)
			if (!alTruthy(alHead(ir))) {
				return alCons(nil, nil)
			} else if (alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "switch") ||
				alEqual(top, "ret") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")) {
				return xaAirPwfRoScanBlks(blocks, alWrap((b + 1)), nb, alTail(ir))
			} else if (alEqual(top, "tailcall") && pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
				return xaAirPwfRoScanBlks(
					blocks,
					alWrap((b + 1)),
					nb,
					alCons(alStr(xaAirVOpArg1(alHead(targs))), alTail(ir)),
				)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Collect candidate read-only functions mapping `name -> callee-list` (excluding `"acr-preempt"`).
func xaAirPwfRoCands(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := func() any { if vecp(blks) { return alLen(blks) }; return 0 }()
		ok0 := ((nb > 0) && (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "acr-preempt")))))
		sr := func() any { if alTruthy(ok0) { return xaAirPwfRoScanBlks(blks, 0, nb, nil) }; return alCons(nil, nil) }()
		return xaAirPwfRoCands(
			alTail(fns),
			func() any { if alTruthy(alHead(sr)) { return alPut(acc, alStr(xaAirFnName(fn)), alTail(sr)) }; return acc }(),
		)
	}
}

// True when every callee name in `cs` is present in candidate map `m`.
func xaAirPwfRoCsInP(cs any, m any) any {
	if (cs == nil) {
		return true
	} else if (!(alHas(m, alHead(cs)))) {
		return nil
	} else {
		return xaAirPwfRoCsInP(alTail(cs), m)
	}
}

// Single pruning round of the read-only callee greatest fixed point; returns `(m1 . changed)`.
func xaAirPwfRoPrune(ks any, m any, chg any) any {
	if (ks == nil) {
		return alCons(m, chg)
	} else {
		nm := alHead(ks)
		if alTruthy(xaAirPwfRoCsInP(alGet(m, nm), m)) {
			return xaAirPwfRoPrune(alTail(ks), m, chg)
		} else {
			return xaAirPwfRoPrune(alTail(ks), alDel(m, nm), true)
		}
	}
}

// Compute the transitive greatest fixed point of strictly read-only zero-alloc zero-store functions.
func xaAirPwfRoFnsGfp(fns any) any {
	return xaAirPwfRoGfpLoop(xaAirPwfRoCands(fns, map[any]any{}), 16)
}

// Iterate read-only candidate pruning until convergence (bounded to `rounds`, dropping all if unclosed).
func xaAirPwfRoGfpLoop(m any, rounds any) any {
	if (rounds <= 0) {
		return map[any]any{}
	} else {
		pr := xaAirPwfRoPrune(mapKeys(m), m, nil)
		if alTruthy(alTail(pr)) {
			return xaAirPwfRoGfpLoop(alHead(pr), alWrap((rounds - 1)))
		} else {
			return alHead(pr)
		}
	}
}

// Record caller `vps` param indices passed into any required `cplist` slot of a single call's `cargs`.
func xaAirPtwMarkCargs(cplist any, cargs any, vps any, used any) any {
	if (cplist == nil) {
		return used
	} else {
		ca := nth(alHead(alHead(cplist)), cargs)
		cv := func() any { if (ca == nil) { return nil }; return xaAirPwfVar(ca) }()
		return xaAirPtwMarkCargs(alTail(cplist), cargs, vps, xaAirPtwMarkVp(vps, cv, used))
	}
}

// Mark matching `(pidx . pnm)` entry in `vps` when `cv` equals `pnm`.
func xaAirPtwMarkVp(vps any, cv any, used any) any {
	if ((vps == nil) || (cv == nil)) {
		return used
	} else if alEqual(alTail(alHead(vps)), cv) {
		return alPut(used, alHead(alHead(vps)), true)
	} else {
		return xaAirPtwMarkVp(alTail(vps), cv, used)
	}
}

// Collect caller `vps` param indices forwarded to any candidate callee's required `plist` slots.
func xaAirPtwCallerUsed(cs any, cands any, vps any, used any) any {
	if (cs == nil) {
		return used
	} else {
		c := alHead(cs)
		cr := alGet(cands, alHead(alTail(c)))
		return xaAirPtwCallerUsed(
			alTail(cs),
			cands,
			vps,
			func() any { if (cr == nil) { return used }; return xaAirPtwMarkCargs(alVecRef(cr, 1), alTail(alTail(c)), vps, used) }(),
		)
	}
}

// Filter `vps` in original parameter order to entries whose index is present in `used`.
func xaAirPtwFilterVps(vps any, used any, acc any) any {
	if (vps == nil) {
		return reverse(acc)
	} else {
		return xaAirPtwFilterVps(
			alTail(vps),
			used,
			func() any { if alHas(used, alHead(alHead(vps))) { return alCons(alHead(vps), acc) }; return acc }(),
		)
	}
}

// Infer minimal required writable `plist` for a caller when `sites` is empty, avoiding false checks on read-only params.
func xaAirPtwInferCallerPl(cs any, cands any, vps any, pl0 any, sites any, nnp any) any {
	if (pairp(sites) || (!pairp(alTail(vps)))) {
		if ((nnp > xaListLen(pl0)) && (xaListLen(vps) >= nnp)) {
			return vps
		} else {
			return pl0
		}
	} else {
		sub := xaAirPtwFilterVps(vps, xaAirPtwCallerUsed(cs, cands, vps, map[any]any{}), nil)
		if pairp(sub) {
			return sub
		} else if ((nnp > xaListLen(pl0)) && (xaListLen(vps) >= nnp)) {
			return vps
		} else {
			return pl0
		}
	}
}

// Propagate `ref:`/`lbv:` on single-pred params (`bps` = nil) or loop-invariant header params (`bps` = back-edge preds).
func xaAirOptDpBindRel(params any, ea any, j int64, bps any, tname any, blocks any, pm0 any, pm any) any {
	if ((params == nil) || (ea == nil)) {
		return pm
	} else {
		pn := xaAirVParamName(alHead(params))
		a := alHead(ea)
		ok := alAnd(
			alEqual(alStr(xaAirVParamType(alHead(params))), "val"),
			func() any {
				return alAnd(
					alEq(xaAirVOpTag(a), alSym("var")),
					func() any {
						return alOr((bps == nil), func() any { return xaAirOptDpAllBeIdP(bps, j, pn, tname, blocks) })
					},
				)
			},
		)
		av := func() any { if alTruthy(ok) { return xaAirVOpArg1(a) }; return nil }()
		pm1 := func() any { if (av == nil) { return pm }; return alPut(pm, alCat("ref:", pn), xaAirOptDpRefGet(av, pm0)) }()
		lbv := func() any { if (av == nil) { return nil }; return alGet(pm0, alCat("lbv:", av)) }()
		pm2 := func() any { if (lbv == nil) { return pm1 }; return alPut(pm1, alCat("lbv:", pn), lbv) }()
		return xaAirOptDpBindRel(alTail(params), alTail(ea), alWrap((j + 1)), bps, tname, blocks, pm0, pm2)
	}
}

// True when every back-edge pred in `bps` passes `(var pn)` unchanged at param index `j` of `tname`.
// local
func xaAirOptDpAllBeIdP(bps any, j int64, pn any, tname any, blocks any) any {
	if (bps == nil) {
		return true
	} else {
		ea := xaAirOptDpPredEargs(alHead(bps), tname, blocks)
		return alAnd(
			pairp(ea),
			func() any {
				return alAnd(
					(j < xaListLen(ea)),
					func() any {
						return alAnd(
							alEqual(nth(j, ea), []any{alSym("var"), pn}),
							func() any {
								return xaAirOptDpAllBeIdP(alTail(bps), j, pn, tname, blocks)
							},
						)
					},
				)
			},
		)
	}
}

