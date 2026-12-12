// [Alien pure view (go) | 168 fns, 0 structs | 0 effectful]
package acr_ets_core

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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alVecSub[T any](v []T, lo, hi int64) []T {
	if lo < 0 || hi < lo || hi > int64(len(v)) {
		panic("Index out of bounds")
	}
	out := make([]T, hi-lo)
	copy(out, v[lo:hi])
	return out
}

// module acr_ets_core

// export: ets-fx-max, ets-fx-min, ets-parse-fixnum, ets-counter-add, ets-i64-checked-add, splitmix61, splitmix61-seeded, fastrange60, hash-str60, hash-str60-seeded, hash-str31, ets-shard-idx-str, ets-shard-idx-str-seeded, ets-shard-idx-i64, ets-shard-idx-i64-seeded, ets-pow2-cap, i64t-new, i64t-new-seeded, i64t-cap, i64t-mask, i64t-size, i64t-has0, i64t-val0, i64t-nid0, i64t-set-nid0, i64t-ret0, i64t-seed, i64t-needs-grow-p, i64t-can-grow-p, i64t-should-shrink-p, i64t-shrink-target, i64t-find-slot, i64t-get, i64t-has, i64t-put-no-grow, i64t-put, i64t-resize-copy, i64t-grow-copy, i64t-remap-tnodes, i64t-remap-wheel, i64t-shift-wheel, i64t-shift-tnodes, i64t-del-slot, i64t-del-zero, i64t-del, i64t-keys, strt-side-thresh, strt-new-meta, strt-new-meta-seeded, strt-new-slab, strt-cap, strt-mask, strt-size, strt-used, strt-live, strt-seed, strt-init-slab, strt-big-len, strt-big-live, strt-bfree-len, strt-needs-grow-p, strt-can-grow-meta-p, strt-can-fit-slab-p, strt-can-alloc-big-p, strt-should-shrink-meta-p, strt-shrink-meta-target, strt-should-shrink-slab-p, strt-should-reset-bigs-p, strt-find-slot, strt-get, strt-has, strt-slot-val-at, strt-slot-side-vid, strt-slot-inplace-ok-p, strt-slot-entry-bytes, strt-entry-need, strt-slab-fits-p, strt-slab-should-compact-p, strt-slab-target-cap, strt-compact-slab, strt-shrink-slab, strt-compact-meta, strt-grow-slab, strt-write-slab-val-inplace, strt-write-slab-entry, strt-write-slab-side-entry, strt-meta-update-inplace, strt-meta-write-slot, strt-meta-write-side-slot, strt-meta-alloc-big, strt-meta-free-big, strt-meta-reset-bigs, strt-grow-bigs, strt-grow-bfree, strt-meta-resize-copy, strt-meta-grow-copy, strt-remap-tnodes, strt-remap-wheel, strt-shift-wheel, strt-shift-tnodes, strt-del-slot, strt-keys, strt-read-many

// import acr_ets_wheel as wh

// Largest 61-bit signed fixnum (2^60 - 1).
func etsFxMax() int64 {
	return 1152921504606846975
}

// Smallest 61-bit signed fixnum (-2^60).
func etsFxMin() int64 {
	return -1152921504606846976
}

