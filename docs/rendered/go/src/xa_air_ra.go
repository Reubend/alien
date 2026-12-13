// [Alien pure view (go) | 313 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// List of physical register names for target register descriptors and ABI pools.
type XaAirRaRegList = []string

// Canonical sorted ascending deduplicated integer set used by liveness and CFG passes.
type XaAirRaIset = []int64

// Sorted integer position vector used for safepoint, call, and clobber binary searches.
type XaAirRaIntVec = []int64

// Register-name to 0-based index map used by target descriptors.
type XaAirRaRegIdxMap = map[string]int64

// Integer membership set used by worklists and handler must-spill maps.
type XaAirRaIntSet = map[int64]bool

// String/register membership set used for physical register tracking.
type XaAirRaStrSet = map[string]bool

// Integer-to-integer map alias (e.g. block order positions, raw slot sizes).
type XaAirRaIntMap = map[int64]int64

// Pair of fixnum integers (e.g. `[start . end]` live spans and slot tallies).
type XaAirRaIntPair = struct{ Head int64; Tail int64 }

// Map from vreg ID to its `[start . end]` linear live-interval span pair.
type XaAirRaSpanMap = map[int64]XaAirRaIntPair

// Amortized-O(1) two-list FIFO queue `(cons front back)` parameterized by element type.
type XaAirRaQueue[A any] = struct{ Head []A; Tail []A }

// Checked strict-less-than comparator function type for polymorphic sorting.
type XaAirRaCmp[A any] = func(A, A) bool

// Normalizes a list or vector into a vector for O(1) indexed access in RA passes.
func xaAirRaToVec(xs any) []any {
	if vecp(xs) {
		return xs
	} else {
		return xaAirListToVec(xs)
	}
}

// Structural membership predicate over a list using `equal`.
func xaAirRaInListP[A any](x A, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaAirRaInListP(x, alTail(xs))
	}
}

// Prepends an element to a list only if an `equal` entry is not already present.
func xaAirRaAddUnique[A any](x A, xs []A) []A {
	if alTruthy(xaAirRaInListP(x, xs)) {
		return xs
	} else {
		return alCons(x, xs)
	}
}

// Accumulator loop indexing list elements to their 0-based positions for O(1) class lookup.
func xaAirRaMapFromListLoop[A any](xs []A, idx int64, m map[A]int64) map[A]int64 {
	if (xs == nil) {
		return m
	} else {
		return xaAirRaMapFromListLoop(alTail(xs), alWrap((idx + 1)), alPut(m, alHead(xs), idx))
	}
}

// Builds an element-to-index map from a register or symbol list for fast membership tests.
func xaAirRaMapFromList[A any](xs []A) map[A]int64 {
	return xaAirRaMapFromListLoop(xs, 0, map[any]any{})
}

// Inserts every item of a list into a boolean set map used by worklists and checks.
func xaAirRaWlSetLoop[A any](xs []A, m map[A]bool) map[A]bool {
	if (xs == nil) {
		return m
	} else {
		return xaAirRaWlSetLoop(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Rounds a byte size up to the next multiple of the required stack alignment boundary.
func xaAirRaAlignUp(n int64, align int64) int64 {
	if ((align <= 1) || (n <= 0)) {
		if (n < 0) {
			return 0
		} else {
			return n
		}
	} else {
		rem := alMod(n, align)
		if (rem == 0) {
			return n
		} else {
			return alWrap((n + alWrap((align - rem))))
		}
	}
}

// Fixnum maximum used for extending live-interval endpoints and frame alignment.
func xaAirRaMax2(a int64, b int64) int64 {
	if (a >= b) {
		return a
	} else {
		return b
	}
}

// Fixnum minimum used for tracking earliest live-interval start positions.
func xaAirRaMin2(a int64, b int64) int64 {
	if (a <= b) {
		return a
	} else {
		return b
	}
}

// Two-list FIFO queue: (cons front back)
// Returns true when both front and back stacks of the amortized-O(1) FIFO queue are empty.
func xaAirRaQEmptyP[A any](q XaAirRaQueue[A]) bool {
	return ((alHead(q) == nil) && (alTail(q) == nil))
}

// Enqueues an item at the back of the two-list FIFO worklist queue in O(1).
func xaAirRaQPush[A any](x A, q XaAirRaQueue[A]) XaAirRaQueue[A] {
	return alCons(alHead(q), alCons(x, alTail(q)))
}

// Dequeues the head item and returns `(cons item next-queue)`, reversing the back stack when needed.
func xaAirRaQPop[A any](q XaAirRaQueue[A]) struct{ Head A; Tail XaAirRaQueue[A] } {
	front := alHead(q)
	back := alTail(q)
	if (!(front == nil)) {
		return struct{ Head A; Tail XaAirRaQueue[A] }{Head: alHead(front), Tail: alCons(alTail(front), back)}
	} else {
		nf := reverse(back)
		return struct{ Head A; Tail XaAirRaQueue[A] }{Head: alHead(nf), Tail: alCons(alTail(nf), front)}
	}
}

// Sorted ascending integer lists (deduplicated)
// Two-pointer merge loop computing the deduplicated union of two sorted integer sets.
func xaAirRaIsetUnionLoop(a XaAirRaIset, b XaAirRaIset, acc XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else {
		x := alHead(a)
		y := alHead(b)
		if (x < y) {
			return xaAirRaIsetUnionLoop(alTail(a), b, alCons(x, acc))
		} else if (x > y) {
			return xaAirRaIsetUnionLoop(a, alTail(b), alCons(y, acc))
		} else {
			return xaAirRaIsetUnionLoop(alTail(a), alTail(b), alCons(x, acc))
		}
	}
}

// Computes the sorted set union of two deduplicated integer lists for dataflow liveness.
func xaAirRaIsetUnion(a XaAirRaIset, b XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		return xaAirRaIsetUnionLoop(a, b, nil)
	}
}

// Two-pointer merge loop subtracting sorted integer set `b` from `a`.
func xaAirRaIsetDiffLoop(a XaAirRaIset, b XaAirRaIset, acc XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return reverse(acc)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else {
		x := alHead(a)
		y := alHead(b)
		if (x < y) {
			return xaAirRaIsetDiffLoop(alTail(a), b, alCons(x, acc))
		} else if (x > y) {
			return xaAirRaIsetDiffLoop(a, alTail(b), acc)
		} else {
			return xaAirRaIsetDiffLoop(alTail(a), alTail(b), acc)
		}
	}
}

// Computes the sorted set difference `a \ b` used for live-out minus block defs/params.
func xaAirRaIsetDiff(a XaAirRaIset, b XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return nil
	} else if (b == nil) {
		return a
	} else {
		return xaAirRaIsetDiffLoop(a, b, nil)
	}
}

// Merge loop of xa-air-ra-iset-union-diff: `x` the remaining set to keep, `a` the remaining set to filter by the
// sorted set `b`, `out` the reversed result.
func xaAirRaIsetUdLoop(x XaAirRaIset, a XaAirRaIset, b XaAirRaIset, out XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return xaRevPrepend(out, x)
	} else {
		v := alHead(a)
		if (pairp(b) && (alHead(b) < v)) {
			return xaAirRaIsetUdLoop(x, a, alTail(b), out)
		} else if (pairp(b) && (alHead(b) == v)) {
			return xaAirRaIsetUdLoop(x, alTail(a), alTail(b), out)
		} else if (pairp(x) && (alHead(x) < v)) {
			return xaAirRaIsetUdLoop(alTail(x), a, b, alCons(alHead(x), out))
		} else if (pairp(x) && (alHead(x) == v)) {
			return xaAirRaIsetUdLoop(alTail(x), alTail(a), b, alCons(v, out))
		} else {
			return xaAirRaIsetUdLoop(x, alTail(a), b, alCons(v, out))
		}
	}
}

// Computes `x U (a \ b)` on sorted deduplicated integer sets in one merge pass (the liveness transfer function
// without the intermediate difference list).
func xaAirRaIsetUnionDiff(x XaAirRaIset, a XaAirRaIset, b XaAirRaIset) XaAirRaIset {
	if (a == nil) {
		return x
	} else if (b == nil) {
		return xaAirRaIsetUnion(x, a)
	} else if (x == nil) {
		return xaAirRaIsetDiff(a, b)
	} else {
		return xaAirRaIsetUdLoop(x, a, b, nil)
	}
}

// Linear equality check on canonical sorted integer sets for liveness fixpoint detection.
func xaAirRaIsetEqP(a XaAirRaIset, b XaAirRaIset) bool {
	if ((a == nil) && (b == nil)) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if (alHead(a) == alHead(b)) {
		return xaAirRaIsetEqP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// 60-bit fixnum bitmask helpers (valid for element IDs in 0..59)
// Computes bitwise `a & ~b` on 60-bit fixnum bitmasks for fast small-CFG liveness.
func xaAirRaBmAndnot(a int64, b int64) int64 {
	return (a ^ (a & b))
}

// Encodes integer IDs into a 60-bit bitmask, returning `-1` if any ID falls outside `0..59`.
func xaAirRaBmFromListLoop(xs []any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		if ((!numberp(x)) || (x < 0) || (x >= 60)) {
			return -1
		} else {
			return xaAirRaBmFromListLoop(alTail(xs), (acc | alWrap(alShl(1, x))))
		}
	}
}

// Extracts set bit indices from a bitmask into an ascending integer list, skipping 8 zero bits at a time.
func xaAirRaBmToListLoop(m int64, v int64, acc XaAirRaIset) XaAirRaIset {
	if (m == 0) {
		return reverse(acc)
	} else if ((m & 255) == 0) {
		return xaAirRaBmToListLoop(alShr(m, 8), alWrap((v + 8)), acc)
	} else if ((m & 15) == 0) {
		return xaAirRaBmToListLoop(alShr(m, 4), alWrap((v + 4)), acc)
	} else {
		return xaAirRaBmToListLoop(
			alShr(m, 1),
			alWrap((v + 1)),
			func() any { if (!((m & 1) == 0)) { return alCons(v, acc) }; return acc }(),
		)
	}
}

// Conses the set bit indices of bitmask `m`, biased by the current bit offset `v`, onto `acc` and returns it
// unreversed (descending order), for callers that already hold a reversed accumulator.
func xaAirRaBmToListRev(m int64, v int64, acc XaAirRaIset) XaAirRaIset {
	if (m == 0) {
		return acc
	} else if ((m & 255) == 0) {
		return xaAirRaBmToListRev(alShr(m, 8), alWrap((v + 8)), acc)
	} else if ((m & 15) == 0) {
		return xaAirRaBmToListRev(alShr(m, 4), alWrap((v + 4)), acc)
	} else {
		return xaAirRaBmToListRev(
			alShr(m, 1),
			alWrap((v + 1)),
			func() any { if (!((m & 1) == 0)) { return alCons(v, acc) }; return acc }(),
		)
	}
}

// Converts a 60-bit liveness bitmask back into the canonical sorted integer-set list.
func xaAirRaBmToList(m any) XaAirRaIset {
	if ((m == nil) || (m == 0)) {
		return nil
	} else {
		return xaAirRaBmToListLoop(m, 0, nil)
	}
}

// Tail-recursive bottom-up natural merge sorts (specialized for pair-car and interval-start order)
// Collects an ascending run of pairs by integer `car` from `xs` after car `prev`, reversed in `acc`;
// returns `(reversed-run . rest)`.
func xaAirRaCsortAsc(xs any, prev any, acc any) any {
	if ((xs == nil) || (alHead(alHead(xs)) < prev)) {
		return alCons(acc, xs)
	} else {
		return xaAirRaCsortAsc(alTail(xs), alHead(alHead(xs)), alCons(alHead(xs), acc))
	}
}

// Collects a strictly descending run of pairs by integer `car` (accumulated ascending); returns `(run . rest)`.
func xaAirRaCsortDesc(xs any, prev any, acc any) any {
	if (pairp(xs) && (alHead(alHead(xs)) < prev)) {
		return xaAirRaCsortDesc(alTail(xs), alHead(alHead(xs)), alCons(alHead(xs), acc))
	} else {
		return alCons(acc, xs)
	}
}

// Natural runs of a pair list by integer `car`, each ascending, in order.
func xaAirRaCsortRuns(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alTail(xs)) && (alHead(alHead(alTail(xs))) < alHead(alHead(xs)))) {
		r := xaAirRaCsortDesc(alTail(xs), alHead(alHead(xs)), []any{alHead(xs)})
		return xaAirRaCsortRuns(alTail(r), alCons(alHead(r), acc))
	} else {
		r := xaAirRaCsortAsc(alTail(xs), alHead(alHead(xs)), []any{alHead(xs)})
		return xaAirRaCsortRuns(alTail(r), alCons(reverse(alHead(r)), acc))
	}
}

// Stable merge of two pair lists ascending by integer `car` (ties keep `a` first).
func xaAirRaCsortMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(b)) < alHead(alHead(a))) {
		return xaAirRaCsortMerge(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaAirRaCsortMerge(alTail(a), b, alCons(alHead(a), acc))
	}
}

// One pairwise merge pass over the runs.
func xaAirRaCsortPass(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaAirRaCsortPass(
			alTail(alTail(runs)),
			alCons(xaAirRaCsortMerge(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Merges the runs until one remains.
func xaAirRaCsortOuter(runs any) any {
	if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirRaCsortOuter(xaAirRaCsortPass(runs, nil))
	}
}

// Stable natural merge sort of pairs by integer `car`, specialized (no comparator call) for the interval walk's
// vid-keyed hint events.
func xaAirRaSortCar(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaAirRaCsortOuter(xaAirRaCsortRuns(xs, nil))
	}
}

// Drops the leading events of `vid`.
func xaAirRaEvDropEq(evs any, vid any) any {
	if (pairp(evs) && (alHead(alHead(evs)) == vid)) {
		return xaAirRaEvDropEq(alTail(evs), vid)
	} else {
		return evs
	}
}

// Value of the first leading event of `vid`, or nil.
func xaAirRaEvFirst(evs any, vid any) any {
	if (pairp(evs) && (alHead(alHead(evs)) == vid)) {
		return alTail(alHead(evs))
	} else {
		return nil
	}
}

// Folds the leading tied-hint events of `vid` in program order: `(vid . src)` (a tied def) sets the hint, `(vid src)`
// (a pure copy) sets it only while unset.
func xaAirRaEvTied(evs any, vid any, acc any) any {
	if (pairp(evs) && (alHead(alHead(evs)) == vid)) {
		x := alTail(alHead(evs))
		return xaAirRaEvTied(
			alTail(evs),
			vid,
			func() any { if pairp(x) { return func() any { if (acc == nil) { return alHead(x) }; return acc }() }; return x }(),
		)
	} else {
		return acc
	}
}

// Folds the leading partner events of `vid` in program order into a list of distinct partners (newest first).
func xaAirRaEvUniq(evs any, vid any, acc any) any {
	if (pairp(evs) && (alHead(alHead(evs)) == vid)) {
		return xaAirRaEvUniq(alTail(evs), vid, xaAirRaAddUnique(alTail(alHead(evs)), acc))
	} else {
		return acc
	}
}

// Merge intervals by (start, vreg ID), keeping the left run first on exact ties. This is the hot merge
// path; avoid dispatching a comparator closure for each pair of interval heads.
// local
func xaAirRaIvsortMerge(a []any, b []any, acc []any) []any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else {
		av := alHead(a)
		bv := alHead(b)
		ap := alVecRef(av, 2)
		bp := alVecRef(bv, 2)
		if ((bp < ap) || ((bp == ap) && (alVecRef(bv, 0) < alVecRef(av, 0)))) {
			return xaAirRaIvsortMerge(a, alTail(b), alCons(bv, acc))
		} else {
			return xaAirRaIvsortMerge(alTail(a), b, alCons(av, acc))
		}
	}
}

// Collects an ascending run of intervals (none ordered before its predecessor by (start, vreg ID), the order of
// xa-air-ra-cmp-iv-start-lt) from `xs` after `prev`, reversed in `acc`; returns `(reversed-run . rest)`.
// local
func xaAirRaIvsortAsc(xs any, prev any, sp int64, acc any) any {
	if (xs == nil) {
		return alCons(acc, xs)
	} else {
		x := alHead(xs)
		sx := alVecRef(x, 2)
		if ((sx < sp) || ((sx == sp) && (alVecRef(x, 0) < alVecRef(prev, 0)))) {
			return alCons(acc, xs)
		} else {
			return xaAirRaIvsortAsc(alTail(xs), x, sx, alCons(x, acc))
		}
	}
}

// Collects a strictly descending run of intervals by (start, vreg ID) (accumulated ascending); returns `(run . rest)`.
// local
func xaAirRaIvsortDesc(xs any, prev any, sp int64, acc any) any {
	if (xs == nil) {
		return alCons(acc, xs)
	} else {
		x := alHead(xs)
		sx := alVecRef(x, 2)
		if ((sx < sp) || ((sx == sp) && (alVecRef(x, 0) < alVecRef(prev, 0)))) {
			return xaAirRaIvsortDesc(alTail(xs), x, sx, alCons(x, acc))
		} else {
			return alCons(acc, xs)
		}
	}
}

// Natural ascending runs of an interval list by (start, vreg ID), in order: xa-air-ra-nat-runs specialized to the
// interval order so the hot interval sort makes no comparator call per element.
func xaAirRaIvsortRuns(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x0 := alHead(xs)
		rest := alTail(xs)
		s0 := alVecRef(x0, 2)
		if (pairp(rest) &&
			alTruthy(func() any {
				x1 := alHead(rest)
				s1 := alVecRef(x1, 2)
				return ((s1 < s0) || ((s1 == s0) && (alVecRef(x1, 0) < alVecRef(x0, 0))))
			}())) {
			r := xaAirRaIvsortDesc(rest, x0, s0, []any{x0})
			return xaAirRaIvsortRuns(alTail(r), alCons(alHead(r), acc))
		} else {
			r := xaAirRaIvsortAsc(rest, x0, s0, []any{x0})
			return xaAirRaIvsortRuns(alTail(r), alCons(reverse(alHead(r)), acc))
		}
	}
}

// Merges adjacent pairs of sorted interval runs for one bottom-up merge-sort level.
func xaAirRaMsortPass(runs []any, acc []any) []any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		a := alHead(runs)
		tail := alTail(runs)
		b := alHead(tail)
		return xaAirRaMsortPass(alTail(tail), alCons(xaAirRaIvsortMerge(a, b, nil), acc))
	}
}

// Repeatedly merges interval runs until a single fully sorted list remains.
func xaAirRaMsortOuter(runs []any) []any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirRaMsortOuter(xaAirRaMsortPass(runs, nil))
	}
}

// Stable, tail-recursive bottom-up natural merge sort ordering live intervals by (start, vreg ID).
func xaAirRaSort(xs []any, cmpKind any) []any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaAirRaMsortOuter(xaAirRaIvsortRuns(xs, nil))
	}
}

// Collapses adjacent duplicate integers in an already-sorted list.
func xaAirRaDedupSortedIntLoop(xs XaAirRaIset, prev int64, hasPrev bool, acc XaAirRaIset) XaAirRaIset {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (alTruthy(hasPrev) && (x == prev)) {
			return xaAirRaDedupSortedIntLoop(alTail(xs), prev, hasPrev, acc)
		} else {
			return xaAirRaDedupSortedIntLoop(alTail(xs), x, true, alCons(x, acc))
		}
	}
}

// Collects an ascending (non-decreasing) integer run from `xs` after `prev`, reversed in `acc`; returns
// `(reversed-run . rest)`.
func xaAirRaIsortAsc(xs any, prev any, acc any) any {
	if ((xs == nil) || (alHead(xs) < prev)) {
		return alCons(acc, xs)
	} else {
		return xaAirRaIsortAsc(alTail(xs), alHead(xs), alCons(alHead(xs), acc))
	}
}

// Collects a strictly descending integer run (accumulated ascending); returns `(run . rest)`.
func xaAirRaIsortDesc(xs any, prev any, acc any) any {
	if (pairp(xs) && (alHead(xs) < prev)) {
		return xaAirRaIsortDesc(alTail(xs), alHead(xs), alCons(alHead(xs), acc))
	} else {
		return alCons(acc, xs)
	}
}

// Natural ascending runs of an integer list, in order.
func xaAirRaIsortRuns(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(alTail(xs)) && (alHead(alTail(xs)) < alHead(xs))) {
		r := xaAirRaIsortDesc(alTail(xs), alHead(xs), []any{alHead(xs)})
		return xaAirRaIsortRuns(alTail(r), alCons(alHead(r), acc))
	} else {
		r := xaAirRaIsortAsc(alTail(xs), alHead(xs), []any{alHead(xs)})
		return xaAirRaIsortRuns(alTail(r), alCons(reverse(alHead(r)), acc))
	}
}

// Merge of two ascending integer lists.
func xaAirRaIsortMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(b) < alHead(a)) {
		return xaAirRaIsortMerge(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaAirRaIsortMerge(alTail(a), b, alCons(alHead(a), acc))
	}
}

// One pairwise merge pass over integer runs.
func xaAirRaIsortPass(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaAirRaIsortPass(
			alTail(alTail(runs)),
			alCons(xaAirRaIsortMerge(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Merges integer runs until one remains.
func xaAirRaIsortOuter(runs any) any {
	if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirRaIsortOuter(xaAirRaIsortPass(runs, nil))
	}
}

// Ascending natural merge sort of an integer list, specialized (no comparator call) for vreg sets.
func xaAirRaIsort(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaAirRaIsortOuter(xaAirRaIsortRuns(xs, nil))
	}
}

// Canonicalizes an arbitrary integer list into a sorted, deduplicated integer set.
func xaAirRaIsetFromList(xs XaAirRaIset) XaAirRaIset {
	if (xs == nil) {
		return nil
	} else {
		return xaAirRaDedupSortedIntLoop(xaAirRaIsort(xs), 0, nil, nil)
	}
}

// Iterative tail-recursive skew min-heap: node = (vec key val left right)
// Min-heap ordering comparator breaking key ties deterministically on numeric values.
func xaAirRaHeapLt(k1 int64, v1 any, k2 int64, v2 any) bool {
	if (k1 == k2) {
		if (numberp(v1) && numberp(v2)) {
			return (v1 < v2)
		} else {
			panic("non-exhaustive")
		}
	} else {
		return (k1 < k2)
	}
}

// Rebuilds skew-heap nodes along the merge spine while swapping children to preserve amortized balance.
func xaAirRaHeapUp(acc any, stk []any) any {
	if (stk == nil) {
		return acc
	} else {
		fr := alHead(stk)
		return xaAirRaHeapUp([]any{alVecRef(fr, 0), alVecRef(fr, 1), acc, alVecRef(fr, 2)}, alTail(stk))
	}
}

// Iteratively descends the right spines of two skew heaps onto an explicit continuation stack.
func xaAirRaHeapDown(h1 any, h2 any, stk []any) any {
	if (h1 == nil) {
		return xaAirRaHeapUp(h2, stk)
	} else if (h2 == nil) {
		return xaAirRaHeapUp(h1, stk)
	} else if alTruthy(xaAirRaHeapLt(alVecRef(h1, 0), alVecRef(h1, 1), alVecRef(h2, 0), alVecRef(h2, 1))) {
		return xaAirRaHeapDown(
			alVecRef(h1, 3),
			h2,
			alCons([]any{alVecRef(h1, 0), alVecRef(h1, 1), alVecRef(h1, 2)}, stk),
		)
	} else {
		return xaAirRaHeapDown(
			h1,
			alVecRef(h2, 3),
			alCons([]any{alVecRef(h2, 0), alVecRef(h2, 1), alVecRef(h2, 2)}, stk),
		)
	}
}

// Merges two skew min-heaps in amortized O(log n) for spill-slot expiration and recycling.
func xaAirRaHeapMerge(h1 any, h2 any) any {
	if (h1 == nil) {
		return h2
	} else if (h2 == nil) {
		return h1
	} else {
		return xaAirRaHeapDown(h1, h2, nil)
	}
}

// Inserts a `(key, val)` entry into the skew min-heap by merging a singleton node.
func xaAirRaHeapPush(h any, k int64, v any) []any {
	return xaAirRaHeapMerge(h, []any{k, v, nil, nil})
}

// Reads the minimum key at the root of a non-empty skew min-heap.
func xaAirRaHeapMinKey(h []any) int64 {
	return alVecRef(h, 0)
}

// Reads the payload value associated with the root of a non-empty skew min-heap.
func xaAirRaHeapMinVal(h []any) any {
	return alVecRef(h, 1)
}

// Removes the minimum root node by merging its left and right sub-heaps.
func xaAirRaHeapPop(h []any) any {
	return xaAirRaHeapMerge(alVecRef(h, 2), alVecRef(h, 3))
}

// Binary search on sorted int vector: returns t iff any x in v satisfies lo < x < hi
func xaAirRaVecAnyBetweenLoop(v XaAirRaIntVec, lo int64, hi int64, l int64, r int64) bool {
	if (l > r) {
		return nil
	} else {
		mid := alShr(alWrap((l + r)), 1)
		x := alVecRef(v, mid)
		if (x <= lo) {
			return xaAirRaVecAnyBetweenLoop(v, lo, hi, alWrap((mid + 1)), r)
		} else if (x >= hi) {
			return xaAirRaVecAnyBetweenLoop(v, lo, hi, l, alWrap((mid - 1)))
		} else {
			return true
		}
	}
}

// Entry point checking via binary search whether any sorted position lies strictly inside `(lo, hi)`.
// Used to detect safepoint, call, and register-clobber crossings over a live interval.
func xaAirRaVecAnyBetweenP(v any, lo int64, hi int64) bool {
	if ((v == nil) || (alLen(v) == 0) || (alWrap((lo + 1)) >= hi)) {
		return nil
	} else {
		return xaAirRaVecAnyBetweenLoop(v, lo, hi, 0, alWrap((alLen(v) - 1)))
	}
}

// Binary search over sorted int vector index range [l, r): index of the first element strictly greater than `x`
// (`r` when none is).
func xaAirRaVecFirstGt(v XaAirRaIntVec, x int64, l int64, r int64) int64 {
	if (l >= r) {
		return l
	} else {
		mid := alShr(alWrap((l + r)), 1)
		if (alVecRef(v, mid) <= x) {
			return xaAirRaVecFirstGt(v, x, alWrap((mid + 1)), r)
		} else {
			return xaAirRaVecFirstGt(v, x, l, mid)
		}
	}
}

// Membership test on a sorted int vector (nil or empty vectors contain nothing).
func xaAirRaVecHasP(v any, x int64) bool {
	if ((v == nil) || (alLen(v) == 0)) {
		return nil
	} else {
		k := xaAirRaVecFirstGt(v, alWrap((x - 1)), 0, alLen(v))
		return ((k < alLen(v)) && (alVecRef(v, k) == x))
	}
}

// Constructs a target register descriptor with pre-indexed class maps and combined unprotected pools, plus the
// register numbering the linear scan works in (slots 23..27: index -> name vector, name -> index map, caller-saved
// mask, and the ten candidate pools as index lists with their masks, see xa-air-ra-lx-cand-code).
func xaAirRaMkTarget(name string, root XaAirRaRegList, rawsave XaAirRaRegList, scratch XaAirRaRegList, fp XaAirRaRegList, fpsave XaAirRaRegList, pinned XaAirRaRegList, reserved XaAirRaRegList, stackAlign int64, args XaAirRaRegList, rets XaAirRaRegList) []any {
	names := xaAppendFast(root, xaAppendFast(rawsave, xaAppendFast(scratch, xaAppendFast(fp, fpsave))))
	_lim := func() any { if (xaListLen(names) > 60) { return func() any { panic(alCat("air-ra: more than 60 allocatable registers on ", name)) }() }; return nil }()
	idxM := xaAirRaMapFromList(names)
	pools := []any{
		root,
		xaAppendFast(scratch, root),
		rawsave,
		xaAppendFast(rawsave, root),
		xaAppendFast(scratch, rawsave),
		xaAppendFast(xaAppendFast(scratch, rawsave), root),
		fpsave,
		xaAppendFast(fp, fpsave),
		fp,
		xaAppendFast(root, scratch),
	}
	ipools := xaAirRaTgtIdxPools(pools, idxM, nil)
	return []any{
		alSym("ra-target"),
		name,
		root,
		rawsave,
		scratch,
		fp,
		fpsave,
		pinned,
		reserved,
		stackAlign,
		args,
		rets,
		xaAirRaMapFromList(root),
		xaAirRaMapFromList(rawsave),
		xaAirRaMapFromList(scratch),
		xaAirRaMapFromList(fp),
		xaAirRaMapFromList(fpsave),
		xaAirRaMapFromList(pinned),
		xaAirRaMapFromList(reserved),
		xaAppendFast(scratch, root),
		xaAppendFast(scratch, rawsave),
		xaAppendFast(fp, fpsave),
		xaAppendFast(scratch, fp),
		xaAirListToVec(names),
		idxM,
		xaAirRaTgtIdxMask(xaAppendFast(scratch, fp), idxM, 0),
		xaAirListToVec(ipools),
		xaAirListToVec(xaAirRaTgtPoolMasks(ipools, nil)),
	}
}

// Register indices of every name list in `pools`, in order (names outside the numbering are dropped).
func xaAirRaTgtIdxPools(pools any, idxM any, acc any) any {
	if (pools == nil) {
		return reverse(acc)
	} else {
		return xaAirRaTgtIdxPools(
			alTail(pools),
			idxM,
			alCons(xaAirRaTgtIdxList(alHead(pools), idxM, nil), acc),
		)
	}
}

// Register indices of a name list, in order.
func xaAirRaTgtIdxList(regs any, idxM any, acc any) any {
	if (regs == nil) {
		return reverse(acc)
	} else {
		i := alGet(idxM, alHead(regs))
		return xaAirRaTgtIdxList(
			alTail(regs),
			idxM,
			func() any { if (i == nil) { return acc }; return alCons(i, acc) }(),
		)
	}
}

// Fixnum register mask of a name list.
func xaAirRaTgtIdxMask(regs any, idxM any, acc any) any {
	if (regs == nil) {
		return acc
	} else {
		i := alGet(idxM, alHead(regs))
		return xaAirRaTgtIdxMask(
			alTail(regs),
			idxM,
			func() any { if (i == nil) { return acc }; return (acc | alWrap(alShl(1, i))) }(),
		)
	}
}

// Fixnum masks of index lists.
func xaAirRaTgtPoolMasks(ipools any, acc any) any {
	if (ipools == nil) {
		return reverse(acc)
	} else {
		return xaAirRaTgtPoolMasks(alTail(ipools), alCons(xaAirRaIdxListMask(alHead(ipools), 0), acc))
	}
}

// Fixnum mask of a register index list.
func xaAirRaIdxListMask(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirRaIdxListMask(alTail(xs), (acc | alWrap(alShl(1, alHead(xs)))))
	}
}

// Accessor for the target architecture name (e.g. `"x86-64"` or `"aarch64"`).
func xaAirRaTgtName(tgt []any) string {
	return alVecRef(tgt, 1)
}

// Accessor for callee-saved GPRs scanned as GC roots across safepoints.
func xaAirRaTgtRoot(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 2)
}

