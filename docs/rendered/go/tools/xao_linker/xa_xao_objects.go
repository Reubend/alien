// [Alien pure view (go) | 258 fns, 0 structs | 42 effectful]
// effects: sys-exec=10, spawn=1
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alIsVec(x any) bool { _, ok := x.([]any); return ok }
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
func alRecv() any { return nil }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

type XalStrList = []string

type XalIntList = []int64

type XalVecList = [][]any

type XalIntMap = map[string]int64

type XalStrSet = map[string]bool

type XalVecMap = map[string][]any

type XalIdxIntMap = map[int64]int64

type XalIdxSet = map[int64]bool

type XalIdxStrMap = map[int64]string

type XalIdxVecMap = map[int64][]any

type XalUniqStrSet = map[string]bool

type XalUniqIntMap = map[string]int64

type XalUniqVecMap = map[string][]any

type XalUniqAnyMap = map[string]any

type XalOwnerMaskMap = map[string]struct{ Head int64; Tail int64 }

type XalUniqOwnerMaskMap = map[string]struct{ Head int64; Tail int64 }

type XalStrPair = struct{ Head string; Tail string }

type XalStrIntPair = struct{ Head string; Tail int64 }

type XalIntStrPair = struct{ Head int64; Tail string }

type XalIntPair = struct{ Head int64; Tail int64 }

type XalIdxObjPair = struct{ Head int64; Tail []any }

type XalStrAnyPair = struct{ Head string; Tail any }

type XalStrV256 = [][]string

// Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids.
// macro
func xalErrOf(form any) any {
	return alQuasiquote(alList(alSym("bind"), alList(alSym("_v#"), alSym("e#")), alUnquote(form), alSym("e#")))
}

// Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
// as a producer reports an error in its second value; body runs only after every producer succeeded.
// macro
func xalStLetOk(producer any, errMsg any, bnds any, body ...any) any {
	if (bnds == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
	} else {
		return alQuasiquote(alList(alSym("bind"), alList(alUnquote(alHead(alHead(bnds))), alSym("e#")), alList(alUnquote(producer), alUnquote(alHead(alTail(alHead(bnds))))), alList(alSym("if"), alSym("e#"), alUnquote(errMsg), alList(alSym("xal-st-let-ok"), alUnquote(producer), alUnquote(errMsg), alUnquote(alTail(bnds)), alUnquoteSplice(body)))))
	}
}

// Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
// evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
// macro
func xalWithToks(s any, p0 any, end any, bnds any, fail any, body ...any) any {
	if (bnds == nil) {
		return alQuasiquote(alList(alSym("if"), alList(alSym("fx<"), alList(alSym("xal-skip-ws-l"), alUnquote(s), alUnquote(p0), alUnquote(end)), alUnquote(end)), alUnquote(fail), alList(alSym("progn"), alUnquoteSplice(body))))
	} else {
		return alQuasiquote(alList(alSym("bind"), alList(alUnquote(alHead(alHead(bnds))), alUnquote(alHead(alTail(alHead(bnds))))), alList(alSym("xal-next-tok"), alUnquote(s), alUnquote(p0), alUnquote(end)), alList(alSym("if"), alList(alSym("fx<"), alUnquote(alHead(alHead(bnds))), 0), alUnquote(fail), alList(alSym("xal-with-toks"), alUnquote(s), alUnquote(alHead(alTail(alHead(bnds)))), alUnquote(end), alUnquote(alTail(bnds)), alUnquote(fail), alUnquoteSplice(body)))))
	}
}

// Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order.
// macro
func xalBinds(bnds any, body ...any) any {
	if (bnds == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
	} else {
		return alQuasiquote(alList(alSym("bind"), alUnquote(alHead(alHead(bnds))), alUnquote(alHead(alTail(alHead(bnds)))), alList(alSym("xal-binds"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))
	}
}

// Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
// `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
// last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
// `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
// macro
func xalLetChain(onErr any, bnds any, body ...any) any {
	if (bnds == nil) {
		return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
	} else {
		b := alHead(bnds)
		rest := alTail(bnds)
		if alEq(alHead(b), alSym("bind-ok")) {
			ev := alHead(reverse(nth(1, b)))
			return alQuasiquote(alList(alSym("bind"), alUnquote(nth(1, b)), alUnquote(nth(2, b)), alList(alSym("if"), alUnquote(ev), alList(alUnquoteSplice(onErr), alUnquote(ev)), alList(alSym("xal-let-chain"), alUnquote(onErr), alUnquote(rest), alUnquoteSplice(body)))))
		} else if alEq(alHead(b), alSym("bind")) {
			return alQuasiquote(alList(alSym("bind"), alUnquote(nth(1, b)), alUnquote(nth(2, b)), alList(alSym("xal-let-chain"), alUnquote(onErr), alUnquote(rest), alUnquoteSplice(body))))
		} else if alEq(alHead(b), alSym("fail-if")) {
			return alQuasiquote(alList(alSym("let"), alList(alList(alSym("e#"), alUnquote(nth(1, b)))), alList(alSym("if"), alSym("e#"), alList(alUnquoteSplice(onErr), alSym("e#")), alList(alSym("xal-let-chain"), alUnquote(onErr), alUnquote(rest), alUnquoteSplice(body)))))
		} else if alEq(alHead(b), alSym("fail-when")) {
			return alQuasiquote(alList(alSym("if"), alUnquote(nth(1, b)), alList(alUnquoteSplice(onErr), alUnquote(nth(2, b))), alList(alSym("xal-let-chain"), alUnquote(onErr), alUnquote(rest), alUnquoteSplice(body))))
		} else {
			return alQuasiquote(alList(alSym("let"), alList(alUnquote(b)), alList(alSym("xal-let-chain"), alUnquote(onErr), alUnquote(rest), alUnquoteSplice(body))))
		}
	}
}

// Return the smaller of two fixnum integers.
func xalMin2(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Tail-recursive accumulator helper counting elements in a list.
func xalListLenAcc[A any](xs []A, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return xalListLenAcc(alTail(xs), alWrap((acc + 1)))
	}
}

// Compute list length in O(1) stack space.
func xalListLen[A any](xs []A) int64 {
	return xalListLenAcc(xs, 0)
}

// Reverse-append a list onto an accumulator in O(n) tail-recursive steps.
func xalRevAppend[A any](xs []A, acc []A) []A {
	if (xs == nil) {
		return acc
	} else {
		return xalRevAppend(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Compute the byte padding needed to round offset n up to a multiple of align.
func xalAlignPad(n int64, align int64) int64 {
	rem := alMod(n, align)
	if (rem == 0) {
		return 0
	} else {
		return alWrap((align - rem))
	}
}

// Round a byte offset or size up to the next 4 KiB ELF page boundary.
func xalPageAlign4096(n int64) int64 {
	return (alWrap((n + 4095)) & -4096)
}

// Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1.
func xalSliceOpt(s string, p0 int64, p1 int64) string {
	if (p0 >= p1) {
		return ""
	} else {
		return alSub(s, p0, p1)
	}
}

// Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation.
func xalRepeatChunk(chunk string, cnt int64, acc XalStrList) string {
	if (cnt <= 0) {
		return bytesConcat(acc)
	} else {
		nacc := func() any { if ((cnt & 1) == 1) { return alCons(chunk, acc) }; return acc }()
		nh := alShr(cnt, 1)
		if (nh <= 0) {
			return bytesConcat(nacc)
		} else {
			return xalRepeatChunk(alCat(chunk, chunk), nh, nacc)
		}
	}
}

// Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes.
func xalZeros(n int64) string {
	if (n <= 0) {
		return ""
	} else {
		q := alShr(n, 3)
		r := (n & 7)
		qstr := func() any { if (q > 0) { return xalRepeatChunk(bytesU64(0), q, nil) }; return "" }()
		rstr := func() any { if (r > 0) { return xalRepeatChunk(bytesByte(0), r, nil) }; return "" }()
		if (q == 0) {
			return rstr
		} else if (r == 0) {
			return qstr
		} else {
			return alCat(qstr, rstr)
		}
	}
}

// Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding.
func xalNops(n int64) string {
	if (n <= 0) {
		return ""
	} else {
		return xalRepeatChunk(bytesByte(144), n, nil)
	}
}

// Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding.
func xalA64Nops(n int64) string {
	if (n <= 0) {
		return ""
	} else if (!((n & 3) == 0)) {
		panic("AArch64 NOP padding must be a multiple of 4")
	} else {
		return xalRepeatChunk(bytesU32(3573751839), alShr(n, 2), nil)
	}
}

// Tail-recursively convert a list of byte values into a binary string.
func xalBytesOfLoop(bs XalIntList, acc XalStrList) string {
	if (bs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalBytesOfLoop(alTail(bs), alCons(bytesByte(alHead(bs)), acc))
	}
}

// Pack a list of unsigned byte integers into a binary string.
func xalBytesOf(bs XalIntList) string {
	return xalBytesOfLoop(bs, nil)
}

// Sign-extend a 32-bit unsigned integer into a signed fixnum.
func xalU32ToI32(u int64) int64 {
	if (u >= 2147483648) {
		return alWrap((u - 4294967296))
	} else {
		return u
	}
}

// Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap.
func xalCheckRange(buf string, pos int64, rlen int64, what string) any {
	n := alLen(buf)
	if ((pos < 0) || (pos > n) || (rlen < 0) || (rlen > 268435456) || (rlen > alWrap((n - pos)))) {
		panic(alCat("Truncated or malformed binary ", what))
	} else {
		return nil
	}
}

// Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap.
func xalCheckSecLen(v int64, what string) int64 {
	if ((v < 0) || (v > 268435456)) {
		panic(alCat("Invalid or oversized section length: ", what))
	} else {
		return v
	}
}

// Bounds-check and read a little-endian u32 from a binary buffer at pos.
func xalReadU32At(buf string, pos int64) int64 {
	xalCheckRange(buf, pos, 4, "u32")
	return bytesU32At(buf, pos)
}

// Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60).
func xalReadU64At(buf string, pos int64) any {
	xalCheckRange(buf, pos, 8, "u64")
	return bytesU64At(buf, pos)
}

// Bounds-check and extract a binary slice of length rlen starting at pos.
func xalReadSliceAt(buf string, pos int64, rlen int64, what string) string {
	xalCheckRange(buf, pos, rlen, what)
	return xalSliceOpt(buf, pos, alWrap((pos + rlen)))
}

// Decode a length-prefixed string and its next offset, checking both fields against one buffer length.
// local
func xalReadStrAt(buf string, pos int64) (any, any) {
	n := alLen(buf)
	if ((pos < 0) || (pos > alWrap((n - 4)))) {
		panic("Truncated or malformed binary u32")
	} else {
		slen := bytesU32At(buf, pos)
		s0 := alWrap((pos + 4))
		if ((slen > 268435456) || (slen > alWrap((n - s0)))) {
			panic("Truncated or malformed binary string")
		} else {
			s1 := alWrap((s0 + slen))
			return func() any { if (slen == 0) { return "" }; return alSub(buf, s0, s1) }(), s1
		}
	}
}

// 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
// Split up to remaining elements off the front of a list for 256-way vector chunking.
func xalSplitPrefix[A any](xs []A, remaining int64, acc []A) (any, any) {
	if ((xs == nil) || (remaining <= 0)) {
		return reverse(acc), xs
	} else {
		return xalSplitPrefix(alTail(xs), alWrap((remaining - 1)), alCons(alHead(xs), acc))
	}
}

// Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector.
func xalV256Chunks[A any](xs []A, acc [][]A) [][]A {
	if (xs == nil) {
		return alApply(vec, reverse(acc))
	} else {
		blk, rem := xalSplitPrefix(xs, 256, nil)
		return xalV256Chunks(rem, alCons(alApply(vec, blk), acc))
	}
}

// Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup.
func xalListToV256[A any](xs []A) [][]A {
	if (xs == nil) {
		return []any{}
	} else {
		return xalV256Chunks(xs, nil)
	}
}

// Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index.
func xalV256Ref[A any](v [][]A, idx int64) A {
	hi := alShr(idx, 8)
	lo := (idx & 255)
	if ((idx < 0) || (hi >= alLen(v))) {
		panic("Relocation symbol index out of bounds")
	} else {
		blk := alAt(v, hi)
		if (lo >= alLen(blk)) {
			panic("Relocation symbol index out of bounds")
		} else {
			return alAt(blk, lo)
		}
	}
}

// String comparison & 100% tail-recursive natural bottom-up merge sort
// Compare bytes from the first nonmatching word or the remaining short suffix.
func xalStrCmpByteLoop(a string, b string, i int64, lim int64) int64 {
	if (i >= lim) {
		return 0
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca == cb) {
			return xalStrCmpByteLoop(a, b, alWrap((i + 1)), lim)
		} else if (ca < cb) {
			return -1
		} else {
			return 1
		}
	}
}

// Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch.
func xalStrCmpLoop(a string, b string, i int64, lim int64) int64 {
	if ((alWrap((i + 4)) <= lim) && (bytesU32At(a, i) == bytesU32At(b, i))) {
		return xalStrCmpLoop(a, b, alWrap((i + 4)), lim)
	} else {
		return xalStrCmpByteLoop(a, b, i, lim)
	}
}

// Return true if string a is lexicographically less than string b.
func xalStrLt(a string, b string) bool {
	la := alLen(a)
	lb := alLen(b)
	lim := func() any { if (la < lb) { return la }; return lb }()
	c := xalStrCmpLoop(a, b, 0, lim)
	if (c == 0) {
		return (la < lb)
	} else {
		return (c < 0)
	}
}

// Merge two sorted lists of (string . value) pairs in ascending car order.
func xalMergeStrCar[V any](a []struct{ Head string; Tail V }, b []struct{ Head string; Tail V }, acc []struct{ Head string; Tail V }) []struct{ Head string; Tail V } {
	if (a == nil) {
		return xalRevAppend(acc, b)
	} else if (b == nil) {
		return xalRevAppend(acc, a)
	} else if alTruthy(xalStrLt(caar(b), caar(a))) {
		return xalMergeStrCar(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xalMergeStrCar(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Pairwise-merge adjacent sorted runs of (string . value) pairs.
func xalMergeStrPass[V any](runs [][]struct{ Head string; Tail V }, acc [][]struct{ Head string; Tail V }) [][]struct{ Head string; Tail V } {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xalMergeStrPass(
			alTail(alTail(runs)),
			alCons(xalMergeStrCar(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort.
func xalRunsStrCar[V any](xs []struct{ Head string; Tail V }, curRev []struct{ Head string; Tail V }, runs [][]struct{ Head string; Tail V }) [][]struct{ Head string; Tail V } {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else {
		x := alHead(xs)
		if ((curRev == nil) || (!(alTruthy(xalStrLt(alHead(x), caar(curRev)))))) {
			return xalRunsStrCar(alTail(xs), alCons(x, curRev), runs)
		} else {
			return xalRunsStrCar(alTail(xs), []any{x}, alCons(reverse(curRev), runs))
		}
	}
}

// Repeatedly merge sorted (string . value) runs until a single sorted list remains.
func xalMsortStrRuns[V any](runs [][]struct{ Head string; Tail V }) []struct{ Head string; Tail V } {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xalMsortStrRuns(xalMergeStrPass(runs, nil))
	}
}

// Tail-recursively sort an association list by ascending string key for deterministic output.
func xalSortByCarStr[V any](xs []struct{ Head string; Tail V }) []struct{ Head string; Tail V } {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xalMsortStrRuns(xalRunsStrCar(xs, nil, nil))
	}
}

// Merge two sorted lists of strings in ascending lexicographical order.
func xalMergeStrList(a XalStrList, b XalStrList, acc XalStrList) XalStrList {
	if (a == nil) {
		return xalRevAppend(acc, b)
	} else if (b == nil) {
		return xalRevAppend(acc, a)
	} else if alTruthy(xalStrLt(alHead(b), alHead(a))) {
		return xalMergeStrList(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xalMergeStrList(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Pairwise-merge adjacent sorted runs of strings.
func xalMergeStrListPass(runs []XalStrList, acc []XalStrList) []XalStrList {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xalMergeStrListPass(
			alTail(alTail(runs)),
			alCons(xalMergeStrList(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Extract ascending natural runs from a string list for bottom-up merge sort.
func xalRunsStrList(xs XalStrList, curRev XalStrList, runs []XalStrList) []XalStrList {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else {
		x := alHead(xs)
		if ((curRev == nil) || (!(alTruthy(xalStrLt(x, alHead(curRev)))))) {
			return xalRunsStrList(alTail(xs), alCons(x, curRev), runs)
		} else {
			return xalRunsStrList(alTail(xs), []any{x}, alCons(reverse(curRev), runs))
		}
	}
}

// Repeatedly merge sorted string runs until one sorted list remains.
func xalMsortStrListRuns(runs []XalStrList) XalStrList {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xalMsortStrListRuns(xalMergeStrListPass(runs, nil))
	}
}

// Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing.
func xalSortStrList(xs XalStrList) XalStrList {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xalMsortStrListRuns(xalRunsStrList(xs, nil, nil))
	}
}

// Merge two sorted lists of (fixnum . value) pairs in ascending car order.
func xalMergeFxCar[V any](a []struct{ Head int64; Tail V }, b []struct{ Head int64; Tail V }, acc []struct{ Head int64; Tail V }) []struct{ Head int64; Tail V } {
	if (a == nil) {
		return xalRevAppend(acc, b)
	} else if (b == nil) {
		return xalRevAppend(acc, a)
	} else if (caar(b) < caar(a)) {
		return xalMergeFxCar(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xalMergeFxCar(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Pairwise-merge adjacent sorted runs of (fixnum . value) pairs.
func xalMergeFxPass[V any](runs [][]struct{ Head int64; Tail V }, acc [][]struct{ Head int64; Tail V }) [][]struct{ Head int64; Tail V } {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xalMergeFxPass(
			alTail(alTail(runs)),
			alCons(xalMergeFxCar(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Extract ascending natural runs from a list of (fixnum . value) pairs.
func xalRunsFxCar[V any](xs []struct{ Head int64; Tail V }, curRev []struct{ Head int64; Tail V }, runs [][]struct{ Head int64; Tail V }) [][]struct{ Head int64; Tail V } {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else {
		x := alHead(xs)
		if ((curRev == nil) || (alHead(x) >= caar(curRev))) {
			return xalRunsFxCar(alTail(xs), alCons(x, curRev), runs)
		} else {
			return xalRunsFxCar(alTail(xs), []any{x}, alCons(reverse(curRev), runs))
		}
	}
}

// Repeatedly merge sorted (fixnum . value) runs until one sorted list remains.
func xalMsortFxRuns[V any](runs [][]struct{ Head int64; Tail V }) []struct{ Head int64; Tail V } {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xalMsortFxRuns(xalMergeFxPass(runs, nil))
	}
}

// Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching.
func xalSortByCarFx[V any](xs []struct{ Head int64; Tail V }) []struct{ Head int64; Tail V } {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xalMsortFxRuns(xalRunsFxCar(xs, nil, nil))
	}
}

// Sort job vectors descending by slot `slot` (for LPT scheduling)
// Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
func xalMergeVdesc(a XalVecList, b XalVecList, slot int64, acc XalVecList) XalVecList {
	if (a == nil) {
		return xalRevAppend(acc, b)
	} else if (b == nil) {
		return xalRevAppend(acc, a)
	} else if (alAt(alHead(b), slot) > alAt(alHead(a), slot)) {
		return xalMergeVdesc(a, alTail(b), slot, alCons(alHead(b), acc))
	} else {
		return xalMergeVdesc(alTail(a), b, slot, alCons(alHead(a), acc))
	}
}

// Pairwise-merge adjacent descending-sorted vector runs by slot.
func xalMergeVdescPass(runs []XalVecList, slot int64, acc []XalVecList) []XalVecList {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xalMergeVdescPass(
			alTail(alTail(runs)),
			slot,
			alCons(xalMergeVdesc(alHead(runs), alHead(alTail(runs)), slot, nil), acc),
		)
	}
}

// Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling.
func xalRunsVdesc(xs XalVecList, slot int64, curRev XalVecList, runs []XalVecList) []XalVecList {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else {
		x := alHead(xs)
		if ((curRev == nil) || (alAt(x, slot) <= alAt(alHead(curRev), slot))) {
			return xalRunsVdesc(alTail(xs), slot, alCons(x, curRev), runs)
		} else {
			return xalRunsVdesc(alTail(xs), slot, []any{x}, alCons(reverse(curRev), runs))
		}
	}
}

// Repeatedly merge descending vector runs until a single sorted list remains.
func xalMsortVdescRuns(runs []XalVecList, slot int64) XalVecList {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xalMsortVdescRuns(xalMergeVdescPass(runs, slot, nil), slot)
	}
}

// Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing.
func xalSortVdesc(xs XalVecList, slot int64) XalVecList {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xalMsortVdescRuns(xalRunsVdesc(xs, slot, nil, nil), slot)
	}
}

// Path Helpers
// Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
func xalRfindByte(s string, b int64, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == b) {
		return i
	} else {
		return xalRfindByte(s, b, alWrap((i - 1)))
	}
}

// Return the parent directory portion of a POSIX path.
func xalPathDirname(p string) string {
	n := alLen(p)
	idx := xalRfindByte(p, 47, alWrap((n - 1)))
	if (idx < 0) {
		return "."
	} else if (idx == 0) {
		return "/"
	} else {
		return alSub(p, 0, idx)
	}
}

// Return the final filename component of a POSIX path.
func xalPathBasename(p string) string {
	n := alLen(p)
	idx := xalRfindByte(p, 47, alWrap((n - 1)))
	if (idx < 0) {
		return p
	} else {
		return alSub(p, alWrap((idx + 1)), n)
	}
}

// Join two path components with a single slash, omitting empty or '.' prefixes.
func xalPathJoin(a string, b string) string {
	la := alLen(a)
	if ((la == 0) || alEqual(a, ".")) {
		return b
	} else if (alAt(a, alWrap((la - 1))) == 47) {
		return alCat(a, b)
	} else {
		return alCat(a, "/", b)
	}
}

// Strip the trailing '.ext' suffix from a filename when a dot appears after index 0.
func xalStripExt(name string) string {
	n := alLen(name)
	idx := xalRfindByte(name, 46, alWrap((n - 1)))
	if (idx > 0) {
		return alSub(name, 0, idx)
	} else {
		return name
	}
}

// Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.').
func xalIsStemOk(c int64) bool {
	return (((c >= 48) && (c <= 57)) ||
		((c >= 65) && (c <= 90)) ||
		((c >= 97) && (c <= 122)) ||
		(c == 95) ||
		(c == 45) ||
		(c == 46))
}

// Collapse runs of unsafe path characters into single underscores to form a safe cache stem.
func xalSafeStemLoop(s string, i int64, n int64, inBad bool, acc XalStrList) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		if alTruthy(xalIsStemOk(c)) {
			return xalSafeStemLoop(s, alWrap((i + 1)), n, nil, alCons(bytesByte(c), acc))
		} else if alTruthy(inBad) {
			return xalSafeStemLoop(s, alWrap((i + 1)), n, true, acc)
		} else {
			return xalSafeStemLoop(s, alWrap((i + 1)), n, true, alCons("_", acc))
		}
	}
}

// Sanitize a source filename stem for cache artifact naming, using fallback if empty.
func xalSafeStem(raw string, fallback string) string {
	res := xalSafeStemLoop(raw, 0, alLen(raw), nil, nil)
	if (alLen(res) == 0) {
		return fallback
	} else {
		return res
	}
}

// Create each missing directory prefix along dir using sys-mkdir.
// !caps: !fs-rw
func xalMkdirPLoop(dir string, pos int64, n int64) bool {
	if (pos >= n) {
		return sysMkdir(dir)
	} else {
		sl := stringFind(dir, "/", pos)
		if (sl < 0) {
			return sysMkdir(dir)
		} else {
			if (sl > 0) {
				sysMkdir(alSub(dir, 0, sl))
			}
			return xalMkdirPLoop(dir, alWrap((sl + 1)), n)
		}
	}
}

// Ensure a directory and all its parents exist on disk.
// !caps: !fs
func xalMkdirP(dir string) bool {
	if (alEqual(dir, "") || alEqual(dir, ".") || alEqual(dir, "/")) {
		return true
	} else {
		st := sysStat(dir)
		if (alTruthy(st) && alTruthy(nth(3, st))) {
			return true
		} else {
			return xalMkdirPLoop(dir, 1, alLen(dir))
		}
	}
}

// Write bytes to a timestamped temp file beside path and atomically rename into place.
// !caps: (!io !fs)
func xalAtomicWriteTs(data string, path string, mode int64, tag string, ts string) bool {
	dir := xalPathDirname(path)
	base := xalPathBasename(path)
	tmp := xalPathJoin(dir, alCat(".tmp_", tag, "_", ts, "_", base))
	xalMkdirP(dir)
	bytesWriteFile(data, tmp, mode)
	if alTruthy(sysRename(tmp, path)) {
		return true
	} else {
		sysUnlink(tmp)
		return nil
	}
}

// Atomically write a file using the current nanosecond clock to disambiguate temp names.
// !caps: (!io !fs)
func xalAtomicWrite(data string, path string, mode int64, tag string) bool {
	return xalAtomicWriteTs(data, path, mode, tag, alStr(sysTimeNs()))
}

// Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes.
func xalMacMsg(path string, data string) string {
	base := xalPathBasename(path)
	return bytesConcat([]any{"alien-xao-cache-v1\n", alStr(alLen(base)), ":", base, "\n", data})
}

// Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact.
func xalMacPath(path string) string {
	return alCat(path, ".mac")
}

// sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
// (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
// !caps: (!fs-ro !try)
func xalLstatOrErr(p string) any {
	r := xaTry(
		func() any {
			return sysLstat(p)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return alSym("err")
	}
}

// sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil).
// !caps: (!fs-ro !try)
func xalStatQuiet(p string) any {
	r := xaTry(
		func() any {
			return sysStat(p)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// sys-lstat under xa-try that reports an inaccessible path like a missing one (nil).
// !caps: (!fs-ro !try)
func xalLstatQuiet(p string) any {
	r := xalLstatOrErr(p)
	if alEq(r, alSym("err")) {
		return nil
	} else {
		return r
	}
}

// sys-readlink under xa-try, returning nil when the link cannot be read.
// !caps: (!fs-ro !try)
func xalReadlinkQuiet(p string) any {
	r := xaTry(
		func() any {
			return sysReadlink(p)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices.
func xalRegStatP(st any) bool {
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768))
}

// Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable.
// !caps: (!fs-ro !try)
func xalReadRegular(path string) any {
	st := xalStatQuiet(path)
	if (!alTruthy(xalRegStatP(st))) {
		return nil
	} else {
		return xalReadInput(path)
	}
}

// Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil.
// local
func xalMacVerified(key string, path string, data any, mac any) any {
	if (alTruthy(data) &&
		alTruthy(mac) &&
		(alLen(mac) == 32) &&
		alEqual(mac, hmacSha256(key, xalMacMsg(path, data)))) {
		return data
	} else {
		return nil
	}
}

// Returns the file bytes only if a valid tag for exactly these bytes exists; else nil.
// !caps: (!fs-ro !try)
func xalReadAuthentic(key string, path string) any {
	return xalMacVerified(key, path, xalReadRegular(path), xalReadRegular(xalMacPath(path)))
}

// Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch.
// !caps: !fs-ro
func xalReadAuthenticNotry(key string, path string) any {
	return xalMacVerified(key, path, xalReadInputNotry(path), xalReadInputNotry(xalMacPath(path)))
}

// Return true if a cached file exists and passes HMAC-SHA256 authentication under key.
// !caps: (!fs-ro !try)
func xalAuthenticP(key string, path string) bool {
	return (!(xalReadAuthentic(key, path) == nil))
}

// Keep the authenticated object bytes for decoding after the entire plan has passed validation.
// !caps: (!fs-ro !try)
func xalReadPlanObjects(key string, paths XalStrList, acc XalStrList) (any, any) {
	if (paths == nil) {
		return reverse(acc), true
	} else {
		raw := xalReadAuthentic(key, alHead(paths))
		if (raw == nil) {
			return nil, nil
		} else {
			return xalReadPlanObjects(key, alTail(paths), alCons(raw, acc))
		}
	}
}

// Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly).
// !caps: (!fs-ro !actors !try)
func xalPlanObjWorker(parent any, key any) any {
	cont := func() any {
		__xar_msg := alRecv() // recv-match
		if (__xar_msg == nil) {
			return nil
		}
		job := __xar_msg
		_ = job
		r := xaTry(
			func() any {
				return xalReadAuthenticNotry(key, alTail(job))
			},
		)
		raw := func() any { if alEq(alAt(r, 0), alSym("ok")) { return alAt(r, 1) }; return nil }()
		send(parent, []any{alSym("ok"), self(), alHead(job), raw})
		return true
	}()
	if alTruthy(cont) {
		return xalPlanObjWorker(parent, key)
	} else {
		return nil
	}
}

// Spawn n actor workers for parallel plan-object HMAC authentication.
// !caps: (!fs-ro !actors !try)
func xalSpawnPlanWorkers(parent any, key any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xalSpawnPlanWorkers(
			parent,
			key,
			alWrap((n - 1)),
			alCons(spawn(xalPlanObjWorker, []any{parent, key}), acc),
		)
	}
}

// Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers.
// !caps: !actors
func xalPlanPoolLoop(remJobs any, pending any, resMap any) any {
	if (pending <= 0) {
		return resMap
	} else {
		msg := func() any {
			__xar_msg := alRecv() // recv-match
			if (alIsVec(__xar_msg) && (alLen(__xar_msg) == 4) && (alAt(__xar_msg, 0) == alSym("ok")) && true && true && true) {
				wpid := alAt(__xar_msg, 1)
				_ = wpid
				idx := alAt(__xar_msg, 2)
				_ = idx
				raw := alAt(__xar_msg, 3)
				_ = raw
				return []any{wpid, idx, raw}
			}
			return nil
		}()
		wpid := alAt(msg, 0)
		idx := alAt(msg, 1)
		raw := alAt(msg, 2)
		nmap := alPut(resMap, idx, raw)
		if (remJobs == nil) {
			send(wpid, nil)
			return xalPlanPoolLoop(nil, alWrap((pending - 1)), nmap)
		} else {
			send(wpid, alHead(remJobs))
			return xalPlanPoolLoop(alTail(remJobs), pending, nmap)
		}
	}
}

// Build indexed `(idx . path)` jobs for parallel plan-object authentication.
func xalMkIdxPathJobs(paths any, idx any, acc any) any {
	if (paths == nil) {
		return reverse(acc)
	} else {
		return xalMkIdxPathJobs(alTail(paths), alWrap((idx + 1)), alCons(alCons(idx, alHead(paths)), acc))
	}
}

// Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth.
func xalCollectPlanRaws(resMap any, i any, n any, acc any) (any, any) {
	if (i >= n) {
		return reverse(acc), true
	} else {
		raw := alGet(resMap, i)
		if (raw == nil) {
			return nil, nil
		} else {
			return xalCollectPlanRaws(resMap, alWrap((i + 1)), n, alCons(raw, acc))
		}
	}
}

// Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results.
// local
// !caps: (!fs-ro !actors !try)
func xalReadPlanObjectsPar(key string, paths XalStrList, workers int64, parallelWork bool) any {
	n := xalListLen(paths)
	if ((!alTruthy(parallelWork)) || (workers <= 1) || (n < 16)) {
		return xalReadPlanObjects(key, paths, nil)
	} else {
		jobs := xalMkIdxPathJobs(paths, 0, nil)
		nw := xalMin2(workers, n)
		pids := xalSpawnPlanWorkers(self(), key, nw, nil)
		rem, pend := xalDispatchInit(pids, jobs, 0)
		resMap := xalPlanPoolLoop(rem, pend, map[any]any{})
		return xalCollectPlanRaws(resMap, 0, n, nil)
	}
}

// Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag.
// !caps: (!io !fs)
func xalAtomicWriteAuthTs(key string, data string, path string, mode int64, tag string, ts string) bool {
	if alTruthy(xalAtomicWriteTs(data, path, mode, tag, ts)) {
		return xalAtomicWriteTs(
			hmacSha256(key, xalMacMsg(path, data)),
			xalMacPath(path),
			384,
			alCat(tag, "m"),
			ts,
		)
	} else {
		panic("non-exhaustive")
	}
}

// Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp.
// !caps: (!io !fs)
func xalAtomicWriteAuth(key string, data string, path string, mode int64, tag string) bool {
	return xalAtomicWriteAuthTs(key, data, path, mode, tag, alStr(sysTimeNs()))
}

// Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback.
func xalShMeScript() string {
	return "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); "
}

// Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment.
// local
func xalBsdHostScript() string {
	return alCat("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; ", "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ")
}

// Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations.
// local
func xalBsdStatScript() string {
	return alCat("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; ", "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; ", "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; ", "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ")
}

// Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path.
// local
func xalBsdRealpathScript() string {
	return alCat("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; ", "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; ", "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ")
}

// Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups.
// local
func xalBsdPgsafeScript() string {
	return alCat("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; ", "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; ", "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; ", "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; ", "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ")
}

// Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink.
func xalChkPfxScript() string {
	return "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; "
}

// Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script).
func xalPgsafeDefsScript() string {
	return alCat("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; ", "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; ", "")
}

// Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call.
func xalCheckAncestorsScript() any {
	return alCat(xalPgsafeDefsScript(), xalBsdPgsafeScript(), "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; ", "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ")
}

// Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory.
func xalCacheSecretScript() string {
	return alCat("set -eu; PATH=/usr/bin:/bin; umask 077; ", xalBsdHostScript(), xalBsdStatScript(), xalBsdRealpathScript(), xalShMeScript(), "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); ", xalCheckAncestorsScript(), "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; ", "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; ", "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"")
}

// Returns (values secret-or-nil key-path-or-nil err-or-nil)
// Establish or load the private per-user HMAC cache key and return both the secret and its file path.
// !caps: !exec
func xalResolveCacheSecretWithPath() (any, any, any) {
	res := sysExec([]any{"/bin/sh", "-c", xalCacheSecretScript()}, "")
	out := alHead(alTail(res))
	nul := func() any { if (alHead(res) == 0) { return bytesFindByte(out, 0, 0) }; return -1 }()
	if ((alHead(res) == 0) && (nul > 0) && (alWrap((alLen(out) - alWrap((nul + 1)))) >= 32)) {
		return alSub(out, alWrap((nul + 1)), alLen(out)), alSub(out, 0, nul), nil
	} else {
		return nil, nil, alCat("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): ", xalTailStr(nth(2, res), 300))
	}
}

// Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path.
// !caps: (!fs !exec)
func xalOutputStaging(path string) (any, any) {
	dir := xalPathDirname(path)
	check := alCat("set -eu; umask 077; ", xalBsdHostScript(), xalBsdStatScript(), xalBsdRealpathScript(), "directory=$(_rp_m \"$1\"); ", xalShMeScript(), xalCheckAncestorsScript(), "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\"")
	res := sysExec([]any{"/bin/sh", "-c", check, "_", dir}, "")
	out := alHead(alTail(res))
	if ((!(alHead(res) == 0)) || (alLen(out) < 2)) {
		return nil, "Cannot stage XAO output under an untrusted or inaccessible directory"
	} else {
		return alSub(out, 0, alWrap((alLen(out) - 1))), nil
	}
}

// Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain).
// !caps: !exec
func xalRmEmptyStage(dir any) any {
	if (alTruthy(dir) && (alLen(dir) > 0)) {
		r := sysExec([]any{"/bin/rmdir", "--", dir}, "")
		if (alHead(r) == 0) {
			return nil
		} else {
			return xalRmTempDir(dir)
		}
	} else {
		return nil
	}
}

// Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage.
// local
// !caps: (!fs !exec !try)
func xalPublishFromStaging(data string, path string, staging string) bool {
	file := xalPathJoin(staging, "elf")
	destination := xalPathJoin(xalPathDirname(staging), xalPathBasename(path))
	written := xaTry(
		func() any {
			return bytesWriteFile(data, file, 493)
		},
	)
	published := alAnd(alEq(alAt(written, 0), alSym("ok")), func() any { return sysRename(file, destination) })
	xalRmEmptyStage(staging)
	return published
}

// Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place.
// !caps: (!fs !exec !try)
func xalPublishElf(data string, path string) bool {
	staging, err := xalOutputStaging(path)
	if alTruthy(err) {
		return nil
	} else {
		return xalPublishFromStaging(data, path, staging)
	}
}

// Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir.
// !caps: (!fs !exec !try)
func xalPublishElfWithStage(data any, path any, stageInfo any) any {
	if (stageInfo == nil) {
		return xalPublishElf(data, path)
	} else if alEq(alAt(stageInfo, 0), alSym("priv")) {
		odir := alAt(stageInfo, 1)
		ts := alAt(stageInfo, 2)
		base := xalPathBasename(path)
		dest := xalPathJoin(odir, base)
		tmp := xalPathJoin(odir, alCat(".tmp_elf_", ts, "_", alSub(xalHash16(base), 0, 8)))
		written := xaTry(
			func() any {
				return bytesWriteFile(data, tmp, 493)
			},
		)
		if (alEq(alAt(written, 0), alSym("ok")) && alTruthy(sysRename(tmp, dest))) {
			return true
		} else {
			sysUnlink(tmp)
			return nil
		}
	} else {
		return xalPublishFromStaging(data, path, alAt(stageInfo, 1))
	}
}

// Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string.
func xalHexCh(n int64) string {
	__xar_case_k := n
	switch __xar_case_k {
	case 0:
		return "0"
	case 1:
		return "1"
	case 2:
		return "2"
	case 3:
		return "3"
	case 4:
		return "4"
	case 5:
		return "5"
	case 6:
		return "6"
	case 7:
		return "7"
	case 8:
		return "8"
	case 9:
		return "9"
	case 10:
		return "a"
	case 11:
		return "b"
	case 12:
		return "c"
	case 13:
		return "d"
	case 14:
		return "e"
	default:
		return "f"
	}
}

// Pack one byte's two lowercase hex digits into a little-endian 16-bit word.
// local
func xalHexPairWord(b int64) int64 {
	digits := "0123456789abcdef"
	hi := alAt(digits, alShr(b, 4))
	lo := alAt(digits, (b & 15))
	return (hi | alWrap(alShl(lo, 8)))
}

// Encode pairs of digest bytes with a single string allocation per four hex digits.
// local
func xalDigestHexLoop(d string, i int64, n int64, acc XalStrList) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		a := xalHexPairWord(alAt(d, i))
		b := xalHexPairWord(alAt(d, alWrap((i + 1))))
		four := bytesU32((a | alWrap(alShl(b, 16))))
		return xalDigestHexLoop(d, alWrap((i + 2)), n, alCons(four, acc))
	}
}

// Compute the full 64-character lowercase SHA-256 hex digest of a byte string.
func xalHash16(s string) string {
	return xalDigestHexLoop(sha256(s), 0, 32, nil)
}

// Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming.
func xalHash8(s string) string {
	return xalDigestHexLoop(sha256(s), 0, 4, nil)
}

// SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts.
func xalHash16MultiLoop(xs XalStrList, acc XalStrList) string {
	if (xs == nil) {
		return xalHash16(bytesConcat(reverse(acc)))
	} else {
		return xalHash16MultiLoop(alTail(xs), alCons(alHead(xs), alCons(bytesU64(alLen(alHead(xs))), acc)))
	}
}

// Compute a length-prefixed SHA-256 content identity over a list of byte strings.
func xalHash16Multi(xs XalStrList) string {
	return xalHash16MultiLoop(xs, nil)
}

// Hash a string with SHA-256 and return its lowercase hex digest.
func xalSha256Hex(s string) string {
	return xalHash16(s)
}

// Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing.
func xalFramePartsLoop(xs XalStrList, acc XalStrList) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		x := alHead(xs)
		return xalFramePartsLoop(
			alTail(xs),
			alCons("\n", alCons(x, alCons(":", alCons(alStr(alLen(x)), acc)))),
		)
	}
}

// Compute an unambiguous SHA-256 hex digest over framed multi-part inputs.
func xalSha256MultiHex(xs XalStrList) string {
	return xalSha256Hex(xalFramePartsLoop(xs, nil))
}

// Decode one ASCII hex digit byte to 0..15, or -1 if invalid.
func xalHexNib(c int64) int64 {
	if ((c >= 48) && (c <= 57)) {
		return alWrap((c - 48))
	} else if ((c >= 97) && (c <= 102)) {
		return alWrap((c - 87))
	} else if ((c >= 65) && (c <= 70)) {
		return alWrap((c - 55))
	} else {
		return -1
	}
}

// Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section.
func xalHexDecTail(s string, i int64, end int64, acc XalStrList) (any, any) {
	if (i >= end) {
		return bytesConcat(reverse(acc)), nil
	} else {
		hi := xalHexNib(alAt(s, i))
		lo := xalHexNib(alAt(s, alWrap((i + 1))))
		if ((hi < 0) || (lo < 0)) {
			return nil, "Invalid hex digit"
		} else {
			return xalHexDecTail(s, alWrap((i + 2)), end, alCons(bytesByte((alWrap(alShl(hi, 4)) | lo)), acc))
		}
	}
}

// Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks.
func xalHexDecU32(s string, i int64, lim int64, end int64, acc XalStrList) (any, any) {
	if (i > lim) {
		return xalHexDecTail(s, i, end, acc)
	} else {
		n0 := xalHexNib(alAt(s, i))
		n1 := xalHexNib(alAt(s, alWrap((i + 1))))
		n2 := xalHexNib(alAt(s, alWrap((i + 2))))
		n3 := xalHexNib(alAt(s, alWrap((i + 3))))
		n4 := xalHexNib(alAt(s, alWrap((i + 4))))
		n5 := xalHexNib(alAt(s, alWrap((i + 5))))
		n6 := xalHexNib(alAt(s, alWrap((i + 6))))
		n7 := xalHexNib(alAt(s, alWrap((i + 7))))
		if ((((n0 | n1) | (n2 | n3)) | ((n4 | n5) | (n6 | n7))) < 0) {
			return nil, "Invalid hex digit"
		} else {
			b0 := (alWrap(alShl(n0, 4)) | n1)
			b1 := (alWrap(alShl(n2, 4)) | n3)
			b2 := (alWrap(alShl(n4, 4)) | n5)
			b3 := (alWrap(alShl(n6, 4)) | n7)
			w := (b0 | (alWrap(alShl(b1, 8)) | (alWrap(alShl(b2, 16)) | alWrap(alShl(b3, 24)))))
			return xalHexDecU32(s, alWrap((i + 8)), lim, end, alCons(bytesU32(w), acc))
		}
	}
}

// Decode an even-length hex slice [start, end) into raw section bytes.
func xalHexDecode(s string, start int64, end int64) any {
	len_2 := alWrap((end - start))
	if (len_2 == 0) {
		return alValues("", nil)
	} else if (!((len_2 & 1) == 0)) {
		return alValues(nil, "Odd-length hex string")
	} else {
		return xalHexDecU32(s, start, alWrap((end - 8)), end, nil)
	}
}

// Tail-recursively encode raw section bytes into lowercase hexadecimal.
func xalHexEncLoop(s string, i int64, n int64, acc XalStrList) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		b := alAt(s, i)
		return xalHexEncLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(xalHexCh((b & 15)), alCons(xalHexCh(alShr(b, 4)), acc)),
		)
	}
}

// Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization.
func xalHexEncode(s string) string {
	return xalHexEncLoop(s, 0, alLen(s), nil)
}

// Parse unsigned decimal digits within a slice, guarding against fixnum overflow.
func xalParseIntDigits(s string, i int64, end int64, acc int64) (any, any) {
	if (i >= end) {
		return acc, true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			if (acc > 100000000000000) {
				return 0, nil
			} else {
				return xalParseIntDigits(s, alWrap((i + 1)), end, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
			}
		} else {
			return 0, nil
		}
	}
}

// Parse an optional-sign decimal integer directly from a string slice without allocating substrings.
func xalParseIntSlice(s string, start int64, end int64) any {
	if (start >= end) {
		return alValues(0, nil)
	} else if (alAt(s, start) == 45) {
		if (alWrap((start + 1)) == end) {
			return alValues(0, nil)
		} else {
			v, ok := xalParseIntDigits(s, alWrap((start + 1)), end, 0)
			if alTruthy(ok) {
				return alValues(alWrap((0 - v)), true)
			} else {
				return alValues(0, nil)
			}
		}
	} else {
		return xalParseIntDigits(s, start, end, 0)
	}
}

// Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0').
func xalParseUintSlice(s string, start int64, end int64) (any, any) {
	if (start >= end) {
		return 0, nil
	} else {
		return xalParseIntDigits(s, start, end, 0)
	}
}

// Check that every byte in [i, end) is an ASCII decimal digit.
func xalAllDigitsSlice(s string, i int64, end int64) bool {
	if (i >= end) {
		return true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xalAllDigitsSlice(s, alWrap((i + 1)), end)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Test whether slice [start, end) syntactically represents an optional-sign decimal integer.
func xalIsIntSlice(s string, start int64, end int64) bool {
	if (start >= end) {
		return nil
	} else if (alAt(s, start) == 45) {
		return ((alWrap((start + 1)) < end) && alTruthy(xalAllDigitsSlice(s, alWrap((start + 1)), end)))
	} else {
		return xalAllDigitsSlice(s, start, end)
	}
}

// Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks.
func xalParseU60Digits(s string, i int64, end int64, acc int64) (any, any) {
	if (i >= end) {
		return acc, true
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return 0, nil
			} else {
				return xalParseU60Digits(s, alWrap((i + 1)), end, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return 0, nil
		}
	}
}

// Parse a non-negative 60-bit mask integer directly from a string slice.
func xalParseU60Slice(s string, start int64, end int64) (any, any) {
	if (start >= end) {
		return 0, nil
	} else {
		return xalParseU60Digits(s, start, end, 0)
	}
}

// Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals.
func xalObjHasLocalPfx(objId string) bool {
	n := alLen(objId)
	return ((n >= 3) &&
		(!(alEqual(objId, "_runtime"))) &&
		(alAt(objId, 0) == 111) &&
		(alAt(objId, alWrap((n - 1))) == 95))
}

// Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels).
func xalBodySuffixP(sym string) bool {
	n := alLen(sym)
	return ((n >= 5) && alTruthy(stringEqAt(sym, alWrap((n - 5)), "_body")))
}

// Every compiler-emitted public function has a corresponding closure.
// Older XAO1 compilers also emitted tail entries under xfn:*_body.
func xalBodyNameClosures(defs []XalStrIntPair, acc XalStrSet) XalStrSet {
	if (defs == nil) {
		return acc
	} else {
		sym := alHead(alHead(defs))
		return xalBodyNameClosures(
			alTail(defs),
			func() any { if (alTruthy(stringEqAt(sym, 0, "xclo:")) && alTruthy(xalBodySuffixP(sym))) { return alPut(acc, sym, true) }; return acc }(),
		)
	}
}

// Test whether a symbol belongs exclusively to this object unit via its obj-id prefix.
func xalIsPrivateSym(sym string, objId string, hasPfx bool) bool {
	return (alTruthy(hasPfx) && alTruthy(stringEqAt(sym, 0, objId)))
}

// Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries).
func xalIsPrivateTextSym(sym string, bodyClosures XalStrSet) bool {
	return (alTruthy(stringEqAt(sym, 0, "xbody:")) ||
		(alTruthy(stringEqAt(sym, 0, "xfn:")) &&
			alTruthy(xalBodySuffixP(sym)) &&
			(!(alHas(bodyClosures, alCat("xclo:", xalSliceOpt(sym, 4, alLen(sym))))))))
}

// Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off
func xalSplitDefsLoop(defs []XalStrIntPair, objId string, hasPfx bool, sec int64, secLen int64, locMap XalIntMap, bodyClosures any, gacc XalStrList) []any {
	if (defs == nil) {
		return []any{
			func() any { if (gacc == nil) { return "" }; return bytesConcat(reverse(gacc)) }(),
			locMap,
		}
	} else {
		d := alHead(defs)
		sym := alHead(d)
		off := alTail(d)
		if ((off < 0) ||
			(off > secLen) ||
			(off >= 536870912) ||
			(((sec == 1) || (sec == 2)) && (secLen == 0))) {
			panic(alCat("Object ", objId, ": def ", sym, " offset ", alStr(off), " out of range"))
		} else if (alTruthy(xalIsPrivateSym(sym, objId, hasPfx)) ||
			((sec == 0) && alTruthy(xalIsPrivateTextSym(sym, bodyClosures)))) {
			code := (2147483648 | (alWrap(alShl(sec, 29)) | off))
			return xalSplitDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				sec,
				secLen,
				alPut(locMap, sym, code),
				bodyClosures,
				gacc,
			)
		} else {
			return xalSplitDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				sec,
				secLen,
				locMap,
				bodyClosures,
				alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(off), gacc))),
			)
		}
	}
}

// Partition section definitions into packed global defs binary and a local target-code map.
func xalSplitDefs(defs []XalStrIntPair, objId string, hasPfx bool, sec int64, secLen int64, locMap XalIntMap, bodyClosures any) (any, any) {
	r := xalSplitDefsLoop(defs, objId, hasPfx, sec, secLen, locMap, bodyClosures, nil)
	return alAt(r, 0), alAt(r, 1)
}

// Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map)
func xalSplitCdataDefsLoop(defs []XalStrIntPair, objId string, hasPfx bool, clen int64, locMap XalIntMap, xcloMap XalIntMap, gacc XalStrList, xacc XalStrList) []any {
	if (defs == nil) {
		return []any{
			func() any { if (gacc == nil) { return "" }; return bytesConcat(reverse(gacc)) }(),
			func() any { if (xacc == nil) { return "" }; return bytesConcat(reverse(xacc)) }(),
			locMap,
			xcloMap,
		}
	} else {
		d := alHead(defs)
		sym := alHead(d)
		off := alTail(d)
		if ((off < 0) || (off > clen) || (off >= 536870912) || (clen == 0)) {
			panic(alCat("Object ", objId, ": CDATA_DEF ", sym, " offset ", alStr(off), " out of range"))
		} else if alTruthy(xalIsPrivateSym(sym, objId, hasPfx)) {
			code := (2147483648 | (1610612736 | off))
			return xalSplitCdataDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				clen,
				alPut(locMap, sym, code),
				xcloMap,
				gacc,
				xacc,
			)
		} else if ((alLen(sym) >= 5) && alTruthy(stringEqAt(sym, 0, "xclo:"))) {
			return xalSplitCdataDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				clen,
				locMap,
				alPut(xcloMap, sym, off),
				gacc,
				alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(off), xacc))),
			)
		} else {
			return xalSplitCdataDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				clen,
				locMap,
				xcloMap,
				alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(off), gacc))),
				xacc,
			)
		}
	}
}

// Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps.
func xalSplitCdataDefs(defs []XalStrIntPair, meta []any, locMap XalIntMap) (any, any, any, any) {
	r := xalSplitCdataDefsLoop(
		defs,
		alAt(meta, 0),
		alAt(meta, 1),
		alAt(meta, 2),
		locMap,
		map[any]any{},
		nil,
		nil,
	)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Resolve relocations against local target codes or intern external symbol names into dense indices.
func xalInternRelsLoop(rels []XalIntStrPair, locMap XalIntMap, smap XalIntMap, srev XalStrList, cnt int64, out []XalIntPair) []any {
	if (rels == nil) {
		return []any{reverse(out), smap, srev, cnt}
	} else {
		r := alHead(rels)
		off := alHead(r)
		sym := alTail(r)
		lv := alGet(locMap, sym)
		if alTruthy(lv) {
			return xalInternRelsLoop(alTail(rels), locMap, smap, srev, cnt, alCons(alCons(off, lv), out))
		} else {
			sv := alGet(smap, sym)
			if alTruthy(sv) {
				return xalInternRelsLoop(alTail(rels), locMap, smap, srev, cnt, alCons(alCons(off, sv), out))
			} else {
				return xalInternRelsLoop(
					alTail(rels),
					locMap,
					alPut(smap, sym, cnt),
					alCons(sym, srev),
					alWrap((cnt + 1)),
					alCons(alCons(off, cnt), out),
				)
			}
		}
	}
}

// Intern a section's relocations into local target codes and external symbol table indices.
func xalInternRels(rels []XalIntStrPair, locMap XalIntMap, smap XalIntMap, srev XalStrList, cnt int64) (any, any, any, any) {
	r := xalInternRelsLoop(rels, locMap, smap, srev, cnt, nil)
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3)
}

// Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records.
func xalPackRelPairsLoop(rps []XalIntPair, acc XalStrList) string {
	if (rps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		p := alHead(rps)
		return xalPackRelPairsLoop(alTail(rps), alCons(bytesU32(alTail(p)), alCons(bytesU32(alHead(p)), acc)))
	}
}

// Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table.
func xalPackRelPairs(rps []XalIntPair) string {
	if (rps == nil) {
		return ""
	} else {
		return xalPackRelPairsLoop(xalSortByCarFx(rps), nil)
	}
}

// Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag.
func xalTagOff29[V any](rps []struct{ Head int64; Tail V }, acc []struct{ Head int64; Tail struct{ Head int64; Tail V } }) []struct{ Head int64; Tail struct{ Head int64; Tail V } } {
	if (rps == nil) {
		return reverse(acc)
	} else {
		p := alHead(rps)
		return xalTagOff29(alTail(rps), alCons(alCons((alHead(p) & 536870911), p), acc))
	}
}

// Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset.
func xalUntagRelPairs[V any](tagged []struct{ Head int64; Tail V }, acc []V) []V {
	if (tagged == nil) {
		return reverse(acc)
	} else {
		return xalUntagRelPairs(alTail(tagged), alCons(alTail(alHead(tagged)), acc))
	}
}

// Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table.
func xalPackRelPairsA64(rps []XalIntPair) string {
	if (rps == nil) {
		return ""
	} else {
		return xalPackRelPairsLoop(xalUntagRelPairs(xalSortByCarFx(xalTagOff29(rps, nil)), nil), nil)
	}
}

// Serialize interned external symbol names into u32-length-prefixed binary records.
func xalPackSymsLoop(syms XalStrList, acc XalStrList) string {
	if (syms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := alHead(syms)
		return xalPackSymsLoop(alTail(syms), alCons(s, alCons(bytesU32(alLen(s)), acc)))
	}
}

// Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token).
func xalParseCdataRef(sym string, clen int64, need int64) any {
	if ((alLen(sym) >= 7) && alTruthy(stringEqAt(sym, 0, "@cdata+"))) {
		off, ok := xalParseIntSlice(sym, 7, alLen(sym))
		if (alTruthy(ok) && (off >= 0) && (alWrap((off + need)) <= clen)) {
			return off
		} else {
			panic(alCat("Malformed @cdata offset: ", sym))
		}
	} else {
		return nil
	}
}

// Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets.
func xalPackExportsLoop(exps XalVecList, locMap XalIntMap, xcloMap XalIntMap, clen int64, acc XalStrList) string {
	if (exps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		e := alHead(exps)
		fn := alAt(e, 0)
		clo := alAt(e, 1)
		cstr := alAt(e, 2)
		ar := alAt(e, 3)
		a0 := alCons(fn, alCons(bytesU32(alLen(fn)), acc))
		xoff0 := xalParseCdataRef(clo, clen, 16)
		xoff := func() any { if (xoff0 == nil) { return alGet(xcloMap, clo) }; return xoff0 }()
		a1 := func() any {
			if (xoff == nil) {
				return alCons(clo, alCons(bytesU32(alLen(clo)), alCons(bytesU32(4294967295), a0)))
			} else if ((xoff >= 0) && (alWrap((xoff + 16)) <= clen)) {
				return alCons(bytesU32(xoff), a0)
			} else {
				panic(alCat("Malformed EXPORT local closure offset: ", clo))
			}
		}()
		coff0 := xalParseCdataRef(cstr, clen, 8)
		lv := func() any { if (coff0 == nil) { return alGet(locMap, cstr) }; return nil }()
		if (!(coff0 == nil)) {
			return xalPackExportsLoop(
				alTail(exps),
				locMap,
				xcloMap,
				clen,
				alCons(bytesU32(ar), alCons(bytesU32(coff0), a1)),
			)
		} else if (alTruthy(lv) && ((alShr(lv, 29) & 3) == 3)) {
			coff := (lv & 536870911)
			if ((coff >= 0) && (alWrap((coff + 8)) <= clen)) {
				return xalPackExportsLoop(
					alTail(exps),
					locMap,
					xcloMap,
					clen,
					alCons(bytesU32(ar), alCons(bytesU32(coff), a1)),
				)
			} else {
				panic(alCat("Malformed EXPORT local cstring offset: ", cstr))
			}
		} else {
			return xalPackExportsLoop(
				alTail(exps),
				locMap,
				xcloMap,
				clen,
				alCons(bytesU32(ar), alCons(cstr, alCons(bytesU32(alLen(cstr)), alCons(bytesU32(4294967295), a1)))),
			)
		}
	}
}

// Check whether a .text definition list defines '_start', identifying the runtime object.
func xalHasStartDef(defs []XalStrIntPair) bool {
	if (defs == nil) {
		return nil
	} else if alEqual(caar(defs), "_start") {
		return true
	} else {
		return xalHasStartDef(alTail(defs))
	}
}

// Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries.
func xalPackU64MapLoop(keys XalStrList, mp XalIntMap, acc XalStrList) string {
	if (keys == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		k := alHead(keys)
		return xalPackU64MapLoop(
			alTail(keys),
			mp,
			alCons(bytesU64(alMapGetOr(mp, k, 0)), alCons(k, alCons(bytesU32(alLen(k)), acc))),
		)
	}
}

// Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form.
func xalPackU64Map(mp XalIntMap) string {
	keys := mapKeys(mp)
	if (keys == nil) {
		return ""
	} else {
		return xalPackU64MapLoop(xalSortStrList(keys), mp, nil)
	}
}

// Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map.
func xalUnpackU64MapLoop(bin string, pos int64, n int64, mp XalIntMap) XalIntMap {
	if (pos >= n) {
		return mp
	} else {
		nm, p1 := xalReadStrAt(bin, pos)
		val := xalReadU64At(bin, p1)
		return xalUnpackU64MapLoop(bin, alWrap((p1 + 8)), n, alPut(mp, nm, val))
	}
}

// Unpack a binary uniqueness or capability bitmask table from an XAO7 object.
func xalUnpackU64Map(bin string) XalIntMap {
	if (alLen(bin) == 0) {
		return map[any]any{}
	} else {
		return xalUnpackU64MapLoop(bin, 0, alLen(bin), map[any]any{})
	}
}

// Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing.
func xalBuildCdataOffMap(defs []XalStrIntPair, mp XalIntMap) XalIntMap {
	if (defs == nil) {
		return mp
	} else {
		d := alHead(defs)
		return xalBuildCdataOffMap(alTail(defs), alPut(mp, alHead(d), alTail(d)))
	}
}

// Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name.
func xalPackBtblField(sym string, cmap XalIntMap, clen int64, need int64, acc XalStrList) XalStrList {
	if ((alLen(sym) >= 7) && alTruthy(stringEqAt(sym, 0, "@cdata+"))) {
		off, ok := xalParseIntSlice(sym, 7, alLen(sym))
		if (alTruthy(ok) && (off >= 0) && (alWrap((off + need)) <= clen)) {
			return alCons(bytesU32(off), acc)
		} else {
			panic(alCat("Malformed BTBL @cdata offset: ", sym))
		}
	} else {
		off := alGet(cmap, sym)
		if (!(off == nil)) {
			if ((off >= 0) && (alWrap((off + need)) <= clen)) {
				return alCons(bytesU32(off), acc)
			} else {
				panic(alCat("Malformed BTBL local .cdata offset: ", sym))
			}
		} else {
			return alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(4294967295), acc)))
		}
	}
}