// Accumulate decimal digits with fixnum-only overflow check before each step; nil on bad input.
// local
func parseDigits(s string, i int64, n int64, acc int64) *int64 {
	if (i >= n) {
		return acc
	} else {
		b := alAt(s, i)
		if ((b < 48) || (b > 57)) {
			return nil
		} else {
			d := alWrap((b - 48))
			if (acc > alWrap(alDiv(alWrap((etsFxMax() - d)), 10))) {
				return nil
			} else {
				return parseDigits(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		}
	}
}

// Parse an optionally negative decimal string into a 61-bit fixnum, or nil if invalid/out of range.
func etsParseFixnum(s string) *int64 {
	n := alLen(s)
	neg := ((n > 0) && (alAt(s, 0) == 45))
	start := func() any { if alTruthy(neg) { return 1 }; return 0 }()
	if (start >= n) {
		return nil
	} else if alEqual(s, "-1152921504606846976") {
		return etsFxMin()
	} else {
		mag := parseDigits(s, start, n, 0)
		if (mag == nil) {
			return nil
		} else if alTruthy(neg) {
			return alWrap((0 - mag))
		} else {
			return mag
		}
	}
}

// Add delta to optional decimal counter text without wrap; returns new i64 or 'badarg/'overflow.
func etsCounterAdd(curText *string, delta int64) any /* int64 | AlSym */ {
	cur := func() any { if (curText == nil) { return 0 }; return etsParseFixnum(curText) }()
	if (cur == nil) {
		return alSym("badarg")
	} else if ((delta > 0) && (cur > alWrap((etsFxMax() - delta)))) {
		return alSym("overflow")
	} else if ((delta < 0) && (cur < alWrap((etsFxMin() - delta)))) {
		return alSym("overflow")
	} else {
		return alWrap((cur + delta))
	}
}

// Checked fixnum addition returning nil on 61-bit overflow instead of wrapping.
func etsI64CheckedAdd(cur int64, delta int64) *int64 {
	if ((delta > 0) && (cur > alWrap((etsFxMax() - delta)))) {
		return nil
	} else if ((delta < 0) && (cur < alWrap((etsFxMin() - delta)))) {
		return nil
	} else {
		return alWrap((cur + delta))
	}
}

// Keyed 2-round 61-bit SplitMix permutation (XOR-keyed before both rounds to resist HashDoS).
func splitmix61Seeded(x int64, seed int64) int64 {
	m := 1152921504606846975
	s := alWrap(((x ^ seed) + 712545724962285505))
	a := ((s ^ alShr(s, 30)) & m)
	b := (alWrap((a * 1105712113983612345)) & m)
	c := (alWrap((((b ^ alShr(b, 27)) ^ seed) * 346858237876965867)) & m)
	return (c ^ alShr(c, 31))
}

// Unseeded 2-round 61-bit SplitMix hash in [0, 2^60 - 1] for deterministic standalone callers.
func splitmix61(x int64) int64 {
	return splitmix61Seeded(x, 0)
}

// Map non-negative 60-bit hash h60 uniformly into [0, n - 1] via single-multiply Lemire fastrange.
func fastrange60(h60 int64, n int64) int64 {
	return fxmulhi(h60, n)
}

// Keyed allocation-free 60-bit string hash: inline word loads for <= 8 B, seeded XXH32 for > 8 B.
func hashStr60Seeded(s string, seed int64) int64 {
	n := alLen(s)
	if (n == 0) {
		return splitmix61Seeded(0, seed)
	} else if (n <= 3) {
		w := (alAt(s, 0) | (alWrap(alShl(alAt(s, alShr(n, 1)), 8)) | (alWrap(alShl(alAt(s, alWrap((n - 1))), 16)) | alWrap(alShl(n, 24)))))
		return splitmix61Seeded(w, seed)
	} else if (n <= 8) {
		m := 1152921504606846975
		lo := (bytesU32At(s, 0) ^ seed)
		hi := (bytesU32At(s, alWrap((n - 4))) ^ alShr(seed, 17))
		a := (alWrap((alWrap((lo + alWrap(alShl(n, 32)))) * 1105712113983612345)) & m)
		b := (alWrap((((a ^ alShr(a, 27)) ^ hi) * 346858237876965867)) & m)
		return (b ^ alShr(b, 31))
	} else {
		s32 := ((seed ^ 2654435761) & 4294967295)
		return splitmix61Seeded((bytesXxh32(s, 0, n, s32) | alWrap(alShl(n, 32))), seed)
	}
}

// Unseeded 60-bit string hash for deterministic standalone callers.
func hashStr60(s string) int64 {
	return hashStr60Seeded(s, 0)
}

// Extract a non-zero positive 31-bit hash tag in [1, 2^31 - 1] from a 60-bit hash (0 = empty).
func hashStr31(h60 int64) int64 {
	h := (h60 & 2147483647)
	if (h == 0) {
		return 1
	} else {
		return h
	}
}

// Keyed shard index in [0, n-shards - 1] for a string key using top hash bits via fastrange.
func etsShardIdxStrSeeded(key string, nShards int64, seed int64) int64 {
	if (nShards <= 1) {
		return 0
	} else {
		return fastrange60(hashStr60Seeded(key, seed), nShards)
	}
}

// Unseeded shard index in [0, n-shards - 1] for a string key.
func etsShardIdxStr(key string, nShards int64) int64 {
	return etsShardIdxStrSeeded(key, nShards, 0)
}

// Keyed shard index in [0, n-shards - 1] for an i64 key using top hash bits via fastrange.
func etsShardIdxI64Seeded(key int64, nShards int64, seed int64) int64 {
	if (nShards <= 1) {
		return 0
	} else {
		return fastrange60(splitmix61Seeded(key, seed), nShards)
	}
}

// Unseeded shard index in [0, n-shards - 1] for an i64 key.
func etsShardIdxI64(key int64, nShards int64) int64 {
	return etsShardIdxI64Seeded(key, nShards, 0)
}

// Round n up to a power of two within [16, max-cap], capping at 2^59 so left-shift never wraps 61-bit fixnums.
// local
func pow2Loop(n int64, p int64, maxCap int64) int64 {
	if ((p >= n) || (p >= maxCap) || (p >= 576460752303423488)) {
		return p
	} else {
		return pow2Loop(n, alWrap(alShl(p, 1)), maxCap)
	}
}

// Compute a valid power-of-two table capacity in [16, min(max-cap, 2^59)].
func etsPow2Cap(n int64, maxCap int64) int64 {
	hi := func() any {
		if (maxCap < 16) {
			return 16
		} else if (maxCap > 576460752303423488) {
			return 576460752303423488
		} else {
			return maxCap
		}
	}()
	return pow2Loop(func() any { if (n < 16) { return 16 }; return n }(), 16, hi)
}

// Round non-negative byte size n up to a 64-byte cache-line multiple.
// local
func align64(n int64) int64 {
	return alWrap(alShl(alShr(alWrap((n + 63)), 6), 6))
}

// True iff cyclic backward-shift must move slot cur into hole given home bucket home.
// local
func shiftNeededP(hole int64, cur int64, home int64, mask int64) bool {
	return ((alWrap((hole - home)) & mask) < (alWrap((cur - home)) & mask))
}

// Header offset: slot capacity (power of two).
// local
func itOffCap() int64 {
	return 0
}

// Header offset: slot bitmask (cap - 1).
// local
func itOffMask() int64 {
	return 1
}

// Header offset: live entry count (including key 0 when present).
// local
func itOffCnt() int64 {
	return 2
}

// Header offset: 1 iff key 0 is stored, else 0.
// local
func itOffHas0() int64 {
	return 3
}

// Header offset: stored value for key 0.
// local
func itOffVal0() int64 {
	return 4
}

// Header offset: timing-wheel node id for key 0 (-1 if none).
// local
func itOffNid0() int64 {
	return 5
}

// Header offset: scratch return slot 0.
// local
func itOffRet0() int64 {
	return 6
}

// Header offset: per-table 60-bit HashDoS seed.
// local
func itOffSeed() int64 {
	return 7
}

// Header offset: minimum initial capacity floor preserved across shrink.
// local
func itOffIcap() int64 {
	return 8
}

// Arena offset: start of interleaved [key, val] slots.
// local
func itOffSlots() int64 {
	return 10
}

// Hard maximum slot count for packed i64 tables (10 + 2*8388608 <= 33554432).
// local
func itMaxCap() int64 {
	return 8388608
}

// Allocate a fresh keyed packed i64->i64 table with power-of-two capacity >= init-cap and HashDoS seed.
// !unique: -> !i64-vec
func i64tNewSeeded(initCap int64, seed int64) []int64 {
	cap_2 := etsPow2Cap(initCap, itMaxCap())
	var v []int64 = i64VecMake(alWrap((itOffSlots() + alWrap(alShl(cap_2, 1)))), 0) // !unique
	return i64VecSet(
		i64VecSet(
			i64VecSet(
				i64VecSet(i64VecSet(v, itOffCap(), cap_2), itOffMask(), alWrap((cap_2 - 1))),
				itOffNid0(),
				-1,
			),
			itOffSeed(),
			seed,
		),
		itOffIcap(),
		cap_2,
	)
}

// Allocate a fresh unseeded packed i64->i64 table (seed = 0) for deterministic standalone callers.
// !unique: -> !i64-vec
func i64tNew(initCap int64) []int64 {
	return i64tNewSeeded(initCap, 0)
}

// Read table slot capacity (power of two).
// &borrow: tab: &i64-vec
func i64tCap(tab []int64) int64 {
	return alVecRef(tab, itOffCap())
}

// Read table slot bitmask (cap - 1).
// &borrow: tab: &i64-vec
func i64tMask(tab []int64) int64 {
	return alVecRef(tab, itOffMask())
}

// Read total live entry count (including key 0 when present).
// &borrow: tab: &i64-vec
func i64tSize(tab []int64) int64 {
	return alVecRef(tab, itOffCnt())
}

// Return 1 if key 0 is currently stored, else 0.
// &borrow: tab: &i64-vec
func i64tHas0(tab []int64) int64 {
	return alVecRef(tab, itOffHas0())
}

// Read stored value for key 0 (valid when i64t-has0 is 1).
// &borrow: tab: &i64-vec
func i64tVal0(tab []int64) int64 {
	return alVecRef(tab, itOffVal0())
}

// Read timing-wheel node id for key 0 (-1 if persistent or absent).
// &borrow: tab: &i64-vec
func i64tNid0(tab []int64) int64 {
	return alVecRef(tab, itOffNid0())
}

// Update timing-wheel node id for key 0 in place.
// !unique: tab: !i64-vec, -> !i64-vec
func i64tSetNid0(tab []int64, nid int64) []int64 {
	return i64VecSet(tab, itOffNid0(), nid)
}

// Read scratch return slot 0 from the last mutation.
// &borrow: tab: &i64-vec
func i64tRet0(tab []int64) int64 {
	return alVecRef(tab, itOffRet0())
}

// Read the 60-bit per-table HashDoS seed stored in tab.
// &borrow: tab: &i64-vec
func i64tSeed(tab []int64) int64 {
	return alVecRef(tab, itOffSeed())
}

// True when inserting a brand-new nonzero key would reach the 75% load threshold.
// &borrow: tab: &i64-vec
func i64tNeedsGrowP(tab []int64) bool {
	nzc := alWrap((alVecRef(tab, itOffCnt()) - alVecRef(tab, itOffHas0())))
	cap_2 := alVecRef(tab, itOffCap())
	return (alWrap(alShl(alWrap((nzc + 1)), 2)) >= alWrap((cap_2 * 3)))
}

// True iff tab can double its slot capacity without exceeding the 8,388,608-slot cap.
// &borrow: tab: &i64-vec
func i64tCanGrowP(tab []int64) bool {
	return (alVecRef(tab, itOffCap()) < itMaxCap())
}

// True when load falls to <= 12.5% (or empty) above the initial floor, warranting a hysteresis-safe shrink.
// &borrow: tab: &i64-vec
func i64tShouldShrinkP(tab []int64) bool {
	cap_2 := alVecRef(tab, itOffCap())
	icap := alVecRef(tab, itOffIcap())
	nzc := alWrap((alVecRef(tab, itOffCnt()) - alVecRef(tab, itOffHas0())))
	return ((cap_2 > icap) && ((nzc == 0) || ((cap_2 >= 64) && (alWrap(alShl(nzc, 3)) <= cap_2))))
}

// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
// &borrow: tab: &i64-vec
func i64tShrinkTarget(tab []int64) int64 {
	icap := alVecRef(tab, itOffIcap())
	nzc := alWrap((alVecRef(tab, itOffCnt()) - alVecRef(tab, itOffHas0())))
	need := alWrap(alShl(nzc, 2))
	p := etsPow2Cap(func() any { if (need < 16) { return 16 }; return need }(), itMaxCap())
	if (p < icap) {
		return icap
	} else {
		return p
	}
}

// Linear probe for nonzero key: returns slot >= 0 on hit or -(empty_slot + 1) < 0 on miss.
// local
// &borrow: tab: &i64-vec
func i64tProbe(tab []int64, key int64, slot int64, mask int64) int64 {
	k := alVecRef(tab, alWrap((itOffSlots() + alWrap(alShl(slot, 1)))))
	if (k == key) {
		return slot
	} else if (k == 0) {
		return alWrap((-1 - slot))
	} else {
		return i64tProbe(tab, key, (alWrap((slot + 1)) & mask), mask)
	}
}

// Locate key: -2 if key == 0 and present, >= 0 for nonzero hit slot, -1 if absent.
// &borrow: tab: &i64-vec
func i64tFindSlot(tab []int64, key int64) int64 {
	if (key == 0) {
		if (alVecRef(tab, itOffHas0()) == 1) {
			return -2
		} else {
			return -1
		}
	} else {
		mask := alVecRef(tab, itOffMask())
		seed := alVecRef(tab, itOffSeed())
		r := i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask)
		if (r >= 0) {
			return r
		} else {
			return -1
		}
	}
}

// Retrieve value for key in O(1), or nil if absent.
// &borrow: tab: &i64-vec
func i64tGet(tab []int64, key int64) *int64 {
	if (key == 0) {
		if (alVecRef(tab, itOffHas0()) == 1) {
			return alVecRef(tab, itOffVal0())
		} else {
			panic("non-exhaustive")
		}
	} else {
		mask := alVecRef(tab, itOffMask())
		seed := alVecRef(tab, itOffSeed())
		r := i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask)
		if (r >= 0) {
			return alVecRef(tab, alWrap((alWrap((itOffSlots() + alWrap(alShl(r, 1)))) + 1)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return t iff key is currently stored in tab.
// &borrow: tab: &i64-vec
func i64tHas(tab []int64, key int64) bool {
	return (!(i64tFindSlot(tab, key) == -1))
}

// Insert a distinct nonzero (key, val) pair into an empty slot during table resize.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func i64tRehashInsert(dst []int64, key int64, val int64, slot int64, mask int64) []int64 {
	off := alWrap((itOffSlots() + alWrap(alShl(slot, 1))))
	if (alVecRef(dst, off) == 0) {
		return i64VecSet(i64VecSet(dst, off, key), alWrap((off + 1)), val)
	} else {
		return i64tRehashInsert(dst, key, val, (alWrap((slot + 1)) & mask), mask)
	}
}

// Scan old slots [i..old-cap) and rehash all nonzero entries into dst under seed.
// local
// !unique: dst: !i64-vec, -> !i64-vec
// &borrow: old: &i64-vec
func i64tResizeLoop(old []int64, dst []int64, i int64, oldCap int64, nmask int64, seed int64) []int64 {
	if (i >= oldCap) {
		return dst
	} else {
		off := alWrap((itOffSlots() + alWrap(alShl(i, 1))))
		k := alVecRef(old, off)
		if (k == 0) {
			return i64tResizeLoop(old, dst, alWrap((i + 1)), oldCap, nmask, seed)
		} else {
			v := alVecRef(old, alWrap((off + 1)))
			return i64tResizeLoop(
				old,
				i64tRehashInsert(dst, k, v, (splitmix61Seeded(k, seed) & nmask), nmask),
				alWrap((i + 1)),
				oldCap,
				nmask,
				seed,
			)
		}
	}
}

// Allocate a table of capacity ncap and rehash all entries from old (preserving key 0, seed, init-cap).
// !unique: -> !i64-vec
// &borrow: old: &i64-vec
func i64tResizeCopy(old []int64, ncap int64) []int64 {
	if (ncap > itMaxCap()) {
		panic("acr_ets_core: i64 shard capacity exceeded")
	} else {
		ocap := alVecRef(old, itOffCap())
		nmask := alWrap((ncap - 1))
		seed := alVecRef(old, itOffSeed())
		var d0 []int64 = i64VecMake(alWrap((itOffSlots() + alWrap(alShl(ncap, 1)))), 0) // !unique
		var d1 []int64 = i64VecSet(
			i64VecSet(i64VecSet(d0, itOffCap(), ncap), itOffMask(), nmask),
			itOffCnt(),
			alVecRef(old, itOffCnt()),
		) // !unique
		var d2 []int64 = i64VecSet(
			i64VecSet(
				i64VecSet(
					i64VecSet(d1, itOffHas0(), alVecRef(old, itOffHas0())),
					itOffVal0(),
					alVecRef(old, itOffVal0()),
				),
				itOffNid0(),
				alVecRef(old, itOffNid0()),
			),
			itOffSeed(),
			seed,
		) // !unique
		var d3 []int64 = i64VecSet(d2, itOffIcap(), alVecRef(old, itOffIcap())) // !unique
		return i64tResizeLoop(old, d3, 0, ocap, nmask, seed)
	}
}

// Allocate a 2x-capacity table and rehash all entries from borrowed old table.
// !unique: -> !i64-vec
// &borrow: old: &i64-vec
func i64tGrowCopy(old []int64) []int64 {
	ocap := alVecRef(old, itOffCap())
	if (ocap >= itMaxCap()) {
		panic("acr_ets_core: i64 shard capacity exceeded")
	} else {
		return i64tResizeCopy(old, alWrap(alShl(ocap, 1)))
	}
}

// Remap TTL node back-index array from old table slots to resized ntab slots.
// !unique: ntn: !i32-vec, -> !i32-vec
// &borrow: old: &i64-vec, ntab: &i64-vec, otn: &i32-vec
func i64tRemapTnodes(old []int64, ntab []int64, otn []int32, ntn []int32, i int64, ocap int64) []int32 {
	if (i >= ocap) {
		return ntn
	} else {
		nid := alVecRef(otn, i)
		if (nid < 0) {
			return i64tRemapTnodes(old, ntab, otn, ntn, alWrap((i + 1)), ocap)
		} else {
			k := alVecRef(old, alWrap((itOffSlots() + alWrap(alShl(i, 1)))))
			ns := i64tFindSlot(ntab, k)
			return i64tRemapTnodes(
				old,
				ntab,
				otn,
				func() any { if (ns >= 0) { return i32VecSet(ntn, ns, nid) }; return ntn }(),
				alWrap((i + 1)),
				ocap,
			)
		}
	}
}

// Remap timing-wheel ht-slot back-pointers from old table slots to resized ntab slots.
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: old: &i64-vec, ntab: &i64-vec, otn: &i32-vec
func i64tRemapWheel(old []int64, ntab []int64, otn []int32, w []int64, i int64, ocap int64) []int64 {
	if (i >= ocap) {
		return w
	} else {
		nid := alVecRef(otn, i)
		if (nid < 0) {
			return i64tRemapWheel(old, ntab, otn, w, alWrap((i + 1)), ocap)
		} else {
			k := alVecRef(old, alWrap((itOffSlots() + alWrap(alShl(i, 1)))))
			ns := i64tFindSlot(ntab, k)
			return i64tRemapWheel(
				old,
				ntab,
				otn,
				func() any { if (ns >= 0) { return wh.wheelSetHt(w, nid, ns) }; return w }(),
				alWrap((i + 1)),
				ocap,
			)
		}
	}
}

// Insert or update (key, val) assuming capacity already suffices; sets ret0=slot (-2 for key 0).
// !unique: tab: !i64-vec, -> !i64-vec
func i64tPutNoGrow(tab []int64, key int64, val int64) []int64 {
	if (key == 0) {
		was0 := alVecRef(tab, itOffHas0())
		cnt := alVecRef(tab, itOffCnt())
		var t1 []int64 = i64VecSet(
			i64VecSet(i64VecSet(tab, itOffHas0(), 1), itOffVal0(), val),
			itOffCnt(),
			func() any { if (was0 == 0) { return alWrap((cnt + 1)) }; return cnt }(),
		) // !unique
		return i64VecSet(t1, itOffRet0(), -2)
	} else {
		mask := alVecRef(tab, itOffMask())
		seed := alVecRef(tab, itOffSeed())
		r := i64tProbe(tab, key, (splitmix61Seeded(key, seed) & mask), mask)
		if (r >= 0) {
			off := alWrap((itOffSlots() + alWrap(alShl(r, 1))))
			return i64VecSet(i64VecSet(tab, alWrap((off + 1)), val), itOffRet0(), r)
		} else {
			slot := alWrap((-1 - r))
			off := alWrap((itOffSlots() + alWrap(alShl(slot, 1))))
			cnt := alVecRef(tab, itOffCnt())
			var t1 []int64 = i64VecSet(
				i64VecSet(i64VecSet(tab, off, key), alWrap((off + 1)), val),
				itOffCnt(),
				alWrap((cnt + 1)),
			) // !unique
			return i64VecSet(t1, itOffRet0(), slot)
		}
	}
}

// Insert or update (key, val) with automatic 2x growth at 75% load (no grow on update of existing key).
// !unique: tab: !i64-vec, -> !i64-vec
func i64tPut(tab []int64, key int64, val int64) []int64 {
	if ((!(key == 0)) && alTruthy(i64tNeedsGrowP(tab))) {
		hit := i64tFindSlot(tab, key)
		if (hit >= 0) {
			return i64tPutNoGrow(tab, key, val)
		} else {
			return i64tPutNoGrow(i64tGrowCopy(tab), key, val)
		}
	} else {
		return i64tPutNoGrow(tab, key, val)
	}
}

// Pass 1 (TTL active): update timing-wheel ht-slot back-pointers along the backward-shift chain from hole.
// local
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: tab: &i64-vec, tn: &i32-vec
func i64tShiftWheelLoop(tab []int64, tn []int32, w []int64, mask int64, seed int64, hole int64, cur int64) []int64 {
	k := alVecRef(tab, alWrap((itOffSlots() + alWrap(alShl(cur, 1)))))
	if (k == 0) {
		return w
	} else {
		home := (splitmix61Seeded(k, seed) & mask)
		if alTruthy(shiftNeededP(hole, cur, home, mask)) {
			nid := alVecRef(tn, cur)
			var w1 []int64 = func() any { if (nid >= 0) { return wh.wheelSetHt(w, nid, hole) }; return w }() // !unique
			return i64tShiftWheelLoop(tab, tn, w1, mask, seed, cur, (alWrap((cur + 1)) & mask))
		} else {
			return i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (alWrap((cur + 1)) & mask))
		}
	}
}

// Update timing-wheel back-pointers prior to deleting slot hole from tab.
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: tab: &i64-vec, tn: &i32-vec
func i64tShiftWheel(tab []int64, tn []int32, w []int64, hole int64) []int64 {
	mask := alVecRef(tab, itOffMask())
	seed := alVecRef(tab, itOffSeed())
	return i64tShiftWheelLoop(tab, tn, w, mask, seed, hole, (alWrap((hole + 1)) & mask))
}

// Pass 2 (TTL active): shift tnodes entries along the backward-shift chain and clear vacated tail to -1.
// local
// !unique: tn: !i32-vec, -> !i32-vec
// &borrow: tab: &i64-vec
func i64tShiftTnLoop(tab []int64, tn []int32, mask int64, seed int64, hole int64, cur int64) []int32 {
	k := alVecRef(tab, alWrap((itOffSlots() + alWrap(alShl(cur, 1)))))
	if (k == 0) {
		return i32VecSet(tn, hole, -1)
	} else {
		home := (splitmix61Seeded(k, seed) & mask)
		if alTruthy(shiftNeededP(hole, cur, home, mask)) {
			nid := alVecRef(tn, cur)
			return i64tShiftTnLoop(tab, i32VecSet(tn, hole, nid), mask, seed, cur, (alWrap((cur + 1)) & mask))
		} else {
			return i64tShiftTnLoop(tab, tn, mask, seed, hole, (alWrap((cur + 1)) & mask))
		}
	}
}

// Shift TTL node index side array prior to deleting slot hole from tab.
// !unique: tn: !i32-vec, -> !i32-vec
// &borrow: tab: &i64-vec
func i64tShiftTnodes(tab []int64, tn []int32, hole int64) []int32 {
	mask := alVecRef(tab, itOffMask())
	seed := alVecRef(tab, itOffSeed())
	return i64tShiftTnLoop(tab, tn, mask, seed, hole, (alWrap((hole + 1)) & mask))
}

// Pass 3: backward-shift [key, val] slots in tab and zero the vacated tail slot (0 tombstones).
// local
// !unique: tab: !i64-vec, -> !i64-vec
func i64tShiftTabLoop(tab []int64, mask int64, seed int64, hole int64, cur int64) []int64 {
	coff := alWrap((itOffSlots() + alWrap(alShl(cur, 1))))
	k := alVecRef(tab, coff)
	if (k == 0) {
		hoff := alWrap((itOffSlots() + alWrap(alShl(hole, 1))))
		return i64VecSet(i64VecSet(tab, hoff, 0), alWrap((hoff + 1)), 0)
	} else {
		home := (splitmix61Seeded(k, seed) & mask)
		if alTruthy(shiftNeededP(hole, cur, home, mask)) {
			v := alVecRef(tab, alWrap((coff + 1)))
			hoff := alWrap((itOffSlots() + alWrap(alShl(hole, 1))))
			var t1 []int64 = i64VecSet(i64VecSet(tab, hoff, k), alWrap((hoff + 1)), v) // !unique
			return i64tShiftTabLoop(t1, mask, seed, cur, (alWrap((cur + 1)) & mask))
		} else {
			return i64tShiftTabLoop(tab, mask, seed, hole, (alWrap((cur + 1)) & mask))
		}
	}
}

// Delete occupied nonzero slot hole via backward-shift deletion and decrement live count.
// !unique: tab: !i64-vec, -> !i64-vec
func i64tDelSlot(tab []int64, hole int64) []int64 {
	mask := alVecRef(tab, itOffMask())
	seed := alVecRef(tab, itOffSeed())
	cnt := alVecRef(tab, itOffCnt())
	var t1 []int64 = i64tShiftTabLoop(tab, mask, seed, hole, (alWrap((hole + 1)) & mask)) // !unique
	return i64VecSet(
		i64VecSet(t1, itOffCnt(), func() any { if (cnt > 0) { return alWrap((cnt - 1)) }; return 0 }()),
		itOffRet0(),
		1,
	)
}

// Delete key 0 if present, clearing has0/val0/nid0 and decrementing count; sets ret0=1 if deleted.
// !unique: tab: !i64-vec, -> !i64-vec
func i64tDelZero(tab []int64) []int64 {
	if (alVecRef(tab, itOffHas0()) == 0) {
		return i64VecSet(tab, itOffRet0(), 0)
	} else {
		cnt := alVecRef(tab, itOffCnt())
		return i64VecSet(
			i64VecSet(
				i64VecSet(i64VecSet(i64VecSet(tab, itOffHas0(), 0), itOffVal0(), 0), itOffNid0(), -1),
				itOffCnt(),
				func() any { if (cnt > 0) { return alWrap((cnt - 1)) }; return 0 }(),
			),
			itOffRet0(),
			1,
		)
	}
}

// Delete key from tab (non-TTL fast path with automatic hysteresis shrink); sets ret0=1 if deleted.
// !unique: tab: !i64-vec, -> !i64-vec
func i64tDel(tab []int64, key int64) []int64 {
	var t1 []int64 = func() any {
		if (key == 0) {
			return i64tDelZero(tab)
		} else {
			slot := i64tFindSlot(tab, key)
			if (slot < 0) {
				return i64VecSet(tab, itOffRet0(), 0)
			} else {
				return i64tDelSlot(tab, slot)
			}
		}
	}() // !unique
	if ((alVecRef(t1, itOffRet0()) == 1) && alTruthy(i64tShouldShrinkP(t1))) {
		return i64VecSet(i64tResizeCopy(t1, i64tShrinkTarget(t1)), itOffRet0(), 1)
	} else {
		return t1
	}
}

// Collect all live keys in tab into a list (descending scan, O(cap) no reverse).
// local
// &borrow: tab: &i64-vec
func i64tKeysLoop(tab []int64, i int64, acc []int64) []int64 {
	if (i < 0) {
		if (alVecRef(tab, itOffHas0()) == 1) {
			return alCons(0, acc)
		} else {
			return acc
		}
	} else {
		k := alVecRef(tab, alWrap((itOffSlots() + alWrap(alShl(i, 1)))))
		return i64tKeysLoop(
			tab,
			alWrap((i - 1)),
			func() any { if (k == 0) { return acc }; return alCons(k, acc) }(),
		)
	}
}

// Return all live keys stored in tab.
// &borrow: tab: &i64-vec
func i64tKeys(tab []int64) []int64 {
	return i64tKeysLoop(tab, alWrap((alVecRef(tab, itOffCap()) - 1)), nil)
}

// Header offset: slot capacity (power of two).
// local
func smOffCap() int64 {
	return 0
}

// Header offset: slot bitmask (cap - 1).
// local
func smOffMask() int64 {
	return 1
}

// Header offset: live entry count.
// local
func smOffCnt() int64 {
	return 2
}

// Header offset: slab bump pointer (bytes used).
// local
func smOffUsed() int64 {
	return 3
}

// Header offset: sum of live entry byte footprints in slab.
// local
func smOffLive() int64 {
	return 4
}

// Header offset: bump high-water mark into side bigs vector.
// local
func smOffBlen() int64 {
	return 5
}

// Header offset: count of live entries stored in side bigs vector.
// local
func smOffBlive() int64 {
	return 6
}

// Header offset: per-table 60-bit HashDoS seed.
// local
func smOffSeed() int64 {
	return 7
}

// Header offset: free-index stack depth in bfree.
// local
func smOffBfree() int64 {
	return 8
}

// Header offset: minimum initial slot capacity floor for shrink.
// local
func smOffIcap() int64 {
	return 9
}

// Header offset: minimum initial slab byte floor for shrink.
// local
func smOffIslab() int64 {
	return 10
}

// Header offset: scratch return slot 0.
// local
func smOffRet0() int64 {
	return 11
}

// Arena offset: start of interleaved [tag, slab_off] slots.
// local
func smOffSlots() int64 {
	return 12
}

// Hard maximum slot count for string meta tables (12 + 2*8388608 <= 33554432).
// local
func smMaxCap() int64 {
	return 8388608
}

// Hard maximum byte slab size per shard (256 MiB u8-vec-make limit).
// local
func smMaxSlab() int64 {
	return 268435456
}

// Hard maximum side-arena large-value slots per shard.
// local
func smMaxBigs() int64 {
	return 8388608
}

// Inline vtag sentinel identifying a zero-copy side-arena value (>= 1024 B) in bigs[vid].
// local
func smSideVal() int64 {
	return 16382
}

// Inline length sentinel marking an 8-byte slab header for keys >= 16383 B.
// local
func smLarge() int64 {
	return 16383
}

// Byte threshold at or above which string values are stored zero-copy in the side !vec str arena.
func strtSideThresh() int64 {
	return 1024
}

// Allocate a zero-initialized keyed string metadata vector with capacity >= init-cap, slab floor, and seed.
// !unique: -> !i64-vec
func strtNewMetaSeeded(initCap int64, initSlab int64, seed int64) []int64 {
	cap_2 := etsPow2Cap(initCap, smMaxCap())
	isl := align64(func() any { if (initSlab < 256) { return 256 }; return func() any { if (initSlab > 4194304) { return 4194304 }; return initSlab }() }())
	var m []int64 = i64VecMake(alWrap((smOffSlots() + alWrap(alShl(cap_2, 1)))), 0) // !unique
	return i64VecSet(
		i64VecSet(
			i64VecSet(
				i64VecSet(i64VecSet(m, smOffCap(), cap_2), smOffMask(), alWrap((cap_2 - 1))),
				smOffSeed(),
				seed,
			),
			smOffIcap(),
			cap_2,
		),
		smOffIslab(),
		isl,
	)
}

// Allocate an unseeded string metadata vector (seed = 0, slab floor 256 B) for standalone callers.
// !unique: -> !i64-vec
func strtNewMeta(initCap int64) []int64 {
	return strtNewMetaSeeded(initCap, 256, 0)
}

// Allocate an initial 64-byte-aligned byte slab (minimum 256 B, capped at 256 MiB).
// !unique: -> !u8-vec
func strtNewSlab(initBytes int64) []uint8 {
	sz := align64(func() any { if (initBytes < 256) { return 256 }; return func() any { if (initBytes > smMaxSlab()) { return smMaxSlab() }; return initBytes }() }())
	return u8VecMake(sz, 0)
}

// Read string table slot capacity.
// &borrow: meta: &i64-vec
func strtCap(meta []int64) int64 {
	return alVecRef(meta, smOffCap())
}

// Read string table slot mask (cap - 1).
// &borrow: meta: &i64-vec
func strtMask(meta []int64) int64 {
	return alVecRef(meta, smOffMask())
}

// Read string table live entry count.
// &borrow: meta: &i64-vec
func strtSize(meta []int64) int64 {
	return alVecRef(meta, smOffCnt())
}

// Read current slab bump pointer (bytes used).
// &borrow: meta: &i64-vec
func strtUsed(meta []int64) int64 {
	return alVecRef(meta, smOffUsed())
}

// Read current sum of live entry byte footprints in the slab.
// &borrow: meta: &i64-vec
func strtLive(meta []int64) int64 {
	return alVecRef(meta, smOffLive())
}

// Read the 60-bit per-table HashDoS seed stored in meta.
// &borrow: meta: &i64-vec
func strtSeed(meta []int64) int64 {
	return alVecRef(meta, smOffSeed())
}

// Read minimum initial slab byte floor stored in meta.
// &borrow: meta: &i64-vec
func strtInitSlab(meta []int64) int64 {
	return alVecRef(meta, smOffIslab())
}

// Read bump high-water mark of the side large-value vector.
// &borrow: meta: &i64-vec
func strtBigLen(meta []int64) int64 {
	return alVecRef(meta, smOffBlen())
}

// Read count of live values currently stored in the side large-value vector.
// &borrow: meta: &i64-vec
func strtBigLive(meta []int64) int64 {
	return alVecRef(meta, smOffBlive())
}

// Read free-index stack depth in bfree.
// &borrow: meta: &i64-vec
func strtBfreeLen(meta []int64) int64 {
	return alVecRef(meta, smOffBfree())
}

// True when inserting one new entry would reach the 75% load threshold.
// &borrow: meta: &i64-vec
func strtNeedsGrowP(meta []int64) bool {
	return (alWrap(alShl(alWrap((alVecRef(meta, smOffCnt()) + 1)), 2)) >= alWrap((alVecRef(meta, smOffCap()) * 3)))
}

// True iff meta can double its slot capacity without exceeding the 8,388,608-slot cap.
// &borrow: meta: &i64-vec
func strtCanGrowMetaP(meta []int64) bool {
	return (alVecRef(meta, smOffCap()) < smMaxCap())
}

// True iff appending need bytes will fit in slab (directly, via growth, or via compaction) within 256 MiB.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtCanFitSlabP(meta []int64, slab []uint8, need int64) bool {
	return ((alWrap((alVecRef(meta, smOffUsed()) + need)) <= alLen(slab)) ||
		(alWrap((alVecRef(meta, smOffUsed()) + need)) <= smMaxSlab()) ||
		(alWrap((alVecRef(meta, smOffLive()) + need)) <= smMaxSlab()))
}

// True iff allocating one new side large-value slot will succeed within the 8,388,608-entry cap.
// &borrow: meta: &i64-vec
func strtCanAllocBigP(meta []int64) bool {
	return ((alVecRef(meta, smOffBfree()) > 0) || (alVecRef(meta, smOffBlen()) < smMaxBigs()))
}

// True when slot load drops to <= 12.5% (or empty) above initial floor, triggering hysteresis-safe meta shrink.
// &borrow: meta: &i64-vec
func strtShouldShrinkMetaP(meta []int64) bool {
	cap_2 := alVecRef(meta, smOffCap())
	icap := alVecRef(meta, smOffIcap())
	cnt := alVecRef(meta, smOffCnt())
	return ((cap_2 > icap) && ((cnt == 0) || ((cap_2 >= 64) && (alWrap(alShl(cnt, 3)) <= cap_2))))
}

// Compute shrunk power-of-two slot capacity (>= init-cap, targeting <= 25% load post-shrink).
// &borrow: meta: &i64-vec
func strtShrinkMetaTarget(meta []int64) int64 {
	icap := alVecRef(meta, smOffIcap())
	need := alWrap(alShl(alVecRef(meta, smOffCnt()), 2))
	p := etsPow2Cap(func() any { if (need < 16) { return 16 }; return need }(), smMaxCap())
	if (p < icap) {
		return icap
	} else {
		return p
	}
}

// True when live slab bytes fall to 0 or <= 25% of slab capacity above init-slab.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtShouldShrinkSlabP(meta []int64, slab []uint8) bool {
	scap := alLen(slab)
	isl := alVecRef(meta, smOffIslab())
	live := alVecRef(meta, smOffLive())
	return ((scap > isl) && ((live == 0) || ((scap >= 4096) && (alWrap(alShl(live, 2)) <= scap))))
}

// True when all side large values have been deleted and the backing vector holds > 32 empty slots.
// &borrow: meta: &i64-vec, bigs: (&vec str)
func strtShouldResetBigsP(meta []int64, bigs []string) bool {
	return ((alVecRef(meta, smOffBlive()) == 0) && (alLen(bigs) > 32))
}

// Pack (h31, klen, vlen) for an inline (< 1024 B) value into a positive 59-bit slot tag.
// local
func packInlineTag(h31 int64, klen int64, vlen int64) int64 {
	if (klen < smLarge()) {
		return (alWrap(alShl(h31, 28)) | (alWrap(alShl(klen, 14)) | vlen))
	} else {
		return (alWrap(alShl(h31, 28)) | 268435455)
	}
}

// Pack (h31, klen) for a side-arena (>= 1024 B) value into a positive 59-bit slot tag.
// local
func packSideTag(h31 int64, klen int64) int64 {
	kt := func() any { if (klen < smLarge()) { return klen }; return smLarge() }()
	return (alWrap(alShl(h31, 28)) | (alWrap(alShl(kt, 14)) | smSideVal()))
}

// True iff tag denotes a large key (>= 16383 B) with a u32 klen header in slab.
// local
func tagLargeKeyP(tag int64) bool {
	return ((alShr(tag, 14) & smLarge()) == smLarge())
}

// True iff tag denotes a value stored zero-copy in side bigs[vid].
// local
func tagSideValP(tag int64) bool {
	return ((tag & smLarge()) == smSideVal())
}

// Extract 31-bit hash tag from slot tag.
// local
func tagH31(tag int64) int64 {
	return alShr(tag, 28)
}

// Extract inline klen (valid when not tag-large-key-p).
// local
func tagKlen(tag int64) int64 {
	return (alShr(tag, 14) & smLarge())
}

// Extract inline vlen (valid when neither tag-large-key-p nor tag-side-val-p).
// local
func tagVlen(tag int64) int64 {
	return (tag & smLarge())
}

// Total bytes required in slab for a (klen, vlen) entry (side values take only 4 B for u32 vid).
func strtEntryNeed(klen int64, vlen int64) int64 {
	if (vlen >= strtSideThresh()) {
		if (klen < smLarge()) {
			return alWrap((klen + 4))
		} else {
			return alWrap((8 + klen))
		}
	} else if (klen < smLarge()) {
		return alWrap((klen + vlen))
	} else {
		return alWrap((8 + alWrap((klen + vlen))))
	}
}

// Total bytes currently occupied in slab by slot s.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtSlotEntryBytes(meta []int64, slab []uint8, s int64) int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := alVecRef(meta, moff)
	soff := alVecRef(meta, alWrap((moff + 1)))
	if alTruthy(tagSideValP(tag)) {
		if alTruthy(tagLargeKeyP(tag)) {
			return alWrap((8 + u8VecU32At(slab, soff)))
		} else {
			return alWrap((tagKlen(tag) + 4))
		}
	} else if alTruthy(tagLargeKeyP(tag)) {
		return alWrap((8 + alWrap((u8VecU32At(slab, soff) + u8VecU32At(slab, alWrap((soff + 4)))))))
	} else {
		return alWrap((tagKlen(tag) + tagVlen(tag)))
	}
}