// Accessor for callee-saved GPRs reserved for raw non-GC integers across calls/safepoints.
func xaAirRaTgtRawsave(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 3)
}

// Accessor for caller-saved GPRs clobbered across calls and safepoints.
func xaAirRaTgtScratch(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 4)
}

// Accessor for caller-saved FP/SIMD registers clobbered across calls and safepoints.
func xaAirRaTgtFp(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 5)
}

// Accessor for callee-saved FP registers preserved across calls and safepoints.
func xaAirRaTgtFpsave(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 6)
}

// Accessor for dedicated scratch registers reserved for parallel-copy cycle breaking and fixups.
func xaAirRaTgtReserved(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 8)
}

// Accessor for the target's minimum stack frame alignment in bytes (8 on x86-64, 16 on AArch64).
func xaAirRaTgtStackAlign(tgt []any) int64 {
	return alVecRef(tgt, 9)
}

// Accessor for the ordered integer ABI argument registers used when lowering call uses.
func xaAirRaTgtArgs(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 10)
}

// Accessor for the ordered integer ABI return registers used when lowering call/ret defs.
func xaAirRaTgtRets(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 11)
}

// Accessor for the pre-concatenated `scratch + fp` caller-saved register clobber list.
func xaAirRaTgtAllCaller(tgt []any) XaAirRaRegList {
	return alVecRef(tgt, 22)
}

// Accessor for the allocatable register names by linear-scan register index (root, rawsave, scratch, fp, fpsave).
func xaAirRaTgtRegNames(tgt []any) []any {
	return alVecRef(tgt, 23)
}

// Accessor for the register name -> linear-scan index map.
func xaAirRaTgtRegIdxMap(tgt []any) any {
	return alVecRef(tgt, 24)
}

// Accessor for the fixnum mask of the caller-saved registers (scratch and fp) a call or default safepoint clobbers.
func xaAirRaTgtCallerMask(tgt []any) int64 {
	return alVecRef(tgt, 25)
}

// Accessor for the ten candidate pools as register index lists (see xa-air-ra-lx-cand-code for the numbering).
func xaAirRaTgtIdxPoolsVec(tgt []any) []any {
	return alVecRef(tgt, 26)
}

// Accessor for the fixnum masks of the ten candidate pools.
func xaAirRaTgtPoolMaskVec(tgt []any) []any {
	return alVecRef(tgt, 27)
}

// O(1) predicate testing whether a physical register belongs to the target's GC root class.
func xaAirRaTgtIsRootP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 12), r)
}

// O(1) predicate testing whether a physical register belongs to the callee-saved raw GPR class.
func xaAirRaTgtIsRawsaveP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 13), r)
}

// O(1) predicate testing whether a physical register belongs to the caller-saved GPR class.
func xaAirRaTgtIsScratchP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 14), r)
}

// O(1) predicate testing whether a physical register belongs to the caller-saved FP/SIMD class.
func xaAirRaTgtIsFpP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 15), r)
}

// O(1) predicate testing whether a physical register belongs to the callee-saved FP class.
func xaAirRaTgtIsFpsaveP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 16), r)
}

// O(1) predicate testing whether a physical register is runtime-pinned and forbidden to RA.
func xaAirRaTgtIsPinnedP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 17), r)
}

// O(1) predicate testing whether a physical register is reserved for lowering temporaries.
func xaAirRaTgtIsReservedP(tgt []any, r any) bool {
	return alHas(alVecRef(tgt, 18), r)
}

// Classifies a physical register name into its target register class symbol for legality checks.
func xaAirRaTgtRegClass(tgt []any, r any) AlSym {
	if alTruthy(xaAirRaTgtIsRootP(tgt, r)) {
		return alSym("root")
	} else if alTruthy(xaAirRaTgtIsRawsaveP(tgt, r)) {
		return alSym("rawsave")
	} else if alTruthy(xaAirRaTgtIsScratchP(tgt, r)) {
		return alSym("scratch")
	} else if alTruthy(xaAirRaTgtIsFpP(tgt, r)) {
		return alSym("fp")
	} else if alTruthy(xaAirRaTgtIsFpsaveP(tgt, r)) {
		return alSym("fpsave")
	} else if alTruthy(xaAirRaTgtIsPinnedP(tgt, r)) {
		return alSym("pinned")
	} else if alTruthy(xaAirRaTgtIsReservedP(tgt, r)) {
		return alSym("reserved")
	} else {
		return alSym("unknown")
	}
}

// Shared x86-64 target descriptor builder parameterized by root, volatile-FP, pinned and reserved register sets.
// local
func xaAirRaMkTargetX64(roots any, fps any, pinned any, reserved any) any {
	return xaAirRaMkTarget(
		"x86-64",
		roots,
		nil,
		[]any{"rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"},
		fps,
		nil,
		pinned,
		reserved,
		8,
		[]any{"rdi", "rsi", "rdx", "rcx", "r8", "r9"},
		[]any{"rax", "rdx", "rcx", "r8"},
	)
}

// Defines the x86-64 target register descriptor (root `rbx/r14/r15`, pinned `r12/r13/rbp/rsp`, reserved `r11` and
// the scalar FP scratch `xmm15`, which every SysV caller-saved lowering temporary may clobber without a save).
func xaAirRaTargetX64() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14", "r15"},
		[]any{
			"xmm0",
			"xmm1",
			"xmm2",
			"xmm3",
			"xmm4",
			"xmm5",
			"xmm6",
			"xmm7",
			"xmm8",
			"xmm9",
			"xmm10",
			"xmm11",
			"xmm12",
			"xmm13",
			"xmm14",
		},
		[]any{"r12", "r13", "rbp", "rsp"},
		[]any{"r11", "xmm15"},
	)
}

// Defines the x86-64 r15-pinned-TC descriptor (x86-64 Android: root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, reserved
// `r11` and the FP scratch `xmm15`).
func xaAirRaTargetX64R15() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14"},
		[]any{
			"xmm0",
			"xmm1",
			"xmm2",
			"xmm3",
			"xmm4",
			"xmm5",
			"xmm6",
			"xmm7",
			"xmm8",
			"xmm9",
			"xmm10",
			"xmm11",
			"xmm12",
			"xmm13",
			"xmm14",
		},
		[]any{"r12", "r13", "r15", "rbp", "rsp"},
		[]any{"r11", "xmm15"},
	)
}

// Defines the Windows x64 descriptor (root `rbx/r14`, pinned `r12/r13/r15/rbp/rsp`, volatile FP `xmm0..xmm5` only;
// `xmm15` is callee-saved there, so lowering temporaries keep saving it).
func xaAirRaTargetWin64() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14"},
		[]any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"},
		[]any{"r12", "r13", "r15", "rbp", "rsp"},
		[]any{"r11"},
	)
}

// Defines the x86-64 no-heap-regs descriptor unlocking `r12`/`r13` as callee-saved GPRs (`rbx/r14/r15/r12/r13`;
// reserved `r11` and the FP scratch `xmm15`, as in `xa-air-ra-target-x64`).
func xaAirRaTargetX64Nhr() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14", "r15", "r12", "r13"},
		[]any{
			"xmm0",
			"xmm1",
			"xmm2",
			"xmm3",
			"xmm4",
			"xmm5",
			"xmm6",
			"xmm7",
			"xmm8",
			"xmm9",
			"xmm10",
			"xmm11",
			"xmm12",
			"xmm13",
			"xmm14",
		},
		[]any{"rbp", "rsp"},
		[]any{"r11", "xmm15"},
	)
}

// Defines the x86-64 r15-pinned-TC no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, reserved `r11`
// and the FP scratch `xmm15`).
func xaAirRaTargetX64R15Nhr() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14", "r12", "r13"},
		[]any{
			"xmm0",
			"xmm1",
			"xmm2",
			"xmm3",
			"xmm4",
			"xmm5",
			"xmm6",
			"xmm7",
			"xmm8",
			"xmm9",
			"xmm10",
			"xmm11",
			"xmm12",
			"xmm13",
			"xmm14",
		},
		[]any{"r15", "rbp", "rsp"},
		[]any{"r11", "xmm15"},
	)
}

// Defines the Windows x64 no-heap-regs descriptor (`rbx/r14/r12/r13`, pinned `r15/rbp/rsp`, volatile FP `xmm0..xmm5`;
// `xmm15` stays callee-saved, as in `xa-air-ra-target-win64`).
func xaAirRaTargetWin64Nhr() any {
	return xaAirRaMkTargetX64(
		[]any{"rbx", "r14", "r12", "r13"},
		[]any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"},
		[]any{"r15", "rbp", "rsp"},
		[]any{"r11"},
	)
}

// Map an x86-64 RA target descriptor to its matching no-heap-regs twin (unlocking `r12`/`r13`), or unchanged if already unlocked/non-x64.
func xaAirRaTargetX64ForNhr(tgt any) any {
	if ((tgt == nil) || (!(alEqual(xaAirRaTgtName(tgt), "x86-64")))) {
		return tgt
	} else if ((!(alTruthy(xaAirRaTgtIsPinnedP(tgt, "r12")))) &&
		(!(alTruthy(xaAirRaTgtIsPinnedP(tgt, "r13"))))) {
		return tgt
	} else if (xaListLen(xaAirRaTgtFp(tgt)) <= 6) {
		return xaAirRaTargetWin64Nhr()
	} else if alTruthy(xaAirRaTgtIsPinnedP(tgt, "r15")) {
		return xaAirRaTargetX64R15Nhr()
	} else {
		return xaAirRaTargetX64Nhr()
	}
}

// Select the appropriate x86-64 RA target descriptor for a canonical target descriptor (or nil for default Linux).
func xaAirRaTargetForX64Td(td any) any {
	if ((!(td == nil)) && alTruthy(xaTgtWin64AbiP(td))) {
		return xaAirRaTargetWin64()
	} else if ((!(td == nil)) && alTruthy(xaTgtTcR15P(td))) {
		return xaAirRaTargetX64R15()
	} else {
		return xaAirRaTargetX64()
	}
}

// Defines the AArch64 target register descriptor (root `x19..x22`, rawsave `x23..x25`, fpsave `d8..d15`, reserved `x16/x17`).
func xaAirRaTargetA64() any {
	return xaAirRaMkTarget(
		"aarch64",
		[]any{"x19", "x20", "x21", "x22"},
		[]any{"x23", "x24", "x25"},
		[]any{
			"x0",
			"x1",
			"x2",
			"x3",
			"x4",
			"x5",
			"x6",
			"x7",
			"x8",
			"x9",
			"x10",
			"x11",
			"x12",
			"x13",
			"x14",
			"x15",
		},
		[]any{
			"d0",
			"d1",
			"d2",
			"d3",
			"d4",
			"d5",
			"d6",
			"d7",
			"d16",
			"d17",
			"d18",
			"d19",
			"d20",
			"d21",
			"d22",
			"d23",
			"d24",
			"d25",
			"d26",
			"d27",
			"d28",
			"d29",
		},
		[]any{"d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"},
		[]any{"x26", "x27", "x28", "x29", "x30", "sp", "x18"},
		[]any{"x16", "x17"},
		16,
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
		[]any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"},
	)
}

// vreg: (vec vid name rep-type)
// Constructs a virtual register record after normalizing its AIR representation type.
func xaAirRaMkVreg(vid any, name any, repType any) any {
	return []any{vid, name, xaAirRaNormRep(repType)}
}

// Accessor for the dense integer virtual register ID.
func xaAirRaVregId(v any) any {
	return alVecRef(v, 0)
}

// Accessor for the source AIR variable name associated with a vreg.
func xaAirRaVregName(v any) any {
	return alVecRef(v, 1)
}

// Accessor for the normalized representation string (`"val"`, `"i64"`, `"f64"`, `"ptr"`, `"b1"`, `"simd"`).
func xaAirRaVregRep(v any) any {
	return alVecRef(v, 2)
}

// use / def operands
// Constructs an instruction use operand pairing a vreg ID with its register constraint.
func xaAirRaMkUse(vid any, constraint any) any {
	return []any{alSym("use"), vid, constraint}
}

// Constructs an instruction def operand pairing a vreg ID with its register/tied/early constraint.
func xaAirRaMkDef(vid any, constraint any) any {
	return []any{alSym("def"), vid, constraint}
}

// minst: (vec op uses defs clobbers flags)
// flags bitmask: 1=safepoint, 2=call, 4=flag-def, 8=flag-use,
//                16=arena-enter, 32=arena-exit, 64=catch-enter, 128=catch-exit
func xaAirRaMkMinst(op any, uses any, defs any, clobbers any, flags any) any {
	return []any{op, uses, defs, clobbers, flags}
}

// Accessor for the list of physical registers explicitly clobbered by a MIR instruction.
func xaAirRaMinstClobbers(mi any) any {
	return alVecRef(mi, 3)
}

// Accessor for the MIR instruction's effect/control bitmask (safepoint, call, flags, arena, catch).
func xaAirRaMinstFlags(mi any) any {
	return alVecRef(mi, 4)
}

// mblk: (vec bid name cold-p params minsts succs edge-copies handler-p)
// Constructs a standard (non-handler) MIR basic block with its instructions stored as a vector.
func xaAirRaMkMblk(bid any, name any, coldP any, params any, minsts any, succs any, edgeCopies any) any {
	return []any{bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, nil}
}

// Constructs a MIR basic block with an explicit catch-handler flag for must-spill enforcement.
func xaAirRaMkMblkH(bid any, name any, coldP any, handlerP any, params any, minsts any, succs any, edgeCopies any) any {
	return []any{bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, (!(handlerP == nil))}
}

// Constructs a MIR basic block with an explicit catch-handler flag and optional `h.catch.enter` target list
// `((inst-idx . handler-bid) ...)` so arena-CFG analysis snapshots each handler's entry stack at `h.catch.enter`.
// Every successor of a block built here is a normal successor; one with abnormal catch edges uses
// xa-air-ra-mk-mblk-hca.
func xaAirRaMkMblkHc(bid any, name any, coldP any, handlerP any, params any, minsts any, succs any, edgeCopies any, catchEnters any) any {
	if pairp(catchEnters) {
		return []any{
			bid,
			name,
			coldP,
			params,
			xaAirRaToVec(minsts),
			succs,
			edgeCopies,
			(!(handlerP == nil)),
			catchEnters,
		}
	} else {
		return []any{bid, name, coldP, params, xaAirRaToVec(minsts), succs, edgeCopies, (!(handlerP == nil))}
	}
}

// Constructs a MIR basic block whose normal successors `norm-succs` (ascending, a subset of `succs`) are given
// explicitly, for hand-built fixtures: `succs` minus `norm-succs` are abnormal catch edges, and slot 9 keeps the
// normal successors only when some successor is reached solely by such an edge.
func xaAirRaMkMblkHn(bid any, name any, coldP any, handlerP any, params any, minsts any, succs any, normSuccs any, edgeCopies any, catchEnters any) any {
	if (!(alEq(normSuccs, succs) || alTruthy(xaAirRaIsetEqP(normSuccs, succs)))) {
		return xaAirRaMkMblkHca(
			bid,
			name,
			coldP,
			handlerP,
			params,
			minsts,
			succs,
			edgeCopies,
			catchEnters,
			normSuccs,
		)
	} else {
		return xaAirRaMkMblkHc(bid, name, coldP, handlerP, params, minsts, succs, edgeCopies, catchEnters)
	}
}

// Constructs a MIR basic block carrying both `catch-enters` and the exact normal successor list `norm-succs`
// (excluding abnormal catch-unwind edges) whenever abnormal edges are present on the block.
func xaAirRaMkMblkHca(bid any, name any, coldP any, handlerP any, params any, minsts any, succs any, edgeCopies any, catchEnters any, normSuccs any) any {
	return []any{
		bid,
		name,
		coldP,
		params,
		xaAirRaToVec(minsts),
		succs,
		edgeCopies,
		(!(handlerP == nil)),
		catchEnters,
		normSuccs,
	}
}

// Accessor for the symbolic/string block label name.
func xaAirRaMblkName(b any) any {
	return alVecRef(b, 1)
}

// Accessor for the block's SSA parameter vreg IDs.
func xaAirRaMblkParams(b any) any {
	return alVecRef(b, 3)
}

// Accessor for the block's vector of MIR instructions (including its lowered terminator).
func xaAirRaMblkMinsts(b any) any {
	return alVecRef(b, 4)
}

// Returns the ascending `((inst-idx . handler-bid) ...)` list of `h.catch.enter` targets in `b`, or nil.
func xaAirRaMblkCatchEnters(b any) any {
	if (alLen(b) > 8) {
		return alVecRef(b, 8)
	} else {
		return nil
	}
}

// Returns true when the block carries an explicit normal-successor list (slot 9) separate from abnormal catch edges.
func xaAirRaMblkHasNormSuccsP(b any) any {
	return (alLen(b) > 9)
}

// Returns the block's normal CFG successor IDs (excluding abnormal catch-unwind edges when slot 9 is populated).
func xaAirRaMblkNormSuccs(b any) any {
	if (alLen(b) > 9) {
		return alVecRef(b, 9)
	} else {
		return alVecRef(b, 5)
	}
}

// mfn: (vec 'ra-mfn name vregs blks has-safepoint has-catch attrs)
// Constructs a MIR function record with vreg and block vectors plus safepoint/catch summary flags.
func xaAirRaMkMfn(name any, vregs any, blks any, hasSafepoint any, hasCatch any, attrs any) any {
	return []any{
		alSym("ra-mfn"),
		name,
		xaAirRaToVec(vregs),
		xaAirRaToVec(blks),
		hasSafepoint,
		hasCatch,
		attrs,
	}
}

// Accessor for the MIR function's vreg descriptor vector.
func xaAirRaMfnVregs(f any) any {
	return alVecRef(f, 2)
}

// Accessor for the MIR function's MIR basic block vector.
func xaAirRaMfnBlks(f any) any {
	return alVecRef(f, 3)
}

// Accessor for whether the function contains any safepoint (forcing a GC-counted frame).
func xaAirRaMfnHasSafepoint(f any) any {
	return alVecRef(f, 4)
}

// Canonicalizes AIR value types (including narrow ints, f32/f64, and vector forms) to allocator rep strings.
// Already-canonical lowercase spellings (the common case) return without allocating a downcased copy.
func xaAirRaNormRep(ty any) any {
	if stringp(ty) {
		if alEqual(ty, "val") {
			return "val"
		} else if alEqual(ty, "i64") {
			return "i64"
		} else if alEqual(ty, "ptr") {
			return "ptr"
		} else if alEqual(ty, "f64") {
			return "f64"
		} else if alEqual(ty, "b1") {
			return "b1"
		} else {
			return xaAirRaNormRepSlow(ty)
		}
	} else if symbolp(ty) {
		return xaAirRaNormRep(stringDowncase(alStr(ty)))
	} else if (pairp(ty) && (alEqual(alHead(ty), alSym("vec")) || alEqual(alHead(ty), alSym("v")))) {
		return "simd"
	} else {
		return "val"
	}
}

// Case-insensitive fallback of `xa-air-ra-norm-rep` for string types outside the canonical fast path.
func xaAirRaNormRepSlow(ty any) any {
	s := stringDowncase(ty)
	if alEqual(s, "val") {
		return "val"
	} else if (alEqual(s, "i64") || alEqual(s, "i32") || alEqual(s, "i16") || alEqual(s, "i8")) {
		return "i64"
	} else if (alEqual(s, "f64") || alEqual(s, "f32")) {
		return "f64"
	} else if alEqual(s, "ptr") {
		return "ptr"
	} else if alEqual(s, "b1") {
		return "b1"
	} else if alEqual(s, "simd") {
		return "simd"
	} else {
		return "val"
	}
}

// Maps a normalized rep string into the allocator's four register/spill classes: `val`, `fp`, `simd`, or `raw-int`.
func xaAirRaRepKind(rep any) any {
	nr := xaAirRaNormRep(rep)
	if alEqual(nr, "val") {
		return alSym("val")
	} else if alEqual(nr, "f64") {
		return alSym("fp")
	} else if alEqual(nr, "simd") {
		return alSym("simd")
	} else {
		return alSym("raw-int")
	}
}

// Vreg id of AIR variable `nm` in a name table: a name -> id map, or a function value table whose `(vid ty ...)` entries
// carry the bridge ids (see `xa-air-ra-bridge-vregs-v`); nil when absent.
func xaAirRaVmapGet(vmap any, nm any) any {
	v := alGet(vmap, nm)
	if pairp(v) {
		return alHead(v)
	} else {
		return v
	}
}

// Representation of vreg `vid` in a rep table: a vector indexed by vreg id, or a vid -> rep map; nil when absent.
func xaAirRaVrepGet(vrep any, vid any) any {
	if vecp(vrep) {
		if (numberp(vid) && (vid >= 0) && (vid < alLen(vrep))) {
			return alVecRef(vrep, vid)
		} else {
			return nil
		}
	} else {
		return alGet(vrep, vid)
	}
}

// Bridge vregs for the ordered variables `vars` with no map insert per variable: `(list vmap vrep vregs)` with the same
// ids as `xa-air-ra-bridge-vregs-loop`, where vrep is the rep vector indexed by vreg id and vmap is `valtbl` itself
// when its entries already carry every variable's position as their id (a freshly rebuilt table holding exactly the
// variables), else a name -> id map. Read both through `xa-air-ra-vmap-get` and `xa-air-ra-vrep-get`.
func xaAirRaBridgeVregsV(vars any, valtbl any) any {
	r := xaAirRaBridgeVregsScan(vars, valtbl, 0, true, nil, nil)
	return []any{
		func() any { if (alTruthy(alVecRef(r, 0)) && (!(valtbl == nil)) && (alLen(valtbl) == alVecRef(r, 1))) { return valtbl }; return xaAirRaBridgeVmapLoop(vars, 0, map[any]any{}) }(),
		xaAirListToVec(reverse(alVecRef(r, 2))),
		xaAirListToVec(reverse(alVecRef(r, 3))),
	}
}

// One pass of `xa-air-ra-bridge-vregs-v`: `(vec ok n reps-rev vregs-rev)`, `ok` while each variable's value-table
// entry holds its own position as the id.
func xaAirRaBridgeVregsScan(vars any, valtbl any, vid any, ok any, reps any, acc any) any {
	if (vars == nil) {
		return []any{ok, vid, reps, acc}
	} else {
		nm := alHead(vars)
		ent := func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, nm) }()
		ty := nth(1, ent)
		rep := xaAirRaNormRep(func() any { if (ty == nil) { return "val" }; return ty }())
		return xaAirRaBridgeVregsScan(
			alTail(vars),
			valtbl,
			alWrap((vid + 1)),
			alAnd(ok, func() any { return (pairp(ent) && alEq(alHead(ent), vid)) }),
			alCons(rep, reps),
			alCons([]any{vid, nm, rep}, acc),
		)
	}
}

// Name -> vreg id map of the ordered variables `vars` (a later duplicate name keeps the later id).
// !unique: vmap: !map, -> !map
func xaAirRaBridgeVmapLoop(vars any, vid any, vmap map[any]any) map[any]any {
	if (vars == nil) {
		return vmap
	} else {
		return xaAirRaBridgeVmapLoop(alTail(vars), alWrap((vid + 1)), alPut(vmap, alHead(vars), vid))
	}
}

