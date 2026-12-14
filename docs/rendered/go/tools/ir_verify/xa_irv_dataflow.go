// [Alien pure view (go) | 186 fns, 0 structs | 0 effectful]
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

// Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
// unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
func xavFpBaseEa(base int64, rsp int64, framed bool, fpm XaiFpMap) any {
	if (base == 4) {
		return rsp
	} else if (base == 5) {
		if alTruthy(framed) {
			return -8
		} else {
			return alSym("raw")
		}
	} else if (alLen(fpm) == 0) {
		return nil
	} else {
		return alMapGetOr(fpm, base, nil)
	}
}

// 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
// every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
func xavFpMask(fpm XaiFpMap) int64 {
	if alTruthy(xavFpmBareP(fpm)) {
		return 48
	} else {
		return xavFpMaskLoop(fpm, 0, 48)
	}
}

// Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived.
func xavFpMaskLoop(fpm XaiFpMap, r int64, acc int64) int64 {
	if (r >= 16) {
		return acc
	} else {
		return xavFpMaskLoop(
			fpm,
			alWrap((r + 1)),
			func() any { if alHas(fpm, r) { return (acc | xavBitm(r)) }; return acc }(),
		)
	}
}

// Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping.
func xavFpmDelReg(fpm XaiFpMap, r int64) XaiFpMap {
	if alTruthy(xavFpmBareP(fpm)) {
		return fpm
	} else {
		f1 := func() any { if alHas(fpm, r) { return alDel(fpm, r) }; return fpm }()
		if alHas(f1, alWrap((r + 16))) {
			return alNarrow[XaiFpMap](alDel(f1, alWrap((r + 16))))
		} else {
			return f1
		}
	}
}

// Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
// catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
func xavFpmDelMaskLoop(fpm XaiFpMap, mask int64, r int64) XaiFpMap {
	if ((mask == 0) || (r >= 16) || (alLen(fpm) == 0)) {
		return fpm
	} else if ((mask & 1) == 0) {
		return xavFpmDelMaskLoop(fpm, alShr(mask, 1), alWrap((r + 1)))
	} else {
		f1 := func() any { if alHas(fpm, r) { return alDel(fpm, r) }; return fpm }()
		f2 := func() any { if alHas(f1, alWrap((r + 16))) { return alDel(f1, alWrap((r + 16))) }; return f1 }()
		return xavFpmDelMaskLoop(f2, alShr(mask, 1), alWrap((r + 1)))
	}
}

// Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
// set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
func xavFpmDelMask(fpm XaiFpMap, mask int64) XaiFpMap {
	if ((mask == 0) || alTruthy(xavFpmBareP(fpm))) {
		return fpm
	} else {
		retRdiFp := (!((mask & 65536) == 0))
		be := func() any { if alTruthy(retRdiFp) { return alMapGetOr(fpm, 7, nil) }; return nil }()
		f1 := xavFpmDelMaskLoop(fpm, (mask & 65535), 0)
		if (alTruthy(retRdiFp) && (!(be == nil))) {
			return alNarrow[XaiFpMap](alPut(f1, 0, be))
		} else {
			return f1
		}
	}
}

// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
// any catch-record provenance it carried.
func xavFpmTaintMask(fpm XaiFpMap, mask int64, r int64) XaiFpMap {
	if (r >= 16) {
		return fpm
	} else if (((mask & xavBitm(r)) == 0) || (r == 4) || (r == 5)) {
		return xavFpmTaintMask(fpm, mask, alWrap((r + 1)))
	} else {
		return xavFpmTaintMask(
			alPut(func() any { if alHas(fpm, alWrap((r + 16))) { return alDel(fpm, alWrap((r + 16))) }; return fpm }(), r, alSym("raw")),
			mask,
			alWrap((r + 1)),
		)
	}
}

// Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
// `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
// offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
// record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
func xavFpmTcProv(fpm XaiFpMap, r int64) any {
	if alTruthy(xavFpmBareP(fpm)) {
		return nil
	} else {
		return alMapGetOr(fpm, alWrap((r + 16)), nil)
	}
}

// Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
// offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
// exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
func xavFpmTcKind(fpm XaiFpMap, r int64) any {
	if alTruthy(xavFpmBareP(fpm)) {
		return nil
	} else {
		p := alMapGetOr(fpm, alWrap((r + 16)), nil)
		if (pairp(p) && alEqual(alTail(p), 0)) {
			return alHead(p)
		} else {
			return nil
		}
	}
}

// Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
// free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
func xavTcCanon(p any) any {
	if (pairp(p) && (!numberp(alTail(p)))) {
		return alSym("raw")
	} else {
		return p
	}
}

// TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
// `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
// non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
// record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
// offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
// 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
// through nor become gs:[208].
func xavTcCanonFpm(fpm XaiFpMap, p any) any {
	cf := alMapGetOr(fpm, 32, nil)
	if (!pairp(p)) {
		return p
	} else if (alEq(alHead(p), alSym("ctop")) && alEqual(alTail(p), 32)) {
		if alEq(cf, alSym("cnonempty")) {
			return alCons(alSym("cslot"), 0)
		} else {
			return alSym("raw")
		}
	} else if (alEq(cf, alSym("cempty")) && alEq(alHead(p), alSym("tcb")) && alEqual(alTail(p), 8704)) {
		return alCons(alSym("cslot"), 0)
	} else {
		return p
	}
}

// Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
// current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
// record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
// 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
// is kept: every verified function leaves gs:[208] as it found it.
func xavFpmDropCatchFacts(fpm XaiFpMap) XaiFpMap {
	f1 := func() any { if alHas(fpm, 32) { return alDel(fpm, 32) }; return fpm }()
	f2 := func() any { if alHas(f1, 33) { return alDel(f1, 33) }; return f1 }()
	if alHas(f2, 34) {
		return alNarrow[XaiFpMap](alDel(f2, 34))
	} else {
		return f2
	}
}

// Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
// or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
func xavTcProvAdd(p any, imm any) any {
	if (p == nil) {
		return nil
	} else if pairp(p) {
		return xavTcCanon(alCons(alHead(p), xavFpmAddOff(alTail(p), imm)))
	} else {
		return alSym("raw")
	}
}

// Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
// only included, widens to 'raw.
func xavTcJoin(a any, b any) any {
	if ((a == nil) && (b == nil)) {
		return nil
	} else if alEqual(a, b) {
		return a
	} else {
		return alSym("raw")
	}
}

// True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`).
func xavTcAnyP(fpm XaiFpMap, mask int64, r int64) bool {
	if ((r >= 16) || (alShr(mask, r) == 0) || alTruthy(xavFpmBareP(fpm))) {
		return nil
	} else if ((!((mask & xavBit(r)) == 0)) && alHas(fpm, alWrap((r + 16)))) {
		return true
	} else {
		return xavTcAnyP(fpm, mask, alWrap((r + 1)))
	}
}

// Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw).
func xavFpmTcTaintMask(fpm XaiFpMap, mask int64, r int64) XaiFpMap {
	if (r >= 16) {
		return fpm
	} else if (((mask & xavBit(r)) == 0) || (r == 4) || (r == 5)) {
		return xavFpmTcTaintMask(fpm, mask, alWrap((r + 1)))
	} else {
		return xavFpmTcTaintMask(alPut(fpm, alWrap((r + 16)), alSym("raw")), mask, alWrap((r + 1)))
	}
}

// True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
// fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
// (TC pointers) and saved rbp/rsp words.
// local
func xavTcCatchStackOverlapP(off int64, w int64) bool {
	end := alWrap((off + w))
	return (((off < 63392) && (end > 8704)) || ((off < 69632) && (end > 66624)))
}

// Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
// holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
// audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
// gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
// cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
// gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
// chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
// unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
// outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
func xavTcCleanP(off int64, w int64) bool {
	end := alWrap((off + w))
	return (((off >= 16) && (end <= 24)) ||
		((off >= 32) && (end <= 40)) ||
		((off >= 40) && (end <= 48)) ||
		((off >= 56) && (end <= 64)) ||
		((off >= 200) && (end <= 208)) ||
		((off >= 216) && (end <= 224)) ||
		((off >= 232) && (end <= 264)) ||
		((off >= 320) && (end <= 336)) ||
		((off >= 512) && (end <= 8704)) ||
		((off >= 65480) && (end <= 65504)) ||
		((off >= 69744) && (end <= 69800)) ||
		((off >= 70016) && (end <= 70032)))
}

// Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
// 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
// (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
// bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
// is nil.
func xavTcLoadTaint(p any, disp any, w int64) int64 {
	if (p == nil) {
		return 0
	} else if ((!pairp(p)) ||
		(!numberp(alTail(p))) ||
		(!(numberp(disp) && (disp >= -1000000000) && (disp <= 1000000000)))) {
		return 3
	} else {
		e := alWrap((alTail(p) + disp))
		end := alWrap((e + w))
		if alEq(alHead(p), alSym("tcb")) {
			if alTruthy(xavTcCleanP(e, w)) {
				return 0
			} else {
				return 3
			}
		} else if ((e < 0) || (end > 32)) {
			return 3
		} else {
			return (func() any { if (e < 8) { return 1 }; return 0 }() | func() any { if ((e < 24) && (end > 8)) { return 2 }; return 0 }())
		}
	}
}

// True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
// base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
// local
func xavFpmTcStackLoadP(fpm XaiFpMap, base int64, disp any, w int64) bool {
	return (!((xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w) & 2) == 0))
}

// True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1).
// local
func xavFpmTcPtrLoadP(fpm XaiFpMap, base int64, disp any, w int64) bool {
	return (!((xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w) & 1) == 0))
}

// Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
// a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
// local
func xavFpmLoadDst(f0 XaiFpMap, fpm XaiFpMap, d int64, base int64, disp any, w int64) XaiFpMap {
	tm := xavTcLoadTaint(xavFpmTcProv(fpm, base), disp, w)
	f1 := func() any { if ((tm & 2) == 0) { return f0 }; return alPut(f0, d, alSym("raw")) }()
	if ((tm & 1) == 0) {
		return f1
	} else {
		return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), alSym("raw")))
	}
}

// TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
// plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
func xavTcGsLoadProv(off any, w int64) any {
	if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
		return alSym("raw")
	} else if ((off == 0) && (w == 8)) {
		return alCons(alSym("tcb"), 0)
	} else if ((off == 208) && (w == 8)) {
		return alCons(alSym("ctop"), 0)
	} else if alTruthy(xavTcCleanP(off, w)) {
		return nil
	} else {
		return alSym("raw")
	}
}

// True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
// unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
func xavTcGsStackLoadP(off any, w int64) bool {
	if (!(numberp(off) && (off >= -1000000000) && (off <= 1000000000))) {
		return true
	} else if ((w == 8) && ((off == 0) || (off == 208))) {
		return nil
	} else {
		return (!(alTruthy(xavTcCleanP(off, w))))
	}
}

// Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base.
func xavFpmAddOff(baseEa any, imm any) any {
	if (numberp(baseEa) &&
		numberp(imm) &&
		(baseEa >= -1000000000) &&
		(baseEa <= 1000000000) &&
		(imm >= -1000000000) &&
		(imm <= 1000000000)) {
		return alWrap((baseEa + imm))
	} else {
		return alSym("raw")
	}
}

// Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
// or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
// offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
// joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
// 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
// 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
// intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
// shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
// nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
func xavStepFpmCore(ins []any, rsp int64, framed bool, fpm XaiFpMap, rmask int64, wmask int64) XaiFpMap {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 9, 59:
		return fpm
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		if ((d == 4) || (d == 5)) {
			return xavFpmDelMask(fpm, wmask)
		} else {
			src := xavFpBaseEa(s, rsp, framed, fpm)
			tp := xavFpmTcProv(fpm, s)
			f0 := xavFpmDelReg(fpm, d)
			f1 := func() any { if (src == nil) { return f0 }; return alPut(f0, d, src) }()
			if (tp == nil) {
				return f1
			} else {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), tp))
			}
		}
	case 14:
		d := xavI1(ins)
		base := xavI2(ins)
		disp := xavI3(ins)
		if ((d == 4) || (d == 5)) {
			return xavFpmDelMask(fpm, wmask)
		} else {
			be := xavFpBaseEa(base, rsp, framed, fpm)
			tp := xavTcCanonFpm(fpm, xavTcProvAdd(xavFpmTcProv(fpm, base), disp))
			f0 := xavFpmDelReg(fpm, d)
			f1 := func() any { if (be == nil) { return f0 }; return alPut(f0, d, xavFpmAddOff(be, disp)) }()
			if (tp == nil) {
				return f1
			} else {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), tp))
			}
		}
	case 11, 12:
		d := xavI1(ins)
		imm := xavI2(ins)
		delta := func() any {
			if (op == 11) {
				return imm
			} else if (numberp(imm) && (imm >= -1000000000) && (imm <= 1000000000)) {
				return alWrap((0 - imm))
			} else {
				return alSym("raw")
			}
		}()
		if ((d == 4) || (d == 5)) {
			return xavFpmDelMask(fpm, wmask)
		} else {
			tp := xavTcCanonFpm(fpm, xavTcProvAdd(xavFpmTcProv(fpm, d), delta))
			f0 := xavFpmDelReg(fpm, d)
			f1 := func() any { if alHas(fpm, d) { return alPut(f0, d, xavFpmAddOff(alGet(fpm, d), delta)) }; return f0 }()
			if (tp == nil) {
				return f1
			} else {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), tp))
			}
		}
	case 76:
		d := xavI2(ins)
		s := xavI3(ins)
		if ((d == 4) || (d == 5)) {
			return xavFpmDelMask(fpm, wmask)
		} else {
			da := func() any { if alHas(fpm, d) { return alGet(fpm, d) }; return nil }()
			sa := xavFpBaseEa(s, rsp, framed, fpm)
			tp := xavTcJoin(xavFpmTcProv(fpm, d), xavFpmTcProv(fpm, s))
			f0 := xavFpmDelReg(fpm, d)
			f1 := func() any {
				if ((da == nil) && (sa == nil)) {
					return f0
				} else if alEqual(da, sa) {
					return alPut(f0, d, da)
				} else {
					return alPut(f0, d, alSym("raw"))
				}
			}()
			if (tp == nil) {
				return f1
			} else {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), tp))
			}
		}
	case 148:
		d := xavI1(ins)
		if ((d == 4) || (d == 5)) {
			return xavFpmDelMask(fpm, wmask)
		} else {
			f0 := xavFpmDelReg(fpm, d)
			f1 := func() any {
				if ((!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) == nil)) ||
					(!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) == nil))) {
					return alPut(f0, d, alSym("raw"))
				} else {
					return f0
				}
			}()
			if ((!(xavFpmTcProv(fpm, xavI2(ins)) == nil)) || (!(xavFpmTcProv(fpm, xavI3(ins)) == nil))) {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), alSym("raw")))
			} else {
				return f1
			}
		}
	case 70:
		d := xavI1(ins)
		off := xavI2(ins)
		f0 := xavFpmDelReg(fpm, xavI1(ins))
		if ((d == 4) || (d == 5)) {
			return f0
		} else {
			f1 := func() any { if alTruthy(xavTcGsStackLoadP(off, 8)) { return alPut(f0, d, alSym("raw")) }; return f0 }()
			tp := xavTcGsLoadProv(off, 8)
			if (tp == nil) {
				return f1
			} else {
				return alNarrow[XaiFpMap](alPut(f1, alWrap((d + 16)), tp))
			}
		}
	case 2:
		d := xavI1(ins)
		base := xavI2(ins)
		disp := xavI3(ins)
		f0 := xavFpmDelReg(fpm, xavI1(ins))
		if ((d == 4) || (d == 5)) {
			return f0
		} else if (alEq(xavFpmTcKind(fpm, base), alSym("ctop")) && alEqual(disp, 0)) {
			return alNarrow[XaiFpMap](alPut(f0, alWrap((d + 16)), alCons(alSym("cprev"), 0)))
		} else {
			return xavFpmLoadDst(f0, fpm, d, base, disp, 8)
		}
	case 38, 135, 143, 245:
		d := xavI1(ins)
		w := func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case 38:
				return 1
			case 143, 245:
				return 2
			default:
				return 4
			}
		}()
		f0 := xavFpmDelReg(fpm, xavI1(ins))
		if ((d == 4) || (d == 5)) {
			return f0
		} else {
			return xavFpmLoadDst(f0, fpm, d, xavI2(ins), xavI3(ins), w)
		}
	case 261:
		d := xavI1(ins)
		f0 := xavFpmDelReg(fpm, xavI1(ins))
		if ((d == 4) || (d == 5) || (xavFpmTcProv(fpm, xavI2(ins)) == nil)) {
			return f0
		} else {
			return alNarrow[XaiFpMap](alPut(alPut(f0, d, alSym("raw")), alWrap((d + 16)), alSym("raw")))
		}
	case 40, 42, 44, 187, 120, 246, 247:
		d := xavI1(ins)
		f0 := xavFpmDelReg(fpm, xavI1(ins))
		if ((d == 4) ||
			(d == 5) ||
			((xavFpmTcProv(fpm, xavI2(ins)) == nil) && (xavFpmTcProv(fpm, xavI3(ins)) == nil))) {
			return f0
		} else {
			return alNarrow[XaiFpMap](alPut(alPut(f0, d, alSym("raw")), alWrap((d + 16)), alSym("raw")))
		}
	case 72, 73:
		d := xavI3(ins)
		f0 := xavFpmDelReg(fpm, xavI3(ins))
		if ((d == 4) || (d == 5)) {
			return f0
		} else {
			return xavFpmLoadDst(f0, fpm, d, xavI1(ins), xavI2(ins), 8)
		}
	case 74:
		f0 := xavFpmDelReg(fpm, 0)
		tm := xavTcLoadTaint(xavFpmTcProv(fpm, xavI1(ins)), xavI2(ins), 8)
		f1 := func() any { if (alHas(fpm, 0) || (!((tm & 2) == 0))) { return alPut(f0, 0, alSym("raw")) }; return f0 }()
		if (alHas(fpm, 16) || (!((tm & 1) == 0))) {
			return alNarrow[XaiFpMap](alPut(f1, 16, alSym("raw")))
		} else {
			return f1
		}
	case 4, 15, 16, 80, 93:
		return xavFpmDelReg(fpm, xavI1(ins))
	default:
		if (wmask == 0) {
			return fpm
		} else {
			zeroP := (((op == 24) || (op == 27) || (op == 163)) && alEqual(xavI1(ins), xavI2(ins)))
			f0 := func() any { if ((!alTruthy(zeroP)) && (!((rmask & xavFpMask(fpm)) == 0))) { return xavFpmTaintMask(fpm, wmask, 0) }; return xavFpmDelMask(fpm, wmask) }()
			if ((!alTruthy(zeroP)) && alTruthy(xavTcAnyP(fpm, rmask, 0))) {
				return xavFpmTcTaintMask(f0, wmask, 0)
			} else {
				return f0
			}
		}
	}
}

// Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
// at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
func xavStepFpm(ins []any, rsp int64, framed bool, fpm XaiFpMap, rmask int64, wmask int64) XaiFpMap {
	op := alHead(ins)
	return xavStepFpmCore(
		ins,
		rsp,
		framed,
		func() any {
			if ((op == 9) ||
				(op == 59) ||
				(op == 53) ||
				(((op == 71) || (op == 150)) &&
					alTruthy(func() any {
						off := nth(1, ins)
						return ((!numberp(off)) || ((off < 216) && (off > 200)))
					}()))) {
				return xavFpmCatchChanged(fpm)
			} else {
				return fpm
			}
		}(),
		rmask,
		wmask,
	)
}

// State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
// still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
// unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
func xavFpmCatchChanged(fpm XaiFpMap) XaiFpMap {
	f0 := func() any { if alHas(fpm, 42) { return alDel(fpm, 42) }; return fpm }()
	if alTruthy(xavFpmBareP(f0)) {
		return f0
	} else {
		return xavFpmCatchChangedLoop(xavFpmDropCatchFacts(f0), 0)
	}
}

// Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw.
func xavFpmCatchChangedLoop(fpm XaiFpMap, r int64) XaiFpMap {
	if (r >= 16) {
		return fpm
	} else {
		p := alMapGetOr(fpm, alWrap((r + 16)), nil)
		return xavFpmCatchChangedLoop(
			func() any { if (pairp(p) && (!(alEq(alHead(p), alSym("tcb"))))) { return alPut(fpm, alWrap((r + 16)), alSym("raw")) }; return fpm }(),
			alWrap((r + 1)),
		)
	}
}

// Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
// non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
func xavFpmUs(fpm XaiFpMap) any {
	if (alLen(fpm) == 0) {
		return nil
	} else {
		return alMapGetOr(fpm, 40, nil)
	}
}

// `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty.
func xavFpmUsPut(fpm XaiFpMap, u any) XaiFpMap {
	if (!(u == nil)) {
		return alNarrow[XaiFpMap](alPut(fpm, 40, u))
	} else if alHas(fpm, 40) {
		return alNarrow[XaiFpMap](alDel(fpm, 40))
	} else {
		return fpm
	}
}

// True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
// GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
func xavFpmBareP(fpm XaiFpMap) bool {
	n := alLen(fpm)
	if (n == 0) {
		return true
	} else if (n > 3) {
		return nil
	} else {
		return (n == alWrap((func() any { if alHas(fpm, 40) { return 1 }; return 0 }() + alWrap((func() any { if alHas(fpm, 41) { return 1 }; return 0 }() + func() any { if alHas(fpm, 42) { return 1 }; return 0 }())))))
	}
}

// Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point.
func xavFpmNz(fpm XaiFpMap) int64 {
	if (alLen(fpm) == 0) {
		return 0
	} else {
		return alNarrow[int64](alMapGetOr(fpm, 42, 0))
	}
}

// `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0.
func xavFpmNzPut(fpm XaiFpMap, nz int64) XaiFpMap {
	if (!(nz == 0)) {
		return alNarrow[XaiFpMap](alPut(fpm, 42, nz))
	} else if alHas(fpm, 42) {
		return alNarrow[XaiFpMap](alDel(fpm, 42))
	} else {
		return fpm
	}
}

// Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty.
func xavFpmHp(fpm XaiFpMap) any {
	if (alLen(fpm) == 0) {
		return nil
	} else {
		return alMapGetOr(fpm, 41, nil)
	}
}

// `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty.
func xavFpmHpPut(fpm XaiFpMap, hp any) XaiFpMap {
	if ((hp == nil) ||
		((nth(0, hp) == 0) &&
			(nth(1, hp) == 0) &&
			(nth(2, hp) == 0) &&
			(nth(3, hp) == 0) &&
			(nth(4, hp) == nil))) {
		if alHas(fpm, 41) {
			return alNarrow[XaiFpMap](alDel(fpm, 41))
		} else {
			return fpm
		}
	} else {
		return alNarrow[XaiFpMap](alPut(fpm, 41, hp))
	}
}

// Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1.
// local
func xavHpPreGet(pre any, r int64) int64 {
	if (pre == nil) {
		return -1
	} else if (alHead(alHead(pre)) == r) {
		return alTail(alHead(pre))
	} else if (alHead(alHead(pre)) > r) {
		return -1
	} else {
		return xavHpPreGet(alTail(pre), r)
	}
}

// Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`.
// local
func xavHpPrePut(pre any, r int64, d int64, acc any) any {
	if (pre == nil) {
		return xavUsRevapp(acc, []any{alCons(r, d)})
	} else if (alHead(alHead(pre)) == r) {
		return xavUsRevapp(acc, alCons(alCons(r, d), alTail(pre)))
	} else if (alHead(alHead(pre)) > r) {
		return xavUsRevapp(acc, alCons(alCons(r, d), pre))
	} else {
		return xavHpPrePut(alTail(pre), r, d, alCons(alHead(pre), acc))
	}
}

// Remove every register in `wmask` from ascending `hp-pre` alist `pre`.
// local
func xavHpPreDelMask(pre any, wmask int64, acc any) any {
	if (pre == nil) {
		return xavUsRevapp(acc, nil)
	} else if (!((wmask & xavBit(alHead(alHead(pre)))) == 0)) {
		return xavHpPreDelMask(alTail(pre), wmask, acc)
	} else {
		return xavHpPreDelMask(alTail(pre), wmask, alCons(alHead(pre), acc))
	}
}

// Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`.
// local
func xavHpPreInter(a any, b any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return xavUsRevapp(acc, nil)
	} else if (alHead(alHead(a)) < alHead(alHead(b))) {
		return xavHpPreInter(alTail(a), b, acc)
	} else if (alHead(alHead(a)) > alHead(alHead(b))) {
		return xavHpPreInter(a, alTail(b), acc)
	} else if (alTail(alHead(a)) == alTail(alHead(b))) {
		return xavHpPreInter(alTail(a), alTail(b), alCons(alHead(a), acc))
	} else {
		return xavHpPreInter(alTail(a), alTail(b), acc)
	}
}

// Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`.
func xavHpJoin(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(a, b) {
		return a
	} else {
		r1 := nth(0, a)
		r2 := nth(0, b)
		g1 := nth(1, a)
		g2 := nth(1, b)
		k1 := nth(2, a)
		k2 := nth(2, b)
		rem := func() any { if (r1 < r2) { return r1 }; return r2 }()
		g := func() any { if (g1 < g2) { return g1 }; return g2 }()
		rk := func() any { if (k1 == k2) { return k1 }; return 0 }()
		hc := (nth(3, a) & nth(3, b))
		pre := xavHpPreInter(nth(4, a), nth(4, b), nil)
		if ((rem == 0) && (g == 0) && (rk == 0) && (hc == 0) && (pre == nil)) {
			return nil
		} else {
			return []any{rem, g, rk, hc, pre}
		}
	}
}

// True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
// (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
func xavAmirHpR12OkP(ins []any, fpm XaiFpMap, r12b int64) bool {
	op := alHead(ins)
	hp := xavFpmHp(fpm)
	rem := func() any { if (hp == nil) { return 0 }; return nth(0, hp) }()
	grant := func() any { if (hp == nil) { return 0 }; return nth(1, hp) }()
	hc := func() any { if (hp == nil) { return 0 }; return nth(3, hp) }()
	if ((op == 11) && (xavI1(ins) == 12)) {
		step := xavI2(ins)
		return (alTruthy(fixnump(step)) && (step > 0) && ((step & 7) == 0) && (step <= rem))
	} else if ((op == 14) && (xavI1(ins) == 12)) {
		base := xavI2(ins)
		step := xavI3(ins)
		return (alTruthy(fixnump(step)) &&
			(step > 0) &&
			((step & 7) == 0) &&
			(((base == 0) && (grant > 0) && (step <= grant)) || ((base == 12) && (step <= rem))))
	} else if ((op == 1) && (xavI1(ins) == 12)) {
		src := xavI2(ins)
		return (alTruthy(fixnump(src)) &&
			(src >= 0) &&
			(src < 16) &&
			(!((r12b & xavBit(src)) == 0)) &&
			(!((hc & xavBit(src)) == 0)))
	} else {
		return nil
	}
}

// Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
// onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
func xavAmirHpStep(ins []any, op int64, wmask int64, r12BorrowedP bool, fpm XaiFpMap, fpmOut XaiFpMap) XaiFpMap {
	if alTruthy(r12BorrowedP) {
		if (alEq(fpmOut, fpm) && (xavFpmHp(fpm) == nil)) {
			return fpmOut
		} else {
			return xavFpmHpPut(fpmOut, nil)
		}
	} else {
		hp := xavFpmHp(fpm)
		if ((hp == nil) && (!((op == 4) || (op == 14) || (op == 1)))) {
			if alEq(fpmOut, fpm) {
				return fpmOut
			} else {
				return xavFpmHpPut(fpmOut, nil)
			}
		} else {
			rem := func() any { if (hp == nil) { return 0 }; return nth(0, hp) }()
			grant := func() any { if (hp == nil) { return 0 }; return nth(1, hp) }()
			rk := func() any { if (hp == nil) { return 0 }; return nth(2, hp) }()
			hc := func() any { if (hp == nil) { return 0 }; return nth(3, hp) }()
			pre := func() any { if (hp == nil) { return nil }; return nth(4, hp) }()
			rk1 := func() any {
				if ((op == 4) && (xavI1(ins) == 7)) {
					k := xavI2(ins)
					if (alTruthy(fixnump(k)) && (k > 0) && ((k & 7) == 0)) {
						return k
					} else {
						return 0
					}
				} else if (!((wmask & 128) == 0)) {
					return 0
				} else {
					return rk
				}
			}()
			if (!((wmask & 8192) == 0)) {
				if ((hp == nil) && (rk1 == 0) && alEq(fpmOut, fpm)) {
					return fpmOut
				} else {
					return xavFpmHpPut(fpmOut, []any{0, 0, rk1, 0, nil})
				}
			} else if (!((wmask & 4096) == 0)) {
				rem1 := func() any {
					if ((op == 11) && (xavI1(ins) == 12) && alTruthy(fixnump(xavI2(ins))) && (rem >= xavI2(ins))) {
						return alWrap((rem - xavI2(ins)))
					} else if ((op == 14) &&
						(xavI1(ins) == 12) &&
						(xavI2(ins) == 0) &&
						alTruthy(fixnump(xavI3(ins))) &&
						(grant >= xavI3(ins))) {
						return alWrap((grant - xavI3(ins)))
					} else if ((op == 14) &&
						(xavI1(ins) == 12) &&
						(xavI2(ins) == 12) &&
						alTruthy(fixnump(xavI3(ins))) &&
						(rem >= xavI3(ins))) {
						return alWrap((rem - xavI3(ins)))
					} else {
						return 0
					}
				}()
				if ((hp == nil) && (rem1 == 0) && (rk1 == 0) && alEq(fpmOut, fpm)) {
					return fpmOut
				} else {
					return xavFpmHpPut(fpmOut, []any{rem1, 0, rk1, 0, nil})
				}
			} else {
				grant1 := func() any { if ((wmask & 1) == 0) { return grant }; return 0 }()
				hc1 := (hc & ((wmask ^ 65535) & 65535))
				pre0 := func() any { if (pre == nil) { return nil }; return xavHpPreDelMask(pre, wmask, nil) }()
				pre1 := func() any {
					if ((op == 14) &&
						(!(xavI1(ins) == 12)) &&
						alTruthy(fixnump(xavI3(ins))) &&
						(xavI3(ins) > 0) &&
						((xavI3(ins) & 7) == 0)) {
						b := xavI2(ins)
						if (b == 12) {
							return xavHpPrePut(pre0, xavI1(ins), xavI3(ins), nil)
						} else if (xavHpPreGet(pre, b) >= 0) {
							return xavHpPrePut(pre0, xavI1(ins), alWrap((xavHpPreGet(pre, b) + xavI3(ins))), nil)
						} else {
							return pre0
						}
					} else if ((op == 11) &&
						(!(xavI1(ins) == 12)) &&
						alTruthy(fixnump(xavI2(ins))) &&
						(xavI2(ins) > 0) &&
						((xavI2(ins) & 7) == 0) &&
						(xavHpPreGet(pre, xavI1(ins)) >= 0)) {
						return xavHpPrePut(pre0, xavI1(ins), alWrap((xavHpPreGet(pre, xavI1(ins)) + xavI2(ins))), nil)
					} else if ((op == 1) && (!(xavI1(ins) == 12))) {
						s := xavI2(ins)
						if (s == 12) {
							return xavHpPrePut(pre0, xavI1(ins), 0, nil)
						} else if (xavHpPreGet(pre, s) >= 0) {
							return xavHpPrePut(pre0, xavI1(ins), xavHpPreGet(pre, s), nil)
						} else {
							return pre0
						}
					} else {
						return pre0
					}
				}()
				if (alEq(fpmOut, fpm) && (grant1 == grant) && (rk1 == rk) && (hc1 == hc) && alEq(pre1, pre)) {
					return fpmOut
				} else if ((rem == 0) && (grant1 == 0) && (rk1 == 0) && (hc1 == 0) && (pre1 == nil)) {
					if ((hp == nil) && alEq(fpmOut, fpm)) {
						return fpmOut
					} else {
						return xavFpmHpPut(fpmOut, nil)
					}
				} else {
					return xavFpmHpPut(fpmOut, []any{rem, grant1, rk1, hc1, pre1})
				}
			}
		}
	}
}

// Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
// (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
func xavAmirHpStepCall(tgt any, fpmIn XaiFpMap, fpmOut XaiFpMap) XaiFpMap {
	if alEqual(tgt, "rt_alloc") {
		hp := xavFpmHp(fpmIn)
		rk := func() any { if (hp == nil) { return 0 }; return nth(2, hp) }()
		return xavFpmHpPut(
			fpmOut,
			func() any { if ((rk > 0) && (rk <= 32768)) { return []any{0, rk, 0, 0, nil} }; return nil }(),
		)
	} else {
		return xavFpmHpPut(fpmOut, nil)
	}
}

// Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
// ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
func xavAmirHpProveEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, fpm XaiFpMap) (int64, int64, int64) {
	hp := xavFpmHp(fpm)
	if ((hp == nil) || (nth(4, hp) == nil) || (alWrap((e - s)) < 2)) {
		return -1, -1, 0
	} else {
		ins1 := alAt(imap, alWrap((e - 2)))
		ins0 := alAt(imap, alWrap((e - 1)))
		op1 := alHead(ins1)
		op0 := alHead(ins0)
		if (!((op1 == 22) && ((op0 == 5) || (op0 == 6)))) {
			return -1, -1, 0
		} else {
			r1 := xavI1(ins1)
			r2 := xavI2(ins1)
			cc := xavI1(ins0)
			tgt := xavI2(ins0)
			tk := xavLblKey(tgt)
			tb := func() any { if alHas(l2b, tk) { return alGet(l2b, tk) }; return -1 }()
			pre := nth(4, hp)
			if (r2 == 13) {
				d := xavHpPreGet(pre, r1)
				if (d <= 0) {
					return -1, -1, 0
				} else if (alEqual(cc, "a") && (alTruthy(xavTrapLabelP(tgt)) || ((tb >= 0) && (!(tb == fallBlk))))) {
					return fallBlk, r1, d
				} else if (alEqual(cc, "be") && (tb >= 0) && (!(tb == fallBlk))) {
					return tb, r1, d
				} else {
					return -1, -1, 0
				}
			} else if (r1 == 13) {
				d := xavHpPreGet(pre, r2)
				if (d <= 0) {
					return -1, -1, 0
				} else if (alEqual(cc, "b") && (alTruthy(xavTrapLabelP(tgt)) || ((tb >= 0) && (!(tb == fallBlk))))) {
					return fallBlk, r2, d
				} else if (alEqual(cc, "ae") && (tb >= 0) && (!(tb == fallBlk))) {
					return tb, r2, d
				} else {
					return -1, -1, 0
				}
			} else {
				return -1, -1, 0
			}
		}
	}
}

// Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`.
func xavAmirMarkHpEdges(edges XaiEdgeList, hpBlk int64, hpReg int64, hpD int64, acc XaiEdgeList) XaiEdgeList {
	if (edges == nil) {
		return reverse(acc)
	} else {
		ed := alHead(edges)
		st := alTail(ed)
		if (!(alHead(ed) == hpBlk)) {
			return xavAmirMarkHpEdges(alTail(edges), hpBlk, hpReg, hpD, alCons(ed, acc))
		} else {
			fpm := alAt(st, 10)
			hp := xavFpmHp(fpm)
			rem := func() any { if (hp == nil) { return 0 }; return nth(0, hp) }()
			grant := func() any { if (hp == nil) { return 0 }; return nth(1, hp) }()
			rk := func() any { if (hp == nil) { return 0 }; return nth(2, hp) }()
			hc := func() any { if (hp == nil) { return 0 }; return nth(3, hp) }()
			pre := func() any { if (hp == nil) { return nil }; return nth(4, hp) }()
			rem1 := func() any { if (hpD > rem) { return hpD }; return rem }()
			hc1 := (hc | xavBit(hpReg))
			nfpm := xavFpmHpPut(fpm, []any{rem1, grant, rk, hc1, pre})
			nst := xavAmirStCfiOf(
				xavAmirMkSt(
					alAt(st, 0),
					alAt(st, 1),
					alAt(st, 2),
					alAt(st, 3),
					alAt(st, 4),
					alAt(st, 5),
					alAt(st, 6),
					alAt(st, 7),
					alAt(st, 8),
					alAt(st, 9),
					nfpm,
					alAt(st, 11),
					alAt(st, 12),
					alAt(st, 13),
				),
				st,
			)
			return xavAmirMarkHpEdges(alTail(edges), hpBlk, hpReg, hpD, alCons(alCons(alHead(ed), nst), acc))
		}
	}
}

// The reversed range list `acc` prepended onto `tail`.
// local
func xavUsRevapp(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xavUsRevapp(alTail(acc), alCons(alHead(acc), tail))
	}
}

// Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
// below `a`, reversed.
func xavUsAdd(u any, a int64, b int64, acc any) any {
	if (a >= b) {
		return xavUsRevapp(acc, u)
	} else if (u == nil) {
		return xavUsRevapp(acc, []any{alCons(a, b)})
	} else if (alTail(alHead(u)) < a) {
		return xavUsAdd(alTail(u), a, b, alCons(alHead(u), acc))
	} else if (b < alHead(alHead(u))) {
		return xavUsRevapp(acc, alCons(alCons(a, b), u))
	} else {
		return xavUsAdd(
			alTail(u),
			func() any { if (alHead(alHead(u)) < a) { return alHead(alHead(u)) }; return a }(),
			func() any { if (alTail(alHead(u)) > b) { return alTail(alHead(u)) }; return b }(),
			acc,
		)
	}
}

// Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed.
func xavUsSub(u any, a int64, b int64, acc any) any {
	if ((u == nil) || (a >= b)) {
		return xavUsRevapp(acc, u)
	} else if (alTail(alHead(u)) <= a) {
		return xavUsSub(alTail(u), a, b, alCons(alHead(u), acc))
	} else if (b <= alHead(alHead(u))) {
		return xavUsRevapp(acc, u)
	} else {
		lo := alHead(alHead(u))
		hi := alTail(alHead(u))
		acc1 := func() any { if (lo < a) { return alCons(alCons(lo, a), acc) }; return acc }()
		if (b < hi) {
			return xavUsRevapp(acc1, alCons(alCons(b, hi), alTail(u)))
		} else {
			return xavUsSub(alTail(u), a, b, acc1)
		}
	}
}

// Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet.
func xavUsCut(u any, a int64, b int64) any {
	if alTruthy(xavUsHitP(u, a, b)) {
		return xavUsSub(u, a, b, nil)
	} else {
		return u
	}
}

// True when byte range set `u` meets the non-empty byte range `[a, b)`.
func xavUsHitP(u any, a int64, b int64) bool {
	return (xavUsFirstHit(u, a, b) >= 0)
}

// Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is.
func xavUsFirstHit(u any, a int64, b int64) int64 {
	if ((u == nil) || (a >= b) || (b <= alHead(alHead(u)))) {
		return -1
	} else if (a < alTail(alHead(u))) {
		if (alHead(alHead(u)) > a) {
			return alWrap((alHead(alHead(u)) - a))
		} else {
			return 0
		}
	} else {
		return xavUsFirstHit(alTail(u), a, b)
	}
}

// Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees.
func xavUsDropBelow(u any, r int64) any {
	if (u == nil) {
		return nil
	} else if (alTail(alHead(u)) <= r) {
		return xavUsDropBelow(alTail(u), r)
	} else if (alHead(alHead(u)) < r) {
		return alCons(alCons(r, alTail(alHead(u))), alTail(u))
	} else {
		return u
	}
}

// Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so.
func xavUsUnion(u any, v any) any {
	if (v == nil) {
		return u
	} else if ((u == nil) || alEqual(u, v)) {
		return v
	} else {
		return xavUsUnionLoop(u, v)
	}
}

// Loop of xav-us-union adding the ranges of `v` one by one.
// local
func xavUsUnionLoop(u any, v any) any {
	if (v == nil) {
		return u
	} else {
		return xavUsUnionLoop(xavUsAdd(u, alHead(alHead(v)), alTail(alHead(v)), nil), alTail(v))
	}
}

// Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged.
// local
func xavFpmMergeLeft(ks XaiIntList, a XaiFpMap, b XaiFpMap) XaiFpMap {
	if (ks == nil) {
		return a
	} else {
		k := alHead(ks)
		va := alGet(a, k)
		a1 := func() any {
			if ((k == 36) || (k == 37) || (k == 39)) {
				m := (va | alMapGetOr(b, k, 0))
				if (m == va) {
					return a
				} else if (m == 0) {
					return alDel(a, k)
				} else {
					return alPut(a, k, m)
				}
			} else if (k == 40) {
				m := xavUsUnion(va, alMapGetOr(b, k, nil))
				if alEqual(m, va) {
					return a
				} else {
					return alPut(a, k, m)
				}
			} else if (k == 41) {
				m := xavHpJoin(va, alMapGetOr(b, k, nil))
				if (m == nil) {
					return alDel(a, k)
				} else if alEqual(m, va) {
					return a
				} else {
					return alPut(a, k, m)
				}
			} else if (k == 42) {
				m := (va & alMapGetOr(b, 42, 0))
				if (m == va) {
					return a
				} else if (m == 0) {
					return alDel(a, 42)
				} else {
					return alPut(a, 42, m)
				}
			} else if (alHas(b, k) && alEqual(va, alGet(b, k))) {
				return a
			} else if (k >= 32) {
				return alDel(a, k)
			} else if alEq(va, alSym("raw")) {
				return a
			} else {
				return alPut(a, k, alSym("raw"))
			}
		}()
		return xavFpmMergeLeft(alTail(ks), a1, b)
	}
}

// Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join.
// local
func xavFpmMergeRight(ks XaiIntList, origA XaiFpMap, b XaiFpMap, acc XaiFpMap) XaiFpMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if alHas(origA, k) {
			return xavFpmMergeRight(alTail(ks), origA, b, acc)
		} else {
			acc1 := func() any {
				if ((k == 36) || (k == 37) || (k == 39)) {
					vb := alGet(b, k)
					if (vb == 0) {
						return acc
					} else {
						return alPut(acc, k, vb)
					}
				} else if (k == 40) {
					return alPut(acc, k, alGet(b, k))
				} else if (k >= 32) {
					return acc
				} else {
					return alPut(acc, k, alSym("raw"))
				}
			}()
			return xavFpmMergeRight(alTail(ks), origA, b, acc1)
		}
	}
}

// Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`.
func xavFpmMerge(a XaiFpMap, b XaiFpMap) XaiFpMap {
	if alEq(a, b) {
		return a
	} else if ((alLen(a) == 0) && (alLen(b) == 0)) {
		return a
	} else if (alLen(a) == 0) {
		return xavFpmMergeRight(mapKeys(b), a, b, a)
	} else if (alLen(b) == 0) {
		return xavFpmMergeLeft(mapKeys(a), a, b)
	} else {
		return xavFpmMergeRight(mapKeys(b), a, b, xavFpmMergeLeft(mapKeys(a), a, b))
	}
}

// Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans.
// local
func xavFpmEqLoop(ks XaiIntList, a XaiFpMap, b XaiFpMap) bool {
	if (ks == nil) {
		return true
	} else if alTruthy(func() any {
		k := alHead(ks)
		return alAnd(
			alHas(b, k),
			func() any {
				return func() any {
					va := alGet(a, k)
					vb := alGet(b, k)
					return (alEq(va, vb) || alEqual(va, vb))
				}()
			},
		)
	}()) {
		return xavFpmEqLoop(alTail(ks), a, b)
	} else {
		return nil
	}
}