// Pack BTBL (clo . cstr) pairs into compact XAO7 binary records.
func xalPackBtblLoop(btbl []XalStrPair, cmap XalIntMap, clen int64, acc XalStrList) string {
	if (btbl == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		e := alHead(btbl)
		__th_1 := acc
		__th_2 := xalPackBtblField(alHead(e), cmap, clen, 16, __th_1)
		__th_3 := xalPackBtblField(alTail(e), cmap, clen, 1, __th_2)
		return xalPackBtblLoop(alTail(btbl), cmap, clen, __th_3)
	}
}

// Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL.
func xalBuildObjFull(objId string, initSym any, isRt bool, textB string, textDefs []XalStrIntPair, textRel32 []XalIntStrPair, gdataB string, gdataDefs []XalStrIntPair, mdataB string, mdataDefs []XalStrIntPair, cdataB string, cdataDefs []XalStrIntPair, cdataRel64 []XalIntStrPair, exports XalVecList, isA64 bool, btbl []XalStrPair, userTextEnd any) []any {
	rt := alOr(
		isRt,
		func() any {
			return alOr(
				alEqual(objId, "_runtime"),
				func() any {
					return alOr(
						alEqual(objId, "rt"),
						func() any {
							return alOr(alEqual(objId, "runtime"), func() any { return xalHasStartDef(textDefs) })
						},
					)
				},
			)
		},
	)
	hasPfx := alAnd((!alTruthy(rt)), func() any { return xalObjHasLocalPfx(objId) })
	clen := alLen(cdataB)
	cmap := func() any { if (btbl == nil) { return map[any]any{} }; return xalBuildCdataOffMap(cdataDefs, map[any]any{}) }()
	return xalBinds(
		(tdBin(lm1)(
			xalSplitDefs(
				textDefs,
				objId,
				hasPfx,
				0,
				alLen(textB),
				map[any]any{},
				xalBodyNameClosures(cdataDefs, map[any]any{}),
			),
		))(
			gdBin(lm2)(xalSplitDefs(gdataDefs, objId, hasPfx, 1, alLen(gdataB), lm1, nil)),
			mdBin(lm3)(xalSplitDefs(mdataDefs, objId, hasPfx, 2, alLen(mdataB), lm2, nil)),
			(cdBin(xcBin, lm4, xcloMap))(xalSplitCdataDefs(cdataDefs, []any{objId, hasPfx, clen}, lm3)),
			(trIdx(smap1, srev1, cnt1))(xalInternRels(textRel32, lm4, map[any]any{}, nil, 0)),
			(crIdx(_smap2, srev2, _cnt2))(xalInternRels(cdataRel64, lm4, smap1, srev1, cnt1)),
		),
		[]any{
			objId,
			initSym,
			rt,
			textB,
			gdataB,
			mdataB,
			cdataB,
			tdBin,
			gdBin,
			mdBin,
			cdBin,
			func() any { if alTruthy(isA64) { return xalPackRelPairsA64(trIdx) }; return xalPackRelPairs(trIdx) }(),
			xalPackRelPairs(crIdx),
			func() any { if (srev2 == nil) { return "" }; return xalPackSymsLoop(reverse(srev2), nil) }(),
			func() any { if (exports == nil) { return "" }; return xalPackExportsLoop(exports, lm4, xcloMap, clen, nil) }(),
			xcBin,
			"",
			"",
			"",
			"",
			nil,
			nil,
			func() any { if alTruthy(isA64) { return true }; return nil }(),
			func() any { if (btbl == nil) { return "" }; return xalPackBtblLoop(btbl, cmap, clen, nil) }(),
			userTextEnd,
			"",
			"",
		},
	)
}

// Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata.
func xalBuildObjArch(objId string, initSym any, isRt bool, textB string, textDefs []XalStrIntPair, textRel32 []XalIntStrPair, gdataB string, gdataDefs []XalStrIntPair, mdataB string, mdataDefs []XalStrIntPair, cdataB string, cdataDefs []XalStrIntPair, cdataRel64 []XalIntStrPair, exports XalVecList, isA64 bool) []any {
	return xalBuildObjFull(
		objId,
		initSym,
		isRt,
		textB,
		textDefs,
		textRel32,
		gdataB,
		gdataDefs,
		mdataB,
		mdataDefs,
		cdataB,
		cdataDefs,
		cdataRel64,
		exports,
		isA64,
		nil,
		nil,
	)
}

// Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections.
func xalBuildObj(objId string, initSym any, isRt bool, textB string, textDefs []XalStrIntPair, textRel32 []XalIntStrPair, gdataB string, gdataDefs []XalStrIntPair, mdataB string, mdataDefs []XalStrIntPair, cdataB string, cdataDefs []XalStrIntPair, cdataRel64 []XalIntStrPair, exports XalVecList) []any {
	return xalBuildObjFull(
		objId,
		initSym,
		isRt,
		textB,
		textDefs,
		textRel32,
		gdataB,
		gdataDefs,
		mdataB,
		mdataDefs,
		cdataB,
		cdataDefs,
		cdataRel64,
		exports,
		nil,
		nil,
		nil,
	)
}

// XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order).
// local
func xalXao7SecNames() XalStrList {
	return []any{
		"obj_id",
		"init_sym",
		"text",
		"gdata",
		"mdata",
		"cdata",
		"text_defs",
		"gdata_defs",
		"mdata_defs",
		"cdata_defs",
		"text_rel32",
		"cdata_rel64",
		"rel_syms",
		"exports",
		"xclo_defs",
		"uexp",
		"uchk",
		"cexp",
		"cchk",
		"btbl",
	}
}

// Collect slots [i, end) of v in order in front of tail.
// local
func xalVecSlots(v []any, i int64, end int64, tail any) []any {
	if (i >= end) {
		return tail
	} else {
		return xalVecSlots(v, i, alWrap((end - 1)), alCons(alAt(v, alWrap((end - 1))), tail))
	}
}

// Prepend the u32 length word of every section (in reverse order) to acc.
// local
func xalU32LensRev(xs XalStrList, acc XalStrList) XalStrList {
	if (xs == nil) {
		return acc
	} else {
		return xalU32LensRev(alTail(xs), alCons(bytesU32(alLen(alHead(xs))), acc))
	}
}

// XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end)
func xalEncodeXao2(obj []any) string {
	initSym := alAt(obj, 1)
	isA64 := alVecGetOr(obj, 22, nil)
	flags := (func() any { if alTruthy(alAt(obj, 2)) { return 1 }; return 0 }() | (func() any { if alTruthy(initSym) { return 2 }; return 0 }() | (func() any { if alTruthy(alAt(obj, 20)) { return 4 }; return 0 }() | (func() any { if alTruthy(alAt(obj, 21)) { return 8 }; return 0 }() | func() any { if alTruthy(isA64) { return 16 }; return 0 }()))))
	secs := alCons(alAt(obj, 0), alCons(alOr(initSym, func() any { return "" }), xalVecSlots(obj, 3, 20, []any{xalObjBtbl(obj)})))
	ute := func() any { if (alLen(obj) > 24) { return alAt(obj, 24) }; return nil }()
	uteU32 := func() any { if (ute == nil) { return 4294967295 }; return ute }()
	be := xalT18cObjBexp(obj)
	bc := xalT18cObjBchk(obj)
	is8 := ((alLen(be) > 0) || (alLen(bc) > 0))
	secs8 := func() any { if alTruthy(is8) { return xalRevAppend(reverse(secs), []any{be, bc}) }; return secs }()
	return bytesConcat(alCons(func() any { if alTruthy(is8) { return "XAO8" }; return "XAO7" }(), alCons(bytesU32(flags), xalRevAppend(xalU32LensRev(secs8, nil), alCons(bytesU32(uteU32), secs8)))))
}

// Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data.
func xalBtblFieldEnd(bin string, pos int64, n int64, clen int64, need int64) int64 {
	p1 := alWrap((pos + 4))
	if (p1 > n) {
		return -1
	} else {
		off := bytesU32At(bin, pos)
		if (off == 4294967295) {
			p2 := alWrap((p1 + 4))
			if (p2 > n) {
				return -1
			} else {
				slen := bytesU32At(bin, p1)
				if ((slen > 268435456) || (slen > alWrap((n - p2)))) {
					return -1
				} else {
					return alWrap((p2 + slen))
				}
			}
		} else if (alWrap((off + need)) <= clen) {
			return p1
		} else {
			return -1
		}
	}
}

// Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload.
func xalValidateBtblBin(bin string, pos int64, n int64, clen int64) bool {
	if (pos == n) {
		return true
	} else if (alWrap((pos + 8)) > n) {
		return nil
	} else {
		clo := bytesU32At(bin, pos)
		name := bytesU32At(bin, alWrap((pos + 4)))
		if ((!(clo == 4294967295)) && (!(name == 4294967295))) {
			return ((alWrap((clo + 16)) <= clen) &&
				(name < clen) &&
				alTruthy(xalValidateBtblBin(bin, alWrap((pos + 8)), n, clen)))
		} else {
			p1 := xalBtblFieldEnd(bin, pos, n, clen, 16)
			if (p1 < 0) {
				return nil
			} else {
				p2 := xalBtblFieldEnd(bin, p1, n, clen, 1)
				return ((p2 >= 0) && alTruthy(xalValidateBtblBin(bin, p2, n, clen)))
			}
		}
	}
}

// Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
// effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
// guards run first so a forged 64-bit word can never reach `fxand`.
func xalCchkMaskValidP(v any) bool {
	return ((v >= 0) && (v <= 131071) && ((v & 66559) == v) && (((v & 65536) == 0) || ((v & 1023) > 0)))
}

// Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
// high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
func xalValidateCchkBin(bin string, pos int64, end int64) bool {
	if (pos >= end) {
		return (pos == end)
	} else if (alWrap((pos + 4)) > end) {
		return nil
	} else {
		slen := bytesU32At(bin, pos)
		if ((slen > 268435456) || (slen > alWrap((end - alWrap((pos + 4)))))) {
			return nil
		} else {
			vpos := alWrap((alWrap((pos + 4)) + slen))
			npos := alWrap((vpos + 8))
			if (npos > end) {
				return nil
			} else {
				return ((bytesU32At(bin, alWrap((vpos + 4))) == 0) &&
					alTruthy(xalCchkMaskValidP(bytesU32At(bin, vpos))) &&
					alTruthy(xalValidateCchkBin(bin, npos, end)))
			}
		}
	}
}

// Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
// p0..p20 (p20 is the end of the last section) as a vector.
// local
func xalXao7Bounds(raw string, names XalStrList, hpos int64, pos int64, acc XalIntList) []any {
	if (names == nil) {
		return alApply(vec, reverse(alCons(pos, acc)))
	} else {
		return xalXao7Bounds(
			raw,
			alTail(names),
			alWrap((hpos + 4)),
			alWrap((pos + xalCheckSecLen(bytesU32At(raw, hpos), alHead(names)))),
			alCons(pos, acc),
		)
	}
}

// Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail.
// local
func xalXao7Slices(raw string, pv []any, i int64, end int64, tail any) []any {
	if (i >= end) {
		return tail
	} else {
		return xalXao7Slices(
			raw,
			pv,
			i,
			alWrap((end - 1)),
			alCons(xalSliceOpt(raw, alAt(pv, alWrap((end - 1))), alAt(pv, end)), tail),
		)
	}
}

// Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips).
// local
func xalValidateDefsBin(bin string, pos int64, end int64, maxOff int64) bool {
	if (pos >= end) {
		return (pos == end)
	} else if (alWrap((pos + 8)) > end) {
		return nil
	} else {
		off := bytesU32At(bin, pos)
		slen := bytesU32At(bin, alWrap((pos + 4)))
		if (((maxOff >= 0) && (off > maxOff)) ||
			(slen > 268435456) ||
			(slen > alWrap((end - alWrap((pos + 8)))))) {
			return nil
		} else {
			return xalValidateDefsBin(bin, alWrap((alWrap((pos + 8)) + slen)), end, maxOff)
		}
	}
}

// Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed.
// local
func xalCountSymsBin(bin string, pos int64, end int64, cnt int64) int64 {
	if (pos >= end) {
		if (pos == end) {
			return cnt
		} else {
			return -1
		}
	} else if (alWrap((pos + 4)) > end) {
		return -1
	} else {
		slen := bytesU32At(bin, pos)
		if ((slen > 268435456) || (slen > alWrap((end - alWrap((pos + 4)))))) {
			return -1
		} else {
			return xalCountSymsBin(bin, alWrap((alWrap((pos + 4)) + slen)), end, alWrap((cnt + 1)))
		}
	}
}

// Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds.
// local
func xalValidateExportsBin(bin string, pos int64, end int64, clen int64) bool {
	if (pos >= end) {
		return (pos == end)
	} else if (alWrap((pos + 4)) > end) {
		return nil
	} else {
		fnlen := bytesU32At(bin, pos)
		if ((fnlen > 268435456) || (fnlen > alWrap((end - alWrap((pos + 4)))))) {
			return nil
		} else {
			p1 := alWrap((alWrap((pos + 4)) + fnlen))
			p2 := xalBtblFieldEnd(bin, p1, end, clen, 16)
			if (p2 < 0) {
				return nil
			} else {
				p3 := xalBtblFieldEnd(bin, p2, end, clen, 8)
				return ((p3 >= 0) &&
					(alWrap((p3 + 4)) <= end) &&
					alTruthy(xalValidateExportsBin(bin, alWrap((p3 + 4)), end, clen)))
			}
		}
	}
}

// Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index.
// local
func xalValidateRelsBin(bin string, pos int64, end int64, secLens []int64, nsyms int64, isText bool, isA64 bool) bool {
	if (pos >= end) {
		return (pos == end)
	} else if (alWrap((pos + 8)) > end) {
		return nil
	} else {
		rawOff := bytesU32At(bin, pos)
		tc := bytesU32At(bin, alWrap((pos + 4)))
		siteOk := func() any {
			if (alTruthy(isText) && alTruthy(isA64)) {
				kind := alShr(rawOff, 29)
				off := (rawOff & 536870911)
				sz := func() any { if (kind >= 2) { return 8 }; return 4 }()
				return ((kind <= 3) && ((kind == 3) || ((off & 3) == 0)) && (alWrap((off + sz)) <= alAt(secLens, 0)))
			} else if alTruthy(isText) {
				return (alWrap((rawOff + 4)) <= alAt(secLens, 0))
			} else {
				return (alWrap((rawOff + 8)) <= alAt(secLens, 3))
			}
		}()
		tgtOk := func() any { if (tc >= 2147483648) { return ((tc & 536870911) <= alAt(secLens, (alShr(tc, 29) & 3))) }; return (tc < nsyms) }()
		return (alTruthy(siteOk) &&
			alTruthy(tgtOk) &&
			alTruthy(xalValidateRelsBin(bin, alWrap((pos + 8)), end, secLens, nsyms, isText, isA64)))
	}
}

// Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`).
// local
func xalValidateU64TblBin(bin string, pos int64, end int64) bool {
	if (pos >= end) {
		return (pos == end)
	} else if (alWrap((pos + 4)) > end) {
		return nil
	} else {
		slen := bytesU32At(bin, pos)
		if ((slen > 268435456) || (alWrap((slen + 8)) > alWrap((end - alWrap((pos + 4)))))) {
			return nil
		} else {
			return xalValidateU64TblBin(bin, alWrap((alWrap((pos + 12)) + slen)), end)
		}
	}
}

// Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
// XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
// 26); an `XAO7` object decodes with both empty.
func xalDecodeXao2(raw string) any {
	n := alLen(raw)
	is8 := xalT18cXao8P(raw)
	hdr := func() any { if alTruthy(is8) { return 100 }; return 92 }()
	last := func() any { if alTruthy(is8) { return 22 }; return 20 }()
	if ((n < hdr) || (!(alTruthy(is8) || alTruthy(stringEqAt(raw, 0, "XAO7"))))) {
		panic("Invalid XAO7 magic or truncated header")
	} else {
		flags := bytesU32At(raw, 4)
		isA64 := (!((flags & 16) == 0))
		pv := xalXao7Bounds(
			raw,
			func() any { if alTruthy(is8) { return xalT18cXao8SecNames() }; return xalXao7SecNames() }(),
			8,
			hdr,
			nil,
		)
		lId := alWrap((alAt(pv, 1) - alAt(pv, 0)))
		lTb := alWrap((alAt(pv, 3) - alAt(pv, 2)))
		lGb := alWrap((alAt(pv, 4) - alAt(pv, 3)))
		lMb := alWrap((alAt(pv, 5) - alAt(pv, 4)))
		lCb := alWrap((alAt(pv, 6) - alAt(pv, 5)))
		lTr := alWrap((alAt(pv, 11) - alAt(pv, 10)))
		lCr := alWrap((alAt(pv, 12) - alAt(pv, 11)))
		uteRaw := bytesU32At(raw, alWrap((hdr - 4)))
		ute := func() any { if (uteRaw == 4294967295) { return nil }; return uteRaw }()
		nsyms := func() any { if (alAt(pv, last) == n) { return xalCountSymsBin(raw, alAt(pv, 12), alAt(pv, 13), 0) }; return -1 }()
		secLens := []any{lTb, lGb, lMb, lCb}
		if (!((flags & -32) == 0)) {
			panic("Malformed XAO7 flags")
		} else if (lId == 0) {
			panic("Malformed XAO7 empty obj_id")
		} else if (alTruthy(isA64) && (!((lTb & 3) == 0))) {
			panic("Malformed XAO7 AArch64 .text length (not a multiple of 4)")
		} else if ((!((lTr & 7) == 0)) || (!((lCr & 7) == 0))) {
			panic("Malformed XAO7 relocation table length")
		} else if (!(alAt(pv, last) == n)) {
			panic("Corrupted XAO7 payload length mismatch")
		} else if ((!(ute == nil)) && ((ute < 0) || (ute > lTb) || (alTruthy(isA64) && (!((ute & 3) == 0))))) {
			panic("Malformed XAO7 user_text_end")
		} else if (!((nsyms >= 0) &&
			alTruthy(xalValidateDefsBin(raw, alAt(pv, 6), alAt(pv, 7), lTb)) &&
			alTruthy(xalValidateDefsBin(raw, alAt(pv, 7), alAt(pv, 8), lGb)) &&
			alTruthy(xalValidateDefsBin(raw, alAt(pv, 8), alAt(pv, 9), lMb)) &&
			alTruthy(xalValidateDefsBin(raw, alAt(pv, 9), alAt(pv, 10), lCb)) &&
			alTruthy(xalValidateRelsBin(raw, alAt(pv, 10), alAt(pv, 11), secLens, nsyms, true, isA64)) &&
			alTruthy(xalValidateRelsBin(raw, alAt(pv, 11), alAt(pv, 12), secLens, nsyms, nil, isA64)) &&
			alTruthy(xalValidateExportsBin(raw, alAt(pv, 13), alAt(pv, 14), lCb)) &&
			alTruthy(func() any {
				if (alAt(pv, 14) == alAt(pv, 15)) {
					return true
				} else {
					return alAnd(
						(lCb >= 16),
						func() any {
							return xalValidateDefsBin(raw, alAt(pv, 14), alAt(pv, 15), alWrap((lCb - 16)))
						},
					)
				}
			}()) &&
			alTruthy(xalValidateU64TblBin(raw, alAt(pv, 15), alAt(pv, 16))) &&
			alTruthy(xalValidateU64TblBin(raw, alAt(pv, 16), alAt(pv, 17))) &&
			alTruthy(xalValidateU64TblBin(raw, alAt(pv, 17), alAt(pv, 18))))) {
			panic("Malformed XAO7 packed symbol or metadata table")
		} else if (!(alTruthy(xalValidateCchkBin(raw, alAt(pv, 18), alAt(pv, 19))))) {
			panic("Malformed XAO7 cchk section")
		} else if (!(alTruthy(xalValidateBtblBin(raw, alAt(pv, 19), alAt(pv, 20), lCb)))) {
			panic("Malformed XAO7 btbl section")
		} else if (alTruthy(is8) && (!(alTruthy(xalT18cBorSecsOk(raw, pv))))) {
			panic("Malformed XAO8 borrow-mask section")
		} else {
			return alValues(alApply(vec, alCons(xalSliceOpt(raw, alAt(pv, 0), alAt(pv, 1)), alCons(func() any { if ((flags & 2) == 0) { return nil }; return xalSliceOpt(raw, alAt(pv, 1), alAt(pv, 2)) }(), alCons((!((flags & 1) == 0)), xalXao7Slices(
				raw,
				pv,
				2,
				19,
				[]any{
					(!((flags & 4) == 0)),
					(!((flags & 8) == 0)),
					isA64,
					xalSliceOpt(raw, alAt(pv, 19), alAt(pv, 20)),
					ute,
					func() any { if alTruthy(is8) { return xalSliceOpt(raw, alAt(pv, 20), alAt(pv, 21)) }; return "" }(),
					func() any { if alTruthy(is8) { return xalSliceOpt(raw, alAt(pv, 21), alAt(pv, 22)) }; return "" }(),
				},
			))))), nil)
		}
	}
}

// Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising.
// !caps: !try
func xalDecodeXao2Safe(raw string) (any, any) {
	r := xaTry(
		func() any {
			o, e := xalDecodeXao2(raw)
			return alCons(o, e)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alHead(alAt(r, 1)), alTail(alAt(r, 1))
	} else {
		return nil, alStr(alAt(r, 1))
	}
}

// Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload.
// !caps: (!fs-ro !try)
func xalLoadXao2File(key string, path string) (any, any) {
	raw := xalReadAuthentic(key, path)
	if (raw == nil) {
		return nil, alCat("Missing or unauthenticated XAO2 cache file: ", path)
	} else {
		return xalDecodeXao2Safe(raw)
	}
}

// XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
// Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
func xalUnpackSymsV256Loop(bin string, pos int64, n int64, acc XalStrList) XalStrV256 {
	if (pos >= n) {
		return xalListToV256(reverse(acc))
	} else {
		s, npos := xalReadStrAt(bin, pos)
		return xalUnpackSymsV256Loop(bin, npos, n, alCons(s, acc))
	}
}

// Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary.
func xalUnpackSymsV256(bin string) XalStrV256 {
	return xalUnpackSymsV256Loop(bin, 0, alLen(bin), nil)
}

// XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
// Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
func xalEscRep(c int64) any {
	if (c == 92) {
		return "\\\\"
	} else if (c == 32) {
		return "\\s"
	} else if (c == 9) {
		return "\\t"
	} else if (c == 10) {
		return "\\n"
	} else if (c == 13) {
		return "\\r"
	} else {
		return nil
	}
}

// Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization.
func xalEscLoop(s string, i int64, n int64, start int64, acc XalStrList) string {
	if (i >= n) {
		return bytesConcat(reverse(alCons(alSub(s, start, n), acc)))
	} else {
		r := xalEscRep(alAt(s, i))
		if (r == nil) {
			return xalEscLoop(s, alWrap((i + 1)), n, start, acc)
		} else {
			return xalEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(r, alCons(alSub(s, start, i), acc)))
		}
	}
}

// Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e).
func xalEsc(s string) string {
	if (alLen(s) == 0) {
		return "\\e"
	} else {
		return xalEscLoop(s, 0, alLen(s), 0, nil)
	}
}

// Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape.
func xalUnescLoop(s string, i int64, b int64, start int64, acc XalStrList) any {
	if (i >= b) {
		return bytesConcat(reverse(alCons(alSub(s, start, b), acc)))
	} else if (!(alAt(s, i) == 92)) {
		return xalUnescLoop(s, alWrap((i + 1)), b, start, acc)
	} else if (alWrap((i + 1)) >= b) {
		return nil
	} else {
		c := alAt(s, alWrap((i + 1)))
		rep := func() any {
			if (c == 92) {
				return "\\"
			} else if (c == 115) {
				return " "
			} else if (c == 116) {
				return "\t"
			} else if (c == 110) {
				return "\n"
			} else if (c == 114) {
				return "\r"
			} else {
				return nil
			}
		}()
		if (rep == nil) {
			return nil
		} else {
			return xalUnescLoop(
				s,
				alWrap((i + 2)),
				b,
				alWrap((i + 2)),
				alCons(rep, alCons(alSub(s, start, i), acc)),
			)
		}
	}
}

// Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes.
func xalUnescSlice(s string, a int64, b int64) any {
	if ((alWrap((b - a)) == 2) && (alAt(s, a) == 92) && (alAt(s, alWrap((a + 1))) == 101)) {
		return ""
	} else {
		return xalUnescLoop(s, a, b, a, nil)
	}
}

// Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines.
func xalSerDefsLoop(tag string, bin string, pos int64, n int64, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		off := xalReadU32At(bin, pos)
		slen := xalReadU32At(bin, alWrap((pos + 4)))
		s0 := alWrap((pos + 8))
		sym := xalReadSliceAt(bin, s0, slen, "def sym")
		s1 := alWrap((s0 + slen))
		ln := bytesConcat([]any{tag, " ", xalEsc(sym), " ", alStr(off), "\n"})
		return xalSerDefsLoop(tag, bin, s1, n, alCons(ln, acc))
	}
}

// Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines.
func xalSerRelsLoop(tag string, bin string, pos int64, n int64, sv256 XalStrV256, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		off := xalReadU32At(bin, pos)
		idx := xalReadU32At(bin, alWrap((pos + 4)))
		sym := xalV256Ref(sv256, idx)
		ln := bytesConcat([]any{tag, " ", alStr(off), " ", xalEsc(sym), "\n"})
		return xalSerRelsLoop(tag, bin, alWrap((pos + 8)), n, sv256, alCons(ln, acc))
	}
}

// Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'.
func xalReadExpFieldStr(bin string, pos int64) (any, any) {
	off := xalReadU32At(bin, pos)
	if (off == 4294967295) {
		return xalReadStrAt(bin, alWrap((pos + 4)))
	} else {
		return alCat("@cdata+", alStr(off)), alWrap((pos + 4))
	}
}

// Serialize packed binary EXPORT records into XAO1 ASCII lines.
func xalSerExportsLoop(bin string, pos int64, n int64, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		return xalBinds(
			(fn(p1)(xalReadStrAt(bin, pos)))(
				clo(p2)(xalReadExpFieldStr(bin, p1)),
				cstr(p3)(xalReadExpFieldStr(bin, p2)),
			),
			func() any {
				ar := xalU32ToI32(xalReadU32At(bin, p3))
				ln := bytesConcat([]any{"EXPORT ", xalEsc(fn), " ", xalEsc(clo), " ", xalEsc(cstr), " ", alStr(ar), "\n"})
				return xalSerExportsLoop(bin, alWrap((p3 + 4)), n, alCons(ln, acc))
			}(),
		)
	}
}

// Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines.
func xalSerBtblLoop(bin string, pos int64, n int64, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		clo, p1 := xalReadExpFieldStr(bin, pos)
		cstr, p2 := xalReadExpFieldStr(bin, p1)
		ln := bytesConcat([]any{"BTBL ", xalEsc(clo), " ", xalEsc(cstr), "\n"})
		return xalSerBtblLoop(bin, p2, n, alCons(ln, acc))
	}
}

// Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines.
func xalSerUniqLinesLoop(tag string, bin string, pos int64, n int64, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		nm, p1 := xalReadStrAt(bin, pos)
		um := xalReadU64At(bin, p1)
		ln := bytesConcat([]any{tag, " ", xalEsc(nm), " ", alStr(um), "\n"})
		return xalSerUniqLinesLoop(tag, bin, alWrap((p1 + 8)), n, alCons(ln, acc))
	}
}

// Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name.
func xalA64RelTag(kind int64) string {
	__xar_case_k := kind
	switch __xar_case_k {
	case 0:
		return "TEXT_REL_A64_CALL26"
	case 1:
		return "TEXT_REL_A64_JUMP26"
	case 2:
		return "TEXT_REL_A64_ADR21"
	case 3:
		return "TEXT_REL_A64_ABS64"
	default:
		panic("Invalid AArch64 relocation kind")
	}
}

// Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines.
func xalSerA64RelsLoop(bin string, pos int64, n int64, sv256 XalStrV256, acc XalStrList) XalStrList {
	if (pos >= n) {
		return acc
	} else {
		rawOff := xalReadU32At(bin, pos)
		kind := (alShr(rawOff, 29) & 7)
		off := (rawOff & 536870911)
		idx := xalReadU32At(bin, alWrap((pos + 4)))
		sym := xalV256Ref(sv256, idx)
		tag := xalA64RelTag(kind)
		ln := bytesConcat([]any{tag, " ", alStr(off), " ", xalEsc(sym), "\n"})
		return xalSerA64RelsLoop(bin, alWrap((pos + 8)), n, sv256, alCons(ln, acc))
	}
}

// Serialize an in-memory XaoObject back into canonical XAO1 ASCII format.
func xalSerializeXao1(obj []any) string {
	objId := alAt(obj, 0)
	initSym := alAt(obj, 1)
	tb := alAt(obj, 3)
	gb := alAt(obj, 4)
	mb := alAt(obj, 5)
	cb := alAt(obj, 6)
	td := alAt(obj, 7)
	gd := alAt(obj, 8)
	md := alAt(obj, 9)
	cd := alAt(obj, 10)
	tr := alAt(obj, 11)
	cr := alAt(obj, 12)
	sv := xalUnpackSymsV256(alAt(obj, 13))
	ex := alAt(obj, 14)
	xc := alAt(obj, 15)
	ue := alAt(obj, 16)
	uc := alAt(obj, 17)
	ce := alAt(obj, 18)
	cc := alAt(obj, 19)
	ee := alAt(obj, 20)
	pi := alAt(obj, 21)
	isA64 := alVecGetOr(obj, 22, nil)
	bt := xalObjBtbl(obj)
	ute := func() any { if (alLen(obj) > 24) { return alAt(obj, 24) }; return nil }()
	a0 := []any{alCat("XAO1 ", objId, "\n")}
	a0a := func() any { if alTruthy(isA64) { return alCons("ARCH aarch64\n", a0) }; return a0 }()
	a1 := alCons(alCat("INIT ", alOr(initSym, func() any { return "NONE" }), "\n"), a0a)
	a2 := alCons(alCat("TEXT_LEN ", alStr(alLen(tb)), "\n"), a1)
	a3 := alCons(alCat("TEXT_HEX ", xalHexEncode(tb), "\n"), a2)
	a4 := xalSerDefsLoop("TEXT_DEF", td, 0, alLen(td), a3)
	a5 := func() any { if alTruthy(isA64) { return xalSerA64RelsLoop(tr, 0, alLen(tr), sv, a4) }; return xalSerRelsLoop("TEXT_REL32", tr, 0, alLen(tr), sv, a4) }()
	a6 := alCons(alCat("GDATA_LEN ", alStr(alLen(gb)), "\n"), a5)
	a7 := alCons(alCat("GDATA_HEX ", xalHexEncode(gb), "\n"), a6)
	a8 := xalSerDefsLoop("GDATA_DEF", gd, 0, alLen(gd), a7)
	a9 := func() any {
		if ((alLen(mb) > 0) || (alLen(md) > 0)) {
			__th_1 := a8
			__th_2 := alCons(alCat("MDATA_LEN ", alStr(alLen(mb)), "\n"), __th_1)
			__th_3 := alCons(alCat("MDATA_HEX ", xalHexEncode(mb), "\n"), __th_2)
			return xalSerDefsLoop("MDATA_DEF", md, 0, alLen(md), __th_3)
		} else {
			return a8
		}
	}()
	a10 := alCons(alCat("CDATA_LEN ", alStr(alLen(cb)), "\n"), a9)
	a11 := alCons(alCat("CDATA_HEX ", xalHexEncode(cb), "\n"), a10)
	a12 := xalSerDefsLoop("CDATA_DEF", cd, 0, alLen(cd), a11)
	a12b := xalSerDefsLoop("CDATA_DEF", xc, 0, alLen(xc), a12)
	a13 := xalSerRelsLoop("CDATA_REL64", cr, 0, alLen(cr), sv, a12b)
	a14 := xalSerExportsLoop(ex, 0, alLen(ex), a13)
	a14b := xalSerBtblLoop(bt, 0, alLen(bt), a14)
	a14t := func() any { if (ute == nil) { return a14b }; return alCons(alCat("USER_TEXT_END ", alStr(ute), "\n"), a14b) }()
	a14u := xalSerUniqLinesLoop("UNIQ_EXPORT", ue, 0, alLen(ue), a14t)
	a14c0 := xalSerUniqLinesLoop("UNIQ_CHECKED", uc, 0, alLen(uc), a14u)
	a14bx := xalSerUniqLinesLoop("UNIQ_BORROW", xalT18cObjBexp(obj), 0, alLen(xalT18cObjBexp(obj)), a14c0)
	a14c := xalSerUniqLinesLoop(
		"UNIQ_BORROW_CHECKED",
		xalT18cObjBchk(obj),
		0,
		alLen(xalT18cObjBchk(obj)),
		a14bx,
	)
	a14ce := xalSerUniqLinesLoop("CAP_EXPORT", ce, 0, alLen(ce), a14c)
	a14cc := xalSerUniqLinesLoop("CAP_CHECKED", cc, 0, alLen(cc), a14ce)
	a14ee := func() any { if alTruthy(ee) { return alCons("EFF_ESCAPE 1\n", a14cc) }; return a14cc }()
	__th_1 := func() any { if alTruthy(pi) { return alCons("PURE_IND_CALL 1\n", a14ee) }; return a14ee }()
	__th_2 := alCons("END\n", __th_1)
	__th_3 := reverse(__th_2)
	return bytesConcat(__th_3)
}

// XAO1 ASCII Parser (zero-line-copy fast path using string-find)
// Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
func xalIsLineWs(c int64) bool {
	return ((c == 32) || (c == 9) || (c == 13))
}

// Advance past leading horizontal whitespace within an XAO1 line slice.
func xalSkipWsL(s string, i int64, end int64) int64 {
	if ((i < end) && alTruthy(xalIsLineWs(alAt(s, i)))) {
		return xalSkipWsL(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Retreat past trailing horizontal whitespace within an XAO1 line slice.
func xalTrimWsR(s string, start int64, i int64) int64 {
	if ((i > start) && alTruthy(xalIsLineWs(alAt(s, alWrap((i - 1)))))) {
		return xalTrimWsR(s, start, alWrap((i - 1)))
	} else {
		return i
	}
}

// Scan forward to the next whitespace byte or line end to delimit an XAO1 token.
func xalScanNonws(s string, i int64, end int64) int64 {
	if ((i < end) && (!(alTruthy(xalIsLineWs(alAt(s, i)))))) {
		return xalScanNonws(s, alWrap((i + 1)), end)
	} else {
		return i
	}
}

// Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line.
func xalNextTok(s string, i int64, end int64) (any, any) {
	t0 := xalSkipWsL(s, i, end)
	if (t0 >= end) {
		return -1, -1
	} else {
		return t0, xalScanNonws(s, t0, end)
	}
}

// Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive.
func xalParseDefArgs(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(b0(b1)),
		alValues(nil, 0, nil),
		func() any {
			off, ok := xalParseIntSlice(s, b0, b1)
			nm := xalUnescSlice(s, a0, a1)
			if (alTruthy(ok) && alTruthy(nm)) {
				return alValues(nm, off, true)
			} else {
				return alValues(nil, 0, nil)
			}
		}(),
	)
}

// Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive.
func xalParseRelArgs(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(b0(b1)),
		alValues(0, nil, nil),
		func() any {
			off, ok := xalParseIntSlice(s, a0, a1)
			nm := xalUnescSlice(s, b0, b1)
			if (alTruthy(ok) && alTruthy(nm)) {
				return alValues(off, nm, true)
			} else {
				return alValues(0, nil, nil)
			}
		}(),
	)
}

// Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive.
func xalParseExpArgs(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(b0(b1), c0(c1), d0(d1)),
		alValues(nil, nil),
		func() any {
			ar, ok := xalParseIntSlice(s, d0, d1)
			n1 := xalUnescSlice(s, a0, a1)
			n2 := xalUnescSlice(s, b0, b1)
			n3 := xalUnescSlice(s, c0, c1)
			if (alTruthy(ok) && (ar >= 0) && alTruthy(n1) && alTruthy(n2) && alTruthy(n3)) {
				return alValues([]any{n1, n2, n3, ar}, true)
			} else {
				return alValues(nil, nil)
			}
		}(),
	)
}

// Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive.
func xalParseBtblArgs(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(b0(b1)),
		alValues(nil, nil),
		func() any {
			n1 := xalUnescSlice(s, a0, a1)
			n2 := xalUnescSlice(s, b0, b1)
			if (alTruthy(n1) && alTruthy(n2)) {
				return alValues(alCons(n1, n2), true)
			} else {
				return alValues(nil, nil)
			}
		}(),
	)
}

// Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length.
func xalCheckBtblFieldBounds(sym string, cmap XalIntMap, clen int64, need int64, objId string, tag string) any {
	if ((alLen(sym) >= 7) && alTruthy(stringEqAt(sym, 0, "@cdata+"))) {
		off, ok := xalParseIntSlice(sym, 7, alLen(sym))
		if (alTruthy(ok) && (off >= 0) && (alWrap((off + need)) <= clen)) {
			return nil
		} else {
			return alCat("Object ", objId, ": ", tag, " @cdata offset out of range: ", sym)
		}
	} else {
		off := alGet(cmap, sym)
		if ((!(off == nil)) && ((off < 0) || (alWrap((off + need)) > clen))) {
			return alCat("Object ", objId, ": ", tag, " local symbol offset out of range: ", sym)
		} else {
			return nil
		}
	}
}

// Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
func xalCheckExportsBounds(exps XalVecList, cmap XalIntMap, clen int64, objId string) any {
	if (exps == nil) {
		return nil
	} else {
		e := alHead(exps)
		e1 := xalCheckBtblFieldBounds(alAt(e, 1), cmap, clen, 16, objId, "EXPORT")
		if alTruthy(e1) {
			return e1
		} else {
			e2 := xalCheckBtblFieldBounds(alAt(e, 2), cmap, clen, 8, objId, "EXPORT")
			if alTruthy(e2) {
				return e2
			} else {
				return xalCheckExportsBounds(alTail(exps), cmap, clen, objId)
			}
		}
	}
}

// Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
func xalCheckBtblBounds(btbl []XalStrPair, cmap XalIntMap, clen int64, objId string) any {
	if (btbl == nil) {
		return nil
	} else {
		e := alHead(btbl)
		e1 := xalCheckBtblFieldBounds(alHead(e), cmap, clen, 16, objId, "BTBL")
		if alTruthy(e1) {
			return e1
		} else {
			e2 := xalCheckBtblFieldBounds(alTail(e), cmap, clen, 1, objId, "BTBL")
			if alTruthy(e2) {
				return e2
			} else {
				return xalCheckBtblBounds(alTail(btbl), cmap, clen, objId)
			}
		}
	}
}

// Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives.
func xalParseUniqArgs(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(b0(b1)),
		alValues(nil, 0, nil),
		func() any {
			um, ok := xalParseU60Slice(s, b0, b1)
			nm := xalUnescSlice(s, a0, a1)
			if (alTruthy(ok) && alTruthy(nm)) {
				return alValues(nm, um, true)
			} else {
				return alValues(nil, 0, nil)
			}
		}(),
	)
}

// Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives.
func xalParseFlagArg(s string, p0 int64, end int64) any {
	return xalWithToks(
		s,
		p0,
		end,
		a0(a1)(),
		alValues(nil, nil),
		func() any {
			v, ok := xalParseIntSlice(s, a0, a1)
			if (alTruthy(ok) && ((v == 0) || (v == 1))) {
				return alValues((v == 1), true)
			} else {
				return alValues(nil, nil)
			}
		}(),
	)
}

// Parse state vec (30 slots):
//  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
//  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
// 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
// 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
// 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
// 27:btbl 28:user-text-end 29:seen-ute
// Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
func xalCheckDefsBounds(defs []XalStrIntPair, secLen int64, disallowEmpty bool, kind string, objId string) any {
	if (defs == nil) {
		return nil
	} else {
		d := alHead(defs)
		sym := alHead(d)
		off := alTail(d)
		if ((off < 0) ||
			(off > secLen) ||
			(off >= 536870912) ||
			(alTruthy(disallowEmpty) && (secLen == 0))) {
			return alCat("Object ", objId, ": ", kind, " ", sym, " offset ", alStr(off), " out of range")
		} else {
			return xalCheckDefsBounds(alTail(defs), secLen, disallowEmpty, kind, objId)
		}
	}
}

// Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound).
func xalCheckRelsBounds(rels []XalIntStrPair, secLen int64, isA64 bool, isCdata bool, objId string) any {
	if (rels == nil) {
		return nil
	} else {
		r := alHead(rels)
		raw := alHead(r)
		kind := func() any { if (alTruthy(isA64) && (!alTruthy(isCdata))) { return alShr(raw, 29) }; return 0 }()
		off := func() any { if (alTruthy(isA64) && (!alTruthy(isCdata))) { return (raw & 536870911) }; return raw }()
		need := func() any {
			if alTruthy(isCdata) {
				return 8
			} else if (alTruthy(isA64) && (kind >= 2)) {
				return 8
			} else {
				return 4
			}
		}()
		tag := func() any {
			if alTruthy(isCdata) {
				return "CDATA_REL64"
			} else if alTruthy(isA64) {
				return "TEXT_REL_A64"
			} else {
				return "TEXT_REL32"
			}
		}()
		if ((off < 0) || (alWrap((off + need)) > secLen)) {
			return alCat("Object ", objId, ": ", tag, " offset out of range")
		} else {
			return xalCheckRelsBounds(alTail(rels), secLen, isA64, isCdata, objId)
		}
	}
}

// Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject.
func xalXao1Finish(st []any, sawEnd bool) any {
	objId := alAt(st, 0)
	initSym := alAt(st, 1)
	tlen := alAt(st, 2)
	tb := alAt(st, 3)
	glen := alAt(st, 6)
	gb := alAt(st, 7)
	mlen := alAt(st, 9)
	mb := alAt(st, 10)
	clen := alAt(st, 12)
	cb := alAt(st, 13)
	isA64 := alAt(st, 23)
	sawA64Rel := alAt(st, 24)
	sawX64Rel := alAt(st, 25)
	tdefs := reverse(alAt(st, 4))
	trels := reverse(alAt(st, 5))
	gdefs := reverse(alAt(st, 8))
	mdefs := reverse(alAt(st, 11))
	cdefs := reverse(alAt(st, 14))
	crels := reverse(alAt(st, 15))
	exps := reverse(alAt(st, 16))
	btbl := reverse(alAt(st, 27))
	ute := alAt(st, 28)
	defErr := alAnd(
		objId,
		func() any {
			return func() any {
				cmap := func() any { if ((exps == nil) && (btbl == nil)) { return map[any]any{} }; return xalBuildCdataOffMap(cdefs, map[any]any{}) }()
				return alOr(
					xalCheckDefsBounds(tdefs, alLen(tb), nil, "TEXT_DEF", objId),
					func() any {
						return alOr(
							xalCheckDefsBounds(gdefs, alLen(gb), true, "GDATA_DEF", objId),
							func() any {
								return alOr(
									xalCheckDefsBounds(mdefs, alLen(mb), true, "MDATA_DEF", objId),
									func() any {
										return alOr(
											xalCheckDefsBounds(cdefs, alLen(cb), true, "CDATA_DEF", objId),
											func() any {
												return alOr(
													xalCheckExportsBounds(exps, cmap, alLen(cb), objId),
													func() any {
														return alOr(
															xalCheckBtblBounds(btbl, cmap, alLen(cb), objId),
															func() any {
																return alOr(
																	xalCheckRelsBounds(trels, alLen(tb), isA64, nil, objId),
																	func() any {
																		return xalCheckRelsBounds(crels, alLen(cb), isA64, true, objId)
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
			}()
		},
	)
	if (objId == nil) {
		return alValues(nil, "Missing XAO1 header")
	} else if (sawEnd == nil) {
		return alValues(nil, alCat("Object ", objId, ": missing END directive"))
	} else if ((alLen(tb) > 268435456) ||
		(alLen(gb) > 268435456) ||
		(alLen(mb) > 268435456) ||
		(alLen(cb) > 268435456)) {
		return alValues(nil, alCat("Object ", objId, ": section exceeds 256 MiB limit"))
	} else if ((tlen >= 0) && (!(alLen(tb) == tlen))) {
		return alValues(nil, alCat("Object ", objId, ": TEXT_LEN mismatch"))
	} else if (alTruthy(isA64) && (!((alLen(tb) & 3) == 0))) {
		return alValues(nil, alCat("Object ", objId, ": malformed AArch64 .text length (not a multiple of 4)"))
	} else if ((!(ute == nil)) &&
		((ute < 0) || (ute > alLen(tb)) || (alTruthy(isA64) && (!((ute & 3) == 0))))) {
		return alValues(nil, alCat("Object ", objId, ": malformed USER_TEXT_END"))
	} else if (alTruthy(isA64) && alTruthy(sawX64Rel)) {
		return alValues(nil, alCat("Object ", objId, ": TEXT_REL32 not valid in ARCH aarch64 object"))
	} else if ((!alTruthy(isA64)) && alTruthy(sawA64Rel)) {
		return alValues(nil, alCat("Object ", objId, ": AArch64 text relocations require ARCH aarch64"))
	} else if ((glen >= 0) && (!(alLen(gb) == glen))) {
		return alValues(nil, alCat("Object ", objId, ": GDATA_LEN mismatch"))
	} else if ((mlen >= 0) && (!(alLen(mb) == mlen))) {
		return alValues(nil, alCat("Object ", objId, ": MDATA_LEN mismatch"))
	} else if ((clen >= 0) && (!(alLen(cb) == clen))) {
		return alValues(nil, alCat("Object ", objId, ": CDATA_LEN mismatch"))
	} else if alTruthy(defErr) {
		return alValues(nil, defErr)
	} else {
		obj0 := xalBuildObjFull(
			objId,
			initSym,
			nil,
			tb,
			tdefs,
			trels,
			gb,
			gdefs,
			mb,
			mdefs,
			cb,
			cdefs,
			crels,
			exps,
			isA64,
			btbl,
			ute,
		)
		obj1 := alPut(alPut(alPut(alPut(alPut(alPut(obj0, 16, xalPackU64Map(alAt(st, 17))), 17, xalPackU64Map(alAt(st, 18))), 18, xalPackU64Map(alAt(st, 19))), 19, xalPackU64Map(alAt(st, 20))), 20, alAt(st, 21)), 21, alAt(st, 22))
		return alValues(alPut(alPut(obj1, 25, xalPackU64Map(alAt(st, 30))), 26, xalPackU64Map(alAt(st, 31))), nil)
	}
}

// Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB].
func xalXao1SecLenOk(v int64, ok bool) bool {
	return (alTruthy(ok) && (v >= 0) && (v <= 268435456))
}

// Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state.
func xalParseA64RelLine(text string, r0 int64, l1 int64, lineno int64, st []any, kind int64, tag string) (any, any, any) {
	off, sym, ok := xalParseRelArgs(text, r0, l1)
	if (alTruthy(ok) && (off >= 0) && (off < 536870912) && ((kind == 3) || ((off & 3) == 0))) {
		packed := (alWrap(alShl(kind, 29)) | off)
		st1 := alPut(st, 5, alCons(alCons(packed, sym), alAt(st, 5)))
		return alPut(st1, 24, true), nil, nil
	} else {
		return nil, nil, alCat("Line ", alStr(lineno), ": malformed ", tag)
	}
}

// Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic.
// local
func xalXao1Bad(lineno int64, msg string) (any, any, any) {
	return nil, nil, alCat("Line ", alStr(lineno), ": ", msg)
}

// Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot.
// local
func xalXao1DefLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string) (any, any, any) {
	sym, off, ok := xalParseDefArgs(text, r0, l1)
	if alTruthy(ok) {
		return alPut(st, slot, alCons(alCons(sym, off), alAt(st, slot))), nil, nil
	} else {
		return xalXao1Bad(lineno, alCat("malformed ", tag))
	}
}

// Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot.
// local
func xalXao1RelLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string) (any, any, any) {
	off, sym, ok := xalParseRelArgs(text, r0, l1)
	if (alTruthy(ok) && (off >= 0) && (off <= 268435456)) {
		return alPut(st, slot, alCons(alCons(off, sym), alAt(st, slot))), nil, nil
	} else {
		return xalXao1Bad(lineno, alCat("malformed ", tag))
	}
}

// Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero.
// local
func xalXao1MaskLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string, skipZero bool, capChk bool) any {
	nm, m, ok := xalParseUniqArgs(text, r0, l1)
	if (!(alTruthy(ok) && ((!alTruthy(capChk)) || alTruthy(xalCchkMaskValidP(m))))) {
		return xalXao1Bad(lineno, alCat("malformed ", tag))
	} else if (alTruthy(skipZero) && (!(m > 0))) {
		return alValues(st, nil, nil)
	} else {
		return alValues(alPut(st, slot, alPut(alAt(st, slot), stringDowncase(nm), m)), nil, nil)
	}
}

// Parse a `<TAG> 0|1` boolean flag line into slot.
// local
func xalXao1FlagLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string) (any, any, any) {
	flg, ok := xalParseFlagArg(text, r0, l1)
	if alTruthy(ok) {
		return alPut(st, slot, flg), nil, nil
	} else {
		return xalXao1Bad(lineno, alCat("malformed ", tag))
	}
}

// Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot.
// local
func xalXao1LenLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string) (any, any, any) {
	v, ok := xalParseIntSlice(text, r0, l1)
	if alTruthy(xalXao1SecLenOk(v, ok)) {
		return alPut(st, slot, v), nil, nil
	} else {
		return xalXao1Bad(lineno, alCat("bad ", tag))
	}
}

// Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot.
// local
func xalXao1HexLine(text string, r0 int64, l1 int64, lineno int64, st []any, slot int64, tag string) (any, any, any) {
	if (alWrap((l1 - r0)) > 536870912) {
		return xalXao1Bad(lineno, alCat(tag, " exceeds 256 MiB limit"))
	} else {
		b, err := xalHexDecode(text, r0, l1)
		if alTruthy(err) {
			return xalXao1Bad(lineno, err)
		} else {
			return alPut(st, slot, b), nil, nil
		}
	}
}

// Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success.
// local
func xalXao1OneTok(text string, r0 int64, l1 int64, tag string) any {
	a0, a1 := xalNextTok(text, r0, l1)
	if (a0 < 0) {
		return alValues(a0, a1, alCat("missing ", tag, " value"))
	} else if (xalSkipWsL(text, a1, l1) >= l1) {
		return alValues(a0, a1, nil)
	} else {
		return alValues(a0, a1, alCat("malformed ", tag))
	}
}

// Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector.
func xalXao1Line(text string, l0 int64, l1 int64, lineno int64, st []any) any {
	k0, k1 := xalNextTok(text, l0, l1)
	tag := alSub(text, k0, k1)
	r0 := xalSkipWsL(text, k1, l1)
	if alEqual(tag, "TEXT_REL32") {
		st2, done, err := xalXao1RelLine(text, r0, l1, lineno, st, 5, tag)
		return alValues(func() any { if alTruthy(err) { return nil }; return alPut(st2, 25, true) }(), done, err)
	} else if alEqual(tag, "TEXT_REL_A64_CALL26") {
		return xalParseA64RelLine(text, r0, l1, lineno, st, 0, tag)
	} else if alEqual(tag, "TEXT_REL_A64_JUMP26") {
		return xalParseA64RelLine(text, r0, l1, lineno, st, 1, tag)
	} else if alEqual(tag, "TEXT_REL_A64_ADR21") {
		return xalParseA64RelLine(text, r0, l1, lineno, st, 2, tag)
	} else if alEqual(tag, "TEXT_REL_A64_ABS64") {
		return xalParseA64RelLine(text, r0, l1, lineno, st, 3, tag)
	} else if alEqual(tag, "ARCH") {
		if alTruthy(alAt(st, 26)) {
			return xalXao1Bad(lineno, "Duplicate ARCH directive in XAO1")
		} else {
			a0, a1, terr := xalXao1OneTok(text, r0, l1, tag)
			arch := func() any { if alTruthy(terr) { return "" }; return alSub(text, a0, a1) }()
			st1 := alPut(st, 26, true)
			if alTruthy(terr) {
				return xalXao1Bad(lineno, terr)
			} else if alEqual(arch, "aarch64") {
				return alValues(alPut(st1, 23, true), nil, nil)
			} else if alEqual(arch, "x86_64") {
				return alValues(alPut(st1, 23, nil), nil, nil)
			} else {
				return xalXao1Bad(lineno, alCat("unknown ARCH ", arch))
			}
		}
	} else if alEqual(tag, "TEXT_DEF") {
		return xalXao1DefLine(text, r0, l1, lineno, st, 4, tag)
	} else if alEqual(tag, "CDATA_DEF") {
		return xalXao1DefLine(text, r0, l1, lineno, st, 14, tag)
	} else if alEqual(tag, "CDATA_REL64") {
		return xalXao1RelLine(text, r0, l1, lineno, st, 15, tag)
	} else if alEqual(tag, "GDATA_DEF") {
		return xalXao1DefLine(text, r0, l1, lineno, st, 8, tag)
	} else if alEqual(tag, "MDATA_DEF") {
		return xalXao1DefLine(text, r0, l1, lineno, st, 11, tag)
	} else if alEqual(tag, "EXPORT") {
		exp, ok := xalParseExpArgs(text, r0, l1)
		if alTruthy(ok) {
			return alValues(alPut(st, 16, alCons(exp, alAt(st, 16))), nil, nil)
		} else {
			return xalXao1Bad(lineno, "malformed EXPORT")
		}
	} else if alEqual(tag, "BTBL") {
		bt, ok := xalParseBtblArgs(text, r0, l1)
		if alTruthy(ok) {
			return alValues(alPut(st, 27, alCons(bt, alAt(st, 27))), nil, nil)
		} else {
			return xalXao1Bad(lineno, "malformed BTBL")
		}
	} else if alEqual(tag, "USER_TEXT_END") {
		if alTruthy(alAt(st, 29)) {
			return xalXao1Bad(lineno, "Duplicate USER_TEXT_END directive in XAO1")
		} else {
			a0, a1, terr := xalXao1OneTok(text, r0, l1, tag)
			if alTruthy(terr) {
				return xalXao1Bad(lineno, terr)
			} else {
				v, ok := xalParseIntSlice(text, a0, a1)
				if alTruthy(xalXao1SecLenOk(v, ok)) {
					return alValues(alPut(alPut(st, 28, v), 29, true), nil, nil)
				} else {
					return xalXao1Bad(lineno, "bad USER_TEXT_END")
				}
			}
		}
	} else if alEqual(tag, "UNIQ_EXPORT") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 17, tag, true, nil)
	} else if alEqual(tag, "UNIQ_CHECKED") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 18, tag, nil, nil)
	} else if alEqual(tag, "UNIQ_BORROW") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 30, tag, true, nil)
	} else if alEqual(tag, "UNIQ_BORROW_CHECKED") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 31, tag, nil, nil)
	} else if alEqual(tag, "CAP_EXPORT") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 19, tag, true, nil)
	} else if alEqual(tag, "CAP_CHECKED") {
		return xalXao1MaskLine(text, r0, l1, lineno, st, 20, tag, nil, true)
	} else if alEqual(tag, "EFF_ESCAPE") {
		return xalXao1FlagLine(text, r0, l1, lineno, st, 21, tag)
	} else if alEqual(tag, "PURE_IND_CALL") {
		return xalXao1FlagLine(text, r0, l1, lineno, st, 22, tag)
	} else if alEqual(tag, "END") {
		return alValues(st, true, nil)
	} else if alEqual(tag, "XAO1") {
		if (!(alAt(st, 0) == nil)) {
			return xalXao1Bad(lineno, "Duplicate XAO1 directive")
		} else if (r0 >= l1) {
			return xalXao1Bad(lineno, "XAO1 missing obj_id")
		} else {
			return alValues(alPut(st, 0, alSub(text, r0, l1)), nil, nil)
		}
	} else if alEqual(tag, "INIT") {
		v := func() any { if (r0 >= l1) { return "" }; return alSub(text, r0, l1) }()
		return alValues(alPut(st, 1, func() any { if (alEqual(v, "") || alEqual(v, "NONE")) { return nil }; return v }()), nil, nil)
	} else if alEqual(tag, "TEXT_LEN") {
		return xalXao1LenLine(text, r0, l1, lineno, st, 2, tag)
	} else if alEqual(tag, "TEXT_HEX") {
		return xalXao1HexLine(text, r0, l1, lineno, st, 3, tag)
	} else if alEqual(tag, "GDATA_LEN") {
		return xalXao1LenLine(text, r0, l1, lineno, st, 6, tag)
	} else if alEqual(tag, "GDATA_HEX") {
		return xalXao1HexLine(text, r0, l1, lineno, st, 7, tag)
	} else if alEqual(tag, "MDATA_LEN") {
		return xalXao1LenLine(text, r0, l1, lineno, st, 9, tag)
	} else if alEqual(tag, "MDATA_HEX") {
		return xalXao1HexLine(text, r0, l1, lineno, st, 10, tag)
	} else if alEqual(tag, "CDATA_LEN") {
		return xalXao1LenLine(text, r0, l1, lineno, st, 12, tag)
	} else if alEqual(tag, "CDATA_HEX") {
		return xalXao1HexLine(text, r0, l1, lineno, st, 13, tag)
	} else {
		return xalXao1Bad(lineno, alCat("unknown XAO1 directive ", tag))
	}
}

// Stream through XAO1 text line by line without copying lines until END or EOF.
func xalParseXao1Loop(text string, pos int64, n int64, lineno int64, st []any) any {
	if (pos >= n) {
		return xalXao1Finish(st, nil)
	} else {
		nl := bytesFindByte(text, pos, 10)
		rawEnd := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return alWrap((nl + 1)) }()
		l0 := xalSkipWsL(text, pos, rawEnd)
		l1 := xalTrimWsR(text, l0, rawEnd)
		if (l0 >= l1) {
			return xalParseXao1Loop(text, nxt, n, alWrap((lineno + 1)), st)
		} else {
			st2, done, err := xalXao1Line(text, l0, l1, lineno, st)
			if alTruthy(err) {
				return alValues(nil, err)
			} else if alTruthy(done) {
				return xalXao1Finish(st2, true)
			} else {
				return xalParseXao1Loop(text, nxt, n, alWrap((lineno + 1)), st2)
			}
		}
	}
}

// Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject.
func xalParseXao1(text string) (any, any) {
	r := func() any {
		// with-arena
		obj, err := xalParseXao1Loop(
		text,
		0,
		alLen(text),
		1,
		[]any{
			nil,
			nil,
			-1,
			"",
			nil,
			nil,
			-1,
			"",
			nil,
			-1,
			"",
			nil,
			-1,
			"",
			nil,
			nil,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			map[any]any{},
			map[any]any{},
		},
	)
		return []any{obj, err}
	}()
	return alAt(r, 0), alAt(r, 1)
}

// Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64).
func xalMachoArm64ValidP(bs string) bool {
	return (stringp(bs) &&
		(alLen(bs) >= 32) &&
		(alAt(bs, 0) == 207) &&
		(alAt(bs, 1) == 250) &&
		(alAt(bs, 2) == 237) &&
		(alAt(bs, 3) == 254) &&
		(alAt(bs, 4) == 12) &&
		(alAt(bs, 5) == 0) &&
		(alAt(bs, 6) == 0) &&
		(alAt(bs, 7) == 1) &&
		(alAt(bs, 12) == 1) &&
		(alAt(bs, 13) == 0) &&
		(alAt(bs, 14) == 0) &&
		(alAt(bs, 15) == 0))
}

// Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`.
// local
func xalU32Le(bs string, off int64) int64 {
	return (alAt(bs, off) | (alWrap(alShl(alAt(bs, alWrap((off + 1))), 8)) | (alWrap(alShl(alAt(bs, alWrap((off + 2))), 16)) | alWrap(alShl(alAt(bs, alWrap((off + 3))), 24)))))
}

// Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes.
// local
func xalPutU32Le(v int64) string {
	return bytesConcat(
		[]any{
			bytesByte((v & 255)),
			bytesByte((alShr(v, 8) & 255)),
			bytesByte((alShr(v, 16) & 255)),
			bytesByte((alShr(v, 24) & 255)),
		},
	)
}

// Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil.
// local
func xalMachoFindSymtab(bs string, off int64, rem int64, n int64) any {
	if ((rem <= 0) || (alWrap((off + 8)) > n)) {
		return nil
	} else {
		cmd := xalU32Le(bs, off)
		csz := xalU32Le(bs, alWrap((off + 4)))
		if (csz < 8) {
			return nil
		} else if ((cmd == 2) && (csz >= 24) && (alWrap((off + 24)) <= n)) {
			return []any{
				xalU32Le(bs, alWrap((off + 8))),
				xalU32Le(bs, alWrap((off + 12))),
				xalU32Le(bs, alWrap((off + 16))),
				xalU32Le(bs, alWrap((off + 20))),
			}
		} else {
			return xalMachoFindSymtab(bs, alWrap((off + csz)), alWrap((rem - 1)), n)
		}
	}
}

// Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
// deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
// local
func xalMachoCollectExtSyms(bs string, symoff int64, i int64, nsyms int64, stroff int64, strlim int64, n int64, seen map[int64]bool, rem int64, acc XalStrList) XalStrList {
	if ((i >= nsyms) || (rem <= 0)) {
		return acc
	} else {
		eoff := alWrap((symoff + alWrap((i * 16))))
		if (alWrap((eoff + 16)) > n) {
			return acc
		} else {
			strx := xalU32Le(bs, eoff)
			ntype := alAt(bs, alWrap((eoff + 4)))
			if ((ntype == 15) && (strx > 0) && (!(alHas(seen, strx))) && (alWrap((stroff + strx)) < strlim)) {
				s0 := alWrap((stroff + strx))
				nul := bytesFindByteIn(bs, s0, strlim, 0)
				s1 := func() any { if (nul >= s0) { return nul }; return strlim }()
				slen := alWrap((s1 - s0))
				if ((slen <= 0) || (slen > rem)) {
					return xalMachoCollectExtSyms(
						bs,
						symoff,
						alWrap((i + 1)),
						nsyms,
						stroff,
						strlim,
						n,
						alPut(seen, strx, true),
						func() any { if (slen > rem) { return 0 }; return rem }(),
						acc,
					)
				} else {
					return xalMachoCollectExtSyms(
						bs,
						symoff,
						alWrap((i + 1)),
						nsyms,
						stroff,
						strlim,
						n,
						alPut(seen, strx, true),
						alWrap((rem - slen)),
						alCons(alSub(bs, s0, s1), acc),
					)
				}
			} else {
				return xalMachoCollectExtSyms(bs, symoff, alWrap((i + 1)), nsyms, stroff, strlim, n, seen, rem, acc)
			}
		}
	}
}

// Tail-recursively deduplicate adjacent repeats from an already-sorted string list.
// local
func xalDedupSortedStrs(xs XalStrList, prev any, acc XalStrList) XalStrList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (stringp(prev) && alEqual(x, prev)) {
			return xalDedupSortedStrs(alTail(xs), prev, acc)
		} else {
			return xalDedupSortedStrs(alTail(xs), x, alCons(x, acc))
		}
	}
}

// Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N).
// local
func xalMachoExtSyms(bs string) XalStrList {
	n := alLen(bs)
	ncmds := func() any { if (n >= 32) { return xalU32Le(bs, 16) }; return 0 }()
	st := xalMachoFindSymtab(bs, 32, ncmds, n)
	if (st == nil) {
		return nil
	} else {
		stroff := alAt(st, 2)
		strsize := alAt(st, 3)
		strlim := func() any {
			if ((stroff < 0) || (stroff > n)) {
				return n
			} else {
				e := alWrap((stroff + strsize))
				if (e < n) {
					return e
				} else {
					return n
				}
			}
		}()
		return xalDedupSortedStrs(
			xalSortStrList(
				xalMachoCollectExtSyms(
					bs,
					alAt(st, 0),
					0,
					alAt(st, 1),
					stroff,
					strlim,
					n,
					map[any]any{},
					alWrap((alWrap((n * 2)) + 65536)),
					nil,
				),
			),
			nil,
			nil,
		)
	}
}

// Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers.
// local
func xalArPadRight(s string, w int64) string {
	n := alLen(s)
	if (n >= w) {
		return alSub(s, 0, w)
	} else {
		return xalArPadRight(alCat(s, " "), w)
	}
}