// AIR -> Mock-MIR Bridge (xa-air-ra-from-air-fn)
// Assigns dense sequential vreg IDs to ordered AIR variables and builds name-to-vid and vid-to-rep maps.
func xaAirRaBridgeVregsLoop(vars any, valtbl any, vid any, vmap any, vrepM any, acc any) any {
	if (vars == nil) {
		return []any{vmap, vrepM, xaAirListToVec(reverse(acc))}
	} else {
		nm := alHead(vars)
		ty := nth(1, func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, nm) }())
		rep := xaAirRaNormRep(func() any { if (ty == nil) { return "val" }; return ty }())
		return xaAirRaBridgeVregsLoop(
			alTail(vars),
			valtbl,
			alWrap((vid + 1)),
			alPut(vmap, nm, vid),
			alPut(vrepM, vid, rep),
			alCons([]any{vid, nm, rep}, acc),
		)
	}
}

// Maps every AIR block label name to its dense integer block ID.
// !unique: bmap: !map, -> !map
func xaAirRaBridgeBlkMapLoop(blocks any, i any, n any, bmap map[any]any) map[any]any {
	if (i >= n) {
		return bmap
	} else {
		blk := xaAirVBlkAt(blocks, i)
		bname := xaAirBlkName(blk)
		return xaAirRaBridgeBlkMapLoop(blocks, alWrap((i + 1)), n, alPut(bmap, bname, i))
	}
}

// Resolves an AIR block's formal parameter names to their assigned MIR vreg IDs.
func xaAirRaBridgeParamVids(params any, vmap any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		nm := xaAirVParamName(alHead(params))
		vid := xaAirRaVmapGet(vmap, nm)
		return xaAirRaBridgeParamVids(
			alTail(params),
			vmap,
			func() any { if (vid == nil) { return acc }; return alCons(vid, acc) }(),
		)
	}
}

// Builds a block-indexed vector of formal parameter vreg ID lists for edge-copy construction.
func xaAirRaBridgeBlkParamVidsLoop(blocks any, i any, n any, vmap any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := xaAirVBlkAt(blocks, i)
		return xaAirRaBridgeBlkParamVidsLoop(
			blocks,
			alWrap((i + 1)),
			n,
			vmap,
			alCons(xaAirRaBridgeParamVids(xaAirBlkParams(blk), vmap, nil), acc),
		)
	}
}

// Classifies high-level AIR heap/runtime ops that may trigger GC and therefore act as safepoints.
func xaAirRaBridgeIsHGcOpP(opstr any) any {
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
		alEqual(opstr, "h.add") ||
		alEqual(opstr, "h.sub") ||
		alEqual(opstr, "h.mul") ||
		alEqual(opstr, "h.div") ||
		alEqual(opstr, "h.mod") ||
		alEqual(opstr, "h.equal") ||
		alEqual(opstr, "l.alloc") ||
		alEqual(opstr, "l.alloc.fill") ||
		alEqual(opstr, "h.car") ||
		alEqual(opstr, "h.cdr") ||
		alEqual(opstr, "h.vec.ref") ||
		alEqual(opstr, "h.map.get") ||
		alEqual(opstr, "h.catch.exit"))
}

// Classifies AIR comparison and overflow-arithmetic ops that define hardware condition flags.
func xaAirRaBridgeIsFlagDefOpP(opstr any) any {
	return (alEqual(opstr, "l.add.ovf") ||
		alEqual(opstr, "l.sub.ovf") ||
		alEqual(opstr, "l.mul.ovf") ||
		alEqual(opstr, "l.add.c") ||
		alEqual(opstr, "l.sub.c") ||
		alEqual(opstr, "l.eq") ||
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
		alEqual(opstr, "h.is") ||
		alEqual(opstr, "h.null?") ||
		alEqual(opstr, "h.lt") ||
		alEqual(opstr, "h.le") ||
		alEqual(opstr, "h.gt") ||
		alEqual(opstr, "h.ge") ||
		alEqual(opstr, "h.eq") ||
		alEqual(opstr, "h.ne"))
}

// Classifies AIR binary ops lowered to destructive two-address x86-64 instructions needing a tied def.
func xaAirRaBridgeIsX642addrP(opstr any) any {
	return (alEqual(opstr, "l.add") ||
		alEqual(opstr, "l.sub") ||
		alEqual(opstr, "l.and") ||
		alEqual(opstr, "l.or") ||
		alEqual(opstr, "l.xor") ||
		alEqual(opstr, "l.shl") ||
		alEqual(opstr, "l.shr") ||
		alEqual(opstr, "l.sar") ||
		alEqual(opstr, "l.add.ovf") ||
		alEqual(opstr, "l.sub.ovf") ||
		alEqual(opstr, "l.add.c") ||
		alEqual(opstr, "l.sub.c") ||
		alEqual(opstr, "h.fx.add") ||
		alEqual(opstr, "h.fx.sub") ||
		alEqual(opstr, "h.fx.and") ||
		alEqual(opstr, "h.fx.or") ||
		alEqual(opstr, "h.fx.xor") ||
		alEqual(opstr, "l.fadd") ||
		alEqual(opstr, "l.fsub") ||
		alEqual(opstr, "l.fmul") ||
		alEqual(opstr, "l.fdiv") ||
		alEqual(opstr, "l.fmin") ||
		alEqual(opstr, "l.fmax"))
}

// Resolves an AIR instruction's destination names to their MIR vreg IDs.
func xaAirRaBridgeDstVids(dsts any, vmap any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		vid := xaAirRaVmapGet(vmap, xaAirVDstName(alHead(dsts)))
		return xaAirRaBridgeDstVids(
			alTail(dsts),
			vmap,
			func() any { if (vid == nil) { return acc }; return alCons(vid, acc) }(),
		)
	}
}

// Build uses preserving raw argument positions!
// For calls: handles closure arg0 (`clo-reg`) + separate GPR vs FP arg register indices.
func xaAirRaBridgeBuildUsesRaw(rawArgs any, rawIdx any, vmap any, vrepM any, opstr any, target any, callP any, cloCallP any, x64P any, gidx any, fidx any, acc any) any {
	if (rawArgs == nil) {
		return reverse(acc)
	} else {
		a := alHead(rawArgs)
		if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
			return xaAirRaBridgeBuildUsesRaw(
				alTail(rawArgs),
				alWrap((rawIdx + 1)),
				vmap,
				vrepM,
				opstr,
				target,
				callP,
				cloCallP,
				x64P,
				gidx,
				fidx,
				acc,
			)
		} else {
			vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(a))
			if (vid == nil) {
				return xaAirRaBridgeBuildUsesRaw(
					alTail(rawArgs),
					alWrap((rawIdx + 1)),
					vmap,
					vrepM,
					opstr,
					target,
					callP,
					cloCallP,
					x64P,
					gidx,
					fidx,
					acc,
				)
			} else {
				rep0 := xaAirRaVrepGet(vrepM, vid)
				rep := func() any { if (rep0 == nil) { return "val" }; return rep0 }()
				rk := xaAirRaRepKind(rep)
				targs := xaAirRaTgtArgs(target)
				tfp := xaAirRaTgtFp(target)
				cloReg := func() any { if alTruthy(x64P) { return "r10" }; return "x9" }()
				sdivP := (alEqual(opstr, "l.sdiv") ||
					alEqual(opstr, "l.udiv") ||
					alEqual(opstr, "l.srem") ||
					alEqual(opstr, "l.urem"))
				mulhP := (alEqual(opstr, "l.mulh") || alEqual(opstr, "l.umulh"))
				shiftP := (alEqual(opstr, "l.shl") || alEqual(opstr, "l.shr") || alEqual(opstr, "l.sar"))
				con := func() any {
					if (alTruthy(cloCallP) && (rawIdx == 0)) {
						return []any{alSym("fixed"), cloReg}
					} else if alTruthy(callP) {
						if alEq(rk, alSym("fp")) {
							if ((fidx < 8) && (fidx < xaListLen(tfp))) {
								return []any{alSym("fixed"), nth(fidx, tfp)}
							} else {
								return alSym("fp")
							}
						} else if alEq(rk, alSym("simd")) {
							return alSym("fp")
						} else {
							if (gidx < xaListLen(targs)) {
								return []any{alSym("fixed"), nth(gidx, targs)}
							} else {
								return alSym("any")
							}
						}
					} else if (alTruthy(x64P) && (alTruthy(sdivP) || alTruthy(mulhP)) && (rawIdx == 0)) {
						return []any{alSym("fixed"), "rax"}
					} else if (alTruthy(x64P) && alTruthy(sdivP) && (rawIdx == 1)) {
						return alSym("scratch")
					} else if (alTruthy(x64P) && alTruthy(shiftP) && (rawIdx == 1)) {
						return []any{alSym("fixed"), "rcx"}
					} else if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
						return alSym("fp")
					} else {
						return alSym("any")
					}
				}()
				gidx1 := func() any {
					if (alTruthy(callP) &&
						(!(alTruthy(cloCallP) && (rawIdx == 0))) &&
						(!(alEq(rk, alSym("fp")))) &&
						(!(alEq(rk, alSym("simd"))))) {
						return alWrap((gidx + 1))
					} else {
						return gidx
					}
				}()
				fidx1 := func() any { if (alTruthy(callP) && alEq(rk, alSym("fp"))) { return alWrap((fidx + 1)) }; return fidx }()
				return xaAirRaBridgeBuildUsesRaw(
					alTail(rawArgs),
					alWrap((rawIdx + 1)),
					vmap,
					vrepM,
					opstr,
					target,
					callP,
					cloCallP,
					x64P,
					gidx1,
					fidx1,
					alCons(xaAirRaMkUse(vid, con), acc),
				)
			}
		}
	}
}

// Build defs separating GPR vs FP return regs and checking raw arg0 for tied0
func xaAirRaBridgeBuildDefs(dvids any, idx any, vrepM any, opstr any, target any, callP any, retP any, tied0Ok any, x64P any, gidx any, fidx any, acc any) any {
	if (dvids == nil) {
		return reverse(acc)
	} else {
		vid := alHead(dvids)
		rep0 := xaAirRaVrepGet(vrepM, vid)
		rep := func() any { if (rep0 == nil) { return "val" }; return rep0 }()
		rk := xaAirRaRepKind(rep)
		trets := xaAirRaTgtRets(target)
		tfp := xaAirRaTgtFp(target)
		sdivP := (alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.udiv"))
		sremP := (alEqual(opstr, "l.srem") || alEqual(opstr, "l.urem"))
		mulhP := (alEqual(opstr, "l.mulh") || alEqual(opstr, "l.umulh"))
		con := func() any {
			if ((idx == 0) && alTruthy(x64P) && alTruthy(sdivP)) {
				return []any{alSym("fixed"), "rax"}
			} else if ((idx == 0) && alTruthy(x64P) && (alTruthy(sremP) || alTruthy(mulhP))) {
				return []any{alSym("fixed"), "rdx"}
			} else if ((idx == 0) && alTruthy(tied0Ok)) {
				return []any{alSym("tied"), 0}
			} else if (alTruthy(callP) || alTruthy(retP)) {
				if alEq(rk, alSym("fp")) {
					if ((fidx < 8) && (fidx < xaListLen(tfp))) {
						return []any{alSym("fixed"), nth(fidx, tfp)}
					} else {
						return alSym("fp")
					}
				} else if alEq(rk, alSym("simd")) {
					return alSym("fp")
				} else {
					if (gidx < xaListLen(trets)) {
						return []any{alSym("fixed"), nth(gidx, trets)}
					} else {
						return alSym("any")
					}
				}
			} else if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
				return alSym("fp")
			} else {
				return alSym("any")
			}
		}()
		gidx1 := func() any {
			if ((alTruthy(callP) || alTruthy(retP)) &&
				(!(alEq(rk, alSym("fp")))) &&
				(!(alEq(rk, alSym("simd"))))) {
				return alWrap((gidx + 1))
			} else {
				return gidx
			}
		}()
		fidx1 := func() any { if ((alTruthy(callP) || alTruthy(retP)) && alEq(rk, alSym("fp"))) { return alWrap((fidx + 1)) }; return fidx }()
		return xaAirRaBridgeBuildDefs(
			alTail(dvids),
			alWrap((idx + 1)),
			vrepM,
			opstr,
			target,
			callP,
			retP,
			tied0Ok,
			x64P,
			gidx1,
			fidx1,
			alCons(xaAirRaMkDef(vid, con), acc),
		)
	}
}

// Checks whether raw argument 0 is a variable operand so x86-64 two-address ops can legally tie def0 to use0.
func xaAirRaBridgeRawArg0VarP(rawArgs any) any {
	return (pairp(rawArgs) && alEq(xaAirVOpTag(alHead(rawArgs)), alSym("var")))
}

// Lowers one AIR instruction into a MIR instruction with ABI constraints, clobber sets, and effect flags.
func xaAirRaBridgeInst(ins any, vmap any, vrepM any, target any) any {
	op := xaAirInstOp(ins)
	opstr := alStr(op)
	x64P := alEqual(xaAirRaTgtName(target), "x86-64")
	rawArgs := xaAirInstArgs(ins)
	defVids := xaAirRaBridgeDstVids(xaAirInstDsts(ins), vmap, nil)
	attrs := xaAirInstAttrs(ins)
	inNursP := alAnd(
		x64P,
		func() any {
			return alAnd(
				alEqual(opstr, "call.rt"),
				func() any {
					return alAnd(
						func() any {
							cn := xaAirVCalleeName(rawArgs)
							return (alEqual(cn, "rt_w1d_in_nursery") || alEqual(cn, "rt_w1d_vec_writable"))
						}(),
						func() any {
							return ((xaListLen(rawArgs) == 2) && (xaListLen(defVids) == 1))
						},
					)
				},
			)
		},
	)
	callP := alAnd((!alTruthy(inNursP)), func() any { return xaAirVAnyCallOpP(opstr) })
	extCallP := alEqual(opstr, "call.ext")
	extRawP := alEqual(opstr, "call.ext.raw")
	cloCallP := (alEqual(opstr, "call.clo") || alEqual(opstr, "h.mv.call"))
	ngAttr := xaAirVGetAttr(attrs, "nogc")
	aeres := xaAirVAttrEffMask(attrs, 0, nil)
	nogcCallP := alOr(
		extRawP,
		func() any {
			return (alEqual(opstr, "call.rt") &&
				(!(ngAttr == nil)) &&
				(!(alTail(ngAttr) == nil)) &&
				((alTail(aeres) & 28) == 0) &&
				(xaAirVHasAttrP(attrs, "safepoint") == nil))
		},
	)
	arenaEnterP := alEqual(opstr, "h.arena.enter")
	arenaExitP := alEqual(opstr, "h.arena.exit")
	catchEnterP := alEqual(opstr, "h.catch.enter")
	catchExitP := alEqual(opstr, "h.catch.exit")
	safepointP := alOr(
		alAnd(callP, func() any { return (!alTruthy(nogcCallP)) }),
		func() any {
			return alOr(
				arenaExitP,
				func() any {
					return alOr(
						catchEnterP,
						func() any {
							return alOr(catchExitP, func() any { return xaAirRaBridgeIsHGcOpP(opstr) })
						},
					)
				},
			)
		},
	)
	flagDefP := xaAirRaBridgeIsFlagDefOpP(opstr)
	flagUseP := alEqual(opstr, "l.select")
	f0 := func() any { if alTruthy(safepointP) { return 1 }; return 0 }()
	f1 := func() any { if alTruthy(callP) { return (f0 | 2) }; return f0 }()
	f2 := func() any { if alTruthy(flagDefP) { return (f1 | 4) }; return f1 }()
	f3 := func() any { if alTruthy(flagUseP) { return (f2 | 8) }; return f2 }()
	f4 := func() any { if alTruthy(arenaEnterP) { return (f3 | 16) }; return f3 }()
	f5 := func() any { if alTruthy(arenaExitP) { return (f4 | 32) }; return f4 }()
	f6 := func() any { if alTruthy(catchEnterP) { return (f5 | 64) }; return f5 }()
	flags := func() any { if alTruthy(catchExitP) { return (f6 | 128) }; return f6 }()
	sdivP := (alEqual(opstr, "l.sdiv") ||
		alEqual(opstr, "l.udiv") ||
		alEqual(opstr, "l.srem") ||
		alEqual(opstr, "l.urem"))
	mulClobP := (alEqual(opstr, "l.mulh") ||
		alEqual(opstr, "l.umulh") ||
		alEqual(opstr, "l.mul.ovf") ||
		alEqual(opstr, "h.fx.div") ||
		alEqual(opstr, "h.fx.mod"))
	sysP := alEqual(opstr, "l.sys")
	isaP := alEqual(opstr, "l.isa")
	isaKind := func() any {
		if alTruthy(isaP) {
			ka := xaAirVGetAttr(xaAirInstAttrs(ins), "isa")
			if ((!(ka == nil)) && stringp(alTail(ka))) {
				return alTail(ka)
			} else {
				return ""
			}
		} else {
			return ""
		}
	}()
	clobbers := func() any {
		if alTruthy(extCallP) {
			return append(xaAirRaTgtAllCaller(target), xaAirRaTgtRoot(target))
		} else if (alTruthy(callP) || alTruthy(arenaExitP) || alTruthy(safepointP) || alTruthy(arenaEnterP)) {
			return xaAirRaTgtAllCaller(target)
		} else if alTruthy(inNursP) {
			return []any{"r10", "flags"}
		} else if (alTruthy(x64P) && alTruthy(isaP)) {
			return []any{"rax", "rcx", "rdx", "flags"}
		} else if (alTruthy(isaP) && (alEqual(isaKind, "a64-hvc0") || alEqual(isaKind, "a64-smc0"))) {
			return alCons("flags", xaAirRaTgtAllCaller(target))
		} else if (alTruthy(isaP) && (alEqual(isaKind, "a64-rndr") || alEqual(isaKind, "a64-rndrrs"))) {
			return alCons("flags", xaAirRaTgtScratch(target))
		} else if alTruthy(isaP) {
			return xaAirRaTgtScratch(target)
		} else if (alTruthy(x64P) && alTruthy(sysP)) {
			return []any{"rax", "rcx", "r11"}
		} else if alTruthy(sysP) {
			return xaAirRaTgtScratch(target)
		} else if (alTruthy(x64P) && (alTruthy(sdivP) || alTruthy(mulClobP))) {
			return []any{"rax", "rdx"}
		} else {
			return nil
		}
	}()
	uses := xaAirRaBridgeBuildUsesRaw(
		rawArgs,
		0,
		vmap,
		vrepM,
		opstr,
		target,
		callP,
		cloCallP,
		x64P,
		0,
		0,
		nil,
	)
	tied0Ok := alAnd(
		x64P,
		func() any {
			return alAnd(
				xaAirRaBridgeIsX642addrP(opstr),
				func() any {
					return alAnd(xaAirRaBridgeRawArg0VarP(rawArgs), func() any { return (pairp(uses) && pairp(defVids)) })
				},
			)
		},
	)
	defs := xaAirRaBridgeBuildDefs(defVids, 0, vrepM, opstr, target, callP, nil, tied0Ok, x64P, 0, 0, nil)
	mop := func() any {
		if (alEqual(opstr, "l.fix.word") &&
			alTruthy(func() any {
				ta := xaAirVGetAttr(xaAirInstAttrs(ins), "tag0")
				return ((!(ta == nil)) && (!(alTail(ta) == nil)))
			}())) {
			return "l.fix.word.t0"
		} else {
			return opstr
		}
	}()
	return xaAirRaMkMinst(mop, uses, defs, clobbers, flags)
}

// Lowers all body instructions of an AIR block into an ordered list of MIR instructions.
func xaAirRaBridgeInstsLoop(insts any, i any, n any, vmap any, vrepM any, target any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirRaBridgeInstsLoop(
			insts,
			alWrap((i + 1)),
			n,
			vmap,
			vrepM,
			target,
			alCons(xaAirRaBridgeInst(xaAirVInstAt(insts, i), vmap, vrepM, target), acc),
		)
	}
}

// Zips successor block parameter vregs with branch variable arguments to form `(dst . src)` edge-copy pairs.
func xaAirRaBridgeEdgePairs(params any, args any, vmap any, acc any) any {
	if ((params == nil) || (args == nil)) {
		return reverse(acc)
	} else {
		pvid := alHead(params)
		aop := alHead(args)
		if alEq(xaAirVOpTag(aop), alSym("var")) {
			vid := xaAirRaVmapGet(vmap, xaAirVOpArg1(aop))
			if (vid == nil) {
				return xaAirRaBridgeEdgePairs(alTail(params), alTail(args), vmap, acc)
			} else {
				return xaAirRaBridgeEdgePairs(alTail(params), alTail(args), vmap, alCons(alCons(pvid, vid), acc))
			}
		} else {
			return xaAirRaBridgeEdgePairs(alTail(params), alTail(args), vmap, acc)
		}
	}
}

// Extracts successor block IDs and edge-copy lists from branch/switch target operands.
func xaAirRaBridgeBlkRefsLoop(xs any, bmap any, bpvids any, vmap any, succsAcc any, ecAcc any) any {
	if (xs == nil) {
		return alCons(reverse(succsAcc), reverse(ecAcc))
	} else {
		it := alHead(xs)
		bref := func() any { if alEq(xaAirVOpTag(it), alSym("sw-arm")) { return xaAirVOpArg2(it) }; return it }()
		if alEq(xaAirVOpTag(bref), alSym("blk-ref")) {
			bname := xaAirVOpArg1(bref)
			bargs := xaAirVOpArg2(bref)
			sbid := alGet(bmap, bname)
			if (sbid == nil) {
				return xaAirRaBridgeBlkRefsLoop(alTail(xs), bmap, bpvids, vmap, succsAcc, ecAcc)
			} else {
				sparams := func() any { if (vecp(bpvids) && (sbid < alLen(bpvids))) { return alVecRef(bpvids, sbid) }; return nil }()
				pairs := xaAirRaBridgeEdgePairs(sparams, bargs, vmap, nil)
				return xaAirRaBridgeBlkRefsLoop(
					alTail(xs),
					bmap,
					bpvids,
					vmap,
					alCons(sbid, succsAcc),
					func() any { if (pairs == nil) { return ecAcc }; return alCons([]any{sbid, pairs}, ecAcc) }(),
				)
			}
		} else {
			return xaAirRaBridgeBlkRefsLoop(alTail(xs), bmap, bpvids, vmap, succsAcc, ecAcc)
		}
	}
}

// Scans block body instructions for `h.case` dispatch ops to collect their target successors and edge copies.
func xaAirRaBridgeHcaseRefsInsts(insts any, i any, n any, bmap any, bpvids any, vmap any, succsAcc any, ecAcc any) any {
	if (i >= n) {
		return alCons(succsAcc, ecAcc)
	} else {
		ins := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		if alEqual(opstr, "h.case") {
			refs := xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, bpvids, vmap, nil, nil)
			return xaAirRaBridgeHcaseRefsInsts(
				insts,
				alWrap((i + 1)),
				n,
				bmap,
				bpvids,
				vmap,
				xaAppendFast(succsAcc, alHead(refs)),
				xaAppendFast(ecAcc, alTail(refs)),
			)
		} else {
			return xaAirRaBridgeHcaseRefsInsts(insts, alWrap((i + 1)), n, bmap, bpvids, vmap, succsAcc, ecAcc)
		}
	}
}

// Compute catch handler targets & active catch stack per block on air-fn
// Simulates `h.catch.enter`/`h.catch.exit` stack updates across a block and records abnormal edges to active handlers.
func xaAirRaBridgeCatchStepInsts(insts any, i any, n any, bmap any, cstk any, abnAcc any, htargetsAcc any, pushedFull any) any {
	if (i >= n) {
		return []any{cstk, abnAcc, htargetsAcc}
	} else {
		ins := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		if alEqual(opstr, "h.catch.enter") {
			refs := xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, []any{}, map[any]any{}, nil, nil)
			hid := func() any { if pairp(alHead(refs)) { return alHead(alHead(refs)) }; return nil }()
			if (hid == nil) {
				return xaAirRaBridgeCatchStepInsts(
					insts,
					alWrap((i + 1)),
					n,
					bmap,
					cstk,
					abnAcc,
					htargetsAcc,
					pushedFull,
				)
			} else {
				return xaAirRaBridgeCatchStepInsts(
					insts,
					alWrap((i + 1)),
					n,
					bmap,
					alCons(hid, cstk),
					alCons(hid, abnAcc),
					alCons([]any{hid, cstk}, htargetsAcc),
					nil,
				)
			}
		} else if alEqual(opstr, "h.catch.exit") {
			return xaAirRaBridgeCatchStepInsts(
				insts,
				alWrap((i + 1)),
				n,
				bmap,
				func() any { if pairp(cstk) { return alTail(cstk) }; return nil }(),
				abnAcc,
				htargetsAcc,
				nil,
			)
		} else {
			throwP := alOr(
				xaAirVAnyCallOpP(opstr),
				func() any {
					return alOr(
						xaAirRaBridgeIsHGcOpP(opstr),
						func() any {
							return (alEqual(opstr, "h.arena.enter") || alEqual(opstr, "h.arena.exit"))
						},
					)
				},
			)
			if (alTruthy(throwP) && pairp(cstk)) {
				if alTruthy(pushedFull) {
					return xaAirRaBridgeCatchStepInsts(insts, alWrap((i + 1)), n, bmap, cstk, abnAcc, htargetsAcc, true)
				} else {
					return xaAirRaBridgeCatchStepInsts(
						insts,
						alWrap((i + 1)),
						n,
						bmap,
						cstk,
						xaAppendFast(cstk, abnAcc),
						htargetsAcc,
						true,
					)
				}
			} else {
				return xaAirRaBridgeCatchStepInsts(
					insts,
					alWrap((i + 1)),
					n,
					bmap,
					cstk,
					abnAcc,
					htargetsAcc,
					pushedFull,
				)
			}
		}
	}
}

// Collects normal CFG successors of an AIR block for forward catch-stack propagation.
func xaAirRaBridgeCatchSuccs(blocks any, blk any, bmap any) any {
	insts := xaAirBlkInsts(blk)
	term := xaAirBlkTerm(blk)
	hr := xaAirRaBridgeHcaseRefsInsts(
		insts,
		0,
		xaAirVNinsts(insts),
		bmap,
		[]any{},
		map[any]any{},
		nil,
		nil,
	)
	tr := func() any { if (term == nil) { return alCons(nil, nil) }; return xaAirRaBridgeBlkRefsLoop(xaAirTermArgs(term), bmap, []any{}, map[any]any{}, nil, nil) }()
	return xaAirRaIsetFromList(xaAppendFast(alHead(hr), alHead(tr)))
}

// Seeds unvisited successor blocks onto the catch-stack BFS worklist with the outgoing catch stack.
func xaAirRaBridgeCatchWlPush(targets any, cstk any, cstkIn any, q any, vis any) any {
	if (targets == nil) {
		return []any{cstkIn, q, vis}
	} else {
		tb := alHead(targets)
		if (!(alHas(vis, tb))) {
			return xaAirRaBridgeCatchWlPush(
				alTail(targets),
				cstk,
				alPut(cstkIn, tb, cstk),
				xaAirRaQPush(tb, q),
				alPut(vis, tb, true),
			)
		} else {
			return xaAirRaBridgeCatchWlPush(alTail(targets), cstk, cstkIn, q, vis)
		}
	}
}