// Return side-arena value index vid >= 0 for slot s, or -1 if slot s stores its value inline in slab.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtSlotSideVid(meta []int64, slab []uint8, s int64) int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := alVecRef(meta, moff)
	if (!alTruthy(tagSideValP(tag))) {
		return -1
	} else {
		soff := alVecRef(meta, alWrap((moff + 1)))
		if alTruthy(tagLargeKeyP(tag)) {
			return u8VecU32At(slab, alWrap((soff + 4)))
		} else {
			return u8VecU32At(slab, alWrap((soff + tagKlen(tag))))
		}
	}
}

// Materialize n bytes at slab[off..off+n) into an immutable str while borrowing slab (used for <1 KiB only).
// local
// &borrow: slab: &u8-vec
func slabReadStr(slab []uint8, off int64, n int64) string {
	if (n == 0) {
		return ""
	} else if (n == 1) {
		return bytesByte(alVecRef(slab, off))
	} else if (n == 4) {
		return bytesU32(u8VecU32At(slab, off))
	} else {
		return bytesFromTvec(alVecSub(slab, off, alWrap((off + n))), 0, n)
	}
}

// Tail-recursive 7-byte u56 chunk comparison for strings longer than 14 bytes.
// local
// &borrow: slab: &u8-vec
func slabEqLong(slab []uint8, off int64, s string, i int64, n int64) bool {
	if (alWrap((i + 7)) > n) {
		tail := alWrap((n - 7))
		return (u8VecU56At(slab, alWrap((off + tail))) == bytesU56At(s, tail))
	} else if (u8VecU56At(slab, alWrap((off + i))) == bytesU56At(s, i)) {
		return slabEqLong(slab, off, s, alWrap((i + 7)), n)
	} else {
		return nil
	}
}

