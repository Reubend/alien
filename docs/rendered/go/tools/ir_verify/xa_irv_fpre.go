// [Alien pure view (go) | 133 fns, 0 structs | 4 effectful]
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

// Read unsigned byte at offset `p` in `s`.
// local
func xavFpU8(s string, p int64) int64 {
	return alAt(s, p)
}

// Read signed 8-bit integer at offset `p` in `s`.
// local
func xavFpI8(s string, p int64) int64 {
	b := alAt(s, p)
	if (b >= 128) {
		return alWrap((b - 256))
	} else {
		return b
	}
}

// Read unsigned 32-bit little-endian integer at offset `p` in `s`.
// local
func xavFpU32(s string, p int64) int64 {
	return (alAt(s, p) | (alWrap(alShl(alAt(s, alWrap((p + 1))), 8)) | (alWrap(alShl(alAt(s, alWrap((p + 2))), 16)) | alWrap(alShl(alAt(s, alWrap((p + 3))), 24)))))
}

// Read signed 32-bit little-endian integer at offset `p` in `s`.
// local
func xavFpI32(s string, p int64) int64 {
	u := xavFpU32(s, p)
	if (u >= 2147483648) {
		return alWrap((u - 4294967296))
	} else {
		return u
	}
}

// Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61).
// local
func xavFpU64(s string, p int64) any {
	return (xavFpU32(s, p) + (xavFpU32(s, alWrap((p + 4))) * 4294967296))
}

// Convert a raw byte string to lowercase hexadecimal.
// local
func xavFpHexLoop(s string, i int64, n int64, acc []any) string {
	if (i >= n) {
		return stringJoin(reverse(acc), "")
	} else {
		b := alAt(s, i)
		dig := "0123456789abcdef"
		hi := alSub(dig, alShr(b, 4), alWrap((alShr(b, 4) + 1)))
		lo := alSub(dig, (b & 15), alWrap(((b & 15) + 1)))
		return xavFpHexLoop(s, alWrap((i + 1)), n, alCons(alCat(hi, lo), acc))
	}
}

// Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding.
// local
func xavFpSha256Hex(s string) string {
	return xavFpHexLoop(sha256(s), 0, 32, nil)
}

// Decode one hex nibble character to 0..15.
// local
func xavFpHexNib(c int64) int64 {
	if ((c >= 48) && (c <= 57)) {
		return alWrap((c - 48))
	} else if ((c >= 97) && (c <= 102)) {
		return alWrap((c - 87))
	} else {
		return alWrap((c - 55))
	}
}

// Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`.
// local
func xavFpFindItem(iv []any, lo int64, hi int64, va int64) any {
	if (lo >= hi) {
		return nil
	} else {
		mid := alShr(alWrap((lo + hi)), 1)
		it := alAt(iv, mid)
		st := alAt(it, 2)
		en := alAt(it, 3)
		if (va < st) {
			return xavFpFindItem(iv, lo, mid, va)
		} else if (va >= en) {
			return xavFpFindItem(iv, alWrap((mid + 1)), hi, va)
		} else {
			return it
		}
	}
}

// True when `va` lies inside the 8-byte flag word `[g, g + 8)`.
// local
func xavFpInFlagP(va any, g int64) bool {
	return ((va >= g) && (va < (g + 8)))
}

// True when `[va, va + w)` overlaps `[g, g + 8)`.
// local
func xavFpOverlapFlagP(va any, w int64, g int64) bool {
	return ((va < (g + 8)) && ((va + w) > g))
}

// True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3).
// local
func xavFpPadBytesP(s string, p int64, end int64) bool {
	if (p >= end) {
		return true
	} else {
		b0 := alAt(s, p)
		if ((b0 == 144) || (b0 == 204)) {
			return xavFpPadBytesP(s, alWrap((p + 1)), end)
		} else if ((b0 == 102) && (alWrap((p + 1)) < end) && (alAt(s, alWrap((p + 1))) == 144)) {
			return xavFpPadBytesP(s, alWrap((p + 2)), end)
		} else if ((b0 == 15) && (alWrap((p + 2)) < end) && (alAt(s, alWrap((p + 1))) == 31)) {
			mrm := alAt(s, alWrap((p + 2)))
			mod := alShr(mrm, 6)
			rm := (mrm & 7)
			sib := func() any { if ((mod < 3) && (rm == 4)) { return 1 }; return 0 }()
			disp := func() any {
				if (mod == 1) {
					return 1
				} else if ((mod == 2) || ((mod == 0) && (rm == 5))) {
					return 4
				} else {
					return 0
				}
			}()
			nxt := alWrap((p + alWrap((3 + alWrap((sib + disp))))))
			if (nxt <= end) {
				return xavFpPadBytesP(s, nxt, end)
			} else {
				panic("non-exhaustive")
			}
		} else if ((b0 == 102) &&
			(alWrap((p + 2)) < end) &&
			(alAt(s, alWrap((p + 1))) == 15) &&
			(alAt(s, alWrap((p + 2))) == 31)) {
			return xavFpPadBytesP(s, alWrap((p + 1)), end)
		} else if ((b0 == 102) &&
			(alWrap((p + 3)) < end) &&
			(alAt(s, alWrap((p + 1))) == 46) &&
			(alAt(s, alWrap((p + 2))) == 15) &&
			(alAt(s, alWrap((p + 3))) == 31)) {
			return xavFpPadBytesP(s, alWrap((p + 2)), end)
		} else {
			return nil
		}
	}
}

// True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span).
// local
func xavFpPadFallsThroughP(s string, p int64, end int64) bool {
	if (p >= end) {
		return true
	} else if (alAt(s, p) == 204) {
		return nil
	} else {
		return xavFpPadFallsThroughP(s, alWrap((p + 1)), end)
	}
}

// Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields.
// local
func xavFpDetCanonHex() string {
	return alCat("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca", "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d", "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49", "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b", "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3", "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201", "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000", "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983", "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3")
}

// Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body.
// local
func xavFpDetOpenOffs() []any {
	return []any{1, 14, 21, 28, 95, 121, 162, 241, 267, 303, 329, 370, 423, 449, 521}
}

// Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374.
// local
func xavFpSse42CanonHex() string {
	return alCat("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c", "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8", "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05", "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49", "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000", "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8", "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d")
}

// True when offset `i` lies inside one of the 4-byte open relocation fields `opens`.
// local
func xavFpInOpenP(i int64, opens []any) bool {
	if (opens == nil) {
		return nil
	} else if ((i >= alHead(opens)) && (i < alWrap((alHead(opens) + 4)))) {
		return true
	} else {
		return xavFpInOpenP(i, alTail(opens))
	}
}

// Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`.
// local
func xavFpMatchSkel(elf string, foff int64, hex string, opens []any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xavFpInOpenP(i, opens)) {
		return xavFpMatchSkel(elf, foff, hex, opens, alWrap((i + 1)), n)
	} else {
		want := (alWrap(alShl(xavFpHexNib(alAt(hex, alWrap((2 * i)))), 4)) | xavFpHexNib(alAt(hex, alWrap((alWrap((2 * i)) + 1)))))
		if (alAt(elf, alWrap((foff + i))) == want) {
			return xavFpMatchSkel(elf, foff, hex, opens, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`.
// local
func xavFpDetRip(elf string, va int64, foff int64, off int64) int64 {
	return alWrap((alWrap((va + alWrap((off + 4)))) + xavFpI32(elf, alWrap((foff + off)))))
}

// Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2).
// local
func xavFpCheckSse42(elf string, vbase int64, dv int64, fbEnd int64, sseIt any, envpVa int64, gFma int64, gF16 int64, gSha int64) string {
	if ((sseIt == nil) || (!(alEq(alAt(sseIt, 1), alSym("stub"))))) {
		return "missing canonical m4b_detect_sse42 stub"
	} else {
		va := alAt(sseIt, 2)
		en := alAt(sseIt, 3)
		foff := alWrap((va - vbase))
		if (!(alWrap((en - va)) == 408)) {
			return "m4b_detect_sse42 length differs from canonical 408 bytes"
		} else if (!(alTruthy(xavFpMatchSkel(elf, foff, xavFpSse42CanonHex(), []any{33, 180, 197, 374}, 0, 408)))) {
			return "m4b_detect_sse42 bytes or internal CFG differ from canonical"
		} else {
			e1Va := xavFpDetRip(elf, va, foff, 33)
			gSseR := xavFpDetRip(elf, va, foff, 180)
			e2Va := xavFpDetRip(elf, va, foff, 197)
			gSse := xavFpDetRip(elf, va, foff, 374)
			if ((!(e1Va == envpVa)) || (!(e2Va == envpVa))) {
				return "m4b_detect_sse42 rt_cli_envp target disagrees with detector"
			} else if (!(gSseR == gSse)) {
				return "m4b_detect_sse42 rt_has_sse42 load and store targets disagree"
			} else if (!((gSse & 7) == 0)) {
				return "m4b_detect_sse42 flag word is not 8-byte aligned"
			} else if ((gSse < dv) || (alWrap((gSse + 8)) > fbEnd)) {
				return "m4b_detect_sse42 flag word is not file-backed in RW data"
			} else if ((gSse == gFma) || (gSse == gF16) || (gSse == gSha)) {
				return "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags"
			} else {
				return ""
			}
		}
	}
}

// Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`.
// local
func xavFpCheckDetector(elf string, vbase int64, dataOff int64, dv int64, dataFilesz int64, dataMemsz int64, iv []any, niv int64, detIt []any) []any {
	va := alAt(detIt, 2)
	en := alAt(detIt, 3)
	foff := alWrap((va - vbase))
	rwEnd := alWrap((dv + dataMemsz))
	fbEnd := alWrap((dv + dataFilesz))
	if (!(alWrap((en - va)) == 527)) {
		return []any{"m4b_detect_cpu_features length differs from canonical 527 bytes", 0, 0, 0, 0}
	} else if (!(alTruthy(xavFpMatchSkel(elf, foff, xavFpDetCanonHex(), xavFpDetOpenOffs(), 0, 527)))) {
		return []any{
			"m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical",
			0,
			0,
			0,
			0,
		}
	} else {
		sseVa := xavFpDetRip(elf, va, foff, 1)
		sseIt := xavFpFindItem(iv, 0, niv, sseVa)
		zFma := xavFpDetRip(elf, va, foff, 14)
		zF16 := xavFpDetRip(elf, va, foff, 21)
		zSha := xavFpDetRip(elf, va, foff, 28)
		gF16 := xavFpDetRip(elf, va, foff, 162)
		gFma := xavFpDetRip(elf, va, foff, 370)
		gSha := xavFpDetRip(elf, va, foff, 521)
		e1 := xavFpDetRip(elf, va, foff, 95)
		e2 := xavFpDetRip(elf, va, foff, 241)
		e3 := xavFpDetRip(elf, va, foff, 303)
		e4 := xavFpDetRip(elf, va, foff, 423)
		s1 := xavFpDetRip(elf, va, foff, 121)
		s2 := xavFpDetRip(elf, va, foff, 267)
		s3 := xavFpDetRip(elf, va, foff, 329)
		s4 := xavFpDetRip(elf, va, foff, 449)
		if ((sseIt == nil) || (!(sseVa == alAt(sseIt, 2)))) {
			return []any{"m4b_detect_cpu_features leading call does not target a stub start", 0, 0, 0, 0}
		} else if (!((zFma == gFma) && (zF16 == gF16) && (zSha == gSha))) {
			return []any{"m4b_detect_cpu_features zero-store and set-to-1 store targets disagree", 0, 0, 0, 0}
		} else if (!((e1 == e2) && (e2 == e3) && (e3 == e4))) {
			return []any{"m4b_detect_cpu_features rt_cli_envp loads disagree", 0, 0, 0, 0}
		} else if (!(((gFma & 7) == 0) && ((gF16 & 7) == 0) && ((gSha & 7) == 0))) {
			return []any{"detector flag word is not 8-byte aligned", 0, 0, 0, 0}
		} else if (!((gFma >= dv) &&
			(alWrap((gFma + 8)) <= fbEnd) &&
			(gF16 >= dv) &&
			(alWrap((gF16 + 8)) <= fbEnd) &&
			(gSha >= dv) &&
			(alWrap((gSha + 8)) <= fbEnd))) {
			return []any{"detector flag word is not file-backed in RW data", 0, 0, 0, 0}
		} else if ((gFma == gF16) || (gFma == gSha) || (gF16 == gSha)) {
			return []any{"detector flag words overlap each other", 0, 0, 0, 0}
		} else if (alTruthy(xavFpInFlagP(e1, gFma)) ||
			alTruthy(xavFpInFlagP(e1, gF16)) ||
			alTruthy(xavFpInFlagP(s1, gFma)) ||
			alTruthy(xavFpInFlagP(s1, gF16)) ||
			alTruthy(xavFpInFlagP(s2, gFma)) ||
			alTruthy(xavFpInFlagP(s2, gF16)) ||
			alTruthy(xavFpInFlagP(s3, gFma)) ||
			alTruthy(xavFpInFlagP(s3, gF16)) ||
			alTruthy(xavFpInFlagP(s4, gFma)) ||
			alTruthy(xavFpInFlagP(s4, gF16)) ||
			(e1 < dv) ||
			(e1 >= rwEnd) ||
			(s1 < dv) ||
			(s1 >= rwEnd) ||
			(s2 < dv) ||
			(s2 >= rwEnd) ||
			(s3 < dv) ||
			(s3 >= rwEnd) ||
			(s4 < dv) ||
			(s4 >= rwEnd)) {
			return []any{
				"detector envp or override string reference overlaps a flag or leaves RW data",
				0,
				0,
				0,
				0,
			}
		} else if (!(alEqual(xavFpU64(elf, alWrap((dataOff + alWrap((gFma - dv))))), 0) &&
			alEqual(xavFpU64(elf, alWrap((dataOff + alWrap((gF16 - dv))))), 0))) {
			return []any{"detector flag word is nonzero in initial ELF image bytes", 0, 0, 0, 0}
		} else {
			se := xavFpCheckSse42(elf, vbase, dv, fbEnd, sseIt, e1, gFma, gF16, gSha)
			if alEqual(se, "") {
				return []any{"", gFma, gF16, gSha, sseVa}
			} else {
				return []any{se, 0, 0, 0, 0}
			}
		}
	}
}

// Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string).
// local
func xavFpFindDetFromStart(insts []any, i int64, n int64, iv []any, niv int64, elf string, vbase int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alAt(insts, i)
		kd := alAt(ins, 2)
		tgt := alAt(ins, 3)
		if alEq(kd, alSym("call")) {
			tit := xavFpFindItem(iv, 0, niv, tgt)
			if ((!(tit == nil)) &&
				alEq(alAt(tit, 1), alSym("stub")) &&
				(tgt == alAt(tit, 2)) &&
				(alWrap((alAt(tit, 3) - alAt(tit, 2))) == 527) &&
				alTruthy(xavFpMatchSkel(
					elf,
					alWrap((alAt(tit, 2) - vbase)),
					xavFpDetCanonHex(),
					xavFpDetOpenOffs(),
					0,
					527,
				))) {
				return tit
			} else {
				return xavFpFindDetFromStart(insts, alWrap((i + 1)), n, iv, niv, elf, vbase)
			}
		} else {
			return xavFpFindDetFromStart(insts, alWrap((i + 1)), n, iv, niv, elf, vbase)
		}
	}
}

// Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`.
// local
func xavFpParseDataObjs(objs []any, dv int64, rwEnd int64, prevEnd int64, iset map[any]any, m map[any]any, ranges []any) []any {
	if (objs == nil) {
		return []any{"", m, reverse(ranges)}
	} else {
		o := alHead(objs)
		if (!(pairp(o) &&
			(xavListLen(o) == 3) &&
			stringp(nth(0, o)) &&
			alTruthy(fixnump(nth(1, o))) &&
			alTruthy(fixnump(nth(2, o))))) {
			return []any{"malformed data-objs entry", m, nil}
		} else {
			nm := nth(0, o)
			base := nth(1, o)
			sz := nth(2, o)
			en := alWrap((base + sz))
			if alHas(m, nm) {
				return []any{alCat("duplicate data-objs entry name: ", nm), m, nil}
			} else if alHas(iset, nm) {
				return []any{alCat("data-objs entry name collides with code item: ", nm), m, nil}
			} else if ((sz < 0) || (base < dv) || (en > rwEnd)) {
				return []any{alCat("data-objs entry out of RW segment bounds: ", nm), m, nil}
			} else if ((sz > 0) && (base < prevEnd)) {
				return []any{alCat("data-objs entry overlaps a preceding object: ", nm), m, nil}
			} else {
				return xavFpParseDataObjs(
					alTail(objs),
					dv,
					rwEnd,
					func() any { if (sz > 0) { return en }; return prevEnd }(),
					iset,
					alPut(m, nm, alCons(base, sz)),
					func() any { if (sz > 0) { return alCons(alCons(base, en), ranges) }; return ranges }(),
				)
			}
		}
	}
}

// Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`.
// local
func xavFpBuildRtBssObjs(lbls []any, rtBssBase int64, rtBssSize int64, acc []any) []any {
	if (lbls == nil) {
		return reverse(acc)
	} else {
		e := alHead(lbls)
		nxt := alTail(lbls)
		off := nth(1, e)
		end := func() any { if (nxt == nil) { return rtBssSize }; return nth(1, alHead(nxt)) }()
		return xavFpBuildRtBssObjs(
			nxt,
			rtBssBase,
			rtBssSize,
			alCons([]any{nth(0, e), alWrap((rtBssBase + off)), alWrap((end - off))}, acc),
		)
	}
}

// Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`.
// local
func xavFpMatchPrefix(xs []any, pfx []any) struct{ Head bool; Tail []any } {
	if (pfx == nil) {
		return struct{ Head bool; Tail []any }{Head: true, Tail: xs}
	} else if (xs == nil) {
		return struct{ Head bool; Tail []any }{Head: nil, Tail: nil}
	} else if alEqual(alHead(xs), alHead(pfx)) {
		return xavFpMatchPrefix(alTail(xs), alTail(pfx))
	} else {
		return struct{ Head bool; Tail []any }{Head: nil, Tail: nil}
	}
}

// Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`.
// local
func xavFpCheckMidAndSuffix(xs []any, nrem int64, nsuf int64, minVa int64, maxVa int64, suf []any) string {
	if (nrem < nsuf) {
		return "data-objs missing relocated runtime BSS suffix"
	} else if (nrem == nsuf) {
		if alEqual(xs, suf) {
			return ""
		} else {
			return "data-objs relocated runtime BSS entries do not match rebuilt layout"
		}
	} else {
		o := alHead(xs)
		base := nth(1, o)
		sz := nth(2, o)
		if ((base < minVa) || (alWrap((base + sz)) > maxVa)) {
			return alCat("data-objs user entry overlaps runtime region: ", nth(0, o))
		} else {
			return xavFpCheckMidAndSuffix(alTail(xs), alWrap((nrem - 1)), nsuf, minVa, maxVa, suf)
		}
	}
}

// Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags.
// local
func xavFpCheckGroundedDobjs(dobjs []any, m map[any]any, dv int64, fbEnd int64, rwEnd int64, rtFb []any, rtdsz int64, rtBssSz int64, rtBssLbls []any, gFma int64, gF16 int64, gSha int64) string {
	pr := xavFpMatchPrefix(dobjs, rtFb)
	rtBssBase := alWrap((rwEnd - rtBssSz))
	wantSuf := xavFpBuildRtBssObjs(rtBssLbls, rtBssBase, rtBssSz, nil)
	fma := alGet(m, "rt_has_avx2_fma")
	f16 := alGet(m, "rt_has_f16c")
	sha := alGet(m, "rt_has_sha_ni")
	s41 := alGet(m, "rt_has_sse41")
	a512 := alGet(m, "rt_has_avx512vl_dq")
	rs := alGet(m, "rt_static_roots_start")
	re := alGet(m, "rt_static_roots_end")
	if (!alTruthy(alHead(pr))) {
		return "data-objs runtime file-backed prefix does not match rebuilt runtime data layout"
	} else if (rtBssBase < fbEnd) {
		return "data-objs relocated runtime BSS extends into file-backed data"
	} else if ((fma == nil) || (!(alHead(fma) == gFma)) || (!(alTail(fma) == 8))) {
		return "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address"
	} else if ((f16 == nil) || (!(alHead(f16) == gF16)) || (!(alTail(f16) == 8))) {
		return "data-objs missing dedicated 8-byte rt_has_f16c at detector address"
	} else if ((sha == nil) || (!(alHead(sha) == gSha)) || (!(alTail(sha) == 8))) {
		return "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address"
	} else if ((!(s41 == nil)) &&
		((!(alTail(s41) == 8)) ||
			(!((alHead(s41) & 7) == 0)) ||
			(alHead(s41) < dv) ||
			(alWrap((alHead(s41) + 8)) > fbEnd) ||
			(alHead(s41) == gFma) ||
			(alHead(s41) == gF16) ||
			(alHead(s41) == gSha))) {
		return "data-objs invalid rt_has_sse41 guard flag entry"
	} else if ((!(a512 == nil)) &&
		((!(alTail(a512) == 8)) ||
			(!((alHead(a512) & 7) == 0)) ||
			(alHead(a512) < dv) ||
			(alWrap((alHead(a512) + 8)) > fbEnd) ||
			(alHead(a512) == gFma) ||
			(alHead(a512) == gF16) ||
			(alHead(a512) == gSha) ||
			((!(s41 == nil)) && (alHead(a512) == alHead(s41))))) {
		return "data-objs invalid rt_has_avx512vl_dq guard flag entry"
	} else if (pairp(rs) &&
		pairp(re) &&
		(((gFma >= alHead(rs)) && (gFma < alHead(re))) ||
			((gF16 >= alHead(rs)) && (gF16 < alHead(re))) ||
			((!(s41 == nil)) && (alHead(s41) >= alHead(rs)) && (alHead(s41) < alHead(re))) ||
			((!(a512 == nil)) && (alHead(a512) >= alHead(rs)) && (alHead(a512) < alHead(re))))) {
		return "guard flag lies inside GC static root range"
	} else {
		return xavFpCheckMidAndSuffix(
			alTail(pr),
			xavListLen(alTail(pr)),
			xavListLen(wantSuf),
			alWrap((dv + rtdsz)),
			rtBssBase,
			wantSuf,
		)
	}
}

// True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted).
// local
func xavFpInDataObjsP(ranges []any, va int64) bool {
	if (ranges == nil) {
		return nil
	} else if ((va >= alHead(alHead(ranges))) && (va <= alTail(alHead(ranges)))) {
		return true
	} else {
		return xavFpInDataObjsP(alTail(ranges), va)
	}
}

// Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`.
// local
func xavFpScanSLoop(elf string, doff int64, dv int64, j int64, end int64, iv []any, niv int64, vbase int64, textEnd int64, gFma int64, gF16 int64, gS41 int64, g512 int64, acc []any) []any {
	if (j >= end) {
		return []any{"", reverse(acc)}
	} else {
		w := xavFpU64(elf, alWrap((doff + j)))
		if (alTruthy(xavFpInFlagP(w, gFma)) ||
			alTruthy(xavFpInFlagP(w, gF16)) ||
			((gS41 > 0) && alTruthy(xavFpInFlagP(w, gS41))) ||
			((g512 > 0) && alTruthy(xavFpInFlagP(w, g512)))) {
			return []any{alCat("data word at ", alStr(alWrap((dv + j))), " names a guard flag address"), nil}
		} else if ((w >= vbase) && (w < alWrap((vbase + 192)))) {
			return []any{alCat("data word at ", alStr(alWrap((dv + j))), " points into ELF header prefix"), nil}
		} else if ((w >= alWrap((vbase + 192))) && (w < alWrap((vbase + textEnd)))) {
			it := xavFpFindItem(iv, 0, niv, w)
			if (it == nil) {
				return []any{alCat("data word at ", alStr(alWrap((dv + j))), " points into an alignment gap"), nil}
			} else {
				return xavFpScanSLoop(
					elf,
					doff,
					dv,
					alWrap((j + 8)),
					end,
					iv,
					niv,
					vbase,
					textEnd,
					gFma,
					gF16,
					gS41,
					g512,
					alCons([]any{alWrap((dv + j)), alAt(it, 0), w}, acc),
				)
			}
		} else {
			return xavFpScanSLoop(
				elf,
				doff,
				dv,
				alWrap((j + 8)),
				end,
				iv,
				niv,
				vbase,
				textEnd,
				gFma,
				gF16,
				gS41,
				g512,
				acc,
			)
		}
	}
}

// Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`.
// local
func xavFpCollectLblPairs(iv []any, i int64, n int64, dobjs []any, acc []any) []any {
	if (i < n) {
		it := alAt(iv, i)
		return xavFpCollectLblPairs(
			iv,
			alWrap((i + 1)),
			n,
			dobjs,
			alCons([]any{alAt(it, 0), alAt(it, 2)}, acc),
		)
	} else if pairp(dobjs) {
		o := alHead(dobjs)
		return xavFpCollectLblPairs(iv, i, n, alTail(dobjs), alCons([]any{nth(0, o), nth(1, o)}, acc))
	} else {
		return reverse(acc)
	}
}

// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
func xavFpUserInstsSafeP(insts []any) bool {
	if (insts == nil) {
		return true
	} else if (!pairp(insts)) {
		return nil
	} else {
		ins := alHead(insts)
		if (!(pairp(ins) && alTruthy(fixnump(alHead(ins))))) {
			return nil
		} else {
			op := alHead(ins)
			if ((op >= 46) && (op <= 50)) {
				return nil
			} else if (op == 51) {
				if (alTail(ins) == nil) {
					return xavFpUserInstsSafeP(alTail(insts))
				} else {
					panic("non-exhaustive")
				}
			} else if (op == 191) {
				if ((alTail(ins) == nil) ||
					(pairp(alTail(ins)) &&
						(alTail(alTail(ins)) == nil) &&
						alTruthy(fixnump(nth(1, ins))) &&
						(nth(1, ins) >= 0) &&
						(nth(1, ins) <= 31))) {
					return xavFpUserInstsSafeP(alTail(insts))
				} else {
					panic("non-exhaustive")
				}
			} else {
				return xavFpUserInstsSafeP(alTail(insts))
			}
		}
	}
}

// Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops.
// local
func xavFpExtractUfns(umir any, acc []any) struct{ Head bool; Tail []any } {
	if (umir == nil) {
		return struct{ Head bool; Tail []any }{Head: true, Tail: reverse(acc)}
	} else if (!pairp(umir)) {
		return struct{ Head bool; Tail []any }{Head: nil, Tail: nil}
	} else {
		fe := alHead(umir)
		if (!(pairp(fe) &&
			(xavListLen(fe) >= 5) &&
			stringp(nth(0, fe)) &&
			pairp(nth(4, fe)) &&
			alTruthy(xavFpUserInstsSafeP(nth(4, fe))))) {
			return struct{ Head bool; Tail []any }{Head: nil, Tail: nil}
		} else {
			return xavFpExtractUfns(alTail(umir), alCons([]any{nth(0, fe), nth(4, fe)}, acc))
		}
	}
}

// Collect `(rt-name start-va)` pairs for all `rt` items in `iv`.
// local
func xavFpCollectRtItems(iv []any, i int64, n int64, acc []any) []any {
	if (i >= n) {
		return reverse(acc)
	} else {
		it := alAt(iv, i)
		return xavFpCollectRtItems(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if alEq(alAt(it, 1), alSym("rt")) { return alCons([]any{alAt(it, 0), alAt(it, 2)}, acc) }; return acc }(),
		)
	}
}

// True when `iv` contains a `'stub` item named `nm`.
// local
func xavFpHasStubP(iv []any, i int64, n int64, nm string) bool {
	if (i >= n) {
		return nil
	} else if (alEq(alAt(alAt(iv, i), 1), alSym("stub")) && alEqual(alAt(alAt(iv, i), 0), nm)) {
		return true
	} else {
		return xavFpHasStubP(iv, alWrap((i + 1)), n, nm)
	}
}

// Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`.
// local
// !caps: (!fs !exec)
func xavFpRunGrounding(comp string, td string, bclo any, jsyms any, dv int64, vbase int64, lbls []any, ufns []any, rtItems []any, o2P bool, cliMainP bool, initArgs []any) struct{ Head bool; Tail any } {
	reqP := xavPathJoin(td, "fpre-ground-req.aln")
	outP := xavPathJoin(td, "fpre-ground-out.sexp")
	body := alCat(formatSexp(bclo), "\n", formatSexp(jsyms), "\n", alStr(dv), "\n", alStr(vbase), "\n", formatSexp(lbls), "\n", formatSexp(ufns), "\n", formatSexp(rtItems), "\n", formatSexp([]any{o2P, cliMainP}), "\n", formatSexp(initArgs), "\n")
	writeFile(reqP, body)
	ok, why := xavRunCmd(
	[]any{comp, "--call", "xa-m4b-verify-grounding", "--aln-file-arg", reqP, "--out", outP},
	"verify grounding",
)
	if (!alTruthy(ok)) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("trusted grounding failed: ", why)}
	} else {
		forms := parseLisp(readFile(outP))
		if (pairp(forms) &&
			(alTail(forms) == nil) &&
			pairp(alHead(forms)) &&
			(xavListLen(alHead(forms)) == 12)) {
			return struct{ Head bool; Tail any }{Head: true, Tail: alHead(forms)}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: "malformed grounding response from compiler"}
		}
	}
}

// Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list.
// local
func xavFpReencMap(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xavFpReencMap(alTail(xs), alPut(m, nth(0, e), alTail(e)))
	}
}

// Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list.
// local
func xavFpRtReencMap(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xavFpRtReencMap(alTail(xs), alPut(m, nth(0, e), alTail(e)))
	}
}

// Build `stub-name -> stub-va` map from grounding `stub-vas` list.
// local
func xavFpStubVaMap(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xavFpStubVaMap(alTail(xs), alPut(m, nth(0, e), nth(1, e)))
	}
}

// Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte.
// local
func xavFpCheckRtFbBytes(elf string, dataOff int64, dataFilesz int64, rtdsz int64, wantSha string) string {
	if ((rtdsz < 0) || (rtdsz > dataFilesz)) {
		return "rebuilt runtime file-backed data size exceeds ELF data filesz"
	} else if (!(alEqual(xavFpSha256Hex(alSub(elf, dataOff, alWrap((dataOff + rtdsz)))), wantSha))) {
		return "ELF runtime file-backed data bytes differ from rebuilt runtime data"
	} else {
		return ""
	}
}

// Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte.
// local
func xavFpCheckStubItems(iv []any, i int64, n int64, elf string, vbase int64, trampEndVa int64, svM map[any]any, initVa int64, initLen int64, initSha string, seenInit bool) string {
	if (i >= n) {
		if alTruthy(seenInit) {
			return ""
		} else {
			return "missing xa_init_program stub"
		}
	} else {
		it := alAt(iv, i)
		if (!(alEq(alAt(it, 1), alSym("stub")))) {
			return xavFpCheckStubItems(
				iv,
				alWrap((i + 1)),
				n,
				elf,
				vbase,
				trampEndVa,
				svM,
				initVa,
				initLen,
				initSha,
				seenInit,
			)
		} else {
			nm := alAt(it, 0)
			st := alAt(it, 2)
			en := alAt(it, 3)
			if alEqual(nm, "xa_init_program") {
				rEnd := alWrap((st + initLen))
				if alTruthy(seenInit) {
					return "duplicate xa_init_program stub"
				} else if (!(initVa == st)) {
					return "regenerated xa_init_program start VA disagrees with item start"
				} else if ((initLen <= 0) || (rEnd > en)) {
					return "regenerated xa_init_program exceeds item bounds"
				} else if (!(alTruthy(xavFpPadBytesP(elf, alWrap((rEnd - vbase)), alWrap((en - vbase)))))) {
					return "non-padding trailing bytes after regenerated xa_init_program"
				} else if (!(alEqual(xavFpSha256Hex(alSub(elf, alWrap((st - vbase)), alWrap((rEnd - vbase)))), initSha))) {
					return "ELF xa_init_program bytes differ from trusted init generator"
				} else {
					return xavFpCheckStubItems(
						iv,
						alWrap((i + 1)),
						n,
						elf,
						vbase,
						trampEndVa,
						svM,
						initVa,
						initLen,
						initSha,
						true,
					)
				}
			} else if (!(alHas(svM, nm))) {
				return alCat("stub not emitted by trusted trampoline generator: ", nm)
			} else if (!(st == alGet(svM, nm))) {
				return alCat("stub VA disagrees with trusted trampoline generator: ", nm)
			} else if (st >= trampEndVa) {
				return alCat("stub starts past regenerated trampoline prefix: ", nm)
			} else if ((en > trampEndVa) &&
				(!(alTruthy(xavFpPadBytesP(elf, alWrap((trampEndVa - vbase)), alWrap((en - vbase))))))) {
				return alCat("non-padding bytes after regenerated trampoline prefix in ", nm)
			} else {
				return xavFpCheckStubItems(
					iv,
					alWrap((i + 1)),
					n,
					elf,
					vbase,
					trampEndVa,
					svM,
					initVa,
					initLen,
					initSha,
					seenInit,
				)
			}
		}
	}
}

// Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record.
// local
func xavFpCheckStubPin(iv []any, niv int64, elf string, vbase int64, textEnd int64, stubPin []any, initPin []any) string {
	tlen := nth(0, stubPin)
	tsha := nth(1, stubPin)
	svM := xavFpStubVaMap(nth(2, stubPin), map[any]any{})
	tendOff := alWrap((192 + tlen))
	iva := nth(0, initPin)
	ilen := nth(1, initPin)
	isha := nth(2, initPin)
	if ((tlen <= 0) || (tendOff > textEnd)) {
		return "regenerated trampoline prefix exceeds text segment"
	} else if (!(alEqual(xavFpSha256Hex(alSub(elf, 192, tendOff)), tsha))) {
		return "ELF trampoline/stub bytes differ from trusted trampoline generator"
	} else {
		return xavFpCheckStubItems(
			iv,
			0,
			niv,
			elf,
			vbase,
			alWrap((vbase + tendOff)),
			svM,
			iva,
			ilen,
			isha,
			nil,
		)
	}
}

// Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`.
// local
func xavFpCheckRtOpens(raw string, st int64, opens []any, udataLo int64, udataHi int64, dranges []any, nm string) string {
	if (opens == nil) {
		return ""
	} else {
		off := alHead(opens)
		tva := alWrap((alWrap((st + alWrap((off + 4)))) + xavFpI32(raw, off)))
		if ((tva >= udataLo) && (tva < udataHi) && alTruthy(xavFpInDataObjsP(dranges, tva))) {
			return xavFpCheckRtOpens(raw, st, alTail(opens), udataLo, udataHi, dranges, nm)
		} else {
			return alCat("rt template open data relocation targets outside user data in ", nm, " at +", alStr(off))
		}
	}
}

// Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template.
// local
func xavFpMaskRtOpens(raw string, opens []any, pos int64, n int64, acc []any) string {
	if (opens == nil) {
		return bytesConcat(reverse(func() any { if (pos < n) { return alCons(alSub(raw, pos, n), acc) }; return acc }()))
	} else {
		off := alHead(opens)
		acc1 := func() any { if (off > pos) { return alCons(alSub(raw, pos, off), acc) }; return acc }()
		return xavFpMaskRtOpens(raw, alTail(opens), alWrap((off + 4)), n, alCons(bytesU32(0), acc1))
	}
}

// Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding).
// local
func xavFpCheckRtReenc(iv []any, i int64, n int64, elf string, vbase int64, rtM map[any]any, udataLo int64, udataHi int64, dranges []any) string {
	if (i >= n) {
		return ""
	} else {
		it := alAt(iv, i)
		if (!(alEq(alAt(it, 1), alSym("rt")))) {
			return xavFpCheckRtReenc(iv, alWrap((i + 1)), n, elf, vbase, rtM, udataLo, udataHi, dranges)
		} else {
			nm := alAt(it, 0)
			st := alAt(it, 2)
			en := alAt(it, 3)
			re := alGet(rtM, nm)
			if (re == nil) {
				return alCat("rt item missing from template regeneration: ", nm)
			} else {
				tlen := nth(0, re)
				tsha := nth(1, re)
				opens := nth(2, re)
				rEnd := alWrap((st + tlen))
				if (rEnd > en) {
					return alCat("regenerated rt template exceeds item bounds for ", nm)
				} else if (!(alTruthy(xavFpPadBytesP(elf, alWrap((rEnd - vbase)), alWrap((en - vbase)))))) {
					return alCat("non-padding trailing bytes after regenerated rt template in ", nm)
				} else {
					raw := alSub(elf, alWrap((st - vbase)), alWrap((rEnd - vbase)))
					oerr := xavFpCheckRtOpens(raw, st, opens, udataLo, udataHi, dranges, nm)
					chkS := func() any { if (opens == nil) { return raw }; return xavFpMaskRtOpens(raw, opens, 0, tlen, nil) }()
					if (!(alEqual(oerr, ""))) {
						return oerr
					} else if (!(alEqual(xavFpSha256Hex(chkS), tsha))) {
						return alCat("ELF bytes differ from trusted x86-64 template shard for ", nm)
					} else {
						return xavFpCheckRtReenc(iv, alWrap((i + 1)), n, elf, vbase, rtM, udataLo, udataHi, dranges)
					}
				}
			}
		}
	}
}

// Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding).
// local
func xavFpCheckUserReenc(iv []any, i int64, n int64, elf string, vbase int64, reencM map[any]any) string {
	if (i >= n) {
		return ""
	} else {
		it := alAt(iv, i)
		if (!(alEq(alAt(it, 1), alSym("user")))) {
			return xavFpCheckUserReenc(iv, alWrap((i + 1)), n, elf, vbase, reencM)
		} else {
			nm := alAt(it, 0)
			st := alAt(it, 2)
			en := alAt(it, 3)
			re := alGet(reencM, nm)
			if (re == nil) {
				return alCat("user item missing from USER-MIR re-encoding: ", nm)
			} else {
				rst := nth(0, re)
				rlen := nth(1, re)
				rsha := nth(2, re)
				if (!(rst == st)) {
					return alCat("re-encoded USER-MIR start VA disagrees with item start for ", nm)
				} else if (alWrap((st + rlen)) > en) {
					return alCat("re-encoded USER-MIR exceeds item bounds for ", nm)
				} else if (!(alTruthy(xavFpPadBytesP(elf, alWrap((alWrap((st + rlen)) - vbase)), alWrap((en - vbase)))))) {
					return alCat("non-padding trailing bytes after re-encoded USER-MIR in ", nm)
				} else if (!(alEqual(xavFpSha256Hex(alSub(elf, alWrap((st - vbase)), alWrap((alWrap((st + rlen)) - vbase)))), rsha))) {
					return alCat("ELF bytes differ from trusted re-encoding of USER-MIR for ", nm)
				} else {
					return xavFpCheckUserReenc(iv, alWrap((i + 1)), n, elf, vbase, reencM)
				}
			}
		}
	}
}

// Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
// Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
// local
func xavFpDecModrm(s string, p int64, end int64, rexR int64, rexB int64) []any {
	if (p >= end) {
		return []any{-1, 0, 0, 0, nil, 0, nil, 0}
	} else {
		mrm := alAt(s, p)
		mod := alShr(mrm, 6)
		reg := ((alShr(mrm, 3) & 7) | alWrap(alShl(rexR, 3)))
		rmLo := (mrm & 7)
		rm := (rmLo | alWrap(alShl(rexB, 3)))
		p1 := alWrap((p + 1))
		if (mod == 3) {
			return []any{p1, 3, reg, rm, nil, 0, nil, 0}
		} else if ((mod == 0) && (rmLo == 5)) {
			if (alWrap((p1 + 4)) > end) {
				return []any{-1, 0, 0, 0, nil, 0, nil, 0}
			} else {
				return []any{alWrap((p1 + 4)), 0, reg, rm, true, xavFpI32(s, p1), nil, 0}
			}
		} else {
			hasSib := (rmLo == 4)
			sib := func() any { if (alTruthy(hasSib) && (p1 < end)) { return alAt(s, p1) }; return 0 }()
			p2 := func() any { if alTruthy(hasSib) { return alWrap((p1 + 1)) }; return p1 }()
			baseLo := func() any { if alTruthy(hasSib) { return (sib & 7) }; return rmLo }()
			dispLen := func() any {
				if (mod == 1) {
					return 1
				} else if (mod == 2) {
					return 4
				} else if ((mod == 0) && alTruthy(hasSib) && (baseLo == 5)) {
					return 4
				} else {
					return 0
				}
			}()
			p3 := alWrap((p2 + dispLen))
			rbpP := ((!alTruthy(hasSib)) && (rm == 5) && ((mod == 1) || (mod == 2)))
			rbpD := func() any { if (alTruthy(rbpP) && (p3 <= end)) { return func() any { if (mod == 1) { return xavFpI8(s, p2) }; return xavFpI32(s, p2) }() }; return 0 }()
			if ((alTruthy(hasSib) && (p1 >= end)) || (p3 > end)) {
				return []any{-1, 0, 0, 0, nil, 0, nil, 0}
			} else {
				return []any{p3, mod, reg, rm, nil, 0, rbpP, rbpD}
			}
		}
	}
}

// True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`).
// local
func xavFpFma3OpP(op int64) bool {
	return (((op >= 150) && (op <= 159)) || ((op >= 166) && (op <= 175)) || ((op >= 182) && (op <= 191)))
}

// True when VEX/EVEX map-1 opcode `op` takes an imm8 byte.
// local
func xavFpVexM1Imm8P(op int64) bool {
	return (((op >= 112) && (op <= 115)) || (op == 194) || (op == 196) || (op == 197) || (op == 198))
}

// True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
// `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
// vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
// local
func xavFpAvx2IntOpP(mapSel int64, op int64) bool {
	return (((mapSel == 2) && (op == 89)) ||
		((mapSel == 3) && ((op == 56) || (op == 57))) ||
		((mapSel == 1) &&
			((op == 251) ||
				(op == 219) ||
				(op == 244) ||
				(op == 108) ||
				(op == 115) ||
				(op == 112) ||
				(op == 212) ||
				(op == 239) ||
				(op == 235) ||
				(op == 116) ||
				(op == 111) ||
				(op == 127))))
}

// Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`.
// local
func xavFpDecVex(s string, p0 int64, p int64, end int64, pc int64) []any {
	v0 := alAt(s, p)
	vex3 := (v0 == 196)
	hdr := func() any { if alTruthy(vex3) { return 3 }; return 2 }()
	if (alWrap((p + alWrap((hdr + 1)))) > end) {
		return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
	} else {
		b1 := alAt(s, alWrap((p + 1)))
		mapSel := func() any { if alTruthy(vex3) { return (b1 & 31) }; return 1 }()
		rexR := func() any { if ((b1 & 128) == 0) { return 1 }; return 0 }()
		rexB := func() any { if (alTruthy(vex3) && ((b1 & 32) == 0)) { return 1 }; return 0 }()
		vexL := (!((alAt(s, alWrap((p + func() any { if alTruthy(vex3) { return 2 }; return 1 }()))) & 4) == 0))
		op := alAt(s, alWrap((p + hdr)))
		pMrm := alWrap((p + alWrap((hdr + 1))))
		if ((mapSel < 1) || (mapSel > 3)) {
			return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
		} else if ((mapSel == 1) && (op == 119)) {
			return []any{alWrap((pMrm - p0)), alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
		} else {
			mr := xavFpDecModrm(s, pMrm, end, rexR, rexB)
			pImm := alAt(mr, 0)
			hasImm := alOr(
				(mapSel == 3),
				func() any {
					return alAnd((mapSel == 1), func() any { return xavFpVexM1Imm8P(op) })
				},
			)
			pEnd := func() any { if ((pImm >= 0) && alTruthy(hasImm)) { return alWrap((pImm + 1)) }; return pImm }()
			fpx := func() any {
				if ((mapSel == 2) && alTruthy(xavFpFma3OpP(op))) {
					return alSym("fma")
				} else if (alTruthy(vexL) && alTruthy(xavFpAvx2IntOpP(mapSel, op))) {
					return alSym("avx2")
				} else if (alTruthy(vex3) && (mapSel == 1) && ((op == 110) || (op == 126))) {
					return alSym("avx2")
				} else if (((mapSel == 2) && (op == 19)) || ((mapSel == 3) && (op == 29))) {
					return alSym("f16c")
				} else {
					return nil
				}
			}()
			wrP := ((mapSel == 1) && ((op == 17) || (op == 127) || (op == 41) || (op == 214)))
			ripP := alAt(mr, 4)
			ripA := func() any { if alTruthy(ripP) { return alWrap((alWrap((pc + alWrap((pEnd - p0)))) + alAt(mr, 5))) }; return 0 }()
			rk := func() any { if alTruthy(ripP) { return func() any { if alTruthy(wrP) { return alSym("write") }; return alSym("read") }() }; return nil }()
			if ((pImm < 0) || (pEnd > end)) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				return []any{alWrap((pEnd - p0)), alSym("other"), 0, 0, rk, ripA, nil, fpx, []any{alSym("kill-all")}}
			}
		}
	}
}

// Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`.
// local
func xavFpDecEvex(s string, p0 int64, p int64, end int64, pc int64) []any {
	if (alWrap((p + 5)) > end) {
		return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
	} else {
		e0 := alAt(s, alWrap((p + 1)))
		e1 := alAt(s, alWrap((p + 2)))
		mapSel := (e0 & 7)
		rexR := func() any { if ((e0 & 128) == 0) { return 1 }; return 0 }()
		rexB := func() any { if ((e0 & 32) == 0) { return 1 }; return 0 }()
		op := alAt(s, alWrap((p + 4)))
		pMrm := alWrap((p + 5))
		if ((!((e0 & 8) == 0)) || (!((e1 & 4) == 4)) || (mapSel < 1) || (mapSel > 3)) {
			return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
		} else {
			mr := xavFpDecModrm(s, pMrm, end, rexR, rexB)
			pImm := alAt(mr, 0)
			hasImm := alOr(
				(mapSel == 3),
				func() any {
					return alAnd((mapSel == 1), func() any { return xavFpVexM1Imm8P(op) })
				},
			)
			pEnd := func() any { if ((pImm >= 0) && alTruthy(hasImm)) { return alWrap((pImm + 1)) }; return pImm }()
			fpx := alSym("avx512")
			wrP := ((mapSel == 1) && ((op == 17) || (op == 127) || (op == 41) || (op == 214)))
			ripP := alAt(mr, 4)
			ripA := func() any { if alTruthy(ripP) { return alWrap((alWrap((pc + alWrap((pEnd - p0)))) + alAt(mr, 5))) }; return 0 }()
			rk := func() any { if alTruthy(ripP) { return func() any { if alTruthy(wrP) { return alSym("write") }; return alSym("read") }() }; return nil }()
			if ((pImm < 0) || (pEnd > end)) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				return []any{alWrap((pEnd - p0)), alSym("other"), 0, 0, rk, ripA, nil, fpx, []any{alSym("kill-all")}}
			}
		}
	}
}

// True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder.
// local
func xavFp0fModrmOkP(op int64) bool {
	return (((op >= 16) && (op <= 23)) ||
		(op == 31) ||
		((op >= 40) && (op <= 47)) ||
		((op >= 64) && (op <= 118)) ||
		(op == 126) ||
		(op == 127) ||
		((op >= 144) && (op <= 159)) ||
		(op == 163) ||
		(op == 164) ||
		(op == 165) ||
		(op == 171) ||
		(op == 172) ||
		(op == 173) ||
		(op == 174) ||
		(op == 175) ||
		(op == 176) ||
		(op == 177) ||
		(op == 179) ||
		(op == 182) ||
		(op == 183) ||
		(op == 184) ||
		(op == 186) ||
		(op == 187) ||
		(op == 188) ||
		(op == 189) ||
		(op == 190) ||
		(op == 191) ||
		(op == 192) ||
		(op == 193) ||
		(op == 194) ||
		(op == 196) ||
		(op == 197) ||
		(op == 198) ||
		((op >= 208) && (op <= 255)))
}

// Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes.
// local
func xavFpDec0f(s string, p0 int64, p2 int64, end int64, pc int64, rexR int64, rexB int64) []any {
	if (p2 >= end) {
		return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
	} else {
		op := alAt(s, p2)
		p3 := alWrap((p2 + 1))
		if ((op >= 128) && (op <= 143)) {
			if (alWrap((p3 + 4)) > end) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				ln := alWrap((alWrap((p3 + 4)) - p0))
				return []any{
					ln,
					alSym("jcc"),
					alWrap((alWrap((pc + ln)) + xavFpI32(s, p3))),
					(op & 15),
					nil,
					0,
					nil,
					nil,
					[]any{alSym("nop")},
				}
			}
		} else if ((op == 11) || (op == 5) || (op == 162) || (op == 49)) {
			return []any{
				alWrap((p3 - p0)),
				func() any { if (op == 11) { return alSym("trap") }; return alSym("other") }(),
				0,
				0,
				nil,
				0,
				nil,
				nil,
				func() any { if (op == 11) { return []any{alSym("nop")} }; return []any{alSym("kill-all")} }(),
			}
		} else if ((op == 1) && (p3 < end) && (alAt(s, p3) == 208)) {
			return []any{
				alWrap((alWrap((p3 + 1)) - p0)),
				alSym("other"),
				0,
				0,
				nil,
				0,
				nil,
				nil,
				[]any{alSym("kill-all")},
			}
		} else if ((op >= 200) && (op <= 207)) {
			return []any{
				alWrap((p3 - p0)),
				alSym("other"),
				0,
				0,
				nil,
				0,
				nil,
				nil,
				[]any{alSym("kill-r"), (alWrap((op - 200)) | alWrap(alShl(rexB, 3))), true},
			}
		} else if ((op == 56) || (op == 58)) {
			if (p3 >= end) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				op3 := alAt(s, p3)
				mr := xavFpDecModrm(s, alWrap((p3 + 1)), end, rexR, rexB)
				pe := func() any { if (op == 58) { return alWrap((alAt(mr, 0) + 1)) }; return alAt(mr, 0) }()
				fpx := func() any { if ((op == 58) && (op3 == 11)) { return alSym("sse41") }; return nil }()
				if ((alAt(mr, 0) < 0) || (pe > end)) {
					return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
				} else {
					return []any{
						alWrap((pe - p0)),
						alSym("other"),
						0,
						0,
						func() any { if alTruthy(alAt(mr, 4)) { return alSym("read") }; return nil }(),
						func() any { if alTruthy(alAt(mr, 4)) { return alWrap((alWrap((pc + alWrap((pe - p0)))) + alAt(mr, 5))) }; return 0 }(),
						nil,
						fpx,
						[]any{alSym("kill-all")},
					}
				}
			}
		} else if (!alTruthy(xavFp0fModrmOkP(op))) {
			return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
		} else {
			mr := xavFpDecModrm(s, p3, end, rexR, rexB)
			pImm := alAt(mr, 0)
			hasI8 := ((op == 112) ||
				(op == 113) ||
				(op == 114) ||
				(op == 115) ||
				(op == 164) ||
				(op == 172) ||
				(op == 186) ||
				(op == 194) ||
				(op == 196) ||
				(op == 197) ||
				(op == 198))
			pe := func() any { if ((pImm >= 0) && alTruthy(hasI8)) { return alWrap((pImm + 1)) }; return pImm }()
			wrP := ((op == 17) ||
				(op == 41) ||
				(op == 127) ||
				(op == 176) ||
				(op == 177) ||
				(op == 192) ||
				(op == 193) ||
				(op == 214) ||
				((op >= 144) && (op <= 159)))
			ripP := alAt(mr, 4)
			ripA := func() any { if alTruthy(ripP) { return alWrap((alWrap((pc + alWrap((pe - p0)))) + alAt(mr, 5))) }; return 0 }()
			rop := func() any {
				if ((op == 31) ||
					(op == 16) ||
					(op == 40) ||
					((op >= 81) && (op <= 95)) ||
					(op == 110) ||
					(op == 111)) {
					return []any{alSym("nop")}
				} else if ((op == 182) || (op == 183) || (op == 190) || (op == 191) || ((op >= 64) && (op <= 79))) {
					return []any{alSym("kill-r"), alAt(mr, 2), true}
				} else if ((op == 175) || (op == 184) || (op == 188) || (op == 189)) {
					return []any{alSym("kill-r"), alAt(mr, 2), nil}
				} else if ((op == 46) || (op == 47)) {
					return []any{alSym("kill-flags")}
				} else {
					return []any{alSym("kill-all")}
				}
			}()
			if ((pImm < 0) || (pe > end)) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				return []any{
					alWrap((pe - p0)),
					func() any { if (op == 31) { return alSym("nop") }; return alSym("other") }(),
					0,
					0,
					func() any { if alTruthy(ripP) { return func() any { if alTruthy(wrP) { return alSym("write") }; return alSym("read") }() }; return nil }(),
					ripA,
					nil,
					nil,
					rop,
				}
			}
		}
	}
}

// True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`).
// local
func xavFpAluMrP(op int64) bool {
	return ((op <= 57) && ((op & 7) <= 1))
}

// True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`).
// local
func xavFpAluRmP(op int64) bool {
	return ((op <= 59) &&
		alTruthy(func() any {
			lo := (op & 7)
			return ((lo == 2) || (lo == 3))
		}()))
}

// True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder.
// local
func xavFp1bModrmOkP(op int64, regLo int64) bool {
	return (alTruthy(xavFpAluMrP(op)) ||
		alTruthy(xavFpAluRmP(op)) ||
		(op == 99) ||
		(op == 105) ||
		(op == 107) ||
		(op == 128) ||
		(op == 129) ||
		(op == 131) ||
		(op == 132) ||
		(op == 133) ||
		(op == 134) ||
		(op == 135) ||
		(op == 136) ||
		(op == 137) ||
		(op == 138) ||
		(op == 139) ||
		(op == 141) ||
		((op == 143) && (regLo == 0)) ||
		(op == 192) ||
		(op == 193) ||
		(((op == 198) || (op == 199)) && (regLo == 0)) ||
		(op == 208) ||
		(op == 209) ||
		(op == 210) ||
		(op == 211) ||
		(op == 246) ||
		(op == 247) ||
		((op == 254) && (regLo <= 1)) ||
		((op == 255) && ((regLo <= 2) || (regLo == 4) || (regLo == 6))))
}

// True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk).
// local
func xavFp8bitOpP(op int64) bool {
	return ((op == 128) ||
		(op == 134) ||
		(op == 136) ||
		(op == 138) ||
		(op == 192) ||
		(op == 198) ||
		(op == 208) ||
		(op == 210) ||
		(op == 246) ||
		(op == 254) ||
		((alTruthy(xavFpAluMrP(op)) || alTruthy(xavFpAluRmP(op))) && ((op & 1) == 0)))
}

// Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS).
// local
func xavFp1bRop(op int64, mod int64, reg int64, rm int64, regLo int64, rexW int64, p66 bool, pseg bool, ripP bool, rk any, ripA int64, rbpP bool, rbpD int64, wrP bool, iv int64) []any {
	is8 := xavFp8bitOpP(op)
	wSz := func() any {
		if alTruthy(is8) {
			return 1
		} else if (rexW == 1) {
			return 8
		} else if alTruthy(p66) {
			return 2
		} else {
			return 4
		}
	}()
	cmpP := ((op == 56) ||
		(op == 57) ||
		(op == 58) ||
		(op == 59) ||
		(op == 132) ||
		(op == 133) ||
		(((op == 128) || (op == 129) || (op == 131)) && (regLo == 7)) ||
		(((op == 246) || (op == 247)) && (regLo <= 1)))
	if ((op == 255) && (regLo == 2)) {
		return []any{alSym("kill-all")}
	} else if ((op == 255) && (regLo == 4)) {
		return []any{alSym("nop")}
	} else if ((op == 134) || (op == 135)) {
		return []any{alSym("xchg")}
	} else if (((op == 246) || (op == 247)) && (regLo >= 4)) {
		return []any{alSym("kill-all")}
	} else if alTruthy(pseg) {
		if alTruthy(ripP) {
			return []any{alSym("kill-all")}
		} else if alTruthy(wrP) {
			return []any{alSym("kill-all")}
		} else if ((!alTruthy(is8)) && ((op == 139) || (op == 141) || (op == 99))) {
			return []any{alSym("kill-r"), reg, true}
		} else {
			return []any{alSym("kill-all")}
		}
	} else if (alTruthy(ripP) && alEq(rk, alSym("load"))) {
		return []any{alSym("load-flag"), reg, ripA}
	} else if (alTruthy(ripP) && alEq(rk, alSym("cmp0"))) {
		return []any{alSym("cmp-m0"), ripA}
	} else if (alTruthy(ripP) && (op == 141)) {
		return []any{alSym("lea-rip"), reg}
	} else if ((op == 141) && (!(mod == 3))) {
		return []any{alSym("lea-reg"), reg, rm}
	} else if ((op == 137) && (rexW == 1) && (mod == 3)) {
		return []any{alSym("mov-rr"), rm, reg}
	} else if ((op == 139) && (rexW == 1) && (mod == 3)) {
		return []any{alSym("mov-rr"), reg, rm}
	} else if ((op == 137) && (rexW == 1) && alTruthy(rbpP)) {
		return []any{alSym("spill"), rbpD, reg}
	} else if ((op == 139) && (rexW == 1) && alTruthy(rbpP)) {
		return []any{alSym("reload"), reg, rbpD}
	} else if ((op == 137) && (!(mod == 3)) && (rm == 4)) {
		return []any{alSym("stk-store"), reg}
	} else if ((op == 133) && (rexW == 1) && (mod == 3) && (reg == rm)) {
		return []any{alSym("test-r"), reg}
	} else if (((op == 131) || (op == 129)) && (rexW == 1) && (mod == 3) && (regLo == 7) && (iv == 0)) {
		return []any{alSym("cmp-r0"), rm}
	} else if alTruthy(cmpP) {
		return []any{alSym("kill-flags")}
	} else if (alTruthy(is8) && ((mod == 3) || alTruthy(xavFpAluRmP(op)) || (op == 138))) {
		return []any{alSym("kill-all")}
	} else if ((op == 139) || (op == 141) || (op == 99)) {
		return []any{alSym("kill-r"), reg, true}
	} else if (alTruthy(xavFpAluRmP(op)) || (op == 105) || (op == 107)) {
		return []any{alSym("kill-r"), reg, nil}
	} else if ((mod == 3) && ((op == 137) || (op == 199) || (op == 143))) {
		return []any{alSym("kill-r"), rm, true}
	} else if ((mod == 3) && (!(op == 255))) {
		return []any{alSym("kill-r"), rm, nil}
	} else if ((mod == 3) && (op == 255) && (regLo <= 1)) {
		return []any{alSym("kill-r"), rm, nil}
	} else if ((op == 255) && (regLo == 6)) {
		return []any{alSym("kill-mem"), true}
	} else if (alTruthy(wrP) && alTruthy(rbpP)) {
		return []any{alSym("kill-slot"), rbpD, wSz, ((op == 136) || (op == 137) || (op == 198) || (op == 199))}
	} else if alTruthy(wrP) {
		return []any{alSym("kill-mem"), ((op == 136) || (op == 137) || (op == 198) || (op == 199))}
	} else {
		return []any{alSym("kill-all")}
	}
}

// Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes).
// local
func xavFpDec1bModrm(s string, p0 int64, op int64, p int64, end int64, pc int64, rexW int64, rexR int64, rexB int64, p66 bool, plock bool, pseg bool) []any {
	mr := xavFpDecModrm(s, p, end, rexR, rexB)
	pImm := alAt(mr, 0)
	mod := alAt(mr, 1)
	reg := alAt(mr, 2)
	rm := alAt(mr, 3)
	ripP := alAt(mr, 4)
	rbpP := alAt(mr, 6)
	rbpD := alAt(mr, 7)
	regLo := (reg & 7)
	if ((pImm < 0) || (!(alTruthy(xavFp1bModrmOkP(op, regLo))))) {
		return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
	} else {
		immSz := func() any {
			if ((op == 128) || (op == 131) || (op == 192) || (op == 193) || (op == 198) || (op == 107)) {
				return 1
			} else if ((op == 246) && (regLo <= 1)) {
				return 1
			} else if ((op == 129) || (op == 199) || (op == 105) || ((op == 247) && (regLo <= 1))) {
				if (alTruthy(p66) && (rexW == 0)) {
					return 2
				} else {
					return 4
				}
			} else {
				return 0
			}
		}()
		pe := alWrap((pImm + immSz))
		if (pe > end) {
			return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
		} else {
			ln := alWrap((pe - p0))
			iv := func() any {
				if (immSz == 0) {
					return 0
				} else if (immSz == 1) {
					if ((op == 192) || (op == 193) || (op == 246)) {
						return alAt(s, pImm)
					} else {
						return xavFpI8(s, pImm)
					}
				} else if (immSz == 2) {
					return (alAt(s, pImm) | alWrap(alShl(alAt(s, alWrap((pImm + 1))), 8)))
				} else {
					return xavFpI32(s, pImm)
				}
			}()
			imms := func() any { if (immSz > 0) { return []any{iv} }; return nil }()
			ripA := func() any { if alTruthy(ripP) { return alWrap((alWrap((pc + ln)) + alAt(mr, 5))) }; return 0 }()
			wrP := alOr(
				plock,
				func() any {
					return alOr(
						(op == 136),
						func() any {
							return alOr(
								(op == 137),
								func() any {
									return alOr(
										(op == 198),
										func() any {
											return alOr(
												(op == 199),
												func() any {
													return alOr(
														(op == 134),
														func() any {
															return alOr(
																(op == 135),
																func() any {
																	return alOr(
																		alAnd(xavFpAluMrP(op), func() any { return ((!(op == 56)) && (!(op == 57))) }),
																		func() any {
																			return ((op == 192) ||
																				(op == 193) ||
																				(op == 208) ||
																				(op == 209) ||
																				(op == 210) ||
																				(op == 211) ||
																				(((op == 128) || (op == 129) || (op == 131)) && (!(regLo == 7))) ||
																				(((op == 246) || (op == 247)) && (regLo >= 2) && (regLo <= 3)) ||
																				(op == 254) ||
																				((op == 255) && (regLo <= 1)))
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
			rk := func() any {
				if (!alTruthy(ripP)) {
					return nil
				} else if alTruthy(pseg) {
					if alTruthy(wrP) {
						return alSym("write")
					} else {
						return alSym("read")
					}
				} else if (op == 141) {
					return alSym("lea")
				} else if alTruthy(wrP) {
					return alSym("write")
				} else if ((op == 139) && (rexW == 1)) {
					return alSym("load")
				} else if (((op == 131) || (op == 129)) && (rexW == 1) && (regLo == 7) && (iv == 0)) {
					return alSym("cmp0")
				} else if ((op == 133) || ((op == 247) && (regLo <= 1))) {
					return alSym("test")
				} else {
					return alSym("read")
				}
			}()
			kind := func() any {
				if ((op == 255) && (regLo == 2)) {
					return alSym("icall")
				} else if ((op == 255) && (regLo == 4)) {
					return alSym("ijmp")
				} else {
					return alSym("other")
				}
			}()
			rop := xavFp1bRop(op, mod, reg, rm, regLo, rexW, p66, pseg, ripP, rk, ripA, rbpP, rbpD, wrP, iv)
			return []any{ln, kind, 0, 0, rk, ripA, imms, nil, rop}
		}
	}
}

// Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed).
// local
func xavFpDecPfx(s string, p0 int64, p int64, end int64, pc int64, p66 bool, pf2 bool, pf3 bool, plock bool, pseg bool) []any {
	if ((p >= end) || (alWrap((p - p0)) > 4)) {
		return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
	} else {
		b := alAt(s, p)
		if (b == 102) {
			return xavFpDecPfx(s, p0, alWrap((p + 1)), end, pc, true, pf2, pf3, plock, pseg)
		} else if (b == 242) {
			return xavFpDecPfx(s, p0, alWrap((p + 1)), end, pc, p66, true, pf3, plock, pseg)
		} else if (b == 243) {
			return xavFpDecPfx(s, p0, alWrap((p + 1)), end, pc, p66, pf2, true, plock, pseg)
		} else if (b == 240) {
			return xavFpDecPfx(s, p0, alWrap((p + 1)), end, pc, p66, pf2, pf3, true, pseg)
		} else if ((b == 101) || (b == 100) || (b == 46) || (b == 38) || (b == 54) || (b == 62)) {
			return xavFpDecPfx(s, p0, alWrap((p + 1)), end, pc, p66, pf2, pf3, plock, true)
		} else if ((b == 196) || (b == 197)) {
			return xavFpDecVex(s, p0, p, end, pc)
		} else if (b == 98) {
			return xavFpDecEvex(s, p0, p, end, pc)
		} else {
			hasRex := ((b >= 64) && (b <= 79))
			rexW := func() any { if alTruthy(hasRex) { return (alShr(b, 3) & 1) }; return 0 }()
			rexR := func() any { if alTruthy(hasRex) { return (alShr(b, 2) & 1) }; return 0 }()
			rexB := func() any { if alTruthy(hasRex) { return (b & 1) }; return 0 }()
			p1 := func() any { if alTruthy(hasRex) { return alWrap((p + 1)) }; return p }()
			if (p1 >= end) {
				return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
			} else {
				op := alAt(s, p1)
				p2 := alWrap((p1 + 1))
				if (op == 15) {
					return xavFpDec0f(s, p0, p2, end, pc, rexR, rexB)
				} else if (op == 232) {
					if (alWrap((p2 + 4)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						ln := alWrap((alWrap((p2 + 4)) - p0))
						tgt := alWrap((alWrap((pc + ln)) + xavFpI32(s, p2)))
						return []any{ln, alSym("call"), tgt, 0, nil, 0, nil, nil, []any{alSym("direct-call"), tgt}}
					}
				} else if (op == 233) {
					if (alWrap((p2 + 4)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						ln := alWrap((alWrap((p2 + 4)) - p0))
						return []any{
							ln,
							alSym("jmp"),
							alWrap((alWrap((pc + ln)) + xavFpI32(s, p2))),
							0,
							nil,
							0,
							nil,
							nil,
							[]any{alSym("nop")},
						}
					}
				} else if (op == 235) {
					if (p2 >= end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						ln := alWrap((alWrap((p2 + 1)) - p0))
						return []any{
							ln,
							alSym("jmp"),
							alWrap((alWrap((pc + ln)) + xavFpI8(s, p2))),
							0,
							nil,
							0,
							nil,
							nil,
							[]any{alSym("nop")},
						}
					}
				} else if ((op >= 112) && (op <= 127)) {
					if (p2 >= end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						ln := alWrap((alWrap((p2 + 1)) - p0))
						return []any{
							ln,
							alSym("jcc"),
							alWrap((alWrap((pc + ln)) + xavFpI8(s, p2))),
							(op & 15),
							nil,
							0,
							nil,
							nil,
							[]any{alSym("nop")},
						}
					}
				} else if (op == 195) {
					return []any{alWrap((p2 - p0)), alSym("ret"), 0, 0, nil, 0, nil, nil, []any{alSym("nop")}}
				} else if (op == 204) {
					return []any{alWrap((p2 - p0)), alSym("trap"), 0, 0, nil, 0, nil, nil, []any{alSym("nop")}}
				} else if (op == 144) {
					return []any{alWrap((p2 - p0)), alSym("nop"), 0, 0, nil, 0, nil, nil, []any{alSym("nop")}}
				} else if ((op == 153) ||
					(op == 152) ||
					(op == 156) ||
					(op == 157) ||
					(op == 201) ||
					(op == 248) ||
					(op == 249) ||
					(op == 252) ||
					(op == 253) ||
					((op >= 164) && (op <= 167)) ||
					((op >= 170) && (op <= 175))) {
					return []any{alWrap((p2 - p0)), alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
				} else if ((op >= 80) && (op <= 95)) {
					return []any{
						alWrap((p2 - p0)),
						alSym("other"),
						0,
						0,
						nil,
						0,
						nil,
						nil,
						func() any { if (op >= 88) { return []any{alSym("pop-r"), (alWrap((op - 88)) | alWrap(alShl(rexB, 3)))} }; return []any{alSym("push-r"), (alWrap((op - 80)) | alWrap(alShl(rexB, 3)))} }(),
					}
				} else if (op == 106) {
					if (p2 >= end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 1)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{xavFpI8(s, p2)},
							nil,
							[]any{alSym("push-imm")},
						}
					}
				} else if (op == 104) {
					if (alWrap((p2 + 4)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 4)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{xavFpI32(s, p2)},
							nil,
							[]any{alSym("push-imm")},
						}
					}
				} else if ((op >= 184) && (op <= 191)) {
					isz := func() any { if (rexW == 1) { return 8 }; return 4 }()
					r := (alWrap((op - 184)) | alWrap(alShl(rexB, 3)))
					if (alWrap((p2 + isz)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						iv := func() any { if (isz == 8) { return xavFpU64(s, p2) }; return xavFpU32(s, p2) }()
						return []any{
							alWrap((alWrap((p2 + isz)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{iv},
							nil,
							[]any{alSym("kill-r"), r, true},
						}
					}
				} else if ((op >= 176) && (op <= 183)) {
					if (p2 >= end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 1)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{alAt(s, p2)},
							nil,
							[]any{alSym("kill-all")},
						}
					}
				} else if ((op == 5) ||
					(op == 13) ||
					(op == 21) ||
					(op == 29) ||
					(op == 37) ||
					(op == 45) ||
					(op == 53) ||
					(op == 61) ||
					(op == 169)) {
					if (alWrap((p2 + 4)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 4)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{xavFpI32(s, p2)},
							nil,
							func() any { if ((op == 61) || (op == 169)) { return []any{alSym("kill-flags")} }; return []any{alSym("kill-r"), 0, nil} }(),
						}
					}
				} else if ((op == 4) ||
					(op == 12) ||
					(op == 20) ||
					(op == 28) ||
					(op == 36) ||
					(op == 44) ||
					(op == 52) ||
					(op == 60) ||
					(op == 168)) {
					if (p2 >= end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 1)) - p0)),
							alSym("other"),
							0,
							0,
							nil,
							0,
							[]any{alAt(s, p2)},
							nil,
							func() any { if ((op == 60) || (op == 168)) { return []any{alSym("kill-flags")} }; return []any{alSym("kill-all")} }(),
						}
					}
				} else if (op == 194) {
					if (alWrap((p2 + 2)) > end) {
						return []any{-1, alSym("other"), 0, 0, nil, 0, nil, nil, []any{alSym("kill-all")}}
					} else {
						return []any{
							alWrap((alWrap((p2 + 2)) - p0)),
							alSym("ret"),
							0,
							0,
							nil,
							0,
							nil,
							nil,
							[]any{alSym("nop")},
						}
					}
				} else {
					return xavFpDec1bModrm(s, p0, op, p2, end, pc, rexW, rexR, rexB, p66, plock, pseg)
				}
			}
		}
	}
}

// Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple.
func xavFpDecodeOne(s string, p int64, end int64, pc int64) []any {
	return xavFpDecPfx(s, p, p, end, pc, nil, nil, nil, nil, nil)
}

// Convert a list to a vector in O(N) via in-place `!vec` updates.
// local
// !unique: v: (!vec any)
func xavFpL2vLoop(xs []any, v []any, i int64) []any {
	if (xs == nil) {
		return v
	} else {
		return xavFpL2vLoop(alTail(xs), alPut(v, i, alHead(xs)), alWrap((i + 1)))
	}
}

// Allocate and fill a vector from list `xs` in O(N).
// local
func xavFpListToVec(xs []any) []any {
	return xavFpL2vLoop(xs, vecMake(xavListLen(xs), nil), 0)
}

// Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`.
// local
func xavFpDecodeItemLoop(elf string, p int64, end int64, vbase int64, idx int64, o2i map[any]any, acc []any) []any {
	if (p >= end) {
		return []any{"", xavFpListToVec(reverse(acc)), o2i}
	} else {
		pc := alWrap((vbase + p))
		d := xavFpDecodeOne(elf, p, end, pc)
		ln := alAt(d, 0)
		if ((ln <= 0) || (alWrap((p + ln)) > end)) {
			return []any{alCat("failed to decode x86-64 instruction at VA ", alStr(pc)), []any{}, o2i}
		} else {
			return xavFpDecodeItemLoop(
				elf,
				alWrap((p + ln)),
				end,
				vbase,
				alWrap((idx + 1)),
				alPut(o2i, pc, idx),
				alCons([]any{
					pc,
					ln,
					alAt(d, 1),
					alAt(d, 2),
					alAt(d, 3),
					alAt(d, 4),
					alAt(d, 5),
					alAt(d, 6),
					alAt(d, 7),
					alAt(d, 8),
				}, acc),
			)
		}
	}
}

// Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves).
// local
func xavFpKnownStubP(nm string) bool {
	return (alEqual(nm, "_start") ||
		alEqual(nm, "m4b_detect_cpu_features") ||
		alEqual(nm, "m4b_detect_sse42") ||
		alEqual(nm, "m4b_detect_sse41") ||
		alEqual(nm, "m4b_detect_avx512vl_dq") ||
		alEqual(nm, "m4b_cstr_eq") ||
		alEqual(nm, "m4b_cstr_len") ||
		alEqual(nm, "m4b_write_u64") ||
		alEqual(nm, "m4b_print_gc_stats") ||
		alEqual(nm, "m4b_parse_cli_dashdash") ||
		alEqual(nm, "m4b_run_cli_call") ||
		alEqual(nm, "rt_gc_entry") ||
		alEqual(nm, "rt_call_clo") ||
		alEqual(nm, "rt_tail_guard") ||
		alEqual(nm, "rt_tail_guard_ret") ||
		alEqual(nm, "rt_tail_guard_chk") ||
		alEqual(nm, "rt_x64_wr_slow") ||
		alEqual(nm, "rt_call_clo_vec") ||
		alEqual(nm, "rt_catch_barrier") ||
		alEqual(nm, "rt_bad_ret") ||
		alEqual(nm, "rt_unwind_return") ||
		alEqual(nm, "rt_b_xa_try") ||
		alEqual(nm, "rt_try_catch") ||
		alEqual(nm, "rt_m4b_ur_arena_r15") ||
		alEqual(nm, "rt_clone_thread") ||
		alEqual(nm, "rt_sb_longjmp") ||
		alEqual(nm, "rt_jit_invoke_tramp") ||
		alEqual(nm, "rt_sb_catch") ||
		alEqual(nm, "rt_crc32c_hw") ||
		alEqual(nm, "rt_sandbox_worker_main") ||
		alEqual(nm, "rt_w2s_jit_cli_exec") ||
		alEqual(nm, "rt_w2s_jit_cli_cleanup") ||
		alEqual(nm, "rt_b_xa_jit_call") ||
		alEqual(nm, "xa_init_program") ||
		alEqual(nm, "rt_w2s_unwind_try_jit") ||
		alEqual(nm, "rt_thr_pthread_start") ||
		alEqual(nm, "rt_sha256_blocks_shani") ||
		alEqual(nm, "rt_sha1_blocks_shani") ||
		alEqual(nm, "rt_aead_hw_probe") ||
		alEqual(nm, "rt_aead_aes128_ecb_hw") ||
		alEqual(nm, "rt_aead_aes_ecb_hw") ||
		alEqual(nm, "rt_aead_aes128_cbcmac_hw") ||
		alEqual(nm, "rt_aead_aes128_ctr_hw") ||
		alEqual(nm, "rt_aead_aes128_gcm_hw") ||
		alEqual(nm, "rt_aead_aes256_gcm_hw") ||
		alEqual(nm, "rt_adler32_hw") ||
		alEqual(nm, "rt_aead_aes256_gcm_siv_hw") ||
		alEqual(nm, "rt_argon2_fill_block_avx512") ||
		alEqual(nm, "rt_argon2_fill_block_avx2") ||
		alEqual(nm, "rt_cg3_probe") ||
		alEqual(nm, "rt_crc32_ieee_hw") ||
		alEqual(nm, "rt_media_hw_probe") ||
		alEqual(nm, "rt_aead_chacha20_avx2") ||
		alEqual(nm, "rt_aead_chacha20_avx512") ||
		alEqual(nm, "rt_aead_poly1305_x64") ||
		alEqual(nm, "rt_sha512_hw_probe") ||
		alEqual(nm, "rt_sha512_blocks_hw") ||
		alEqual(nm, "rt_sha512_blocks_avx512") ||
		alEqual(nm, "rt_pqc_hw_probe") ||
		alEqual(nm, "rt_keccak1x_hw") ||
		alEqual(nm, "rt_keccak1x_avx512") ||
		alEqual(nm, "rt_keccak1x_absorb_avx512") ||
		alEqual(nm, "rt_keccak4x_hw") ||
		alEqual(nm, "rt_ntt_avx2") ||
		alEqual(nm, "rt_pqmul_avx2") ||
		alEqual(nm, "rt_ecc_hw_probe") ||
		alEqual(nm, "rt_fe25519_mul_hw") ||
		alEqual(nm, "rt_fe25519_sq_hw") ||
		alEqual(nm, "rt_p256_mont_mul_hw") ||
		alEqual(nm, "rt_p256_mont_sq_hw") ||
		alEqual(nm, "rt_fe25519_add_hw") ||
		alEqual(nm, "rt_fe25519_sub_hw") ||
		alEqual(nm, "rt_p256_add_hw") ||
		alEqual(nm, "rt_p256_sub_hw") ||
		alEqual(nm, "rt_p256_dbl_hw") ||
		alEqual(nm, "rt_p256_madd_hw") ||
		alEqual(nm, "rt_fe25519_ed_dbl_hw") ||
		alEqual(nm, "rt_fe25519_ed_add_hw") ||
		alEqual(nm, "rt_ecc_lookup_hw") ||
		alEqual(nm, "rt_p384_mont_mul_hw") ||
		alEqual(nm, "rt_p384_mont_sq_hw") ||
		alEqual(nm, "rt_p384_add_hw") ||
		alEqual(nm, "rt_p384_sub_hw") ||
		alEqual(nm, "rt_p384_lookup_hw") ||
		alEqual(nm, "rt_modexp_hw_probe") ||
		alEqual(nm, "rt_mont_mul_hw") ||
		alEqual(nm, "rt_mont_sqr_hw") ||
		alEqual(nm, "rt_mont_gather_hw") ||
		alEqual(nm, "rt_mont_rmodn_hw") ||
		alEqual(nm, "rt_ffi_bmi2_probe") ||
		alEqual(nm, "rt_ffi_leb128_dec_bmi2") ||
		alEqual(nm, "rt_ffi_leb128_enc_bmi2") ||
		alEqual(nm, "rt_bytes_notstr") ||
		alEqual(nm, "rt_f64_xmm0_to_int") ||
		((alLen(nm) >= 12) && alEqual(alSub(nm, 0, 12), "rt_err_i64_r")))
}

// Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
// allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
// local
func xavFpHwAvx2StubP(nm string) bool {
	return (alEqual(nm, "rt_aead_aes128_gcm_hw") ||
		alEqual(nm, "rt_aead_aes256_gcm_hw") ||
		alEqual(nm, "rt_aead_aes256_gcm_siv_hw") ||
		alEqual(nm, "rt_aead_chacha20_avx2") ||
		alEqual(nm, "rt_aead_chacha20_avx512") ||
		alEqual(nm, "rt_argon2_fill_block_avx2") ||
		alEqual(nm, "rt_argon2_fill_block_avx512") ||
		alEqual(nm, "rt_sha512_blocks_avx512") ||
		alEqual(nm, "rt_keccak1x_avx512") ||
		alEqual(nm, "rt_keccak1x_absorb_avx512") ||
		alEqual(nm, "rt_keccak4x_hw") ||
		alEqual(nm, "rt_ntt_avx2") ||
		alEqual(nm, "rt_pqmul_avx2") ||
		alEqual(nm, "rt_adler32_hw") ||
		alEqual(nm, "rt_crc32_ieee_hw"))
}

// Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`.
// local
func xavFpRtsvP(nm string) bool {
	return (alEqual(nm, "rt_str_range_to_sym") ||
		alEqual(nm, "rt_b_string_append") ||
		alEqual(nm, "rt_b_string_length") ||
		alEqual(nm, "rt_b_cons") ||
		alEqual(nm, "rt_b_vec") ||
		alEqual(nm, "rt_b_number_to_string"))
}

// Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256.
// local
func xavFpParseItems(xs []any, elf string, vbase int64, textEnd int64, prevEnd int64, seen map[any]any, acc []any) []any {
	if (xs == nil) {
		codeEndVa := alWrap((vbase + textEnd))
		if (acc == nil) {
			return []any{"rt-air-v1 items list is empty", []any{}}
		} else if (alWrap((codeEndVa - prevEnd)) > 15) {
			return []any{"uncovered trailing executable bytes past last item", []any{}}
		} else if (!(alTruthy(xavFpPadBytesP(elf, alWrap((prevEnd - vbase)), textEnd)))) {
			return []any{"non-padding executable bytes after last tiled item", []any{}}
		} else {
			return []any{"", xavFpListToVec(reverse(acc))}
		}
	} else {
		it := alHead(xs)
		kd := func() any { if pairp(it) { return alHead(it) }; return nil }()
		if (!(pairp(it) && (alEq(kd, alSym("stub")) || alEq(kd, alSym("rt")) || alEq(kd, alSym("user"))))) {
			return []any{"malformed rt-air-v1 item record", []any{}}
		} else {
			nm := nth(1, it)
			st := nth(3, it)
			en := nth(4, it)
			ex := func() any {
				if alEq(kd, alSym("stub")) {
					return nth(2, it)
				} else if alEq(kd, alSym("rt")) {
					return nth(5, it)
				} else {
					return nth(2, it)
				}
			}()
			sh := func() any {
				if alEq(kd, alSym("stub")) {
					return nth(5, it)
				} else if alEq(kd, alSym("rt")) {
					return nth(6, it)
				} else {
					return nth(5, it)
				}
			}()
			ed := func() any {
				if (alEq(kd, alSym("rt")) && (xavListLen(it) >= 8)) {
					return nth(7, it)
				} else if (alEq(kd, alSym("user")) && (xavListLen(it) >= 7)) {
					return nth(6, it)
				} else {
					return nil
				}
			}()
			if (!(stringp(nm) && alTruthy(fixnump(st)) && alTruthy(fixnump(en)) && stringp(sh) && (st < en))) {
				return []any{alCat("invalid item bounds or hash for ", alStr(nm)), []any{}}
			} else if alHas(seen, nm) {
				return []any{alCat("duplicate rt-air-v1 item name: ", nm), []any{}}
			} else if ((st < alWrap((vbase + 192))) || (en > alWrap((vbase + textEnd)))) {
				return []any{alCat("item outside executable code interval [192, text_end): ", nm), []any{}}
			} else if (st < prevEnd) {
				return []any{alCat("overlapping tiled items at ", nm), []any{}}
			} else if (alWrap((st - prevEnd)) > 15) {
				return []any{alCat("gap > 15 bytes before tiled item ", nm), []any{}}
			} else if (!(alTruthy(xavFpPadBytesP(elf, alWrap((prevEnd - vbase)), alWrap((st - vbase)))))) {
				return []any{alCat("non-padding executable bytes in gap before ", nm), []any{}}
			} else if (alEq(kd, alSym("stub")) && ((!(alEq(ex, alSym("tramp")))) || (!alTruthy(xavFpKnownStubP(nm))))) {
				return []any{alCat("unknown or unsupported stub: ", nm), []any{}}
			} else if (!(alEqual(xavFpSha256Hex(alSub(elf, alWrap((st - vbase)), alWrap((en - vbase)))), sh))) {
				return []any{alCat("image bytes do not match recorded MACH-SHA for ", nm), []any{}}
			} else {
				return xavFpParseItems(
					alTail(xs),
					elf,
					vbase,
					textEnd,
					en,
					alPut(seen, nm, true),
					alCons([]any{nm, kd, st, en, ex, sh, ed}, acc),
				)
			}
		}
	}
}

// Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
// and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
// local
func xavFpCheckImms(imms []any, nm string, pc int64, iv []any, niv int64, detSt int64, detEn int64, vbase int64, textEnd int64, gFma int64, gF16 int64, gS41 int64, g512 int64, cedges []any) struct{ Head string; Tail []any } {
	if (imms == nil) {
		return struct{ Head string; Tail []any }{Head: "", Tail: cedges}
	} else {
		v := alHead(imms)
		if (alTruthy(xavFpInFlagP(v, gFma)) ||
			alTruthy(xavFpInFlagP(v, gF16)) ||
			((gS41 > 0) && alTruthy(xavFpInFlagP(v, gS41))) ||
			((g512 > 0) && alTruthy(xavFpInFlagP(v, g512)))) {
			return struct{ Head string; Tail []any }{Head: alCat(nm, "@", alStr(pc), ": immediate operand lies in guard flag word [G, G+8)"), Tail: nil}
		} else if ((v >= alWrap((vbase + 192))) && (v < alWrap((vbase + textEnd)))) {
			tit := xavFpFindItem(iv, 0, niv, v)
			if (tit == nil) {
				return struct{ Head string; Tail []any }{Head: alCat(nm, "@", alStr(pc), ": immediate code address points into alignment gap"), Tail: nil}
			} else if ((v > detSt) && (v < detEn)) {
				return struct{ Head string; Tail []any }{Head: alCat(nm, "@", alStr(pc), ": immediate code address targets interior of detector"), Tail: nil}
			} else {
				return xavFpCheckImms(
					alTail(imms),
					nm,
					pc,
					iv,
					niv,
					detSt,
					detEn,
					vbase,
					textEnd,
					gFma,
					gF16,
					gS41,
					g512,
					alCons([]any{alSym("imm-addr"), alAt(tit, 0), pc}, cedges),
				)
			}
		} else {
			return xavFpCheckImms(
				alTail(imms),
				nm,
				pc,
				iv,
				niv,
				detSt,
				detEn,
				vbase,
				textEnd,
				gFma,
				gF16,
				gS41,
				g512,
				cedges,
			)
		}
	}
}

// Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
// detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
// Returns `#(err m-edges closure-edges interior-entries)`.
// local
func xavFpCheckItemInsts(insts []any, o2i map[any]any, i int64, n int64, it []any, iv []any, niv int64, detSt int64, detEn int64, sseSt int64, vbase int64, textEnd int64, dv int64, rwEnd int64, gFma int64, gF16 int64, gS41 int64, g512 int64, dranges []any, edges []any, cedges []any, entries []any) []any {
	if (i >= n) {
		return []any{"", reverse(edges), reverse(cedges), entries}
	} else {
		ins := alAt(insts, i)
		pc := alAt(ins, 0)
		kd := alAt(ins, 2)
		tgt := alAt(ins, 3)
		rk := alAt(ins, 5)
		ra := alAt(ins, 6)
		imms := alAt(ins, 7)
		fpx := alAt(ins, 8)
		nm := alAt(it, 0)
		ist := alAt(it, 2)
		ien := alAt(it, 3)
		detP := (ist == detSt)
		s41DetP := (alEq(alAt(it, 1), alSym("stub")) && alEqual(nm, "m4b_detect_sse41"))
		a512DetP := (alEq(alAt(it, 1), alSym("stub")) && alEqual(nm, "m4b_detect_avx512vl_dq"))
		ir := xavFpCheckImms(
			imms,
			nm,
			pc,
			iv,
			niv,
			detSt,
			detEn,
			vbase,
			textEnd,
			gFma,
			gF16,
			gS41,
			g512,
			cedges,
		)
		if (!(alEqual(alHead(ir), ""))) {
			return []any{alHead(ir), nil, nil, nil}
		} else if (alEq(alAt(it, 1), alSym("stub")) &&
			(!(fpx == nil)) &&
			(!((alEq(fpx, alSym("avx2")) || alEq(fpx, alSym("avx512"))) && alTruthy(xavFpHwAvx2StubP(nm))))) {
			return []any{alCat("stub ", nm, " contains forbidden FMA/F16C instruction"), nil, nil, nil}
		} else if ((!(rk == nil)) &&
			(alTruthy(xavFpOverlapFlagP(ra, 8, gFma)) || alTruthy(xavFpOverlapFlagP(ra, 8, gF16))) &&
			(alEq(rk, alSym("lea")) ||
				((!alTruthy(detP)) && alEq(rk, alSym("write"))) ||
				((!alTruthy(detP)) &&
					(!(alEq(rk, alSym("load")) || alEq(rk, alSym("cmp0")) || alEq(rk, alSym("test"))))))) {
			return []any{
				alCat(nm, "@", alStr(pc), ": forbidden RIP-relative access to guard flag (", alStr(rk), ")"),
				nil,
				nil,
				nil,
			}
		} else if ((!(rk == nil)) &&
			(gS41 > 0) &&
			alTruthy(xavFpOverlapFlagP(ra, 8, gS41)) &&
			(alEq(rk, alSym("lea")) ||
				((!alTruthy(s41DetP)) && alEq(rk, alSym("write"))) ||
				((!alTruthy(s41DetP)) &&
					(!(alEq(rk, alSym("load")) || alEq(rk, alSym("cmp0")) || alEq(rk, alSym("test"))))))) {
			return []any{
				alCat(nm, "@", alStr(pc), ": forbidden RIP-relative access to guard flag (", alStr(rk), ")"),
				nil,
				nil,
				nil,
			}
		} else if ((!(rk == nil)) &&
			(g512 > 0) &&
			alTruthy(xavFpOverlapFlagP(ra, 8, g512)) &&
			(alEq(rk, alSym("lea")) ||
				((!alTruthy(a512DetP)) && alEq(rk, alSym("write"))) ||
				((!alTruthy(a512DetP)) &&
					(!(alEq(rk, alSym("load")) || alEq(rk, alSym("cmp0")) || alEq(rk, alSym("test"))))))) {
			return []any{
				alCat(nm, "@", alStr(pc), ": forbidden RIP-relative access to guard flag (", alStr(rk), ")"),
				nil,
				nil,
				nil,
			}
		} else if ((!(rk == nil)) && (ra >= dv) && (ra < rwEnd) && (!(alTruthy(xavFpInDataObjsP(dranges, ra))))) {
			return []any{
				alCat(nm, "@", alStr(pc), ": RIP-relative RW reference outside data-objs: ", alStr(ra)),
				nil,
				nil,
				nil,
			}
		} else if ((!(rk == nil)) && (ra >= vbase) && (ra < alWrap((vbase + 192)))) {
			return []any{
				alCat(nm, "@", alStr(pc), ": RIP-relative reference into ELF header prefix"),
				nil,
				nil,
				nil,
			}
		} else if ((!(rk == nil)) && (ra > detSt) && (ra < detEn)) {
			return []any{
				alCat(nm, "@", alStr(pc), ": RIP-relative reference targets interior of detector"),
				nil,
				nil,
				nil,
			}
		} else if (alEq(kd, alSym("call")) || alEq(kd, alSym("jmp")) || alEq(kd, alSym("jcc"))) {
			if ((tgt >= vbase) && (tgt < alWrap((vbase + 192)))) {
				return []any{alCat(nm, "@", alStr(pc), ": branch/call targets ELF header prefix"), nil, nil, nil}
			} else if ((tgt >= ist) && (tgt < ien)) {
				if (!(alHas(o2i, tgt))) {
					return []any{
						alCat(nm, "@", alStr(pc), ": intra-item branch/call targets mid-instruction offset ", alStr(tgt)),
						nil,
						nil,
						nil,
					}
				} else if (alEq(kd, alSym("call")) && (!(tgt == ist)) && (!(alEq(alAt(it, 1), alSym("stub"))))) {
					return []any{
						alCat(nm, "@", alStr(pc), ": call targets nonzero interior offset of self"),
						nil,
						nil,
						nil,
					}
				} else if alEq(kd, alSym("call")) {
					return xavFpCheckItemInsts(
						insts,
						o2i,
						alWrap((i + 1)),
						n,
						it,
						iv,
						niv,
						detSt,
						detEn,
						sseSt,
						vbase,
						textEnd,
						dv,
						rwEnd,
						gFma,
						gF16,
						gS41,
						g512,
						dranges,
						alCons([]any{alSym("call"), nm, pc}, edges),
						alTail(ir),
						entries,
					)
				} else {
					return xavFpCheckItemInsts(
						insts,
						o2i,
						alWrap((i + 1)),
						n,
						it,
						iv,
						niv,
						detSt,
						detEn,
						sseSt,
						vbase,
						textEnd,
						dv,
						rwEnd,
						gFma,
						gF16,
						gS41,
						g512,
						dranges,
						edges,
						alTail(ir),
						entries,
					)
				}
			} else {
				tit := xavFpFindItem(iv, 0, niv, tgt)
				if (tit == nil) {
					return []any{
						alCat(nm, "@", alStr(pc), ": inter-item branch/call targets gap or outside text"),
						nil,
						nil,
						nil,
					}
				} else if ((!(tgt == alAt(tit, 2))) &&
					((alAt(tit, 2) == detSt) ||
						(!(alEq(alAt(it, 1), alSym("stub")) && alEq(alAt(tit, 1), alSym("stub")))))) {
					return []any{
						alCat(nm, "@", alStr(pc), ": inter-item transfer targets interior offset of ", alAt(tit, 0)),
						nil,
						nil,
						nil,
					}
				} else {
					ek := func() any {
						if alEq(kd, alSym("call")) {
							return alSym("call")
						} else if alEq(kd, alSym("jmp")) {
							return alSym("tail")
						} else {
							return alSym("cjmp")
						}
					}()
					en1 := func() any { if (tgt == alAt(tit, 2)) { return entries }; return alCons(alCons(alAt(tit, 0), tgt), entries) }()
					return xavFpCheckItemInsts(
						insts,
						o2i,
						alWrap((i + 1)),
						n,
						it,
						iv,
						niv,
						detSt,
						detEn,
						sseSt,
						vbase,
						textEnd,
						dv,
						rwEnd,
						gFma,
						gF16,
						gS41,
						g512,
						dranges,
						alCons([]any{ek, alAt(tit, 0), pc}, edges),
						alTail(ir),
						en1,
					)
				}
			}
		} else if ((!(rk == nil)) && (ra >= alWrap((vbase + 192))) && (ra < alWrap((vbase + textEnd)))) {
			tit := xavFpFindItem(iv, 0, niv, ra)
			if (tit == nil) {
				return []any{
					alCat(nm, "@", alStr(pc), ": RIP-relative code address targets alignment gap"),
					nil,
					nil,
					nil,
				}
			} else {
				e1 := alCons([]any{alSym("addr"), alAt(tit, 0), pc}, edges)
				en1 := func() any {
					if ((ra == alAt(tit, 2)) ||
						((ist == sseSt) && ((ra == alWrap((sseSt + 379))) || (ra == alWrap((sseSt + 394)))))) {
						return entries
					} else {
						return alCons(alCons(alAt(tit, 0), ra), entries)
					}
				}()
				return xavFpCheckItemInsts(
					insts,
					o2i,
					alWrap((i + 1)),
					n,
					it,
					iv,
					niv,
					detSt,
					detEn,
					sseSt,
					vbase,
					textEnd,
					dv,
					rwEnd,
					gFma,
					gF16,
					gS41,
					g512,
					dranges,
					e1,
					alTail(ir),
					en1,
				)
			}
		} else {
			return xavFpCheckItemInsts(
				insts,
				o2i,
				alWrap((i + 1)),
				n,
				it,
				iv,
				niv,
				detSt,
				detEn,
				sseSt,
				vbase,
				textEnd,
				dv,
				rwEnd,
				gFma,
				gF16,
				gS41,
				g512,
				dranges,
				edges,
				alTail(ir),
				entries,
			)
		}
	}
}

// Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id).
// local
func xavFpMeetMap(a map[any]any, b map[any]any, ks []any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		va := alGet(a, k)
		vb := alGet(b, k)
		return xavFpMeetMap(
			a,
			b,
			alTail(ks),
			func() any { if ((!(va == nil)) && alEqual(va, vb)) { return alPut(acc, k, va) }; return acc }(),
		)
	}
}

// Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point.
// local
func xavFpMeetState(a []any, b []any) []any {
	gm := (alAt(a, 0) & alAt(b, 0))
	rm := xavFpMeetMap(alAt(a, 1), alAt(b, 1), mapKeys(alAt(a, 1)), map[any]any{})
	sm := xavFpMeetMap(alAt(a, 2), alAt(b, 2), mapKeys(alAt(a, 2)), map[any]any{})
	cc := func() any { if alEqual(alAt(a, 3), alAt(b, 3)) { return alAt(a, 3) }; return 0 }()
	return []any{gm, rm, sm, cc}
}

// Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`.
// local
func xavFpKillOverlapSlots(sm map[any]any, ks []any, wdisp int64, wsz int64, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		d := alHead(ks)
		return xavFpKillOverlapSlots(
			sm,
			alTail(ks),
			wdisp,
			wsz,
			func() any { if ((d < alWrap((wdisp + wsz))) && (alWrap((d + 8)) > wdisp)) { return acc }; return alPut(acc, d, alGet(sm, d)) }(),
		)
	}
}

// Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`.
// local
func xavFpKeepNegSlots(sm map[any]any, ks []any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		d := alHead(ks)
		return xavFpKeepNegSlots(
			sm,
			alTail(ks),
			func() any { if (d <= -8) { return alPut(acc, d, alGet(sm, d)) }; return acc }(),
		)
	}
}

// Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`.
// local
func xavFpCallOkMap(iv []any, i int64, n int64, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		return xavFpCallOkMap(iv, alWrap((i + 1)), n, alPut(m, alAt(alAt(iv, i), 2), true))
	}
}

// Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
// Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
// direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
// local
func xavFpStepState(st []any, ins []any, gFma int64, gF16 int64, gS41 int64, g512 int64, callOkM map[any]any) []any {
	gm := alAt(st, 0)
	rm := alAt(st, 1)
	sm := alAt(st, 2)
	cc := alAt(st, 3)
	rop := alAt(ins, 9)
	if (!pairp(rop)) {
		return []any{gm, map[any]any{}, map[any]any{}, 0}
	} else {
		tag := alHead(rop)
		if alEq(tag, alSym("nop")) {
			return st
		} else if alEq(tag, alSym("load-flag")) {
			r := nth(1, rop)
			addr := nth(2, rop)
			fid := func() any {
				if (addr == gFma) {
					return 1
				} else if (addr == gF16) {
					return 2
				} else if ((gS41 > 0) && (addr == gS41)) {
					return 3
				} else if ((g512 > 0) && (addr == g512)) {
					return 4
				} else {
					return 0
				}
			}()
			sm1 := func() any { if ((r == 5) || (r == 4)) { return map[any]any{} }; return sm }()
			return []any{
				gm,
				func() any { if (fid > 0) { return alPut(rm, r, fid) }; return alDel(rm, r) }(),
				sm1,
				cc,
			}
		} else if alEq(tag, alSym("mov-rr")) {
			dst := nth(1, rop)
			src := nth(2, rop)
			v := alGet(rm, src)
			sm1 := func() any { if ((dst == 5) || (dst == 4)) { return map[any]any{} }; return sm }()
			return []any{
				gm,
				func() any { if (v == nil) { return alDel(rm, dst) }; return alPut(rm, dst, v) }(),
				sm1,
				cc,
			}
		} else if alEq(tag, alSym("spill")) {
			disp := nth(1, rop)
			src := nth(2, rop)
			v := alGet(rm, src)
			sm1 := xavFpKillOverlapSlots(sm, mapKeys(sm), disp, 8, map[any]any{})
			return []any{gm, rm, func() any { if (v == nil) { return sm1 }; return alPut(sm1, disp, v) }(), cc}
		} else if alEq(tag, alSym("reload")) {
			dst := nth(1, rop)
			disp := nth(2, rop)
			v := alGet(sm, disp)
			sm1 := func() any { if ((dst == 5) || (dst == 4)) { return map[any]any{} }; return sm }()
			return []any{
				gm,
				func() any { if (v == nil) { return alDel(rm, dst) }; return alPut(rm, dst, v) }(),
				sm1,
				cc,
			}
		} else if (alEq(tag, alSym("test-r")) || alEq(tag, alSym("cmp-r0"))) {
			return []any{gm, rm, sm, alMapGetOr(rm, nth(1, rop), 0)}
		} else if alEq(tag, alSym("cmp-m0")) {
			return []any{
				gm,
				rm,
				sm,
				func() any {
					if (nth(1, rop) == gFma) {
						return 1
					} else if (nth(1, rop) == gF16) {
						return 2
					} else if ((gS41 > 0) && (nth(1, rop) == gS41)) {
						return 3
					} else if ((g512 > 0) && (nth(1, rop) == g512)) {
						return 4
					} else {
						return 0
					}
				}(),
			}
		} else if alEq(tag, alSym("kill-r")) {
			r := nth(1, rop)
			keepF := nth(2, rop)
			sm1 := func() any { if ((r == 5) || (r == 4)) { return map[any]any{} }; return sm }()
			return []any{gm, alDel(rm, r), sm1, func() any { if alTruthy(keepF) { return cc }; return 0 }()}
		} else if (alEq(tag, alSym("lea-rip")) || alEq(tag, alSym("lea-reg"))) {
			r := nth(1, rop)
			sm1 := func() any { if ((r == 5) || (r == 4)) { return map[any]any{} }; return sm }()
			return []any{gm, alDel(rm, r), sm1, cc}
		} else if alEq(tag, alSym("kill-slot")) {
			sm1 := xavFpKillOverlapSlots(sm, mapKeys(sm), nth(1, rop), nth(2, rop), map[any]any{})
			return []any{gm, rm, sm1, func() any { if alTruthy(nth(3, rop)) { return cc }; return 0 }()}
		} else if alEq(tag, alSym("pop-r")) {
			return []any{gm, alDel(rm, nth(1, rop)), map[any]any{}, cc}
		} else if (alEq(tag, alSym("push-r")) || alEq(tag, alSym("push-imm")) || alEq(tag, alSym("stk-store"))) {
			return []any{gm, rm, map[any]any{}, cc}
		} else if alEq(tag, alSym("kill-mem")) {
			return []any{gm, rm, map[any]any{}, func() any { if alTruthy(nth(1, rop)) { return cc }; return 0 }()}
		} else if alEq(tag, alSym("kill-flags")) {
			return []any{gm, rm, sm, 0}
		} else if alEq(tag, alSym("direct-call")) {
			if alHas(callOkM, nth(1, rop)) {
				return []any{gm, map[any]any{}, xavFpKeepNegSlots(sm, mapKeys(sm), map[any]any{}), 0}
			} else {
				return []any{gm, map[any]any{}, map[any]any{}, 0}
			}
		} else {
			return []any{gm, map[any]any{}, map[any]any{}, 0}
		}
	}
}

// Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`.
// local
func xavFpPropEdge(dst int64, st []any, states []any, wl []any) struct{ Head []any; Tail []any } {
	if ((dst < 0) || (dst >= alLen(states))) {
		return struct{ Head []any; Tail []any }{Head: states, Tail: wl}
	} else {
		cur := alAt(states, dst)
		if (cur == nil) {
			return struct{ Head []any; Tail []any }{Head: vecSet(states, dst, st), Tail: alCons(dst, wl)}
		} else {
			joined := xavFpMeetState(cur, st)
			if alEqual(joined, cur) {
				return struct{ Head []any; Tail []any }{Head: states, Tail: wl}
			} else {
				return struct{ Head []any; Tail []any }{Head: vecSet(states, dst, joined), Tail: alCons(dst, wl)}
			}
		}
	}
}

// Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC.
// local
func xavFpGuardWl(wl []any, insts []any, n int64, o2i map[any]any, states []any, gFma int64, gF16 int64, gS41 int64, g512 int64, callOkM map[any]any) []any {
	if (wl == nil) {
		return states
	} else {
		i := alHead(wl)
		rem := alTail(wl)
		st := alAt(states, i)
		ins := alAt(insts, i)
		kd := alAt(ins, 2)
		tgt := alAt(ins, 3)
		cc := alAt(ins, 4)
		st1 := xavFpStepState(st, ins, gFma, gF16, gS41, g512, callOkM)
		fall := func() any {
			if (alEq(kd, alSym("jmp")) ||
				alEq(kd, alSym("ret")) ||
				alEq(kd, alSym("trap")) ||
				alEq(kd, alSym("ijmp"))) {
				return -1
			} else {
				return alWrap((i + 1))
			}
		}()
		ti := func() any { if (alEq(kd, alSym("jmp")) || alEq(kd, alSym("jcc"))) { return alMapGetOr(o2i, tgt, -1) }; return -1 }()
		ccF := alAt(st, 3)
		gbit := func() any {
			if (ccF == 4) {
				return 9
			} else if (ccF > 0) {
				return alWrap(alShl(1, alWrap((ccF - 1))))
			} else {
				return 0
			}
		}()
		stT := func() any { if (alEq(kd, alSym("jcc")) && (cc == 5) && (gbit > 0)) { return []any{(alAt(st1, 0) | gbit), alAt(st1, 1), alAt(st1, 2), 0} }; return st1 }()
		stF := func() any { if (alEq(kd, alSym("jcc")) && (cc == 4) && (gbit > 0)) { return []any{(alAt(st1, 0) | gbit), alAt(st1, 1), alAt(st1, 2), 0} }; return st1 }()
		r1 := func() any { if (fall >= 0) { return xavFpPropEdge(fall, stF, states, rem) }; return alCons(states, rem) }()
		r2 := func() any { if (ti >= 0) { return xavFpPropEdge(ti, stT, alHead(r1), alTail(r1)) }; return r1 }()
		return xavFpGuardWl(alTail(r2), insts, n, o2i, alHead(r2), gFma, gF16, gS41, g512, callOkM)
	}
}

// Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC.
// local
func xavFpSeedEntries(nm string, pcs []any, o2i map[any]any, states []any, wl []any) []any {
	if (pcs == nil) {
		return []any{"", states, wl}
	} else {
		idx := alMapGetOr(o2i, alHead(pcs), -1)
		if (idx < 0) {
			return []any{
				alCat(nm, ": entry/reference PC ", alStr(alHead(pcs)), " is not a decoded instruction boundary"),
				states,
				wl,
			}
		} else {
			r := xavFpPropEdge(idx, []any{0, map[any]any{}, map[any]any{}, 0}, states, wl)
			return xavFpSeedEntries(nm, alTail(pcs), o2i, alHead(r), alTail(r))
		}
	}
}

// Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`).
// local
func xavFpCheckItemFpx(insts []any, states []any, i int64, n int64, nm string, uFma bool, hwStub bool) []any {
	if (i >= n) {
		return []any{"", uFma}
	} else {
		ins := alAt(insts, i)
		fpx := alAt(ins, 8)
		st := alAt(states, i)
		gm := func() any { if (st == nil) { return 0 }; return alAt(st, 0) }()
		if (alEq(fpx, alSym("f16c")) && ((gm & 2) == 0)) {
			return []any{
				alCat(nm, "@", alStr(alAt(ins, 0)), ": unguarded F16C instruction (never excused by fpre)"),
				nil,
			}
		} else if (alEq(fpx, alSym("sse41")) && ((gm & 4) == 0)) {
			return []any{
				alCat(nm, "@", alStr(alAt(ins, 0)), ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
				nil,
			}
		} else if (alEq(fpx, alSym("avx512")) && (!alTruthy(hwStub)) && ((gm & 8) == 0)) {
			return []any{
				alCat(nm, "@", alStr(alAt(ins, 0)), ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
				nil,
			}
		} else if ((alEq(fpx, alSym("fma")) || alEq(fpx, alSym("avx2"))) && ((gm & 1) == 0)) {
			return xavFpCheckItemFpx(insts, states, alWrap((i + 1)), n, nm, true, hwStub)
		} else {
			return xavFpCheckItemFpx(insts, states, alWrap((i + 1)), n, nm, uFma, hwStub)
		}
	}
}

// Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`).
// local
func xavFpHasUnguardedToPp(edges []any, o2i map[any]any, states []any, pp map[any]any) bool {
	if (edges == nil) {
		return nil
	} else {
		e := alHead(edges)
		callee := nth(1, e)
		pc := nth(2, e)
		idx := alMapGetOr(o2i, pc, -1)
		st := func() any { if (idx >= 0) { return alAt(states, idx) }; return nil }()
		gm := func() any { if (st == nil) { return 0 }; return alAt(st, 0) }()
		if (alHas(pp, callee) && ((gm & 1) == 0)) {
			return true
		} else {
			return xavFpHasUnguardedToPp(alTail(edges), o2i, states, pp)
		}
	}
}

// True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`.
// local
func xavFpUnguardedFallToPp(i int64, n int64, iv []any, instsV []any, statesV []any, elf string, vbase int64, pp map[any]any) bool {
	if (alWrap((i + 1)) >= n) {
		return nil
	} else {
		it := alAt(iv, i)
		nxt := alAt(iv, alWrap((i + 1)))
		if ((!(alHas(pp, alAt(nxt, 0)))) ||
			(!(alTruthy(xavFpPadFallsThroughP(elf, alWrap((alAt(it, 3) - vbase)), alWrap((alAt(nxt, 2) - vbase))))))) {
			return nil
		} else {
			insV := alAt(instsV, i)
			ni := alLen(insV)
			if (ni == 0) {
				return true
			} else {
				lastI := alWrap((ni - 1))
				lkd := alAt(alAt(insV, lastI), 2)
				lst := alAt(alAt(statesV, i), lastI)
				return ((!(lst == nil)) &&
					(!(alEq(lkd, alSym("jmp")) ||
						alEq(lkd, alSym("ret")) ||
						alEq(lkd, alSym("trap")) ||
						alEq(lkd, alSym("ijmp")))) &&
					((alAt(lst, 0) & 1) == 0))
			}
		}
	}
}

// Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges).
// local
func xavFpClosePprime(iv []any, instsV []any, edgesV []any, cedgesV []any, o2iV []any, statesV []any, elf string, vbase int64, pp map[any]any, i int64, n int64, changed bool) map[any]any {
	if (i >= n) {
		if alTruthy(changed) {
			return xavFpClosePprime(iv, instsV, edgesV, cedgesV, o2iV, statesV, elf, vbase, pp, 0, n, nil)
		} else {
			return pp
		}
	} else {
		nm := alAt(alAt(iv, i), 0)
		if ((!(alHas(pp, nm))) &&
			(alTruthy(xavFpHasUnguardedToPp(alAt(edgesV, i), alAt(o2iV, i), alAt(statesV, i), pp)) ||
				alTruthy(xavFpHasUnguardedToPp(alAt(cedgesV, i), alAt(o2iV, i), alAt(statesV, i), pp)) ||
				alTruthy(xavFpUnguardedFallToPp(i, n, iv, instsV, statesV, elf, vbase, pp)))) {
			return xavFpClosePprime(
				iv,
				instsV,
				edgesV,
				cedgesV,
				o2iV,
				statesV,
				elf,
				vbase,
				alPut(pp, nm, true),
				alWrap((i + 1)),
				n,
				true,
			)
		} else {
			return xavFpClosePprime(
				iv,
				instsV,
				edgesV,
				cedgesV,
				o2iV,
				statesV,
				elf,
				vbase,
				pp,
				alWrap((i + 1)),
				n,
				changed,
			)
		}
	}
}

// Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list.
// local
func xavFpEdgeSetFromRec(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xavFpEdgeSetFromRec(
			alTail(xs),
			func() any { if (pairp(e) && (xavListLen(e) >= 2)) { return alPut(m, alCat(alStr(nth(0, e)), ":", alStr(nth(1, e))), true) }; return m }(),
		)
	}
}

// Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list.
// local
func xavFpEdgeSetFromM(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		return xavFpEdgeSetFromM(alTail(xs), alPut(m, alCat(alStr(nth(0, e)), ":", alStr(nth(1, e))), true))
	}
}

// Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped).
// local
func xavFpCheckT3(nm string, kd any, recEdges any, mEdges []any) string {
	if alEq(kd, alSym("stub")) {
		return ""
	} else if (!(pairp(recEdges) && alEq(alHead(recEdges), alSym("edges")))) {
		return alCat(nm, ": T3 failure: missing required (edges ...) clause")
	} else {
		recM := xavFpEdgeSetFromRec(alTail(recEdges), map[any]any{})
		mM := xavFpEdgeSetFromM(mEdges, map[any]any{})
		if alEqual(recM, mM) {
			return ""
		} else {
			return alCat(nm, ": T3 failure: recorded edges differ from decoded machine edges M(f)")
		}
	}
}

// Insert all string keys in `xs` into `m`.
// local
func xavFpPutList(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		return xavFpPutList(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`.
// local
func xavFpOpSynTargets(op string, m map[any]any) map[any]any {
	if (alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem")) {
		return alNarrow[map[any]any](alPut(m, "rt_div_zero", true))
	} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
		return alNarrow[map[any]any](alPut(m, "rt_alloc", true))
	} else if alEqual(op, "h.clo.new") {
		return alNarrow[map[any]any](alPut(m, "rt_alloc_clo", true))
	} else if (alEqual(op, "call.clo") || alEqual(op, "tailcall.clo") || alEqual(op, "h.mv.call")) {
		return alNarrow[map[any]any](alPut(m, "rt_call_clo", true))
	} else if alEqual(op, "h.arena.enter") {
		return alNarrow[map[any]any](alPut(m, "rt_arena_enter", true))
	} else if alEqual(op, "h.arena.exit") {
		return alNarrow[map[any]any](alPut(alPut(m, "rt_arena_exit", true), "rt_arena_exit_mv", true))
	} else if alEqual(op, "h.catch.enter") {
		return alNarrow[map[any]any](alPut(m, "rt_err_catch_depth", true))
	} else if alEqual(op, "h.catch-ret") {
		return alNarrow[map[any]any](alPut(alPut(m, "rt_unwind_return", true), "rt_arena_unwind_to", true))
	} else if alEqual(op, "l.fma") {
		return alNarrow[map[any]any](alPut(alPut(m, "rt_fma_soft_f64", true), "rt_fma_soft_f32", true))
	} else if alEqual(op, "l.fmsub") {
		return alNarrow[map[any]any](alPut(alPut(m, "rt_fmsub_soft_f64", true), "rt_fmsub_soft_f32", true))
	} else if alEqual(op, "v.fma") {
		return alNarrow[map[any]any](alPut(alPut(alPut(alPut(m, "rt_fma_soft_v2f64", true), "rt_fma_soft_v4f32", true), "rt_fma_soft_f64", true), "rt_fma_soft_f32", true))
	} else if alEqual(op, "l.f16.widen") {
		return alNarrow[map[any]any](alPut(m, "rt_f16_to_f32", true))
	} else if alEqual(op, "l.f16.narrow") {
		return alNarrow[map[any]any](alPut(m, "rt_f32_to_f16", true))
	} else if alEqual(op, "v.f16.widen") {
		return alNarrow[map[any]any](alPut(m, "rt_f16_widen_v", true))
	} else if alEqual(op, "v.f16.narrow") {
		return alNarrow[map[any]any](alPut(m, "rt_f16_narrow_v", true))
	} else if alEqual(op, "l.ffloor") {
		return alNarrow[map[any]any](alPut(m, "rt_soft_f64_floor", true))
	} else if alEqual(op, "l.fceil") {
		return alNarrow[map[any]any](alPut(m, "rt_soft_f64_ceil", true))
	} else if alEqual(op, "l.ftrunc") {
		return alNarrow[map[any]any](alPut(m, "rt_soft_f64_trunc", true))
	} else {
		return m
	}
}

// Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`.
// local
func xavFpScanSexpSyms(x any, ulbl map[any]any, m map[any]any) map[any]any {
	if pairp(x) {
		hd := alHead(x)
		if ((alEq(hd, alSym("sym")) || alEq(hd, alSym("fn")) || alEq(hd, alSym("label"))) &&
			pairp(alTail(x))) {
			s := alStr(alHead(alTail(x)))
			ul := alGet(ulbl, s)
			m1 := alPut(func() any { if stringp(ul) { return alPut(m, ul, true) }; return m }(), s, true)
			if alEqual(s, "rt_w1d_vec_writable") {
				return alNarrow[map[any]any](alPut(m1, "rt_x64_wr_slow", true))
			} else {
				return m1
			}
		} else if symbolp(hd) {
			return xavFpScanSexpSyms(alTail(x), ulbl, xavFpOpSynTargets(alStr(hd), m))
		} else {
			return xavFpScanSexpSyms(alTail(x), ulbl, xavFpScanSexpSyms(hd, ulbl, m))
		}
	} else if symbolp(x) {
		s := alStr(x)
		ul := alGet(ulbl, s)
		if stringp(ul) {
			return alNarrow[map[any]any](alPut(m, ul, true))
		} else {
			return m
		}
	} else {
		return m
	}
}

// Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function.
// local
func xavFpAirFnTargets(airFn any, userLblM map[any]any) map[any]any {
	base := []any{
		"rt_sb_stack_err",
		"rt_sandbox_fuel_err",
		"rt_err_type",
		"rt_err_pair",
		"rt_err_not_num",
		"rt_err_not_f64",
		"rt_err_arity",
		"rt_err_i64raw_ovf",
		"rt_gc_oom",
		"rt_err_i64_val",
		"rt_b_error",
		"rt_prim_oob",
		"rt_prim_oob_val",
		"rt_err_user",
		"rt_sb_cap_err",
		"rt_err_expects",
		"rt_tail_guard",
		"rt_tail_guard_chk",
		"rt_rem_slot",
	}
	m0 := xavFpPutList(base, map[any]any{})
	return xavFpScanSexpSyms(airFn, userLblM, m0)
}

// Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2.
// local
func xavFpAirExplicitTargets(x any, selfLbl string, ulbl map[any]any, iset map[any]any, m map[any]any) map[any]any {
	if (!pairp(x)) {
		return m
	} else {
		hd := alHead(x)
		if ((alEq(hd, alSym("call")) ||
				alEq(hd, alSym("call.u")) ||
				alEq(hd, alSym("call.rt")) ||
				alEq(hd, alSym("tailcall")) ||
				alEq(hd, alSym("tailcall.rt"))) &&
			pairp(alTail(x)) &&
			pairp(alHead(alTail(x)))) {
			ref := alHead(alTail(x))
			raw := func() any { if (pairp(ref) && pairp(alTail(ref))) { return alStr(alHead(alTail(ref))) }; return "" }()
			lbl := alMapGetOr(ulbl, raw, raw)
			inlP := (alEqual(lbl, "rt_w1d_in_nursery") ||
				alEqual(lbl, "rt_w1d_vec_writable") ||
				alEqual(lbl, "rt_w1d_hash_seed"))
			selfTailP := ((alEq(hd, alSym("tailcall")) || alEq(hd, alSym("tailcall.rt"))) && alEqual(lbl, selfLbl))
			return xavFpAirExplicitTargets(
				alTail(x),
				selfLbl,
				ulbl,
				iset,
				func() any { if ((!alTruthy(inlP)) && (!alTruthy(selfTailP)) && alHas(iset, lbl)) { return alPut(m, lbl, true) }; return m }(),
			)
		} else {
			return xavFpAirExplicitTargets(
				alTail(x),
				selfLbl,
				ulbl,
				iset,
				xavFpAirExplicitTargets(hd, selfLbl, ulbl, iset, m),
			)
		}
	}
}

// Build set map `callee -> t` from decoded `(kind callee pc)` edge list.
// local
func xavFpCalleeSet(edges []any, m map[any]any) map[any]any {
	if (edges == nil) {
		return m
	} else {
		return xavFpCalleeSet(alTail(edges), alPut(m, nth(1, alHead(edges)), true))
	}
}

// Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item.
// local
func xavFpCheckT1Edges(nm string, edges []any, allowed map[any]any) string {
	if (edges == nil) {
		return ""
	} else {
		callee := nth(1, alHead(edges))
		if alHas(allowed, callee) {
			return xavFpCheckT1Edges(nm, alTail(edges), allowed)
		} else {
			return alCat(nm, ": T1 failure: undocumented machine callee ", callee, " not in Targets(A(f))")
		}
	}
}

// Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item.
// local
func xavFpCheckT2Targets(nm string, ks []any, mSet map[any]any) string {
	if (ks == nil) {
		return ""
	} else if alHas(mSet, alHead(ks)) {
		return xavFpCheckT2Targets(nm, alTail(ks), mSet)
	} else {
		return alCat(nm, ": T2 failure: AIR-L callee ", alHead(ks), " vanished from machine edges M(f)")
	}
}

// True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`.
// local
func xavFpHasAddrToPp(edges []any, pp map[any]any) bool {
	if (edges == nil) {
		return nil
	} else if ((alEq(nth(0, alHead(edges)), alSym("addr")) || alEq(nth(0, alHead(edges)), alSym("imm-addr"))) &&
		alHas(pp, nth(1, alHead(edges)))) {
		return true
	} else {
		return xavFpHasAddrToPp(alTail(edges), pp)
	}
}

// Rule (b): reject any data word in `S` whose target item lies in `P'`.
// local
func xavFpCheckSNotPp(scanS []any, pp map[any]any) string {
	if (scanS == nil) {
		return ""
	} else {
		tgt := nth(1, alHead(scanS))
		if alHas(pp, tgt) {
			return alCat("rule (b) violation: data word targets item in P': ", tgt)
		} else {
			return xavFpCheckSNotPp(alTail(scanS), pp)
		}
	}
}

// Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean).
// local
func xavFpCheckRules(iv []any, edgesV []any, cedgesV []any, pp map[any]any, scanS []any, rootsM map[any]any, fpreM map[any]any, i int64, n int64) string {
	if (i >= n) {
		return xavFpCheckSNotPp(scanS, pp)
	} else {
		it := alAt(iv, i)
		nm := alAt(it, 0)
		kd := alAt(it, 1)
		inPp := alHas(pp, nm)
		if (alTruthy(inPp) && (alEq(kd, alSym("stub")) || alEq(kd, alSym("user")) || alHas(rootsM, nm))) {
			return alCat("rule (a) violation: root/user/stub item in P': ", nm)
		} else if (alTruthy(inPp) && (!(alEq(kd, alSym("rt")) && alHas(fpreM, nm)))) {
			return alCat("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): ", nm)
		} else if (alTruthy(inPp) && alTruthy(xavFpRtsvP(nm))) {
			return alCat("rule (d) violation: P' contains RtSv helper: ", nm)
		} else if (alTruthy(xavFpHasAddrToPp(alAt(edgesV, i), pp)) ||
			alTruthy(xavFpHasAddrToPp(alAt(cedgesV, i), pp))) {
			return alCat("rule (b) violation: addr/imm-addr edge from ", nm, " targets item in P'")
		} else {
			return xavFpCheckRules(iv, edgesV, cedgesV, pp, scanS, rootsM, fpreM, alWrap((i + 1)), n)
		}
	}
}

// Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil.
// local
func xavFpClause(xs []any, key any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alEq(alHead(alHead(xs)), key)) {
		return alTail(alHead(xs))
	} else {
		return xavFpClause(alTail(xs), key)
	}
}

// Build `air-fn-name -> air-fn-sexp` map.
// local
func xavFpIndexAirFns(forms []any, m map[any]any) map[any]any {
	if (forms == nil) {
		return m
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("func")) && pairp(alTail(f))) {
			return xavFpIndexAirFns(alTail(forms), alPut(m, alStr(alHead(alTail(f))), f))
		} else {
			return xavFpIndexAirFns(alTail(forms), m)
		}
	}
}

// Build `air-name -> label` map from all `user` items in `iv`.
// local
func xavFpUserLblMap(iv []any, i int64, n int64, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		it := alAt(iv, i)
		return xavFpUserLblMap(
			iv,
			alWrap((i + 1)),
			n,
			func() any { if alEq(alAt(it, 1), alSym("user")) { return alPut(m, alAt(it, 4), alAt(it, 0)) }; return m }(),
		)
	}
}

// Build item name set map from `iv`.
// local
func xavFpItemNameSet(iv []any, i int64, n int64, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		return xavFpItemNameSet(iv, alWrap((i + 1)), n, alPut(m, alAt(alAt(iv, i), 0), true))
	}
}

// Record interior entry PCs `(item-name . pc)` into `ent-m`.
// local
func xavFpAddEntries(xs []any, m map[any]any) map[any]any {
	if (xs == nil) {
		return m
	} else {
		e := alHead(xs)
		nm := alHead(e)
		pc := alTail(e)
		return xavFpAddEntries(alTail(xs), alPut(m, nm, alCons(pc, alMapGetOr(m, nm, nil))))
	}
}

// True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`.
// local
func xavFpImmsHaveCodeP(imms []any, vbase int64, textEnd int64) bool {
	if (imms == nil) {
		return nil
	} else if ((alHead(imms) >= alWrap((vbase + 192))) && (alHead(imms) < alWrap((vbase + textEnd)))) {
		return true
	} else {
		return xavFpImmsHaveCodeP(alTail(imms), vbase, textEnd)
	}
}

// Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`.
// local
func xavFpCptrUnion(ks []any, m0 map[any]any, changed bool) struct{ Head bool; Tail map[any]any } {
	if (ks == nil) {
		return struct{ Head bool; Tail map[any]any }{Head: changed, Tail: m0}
	} else {
		k := alHead(ks)
		if alHas(m0, k) {
			return xavFpCptrUnion(alTail(ks), m0, changed)
		} else {
			return xavFpCptrUnion(alTail(ks), alPut(m0, k, true), true)
		}
	}
}

// Propagate code-pointer register set `cm` to successor instruction index `dst`.
// local
func xavFpCptrProp(dst int64, cm map[any]any, csts []any, wl []any) struct{ Head []any; Tail []any } {
	if ((dst < 0) || (dst >= alLen(csts))) {
		return struct{ Head []any; Tail []any }{Head: csts, Tail: wl}
	} else {
		cur := alAt(csts, dst)
		if (cur == nil) {
			return struct{ Head []any; Tail []any }{Head: vecSet(csts, dst, cm), Tail: alCons(dst, wl)}
		} else {
			u := xavFpCptrUnion(mapKeys(cm), cur, nil)
			if alTruthy(alHead(u)) {
				return struct{ Head []any; Tail []any }{Head: vecSet(csts, dst, alTail(u)), Tail: alCons(dst, wl)}
			} else {
				return struct{ Head []any; Tail []any }{Head: csts, Tail: wl}
			}
		}
	}
}

// Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`.
// local
func xavFpRtIcallOkP(nm string) bool {
	return (alEqual(nm, "rt_b_sys_time_ns") ||
		alEqual(nm, "rt_b_sys_wall_seconds") ||
		alEqual(nm, "rt_pal_vdso_gettime_raw") ||
		alEqual(nm, "rt_w2p_pmap_chunk_entry") ||
		alEqual(nm, "rt_w2p_apply1_entry") ||
		alEqual(nm, "rt_w2p_pfold_chunk_entry") ||
		alEqual(nm, "rt_w2p_par_let_entry") ||
		alEqual(nm, "rt_w2p_actor_entry") ||
		alEqual(nm, "rt_w2p_spawn_entry") ||
		alEqual(nm, "rt_w2p_task_entry") ||
		alEqual(nm, "rt_b_funcall") ||
		alEqual(nm, "rt_b_apply"))
}

// Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`.
// local
func xavFpCptrKeepMem(ks []any, cm map[any]any, acc map[any]any) map[any]any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xavFpCptrKeepMem(
			alTail(ks),
			cm,
			func() any { if (k < 0) { return alPut(acc, k, true) }; return acc }(),
		)
	}
}

// Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
// Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
// local
func xavFpCptrStep(nm string, kdItem any, ins []any, cm map[any]any, vbase int64, textEnd int64) struct{ Head string; Tail map[any]any } {
	pc := alAt(ins, 0)
	kd := alAt(ins, 2)
	rk := alAt(ins, 5)
	ra := alAt(ins, 6)
	imms := alAt(ins, 7)
	rop := alAt(ins, 9)
	tag := func() any { if pairp(rop) { return alHead(rop) }; return nil }()
	codeLo := alWrap((vbase + 192))
	codeHi := alWrap((vbase + textEnd))
	if (alEq(kd, alSym("icall")) &&
		(!(alEq(kdItem, alSym("user")))) &&
		(!(alEq(kdItem, alSym("rt")) && alTruthy(xavFpRtIcallOkP(nm))))) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": forbidden indirect call (ff /2) in non-trampoline item"), Tail: cm}
	} else if (alEq(kd, alSym("ijmp")) && (!(alEq(kdItem, alSym("user"))))) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": forbidden indirect jump (ff /4) in non-user item"), Tail: cm}
	} else if (alEq(kd, alSym("ret")) && alHas(cm, -2)) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer stack store before ret"), Tail: cm}
	} else if (alEq(tag, alSym("push-r")) && alHas(cm, nth(1, rop))) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer pushed to stack from r", alStr(nth(1, rop))), Tail: cm}
	} else if (alEq(tag, alSym("push-imm")) && alTruthy(xavFpImmsHaveCodeP(imms, vbase, textEnd))) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer immediate pushed to stack"), Tail: cm}
	} else if (alEq(tag, alSym("lea-rip")) && alEq(rk, alSym("lea")) && (ra >= codeLo) && (ra < codeHi)) {
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: alPut(cm, nth(1, rop), true)}
	} else if alEq(tag, alSym("lea-rip")) {
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: alDel(cm, nth(1, rop))}
	} else if alEq(tag, alSym("lea-reg")) {
		if alHas(cm, nth(2, rop)) {
			return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer arithmetic via lea on r", alStr(nth(2, rop))), Tail: cm}
		} else {
			return struct{ Head string; Tail map[any]any }{Head: "", Tail: alDel(cm, nth(1, rop))}
		}
	} else if alEq(tag, alSym("mov-rr")) {
		dst := nth(1, rop)
		src := nth(2, rop)
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if alHas(cm, src) { return alPut(cm, dst, true) }; return alDel(cm, dst) }()}
	} else if alEq(tag, alSym("spill")) {
		d := nth(1, rop)
		s := nth(2, rop)
		if (d >= 0) {
			return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if alHas(cm, s) { return alPut(cm, -2, true) }; return cm }()}
		} else {
			k := alWrap((-1000 - d))
			return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if alHas(cm, s) { return alPut(cm, k, true) }; return alDel(cm, k) }()}
		}
	} else if alEq(tag, alSym("stk-store")) {
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if alHas(cm, nth(1, rop)) { return alPut(cm, -2, true) }; return cm }()}
	} else if alEq(tag, alSym("reload")) {
		r := nth(1, rop)
		k := alWrap((-1000 - nth(2, rop)))
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if (alHas(cm, k) || alHas(cm, -2)) { return alPut(cm, r, true) }; return alDel(cm, r) }()}
	} else if alEq(tag, alSym("pop-r")) {
		r := nth(1, rop)
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: func() any { if alHas(cm, -2) { return alPut(cm, r, true) }; return alDel(cm, r) }()}
	} else if alEq(tag, alSym("kill-r")) {
		r := nth(1, rop)
		keepF := nth(2, rop)
		if ((!alTruthy(keepF)) && alHas(cm, r)) {
			return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer arithmetic on r", alStr(r)), Tail: cm}
		} else if (alTruthy(keepF) && (alHas(cm, -2) || alTruthy(xavFpImmsHaveCodeP(imms, vbase, textEnd)))) {
			return struct{ Head string; Tail map[any]any }{Head: "", Tail: alPut(cm, r, true)}
		} else {
			return struct{ Head string; Tail map[any]any }{Head: "", Tail: alDel(cm, r)}
		}
	} else if (alEq(tag, alSym("xchg")) && (alLen(cm) > 0)) {
		return struct{ Head string; Tail map[any]any }{Head: alCat(nm, "@", alStr(pc), ": code-pointer laundered via xchg"), Tail: cm}
	} else if (alEq(tag, alSym("kill-all")) || alEq(tag, alSym("direct-call"))) {
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: xavFpCptrKeepMem(mapKeys(cm), cm, map[any]any{})}
	} else {
		return struct{ Head string; Tail map[any]any }{Head: "", Tail: cm}
	}
}

// Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item.
// local
func xavFpCptrWl(wl []any, insts []any, o2i map[any]any, csts []any, nm string, kdItem any, vbase int64, textEnd int64) string {
	if (wl == nil) {
		return ""
	} else {
		i := alHead(wl)
		rem := alTail(wl)
		cm := alAt(csts, i)
		ins := alAt(insts, i)
		sr := xavFpCptrStep(nm, kdItem, ins, cm, vbase, textEnd)
		if (!(alEqual(alHead(sr), ""))) {
			return alHead(sr)
		} else {
			kd := alAt(ins, 2)
			tgt := alAt(ins, 3)
			cm1 := alTail(sr)
			fall := func() any {
				if (alEq(kd, alSym("jmp")) ||
					alEq(kd, alSym("ret")) ||
					alEq(kd, alSym("trap")) ||
					alEq(kd, alSym("ijmp"))) {
					return -1
				} else {
					return alWrap((i + 1))
				}
			}()
			ti := func() any { if (alEq(kd, alSym("jmp")) || alEq(kd, alSym("jcc"))) { return alMapGetOr(o2i, tgt, -1) }; return -1 }()
			r1 := func() any { if (fall >= 0) { return xavFpCptrProp(fall, cm1, csts, rem) }; return alCons(csts, rem) }()
			r2 := func() any { if (ti >= 0) { return xavFpCptrProp(ti, cm1, alHead(r1), alTail(r1)) }; return r1 }()
			return xavFpCptrWl(alTail(r2), insts, o2i, alHead(r2), nm, kdItem, vbase, textEnd)
		}
	}
}

// Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`.
// local
func xavFpCheckCodePtrArith(nm string, kdItem any, insts []any, o2i map[any]any, vbase int64, textEnd int64) string {
	n := alLen(insts)
	if ((n == 0) || (alEq(kdItem, alSym("stub")) && (!(alEqual(nm, "xa_init_program"))))) {
		return ""
	} else {
		csts := vecMake(n, nil)
		r0 := xavFpCptrProp(0, map[any]any{}, csts, nil)
		return xavFpCptrWl(alTail(r0), insts, o2i, alHead(r0), nm, kdItem, vbase, textEnd)
	}
}

// Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables.
// local
func xavFpDecodeAll(iv []any, i int64, n int64, elf string, vbase int64, textEnd int64, dv int64, rwEnd int64, detSt int64, detEn int64, sseSt int64, gFma int64, gF16 int64, gS41 int64, g512 int64, dranges []any, airM map[any]any, ulbl map[any]any, iset map[any]any, instsV []any, o2iV []any, edgesV []any, cedgesV []any, entM map[any]any) []any {
	if (i >= n) {
		return []any{"", instsV, o2iV, edgesV, cedgesV, entM}
	} else {
		it := alAt(iv, i)
		nm := alAt(it, 0)
		kd := alAt(it, 1)
		st := alAt(it, 2)
		en := alAt(it, 3)
		decEn := func() any { if (st == sseSt) { return alWrap((st + 379)) }; return en }()
		dr := xavFpDecodeItemLoop(
			elf,
			alWrap((st - vbase)),
			alWrap((decEn - vbase)),
			vbase,
			0,
			map[any]any{},
			nil,
		)
		if (!(alEqual(alAt(dr, 0), ""))) {
			return []any{alAt(dr, 0), instsV, o2iV, edgesV, cedgesV, entM}
		} else {
			insV := alAt(dr, 1)
			o2i := alAt(dr, 2)
			cr := xavFpCheckItemInsts(
				insV,
				o2i,
				0,
				alLen(insV),
				it,
				iv,
				n,
				detSt,
				detEn,
				sseSt,
				vbase,
				textEnd,
				dv,
				rwEnd,
				gFma,
				gF16,
				gS41,
				g512,
				dranges,
				nil,
				nil,
				nil,
			)
			if (!(alEqual(alAt(cr, 0), ""))) {
				return []any{alAt(cr, 0), instsV, o2iV, edgesV, cedgesV, entM}
			} else {
				edges := alAt(cr, 1)
				cedges := alAt(cr, 2)
				cpe := xavFpCheckCodePtrArith(nm, kd, insV, o2i, vbase, textEnd)
				t3e := func() any { if alEqual(cpe, "") { return xavFpCheckT3(nm, kd, alAt(it, 6), edges) }; return cpe }()
				missAir := (alEq(kd, alSym("user")) && (!(alHas(airM, alAt(it, 4)))))
				t1e := func() any {
					if (!(alEqual(t3e, ""))) {
						return t3e
					} else if alTruthy(missAir) {
						return alCat(nm, ": user item missing verified AIR-L body: ", alStr(alAt(it, 4)))
					} else if alEq(kd, alSym("user")) {
						return xavFpCheckT1Edges(nm, edges, xavFpAirFnTargets(alGet(airM, alAt(it, 4)), ulbl))
					} else {
						return ""
					}
				}()
				t2e := func() any {
					if (alEqual(t1e, "") && alEq(kd, alSym("user"))) {
						return xavFpCheckT2Targets(
							nm,
							mapKeys(xavFpAirExplicitTargets(alGet(airM, alAt(it, 4)), nm, ulbl, iset, map[any]any{})),
							xavFpCalleeSet(edges, map[any]any{}),
						)
					} else {
						return ""
					}
				}()
				if (!(alEqual(t1e, ""))) {
					return []any{t1e, instsV, o2iV, edgesV, cedgesV, entM}
				} else if (!(alEqual(t2e, ""))) {
					return []any{t2e, instsV, o2iV, edgesV, cedgesV, entM}
				} else {
					return xavFpDecodeAll(
						iv,
						alWrap((i + 1)),
						n,
						elf,
						vbase,
						textEnd,
						dv,
						rwEnd,
						detSt,
						detEn,
						sseSt,
						gFma,
						gF16,
						gS41,
						g512,
						dranges,
						airM,
						ulbl,
						iset,
						vecSet(instsV, i, insV),
						vecSet(o2iV, i, o2i),
						vecSet(edgesV, i, edges),
						vecSet(cedgesV, i, cedges),
						xavFpAddEntries(alAt(cr, 3), entM),
					)
				}
			}
		}
	}
}

// Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector).
// local
func xavFpSEntries(scanS []any, iv []any, niv int64, detSt int64, detEn int64, m map[any]any) []any {
	if (scanS == nil) {
		return []any{"", m}
	} else {
		d := alHead(scanS)
		nm := nth(1, d)
		va := nth(2, d)
		it := xavFpFindItem(iv, 0, niv, va)
		if ((va > detSt) && (va < detEn)) {
			return []any{"data word targets interior offset of detector", m}
		} else if ((!(it == nil)) && (!(va == alAt(it, 2)))) {
			return xavFpSEntries(
				alTail(scanS),
				iv,
				niv,
				detSt,
				detEn,
				alPut(m, nm, alCons(va, alMapGetOr(m, nm, nil))),
			)
		} else {
			return xavFpSEntries(alTail(scanS), iv, niv, detSt, detEn, m)
		}
	}
}

// Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry).
// local
func xavFpRunGuards(iv []any, i int64, n int64, instsV []any, o2iV []any, entM map[any]any, gFma int64, gF16 int64, gS41 int64, g512 int64, callOkM map[any]any, statesV []any, p0 map[any]any) []any {
	if (i >= n) {
		return []any{"", statesV, p0}
	} else {
		it := alAt(iv, i)
		nm := alAt(it, 0)
		insV := alAt(instsV, i)
		o2i := alAt(o2iV, i)
		ni := alLen(insV)
		sts := vecMake(ni, nil)
		r0 := func() any { if (ni > 0) { return xavFpPropEdge(0, []any{0, map[any]any{}, map[any]any{}, 0}, sts, nil) }; return alCons(sts, nil) }()
		r1 := xavFpSeedEntries(nm, alMapGetOr(entM, nm, nil), o2i, alHead(r0), alTail(r0))
		if (!(alEqual(alAt(r1, 0), ""))) {
			return []any{alAt(r1, 0), statesV, p0}
		} else {
			sts1 := xavFpGuardWl(alAt(r1, 2), insV, ni, o2i, alAt(r1, 1), gFma, gF16, gS41, g512, callOkM)
			hwAvx2 := alAnd(alEq(alAt(it, 1), alSym("stub")), func() any { return xavFpHwAvx2StubP(nm) })
			fr := xavFpCheckItemFpx(insV, sts1, 0, ni, nm, nil, hwAvx2)
			if (!(alEqual(alAt(fr, 0), ""))) {
				return []any{alAt(fr, 0), statesV, p0}
			} else {
				return xavFpRunGuards(
					iv,
					alWrap((i + 1)),
					n,
					instsV,
					o2iV,
					entM,
					gFma,
					gF16,
					gS41,
					g512,
					callOkM,
					vecSet(statesV, i, sts1),
					func() any { if (alTruthy(alAt(fr, 1)) && (!alTruthy(hwAvx2))) { return alPut(p0, nm, true) }; return p0 }(),
				)
			}
		}
	}
}

// Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map.
// local
func xavFpRootsMap(rcl any, m map[any]any) map[any]any {
	if (!pairp(rcl)) {
		return m
	} else {
		g := alHead(rcl)
		return xavFpRootsMap(
			alTail(rcl),
			func() any { if pairp(g) { return xavFpPutList(alTail(g), m) }; return m }(),
		)
	}
}

// Check that every authoritative root in `xs` is present in `roots-m` and in `iset`.
// local
func xavFpCheckAuthRoots(xs []any, rootsM map[any]any, iset map[any]any, kind string) string {
	if (xs == nil) {
		return ""
	} else if (!(alHas(rootsM, alHead(xs)))) {
		return alCat("rt-air-v1 missing authoritative ", kind, " root: ", alHead(xs))
	} else if (!(alHas(iset, alHead(xs)))) {
		return alCat("closure mismatch: authoritative ", kind, " root missing from items: ", alHead(xs))
	} else {
		return xavFpCheckAuthRoots(alTail(xs), rootsM, iset, kind)
	}
}

// Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`.
// local
func xavFpCheckRootsAll(rootsM map[any]any, coreR []any, errR []any, iset map[any]any) string {
	e1 := xavFpCheckAuthRoots(coreR, rootsM, iset, "core")
	if (!(alEqual(e1, ""))) {
		return e1
	} else {
		e2 := xavFpCheckAuthRoots(errR, rootsM, iset, "err")
		if (!(alEqual(e2, ""))) {
			return e2
		} else {
			return xavFpCheckRootsLoop(mapKeys(rootsM), iset)
		}
	}
}

// Verify every listed root exists in the tiled image.
// local
func xavFpCheckRootsLoop(ks []any, iset map[any]any) string {
	if (ks == nil) {
		return ""
	} else if alHas(iset, alHead(ks)) {
		return xavFpCheckRootsLoop(alTail(ks), iset)
	} else {
		return alCat("closure mismatch: root missing from rt-air-v1 items: ", alHead(ks))
	}
}

// Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding.
// !caps: (!fs !exec)
func xavFpreVerifyImageForm(elf string, form0 any, comp string, td string) string {
	lay := xavElfImageLayout(elf)
	textEnd := alAt(lay, 0)
	dataOff := alAt(lay, 1)
	dataFilesz := alAt(lay, 2)
	dataMemsz := alAt(lay, 3)
	entry := alAt(lay, 4)
	vbase := 4194304
	dv := alWrap((vbase + dataOff))
	rwEnd := alWrap((dv + dataMemsz))
	if (textEnd == 0) {
		return "unsupported linked image layout"
	} else if (!(pairp(form0) &&
		(xavListLen(form0) == 6) &&
		pairp(nth(5, form0)) &&
		alEq(alHead(nth(5, form0)), alSym("rt-air-v1")))) {
		return "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)"
	} else {
		rtv := alTail(nth(5, form0))
		itemsCl := xavFpClause(rtv, alSym("items"))
		dargsCl := xavFpClause(rtv, alSym("data-args"))
		iargsCl := xavFpClause(rtv, alSym("init-args"))
		dobjsCl := xavFpClause(rtv, alSym("data-objs"))
		drefsCl := xavFpClause(rtv, alSym("drefs"))
		rootsCl := xavFpClause(rtv, alSym("roots"))
		pi := xavFpParseItems(itemsCl, elf, vbase, textEnd, alWrap((vbase + 192)), map[any]any{}, nil)
		if (!(alEqual(alAt(pi, 0), ""))) {
			return alAt(pi, 0)
		} else {
			iv := alAt(pi, 1)
			niv := alLen(iv)
			startIt := xavFpFindItem(iv, 0, niv, entry)
			if ((startIt == nil) ||
				(!(alEq(alAt(startIt, 1), alSym("stub")))) ||
				(!(alAt(startIt, 2) == entry))) {
				return "ELF e_entry does not match _start stub start"
			} else {
				sdr := xavFpDecodeItemLoop(
					elf,
					alWrap((alAt(startIt, 2) - vbase)),
					alWrap((alAt(startIt, 3) - vbase)),
					vbase,
					0,
					map[any]any{},
					nil,
				)
				if (!(alEqual(alAt(sdr, 0), ""))) {
					return alCat("_start decode failed: ", alAt(sdr, 0))
				} else {
					detIt := xavFpFindDetFromStart(alAt(sdr, 1), 0, alLen(alAt(sdr, 1)), iv, niv, elf, vbase)
					if (detIt == nil) {
						return "missing canonical m4b_detect_cpu_features stub reached from _start"
					} else {
						dr := xavFpCheckDetector(elf, vbase, dataOff, dv, dataFilesz, dataMemsz, iv, niv, detIt)
						if (!(alEqual(alAt(dr, 0), ""))) {
							return alAt(dr, 0)
						} else {
							return xavFpreVerifyImageBody(
								elf,
								form0,
								comp,
								td,
								iv,
								niv,
								vbase,
								textEnd,
								dataOff,
								dv,
								dataFilesz,
								dataMemsz,
								rwEnd,
								detIt,
								alAt(dr, 1),
								alAt(dr, 2),
								alAt(dr, 3),
								alAt(dr, 4),
								dargsCl,
								iargsCl,
								dobjsCl,
								drefsCl,
								rootsCl,
							)
						}
					}
				}
			}
		}
	}
}

// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
func xavFpMirMaxNgc(insts []any, mx int64) int64 {
	if (insts == nil) {
		return mx
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			(alHead(ins) == 142) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) == -8) &&
			alTruthy(fixnump(nth(3, ins)))) {
			return xavFpMirMaxNgc(
				alTail(insts),
				func() any { if (nth(3, ins) > mx) { return nth(3, ins) }; return mx }(),
			)
		} else {
			return xavFpMirMaxNgc(alTail(insts), mx)
		}
	}
}

// Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence.
// local
func xavFpNormMirFns(fns []any, o2P bool, acc []any) []any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fe := alHead(fns)
		flen := xavListLen(fe)
		ngc0 := nth(1, fe)
		ngc := func() any { if (alTruthy(o2P) && alTruthy(fixnump(ngc0)) && (ngc0 == 0)) { return xavFpMirMaxNgc(nth(4, fe), 0) }; return ngc0 }()
		jts := func() any { if (flen >= 6) { return nth(5, fe) }; return nil }()
		nfe := func() any { if (flen >= 7) { return []any{nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts, nth(6, fe)} }; return []any{nth(0, fe), ngc, nth(2, fe), nth(3, fe), nth(4, fe), jts} }()
		return xavFpNormMirFns(alTail(fns), o2P, alCons(nfe, acc))
	}
}

// Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding.
// local
func xavFpVerifyUserIr(form0 any) string {
	o2P := alEqual(nth(1, form0), "air-m4b-o2")
	mirFns := xavFpNormMirFns(nth(4, form0), o2P, nil)
	form5 := []any{alHead(form0), nth(1, form0), nth(2, form0), nth(3, form0), mirFns}
	ok, msg, _, _, _ := xavVerifyAirFormRt(form5, xavMakeRtTablesImage())
	if alTruthy(ok) {
		return ""
	} else {
		return alCat("USER AIR/MIR verification failed: ", msg)
	}
}

// Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
// template-backed `rt` item bytes, and re-encoded `user` item bytes.
// local
func xavFpCheckGroundingAll(elf string, iv []any, niv int64, vbase int64, textEnd int64, dataOff int64, dv int64, dataFilesz int64, rwEnd int64, gFma int64, gF16 int64, gSha int64, dobjsCl any, dm map[any]any, dranges []any, g []any) string {
	fbEnd := alWrap((dv + dataFilesz))
	rtdsz := nth(1, g)
	rtBssSz := nth(2, g)
	e1 := xavFpCheckGroundedDobjs(
		dobjsCl,
		dm,
		dv,
		fbEnd,
		rwEnd,
		nth(0, g),
		rtdsz,
		rtBssSz,
		nth(3, g),
		gFma,
		gF16,
		gSha,
	)
	e2 := func() any { if alEqual(e1, "") { return xavFpCheckRtFbBytes(elf, dataOff, dataFilesz, rtdsz, nth(8, g)) }; return e1 }()
	e3 := func() any { if alEqual(e2, "") { return xavFpCheckStubPin(iv, niv, elf, vbase, textEnd, nth(9, g), nth(11, g)) }; return e2 }()
	e4 := func() any {
		if alEqual(e3, "") {
			return xavFpCheckRtReenc(
				iv,
				0,
				niv,
				elf,
				vbase,
				xavFpRtReencMap(nth(10, g), map[any]any{}),
				alWrap((dv + rtdsz)),
				alWrap((rwEnd - rtBssSz)),
				dranges,
			)
		} else {
			return e3
		}
	}()
	if alEqual(e4, "") {
		return xavFpCheckUserReenc(iv, 0, niv, elf, vbase, xavFpReencMap(nth(7, g), map[any]any{}))
	} else {
		return e4
	}
}

// Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins.
// local
// !caps: (!fs !exec)
func xavFpreVerifyImageBody(elf string, form0 any, comp string, td string, iv []any, niv int64, vbase int64, textEnd int64, dataOff int64, dv int64, dataFilesz int64, dataMemsz int64, rwEnd int64, detIt []any, gFma int64, gF16 int64, gSha int64, sseSt int64, dargsCl any, iargsCl any, dobjsCl any, drefsCl any, rootsCl any) string {
	iset := xavFpItemNameSet(iv, 0, niv, map[any]any{})
	do := xavFpParseDataObjs(dobjsCl, dv, rwEnd, dv, iset, map[any]any{}, nil)
	uf := xavFpExtractUfns(nth(4, form0), nil)
	irErr := func() any { if (alEqual(alAt(do, 0), "") && alTruthy(alHead(uf))) { return xavFpVerifyUserIr(form0) }; return "" }()
	if (!(alEqual(alAt(do, 0), ""))) {
		return alAt(do, 0)
	} else if (!(pairp(dargsCl) && (xavListLen(dargsCl) == 2))) {
		return "missing or malformed data-args clause"
	} else if (!(pairp(iargsCl) && (xavListLen(iargsCl) == 7))) {
		return "missing or malformed init-args clause"
	} else if (!alTruthy(alHead(uf))) {
		return "malformed or raw-byte USER-MIR function entry"
	} else if (!(alEqual(irErr, ""))) {
		return irErr
	} else {
		o2P := alEqual(nth(1, form0), "air-m4b-o2")
		cliMainP := (!(alTruthy(xavFpHasStubP(iv, 0, niv, "m4b_run_cli_call"))))
		rtItems := xavFpCollectRtItems(iv, 0, niv, nil)
		gr := xavFpRunGrounding(
			comp,
			td,
			nth(0, dargsCl),
			nth(1, dargsCl),
			dv,
			vbase,
			xavFpCollectLblPairs(iv, 0, niv, dobjsCl, nil),
			alTail(uf),
			rtItems,
			o2P,
			cliMainP,
			iargsCl,
		)
		if (!alTruthy(alHead(gr))) {
			return alTail(gr)
		} else {
			g := alTail(gr)
			gerr := xavFpCheckGroundingAll(
				elf,
				iv,
				niv,
				vbase,
				textEnd,
				dataOff,
				dv,
				dataFilesz,
				rwEnd,
				gFma,
				gF16,
				gSha,
				dobjsCl,
				alAt(do, 1),
				alAt(do, 2),
				g,
			)
			if (!(alEqual(gerr, ""))) {
				return gerr
			} else {
				s41O := alGet(alAt(do, 1), "rt_has_sse41")
				a512O := alGet(alAt(do, 1), "rt_has_avx512vl_dq")
				return xavFpreVerifyImageTail(
					elf,
					form0,
					iv,
					niv,
					vbase,
					textEnd,
					dataOff,
					dv,
					dataFilesz,
					rwEnd,
					detIt,
					gFma,
					gF16,
					func() any { if pairp(s41O) { return alHead(s41O) }; return 0 }(),
					func() any { if pairp(a512O) { return alHead(a512O) }; return 0 }(),
					sseSt,
					alAt(do, 2),
					drefsCl,
					rootsCl,
					nth(4, g),
					nth(5, g),
					xavFpPutList(nth(6, g), map[any]any{}),
				)
			}
		}
	}
}

// Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d).
// local
func xavFpreVerifyImageTail(elf string, form0 any, iv []any, niv int64, vbase int64, textEnd int64, dataOff int64, dv int64, dataFilesz int64, rwEnd int64, detIt []any, gFma int64, gF16 int64, gS41 int64, g512 int64, sseSt int64, dranges []any, drefsCl any, rootsCl any, coreR []any, errR []any, fpreM map[any]any) string {
	sr := xavFpScanSLoop(
		elf,
		dataOff,
		dv,
		0,
		(dataFilesz & -8),
		iv,
		niv,
		vbase,
		textEnd,
		gFma,
		gF16,
		gS41,
		g512,
		nil,
	)
	if (!(alEqual(alAt(sr, 0), ""))) {
		return alAt(sr, 0)
	} else {
		scanS := alAt(sr, 1)
		if (!(alEqual(drefsCl, scanS))) {
			return "recorded drefs differ from authoritative image data-word scan S"
		} else {
			detSt := alAt(detIt, 2)
			detEn := alAt(detIt, 3)
			se := xavFpSEntries(scanS, iv, niv, detSt, detEn, map[any]any{})
			if (!(alEqual(alAt(se, 0), ""))) {
				return alAt(se, 0)
			} else {
				airL := nth(3, form0)
				airM := func() any { if (pairp(airL) && pairp(alTail(airL))) { return xavFpIndexAirFns(alTail(alTail(airL)), map[any]any{}) }; return map[any]any{} }()
				ulbl := xavFpUserLblMap(iv, 0, niv, map[any]any{})
				iset := xavFpItemNameSet(iv, 0, niv, map[any]any{})
				da := xavFpDecodeAll(
					iv,
					0,
					niv,
					elf,
					vbase,
					textEnd,
					dv,
					rwEnd,
					detSt,
					detEn,
					sseSt,
					gFma,
					gF16,
					gS41,
					g512,
					dranges,
					airM,
					ulbl,
					iset,
					vecMake(niv, []any{}),
					vecMake(niv, map[any]any{}),
					vecMake(niv, nil),
					vecMake(niv, nil),
					alAt(se, 1),
				)
				if (!(alEqual(alAt(da, 0), ""))) {
					return alAt(da, 0)
				} else {
					rootsM := xavFpRootsMap(rootsCl, map[any]any{})
					re := func() any { if (alLen(rootsM) == 0) { return "rt-air-v1 roots list is empty" }; return xavFpCheckRootsAll(rootsM, coreR, errR, iset) }()
					if (!(alEqual(re, ""))) {
						return re
					} else {
						callOkM := xavFpCallOkMap(iv, 0, niv, map[any]any{})
						gr := xavFpRunGuards(
							iv,
							0,
							niv,
							alAt(da, 1),
							alAt(da, 2),
							alAt(da, 5),
							gFma,
							gF16,
							gS41,
							g512,
							callOkM,
							vecMake(niv, []any{}),
							map[any]any{},
						)
						if (!(alEqual(alAt(gr, 0), ""))) {
							return alAt(gr, 0)
						} else {
							pp := xavFpClosePprime(
								iv,
								alAt(da, 1),
								alAt(da, 3),
								alAt(da, 4),
								alAt(da, 2),
								alAt(gr, 1),
								elf,
								vbase,
								alAt(gr, 2),
								0,
								niv,
								nil,
							)
							return xavFpCheckRules(iv, alAt(da, 3), alAt(da, 4), pp, scanS, rootsM, fpreM, 0, niv)
						}
					}
				}
			}
		}
	}
}

// Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS.
// !caps: (!fs !exec !try)
func xavFpreVerifyImageFiles(elfPath string, mirPath string, comp string, td string) string {
	r := xaTry(
		func() any {
			forms := parseLisp(readFile(mirPath))
			if (pairp(forms) && (alTail(forms) == nil)) {
				return xavFpreVerifyImageForm(readFile(elfPath), alHead(forms), comp, td)
			} else {
				return "expected exactly one MIR dump form"
			}
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return alCat("linked-image verification error: ", alStr(alAt(r, 1)))
	}
}

// Encode a list of byte integers into a raw byte string for synthetic decoder unit tests.
// local
func xavFpUBytes(bs []any, acc []any) string {
	if (bs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xavFpUBytes(alTail(bs), alCons(bytesByte(alHead(bs)), acc))
	}
}

// Encode 32-bit little-endian relative displacement `tgt - frm-next`.
// local
func xavFpURel32(frmNext int64, tgt int64) string {
	return bytesU32((alWrap((tgt - frmNext)) & 4294967295))
}

// Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix).
// local
func xavFpURep(b int64, n int64, acc []any) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xavFpURep(b, alWrap((n - 1)), alCons(bytesByte(b), acc))
	}
}

// Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
// (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
// local
func xavFpUEval(nm string, kd any, raw string) struct{ Head string; Tail bool } {
	vbase := 4194304
	textEnd := 4096
	dv := 4198400
	rwEnd := 4202496
	gFma := 4198464
	gF16 := 4198472
	gS41 := 4198480
	g512 := 4198488
	detSt := 4194560
	detEn := 4195087
	sseSt := 4195100
	st := 4195328
	en := alWrap((st + alLen(raw)))
	elf := alCat(xavFpURep(0, 1024, nil), raw)
	it := []any{nm, kd, st, en, nil, "", nil}
	iv := []any{
		[]any{"m4b_detect_cpu_features", alSym("stub"), detSt, detEn, nil, "", nil},
		it,
		[]any{"xfn_target", alSym("user"), 4196352, 4196416, "target", "", nil},
	}
	dranges := []any{
		alCons(gFma, alWrap((gFma + 8))),
		alCons(gF16, alWrap((gF16 + 8))),
		alCons(gS41, alWrap((gS41 + 8))),
		alCons(g512, alWrap((g512 + 8))),
	}
	dr := xavFpDecodeItemLoop(elf, 1024, alWrap((1024 + alLen(raw))), vbase, 0, map[any]any{}, nil)
	if (!(alEqual(alAt(dr, 0), ""))) {
		return struct{ Head string; Tail bool }{Head: alAt(dr, 0), Tail: nil}
	} else {
		insV := alAt(dr, 1)
		o2i := alAt(dr, 2)
		cr := xavFpCheckItemInsts(
			insV,
			o2i,
			0,
			alLen(insV),
			it,
			iv,
			3,
			detSt,
			detEn,
			sseSt,
			vbase,
			textEnd,
			dv,
			rwEnd,
			gFma,
			gF16,
			gS41,
			g512,
			dranges,
			nil,
			nil,
			nil,
		)
		if (!(alEqual(alAt(cr, 0), ""))) {
			return struct{ Head string; Tail bool }{Head: alAt(cr, 0), Tail: nil}
		} else {
			cpe := xavFpCheckCodePtrArith(nm, kd, insV, o2i, vbase, textEnd)
			if (!(alEqual(cpe, ""))) {
				return struct{ Head string; Tail bool }{Head: cpe, Tail: nil}
			} else {
				callOkM := xavFpCallOkMap(iv, 0, 3, map[any]any{})
				gr := xavFpRunGuards(
					[]any{it},
					0,
					1,
					[]any{insV},
					[]any{o2i},
					map[any]any{},
					gFma,
					gF16,
					gS41,
					g512,
					callOkM,
					[]any{[]any{}},
					map[any]any{},
				)
				if (!(alEqual(alAt(gr, 0), ""))) {
					return struct{ Head string; Tail bool }{Head: alAt(gr, 0), Tail: nil}
				} else {
					return struct{ Head string; Tail bool }{Head: "", Tail: alHas(alAt(gr, 2), nm)}
				}
			}
		}
	}
}

// Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status).
// local
func xavFpUExpect(tag string, nm string, kd any, raw string, want string) string {
	r := xavFpUEval(nm, kd, raw)
	if alEqual(want, "GUARDED") {
		if (alEqual(alHead(r), "") && (!alTruthy(alTail(r)))) {
			return ""
		} else {
			return alCat("fpre unit ", tag, ": expected guarded FMA, got ", alStr(r))
		}
	} else if alEqual(want, "UNGUARDED") {
		if (alEqual(alHead(r), "") && alTruthy(alTail(r))) {
			return ""
		} else {
			return alCat("fpre unit ", tag, ": expected unguarded FMA, got ", alHead(r))
		}
	} else if ((!(alEqual(alHead(r), ""))) && (stringFind(alHead(r), want, 0) >= 0)) {
		return ""
	} else {
		return alCat("fpre unit ", tag, ": expected '", want, "', got '", alHead(r), "'")
	}
}

// Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins).
// local
func xavFpUCallCases(st int64, gFma int64, tgt int64, fmaRet string) []any {
	ldR11 := alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gFma))
	spNeg := xavFpUBytes([]any{76, 137, 93, 240}, nil)
	rlNeg := xavFpUBytes([]any{76, 139, 93, 240, 77, 133, 219, 117, 1, 195}, nil)
	spPos := xavFpUBytes([]any{76, 137, 93, 16}, nil)
	rlPos := xavFpUBytes([]any{76, 139, 93, 16, 77, 133, 219, 117, 1, 195}, nil)
	cDcall := alCat(ldR11, spNeg, bytesByte(232), xavFpURel32(alWrap((st + 16)), tgt), rlNeg, fmaRet)
	cIcall := alCat(ldR11, spNeg, xavFpUBytes([]any{255, 208}, nil), rlNeg, fmaRet)
	cRspw := alCat(ldR11, spNeg, xavFpUBytes([]any{72, 131, 196, 16, 232}, nil), xavFpURel32(alWrap((st + 20)), tgt), rlNeg, fmaRet)
	cPop := alCat(ldR11, spNeg, xavFpUBytes([]any{91, 232}, nil), xavFpURel32(alWrap((st + 17)), tgt), rlNeg, fmaRet)
	cPos := alCat(ldR11, spPos, bytesByte(232), xavFpURel32(alWrap((st + 16)), tgt), rlPos, fmaRet)
	return []any{
		[]any{"dcall-spill-ok", "xfn_u", alSym("user"), cDcall, "GUARDED"},
		[]any{"icall-kills-spill", "xfn_u", alSym("user"), cIcall, "UNGUARDED"},
		[]any{"rspw-kills-spill", "xfn_u", alSym("user"), cRspw, "UNGUARDED"},
		[]any{"pop-kills-spill", "xfn_u", alSym("user"), cPop, "UNGUARDED"},
		[]any{"pos-slot-kills-spill", "xfn_u", alSym("user"), cPos, "UNGUARDED"},
	}
}

// Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS.
func xavFpreDecoderUnitTests() string {
	st := 4195328
	gFma := 4198464
	gF16 := 4198472
	gS41 := 4198480
	g512 := 4198488
	detSt := 4194560
	tgt := 4196352
	fmaRet := xavFpUBytes([]any{196, 226, 241, 184, 194, 195}, nil)
	s41Ret := xavFpUBytes([]any{102, 15, 58, 11, 192, 9, 195}, nil)
	vpmullqRet := xavFpUBytes([]any{98, 242, 245, 40, 64, 194, 195}, nil)
	vprolqRet := xavFpUBytes([]any{98, 241, 253, 40, 114, 201, 7, 195}, nil)
	tailR11 := alCat(xavFpUBytes([]any{77, 133, 219, 117, 1, 195}, nil), fmaRet)
	tailRbx := alCat(xavFpUBytes([]any{72, 133, 219, 117, 1, 195}, nil), fmaRet)
	cPtra := alCat(xavFpUBytes([]any{72, 141, 5}, nil), xavFpURel32(alWrap((st + 7)), tgt), xavFpUBytes([]any{72, 131, 192, 40, 255, 224}, nil))
	cDeta := alCat(xavFpUBytes([]any{72, 141, 5}, nil), xavFpURel32(alWrap((st + 7)), detSt), xavFpUBytes([]any{72, 131, 192, 64, 255, 208, 195}, nil))
	cStk := alCat(xavFpUBytes([]any{72, 141, 5}, nil), xavFpURel32(alWrap((st + 7)), tgt), xavFpUBytes([]any{72, 137, 68, 36, 248, 72, 139, 76, 36, 248, 72, 131, 193, 40, 81, 195}, nil))
	cPret := alCat(xavFpUBytes([]any{72, 141, 5}, nil), xavFpURel32(alWrap((st + 7)), tgt), xavFpUBytes([]any{80, 89, 72, 131, 193, 40, 81, 195}, nil))
	cDret := alCat(xavFpUBytes([]any{72, 141, 5}, nil), xavFpURel32(alWrap((st + 7)), detSt), xavFpUBytes([]any{80, 89, 72, 131, 193, 64, 81, 195}, nil))
	cIret := alCat(bytesByte(104), bytesU32(tgt), bytesByte(195))
	cFsl := alCat(xavFpUBytes([]any{100, 76, 139, 29}, nil), xavFpURel32(alWrap((st + 8)), gFma), tailR11)
	cGsl := alCat(xavFpUBytes([]any{101, 76, 139, 29}, nil), xavFpURel32(alWrap((st + 8)), gFma), tailR11)
	cFsc := alCat(xavFpUBytes([]any{100, 72, 131, 61}, nil), xavFpURel32(alWrap((st + 9)), gFma), xavFpUBytes([]any{0, 117, 1, 195}, nil), fmaRet)
	cHb1 := alCat(xavFpUBytes([]any{72, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gFma), xavFpUBytes([]any{183, 1}, nil), tailRbx)
	cHb2 := alCat(xavFpUBytes([]any{72, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gFma), xavFpUBytes([]any{128, 199, 1}, nil), tailRbx)
	cS41Ok := alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gS41), xavFpUBytes([]any{77, 133, 219, 117, 1, 195}, nil), s41Ret)
	cS41Bad := alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gF16), xavFpUBytes([]any{77, 133, 219, 117, 1, 195}, nil), s41Ret)
	c512Ok := alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), g512), xavFpUBytes([]any{77, 133, 219, 117, 1, 195, 98, 242, 245, 40, 64, 194}, nil), vprolqRet)
	c512Bad := alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gFma), xavFpUBytes([]any{77, 133, 219, 117, 1, 195}, nil), vpmullqRet)
	cases := []any{
		[]any{"ptrarith", "xa_init_program", alSym("stub"), cPtra, "code-pointer arithmetic"},
		[]any{"detarith", "xa_init_program", alSym("stub"), cDeta, "code-pointer arithmetic"},
		[]any{"stk", "xa_init_program", alSym("stub"), cStk, "code-pointer"},
		[]any{"pushret", "xa_init_program", alSym("stub"), cPret, "code-pointer pushed to stack"},
		[]any{"detret", "xa_init_program", alSym("stub"), cDret, "code-pointer pushed to stack"},
		[]any{
			"immret",
			"xa_init_program",
			alSym("stub"),
			cIret,
			"code-pointer immediate pushed to stack",
		},
		[]any{
			"fsload",
			"xa_init_program",
			alSym("stub"),
			cFsl,
			"forbidden RIP-relative access to guard flag",
		},
		[]any{
			"gsload",
			"xa_init_program",
			alSym("stub"),
			cGsl,
			"forbidden RIP-relative access to guard flag",
		},
		[]any{
			"fscmp",
			"xa_init_program",
			alSym("stub"),
			cFsc,
			"forbidden RIP-relative access to guard flag",
		},
		[]any{
			"fma-stub",
			"xa_init_program",
			alSym("stub"),
			fmaRet,
			"contains forbidden FMA/F16C instruction",
		},
		[]any{
			"sse41-stub",
			"xa_init_program",
			alSym("stub"),
			s41Ret,
			"contains forbidden FMA/F16C instruction",
		},
		[]any{
			"sse41-roundsd-unguarded",
			"xfn_u",
			alSym("user"),
			s41Ret,
			"unguarded SSE4.1 roundsd instruction",
		},
		[]any{
			"sse41-roundsd-wrong-flag",
			"xfn_u",
			alSym("user"),
			cS41Bad,
			"unguarded SSE4.1 roundsd instruction",
		},
		[]any{"sse41-roundsd-guarded", "xfn_u", alSym("user"), cS41Ok, "GUARDED"},
		[]any{
			"avx512-stub",
			"xa_init_program",
			alSym("stub"),
			vpmullqRet,
			"contains forbidden FMA/F16C instruction",
		},
		[]any{
			"avx512-vpmullq-unguarded",
			"xfn_u",
			alSym("user"),
			vpmullqRet,
			"unguarded AVX-512 EVEX instruction",
		},
		[]any{
			"avx512-vprolq-unguarded",
			"xfn_u",
			alSym("user"),
			vprolqRet,
			"unguarded AVX-512 EVEX instruction",
		},
		[]any{
			"avx512-vpmullq-wrong-flag",
			"xfn_u",
			alSym("user"),
			c512Bad,
			"unguarded AVX-512 EVEX instruction",
		},
		[]any{"avx512-vpmullq-vprolq-guarded", "xfn_u", alSym("user"), c512Ok, "GUARDED"},
		[]any{
			"avx2-vpaddq-unguarded",
			"xfn_u",
			alSym("user"),
			xavFpUBytes([]any{197, 245, 212, 194, 195}, nil),
			"UNGUARDED",
		},
		[]any{
			"avx2-vpxor-unguarded",
			"xfn_u",
			alSym("user"),
			xavFpUBytes([]any{196, 225, 117, 239, 194, 195}, nil),
			"UNGUARDED",
		},
		[]any{
			"avx2-vmovdqu-unguarded",
			"xfn_u",
			alSym("user"),
			xavFpUBytes([]any{196, 225, 126, 111, 193, 195}, nil),
			"UNGUARDED",
		},
		[]any{
			"avx2-vpsubq-unguarded",
			"xfn_u",
			alSym("user"),
			xavFpUBytes([]any{196, 225, 117, 251, 194, 195}, nil),
			"UNGUARDED",
		},
		[]any{
			"avx-vmovq-unguarded",
			"xfn_u",
			alSym("user"),
			xavFpUBytes([]any{196, 225, 249, 110, 192, 195}, nil),
			"UNGUARDED",
		},
		[]any{
			"avx2-vpaddq-guarded",
			"xfn_u",
			alSym("user"),
			alCat(xavFpUBytes([]any{76, 139, 29}, nil), xavFpURel32(alWrap((st + 7)), gFma), xavFpUBytes([]any{77, 133, 219, 117, 1, 195, 197, 245, 212, 194, 195}, nil)),
			"GUARDED",
		},
		[]any{"highbyte", "rt_unit", alSym("rt"), cHb1, "UNGUARDED"},
		[]any{"highbyte2", "rt_unit", alSym("rt"), cHb2, "UNGUARDED"},
	}
	e1 := xavFpURunCases(cases)
	if alEqual(e1, "") {
		return xavFpURunCases(xavFpUCallCases(st, gFma, tgt, fmaRet))
	} else {
		return e1
	}
}

// Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message.
// local
func xavFpURunCases(cs []any) string {
	if (cs == nil) {
		return ""
	} else {
		c := alHead(cs)
		e := xavFpUExpect(nth(0, c), nth(1, c), nth(2, c), nth(3, c), nth(4, c))
		if alEqual(e, "") {
			return xavFpURunCases(alTail(cs))
		} else {
			return e
		}
	}
}