// Enqueues newly discovered catch handler blocks with the enclosing catch stack active before `h.catch.enter`.
func xaAirRaBridgeCatchPropHandlers(htargets any, cstkIn any, q any, vis any) any {
	if (htargets == nil) {
		return []any{cstkIn, q, vis}
	} else {
		h := alHead(htargets)
		res := xaAirRaBridgeCatchWlPush([]any{nth(0, h)}, nth(1, h), cstkIn, q, vis)
		return xaAirRaBridgeCatchPropHandlers(alTail(htargets), nth(0, res), nth(1, res), nth(2, res))
	}
}

// Runs forward BFS over the AIR CFG to compute abnormal control-flow edges from throwing blocks to active handlers.
func xaAirRaBridgeCatchWl(q any, vis any, blocks any, bmap any, cstkIn any, abnEdgesM any) any {
	if alTruthy(xaAirRaQEmptyP(q)) {
		return abnEdgesM
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		blk := xaAirVBlkAt(blocks, bid)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		tmOp := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		stk0 := alGet(cstkIn, bid)
		sr := xaAirRaBridgeCatchStepInsts(insts, 0, xaAirVNinsts(insts), bmap, stk0, nil, nil, nil)
		stk1 := nth(0, sr)
		abn0 := nth(1, sr)
		htargets := nth(2, sr)
		abn2 := func() any { if (pairp(stk1) && (alEqual(tmOp, "h.catch-ret") || alEqual(tmOp, "trap"))) { return xaAppendFast(stk1, abn0) }; return abn0 }()
		abnM1 := func() any { if (abn2 == nil) { return abnEdgesM }; return alPut(abnEdgesM, bid, xaAirRaIsetFromList(abn2)) }()
		succs := xaAirRaBridgeCatchSuccs(blocks, blk, bmap)
		pr1 := xaAirRaBridgeCatchWlPush(succs, stk1, cstkIn, q1, vis)
		pr2 := xaAirRaBridgeCatchPropHandlers(htargets, nth(0, pr1), nth(1, pr1), nth(2, pr1))
		return xaAirRaBridgeCatchWl(nth(1, pr2), nth(2, pr2), blocks, bmap, nth(0, pr2), abnM1)
	}
}

// Scans AIR block body instructions for `h.catch.enter` sites and returns `(inst-idx . handler-bid)` pairs in order.
func xaAirRaBridgeCatchEntersInsts(insts any, i any, n any, bmap any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirInstOp(ins)
		if (alEq(op, alSym("h.catch.enter")) || alEqual(op, "h.catch.enter")) {
			refs := xaAirRaBridgeBlkRefsLoop(xaAirInstArgs(ins), bmap, []any{}, map[any]any{}, nil, nil)
			hid := func() any { if pairp(alHead(refs)) { return alHead(alHead(refs)) }; return nil }()
			return xaAirRaBridgeCatchEntersInsts(
				insts,
				alWrap((i + 1)),
				n,
				bmap,
				func() any { if (hid == nil) { return acc }; return alCons(alCons(i, hid), acc) }(),
			)
		} else {
			return xaAirRaBridgeCatchEntersInsts(insts, alWrap((i + 1)), n, bmap, acc)
		}
	}
}

// Returns true if any MIR instruction in a list has at least one bit set from the given flags mask.
func xaAirRaBridgeAnyFlagP(minsts any, mask any) any {
	if (minsts == nil) {
		return nil
	} else if (!((alVecRef(alHead(minsts), 4) & mask) == 0)) {
		return true
	} else {
		return xaAirRaBridgeAnyFlagP(alTail(minsts), mask)
	}
}

// Lowers every AIR block (body, terminator, normal/abnormal successors, edge copies) and tracks function-wide safepoint/catch flags.
func xaAirRaBridgeBlocksLoop(blocks any, i any, n any, bmap any, bpvids any, vmap any, vrepM any, abnEdgesM any, target any, blkAcc any, spP any, catchP any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(blkAcc)), spP, catchP}
	} else {
		blk := xaAirVBlkAt(blocks, i)
		bname := xaAirBlkName(blk)
		battrs := xaAirBlkAttrs(blk)
		coldP := alOr(xaAirVHasAttrP(battrs, "cold"), func() any { return xaAirVHasAttrP(battrs, "pwf-cold") })
		handlerP := xaAirVHasAttrP(battrs, "handler")
		params := alVecRef(bpvids, i)
		insts := xaAirBlkInsts(blk)
		minstsBody := xaAirRaBridgeInstsLoop(insts, 0, xaAirVNinsts(insts), vmap, vrepM, target, nil)
		tm := xaAirBlkTerm(blk)
		tmOp := alStr(xaAirTermOp(tm))
		tmArgs := xaAirTermArgs(tm)
		tcallP := xaAirVTailcallOpP(tmOp)
		cloTcallP := alEqual(tmOp, "tailcall.clo")
		retP := alEqual(tmOp, "ret")
		brP := alEqual(tmOp, "br")
		cretP := alEqual(tmOp, "h.catch-ret")
		userTrapP := (alEqual(tmOp, "trap") && pairp(tmArgs) && alEqual(xaAirVOpArg1(alHead(tmArgs)), "user"))
		x64P := alEqual(xaAirRaTgtName(target), "x86-64")
		tmUses := xaAirRaBridgeBuildUsesRaw(
			tmArgs,
			0,
			vmap,
			vrepM,
			tmOp,
			target,
			alOr(retP, func() any { return tcallP }),
			cloTcallP,
			x64P,
			0,
			0,
			nil,
		)
		tmFlags := (func() any { if alTruthy(brP) { return 8 }; return 0 }() | func() any { if (alTruthy(cretP) || alTruthy(userTrapP)) { return 1 }; return 0 }())
		tmMinst := xaAirRaMkMinst(tmOp, tmUses, nil, nil, tmFlags)
		minsts := xaAppendFast(minstsBody, []any{tmMinst})
		hcaseRefs := xaAirRaBridgeHcaseRefsInsts(insts, 0, xaAirVNinsts(insts), bmap, bpvids, vmap, nil, nil)
		trefs := xaAirRaBridgeBlkRefsLoop(tmArgs, bmap, bpvids, vmap, nil, nil)
		abnSuccs := alGet(abnEdgesM, i)
		normSuccs := xaAirRaIsetFromList(xaAppendFast(alHead(hcaseRefs), alHead(trefs)))
		succs := func() any { if (abnSuccs == nil) { return normSuccs }; return xaAirRaIsetUnion(abnSuccs, normSuccs) }()
		ecs := xaAppendFast(alTail(hcaseRefs), alTail(trefs))
		hasCe := xaAirRaBridgeAnyFlagP(minstsBody, 64)
		ceTargets := func() any { if alTruthy(hasCe) { return xaAirRaBridgeCatchEntersInsts(insts, 0, xaAirVNinsts(insts), bmap, nil) }; return nil }()
		blkCatch := alOr(
			handlerP,
			func() any {
				return alOr(
					hasCe,
					func() any {
						return alOr(xaAirRaBridgeAnyFlagP(minsts, 128), func() any { return cretP })
					},
				)
			},
		)
		blkSp := alOr(blkCatch, func() any { return xaAirRaBridgeAnyFlagP(minsts, 1) })
		mblk := func() any { if (abnSuccs == nil) { return xaAirRaMkMblkHc(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets) }; return xaAirRaMkMblkHca(i, bname, coldP, handlerP, params, minsts, succs, ecs, ceTargets, normSuccs) }()
		return xaAirRaBridgeBlocksLoop(
			blocks,
			alWrap((i + 1)),
			n,
			bmap,
			bpvids,
			vmap,
			vrepM,
			abnEdgesM,
			target,
			alCons(mblk, blkAcc),
			alOr(spP, func() any { return blkSp }),
			alOr(catchP, func() any { return blkCatch }),
		)
	}
}

// Fast pre-check detecting whether any AIR block has the `handler` attribute so non-catching functions skip catch BFS.
func xaAirRaBlocksHaveHandlerP(blocks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blocks, i)), "handler")) {
		return true
	} else {
		return xaAirRaBlocksHaveHandlerP(blocks, alWrap((i + 1)), n)
	}
}

// Top-level AIR-to-MIR bridge producing a complete `ra-mfn` ready for RPO, liveness, and register allocation.
func xaAirRaFromAirFn(airFn any, target any) any {
	blocks := xaAirFnBlocks(airFn)
	nblks := xaAirVNblks(blocks)
	valtbl := xaAirFnValtbl(airFn)
	vars := xaAirVOrderedVars(airFn)
	vr := xaAirRaBridgeVregsLoop(vars, valtbl, 0, map[any]any{}, map[any]any{}, nil)
	vmap := nth(0, vr)
	vrepM := nth(1, vr)
	vregs := nth(2, vr)
	bmap := xaAirRaBridgeBlkMapLoop(blocks, 0, nblks, map[any]any{})
	bpvids := xaAirRaBridgeBlkParamVidsLoop(blocks, 0, nblks, vmap, nil)
	abnEdgesM := func() any {
		if ((nblks == 0) || (!(alTruthy(xaAirRaBlocksHaveHandlerP(blocks, 0, nblks))))) {
			return map[any]any{}
		} else {
			return xaAirRaBridgeCatchWl(
				xaAirRaQPush(0, alCons(nil, nil)),
				alPut(map[any]any{}, 0, true),
				blocks,
				bmap,
				alPut(map[any]any{}, 0, nil),
				map[any]any{},
			)
		}
	}()
	bres := xaAirRaBridgeBlocksLoop(
		blocks,
		0,
		nblks,
		bmap,
		bpvids,
		vmap,
		vrepM,
		abnEdgesM,
		target,
		nil,
		nil,
		nil,
	)
	return xaAirRaMkMfn(
		xaAirFnName(airFn),
		vregs,
		nth(0, bres),
		nth(1, bres),
		nth(2, bres),
		xaAirFnAttrs(airFn),
	)
}

// Returns true if `needle` occurs anywhere inside `hay` (non-allocating native substring search).
func xaAirRaStrHasP(hay any, needle any) any {
	return (stringFind(hay, needle, 0) >= 0)
}

// True when all bytes of `s` from index `i` to `n` are ASCII digits `0..9`.
func xaAirRaAllDigitsP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaAirRaAllDigitsP(s, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Fast negative filter for compiler-generated `<2..3 lowercase letters>_<digits>` block names (such as `lb_0`,
// `cth_1`, `cel_2`, `thn_0`, `els_1`, `ifj_3`, `and_2`, `or_3`, `entry`) that cannot contain slow/err/trap/oob/fail.
func xaAirRaColdNameP(nm any) any {
	n := alLen(nm)
	if (n < 3) {
		return nil
	} else if ((n == 5) && alEqual(nm, "entry")) {
		return nil
	} else if ((n >= 4) && (alAt(nm, 2) == 95) && alTruthy(xaAirRaAllDigitsP(nm, 3, n))) {
		return nil
	} else if ((n >= 5) &&
		(alAt(nm, 3) == 95) &&
		alTruthy(xaAirRaAllDigitsP(nm, 4, n)) &&
		alTruthy(func() any {
			c0 := alAt(nm, 0)
			return ((!(c0 == 101)) && (!(c0 == 69)) && (!(c0 == 111)) && (!(c0 == 79)))
		}())) {
		return nil
	} else {
		low := stringDowncase(nm)
		return alOr(
			xaAirRaStrHasP(low, "slow"),
			func() any {
				return alOr(
					xaAirRaStrHasP(low, "err"),
					func() any {
						return alOr(
							xaAirRaStrHasP(low, "trap"),
							func() any {
								return alOr(xaAirRaStrHasP(low, "oob"), func() any { return xaAirRaStrHasP(low, "fail") })
							},
						)
					},
				)
			},
		)
	}
}

// Heuristically identifies cold blocks (cold/handler attr, trap/tailcall terminator, or slow/err/oob label) to defer in layout.
func xaAirRaRpoColdBlkP(blk any) any {
	return alOr(
		alVecRef(blk, 2),
		func() any {
			return alOr(
				alVecRef(blk, 7),
				func() any {
					return func() any {
						minsts := alVecRef(blk, 4)
						nm := alLen(minsts)
						tmOp := func() any { if (nm > 0) { return alVecRef(alVecRef(minsts, alWrap((nm - 1))), 0) }; return "" }()
						return alOr(
							xaAirVTailcallOpP(tmOp),
							func() any {
								return alOr(
									alEqual(tmOp, "trap"),
									func() any {
										return func() any {
											bn := alVecRef(blk, 1)
											return xaAirRaColdNameP(func() any { if stringp(bn) { return bn }; return alStr(bn) }())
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
}

// Evaluates `xa-air-ra-rpo-cold-blk-p` once per block into a vector so successor ordering never re-derives it per edge.
func xaAirRaRpoColdVecLoop(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRaRpoColdVecLoop(
			blks,
			alWrap((i + 1)),
			n,
			alCons(xaAirRaRpoColdBlkP(alVecRef(blks, i)), acc),
		)
	}
}

// Orders DFS successors with cold blocks pushed first so reverse postorder places hot paths before cold paths
// (`cold-v` holds the precomputed per-block cold predicate).
func xaAirRaRpoSplitSuccs(succs any, coldV any, hotAcc any, coldAcc any) any {
	if (succs == nil) {
		return xaAppendFast(reverse(coldAcc), reverse(hotAcc))
	} else {
		s := alHead(succs)
		coldP := alAnd(
			(s >= 0),
			func() any {
				return alAnd((s < alLen(coldV)), func() any { return alVecRef(coldV, s) })
			},
		)
		if alTruthy(coldP) {
			return xaAirRaRpoSplitSuccs(alTail(succs), coldV, hotAcc, alCons(s, coldAcc))
		} else {
			return xaAirRaRpoSplitSuccs(alTail(succs), coldV, alCons(s, hotAcc), coldAcc)
		}
	}
}

// Block-id sets for the DFS walks: a fixnum bitmask when the function has at most 60 blocks, else a persistent
// i64-vec of 32-bit words (an update copies only nblks/32 words, no map node).
func xaAirRaBsetNew(nblks any) any {
	if (nblks <= 60) {
		return 0
	} else {
		return i64VecMake(alWrap((alShr(nblks, 5) + 1)), 0)
	}
}

// True when block `b` is in block set `bs`.
func xaAirRaBsetHas(bs any, b any) any {
	if numberp(bs) {
		return (!((bs & alWrap(alShl(1, b))) == 0))
	} else {
		return (!((alVecRef(bs, alShr(b, 5)) & alWrap(alShl(1, (b & 31)))) == 0))
	}
}

// Block set `bs` with `b` added.
func xaAirRaBsetAdd(bs any, b any) any {
	if numberp(bs) {
		return (bs | alWrap(alShl(1, b)))
	} else {
		w := alShr(b, 5)
		return i64VecSet(bs, w, (alVecRef(bs, w) | alWrap(alShl(1, (b & 31)))))
	}
}

// Block set `bs` with `b` removed.
func xaAirRaBsetDel(bs any, b any) any {
	if numberp(bs) {
		return xaAirRaBmAndnot(bs, alWrap(alShl(1, b)))
	} else {
		w := alShr(b, 5)
		return i64VecSet(bs, w, xaAirRaBmAndnot(alVecRef(bs, w), alWrap(alShl(1, (b & 31)))))
	}
}

// Returns the DFS stack depth (frames at/below `hd`, higher = deeper inner loop) of loop header `hd`, or 0 if absent.
// Higher depth identifies an inner loop header so inner-loop bodies stay contiguous in RPO layout.
// local
func xaAirRaRpoHdDepth(frames any, hd any) any {
	if (frames == nil) {
		return 0
	} else if (alHead(alHead(frames)) == hd) {
		return xaListLen(frames)
	} else {
		return xaAirRaRpoHdDepth(alTail(frames), hd)
	}
}

// Finds loop headers and in-loop path edges by an explicit-stack DFS from entry, recording each edge's innermost
// enclosing header depth in `heads` (`parent -> ((child . depth) ...)`).
func xaAirRaRpoHeadsLoop(stk any, blks any, nblks any, vis any, onstk any, heads any) any {
	if (stk == nil) {
		return heads
	} else {
		top := alHead(stk)
		remStk := alTail(stk)
		bid := alHead(top)
		remSuccs := alTail(top)
		if (remSuccs == nil) {
			return xaAirRaRpoHeadsLoop(remStk, blks, nblks, vis, xaAirRaBsetDel(onstk, bid), heads)
		} else {
			s := alHead(remSuccs)
			nstk := alCons(alCons(bid, alTail(remSuccs)), remStk)
			if ((s < 0) || (s >= nblks)) {
				return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, heads)
			} else if alTruthy(xaAirRaBsetHas(onstk, s)) {
				d := xaAirRaRpoHdDepth(nstk, s)
				nh := xaAirRaRpoMarkPath(nstk, s, d, heads)
				return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, nh)
			} else if alTruthy(xaAirRaBsetHas(vis, s)) {
				return xaAirRaRpoHeadsLoop(nstk, blks, nblks, vis, onstk, heads)
			} else {
				return xaAirRaRpoHeadsLoop(
					alCons(alCons(s, alVecRef(alVecRef(blks, s), 5)), nstk),
					blks,
					nblks,
					xaAirRaBsetAdd(vis, s),
					xaAirRaBsetAdd(onstk, s),
					heads,
				)
			}
		}
	}
}

// Recorded innermost loop depth for edge `(* -> s)` in alist `al`, or 0 when outside all loops.
// local
func xaAirRaRpoEdgeDepth(s any, al any) any {
	if (al == nil) {
		return 0
	} else if (alHead(alHead(al)) == s) {
		return alTail(alHead(al))
	} else {
		return xaAirRaRpoEdgeDepth(s, alTail(al))
	}
}

// Splits successors into `(cold-list . hot-list)` preserving original order in each partition.
// local
func xaAirRaRpoPartCold(succs any, coldV any, coldAcc any, hotAcc any) any {
	if (succs == nil) {
		return alCons(reverse(coldAcc), reverse(hotAcc))
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < alLen(coldV)) && alTruthy(alVecRef(coldV, s))) {
			return xaAirRaRpoPartCold(alTail(succs), coldV, alCons(s, coldAcc), hotAcc)
		} else {
			return xaAirRaRpoPartCold(alTail(succs), coldV, coldAcc, alCons(s, hotAcc))
		}
	}
}

// DFS successor order of block `bid`: cold successors first, then hot ones ordered by ascending innermost loop depth
// so reverse postorder keeps inner loop bodies contiguous right after their header and before exit/outer-loop paths.
func xaAirRaRpoOrderSuccs(bid any, blks any, coldV any, heads any, nblks any) any {
	part := xaAirRaRpoPartCold(alVecRef(alVecRef(blks, bid), 5), coldV, nil, nil)
	cold := alHead(part)
	hot := alTail(part)
	hot1 := func() any { if (pairp(hot) && pairp(alTail(hot)) && alHas(heads, bid)) { return xaAirRaRpoSortHot(hot, alGet(heads, bid), nil) }; return hot }()
	if (cold == nil) {
		return hot1
	} else {
		return xaAppendFast(cold, hot1)
	}
}

// Iterative explicit-stack DFS building reverse postorder over reachable CFG blocks.
func xaAirRaRpoDfsLoop(stk any, blks any, coldV any, heads any, nblks any, vis any, rpo any) any {
	if (stk == nil) {
		return alCons(vis, rpo)
	} else {
		top := alHead(stk)
		remStk := alTail(stk)
		bid := alHead(top)
		remSuccs := alTail(top)
		if (remSuccs == nil) {
			return xaAirRaRpoDfsLoop(remStk, blks, coldV, heads, nblks, vis, alCons(bid, rpo))
		} else {
			s := alHead(remSuccs)
			nstk := alCons(alCons(bid, alTail(remSuccs)), remStk)
			if ((s >= 0) && (s < nblks) && (!(alTruthy(xaAirRaBsetHas(vis, s))))) {
				ssuccs := xaAirRaRpoOrderSuccs(s, blks, coldV, heads, nblks)
				return xaAirRaRpoDfsLoop(
					alCons(alCons(s, ssuccs), nstk),
					blks,
					coldV,
					heads,
					nblks,
					xaAirRaBsetAdd(vis, s),
					rpo,
				)
			} else {
				return xaAirRaRpoDfsLoop(nstk, blks, coldV, heads, nblks, vis, rpo)
			}
		}
	}
}

// Appends RPO traversals of any unreachable blocks after reachable blocks so every block gets a linear span.
func xaAirRaRpoUnreachedLoop(i any, nblks any, blks any, coldV any, heads any, vis any, acc any) any {
	if (i >= nblks) {
		return acc
	} else if (!(alTruthy(xaAirRaBsetHas(vis, i)))) {
		ssuccs := xaAirRaRpoOrderSuccs(i, blks, coldV, heads, nblks)
		res := xaAirRaRpoDfsLoop(
			[]any{alCons(i, ssuccs)},
			blks,
			coldV,
			heads,
			nblks,
			xaAirRaBsetAdd(vis, i),
			nil,
		)
		return xaAirRaRpoUnreachedLoop(
			alWrap((i + 1)),
			nblks,
			blks,
			coldV,
			heads,
			alHead(res),
			xaAppendFast(acc, alTail(res)),
		)
	} else {
		return xaAirRaRpoUnreachedLoop(alWrap((i + 1)), nblks, blks, coldV, heads, vis, acc)
	}
}

// Computes the linear block order for interval numbering with entry block 0 first and cold/unreachable blocks last.
func xaAirRaRpoOrder(mfn any) any {
	blks := alVecRef(mfn, 3)
	return xaAirRaRpoOrderCv(mfn, xaAirRaRpoColdVecLoop(blks, 0, alLen(blks), nil))
}

// In-place block set of `nblks` (more than 60) blocks holding block 0.
// local
// !unique: -> !i64-vec
func xaAirRaBsetU0(nblks any) []int64 {
	return i64VecSet(i64VecMake(alWrap((alShr(nblks, 5) + 1)), 0), 0, 1)
}

// xa-air-ra-rpo-heads-loop over in-place block sets (`vis`, `onstk`: unique bsets of more than 60 blocks).
// local
// !unique: vis: !i64-vec, onstk: !i64-vec
func xaAirRaRpoHeadsLoopU(stk any, blks any, nblks any, vis []int64, onstk []int64, heads any) any {
	if (stk == nil) {
		return heads
	} else {
		top := alHead(stk)
		remStk := alTail(stk)
		bid := alHead(top)
		remSuccs := alTail(top)
		if (remSuccs == nil) {
			return xaAirRaRpoHeadsLoopU(
				remStk,
				blks,
				nblks,
				vis,
				i64VecSet(
					onstk,
					alShr(bid, 5),
					xaAirRaBmAndnot(alVecRef(onstk, alShr(bid, 5)), alWrap(alShl(1, (bid & 31)))),
				),
				heads,
			)
		} else {
			s := alHead(remSuccs)
			nstk := alCons(alCons(bid, alTail(remSuccs)), remStk)
			if ((s < 0) || (s >= nblks)) {
				return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, heads)
			} else if (!((alVecRef(onstk, alShr(s, 5)) & alWrap(alShl(1, (s & 31)))) == 0)) {
				d := xaAirRaRpoHdDepth(nstk, s)
				nh := xaAirRaRpoMarkPath(nstk, s, d, heads)
				return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, nh)
			} else if (!((alVecRef(vis, alShr(s, 5)) & alWrap(alShl(1, (s & 31)))) == 0)) {
				return xaAirRaRpoHeadsLoopU(nstk, blks, nblks, vis, onstk, heads)
			} else {
				return xaAirRaRpoHeadsLoopU(
					alCons(alCons(s, alVecRef(alVecRef(blks, s), 5)), nstk),
					blks,
					nblks,
					i64VecSet(vis, alShr(s, 5), (alVecRef(vis, alShr(s, 5)) | alWrap(alShl(1, (s & 31))))),
					i64VecSet(onstk, alShr(s, 5), (alVecRef(onstk, alShr(s, 5)) | alWrap(alShl(1, (s & 31))))),
					heads,
				)
			}
		}
	}
}

// xa-air-ra-rpo-dfs-loop then xa-air-ra-rpo-unreached-loop over an in-place visited set `vis` (more than 60 blocks):
// a finished traversal `rpo` is appended to `acc`, then the next unvisited block from `i` on starts another; returns
// the whole order.
// local
// !unique: vis: !i64-vec
func xaAirRaRpoDfsAllU(stk any, i any, blks any, coldV any, heads any, nblks any, vis []int64, rpo any, acc any) any {
	if (stk == nil) {
		acc1 := func() any { if (rpo == nil) { return acc }; return xaAppendFast(acc, rpo) }()
		if (i >= nblks) {
			return acc1
		} else if ((alVecRef(vis, alShr(i, 5)) & alWrap(alShl(1, (i & 31)))) == 0) {
			return xaAirRaRpoDfsAllU(
				[]any{alCons(i, xaAirRaRpoOrderSuccs(i, blks, coldV, heads, nblks))},
				alWrap((i + 1)),
				blks,
				coldV,
				heads,
				nblks,
				i64VecSet(vis, alShr(i, 5), (alVecRef(vis, alShr(i, 5)) | alWrap(alShl(1, (i & 31))))),
				nil,
				acc1,
			)
		} else {
			return xaAirRaRpoDfsAllU(nil, alWrap((i + 1)), blks, coldV, heads, nblks, vis, nil, acc1)
		}
	} else {
		top := alHead(stk)
		remStk := alTail(stk)
		bid := alHead(top)
		remSuccs := alTail(top)
		if (remSuccs == nil) {
			return xaAirRaRpoDfsAllU(remStk, i, blks, coldV, heads, nblks, vis, alCons(bid, rpo), acc)
		} else {
			s := alHead(remSuccs)
			nstk := alCons(alCons(bid, alTail(remSuccs)), remStk)
			if ((s >= 0) && (s < nblks) && ((alVecRef(vis, alShr(s, 5)) & alWrap(alShl(1, (s & 31)))) == 0)) {
				return xaAirRaRpoDfsAllU(
					alCons(alCons(s, xaAirRaRpoOrderSuccs(s, blks, coldV, heads, nblks)), nstk),
					i,
					blks,
					coldV,
					heads,
					nblks,
					i64VecSet(vis, alShr(s, 5), (alVecRef(vis, alShr(s, 5)) | alWrap(alShl(1, (s & 31))))),
					rpo,
					acc,
				)
			} else {
				return xaAirRaRpoDfsAllU(nstk, i, blks, coldV, heads, nblks, vis, rpo, acc)
			}
		}
	}
}

// xa-air-ra-rpo-order with the per-block cold predicates `cold-v` already computed (in-place visited and on-stack
// sets above 60 blocks).
func xaAirRaRpoOrderCv(mfn any, coldV any) any {
	blks := alVecRef(mfn, 3)
	nblks := alLen(blks)
	if (nblks == 0) {
		return nil
	} else if (nblks > 60) {
		heads := xaAirRaRpoHeadsLoopU(
			[]any{alCons(0, alVecRef(alVecRef(blks, 0), 5))},
			blks,
			nblks,
			xaAirRaBsetU0(nblks),
			xaAirRaBsetU0(nblks),
			map[any]any{},
		)
		s0 := xaAirRaRpoOrderSuccs(0, blks, coldV, heads, nblks)
		return xaAirRaRpoDfsAllU(
			[]any{alCons(0, s0)},
			1,
			blks,
			coldV,
			heads,
			nblks,
			xaAirRaBsetU0(nblks),
			nil,
			nil,
		)
	} else {
		s00 := xaAirRaBsetAdd(xaAirRaBsetNew(nblks), 0)
		heads := xaAirRaRpoHeadsLoop(
			[]any{alCons(0, alVecRef(alVecRef(blks, 0), 5))},
			blks,
			nblks,
			s00,
			s00,
			map[any]any{},
		)
		s0 := xaAirRaRpoOrderSuccs(0, blks, coldV, heads, nblks)
		res0 := xaAirRaRpoDfsLoop([]any{alCons(0, s0)}, blks, coldV, heads, nblks, s00, nil)
		reachRpo := alTail(res0)
		allRpo := xaAirRaRpoUnreachedLoop(1, nblks, blks, coldV, heads, alHead(res0), reachRpo)
		return allRpo
	}
}

// Fills `pv[b]` with the position of block `b` in the order `ord` (from position `k`); ids outside `pv` are skipped.
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLdPosFill(ord any, k int64, pv []int64) []int64 {
	if (ord == nil) {
		return pv
	} else {
		b := alHead(ord)
		return xaAirRaLdPosFill(
			alTail(ord),
			alWrap((k + 1)),
			func() any { if ((b >= 0) && (b < alLen(pv))) { return i64VecSet(pv, b, k) }; return pv }(),
		)
	}
}

// Conses the retreating edges `(h . b)` of block `b` (position `bp`) to its successors `succs` onto `acc`.
func xaAirRaLdEdgesSuccs(succs any, b any, bp any, posv any, n any, acc any) any {
	if (succs == nil) {
		return acc
	} else {
		s := alHead(succs)
		return xaAirRaLdEdgesSuccs(
			alTail(succs),
			b,
			bp,
			posv,
			n,
			func() any { if ((s >= 0) && (s < n) && (alVecRef(posv, s) >= 0) && (alVecRef(posv, s) <= bp)) { return alCons(alCons(s, b), acc) }; return acc }(),
		)
	}
}

// Retreating edges `(header . latch)` of the blocks of `ord`, consed onto `acc`.
func xaAirRaLdEdges(ord any, blks any, posv any, n any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		b := alHead(ord)
		return xaAirRaLdEdges(
			alTail(ord),
			blks,
			posv,
			n,
			xaAirRaLdEdgesSuccs(alVecRef(alVecRef(blks, b), 5), b, alVecRef(posv, b), posv, n, acc),
		)
	}
}

// Conses the predecessor entries `pv[base + k]` for `k` in [k, e) (xa-air-ra-liv-preds-pv) onto `stk`.
func xaAirRaLdPreds(pv any, base any, k any, e any, stk any) any {
	if (k >= e) {
		return stk
	} else {
		return xaAirRaLdPreds(pv, base, alWrap((k + 1)), e, alCons(alVecRef(pv, alWrap((base + k))), stk))
	}
}

// Natural-loop walk of header `h` (position `hp`) over the vector `dm` (`dm[b]`: depth, `dm[n + b]`: the last
// header walk that reached b, plus one): pops `stk`, and a block first reached in this walk, not above h in the
// order, gains one depth level and, unless it is h, pushes its predecessors (table `pv`).
// local
// !unique: dm: !i64-vec, -> !i64-vec
func xaAirRaLdWalk(stk any, h int64, hp int64, posv any, pv any, n int64, dm []int64) []int64 {
	if (stk == nil) {
		return dm
	} else {
		b := alHead(stk)
		if ((alVecRef(dm, alWrap((n + b))) == alWrap((h + 1))) || (alVecRef(posv, b) < hp)) {
			return xaAirRaLdWalk(alTail(stk), h, hp, posv, pv, n, dm)
		} else {
			d := alVecRef(dm, b)
			return xaAirRaLdWalk(
				func() any { if (b == h) { return alTail(stk) }; return xaAirRaLdPreds(pv, alWrap((2 * n)), xaAirRaLpStart(pv, b), alVecRef(pv, b), alTail(stk)) }(),
				h,
				hp,
				posv,
				pv,
				n,
				i64VecSet(i64VecSet(dm, alWrap((n + b)), alWrap((h + 1))), b, alWrap((d + 1))),
			)
		}
	}
}

// The leading latches of header `h` in the header-sorted edges `hl`, consed onto `acc`: `(latches . rest)`.
func xaAirRaLdLatches(hl any, h any, acc any) any {
	if (pairp(hl) && (alHead(alHead(hl)) == h)) {
		return xaAirRaLdLatches(alTail(hl), h, alCons(alTail(alHead(hl)), acc))
	} else {
		return alCons(acc, hl)
	}
}

// One natural-loop walk per header of the header-sorted retreating edges `hl`, started from its latches.
// local
// !unique: dm: !i64-vec, -> !i64-vec
func xaAirRaLdGroups(hl any, posv any, pv any, n int64, dm []int64) []int64 {
	if (hl == nil) {
		return dm
	} else {
		h := alHead(alHead(hl))
		g := xaAirRaLdLatches(hl, h, []any{h})
		return xaAirRaLdGroups(
			alTail(g),
			posv,
			pv,
			n,
			xaAirRaLdWalk(alHead(g), h, alVecRef(posv, h), posv, pv, n, dm),
		)
	}
}

// Natural-loop nesting depth of every block of `blks` laid out in `ord`: an i64-vec whose slot b is block b's depth
// (the slots past the block count are walk scratch), or nil when the order has no retreating edge (no loop).
func xaAirRaLoopDepths(ord any, blks any) any {
	n := alLen(blks)
	posv := xaAirRaLdPosFill(ord, 0, i64VecMake(n, -1))
	hl := xaAirRaLdEdges(ord, blks, posv, n, nil)
	if (hl == nil) {
		return nil
	} else {
		return xaAirRaLdGroups(
			xaAirRaSortCar(hl),
			posv,
			xaAirRaLivPredsPv(blks, n),
			n,
			i64VecMake(alWrap((2 * n)), 0),
		)
	}
}

// Block indices named by the `blk-ref` and `sw-arm` operands of `args` (`bm`: block name -> index), consed onto `acc`.
func xaAirRaXcRefs(args any, bm any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		r := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return xaAirVOpArg2(a)
			} else {
				return nil
			}
		}()
		id := func() any { if (pairp(r) && alEq(xaAirVOpTag(r), alSym("blk-ref"))) { return alGet(bm, xaAirVOpArg1(r)) }; return nil }()
		return xaAirRaXcRefs(
			alTail(args),
			bm,
			func() any { if (id == nil) { return acc }; return alCons(id, acc) }(),
		)
	}
}

// True for the call ops x86-64 MIR turns into cold safepoints in a cold block (xa-be-x64-mir-cold-call).
func xaAirRaXcCallOpP(op any) any {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.clo"))
}

// Scans instructions [i, n) of a block: `(vec refs ncalls region-p)`, the block references of their operands consed
// onto `refs`, the number of calls added to `ncalls`, and whether a catch or arena region opens.
func xaAirRaXcScan(insts any, i any, n any, bm any, refs any, ncalls any, region any) any {
	if (i >= n) {
		return []any{refs, ncalls, region}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		callP := xaAirRaXcCallOpP(op)
		return xaAirRaXcScan(
			insts,
			alWrap((i + 1)),
			n,
			bm,
			xaAirRaXcRefs(xaAirInstArgs(ins), bm, refs),
			func() any { if alTruthy(callP) { return alWrap((ncalls + 1)) }; return ncalls }(),
			alOr(
				region,
				func() any {
					return (alEqual(op, "h.catch.enter") || alEqual(op, "h.arena.enter"))
				},
			),
		)
	}
}

// `(vec succs calls region-p)` of AIR blocks [i, n): successor index lists (a superset of the CFG edges: every block
// reference of the terminator and the instructions), per-block call counts (0 for a block ending in `trap` or
// `unreachable`, whose calls never resume), and whether a region or handler exists.
func xaAirRaXcBlocks(blocks any, i any, n any, bm any, succs any, calls any, region any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(succs)), reverse(calls), region}
	} else {
		blk := alVecRef(blocks, i)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		sc := xaAirRaXcScan(
			insts,
			0,
			xaAirVNinsts(insts),
			bm,
			xaAirRaXcRefs(func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }(), bm, nil),
			0,
			nil,
		)
		top := func() any { if (tm == nil) { return "trap" }; return alStr(xaAirTermOp(tm)) }()
		trapP := (alEqual(top, "trap") || alEqual(top, "unreachable"))
		ba := xaAirBlkAttrs(blk)
		return xaAirRaXcBlocks(
			blocks,
			alWrap((i + 1)),
			n,
			bm,
			alCons(alVecRef(sc, 0), succs),
			alCons(func() any { if alTruthy(trapP) { return 0 }; return alVecRef(sc, 1) }(), calls),
			alOr(
				region,
				func() any {
					return alOr(
						alVecRef(sc, 2),
						func() any {
							return alAnd(pairp(ba), func() any { return xaAirVHasAttrP(ba, "handler") })
						},
					)
				},
			),
		)
	}
}