// Zero-allocation inline byte comparison of slab[off..off+n) against str s of length n.
// local
// &borrow: slab: &u8-vec
func slabEqStr(slab []uint8, off int64, s string, n int64) bool {
	if (n == 0) {
		return true
	} else if (n == 1) {
		return (alVecRef(slab, off) == alAt(s, 0))
	} else if (n == 2) {
		return (u8VecU16At(slab, off) == bytesU16At(s, 0))
	} else if (n == 3) {
		return ((u8VecU16At(slab, off) == bytesU16At(s, 0)) &&
			(alVecRef(slab, alWrap((off + 2))) == alAt(s, 2)))
	} else if (n <= 6) {
		d := alWrap((n - 4))
		return ((u8VecU32At(slab, off) == bytesU32At(s, 0)) &&
			(u8VecU32At(slab, alWrap((off + d))) == bytesU32At(s, d)))
	} else if (n == 7) {
		return (u8VecU56At(slab, off) == bytesU56At(s, 0))
	} else if (n <= 14) {
		d := alWrap((n - 7))
		return ((u8VecU56At(slab, off) == bytesU56At(s, 0)) &&
			(u8VecU56At(slab, alWrap((off + d))) == bytesU56At(s, d)))
	} else {
		return slabEqLong(slab, off, s, 0, n)
	}
}