// Encode one BSD `ar` member header + payload (with even-byte padding).
// local
func xalArMember(name string, mode string, payload string) string {
	sz := alLen(payload)
	hdr := bytesConcat(
		[]any{
			xalArPadRight(name, 16),
			xalArPadRight("0", 12),
			xalArPadRight("0", 6),
			xalArPadRight("0", 6),
			xalArPadRight(mode, 8),
			xalArPadRight(alStr(sz), 10),
			"`\n",
		},
	)
	pad := func() any { if ((sz & 1) == 1) { return "\n" }; return "" }()
	return bytesConcat([]any{hdr, payload, pad})
}

// Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`.
// local
func xalSymdefBuildLoop(syms XalStrList, memberOff int64, strx int64, rlAcc XalStrList, stAcc XalStrList) (any, any, any) {
	if (syms == nil) {
		return bytesConcat(reverse(rlAcc)), bytesConcat(reverse(stAcc)), strx
	} else {
		s := alHead(syms)
		entry := bytesConcat([]any{xalPutU32Le(strx), xalPutU32Le(memberOff)})
		sNul := alCat(s, bytesByte(0))
		return xalSymdefBuildLoop(
			alTail(syms),
			memberOff,
			alWrap((strx + alLen(sNul))),
			alCons(entry, rlAcc),
			alCons(sNul, stAcc),
		)
	}
}

// Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names.
// local
func xalNulPad(k int64, acc XalStrList) string {
	if (k <= 0) {
		return bytesConcat(acc)
	} else {
		return xalNulPad(alWrap((k - 1)), alCons(bytesByte(0), acc))
	}
}

// Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
// and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
// local
func xalBsdArPack(objName string, objBytes string) string {
	syms := xalMachoExtSyms(objBytes)
	nsyms := alLen(syms)
	rlBytes := alWrap((nsyms * 8))
	stRawLen := xalSymdefStrtabLen(syms, 0)
	stPad := (alWrap((8 - (stRawLen & 7))) & 7)
	stLen := alWrap((stRawLen + stPad))
	tocBodyLen := alWrap((20 + alWrap((4 + alWrap((rlBytes + alWrap((4 + stLen))))))))
	objOff := alWrap((68 + tocBodyLen))
	nameLen := alLen(objName)
	nameMin := alWrap((nameLen + 1))
	extNameLen := alWrap((nameMin + (alWrap((4 - (nameMin & 7))) & 7)))
	extNameBytes := alCat(objName, xalNulPad(alWrap((extNameLen - nameLen)), nil))
	rlBlob, stBlob, _ := xalSymdefBuildLoop(syms, objOff, 0, nil, nil)
	tocName := alCat("__.SYMDEF SORTED", xalNulPad(4, nil))
	tocBody := bytesConcat([]any{tocName, xalPutU32Le(rlBytes), rlBlob, xalPutU32Le(stLen), stBlob, xalNulPad(stPad, nil)})
	m1 := xalArMember("#1/20", "0", tocBody)
	m2 := xalArMember(alCat("#1/", alStr(extNameLen)), "100644", alCat(extNameBytes, objBytes))
	return bytesConcat([]any{"!<arch>\n", m1, m2})
}

// Sum exact NUL-terminated string table bytes across `syms`.
// local
func xalSymdefStrtabLen(syms XalStrList, acc int64) int64 {
	if (syms == nil) {
		return acc
	} else {
		return xalSymdefStrtabLen(alTail(syms), alWrap((acc + alWrap((alLen(alHead(syms)) + 1)))))
	}
}

// Extract `(mod-names . import-names)` from top-level parsed forms of one source file.
// local
func xalMachoScanForms(forms any, mods XalStrList, imps XalStrList) struct{ Head XalStrList; Tail XalStrList } {
	if (!pairp(forms)) {
		return struct{ Head XalStrList; Tail XalStrList }{Head: reverse(mods), Tail: reverse(imps)}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") && symbolp(alHead(alTail(f)))) {
				mn := stringDowncase(alStr(alHead(alTail(f))))
				subRes := xalMachoScanForms(alTail(alTail(f)), nil, nil)
				return xalMachoScanForms(alTail(forms), alCons(mn, mods), append(alTail(subRes), imps))
			} else if (alEqual(hn, "import") && symbolp(alHead(alTail(f)))) {
				return xalMachoScanForms(alTail(forms), mods, alCons(stringDowncase(alStr(alHead(alTail(f)))), imps))
			} else {
				return xalMachoScanForms(alTail(forms), mods, imps)
			}
		} else {
			return xalMachoScanForms(alTail(forms), mods, imps)
		}
	}
}

// Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering.
// local
func xalMachoFileMeta(src string) struct{ Head XalStrList; Tail XalStrList } {
	pr := tryParseLisp(src)
	if alEq(alAt(pr, 0), alSym("ok")) {
		return xalMachoScanForms(alAt(pr, 1), nil, nil)
	} else {
		return struct{ Head XalStrList; Tail XalStrList }{Head: nil, Tail: nil}
	}
}

// Return true when `xs` is a proper list containing only strings.
// local
func xalMachoStrListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && stringp(alHead(xs))) {
		return xalMachoStrListP(alTail(xs))
	} else {
		return nil
	}
}

// Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption.
// local
// !caps: (!fs-ro !try)
func xalMachoReadMetaCache(path string, mkey string) any {
	raw := xalReadInput(path)
	if ((raw == nil) ||
		(alLen(raw) < 74) ||
		(!(alEqual(alSub(raw, 0, 7), "ALNMM1\n"))) ||
		(!(alAt(raw, 71) == 10))) {
		return nil
	} else {
		csum := alSub(raw, 7, 71)
		payload := alSub(raw, 72, alLen(raw))
		want := xalSha256Hex(alCat("ALNMM1-SUM\n", mkey, "\n", payload))
		if (!(alEqual(want, csum))) {
			return nil
		} else {
			pr := tryParseLisp(payload)
			if (alEq(alAt(pr, 0), alSym("ok")) &&
				pairp(alAt(pr, 1)) &&
				(alTail(alAt(pr, 1)) == nil) &&
				pairp(alHead(alAt(pr, 1)))) {
				rec := alHead(alAt(pr, 1))
				if (alTruthy(xalMachoStrListP(alHead(rec))) && alTruthy(xalMachoStrListP(alTail(rec)))) {
					return rec
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600).
// local
// !caps: (!io !fs !try)
func xalMachoWriteMetaCache(path string, mkey string, meta struct{ Head XalStrList; Tail XalStrList }) any {
	payload := formatSexp(meta)
	csum := xalSha256Hex(alCat("ALNMM1-SUM\n", mkey, "\n", payload))
	body := alCat("ALNMM1\n", csum, "\n", payload)
	tmp := alCat(path, ".tmp.", alStr(sysTimeNs()))
	wr := xaTry(
		func() any {
			return alAnd(bytesWriteFile(body, tmp, 384), func() any { return sysRename(tmp, path) })
		},
	)
	if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
		return nil
	} else {
		xaTry(
			func() any {
				return sysUnlink(tmp)
			},
		)
		return nil
	}
}

// Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses.
// local
// !caps: (!io !fs !try)
func xalMachoLoadMetasLoop(idx int64, n int64, fvec []any, srcMap any, compKey string, cacheDir string, metasAcc []any, modOwner map[string]int64, hits int64, misses int64) (any, any, any, any) {
	if (idx >= n) {
		return alApply(vec, reverse(metasAcc)), modOwner, hits, misses
	} else {
		fs := alAt(fvec, idx)
		fpath := alAt(fs, 1)
		fhash := alAt(fs, 4)
		mkey := xalHash16Multi([]any{"macho-meta-v1", compKey, fhash})
		mpath := xalPathJoin(cacheDir, alCat("mmeta_", mkey, ".meta"))
		hit := xalMachoReadMetaCache(mpath, mkey)
		if (!(hit == nil)) {
			return xalMachoLoadMetasLoop(
				alWrap((idx + 1)),
				n,
				fvec,
				srcMap,
				compKey,
				cacheDir,
				alCons(hit, metasAcc),
				xalMachoRegMods(alHead(hit), idx, modOwner),
				alWrap((hits + 1)),
				misses,
			)
		} else {
			cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, idx) }; return nil }()
			src := alOr(
				cached,
				func() any {
					return alOr(
						xalReadMatchingSource(fpath, fhash),
						func() any {
							return alOr(xalReadInput(fpath), func() any { return "" })
						},
					)
				},
			)
			meta := xalMachoFileMeta(src)
			xalMachoWriteMetaCache(mpath, mkey, meta)
			return xalMachoLoadMetasLoop(
				alWrap((idx + 1)),
				n,
				fvec,
				srcMap,
				compKey,
				cacheDir,
				alCons(meta, metasAcc),
				xalMachoRegMods(alHead(meta), idx, modOwner),
				hits,
				alWrap((misses + 1)),
			)
		}
	}
}

// Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`.
// local
func xalMachoRegMods(mnames XalStrList, idx int64, modOwner map[string]int64) map[string]int64 {
	if (mnames == nil) {
		return modOwner
	} else {
		return xalMachoRegMods(alTail(mnames), idx, alPut(modOwner, alHead(mnames), idx))
	}
}

// Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest).
// local
func xalMachoImpIdxs(imps XalStrList, selfIdx int64, modOwner map[string]int64, acc []int64) []int64 {
	if (imps == nil) {
		return reverse(acc)
	} else {
		owner := modOwner[alHead(imps)]
		if ((!(owner == nil)) && (!(owner == selfIdx))) {
			return xalMachoImpIdxs(alTail(imps), selfIdx, modOwner, alCons(owner, acc))
		} else {
			return xalMachoImpIdxs(alTail(imps), selfIdx, modOwner, acc)
		}
	}
}

// Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers.
// local
func xalMachoTopoDfs(stack []any, metas []any, modOwner map[string]int64, visiting map[int64]bool, visited map[int64]bool, orderRev []int64) struct{ Head map[int64]bool; Tail []int64 } {
	if (stack == nil) {
		return struct{ Head map[int64]bool; Tail []int64 }{Head: visited, Tail: orderRev}
	} else {
		fr := alHead(stack)
		rem := alTail(stack)
		tag := alHead(fr)
		idx := alTail(fr)
		if alEq(tag, alSym("done")) {
			return xalMachoTopoDfs(
				rem,
				metas,
				modOwner,
				alDel(visiting, idx),
				alPut(visited, idx, true),
				alCons(idx, orderRev),
			)
		} else if (alHas(visited, idx) || alHas(visiting, idx)) {
			return xalMachoTopoDfs(rem, metas, modOwner, visiting, visited, orderRev)
		} else {
			deps := xalMachoImpIdxs(alTail(alAt(metas, idx)), idx, modOwner, nil)
			st1 := alCons(alCons(alSym("done"), idx), rem)
			st2 := xalMachoPushVisit(deps, st1)
			return xalMachoTopoDfs(st2, metas, modOwner, alPut(visiting, idx, true), visited, orderRev)
		}
	}
}

// Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order.
// local
func xalMachoPushVisit(idxs []int64, stack []any) []any {
	if (idxs == nil) {
		return stack
	} else {
		return xalMachoPushVisit(alTail(idxs), alCons(alCons(alSym("visit"), alHead(idxs)), stack))
	}
}

// Compute a complete topological ordering of manifest indices `0..n-1`.
// local
func xalMachoTopoAll(i int64, n int64, metas []any, modOwner map[string]int64, visited map[int64]bool, orderRev []int64) []int64 {
	if (i >= n) {
		return reverse(orderRev)
	} else if alHas(visited, i) {
		return xalMachoTopoAll(alWrap((i + 1)), n, metas, modOwner, visited, orderRev)
	} else {
		res := xalMachoTopoDfs(
			[]any{alCons(alSym("visit"), i)},
			metas,
			modOwner,
			map[any]any{},
			visited,
			orderRev,
		)
		return xalMachoTopoAll(alWrap((i + 1)), n, metas, modOwner, alHead(res), alTail(res))
	}
}

// Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`.
// local
func xalMachoIdxField(idxs []int64, fvec []any, slot int64, acc XalStrList) XalStrList {
	if (idxs == nil) {
		return reverse(acc)
	} else {
		return xalMachoIdxField(alTail(idxs), fvec, slot, alCons(alAt(alAt(fvec, alHead(idxs)), slot), acc))
	}
}

// Push repeated `flag val` pairs onto `acc` in original list order.
// local
func xalDbgPushKvLoop(flag string, xs XalStrList, acc XalStrList) XalStrList {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalDbgPushKvLoop(flag, alTail(xs), alCons(alHead(xs), alCons(flag, acc)))
	}
}

// Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order.
// local
func xalDbgPushMapLoop(ps []XalStrPair, acc XalStrList) XalStrList {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xalDbgPushMapLoop(
			alTail(ps),
			alCons(alCat(alHead(p), "=", alTail(p)), alCons("--debug-map", acc)),
		)
	}
}

// Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off.
func xalDbgObjCliFlags(tcMode string, cwd string, dbgSrcs XalStrList) XalStrList {
	if (!alTruthy(xalDbgModeP(tcMode))) {
		return nil
	} else {
		pmaps := xalDbgExtractMaps(tcMode, 0, nil)
		sFlags := xalDbgPushKvLoop("--debug-src", dbgSrcs, nil)
		mFlags := xalDbgPushMapLoop(pmaps, nil)
		return append([]any{"--debug-comp-dir", cwd}, append(sFlags, mFlags))
	}
}

// Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags.
// local
func xalMachoObjArgv(compBin string, tcMode string, inFlag string, inVal string, outObj string, cwd string, dbgSrcs XalStrList) XalStrList {
	b0 := []any{
		compBin,
		"--call",
		"xa-compile-air-obj-cli",
		"--",
		"--target",
		"aarch64-apple-darwin",
		"--out-obj",
		outObj,
	}
	b1 := func() any { if alTruthy(xalO2ModeP(tcMode)) { return append(b0, []any{"-O2"}) }; return append(b0, []any{"-O1"}) }()
	b2 := func() any {
		if (stringFind(tcMode, "strict", 0) >= 0) {
			return append(b1, []any{"--strict-types"})
		} else if (stringFind(tcMode, "notc", 0) >= 0) {
			return append(b1, []any{"--no-typecheck"})
		} else {
			return b1
		}
	}()
	b3 := func() any { if (stringFind(tcMode, "verify-ir", 0) >= 0) { return append(b2, []any{"--verify-ir"}) }; return b2 }()
	b4 := func() any { if (stringFind(tcMode, "+fp-contract=fast", 0) >= 0) { return append(b3, []any{"--fp-contract=fast"}) }; return b3 }()
	lse := xalA64LseDdFlag(tcMode)
	dp := xalA64DpDdFlag(tcMode)
	b5 := func() any { if alTruthy(lse) { return append(b4, []any{lse}) }; return b4 }()
	b6 := func() any { if alTruthy(dp) { return append(b5, []any{dp}) }; return b5 }()
	dflags := xalDbgObjCliFlags(tcMode, cwd, dbgSrcs)
	b7 := func() any { if alTruthy(dflags) { return append(b6, dflags) }; return b6 }()
	return append(b7, []any{inFlag, inVal})
}

// Join manifest file paths with trailing newlines for temporary ordered compilation manifests.
// local
func xalMachoManLines(ps XalStrList, acc XalStrList) XalStrList {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xalMachoManLines(alTail(ps), alCons(alCat(alHead(ps), "\n"), acc))
	}
}

// Encode a list of strings as a JSON array of quoted strings.
// local
func xalMachoJsonArr(xs XalStrList, acc XalStrList) string {
	if (xs == nil) {
		return alCat("[", bytesConcat(reverse(acc)), "]")
	} else {
		return xalMachoJsonArr(
			alTail(xs),
			alCons(alCat(func() any { if (acc == nil) { return "" }; return ", " }(), xalJsonStr(alHead(xs))), acc),
		)
	}
}

// Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive.
// local
func xalMachoExeOutPath(outPath string) string {
	n := alLen(outPath)
	if ((n > 2) && alEqual(alSub(outPath, alWrap((n - 2)), n), ".a")) {
		return alSub(outPath, 0, alWrap((n - 2)))
	} else {
		return alCat(outPath, ".out")
	}
}

// Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command.
// local
func xalMachoLinkPlanJson(outPath string, objPath string, parseHits int64, parseMisses int64, objHit bool, dbgP bool) string {
	exeOut := xalMachoExeOutPath(outPath)
	cmd := []any{"clang", "-arch", "arm64", "-Wl,-dead_strip", objPath, "-o", exeOut}
	return bytesConcat(
		[]any{
			"{\n",
			"  \"target\": \"aarch64-apple-darwin\",\n",
			"  \"archive\": ",
			xalJsonStr(outPath),
			",\n",
			"  \"object\": ",
			xalJsonStr(objPath),
			",\n",
			"  \"exe_out\": ",
			xalJsonStr(exeOut),
			",\n",
			"  \"link_cmd\": ",
			xalMachoJsonArr(cmd, nil),
			",\n",
			"  \"mod_parse_hits\": ",
			alStr(parseHits),
			",\n",
			"  \"mod_parse_misses\": ",
			alStr(parseMisses),
			",\n",
			"  \"obj_hit\": ",
			func() any { if alTruthy(objHit) { return "true" }; return "false" }(),
			",\n",
			"  \"debug\": ",
			func() any { if alTruthy(dbgP) { return "true" }; return "false" }(),
			"\n",
			"}\n",
		},
	)
}

// True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly.
// local
// !caps: (!exec !try)
func xalHostDarwinP() bool {
	r := xaTry(
		func() any {
			return sysExec([]any{"/usr/bin/uname", "-s"}, "")
		},
	)
	return (alEq(alAt(r, 0), alSym("ok")) &&
		(alHead(alAt(r, 1)) == 0) &&
		(stringFind(alHead(alTail(alAt(r, 1))), "Darwin", 0) >= 0))
}

// Unlink every file path in `paths`, ignoring missing files.
// local
// !caps: (!fs !try)
func xalMachoUnlinkList(paths XalStrList) any {
	if (paths == nil) {
		return nil
	} else {
		xaTry(
			func() any {
				return sysUnlink(alHead(paths))
			},
		)
		return xalMachoUnlinkList(alTail(paths))
	}
}

// Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache.
// local
// !caps: (!fs !try)
func xalMachoStageSrcs(idxs []int64, fvec []any, srcMap any, stageDir string, outI int64, acc XalStrList) (any, any) {
	if (idxs == nil) {
		return reverse(acc), nil
	} else {
		midx := alHead(idxs)
		fs := alAt(fvec, midx)
		p := alAt(fs, 1)
		fhash := alAt(fs, 4)
		cached := func() any { if alTruthy(srcMap) { return alGet(srcMap, midx) }; return nil }()
		src := alOr(cached, func() any { return xalReadMatchingSource(p, fhash) })
		if (!stringp(src)) {
			return reverse(acc), alCat("Source changed or unreadable during Mach-O staging: ", p)
		} else {
			stem := xalSafeStem(xalStripExt(xalPathBasename(p)), "mod")
			sp := xalPathJoin(stageDir, alCat("u", alStr(outI), "_", stem, ".aln"))
			if alTruthy(bytesWriteFile(src, sp, 384)) {
				return xalMachoStageSrcs(alTail(idxs), fvec, srcMap, stageDir, alWrap((outI + 1)), alCons(sp, acc))
			} else {
				return reverse(acc), alCat("Cannot write staged Mach-O source snapshot: ", sp)
			}
		}
	}
}

// Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
// and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
// local
// !caps: (!io !fs !exec !try)
func xalMachoEnsureObj(topoIdxs []int64, fvec []any, orderedHashes XalStrList, srcMap any, compiler []any, tcMode string, cacheDir string) (any, any, any, any) {
	compKey := alAt(compiler, 1)
	dbgP := xalDbgModeP(tcMode)
	cwd := func() any { if alTruthy(dbgP) { return xalDbgCwd() }; return "" }()
	absPaths := func() any { if alTruthy(dbgP) { return xalDbgAbsPaths(cwd, xalMachoIdxField(topoIdxs, fvec, 1, nil), nil) }; return nil }()
	dbgSrcs := func() any { if alTruthy(dbgP) { return reverse(absPaths) }; return nil }()
	okey := func() any { if alTruthy(dbgP) { return xalHash16Multi(alCons("macho-obj-dbg-v1", alCons(compKey, alCons("aarch64-apple-darwin", alCons(tcMode, alCons(cwd, append(absPaths, orderedHashes))))))) }; return xalHash16Multi(alCons("macho-obj-v2", alCons(compKey, alCons("aarch64-apple-darwin", alCons(tcMode, orderedHashes))))) }()
	objPath := xalPathJoin(cacheDir, alCat("macho_", okey, ".o"))
	shaPath := xalPathJoin(cacheDir, alCat("macho_", okey, ".sha256"))
	cObj := xalReadInput(objPath)
	cSha := xalReadInput(shaPath)
	hitP := alAnd(
		stringp(cObj),
		func() any {
			return alAnd(
				stringp(cSha),
				func() any {
					return alAnd(
						xalMachoArm64ValidP(cObj),
						func() any {
							return alEqual(xalSha256Hex(alCat("MACHO-OBJ-V2\n", okey, "\n", cObj)), cSha)
						},
					)
				},
			)
		},
	)
	if alTruthy(hitP) {
		return objPath, cObj, true, nil
	} else {
		snap0 := alAt(compiler, 0)
		compBytes := alVecGetOr(compiler, 7, nil)
		compBin := func() any {
			if (stringp(snap0) && (alLen(snap0) > 0)) {
				return snap0
			} else if stringp(compBytes) {
				return xalEnsureCachedCompilerSnap(cacheDir, compKey, compBytes)
			} else {
				return nil
			}
		}()
		if (compBin == nil) {
			return nil, nil, nil, "Cannot materialize private compiler snapshot for Mach-O build"
		} else {
			tmpTag := alStr(sysTimeNs())
			stageDir := alCat(objPath, ".src.", tmpTag)
			if (!alTruthy(sysMkdir(stageDir))) {
				return nil, nil, nil, alCat("Cannot create private Mach-O source staging directory: ", stageDir)
			} else {
				stagedPaths, serr := xalMachoStageSrcs(topoIdxs, fvec, srcMap, stageDir, 0, nil)
				if alTruthy(serr) {
					xalMachoUnlinkList(stagedPaths)
					xalRmEmptyStage(stageDir)
					return nil, nil, nil, serr
				} else {
					tmpObj := alCat(objPath, ".tmp.", tmpTag)
					singleP := (pairp(stagedPaths) && (alTail(stagedPaths) == nil))
					tmpMan := func() any { if alTruthy(singleP) { return nil }; return alCat(objPath, ".man.", tmpTag) }()
					_wm := func() any { if alTruthy(tmpMan) { return bytesWriteFile(bytesConcat(xalMachoManLines(stagedPaths, nil)), tmpMan, 384) }; return nil }()
					argv := xalMachoObjArgv(
						compBin,
						tcMode,
						func() any { if alTruthy(tmpMan) { return "--aln-manifest" }; return "--file" }(),
						alOr(tmpMan, func() any { return alHead(stagedPaths) }),
						tmpObj,
						cwd,
						dbgSrcs,
					)
					ex := sysExec(argv, "")
					if alTruthy(tmpMan) {
						sysUnlink(tmpMan)
					}
					xalMachoUnlinkList(stagedPaths)
					xalRmEmptyStage(stageDir)
					if (!(alHead(ex) == 0)) {
						sysUnlink(tmpObj)
						return nil, nil, nil, alCat("Mach-O arm64 compile failed: ", nth(2, ex), alHead(alTail(ex)))
					} else {
						bs := xalReadInput(tmpObj)
						if (!alTruthy(xalMachoArm64ValidP(bs))) {
							sysUnlink(tmpObj)
							return nil, nil, nil, "Invalid Mach-O arm64 object emitted"
						} else {
							dig := xalSha256Hex(alCat("MACHO-OBJ-V2\n", okey, "\n", bs))
							tmpSha := alCat(shaPath, ".tmp.", tmpTag)
							chOk := (alHead(sysExec([]any{"/bin/chmod", "0600", tmpObj}, "")) == 0)
							pubOk := alAnd(
								chOk,
								func() any {
									return alAnd(
										bytesWriteFile(dig, tmpSha, 384),
										func() any {
											return alAnd(sysRename(tmpObj, objPath), func() any { return sysRename(tmpSha, shaPath) })
										},
									)
								},
							)
							if alTruthy(pubOk) {
								return objPath, bs, nil, nil
							} else {
								xaTry(
									func() any {
										return sysUnlink(tmpObj)
									},
								)
								xaTry(
									func() any {
										return sysUnlink(tmpSha)
									},
								)
								return nil, nil, nil, alCat("Cannot publish cached Mach-O object: ", objPath)
							}
						}
					}
				}
			}
		}
	}
}

// Human-readable label for a link-plan sidecar path based on its target suffix.
// local
func xalPlanLabel(planP string) string {
	if (stringFind(planP, ".win64-link.json", 0) >= 0) {
		return "Win64 link plan"
	} else if (stringFind(planP, ".ios-link.json", 0) >= 0) {
		return "iOS link plan"
	} else {
		return "Darwin link plan"
	}
}

// Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing.
// local
// !caps: (!fs-ro !exec !try)
func xalMachoPlanSafeErr(planP string, cacheDir string, keyPath any, stagingDir any, compilerLabel string, manifestPath string, userPaths XalStrList) any {
	lbl := xalPlanLabel(planP)
	if alTruthy(xalLstatSymlinkP(planP)) {
		return alCat("Refusing symlinked ", lbl, " output: ", planP)
	} else if alTruthy(func() any {
		st := xalLstatOrErr(planP)
		return alAnd(pairp(st), func() any { return nth(3, st) })
	}()) {
		return alCat(lbl, " output is a directory: ", planP)
	} else {
		calias, cerr := xalOutputCacheAlias(planP, cacheDir, keyPath, nil, stagingDir)
		if alTruthy(cerr) {
			return cerr
		} else if alTruthy(calias) {
			return calias
		} else {
			ialias, ierr := xalOutputInputAlias(planP, alCons(compilerLabel, alCons(manifestPath, userPaths)))
			if alTruthy(ierr) {
				return ierr
			} else if alTruthy(ialias) {
				return alCat(lbl, " output aliases a build input: ", ialias)
			} else {
				return nil
			}
		}
	}
}

// Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
// from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
// local
// !caps: (!io !fs !exec !try)
func xalMachoPublishPair(outPath string, arBytes string, planP string, planJson string, stageInfo any) any {
	lbl := xalPlanLabel(planP)
	haveStage := alAnd(stageInfo, func() any { return alEq(alAt(stageInfo, 0), alSym("stage")) })
	priv := alAnd(stageInfo, func() any { return alEq(alAt(stageInfo, 0), alSym("priv")) })
	stRes := func() any {
		if alTruthy(haveStage) {
			return alCons(alAt(stageInfo, 1), nil)
		} else if alTruthy(priv) {
			return alCons(alAt(stageInfo, 1), nil)
		} else {
			d, e := xalOutputStaging(outPath)
			return alCons(d, e)
		}
	}()
	staging := alHead(stRes)
	serr := alTail(stRes)
	if alTruthy(serr) {
		return serr
	} else {
		odir := func() any { if alTruthy(priv) { return staging }; return xalPathDirname(staging) }()
		ts := alStr(sysTimeNs())
		arTmp := func() any { if alTruthy(priv) { return xalPathJoin(odir, alCat(".tmp_mar_", ts, "_", alSub(xalHash16(outPath), 0, 8))) }; return xalPathJoin(staging, "archive.a") }()
		plTmp := func() any { if alTruthy(priv) { return xalPathJoin(odir, alCat(".tmp_mpl_", ts, "_", alSub(xalHash16(planP), 0, 8))) }; return xalPathJoin(staging, "plan.json") }()
		arDst := xalPathJoin(odir, xalPathBasename(outPath))
		plDst := xalPathJoin(odir, xalPathBasename(planP))
		wAr := xaTry(
			func() any {
				return bytesWriteFile(arBytes, arTmp, 420)
			},
		)
		wPl := func() any {
			if (alEq(alAt(wAr, 0), alSym("ok")) && alTruthy(alAt(wAr, 1))) {
				return xaTry(
					func() any {
						return bytesWriteFile(planJson, plTmp, 420)
					},
				)
			} else {
				return []any{alSym("err"), nil}
			}
		}()
		err := func() any {
			if (!(alEq(alAt(wAr, 0), alSym("ok")) && alTruthy(alAt(wAr, 1)))) {
				return alCat("Cannot write archive: ", outPath)
			} else if (!(alEq(alAt(wPl, 0), alSym("ok")) && alTruthy(alAt(wPl, 1)))) {
				return alCat("Cannot write ", lbl, ": ", planP)
			} else if (!(alTruthy(sysRename(arTmp, arDst)))) {
				return alCat("Cannot publish archive: ", outPath)
			} else if (!(alTruthy(sysRename(plTmp, plDst)))) {
				return alCat("Cannot publish ", lbl, ": ", planP)
			} else {
				return nil
			}
		}()
		if alTruthy(err) {
			xaTry(
				func() any {
					return sysUnlink(arTmp)
				},
			)
			xaTry(
				func() any {
					return sysUnlink(plTmp)
				},
			)
		}
		if (alTruthy(haveStage) || alTruthy(priv)) {
			_ = nil
		} else {
			xalRmEmptyStage(staging)
		}
		return err
	}
}

// True when `p` is an absolute path to a regular executable file accessible via `sys-stat`.
// local
// !caps: (!fs-ro !try)
func xalDarwinExecFileP(p string) bool {
	return (stringp(p) &&
		(alLen(p) > 0) &&
		(alAt(p, 0) == 47) &&
		alTruthy(func() any {
			st := xalStatQuiet(p)
			return (pairp(st) && ((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0)))
		}()))
}

// Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent.
// local
// !caps: (!fs-ro !exec !try)
func xalDarwinFindDsymutil() string {
	ev := xalGetenv("DSYMUTIL")
	if (stringp(ev) && alTruthy(xalDarwinExecFileP(ev))) {
		return ev
	} else if alTruthy(xalDarwinExecFileP("/usr/bin/dsymutil")) {
		return "/usr/bin/dsymutil"
	} else if alTruthy(xalDarwinExecFileP("/opt/llvm/bin/dsymutil")) {
		return "/opt/llvm/bin/dsymutil"
	} else {
		r := sysExec([]any{"/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"}, "")
		o0 := func() any { if (alHead(r) == 0) { return alHead(alTail(r)) }; return "" }()
		n := alLen(o0)
		o := func() any { if ((n > 1) && (alAt(o0, alWrap((n - 1))) == 10)) { return alSub(o0, 0, alWrap((n - 1))) }; return o0 }()
		if alTruthy(xalDarwinExecFileP(o)) {
			return o
		} else {
			return ""
		}
	}
}

// Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely.
// local
// !caps: (!fs !exec !try)
func xalDarwinFinishDsym(dsymutil string, stagedExe string, stagedDsym string, stagedObj string, outDst string) any {
	dsymDst := alCat(outDst, ".dSYM")
	dx := sysExec([]any{dsymutil, "-o", stagedDsym, stagedExe}, "")
	xaTry(
		func() any {
			return sysUnlink(stagedObj)
		},
	)
	if (!(alHead(dx) == 0)) {
		return alCat("dsymutil failed: ", nth(2, dx), alHead(alTail(dx)))
	} else if (xalStatQuiet(stagedDsym) == nil) {
		return alCat("dsymutil did not produce expected bundle: ", dsymDst)
	} else if alTruthy(xalLstatSymlinkP(outDst)) {
		return alCat("Refusing symlinked Darwin output: ", outDst)
	} else if alTruthy(func() any {
		ost := xalLstatOrErr(outDst)
		return alAnd(pairp(ost), func() any { return nth(3, ost) })
	}()) {
		return alCat("Darwin output is a directory: ", outDst)
	} else if alTruthy(xalLstatSymlinkP(dsymDst)) {
		return alCat("Refusing symlinked dSYM output: ", dsymDst)
	} else {
		if pairp(xalLstatOrErr(dsymDst)) {
			xalRmTempDir(dsymDst)
		}
		if (!(alTruthy(sysRename(stagedDsym, dsymDst)))) {
			return alCat("Cannot publish dSYM bundle: ", dsymDst)
		} else if (!(alTruthy(sysRename(stagedExe, outDst)))) {
			xalRmTempDir(dsymDst)
			return alCat("Cannot publish Darwin executable: ", outDst)
		} else {
			return nil
		}
	}
}

// Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`.
// local
// !caps: (!io !fs !exec !try)
func xalDarwinLinkDbg(outPath string, objBytes string, stageInfo any) any {
	dsymOut := alCat(outPath, ".dSYM")
	base := xalPathBasename(outPath)
	dsymutil := xalDarwinFindDsymutil()
	if (alEqual(base, "") || alEqual(base, ".") || alEqual(base, "..")) {
		return alCat("Invalid Darwin output path: ", outPath)
	} else if alTruthy(xalLstatSymlinkP(outPath)) {
		return alCat("Refusing symlinked Darwin output: ", outPath)
	} else if alTruthy(xalLstatSymlinkP(dsymOut)) {
		return alCat("Refusing symlinked dSYM output: ", dsymOut)
	} else if alEqual(dsymutil, "") {
		return "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)"
	} else {
		haveStage := alAnd(stageInfo, func() any { return alEq(alAt(stageInfo, 0), alSym("stage")) })
		stRes := func() any {
			if alTruthy(haveStage) {
				return alCons(alAt(stageInfo, 1), nil)
			} else {
				d, e := xalOutputStaging(outPath)
				return alCons(d, e)
			}
		}()
		staging := alHead(stRes)
		serr := alTail(stRes)
		if alTruthy(serr) {
			return serr
		} else {
			odir := xalPathDirname(staging)
			ts := alStr(sysTimeNs())
			stagedObj := xalPathJoin(staging, alCat(".tmp_mobj_", ts, ".o"))
			stagedExe := xalPathJoin(staging, base)
			stagedDsym := xalPathJoin(staging, alCat(base, ".dSYM"))
			outDst := xalPathJoin(odir, base)
			wObj := xaTry(
				func() any {
					return bytesWriteFile(objBytes, stagedObj, 384)
				},
			)
			err := func() any {
				if (!(alEq(alAt(wObj, 0), alSym("ok")) && alTruthy(alAt(wObj, 1)))) {
					return alCat("Cannot stage Mach-O -g object for Darwin link: ", stagedObj)
				} else {
					lx := sysExec([]any{"clang", "-arch", "arm64", "-Wl,-dead_strip", stagedObj, "-o", stagedExe}, "")
					if (!(alHead(lx) == 0)) {
						return alCat("clang arm64 link failed: ", nth(2, lx), alHead(alTail(lx)))
					} else {
						return xalDarwinFinishDsym(dsymutil, stagedExe, stagedDsym, stagedObj, outDst)
					}
				}
			}()
			if alTruthy(err) {
				xalRmTempDir(staging)
			} else if alTruthy(haveStage) {
				_ = nil
			} else {
				xalRmEmptyStage(staging)
			}
			return err
		}
	}
}

// Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`.
// local
// !caps: (!io !fs !exec !try)
func xalDarwinLinkPlain(outPath string, objPath string, stageInfo any) any {
	base := xalPathBasename(outPath)
	if (alEqual(base, "") || alEqual(base, ".") || alEqual(base, "..")) {
		return alCat("Invalid Darwin output path: ", outPath)
	} else if alTruthy(xalLstatSymlinkP(outPath)) {
		return alCat("Refusing symlinked Darwin output: ", outPath)
	} else {
		haveStage := alAnd(stageInfo, func() any { return alEq(alAt(stageInfo, 0), alSym("stage")) })
		stRes := func() any {
			if alTruthy(haveStage) {
				return alCons(alAt(stageInfo, 1), nil)
			} else {
				d, e := xalOutputStaging(outPath)
				return alCons(d, e)
			}
		}()
		staging := alHead(stRes)
		serr := alTail(stRes)
		if alTruthy(serr) {
			return serr
		} else {
			odir := xalPathDirname(staging)
			stagedExe := xalPathJoin(staging, base)
			outDst := xalPathJoin(odir, base)
			lx := sysExec([]any{"clang", "-arch", "arm64", "-Wl,-dead_strip", objPath, "-o", stagedExe}, "")
			err := func() any {
				if (!(alHead(lx) == 0)) {
					return alCat("clang arm64 link failed: ", nth(2, lx))
				} else if alTruthy(xalLstatSymlinkP(outDst)) {
					return alCat("Refusing symlinked Darwin output: ", outDst)
				} else if (!(alTruthy(sysRename(stagedExe, outDst)))) {
					return alCat("Cannot publish Darwin executable: ", outDst)
				} else {
					return nil
				}
			}()
			if alTruthy(err) {
				xalRmTempDir(staging)
			} else if alTruthy(haveStage) {
				_ = nil
			} else {
				xalRmEmptyStage(staging)
			}
			return err
		}
	}
}

// Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
// Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
// Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
// !caps: (!io !fs !exec !actors !try)
func xalBuildMachoManifest(manifestPath string, outPath string, compiler []any, cacheDir string, wbPair XalIntPair, tTot0 int64) (any, any) {
	nw := func() any { if (alHead(wbPair) <= 0) { return xalDefaultWorkers() }; return alHead(wbPair) }()
	compKey := alAt(compiler, 1)
	compilerLabel := alAt(compiler, 2)
	keyPath := alVecGetOr(compiler, 5, nil)
	stagingDir := alVecGetOr(compiler, 6, nil)
	stageInfo := alVecGetOr(compiler, 8, nil)
	preUpaths := alVecGetOr(compiler, 9, nil)
	tcMode := alVecGetOr(compiler, 10, "")
	dbgP := xalDbgModeP(tcMode)
	acrM := xalAcrModeOf(tcMode)
	tScan0 := sysTimeNs()
	if (!(alEqual(acrM, ""))) {
		return xalFailStaged(
			stageInfo,
			"--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link",
		)
	} else {
		userPaths, merr := func() any { if alTruthy(preUpaths) { return alValues(preUpaths, nil) }; return xalReadManifest(manifestPath) }()
		if alTruthy(merr) {
			return xalFailStaged(stageInfo, merr)
		} else {
			isArOut := ((alLen(outPath) >= 2) &&
				alEqual(alSub(outPath, alWrap((alLen(outPath) - 2)), alLen(outPath)), ".a"))
			useDarwinLd := alAnd(xalHostDarwinP(), func() any { return (!alTruthy(isArOut)) })
			planP := alCat(outPath, ".darwin-link.json")
			planErr := func() any {
				if alTruthy(useDarwinLd) {
					return nil
				} else {
					return xalMachoPlanSafeErr(
						planP,
						cacheDir,
						keyPath,
						stagingDir,
						compilerLabel,
						manifestPath,
						userPaths,
					)
				}
			}()
			if alTruthy(planErr) {
				return xalFailStaged(stageInfo, planErr)
			} else {
				fstats, srcMap, ferr := xalHashAllSourcesWithSrcs(userPaths, nw)
				if alTruthy(ferr) {
					return xalFailStaged(stageInfo, ferr)
				} else {
					fvec := alApply(vec, fstats)
					nUser := alLen(fvec)
					metas, modOwner, parseHits, parseMisses := xalMachoLoadMetasLoop(0, nUser, fvec, srcMap, compKey, cacheDir, nil, map[any]any{}, 0, 0)
					scanNs := alWrap((sysTimeNs() - tScan0))
					tComp0 := sysTimeNs()
					topoIdxs := xalMachoTopoAll(0, nUser, metas, modOwner, map[any]any{}, nil)
					ordHashes := xalMachoIdxField(topoIdxs, fvec, 4, nil)
					objPath, objBytes, objHit, oerr := xalMachoEnsureObj(topoIdxs, fvec, ordHashes, srcMap, compiler, tcMode, cacheDir)
					if alTruthy(oerr) {
						return xalFailStaged(stageInfo, oerr)
					} else {
						compNs := alWrap((sysTimeNs() - tComp0))
						tLnk0 := sysTimeNs()
						linkErr := func() any {
							if (alTruthy(useDarwinLd) && alTruthy(dbgP)) {
								return xalDarwinLinkDbg(outPath, objBytes, stageInfo)
							} else if alTruthy(useDarwinLd) {
								return xalDarwinLinkPlain(outPath, objPath, stageInfo)
							} else {
								arBytes := xalBsdArPack("app.o", objBytes)
								planJson := xalMachoLinkPlanJson(outPath, objPath, parseHits, parseMisses, objHit, dbgP)
								return xalMachoPublishPair(outPath, arBytes, planP, planJson, stageInfo)
							}
						}()
						if alTruthy(linkErr) {
							return xalFailStaged(stageInfo, linkErr)
						} else {
							lnkNs := alWrap((sysTimeNs() - tLnk0))
							totNs := alWrap((sysTimeNs() - tTot0))
							outBs := alOr(xalReadInput(outPath), func() any { return "" })
							outSz := alLen(outBs)
							xalCleanupStageInfo(stageInfo)
							return []any{
								outPath,
								manifestPath,
								compilerLabel,
								cacheDir,
								nUser,
								nUser,
								nil,
								parseHits,
								parseMisses,
								parseHits,
								parseMisses,
								objHit,
								nil,
								alWrap(alDiv(alWrap((scanNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((compNs + 50000)), 100000)),
								0,
								alWrap(alDiv(alWrap((lnkNs + 50000)), 100000)),
								alWrap(alDiv(alWrap((totNs + 50000)), 100000)),
								outSz,
								alLen(objBytes),
								0,
								0,
								0,
								0,
								0,
								"aarch64-apple-darwin",
								func() any { if alTruthy(useDarwinLd) { return "" }; return planP }(),
							}, nil
						}
					}
				}
			}
		}
	}
}

