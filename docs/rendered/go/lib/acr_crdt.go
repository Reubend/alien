// [Alien pure view (go) | 107 fns, 8 structs | 0 effectful]
package acr_crdt

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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

// module acr_crdt

// export: gcounter, pncounter, lwwregister, orset, mventry, mvregister, crdtval, crdtgcounter, crdtpncounter, crdtlww, crdtorset, crdtmvreg, gcounter-new, gcounter-inc, gcounter-value, gcounter-merge, gcounter-encode, gcounter-decode, pncounter-new, pncounter-inc, pncounter-dec, pncounter-value, pncounter-merge, pncounter-encode, pncounter-decode, lww-new, lww-set, lww-get, lww-ts, lww-replica, lww-merge, lww-encode, lww-decode, orset-new, orset-add, orset-remove, orset-contains, orset-elements, orset-merge, orset-encode, orset-decode, mvreg-new, mvreg-set, mvreg-get, mvreg-merge, mvreg-encode, mvreg-decode, crdt-tag-rank, crdt-same-variant, crdt-merge, crdt-encode, crdt-decode, crdt-fx-cap, crdt-mv-max-entries

// Grow-only counter mapping replica id to its non-negative local count.
type GCounter struct {
	Counts map[string]int64
}

func makeGcounter(counts map[string]int64) GCounter {
	return GCounter{Counts: counts}
}

// Positive-negative counter represented as a pair of grow-only counters.
type PNCounter struct {
	Pos GCounter
	Neg GCounter
}

func makePncounter(pos GCounter, neg GCounter) PNCounter {
	return PNCounter{Pos: pos, Neg: neg}
}

// Last-write-wins register carrying a string value, timestamp, and replica id.
type LWWRegister struct {
	Val string
	Ts int64
	Replica string
}

func makeLwwregister(val string, ts int64, replica string) LWWRegister {
	return LWWRegister{Val: val, Ts: ts, Replica: replica}
}

// Observed-remove add-wins set: per-element dot sets, tombstoned dots, and per-replica dot clocks.
type ORSet struct {
	Adds map[string]map[string]bool
	Tombstones map[string]bool
	Clocks map[string]int64
}

func makeOrset(adds map[string]map[string]bool, tombstones map[string]bool, clocks map[string]int64) ORSet {
	return ORSet{Adds: adds, Tombstones: tombstones, Clocks: clocks}
}

// Single causally-tagged value entry inside a multi-value register.
type MVEntry struct {
	Vc map[string]int64
	Val string
}

func makeMventry(vc map[string]int64, val string) MVEntry {
	return MVEntry{Vc: vc, Val: val}
}

// Multi-value register holding all mutually concurrent (vector-clock, value) entries.
type MVRegister struct {
	Entries []MVEntry
}

func makeMvregister(entries []MVEntry) MVRegister {
	return MVRegister{Entries: entries}
}

// Tagged CRDT envelope for uniform wire transport and SWIM anti-entropy gossip.
type CrdtVal interface {
	isCrdtVal()
}

type CrdtGCounter struct {
	Gc GCounter
}

func (CrdtGCounter) isCrdtVal() {}

type CrdtPNCounter struct {
	Pn PNCounter
}

func (CrdtPNCounter) isCrdtVal() {}

type CrdtLWW struct {
	Reg LWWRegister
}

func (CrdtLWW) isCrdtVal() {}

type CrdtORSet struct {
	Os ORSet
}

func (CrdtORSet) isCrdtVal() {}

type CrdtMVReg struct {
	Mv MVRegister
}

func (CrdtMVReg) isCrdtVal() {}

// Compare two strings bytewise starting at index i; returns t iff a < b.
// local
func strLtAt(a string, b string, i int64, la int64, lb int64) bool {
	if ((i == la) && (i == lb)) {
		return nil
	} else if (i == la) {
		return true
	} else if (i == lb) {
		return nil
	} else {
		ba := alAt(a, i)
		bb := alAt(b, i)
		if (ba < bb) {
			return true
		} else if (ba > bb) {
			return nil
		} else {
			return strLtAt(a, b, alWrap((i + 1)), la, lb)
		}
	}
}

// Strict lexicographic bytewise less-than on strings.
// local
func strLt(a string, b string) bool {
	return strLtAt(a, b, 0, alLen(a), alLen(b))
}

// Return the maximum of two fixnums.
// local
func fxMax(a int64, b int64) int64 {
	if (a > b) {
		return a
	} else {
		return b
	}
}

// Largest non-negative 61-bit fixnum: every counter, clock, seq and wire integer is bounded by it.
func crdtFxCap() int64 {
	return 1152921504606846975
}

// Maximum number of concurrent MV-Register entries admitted from the wire (bounds quadratic merge work).
func crdtMvMaxEntries() int64 {
	return 1024
}

// Maximum total vector-clock components across all entries of one wire MV-Register (bounds O(N^2 * K) DoS).
// local
func crdtMvMaxVcEntries() int64 {
	return 65536
}

// Saturating addition of two non-negative fixnums, clamped at crdt-fx-cap instead of wrapping negative.
// local
func satAdd(a int64, b int64) int64 {
	if (b > alWrap((crdtFxCap() - a))) {
		return crdtFxCap()
	} else {
		return alWrap((a + b))
	}
}

// Reverse-append a list of strings onto a tail list.
// local
func revAppendStr(xs []string, tail []string) []string {
	if (xs == nil) {
		return tail
	} else {
		return revAppendStr(alTail(xs), alCons(alHead(xs), tail))
	}
}