// Check whether occupied slot with (tag, soff) matches (key, klen, h31).
// local
// &borrow: slab: &u8-vec
func slotKeyMatchP(slab []uint8, tag int64, soff int64, key string, klen int64, h31 int64) bool {
	if (!(tagH31(tag) == h31)) {
		return nil
	} else if alTruthy(tagLargeKeyP(tag)) {
		return ((u8VecU32At(slab, soff) == klen) && alTruthy(slabEqStr(slab, alWrap((soff + 8)), key, klen)))
	} else {
		return ((tagKlen(tag) == klen) && alTruthy(slabEqStr(slab, soff, key, klen)))
	}
}

// Linear probe for small key (klen < 16383): checks both h31 and klen in one integer compare.
// local
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtProbeSmall(meta []int64, slab []uint8, mask int64, key string, klen int64, wantHk int64, h31 int64, slot int64) int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(slot, 1))))
	tag := alVecRef(meta, moff)
	if (tag == 0) {
		return alWrap((-1 - slot))
	} else if ((alShr(tag, 14) == wantHk) &&
		alTruthy(slabEqStr(slab, alVecRef(meta, alWrap((moff + 1))), key, klen))) {
		return slot
	} else {
		return strtProbeSmall(meta, slab, mask, key, klen, wantHk, h31, (alWrap((slot + 1)) & mask))
	}
}

// Linear probe for large key (klen >= 16383).
// local
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtProbeLarge(meta []int64, slab []uint8, mask int64, key string, klen int64, h31 int64, slot int64) int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(slot, 1))))
	tag := alVecRef(meta, moff)
	if (tag == 0) {
		return alWrap((-1 - slot))
	} else if alTruthy(slotKeyMatchP(slab, tag, alVecRef(meta, alWrap((moff + 1))), key, klen, h31)) {
		return slot
	} else {
		return strtProbeLarge(meta, slab, mask, key, klen, h31, (alWrap((slot + 1)) & mask))
	}
}