// Fast pointer-first equality for `fp-map` instances.
func xavFpmEqP(a XaiFpMap, b XaiFpMap) bool {
	if alEq(a, b) {
		return true
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else if (alLen(a) == 0) {
		return true
	} else {
		return xavFpmEqLoop(mapKeys(a), a, b)
	}
}

// Set a bit in the abstract state's frame/provenance flags word.
func xavFlagSet(flags int64, bit int64) int64 {
	return (flags | bit)
}

// Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept).
func xavFlagClr(flags int64, bit int64) int64 {
	return (flags & (bit ^ -1))
}

// Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word.
func xavVkGet(vk int64, r int64) int64 {
	return (alShr(vk, alWrap(alShl(r, 1))) & 3)
}

// Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word.
func xavVkSet(vk int64, r int64, v int64) int64 {
	sh := alWrap(alShl(r, 1))
	clr := ((alWrap(alShl(3, sh)) ^ 4294967295) & 4294967295)
	return ((vk & clr) | alWrap(alShl((v & 3), sh)))
}

// Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2)
func xavVkRank(v int64) int64 {
	__xar_case_k := v
	switch __xar_case_k {
	case 1:
		return 0
	case 3:
		return 1
	case 0:
		return 2
	default:
		return 3
	}
}

// Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw).
func xavVkJoin1(a int64, b int64) int64 {
	if (a == b) {
		return a
	} else if (xavVkRank(a) >= xavVkRank(b)) {
		return a
	} else {
		return b
	}
}

// Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
// the original high bit is the low rank bit. Select the right lane only when its rank is larger.
func xavVkJoin(v1 int64, v2 int64) int64 {
	diff := (v1 ^ v2)
	hiDiff := (diff & 1431655765)
	rightHiWins := (v1 & hiDiff)
	rightLoWins := (alShr(v2, 1) & alShr(diff, 1))
	right := (rightHiWins | (rightLoWins & (1431655765 ^ hiDiff)))
	lanes := (right | alWrap(alShl(right, 1)))
	return (v1 ^ (lanes & diff))
}

// Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction
func xavInstRwMasks(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 20, 21, 46, 47, 48, 49, 50, 51, 191, 267, 75, 105, 186:
		return alValues(0, 0, 0, 0)
	case 1:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 2, 14, 38, 135, 261:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 3, 39, 136:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), 0, 0, 0)
	case 142:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	case 4, 15, 16, 70:
		return alValues(0, xavBitm(xavI1(ins)), 0, 0)
	case 9:
		return alValues(0, 0, 0, 0)
	case 10, 13:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	case 11, 12, 31, 32, 33, 34, 35, 36, 61, 62, 137, 138, 207, 183, 266:
		b := xavBitm(xavI1(ins))
		return alValues(b, b, 0, 0)
	case 17, 71:
		return alValues(xavBitm(xavI2(ins)), 0, 0, 0)
	case 18:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	case 19:
		return alValues(0, xavBitm(xavI1(ins)), 0, 0)
	case 22, 28, 263:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0, 0, 0)
	case 24, 27, 163:
		d := xavI1(ins)
		s := xavI2(ins)
		if (d == s) {
			return alValues(0, xavBitm(d), 0, 0)
		} else {
			return alValues((xavBitm(d) | xavBitm(s)), xavBitm(d), 0, 0)
		}
	case 23, 25, 26, 29, 30, 37:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues((xavBitm(d) | xavBitm(s)), xavBitm(d), 0, 0)
	case 40, 42, 44, 187, 120, 246, 247:
		return alValues((xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)), 0, 0)
	case 41, 43, 45, 188, 190, 248:
		return alValues((xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), 0, 0, 0)
	case 52:
		return alValues(1, 4, 0, 0)
	case 53:
		return alValues(1, 2051, 0, 0)
	case 54, 55:
		return alValues(194, 194, 0, 0)
	case 243, 244:
		return alValues(131, 130, 0, 0)
	case 56, 69, 189:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 78, 139:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), xavBitm(xavI1(ins)), 0, 0)
	case 57, 58, 67:
		return alValues((xavBitm(xavI1(ins)) | 2), xavBitm(xavI1(ins)), 0, 0)
	case 59, 60:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	case 63, 64:
		return alValues((1 | xavBitm(xavI1(ins))), 5, 0, 0)
	case 65, 66, 238:
		return alValues((5 | xavBitm(xavI1(ins))), 5, 0, 0)
	case 68:
		return alValues(0, 5, 0, 0)
	case 72, 73:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI3(ins)), 0, 0)
	case 74:
		return alValues((1 | (xavBitm(xavI1(ins)) | xavBitm(xavI3(ins)))), 1, 0, 0)
	case 76:
		d := xavI2(ins)
		s := xavI3(ins)
		return alValues((xavBitm(d) | xavBitm(s)), xavBitm(d), 0, 0)
	case 77:
		return alValues(xavBitm(xavI2(ins)), xavBitm(xavI1(ins)), 0, 0)
	case 79, 92, 259:
		return alValues(xavBitm(xavI2(ins)), 0, 0, xavBitm(xavI1(ins)))
	case 80, 84, 93, 132, 260, 271, 272:
		return alValues(0, xavBitm(xavI1(ins)), xavBitm(xavI2(ins)), 0)
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134:
		return alValues(xavBitm(xavI2(ins)), 0, 0, xavBitm(xavI1(ins)))
	case 196, 197, 210:
		return alValues((xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), 0, 0, xavBitm(xavI1(ins)))
	case 211:
		return alValues((xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0, xavBitm(xavI3(ins)), 0)
	case 180:
		return alValues(0, 0, 0, xavBitm(xavI1(ins)))
	case 82, 83, 85, 86, 87, 88, 89, 99, 100, 101, 102, 118, 119, 153, 154, 156, 157, 159, 160, 179, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 239, 240, 241, 242:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues(0, 0, (xavBitm(d) | xavBitm(s)), xavBitm(d))
	case 90, 94, 116, 117, 133, 152, 155, 209, 262:
		return alValues(0, 0, xavBitm(xavI2(ins)), xavBitm(xavI1(ins)))
	case 158:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues(0, 0, (1 | (xavBitm(d) | xavBitm(s))), xavBitm(d))
	case 91:
		return alValues(0, 0, (xavBitm(xavI1(ins)) | xavBitm(xavI2(ins))), 0)
	case 96, 98, 107, 115, 122, 128, 151:
		return alValues(xavBitm(xavI1(ins)), 0, xavBitm(xavI3(ins)), 0)
	case 103:
		return alValues(3, 15, 0, 0)
	case 104:
		return alValues(2, 5, 0, 0)
	case 227, 228, 229:
		return alValues(4, 1, 0, 0)
	case 230, 231, 232:
		return alValues(5, 0, 0, 0)
	case 233:
		return alValues(2, 5, 0, 0)
	case 234:
		return alValues(7, 0, 0, 0)
	case 235, 236:
		return alValues(0, xavBitm(xavI1(ins)), 0, 0)
	case 237:
		return alValues(0, 0, 0, 0)
	case 108, 109, 123, 124, 129, 130, 131, 212, 213:
		return alValues(0, 0, (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)))
	case 110, 125, 161, 162, 215, 216:
		return alValues(0, 0, (xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), xavBitm(xavI1(ins)))
	case 112:
		return alValues(0, 0, xavBitm(xavI2(ins)), xavBitm(xavI1(ins)))
	case 113:
		d := xavI1(ins)
		s1 := xavI2(ins)
		s2 := xavI3(ins)
		if (s1 == s2) {
			return alValues(0, 0, 0, xavBitm(d))
		} else {
			return alValues(0, 0, (xavBitm(s1) | xavBitm(s2)), xavBitm(d))
		}
	case 164, 165, 166, 167, 173, 214, 225, 226, 253, 254, 255, 256, 258, 265:
		return alValues(0, 0, xavBitm(xavI2(ins)), xavBitm(xavI1(ins)))
	case 168:
		d := xavI1(ins)
		s := xavI2(ins)
		if (d == s) {
			return alValues(0, 0, 0, xavBitm(d))
		} else {
			return alValues(0, 0, (xavBitm(d) | xavBitm(s)), xavBitm(d))
		}
	case 220:
		return alValues(0, 0, xavBitm(xavI1(ins)), xavBitm(xavI1(ins)))
	case 169, 170, 217, 218, 219, 221, 222, 223, 224:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues(0, 0, (xavBitm(d) | xavBitm(s)), xavBitm(d))
	case 171:
		return alValues(xavBitm(xavI2(ins)), 0, 0, xavBitm(xavI1(ins)))
	case 172, 174, 249, 250, 251, 252, 257, 264, 268, 269, 270:
		return alValues(0, 0, (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins))), xavBitm(xavI1(ins)))
	case 175, 176:
		return alValues(0, 0, (xavBitm(xavI1(ins)) | (xavBitm(xavI2(ins)) | xavBitm(xavI3(ins)))), xavBitm(xavI1(ins)))
	case 177:
		return alValues(0, xavBitm(xavI1(ins)), 0, 0)
	case 178:
		return alValues(xavBitm(xavI1(ins)), 0, 0, 0)
	default:
		return alValues(0, 0, 0, 0)
	}
}

// Find first set bit index in 16-bit mask (for diagnostic reporting)
func xavFirstBitLoop(mask int64, i int64) int64 {
	if (i >= 16) {
		return -1
	} else if (!((mask & alWrap(alShl(1, i))) == 0)) {
		return i
	} else {
		return xavFirstBitLoop(mask, alWrap((i + 1)))
	}
}

// Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks).
func xavA64FirstBit(mask int64, i int64) int64 {
	if (i >= 32) {
		return -1
	} else if (!((mask & alWrap(alShl(1, i))) == 0)) {
		return i
	} else {
		return xavA64FirstBit(mask, alWrap((i + 1)))
	}
}

// Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40]
func xavIsGcSlotP(framed bool, nslots int64, off int64) bool {
	return (alTruthy(framed) &&
		(nslots > 3) &&
		(off <= -40) &&
		(off >= alWrap((-8 * alWrap((nslots + 1))))))
}

// Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask
func xavAlignDown8(x int64) int64 {
	return (x & -8)
}

// Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`.
func xavTaintGcLoop(slot int64, endSlot int64, rslots XaiRslotsMap) XaiRslotsMap {
	if (slot > endSlot) {
		return rslots
	} else {
		return xavTaintGcLoop(
			alWrap((slot + 8)),
			endSlot,
			func() any {
				tg := xavRsGet(rslots, slot)
				if (alEq(tg, alSym("clob")) || alEq(tg, alSym("adr"))) {
					return rslots
				} else {
					return xavRsPut(rslots, slot, true)
				}
			}(),
		)
	}
}

// Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
// while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
// provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
func xavTaintStoreLoop(slot int64, endSlot int64, lo int64, hi int64, rslots XaiRslotsMap) XaiRslotsMap {
	if (slot > endSlot) {
		return rslots
	} else {
		return xavTaintStoreLoop(
			alWrap((slot + 8)),
			endSlot,
			lo,
			hi,
			func() any {
				tag := xavRsGet(rslots, slot)
				if (alEq(tag, alSym("clob")) ||
					(((slot < lo) || (alWrap((slot + 8)) > hi)) &&
						(alEq(tag, alSym("uninit")) || alEq(tag, alSym("adr"))))) {
					return rslots
				} else {
					return xavRsPut(rslots, slot, true)
				}
			}(),
		)
	}
}

// Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
// raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
func xavTaintStoreRange(lo int64, hi int64, rslots XaiRslotsMap) XaiRslotsMap {
	ahi := func() any { if (hi < -32) { return hi }; return -32 }()
	if (lo >= ahi) {
		return rslots
	} else {
		return xavTaintStoreLoop(xavAlignDown8(lo), xavAlignDown8(alWrap((ahi - 1))), lo, hi, rslots)
	}
}

// Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
// spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
func xavUninitRangeLoop(off any, end any, rslots any, keepRaw any) any {
	if (off < end) {
		return rslots
	} else {
		return xavUninitRangeLoop(
			alWrap((off - 8)),
			end,
			func() any {
				tag := xavRsGet(rslots, off)
				if (alEq(tag, alSym("clob")) || alEq(tag, alSym("adr")) || (alTruthy(keepRaw) && alEq(tag, true))) {
					return rslots
				} else {
					return xavRsPut(rslots, off, alSym("uninit"))
				}
			}(),
			keepRaw,
		)
	}
}

// Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
// tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
// scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
// "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
// Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
// word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
// arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
func xavFrameLoadKind(roff int64, top int64, rslots XaiRslotsMap, gcP bool) int64 {
	if (!((roff & 7) == 0)) {
		return 2
	} else if (roff > top) {
		if ((roff >= -8) && (roff < 16)) {
			return 2
		} else {
			return 3
		}
	} else {
		rtag := xavRsGet(rslots, roff)
		if (alEq(rtag, alSym("nfx")) || alEq(rtag, alSym("nfx-nil")) || alEq(rtag, alSym("fx"))) {
			return 1
		} else if alEq(rtag, alSym("uninit")) {
			if alTruthy(gcP) {
				return 2
			} else {
				return 3
			}
		} else if (!(rtag == nil)) {
			return 2
		} else if alTruthy(gcP) {
			return 1
		} else {
			return 3
		}
	}
}

// Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
// have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
func xavHi(flags any) any {
	return alShr(flags, 16)
}

// Replace HI in a frame flags word.
func xavHiSet(flags any, h any) any {
	return ((flags & 65535) | alWrap(alShl(h, 16)))
}

// Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16.
func xavVsibWidth(ins []any) int64 {
	k := nth(6, ins)
	if (alTruthy(fixnump(k)) && (k >= 2)) {
		return 32
	} else {
		return 16
	}
}

// Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
//   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
//          5=flt/simd-store, 6=sib-load, 7=sib-store
func xavMemAccessInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 2:
		return alValues(1, xavI2(ins), xavI3(ins), 8)
	case 135, 261:
		return alValues(1, xavI2(ins), xavI3(ins), 4)
	case 136:
		return alValues(4, xavI1(ins), xavI2(ins), 4)
	case 38:
		return alValues(1, xavI2(ins), xavI3(ins), 1)
	case 81:
		return alValues(2, xavI2(ins), xavI3(ins), 16)
	case 95:
		return alValues(2, xavI2(ins), xavI3(ins), 8)
	case 97:
		return alValues(2, xavI2(ins), xavI3(ins), 16)
	case 106:
		return alValues(2, xavI2(ins), xavI3(ins), 32)
	case 111:
		return alValues(2, xavI2(ins), xavI3(ins), 8)
	case 114:
		return alValues(2, xavI2(ins), xavI3(ins), 4)
	case 121:
		return alValues(2, xavI2(ins), xavI3(ins), 32)
	case 134:
		return alValues(2, xavI2(ins), xavI3(ins), 16)
	case 171:
		return alValues(2, xavI2(ins), xavI3(ins), 16)
	case 126:
		return alValues(2, xavI2(ins), xavI3(ins), 4)
	case 127:
		return alValues(2, xavI2(ins), xavI3(ins), 32)
	case 3:
		return alValues(3, xavI1(ins), xavI2(ins), 8)
	case 142:
		return alValues(3, xavI1(ins), xavI2(ins), 8)
	case 39:
		return alValues(4, xavI1(ins), xavI2(ins), 1)
	case 72, 73, 74:
		return alValues(4, xavI1(ins), xavI2(ins), 8)
	case 96:
		return alValues(5, xavI1(ins), xavI2(ins), 8)
	case 98:
		return alValues(5, xavI1(ins), xavI2(ins), 16)
	case 151:
		return alValues(5, xavI1(ins), xavI2(ins), 16)
	case 107:
		return alValues(5, xavI1(ins), xavI2(ins), 32)
	case 115:
		return alValues(5, xavI1(ins), xavI2(ins), 4)
	case 122:
		return alValues(5, xavI1(ins), xavI2(ins), 32)
	case 128:
		return alValues(5, xavI1(ins), xavI2(ins), 32)
	case 40:
		return alValues(6, xavI2(ins), 0, 1)
	case 246:
		return alValues(6, xavI2(ins), 0, 2)
	case 42, 247:
		return alValues(6, xavI2(ins), 0, 4)
	case 44:
		return alValues(6, xavI2(ins), 0, 8)
	case 187:
		return alValues(6, xavI2(ins), 0, 8)
	case 196:
		return alValues(6, xavI2(ins), 0, 8)
	case 197:
		return alValues(6, xavI2(ins), 0, 4)
	case 210:
		return alValues(6, xavI2(ins), 0, xavVsibWidth(ins))
	case 120:
		return alValues(6, xavI2(ins), 0, 4)
	case 41:
		return alValues(7, xavI1(ins), 0, 1)
	case 43, 248:
		return alValues(7, xavI1(ins), 0, 4)
	case 45:
		return alValues(7, xavI1(ins), 0, 8)
	case 188:
		return alValues(7, xavI1(ins), 0, 8)
	case 190:
		return alValues(7, xavI1(ins), 0, 8)
	case 211:
		return alValues(7, xavI1(ins), 0, xavVsibWidth(ins))
	default:
		return alValues(0, 0, 0, 0)
	}
}

// Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
// own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
// name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
// runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
// laundered!
func xavStaticDataTagP(lbl any, tag int64, codeLbls XaiStrSet) bool {
	if ((!stringp(lbl)) ||
		((!(codeLbls == nil)) && alHas(codeLbls, xavLblKey(lbl))) ||
		alTruthy(xavAmirUserNsP(lbl, "xfn_")) ||
		alTruthy(xavAmirUserNsP(lbl, "xfn:")) ||
		alEqual(lbl, "rt_clo_name") ||
		alEqual(lbl, "rt_clo_name_in_table")) {
		return nil
	} else {
		__xar_case_k := tag
		switch __xar_case_k {
		case 2:
			return (alTruthy(xavAmirUserNsP(lbl, "xstr_")) || alTruthy(xavAmirUserNsP(lbl, "xbx_db_")))
		case 4:
			return (alTruthy(xavAmirUserNsP(lbl, "xclo_")) ||
				alTruthy(xavAmirUserNsP(lbl, "xclo:")) ||
				alTruthy(xavStrStartsWithP(lbl, "rt_clo_")))
		case 5:
			return (alTruthy(xavAmirUserNsP(lbl, "xbx_df64_")) || alTruthy(xavAmirUserNsP(lbl, "xbx_dtv_")))
		default:
			return nil
		}
	}
}

// Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
// namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
func xavRripNonfxLblP(lbl any) any {
	return alAnd(
		stringp(lbl),
		func() any {
			return alOr(
				alEqual(lbl, "rt_val_t"),
				func() any {
					return alOr(
						alEqual(lbl, "rt_val_empty_str"),
						func() any {
							return alOr(
								xavAmirUserNsP(lbl, "xsym_"),
								func() any {
									return alOr(xavAmirUserNsP(lbl, "xbig_"), func() any { return xavAmirUserNsP(lbl, "xq_") })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Runtime helpers known to return non-fixnum tagged pointers (never fixnums)
func xavRtNonfxRetP(tgt any) any {
	return (stringp(tgt) &&
		(alEqual(tgt, "rt_b_cons") ||
			alEqual(tgt, "rt_alloc_clo") ||
			alEqual(tgt, "rt_make_clo") ||
			alEqual(tgt, "rt_b_vec") ||
			alEqual(tgt, "rt_b_cat") ||
			alEqual(tgt, "rt_b_str") ||
			alEqual(tgt, "rt_b_list") ||
			alEqual(tgt, "rt_b_map") ||
			alEqual(tgt, "rt_b_f64_box")))
}

// Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
// raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
// Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
func xavUpdateVkind(ins []any, prevIns any, prevVk int64, prevNfx int64, rsp int64, framed bool, nslots int64, vk int64, rslots XaiRslotsMap, r10Alloc bool, nfx int64, codeLbls XaiStrSet, fpm XaiFpMap) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 38, 40, 42, 56, 69, 78, 189, 80, 84, 93, 120, 132, 135, 137, 138, 207, 139, 177, 183, 235, 236, 245, 246, 247, 260, 261, 266, 271, 272:
		d := xavI1(ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 53:
		return alValues(xavVkSet(xavVkSet(xavVkSet(vk, 0, 2), 1, 2), 11, 2), rslots, xavNfxClr(xavNfxClr(xavNfxClr(nfx, 0), 1), 11))
	case 227, 228, 229:
		return alValues(xavVkSet(vk, 0, 2), rslots, xavNfxClr(nfx, 0))
	case 35, 36:
		dst := xavI1(ins)
		cnt := xavI2(ins)
		isPow2Mod := ((op == 35) &&
			(!(prevIns == nil)) &&
			(alHead(prevIns) == 34) &&
			(xavI1(prevIns) == dst) &&
			(xavI2(prevIns) == cnt) &&
			(xavVkGet(prevVk, dst) == 1) &&
			(!(alTruthy(xavNfxP(prevNfx, dst)))))
		if (cnt == 0) {
			return alValues(vk, rslots, nfx)
		} else if alTruthy(isPow2Mod) {
			return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxClr(nfx, dst))
		} else {
			return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
		}
	case 58, 67:
		d := xavI1(ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 34:
		dst := xavI1(ins)
		cnt := (xavI2(ins) & 63)
		cur := xavVkGet(vk, dst)
		k := func() any {
			if (cnt == 0) {
				return cur
			} else if (cnt >= 3) {
				return 1
			} else if ((cur == 2) || alTruthy(xavNfxP(nfx, dst))) {
				return 2
			} else if (cur == 1) {
				return 1
			} else {
				return 3
			}
		}()
		nnfx := func() any { if (cnt == 0) { return nfx }; return xavNfxClr(nfx, dst) }()
		return alValues(xavVkSet(vk, dst, k), rslots, nnfx)
	case 52:
		return alValues(xavVkSet(vk, 2, 2), rslots, xavNfxClr(nfx, 2))
	case 65, 66, 68, 233, 238:
		return alValues(xavVkSet(xavVkSet(vk, 0, 2), 2, 2), rslots, xavNfxClr(xavNfxClr(nfx, 0), 2))
	case 77:
		dst := xavI1(ins)
		src := xavI2(ins)
		imm := xavI3(ins)
		sk := xavVkGet(vk, src)
		k := func() any {
			if ((imm & 7) == 0) {
				return 1
			} else if ((sk == 2) || alTruthy(xavNfxP(nfx, src))) {
				return 2
			} else if (sk == 1) {
				return 1
			} else {
				return 3
			}
		}()
		return alValues(xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst))
	case 4:
		dst := xavI1(ins)
		imm := xavI2(ins)
		isNil := alEqual(imm, 7)
		k := func() any { if (alTruthy(isNil) || alEqual(alMod(imm, 8), 0)) { return 1 }; return 2 }()
		return alValues(xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, isNil))
	case 16:
		dst := xavI1(ins)
		lbl := xavI2(ins)
		return alValues(xavVkSet(vk, dst, 1), rslots, xavNfxPut(nfx, dst, xavRripNonfxLblP(lbl)))
	case 15:
		dst := xavI1(ins)
		return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
	case 14:
		dst := xavI1(ins)
		base := xavI2(ins)
		disp := xavI3(ins)
		lo := (disp & 7)
		bk := xavVkGet(vk, base)
		bnfx := xavNfxP(nfx, base)
		isStaticTag := alAnd(
			(!(prevIns == nil)),
			func() any {
				return alAnd(
					(alHead(prevIns) == 15),
					func() any {
						return alAnd(
							(xavI1(prevIns) == base),
							func() any {
								return xavStaticDataTagP(xavI2(prevIns), disp, codeLbls)
							},
						)
					},
				)
			},
		)
		isPtrTag := alOr(
			isStaticTag,
			func() any {
				return alOr(
					((base == 12) && numberp(disp) && (disp >= 1) && (disp <= 6)),
					func() any {
						return alAnd(
							(base == 10),
							func() any {
								return alAnd(
									numberp(disp),
									func() any {
										return alAnd((disp >= 1), func() any { return alAnd((disp <= 6), func() any { return r10Alloc }) })
									},
								)
							},
						)
					},
				)
			},
		)
		k := func() any {
			if alTruthy(isPtrTag) {
				return 1
			} else if ((base == 12) && (lo == 0)) {
				return 2
			} else if (bk == 2) {
				return 2
			} else if (!(lo == 0)) {
				return 2
			} else if (alTruthy(bnfx) && (!(disp == 0))) {
				return 2
			} else if (bk == 1) {
				return 1
			} else {
				return 3
			}
		}()
		dnfx := alOr(
			isPtrTag,
			func() any {
				return alAnd(bnfx, func() any { return ((disp == 0) && (!(k == 2))) })
			},
		)
		return alValues(xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, dnfx))
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		return alValues(xavVkSet(vk, d, xavVkGet(vk, s)), rslots, xavNfxPut(nfx, d, xavNfxP(nfx, s)))
	case 2:
		dst := xavI1(ins)
		base := xavI2(ins)
		off := xavI3(ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if alEq(be, alSym("raw")) {
			return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
		} else if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			return alValues(xavVkSet(vk, dst, xavFrameLoadKind(roff, -40, rslots, xavIsGcSlotP(framed, nslots, roff))), rslots, xavNfxPut(
				nfx,
				dst,
				alAnd(
					((roff & 7) == 0),
					func() any {
						return func() any {
							rt := xavRsGet(rslots, roff)
							return (alEq(rt, alSym("nfx")) || alEq(rt, alSym("nfx-nil")))
						}()
					},
				),
			))
		} else if numberp(be) {
			return alValues(xavVkSet(vk, dst, 2), rslots, xavNfxClr(nfx, dst))
		} else {
			return alValues(xavVkSet(vk, dst, 3), rslots, xavNfxClr(nfx, dst))
		}
	default:
		return xavUpdateVkindMem(
			ins,
			prevIns,
			prevVk,
			prevNfx,
			rsp,
			framed,
			nslots,
			vk,
			rslots,
			r10Alloc,
			nfx,
			codeLbls,
			fpm,
		)
	}
}

// Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops.
// local
func xavUpdateVkindMem(ins []any, prevIns any, prevVk int64, prevNfx int64, rsp int64, framed bool, nslots int64, vk int64, rslots XaiRslotsMap, r10Alloc bool, nfx int64, codeLbls XaiStrSet, fpm XaiFpMap) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 3:
		base := nth(1, ins)
		off := nth(2, ins)
		src := nth(3, ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			if (((roff & 7) == 0) && (roff <= -40)) {
				sk := xavVkGet(vk, src)
				if ((sk == 2) || (sk == 0)) {
					return alValues(vk, xavRsPut(rslots, roff, true), nfx)
				} else if alTruthy(xavNfxP(nfx, src)) {
					return alValues(vk, xavRsPut(rslots, roff, alSym("nfx")), nfx)
				} else {
					return alValues(vk, xavRsDel(rslots, roff), nfx)
				}
			} else {
				return alValues(vk, xavTaintStoreRange(roff, alWrap((roff + 8)), rslots), nfx)
			}
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 142:
		base := nth(1, ins)
		off := nth(2, ins)
		imm := nth(3, ins)
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			if (((roff & 7) == 0) && (roff <= -40)) {
				return alValues(vk, func() any {
					if alEqual(imm, 7) {
						return xavRsPut(rslots, roff, alSym("nfx"))
					} else if ((imm & 7) == 0) {
						return xavRsDel(rslots, roff)
					} else {
						return xavRsPut(rslots, roff, true)
					}
				}(), nfx)
			} else {
				return alValues(vk, xavTaintStoreRange(roff, alWrap((roff + 8)), rslots), nfx)
			}
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 39, 136:
		base := nth(1, ins)
		off := nth(2, ins)
		width := func() any { if (op == 136) { return 4 }; return 1 }()
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			return alValues(vk, xavTaintStoreRange(roff, alWrap((roff + width)), rslots), nfx)
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 72, 73, 74:
		base := nth(1, ins)
		off := nth(2, ins)
		d := func() any { if (op == 74) { return 0 }; return nth(3, ins) }()
		be := xavFpBaseEa(base, rsp, framed, fpm)
		fp := alAnd(framed, func() any { return numberp(be) })
		roff := func() any { if alTruthy(fp) { return alWrap((alWrap((be + off)) + 8)) }; return 0 }()
		lk := func() any {
			if alEq(be, alSym("raw")) {
				return 2
			} else if alTruthy(fp) {
				return xavFrameLoadKind(roff, -40, rslots, xavIsGcSlotP(framed, nslots, roff))
			} else if numberp(be) {
				return 2
			} else {
				return 3
			}
		}()
		dk := func() any { if (op == 74) { return xavVkJoin1(lk, xavVkGet(vk, 0)) }; return lk }()
		ln := alAnd(
			fp,
			func() any {
				return alAnd(
					((roff & 7) == 0),
					func() any {
						return func() any {
							rt := xavRsGet(rslots, roff)
							return (alEq(rt, alSym("nfx")) || alEq(rt, alSym("nfx-nil")))
						}()
					},
				)
			},
		)
		dnfx := func() any { if (op == 74) { return alOr(ln, func() any { return xavNfxP(nfx, 0) }) }; return ln }()
		nrslots := func() any { if alTruthy(fp) { return xavTaintStoreRange(roff, alWrap((roff + 8)), rslots) }; return rslots }()
		return alValues(xavVkSet(vk, d, dk), nrslots, xavNfxPut(nfx, d, dnfx))
	case 96, 98, 107, 115, 122, 128, 151:
		base := nth(1, ins)
		off := nth(2, ins)
		width := func() any {
			__xar_case_k_2 := op
			switch __xar_case_k_2 {
			case 115:
				return 4
			case 96:
				return 8
			case 98, 151:
				return 16
			default:
				return 32
			}
		}()
		be := xavFpBaseEa(base, rsp, framed, fpm)
		if (alTruthy(framed) && numberp(be)) {
			roff := alWrap((alWrap((be + off)) + 8))
			return alValues(vk, xavTaintStoreRange(roff, alWrap((roff + width)), rslots), nfx)
		} else {
			return alValues(vk, rslots, nfx)
		}
	case 11, 12, 32, 33:
		dst := nth(1, ins)
		imm := nth(2, ins)
		cur := xavVkGet(vk, dst)
		dnfx := xavNfxP(nfx, dst)
		isStaticTag := alAnd(
			(op == 11),
			func() any {
				return alAnd(
					(!(prevIns == nil)),
					func() any {
						return alAnd(
							(alHead(prevIns) == 15),
							func() any {
								return alAnd(
									(nth(1, prevIns) == dst),
									func() any {
										return xavStaticDataTagP(nth(2, prevIns), imm, codeLbls)
									},
								)
							},
						)
					},
				)
			},
		)
		isAllocTag := alAnd(
			(op == 11),
			func() any {
				return alAnd(
					(dst == 10),
					func() any {
						return alAnd(r10Alloc, func() any { return ((imm >= 1) && (imm <= 6)) })
					},
				)
			},
		)
		k := func() any {
			if (alTruthy(isStaticTag) || alTruthy(isAllocTag)) {
				return 1
			} else if (cur == 2) {
				return 2
			} else if (!((imm & 7) == 0)) {
				return 2
			} else if (alTruthy(dnfx) && (!(alEqual(imm, 0)))) {
				return 2
			} else {
				return cur
			}
		}()
		nnfx := func() any {
			if (alTruthy(isStaticTag) || alTruthy(isAllocTag)) {
				return xavNfxSet(nfx, dst)
			} else if (alTruthy(dnfx) && alEqual(imm, 0) && (!(k == 2))) {
				return nfx
			} else {
				return xavNfxClr(nfx, dst)
			}
		}()
		return alValues(xavVkSet(vk, dst, k), rslots, nnfx)
	case 31:
		dst := nth(1, ins)
		imm := nth(2, ins)
		k := func() any { if ((imm & 7) == 0) { return 1 }; return 2 }()
		return alValues(xavVkSet(vk, dst, k), rslots, xavNfxClr(nfx, dst))
	case 24, 27:
		d := nth(1, ins)
		s := nth(2, ins)
		if (d == s) {
			return alValues(xavVkSet(vk, d, 1), rslots, xavNfxClr(nfx, d))
		} else {
			dk := xavVkGet(vk, d)
			sk := xavVkGet(vk, s)
			return alValues(xavVkSet(
				vk,
				d,
				func() any {
					if ((dk == 2) || (sk == 2) || alTruthy(xavNfxP(nfx, d)) || alTruthy(xavNfxP(nfx, s))) {
						return 2
					} else if ((dk == 1) && (sk == 1)) {
						return 1
					} else {
						return 3
					}
				}(),
			), rslots, xavNfxClr(nfx, d))
		}
	case 163:
		d := nth(1, ins)
		return alValues(xavVkSet(vk, d, func() any { if (d == nth(2, ins)) { return 1 }; return 2 }()), rslots, xavNfxClr(nfx, d))
	case 23, 25, 26:
		d := nth(1, ins)
		s := nth(2, ins)
		dk := xavVkGet(vk, d)
		sk := xavVkGet(vk, s)
		return alValues(xavVkSet(
			vk,
			d,
			func() any {
				if ((dk == 2) || (sk == 2) || alTruthy(xavNfxP(nfx, d)) || alTruthy(xavNfxP(nfx, s))) {
					return 2
				} else if ((dk == 1) && (sk == 1)) {
					return 1
				} else {
					return 3
				}
			}(),
		), rslots, xavNfxClr(nfx, d))
	case 29, 30:
		d := nth(1, ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	default:
		return xavUpdateVkindAlu(
			ins,
			prevIns,
			prevVk,
			prevNfx,
			rsp,
			framed,
			nslots,
			vk,
			rslots,
			r10Alloc,
			nfx,
			codeLbls,
			fpm,
		)
	}
}

// Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state.
// local
func xavUpdateVkindAlu(ins []any, prevIns any, prevVk int64, prevNfx int64, rsp int64, framed bool, nslots int64, vk int64, rslots XaiRslotsMap, r10Alloc bool, nfx int64, codeLbls XaiStrSet, fpm XaiFpMap) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 37:
		d := nth(1, ins)
		s := nth(2, ins)
		dk := xavVkGet(vk, d)
		sk := xavVkGet(vk, s)
		isFxMul := alAnd(
			(!(prevIns == nil)),
			func() any {
				return alAnd(
					(alHead(prevIns) == 36),
					func() any {
						return alAnd(
							(nth(2, prevIns) == 3),
							func() any {
								return alOr(
									alAnd(
										(nth(1, prevIns) == d),
										func() any {
											return func() any {
												pk := xavVkGet(prevVk, d)
												return (((pk == 1) || (pk == 3)) &&
													(!(alTruthy(xavNfxP(prevNfx, d)))) &&
													((sk == 1) || (sk == 3)) &&
													(!(alTruthy(xavNfxP(nfx, s)))))
											}()
										},
									),
									func() any {
										return alAnd(
											(nth(1, prevIns) == s),
											func() any {
												return func() any {
													pk := xavVkGet(prevVk, s)
													return (((pk == 1) || (pk == 3)) &&
														(!(alTruthy(xavNfxP(prevNfx, s)))) &&
														((dk == 1) || (dk == 3)) &&
														(!(alTruthy(xavNfxP(nfx, d)))))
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
		return alValues(xavVkSet(
			vk,
			d,
			func() any {
				if alTruthy(isFxMul) {
					return 1
				} else if alTruthy(xavImmMovP(prevIns, s, d)) {
					return xavImulImmKind(nth(2, prevIns))
				} else if alTruthy(xavImmMovP(prevIns, d, s)) {
					return xavImulImmKind(nth(2, prevIns))
				} else if ((dk == 2) || (sk == 2) || alTruthy(xavNfxP(nfx, d)) || alTruthy(xavNfxP(nfx, s))) {
					return 2
				} else if ((dk == 1) && (sk == 1)) {
					return 1
				} else {
					return 3
				}
			}(),
		), rslots, xavNfxClr(nfx, d))
	case 57, 61:
		d := nth(1, ins)
		dk := xavVkGet(vk, d)
		k := func() any {
			if ((dk == 2) || alTruthy(xavNfxP(nfx, d))) {
				return 2
			} else if (dk == 1) {
				return 1
			} else {
				return 3
			}
		}()
		return alValues(xavVkSet(vk, d, k), rslots, xavNfxClr(nfx, d))
	case 62:
		d := nth(1, ins)
		return alValues(xavVkSet(vk, d, 2), rslots, xavNfxClr(nfx, d))
	case 44, 187:
		d := nth(1, ins)
		be := xavFpBaseEa(nth(2, ins), rsp, framed, fpm)
		return alValues(xavVkSet(vk, d, func() any { if (!(be == nil)) { return 2 }; return 3 }()), rslots, xavNfxClr(nfx, d))
	case 19:
		d := nth(1, ins)
		return alValues(xavVkSet(vk, d, func() any { if ((d == 5) || (!alTruthy(framed))) { return 2 }; return 3 }()), rslots, xavNfxClr(nfx, d))
	case 70:
		dst := nth(1, ins)
		off := nth(2, ins)
		return alValues(xavVkSet(
			vk,
			dst,
			func() any {
				if (!alTruthy(xavTcValueOffP(off))) {
					return 2
				} else if ((off >= 232) && (off <= 256)) {
					return 1
				} else {
					return 3
				}
			}(),
		), rslots, xavNfxClr(nfx, dst))
	case 76:
		d := nth(2, ins)
		s := nth(3, ins)
		return alValues(xavVkSet(vk, d, xavVkJoin1(xavVkGet(vk, d), xavVkGet(vk, s))), rslots, xavNfxPut(nfx, d, alOr(xavNfxP(nfx, d), func() any { return xavNfxP(nfx, s) })))
	case 54, 55:
		return alValues(xavVkSet(xavVkSet(xavVkSet(vk, 1, 2), 6, 2), 7, 2), rslots, xavNfxClr(xavNfxClr(xavNfxClr(nfx, 1), 6), 7))
	case 243, 244:
		return alValues(xavVkSet(xavVkSet(vk, 1, 2), 7, 2), rslots, xavNfxClr(xavNfxClr(nfx, 1), 7))
	case 63, 64:
		r := nth(1, ins)
		k := func() any {
			if ((xavVkGet(vk, 0) == 2) ||
				(xavVkGet(vk, r) == 2) ||
				alTruthy(xavNfxP(nfx, 0)) ||
				alTruthy(xavNfxP(nfx, r))) {
				return 2
			} else {
				return 3
			}
		}()
		return alValues(xavVkSet(xavVkSet(vk, 0, k), 2, 2), rslots, xavNfxClr(xavNfxClr(nfx, 0), 2))
	case 104:
		return alValues(xavVkSet(xavVkSet(vk, 0, 2), 2, 2), rslots, xavNfxClr(xavNfxClr(nfx, 0), 2))
	case 103:
		return alValues(xavVkSet(xavVkSet(xavVkSet(xavVkSet(vk, 0, 2), 1, 2), 2, 2), 3, 2), rslots, (nfx & (15 ^ -1)))
	default:
		return alValues(vk, rslots, nfx)
	}
}

// True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
// other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
func xavImmMovP(prevIns any, r int64, other int64) bool {
	return ((!(prevIns == nil)) &&
		(alHead(prevIns) == 4) &&
		(nth(1, prevIns) == r) &&
		(!(r == other)) &&
		numberp(nth(2, prevIns)))
}

// Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
// (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
// non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
// `aux.fx` already proved the other operand is a fixnum.
func xavImulImmKind(imm any) int64 {
	if alEqual(alMod(imm, 8), 0) {
		return 1
	} else {
		return 2
	}
}

// Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops.
func xavGprWriteSuperset(ins []any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 9, 59:
		return 65535
	case 18, 20:
		return 16
	case 19:
		return (xavBitm(xavI1(ins)) | 16)
	case 0, 3, 5, 6, 7, 8, 10, 13, 17, 21, 22, 28, 39, 41, 43, 45, 188, 190, 248, 46, 47, 48, 49, 50, 51, 191, 267, 60, 71, 75, 79, 81, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 94, 95, 96, 97, 98, 99, 100, 101, 102, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 136, 142, 144, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 178, 179, 180, 181, 184, 185, 186, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 230, 231, 232, 234, 237, 239, 240, 241, 242, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 262, 263, 264, 265, 268, 269, 270:
		return 0
	default:
		_, wm, _, _ := xavAmirRwMasks(ins)
		if (wm == 0) {
			return 65535
		} else {
			return wm
		}
	}
}

// Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`.
func xavVidKillMask(vids XaiIntIntMap, wmask int64, r int64, nid int64) any {
	if ((wmask == 0) || (r >= 16)) {
		return alValues(vids, nid)
	} else if ((wmask & 1) == 0) {
		return xavVidKillMask(vids, alShr(wmask, 1), alWrap((r + 1)), nid)
	} else {
		return xavVidKillMask(alPut(vids, r, nid), alShr(wmask, 1), alWrap((r + 1)), alWrap((nid + 1)))
	}
}

// Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents.
func xavVidSimLoop(imap XaiInstVec, idx int64, limit int64, vids XaiIntIntMap, nid int64) XaiIntIntMap {
	if (idx >= limit) {
		return vids
	} else {
		ins := alAt(imap, idx)
		op := alHead(ins)
		if (op == 1) {
			d := xavI1(ins)
			s := xavI2(ins)
			return xavVidSimLoop(
				imap,
				alWrap((idx + 1)),
				limit,
				func() any { if (d == s) { return vids }; return alPut(vids, d, alMapGetOr(vids, s, s)) }(),
				nid,
			)
		} else if (alLen(vids) == 0) {
			return xavVidSimLoop(imap, alWrap((idx + 1)), limit, vids, nid)
		} else {
			wm := xavGprWriteSuperset(ins)
			if (wm == 0) {
				return xavVidSimLoop(imap, alWrap((idx + 1)), limit, vids, nid)
			} else if (wm == 65535) {
				return xavVidSimLoop(imap, alWrap((idx + 1)), limit, map[any]any{}, 16)
			} else {
				v2, nid2 := xavVidKillMask(vids, wm, 0, nid)
				return xavVidSimLoop(imap, alWrap((idx + 1)), limit, v2, nid2)
			}
		}
	}
}

// Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`.
func xavVidMatchMaskLoop(vids XaiIntIntMap, v1 int64, v2 int64, r int64, acc int64) int64 {
	if (r >= 16) {
		return acc
	} else {
		vr := alMapGetOr(vids, r, r)
		return xavVidMatchMaskLoop(
			vids,
			v1,
			v2,
			alWrap((r + 1)),
			func() any { if ((vr == v1) || (vr == v2)) { return (acc | xavBit(r)) }; return acc }(),
		)
	}
}

// Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
// value), so `(0 1 ... 15)` means no two registers are known equal.
func xavEqIdentity() []any {
	return []any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15}
}

// Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity.
func xavEqToVids(eq0 any, r int64, m XaiIntIntMap) XaiIntIntMap {
	if (!pairp(eq0)) {
		return m
	} else if (alHead(eq0) == r) {
		return xavEqToVids(alTail(eq0), alWrap((r + 1)), m)
	} else {
		return xavEqToVids(alTail(eq0), alWrap((r + 1)), alPut(m, r, alHead(eq0)))
	}
}

// Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
// remembers the first register seen per vid), in one pass.
func xavEqCanon(vids XaiIntIntMap, r int64, first XaiIntIntMap, acc []any) []any {
	if (r >= 16) {
		return reverse(acc)
	} else {
		id := alMapGetOr(vids, r, r)
		f := alGet(first, id)
		if (f == nil) {
			return xavEqCanon(vids, alWrap((r + 1)), alPut(first, id, r), alCons(r, acc))
		} else {
			return xavEqCanon(vids, alWrap((r + 1)), first, alCons(f, acc))
		}
	}
}

// One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
// in both.
func xavEqMeetLoop(a []any, b []any, r int64, first XaiIntIntMap, acc []any) []any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else {
		k := alWrap((alWrap((alHead(a) * 16)) + alHead(b)))
		f := alGet(first, k)
		if (f == nil) {
			return xavEqMeetLoop(alTail(a), alTail(b), alWrap((r + 1)), alPut(first, k, r), alCons(r, acc))
		} else {
			return xavEqMeetLoop(alTail(a), alTail(b), alWrap((r + 1)), first, alCons(f, acc))
		}
	}
}

// Meet (intersection) of two copy partitions at a CFG join.
func xavEqMeet(a []any, b []any) []any {
	if alEqual(a, b) {
		return a
	} else {
		return xavEqMeetLoop(a, b, 0, map[any]any{}, nil)
	}
}

// Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
// fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
func xavImplKill(impl []any, wm int64, acc []any) []any {
	if (impl == nil) {
		return reverse(acc)
	} else if ((!((wm & xavBit(alHead(alHead(impl)))) == 0)) ||
		(!((wm & xavBit((alTail(alHead(impl)) & 15))) == 0))) {
		return xavImplKill(alTail(impl), wm, acc)
	} else {
		return xavImplKill(alTail(impl), wm, alCons(alHead(impl), acc))
	}
}

// Insert implication `(f . w)` into a sorted alist that holds no entry for `f`.
func xavImplAdd(impl []any, f int64, w int64, acc []any) []any {
	if ((impl == nil) || (alHead(alHead(impl)) > f)) {
		return xavAppendFast(reverse(acc), alCons(alCons(f, w), impl))
	} else {
		return xavImplAdd(alTail(impl), f, w, alCons(alHead(impl), acc))
	}
}

// Witness register an implication alist records for flag `f`, or -1.
func xavImplGet(impl []any, f int64) int64 {
	if (impl == nil) {
		return -1
	} else if (alHead(alHead(impl)) == f) {
		return alTail(alHead(impl))
	} else {
		return xavImplGet(alTail(impl), f)
	}
}

// Meet of sorted implication alists at a CFG join: keep the entries both paths carry.
func xavImplMeet(a []any, b []any, acc []any) []any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else if (alHead(alHead(a)) < alHead(alHead(b))) {
		return xavImplMeet(alTail(a), b, acc)
	} else if (alHead(alHead(a)) > alHead(alHead(b))) {
		return xavImplMeet(a, alTail(b), acc)
	} else if (alTail(alHead(a)) == alTail(alHead(b))) {
		return xavImplMeet(alTail(a), alTail(b), alCons(alHead(a), acc))
	} else {
		return xavImplMeet(alTail(a), alTail(b), acc)
	}
}

// Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
// starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
func xavImplIdiomW(imap XaiInstVec, lo int64, idx int64, f int64) int64 {
	if (alWrap((idx - 3)) < lo) {
		return -1
	} else {
		i1 := alAt(imap, alWrap((idx - 1)))
		i2 := alAt(imap, alWrap((idx - 2)))
		i3 := alAt(imap, alWrap((idx - 3)))
		if ((alHead(i1) == 140) &&
			alEqual(nth(1, i1), "e") &&
			alEqual(nth(2, i1), f) &&
			(alHead(i2) == 31) &&
			alEqual(nth(2, i2), 7) &&
			(alHead(i3) == 1) &&
			alEqual(nth(1, i3), nth(1, i2)) &&
			numberp(nth(2, i3)) &&
			(!(alEqual(nth(2, i3), nth(1, i2)))) &&
			(!(alEqual(nth(2, i3), f)))) {
			return nth(2, i3)
		} else {
			return -1
		}
	}
}

// Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
// meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
// local
func xavImplTag7W(imap XaiInstVec, lo int64, idx int64, f int64) int64 {
	if (idx <= lo) {
		return -1
	} else {
		i1 := alAt(imap, alWrap((idx - 1)))
		if ((alHead(i1) == 1) &&
			alEqual(xavI1(i1), f) &&
			alTruthy(fixnump(xavI2(i1))) &&
			(xavI2(i1) >= 0) &&
			(xavI2(i1) < 16) &&
			(!(xavI2(i1) == f))) {
			return alWrap((xavI2(i1) + 16))
		} else {
			return -1
		}
	}
}

// True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality).
// local
func xavSlotEqPureOpP(op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 1, 2, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15, 16, 21, 22, 23, 24, 25, 26, 27, 28, 263, 266, 29, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 50, 51, 52, 56, 57, 58, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 97, 99, 100, 101, 102, 114, 116, 117, 118, 119, 120, 135, 139, 140, 141, 143, 145, 148, 150, 152, 153, 154, 155, 156, 157, 163, 168, 169, 170, 179, 180, 181, 183, 184, 185, 186, 187, 189, 191, 267, 192, 193, 195, 196, 197, 199, 200, 201, 202, 203, 204, 205, 206, 210, 212, 213, 214, 215, 216, 225, 226, 238, 239, 240, 241, 242, 245, 246, 247, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 261, 262, 264, 265, 268, 269, 270, 271, 272:
		return true
	default:
		return nil
	}
}

// Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written.
// local
func xavSlotEqKillMask(slots XaiIntIntMap, wm int64) XaiIntIntMap {
	if (alLen(slots) == 0) {
		return slots
	} else if (!((wm & 32) == 0)) {
		return map[any]any{}
	} else {
		keep := ((wm ^ 65535) & 65535)
		return alMapFold(func(acc XaiIntIntMap, k int64, rm int64) XaiIntIntMap {
			nrm := (rm & keep)
			if (nrm == rm) {
				return acc
			} else if (nrm == 0) {
				return alNarrow[XaiIntIntMap](alDel(acc, k))
			} else {
				return alNarrow[XaiIntIntMap](alPut(acc, k, nrm))
			}
		}, slots, slots)
	}
}

// Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp).
// local
func xavSlotEqCopy(slots XaiIntIntMap, d int64, s int64) XaiIntIntMap {
	if (d == 5) {
		return map[any]any{}
	} else if ((d == s) || (alLen(slots) == 0)) {
		return slots
	} else {
		db := xavBitm(d)
		sb := xavBitm(s)
		ndb := ((xavBitm(d) ^ 65535) & 65535)
		return alMapFold(func(acc XaiIntIntMap, k int64, rm int64) XaiIntIntMap {
			nrm := func() any { if (!((rm & sb) == 0)) { return (rm | db) }; return (rm & ndb) }()
			if (nrm == rm) {
				return acc
			} else if (nrm == 0) {
				return alNarrow[XaiIntIntMap](alDel(acc, k))
			} else {
				return alNarrow[XaiIntIntMap](alPut(acc, k, nrm))
			}
		}, slots, slots)
	}
}

// Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
// other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
// local
func xavSlotEqStep(ins []any, vids XaiIntIntMap, slots XaiIntIntMap) XaiIntIntMap {
	op := alHead(ins)
	if (op == 1) {
		return xavSlotEqCopy(slots, xavI1(ins), xavI2(ins))
	} else if (op == 3) {
		b := xavI1(ins)
		disp := xavI2(ins)
		r := xavI3(ins)
		if (alEqual(b, 5) &&
			numberp(disp) &&
			(disp <= -16) &&
			((disp & 7) == 0) &&
			alTruthy(fixnump(r)) &&
			(r >= 0) &&
			(r < 16) &&
			(!(r == 4)) &&
			(!(r == 5))) {
			vr := alMapGetOr(vids, r, r)
			rm := (xavVidMatchMaskLoop(vids, vr, vr, 0, 0) & 65487)
			if (rm == 0) {
				return alNarrow[XaiIntIntMap](alDel(slots, disp))
			} else {
				return alNarrow[XaiIntIntMap](alPut(slots, disp, rm))
			}
		} else {
			return map[any]any{}
		}
	} else if (op == 2) {
		d := xavI1(ins)
		b := xavI2(ins)
		disp := xavI3(ins)
		if alEqual(d, 5) {
			return map[any]any{}
		} else {
			s1 := xavSlotEqKillMask(slots, xavBitm(d))
			if (alEqual(b, 5) &&
				numberp(disp) &&
				(disp <= -16) &&
				((disp & 7) == 0) &&
				alTruthy(fixnump(d)) &&
				(d >= 0) &&
				(d < 16) &&
				(!(d == 4))) {
				return alNarrow[XaiIntIntMap](alPut(s1, disp, (alMapGetOr(s1, disp, 0) | xavBitm(d))))
			} else {
				return s1
			}
		}
	} else if (op == 142) {
		b := xavI1(ins)
		disp := xavI2(ins)
		if (alEqual(b, 5) && numberp(disp) && (disp <= -16) && ((disp & 7) == 0)) {
			return alNarrow[XaiIntIntMap](alDel(slots, disp))
		} else if (alEqual(b, 5) && alEqual(disp, -8)) {
			return slots
		} else {
			return map[any]any{}
		}
	} else if alTruthy(xavSlotEqPureOpP(op)) {
		wm := xavGprWriteSuperset(ins)
		if (wm == 0) {
			return slots
		} else if (wm == 65535) {
			return map[any]any{}
		} else {
			return xavSlotEqKillMask(slots, wm)
		}
	} else {
		return map[any]any{}
	}
}

// Meet (intersection) of two rbp-slot equality maps at a CFG join.
// local
func xavSlotEqMeet(a XaiIntIntMap, b XaiIntIntMap) XaiIntIntMap {
	if ((alLen(a) == 0) || (alLen(b) == 0)) {
		return map[any]any{}
	} else if alEq(a, b) {
		return a
	} else {
		return alMapFold(func(acc XaiIntIntMap, k int64, rm int64) XaiIntIntMap {
			nrm := (rm & alMapGetOr(b, k, 0))
			if (nrm == 0) {
				return acc
			} else {
				return alNarrow[XaiIntIntMap](alPut(acc, k, nrm))
			}
		}, map[any]any{}, a)
	}
}

// Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`.
func xavSlotEqMatchList(slots XaiIntIntMap, mask int64) XaiIntList {
	if ((mask == 0) || (alLen(slots) == 0)) {
		return nil
	} else {
		return alMapFold(func(acc XaiIntList, k int64, rm int64) XaiIntList {
			if ((rm & mask) == 0) {
				return acc
			} else {
				return alCons(k, acc)
			}
		}, nil, slots)
	}
}

// Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
// starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
// implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
func xavEqiSimLoop(imap XaiInstVec, lo int64, idx int64, limit int64, vids XaiIntIntMap, nid int64, impl []any, slots XaiIntIntMap) (any, any, any) {
	if (idx >= limit) {
		return vids, impl, slots
	} else {
		ins := alAt(imap, idx)
		op := alHead(ins)
		slots2 := xavSlotEqStep(ins, vids, slots)
		if (op == 1) {
			d := xavI1(ins)
			s := xavI2(ins)
			return xavEqiSimLoop(
				imap,
				lo,
				alWrap((idx + 1)),
				limit,
				func() any { if (d == s) { return vids }; return alPut(vids, d, alMapGetOr(vids, s, s)) }(),
				nid,
				func() any { if (impl == nil) { return impl }; return xavImplKill(impl, xavBitm(d), nil) }(),
				slots2,
			)
		} else if ((alLen(vids) == 0) &&
			(impl == nil) &&
			(!(op == 141)) &&
			(!((op == 31) && alEqual(xavI2(ins), 7)))) {
			return xavEqiSimLoop(imap, lo, alWrap((idx + 1)), limit, vids, nid, nil, slots2)
		} else {
			wm := xavGprWriteSuperset(ins)
			if (wm == 0) {
				return xavEqiSimLoop(imap, lo, alWrap((idx + 1)), limit, vids, nid, impl, slots2)
			} else if (wm == 65535) {
				return xavEqiSimLoop(imap, lo, alWrap((idx + 1)), limit, map[any]any{}, 16, nil, slots2)
			} else {
				v2, nid2 := func() any { if (alLen(vids) == 0) { return alValues(vids, nid) }; return xavVidKillMask(vids, wm, 0, nid) }()
				k := func() any { if (impl == nil) { return impl }; return xavImplKill(impl, wm, nil) }()
				w := func() any {
					if ((op == 141) && numberp(xavI1(ins))) {
						return xavImplIdiomW(imap, lo, idx, xavI1(ins))
					} else if ((op == 31) && alEqual(xavI2(ins), 7) && numberp(xavI1(ins))) {
						return xavImplTag7W(imap, lo, idx, xavI1(ins))
					} else {
						return -1
					}
				}()
				return xavEqiSimLoop(
					imap,
					lo,
					alWrap((idx + 1)),
					limit,
					v2,
					nid2,
					func() any { if (w < 0) { return k }; return xavImplAdd(k, xavI1(ins), w, nil) }(),
					slots2,
				)
			}
		}
	}
}

// Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching.
func xavSlotEqSim(imap XaiInstVec, s int64, limit int64, eq0 any, slots0 XaiIntIntMap) (any, any) {
	vids, _, slots := xavEqiSimLoop(imap, s, s, limit, xavEqToVids(eq0, 0, map[any]any{}), 16, nil, slots0)
	return vids, slots
}

// Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities.
func xavEqiIdentity() []any {
	return []any{xavEqIdentity(), nil, map[any]any{}}
}

// Meet of pre-pass facts `(partition impl slots)` at a CFG join.
func xavEqiMeet(a []any, b []any) []any {
	if alEqual(a, b) {
		return a
	} else {
		return []any{
			xavEqMeet(nth(0, a), nth(0, b)),
			xavImplMeet(nth(1, a), nth(1, b), nil),
			xavSlotEqMeet(nth(2, a), nth(2, b)),
		}
	}
}

// Exit facts of block `[s, e)` entered with pre-pass facts `st`.
func xavEqiTransfer(imap XaiInstVec, s int64, e int64, st []any) []any {
	vids, impl, slots := xavEqiSimLoop(
	imap,
	s,
	s,
	e,
	xavEqToVids(nth(0, st), 0, map[any]any{}),
	16,
	nth(1, st),
	nth(2, st),
)
	return []any{
		func() any { if (alLen(vids) == 0) { return xavEqIdentity() }; return xavEqCanon(vids, 0, map[any]any{}, nil) }(),
		impl,
		slots,
	}
}

// Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
// to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
func xavImplGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, impl0 any) (any, any) {
	i0 := alWrap((e - 1))
	if ((!pairp(impl0)) || (alWrap((i0 - 1)) < s)) {
		return -1, 0
	} else {
		ins0 := alAt(imap, i0)
		ins1 := alAt(imap, alWrap((i0 - 1)))
		if (!(((alHead(ins0) == 5) || (alHead(ins0) == 6)) &&
			(alHead(ins1) == 28) &&
			numberp(nth(1, ins1)) &&
			alEqual(nth(1, ins1), nth(2, ins1)))) {
			return -1, 0
		} else {
			cc := nth(1, ins0)
			if (!(alEqual(cc, "e") || alEqual(cc, "ne"))) {
				return -1, 0
			} else {
				_, impl, _ := xavEqiSimLoop(imap, s, s, alWrap((i0 - 1)), map[any]any{}, 16, impl0, map[any]any{})
				w := xavImplGet(impl, nth(1, ins1))
				if (w < 0) {
					return -1, 0
				} else {
					tgt := nth(2, ins0)
					tk := xavLblKey(tgt)
					zpol := (w >= 16)
					onTgt := func() any { if alTruthy(zpol) { return alEqual(cc, "e") }; return alEqual(cc, "ne") }()
					blk := func() any {
						if alTruthy(onTgt) {
							if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
								return alGet(l2b, tk)
							} else {
								return -1
							}
						} else if (alTruthy(xavTrapLabelP(tgt)) || (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))) {
							return fallBlk
						} else {
							return -1
						}
					}()
					if (blk < 0) {
						return -1, 0
					} else {
						return blk, xavBit((w & 15))
					}
				}
			}
		}
	}
}

// Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
// entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
func xavEqAddrBlks(imap XaiInstVec, i int64, n int64, l2b XaiStrIntMap, acc XaiIntSet) XaiIntSet {
	if (i >= n) {
		return acc
	} else {
		ins := alAt(imap, i)
		return xavEqAddrBlks(
			imap,
			alWrap((i + 1)),
			n,
			l2b,
			func() any { if ((alHead(ins) == 15) && alHas(l2b, xavLblKey(nth(2, ins)))) { return alPut(acc, alGet(l2b, xavLblKey(nth(2, ins))), true) }; return acc }(),
		)
	}
}

// True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
// the pre-pass facts; other functions skip the pre-pass.
func xavEqHasFxTestP(imap XaiInstVec, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else {
		ins := alAt(imap, i)
		if (((alHead(ins) == 13) || (alHead(ins) == 31)) && alEqual(nth(2, ins), 7)) {
			return true
		} else {
			return xavEqHasFxTestP(imap, alWrap((i + 1)), n)
		}
	}
}

// Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity.
func xavEqProp(succs XaiIntList, out []any, addr XaiIntSet, inM map[any]any, wl XaiIntList) (any, any) {
	if (succs == nil) {
		return inM, wl
	} else {
		sb := alHead(succs)
		old := alGet(inM, sb)
		new_2 := func() any {
			if alHas(addr, sb) {
				return xavEqiIdentity()
			} else if (old == nil) {
				return out
			} else {
				return xavEqiMeet(old, out)
			}
		}()
		if alEqual(new_2, old) {
			return xavEqProp(alTail(succs), out, addr, inM, wl)
		} else {
			return xavEqProp(alTail(succs), out, addr, alPut(inM, sb, new_2), alCons(sb, wl))
		}
	}
}

// Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity).
func xavEqWl(wl XaiIntList, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJtblMeta bool, jtblMap XaiJtblMap, addr XaiIntSet, inM map[any]any, steps int64) any {
	if (wl == nil) {
		return inM
	} else if (steps <= 0) {
		return map[any]any{}
	} else {
		b := alHead(wl)
		br := alAt(bmap, b)
		out := xavEqiTransfer(imap, alHead(br), alTail(br), alGet(inM, b))
		succs, _, err, _ := xavAmirBlockSuccs(b, nb, bmap, imap, llist, l2b, fnName, hasJtblMeta, jtblMap)
		if (!(err == nil)) {
			return xavEqWl(
				alTail(wl),
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				hasJtblMeta,
				jtblMap,
				addr,
				inM,
				alWrap((steps - 1)),
			)
		} else {
			in2, wl2 := xavEqProp(succs, out, addr, inM, alTail(wl))
			return xavEqWl(
				wl2,
				nb,
				bmap,
				imap,
				llist,
				l2b,
				fnName,
				hasJtblMeta,
				jtblMap,
				addr,
				in2,
				alWrap((steps - 1)),
			)
		}
	}
}

// Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots).
func xavEqSeedRoots(bs XaiIntList, inM map[any]any) map[any]any {
	if (bs == nil) {
		return inM
	} else {
		return xavEqSeedRoots(alTail(bs), alPut(inM, alHead(bs), xavEqiIdentity()))
	}
}

// Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
// fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
// (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
// successors meet the handler path too. Only fixnum-guard edges consume the result.
func xavAmirCopyEq(n int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string, hasJtblMeta bool, jtblMap XaiJtblMap) map[any]any {
	if (!(alTruthy(xavEqHasFxTestP(imap, 0, n)))) {
		return map[any]any{}
	} else {
		addr := xavEqAddrBlks(imap, 0, n, l2b, map[any]any{})
		roots := mapKeys(addr)
		return xavEqWl(
			alCons(0, roots),
			nb,
			bmap,
			imap,
			llist,
			l2b,
			fnName,
			hasJtblMeta,
			jtblMap,
			addr,
			xavEqSeedRoots(roots, alPut(map[any]any{}, 0, xavEqiIdentity())),
			alWrap((1000 + alWrap((64 * nb)))),
		)
	}
}

// Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
// scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
// local
func xavFxSlotSkipP(ins []any, tr int64) bool {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 1, 2, 4, 14, 15, 16, 38, 40, 42, 44, 56, 120, 135, 143, 148, 163, 187, 245, 246, 247, 261:
		d := nth(1, ins)
		return (numberp(d) && (!(d == tr)) && (!(d == 5)))
	default:
		return nil
	}
}

// True when integer `x` appears in integer list `xs`.
// local
func xavFxSlotMemq(x int64, xs XaiIntList) bool {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == x) {
		return true
	} else {
		return xavFxSlotMemq(x, alTail(xs))
	}
}

// Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
// instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
// overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
// local
func xavFxGuardSlotScan(imap XaiInstVec, s int64, j int64, tr int64, killed XaiIntList) any {
	if (j < s) {
		return nil
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if ((op == 2) && (nth(1, ins) == tr) && (nth(2, ins) == 5)) {
			off := nth(3, ins)
			if (numberp(off) && ((off & 7) == 0) && (off <= -16) && (!(alTruthy(xavFxSlotMemq(off, killed))))) {
				return off
			} else {
				return nil
			}
		} else if ((op == 3) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if (!(numberp(off) && ((off & 7) == 0) && (off <= -16))) {
				return nil
			} else if ((nth(3, ins) == tr) && (!(alTruthy(xavFxSlotMemq(off, killed))))) {
				return off
			} else {
				return xavFxGuardSlotScan(imap, s, alWrap((j - 1)), tr, alCons(off, killed))
			}
		} else if ((op == 142) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if (numberp(off) && ((off & 7) == 0) && (off <= -16)) {
				return xavFxGuardSlotScan(imap, s, alWrap((j - 1)), tr, alCons(off, killed))
			} else {
				return nil
			}
		} else if ((op == 1) && (nth(1, ins) == tr) && numberp(nth(2, ins)) && (!(nth(2, ins) == 5))) {
			return xavFxGuardSlotScan(imap, s, alWrap((j - 1)), nth(2, ins), killed)
		} else if alTruthy(xavFxSlotSkipP(ins, tr)) {
			return xavFxGuardSlotScan(imap, s, alWrap((j - 1)), tr, killed)
		} else {
			return nil
		}
	}
}

// Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
// by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
// flag-setting instruction index and `kill-mask` masks out `f`.
func xavFxGuardPreJcc(imap XaiInstVec, s int64, i0 int64) (int64, int64) {
	k1 := alWrap((i0 - 1))
	if ((alWrap((i0 - 3)) >= s) &&
		alTruthy(func() any {
			a := alAt(imap, k1)
			b := alAt(imap, alWrap((i0 - 2)))
			return ((alHead(a) == 141) &&
				numberp(nth(1, a)) &&
				(nth(1, a) >= 0) &&
				(nth(1, a) < 16) &&
				(alHead(b) == 140) &&
				alEqual(nth(2, b), nth(1, a)))
		}())) {
		return alWrap((i0 - 3)), xavBitm(nth(1, alAt(imap, k1)))
	} else if ((alWrap((i0 - 2)) >= s) &&
		alTruthy(func() any {
			a := alAt(imap, k1)
			return ((alHead(a) == 140) && numberp(nth(2, a)) && (nth(2, a) >= 0) && (nth(2, a) < 16))
		}())) {
		return alWrap((i0 - 2)), xavBitm(nth(2, alAt(imap, k1)))
	} else {
		return k1, 0
	}
}

// List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
// ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
// `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
// on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
func xavFxGuardSlot(imap XaiInstVec, s int64, e int64) XaiIntList {
	i0 := alWrap((e - 1))
	if (alWrap((i0 - 2)) < s) {
		return nil
	} else {
		k, killM := xavFxGuardPreJcc(imap, s, i0)
		if (k <= s) {
			return nil
		} else {
			ins1 := alAt(imap, k)
			tr := func() any { if ((alHead(ins1) == 13) && (nth(2, ins1) == 7)) { return nth(1, ins1) }; return -1 }()
			if ((tr < 0) || (tr == 5) || (!((killM & xavBitm(tr)) == 0))) {
				return nil
			} else {
				prev := alAt(imap, alWrap((k - 1)))
				if ((alHead(prev) == 25) && (nth(1, prev) == tr) && (alWrap((k - 2)) >= s)) {
					r2 := nth(2, prev)
					s1 := xavFxGuardSlotScan(imap, s, alWrap((k - 2)), tr, nil)
					s2 := func() any { if (numberp(r2) && (!(r2 == 5)) && (!(r2 == tr))) { return xavFxGuardSlotScan(imap, s, alWrap((k - 2)), r2, nil) }; return nil }()
					if ((!(s1 == nil)) && (!(s2 == nil)) && (!(s1 == s2))) {
						return []any{s1, s2}
					} else if (!(s1 == nil)) {
						return []any{s1}
					} else if (!(s2 == nil)) {
						return []any{s2}
					} else {
						return nil
					}
				} else {
					s1 := xavFxGuardSlotScan(imap, s, alWrap((k - 1)), tr, nil)
					if (s1 == nil) {
						return nil
					} else {
						return []any{s1}
					}
				}
			}
		}
	}
}

// Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
// pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
// local
func xavFxFlagSlotFind(imap XaiInstVec, s int64, j int64, f int64, killed XaiIntList) (int64, int64, string, XaiIntList) {
	if (alWrap((j - 2)) < s) {
		return -1, -1, "", nil
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if ((op == 141) && alEqual(nth(1, ins), f)) {
			b := alAt(imap, alWrap((j - 1)))
			c := alAt(imap, alWrap((j - 2)))
			if ((alHead(b) == 140) &&
				alEqual(nth(2, b), f) &&
				(alEqual(nth(1, b), "e") || alEqual(nth(1, b), "ne")) &&
				(alHead(c) == 13) &&
				alEqual(nth(2, c), 7) &&
				numberp(nth(1, c)) &&
				(nth(1, c) >= 0) &&
				(nth(1, c) < 16) &&
				(!(nth(1, c) == 5))) {
				return alWrap((j - 2)), nth(1, c), nth(1, b), killed
			} else {
				return -1, -1, "", nil
			}
		} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if (numberp(off) && ((off & 7) == 0) && (off <= -16)) {
				return xavFxFlagSlotFind(imap, s, alWrap((j - 1)), f, alCons(off, killed))
			} else {
				return -1, -1, "", nil
			}
		} else if alTruthy(xavFxSlotSkipP(ins, f)) {
			return xavFxFlagSlotFind(imap, s, alWrap((j - 1)), f, killed)
		} else {
			return -1, -1, "", nil
		}
	}
}

// Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
// (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
func xavFxFlagSlotEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64) (int64, XaiIntList) {
	i0 := alWrap((e - 1))
	if (alWrap((i0 - 4)) < s) {
		return -1, nil
	} else {
		ins0 := alAt(imap, i0)
		op0 := alHead(ins0)
		ins1 := alAt(imap, alWrap((i0 - 1)))
		op1 := alHead(ins1)
		f := func() any {
			if ((op1 == 28) && numberp(nth(1, ins1)) && alEqual(nth(1, ins1), nth(2, ins1))) {
				return nth(1, ins1)
			} else if ((op1 == 10) && numberp(nth(1, ins1)) && alEqual(nth(2, ins1), 0)) {
				return nth(1, ins1)
			} else {
				return -1
			}
		}()
		if ((!((op0 == 5) || (op0 == 6))) ||
			(!(alEqual(nth(1, ins0), "e") || alEqual(nth(1, ins0), "ne"))) ||
			(f < 0) ||
			(f >= 16) ||
			(f == 5)) {
			return -1, nil
		} else {
			k, tr, ccS, killed := xavFxFlagSlotFind(imap, s, alWrap((i0 - 2)), f, nil)
			if (k <= s) {
				return -1, nil
			} else {
				cc := nth(1, ins0)
				tgt := nth(2, ins0)
				tk := xavLblKey(tgt)
				fallP := func() any { if alEqual(ccS, "e") { return alEqual(cc, "e") }; return alEqual(cc, "ne") }()
				flBlk := func() any {
					if alTruthy(fallP) {
						if (alTruthy(xavTrapLabelP(tgt)) || (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))) {
							return fallBlk
						} else {
							return -1
						}
					} else if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
						return alGet(l2b, tk)
					} else {
						return -1
					}
				}()
				s1 := func() any { if (flBlk < 0) { return nil }; return xavFxGuardSlotScan(imap, s, alWrap((k - 1)), tr, killed) }()
				if (s1 == nil) {
					return -1, nil
				} else {
					return flBlk, []any{s1}
				}
			}
		}
	}
}

// Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
// `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
// local
func xavFxGuardMask(imap XaiInstVec, s int64, k int64, reg int64, killM int64, eq0 any) int64 {
	km := ((65535 ^ killM) & 65535)
	if ((alWrap((k - 1)) >= s) &&
		alTruthy(func() any {
			p := alAt(imap, alWrap((k - 1)))
			return ((alHead(p) == 25) && (nth(1, p) == reg))
		}())) {
		p := alAt(imap, alWrap((k - 1)))
		r2 := nth(2, p)
		vids := xavVidSimLoop(imap, s, alWrap((k - 1)), xavEqToVids(eq0, 0, map[any]any{}), 16)
		v1 := alMapGetOr(vids, reg, reg)
		v2 := alMapGetOr(vids, r2, r2)
		return (xavVidMatchMaskLoop(vids, v1, v2, 0, 0) & km)
	} else {
		vids := xavVidSimLoop(imap, s, k, xavEqToVids(eq0, 0, map[any]any{}), 16)
		v1 := alMapGetOr(vids, reg, reg)
		return (xavVidMatchMaskLoop(vids, v1, v1, 0, 0) & km)
	}
}

// Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
// intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
// local
func xavFxGuardFindAnd7(imap XaiInstVec, s int64, j int64, tmp int64, killM int64) (int64, int64) {
	if (j < s) {
		return -1, killM
	} else {
		ins := alAt(imap, j)
		op := alHead(ins)
		if ((op == 9) || (op == 53) || (op == 59)) {
			return -1, killM
		} else if ((op == 31) && (nth(1, ins) == tmp) && (nth(2, ins) == 7)) {
			return j, killM
		} else {
			wm := xavGprWriteSuperset(ins)
			if (!((wm & xavBitm(tmp)) == 0)) {
				return -1, killM
			} else {
				return xavFxGuardFindAnd7(imap, s, alWrap((j - 1)), tmp, (killM | wm))
			}
		}
	}
}

// Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
// Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
// `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
// Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
// simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
func xavFxGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, eq0 any) (any, any) {
	i0 := alWrap((e - 1))
	if (i0 < alWrap((s + 1))) {
		return -1, 0
	} else {
		ins0 := alAt(imap, i0)
		op0 := alHead(ins0)
		fxBlk := func() any {
			if (!((op0 == 5) || (op0 == 6))) {
				return -1
			} else {
				cc := nth(1, ins0)
				tgt := nth(2, ins0)
				if alEqual(cc, "ne") {
					if (alTruthy(xavTrapLabelP(tgt)) ||
						alTruthy(func() any {
							tk := xavLblKey(tgt)
							return (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))
						}())) {
						return fallBlk
					} else {
						return -1
					}
				} else if alEqual(cc, "e") {
					tk := xavLblKey(tgt)
					if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
						return alGet(l2b, tk)
					} else {
						return -1
					}
				} else {
					return -1
				}
			}
		}()
		if (fxBlk < 0) {
			return -1, 0
		} else {
			k, killM := xavFxGuardPreJcc(imap, s, i0)
			ins1 := alAt(imap, k)
			if ((alHead(ins1) == 13) && (nth(2, ins1) == 7)) {
				return fxBlk, xavFxGuardMask(imap, s, k, nth(1, ins1), killM, eq0)
			} else if ((alHead(ins1) == 31) && (nth(2, ins1) == 7)) {
				return fxBlk, xavFxGuardMask(imap, s, k, nth(1, ins1), killM, eq0)
			} else if ((k >= alWrap((s + 1))) &&
				(((alHead(ins1) == 28) && (nth(1, ins1) == nth(2, ins1))) ||
					((alHead(ins1) == 10) && (nth(2, ins1) == 0)))) {
				j, km := xavFxGuardFindAnd7(imap, s, alWrap((k - 1)), nth(1, ins1), killM)
				if (j >= s) {
					return fxBlk, xavFxGuardMask(imap, s, j, nth(1, ins1), km, eq0)
				} else {
					return -1, 0
				}
			} else {
				return -1, 0
			}
		}
	}
}

// Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown.
// local
func xavCcNeg(cc string) string {
	__xar_case_k := cc
	switch __xar_case_k {
	case "e":
		return "ne"
	case "ne":
		return "e"
	case "g":
		return "le"
	case "le":
		return "g"
	case "ge":
		return "l"
	case "l":
		return "ge"
	case "a":
		return "be"
	case "be":
		return "a"
	case "ae":
		return "b"
	case "b":
		return "ae"
	case "s":
		return "ns"
	case "ns":
		return "s"
	case "o":
		return "no"
	case "no":
		return "o"
	default:
		return ""
	}
}

// Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`.
func xavZeroGuardSkipXmm(imap XaiInstVec, s int64, k int64) int64 {
	if (k < s) {
		return k
	} else {
		__xar_case_k := alHead(alAt(imap, k))
		switch __xar_case_k {
		case 94, 95, 96, 97, 98, 152, 168, 180:
			return xavZeroGuardSkipXmm(imap, s, alWrap((k - 1)))
		default:
			return k
		}
	}
}

// Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
// guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
// fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
// r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
// r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
// pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
// local
func xavZeroGuardShape(imap XaiInstVec, s int64, i0 int64) (int64, string, bool) {
	k := xavZeroGuardSkipXmm(imap, s, alWrap((i0 - 1)))
	if (k < s) {
		return -1, "", nil
	} else {
		cc0 := nth(1, alAt(imap, i0))
		ins1 := alAt(imap, k)
		op1 := alHead(ins1)
		if ((op1 == 28) && numberp(nth(1, ins1)) && alEqual(nth(1, ins1), nth(2, ins1))) {
			return nth(1, ins1), cc0, true
		} else if ((op1 == 10) &&
			numberp(nth(1, ins1)) &&
			numberp(nth(2, ins1)) &&
			(!(f64p(nth(2, ins1)))) &&
			alTruthy(xavI32OkP(nth(2, ins1))) &&
			((nth(2, ins1) & 7) == 0)) {
			return nth(1, ins1), cc0, true
		} else if ((op1 == 31) &&
			numberp(nth(1, ins1)) &&
			numberp(nth(2, ins1)) &&
			(!(f64p(nth(2, ins1)))) &&
			alTruthy(xavI32OkP(nth(2, ins1)))) {
			return nth(1, ins1), cc0, nil
		} else if (((op1 == 25) || (op1 == 26) || (op1 == 27)) &&
			alTruthy(xavRegOkP(nth(1, ins1))) &&
			alTruthy(xavRegOkP(nth(2, ins1)))) {
			return nth(1, ins1), cc0, nil
		} else if ((op1 == 141) && numberp(nth(1, ins1)) && (alWrap((k - 1)) >= s)) {
			ins2 := alAt(imap, alWrap((k - 1)))
			r := nth(1, ins1)
			if (!((alHead(ins2) == 140) && stringp(nth(1, ins2)) && alEqual(nth(2, ins2), r))) {
				return -1, "", nil
			} else if alEqual(cc0, nth(1, ins2)) {
				return r, "ne", nil
			} else if alEqual(cc0, xavCcNeg(nth(1, ins2))) {
				return r, "e", nil
			} else {
				return -1, "", nil
			}
		} else if ((op1 == 140) && stringp(nth(1, ins1)) && numberp(nth(2, ins1)) && (alWrap((k - 2)) >= s)) {
			ins2 := alAt(imap, alWrap((k - 1)))
			ins3 := alAt(imap, alWrap((k - 2)))
			r := nth(2, ins1)
			if (!(((alHead(ins2) == 10) || (alHead(ins2) == 22)) &&
				(alHead(ins3) == 163) &&
				alEqual(nth(1, ins3), r) &&
				alEqual(nth(2, ins3), r))) {
				return -1, "", nil
			} else if alEqual(cc0, nth(1, ins1)) {
				return r, "ne", nil
			} else if alEqual(cc0, xavCcNeg(nth(1, ins1))) {
				return r, "e", nil
			} else {
				return -1, "", nil
			}
		} else {
			return -1, "", nil
		}
	}
}

// Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
// `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
// `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
// (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
// copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
// `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
func xavZeroGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64, eq0 any) (any, any) {
	i0 := alWrap((e - 1))
	if ((i0 < alWrap((s + 1))) || (!((alHead(alAt(imap, i0)) == 5) || (alHead(alAt(imap, i0)) == 6)))) {
		return -1, 0
	} else {
		r, cc, copiesP := xavZeroGuardShape(imap, s, i0)
		if ((r < 0) || (r >= 16)) {
			return -1, 0
		} else {
			tgt := nth(2, alAt(imap, i0))
			tk := xavLblKey(tgt)
			zBlk := func() any {
				if alEqual(cc, "ne") {
					if (alTruthy(xavTrapLabelP(tgt)) || (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk)))) {
						return fallBlk
					} else {
						return -1
					}
				} else if alEqual(cc, "e") {
					if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) {
						return alGet(l2b, tk)
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			if (zBlk < 0) {
				return -1, 0
			} else if (!alTruthy(copiesP)) {
				return zBlk, xavBitm(r)
			} else {
				vids := xavVidSimLoop(imap, s, alWrap((i0 - 1)), xavEqToVids(eq0, 0, map[any]any{}), 16)
				v1 := alMapGetOr(vids, r, r)
				return zBlk, xavVidMatchMaskLoop(vids, v1, v1, 0, 0)
			}
		}
	}
}

// Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
// comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
func xavNonnilGuardEdge(imap XaiInstVec, s int64, e int64, l2b XaiStrIntMap, fallBlk int64) (int64, int64) {
	i0 := alWrap((e - 1))
	if ((i0 < alWrap((s + 1))) || (!((alHead(alAt(imap, i0)) == 5) || (alHead(alAt(imap, i0)) == 6)))) {
		return -1, -1
	} else {
		ins0 := alAt(imap, i0)
		ins1 := alAt(imap, alWrap((i0 - 1)))
		cc := nth(1, ins0)
		tgt := nth(2, ins0)
		r := func() any {
			if ((alHead(ins1) == 10) &&
				numberp(nth(1, ins1)) &&
				numberp(nth(2, ins1)) &&
				(!(f64p(nth(2, ins1)))) &&
				alTruthy(xavI32OkP(nth(2, ins1)))) {
				return nth(1, ins1)
			} else {
				return -1
			}
		}()
		if ((r < 0) || (r >= 16)) {
			return -1, -1
		} else {
			imm := nth(2, ins1)
			tk := xavLblKey(tgt)
			tBlk := func() any { if (alHas(l2b, tk) && (!(alGet(l2b, tk) == fallBlk))) { return alGet(l2b, tk) }; return -1 }()
			fBlk := func() any { if (alTruthy(xavTrapLabelP(tgt)) || (tBlk >= 0)) { return fallBlk }; return -1 }()
			nnBlk := func() any {
				if alEqual(cc, "e") {
					if (imm == 7) {
						return fBlk
					} else {
						return tBlk
					}
				} else if alEqual(cc, "ne") {
					if (imm == 7) {
						return tBlk
					} else {
						return fBlk
					}
				} else if alEqual(cc, "l") {
					if (imm > 7) {
						return fBlk
					} else {
						return tBlk
					}
				} else if alEqual(cc, "le") {
					if (imm >= 7) {
						return fBlk
					} else {
						return tBlk
					}
				} else if alEqual(cc, "g") {
					if (imm >= 7) {
						return tBlk
					} else {
						return fBlk
					}
				} else if alEqual(cc, "ge") {
					if (imm > 7) {
						return tBlk
					} else {
						return fBlk
					}
				} else {
					return -1
				}
			}()
			if (nnBlk < 0) {
				return -1, -1
			} else {
				return nnBlk, r
			}
		}
	}
}

// True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`.
func xavA64ScloMarkP(c int64) bool {
	return ((c <= -281474976711000) && (c >= -281474976712023))
}

// Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1.
func xavA64XstrBaseLen(c int64) int64 {
	if ((c <= -281474976720001) && (c >= -281474993497215)) {
		return alWrap((-281474976720000 - c))
	} else {
		return -1
	}
}

// Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1.
func xavA64XstrPayRem(c int64) int64 {
	if ((c <= -281474995000001) && (c >= -281475011777215)) {
		return alWrap((-281474995000000 - c))
	} else {
		return -1
	}
}

// True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots.
func xavA64RoMarkP(v int64) bool {
	return ((v == -281474976710667) ||
		alTruthy(xavA64ScloMarkP(v)) ||
		(xavA64XstrBaseLen(v) > 0) ||
		(xavA64XstrPayRem(v) > 0))
}

// Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
// payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
func xavA64XstrStepAdd(op AlSym, ins []any, sc int64) int64 {
	delta := func() any {
		if (alEq(op, alSym("add-i")) && alTruthy(fixnump(xavI3(ins))) && (xavI3(ins) >= 0)) {
			return xavI3(ins)
		} else if (alEq(op, alSym("add-i12")) && alTruthy(fixnump(xavI3(ins))) && (xavI3(ins) >= 1)) {
			return alWrap((4096 * xavI3(ins)))
		} else {
			return -1
		}
	}()
	blen := xavA64XstrBaseLen(sc)
	rem0 := xavA64XstrPayRem(sc)
	if (delta < 0) {
		return 0
	} else if ((blen > 0) && (delta >= 14)) {
		rem := alWrap((blen - alWrap((delta - 14))))
		if (rem > 0) {
			return alWrap((-281474995000000 - rem))
		} else {
			return 0
		}
	} else if (rem0 > 0) {
		rem := alWrap((rem0 - delta))
		if (rem > 0) {
			return alWrap((-281474995000000 - rem))
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
// using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
func xavA64RoLoadBoundedP(ins []any, bc int64, ub0 int64) bool {
	op := alHead(ins)
	ub := (ub0 & 2147483647)
	if (alEq(op, alSym("ldur-d")) || alEq(op, alSym("ldr-d"))) {
		off := xavI3(ins)
		blen := xavA64XstrBaseLen(bc)
		rem := xavA64XstrPayRem(bc)
		return (alTruthy(fixnump(off)) &&
			(((off == 0) && (bc == -281474976710667)) ||
				((blen > 0) && (off >= 14) && (alWrap((off - 6)) <= blen)) ||
				((rem > 0) && (off >= 0) && (alWrap((off + 8)) <= rem))))
	} else if (alEq(op, alSym("ldr-rd")) ||
		alEq(op, alSym("ldr-rb")) ||
		alEq(op, alSym("ldr-rx")) ||
		alEq(op, alSym("ldr-rw")) ||
		alEq(op, alSym("ldr-rh"))) {
		rem := xavA64XstrPayRem(bc)
		sh := xavI4(ins)
		w := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("ldr-rd"), alSym("ldr-rx"):
				return 8
			case alSym("ldr-rw"):
				return 4
			case alSym("ldr-rh"):
				return 2
			default:
				return 1
			}
		}()
		return ((rem > 0) &&
			(ub > 0) &&
			alTruthy(fixnump(sh)) &&
			alTruthy(func() any {
				if (sh == 0) {
					return (alWrap((alWrap((ub - 1)) + w)) <= rem)
				} else if (sh == 1) {
					return (alWrap((ub * w)) <= rem)
				} else {
					return nil
				}
			}()))
	} else {
		return nil
	}
}

// Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`.
func xavA64RoLoadOkP(ins []any, bc int64, ubnds XaiIntIntMap, um int64) bool {
	if (bc >= -281474976710666) {
		return nil
	} else {
		op := alHead(ins)
		ub := func() any {
			if (alEq(op, alSym("ldr-rd")) ||
				alEq(op, alSym("ldr-rb")) ||
				alEq(op, alSym("ldr-rx")) ||
				alEq(op, alSym("ldr-rw")) ||
				alEq(op, alSym("ldr-rh"))) {
				di := xavI3(ins)
				if (alTruthy(fixnump(di)) && (di >= 0) && (di < 31) && (!((um & xavBit(di)) == 0))) {
					return alGet(ubnds, di)
				} else {
					return 0
				}
			} else {
				return 0
			}
		}()
		return xavA64RoLoadBoundedP(ins, bc, ub)
	}
}

// Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`.
func xavA64RoSaLoadOkP(ins []any, spOff any) bool {
	if (spOff == nil) {
		return nil
	} else {
		op := alHead(ins)
		b := xavI2(ins)
		bc := func() any { if alTruthy(fixnump(b)) { return alMapGetOr(spOff, alWrap((300 + b)), 0) }; return 0 }()
		if (bc >= -281474976710666) {
			return nil
		} else {
			ub := func() any {
				if (alEq(op, alSym("ldr-rd")) ||
					alEq(op, alSym("ldr-rb")) ||
					alEq(op, alSym("ldr-rx")) ||
					alEq(op, alSym("ldr-rw")) ||
					alEq(op, alSym("ldr-rh"))) {
					di := xavI3(ins)
					if alTruthy(fixnump(di)) {
						return alMapGetOr(spOff, alWrap((500 + di)), 0)
					} else {
						return 0
					}
				} else {
					return 0
				}
			}()
			return xavA64RoLoadBoundedP(ins, bc, ub)
		}
	}
}

// Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
// so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
func xavA64UbndAluVal(op AlSym, ins []any, sub0 int64) int64 {
	sub := (sub0 & 2147483647)
	hi := (sub0 & 2147483648)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("and-bm"):
		immr := xavI3(ins)
		imms := xavI4(ins)
		if ((immr == 0) && (imms >= 0) && (imms <= 30)) {
			return alWrap(alShl(1, alWrap((imms + 1))))
		} else if ((immr > 0) &&
			(immr < 64) &&
			(imms >= 0) &&
			(imms < immr) &&
			(alWrap((alWrap((64 - immr)) + alWrap((imms + 1)))) <= 31)) {
			return alWrap((alWrap(alShl(alWrap((alWrap(alShl(1, alWrap((imms + 1)))) - 1)), alWrap((64 - immr)))) + 1))
		} else if (sub > 0) {
			return sub0
		} else {
			return 0
		}
	case alSym("ubfm"):
		immr := xavI3(ins)
		imms := xavI4(ins)
		if ((imms == 63) && (immr >= 33)) {
			return alWrap(alShl(1, alWrap((64 - immr))))
		} else if ((imms >= immr) && (alWrap((imms - immr)) <= 30)) {
			return alWrap(alShl(1, alWrap((alWrap((imms - immr)) + 1))))
		} else if ((sub > 0) && (immr == alWrap((imms + 1))) && (immr >= 34) && (immr <= 63)) {
			sh := alWrap((64 - immr))
			mx := alWrap((sub - 1))
			if (mx <= alShr(2147483646, sh)) {
				return (2147483648 | alWrap((alWrap(alShl(mx, sh)) + 1)))
			} else {
				return 0
			}
		} else {
			return 0
		}
	case alSym("sbfm"):
		immr := xavI3(ins)
		imms := xavI4(ins)
		if ((sub > 0) && (imms == 63) && (immr >= 1) && (immr <= 31)) {
			return (hi | alWrap((alShr(alWrap((sub - 1)), immr) + 1)))
		} else {
			return 0
		}
	case alSym("add-i"):
		k := xavI3(ins)
		if ((sub > 0) && alTruthy(fixnump(k)) && (k >= 0) && (k <= alWrap((2147483647 - sub)))) {
			return (2147483648 | alWrap((sub + k)))
		} else {
			return 0
		}
	default:
		return 0
	}
}

// Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
// alignment bitmask stored under key `100` via bitwise `and`.
func xavA64HpPreMerge(a XaiIntIntMap, b XaiIntIntMap) XaiIntIntMap {
	if alEq(a, b) {
		return a
	} else if ((alLen(a) == 0) || (alLen(b) == 0)) {
		return map[any]any{}
	} else {
		a8 := (alMapGetOr(a, 100, 0) & alMapGetOr(b, 100, 0))
		m0 := alMapFold(func(acc XaiIntIntMap, k int64, v int64) XaiIntIntMap {
			if ((k < 31) && alHas(b, k) && (v == alGet(b, k))) {
				return alNarrow[XaiIntIntMap](alPut(acc, k, v))
			} else {
				return acc
			}
		}, map[any]any{}, a)
		if (a8 == 0) {
			return m0
		} else {
			return alNarrow[XaiIntIntMap](alPut(m0, 100, a8))
		}
	}
}

// Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
// non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
func xavA64HpPreStep(ins []any, hpPre XaiIntIntMap, consts XaiIntIntMap, ubnds XaiIntIntMap, um int64, wmask int64) XaiIntIntMap {
	if (!((wmask & (xavBit(27) | xavBit(26))) == 0)) {
		return map[any]any{}
	} else {
		op := alHead(ins)
		hp0 := func() any {
			if (alLen(hpPre) == 0) {
				return hpPre
			} else {
				return alMapFold(func(acc XaiIntIntMap, k int64, _v any) XaiIntIntMap {
					if ((k < 31) && (!((wmask & xavBit(k)) == 0))) {
						return alNarrow[XaiIntIntMap](alDel(acc, k))
					} else {
						return acc
					}
				}, hpPre, hpPre)
			}
		}()
		a8In := alMapGetOr(hpPre, 100, 0)
		a80 := (a8In & (wmask ^ 2147483647))
		rd := func() any { if (pairp(alTail(ins)) && alTruthy(fixnump(xavI1(ins)))) { return xavI1(ins) }; return -1 }()
		a8Gen := func() any {
			if ((rd < 0) || (rd >= 31)) {
				return 0
			} else if (alEq(op, alSym("and-bm")) && alEqual(xavI3(ins), 61) && alEqual(xavI4(ins), 60)) {
				return xavBit(rd)
			} else if (alEq(op, alSym("ubfm")) &&
				alTruthy(fixnump(xavI3(ins))) &&
				alTruthy(fixnump(xavI4(ins))) &&
				(xavI3(ins) >= 1) &&
				(xavI3(ins) <= 61) &&
				(xavI4(ins) >= 0) &&
				(xavI4(ins) < xavI3(ins))) {
				return xavBit(rd)
			} else if (alEq(op, alSym("mov-rr")) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(xavI2(ins) < 31) &&
				(!((a8In & xavBit(xavI2(ins))) == 0))) {
				return xavBit(rd)
			} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("sub-i"))) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(xavI2(ins) < 31) &&
				(!((a8In & xavBit(xavI2(ins))) == 0)) &&
				((xavI3(ins) & 7) == 0)) {
				return xavBit(rd)
			} else if ((alEq(op, alSym("add-i12")) || alEq(op, alSym("sub-i12"))) &&
				alTruthy(fixnump(xavI2(ins))) &&
				(xavI2(ins) < 31) &&
				(!((a8In & xavBit(xavI2(ins))) == 0))) {
				return xavBit(rd)
			} else {
				return 0
			}
		}()
		a81 := (a80 | a8Gen)
		hp1 := func() any {
			if (!(a81 == 0)) {
				return alPut(hp0, 100, a81)
			} else if alHas(hp0, 100) {
				return alDel(hp0, 100)
			} else {
				return hp0
			}
		}()
		if ((rd < 0) || (rd >= 31)) {
			return hp1
		} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) && (xavI2(ins) == 27)) {
			d := func() any { if alEq(op, alSym("add-i12")) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
			if ((d > 0) && ((d & 7) == 0) && (d <= 1073741824)) {
				return alNarrow[XaiIntIntMap](alPut(hp1, rd, d))
			} else {
				return hp1
			}
		} else if ((alEq(op, alSym("add-i")) || alEq(op, alSym("add-i12"))) &&
			(xavI2(ins) < 31) &&
			alHas(hpPre, xavI2(ins))) {
			b := alGet(hpPre, xavI2(ins))
			d := func() any { if alEq(op, alSym("add-i12")) { return alWrap((xavI3(ins) * 4096)) }; return xavI3(ins) }()
			if ((b > 0) && ((b & 7) == 0) && (d > 0) && ((d & 7) == 0) && (alWrap((b + d)) <= 1073741824)) {
				return alNarrow[XaiIntIntMap](alPut(hp1, rd, alWrap((b + d))))
			} else {
				return hp1
			}
		} else if ((alEq(op, alSym("add-r")) || alEq(op, alSym("add-ext"))) && (xavI2(ins) == 27)) {
			rm := xavI3(ins)
			if alHas(consts, rm) {
				c := alGet(consts, rm)
				if ((c > 0) && (c <= 1073741824) && ((c & 7) == 0)) {
					return alNarrow[XaiIntIntMap](alPut(hp1, rd, c))
				} else {
					return hp1
				}
			} else if ((rm < 31) &&
				(!((um & xavBit(rm)) == 0)) &&
				(!((a8In & xavBit(rm)) == 0)) &&
				alTruthy(func() any {
					u := (alGet(ubnds, rm) & 2147483647)
					return ((u > 0) && (u <= 1073741824))
				}())) {
				return alNarrow[XaiIntIntMap](alPut(hp1, rd, -1))
			} else {
				return hp1
			}
		} else {
			return hp1
		}
	}
}

// Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`).
func xavA64ConstsInvalCset(consts XaiIntIntMap, wmask int64) XaiIntIntMap {
	if ((wmask == 0) || (!(alHas(consts, 5030)))) {
		return consts
	} else {
		c1 := alMapFold(func(m XaiIntIntMap, k int64, v int64) XaiIntIntMap {
			if ((k >= 5000) &&
				(k < 5030) &&
				(!((wmask & (xavBit(alWrap((k - 5000))) | xavBit((alShr(v, 12) & 31)))) == 0))) {
				return alNarrow[XaiIntIntMap](alDel(m, k))
			} else {
				return m
			}
		}, consts, consts)
		if alTruthy(alMapFold(func(a bool, k int64, _v any) bool {
			return (alTruthy(a) || ((k >= 5000) && (k < 5030)))
		}, nil, c1)) {
			return c1
		} else {
			return alNarrow[XaiIntIntMap](alDel(c1, 5030))
		}
	}
}

// Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`.
// local
func xavA64LmodDataFns(items []any, dmap XaiStrIntMap, fmap map[any]any) (XaiStrIntMap, map[any]any) {
	if (items == nil) {
		return dmap, fmap
	} else {
		it := alHead(items)
		h := func() any { if pairp(it) { return xavAirId(alHead(it)) }; return "" }()
		if (alEqual(h, "data") && (xavListLen(it) >= 4)) {
			dn := xavAirId(nth(1, it))
			dk := xavAirId(nth(2, it))
			p := nth(3, it)
			bl := func() any {
				if (alEqual(dk, "string") || alEqual(dk, "bytes")) {
					if stringp(p) {
						return alLen(p)
					} else if vecp(p) {
						return alLen(p)
					} else if pairp(p) {
						return xavListLen(p)
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			return xavA64LmodDataFns(
				alTail(items),
				func() any { if (bl >= 0) { return alPut(dmap, dn, bl) }; return dmap }(),
				fmap,
			)
		} else if (alEqual(h, "func") && pairp(alTail(it))) {
			return xavA64LmodDataFns(alTail(items), dmap, alPut(fmap, xavAirId(nth(1, it)), it))
		} else {
			return xavA64LmodDataFns(alTail(items), dmap, fmap)
		}
	}
}

// Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "".
// local
func xavA64AirConstDataNm(ains any) string {
	if (pairp(ains) && alEqual(xavAirId(alHead(ains)), "=") && pairp(alTail(alTail(ains)))) {
		rhs := nth(2, ains)
		if (pairp(rhs) &&
			(alEqual(xavAirId(alHead(rhs)), "h.const") || alEqual(xavAirId(alHead(rhs)), "l.const")) &&
			pairp(alTail(rhs)) &&
			pairp(nth(1, rhs)) &&
			alEqual(xavAirId(alHead(nth(1, rhs))), "data") &&
			pairp(alTail(nth(1, rhs)))) {
			return xavAirId(nth(1, nth(1, rhs)))
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`.
// local
func xavA64AirFnBvecs(afn any) []any {
	b0 := func() any { if (pairp(afn) && (xavListLen(afn) >= 5)) { return alTail(alTail(alTail(alTail(alTail(afn))))) }; return nil }()
	blks := func() any { if (pairp(b0) && pairp(alHead(b0)) && alEqual(xavAirId(alHead(alHead(b0))), "attrs")) { return alTail(b0) }; return b0 }()
	return alApply(vec, reverse(
		xavListFold(
			func(acc []any, bf any) []any {
				if (pairp(bf) && alEqual(xavAirId(alHead(bf)), "block") && (xavListLen(bf) >= 3)) {
					i0 := alTail(alTail(alTail(bf)))
					is := func() any { if (pairp(i0) && pairp(alHead(i0)) && alEqual(xavAirId(alHead(alHead(i0))), "attrs")) { return alTail(i0) }; return i0 }()
					return alCons(alApply(vec, is), acc)
				} else {
					return acc
				}
			},
			nil,
			blks,
		),
	))
}

// Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil.
// local
func xavA64ImapFind(entries []any, idx int64) any {
	if (entries == nil) {
		return nil
	} else {
		e := alHead(entries)
		if (pairp(e) &&
			(xavListLen(e) >= 5) &&
			alTruthy(fixnump(nth(3, e))) &&
			alTruthy(fixnump(nth(4, e))) &&
			(nth(3, e) <= idx) &&
			(idx < nth(4, e))) {
			return alCons(nth(0, e), nth(1, e))
		} else {
			return xavA64ImapFind(alTail(entries), idx)
		}
	}
}

// Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
// exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
// local
func xavA64ScanXstrFn(insts []any, idx int64, entries []any, bvecs []any, dmap XaiStrIntMap, xlens XaiStrIntMap) XaiStrIntMap {
	if (insts == nil) {
		return xlens
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			alEq(alHead(ins), alSym("adr-lbl-add")) &&
			alEqual(xavI3(ins), 2) &&
			stringp(xavI2(ins)) &&
			alTruthy(xavAmirUserNsP(xavI2(ins), "xstr_"))) {
			lbl := xavI2(ins)
			loc := xavA64ImapFind(entries, idx)
			bl := func() any {
				if (pairp(loc) &&
					alTruthy(fixnump(alHead(loc))) &&
					alTruthy(fixnump(alTail(loc))) &&
					(alHead(loc) >= 0) &&
					(alHead(loc) < alLen(bvecs))) {
					iv := alAt(bvecs, alHead(loc))
					if ((alTail(loc) >= 0) && (alTail(loc) < alLen(iv))) {
						dn := xavA64AirConstDataNm(alAt(iv, alTail(loc)))
						if alEqual(dn, "") {
							return -1
						} else {
							return alMapGetOr(dmap, dn, -1)
						}
					} else {
						return -1
					}
				} else {
					return -1
				}
			}()
			nv := func() any {
				if (bl < 0) {
					return -1
				} else if alHas(xlens, lbl) {
					if (alGet(xlens, lbl) == bl) {
						return bl
					} else {
						return -1
					}
				} else {
					return bl
				}
			}()
			return xavA64ScanXstrFn(alTail(insts), alWrap((idx + 1)), entries, bvecs, dmap, alPut(xlens, lbl, nv))
		} else {
			return xavA64ScanXstrFn(alTail(insts), alWrap((idx + 1)), entries, bvecs, dmap, xlens)
		}
	}
}

// True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`.
// local
func xavA64InstsHasXstrP(insts []any, fl int64) bool {
	if (!(fl == 0)) {
		return true
	} else if (insts == nil) {
		return nil
	} else {
		ins := alHead(insts)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		f1 := func() any {
			if (alEq(op, alSym("adr-lbl-add")) &&
				alEqual(xavI3(ins), 2) &&
				stringp(xavI2(ins)) &&
				alTruthy(xavAmirUserNsP(xavI2(ins), "xstr_"))) {
				return 1
			} else {
				return fl
			}
		}()
		return xavA64InstsHasXstrP(alTail(insts), f1)
	}
}

// Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`.
// local
func xavA64XstrLensLoop(fents []any, roSet XaiStrSet, dmap XaiStrIntMap, fmap map[any]any, xlens XaiStrIntMap) XaiStrIntMap {
	if (fents == nil) {
		return xlens
	} else {
		fe := alHead(fents)
		nm := func() any { if (pairp(fe) && stringp(nth(0, fe))) { return nth(0, fe) }; return "" }()
		if (alEqual(nm, "") ||
			(!(xavListLen(fe) == 7)) ||
			(!(pairp(nth(4, fe)))) ||
			(!(alTruthy(xavA64InstsHasXstrP(nth(4, fe), 0))))) {
			return xavA64XstrLensLoop(alTail(fents), roSet, dmap, fmap, xlens)
		} else {
			ev := nth(6, fe)
			sec := func() any {
				if (pairp(ev) && pairp(alTail(ev)) && pairp(alTail(alTail(ev)))) {
					return xavListFold(
						func(acc any, x any) any {
							if ((acc == nil) && pairp(x) && alEqual(xavAirId(alHead(x)), "csp-v1")) {
								return x
							} else {
								return acc
							}
						},
						nil,
						alTail(alTail(ev)),
					)
				} else {
					return nil
				}
			}()
			im := func() any { if (pairp(sec) && (xavListLen(sec) >= 4)) { return nth(3, sec) }; return nil }()
			fnf := func() any { if (pairp(im) && pairp(alTail(im))) { return nth(1, im) }; return nil }()
			afn := func() any { if (pairp(fnf) && alEqual(xavAirId(alHead(fnf)), "fn") && pairp(alTail(fnf))) { return alMapGetOr(fmap, xavAirId(nth(1, fnf)), nil) }; return nil }()
			if (afn == nil) {
				return xavA64XstrLensLoop(alTail(fents), roSet, dmap, fmap, xlens)
			} else {
				return xavA64XstrLensLoop(
					alTail(fents),
					roSet,
					dmap,
					fmap,
					xavA64ScanXstrFn(nth(4, fe), 0, alTail(alTail(im)), xavA64AirFnBvecs(afn), dmap, xlens),
				)
			}
		}
	}
}

// Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
// so literal exemptions fail closed without AIR data).
func xavA64BuildXstrLens(mirFns []any, lmod any, roSet XaiStrSet) XaiStrIntMap {
	if ((lmod == nil) || (!pairp(lmod)) || (!pairp(alTail(lmod)))) {
		return map[any]any{}
	} else {
		dmap, fmap := xavA64LmodDataFns(alTail(alTail(lmod)), map[any]any{}, map[any]any{})
		if (alLen(dmap) == 0) {
			return map[any]any{}
		} else {
			return xavA64XstrLensLoop(mirFns, roSet, dmap, fmap, map[any]any{})
		}
	}
}

// True when every element of vector `v[i..n)` is a fixnum (`fixnump`).
// local
func xavA64FixvecElemsOkP(v []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if (!(alTruthy(fixnump(alAt(v, i))))) {
		return nil
	} else {
		return xavA64FixvecElemsOkP(v, alWrap((i + 1)), n)
	}
}

// Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`.
// local
func xavA64LmodFixvecs(xs any, fv XaiStrSet, fmap map[any]any) (XaiStrSet, map[any]any) {
	if (!pairp(xs)) {
		return fv, fmap
	} else {
		it := alHead(xs)
		if pairp(it) {
			tag := xavAirId(alHead(it))
			if (alEqual(tag, "data") &&
				(xavListLen(it) >= 4) &&
				alEqual(xavAirId(nth(2, it)), "vec") &&
				vecp(nth(3, it)) &&
				alTruthy(xavA64FixvecElemsOkP(nth(3, it), 0, alLen(nth(3, it))))) {
				return xavA64LmodFixvecs(alTail(xs), alPut(fv, xavAirId(nth(1, it)), true), fmap)
			} else if (alEqual(tag, "func") && (xavListLen(it) >= 5)) {
				return xavA64LmodFixvecs(alTail(xs), fv, alPut(fmap, xavAirId(nth(1, it)), it))
			} else {
				return xavA64LmodFixvecs(alTail(xs), fv, fmap)
			}
		} else {
			return xavA64LmodFixvecs(alTail(xs), fv, fmap)
		}
	}
}

// True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load.
// local
func xavA64InstsHasXqP(insts []any) bool {
	if (insts == nil) {
		return nil
	} else if (pairp(alHead(insts)) &&
		alEq(alHead(alHead(insts)), alSym("adr-ldr-x")) &&
		stringp(xavI2(alHead(insts))) &&
		alTruthy(xavAmirUserNsP(xavI2(alHead(insts)), "xq_"))) {
		return true
	} else {
		return xavA64InstsHasXqP(alTail(insts))
	}
}

// Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
// (`-1` on any missing/non-fixvec use to fail closed).
// local
func xavA64ScanFxvFn(insts []any, idx int64, entries []any, bvecs []any, fv XaiStrSet, acc XaiStrIntMap) XaiStrIntMap {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			alEq(alHead(ins), alSym("adr-ldr-x")) &&
			stringp(xavI2(ins)) &&
			alTruthy(xavAmirUserNsP(xavI2(ins), "xq_"))) {
			lbl := xavI2(ins)
			loc := xavA64ImapFind(entries, idx)
			ok := alAnd(
				pairp(loc),
				func() any {
					return alAnd(
						fixnump(alHead(loc)),
						func() any {
							return alAnd(
								fixnump(alTail(loc)),
								func() any {
									return alAnd(
										(alHead(loc) >= 0),
										func() any {
											return alAnd(
												(alHead(loc) < alLen(bvecs)),
												func() any {
													return func() any {
														iv := alAt(bvecs, alHead(loc))
														return alAnd(
															(alTail(loc) >= 0),
															func() any {
																return alAnd(
																	(alTail(loc) < alLen(iv)),
																	func() any {
																		return func() any {
																			dn := xavA64AirConstDataNm(alAt(iv, alTail(loc)))
																			return ((!(alEqual(dn, ""))) && alHas(fv, dn))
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
								},
							)
						},
					)
				},
			)
			nv := func() any {
				if (!alTruthy(ok)) {
					return -1
				} else if alHas(acc, lbl) {
					if (alGet(acc, lbl) == 256) {
						return 256
					} else {
						return -1
					}
				} else {
					return 256
				}
			}()
			return xavA64ScanFxvFn(alTail(insts), alWrap((idx + 1)), entries, bvecs, fv, alPut(acc, lbl, nv))
		} else {
			return xavA64ScanFxvFn(alTail(insts), alWrap((idx + 1)), entries, bvecs, fv, acc)
		}
	}
}

// Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`.
// local
func xavA64FxvLoop(fents []any, fv XaiStrSet, fmap map[any]any, acc XaiStrIntMap) XaiStrIntMap {
	if (fents == nil) {
		return acc
	} else {
		fe := alHead(fents)
		if ((!pairp(fe)) ||
			(!(xavListLen(fe) == 7)) ||
			(!(pairp(nth(4, fe)))) ||
			(!(alTruthy(xavA64InstsHasXqP(nth(4, fe)))))) {
			return xavA64FxvLoop(alTail(fents), fv, fmap, acc)
		} else {
			ev := nth(6, fe)
			sec := func() any {
				if (pairp(ev) && pairp(alTail(ev)) && pairp(alTail(alTail(ev)))) {
					return xavListFold(
						func(a any, x any) any {
							if ((a == nil) && pairp(x) && alEqual(xavAirId(alHead(x)), "csp-v1")) {
								return x
							} else {
								return a
							}
						},
						nil,
						alTail(alTail(ev)),
					)
				} else {
					return nil
				}
			}()
			im := func() any { if (pairp(sec) && (xavListLen(sec) >= 4)) { return nth(3, sec) }; return nil }()
			fnf := func() any { if (pairp(im) && pairp(alTail(im))) { return nth(1, im) }; return nil }()
			afn := func() any { if (pairp(fnf) && alEqual(xavAirId(alHead(fnf)), "fn") && pairp(alTail(fnf))) { return alMapGetOr(fmap, xavAirId(nth(1, fnf)), nil) }; return nil }()
			if (afn == nil) {
				return xavA64FxvLoop(alTail(fents), fv, fmap, acc)
			} else {
				return xavA64FxvLoop(
					alTail(fents),
					fv,
					fmap,
					xavA64ScanFxvFn(nth(4, fe), 0, alTail(alTail(im)), xavA64AirFnBvecs(afn), fv, acc),
				)
			}
		}
	}
}

// Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`).
func xavA64GcAddFixvecs(mirFns []any, lmod any, lf XaiStrIntMap) XaiStrIntMap {
	if ((lmod == nil) || (!pairp(lmod)) || (!pairp(alTail(lmod)))) {
		return lf
	} else {
		fv, fmap := xavA64LmodFixvecs(alTail(alTail(lmod)), map[any]any{}, map[any]any{})
		if (alLen(fv) == 0) {
			return lf
		} else {
			found := xavA64FxvLoop(mirFns, fv, fmap, map[any]any{})
			return alMapFold(func(m XaiStrIntMap, k string, v int64) XaiStrIntMap {
				if (v == 256) {
					return alNarrow[XaiStrIntMap](alPut(m, k, (alMapGetOr(m, k, 0) | 256)))
				} else {
					return m
				}
			}, lf, found)
		}
	}
}

// Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
// bounds from pre-write `old-so` and writing into post-delete `new-so`.
func xavA64SaStepRoUbnd(op AlSym, ins []any, imap []any, i int64, oldSo any, newSo any) any {
	d := func() any { if (pairp(alTail(ins)) && alTruthy(fixnump(xavI1(ins)))) { return xavI1(ins) }; return -1 }()
	if ((d < 0) || (d >= 30)) {
		return newSo
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"):
			if alEqual(xavI3(ins), 0) {
				return alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), alWrap((xavI2(ins) + 1)))
			} else {
				return newSo
			}
		case alSym("mov-rr"):
			sr := xavI2(ins)
			if ((!(oldSo == nil)) &&
				alTruthy(fixnump(sr)) &&
				(sr >= 0) &&
				(sr < 30) &&
				alHas(oldSo, alWrap((500 + sr)))) {
				return alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), alGet(oldSo, alWrap((500 + sr))))
			} else {
				return newSo
			}
		case alSym("and-bm"), alSym("ubfm"), alSym("sbfm"), alSym("add-i"):
			sr := xavI2(ins)
			sub := func() any { if ((!(oldSo == nil)) && alTruthy(fixnump(sr)) && (sr >= 0) && (sr < 30)) { return alMapGetOr(oldSo, alWrap((500 + sr)), 0) }; return 0 }()
			ub := xavA64UbndAluVal(op, ins, sub)
			if (ub > 0) {
				return alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), ub)
			} else {
				return newSo
			}
		case alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"):
			return alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), 256)
		case alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"):
			return alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), 65536)
		case alSym("cset"):
			s1 := alPut(func() any { if (newSo == nil) { return map[any]any{} }; return newSo }(), alWrap((500 + d)), 2)
			cc := xavI2(ins)
			if ((alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) && (i > 0)) {
				p1 := alAt(imap, alWrap((i - 1)))
				if (alEq(alHead(p1), alSym("cmp-i")) &&
					alTruthy(fixnump(xavI1(p1))) &&
					(xavI1(p1) >= 0) &&
					(xavI1(p1) < 30) &&
					(!(xavI1(p1) == d)) &&
					alTruthy(fixnump(xavI2(p1))) &&
					(xavI2(p1) >= 1) &&
					(xavI2(p1) < 4096)) {
					return alPut(alPut(s1, alWrap((5000 + d)), (alWrap(alShl(xavI1(p1), 12)) | xavI2(p1))), 5030, 1)
				} else {
					return s1
				}
			} else {
				return s1
			}
		default:
			return newSo
		}
	}
}

// Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
// already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
func xavA64SaRefineRoUbnd(sv []any, imap []any, s int64, i0 int64, taken bool) []any {
	ins0 := alAt(imap, i0)
	op0 := alHead(ins0)
	so := alAt(sv, 15)
	if (alEq(op0, alSym("cbz")) &&
		(!alTruthy(taken)) &&
		(!(so == nil)) &&
		alHas(so, alWrap((5000 + xavI1(ins0))))) {
		pv := alGet(so, alWrap((5000 + xavI1(ins0))))
		sr := (alShr(pv, 12) & 31)
		k := (pv & 4095)
		ov := alMapGetOr(so, alWrap((500 + sr)), 0)
		if ((ov > 0) && ((ov & 2147483647) <= k)) {
			return sv
		} else {
			return alNarrow[[]any](alPut(sv, 15, alPut(so, alWrap((500 + sr)), k)))
		}
	} else if (alEq(op0, alSym("bcond")) && (i0 >= alWrap((s + 1)))) {
		p1 := alAt(imap, alWrap((i0 - 1)))
		cc := xavI1(ins0)
		if (alEq(alHead(p1), alSym("cmp-i")) &&
			alTruthy(fixnump(xavI1(p1))) &&
			(xavI1(p1) >= 0) &&
			(xavI1(p1) < 30) &&
			alTruthy(fixnump(xavI2(p1)))) {
			r := xavI1(p1)
			k := xavI2(p1)
			nb := func() any {
				if ((!alTruthy(taken)) &&
					(alEqual(cc, "cs") || alEqual(cc, "hs") || alEqual(cc, "ae")) &&
					(k >= 1)) {
					return k
				} else if ((!alTruthy(taken)) && (alEqual(cc, "hi") || alEqual(cc, "a")) && (k >= 0)) {
					return alWrap((k + 1))
				} else if (alTruthy(taken) && (alEqual(cc, "cc") || alEqual(cc, "lo") || alEqual(cc, "b")) && (k >= 1)) {
					return k
				} else if (alTruthy(taken) && (alEqual(cc, "ls") || alEqual(cc, "be")) && (k >= 0)) {
					return alWrap((k + 1))
				} else {
					return 0
				}
			}()
			if (nb <= 0) {
				return sv
			} else {
				ov := func() any { if (so == nil) { return 0 }; return alMapGetOr(so, alWrap((500 + r)), 0) }()
				so1 := func() any { if ((ov > 0) && ((ov & 2147483647) <= nb)) { return so }; return alPut(func() any { if (so == nil) { return map[any]any{} }; return so }(), alWrap((500 + r)), nb) }()
				so2 := func() any {
					if (i0 >= alWrap((s + 2))) {
						p2 := alAt(imap, alWrap((i0 - 2)))
						if (alEq(alHead(p2), alSym("add-i")) &&
							alEqual(xavI1(p2), r) &&
							alTruthy(fixnump(xavI2(p2))) &&
							(xavI2(p2) >= 0) &&
							(xavI2(p2) < 30) &&
							(!(xavI2(p2) == r)) &&
							alTruthy(fixnump(xavI3(p2))) &&
							(xavI3(p2) >= 1) &&
							(xavI3(p2) < nb)) {
							sr := xavI2(p2)
							c := xavI3(p2)
							sub := func() any { if (so == nil) { return 0 }; return (alMapGetOr(so, alWrap((500 + sr)), 0) & 2147483647) }()
							nb2 := alWrap((nb - c))
							if ((sub > 0) && (nb2 < sub)) {
								return alPut(so1, alWrap((500 + sr)), nb2)
							} else {
								return so1
							}
						} else {
							return so1
						}
					} else {
						return so1
					}
				}()
				if alEq(so2, so) {
					return sv
				} else {
					return alNarrow[[]any](alPut(sv, 15, so2))
				}
			}
		} else {
			return sv
		}
	} else {
		return sv
	}
}

// Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
// overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
func xavA64SaSpoffStore(op AlSym, ins []any, spRel int64, spOff any, spm int64, tcm int64, p0 int64, p1 int64, p2 int64, p3 int64, p4 int64, p5 int64) any {
	so1a := func() any {
		if (spOff == nil) {
			return nil
		} else {
			isSt, b, lo, hi := xavA64StoreSpan(ins)
			if (!alTruthy(isSt)) {
				return spOff
			} else if (b == 29) {
				return xavA64SpoffInvalSlot(spOff, lo, hi, nil)
			} else if ((b == 31) && (spRel <= 0)) {
				return xavA64SpoffInvalSlot(spOff, alWrap((spRel + lo)), alWrap((spRel + hi)), nil)
			} else if ((b >= 0) && (b < 30) && alHas(spOff, b)) {
				xo := alGet(spOff, b)
				return xavA64SpoffInvalSlot(spOff, alWrap((xo + lo)), alWrap((xo + hi)), nil)
			} else if ((b == 31) || ((b >= 0) && (b < 30) && (!((spm & xavBit(b)) == 0)))) {
				return xavA64SpoffInvalSlot(spOff, 0, 0, true)
			} else {
				return spOff
			}
		}
	}()
	so1b := func() any {
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
			alEqual(xavI2(ins), 29) &&
			(xavI3(ins) < 0) &&
			alTruthy(fixnump(xavI1(ins))) &&
			alTruthy(xavA64TcmNt5P(tcm, xavI1(ins))) &&
			(!((xavA64PGet(xavI1(ins), p0, p1, p2, p3, p4, p5) & 1024) == 0))) {
			return alPut(func() any { if (so1a == nil) { return map[any]any{} }; return so1a }(), 380, xavI3(ins))
		} else if (alEq(op, alSym("stp-off")) &&
			alEqual(xavI3(ins), 29) &&
			alTruthy(fixnump(xavI4(ins))) &&
			(xavI4(ins) < 0)) {
			return xavA64SaGenericSpoff(op, ins, so1a, tcm, p0, p1, p2, p3, p4, p5)
		} else if ((!(so1a == nil)) &&
			alHas(so1a, 380) &&
			alTruthy(func() any {
				isSt, b, lo, hi := xavA64StoreSpan(ins)
				return alAnd(
					isSt,
					func() any {
						return ((b == 29) && (lo < alWrap((alGet(so1a, 380) + 8))) && (hi > alGet(so1a, 380)))
					},
				)
			}())) {
			return alDel(so1a, 380)
		} else {
			return so1a
		}
	}()
	if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("str-x"))) &&
		alEqual(xavI2(ins), 29) &&
		(xavI3(ins) < 0) &&
		(xavI3(ins) >= -1000) &&
		alTruthy(fixnump(xavI1(ins))) &&
		(!(spOff == nil))) {
		k := alWrap((4000 + xavI3(ins)))
		v := alMapGetOr(spOff, alWrap((300 + xavI1(ins))), 0)
		if alTruthy(xavA64RoMarkP(v)) {
			return alPut(alPut(func() any { if (so1b == nil) { return map[any]any{} }; return so1b }(), k, v), 4000, 1)
		} else if ((!(so1b == nil)) && alHas(so1b, k)) {
			return alDel(so1b, k)
		} else {
			return so1b
		}
	} else if (alEq(op, alSym("stp-off")) &&
		alEqual(xavI3(ins), 29) &&
		alTruthy(fixnump(xavI4(ins))) &&
		(xavI4(ins) < 0) &&
		(xavI4(ins) >= -125) &&
		(!(spOff == nil))) {
		o1 := alWrap((8 * xavI4(ins)))
		o2 := alWrap((o1 + 8))
		k1 := alWrap((4000 + o1))
		k2 := alWrap((4000 + o2))
		r1 := xavI1(ins)
		r2 := xavI2(ins)
		v1 := func() any { if alTruthy(fixnump(r1)) { return alMapGetOr(spOff, alWrap((300 + r1)), 0) }; return 0 }()
		v2 := func() any { if alTruthy(fixnump(r2)) { return alMapGetOr(spOff, alWrap((300 + r2)), 0) }; return 0 }()
		s1 := func() any {
			if alTruthy(xavA64RoMarkP(v1)) {
				return alPut(alPut(func() any { if (so1b == nil) { return map[any]any{} }; return so1b }(), k1, v1), 4000, 1)
			} else if ((!(so1b == nil)) && alHas(so1b, k1)) {
				return alDel(so1b, k1)
			} else {
				return so1b
			}
		}()
		if alTruthy(xavA64RoMarkP(v2)) {
			return alPut(alPut(func() any { if (s1 == nil) { return map[any]any{} }; return s1 }(), k2, v2), 4000, 1)
		} else if ((!(s1 == nil)) && alHas(s1, k2)) {
			return alDel(s1, k2)
		} else {
			return s1
		}
	} else {
		return so1b
	}
}

// Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`.
// local
func xavA64SaBfsEnq(ns []any, cfgm map[any]any, qb []any, seen XaiStrSet) ([]any, XaiStrSet) {
	if (ns == nil) {
		return qb, seen
	} else {
		c := alHead(ns)
		if ((!stringp(c)) || alHas(seen, c) || (!(alHas(cfgm, c)))) {
			return xavA64SaBfsEnq(alTail(ns), cfgm, qb, seen)
		} else {
			return xavA64SaBfsEnq(alTail(ns), cfgm, alCons(c, qb), alPut(seen, c, true))
		}
	}
}

// Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
// propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
// local
func xavA64SaCangenBfs(qf []any, qb []any, callers map[any]any, cfgm map[any]any, ataken map[any]any, icallLs []any, icDone bool, seen XaiStrSet) XaiStrSet {
	if ((qf == nil) && (qb == nil)) {
		return seen
	} else if (qf == nil) {
		return xavA64SaCangenBfs(reverse(qb), nil, callers, cfgm, ataken, icallLs, icDone, seen)
	} else {
		u := alHead(qf)
		trig := ((!alTruthy(icDone)) && ((alLen(ataken) == 0) || alHas(ataken, u)))
		qb1, s1 := xavA64SaBfsEnq(alMapGetOr(callers, u, nil), cfgm, qb, seen)
		qb2, s2 := func() any { if (alTruthy(trig) && pairp(icallLs)) { return xavA64SaBfsEnq(icallLs, cfgm, qb1, s1) }; return alValues(qb1, s1) }()
		return xavA64SaCangenBfs(
			alTail(qf),
			qb2,
			callers,
			cfgm,
			ataken,
			icallLs,
			alOr(icDone, func() any { return trig }),
			s2,
		)
	}
}

// Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
// including all `ataken` closures when an indirect call site is reachable.
// local
func xavA64SaNeedBfs(qf []any, qb []any, cfgm map[any]any, icalls XaiStrSet, atLs []any, atDone bool, seen XaiStrSet) XaiStrSet {
	if ((qf == nil) && (qb == nil)) {
		return seen
	} else if (qf == nil) {
		return xavA64SaNeedBfs(reverse(qb), nil, cfgm, icalls, atLs, atDone, seen)
	} else {
		u := alHead(qf)
		cfg := alMapGetOr(cfgm, u, nil)
		trig := ((!alTruthy(atDone)) && alHas(icalls, u))
		qb1, s1 := func() any { if pairp(cfg) { return xavA64SaBfsEnq(nth(6, cfg), cfgm, qb, seen) }; return alValues(qb, seen) }()
		qb2, s2 := func() any { if (alTruthy(trig) && pairp(atLs)) { return xavA64SaBfsEnq(atLs, cfgm, qb1, s1) }; return alValues(qb1, s1) }()
		return xavA64SaNeedBfs(
			alTail(qf),
			qb2,
			cfgm,
			icalls,
			atLs,
			alOr(atDone, func() any { return trig }),
			s2,
		)
	}
}

// Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
// returning `(values pruned-order need-set)`.
func xavA64SaPruneOrder(order []any, adrFns []any, callers map[any]any, cfgm map[any]any, icalls XaiStrSet, icallLs []any, ataken map[any]any, extClo bool) ([]any, XaiStrSet) {
	seeds0 := func() any { if alTruthy(extClo) { return append(icallLs, adrFns) }; return adrFns }()
	cg0 := xavListFold(
		func(m XaiStrSet, nm any) XaiStrSet {
			return alNarrow[XaiStrSet](alPut(m, nm, true))
		},
		map[any]any{},
		seeds0,
	)
	cangen := xavA64SaCangenBfs(mapKeys(cg0), nil, callers, cfgm, ataken, icallLs, extClo, cg0)
	need := xavA64SaNeedBfs(mapKeys(cangen), nil, cfgm, icalls, mapKeys(ataken), nil, cangen)
	return reverse(
		xavListFold(
			func(acc []any, nm any) []any {
				if alHas(need, nm) {
					return alCons(nm, acc)
				} else {
					return acc
				}
			},
			nil,
			order,
		),
	), need
}

// Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
// or `-281474976710657` if absent.
func xavA64SaImmBefore(imap []any, s int64, cmpI int64, rc int64) int64 {
	if (cmpI <= s) {
		return -281474976710657
	} else {
		p1 := alAt(imap, alWrap((cmpI - 1)))
		if (alEq(alHead(p1), alSym("movz")) && alEqual(xavI1(p1), rc) && (xavI3(p1) <= 2)) {
			return alWrap(alShl(xavI2(p1), alWrap((xavI3(p1) * 16))))
		} else if (alEq(alHead(p1), alSym("movk")) &&
			alEqual(xavI1(p1), rc) &&
			(xavI3(p1) <= 2) &&
			(cmpI >= alWrap((s + 2)))) {
			p2 := alAt(imap, alWrap((cmpI - 2)))
			if (alEq(alHead(p2), alSym("movz")) && alEqual(xavI1(p2), rc) && (xavI3(p2) <= 2)) {
				lo := alWrap(alShl(xavI2(p2), alWrap((xavI3(p2) * 16))))
				hw := xavI3(p1)
				return ((lo & (alWrap(alShl(65535, alWrap((hw * 16)))) ^ 281474976710655)) | alWrap(alShl(xavI2(p1), alWrap((hw * 16)))))
			} else {
				return -281474976710657
			}
		} else {
			return -281474976710657
		}
	}
}

// Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`.
func xavA64SaSumUsed8(sv []any) int64 {
	g0 := alAt(sv, 1)
	g1 := alAt(sv, 2)
	f0 := alAt(sv, 3)
	f1 := alAt(sv, 4)
	m := alAt(sv, 5)
	u := ((m & 255) | ((alShr(m, 10) & 255) | (alShr(m, 20) & 255)))
	u1 := (u | ((g0 & 255) | ((alShr(g0, 10) & 255) | ((alShr(g0, 20) & 255) | (alShr(g0, 30) & 255)))))
	u2 := (u1 | ((g1 & 255) | ((alShr(g1, 10) & 255) | ((alShr(g1, 20) & 255) | (alShr(g1, 30) & 255)))))
	u3 := (u2 | ((f0 & 255) | ((alShr(f0, 10) & 255) | ((alShr(f0, 20) & 255) | (alShr(f0, 30) & 255)))))
	return (u3 | ((f1 & 255) | ((alShr(f1, 10) & 255) | ((alShr(f1, 20) & 255) | (alShr(f1, 30) & 255)))))
}

// Exact equality of two 8-element function summaries.
func xavA64SaSumEqP(a []any, b []any) bool {
	return ((alAt(a, 0) == alAt(b, 0)) &&
		(alAt(a, 1) == alAt(b, 1)) &&
		(alAt(a, 2) == alAt(b, 2)) &&
		(alAt(a, 3) == alAt(b, 3)) &&
		(alAt(a, 4) == alAt(b, 4)) &&
		(alAt(a, 5) == alAt(b, 5)) &&
		(alAt(a, 6) == alAt(b, 6)) &&
		(alAt(a, 7) == alAt(b, 7)))
}

// True when an 8-element function summary is completely empty (all provenance & TC-read words zero).
func xavA64SaSumZeroP(s []any) bool {
	return ((alAt(s, 0) == 0) &&
		(alAt(s, 1) == 0) &&
		(alAt(s, 2) == 0) &&
		(alAt(s, 3) == 0) &&
		(alAt(s, 4) == 0) &&
		(alAt(s, 5) == 0) &&
		(alAt(s, 7) == 0))
}

// Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`.
// local
func xavA64SaFpEnq(cs []any, qb []any, fpfns XaiStrSet) ([]any, XaiStrSet) {
	if (cs == nil) {
		return qb, fpfns
	} else {
		c := alHead(cs)
		if alHas(fpfns, c) {
			return xavA64SaFpEnq(alTail(cs), qb, fpfns)
		} else {
			return xavA64SaFpEnq(alTail(cs), alCons(c, qb), alPut(fpfns, c, true))
		}
	}
}

// Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP.
func xavA64SaFpBfs(qf []any, qb []any, callers map[any]any, fpfns XaiStrSet) XaiStrSet {
	if ((qf == nil) && (qb == nil)) {
		return fpfns
	} else if (qf == nil) {
		return xavA64SaFpBfs(reverse(qb), nil, callers, fpfns)
	} else {
		qb1, fp1 := xavA64SaFpEnq(alMapGetOr(callers, alHead(qf), nil), qb, fpfns)
		return xavA64SaFpBfs(alTail(qf), qb1, callers, fp1)
	}
}

// Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`.
func xavA64SaWlEnq(ns []any, cfgm map[any]any, qb []any, inq XaiStrSet) ([]any, XaiStrSet) {
	if (ns == nil) {
		return qb, inq
	} else {
		c := alHead(ns)
		if (alHas(inq, c) || (!(alHas(cfgm, c)))) {
			return xavA64SaWlEnq(alTail(ns), cfgm, qb, inq)
		} else {
			return xavA64SaWlEnq(alTail(ns), cfgm, alCons(c, qb), alPut(inq, c, true))
		}
	}
}

// True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`.
func xavA64MvFlagsActiveP(op any, ins []any, f0b int64, isCall bool, ctx []any) bool {
	return ((!((f0b & 65536) == 0)) ||
		(alTruthy(alAt(ctx, 7)) &&
			(alTruthy(isCall) ||
				((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) && alEqual(xavI2(ins), 28)))) ||
		(alTruthy(alAt(ctx, 8)) &&
			(alTruthy(isCall) ||
				alEq(op, alSym("ldp-post")) ||
				((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) && alEqual(xavI2(ins), 28)) ||
				((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) &&
					alEqual(xavI2(ins), 29) &&
					alEqual(xavI3(ins), 0)) ||
				((alShr(f0b, 10) & 31) < 30))))
}

// True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold).
func xavA64WordBitOverlapP(m XaiIntIntMap, lo int64, hi int64, bit int64) bool {
	return ((alLen(m) > 0) &&
		alTruthy(alMapFold(func(acc bool, k int64, v any) bool {
			return (alTruthy(acc) || ((k < hi) && (alWrap((k + 8)) > lo) && (!((v & bit) == 0))))
		}, nil, m)))
}

// Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op.
func xavA64LoadWidth(op any) int64 {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("ldr-x"), alSym("ldur-x"), alSym("ldar-x"), alSym("ldaxr-x"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-rx"), alSym("ldr-rd"):
		return 8
	case alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldar-w"), alSym("ldaxr-w"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rs"):
		return 4
	case alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldar-h"), alSym("ldaxr-h"), alSym("ldr-rh"), alSym("ldrsh-rx"):
		return 2
	case alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldar-b"), alSym("ldaxr-b"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return 1
	case alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rq"), alSym("ldp-off"), alSym("ldp-post"), alSym("ldp-d-off"):
		return 16
	case alSym("ldp-q-off"):
		return 32
	default:
		return 0
	}
}

// Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`).
func xavA64LoadOff(ins []any) int64 {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("ldp-off"), alSym("ldp-d-off"):
		return alWrap((8 * xavI4(ins)))
	case alSym("ldp-q-off"):
		return alWrap((16 * xavI4(ins)))
	case alSym("ldp-post"), alSym("ldar-x"), alSym("ldar-w"), alSym("ldar-h"), alSym("ldar-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return 0
	default:
		return xavI3(ins)
	}
}

// Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
// handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
func xavA64CodeLblMark() int64 {
	return -1152921504606846975
}

// True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
// provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
func xavA64CrecFieldOkP(rt int64, f int64, st []any) bool {
	if (f == 0) {
		return ((rt < 31) && (!((alAt(st, 17) & xavBit(rt)) == 0)))
	} else if (f == 8) {
		return (rt == 29)
	} else if (f == 16) {
		return alHas(alAt(st, 15), rt)
	} else if (f == 24) {
		return (alHas(alAt(st, 13), rt) && (alGet(alAt(st, 13), rt) == xavA64CodeLblMark()))
	} else {
		return nil
	}
}

// True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
// or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
func xavA64CrecStoreOkP(ins []any, f int64, st []any) bool {
	if alEq(alHead(ins), alSym("str-x")) {
		return xavA64CrecFieldOkP(xavI1(ins), f, st)
	} else if alEq(alHead(ins), alSym("stp-off")) {
		return (((f == 0) &&
				alTruthy(xavA64CrecFieldOkP(xavI1(ins), 0, st)) &&
				alTruthy(xavA64CrecFieldOkP(xavI2(ins), 8, st))) ||
			((f == 16) &&
				alTruthy(xavA64CrecFieldOkP(xavI1(ins), 16, st)) &&
				alTruthy(xavA64CrecFieldOkP(xavI2(ins), 24, st))))
	} else {
		return nil
	}
}

// True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
// installs the TC initial catch frame (x28 + 8704).
func xavA64CatchTopSrcOkP(ins []any, st []any) bool {
	rt := xavI1(ins)
	return (alEq(alHead(ins), alSym("str-x")) &&
		(rt < 31) &&
		((!(((alAt(st, 17) | alAt(st, 19)) & xavBit(rt)) == 0)) ||
			(alHas(alAt(st, 14), rt) && (alGet(alAt(st, 14), rt) == 8704))))
}

// True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
// frame), as opposed to restoring a previous catch top.
func xavA64CrecInstallSrcP(rt int64, st []any) bool {
	return ((rt < 31) &&
		((!((alAt(st, 19) & xavBit(rt)) == 0)) ||
			(alHas(alAt(st, 14), rt) && (alGet(alAt(st, 14), rt) == 8704))))
}

