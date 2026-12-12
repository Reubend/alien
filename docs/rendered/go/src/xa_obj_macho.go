// [Alien pure view (go) | 82 fns, 0 structs | 0 effectful]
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
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format.
func xaMachoPackVer(major any, minor any, patch any) any {
	return (alWrap(alShl((major & 65535), 16)) | (alWrap(alShl((minor & 255), 8)) | (patch & 255)))
}

// Align a non-negative byte offset up to a power-of-two boundary.
func xaMachoAlignUp(n any, align any) any {
	rem := (n & alWrap((align - 1)))
	if (rem == 0) {
		return n
	} else {
		return alWrap((n + alWrap((align - rem))))
	}
}

// Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id.
func xaMachoPlatformId(os any) any {
	if alEqual(os, "darwin") {
		return 1
	} else if alEqual(os, "ios") {
		return 2
	} else if alEqual(os, "ios-sim") {
		return 7
	} else {
		panic(alCat("xa-obj-macho-emit: unsupported Apple OS: ", alStr(os)))
	}
}

// Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim).
func xaMachoDefaultMinos(os any) any {
	if alEqual(os, "darwin") {
		return xaMachoPackVer(14, 0, 0)
	} else {
		return xaMachoPackVer(17, 0, 0)
	}
}

// Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal.
func xaMachoSecOrd(sec any) any {
	if alEq(sec, alSym("text")) {
		return 1
	} else if alEq(sec, alSym("data")) {
		return 2
	} else if alEq(sec, alSym("bss")) {
		return 3
	} else {
		panic(alCat("xa-obj-macho-emit: invalid section: ", alStr(sec)))
	}
}

// Return the segment-relative virtual address base of a 1-based Mach-O section ordinal.
func xaMachoSecBase(ord any, dataAddr any, bssAddr any) any {
	if (ord == 1) {
		return 0
	} else if (ord == 2) {
		return dataAddr
	} else if (ord == 3) {
		return bssAddr
	} else {
		panic(alCat("xa-obj-macho-emit: invalid section ordinal: ", alStr(ord)))
	}
}

// Push a single unsigned byte onto a reversed byte accumulator.
func xaMachoPushU8(v any, acc any) any {
	return alCons((v & 255), acc)
}

// Push a 16-bit little-endian integer onto a reversed byte accumulator.
func xaMachoPushU16(v any, acc any) any {
	return alCons((alShr(v, 8) & 255), alCons((v & 255), acc))
}

// Push a 32-bit little-endian integer onto a reversed byte accumulator.
func xaMachoPushU32(v any, acc any) any {
	return alCons((alShr(v, 24) & 255), alCons((alShr(v, 16) & 255), alCons((alShr(v, 8) & 255), alCons((v & 255), acc))))
}

// Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement).
func xaMachoPushU64(v any, acc any) any {
	lo := (v & 4294967295)
	hi := (alShr(v, 32) & 4294967295)
	return xaMachoPushU32(hi, xaMachoPushU32(lo, acc))
}

// Push `cnt` zero bytes onto a reversed byte accumulator.
func xaMachoPushZeros(cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		return xaMachoPushZeros(alWrap((cnt - 1)), alCons(0, acc))
	}
}

// Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`.
func xaMachoPushStrLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaMachoPushStrLoop(s, alWrap((i + 1)), n, alCons((alAt(s, i) & 255), acc))
	}
}

// Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator.
func xaMachoPushFixedStr(s any, width any, acc any) any {
	n := alLen(s)
	take := func() any { if (n > width) { return width }; return n }()
	a1 := xaMachoPushStrLoop(s, 0, take, acc)
	return xaMachoPushZeros(alWrap((width - take)), a1)
}

// Convert a vector of byte integers into a plain list of byte integers.
func xaMachoVecToListLoop(v any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaMachoVecToListLoop(v, alWrap((i + 1)), n, alCons((alVecRef(v, i) & 255), acc))
	}
}

// Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
func xaMachoCloseBlk(blk any, done any) any {
	if (blk == nil) {
		return done
	} else {
		return alCons(bytesConcat(reverse(blk)), done)
	}
}

// Join a reversed list of finished chunk strings into one flat string ("" when empty).
func xaMachoJoinDone(done any) any {
	if (done == nil) {
		return ""
	} else {
		return bytesConcat(reverse(done))
	}
}

// Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
// so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
func xaMachoBlistStrLoop(bs any, blk any, nblk any, done any) any {
	if (bs == nil) {
		return xaMachoJoinDone(xaMachoCloseBlk(blk, done))
	} else if (nblk >= 1024) {
		return xaMachoBlistStrLoop(bs, nil, 0, xaMachoCloseBlk(blk, done))
	} else if ((!(alTail(bs) == nil)) &&
		(!(alTail(alTail(bs)) == nil)) &&
		(!(alTail(alTail(alTail(bs))) == nil))) {
		w := ((alHead(bs) & 255) | (alWrap(alShl((alHead(alTail(bs)) & 255), 8)) | (alWrap(alShl((alHead(alTail(alTail(bs))) & 255), 16)) | alWrap(alShl((alHead(alTail(alTail(alTail(bs)))) & 255), 24)))))
		return xaMachoBlistStrLoop(
			alTail(alTail(alTail(alTail(bs)))),
			alCons(bytesU32(w), blk),
			alWrap((nblk + 1)),
			done,
		)
	} else {
		return xaMachoBlistStrLoop(
			alTail(bs),
			alCons(bytesByte((alHead(bs) & 255)), blk),
			alWrap((nblk + 1)),
			done,
		)
	}
}

// Convert raw section bytes (list of ints, vector of ints, or string) into a flat string.
func xaMachoBytesStr(bs any) any {
	if (bs == nil) {
		return ""
	} else if stringp(bs) {
		return bs
	} else if vecp(bs) {
		return xaMachoBlistStrLoop(xaMachoVecToListLoop(bs, 0, alLen(bs), nil), nil, 0, nil)
	} else if pairp(bs) {
		return xaMachoBlistStrLoop(bs, nil, 0, nil)
	} else {
		panic("xa-obj-macho-emit: section bytes must be list, vec, or string")
	}
}

// Return a string of n zero bytes (n is a small alignment pad).
func xaMachoZerosStr(n any) any {
	return xaMachoBlistStrLoop(xaMachoPushZeros(n, nil), nil, 0, nil)
}

// Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends).
func xaMachoU64Str(v any) any {
	if ((v >= -1152921504606846976) && (v <= 1152921504606846975)) {
		return bytesU64(v)
	} else {
		u := func() any { if (v < 0) { return (v + alBigInt("18446744073709551616")) }; return v }()
		lo := alMod(u, 4294967296)
		hi := alMod(alDiv((u - lo), 4294967296), 4294967296)
		return bytesConcat([]any{bytesU32(lo), bytesU32(hi)})
	}
}

// Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends.
// local
func xaMachoPatchDataStr(s any, pos any, pats any, acc any) any {
	if (pats == nil) {
		if (acc == nil) {
			return s
		} else {
			return bytesConcat(reverse(alCons(alSub(s, pos, alLen(s)), acc)))
		}
	} else {
		p := alHead(pats)
		off := alHead(p)
		if (off < pos) {
			panic(alCat("xa-obj-macho-emit: overlapping .data relocations at offset ", alStr(off)))
		} else {
			return xaMachoPatchDataStr(
				s,
				alWrap((off + 8)),
				alTail(pats),
				alCons(xaMachoU64Str(alTail(p)), alCons(alSub(s, pos, off), acc)),
			)
		}
	}
}

// Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper).
func xaMachoDedupStrsLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		s := alHead(xs)
		if alHas(seen, s) {
			return xaMachoDedupStrsLoop(alTail(xs), seen, acc)
		} else {
			return xaMachoDedupStrsLoop(alTail(xs), alPut(seen, s, true), alCons(s, acc))
		}
	}
}