// Locate string key: returns slot >= 0 on hit, or -(empty_slot + 1) < 0 on miss.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtFindSlot(meta []int64, slab []uint8, key string, h31 int64) int64 {
	mask := alVecRef(meta, smOffMask())
	klen := alLen(key)
	if (klen < smLarge()) {
		return strtProbeSmall(meta, slab, mask, key, klen, (alWrap(alShl(h31, 14)) | klen), h31, (h31 & mask))
	} else {
		return strtProbeLarge(meta, slab, mask, key, klen, h31, (h31 & mask))
	}
}

// Return the stored value at occupied slot s (zero-copy from bigs for >=1 KiB values).
// &borrow: meta: &i64-vec, slab: &u8-vec, bigs: (&vec str)
func strtSlotValAt(meta []int64, slab []uint8, bigs []string, s int64) string {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := alVecRef(meta, moff)
	soff := alVecRef(meta, alWrap((moff + 1)))
	if alTruthy(tagSideValP(tag)) {
		vid := func() any { if alTruthy(tagLargeKeyP(tag)) { return u8VecU32At(slab, alWrap((soff + 4))) }; return u8VecU32At(slab, alWrap((soff + tagKlen(tag)))) }()
		return alVecRef(bigs, vid)
	} else if alTruthy(tagLargeKeyP(tag)) {
		kl := u8VecU32At(slab, soff)
		vl := u8VecU32At(slab, alWrap((soff + 4)))
		return slabReadStr(slab, alWrap((alWrap((soff + 8)) + kl)), vl)
	} else {
		return slabReadStr(slab, alWrap((soff + tagKlen(tag))), tagVlen(tag))
	}
}

// Lookup string key in O(1), returning stored value (zero-copy for >=1 KiB) or nil if absent.
// &borrow: meta: &i64-vec, slab: &u8-vec, bigs: (&vec str)
func strtGet(meta []int64, slab []uint8, bigs []string, key string, h31 int64) *string {
	r := strtFindSlot(meta, slab, key, h31)
	if (r >= 0) {
		return strtSlotValAt(meta, slab, bigs, r)
	} else {
		panic("non-exhaustive")
	}
}

// Return t iff string key is present.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtHas(meta []int64, slab []uint8, key string, h31 int64) bool {
	return (strtFindSlot(meta, slab, key, h31) >= 0)
}

// True iff updating occupied inline slot s with a small value (<1024 B) fits in place in slab.
// &borrow: meta: &i64-vec
func strtSlotInplaceOkP(meta []int64, s int64, newVlen int64) bool {
	tag := alVecRef(meta, alWrap((smOffSlots() + alWrap(alShl(s, 1)))))
	return ((!alTruthy(tagLargeKeyP(tag))) &&
		(!alTruthy(tagSideValP(tag))) &&
		(newVlen < strtSideThresh()) &&
		(newVlen <= tagVlen(tag)))
}

// Overwrite an existing inline slot's value bytes in place in slab (0 bump advance).
// !unique: slab: !u8-vec, -> !u8-vec
// &borrow: meta: &i64-vec
func strtWriteSlabValInplace(meta []int64, slab []uint8, s int64, val string) []uint8 {
	vl := alLen(val)
	if (vl == 0) {
		return slab
	} else {
		moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
		kl := tagKlen(alVecRef(meta, moff))
		soff := alVecRef(meta, alWrap((moff + 1)))
		return u8VecCopyStr(slab, alWrap((soff + kl)), val)
	}
}

// Update meta tag and live byte count after an in-place inline value overwrite at slot s.
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaUpdateInplace(meta []int64, s int64, h31 int64, newVlen int64) []int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := alVecRef(meta, moff)
	kl := tagKlen(tag)
	oldVl := tagVlen(tag)
	live := alVecRef(meta, smOffLive())
	nt := packInlineTag(h31, kl, newVlen)
	return i64VecSet(i64VecSet(meta, moff, nt), smOffLive(), alWrap((live - alWrap((oldVl - newVlen)))))
}

// True iff appending need bytes fits in slab without compaction or growth.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtSlabFitsP(meta []int64, slab []uint8, need int64) bool {
	return (alWrap((alVecRef(meta, smOffUsed()) + need)) <= alLen(slab))
}

// True iff compacting dead slab bytes (dead >= live or hitting 256 MiB) should run instead of growing.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtSlabShouldCompactP(meta []int64, slab []uint8, need int64) bool {
	live := alVecRef(meta, smOffLive())
	used := alVecRef(meta, smOffUsed())
	return ((alWrap((live + need)) <= smMaxSlab()) &&
		((alWrap((used - live)) >= live) || (alWrap((used + need)) > smMaxSlab())))
}

// Compute 64-byte-aligned slab capacity >= max(256, min-bytes), capped at 256 MiB.
func strtSlabTargetCap(minBytes int64) int64 {
	if (minBytes > smMaxSlab()) {
		panic("acr_ets_core: string shard slab capacity exceeded")
	} else {
		a := align64(func() any { if (minBytes < 256) { return 256 }; return minBytes }())
		if (a > smMaxSlab()) {
			return smMaxSlab()
		} else {
			return a
		}
	}
}

// Compaction Pass 1: copy all live entries sequentially into fresh nslab while borrowing meta & old-slab.
// local
// !unique: nslab: !u8-vec, -> !u8-vec
// &borrow: meta: &i64-vec, oslab: &u8-vec
func strtCompactSlabLoop(meta []int64, oslab []uint8, nslab []uint8, s int64, cap_2 int64, cur int64) []uint8 {
	if (s >= cap_2) {
		return nslab
	} else {
		moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
		tag := alVecRef(meta, moff)
		if (tag == 0) {
			return strtCompactSlabLoop(meta, oslab, nslab, alWrap((s + 1)), cap_2, cur)
		} else {
			soff := alVecRef(meta, alWrap((moff + 1)))
			eb := strtSlotEntryBytes(meta, oslab, s)
			var ns1 []uint8 = func() any { if (eb > 0) { return u8VecCopy(nslab, cur, oslab, soff, eb) }; return nslab }() // !unique
			return strtCompactSlabLoop(meta, oslab, ns1, alWrap((s + 1)), cap_2, alWrap((cur + eb)))
		}
	}
}

// Allocate and populate a compacted slab targeting ~1.25x (live + need) bytes (tight memory footprint).
// !unique: -> !u8-vec
// &borrow: meta: &i64-vec, oslab: &u8-vec
func strtCompactSlab(meta []int64, oslab []uint8, need int64) []uint8 {
	live := alVecRef(meta, smOffLive())
	isl := alVecRef(meta, smOffIslab())
	req := alWrap((live + need))
	pad := alWrap((req + alShr(req, 2)))
	want := func() any { if (pad < isl) { return isl }; return pad }()
	tcap := strtSlabTargetCap(func() any { if (want > smMaxSlab()) { return req }; return want }())
	return strtCompactSlabLoop(meta, oslab, u8VecMake(tcap, 0), 0, alVecRef(meta, smOffCap()), 0)
}

// Allocate and populate a shrunk slab targeting max(init-slab, ~1.5x live bytes) after mass deletes.
// !unique: -> !u8-vec
// &borrow: meta: &i64-vec, oslab: &u8-vec
func strtShrinkSlab(meta []int64, oslab []uint8) []uint8 {
	live := alVecRef(meta, smOffLive())
	isl := alVecRef(meta, smOffIslab())
	want := alWrap((live + alShr(live, 1)))
	tcap := strtSlabTargetCap(func() any { if (want < isl) { return isl }; return want }())
	return strtCompactSlabLoop(meta, oslab, u8VecMake(tcap, 0), 0, alVecRef(meta, smOffCap()), 0)
}

// Compaction Pass 2: rewrite each live slot's slab_off to match compacted layout and reset used=live.
// local
// !unique: meta: !i64-vec, -> !i64-vec
// &borrow: oslab: &u8-vec
func strtCompactMetaLoop(meta []int64, oslab []uint8, s int64, cap_2 int64, cur int64) []int64 {
	if (s >= cap_2) {
		return i64VecSet(i64VecSet(meta, smOffUsed(), cur), smOffLive(), cur)
	} else {
		moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
		tag := alVecRef(meta, moff)
		if (tag == 0) {
			return strtCompactMetaLoop(meta, oslab, alWrap((s + 1)), cap_2, cur)
		} else {
			eb := strtSlotEntryBytes(meta, oslab, s)
			return strtCompactMetaLoop(
				i64VecSet(meta, alWrap((moff + 1)), cur),
				oslab,
				alWrap((s + 1)),
				cap_2,
				alWrap((cur + eb)),
			)
		}
	}
}

// Rewrite slot offsets in meta after strt-compact-slab or strt-shrink-slab while old slab is borrowed.
// !unique: meta: !i64-vec, -> !i64-vec
// &borrow: oslab: &u8-vec
func strtCompactMeta(meta []int64, oslab []uint8) []int64 {
	cap_2 := alVecRef(meta, smOffCap())
	return strtCompactMetaLoop(meta, oslab, 0, cap_2, 0)
}

// Grow slab by ~1.5x (up to 256 MiB) and bulk-copy used bytes via u8-vec-copy.
// !unique: -> !u8-vec
// &borrow: slab: &u8-vec
func strtGrowSlab(slab []uint8, used int64, need int64) []uint8 {
	scap := alLen(slab)
	g15 := alWrap((scap + alShr(scap, 1)))
	req := alWrap((used + need))
	reqp := alWrap((req + alShr(req, 3)))
	want := func() any { if (g15 > reqp) { return g15 }; return reqp }()
	ncap := strtSlabTargetCap(func() any { if (want > smMaxSlab()) { return req }; return want }())
	var ns []uint8 = u8VecMake(ncap, 0) // !unique
	if (used > 0) {
		return u8VecCopy(ns, 0, slab, 0, used)
	} else {
		return ns
	}
}