// Adds block `b` to the predecessor list of each successor in `ss` (`preds`: index -> list, one entry per edge).
func xaAirRaXcAddPreds(ss any, b any, preds any) any {
	if (ss == nil) {
		return preds
	} else {
		return xaAirRaXcAddPreds(alTail(ss), b, alPut(preds, alHead(ss), alCons(b, alGet(preds, alHead(ss)))))
	}
}

// `(preds . degs)` of the successor vector `sv` from index i: predecessor lists and out-degrees by block index.
func xaAirRaXcPreds(sv any, i any, n any, preds any, degs any) any {
	if (i >= n) {
		return alCons(preds, degs)
	} else {
		return xaAirRaXcPreds(
			sv,
			alWrap((i + 1)),
			n,
			xaAirRaXcAddPreds(alVecRef(sv, i), i, preds),
			alPut(degs, i, xaListLen(alVecRef(sv, i))),
		)
	}
}

// Lowers the out-degree of every predecessor in `ps` and queues the ones left with none: `(degs . q)`.
func xaAirRaXcDec(ps any, degs any, q any) any {
	if (ps == nil) {
		return alCons(degs, q)
	} else {
		k := alWrap((alGet(degs, alHead(ps)) - 1))
		return xaAirRaXcDec(
			alTail(ps),
			alPut(degs, alHead(ps), k),
			func() any { if (k == 0) { return alCons(alHead(ps), q) }; return q }(),
		)
	}
}

// Peels from the successor-free blocks queued in `q` every block whose successors all peel: the result `b -> t` holds
// exactly the blocks that reach no cycle (and so belong to no loop).
func xaAirRaXcPeel(q any, preds any, degs any, done any) any {
	if (q == nil) {
		return done
	} else if alHas(done, alHead(q)) {
		return xaAirRaXcPeel(alTail(q), preds, degs, done)
	} else {
		r := xaAirRaXcDec(alGet(preds, alHead(q)), degs, alTail(q))
		return xaAirRaXcPeel(alTail(r), preds, alHead(r), alPut(done, alHead(q), true))
	}
}

// Block indices in [i, n) whose out-degree in `degs` is 0 (`want-p`) or with no `done` entry (otherwise).
func xaAirRaXcPick(degs any, done any, wantP any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else if alTruthy(func() any { if alTruthy(wantP) { return (alGet(degs, i) == 0) }; return (!(alHas(done, i))) }()) {
		return xaAirRaXcPick(degs, done, wantP, alWrap((i + 1)), n, alCons(i, acc))
	} else {
		return xaAirRaXcPick(degs, done, wantP, alWrap((i + 1)), n, acc)
	}
}

// Blocks reached from the worklist `wl` along the successor vector `sv`, added to `seen` (`b -> t`).
func xaAirRaXcReach(wl any, sv any, seen any) any {
	if (wl == nil) {
		return seen
	} else if alHas(seen, alHead(wl)) {
		return xaAirRaXcReach(alTail(wl), sv, seen)
	} else {
		return xaAirRaXcReach(
			xaRevPrepend(alVecRef(sv, alHead(wl)), alTail(wl)),
			sv,
			alPut(seen, alHead(wl), true),
		)
	}
}

// In-degree map `b -> k` of blocks [i, n) from the predecessor lists `preds`.
func xaAirRaXcIndeg(preds any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirRaXcIndeg(preds, alWrap((i + 1)), n, alPut(m, i, xaListLen(alGet(preds, i))))
	}
}

// Forward peel from the predecessor-free blocks queued in `q`: every block whose predecessors all peel. The result
// `b -> t` holds exactly the blocks that no cycle reaches (the region ahead of every loop).
func xaAirRaXcFpeel(q any, sv any, indeg any, acc any) any {
	if (q == nil) {
		return acc
	} else if alHas(acc, alHead(q)) {
		return xaAirRaXcFpeel(alTail(q), sv, indeg, acc)
	} else {
		r := xaAirRaXcDec(alVecRef(sv, alHead(q)), indeg, alTail(q))
		return xaAirRaXcFpeel(alTail(r), sv, alHead(r), alPut(acc, alHead(q), true))
	}
}

// The worklist `ks` followed by the successors (in `sv`) of each of its blocks.
func xaAirRaXcWithSuccs(ks any, sv any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirRaXcWithSuccs(
			alTail(ks),
			sv,
			alCons(alHead(ks), xaRevPrepend(alVecRef(sv, alHead(ks)), acc)),
		)
	}
}

// Exit-region (`done`) blocks reached from the worklist `wl` along `sv` without leaving the exit region, added to `seen`.
func xaAirRaXcReachIn(wl any, sv any, done any, seen any) any {
	if (wl == nil) {
		return seen
	} else if (alHas(seen, alHead(wl)) || (!(alHas(done, alHead(wl))))) {
		return xaAirRaXcReachIn(alTail(wl), sv, done, seen)
	} else {
		return xaAirRaXcReachIn(
			xaRevPrepend(alVecRef(sv, alHead(wl)), alTail(wl)),
			sv,
			done,
			alPut(seen, alHead(wl), true),
		)
	}
}

// Exit-region blocks some path from the entry reaches without passing a loop: those reached, inside the exit region,
// from the blocks no cycle reaches (`preds`: predecessor lists, `sv`: successor vector).
func xaAirRaXcBypass(sv any, preds any, n any, done any) any {
	ahead := xaAirRaXcFpeel(
		xaAirRaXcPick(xaAirRaXcIndeg(preds, 0, n, map[any]any{}), nil, true, 0, n, nil),
		sv,
		xaAirRaXcIndeg(preds, 0, n, map[any]any{}),
		map[any]any{},
	)
	return xaAirRaXcReachIn(xaAirRaXcWithSuccs(mapKeys(ahead), sv, nil), sv, done, map[any]any{})
}

// `(marks . ncalls)`: marks (`acc`: index -> t) each non-entry, not yet cold block of [i, n) with calls (`calls`, the
// per-block counts from index i) that reaches no cycle (`done`) and is reached only through one (`seen` holds it,
// `byp` does not), and their calls.
func xaAirRaXcCands(blocks any, i any, n any, calls any, done any, seen any, byp any, acc any, k any) any {
	if (i >= n) {
		return alCons(acc, k)
	} else {
		ba := xaAirBlkAttrs(alVecRef(blocks, i))
		ok := ((i > 0) &&
			(alHead(calls) > 0) &&
			alHas(done, i) &&
			alHas(seen, i) &&
			(!(alHas(byp, i))) &&
			(!(pairp(ba) && alTruthy(xaAirVHasAttrP(ba, "cold")))))
		return xaAirRaXcCands(
			blocks,
			alWrap((i + 1)),
			n,
			alTail(calls),
			done,
			seen,
			byp,
			func() any { if alTruthy(ok) { return alPut(acc, i, true) }; return acc }(),
			func() any { if alTruthy(ok) { return alWrap((k + alHead(calls))) }; return k }(),
		)
	}
}

// Adds the names of the (name type) entries `ps` (block parameters or instruction destinations) to the set `d`.
func xaAirRaXcNameSet(ps any, d any) any {
	if (ps == nil) {
		return d
	} else {
		return xaAirRaXcNameSet(alTail(ps), alPut(d, xaAirVParamName(alHead(ps)), true))
	}
}

// The set `d` plus every name defined in the `done` blocks of [i, n): the values the exit region computes itself.
func xaAirRaXcRegionDefs(blocks any, i any, n any, done any, d any) any {
	if (i >= n) {
		return d
	} else if (!(alHas(done, i))) {
		return xaAirRaXcRegionDefs(blocks, alWrap((i + 1)), n, done, d)
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, i))
		return xaAirRaXcRegionDefs(
			blocks,
			alWrap((i + 1)),
			n,
			done,
			xaAirRaXcInstDefs(
				insts,
				0,
				xaAirVNinsts(insts),
				xaAirRaXcNameSet(xaAirBlkParams(alVecRef(blocks, i)), d),
			),
		)
	}
}

// The set `d` plus the destination names of instructions [i, n).
func xaAirRaXcInstDefs(insts any, i any, n any, d any) any {
	if (i >= n) {
		return d
	} else {
		return xaAirRaXcInstDefs(
			insts,
			alWrap((i + 1)),
			n,
			xaAirRaXcNameSet(xaAirInstDsts(xaAirVInstAt(insts, i)), d),
		)
	}
}

// True when a name of `vs` is a raw (neither `val` nor SIMD) value from outside the exit region; `dv` is `(defs .
// valtbl)`, the names the region defines and the function's value table.
func xaAirRaXcAnyOutP(vs any, dv any) any {
	if (vs == nil) {
		return nil
	} else if ((!(alHas(alHead(dv), alHead(vs)))) &&
		alTruthy(func() any {
			ty := xaAirVValType(alHead(vs), alTail(dv))
			r := xaAirRaNormRep(func() any { if (ty == nil) { return "val" }; return ty }())
			return (!(alEqual(r, "val") || alEqual(r, "simd")))
		}())) {
		return true
	} else {
		return xaAirRaXcAnyOutP(alTail(vs), dv)
	}
}

// Index just past the first call among instructions [i, n), or n without one.
func xaAirRaXcAfterCall(insts any, i any, n any) any {
	if (i >= n) {
		return n
	} else if alTruthy(xaAirRaXcCallOpP(alStr(xaAirInstOp(xaAirVInstAt(insts, i))))) {
		return alWrap((i + 1))
	} else {
		return xaAirRaXcAfterCall(insts, alWrap((i + 1)), n)
	}
}

// True when block `blk` reads a raw value from outside the exit region (`dv`, xa-air-ra-xc-any-out-p) from
// instruction `i` on, or in its terminator.
func xaAirRaXcBlkOutP(blk any, i any, dv any) any {
	insts := xaAirBlkInsts(blk)
	tm := xaAirBlkTerm(blk)
	return alOr(
		xaAirRaXcInstsOutP(insts, i, xaAirVNinsts(insts), dv),
		func() any {
			return alAnd((!(tm == nil)), func() any { return xaAirRaXcAnyOutP(xaAirVTermVars(tm), dv) })
		},
	)
}

// True when an instruction of [i, n) reads a raw value from outside the exit region (`dv`).
func xaAirRaXcInstsOutP(insts any, i any, n any, dv any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirRaXcAnyOutP(xaAirVInstVars(xaAirVInstAt(insts, i)), dv)) {
		return true
	} else {
		return xaAirRaXcInstsOutP(insts, alWrap((i + 1)), n, dv)
	}
}

// True when an exit-region (`done`) block of the worklist `wl`, or one it reaches, reads a raw value from outside the
// exit region (`dv`).
func xaAirRaXcReachOutP(wl any, blocks any, sv any, done any, dv any, seen any) any {
	if (wl == nil) {
		return nil
	} else if (alHas(seen, alHead(wl)) || (!(alHas(done, alHead(wl))))) {
		return xaAirRaXcReachOutP(alTail(wl), blocks, sv, done, dv, seen)
	} else if alTruthy(xaAirRaXcBlkOutP(alVecRef(blocks, alHead(wl)), 0, dv)) {
		return true
	} else {
		return xaAirRaXcReachOutP(
			xaRevPrepend(alVecRef(sv, alHead(wl)), alTail(wl)),
			blocks,
			sv,
			done,
			dv,
			alPut(seen, alHead(wl), true),
		)
	}
}

// `(marks . ncalls)` restricted to the candidates `ks` (calls per block in the vector `cv`) after whose first call a
// raw value from outside the exit region (`dv`) is read, in the block or in exit blocks it reaches.
func xaAirRaXcGainers(ks any, blocks any, sv any, done any, dv any, cv any, acc any, k any) any {
	if (ks == nil) {
		return alCons(acc, k)
	} else {
		b := alHead(ks)
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		g := alOr(
			xaAirRaXcBlkOutP(alVecRef(blocks, b), xaAirRaXcAfterCall(insts, 0, xaAirVNinsts(insts)), dv),
			func() any {
				return xaAirRaXcReachOutP(alVecRef(sv, b), blocks, sv, done, dv, map[any]any{})
			},
		)
		return xaAirRaXcGainers(
			alTail(ks),
			blocks,
			sv,
			done,
			dv,
			cv,
			func() any { if alTruthy(g) { return alPut(acc, b, true) }; return acc }(),
			func() any { if alTruthy(g) { return alWrap((k + alVecRef(cv, b))) }; return k }(),
		)
	}
}

// Blocks [i, n) as a vector, with "cold" added to the attributes of the blocks marked in `mk`.
func xaAirRaXcMark(blocks any, i any, n any, mk any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, i)
		return xaAirRaXcMark(
			blocks,
			alWrap((i + 1)),
			n,
			mk,
			alCons(func() any {
				if alHas(mk, i) {
					return xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirBlkInsts(blk),
						xaAirBlkTerm(blk),
						alCons("cold", xaAirBlkAttrs(blk)),
					)
				} else {
					return blk
				}
			}(), acc),
		)
	}
}

// True for the targets whose cold-block calls become cold safepoints: x86-64 when `r12` is pinned (the no-heap-regs twin
// descriptors unpin it) and AArch64, whose no-heap-regs exclusion is per call (xa-be-a64-mir-cold-call).
func xaAirRaTgtColdCallsP(target any) any {
	nm := xaAirRaTgtName(target)
	return alOr(
		alAnd(alEqual(nm, "x86-64"), func() any { return xaAirRaTgtIsPinnedP(target, "r12") }),
		func() any {
			return alEqual(nm, "aarch64")
		},
	)
}

// `air-fn` with its loop-exit call blocks that gain marked `cold` (section 3c) on targets with cold-safepoint calls
// (xa-air-ra-tgt-cold-calls-p), or `air-fn` itself when there are none, they hold more than 2 calls, or it has a
// handler, catch or arena region.
func xaAirRaXcMarkExitCalls(airFn any, target any) any {
	blocks := xaAirFnBlocks(airFn)
	n := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((n < 2) || (!alTruthy(xaAirRaTgtColdCallsP(target)))) {
		return airFn
	} else {
		bi0 := xaAirFnBlkidx(airFn)
		bmap := func() any { if (mapp(bi0) && (alLen(bi0) == n)) { return bi0 }; return xaAirRaBridgeBlkMapLoop(blocks, 0, n, map[any]any{}) }()
		if (!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, n, bmap)))) {
			return airFn
		} else {
			bi := xaAirRaXcBlocks(blocks, 0, n, bmap, nil, nil, nil)
			pd := func() any { if alTruthy(alVecRef(bi, 2)) { return nil }; return xaAirRaXcPreds(alVecRef(bi, 0), 0, n, map[any]any{}, map[any]any{}) }()
			done := func() any {
				if (pd == nil) {
					return nil
				} else {
					return xaAirRaXcPeel(
						xaAirRaXcPick(alTail(pd), nil, true, 0, n, nil),
						alHead(pd),
						alTail(pd),
						map[any]any{},
					)
				}
			}()
			cands := func() any {
				if ((done == nil) || (alLen(done) == n)) {
					return alCons(map[any]any{}, 0)
				} else {
					return xaAirRaXcCands(
						blocks,
						0,
						n,
						alVecRef(bi, 1),
						done,
						xaAirRaXcReach(xaAirRaXcPick(nil, done, nil, 0, n, nil), alVecRef(bi, 0), map[any]any{}),
						xaAirRaXcBypass(alVecRef(bi, 0), alHead(pd), n, done),
						map[any]any{},
						0,
					)
				}
			}()
			mk := func() any {
				if (alLen(alHead(cands)) == 0) {
					return cands
				} else {
					return xaAirRaXcGainers(
						mapKeys(alHead(cands)),
						blocks,
						alVecRef(bi, 0),
						done,
						alCons(xaAirRaXcRegionDefs(blocks, 0, n, done, map[any]any{}), xaAirFnValtbl(airFn)),
						xaAirListToVec(alVecRef(bi, 1)),
						map[any]any{},
						0,
					)
				}
			}()
			if ((alLen(alHead(mk)) == 0) || (alTail(mk) > 2)) {
				return airFn
			} else {
				return xaAirMkFn(
					xaAirFnName(airFn),
					xaAirFnParams(airFn),
					xaAirFnRets(airFn),
					xaAirFnEffects(airFn),
					xaAirFnCaps(airFn),
					xaAirRaXcMark(blocks, 0, n, alHead(mk), nil),
					xaAirFnValtbl(airFn),
					xaAirFnValord(airFn),
					xaAirFnBlkidx(airFn),
					xaAirFnAttrs(airFn),
				)
			}
		}
	}
}

// Copy-coalescing register hint (index) for `iv`: among the registers of its edge-copy partners (the sources copied
// into this block parameter, then the parameters it is copied into) that `iv` fits in, the one held by the most
// partners (each partner sharing it turns one edge copy into a self-move; a source live only up to its block's end-1
// never meets the parameter's ranges); -1 when none qualifies.
func xaAirRaLxPartner(iv any, cmask any, active any, rs any, s any, cm any, locMap any, idxM any) any {
	ein := xaAirRaIvEin(iv)
	eout := xaAirRaIvEout(iv)
	if ((ein == nil) && (eout == nil)) {
		return -1
	} else {
		locs := func() any {
			if (eout == nil) {
				return xaAirRaLxPartnerIdxs(ein, locMap, idxM, nil)
			} else {
				return xaAirRaLxPartnerIdxs(
					eout,
					locMap,
					idxM,
					func() any { if (ein == nil) { return nil }; return xaAirRaLxPartnerIdxs(ein, locMap, idxM, nil) }(),
				)
			}
		}()
		if (locs == nil) {
			return -1
		} else {
			eligible := xaAirRaBmAndnot(cmask, cm)
			if (eligible == 0) {
				return -1
			} else if (alTail(locs) == nil) {
				i := alHead(locs)
				if ((!((eligible & alWrap(alShl(1, i))) == 0)) &&
					alTruthy(xaAirRaLxFitsP(alVecRef(active, i), rs, s))) {
					return i
				} else {
					return -1
				}
			} else {
				counts := func() any {
					if (nth(8, locs) == nil) {
						return locs
					} else {
						var a []int64 = i64VecMake(alLen(active), 0) // !unique
						return xaAirRaLxPartnerHist(locs, a)
					}
				}()
				return xaAirRaLxPartnerBest(reverse(locs), counts, eligible, active, rs, s, -1, 0)
			}
		}
	}
}