// Merge two sorted string lists in ascending order.
func xaMachoMergeStrs(a any, b any, acc any) any {
	if (a == nil) {
		return xaAppendFast(reverse(acc), b)
	} else if (b == nil) {
		return xaAppendFast(reverse(acc), a)
	} else if (xaStrCmp(alHead(a), alHead(b)) <= 0) {
		return xaMachoMergeStrs(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaMachoMergeStrs(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Pairwise bottom-up merge pass over a list of sorted string runs.
func xaMachoMergeStrRuns(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaMachoMergeStrRuns(
			alTail(alTail(runs)),
			alCons(xaMachoMergeStrs(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Wrap each element in a singleton run for bottom-up merge sort.
func xaMachoWrapRuns(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaMachoWrapRuns(alTail(xs), alCons([]any{alHead(xs)}, acc))
	}
}

// Bottom-up merge-sort driver for string runs.
func xaMachoSortStrRuns(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaMachoSortStrRuns(xaMachoMergeStrRuns(runs, nil))
	}
}

// Sort and deduplicate a list of symbol name strings deterministically.
func xaMachoSortDedupStrs(xs any) any {
	return xaMachoSortStrRuns(xaMachoWrapRuns(xaMachoDedupStrsLoop(xs, map[any]any{}, nil), nil))
}

// Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
// When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
func xaMachoMergeRelocs(a any, b any, acc any) any {
	if (a == nil) {
		return xaAppendFast(reverse(acc), b)
	} else if (b == nil) {
		return xaAppendFast(reverse(acc), a)
	} else if (alHead(alHead(a)) >= alHead(alHead(b))) {
		return xaMachoMergeRelocs(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaMachoMergeRelocs(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Pairwise bottom-up merge pass over sorted relocation runs.
func xaMachoMergeRelocRuns(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaMachoMergeRelocRuns(
			alTail(alTail(runs)),
			alCons(xaMachoMergeRelocs(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Bottom-up merge-sort driver for relocation runs.
func xaMachoSortRelocRuns(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaMachoSortRelocRuns(xaMachoMergeRelocRuns(runs, nil))
	}
}

// Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order.
func xaMachoRelocsDescP(xs any, prevK any) any {
	if (xs == nil) {
		return true
	} else if (alHead(alHead(xs)) > prevK) {
		return nil
	} else {
		return xaMachoRelocsDescP(alTail(xs), alHead(alHead(xs)))
	}
}

// Take all leading relocation entries whose r_address equals k, preserving their original relative order.
func xaMachoTakeEqRelocs(xs any, k any, acc any) any {
	if ((!(xs == nil)) && (alHead(alHead(xs)) == k)) {
		return xaMachoTakeEqRelocs(alTail(xs), k, alCons(alHead(xs), acc))
	} else {
		return alCons(reverse(acc), xs)
	}
}

// Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output).
func xaMachoRelocRunsLoop(xs any, prevK any, curRun any, runs any) any {
	if (xs == nil) {
		return reverse(func() any { if (curRun == nil) { return runs }; return alCons(curRun, runs) }())
	} else {
		k := alHead(alHead(xs))
		gr := xaMachoTakeEqRelocs(xs, k, nil)
		grp := alHead(gr)
		rest := alTail(gr)
		if (curRun == nil) {
			return xaMachoRelocRunsLoop(rest, k, grp, runs)
		} else if (k > prevK) {
			return xaMachoRelocRunsLoop(rest, k, xaAppendFast(grp, curRun), runs)
		} else {
			return xaMachoRelocRunsLoop(rest, k, grp, alCons(curRun, runs))
		}
	}
}

// Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
// preserving ADDEND-before-target ordering at identical r_address.
func xaMachoSortRelocsDesc(rels any) any {
	if ((rels == nil) || (alTail(rels) == nil)) {
		return rels
	} else if alTruthy(xaMachoRelocsDescP(alTail(rels), alHead(alHead(rels)))) {
		return rels
	} else {
		return xaMachoSortRelocRuns(xaMachoRelocRunsLoop(rels, 0, nil, nil))
	}
}

// Merge two ascending integer lists, dropping duplicates.
func xaMachoMergeIntsAsc(a any, b any, acc any) any {
	if (a == nil) {
		return xaAppendFast(reverse(acc), b)
	} else if (b == nil) {
		return xaAppendFast(reverse(acc), a)
	} else if (alHead(a) < alHead(b)) {
		return xaMachoMergeIntsAsc(alTail(a), b, alCons(alHead(a), acc))
	} else if (alHead(a) > alHead(b)) {
		return xaMachoMergeIntsAsc(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaMachoMergeIntsAsc(alTail(a), alTail(b), alCons(alHead(a), acc))
	}
}

// Pairwise bottom-up merge pass over ascending integer runs.
func xaMachoMergeIntRuns(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaMachoMergeIntRuns(
			alTail(alTail(runs)),
			alCons(xaMachoMergeIntsAsc(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Bottom-up merge-sort driver for ascending deduplicated integer lists.
func xaMachoSortIntRuns(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaMachoSortIntRuns(xaMachoMergeIntRuns(runs, nil))
	}
}

// Sort and deduplicate a list of non-negative integers in strictly ascending order.
func xaMachoSortIntsAsc(xs any) any {
	return xaMachoSortIntRuns(xaMachoWrapRuns(xs, nil))
}

// Merge two lists of (lo . hi) span pairs sorted ascending by lo.
func xaMachoMergeSpansAsc(a any, b any, acc any) any {
	if (a == nil) {
		return xaAppendFast(reverse(acc), b)
	} else if (b == nil) {
		return xaAppendFast(reverse(acc), a)
	} else if (alHead(alHead(a)) <= alHead(alHead(b))) {
		return xaMachoMergeSpansAsc(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaMachoMergeSpansAsc(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Pairwise bottom-up merge pass over sorted span runs.
func xaMachoMergeSpanRuns(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaMachoMergeSpanRuns(
			alTail(alTail(runs)),
			alCons(xaMachoMergeSpansAsc(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Bottom-up merge-sort driver for span runs.
func xaMachoSortSpanRuns(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaMachoSortSpanRuns(xaMachoMergeSpanRuns(runs, nil))
	}
}

// Sort (lo . hi) span pairs in ascending order of lo.
func xaMachoSortSpansAsc(xs any) any {
	return xaMachoSortSpanRuns(xaMachoWrapRuns(xs, nil))
}

// Read a little-endian unsigned 32-bit word from flat byte string s at offset off.
func xaMachoU32At(s any, off any) any {
	return ((alAt(s, off) & 255) | (alWrap(alShl((alAt(s, alWrap((off + 1))) & 255), 8)) | (alWrap(alShl((alAt(s, alWrap((off + 2))) & 255), 16)) | alWrap(alShl((alAt(s, alWrap((off + 3))) & 255), 24)))))
}

// Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits.
func xaMachoSext(v any, signBit any, modVal any) any {
	if (v >= signBit) {
		return alWrap((v - modVal))
	} else {
		return v
	}
}

// Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK).
func xaMachoA64TermP(w any) any {
	return ((w == 0) ||
		((w & 4294966303) == 3596550144) ||
		((w & 4227858432) == 335544320) ||
		((w & 4294966303) == 3592355840) ||
		((w & 4292870175) == 3558866944))
}

// Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi].
func xaMachoI64vHasLoop(v any, x any, lo any, hi any) any {
	if (lo > hi) {
		return nil
	} else {
		mid := alShr(alWrap((lo + hi)), 1)
		mv := alVecRef(v, mid)
		if (mv == x) {
			return true
		} else if (mv < x) {
			return xaMachoI64vHasLoop(v, x, alWrap((mid + 1)), hi)
		} else {
			return xaMachoI64vHasLoop(v, x, lo, alWrap((mid - 1)))
		}
	}
}

// Return true if strictly ascending i64-vec v contains integer x.
func xaMachoI64vHasP(v any, x any) any {
	n := alLen(v)
	if (n <= 0) {
		return nil
	} else {
		return xaMachoI64vHasLoop(v, x, 0, alWrap((n - 1)))
	}
}

// Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none.
func xaMachoI64vFloorLoop(v any, x any, lo any, hi any, best any) any {
	if (lo > hi) {
		return best
	} else {
		mid := alShr(alWrap((lo + hi)), 1)
		mv := alVecRef(v, mid)
		if (mv <= x) {
			return xaMachoI64vFloorLoop(v, x, alWrap((mid + 1)), hi, mv)
		} else {
			return xaMachoI64vFloorLoop(v, x, lo, alWrap((mid - 1)), best)
		}
	}
}

// Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x.
func xaMachoI64vFloor(v any, x any) any {
	n := alLen(v)
	if (n <= 0) {
		return -1
	} else {
		return xaMachoI64vFloorLoop(v, x, 0, alWrap((n - 1)), -1)
	}
}

// Collect all explicit .text relocation byte offsets into a list.
func xaMachoCollectTrelOffs(trelocs any, acc any) any {
	if (trelocs == nil) {
		return acc
	} else {
		return xaMachoCollectTrelOffs(alTail(trelocs), alCons(xaObjTrOff(alHead(trelocs)), acc))
	}
}

// Advance sorted ascending integer list xs past any elements strictly less than pos.
func xaMachoAdvInts(xs any, pos any) any {
	if (pairp(xs) && (alHead(xs) < pos)) {
		return xaMachoAdvInts(alTail(xs), pos)
	} else {
		return xs
	}
}

// Collect offsets in [0, text-sz) for all text-section symbols in defs.
func xaMachoCollectTextCands(defs any, textSz any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		sec := xaObjSymSec(d)
		off := xaObjSymOff(d)
		if (alEq(sec, alSym("text")) && (off >= 0) && (off < textSz)) {
			return xaMachoCollectTextCands(alTail(defs), textSz, alCons(off, acc))
		} else {
			return xaMachoCollectTextCands(alTail(defs), textSz, acc)
		}
	}
}

// Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next).
func xaMachoAddSpan(pos any, tgt any, curStart any, curNext any, spans any) any {
	lo := func() any { if (pos < tgt) { return pos }; return tgt }()
	hi := func() any { if (pos > tgt) { return pos }; return tgt }()
	if ((lo < hi) && ((lo < curStart) || (hi >= curNext))) {
		if (pairp(spans) && (alHead(alHead(spans)) <= lo) && (hi <= alTail(alHead(spans)))) {
			return spans
		} else {
			return alCons(alCons(lo, hi), spans)
		}
	} else {
		return spans
	}
}

// Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span.
func xaMachoScanWordSpan(w any, pos any, end any, curStart any, curNext any, candsVec any, spans any) any {
	op6 := (w & 4227858432)
	if ((op6 == 335544320) || (op6 == 2483027968)) {
		tgt := alWrap((pos + alWrap((xaMachoSext((w & 67108863), 33554432, 67108864) * 4))))
		if ((tgt >= 0) && (tgt < end) && (!(alTruthy(xaMachoI64vHasP(candsVec, tgt))))) {
			return xaMachoAddSpan(pos, tgt, curStart, curNext, spans)
		} else {
			return spans
		}
	} else if (((w & 4278190080) == 1409286144) ||
		((w & 2113929216) == 872415232) ||
		((w & 989855744) == 402653184)) {
		tgt := alWrap((pos + alWrap((xaMachoSext((alShr(w, 5) & 524287), 262144, 524288) * 4))))
		if ((tgt >= 0) && (tgt < end)) {
			return xaMachoAddSpan(pos, tgt, curStart, curNext, spans)
		} else {
			return spans
		}
	} else if ((w & 2113929216) == 905969664) {
		tgt := alWrap((pos + alWrap((xaMachoSext((alShr(w, 5) & 16383), 8192, 16384) * 4))))
		if ((tgt >= 0) && (tgt < end)) {
			return xaMachoAddSpan(pos, tgt, curStart, curNext, spans)
		} else {
			return spans
		}
	} else if ((w & 2667577344) == 268435456) {
		imm21 := (alWrap(alShl((alShr(w, 5) & 524287), 2)) | (alShr(w, 29) & 3))
		tgt := alWrap((pos + xaMachoSext(imm21, 1048576, 2097152)))
		if ((tgt >= 0) && (tgt < end)) {
			return xaMachoAddSpan(pos, tgt, curStart, curNext, spans)
		} else {
			return spans
		}
	} else {
		return spans
	}
}

// Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans.
func xaMachoScanSpans(s any, pos any, end any, remCands any, curStart any, curNext any, remTrels any, candsVec any, prevW any, spans any) any {
	if (alWrap((pos + 4)) > end) {
		return spans
	} else {
		hitCand := (pairp(remCands) && (pos == alHead(remCands)))
		spans0 := func() any { if (alTruthy(hitCand) && (pos > 0) && (!alTruthy(xaMachoA64TermP(prevW)))) { return alCons(alCons(alWrap((pos - 4)), pos), spans) }; return spans }()
		curStart1 := func() any { if alTruthy(hitCand) { return alHead(remCands) }; return curStart }()
		rem1 := func() any { if alTruthy(hitCand) { return alTail(remCands) }; return remCands }()
		curNext1 := func() any { if alTruthy(hitCand) { return func() any { if pairp(rem1) { return alHead(rem1) }; return end }() }; return curNext }()
		remTr1 := xaMachoAdvInts(remTrels, pos)
		hasTrel := (pairp(remTr1) && (alHead(remTr1) == pos))
		remTr2 := func() any { if alTruthy(hasTrel) { return alTail(remTr1) }; return remTr1 }()
		w := xaMachoU32At(s, pos)
		spans1 := func() any { if alTruthy(hasTrel) { return spans0 }; return xaMachoScanWordSpan(w, pos, end, curStart1, curNext1, candsVec, spans0) }()
		return xaMachoScanSpans(
			s,
			alWrap((pos + 4)),
			end,
			rem1,
			curStart1,
			curNext1,
			remTr2,
			candsVec,
			w,
			spans1,
		)
	}
}

// Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi).
func xaMachoAdvSpans(spans any, c any, maxHi any) any {
	if (pairp(spans) && (alHead(alHead(spans)) < c)) {
		hi := alTail(alHead(spans))
		return xaMachoAdvSpans(alTail(spans), c, func() any { if (hi > maxHi) { return hi }; return maxHi }())
	} else {
		return alCons(spans, maxHi)
	}
}

// Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets.
func xaMachoSweepRoots(cands any, spans any, maxHi any, rootsAcc any) any {
	if (cands == nil) {
		return reverse(rootsAcc)
	} else {
		c := alHead(cands)
		adv := xaMachoAdvSpans(spans, c, maxHi)
		sp1 := alHead(adv)
		mh1 := alTail(adv)
		if ((c == 0) || (c > mh1)) {
			return xaMachoSweepRoots(alTail(cands), sp1, mh1, alCons(c, rootsAcc))
		} else {
			return xaMachoSweepRoots(alTail(cands), sp1, mh1, rootsAcc)
		}
	}
}

// Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos.
func xaMachoDecRootIdx(rootsVec any, idx any, pos any) any {
	if ((idx > 0) && (alVecRef(rootsVec, idx) > pos)) {
		return xaMachoDecRootIdx(rootsVec, alWrap((idx - 1)), pos)
	} else {
		return idx
	}
}

// Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks.
func xaMachoDrainTrelsGe(remTr any, pos any, hasEq any, nTrel any, rblk any, rnblk any, rdone any) any {
	if ((remTr == nil) || (alHead(alHead(remTr)) < pos)) {
		return []any{remTr, hasEq, nTrel, rblk, rnblk, rdone}
	} else if (rnblk >= 512) {
		return xaMachoDrainTrelsGe(remTr, pos, hasEq, nTrel, nil, 0, xaMachoCloseBlk(rblk, rdone))
	} else {
		r := alHead(remTr)
		ra := alHead(r)
		rblk1 := alCons(bytesU32((alTail(r) & 4294967295)), alCons(bytesU32((ra & 4294967295)), rblk))
		return xaMachoDrainTrelsGe(
			alTail(remTr),
			pos,
			alOr(hasEq, func() any { return (ra == pos) }),
			alWrap((nTrel + 1)),
			rblk1,
			alWrap((rnblk + 1)),
			rdone,
		)
	}
}

// Flush an ascending-order text patch block onto the ascending-order done list when non-empty.
// local
func xaMachoCloseTblk(tblk any, tdone any) any {
	if (tblk == nil) {
		return tdone
	} else {
		return alCons(bytesConcat(tblk), tdone)
	}
}

// Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
// BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
func xaMachoStreamB26Back(s any, pos any, end any, remTr any, rootsVec any, ridx any, candsVec any, offSym any, nextEnd any, tblk any, tnblk any, tdone any, nTrel any, rblk any, rnblk any, rdone any) any {
	if (pos < 0) {
		dr := xaMachoDrainTrelsGe(remTr, -1, nil, nTrel, rblk, rnblk, rdone)
		nt1 := nth(2, dr)
		trelStr := xaMachoJoinDone(xaMachoCloseBlk(nth(3, dr), nth(5, dr)))
		textStr2 := func() any { if (nextEnd == end) { return s }; return bytesConcat(xaMachoCloseTblk(alCons(alSub(s, 0, nextEnd), tblk), tdone)) }()
		return []any{textStr2, nt1, trelStr}
	} else {
		dr := xaMachoDrainTrelsGe(remTr, pos, nil, nTrel, rblk, rnblk, rdone)
		remTr1 := nth(0, dr)
		hasTrel := nth(1, dr)
		nt1 := nth(2, dr)
		rblk1 := nth(3, dr)
		rnblk1 := nth(4, dr)
		rdone1 := nth(5, dr)
		ridx1 := xaMachoDecRootIdx(rootsVec, ridx, pos)
		if alTruthy(hasTrel) {
			return xaMachoStreamB26Back(
				s,
				alWrap((pos - 4)),
				end,
				remTr1,
				rootsVec,
				ridx1,
				candsVec,
				offSym,
				nextEnd,
				tblk,
				tnblk,
				tdone,
				nt1,
				rblk1,
				rnblk1,
				rdone1,
			)
		} else {
			w := xaMachoU32At(s, pos)
			op6 := (w & 4227858432)
			if ((op6 == 335544320) || (op6 == 2483027968)) {
				tgt := alWrap((pos + alWrap((xaMachoSext((w & 67108863), 33554432, 67108864) * 4))))
				if ((tgt >= 0) && (tgt < end) && alTruthy(xaMachoI64vHasP(candsVec, tgt))) {
					srcRoot := alVecRef(rootsVec, ridx1)
					dstRoot := xaMachoI64vFloor(rootsVec, tgt)
					if ((dstRoot < 0) || (srcRoot == dstRoot)) {
						return xaMachoStreamB26Back(
							s,
							alWrap((pos - 4)),
							end,
							remTr1,
							rootsVec,
							ridx1,
							candsVec,
							offSym,
							nextEnd,
							tblk,
							tnblk,
							tdone,
							nt1,
							rblk1,
							rnblk1,
							rdone1,
						)
					} else {
						sidx := alGet(offSym, tgt)
						w0 := func() any { if (op6 == 2483027968) { return 2483027968 }; return 335544320 }()
						w1 := xaMachoRelocWord1(sidx, 1, 2, 1, 2)
						tdone1 := func() any { if (tnblk >= 1024) { return xaMachoCloseTblk(tblk, tdone) }; return tdone }()
						tblk0 := func() any { if (tnblk >= 1024) { return nil }; return tblk }()
						tnblk0 := func() any { if (tnblk >= 1024) { return 0 }; return tnblk }()
						tblk1 := alCons(bytesU32(w0), alCons(alSub(s, alWrap((pos + 4)), nextEnd), tblk0))
						rdone2 := func() any { if (rnblk1 >= 512) { return xaMachoCloseBlk(rblk1, rdone1) }; return rdone1 }()
						rblk0 := func() any { if (rnblk1 >= 512) { return nil }; return rblk1 }()
						rnblk0 := func() any { if (rnblk1 >= 512) { return 0 }; return rnblk1 }()
						rblk2 := alCons(bytesU32((w1 & 4294967295)), alCons(bytesU32((pos & 4294967295)), rblk0))
						return xaMachoStreamB26Back(
							s,
							alWrap((pos - 4)),
							end,
							remTr1,
							rootsVec,
							ridx1,
							candsVec,
							offSym,
							pos,
							tblk1,
							alWrap((tnblk0 + 1)),
							tdone1,
							alWrap((nt1 + 1)),
							rblk2,
							alWrap((rnblk0 + 1)),
							rdone2,
						)
					}
				} else {
					return xaMachoStreamB26Back(
						s,
						alWrap((pos - 4)),
						end,
						remTr1,
						rootsVec,
						ridx1,
						candsVec,
						offSym,
						nextEnd,
						tblk,
						tnblk,
						tdone,
						nt1,
						rblk1,
						rnblk1,
						rdone1,
					)
				}
			} else {
				return xaMachoStreamB26Back(
					s,
					alWrap((pos - 4)),
					end,
					remTr1,
					rootsVec,
					ridx1,
					candsVec,
					offSym,
					nextEnd,
					tblk,
					tnblk,
					tdone,
					nt1,
					rblk1,
					rnblk1,
					rdone1,
				)
			}
		}
	}
}

// Return true if any text-section symbol definition has a non-4-byte-aligned offset.
func xaMachoHasUnalignedTextP(defs any) any {
	if (defs == nil) {
		return nil
	} else if (alEq(xaObjSymSec(alHead(defs)), alSym("text")) && (!((xaObjSymOff(alHead(defs)) & 3) == 0))) {
		return true
	} else {
		return xaMachoHasUnalignedTextP(alTail(defs))
	}
}

// Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
// Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
func xaMachoAnalyzeText(textStr any, textSz any, locals any, globals any, trelocs any) any {
	if (textSz <= 0) {
		return alCons(alVecFromList(nil), alVecFromList(nil))
	} else if ((!((textSz & 3) == 0)) ||
		alTruthy(xaMachoHasUnalignedTextP(locals)) ||
		alTruthy(xaMachoHasUnalignedTextP(globals))) {
		return alCons(alVecFromList([]any{0}), alVecFromList(nil))
	} else {
		c0 := xaMachoCollectTextCands(locals, textSz, xaMachoCollectTextCands(globals, textSz, []any{0}))
		cands := xaMachoSortIntsAsc(c0)
		candsVec := alVecFromList(cands)
		trelOffs := xaMachoSortIntsAsc(xaMachoCollectTrelOffs(trelocs, nil))
		cNext := func() any { if pairp(alTail(cands)) { return alHead(alTail(cands)) }; return textSz }()
		spans0 := xaMachoScanSpans(textStr, 0, textSz, alTail(cands), 0, cNext, trelOffs, candsVec, 0, nil)
		spans := xaMachoSortSpansAsc(spans0)
		roots := xaMachoSweepRoots(cands, spans, -1, nil)
		return alCons(alVecFromList(roots), candsVec)
	}
}

// Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key.
func xaMachoPosKey(ord any, off any) any {
	return alWrap((alWrap(alShl(off, 2)) + ord))
}

// Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions.
func xaMachoScanSymDefs(defs any, isGlob any, gpos any, hasSym any, hasZero any) any {
	if (defs == nil) {
		return []any{gpos, hasSym, hasZero}
	} else {
		d := alHead(defs)
		ord := xaMachoSecOrd(xaObjSymSec(d))
		off := xaObjSymOff(d)
		gpos1 := func() any { if alTruthy(isGlob) { return alPut(gpos, xaMachoPosKey(ord, off), true) }; return gpos }()
		hs1 := alPut(hasSym, ord, true)
		hz1 := func() any { if (off == 0) { return alPut(hasZero, ord, true) }; return hasZero }()
		return xaMachoScanSymDefs(alTail(defs), isGlob, gpos1, hs1, hz1)
	}
}

// Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS.
func xaMachoAtomRootP(ord any, off any, rootsVec any, textSz any) any {
	if (ord == 1) {
		if (textSz == 0) {
			return (off == 0)
		} else {
			return xaMachoI64vHasP(rootsVec, off)
		}
	} else {
		return (off == 0)
	}
}

// Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0.
func xaMachoAddAnchors(ord any, idx any, dataAddr any, bssAddr any, secSzs any, hasSym any, hasZero any, needB26 any, primUsed any, offSym any, symsAcc any) any {
	if (ord > 3) {
		return []any{idx, primUsed, offSym, symsAcc}
	} else {
		sz := xaMachoSecSize(ord, secSzs)
		if ((sz > 0) && alHas(hasSym, ord) && (!(alHas(hasZero, ord)))) {
			val := xaMachoSecBase(ord, dataAddr, bssAddr)
			mname := alCat("l_xa_", alStr(idx))
			pk := xaMachoPosKey(ord, 0)
			os1 := func() any { if (alTruthy(needB26) && (ord == 1)) { return alPut(offSym, 0, idx) }; return offSym }()
			return xaMachoAddAnchors(
				alWrap((ord + 1)),
				alWrap((idx + 1)),
				dataAddr,
				bssAddr,
				secSzs,
				hasSym,
				hasZero,
				needB26,
				alPut(primUsed, pk, true),
				os1,
				alCons([]any{mname, 14, ord, 0, val}, symsAcc),
			)
		} else {
			return xaMachoAddAnchors(
				alWrap((ord + 1)),
				idx,
				dataAddr,
				bssAddr,
				secSzs,
				hasSym,
				hasZero,
				needB26,
				primUsed,
				offSym,
				symsAcc,
			)
		}
	}
}

// Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss).
func xaMachoSecSize(ord any, secSzs any) any {
	if (ord == 1) {
		return nth(0, secSzs)
	} else if (ord == 2) {
		return nth(1, secSzs)
	} else {
		return nth(2, secSzs)
	}
}

// Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
// marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
func xaMachoBuildLocals(locals any, idx any, dataAddr any, bssAddr any, secSzs any, rootsVec any, needB26 any, gpos any, primUsed any, offSym any, locMap any, symsAcc any) any {
	if (locals == nil) {
		return []any{idx, locMap, primUsed, offSym, reverse(symsAcc)}
	} else {
		d := alHead(locals)
		nm := xaObjSymName(d)
		sec := xaObjSymSec(d)
		off := xaObjSymOff(d)
		ord := xaMachoSecOrd(sec)
		secSz := xaMachoSecSize(ord, secSzs)
		val := alWrap((xaMachoSecBase(ord, dataAddr, bssAddr) + off))
		mname := alCat("l_xa_", alStr(idx))
		pk := xaMachoPosKey(ord, off)
		isPrim := alAnd(
			xaMachoAtomRootP(ord, off, rootsVec, nth(0, secSzs)),
			func() any {
				return ((!(alHas(gpos, pk))) && (!(alHas(primUsed, pk))))
			},
		)
		ndesc := func() any { if alTruthy(isPrim) { return 0 }; return 512 }()
		pu1 := func() any { if alTruthy(isPrim) { return alPut(primUsed, pk, true) }; return primUsed }()
		os1 := func() any { if (alTruthy(needB26) && (ord == 1) && (!(alHas(offSym, off)))) { return alPut(offSym, off, idx) }; return offSym }()
		if ((off < 0) || (off > secSz)) {
			panic(alCat("xa-obj-macho-emit: local symbol offset out of bounds: ", alStr(nm)))
		} else if alHas(locMap, nm) {
			panic(alCat("xa-obj-macho-emit: duplicate local symbol: ", alStr(nm)))
		} else {
			return xaMachoBuildLocals(
				alTail(locals),
				alWrap((idx + 1)),
				dataAddr,
				bssAddr,
				secSzs,
				rootsVec,
				needB26,
				gpos,
				pu1,
				os1,
				alPut(locMap, nm, []any{idx, ord, off}),
				alCons([]any{mname, 14, ord, ndesc, val}, symsAcc),
			)
		}
	}
}

// Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
// marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
func xaMachoBuildGlobals(globals any, idx any, dataAddr any, bssAddr any, secSzs any, rootsVec any, needB26 any, primUsed any, offSym any, globSeen any, symsAcc any) any {
	if (globals == nil) {
		return []any{idx, globSeen, offSym, reverse(symsAcc)}
	} else {
		d := alHead(globals)
		nm := xaObjSymName(d)
		sec := xaObjSymSec(d)
		off := xaObjSymOff(d)
		ord := xaMachoSecOrd(sec)
		secSz := xaMachoSecSize(ord, secSzs)
		val := alWrap((xaMachoSecBase(ord, dataAddr, bssAddr) + off))
		mname := alCat("_", nm)
		pk := xaMachoPosKey(ord, off)
		isPrim := alAnd(
			xaMachoAtomRootP(ord, off, rootsVec, nth(0, secSzs)),
			func() any {
				return (!(alHas(primUsed, pk)))
			},
		)
		ndesc := func() any { if alTruthy(isPrim) { return 0 }; return 512 }()
		pu1 := func() any { if alTruthy(isPrim) { return alPut(primUsed, pk, true) }; return primUsed }()
		os1 := func() any { if (alTruthy(needB26) && (ord == 1) && (alTruthy(isPrim) || (!(alHas(offSym, off))))) { return alPut(offSym, off, idx) }; return offSym }()
		if ((off < 0) || (off > secSz)) {
			panic(alCat("xa-obj-macho-emit: global symbol offset out of bounds: ", alStr(nm)))
		} else if alHas(globSeen, nm) {
			panic(alCat("xa-obj-macho-emit: duplicate global symbol: ", alStr(nm)))
		} else {
			return xaMachoBuildGlobals(
				alTail(globals),
				alWrap((idx + 1)),
				dataAddr,
				bssAddr,
				secSzs,
				rootsVec,
				needB26,
				pu1,
				os1,
				alPut(globSeen, nm, idx),
				alCons([]any{mname, 15, ord, ndesc, val}, symsAcc),
			)
		}
	}
}

// Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map.
func xaMachoBuildExts(exts any, idx any, globSeen any, extMap any, symsAcc any) any {
	if (exts == nil) {
		return []any{idx, extMap, reverse(symsAcc)}
	} else {
		nm := alHead(exts)
		mname := alCat("_", nm)
		if alHas(globSeen, nm) {
			panic(alCat("xa-obj-macho-emit: external symbol collides with defined global: ", alStr(nm)))
		} else {
			return xaMachoBuildExts(
				alTail(exts),
				alWrap((idx + 1)),
				globSeen,
				alPut(extMap, nm, idx),
				alCons([]any{mname, 1, 0, 0, 0}, symsAcc),
			)
		}
	}
}

// Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow.
func xaMachoRelocWord1(symnum any, pcrel any, rlen any, ext any, rtype any) any {
	if ((symnum < 0) || (symnum > 16777215)) {
		panic(alCat("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: ", alStr(symnum)))
	} else {
		return ((symnum & 16777215) | (alWrap(alShl((pcrel & 1), 24)) | (alWrap(alShl((rlen & 3), 25)) | (alWrap(alShl((ext & 1), 27)) | alWrap(alShl((rtype & 15), 28))))))
	}
}

// Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607].
func xaMachoChkAddend24(addend any, symName any) any {
	if ((addend >= -8388608) && (addend <= 8388607)) {
		return (addend & 16777215)
	} else {
		panic(alCat("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (", alStr(addend), ") for symbol ", alStr(symName)))
	}
}

// Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing.
func xaMachoResolveTarget(skind any, sname any, locMap any, extMap any) any {
	if alEq(skind, alSym("ext")) {
		eidx := alGet(extMap, sname)
		if (eidx == nil) {
			panic(alCat("xa-obj-macho-emit: missing external symbol in ext-syms: ", alStr(sname)))
		} else {
			return alCons(eidx, 0)
		}
	} else if (alEq(skind, alSym("text")) || alEq(skind, alSym("data")) || alEq(skind, alSym("bss"))) {
		linfo := alGet(locMap, sname)
		if (linfo == nil) {
			panic(alCat("xa-obj-macho-emit: internal reloc target missing from local-defs: ", alStr(sname)))
		} else {
			wantOrd := xaMachoSecOrd(skind)
			if (!(nth(1, linfo) == wantOrd)) {
				panic(alCat("xa-obj-macho-emit: local symbol section mismatch for ", alStr(sname)))
			} else {
				return alCons(nth(0, linfo), nth(2, linfo))
			}
		}
	} else {
		panic(alCat("xa-obj-macho-emit: invalid relocation sym-kind: ", alStr(skind)))
	}
}

// Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments.
func xaMachoEncodeTrelocs(trelocs any, textSz any, locMap any, extMap any, acc any) any {
	if (trelocs == nil) {
		return xaMachoSortRelocsDesc(reverse(acc))
	} else {
		r := alHead(trelocs)
		off := xaObjTrOff(r)
		kind := xaObjTrKind(r)
		skind := xaObjTrSkind(r)
		sname := xaObjTrSname(r)
		addend := xaObjTrAddend(r)
		if ((off < 0) || ((off + 4) > textSz) || (!((off & 3) == 0))) {
			panic(alCat("xa-obj-macho-emit: invalid .text reloc offset ", alStr(off), " for ", alStr(sname)))
		} else {
			tgt := xaMachoResolveTarget(skind, sname, locMap, extMap)
			sidx := alHead(tgt)
			baseOff := alTail(tgt)
			if (alEq(kind, alSym("a64-call26")) || alEq(kind, alSym("a64-jump26"))) {
				if (!(addend == 0)) {
					panic(alCat("xa-obj-macho-emit: non-zero addend on branch26 for ", alStr(sname)))
				} else {
					w1 := xaMachoRelocWord1(sidx, 1, 2, 1, 2)
					return xaMachoEncodeTrelocs(alTail(trelocs), textSz, locMap, extMap, alCons(alCons(off, w1), acc))
				}
			} else if alEq(kind, alSym("a64-adrp")) {
				wPg := xaMachoRelocWord1(sidx, 1, 2, 1, 3)
				acc1 := func() any {
					if (addend == 0) {
						return acc
					} else {
						a24 := xaMachoChkAddend24(addend, sname)
						return alCons(alCons(off, xaMachoRelocWord1(a24, 0, 2, 0, 10)), acc)
					}
				}()
				return xaMachoEncodeTrelocs(alTail(trelocs), textSz, locMap, extMap, alCons(alCons(off, wPg), acc1))
			} else if (alEq(kind, alSym("a64-add-lo12")) ||
				alEq(kind, alSym("a64-ldst64-lo12")) ||
				alEq(kind, alSym("a64-ldst32-lo12")) ||
				alEq(kind, alSym("a64-ldst16-lo12")) ||
				alEq(kind, alSym("a64-ldst8-lo12"))) {
				effOff := (baseOff + addend)
				_al := func() any {
					if alEq(kind, alSym("a64-ldst64-lo12")) {
						if ((effOff & 7) == 0) {
							return true
						} else {
							panic(alCat("xa-obj-macho-emit: unaligned ldst64-lo12 for ", alStr(sname)))
						}
					} else if alEq(kind, alSym("a64-ldst32-lo12")) {
						if ((effOff & 3) == 0) {
							return true
						} else {
							panic(alCat("xa-obj-macho-emit: unaligned ldst32-lo12 for ", alStr(sname)))
						}
					} else if alEq(kind, alSym("a64-ldst16-lo12")) {
						if ((effOff & 1) == 0) {
							return true
						} else {
							panic(alCat("xa-obj-macho-emit: unaligned ldst16-lo12 for ", alStr(sname)))
						}
					} else {
						return true
					}
				}()
				wLo := xaMachoRelocWord1(sidx, 0, 2, 1, 4)
				acc1 := func() any {
					if (addend == 0) {
						return acc
					} else {
						a24 := xaMachoChkAddend24(addend, sname)
						return alCons(alCons(off, xaMachoRelocWord1(a24, 0, 2, 0, 10)), acc)
					}
				}()
				return xaMachoEncodeTrelocs(alTail(trelocs), textSz, locMap, extMap, alCons(alCons(off, wLo), acc1))
			} else {
				panic(alCat("xa-obj-macho-emit: unsupported AArch64 text reloc kind: ", alStr(kind)))
			}
		}
	}
}

// Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
// returns (ascending-patches . descending-relocs).
func xaMachoEncodeDrelocs(drelocs any, dataSz any, locMap any, extMap any, pm any, acc any) any {
	if (drelocs == nil) {
		return alCons(reverse(xaMachoSortRelocsDesc(reverse(pm))), xaMachoSortRelocsDesc(reverse(acc)))
	} else {
		r := alHead(drelocs)
		off := xaObjDrOff(r)
		skind := xaObjDrSkind(r)
		sname := xaObjDrSname(r)
		addend := xaObjDrAddend(r)
		if ((off < 0) || ((off + 8) > dataSz)) {
			panic(alCat("xa-obj-macho-emit: invalid .data reloc offset ", alStr(off), " for ", alStr(sname)))
		} else {
			tgt := xaMachoResolveTarget(skind, sname, locMap, extMap)
			sidx := alHead(tgt)
			pm1 := alCons(alCons(off, addend), pm)
			w1 := xaMachoRelocWord1(sidx, 0, 3, 1, 0)
			return xaMachoEncodeDrelocs(alTail(drelocs), dataSz, locMap, extMap, pm1, alCons(alCons(off, w1), acc))
		}
	}
}

// Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
// str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
func xaMachoBuildStrtab(syms any, curOff any, strAcc any, nlistAcc any) any {
	if (syms == nil) {
		pad := alWrap((xaMachoAlignUp(curOff, 8) - curOff))
		strAcc2 := alCons(xaMachoZerosStr(pad), strAcc)
		return []any{alWrap((curOff + pad)), bytesConcat(reverse(strAcc2)), reverse(nlistAcc)}
	} else {
		s := alHead(syms)
		nm := nth(0, s)
		_nchk := func() any { if alTruthy(xaObjSymNameValidP(nm)) { return true }; return func() any { panic("xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes") }() }()
		nty := nth(1, s)
		nsec := nth(2, s)
		ndesc := nth(3, s)
		nval := nth(4, s)
		slen := alWrap((alLen(nm) + 1))
		strAcc1 := alCons(bytesByte(0), alCons(nm, strAcc))
		return xaMachoBuildStrtab(
			alTail(syms),
			alWrap((curOff + slen)),
			strAcc1,
			alCons([]any{curOff, nty, nsec, ndesc, nval}, nlistAcc),
		)
	}
}

// Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator.
func xaMachoPushSect64(sectname any, segname any, addr any, sz any, off any, align any, reloff any, nreloc any, flags any, acc any) any {
	__th_1 := acc
	__th_2 := xaMachoPushFixedStr(sectname, 16, __th_1)
	__th_3 := xaMachoPushFixedStr(segname, 16, __th_2)
	__th_4 := xaMachoPushU64(addr, __th_3)
	__th_5 := xaMachoPushU64(sz, __th_4)
	__th_6 := xaMachoPushU32(off, __th_5)
	__th_7 := xaMachoPushU32(align, __th_6)
	__th_8 := xaMachoPushU32(reloff, __th_7)
	__th_9 := xaMachoPushU32(nreloc, __th_8)
	__th_10 := xaMachoPushU32(flags, __th_9)
	__th_11 := xaMachoPushU32(0, __th_10)
	__th_12 := xaMachoPushU32(0, __th_11)
	return xaMachoPushU32(0, __th_12)
}

// Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks.
func xaMachoRelocsStrLoop(rels any, blk any, nblk any, done any) any {
	if (rels == nil) {
		return xaMachoJoinDone(xaMachoCloseBlk(blk, done))
	} else if (nblk >= 512) {
		return xaMachoRelocsStrLoop(rels, nil, 0, xaMachoCloseBlk(blk, done))
	} else {
		r := alHead(rels)
		return xaMachoRelocsStrLoop(
			alTail(rels),
			alCons(bytesU32((alTail(r) & 4294967295)), alCons(bytesU32((alHead(r) & 4294967295)), blk)),
			alWrap((nblk + 1)),
			done,
		)
	}
}

// Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks.
func xaMachoNlistsStrLoop(nlists any, blk any, nblk any, done any) any {
	if (nlists == nil) {
		return xaMachoJoinDone(xaMachoCloseBlk(blk, done))
	} else if (nblk >= 512) {
		return xaMachoNlistsStrLoop(nlists, nil, 0, xaMachoCloseBlk(blk, done))
	} else {
		nl := alHead(nlists)
		ndesc := nth(3, nl)
		return xaMachoNlistsStrLoop(
			alTail(nlists),
			alCons(xaMachoU64Str(nth(4, nl)), alCons(bytesByte((alShr(ndesc, 8) & 255)), alCons(bytesByte((ndesc & 255)), alCons(bytesByte((nth(2, nl) & 255)), alCons(bytesByte((nth(1, nl) & 255)), alCons(bytesU32((nth(0, nl) & 4294967295)), blk)))))),
			alWrap((nblk + 1)),
			done,
		)
	}
}

// Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
// when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
// `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
func xaMachoBuildHeader(plat any, minos any, sdk any, textSz any, dataAddr any, dataSz any, dataOff any, bssAddr any, bssSz any, vmsize any, filesize any, trelOff any, nTrel any, drelOff any, nDrel any, symOff any, nsyms any, strOff any, strSz any, nLoc any, nExtdef any, afterGlob any, nUndef any, leaf any) any {
	fo := func() any { if (leaf == nil) { return 480 }; return 560 }()
	a0 := func() any {
		__th_1 := nil
		__th_2 := xaMachoPushU32(4277009103, __th_1)
		__th_3 := xaMachoPushU32(16777228, __th_2)
		__th_4 := xaMachoPushU32(0, __th_3)
		__th_5 := xaMachoPushU32(1, __th_4)
		__th_6 := xaMachoPushU32(4, __th_5)
		__th_7 := xaMachoPushU32(alWrap((fo - 40)), __th_6)
		__th_8 := xaMachoPushU32(8192, __th_7)
		return xaMachoPushU32(0, __th_8)
	}()
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaMachoPushU32(25, __th_1)
		__th_3 := xaMachoPushU32(alWrap((fo - 168)), __th_2)
		__th_4 := xaMachoPushFixedStr("", 16, __th_3)
		__th_5 := xaMachoPushU64(0, __th_4)
		__th_6 := xaMachoPushU64(vmsize, __th_5)
		__th_7 := xaMachoPushU64(fo, __th_6)
		__th_8 := xaMachoPushU64(filesize, __th_7)
		__th_9 := xaMachoPushU32(7, __th_8)
		__th_10 := xaMachoPushU32(7, __th_9)
		__th_11 := xaMachoPushU32(func() any { if (leaf == nil) { return 3 }; return 4 }(), __th_10)
		return xaMachoPushU32(0, __th_11)
	}()
	a2b := func() any {
		__th_1 := a1
		__th_2 := xaMachoPushSect64("__text", "__TEXT", 0, textSz, fo, 4, trelOff, nTrel, 2147484672, __th_1)
		__th_3 := xaMachoPushSect64("__data", "__DATA", dataAddr, dataSz, dataOff, 4, drelOff, nDrel, 0, __th_2)
		return xaMachoPushSect64("__bss", "__DATA", bssAddr, bssSz, 0, 4, 0, 0, 1, __th_3)
	}()
	a2 := func() any {
		if (leaf == nil) {
			return a2b
		} else {
			return xaMachoPushSect64(
				"__leaf",
				"__ALIEN",
				alAt(leaf, 0),
				alAt(leaf, 1),
				alAt(leaf, 2),
				2,
				0,
				0,
				33554432,
				a2b,
			)
		}
	}()
	a3 := func() any {
		__th_1 := a2
		__th_2 := xaMachoPushU32(50, __th_1)
		__th_3 := xaMachoPushU32(24, __th_2)
		__th_4 := xaMachoPushU32(plat, __th_3)
		__th_5 := xaMachoPushU32(minos, __th_4)
		__th_6 := xaMachoPushU32(sdk, __th_5)
		return xaMachoPushU32(0, __th_6)
	}()
	a4 := func() any {
		__th_1 := a3
		__th_2 := xaMachoPushU32(2, __th_1)
		__th_3 := xaMachoPushU32(24, __th_2)
		__th_4 := xaMachoPushU32(symOff, __th_3)
		__th_5 := xaMachoPushU32(nsyms, __th_4)
		__th_6 := xaMachoPushU32(strOff, __th_5)
		return xaMachoPushU32(strSz, __th_6)
	}()
	a5 := func() any {
		__th_1 := a4
		__th_2 := xaMachoPushU32(11, __th_1)
		__th_3 := xaMachoPushU32(80, __th_2)
		__th_4 := xaMachoPushU32(0, __th_3)
		__th_5 := xaMachoPushU32(nLoc, __th_4)
		__th_6 := xaMachoPushU32(nLoc, __th_5)
		__th_7 := xaMachoPushU32(nExtdef, __th_6)
		__th_8 := xaMachoPushU32(afterGlob, __th_7)
		__th_9 := xaMachoPushU32(nUndef, __th_8)
		return xaMachoPushZeros(48, __th_9)
	}()
	return xaMachoBlistStrLoop(reverse(xaMachoPushZeros(8, a5)), nil, 0, nil)
}

// Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
// as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
func xaObjMachoEmit(bundle0 any) any {
	bundle := xaObjPruneBssBundle(bundle0)
	arch := xaObjBArch(bundle)
	os := xaObjBOs(bundle)
	_chkArch := func() any { if alEqual(arch, "aarch64") { return true }; return func() any { panic(alCat("xa-obj-macho-emit: unsupported arch: ", alStr(arch))) }() }()
	plat := xaMachoPlatformId(os)
	minos0 := xaObjBMinos(bundle)
	minos := func() any { if (numberp(minos0) && (minos0 > 0)) { return minos0 }; return xaMachoDefaultMinos(os) }()
	sdk0 := xaObjBSdk(bundle)
	sdk := func() any { if (numberp(sdk0) && (sdk0 > 0)) { return sdk0 }; return 0 }()
	textStr := xaMachoBytesStr(xaObjBText(bundle))
	dataStr := xaMachoBytesStr(xaObjBData(bundle))
	textSz := alLen(textStr)
	dataSz := alLen(dataStr)
	bssRaw := xaObjBBss(bundle)
	leafStr := xaObjBLeafMeta(bundle)
	leafSz := func() any { if (leafStr == nil) { return 0 }; return alLen(leafStr) }()
	_schk := func() any {
		if ((!numberp(bssRaw)) ||
			(bssRaw < 0) ||
			(textSz > 2147483647) ||
			(dataSz > 2147483647) ||
			(bssRaw > 2147483647) ||
			(leafSz > 2147483647)) {
			panic("xa-obj-macho-emit: section size out of 32-bit Mach-O range")
		} else {
			return true
		}
	}()
	bssSz := bssRaw
	fileoff := func() any { if (leafStr == nil) { return 480 }; return 560 }()
	dataAddr := xaMachoAlignUp(textSz, 16)
	textPad := alWrap((dataAddr - textSz))
	dataOff := alWrap((fileoff + dataAddr))
	leafAddr := xaMachoAlignUp(alWrap((dataAddr + dataSz)), 4)
	leafPad := func() any { if (leafStr == nil) { return 0 }; return alWrap((leafAddr - alWrap((dataAddr + dataSz)))) }()
	bssAddr := xaMachoAlignUp(
		alWrap((func() any { if (leafStr == nil) { return alWrap((dataAddr + dataSz)) }; return leafAddr }() + leafSz)),
		16,
	)
	vmsize := alWrap((bssAddr + bssSz))
	filesize := alWrap((alWrap((alWrap((dataOff + dataSz)) + alWrap((leafPad + leafSz)))) - fileoff))
	localsIn := xaObjBLocals(bundle)
	globalsIn := xaObjBGlobals(bundle)
	trelocsIn := xaObjBTrelocs(bundle)
	secSzs := []any{textSz, dataSz, bssSz}
	tAna := xaMachoAnalyzeText(textStr, textSz, localsIn, globalsIn, trelocsIn)
	rootsVec := alHead(tAna)
	candsVec := alTail(tAna)
	rlen := alLen(rootsVec)
	needB26 := (rlen > 1)
	si0 := xaMachoScanSymDefs(globalsIn, true, map[any]any{}, map[any]any{}, map[any]any{})
	si1 := xaMachoScanSymDefs(localsIn, nil, nth(0, si0), nth(1, si0), nth(2, si0))
	gpos := nth(0, si1)
	ancRes := xaMachoAddAnchors(
		1,
		0,
		dataAddr,
		bssAddr,
		secSzs,
		nth(1, si1),
		nth(2, si1),
		needB26,
		map[any]any{},
		map[any]any{},
		nil,
	)
	locRes := xaMachoBuildLocals(
		localsIn,
		nth(0, ancRes),
		dataAddr,
		bssAddr,
		secSzs,
		rootsVec,
		needB26,
		gpos,
		nth(1, ancRes),
		nth(2, ancRes),
		map[any]any{},
		nth(3, ancRes),
	)
	nLoc := nth(0, locRes)
	locMap := nth(1, locRes)
	locSyms := nth(4, locRes)
	globRes := xaMachoBuildGlobals(
		globalsIn,
		nLoc,
		dataAddr,
		bssAddr,
		secSzs,
		rootsVec,
		needB26,
		nth(2, locRes),
		nth(3, locRes),
		map[any]any{},
		nil,
	)
	afterGlob := nth(0, globRes)
	globSeen := nth(1, globRes)
	offSym := nth(2, globRes)
	nExtdef := alWrap((afterGlob - nLoc))
	globSyms := nth(3, globRes)
	extsSorted := xaMachoSortDedupStrs(xaObjBExts(bundle))
	extRes := xaMachoBuildExts(extsSorted, afterGlob, globSeen, map[any]any{}, nil)
	nsyms := nth(0, extRes)
	extMap := nth(1, extRes)
	extSyms := nth(2, extRes)
	nUndef := alWrap((nsyms - afterGlob))
	allSyms := xaAppendFast(locSyms, xaAppendFast(globSyms, extSyms))
	trelBase := xaMachoEncodeTrelocs(trelocsIn, textSz, locMap, extMap, nil)
	trelRes := func() any {
		if alTruthy(needB26) {
			return xaMachoStreamB26Back(
				textStr,
				alWrap((textSz - 4)),
				textSz,
				trelBase,
				rootsVec,
				alWrap((rlen - 1)),
				candsVec,
				offSym,
				textSz,
				nil,
				0,
				nil,
				0,
				nil,
				0,
				nil,
			)
		} else {
			return []any{textStr, xaListLen(trelBase), xaMachoRelocsStrLoop(trelBase, nil, 0, nil)}
		}
	}()
	textStr2 := nth(0, trelRes)
	nTrel := nth(1, trelRes)
	trelStr := nth(2, trelRes)
	drelRes := xaMachoEncodeDrelocs(xaObjBDrelocs(bundle), dataSz, locMap, extMap, nil, nil)
	dataPats := alHead(drelRes)
	drelEnc := alTail(drelRes)
	nDrel := xaListLen(drelEnc)
	afterData := alWrap((alWrap((dataOff + dataSz)) + alWrap((leafPad + leafSz))))
	relBase := xaMachoAlignUp(afterData, 8)
	relPad := alWrap((relBase - afterData))
	trelOff := func() any { if (nTrel > 0) { return relBase }; return 0 }()
	drelBase := alWrap((relBase + alWrap((nTrel * 8))))
	drelOff := func() any { if (nDrel > 0) { return drelBase }; return 0 }()
	symOff := xaMachoAlignUp(alWrap((drelBase + alWrap((nDrel * 8)))), 8)
	strOff := alWrap((symOff + alWrap((nsyms * 16))))
	stRes := xaMachoBuildStrtab(allSyms, 1, []any{bytesByte(0)}, nil)
	strSz := nth(0, stRes)
	_ochk := func() any { if ((nsyms > 16777215) || (symOff > 4294967295) || (strOff > 4294967295) || (strSz > 4294967295)) { return func() any { panic("xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits") }() }; return true }()
	strBytes := nth(1, stRes)
	nlists := nth(2, stRes)
	hdrStr := xaMachoBuildHeader(
		plat,
		minos,
		sdk,
		textSz,
		dataAddr,
		dataSz,
		dataOff,
		bssAddr,
		bssSz,
		vmsize,
		filesize,
		trelOff,
		nTrel,
		drelOff,
		nDrel,
		symOff,
		nsyms,
		strOff,
		strSz,
		nLoc,
		nExtdef,
		afterGlob,
		nUndef,
		func() any { if (leafStr == nil) { return nil }; return []any{leafAddr, leafSz, alWrap((fileoff + leafAddr))} }(),
	)
	return bytesConcat(
		[]any{
			hdrStr,
			textStr2,
			xaMachoZerosStr(textPad),
			xaMachoPatchDataStr(dataStr, 0, dataPats, nil),
			xaMachoZerosStr(leafPad),
			func() any { if (leafStr == nil) { return "" }; return leafStr }(),
			xaMachoZerosStr(relPad),
			trelStr,
			xaMachoRelocsStrLoop(drelEnc, nil, 0, nil),
			xaMachoNlistsStrLoop(nlists, nil, 0, nil),
			strBytes,
		},
	)
}