// Append inline (<1024 B val) (key, val) entry into slab at offset off.
// !unique: slab: !u8-vec, -> !u8-vec
func strtWriteSlabEntry(slab []uint8, off int64, key string, val string) []uint8 {
	kl := alLen(key)
	vl := alLen(val)
	if (kl < smLarge()) {
		var s1 []uint8 = func() any { if (kl > 0) { return u8VecCopyStr(slab, off, key) }; return slab }() // !unique
		if (vl > 0) {
			return u8VecCopyStr(s1, alWrap((off + kl)), val)
		} else {
			return s1
		}
	} else {
		var s0 []uint8 = u8VecSetU32(u8VecSetU32(slab, off, kl), alWrap((off + 4)), vl) // !unique
		var s1 []uint8 = func() any { if (kl > 0) { return u8VecCopyStr(s0, alWrap((off + 8)), key) }; return s0 }() // !unique
		if (vl > 0) {
			return u8VecCopyStr(s1, alWrap((alWrap((off + 8)) + kl)), val)
		} else {
			return s1
		}
	}
}

// Append side-arena (>=1024 B val) entry ([key][u32 vid] or [u32 klen][u32 vid][key]) into slab at off.
// !unique: slab: !u8-vec, -> !u8-vec
func strtWriteSlabSideEntry(slab []uint8, off int64, key string, vid int64) []uint8 {
	kl := alLen(key)
	if (kl < smLarge()) {
		var s1 []uint8 = func() any { if (kl > 0) { return u8VecCopyStr(slab, off, key) }; return slab }() // !unique
		return u8VecSetU32(s1, alWrap((off + kl)), vid)
	} else {
		var s0 []uint8 = u8VecSetU32(u8VecSetU32(slab, off, kl), alWrap((off + 4)), vid) // !unique
		if (kl > 0) {
			return u8VecCopyStr(s0, alWrap((off + 8)), key)
		} else {
			return s0
		}
	}
}

// Write inline-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaWriteSlot(meta []int64, s int64, h31 int64, klen int64, vlen int64, newOff int64, need int64, oldBytes int64, isNew bool) []int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := packInlineTag(h31, klen, vlen)
	cnt := alVecRef(meta, smOffCnt())
	live := alVecRef(meta, smOffLive())
	var m1 []int64 = i64VecSet(i64VecSet(meta, moff, tag), alWrap((moff + 1)), newOff) // !unique
	var m2 []int64 = i64VecSet(
		i64VecSet(m1, smOffUsed(), alWrap((newOff + need))),
		smOffLive(),
		alWrap((alWrap((live - oldBytes)) + need)),
	) // !unique
	if alTruthy(isNew) {
		return i64VecSet(m2, smOffCnt(), alWrap((cnt + 1)))
	} else {
		return m2
	}
}

// Write side-val slot s and update cnt/used/live (old-bytes=0 on fresh insert).
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaWriteSideSlot(meta []int64, s int64, h31 int64, klen int64, newOff int64, need int64, oldBytes int64, isNew bool) []int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := packSideTag(h31, klen)
	cnt := alVecRef(meta, smOffCnt())
	live := alVecRef(meta, smOffLive())
	var m1 []int64 = i64VecSet(i64VecSet(meta, moff, tag), alWrap((moff + 1)), newOff) // !unique
	var m2 []int64 = i64VecSet(
		i64VecSet(m1, smOffUsed(), alWrap((newOff + need))),
		smOffLive(),
		alWrap((alWrap((live - oldBytes)) + need)),
	) // !unique
	if alTruthy(isNew) {
		return i64VecSet(m2, smOffCnt(), alWrap((cnt + 1)))
	} else {
		return m2
	}
}

// Update meta counters when allocating one side large-value slot (from bfree if non-empty, else bump).
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaAllocBig(meta []int64, fromFree bool) []int64 {
	blive := alVecRef(meta, smOffBlive())
	if alTruthy(fromFree) {
		bf := alVecRef(meta, smOffBfree())
		return i64VecSet(i64VecSet(meta, smOffBfree(), alWrap((bf - 1))), smOffBlive(), alWrap((blive + 1)))
	} else {
		blen := alVecRef(meta, smOffBlen())
		return i64VecSet(i64VecSet(meta, smOffBlen(), alWrap((blen + 1))), smOffBlive(), alWrap((blive + 1)))
	}
}

// Update meta counters when freeing one side large-value slot onto bfree.
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaFreeBig(meta []int64) []int64 {
	bf := alVecRef(meta, smOffBfree())
	blive := alVecRef(meta, smOffBlive())
	return i64VecSet(
		i64VecSet(meta, smOffBfree(), alWrap((bf + 1))),
		smOffBlive(),
		func() any { if (blive > 0) { return alWrap((blive - 1)) }; return 0 }(),
	)
}

// Reset side-arena bump/freelist counters after reclaiming an empty bigs vector.
// !unique: meta: !i64-vec, -> !i64-vec
func strtMetaResetBigs(meta []int64) []int64 {
	return i64VecSet(i64VecSet(meta, smOffBlen(), 0), smOffBfree(), 0)
}

// Copy [i..n) entries from src string vector into fresh dst string vector.
// local
// !unique: dst: (!vec str), -> (!vec str)
// &borrow: src: (&vec str)
func copyStrVec(src []string, dst []string, i int64, n int64) []string {
	if (i >= n) {
		return dst
	} else {
		return copyStrVec(src, vecSet(dst, i, alVecRef(src, i)), alWrap((i + 1)), n)
	}
}

// Grow side bigs vector by ~1.5x (min 16, max 8,388,608) while preserving indices.
// !unique: -> (!vec str)
// &borrow: bigs: (&vec str)
func strtGrowBigs(bigs []string) []string {
	ocap := alLen(bigs)
	g15 := func() any { if (ocap < 16) { return 16 }; return alWrap((ocap + alShr(ocap, 1))) }()
	ncap := func() any { if (g15 > smMaxBigs()) { return smMaxBigs() }; return g15 }()
	return copyStrVec(bigs, vecMake(ncap, ""), 0, ocap)
}

// Copy [i..n) entries from src i32-vec into fresh dst i32-vec.
// local
// !unique: dst: !i32-vec, -> !i32-vec
// &borrow: src: &i32-vec
func copyI32Vec(src []int32, dst []int32, i int64, n int64) []int32 {
	if (i >= n) {
		return dst
	} else {
		return copyI32Vec(src, i32VecSet(dst, i, alVecRef(src, i)), alWrap((i + 1)), n)
	}
}

// Grow bfree i32-vec to match ncap (matching bigs capacity so freeing never overflows bfree).
// !unique: -> !i32-vec
// &borrow: bfree: &i32-vec
func strtGrowBfree(bfree []int32, bfreeLen int64, ncap int64) []int32 {
	return copyI32Vec(bfree, i32VecMake(ncap, 0), 0, bfreeLen)
}

// Rehash one (tag, soff) slot into an empty bucket of resized meta dst.
// local
// !unique: dst: !i64-vec, -> !i64-vec
func strtRehashPut(dst []int64, tag int64, soff int64, slot int64, nmask int64) []int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(slot, 1))))
	if (alVecRef(dst, moff) == 0) {
		return i64VecSet(i64VecSet(dst, moff, tag), alWrap((moff + 1)), soff)
	} else {
		return strtRehashPut(dst, tag, soff, (alWrap((slot + 1)) & nmask), nmask)
	}
}

// Single-pass meta resize loop: rehashes directly from stored h31 without touching slab.
// local
// !unique: dst: !i64-vec, -> !i64-vec
// &borrow: old: &i64-vec
func strtMetaResizeLoop(old []int64, dst []int64, i int64, ocap int64, nmask int64) []int64 {
	if (i >= ocap) {
		return dst
	} else {
		moff := alWrap((smOffSlots() + alWrap(alShl(i, 1))))
		tag := alVecRef(old, moff)
		if (tag == 0) {
			return strtMetaResizeLoop(old, dst, alWrap((i + 1)), ocap, nmask)
		} else {
			soff := alVecRef(old, alWrap((moff + 1)))
			return strtMetaResizeLoop(
				old,
				strtRehashPut(dst, tag, soff, (tagH31(tag) & nmask), nmask),
				alWrap((i + 1)),
				ocap,
				nmask,
			)
		}
	}
}

// Allocate a string metadata table of capacity ncap and rehash all entries in one pass (preserving headers).
// !unique: -> !i64-vec
// &borrow: old: &i64-vec
func strtMetaResizeCopy(old []int64, ncap int64) []int64 {
	if (ncap > smMaxCap()) {
		panic("acr_ets_core: string shard capacity exceeded")
	} else {
		ocap := alVecRef(old, smOffCap())
		nmask := alWrap((ncap - 1))
		var d0 []int64 = i64VecMake(alWrap((smOffSlots() + alWrap(alShl(ncap, 1)))), 0) // !unique
		var d1 []int64 = i64VecSet(
			i64VecSet(i64VecSet(d0, smOffCap(), ncap), smOffMask(), nmask),
			smOffCnt(),
			alVecRef(old, smOffCnt()),
		) // !unique
		var d2 []int64 = i64VecSet(
			i64VecSet(
				i64VecSet(d1, smOffUsed(), alVecRef(old, smOffUsed())),
				smOffLive(),
				alVecRef(old, smOffLive()),
			),
			smOffBlen(),
			alVecRef(old, smOffBlen()),
		) // !unique
		var d3 []int64 = i64VecSet(
			i64VecSet(
				i64VecSet(d2, smOffBlive(), alVecRef(old, smOffBlive())),
				smOffSeed(),
				alVecRef(old, smOffSeed()),
			),
			smOffBfree(),
			alVecRef(old, smOffBfree()),
		) // !unique
		var d4 []int64 = i64VecSet(
			i64VecSet(d3, smOffIcap(), alVecRef(old, smOffIcap())),
			smOffIslab(),
			alVecRef(old, smOffIslab()),
		) // !unique
		return strtMetaResizeLoop(old, d4, 0, ocap, nmask)
	}
}