// Prepends the register indices of the partners `ps` held in registers to `acc`.
func xaAirRaLxPartnerIdxs(ps any, locMap any, idxM any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		l := alGet(locMap, alHead(ps))
		i := func() any { if stringp(l) { return alGet(idxM, l) }; return nil }()
		return xaAirRaLxPartnerIdxs(
			alTail(ps),
			locMap,
			idxM,
			func() any { if (i == nil) { return acc }; return alCons(i, acc) }(),
		)
	}
}

// Number of occurrences of register index `x` in a short partner list.
func xaAirRaLxCountEq(x any, xs any, k any) any {
	if (xs == nil) {
		return k
	} else if (x == alHead(xs)) {
		return xaAirRaLxCountEq(x, alTail(xs), alWrap((k + 1)))
	} else {
		return xaAirRaLxCountEq(x, alTail(xs), k)
	}
}

// Count a large fan-in once in a dense register-indexed histogram. The vector is unique while building it.
// local
// !unique: counts: !i64-vec, -> !i64-vec
func xaAirRaLxPartnerHist(ps any, counts []int64) []int64 {
	if (ps == nil) {
		return counts
	} else {
		i := alHead(ps)
		n := alVecRef(counts, i)
		return xaAirRaLxPartnerHist(alTail(ps), i64VecSet(counts, i, alWrap((n + 1))))
	}
}

// Visit only the first occurrence of each eligible register. A strict count comparison preserves
// the original edge order as the tie breaker, including when some candidate registers do not fit.
func xaAirRaLxPartnerBest(ps any, all any, eligible any, active any, rs any, s any, best any, bestK any) any {
	if ((ps == nil) || (eligible == 0)) {
		return best
	} else {
		i := alHead(ps)
		bit := alWrap(alShl(1, i))
		if ((eligible & bit) == 0) {
			return xaAirRaLxPartnerBest(alTail(ps), all, eligible, active, rs, s, best, bestK)
		} else {
			k := func() any { if pairp(all) { return xaAirRaLxCountEq(i, all, 0) }; return alVecRef(all, i) }()
			restMask := alWrap((eligible - bit))
			if ((k > bestK) && alTruthy(xaAirRaLxFitsP(alVecRef(active, i), rs, s))) {
				return xaAirRaLxPartnerBest(alTail(ps), all, restMask, active, rs, s, i, k)
			} else {
				return xaAirRaLxPartnerBest(alTail(ps), all, restMask, active, rs, s, best, bestK)
			}
		}
	}
}

// Key of the edge copy `dst <- src` in the edge-copy weight map (both vreg IDs below 2^24).
func xaAirRaEcwKey(d any, s any) any {
	return (alWrap(alShl(d, 24)) | s)
}

// Adds weight `w` to every `(dst . src)` pair of `pairs` in the edge-copy weight map `m`.
func xaAirRaEcwPairs(pairs any, w any, m any) any {
	if (pairs == nil) {
		return m
	} else {
		k := xaAirRaEcwKey(alHead(alHead(pairs)), alTail(alHead(pairs)))
		c := alGet(m, k)
		return xaAirRaEcwPairs(
			alTail(pairs),
			w,
			alPut(m, k, func() any { if (c == nil) { return w }; return alWrap((c + w)) }()),
		)
	}
}

// Adds the edge copies `ecs` (`(succ pairs)` entries of one block) at weight `w`.
func xaAirRaEcwEcs(ecs any, w any, m any) any {
	if (ecs == nil) {
		return m
	} else {
		return xaAirRaEcwEcs(alTail(ecs), w, xaAirRaEcwPairs(nth(1, alHead(ecs)), w, m))
	}
}

// Edge-copy weight map over the blocks of `ord` (loop depths `dv`): each copy weighs its source block's spill weight.
func xaAirRaEcwBlks(ord any, blks any, dv any, m any) any {
	if (ord == nil) {
		return m
	} else {
		blk := alVecRef(blks, alHead(ord))
		return xaAirRaEcwBlks(
			alTail(ord),
			blks,
			dv,
			func() any { if (alVecRef(blk, 6) == nil) { return m }; return xaAirRaEcwEcs(alVecRef(blk, 6), xaAirRaWBlkBw(blk, alHead(ord), dv), m) }(),
		)
	}
}

// Extends linear-scan context `cx` with slot 14 (edge-copy weights), slot 15 (partner-before-tie flag on non-x86-64),
// slots 16 and 17 (tie-children and edge-copy maps), and slot 18 (hot-end position excluding cold tail blocks for
// active-range spill density).
func xaAirRaLxLoopCx(cx any, target any, ord any, blks any, blkSpans any, nv any, ivs any) any {
	if ((nv >= 16777216) || (!(alTruthy(xaAirRaHasAnyEcsP(ord, blks))))) {
		return cx
	} else {
		ch := xaAirRaChainMaps(ivs, map[any]any{}, map[any]any{})
		return []any{
			alVecRef(cx, 0),
			alVecRef(cx, 1),
			alVecRef(cx, 2),
			alVecRef(cx, 3),
			alVecRef(cx, 4),
			alVecRef(cx, 5),
			alVecRef(cx, 6),
			alVecRef(cx, 7),
			alVecRef(cx, 8),
			alVecRef(cx, 9),
			alVecRef(cx, 10),
			alVecRef(cx, 11),
			alVecRef(cx, 12),
			alVecRef(cx, 13),
			xaAirRaEcwBlks(ord, blks, xaAirRaLoopDepths(ord, blks), map[any]any{}),
			(!(alEqual(xaAirRaTgtName(target), "x86-64"))),
			alHead(ch),
			alTail(ch),
			xaAirRaHotEnd(ord, blks, blkSpans, -1),
		}
	}
}

// `(children . eouts)` of the intervals `ivs`: vreg -> the vregs whose primary or commutative tie hint names it, and
// vreg -> the block parameters it is edge-copied into (only for vregs with some).
func xaAirRaChainMaps(ivs any, ch any, eo any) any {
	if (ivs == nil) {
		return alCons(ch, eo)
	} else {
		iv := alHead(ivs)
		vid := alVecRef(iv, 0)
		t0 := alVecRef(iv, 7)
		t2 := xaAirRaIvTied2(iv)
		ch1 := func() any { if numberp(t0) { return alPut(ch, t0, alCons(vid, alGet(ch, t0))) }; return ch }()
		ch2 := func() any { if (numberp(t2) && (!(alEqual(t2, t0)))) { return alPut(ch1, t2, alCons(vid, alGet(ch1, t2))) }; return ch1 }()
		out := xaAirRaIvEout(iv)
		return xaAirRaChainMaps(
			alTail(ivs),
			ch2,
			func() any { if (out == nil) { return eo }; return alPut(eo, vid, out) }(),
		)
	}
}

// Lookahead coalescing hint for `iv`: the register of the heaviest already-allocated block parameter reachable from `iv`
// via tie hints and multi-hop edge-copy chains (breadth first, up to 12 visits) that `iv` fits in and is eligible; -1 if none.
func xaAirRaLxChainPartner(iv any, cmask any, active any, rs any, s any, cm any, locMap any, idxM any, cx any) any {
	if (alLen(cx) < 18) {
		return -1
	} else {
		eligible := xaAirRaBmAndnot(cmask, cm)
		if (eligible == 0) {
			return -1
		} else {
			return xaAirRaLxChainPartnerCore(iv, alVecRef(iv, 0), eligible, active, rs, s, locMap, idxM, cx)
		}
	}
}

// Breadth-first walk of xa-air-ra-lx-chain-partner over queue `q` (then `nq`), skipping visited vregs in `seen`.
func xaAirRaChainWalk(q any, nq any, seen any, k any, ch any, eo any, ecw any, eligible any, active any, rs any, s any, locMap any, idxM any) any {
	if (k <= 0) {
		return -1
	} else if (q == nil) {
		if (nq == nil) {
			return -1
		} else {
			return xaAirRaChainWalk(reverse(nq), nil, seen, k, ch, eo, ecw, eligible, active, rs, s, locMap, idxM)
		}
	} else if alTruthy(xaAirRaMemqInt(alHead(q), seen)) {
		return xaAirRaChainWalk(alTail(q), nq, seen, k, ch, eo, ecw, eligible, active, rs, s, locMap, idxM)
	} else {
		v := alHead(q)
		outs := alGet(eo, v)
		r := xaAirRaChainFit(outs, v, ecw, eligible, active, rs, s, locMap, idxM, -1, 0)
		if (r >= 0) {
			return r
		} else {
			return xaAirRaChainWalk(
				alTail(q),
				xaRevPrepend(alGet(ch, v), xaRevPrepend(outs, nq)),
				alCons(v, seen),
				alWrap((k - 1)),
				ch,
				eo,
				ecw,
				eligible,
				active,
				rs,
				s,
				locMap,
				idxM,
			)
		}
	}
}

// Heaviest eligible register held by an allocated parameter in `ps` (copied from `src`) that ranges `rs` fit in, or -1.
func xaAirRaChainFit(ps any, src any, ecw any, eligible any, active any, rs any, s any, locMap any, idxM any, best any, bestW any) any {
	if (ps == nil) {
		return best
	} else {
		q := alHead(ps)
		l := alGet(locMap, q)
		i := func() any { if stringp(l) { return alGet(idxM, l) }; return nil }()
		w0 := func() any { if (ecw == nil) { return 1 }; return alGet(ecw, xaAirRaEcwKey(q, src)) }()
		w := func() any { if (w0 == nil) { return 1 }; return w0 }()
		if ((!(i == nil)) &&
			(w > bestW) &&
			(!((eligible & alWrap(alShl(1, i))) == 0)) &&
			alTruthy(xaAirRaLxFitsP(alVecRef(active, i), rs, s))) {
			return xaAirRaChainFit(alTail(ps), src, ecw, eligible, active, rs, s, locMap, idxM, i, w)
		} else {
			return xaAirRaChainFit(alTail(ps), src, ecw, eligible, active, rs, s, locMap, idxM, best, bestW)
		}
	}
}

// True when the context ranks edge-copy partners above soft copy hints (xa-air-ra-lx-loop-cx slot 15).
func xaAirRaLxPartnerFirstP(cx any) any {
	return alAnd((alLen(cx) > 15), func() any { return alVecRef(cx, 15) })
}

// Edge-copy partner register (xa-air-ra-lx-partner-w) taken ahead of the tie hints, or -1: on AArch64 any partner
// (xa-air-ra-lx-partner-first-p), elsewhere only a callee-saved one for an interval live across a call or cold
// safepoint, which a caller-saved tie register would make the save plan store and reload around every such call.
func xaAirRaLxPartnerPre(iv any, cmask any, active any, rs any, s any, cm any, locMap any, idxM any, cx any) any {
	if alTruthy(xaAirRaLxPartnerFirstP(cx)) {
		return xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
	} else if ((alLen(cx) < 15) || (!alTruthy(xaAirRaIvCrossesAnyP(iv)))) {
		return -1
	} else {
		p := xaAirRaLxPartnerW(iv, cmask, active, rs, s, cm, locMap, idxM, cx)
		if ((p >= 0) && ((alVecRef(cx, 10) & alWrap(alShl(1, p))) == 0)) {
			return p
		} else {
			return -1
		}
	}
}

// Adds weight `w` to register index `i` in the first-seen ordered `(idx . weight)` list `acc` (`out`: the entries
// already passed, reversed), appending a new entry for an unseen index.
func xaAirRaPwBump(acc any, i any, w any, out any) any {
	if (acc == nil) {
		return xaRevPrepend(out, []any{alCons(i, w)})
	} else if (alHead(alHead(acc)) == i) {
		return xaRevPrepend(out, alCons(alCons(i, alWrap((alTail(alHead(acc)) + w))), alTail(acc)))
	} else {
		return xaAirRaPwBump(alTail(acc), i, w, alCons(alHead(acc), out))
	}
}

// Accumulates the eligible registers of the partners `ps` of `vid` with their edge weights (`in-p`: `ps` are the
// sources copied into `vid`, else the parameters `vid` is copied into); a copy missing from `ecw` weighs 1.
func xaAirRaPwAdd(ps any, vid any, inP any, locMap any, idxM any, ecw any, eligible any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		q := alHead(ps)
		l := alGet(locMap, q)
		i := func() any { if stringp(l) { return alGet(idxM, l) }; return nil }()
		return xaAirRaPwAdd(
			alTail(ps),
			vid,
			inP,
			locMap,
			idxM,
			ecw,
			eligible,
			func() any {
				if ((i == nil) || ((eligible & alWrap(alShl(1, i))) == 0)) {
					return acc
				} else {
					w := alGet(ecw, func() any { if alTruthy(inP) { return xaAirRaEcwKey(vid, q) }; return xaAirRaEcwKey(q, vid) }())
					return xaAirRaPwBump(acc, i, func() any { if (w == nil) { return 1 }; return w }(), nil)
				}
			}(),
		)
	}
}

// Heaviest register of the first-seen ordered `(idx . weight)` list `ws` that `rs` fits in (the earliest on ties),
// or -1.
func xaAirRaPwBest(ws any, active any, rs any, s any, best any, bestW any) any {
	if (ws == nil) {
		return best
	} else if ((alTail(alHead(ws)) > bestW) &&
		alTruthy(xaAirRaLxFitsP(alVecRef(active, alHead(alHead(ws))), rs, s))) {
		return xaAirRaPwBest(alTail(ws), active, rs, s, alHead(alHead(ws)), alTail(alHead(ws)))
	} else {
		return xaAirRaPwBest(alTail(ws), active, rs, s, best, bestW)
	}
}

// Edge-weighted copy-coalescing hint (register index) for `iv`: among the eligible registers of its allocated edge-copy
// partners that it fits in, the one whose partners' copies carry the largest total edge weight (ties keep the
// xa-air-ra-lx-partner order); xa-air-ra-lx-partner itself without a weight map; -1 when none qualifies.
func xaAirRaLxPartnerW(iv any, cmask any, active any, rs any, s any, cm any, locMap any, idxM any, cx any) any {
	ecw := func() any { if (alLen(cx) > 14) { return alVecRef(cx, 14) }; return nil }()
	ein := xaAirRaIvEin(iv)
	eout := xaAirRaIvEout(iv)
	if ((ein == nil) && (eout == nil)) {
		return -1
	} else if (ecw == nil) {
		return xaAirRaLxPartner(iv, cmask, active, rs, s, cm, locMap, idxM)
	} else {
		eligible := xaAirRaBmAndnot(cmask, cm)
		vid := alVecRef(iv, 0)
		if (eligible == 0) {
			return -1
		} else {
			ws := xaAirRaPwAdd(
				eout,
				vid,
				nil,
				locMap,
				idxM,
				ecw,
				eligible,
				xaAirRaPwAdd(ein, vid, true, locMap, idxM, ecw, eligible, nil),
			)
			return xaAirRaPwBest(ws, active, rs, s, -1, 0)
		}
	}
}

// Free candidate (xa-air-ra-lx-pick-free) that avoids a fresh callee-saved register: when the first free candidate
// is callee-saved (outside the caller mask, context slot 10) and not yet used (state slot 4), a free callee-saved
// register already used by another interval (its prologue save is paid anyway) is taken instead. Interval candidates
// are tried in their pool order, so caller-saved registers still come first and call-free leaf functions gain no
// saves; -1 when no candidate is free.
// Free candidate register index for `iv`, taking `used` mask directly (zero `st` boxing).
func xaAirRaLxPickFreeCsU(cands any, active any, rs any, s any, cm any, cx any, used int64, vid any) any {
	r := xaAirRaLxPickFree(cands, active, rs, s, cm, alVecRef(cx, 11), vid)
	bit := func() any { if (r < 0) { return 0 }; return alWrap(alShl(1, r)) }()
	if ((bit == 0) || (!((alVecRef(cx, 10) & bit) == 0)) || (!((used & bit) == 0))) {
		return r
	} else {
		r2 := xaAirRaLxFreePass(
			cands,
			active,
			rs,
			s,
			(cm | alWrap((-1 - xaAirRaBmAndnot(used, alVecRef(cx, 10))))),
			nil,
			vid,
		)
		if (r2 >= 0) {
			return r2
		} else {
			return r
		}
	}
}

func xaAirRaLxPickFreeCs(cands any, active any, rs any, s any, cm any, cx any, st any, vid any) any {
	return xaAirRaLxPickFreeCsU(cands, active, rs, s, cm, cx, alVecRef(st, 4), vid)
}