// Merge two ascending lists of strings in O(n) time and O(1) stack.
// local
func mergeStrLists(a []string, b []string, acc []string) []string {
	if (a == nil) {
		return revAppendStr(acc, b)
	} else if (b == nil) {
		return revAppendStr(acc, a)
	} else if alTruthy(strLt(alHead(b), alHead(a))) {
		return mergeStrLists(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return mergeStrLists(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Wrap each string in a singleton run for bottom-up merge sort.
// local
func msortStrInit(xs []string, acc [][]string) [][]string {
	if (xs == nil) {
		return acc
	} else {
		return msortStrInit(alTail(xs), alCons([]any{alHead(xs)}, acc))
	}
}

// Perform one pairwise merge pass over sorted string runs.
// local
func msortStrPass(runs [][]string, acc [][]string) [][]string {
	if (runs == nil) {
		return acc
	} else if (alTail(runs) == nil) {
		return alCons(alHead(runs), acc)
	} else {
		return msortStrPass(
			alTail(alTail(runs)),
			alCons(mergeStrLists(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Repeatedly merge string runs until a single sorted list remains.
// local
func msortStrAll(runs [][]string) []string {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return msortStrAll(msortStrPass(runs, nil))
	}
}

// Sort a list of strings in ascending bytewise order.
// local
func sortStrings(xs []string) []string {
	return msortStrAll(msortStrInit(xs, nil))
}

// Join a reversed list of string chunks into one string in O(N) total time via bytes-concat.
// local
func joinChunks(chunks []string, acc string) string {
	if (alLen(acc) == 0) {
		return bytesConcat(reverse(chunks))
	} else {
		return bytesConcat(reverse(alCons(acc, chunks)))
	}
}

// Pointwise maximum merge of keys from ks in src into dst (keeping only positive entries).
// local
func mergeI64MapKeys(ks []string, src map[string]int64, dst map[string]int64) map[string]int64 {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		sv := alMapGetOr(src, k, 0)
		dv := alMapGetOr(dst, k, 0)
		mv := fxMax(sv, dv)
		return mergeI64MapKeys(
			alTail(ks),
			src,
			func() any { if (mv > 0) { return alPut(dst, k, mv) }; return dst }(),
		)
	}
}

// Pointwise maximum of two non-negative (map str i64) maps.
// local
func mergeI64Maps(a map[string]int64, b map[string]int64) map[string]int64 {
	return mergeI64MapKeys(mapKeys(b), b, mergeI64MapKeys(mapKeys(a), a, map[any]any{}))
}

// Union keys ks into a (map str bool) set.
// local
func unionBoolKeys(ks []string, dst map[string]bool) map[string]bool {
	if (ks == nil) {
		return dst
	} else {
		return unionBoolKeys(alTail(ks), alPut(dst, alHead(ks), true))
	}
}

// Union two (map str bool) sets.
// local
func unionBoolMaps(a map[string]bool, b map[string]bool) map[string]bool {
	return unionBoolKeys(mapKeys(b), unionBoolKeys(mapKeys(a), map[any]any{}))
}

// Create an empty grow-only counter with zero count for all replicas.
func gcounterNew() GCounter {
	return makeGcounter(map[any]any{})
}

// Increment replica's counter slot by delta, saturating at crdt-fx-cap (non-positive deltas are ignored).
func gcounterInc(gc GCounter, replica string, delta int64) GCounter {
	if (delta <= 0) {
		return gc
	} else {
		m := gcounterCounts(gc)
		cur := alMapGetOr(m, replica, 0)
		return makeGcounter(alPut(m, replica, satAdd(cur, delta)))
	}
}

// Saturating sum of all values in a counter map over its key list.
// local
func sumCountsLoop(ks []string, m map[string]int64, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		return sumCountsLoop(alTail(ks), m, satAdd(acc, alMapGetOr(m, alHead(ks), 0)))
	}
}

// Return the total value of a grow-only counter across all replicas (saturating at crdt-fx-cap).
func gcounterValue(gc GCounter) int64 {
	m := gcounterCounts(gc)
	return sumCountsLoop(mapKeys(m), m, 0)
}

// Semilattice join of two grow-only counters via pointwise maximum.
func gcounterMerge(a GCounter, b GCounter) GCounter {
	return makeGcounter(mergeI64Maps(gcounterCounts(a), gcounterCounts(b)))
}

// Create an empty positive-negative counter with value 0.
func pncounterNew() PNCounter {
	return makePncounter(gcounterNew(), gcounterNew())
}

// Increment replica's positive counter by delta (non-positive deltas are ignored).
func pncounterInc(pn PNCounter, replica string, delta int64) PNCounter {
	return makePncounter(gcounterInc(pncounterPos(pn), replica, delta), pncounterNeg(pn))
}

// Increment replica's negative counter by delta (non-positive deltas are ignored).
func pncounterDec(pn PNCounter, replica string, delta int64) PNCounter {
	return makePncounter(pncounterPos(pn), gcounterInc(pncounterNeg(pn), replica, delta))
}

// Return the signed net value (pos - neg) of a PN-Counter.
func pncounterValue(pn PNCounter) int64 {
	return alWrap((gcounterValue(pncounterPos(pn)) - gcounterValue(pncounterNeg(pn))))
}

// Semilattice join of two PN-Counters by merging pos and neg G-Counters independently.
func pncounterMerge(a PNCounter, b PNCounter) PNCounter {
	return makePncounter(
		gcounterMerge(pncounterPos(a), pncounterPos(b)),
		gcounterMerge(pncounterNeg(a), pncounterNeg(b)),
	)
}

// Create a new LWW-Register with initial value, timestamp, and replica id.
func lwwNew(val string, ts int64, replica string) LWWRegister {
	return makeLwwregister(val, ts, replica)
}

// Strict total order on LWWRegister: (ts, replica, val) lexicographically.
// local
func lwwLt(a LWWRegister, b LWWRegister) bool {
	ta := lwwregisterTs(a)
	tb := lwwregisterTs(b)
	if (ta < tb) {
		return true
	} else if (ta > tb) {
		return nil
	} else {
		ra := lwwregisterReplica(a)
		rb := lwwregisterReplica(b)
		if alTruthy(strLt(ra, rb)) {
			return true
		} else if alTruthy(strLt(rb, ra)) {
			return nil
		} else {
			return strLt(lwwregisterVal(a), lwwregisterVal(b))
		}
	}
}

// Semilattice join of two LWW-Registers using deterministic (ts, replica, val) ordering.
func lwwMerge(a LWWRegister, b LWWRegister) LWWRegister {
	if alTruthy(lwwLt(a, b)) {
		return b
	} else {
		return a
	}
}

// Monotonically update an LWW-Register by merging with a candidate (val, ts, replica) write.
func lwwSet(reg LWWRegister, val string, ts int64, replica string) LWWRegister {
	return lwwMerge(reg, makeLwwregister(val, ts, replica))
}

// Read the current string value stored in an LWW-Register.
func lwwGet(reg LWWRegister) string {
	return lwwregisterVal(reg)
}

// Read the winning timestamp stored in an LWW-Register.
func lwwTs(reg LWWRegister) int64 {
	return lwwregisterTs(reg)
}

// Read the winning replica id stored in an LWW-Register.
func lwwReplica(reg LWWRegister) string {
	return lwwregisterReplica(reg)
}

// Create an empty observed-remove set.
func orsetNew() ORSet {
	return makeOrset(map[any]any{}, map[any]any{}, map[any]any{})
}

// Format a collision-free length-prefixed dot tag "(replica, seq)".
// local
func makeDot(replica string, seq int64) string {
	return alCat(alStr(alLen(replica)), ":", replica, ":", alStr(seq))
}

// Add elem to the OR-Set from replica, minting a fresh (replica, clocks[replica] + 1) dot.
// The decoder guarantees every dot is <= its replica clock, so the minted dot is fresh; a
// replica whose clock reached crdt-fx-cap cannot mint and the state is returned unchanged.
func orsetAdd(s ORSet, replica string, elem string) ORSet {
	clocks := orsetClocks(s)
	curSeq := alMapGetOr(clocks, replica, 0)
	if (curSeq >= crdtFxCap()) {
		return s
	} else {
		nextSeq := alWrap((1 + curSeq))
		dot := makeDot(replica, nextSeq)
		adds := orsetAdds(s)
		curDots := alMapGetOr(adds, elem, map[any]any{})
		newDots := alPut(curDots, dot, true)
		return makeOrset(alPut(adds, elem, newDots), orsetTombstones(s), alPut(clocks, replica, nextSeq))
	}
}

// Remove elem from the OR-Set by tombstoning all currently observed dots of elem.
func orsetRemove(s ORSet, elem string) ORSet {
	adds := orsetAdds(s)
	if alHas(adds, elem) {
		edots := alGet(adds, elem)
		newTombs := unionBoolMaps(orsetTombstones(s), edots)
		return makeOrset(adds, newTombs, orsetClocks(s))
	} else {
		return s
	}
}

// Return t iff at least one dot in ds is absent from tombstones.
// local
func anyLiveDot(ds []string, tombs map[string]bool) bool {
	if (ds == nil) {
		return nil
	} else if (!(alHas(tombs, alHead(ds)))) {
		return true
	} else {
		return anyLiveDot(alTail(ds), tombs)
	}
}

// Return t iff elem is currently present (has at least one non-tombstoned dot).
func orsetContains(s ORSet, elem string) bool {
	adds := orsetAdds(s)
	if alHas(adds, elem) {
		return anyLiveDot(mapKeys(alGet(adds, elem)), orsetTombstones(s))
	} else {
		panic("non-exhaustive")
	}
}

// Collect all elements in ks that have at least one live dot.
// local
func collectLiveElems(ks []string, adds map[string]map[string]bool, tombs map[string]bool, acc []string) []string {
	if (ks == nil) {
		return acc
	} else {
		e := alHead(ks)
		edots := adds[e]
		return collectLiveElems(
			alTail(ks),
			adds,
			tombs,
			func() any { if alTruthy(anyLiveDot(mapKeys(edots), tombs)) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// Return the sorted list of all elements currently present in the OR-Set.
func orsetElements(s ORSet) []string {
	adds := orsetAdds(s)
	return sortStrings(collectLiveElems(mapKeys(adds), adds, orsetTombstones(s), nil))
}

// Merge per-element dot sets from src into dst over keys ks.
// local
func mergeAddsKeys(ks []string, src map[string]map[string]bool, dst map[string]map[string]bool) map[string]map[string]bool {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		sdots := src[k]
		ndots := func() any { if alHas(dst, k) { return unionBoolMaps(dst[k], sdots) }; return unionBoolMaps(sdots, map[any]any{}) }()
		return mergeAddsKeys(alTail(ks), src, alPut(dst, k, ndots))
	}
}

// Semilattice join of two OR-Sets: union of adds, union of tombstones, pointwise max of clocks.
func orsetMerge(a ORSet, b ORSet) ORSet {
	adds1 := mergeAddsKeys(mapKeys(orsetAdds(a)), orsetAdds(a), map[any]any{})
	adds2 := mergeAddsKeys(mapKeys(orsetAdds(b)), orsetAdds(b), adds1)
	tombs := unionBoolMaps(orsetTombstones(a), orsetTombstones(b))
	clocks := mergeI64Maps(orsetClocks(a), orsetClocks(b))
	return makeOrset(adds2, tombs, clocks)
}

// Create an empty multi-value register with no concurrent values.
func mvregNew() MVRegister {
	return makeMvregister(nil)
}

// Compute the pointwise maximum vector clock across all entries in xs.
// local
func vcLubEntries(xs []MVEntry, acc map[string]int64) map[string]int64 {
	if (xs == nil) {
		return acc
	} else {
		return vcLubEntries(alTail(xs), mergeI64Maps(acc, mventryVc(alHead(xs))))
	}
}

// Write val from replica, advancing the least upper bound of all observed vector clocks.
// A replica whose clock component reached crdt-fx-cap cannot advance; the register is returned unchanged.
func mvregSet(reg MVRegister, replica string, val string) MVRegister {
	lub := vcLubEntries(mvregisterEntries(reg), map[any]any{})
	curC := alMapGetOr(lub, replica, 0)
	if (curC >= crdtFxCap()) {
		return reg
	} else {
		return makeMvregister([]any{makeMventry(alPut(lub, replica, alWrap((1 + curC))), val)})
	}
}

// Extract the list of values from MVEntry records.
// local
func mvExtractVals(xs []MVEntry, acc []string) []string {
	if (xs == nil) {
		return acc
	} else {
		return mvExtractVals(alTail(xs), alCons(mventryVal(alHead(xs)), acc))
	}
}

// Return the sorted list of all currently concurrent values in the MV-Register.
func mvregGet(reg MVRegister) []string {
	return sortStrings(mvExtractVals(mvregisterEntries(reg), nil))
}

// Precomputed canonical key and positive vector-clock summary for one MVEntry during normalization.
type MVPrep struct {
	Key string
	Entry MVEntry
	Vc map[string]int64
	Pairs []struct{ Head string; Tail int64 }
	Cnt int64
	Sum int64
	Pk string
	Pv int64
}

func makeMvprep(key string, entry MVEntry, vc map[string]int64, pairs []struct{ Head string; Tail int64 }, cnt int64, sum int64, pk string, pv int64) MVPrep {
	return MVPrep{Key: key, Entry: entry, Vc: vc, Pairs: pairs, Cnt: cnt, Sum: sum, Pk: pk, Pv: pv}
}

// Single-pass scan over sorted vector-clock keys building the canonical key string, positive (k . v) pairs,
// positive count, saturating sum, and peak component (pk, pv) for O(1) non-domination rejection.
// local
func prepVcLoop(ks []string, vc map[string]int64, chunks []string, pairs []struct{ Head string; Tail int64 }, cnt int64, sum int64, pk string, pv int64) (string, []struct{ Head string; Tail int64 }, int64, int64, string, int64) {
	if (ks == nil) {
		return joinChunks(chunks, ""), pairs, cnt, sum, pk, pv
	} else {
		k := alHead(ks)
		v := alMapGetOr(vc, k, 0)
		chunk := alCat(alStr(alLen(k)), ":", k, "=", alStr(v), ";")
		if (v > 0) {
			better := (v > pv)
			return prepVcLoop(
				alTail(ks),
				vc,
				alCons(chunk, chunks),
				alCons(alCons(k, v), pairs),
				alWrap((cnt + 1)),
				satAdd(sum, v),
				func() any { if alTruthy(better) { return k }; return pk }(),
				func() any { if alTruthy(better) { return v }; return pv }(),
			)
		} else {
			return prepVcLoop(alTail(ks), vc, alCons(chunk, chunks), pairs, cnt, sum, pk, pv)
		}
	}
}

// Precompute canonical key and vector-clock summary for one MVEntry once before sorting and filtering.
// local
func prepMventry(e MVEntry) MVPrep {
	vc := mventryVc(e)
	v := mventryVal(e)
	cks, pairs, cnt, sum, pk, pv := prepVcLoop(sortStrings(mapKeys(vc)), vc, nil, nil, 0, 0, "", 0)
	return makeMvprep(
		alCat(alStr(alLen(cks)), ":", cks, alStr(alLen(v)), ":", v),
		e,
		vc,
		pairs,
		cnt,
		sum,
		pk,
		pv,
	)
}

// Return t iff every positive (k . v) pair in ps has v <= b[k] (zero map-keys allocation).
// local
func prepVcLeq(ps []struct{ Head string; Tail int64 }, b map[string]int64) bool {
	if (ps == nil) {
		return true
	} else if (alTail(alHead(ps)) > alMapGetOr(b, alHead(alHead(ps)), 0)) {
		return nil
	} else {
		return prepVcLeq(alTail(ps), b)
	}
}

// Return t iff prepared entry a is strictly causally dominated by prepared entry b.
// local
func prepVcLt(a MVPrep, b MVPrep) bool {
	sa := mvprepSum(a)
	sb := mvprepSum(b)
	pv := mvprepPv(a)
	if (mvprepCnt(a) > mvprepCnt(b)) {
		return nil
	} else if (sa > sb) {
		return nil
	} else if ((sa == sb) && (sb < crdtFxCap())) {
		return nil
	} else if ((pv > 0) && (pv > alMapGetOr(mvprepVc(b), mvprepPk(a), 0))) {
		return nil
	} else if (!(alTruthy(prepVcLeq(mvprepPairs(a), mvprepVc(b))))) {
		return nil
	} else if (sa < sb) {
		return true
	} else {
		return (!(alTruthy(prepVcLeq(mvprepPairs(b), mvprepVc(a)))))
	}
}

// Return t iff prepared entry p is strictly dominated by any entry in all.
// local
func prepDominated(p MVPrep, all []MVPrep) bool {
	if (all == nil) {
		return nil
	} else if alTruthy(prepVcLt(p, alHead(all))) {
		return true
	} else {
		return prepDominated(p, alTail(all))
	}
}

// Filter prepared entries xs, keeping only entries not strictly dominated by any entry in all.
// local
func filterMaximalPrep(xs []MVPrep, all []MVPrep, acc []MVEntry) []MVEntry {
	if (xs == nil) {
		return acc
	} else {
		p := alHead(xs)
		return filterMaximalPrep(
			alTail(xs),
			all,
			func() any { if alTruthy(prepDominated(p, all)) { return acc }; return alCons(mvprepEntry(p), acc) }(),
		)
	}
}

// Reverse-append MVEntry list onto tail.
// local
func revAppendMv(xs []MVEntry, tail []MVEntry) []MVEntry {
	if (xs == nil) {
		return tail
	} else {
		return revAppendMv(alTail(xs), alCons(alHead(xs), tail))
	}
}

// Reverse-append MVPrep list onto tail.
// local
func revAppendPrep(xs []MVPrep, tail []MVPrep) []MVPrep {
	if (xs == nil) {
		return tail
	} else {
		return revAppendPrep(alTail(xs), alCons(alHead(xs), tail))
	}
}

// Append two MVEntry lists in O(1) stack via two tail-recursive reverse-appends.
// local
func appendMventries(a []MVEntry, b []MVEntry) []MVEntry {
	return revAppendMv(revAppendMv(a, nil), b)
}

// Merge two ascending MVPrep lists using precomputed canonical keys (zero key recomputation).
// local
func mergePrepLists(a []MVPrep, b []MVPrep, acc []MVPrep) []MVPrep {
	if (a == nil) {
		return revAppendPrep(acc, b)
	} else if (b == nil) {
		return revAppendPrep(acc, a)
	} else if alTruthy(strLt(mvprepKey(alHead(b)), mvprepKey(alHead(a)))) {
		return mergePrepLists(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return mergePrepLists(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Wrap each prepared MVEntry in a singleton run for bottom-up merge sort.
// local
func msortPrepInit(xs []MVEntry, acc [][]MVPrep) [][]MVPrep {
	if (xs == nil) {
		return acc
	} else {
		return msortPrepInit(alTail(xs), alCons([]any{prepMventry(alHead(xs))}, acc))
	}
}

// Perform one pairwise merge pass over sorted MVPrep runs.
// local
func msortPrepPass(runs [][]MVPrep, acc [][]MVPrep) [][]MVPrep {
	if (runs == nil) {
		return acc
	} else if (alTail(runs) == nil) {
		return alCons(alHead(runs), acc)
	} else {
		return msortPrepPass(
			alTail(alTail(runs)),
			alCons(mergePrepLists(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Repeatedly merge MVPrep runs until one sorted list remains.
// local
func msortPrepAll(runs [][]MVPrep) []MVPrep {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return msortPrepAll(msortPrepPass(runs, nil))
	}
}

// Deduplicate adjacent equal precomputed keys in a sorted MVPrep list.
// local
func dedupSortedPrep(xs []MVPrep, prevKey *string, acc []MVPrep) []MVPrep {
	if (xs == nil) {
		return revAppendPrep(acc, nil)
	} else {
		p := alHead(xs)
		k := mvprepKey(p)
		if ((!(prevKey == nil)) && alEqual(k, prevKey)) {
			return dedupSortedPrep(alTail(xs), prevKey, acc)
		} else {
			return dedupSortedPrep(alTail(xs), k, alCons(p, acc))
		}
	}
}

// Canonical MV entry set: precompute keys/summaries once, sort, deduplicate, and keep maximal entries.
// local
func mvNormalize(xs []MVEntry) []MVEntry {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		sorted := msortPrepAll(msortPrepInit(xs, nil))
		uniq := dedupSortedPrep(sorted, nil, nil)
		maxed := filterMaximalPrep(uniq, uniq, nil)
		return revAppendMv(maxed, nil)
	}
}

// Semilattice join of two MV-Registers: maximal undominated (vc, val) entries, sorted and deduplicated.
func mvregMerge(a MVRegister, b MVRegister) MVRegister {
	return makeMvregister(mvNormalize(appendMventries(mvregisterEntries(a), mvregisterEntries(b))))
}

// Encode a string with length prefix "<len>:<bytes>".
// local
func encStr(s string) string {
	return alCat(alStr(alLen(s)), ":", s)
}

// Encode a signed fixnum terminated by ";".
// local
func encI64(n int64) string {
	return alCat(alStr(n), ";")
}

// Parse canonical unsigned decimal digits from pos up to byte delim (-1 means end of string),
// rejecting empty input, leading zeros, and any value above crdt-fx-cap before it can overflow.
// local
func decUintUntil(s string, pos int64, n int64, delim int64, acc int64, ndig int64) *struct{ Head int64; Tail int64 } {
	if (pos >= n) {
		if ((delim == -1) && (ndig > 0)) {
			return alCons(acc, pos)
		} else {
			panic("non-exhaustive")
		}
	} else {
		b := alAt(s, pos)
		if (b == delim) {
			if (ndig > 0) {
				return alCons(acc, alWrap((pos + 1)))
			} else {
				panic("non-exhaustive")
			}
		} else if ((b >= 48) && (b <= 57)) {
			d := alWrap((b - 48))
			if ((ndig == 1) && (acc == 0)) {
				return nil
			} else if (acc > alWrap(alDiv(alWrap((crdtFxCap() - d)), 10))) {
				return nil
			} else {
				return decUintUntil(
					s,
					alWrap((pos + 1)),
					n,
					delim,
					alWrap((alWrap((acc * 10)) + d)),
					alWrap((ndig + 1)),
				)
			}
		} else {
			return nil
		}
	}
}

// Decode a ";"-terminated canonical signed integer in [-cap, cap] starting at pos ("-0" is rejected).
// local
func decI64(s string, pos int64) *struct{ Head int64; Tail int64 } {
	n := alLen(s)
	if (pos >= n) {
		return nil
	} else if (alAt(s, pos) == 45) {
		r := decUintUntil(s, alWrap((pos + 1)), n, 59, 0, 0)
		if ((r == nil) || (alHead(r) == 0)) {
			return nil
		} else {
			return alCons(alWrap((0 - alHead(r))), alTail(r))
		}
	} else {
		return decUintUntil(s, pos, n, 59, 0, 0)
	}
}

// Decode a ";"-terminated element count, rejecting counts larger than the bytes remaining after it.
// local
func decCount(s string, pos int64) *struct{ Head int64; Tail int64 } {
	r := decUintUntil(s, pos, alLen(s), 59, 0, 0)
	if ((r == nil) || (alHead(r) > alWrap((alLen(s) - alTail(r))))) {
		return nil
	} else {
		return r
	}
}

// Decode a length-prefixed string "<len>:<bytes>" starting at pos, bounds-checked without overflow.
// local
func decStr(s string, pos int64) *struct{ Head string; Tail int64 } {
	n := alLen(s)
	lr := decUintUntil(s, pos, n, 58, 0, 0)
	if (lr == nil) {
		return nil
	} else {
		slen := alHead(lr)
		start := alTail(lr)
		if (slen > alWrap((n - start))) {
			return nil
		} else {
			return alCons(alSub(s, start, alWrap((start + slen))), alWrap((start + slen)))
		}
	}
}

// Return t iff key k may follow prev in a canonical strictly ascending (duplicate-free) key sequence.
// local
func keyFollows(prev *string, k string) bool {
	return ((prev == nil) || alTruthy(strLt(prev, k)))
}

// Encode sorted keys of a (map str i64) into chunks.
// local
func encI64MapLoop(ks []string, m map[string]int64, acc []string) []string {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return encI64MapLoop(alTail(ks), m, alCons(encI64(alMapGetOr(m, k, 0)), alCons(encStr(k), acc)))
	}
}

// Encode a (map str i64) deterministically with count prefix.
// local
func encI64Map(m map[string]int64) string {
	ks := sortStrings(mapKeys(m))
	chunks := encI64MapLoop(ks, m, []any{encI64(alLen(ks))})
	return joinChunks(chunks, "")
}

// Decode rem entries of a canonical (map str i64): strictly ascending keys, values in [1, cap].
// local
func decI64MapLoop(s string, pos int64, rem int64, prev *string, acc map[string]int64) *struct{ Head map[string]int64; Tail int64 } {
	if (rem == 0) {
		return alCons(acc, pos)
	} else {
		kr := decStr(s, pos)
		if ((kr == nil) || (!(alTruthy(keyFollows(prev, alHead(kr)))))) {
			return nil
		} else {
			vr := decI64(s, alTail(kr))
			if ((vr == nil) || (alHead(vr) <= 0)) {
				return nil
			} else {
				return decI64MapLoop(s, alTail(vr), alWrap((rem - 1)), alHead(kr), alPut(acc, alHead(kr), alHead(vr)))
			}
		}
	}
}

// Decode a count-prefixed canonical positive (map str i64) starting at pos.
// local
func decI64Map(s string, pos int64) *struct{ Head map[string]int64; Tail int64 } {
	cr := decCount(s, pos)
	if (cr == nil) {
		return nil
	} else {
		return decI64MapLoop(s, alTail(cr), alHead(cr), nil, map[any]any{})
	}
}

// Encode sorted keys of a (map str bool) set into chunks.
// local
func encBoolMapLoop(ks []string, acc []string) []string {
	if (ks == nil) {
		return acc
	} else {
		return encBoolMapLoop(alTail(ks), alCons(encStr(alHead(ks)), acc))
	}
}

// Encode a (map str bool) set deterministically with count prefix.
// local
func encBoolMap(m map[string]bool) string {
	ks := sortStrings(mapKeys(m))
	chunks := encBoolMapLoop(ks, []any{encI64(alLen(ks))})
	return joinChunks(chunks, "")
}

// Decode rem strictly ascending keys of a (map str bool) set starting at pos.
// local
func decBoolMapLoop(s string, pos int64, rem int64, prev *string, acc map[string]bool) *struct{ Head map[string]bool; Tail int64 } {
	if (rem == 0) {
		return alCons(acc, pos)
	} else {
		kr := decStr(s, pos)
		if ((kr == nil) || (!(alTruthy(keyFollows(prev, alHead(kr)))))) {
			return nil
		} else {
			return decBoolMapLoop(s, alTail(kr), alWrap((rem - 1)), alHead(kr), alPut(acc, alHead(kr), true))
		}
	}
}

// Decode a count-prefixed canonical (map str bool) set starting at pos.
// local
func decBoolMap(s string, pos int64) *struct{ Head map[string]bool; Tail int64 } {
	cr := decCount(s, pos)
	if (cr == nil) {
		return nil
	} else {
		return decBoolMapLoop(s, alTail(cr), alHead(cr), nil, map[any]any{})
	}
}

// Check whether wire string s begins with 4-byte magic prefix tag.
// local
func hasMagic(s string, tag string) bool {
	return ((alLen(s) >= 4) && alEqual(alSub(s, 0, 4), tag))
}

// Encode a GCounter to a canonical wire string.
func gcounterEncode(gc GCounter) string {
	return alCat("GC1;", encI64Map(gcounterCounts(gc)))
}

// Decode a GCounter from a wire string, returning nil on malformed or non-canonical input.
func gcounterDecode(s string) *GCounter {
	if (!(alTruthy(hasMagic(s, "GC1;")))) {
		return nil
	} else {
		r := decI64Map(s, 4)
		if ((!(r == nil)) && (alTail(r) == alLen(s))) {
			return makeGcounter(alHead(r))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Encode a PNCounter to a canonical wire string.
func pncounterEncode(pn PNCounter) string {
	return alCat("PN1;", encI64Map(gcounterCounts(pncounterPos(pn))), encI64Map(gcounterCounts(pncounterNeg(pn))))
}

// Decode a PNCounter from a wire string, returning nil on malformed or non-canonical input.
func pncounterDecode(s string) *PNCounter {
	if (!(alTruthy(hasMagic(s, "PN1;")))) {
		return nil
	} else {
		r1 := decI64Map(s, 4)
		if (r1 == nil) {
			return nil
		} else {
			r2 := decI64Map(s, alTail(r1))
			if ((!(r2 == nil)) && (alTail(r2) == alLen(s))) {
				return makePncounter(makeGcounter(alHead(r1)), makeGcounter(alHead(r2)))
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Encode an LWWRegister to a canonical wire string.
func lwwEncode(reg LWWRegister) string {
	return alCat("LW1;", encStr(lwwregisterVal(reg)), encI64(lwwregisterTs(reg)), encStr(lwwregisterReplica(reg)))
}

// Decode an LWWRegister from a wire string, returning nil on malformed or out-of-range input.
func lwwDecode(s string) *LWWRegister {
	if (!(alTruthy(hasMagic(s, "LW1;")))) {
		return nil
	} else {
		vr := decStr(s, 4)
		if (vr == nil) {
			return nil
		} else {
			tr := decI64(s, alTail(vr))
			if (tr == nil) {
				return nil
			} else {
				rr := decStr(s, alTail(tr))
				if ((!(rr == nil)) && (alTail(rr) == alLen(s))) {
					return makeLwwregister(alHead(vr), alHead(tr), alHead(rr))
				} else {
					panic("non-exhaustive")
				}
			}
		}
	}
}

// Encode sorted element->dots entries of an ORSet into chunks.
// local
func encOrsetAddsLoop(ks []string, adds map[string]map[string]bool, acc []string) []string {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return encOrsetAddsLoop(alTail(ks), adds, alCons(encBoolMap(adds[k]), alCons(encStr(k), acc)))
	}
}

// Encode an ORSet to a canonical wire string.
func orsetEncode(os ORSet) string {
	adds := orsetAdds(os)
	ks := sortStrings(mapKeys(adds))
	chunks := encOrsetAddsLoop(ks, adds, []any{encI64(alLen(ks)), "OR1;"})
	return alCat(joinChunks(chunks, ""), encBoolMap(orsetTombstones(os)), encI64Map(orsetClocks(os)))
}

// Decode rem element->dots entries (strictly ascending elements, non-empty dot sets) starting at pos.
// local
func decOrsetAddsLoop(s string, pos int64, rem int64, prev *string, acc map[string]map[string]bool) *struct{ Head map[string]map[string]bool; Tail int64 } {
	if (rem == 0) {
		return alCons(acc, pos)
	} else {
		kr := decStr(s, pos)
		if ((kr == nil) || (!(alTruthy(keyFollows(prev, alHead(kr)))))) {
			return nil
		} else {
			dr := decBoolMap(s, alTail(kr))
			if ((dr == nil) || (mapKeys(alHead(dr)) == nil)) {
				return nil
			} else {
				return decOrsetAddsLoop(
					s,
					alTail(dr),
					alWrap((rem - 1)),
					alHead(kr),
					alPut(acc, alHead(kr), alHead(dr)),
				)
			}
		}
	}
}

// Parse a canonical dot "<len>:<replica>:<seq>" into (replica . seq) with seq in [1, cap], or nil.
// local
func parseDot(d string) *struct{ Head string; Tail int64 } {
	n := alLen(d)
	rr := decStr(d, 0)
	if ((rr == nil) || (alTail(rr) >= n) || (!(alAt(d, alTail(rr)) == 58))) {
		return nil
	} else {
		sr := decUintUntil(d, alWrap((alTail(rr) + 1)), n, -1, 0, 0)
		if ((sr == nil) || (alHead(sr) <= 0)) {
			return nil
		} else {
			return alCons(alHead(rr), alHead(sr))
		}
	}
}

// Validate one element's dots (canonical, seq <= clocks[replica], not owned by another element),
// returning the extended set of owned dots or nil on the first violation.
// local
func checkDots(ds []string, clocks map[string]int64, seen map[string]bool) *map[string]bool {
	if (ds == nil) {
		return seen
	} else {
		d := alHead(ds)
		pd := parseDot(d)
		if (pd == nil) {
			return nil
		} else if (alTail(pd) > alMapGetOr(clocks, alHead(pd), 0)) {
			return nil
		} else if alHas(seen, d) {
			return nil
		} else {
			return checkDots(alTail(ds), clocks, alPut(seen, d, true))
		}
	}
}

// Validate the dot sets of every element in ks, returning all owned dots or nil on violation.
// local
func checkElemDots(ks []string, adds map[string]map[string]bool, clocks map[string]int64, seen map[string]bool) *map[string]bool {
	if (ks == nil) {
		return seen
	} else {
		r := checkDots(mapKeys(adds[alHead(ks)]), clocks, seen)
		if (r == nil) {
			return nil
		} else {
			return checkElemDots(alTail(ks), adds, clocks, r)
		}
	}
}

// Return t iff every key in ks is present in the set m.
// local
func allKeysIn(ks []string, m map[string]bool) bool {
	if (ks == nil) {
		return true
	} else if (!(alHas(m, alHead(ks)))) {
		return nil
	} else {
		return allKeysIn(alTail(ks), m)
	}
}

// ORSet clock invariant: dots are canonical, owned by one element, covered by clocks (so orset-add
// always mints a fresh dot), and every tombstone is an observed dot.
// local
func orsetWireValid(adds map[string]map[string]bool, tombs map[string]bool, clocks map[string]int64) bool {
	seen := checkElemDots(mapKeys(adds), adds, clocks, map[any]any{})
	return ((!(seen == nil)) && alTruthy(allKeysIn(mapKeys(tombs), seen)))
}

// Decode an ORSet from a wire string, returning nil on malformed input or a clock-invariant violation.
func orsetDecode(s string) *ORSet {
	if (!(alTruthy(hasMagic(s, "OR1;")))) {
		return nil
	} else {
		cr := decCount(s, 4)
		if (cr == nil) {
			return nil
		} else {
			ar := decOrsetAddsLoop(s, alTail(cr), alHead(cr), nil, map[any]any{})
			if (ar == nil) {
				return nil
			} else {
				tr := decBoolMap(s, alTail(ar))
				if (tr == nil) {
					return nil
				} else {
					clr := decI64Map(s, alTail(tr))
					if ((!(clr == nil)) &&
						(alTail(clr) == alLen(s)) &&
						alTruthy(orsetWireValid(alHead(ar), alHead(tr), alHead(clr)))) {
						return makeOrset(alHead(ar), alHead(tr), alHead(clr))
					} else {
						panic("non-exhaustive")
					}
				}
			}
		}
	}
}

// Encode MVEntry list into chunks.
// local
func encMvEntriesLoop(xs []MVEntry, acc []string) []string {
	if (xs == nil) {
		return acc
	} else {
		e := alHead(xs)
		return encMvEntriesLoop(
			alTail(xs),
			alCons(encStr(mventryVal(e)), alCons(encI64Map(mventryVc(e)), acc)),
		)
	}
}

// Encode an MVRegister to a canonical wire string.
func mvregEncode(mv MVRegister) string {
	xs := mvregisterEntries(mv)
	chunks := encMvEntriesLoop(xs, []any{encI64(alLen(xs)), "MV1;"})
	return joinChunks(chunks, "")
}

// Decode rem MVEntry items (each with a non-empty positive vector clock) under total vc-budget starting at pos.
// local
func decMvEntriesLoop(s string, pos int64, rem int64, vcBudget int64, acc []MVEntry) *struct{ Head []MVEntry; Tail int64 } {
	if (rem == 0) {
		return alCons(acc, pos)
	} else {
		cr := decCount(s, pos)
		if ((cr == nil) || (alHead(cr) <= 0) || (alHead(cr) > vcBudget)) {
			return nil
		} else {
			vcr := decI64MapLoop(s, alTail(cr), alHead(cr), nil, map[any]any{})
			if (vcr == nil) {
				return nil
			} else {
				vr := decStr(s, alTail(vcr))
				if (vr == nil) {
					return nil
				} else {
					return decMvEntriesLoop(
						s,
						alTail(vr),
						alWrap((rem - 1)),
						alWrap((vcBudget - alHead(cr))),
						alCons(makeMventry(alHead(vcr), alHead(vr)), acc),
					)
				}
			}
		}
	}
}

// Decode an MVRegister (at most crdt-mv-max-entries entries and crdt-mv-max-vc-entries total VC components),
// normalizing to the canonical maximal antichain so decoded states merge associatively and idempotently.
func mvregDecode(s string) *MVRegister {
	if (!(alTruthy(hasMagic(s, "MV1;")))) {
		return nil
	} else {
		cr := decCount(s, 4)
		if ((cr == nil) || (alHead(cr) > crdtMvMaxEntries())) {
			return nil
		} else {
			er := decMvEntriesLoop(s, alTail(cr), alHead(cr), crdtMvMaxVcEntries(), nil)
			if ((!(er == nil)) && (alTail(er) == alLen(s))) {
				return makeMvregister(mvNormalize(alHead(er)))
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Deterministic variant rank (GCounter < PNCounter < LWW < ORSet < MVReg) used to totally order
// mismatched CrdtVal variants so crdt-merge stays commutative, associative and idempotent.
func crdtTagRank(v CrdtVal) int64 {
	__xar_m := v
	if _, ok := __xar_m.(CrdtGCounter); ok {
		return 0
	}
	if _, ok := __xar_m.(CrdtPNCounter); ok {
		return 1
	}
	if _, ok := __xar_m.(CrdtLWW); ok {
		return 2
	}
	if _, ok := __xar_m.(CrdtORSet); ok {
		return 3
	}
	if _, ok := __xar_m.(CrdtMVReg); ok {
		return 4
	}
	panic("non-exhaustive")
}

// Return t iff a and b carry the same CrdtVal variant (so an update is a compatible merge).
func crdtSameVariant(a CrdtVal, b CrdtVal) bool {
	return (crdtTagRank(a) == crdtTagRank(b))
}

// Generate a typed join arm per variant; an unexpected second tag keeps the original state.
// macro
func crdtJoinVariants(a any, b any, variants ...any) any {
	arms := func(self any, xs any) any {
		if (xs == nil) {
			return nil
		} else {
			row := alHead(xs)
			tag := alHead(row)
			join := alHead(alTail(row))
			return alCons(alQuasiquote(alList(alList(alUnquote(tag), alSym("left")), alList(alSym("match"), alUnquote(b), alList(alList(alUnquote(tag), alSym("right")), alList(alUnquote(tag), alList(alUnquote(join), alSym("left"), alSym("right")))), alList(alSym("_"), alUnquote(a))))), self(self, alTail(xs)))
		}
	}
	return alQuasiquote(alList(alSym("match"), alUnquote(a), alUnquoteSplice(arms(arms, variants))))
}

// Merge two states of the same variant with that variant's semilattice join.
// local
func crdtMergeSame(a CrdtVal, b CrdtVal) CrdtVal {
	return crdtJoinVariants(
		a,
		b,
		CrdtGCounter{Gc: gcounterMerge},
		CrdtPNCounter{Pn: pncounterMerge},
		CrdtLWW{Reg: lwwMerge},
		CrdtORSet{Os: orsetMerge},
		CrdtMVReg{Mv: mvregMerge},
	)
}

// Join two tagged CrdtVal states as an ordinal sum: same variants merge, otherwise the higher
// crdt-tag-rank variant wins, so merge(a, b) == merge(b, a) and every gossip key converges.
func crdtMerge(a CrdtVal, b CrdtVal) CrdtVal {
	ra := crdtTagRank(a)
	rb := crdtTagRank(b)
	if (ra < rb) {
		return b
	} else if (ra > rb) {
		return a
	} else {
		return crdtMergeSame(a, b)
	}
}

// Encode any tagged CrdtVal to a canonical self-describing wire string.
func crdtEncode(v CrdtVal) string {
	__xar_m := v
	if __xar_v, ok := __xar_m.(CrdtGCounter); ok {
		g := __xar_v.Gc
		_ = g
		return gcounterEncode(g)
	}
	if __xar_v, ok := __xar_m.(CrdtPNCounter); ok {
		p := __xar_v.Pn
		_ = p
		return pncounterEncode(p)
	}
	if __xar_v, ok := __xar_m.(CrdtLWW); ok {
		r := __xar_v.Reg
		_ = r
		return lwwEncode(r)
	}
	if __xar_v, ok := __xar_m.(CrdtORSet); ok {
		o := __xar_v.Os
		_ = o
		return orsetEncode(o)
	}
	if __xar_v, ok := __xar_m.(CrdtMVReg); ok {
		m := __xar_v.Mv
		_ = m
		return mvregEncode(m)
	}
	panic("non-exhaustive")
}

// Decode any tagged CrdtVal from a self-describing wire string, returning nil on failure.
func crdtDecode(s string) *CrdtVal {
	if alTruthy(hasMagic(s, "GC1;")) {
		r := gcounterDecode(s)
		if (r == nil) {
			return nil
		} else {
			return CrdtGCounter{Gc: r}
		}
	} else if alTruthy(hasMagic(s, "PN1;")) {
		r := pncounterDecode(s)
		if (r == nil) {
			return nil
		} else {
			return CrdtPNCounter{Pn: r}
		}
	} else if alTruthy(hasMagic(s, "LW1;")) {
		r := lwwDecode(s)
		if (r == nil) {
			return nil
		} else {
			return CrdtLWW{Reg: r}
		}
	} else if alTruthy(hasMagic(s, "OR1;")) {
		r := orsetDecode(s)
		if (r == nil) {
			return nil
		} else {
			return CrdtORSet{Os: r}
		}
	} else if alTruthy(hasMagic(s, "MV1;")) {
		r := mvregDecode(s)
		if (r == nil) {
			return nil
		} else {
			return CrdtMVReg{Mv: r}
		}
	} else {
		return nil
	}
}