// Allocate a 2x-capacity string metadata table and rehash all entries in one pass.
// !unique: -> !i64-vec
// &borrow: old: &i64-vec
func strtMetaGrowCopy(old []int64) []int64 {
	ocap := alVecRef(old, smOffCap())
	if (ocap >= smMaxCap()) {
		panic("acr_ets_core: string shard capacity exceeded")
	} else {
		return strtMetaResizeCopy(old, alWrap(alShl(ocap, 1)))
	}
}

// Find the exact slot in resized nmeta carrying (tag, soff) by probing from (tag-h31 & nmask).
// local
// &borrow: nmeta: &i64-vec
func strtFindBySoff(nmeta []int64, tag int64, soff int64, slot int64, nmask int64) int64 {
	moff := alWrap((smOffSlots() + alWrap(alShl(slot, 1))))
	nt := alVecRef(nmeta, moff)
	if (nt == 0) {
		return -1
	} else if ((nt == tag) && (alVecRef(nmeta, alWrap((moff + 1))) == soff)) {
		return slot
	} else {
		return strtFindBySoff(nmeta, tag, soff, (alWrap((slot + 1)) & nmask), nmask)
	}
}

// Remap TTL node back-index array from old meta slots to resized nmeta slots.
// !unique: ntn: !i32-vec, -> !i32-vec
// &borrow: old: &i64-vec, nmeta: &i64-vec, otn: &i32-vec
func strtRemapTnodes(old []int64, nmeta []int64, otn []int32, ntn []int32, i int64, ocap int64) []int32 {
	if (i >= ocap) {
		return ntn
	} else {
		nid := alVecRef(otn, i)
		if (nid < 0) {
			return strtRemapTnodes(old, nmeta, otn, ntn, alWrap((i + 1)), ocap)
		} else {
			moff := alWrap((smOffSlots() + alWrap(alShl(i, 1))))
			tag := alVecRef(old, moff)
			soff := alVecRef(old, alWrap((moff + 1)))
			nmask := alVecRef(nmeta, smOffMask())
			ns := strtFindBySoff(nmeta, tag, soff, (tagH31(tag) & nmask), nmask)
			return strtRemapTnodes(
				old,
				nmeta,
				otn,
				func() any { if (ns >= 0) { return i32VecSet(ntn, ns, nid) }; return ntn }(),
				alWrap((i + 1)),
				ocap,
			)
		}
	}
}

// Remap timing-wheel ht-slot back-pointers from old meta slots to resized nmeta slots.
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: old: &i64-vec, nmeta: &i64-vec, otn: &i32-vec
func strtRemapWheel(old []int64, nmeta []int64, otn []int32, w []int64, i int64, ocap int64) []int64 {
	if (i >= ocap) {
		return w
	} else {
		nid := alVecRef(otn, i)
		if (nid < 0) {
			return strtRemapWheel(old, nmeta, otn, w, alWrap((i + 1)), ocap)
		} else {
			moff := alWrap((smOffSlots() + alWrap(alShl(i, 1))))
			tag := alVecRef(old, moff)
			soff := alVecRef(old, alWrap((moff + 1)))
			nmask := alVecRef(nmeta, smOffMask())
			ns := strtFindBySoff(nmeta, tag, soff, (tagH31(tag) & nmask), nmask)
			return strtRemapWheel(
				old,
				nmeta,
				otn,
				func() any { if (ns >= 0) { return wh.wheelSetHt(w, nid, ns) }; return w }(),
				alWrap((i + 1)),
				ocap,
			)
		}
	}
}

// Backward-shift Pass 1 (TTL active): update wheel ht-slot back-pointers using unmodified meta.
// local
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: meta: &i64-vec, tn: &i32-vec
func strtShWhLoop(meta []int64, tn []int32, w []int64, mask int64, hole int64, cur int64) []int64 {
	tag := alVecRef(meta, alWrap((smOffSlots() + alWrap(alShl(cur, 1)))))
	if (tag == 0) {
		return w
	} else if alTruthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask)) {
		nid := alVecRef(tn, cur)
		var w1 []int64 = func() any { if (nid >= 0) { return wh.wheelSetHt(w, nid, hole) }; return w }() // !unique
		return strtShWhLoop(meta, tn, w1, mask, cur, (alWrap((cur + 1)) & mask))
	} else {
		return strtShWhLoop(meta, tn, w, mask, hole, (alWrap((cur + 1)) & mask))
	}
}

// Update timing-wheel ht-slot back-pointers prior to deleting slot hole from string meta.
// !unique: w: !i64-vec, -> !i64-vec
// &borrow: meta: &i64-vec, tn: &i32-vec
func strtShiftWheel(meta []int64, tn []int32, w []int64, hole int64) []int64 {
	mask := alVecRef(meta, smOffMask())
	return strtShWhLoop(meta, tn, w, mask, hole, (alWrap((hole + 1)) & mask))
}

// Backward-shift Pass 2 (TTL active): shift tnodes entries and clear vacated tail to -1.
// local
// !unique: tn: !i32-vec, -> !i32-vec
// &borrow: meta: &i64-vec
func strtShTnLoop(meta []int64, tn []int32, mask int64, hole int64, cur int64) []int32 {
	tag := alVecRef(meta, alWrap((smOffSlots() + alWrap(alShl(cur, 1)))))
	if (tag == 0) {
		return i32VecSet(tn, hole, -1)
	} else if alTruthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask)) {
		nid := alVecRef(tn, cur)
		return strtShTnLoop(meta, i32VecSet(tn, hole, nid), mask, cur, (alWrap((cur + 1)) & mask))
	} else {
		return strtShTnLoop(meta, tn, mask, hole, (alWrap((cur + 1)) & mask))
	}
}

// Shift TTL node index side array prior to deleting slot hole from string meta.
// !unique: tn: !i32-vec, -> !i32-vec
// &borrow: meta: &i64-vec
func strtShiftTnodes(meta []int64, tn []int32, hole int64) []int32 {
	mask := alVecRef(meta, smOffMask())
	return strtShTnLoop(meta, tn, mask, hole, (alWrap((hole + 1)) & mask))
}

// Backward-shift Pass 3: shift [tag, slab_off] slots in meta and zero vacated tail (0 tombstones).
// local
// !unique: meta: !i64-vec, -> !i64-vec
func strtShMetaLoop(meta []int64, mask int64, hole int64, cur int64) []int64 {
	coff := alWrap((smOffSlots() + alWrap(alShl(cur, 1))))
	tag := alVecRef(meta, coff)
	if (tag == 0) {
		hoff := alWrap((smOffSlots() + alWrap(alShl(hole, 1))))
		return i64VecSet(i64VecSet(meta, hoff, 0), alWrap((hoff + 1)), 0)
	} else if alTruthy(shiftNeededP(hole, cur, (tagH31(tag) & mask), mask)) {
		soff := alVecRef(meta, alWrap((coff + 1)))
		hoff := alWrap((smOffSlots() + alWrap(alShl(hole, 1))))
		var m1 []int64 = i64VecSet(i64VecSet(meta, hoff, tag), alWrap((hoff + 1)), soff) // !unique
		return strtShMetaLoop(m1, mask, cur, (alWrap((cur + 1)) & mask))
	} else {
		return strtShMetaLoop(meta, mask, hole, (alWrap((cur + 1)) & mask))
	}
}

// Delete occupied string slot hole via backward-shift and decrement cnt and slab-live.
// !unique: meta: !i64-vec, -> !i64-vec
// &borrow: slab: &u8-vec
func strtDelSlot(meta []int64, slab []uint8, hole int64) []int64 {
	eb := strtSlotEntryBytes(meta, slab, hole)
	mask := alVecRef(meta, smOffMask())
	cnt := alVecRef(meta, smOffCnt())
	live := alVecRef(meta, smOffLive())
	var m1 []int64 = strtShMetaLoop(meta, mask, hole, (alWrap((hole + 1)) & mask)) // !unique
	return i64VecSet(
		i64VecSet(m1, smOffCnt(), func() any { if (cnt > 0) { return alWrap((cnt - 1)) }; return 0 }()),
		smOffLive(),
		func() any { if (live > eb) { return alWrap((live - eb)) }; return 0 }(),
	)
}

// Materialize the stored key string at occupied slot s.
// local
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtSlotKeyAt(meta []int64, slab []uint8, s int64) string {
	moff := alWrap((smOffSlots() + alWrap(alShl(s, 1))))
	tag := alVecRef(meta, moff)
	soff := alVecRef(meta, alWrap((moff + 1)))
	if alTruthy(tagLargeKeyP(tag)) {
		return slabReadStr(slab, alWrap((soff + 8)), u8VecU32At(slab, soff))
	} else {
		return slabReadStr(slab, soff, tagKlen(tag))
	}
}

// Collect all live string keys in descending slot order (O(cap), no sort or reverse).
// local
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtKeysLoop(meta []int64, slab []uint8, i int64, acc []string) []string {
	if (i < 0) {
		return acc
	} else if (alVecRef(meta, alWrap((smOffSlots() + alWrap(alShl(i, 1))))) == 0) {
		return strtKeysLoop(meta, slab, alWrap((i - 1)), acc)
	} else {
		return strtKeysLoop(meta, slab, alWrap((i - 1)), alCons(strtSlotKeyAt(meta, slab, i), acc))
	}
}

// Return all live string keys currently stored in the hybrid table.
// &borrow: meta: &i64-vec, slab: &u8-vec
func strtKeys(meta []int64, slab []uint8) []string {
	return strtKeysLoop(meta, slab, alWrap((alVecRef(meta, smOffCap()) - 1)), nil)
}

// Read all present keys from a batch list into (key . val) pairs using the table's HashDoS seed.
// &borrow: meta: &i64-vec, slab: &u8-vec, bigs: (&vec str)
func strtReadMany(meta []int64, slab []uint8, bigs []string, keys []string, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		v := strtGet(meta, slab, bigs, k, hashStr31(hashStr60Seeded(k, strtSeed(meta))))
		return strtReadMany(
			meta,
			slab,
			bigs,
			alTail(keys),
			func() any { if (v == nil) { return acc }; return alCons(alCons(k, v), acc) }(),
		)
	}
}