// True when the AIR-L instruction `op dsts args` is an `f64` constant (`(l.bitcast (type f64) (i bits))`) that one
// register instruction rebuilds on `tname`, cheaper than a stack reload: `+0.0` (all bits clear, never `-0.0`) on both
// targets (x86-64 `pxor`, AArch64 `movi`) and on AArch64 every `fmov` 8-bit immediate (0.5, 1.0, -1.25, ...).
func xaAirRaRematF64P(op any, dsts any, args any, tname any) any {
	return alAnd(
		alEqual(op, "l.bitcast"),
		func() any {
			return alAnd(
				pairp(dsts),
				func() any {
					return alAnd(
						(alTail(dsts) == nil),
						func() any {
							return alAnd(
								alEqual(alStr(nth(1, alHead(dsts))), "f64"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												pairp(alTail(args)),
												func() any {
													return alAnd(
														(alTail(alTail(args)) == nil),
														func() any {
															return alAnd(
																pairp(alHead(args)),
																func() any {
																	return alAnd(
																		alEq(alHead(alHead(args)), alSym("imm-type")),
																		func() any {
																			return alAnd(
																				pairp(alTail(alHead(args))),
																				func() any {
																					return alAnd(
																						alEqual(alStr(nth(1, alHead(args))), "f64"),
																						func() any {
																							return func() any {
																								b := nth(1, args)
																								return alAnd(
																									pairp(b),
																									func() any {
																										return alAnd(
																											alEq(alHead(b), alSym("imm-i")),
																											func() any {
																												return alAnd(
																													pairp(alTail(b)),
																													func() any {
																														return func() any {
																															bits := nth(1, b)
																															return (alEqual(bits, 0) ||
																																(alEqual(tname, "aarch64") &&
																																	numberp(bits) &&
																																	(!f64p(bits)) &&
																																	(bits >= 0) &&
																																	(bits < (4294967296 * 4294967296)) &&
																																	(xaBeA64FmovImm8(bits) >= 0)))
																														}()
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

// The pre-allocation split set `split` (name -> t) without its `f64` constants (`defs`: name -> defining instruction)
// unless `target` is x86-64: there an `f64` live across a call or safepoint always takes a stack slot, while AArch64
// keeps it in a callee-saved FP register whose one save beats a rebuild at every use (a spill still triggers the
// spill-driven retry, xa-air-ra-remat-fn).
func xaAirRaRematPresplitKeep(split any, defs any, target any) any {
	if alEqual(xaAirRaTgtName(target), "x86-64") {
		return split
	} else {
		return xaAirRaRematKeepVal(mapKeys(split), defs, split)
	}
}

// `split` without the names of `ks` whose definition in `defs` is not an `h.const`.
func xaAirRaRematKeepVal(ks any, defs any, split any) any {
	if (ks == nil) {
		return split
	} else if alEqual(alStr(xaAirInstOp(alGet(defs, alHead(ks)))), "h.const") {
		return xaAirRaRematKeepVal(alTail(ks), defs, split)
	} else {
		return xaAirRaRematKeepVal(alTail(ks), defs, alDel(split, alHead(ks)))
	}
}

// AArch64 coalescing preference kind of a single-def AIR-L op (first character after `l.` is `c`), in the encoding of
// xa-air-ra-op-hint-kind: 3 (prefer the first operand's register, then the second's) for the three-address integer and
// float ALU ops and 1 for the unary ones, so a value updated in a loop keeps its register when its old value dies at the
// update and the backedge copy becomes a self-move; else 0. Only a preference: the operands need no tie.
func xaAirRaA64HintKind(op any, c any) any {
	if (c == 97) {
		if (alEqual(op, "l.add") || alEqual(op, "l.and")) {
			return 3
		} else {
			return 0
		}
	} else if (c == 115) {
		if (alEqual(op, "l.sub") || alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) {
			return 3
		} else {
			return 0
		}
	} else if (c == 111) {
		if alEqual(op, "l.or") {
			return 3
		} else {
			return 0
		}
	} else if (c == 120) {
		if alEqual(op, "l.xor") {
			return 3
		} else {
			return 0
		}
	} else if (c == 109) {
		if alEqual(op, "l.mul") {
			return 3
		} else {
			return 0
		}
	} else if (c == 110) {
		if (alEqual(op, "l.not") || alEqual(op, "l.neg")) {
			return 1
		} else {
			return 0
		}
	} else if (c == 102) {
		if (alEqual(op, "l.fadd") ||
			alEqual(op, "l.fsub") ||
			alEqual(op, "l.fmul") ||
			alEqual(op, "l.fdiv") ||
			alEqual(op, "l.fmin") ||
			alEqual(op, "l.fmax")) {
			return 3
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// AIR-L remat fixture: `+0.0` and `fmov`-immediate `f64` constants (k of them past the first two) live across two calls.
func xaAirRaBsRematF64Src(k any) any {
	return alCat("(func rm_f64 ((x val) (w f64)) -> (f64) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((x val) (w f64)) (= (z0 f64) (l.bitcast (type f64) (i 0))) ", "(= (z1 f64) (l.bitcast (type f64) (i 4607182418800017408))) ", xaAirRaBsRf64Defs(0, k, ""), "(= (r1 val) (call g x)) (= (a0 f64) (l.fadd w z0)) (= (r2 val) (call g r1)) (= (b0 f64) (l.fmul a0 z1)) ", xaAirRaBsRf64Uses(0, k, ""), "(= (c f64) (l.fadd b", alStr(k), " z0)) (ret c)))")
}

// Definitions `q<i> = 0.5 * (i + 2)` (exact `fmov` immediates for i < 14) for i in [i, k).
func xaAirRaBsRf64Defs(i any, k any, acc any) any {
	if (i >= k) {
		return acc
	} else {
		return xaAirRaBsRf64Defs(
			alWrap((i + 1)),
			k,
			alCat(acc, "(= (q", alStr(i), " f64) (l.bitcast (type f64) (i ", alStr(xaAirRaBsRf64Bits(i)), "))) "),
		)
	}
}

// IEEE-754 bits of `0.5 * (i + 2)` for 0 <= i < 14 (1.0 through 7.5).
func xaAirRaBsRf64Bits(i any) any {
	return nth(
		i,
		[]any{
			4607182418800017408,
			4609434218613702656,
			4611686018427387904,
			4612811918334230528,
			4613937818241073152,
			4615063718147915776,
			4616189618054758400,
			4617315517961601024,
			4617878467915022336,
			4618441417868443648,
			4619004367821864960,
			4619567317775286272,
			4620130267728707584,
			4620693217682128896,
		},
	)
}

// Uses `b<i+1> = b<i> + q<i>` after the calls for i in [i, k).
func xaAirRaBsRf64Uses(i any, k any, acc any) any {
	if (i >= k) {
		return acc
	} else {
		return xaAirRaBsRf64Uses(
			alWrap((i + 1)),
			k,
			alCat(acc, "(= (b", alStr(alWrap((i + 1))), " f64) (l.fadd b", alStr(i), " q", alStr(i), ")) "),
		)
	}
}

// True when no rematerializable `f64` constant of the final function `fn1` (allocation `ra1` of `mfn1`) lives in a
// stack slot.
func xaAirRaBsRf64NoneLeftP(fn1 any, mfn1 any, ra1 any, target any) any {
	sc := xaAirRaRematScanBlks(
		xaAirFnBlocks(fn1),
		0,
		alLen(xaAirFnBlocks(fn1)),
		xaAirRaTgtName(target),
		map[any]any{},
		map[any]any{},
	)
	return (alLen(xaAirRaRematSpilled(
		alVecRef(mfn1, 2),
		0,
		alLen(alVecRef(mfn1, 2)),
		xaAirRaResLocMap(ra1),
		nth(0, sc),
		map[any]any{},
		map[any]any{},
	)) == 0)
}

// One target's `f64` remat check through the backend allocation `rm` (xa-be-x64-ra-remat / xa-be-a64-ra-remat):
// the function was split, the frame is strictly smaller than the unsplit allocation's, the post-RA checker accepts it
// and no cheap `f64` constant is left in a stack slot.
func xaAirRaBsRf64OkP(airFn any, mir0 any, rm any, target any) any {
	ra0 := xaAirRaAllocate(nth(0, mir0), target)
	mfn1 := nth(0, nth(1, rm))
	ra1 := nth(2, rm)
	return alAnd(
		(!(alEq(nth(0, rm), airFn))),
		func() any {
			return alAnd(
				(xaAirRaResTotalFrameBytes(ra1) < xaAirRaResTotalFrameBytes(ra0)),
				func() any {
					return alAnd(
						(!(alHead(xaAirRaCheckResult(mfn1, target, ra1)) == nil)),
						func() any {
							return xaAirRaBsRf64NoneLeftP(nth(0, rm), mfn1, ra1, target)
						},
					)
				},
			)
		},
	)
}

// Bench-suite group: x86-64 splits `+0.0` across calls before allocation (no callee-saved FP register), AArch64 keeps
// the two-constant fixture in callee-saved FP registers (unsplit) and rematerializes the spilled `fmov` immediates of
// the 12-constant fixture by the spill-driven retry, both with a clean post-RA check and a smaller frame.
func xaAirRaBsRematF64(tx64 any, ta64 any) any {
	f0 := alTail(xaAirParseFunc(alHead(xaStdParseLisp(xaAirRaBsRematF64Src(0)))))
	f12 := alTail(xaAirParseFunc(alHead(xaStdParseLisp(xaAirRaBsRematF64Src(12)))))
	return alAnd(
		xaAirRaBsRf64OkP(f0, xaBeX64BuildMir(f0, tx64), xaBeX64RaRemat(f0, nil, true, tx64, nil), tx64),
		func() any {
			return alAnd(
				alEq(xaAirRaRematPresplit(f0, ta64), f0),
				func() any {
					return xaAirRaBsRf64OkP(
						f12,
						xaBeA64BuildMirWithScan(f12, ta64, nil),
						xaBeA64RaRemat(f12, nil, true, ta64, nil),
						ta64,
					)
				},
			)
		},
	)
}

// AIR-L loop-coalescing fixture 1: four `val` accumulators updated through raw arithmetic and re-tagged with
// `l.fix.word`, so every update can stay in its loop parameter's register.
func xaAirRaBsLcSrc1() any {
	return alCat("(func lc ((n val) (i val) (a val) (b val) (c val)) -> (val) (attrs (effects div)) ", "(block entry ((n val) (i val) (a val) (b val) (c val)) (jump hd i a b c)) ", "(block hd ((i1 val) (a1 val) (b1 val) (c1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (lb i64) (l.val.bits b1)) (= (lc i64) (l.val.bits c1)) ", "(= (ni i64) (l.add li (i 8))) (= (na i64) (l.add la li)) (= (nb i64) (l.xor lb (i 16))) ", "(= (nc i64) (l.sub lc (i 24))) (= (vc val) (l.fix.word nc) (attr tag0 t)) ", "(= (vb val) (l.fix.word nb) (attr tag0 t)) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va vb vc)) ", "(block ex () (= (r1 i64) (l.val.bits a1)) (= (r2 i64) (l.val.bits b1)) (= (r3 i64) (l.add r1 r2)) ", "(= (r val) (l.fix.word r3)) (ret r)))")
}

// AIR-L loop-coalescing fixture 2: a loop join whose parameter is fed by a hot fast path and two cold runtime calls (both
// results in the return register), so the edge weights, not the partner count, steer the parameter to the hot value.
func xaAirRaBsLcSrc2() any {
	return alCat("(func lj ((n val) (i val) (a val)) -> (val) (attrs (effects read write alloc move hp trap div)) ", "(block entry ((n val) (i val) (a val)) (jump hd i a)) ", "(block hd ((i1 val) (a1 val)) (attrs loop-header) ", "(= (li i64) (l.val.bits i1)) (= (ln i64) (l.val.bits n)) (= (k b1) (l.lt li ln)) (br k body ex)) ", "(block body () (= (la i64) (l.val.bits a1)) (= (sh i64) (l.shl la (i 1))) (= (ov b1) (l.lt sh la)) ", "(br ov cold1 chk)) ", "(block chk () (= (z b1) (l.eq sh (i 0))) (br z cold2 hot)) ", "(block hot () (= (vf val) (l.fix.word sh) (attr tag0 t)) (jump join vf)) ", "(block cold1 () (attrs cold) (= (vb val) (call.rt (sym rt_i64_to_val) sh)) (jump join vb)) ", "(block cold2 () (attrs cold) (= (vc val) (call.rt (sym rt_i64_to_val) la)) (jump join vc)) ", "(block join ((p val)) (= (lp i64) (l.val.bits p)) (= (na i64) (l.and lp (i 65528))) ", "(= (ni i64) (l.add li (i 8))) (= (va val) (l.fix.word na) (attr tag0 t)) ", "(= (vi val) (l.fix.word ni) (attr tag0 t)) (jump hd vi va)) ", "(block ex () (ret a1)))")
}

// True when the vregs named `a` and `b` share one register in the backend allocation `rm` (`(air-fn mir-res ra-res)`).
func xaAirRaBsLcSameP(rm any, a any, b any) any {
	vmap := nth(1, nth(1, rm))
	lm := xaAirRaResLocMap(nth(2, rm))
	la := alGet(lm, xaAirRaVmapGet(vmap, a))
	return (stringp(la) && alEqual(la, alGet(lm, xaAirRaVmapGet(vmap, b))))
}

// One target's loop-coalescing check of the backend allocation `rm` of a fixture: the post-RA checker accepts it,
// the allocator sees the loop, the hot loop blocks need at most `max-movs` register moves and (when `a` is a name) vregs `a` and `b` share a register.
func xaAirRaBsLcOkP(rm any, target any, maxMovs any, a any, b any) any {
	mfn := nth(0, nth(1, rm))
	res := nth(2, rm)
	return alAnd(
		(!(alHead(xaAirRaCheckResult(mfn, target, res)) == nil)),
		func() any {
			return alAnd(
				(!(xaAirRaLoopDepths(xaAirRaResOrder(res), alVecRef(mfn, 3)) == nil)),
				func() any {
					return alAnd(
						(nth(1, xaAirRaLoopStatsRes(mfn, res, xaAirRaLsFw(rm, target))) <= maxMovs),
						func() any {
							return alOr((a == nil), func() any { return xaAirRaBsLcSameP(rm, a, b) })
						},
					)
				},
			)
		},
	)
}

// Bench-suite group: the loop accumulators of fixture 1 keep their registers across the backedge (x86-64: only the
// induction update, whose old value is still read, moves; AArch64: one move), and the join parameter of fixture 2
// shares the hot path's register (the moves go to the cold call edges) on both targets.
func xaAirRaBsLoopCoalesce(tx64 any, ta64 any) any {
	f1 := alTail(xaAirParseFunc(alHead(xaStdParseLisp(xaAirRaBsLcSrc1()))))
	f2 := alTail(xaAirParseFunc(alHead(xaStdParseLisp(xaAirRaBsLcSrc2()))))
	return alAnd(
		xaAirRaBsLcOkP(xaBeX64RaRemat(f1, nil, true, tx64, nil), tx64, 2, nil, nil),
		func() any {
			return alAnd(
				xaAirRaBsLcOkP(xaBeA64RaRemat(f1, nil, true, ta64, nil), ta64, 1, nil, nil),
				func() any {
					return alAnd(
						xaAirRaBsLcOkP(xaBeX64RaRemat(f2, nil, true, tx64, nil), tx64, 2, "p", "sh"),
						func() any {
							return xaAirRaBsLcOkP(xaBeA64RaRemat(f2, nil, true, ta64, nil), ta64, 4, "p", "sh")
						},
					)
				},
			)
		},
	)
}

// Loop depth of block `b` under the depth vector `dv` (nil: no loop), 0 for a cold block.
func xaAirRaLsDepth(blks any, dv any, b any) any {
	if ((dv == nil) || alTruthy(alVecRef(alVecRef(blks, b), 2))) {
		return 0
	} else {
		return alVecRef(dv, b)
	}
}

// `(total . in-loop)` edge-copy moves of the resolved parallel copies `pcs` (`(bid succ movs)` entries).
func xaAirRaLsEdgeMovs(pcs any, blks any, dv any, tot any, lp any) any {
	if (pcs == nil) {
		return alCons(tot, lp)
	} else {
		pc := alHead(pcs)
		k := xaListLen(nth(2, pc))
		inP := ((xaAirRaLsDepth(blks, dv, nth(0, pc)) > 0) && (xaAirRaLsDepth(blks, dv, nth(1, pc)) > 0))
		return xaAirRaLsEdgeMovs(
			alTail(pcs),
			blks,
			dv,
			alWrap((tot + k)),
			func() any { if alTruthy(inP) { return alWrap((lp + k)) }; return lp }(),
		)
	}
}

// Operands of `opnds` whose vreg lives in a stack slot of `loc-map`, added to `acc`.
func xaAirRaLsSlotOpnds(opnds any, locMap any, acc any) any {
	if (opnds == nil) {
		return acc
	} else {
		return xaAirRaLsSlotOpnds(
			alTail(opnds),
			locMap,
			func() any { if alTruthy(xaAirRaAnySlotP(alGet(locMap, alVecRef(alHead(opnds), 1)))) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Register moves operand constraints of `opnds` (uses, or defs with uses `uses`) need under `loc-map`: a fixed
// register other than the location, or a tied def away from its source.
func xaAirRaLsConMovs(opnds any, uses any, locMap any, acc any) any {
	if (opnds == nil) {
		return acc
	} else {
		o := alHead(opnds)
		con := alVecRef(o, 2)
		loc := alGet(locMap, alVecRef(o, 1))
		k := func() any {
			if (!pairp(con)) {
				return 0
			} else if alEq(alHead(con), alSym("fixed")) {
				if alEqual(loc, nth(1, con)) {
					return 0
				} else {
					return 1
				}
			} else if (alEq(alHead(con), alSym("tied")) && numberp(nth(1, con)) && (nth(1, con) < xaListLen(uses))) {
				if alEqual(loc, alGet(locMap, alVecRef(nth(nth(1, con), uses), 1))) {
					return 0
				} else {
					return 1
				}
			} else {
				return 0
			}
		}()
		return xaAirRaLsConMovs(alTail(opnds), uses, locMap, alWrap((acc + k)))
	}
}

// 1 when the single-def re-typing instruction `mi` (lowered to a register move) moves between two different
// locations under `lx` = `#(loc-map fw)`, else 0. An `l.fix.word` counts when `fw` is t (x86-64: two-address, so a
// different destination costs a move) or holds its def (AArch64: a proven tag makes it a plain move, else one `and`).
func xaAirRaLsCopyMov(mi any, lx any) any {
	op := alVecRef(mi, 0)
	uses := alVecRef(mi, 1)
	defs := alVecRef(mi, 2)
	lm := alVecRef(lx, 0)
	fw := alVecRef(lx, 1)
	if (pairp(uses) &&
		(alTail(uses) == nil) &&
		pairp(defs) &&
		(alTail(defs) == nil) &&
		(alTruthy(xaAirRaCopyOpP(op)) ||
			(alEqual(op, "l.fix.word") &&
				(alEq(fw, true) || ((!(fw == nil)) && alHas(fw, alVecRef(alHead(defs), 1)))))) &&
		(!(alEqual(alGet(lm, alVecRef(alHead(uses), 1)), alGet(lm, alVecRef(alHead(defs), 1)))))) {
		return 1
	} else {
		return 0
	}
}

// `(moves . slot-refs)` of the instructions `minsts[i..n)` added to `acc`: constraint and copy moves, and stack-slot
// operand references (`lx` as in xa-air-ra-ls-copy-mov).
func xaAirRaLsSlotInsts(minsts any, i any, n any, lx any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		mi := alVecRef(minsts, i)
		uses := alVecRef(mi, 1)
		defs := alVecRef(mi, 2)
		lm := alVecRef(lx, 0)
		mv := alWrap((xaAirRaLsCopyMov(mi, lx) + xaAirRaLsConMovs(defs, uses, lm, xaAirRaLsConMovs(uses, uses, lm, 0))))
		return xaAirRaLsSlotInsts(
			minsts,
			alWrap((i + 1)),
			n,
			lx,
			alCons(alWrap((alHead(acc) + mv)), xaAirRaLsSlotOpnds(defs, lm, xaAirRaLsSlotOpnds(uses, lm, alTail(acc)))),
		)
	}
}

// `(moves . slot-refs)` (xa-air-ra-ls-slot-insts) inside the hot loop blocks of `ord`.
func xaAirRaLsSlotRefs(ord any, blks any, dv any, lx any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		b := alHead(ord)
		return xaAirRaLsSlotRefs(
			alTail(ord),
			blks,
			dv,
			lx,
			func() any {
				if (xaAirRaLsDepth(blks, dv, b) > 0) {
					mis := alVecRef(alVecRef(blks, b), 4)
					return xaAirRaLsSlotInsts(mis, 0, alLen(mis), lx, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Execution-weighted move cost of an allocation: every edge-copy move, constraint or copy move and stack-slot operand
// reference of `ord`'s blocks times its block's spill weight (xa-air-ra-w-blk-bw), with edge copies `pcs`.
func xaAirRaLsWcost(ord any, blks any, dv any, lx any, pcs any, acc any) any {
	if pairp(pcs) {
		pc := alHead(pcs)
		return xaAirRaLsWcost(
			ord,
			blks,
			dv,
			lx,
			alTail(pcs),
			alWrap((acc + alWrap((xaListLen(nth(2, pc)) * xaAirRaWBlkBw(alVecRef(blks, nth(0, pc)), nth(0, pc), dv))))),
		)
	} else if (ord == nil) {
		return acc
	} else {
		b := alHead(ord)
		blk := alVecRef(blks, b)
		mis := alVecRef(blk, 4)
		r := xaAirRaLsSlotInsts(mis, 0, alLen(mis), lx, alCons(0, 0))
		return xaAirRaLsWcost(
			alTail(ord),
			blks,
			dv,
			lx,
			nil,
			alWrap((acc + alWrap((alWrap((alHead(r) + alTail(r))) * xaAirRaWBlkBw(blk, b, dv))))),
		)
	}
}

// Vreg IDs (under the MIR name map `vmap`) of the `l.fix.word` definitions of `insts[i..n)` with a proven tag
// (`tag0`), added to `m`.
func xaAirRaLsTag0Insts(insts any, i any, n any, vmap any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		vid := func() any {
			if (alEqual(alStr(xaAirInstOp(ins)), "l.fix.word") &&
				pairp(dsts) &&
				alTruthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0"))) {
				return xaAirRaVmapGet(vmap, nth(0, alHead(dsts)))
			} else {
				return nil
			}
		}()
		return xaAirRaLsTag0Insts(
			insts,
			alWrap((i + 1)),
			n,
			vmap,
			func() any { if numberp(vid) { return alPut(m, vid, true) }; return m }(),
		)
	}
}

// xa-air-ra-ls-tag0-insts over every block of `blocks` from `b`.
func xaAirRaLsTag0(blocks any, b any, vmap any, m any) any {
	if (b >= alLen(blocks)) {
		return m
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirRaLsTag0(
			blocks,
			alWrap((b + 1)),
			vmap,
			xaAirRaLsTag0Insts(insts, 0, alLen(insts), vmap, m),
		)
	}
}

// Number of vregs `vregs[i..n)` placed in a stack slot.
func xaAirRaLsNSlots(vregs any, i any, n any, locMap any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirRaLsNSlots(
			vregs,
			alWrap((i + 1)),
			n,
			locMap,
			func() any { if alTruthy(xaAirRaAnySlotP(alGet(locMap, alVecRef(alVecRef(vregs, i), 0)))) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Statistics `(edge-movs loop-movs loop-slot-refs slots callee-saves frame-bytes wcost)` of allocation `res` of `mfn`
// (MIR-level estimates: an instruction may count both a copy and a constraint move, and an operand per reference):
// all edge-copy moves; the register moves inside hot loop blocks (their outgoing edge copies, unmet fixed and tied
// constraints and re-typing copies between two registers); the stack-slot operand references there (reloads and spill
// stores); the stack-slot vregs; the callee-saved registers saved; the frame size; the weighted cost xa-air-ra-ls-wcost
// (`fw`: the `l.fix.word` move rule of xa-air-ra-ls-copy-mov).
func xaAirRaLoopStatsRes(mfn any, res any, fw any) any {
	blks := alVecRef(mfn, 3)
	vregs := alVecRef(mfn, 2)
	ord := xaAirRaResOrder(res)
	dv := xaAirRaLoopDepths(ord, blks)
	lm := xaAirRaResLocMap(res)
	lx := []any{lm, fw}
	em := xaAirRaLsEdgeMovs(xaAirRaResParcopies(res), blks, dv, 0, 0)
	sr := xaAirRaLsSlotRefs(ord, blks, dv, lx, alCons(0, 0))
	return []any{
		alHead(em),
		alWrap((alTail(em) + alHead(sr))),
		alTail(sr),
		xaAirRaLsNSlots(vregs, 0, alLen(vregs), lm, 0),
		alWrap((xaListLen(xaAirRaResSavedRoots(res)) + alWrap((xaListLen(xaAirRaResSavedRawsave(res)) + xaListLen(xaAirRaResSavedFpsave(res)))))),
		xaAirRaResTotalFrameBytes(res),
		xaAirRaLsWcost(ord, blks, dv, lx, xaAirRaResParcopies(res), 0),
	}
}

// Per-target statistics of AIR-L function `fn` through the backend rematerializing allocations.
func xaAirRaLoopStatsFn(fn any, tx any, ta any) any {
	rx := xaBeX64RaRemat(fn, nil, nil, tx, nil)
	ra := xaBeA64RaRemat(fn, nil, nil, ta, nil)
	return []any{
		xaAirFnName(fn),
		alCons(alSym("x64"), xaAirRaLoopStatsRes(nth(0, nth(1, rx)), nth(2, rx), xaAirRaLsFw(rx, tx))),
		alCons(alSym("a64"), xaAirRaLoopStatsRes(nth(0, nth(1, ra)), nth(2, ra), xaAirRaLsFw(ra, ta))),
	}
}

// The `l.fix.word` move rule (xa-air-ra-ls-copy-mov) of the backend allocation `rm` (`(air-fn mir-res ra-res)`) on
// `target`: t on x86-64, else the proven-tag definitions of its final function.
func xaAirRaLsFw(rm any, target any) any {
	if alEqual(xaAirRaTgtName(target), "x86-64") {
		return true
	} else {
		return xaAirRaLsTag0(xaAirFnBlocks(nth(0, rm)), 0, nth(1, nth(1, rm)), map[any]any{})
	}
}

// Statistics of the `func` forms of `forms` whose names do not start with `xa-` (the embedded standard library).
func xaAirRaLoopStatsForms(forms any, tx any, ta any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if (pairp(alHead(forms)) &&
		alEqual(xaAirIdentStr(alHead(alHead(forms))), "func") &&
		(!(alTruthy(xaAirRaParcopyStartsWithP(xaAirIdentStr(nth(1, alHead(forms))), "xa-"))))) {
		pr := xaAirParseFunc(alHead(forms))
		return xaAirRaLoopStatsForms(
			alTail(forms),
			tx,
			ta,
			alCons(func() any { if alTruthy(alHead(pr)) { return xaAirRaLoopStatsFn(alTail(pr), tx, ta) }; return []any{xaAirIdentStr(nth(1, alHead(forms))), alSym("error"), alTail(pr)} }(), acc),
		)
	} else {
		return xaAirRaLoopStatsForms(alTail(forms), tx, ta, acc)
	}
}

// `--call xa-air-ra-loop-stats --aln-file-arg <air-l>`: per-function loop allocation statistics of an AIR-L module
// dump (`alien --emit-air-l`, or bare `func` forms), one `(name (x64 ...) (a64 ...))` entry each (fields as
// xa-air-ra-loop-stats-res), or `(name error msg)` for a function that does not parse.
func xaAirRaLoopStats(forms any) any {
	fs := func() any {
		if (pairp(forms) &&
			pairp(alHead(forms)) &&
			alEqual(xaAirIdentStr(alHead(alHead(forms))), "air-module")) {
			return alTail(alHead(forms))
		} else if pairp(forms) {
			return forms
		} else {
			return nil
		}
	}()
	return xaAirRaLoopStatsForms(fs, xaAirRaTargetX64(), xaAirRaTargetA64(), nil)
}

// Updates `(child . depth)` in alist `al` to keep the maximum enclosing loop depth for `child`.
// local
func xaAirRaRpoAlistMax(al any, child any, depth any, acc any) any {
	if (al == nil) {
		return alCons(alCons(child, depth), acc)
	} else if (alHead(alHead(al)) == child) {
		return xaRevPrepend(
			acc,
			alCons(alCons(child, func() any { if (depth > alTail(alHead(al))) { return depth }; return alTail(alHead(al)) }()), alTail(al)),
		)
	} else {
		return xaAirRaRpoAlistMax(alTail(al), child, depth, alCons(alHead(al), acc))
	}
}

// Marks every `(parent -> child)` DFS-path edge from backedge source down to loop header `hd` with `hd`'s depth.
// local
func xaAirRaRpoMarkPath(frames any, hd any, depth any, heads any) any {
	if ((frames == nil) || (depth <= 0) || (alHead(alHead(frames)) == hd) || (alTail(frames) == nil)) {
		return heads
	} else {
		child := alHead(alHead(frames))
		parent := alHead(alHead(alTail(frames)))
		cur := alGet(heads, parent)
		return xaAirRaRpoMarkPath(
			alTail(frames),
			hd,
			depth,
			alPut(heads, parent, xaAirRaRpoAlistMax(cur, child, depth, nil)),
		)
	}
}

// Inserts successor `s` (of loop depth `ds`) into `acc` sorted stably by ascending loop depth.
// local
func xaAirRaRpoInsDepth(s any, ds any, al any, xs any, acc any) any {
	if (xs == nil) {
		return reverse(alCons(s, acc))
	} else if (ds < xaAirRaRpoEdgeDepth(alHead(xs), al)) {
		return xaRevPrepend(acc, alCons(s, xs))
	} else {
		return xaAirRaRpoInsDepth(s, ds, al, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Sorts hot successors stably by ascending innermost loop depth (outer/exit first in DFS -> inner body first in RPO).
// local
func xaAirRaRpoSortHot(ss any, al any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		s := alHead(ss)
		return xaAirRaRpoSortHot(
			alTail(ss),
			al,
			xaAirRaRpoInsDepth(s, xaAirRaRpoEdgeDepth(s, al), al, acc, nil),
		)
	}
}

// Builds full per-register occupancy lists `(end . (ranges . iv))` from all register-assigned intervals in `ivs`.
func xaAirRaLxRefillOcc(ivs any, locMap any, idxM any, occ any) any {
	if (ivs == nil) {
		return occ
	} else {
		iv := alHead(ivs)
		s := alVecRef(iv, 2)
		loc := func() any { if (s < 0) { return nil }; return alGet(locMap, alVecRef(iv, 0)) }()
		i := func() any { if stringp(loc) { return alGet(idxM, loc) }; return nil }()
		return xaAirRaLxRefillOcc(
			alTail(ivs),
			locMap,
			idxM,
			func() any {
				if (i == nil) {
					return occ
				} else {
					return vecSet(
						occ,
						i,
						alCons(alCons(alVecRef(iv, 3), alCons(xaAirRaIvRanges(iv), iv)), alVecRef(occ, i)),
					)
				}
			}(),
		)
	}
}

// Tags each spilled interval with negated spill weight so `xa-air-ra-sort-car` orders heaviest spills first.
// local
func xaAirRaLxRefillTag(spills any, wm any, acc any) any {
	if (spills == nil) {
		return xaAirRaSortCar(acc)
	} else {
		iv := alHead(spills)
		return xaAirRaLxRefillTag(
			alTail(spills),
			wm,
			alCons(alCons(alWrap((0 - xaAirRaIvWeight(alVecRef(iv, 0), wm))), iv), acc),
		)
	}
}

// Picks the first register in `cands` present in `elig` whose full occupancy list in `occ` does not meet `rs`, or -1.
// local
func xaAirRaLxRefillPick(cands any, elig int64, occ any, rs any) int64 {
	if (cands == nil) {
		return -1
	} else {
		r := alHead(cands)
		if ((!((elig & alWrap(alShl(1, r))) == 0)) && alTruthy(xaAirRaLxFitsAllP(alVecRef(occ, r), rs))) {
			return r
		} else {
			return xaAirRaLxRefillPick(alTail(cands), elig, occ, rs)
		}
	}
}

// Retries spilled intervals against full occupancy after eviction freed earlier holes (preferring zero-new-save regs).
// local
func xaAirRaLxRefillLoop(pairs any, cx any, locMap any, occ any, used int64, rem any) any {
	if (pairs == nil) {
		return []any{locMap, rem, used, occ}
	} else {
		p := alHead(pairs)
		w := alWrap((0 - alHead(p)))
		iv := alTail(p)
		s := alVecRef(iv, 2)
		code0 := func() any { if (s < 0) { return nil }; return xaAirRaLxCandCode(iv, alVecRef(cx, 3)) }()
		if (code0 == nil) {
			return xaAirRaLxRefillLoop(alTail(pairs), cx, locMap, occ, used, alCons(iv, rem))
		} else {
			rs := xaAirRaIvRanges(iv)
			rp := alVecRef(cx, 12)
			valP := (code0 == 1)
			hot := alAnd(
				valP,
				func() any {
					return alAnd((!(rp == nil)), func() any { return xaAirRaRawHotP(rp, rs) })
				},
			)
			code := func() any { if alTruthy(hot) { return 9 }; return code0 }()
			cands := alVecRef(alVecRef(cx, 6), code)
			pmask := alVecRef(cx, 7)
			cmask := func() any {
				if alTruthy(hot) {
					return alVecRef(pmask, 1)
				} else if (alTruthy(valP) && alHas(alVecRef(cx, 13), xaAirRaIvClass(iv))) {
					return xaAirRaBmAndnot(alVecRef(pmask, 1), alVecRef(pmask, 0))
				} else {
					return alVecRef(pmask, code)
				}
			}()
			elig := xaAirRaBmAndnot(cmask, xaAirRaLxClobMask(iv, cx))
			elig1 := (elig & (alVecRef(cx, 10) | used))
			fi := xaAirRaLxCandIdx(alVecRef(iv, 6), alVecRef(cx, 5), elig1)
			tl := func() any { if (alVecRef(iv, 7) == nil) { return nil }; return alGet(locMap, alVecRef(iv, 7)) }()
			ti := func() any { if stringp(tl) { return xaAirRaLxCandIdx(tl, alVecRef(cx, 5), elig1) }; return -1 }()
			pi := func() any { if (elig1 == 0) { return -1 }; return xaAirRaLxPartnerW(iv, elig1, occ, rs, s, 0, locMap, alVecRef(cx, 5), cx) }()
			r0 := func() any {
				if ((fi >= 0) && alTruthy(xaAirRaLxFitsAllP(alVecRef(occ, fi), rs))) {
					return fi
				} else if ((ti >= 0) && alTruthy(xaAirRaLxFitsAllP(alVecRef(occ, ti), rs))) {
					return ti
				} else if (pi >= 0) {
					return pi
				} else if (!(elig1 == 0)) {
					return xaAirRaLxRefillPick(cands, elig1, occ, rs)
				} else {
					return -1
				}
			}()
			r := func() any { if ((r0 < 0) && (w >= 40) && (!(elig == elig1))) { return xaAirRaLxRefillPick(cands, elig, occ, rs) }; return r0 }()
			if (r < 0) {
				return xaAirRaLxRefillLoop(alTail(pairs), cx, locMap, occ, used, alCons(iv, rem))
			} else {
				return xaAirRaLxRefillLoop(
					alTail(pairs),
					cx,
					alPut(locMap, alVecRef(iv, 0), alVecRef(alVecRef(cx, 4), r)),
					vecSet(occ, r, alCons(alCons(alVecRef(iv, 3), alCons(rs, iv)), alVecRef(occ, r))),
					(used | alWrap(alShl(1, r))),
					rem,
				)
			}
		}
	}
}

// Post-scan spill refill and edge-copy recoalescing: refills spills freed by eviction and recoalesces edge-copy
// intervals into already-used partner registers (running recoalesce-only when eviction did not run and edges exist).
func xaAirRaLxRefillSpills(sortedIvs any, cx any, st any) any {
	spills := alVecRef(st, 2)
	wm := alVecRef(st, 3)
	if ((spills == nil) || vecp(wm)) {
		if (alLen(cx) > 16) {
			return xaAirRaLxRecoalOnly(sortedIvs, cx, st)
		} else {
			return st
		}
	} else {
		n := alLen(alVecRef(cx, 4))
		occ := xaAirRaLxRefillOcc(
			sortedIvs,
			alVecRef(st, 0),
			alVecRef(cx, 5),
			xaAirListToVec(xaAirRaLxNils(n, nil)),
		)
		hk := xaAirRaLxRefillSplit(xaAirRaLxRefillTag(spills, wm, nil), 256, nil)
		res0 := xaAirRaLxRefillLoop(alHead(hk), cx, alVecRef(st, 0), occ, alVecRef(st, 4), nil)
		res := []any{nth(0, res0), xaAirRaLxRefillRest(alTail(hk), nth(1, res0)), nth(2, res0), nth(3, res0)}
		lm1 := xaAirRaLxRecoalLoop(sortedIvs, cx, nth(0, res), nth(3, res), nth(2, res))
		return []any{lm1, alVecRef(st, 1), nth(1, res), wm, nth(2, res), alVecRef(st, 5)}
	}
}

// True when AIR-L instruction `ins` is an x86-64 RIP-relative global constant (`imm-t`, `imm-sym`, or empty `imm-str`).
// local
func xaAirRaRematRipP(ins any) any {
	return alAnd(
		(!(ins == nil)),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirInstOp(ins)), "h.const"),
				func() any {
					return func() any {
						args := xaAirInstArgs(ins)
						return alAnd(
							pairp(args),
							func() any {
								return alAnd(
									pairp(alHead(args)),
									func() any {
										return func() any {
											tag := alHead(alHead(args))
											return (alEq(tag, alSym("imm-t")) || alEq(tag, alSym("imm-sym")) || alEq(tag, alSym("imm-str")))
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
}

// True when any name in `ks` maps in `defs` to a RIP-relative global constant.
// local
func xaAirRaRematAnyRipP(ks any, defs any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaAirRaRematRipP(alGet(defs, alHead(ks)))) {
		return true
	} else {
		return xaAirRaRematAnyRipP(alTail(ks), defs)
	}
}

// Drops all RIP-relative global constants from `split` (preserving immediates and f64 zero).
// local
func xaAirRaRematDropRips(ks any, defs any, split any) any {
	if (ks == nil) {
		return split
	} else if alTruthy(xaAirRaRematRipP(alGet(defs, alHead(ks)))) {
		return xaAirRaRematDropRips(alTail(ks), defs, alDel(split, alHead(ks)))
	} else {
		return xaAirRaRematDropRips(alTail(ks), defs, split)
	}
}

// Increments use counts in `cnts` for every variable in `vns` present in `rips`.
// local
func xaAirRaRematBumpUses(vns any, rips any, cnts any) any {
	if (vns == nil) {
		return cnts
	} else {
		vn := alHead(vns)
		return xaAirRaRematBumpUses(
			alTail(vns),
			rips,
			func() any {
				if alHas(rips, vn) {
					c := alGet(cnts, vn)
					return alPut(cnts, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
				} else {
					return cnts
				}
			}(),
		)
	}
}

// Counts uses of RIP-relative candidates across instructions `i..n` of one block.
// local
func xaAirRaRematCntInsts(insts any, i int64, n int64, rips any, cnts any) any {
	if (i >= n) {
		return cnts
	} else {
		return xaAirRaRematCntInsts(
			insts,
			alWrap((i + 1)),
			n,
			rips,
			xaAirRaRematBumpUses(xaAirRaRematAllVars(xaAirInstArgs(alVecRef(insts, i)), nil), rips, cnts),
		)
	}
}

// Counts uses of RIP-relative candidates across blocks `b..nb`.
// local
func xaAirRaRematCntBlks(blocks any, b int64, nb int64, rips any, cnts any) any {
	if (b >= nb) {
		return cnts
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		c1 := xaAirRaRematCntInsts(is, 0, alLen(is), rips, cnts)
		tm := xaAirBlkTerm(blk)
		return xaAirRaRematCntBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			rips,
			func() any { if (tm == nil) { return c1 }; return xaAirRaRematBumpUses(xaAirRaRematAllVars(xaAirTermArgs(tm), nil), rips, c1) }(),
		)
	}
}

// Drops RIP-relative candidates from `split` whose use count in `cnts` exceeds `max-uses`.
// local
func xaAirRaRematPruneRipUses(ks any, defs any, cnts any, maxUses int64, split any) any {
	if (ks == nil) {
		return split
	} else if (alTruthy(xaAirRaRematRipP(alGet(defs, alHead(ks)))) &&
		alTruthy(func() any {
			c := alGet(cnts, alHead(ks))
			return ((!(c == nil)) && (c > maxUses))
		}())) {
		return xaAirRaRematPruneRipUses(alTail(ks), defs, cnts, maxUses, alDel(split, alHead(ks)))
	} else {
		return xaAirRaRematPruneRipUses(alTail(ks), defs, cnts, maxUses, split)
	}
}

// Filters `split` for x86-64 pre-allocation splitting: keeps RIP-relative symbol/t constants only in loop-free
// functions and with at most 3 uses (preventing loop-sinking and code bloat while freeing callee-saved roots across calls).
func xaAirRaRematPresplitKeepBlks(split any, defs any, target any, airFn any) any {
	if (!(alEqual(xaAirRaTgtName(target), "x86-64"))) {
		return xaAirRaRematKeepVal(mapKeys(split), defs, split)
	} else {
		ks := mapKeys(split)
		if (!(alTruthy(xaAirRaRematAnyRipP(ks, defs)))) {
			return split
		} else {
			blocks := xaAirFnBlocks(airFn)
			nb := alLen(blocks)
			bi0 := xaAirFnBlkidx(airFn)
			bmap := func() any { if (mapp(bi0) && (alLen(bi0) == nb)) { return bi0 }; return xaAirRaBridgeBlkMapLoop(blocks, 0, nb, map[any]any{}) }()
			if alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, bmap)) {
				return xaAirRaRematDropRips(ks, defs, split)
			} else {
				return xaAirRaRematPruneRipUses(
					ks,
					defs,
					xaAirRaRematCntBlks(blocks, 0, nb, split, map[any]any{}),
					3,
					split,
				)
			}
		}
	}
}

// True when `op dsts args` is a spilled-only rematerializable `i64` constant `(l.add (i K) (i 0))` (any 64-bit `K` on
// x86-64 via single-insn `mov`/`movabs`; 16-bit single-insn `movz`/`movn` range on AArch64).
func xaAirRaRematI64P(op any, dsts any, args any, tname any) any {
	return alAnd(
		alEqual(op, "l.add"),
		func() any {
			return alAnd(
				pairp(dsts),
				func() any {
					return alAnd(
						(alTail(dsts) == nil),
						func() any {
							return alAnd(
								alEqual(alStr(nth(1, alHead(dsts))), "i64"),
								func() any {
									return alAnd(
										pairp(args),
										func() any {
											return alAnd(
												pairp(alTail(args)),
												func() any {
													return alAnd(
														(alTail(alTail(args)) == nil),
														func() any {
															return alAnd(
																pairp(alHead(args)),
																func() any {
																	return alAnd(
																		alEq(alHead(alHead(args)), alSym("imm-i")),
																		func() any {
																			return alAnd(
																				pairp(alTail(alHead(args))),
																				func() any {
																					return alAnd(
																						pairp(nth(1, args)),
																						func() any {
																							return alAnd(
																								alEq(alHead(nth(1, args)), alSym("imm-i")),
																								func() any {
																									return alAnd(
																										pairp(alTail(nth(1, args))),
																										func() any {
																											return alAnd(
																												alEqual(nth(1, nth(1, args)), 0),
																												func() any {
																													return func() any {
																														k := nth(1, alHead(args))
																														return (numberp(k) && (!f64p(k)) && (alEqual(tname, "x86-64") || ((k >= -65536) && (k < 65536))))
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

// True when `ins` is a wide 64-bit `i64` constant (needs 10-byte `movabs` on x86-64).
// local
func xaAirRaRematWideI64P(ins any) any {
	return alAnd(
		(!(ins == nil)),
		func() any {
			return alAnd(
				alEqual(alStr(xaAirInstOp(ins)), "l.add"),
				func() any {
					return func() any {
						args := xaAirInstArgs(ins)
						return alAnd(
							pairp(args),
							func() any {
								return alAnd(
									pairp(alHead(args)),
									func() any {
										return alAnd(
											alEq(alHead(alHead(args)), alSym("imm-i")),
											func() any {
												return func() any {
													k := nth(1, alHead(args))
													return ((k < -2147483648) || (k >= 2147483648))
												}()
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
}

// Drops wide 64-bit `i64` constants with more than `max-uses` uses from `split` to avoid code bloat.
// local
func xaAirRaRematPruneWideI64(ks any, defs any, cnts any, maxUses int64, split any) any {
	if (ks == nil) {
		return split
	} else if (alTruthy(xaAirRaRematWideI64P(alGet(defs, alHead(ks)))) &&
		alTruthy(func() any {
			c := alGet(cnts, alHead(ks))
			return ((!(c == nil)) && (c > maxUses))
		}())) {
		return xaAirRaRematPruneWideI64(alTail(ks), defs, cnts, maxUses, alDel(split, alHead(ks)))
	} else {
		return xaAirRaRematPruneWideI64(alTail(ks), defs, cnts, maxUses, split)
	}
}

// True when any key of `ks` maps in `defs` to a wide 64-bit `i64` constant.
// local
func xaAirRaRematAnyWideI64P(ks any, defs any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaAirRaRematWideI64P(alGet(defs, alHead(ks)))) {
		return true
	} else {
		return xaAirRaRematAnyWideI64P(alTail(ks), defs)
	}
}

// Prunes high-fanout wide 64-bit `i64` constants (> 8 uses) from spill-driven rematerialization set `split`.
func xaAirRaRematFilterI64(blocks any, nb int64, defs any, split any) any {
	ks := mapKeys(split)
	if (!(alTruthy(xaAirRaRematAnyWideI64P(ks, defs)))) {
		return split
	} else {
		return xaAirRaRematPruneWideI64(
			ks,
			defs,
			xaAirRaRematCntBlks(blocks, 0, nb, split, map[any]any{}),
			8,
			split,
		)
	}
}

// Builds a map `vid -> t` for intervals in `ivs` that cross a call or safepoint.
// local
func xaAirRaRvbCrossMap(ivs any, m any) any {
	if (ivs == nil) {
		return m
	} else {
		iv := alHead(ivs)
		return xaAirRaRvbCrossMap(
			alTail(ivs),
			func() any { if alTruthy(xaAirRaIvCrossesAnyP(iv)) { return alPut(m, alVecRef(iv, 0), true) }; return m }(),
		)
	}
}

// Collects x86-64 GPR-resident `val` regs (`rm`), `i64` GPR/crossing-`'spill` locs (`vloc`), and whether any `i64` spilled.
// local
func xaAirRaRvbLocs(vregs any, i int64, n int64, locMap any, cm any, rm any, vloc any, i64sp any) any {
	if (i >= n) {
		return []any{rm, vloc, i64sp}
	} else {
		vr := alVecRef(vregs, i)
		vid := alVecRef(vr, 0)
		rep := alVecRef(vr, 2)
		nm := alVecRef(vr, 1)
		loc := alGet(locMap, vid)
		sp := alAnd(alEqual(rep, "i64"), func() any { return xaAirRaAnySlotP(loc) })
		return xaAirRaRvbLocs(
			vregs,
			alWrap((i + 1)),
			n,
			locMap,
			cm,
			func() any { if (alEqual(rep, "val") && stringp(loc)) { return alPut(rm, nm, loc) }; return rm }(),
			func() any {
				if (alEqual(rep, "i64") && stringp(loc)) {
					return alPut(vloc, nm, loc)
				} else if (alTruthy(sp) && alHas(cm, vid)) {
					return alPut(vloc, nm, alSym("spill"))
				} else {
					return vloc
				}
			}(),
			alOr(i64sp, func() any { return sp }),
		)
	}
}

// Scans block `b`'s instructions for `(l.val.bits fix_var)` copies (root-split GPR or spilled `i64`), nil on arena ops.
// local
func xaAirRaRvbScanInsts(insts any, i int64, n int64, b int64, valtbl any, rm any, vloc any, defs any, bad any, vbd any, dup any) any {
	if (i >= n) {
		return alCons(vbd, dup)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit")) {
			return nil
		} else {
			ds := xaAirInstDsts(ins)
			as := xaAirInstArgs(ins)
			hit := alAnd(
				alEqual(op, "l.val.bits"),
				func() any {
					return alAnd(
						pairp(ds),
						func() any {
							return alAnd(
								(alTail(ds) == nil),
								func() any {
									return alAnd(
										alEqual(alStr(nth(1, alHead(ds))), "i64"),
										func() any {
											return alAnd(
												pairp(as),
												func() any {
													return alAnd(
														(alTail(as) == nil),
														func() any {
															return alAnd(
																pairp(alHead(as)),
																func() any {
																	return alAnd(
																		alEq(alHead(alHead(as)), alSym("var")),
																		func() any {
																			return func() any {
																				y := nth(0, alHead(ds))
																				x := nth(1, alHead(as))
																				ly := alGet(vloc, y)
																				rx := alGet(rm, x)
																				rt := (alEqual(rx, "rbx") || alEqual(rx, "r14") || alEqual(rx, "r15"))
																				ent := func() any { if (rx == nil) { return nil }; return xaAirVValEntry(x, valtbl) }()
																				return alAnd(
																					(!(rx == nil)),
																					func() any {
																						return alAnd(
																							(!(ly == nil)),
																							func() any {
																								return alAnd(
																									alOr(
																										alEq(ly, alSym("spill")),
																										func() any {
																											return alAnd(rt, func() any { return (!(alEqual(ly, rx))) })
																										},
																									),
																									func() any {
																										return alAnd(
																											(!(alHas(defs, x))),
																											func() any {
																												return alAnd(
																													(!(alHas(defs, y))),
																													func() any {
																														return alAnd(
																															(!(alHas(bad, y))),
																															func() any {
																																return alAnd((!(ent == nil)), func() any { return xaAirVHasFactP(nth(2, ent), "fix") })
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
										},
									)
								},
							)
						},
					)
				},
			)
			if (!alTruthy(hit)) {
				return xaAirRaRvbScanInsts(insts, alWrap((i + 1)), n, b, valtbl, rm, vloc, defs, bad, vbd, dup)
			} else {
				y := nth(0, alHead(ds))
				return xaAirRaRvbScanInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					valtbl,
					rm,
					vloc,
					defs,
					bad,
					func() any {
						if alHas(dup, y) {
							return vbd
						} else if alHas(vbd, y) {
							return alDel(vbd, y)
						} else {
							return alPut(vbd, y, alCons(b, ins))
						}
					}(),
					func() any { if alHas(vbd, y) { return alPut(dup, y, true) }; return dup }(),
				)
			}
		}
	}
}

// Scans blocks `b..nb` for GPR-resident `(l.val.bits fix_var)` copies, returning nil if any block uses arenas.
// local
func xaAirRaRvbScanBlks(blocks any, b int64, nb int64, valtbl any, rm any, vloc any, defs any, bad any, vbd any, dup any) any {
	if (b >= nb) {
		return vbd
	} else {
		is := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirRaRvbScanInsts(is, 0, alLen(is), b, valtbl, rm, vloc, defs, bad, vbd, dup)
		if (r == nil) {
			return nil
		} else {
			return xaAirRaRvbScanBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				rm,
				vloc,
				defs,
				bad,
				alHead(r),
				alTail(r),
			)
		}
	}
}

// Updates `(count . cross-blk-p)` in `uc` for uses in `vns` inside block `b`.
// local
func xaAirRaRvbBump(vns any, b int64, vbd any, uc any) any {
	if (vns == nil) {
		return uc
	} else {
		vn := alHead(vns)
		return xaAirRaRvbBump(
			alTail(vns),
			b,
			vbd,
			func() any {
				if (!(alHas(vbd, vn))) {
					return uc
				} else {
					cur := alGet(uc, vn)
					xb := (!(b == alHead(alGet(vbd, vn))))
					return alPut(uc, vn, func() any { if (cur == nil) { return alCons(1, xb) }; return alCons(alWrap((alHead(cur) + 1)), alOr(alTail(cur), func() any { return xb })) }())
				}
			}(),
		)
	}
}

// Counts uses and cross-block flag for `vbd` across `insts[i..n)` of block `b`.
// local
func xaAirRaRvbCntInsts(insts any, i int64, n int64, b int64, vbd any, uc any) any {
	if (i >= n) {
		return uc
	} else {
		return xaAirRaRvbCntInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			vbd,
			xaAirRaRvbBump(xaAirRaRematAllVars(xaAirInstArgs(alVecRef(insts, i)), nil), b, vbd, uc),
		)
	}
}

// Counts uses and cross-block flag for `vbd` across blocks `b..nb`.
// local
func xaAirRaRvbCntBlks(blocks any, b int64, nb int64, vbd any, uc any) any {
	if (b >= nb) {
		return uc
	} else {
		blk := alVecRef(blocks, b)
		is := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		u1 := xaAirRaRvbCntInsts(is, 0, alLen(is), b, vbd, uc)
		return xaAirRaRvbCntBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vbd,
			func() any { if (tm == nil) { return u1 }; return xaAirRaRvbBump(xaAirRaRematAllVars(xaAirTermArgs(tm), nil), b, vbd, u1) }(),
		)
	}
}

// Returns the list of cross-block `l.val.bits` candidate names from `ks` with 1..6 uses.
// local
func xaAirRaRvbPick(ks any, vbd any, uc any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		c := alGet(uc, k)
		return xaAirRaRvbPick(
			alTail(ks),
			vbd,
			uc,
			func() any { if ((!(c == nil)) && alTruthy(alTail(c)) && (alHead(c) <= 6)) { return alCons(k, acc) }; return acc }(),
		)
	}
}

// Installs picked `l.val.bits` candidates into `(defs . split)`.
// local
func xaAirRaRvbInstall(ks any, vbd any, defs any, split any) any {
	if (ks == nil) {
		return alCons(defs, split)
	} else {
		k := alHead(ks)
		return xaAirRaRvbInstall(alTail(ks), vbd, alPut(defs, k, alTail(alGet(vbd, k))), alPut(split, k, true))
	}
}

// On x86-64 `i64`-spilling arena-free loops, rematerializes cross-block `(l.val.bits fix_var)` copies that either
// hold a duplicate scratch GPR beside a root-GPR `val` or spill across a call/safepoint while their `val` is in a GPR.
func xaAirRaRematVbX64(blocks any, nb int64, valtbl any, vregs any, raRes any, defs any, bad any, split0 any) any {
	ivinfo := xaAirRaResIvinfo(raRes)
	cm := func() any { if (ivinfo == nil) { return map[any]any{} }; return xaAirRaRvbCrossMap(xaAirRaIvinfoIvs(ivinfo), map[any]any{}) }()
	ls := xaAirRaRvbLocs(
		vregs,
		0,
		alLen(vregs),
		xaAirRaResLocMap(raRes),
		cm,
		map[any]any{},
		map[any]any{},
		nil,
	)
	rm := nth(0, ls)
	vloc := nth(1, ls)
	i64sp := nth(2, ls)
	if ((!alTruthy(i64sp)) || (alLen(rm) == 0)) {
		return alCons(defs, split0)
	} else {
		vbd := xaAirRaRvbScanBlks(blocks, 0, nb, valtbl, rm, vloc, defs, bad, map[any]any{}, map[any]any{})
		if ((vbd == nil) || (alLen(vbd) == 0)) {
			return alCons(defs, split0)
		} else {
			uc := xaAirRaRvbCntBlks(blocks, 0, nb, vbd, map[any]any{})
			picked := xaAirRaRvbPick(mapKeys(vbd), vbd, uc, nil)
			if (picked == nil) {
				return alCons(defs, split0)
			} else {
				return xaAirRaRvbInstall(picked, vbd, defs, split0)
			}
		}
	}
}

// End position of the last non-cold block in `ord`, or -1 when `blk-spans` is nil or every block is cold.
func xaAirRaHotEnd(ord any, blks any, blkSpans any, hi int64) int64 {
	if ((ord == nil) || (blkSpans == nil)) {
		return hi
	} else if alTruthy(alVecRef(alVecRef(blks, alHead(ord)), 2)) {
		return xaAirRaHotEnd(alTail(ord), blks, blkSpans, hi)
	} else {
		sp := alGet(blkSpans, alHead(ord))
		return xaAirRaHotEnd(
			alTail(ord),
			blks,
			blkSpans,
			func() any { if (sp == nil) { return hi }; return xaAirRaMax2(hi, alTail(sp)) }(),
		)
	}
}

// Core lookahead walk for `xa-air-ra-lx-chain-partner`, restricting non-crossing multi-hop edge-copy chains to caller-saved.
// local
func xaAirRaLxChainPartnerCore(iv any, vid any, eligible any, active any, rs any, s any, locMap any, idxM any, cx any) any {
	ch := alVecRef(cx, 16)
	eo := alVecRef(cx, 17)
	qCh := alGet(ch, vid)
	r0 := func() any {
		if (qCh == nil) {
			return -1
		} else {
			return xaAirRaChainWalk(
				qCh,
				nil,
				[]any{vid},
				12,
				ch,
				eo,
				alVecRef(cx, 14),
				eligible,
				active,
				rs,
				s,
				locMap,
				idxM,
			)
		}
	}()
	if (r0 >= 0) {
		return r0
	} else {
		qEo := alGet(eo, vid)
		eElig := func() any { if alTruthy(xaAirRaIvCrossesAnyP(iv)) { return eligible }; return (eligible & alVecRef(cx, 10)) }()
		if ((eElig == 0) || (qEo == nil)) {
			return -1
		} else {
			return xaAirRaChainWalk(
				qEo,
				nil,
				[]any{vid},
				12,
				ch,
				eo,
				alVecRef(cx, 14),
				eElig,
				active,
				rs,
				s,
				locMap,
				idxM,
			)
		}
	}
}

// Stably partitions one contiguous same-start run (`s >= 0`) so intervals with outgoing edge-copy partners come first.
// local
func xaAirRaPrioRun(xs any, s int64, hi any, lo any) any {
	if (pairp(xs) && (alVecRef(alHead(xs), 2) == s)) {
		iv := alHead(xs)
		if (!(xaAirRaIvEout(iv) == nil)) {
			return xaAirRaPrioRun(alTail(xs), s, alCons(iv, hi), lo)
		} else {
			return xaAirRaPrioRun(alTail(xs), s, hi, alCons(iv, lo))
		}
	} else {
		return alCons(xaRevPrepend(hi, reverse(lo)), xs)
	}
}

// Reorders ties at equal start positions (`s >= 0`) so partnered block params allocate before un-partnered siblings.
func xaAirRaPrioSameStart(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((alTail(xs) == nil) ||
		(alVecRef(alHead(xs), 2) < 0) ||
		(!(alVecRef(alHead(xs), 2) == alVecRef(alHead(alTail(xs)), 2)))) {
		return xaAirRaPrioSameStart(alTail(xs), alCons(alHead(xs), acc))
	} else {
		pr := xaAirRaPrioRun(xs, alVecRef(alHead(xs), 2), nil, nil)
		return xaAirRaPrioSameStart(alTail(pr), xaRevPrepend(alHead(pr), acc))
	}
}

// Total active positions in ascending closed ranges `rs` at or after `from-s`.
func xaAirRaRangesLenFrom(rs any, fromS int64, acc int64) int64 {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		hi := alTail(r)
		if (hi < fromS) {
			return xaAirRaRangesLenFrom(alTail(rs), fromS, acc)
		} else {
			lo := func() any { if (alHead(r) < fromS) { return fromS }; return alHead(r) }()
			return xaAirRaRangesLenFrom(alTail(rs), fromS, alWrap((acc + alWrap((alWrap((hi - lo)) + 1)))))
		}
	}
}

// Smoothed spill density `w * 1024 / (16 + max(0, rlen))` over active register-time `rlen`.
func xaAirRaDensityLen(w int64, rlen int64) int64 {
	if (w <= 0) {
		return 0
	} else {
		return alWrap(alDiv(alWrap((w * 1024)), func() any { if (rlen > 0) { return alWrap((16 + rlen)) }; return 16 }()))
	}
}

// Eviction density of lone conflict `ent` over remaining hot active time from `s` (clamped at `hot-end`), or -1 when
// too valuable: cold non-loop raw-int non-ptr victims (`w < 100`) yield to loop-live intervals (`iv-w >= 100`) by
// density `ow`; cheaper victims evict on lower density; heavier ones need >= 32x range & < 0.25x density.
func xaAirRaEvictOneW(ent any, s int64, hotEnd int64, ivLen int64, ivD int64, ivW int64, weightM any) int64 {
	other := alTail(alTail(ent))
	w := xaAirRaIvWeight(alVecRef(other, 0), weightM)
	olen := xaAirRaRangesLenHot(alHead(alTail(ent)), s, hotEnd)
	ow := xaAirRaDensityLen(w, olen)
	if ((w < 100) &&
		(ivW >= 100) &&
		alEq(xaAirRaRepKind(alVecRef(other, 1)), alSym("raw-int")) &&
		(!(alEqual(alVecRef(other, 1), "ptr"))) &&
		(!((alLen(other) > 4) && alTruthy(alVecRef(other, 4))))) {
		return ow
	} else if ((w < ivW) && ((ow < ivD) || ((olen >= ivLen) && (ow <= ivD)))) {
		return ow
	} else if ((w <= alWrap((ivW * 2))) && (olen >= alWrap((ivLen * 32))) && (alWrap((ow * 4)) < ivD)) {
		return ow
	} else {
		return -1
	}
}

// Direct unit checks for fused-b1 zeroing, pwf_ ordering, x86-64 l.add const decay, and 32x/0.25x eviction bounds.
func xaAirRaWeightEvictSelftest() any {
	m0 := []any{
		[]any{"l.add", nil, []any{[]any{alSym("def"), 0, alSym("any")}}, nil, 0},
		[]any{
			"l.ult",
			[]any{[]any{alSym("use"), 0, alSym("any")}},
			[]any{[]any{alSym("def"), 1, alSym("any")}},
			nil,
			0,
		},
		[]any{"br", []any{[]any{alSym("use"), 1, alSym("any")}}, nil, nil, 0},
	}
	m1 := []any{
		[]any{
			"l.add",
			[]any{[]any{alSym("use"), 0, alSym("any")}, []any{alSym("use"), 2, alSym("any")}},
			[]any{[]any{alSym("def"), 3, alSym("any")}},
			nil,
			0,
		},
	}
	m2 := []any{
		[]any{
			"l.add",
			[]any{
				[]any{alSym("use"), 2, alSym("any")},
				[]any{alSym("use"), 2, alSym("any")},
				[]any{alSym("use"), 2, alSym("any")},
				[]any{alSym("use"), 2, alSym("any")},
			},
			nil,
			nil,
			0,
		},
		[]any{
			"l.eq",
			[]any{[]any{alSym("use"), 0, alSym("any")}},
			[]any{[]any{alSym("def"), 2, alSym("any")}},
			nil,
			0,
		},
		[]any{"br", []any{[]any{alSym("use"), 2, alSym("any")}}, nil, nil, 0},
	}
	blks := []any{
		[]any{0, "e", nil, nil, m0, []any{1}, nil, nil},
		[]any{1, "l", nil, nil, m1, []any{1, 2}, nil, nil},
		[]any{2, "x", nil, nil, m2, nil, nil, nil},
	}
	vrs := []any{
		[]any{0, "c0", "i64"},
		[]any{1, "b0", "b1"},
		[]any{2, "pwf_0", "b1"},
		[]any{3, "t", "i64"},
	}
	wx := xaAirRaComputeWeightsTgt([]any{0, 1, 2}, blks, vrs, []any{alSym("ra-target"), "x86-64"})
	wa := xaAirRaComputeWeights([]any{0, 1, 2}, blks, vrs)
	wm300 := alPut(map[any]any{}, 0, 300)
	wm500 := alPut(map[any]any{}, 0, 500)
	e200 := alCons(209, alCons([]any{alCons(10, 209)}, []any{0, "i64", 10, 209}))
	e400 := alCons(409, alCons([]any{alCons(10, 409)}, []any{0, "i64", 10, 409}))
	return []any{
		(alVecRef(wx, 0) == 8),
		(alVecRef(wa, 0) == 130),
		(alVecRef(wx, 1) == 0),
		(alVecRef(wa, 1) == 0),
		(alVecRef(wx, 2) == 20),
		(xaAirRaEvictOneW(e200, 10, 500, 10, 7876, 200, wm300) == -1),
		(xaAirRaEvictOneW(e400, 10, 500, 10, 7876, 200, wm300) == 738),
		(xaAirRaEvictOneW(e400, 10, 500, 10, 7876, 200, wm500) == -1),
		(xaAirRaEvictOneW(e400, 10, 500, 10, 2000, 200, wm300) == -1),
	}
}

