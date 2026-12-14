// [Alien pure view (go) | 66 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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

// Abort an air-m4b compile on a malformed template table instead of linking wrong code.
func xaAirM4bTmplCorrupt() any {
	panic("Corrupt AIR M4b x86-64 runtime template table (run make templates)")
}

// Map a byte to its 6-bit table value, or 64 when it is not a table character.
func xaAirM4bTmplB64Val(c any) any {
	if ((c >= 65) && (c <= 90)) {
		return alWrap((c - 65))
	} else if ((c >= 97) && (c <= 122)) {
		return alWrap((c - 71))
	} else if ((c >= 48) && (c <= 57)) {
		return alWrap((c + 4))
	} else if (c == 43) {
		return 62
	} else if (c == 47) {
		return 63
	} else {
		return 64
	}
}

// Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes).
func xaAirM4bTmplLut(c any, acc any) any {
	if (c < 0) {
		return bytesConcat(acc)
	} else {
		return xaAirM4bTmplLut(alWrap((c - 1)), alCons(bytesByte(xaAirM4bTmplB64Val(c)), acc))
	}
}

// Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt.
func xaAirM4bTmplCh(lut any, s any, i any) any {
	v := alAt(lut, alAt(s, i))
	if (v > 63) {
		return xaAirM4bTmplCorrupt()
	} else {
		return v
	}
}

// Read the two-character little-endian dictionary or pool index at offset i.
func xaAirM4bTmplIdx(lut any, s any, i any) any {
	return (xaAirM4bTmplCh(lut, s, i) | alWrap(alShl(xaAirM4bTmplCh(lut, s, alWrap((i + 1))), 6)))
}

// Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt.
func xaAirM4bTmplNumLoop(s any, i any, j any, acc any) any {
	if (i >= j) {
		return acc
	} else {
		d := alWrap((alAt(s, i) - 48))
		if ((d >= 0) && (d <= 9)) {
			return xaAirM4bTmplNumLoop(s, alWrap((i + 1)), j, alWrap((alWrap((acc * 10)) + d)))
		} else {
			return xaAirM4bTmplCorrupt()
		}
	}
}

// Parse the non-empty unsigned decimal number occupying [i, j).
func xaAirM4bTmplNum(s any, i any, j any) any {
	if (i < j) {
		return xaAirM4bTmplNumLoop(s, i, j, 0)
	} else {
		return xaAirM4bTmplCorrupt()
	}
}

// Test whether [i, j) holds only decimal digits.
func xaAirM4bTmplDigitsP(s any, i any, j any) any {
	if (i >= j) {
		return true
	} else if alTruthy(func() any {
		c := alAt(s, i)
		return ((c >= 48) && (c <= 57))
	}()) {
		return xaAirM4bTmplDigitsP(s, alWrap((i + 1)), j)
	} else {
		return nil
	}
}

// Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range.
func xaAirM4bTmplInt(s any, i any, j any) any {
	d := func() any { if ((i < j) && (alAt(s, i) == 45)) { return alWrap((i + 1)) }; return i }()
	if ((d < j) && (alWrap((j - d)) <= 19) && alTruthy(xaAirM4bTmplDigitsP(s, d, j))) {
		return alInt(alSub(s, i, j))
	} else {
		return xaAirM4bTmplCorrupt()
	}
}

// Return the end of the space-delimited token starting at i, bounded by the end of its line.
func xaAirM4bTmplTokEnd(s any, i any, end any) any {
	sp := stringFind(s, " ", i)
	if ((sp < 0) || (sp > end)) {
		return end
	} else {
		return sp
	}
}

// Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
// together, since any non-table byte maps to 64 or more.
func xaAirM4bTmplW48(lut any, s any, i any) any {
	v0 := alAt(lut, alAt(s, i))
	v1 := alAt(lut, alAt(s, alWrap((i + 1))))
	v2 := alAt(lut, alAt(s, alWrap((i + 2))))
	v3 := alAt(lut, alAt(s, alWrap((i + 3))))
	v4 := alAt(lut, alAt(s, alWrap((i + 4))))
	v5 := alAt(lut, alAt(s, alWrap((i + 5))))
	v6 := alAt(lut, alAt(s, alWrap((i + 6))))
	v7 := alAt(lut, alAt(s, alWrap((i + 7))))
	if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) > 63) {
		return xaAirM4bTmplCorrupt()
	} else {
		return (v0 | (alWrap(alShl(v1, 6)) | (alWrap(alShl(v2, 12)) | (alWrap(alShl(v3, 18)) | (alWrap(alShl(v4, 24)) | (alWrap(alShl(v5, 30)) | (alWrap(alShl(v6, 36)) | alWrap(alShl(v7, 42)))))))))
	}
}

// Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`.
func xaAirM4bTmplWpart(lut any, s any, i any, j any, shift any, acc any) any {
	if (i >= j) {
		return acc
	} else {
		return xaAirM4bTmplWpart(
			lut,
			s,
			alWrap((i + 1)),
			j,
			alWrap((shift + 6)),
			(acc | alWrap(alShl(xaAirM4bTmplCh(lut, s, i), shift))),
		)
	}
}

// Return the number of bytes held by the code run [i, j).
func xaAirM4bTmplRunLen(i any, j any) any {
	return alShr(alWrap((alWrap((j - i)) * 3)), 2)
}

// Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
// rejecting impossible tail lengths and non-canonical padding bits.
func xaAirM4bTmplRun(lut any, s any, i any, j any, acc any) any {
	if (alWrap((i + 8)) <= j) {
		return xaAirM4bTmplRun(
			lut,
			s,
			alWrap((i + 8)),
			j,
			alCons((432345564227567616 | xaAirM4bTmplW48(lut, s, i)), acc),
		)
	} else {
		nc := alWrap((j - i))
		if (nc == 0) {
			return acc
		} else {
			nb := alShr(alWrap((nc * 3)), 2)
			w := xaAirM4bTmplWpart(lut, s, i, j, 0, 0)
			if ((nb == alShr(alWrap((alWrap((nc - 1)) * 3)), 2)) || (w >= alWrap(alShl(1, alWrap((nb * 8)))))) {
				return xaAirM4bTmplCorrupt()
			} else {
				return alCons((alWrap(alShl(nb, 56)) | w), acc)
			}
		}
	}
}

// Decode the table characters [i, j) into a byte string.
func xaAirM4bTmplBytes(lut any, s any, i any, j any) any {
	return xaChunksToBytes(reverse(xaAirM4bTmplRun(lut, s, i, j, nil)))
}

// Collect the space-separated words of [i, end) in order.
func xaAirM4bTmplWords(s any, i any, end any, acc any) any {
	if (i >= end) {
		return reverse(acc)
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		return xaAirM4bTmplWords(s, alWrap((j + 1)), end, alCons(alSub(s, i, j), acc))
	}
}

// Decode reusable pool pieces once before workers link records, storing packed words in forward order.
func xaAirM4bTmplPieces(lut any, s any, i any, end any, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		words := reverse(xaAirM4bTmplRun(lut, s, i, j, nil))
		return xaAirM4bTmplPieces(
			lut,
			s,
			alWrap((j + 1)),
			end,
			alCons(alCons(xaAirM4bTmplRunLen(i, j), words), acc),
		)
	}
}

// Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
// shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
func xaAirM4bTmplRecords(lut any, s any, i any, n any, dict any, shard any, acc any, acc2 any) any {
	if (i >= n) {
		return alCons(acc, acc2)
	} else {
		eol := stringFind(s, "\n", i)
		o2 := (alAt(s, i) == 42)
		st := func() any { if alTruthy(o2) { return alWrap((i + 1)) }; return i }()
		if (eol < alWrap((st + 3))) {
			return xaAirM4bTmplCorrupt()
		} else {
			name := alAt(dict, xaAirM4bTmplIdx(lut, s, st))
			start := alWrap((alWrap(alShl(st, 4)) + shard))
			if alTruthy(o2) {
				return xaAirM4bTmplRecords(lut, s, alWrap((eol + 1)), n, dict, shard, acc, xaSbPut(name, start, acc2))
			} else {
				return xaAirM4bTmplRecords(lut, s, alWrap((eol + 1)), n, dict, shard, xaSbPut(name, start, acc), acc2)
			}
		}
	}
}

// Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing.
func xaAirM4bTmplMaxShards() any {
	return 16
}

// Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there.
func xaAirM4bTmplLinkAt(s any, i any, n any) any {
	if ((i < n) && (alAt(s, i) == 61)) {
		return i
	} else {
		return -1
	}
}

// Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
// emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
func xaAirM4bTmplReadFpre(text any, i any, n any, p any) any {
	if ((i >= n) || (!(alTruthy(stringEqAt(text, i, "(fpre "))))) {
		return alCons(i, p)
	} else {
		start := alWrap((i + 6))
		e := stringFind(text, " ", start)
		eol := stringFind(text, "\n", start)
		name := func() any { if (e > start) { return alSub(text, start, e) }; return "" }()
		if (alEqual(name, "") ||
			(!(eol == alWrap((e + 10)))) ||
			(!(alTruthy(stringEqAt(text, e, " avx2-fma)")))) ||
			alTruthy(xaSbGetVal(name, p))) {
			return xaAirM4bTmplCorrupt()
		} else {
			return xaAirM4bTmplReadFpre(text, alWrap((eol + 1)), n, xaSbPut(name, true, p))
		}
	}
}

// Parse the shard sub-index and extend the shared record and feature-precondition name maps.
func xaAirM4bTmplShard(lut any, text any, shard any, o1 any, o2 any, fpre any) any {
	n := alLen(text)
	if (n == 0) {
		return []any{[]any{text, []any{}, []any{}, -1}, o1, o2, fpre}
	} else {
		e1 := stringFind(text, "\n", 0)
		e2 := func() any { if (e1 < 0) { return -1 }; return stringFind(text, "\n", alWrap((e1 + 1))) }()
		if ((e2 < 0) || (!(alAt(text, alWrap((n - 1))) == 10))) {
			return xaAirM4bTmplCorrupt()
		} else {
			lk := xaAirM4bTmplLinkAt(text, alWrap((e2 + 1)), n)
			r0 := func() any { if (lk < 0) { return alWrap((e2 + 1)) }; return alWrap((stringFind(text, "\n", lk) + 1)) }()
			dict := xaAirListToVec(xaAirM4bTmplWords(text, 0, e1, nil))
			features := xaAirM4bTmplReadFpre(text, r0, n, fpre)
			recs := xaAirM4bTmplRecords(lut, text, alHead(features), n, dict, shard, o1, o2)
			return []any{
				[]any{text, dict, xaAirM4bTmplPieces(lut, text, alWrap((e1 + 1)), e2, nil), lk},
				alHead(recs),
				alTail(recs),
				alTail(features),
			}
		}
	}
}

// Parse the shard tables in order, numbering them exactly as the record starts encode them.
func xaAirM4bTmplIndexLoop(lut any, texts any, shard any, subs any, o1 any, o2 any, fpre any) any {
	if (texts == nil) {
		return []any{xaAirListToVec(reverse(subs)), nil, nil, o1, lut, o2, fpre}
	} else if (shard >= xaAirM4bTmplMaxShards()) {
		return xaAirM4bTmplCorrupt()
	} else {
		r := xaAirM4bTmplShard(lut, alHead(texts), shard, o1, o2, fpre)
		return xaAirM4bTmplIndexLoop(
			lut,
			alTail(texts),
			alWrap((shard + 1)),
			alCons(alHead(r), subs),
			nth(1, r),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
// result. Empty shards have no records, so their routines compile live.
func xaAirM4bTmplIndex(texts any) any {
	return xaAirM4bTmplIndexLoop(
		xaAirM4bTmplLut(255, nil),
		texts,
		0,
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
}

// Expose shard feature metadata for whole-runtime equality checks.
func xaAirM4bTmplFpreTable(index any) any {
	return alAt(index, 6)
}

// Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries.
func xaAirM4bTmplFpreOnly(texts any, p any) any {
	if (texts == nil) {
		return p
	} else {
		s := alHead(texts)
		n := alLen(s)
		e1 := func() any { if (n > 0) { return stringFind(s, "\n", 0) }; return -1 }()
		e2 := func() any { if (e1 >= 0) { return stringFind(s, "\n", alWrap((e1 + 1))) }; return -1 }()
		lk := func() any { if (e2 >= 0) { return xaAirM4bTmplLinkAt(s, alWrap((e2 + 1)), n) }; return -1 }()
		r0 := func() any { if (lk >= 0) { return alWrap((stringFind(s, "\n", lk) + 1)) }; return alWrap((e2 + 1)) }()
		next := func() any { if (e2 >= 0) { return alTail(xaAirM4bTmplReadFpre(s, r0, n, p)) }; return p }()
		return xaAirM4bTmplFpreOnly(alTail(texts), next)
	}
}

// True when the shard records a computed AVX2/FMA precondition for this routine.
func xaAirM4bTmplFpreP(index any, name any) any {
	return xaSbHasP(name, xaAirM4bTmplFpreTable(index))
}

// Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
// compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
func xaAirM4bTmplFind(index any, name any, mod any) any {
	o1 := xaSbGetVal(name, alAt(index, 3))
	if ((!(o1 == nil)) && alTruthy(xaCmodO2P(mod))) {
		o2 := xaSbGetVal(name, alAt(index, 5))
		if (o2 == nil) {
			return o1
		} else {
			return o2
		}
	} else {
		return o1
	}
}

// Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive.
func xaAirM4bTmplAlignOpP(op any) any {
	id := func() any { if numberp(op) { return op }; return xaOpId(op) }()
	return ((id == 50) || (id == 51))
}

// Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
// Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
// local
func xaAirM4bTmplAlignKindLoop(ir any, best any) any {
	if (ir == nil) {
		return best
	} else if (numberp(alHead(alHead(ir))) && (alHead(alHead(ir)) == 267)) {
		return 64
	} else if (numberp(alHead(alHead(ir))) && (alHead(alHead(ir)) == 191)) {
		return xaAirM4bTmplAlignKindLoop(
			alTail(ir),
			func() any { if (best < 32) { return 32 }; return best }(),
		)
	} else if alTruthy(xaAirM4bTmplAlignOpP(alHead(alHead(ir)))) {
		return xaAirM4bTmplAlignKindLoop(
			alTail(ir),
			func() any { if (best < 16) { return 16 }; return best }(),
		)
	} else {
		return xaAirM4bTmplAlignKindLoop(alTail(ir), best)
	}
}

// Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191).
func xaAirM4bTmplAlignKind(ir any) any {
	return xaAirM4bTmplAlignKindLoop(ir, 0)
}

// Backward-compatible predicate: true when the routine holds any alignment directive.
func xaAirM4bTmplAlignP(ir any) any {
	return (xaAirM4bTmplAlignKind(ir) > 0)
}

// Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0).
func xaAirM4bRtAlignPad(kind any, mod any, pos any) any {
	if (kind == 66) {
		return xaAlign32Pad(pos)
	} else if (kind == 65) {
		if alTruthy(xaCmodO2P(mod)) {
			return xaAlign32Pad(pos)
		} else {
			return (alWrap((16 - (pos & 15))) & 15)
		}
	} else if (kind == 85) {
		return 0
	} else {
		return xaAirM4bTmplCorrupt()
	}
}

// Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier.
func xaAirM4bTmplAlignAk(sst any, ak any, mod any) any {
	pos := alHead(sst)
	pad := func() any {
		if (ak == 64) {
			return xaAlign64Pad(pos)
		} else if (ak == 32) {
			return xaAlign32Pad(pos)
		} else if (ak == 16) {
			if alTruthy(xaCmodO2P(mod)) {
				return xaAlign32Pad(pos)
			} else {
				return (alWrap((16 - (pos & 15))) & 15)
			}
		} else {
			return 0
		}
	}()
	if (pad == 0) {
		return sst
	} else {
		return []any{alWrap((pos + pad)), nth(1, sst), xaPushNopsRaw(pad, nth(2, sst))}
	}
}

// Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary.
func xaAirM4bTmplAlign(sst any) any {
	pos := alHead(sst)
	pad := xaAlign32Pad(pos)
	if (pad == 0) {
		return sst
	} else {
		return []any{alWrap((pos + pad)), nth(1, sst), xaPushNopsRaw(pad, nth(2, sst))}
	}
}

// Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
// Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
func xaAirM4bCmodSetId(mod any, nid any) any {
	r1 := alTail(mod)
	return alCons(alHead(mod), alCons(alHead(r1), alCons(nid, alTail(alTail(r1)))))
}

// $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
// Returns (label-prefix id mod) for the label the event names.
func xaAirM4bTmplEvent(lut any, s any, c any, colon any, j any, dict any, mod any) any {
	if (c == 36) {
		r := xaCmodInternStr(xaAirM4bTmplBytes(lut, s, alWrap((colon + 1)), j), mod)
		return []any{"xstr_", alHead(r), alTail(r)}
	} else if (c == 39) {
		r := xaCmodAddQuote(f64(alSub(s, alWrap((colon + 1)), j)), mod)
		return []any{"xq_", alHead(r), alTail(r)}
	} else if (alWrap((j - colon)) == 3) {
		r := xaCmodNextId(mod)
		return []any{alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((colon + 1)))), alHead(r), alTail(r)}
	} else {
		return xaAirM4bTmplCorrupt()
	}
}

// Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
// other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
// for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
func xaAirM4bTmplEvents(lut any, s any, i any, end any, dict any, nextId any, mod any, labels any) any {
	c := func() any { if (i < end) { return alAt(s, i) }; return 0 }()
	if (!((c == 36) || (c == 39) || (c == 38))) {
		return []any{i, mod, labels, nextId}
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		colon := stringFind(s, ":", i)
		id := func() any { if ((colon < 0) || (colon > j)) { return -1 }; return xaAirM4bTmplNum(s, alWrap((i + 1)), colon) }()
		if (id < nextId) {
			return xaAirM4bTmplCorrupt()
		} else {
			ev := xaAirM4bTmplEvent(
				lut,
				s,
				c,
				colon,
				j,
				dict,
				xaAirM4bCmodSetId(mod, alWrap((xaCmodXcmid(mod) + alWrap((id - nextId))))),
			)
			pfx := alHead(ev)
			m1 := nth(2, ev)
			return xaAirM4bTmplEvents(
				lut,
				s,
				alWrap((j + 1)),
				end,
				dict,
				alWrap((id + 1)),
				m1,
				xaSbPut(alCat(pfx, alStr(id)), xaObjSym(pfx, nth(1, ev), m1), labels),
			)
		}
	}
}

// Map a dictionary label through an event label map.
func xaAirM4bTmplLabel(dict any, k any, labels any) any {
	g := alAt(dict, k)
	hit := xaSbGetVal(g, labels)
	if (hit == nil) {
		return g
	} else {
		return hit
	}
}

// Collect a record's builtin-closure labels in order. Returns (i . labels).
func xaAirM4bTmplBclos(lut any, s any, i any, end any, dict any, acc any) any {
	if ((i >= end) || (!(alAt(s, i) == 37))) {
		return alCons(i, reverse(acc))
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		if (alWrap((j - i)) == 3) {
			return xaAirM4bTmplBclos(
				lut,
				s,
				alWrap((j + 1)),
				end,
				dict,
				alCons(alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 1)))), acc),
			)
		} else {
			return xaAirM4bTmplCorrupt()
		}
	}
}

// Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
// definition list in the same order as a live worker. Returns (i labels defs).
func xaAirM4bTmplDefs(lut any, s any, i any, end any, dict any, labels any, pos any, gtbl any, sdefs any) any {
	if ((i >= end) || (!(alAt(s, i) == 33))) {
		return []any{i, gtbl, sdefs}
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		label := xaAirM4bTmplLabel(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 1))), labels)
		addr := alWrap((pos + xaAirM4bTmplNum(s, alWrap((i + 3)), j)))
		return xaAirM4bTmplDefs(
			lut,
			s,
			alWrap((j + 1)),
			end,
			dict,
			labels,
			pos,
			xaLblPut(label, addr, gtbl),
			alCons(alCons(label, addr), sdefs),
		)
	}
}

// Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends.
func xaAirM4bTmplDataIns(lut any, s any, i any, j any, dict any, labels any) any {
	k := func() any { if (alWrap((i + 1)) < j) { return alAt(s, alWrap((i + 1))) }; return 0 }()
	if ((k == 65) && (j == alWrap((i + 2)))) {
		return []any{50}
	} else if ((k == 76) && (j == alWrap((i + 4)))) {
		return []any{0, xaAirM4bTmplLabel(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 2))), labels)}
	} else if ((k == 82) && (j == alWrap((i + 4)))) {
		return []any{47, xaAirM4bTmplLabel(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 2))), labels)}
	} else if (k == 78) {
		return []any{46, xaAirM4bTmplInt(s, alWrap((i + 2)), j)}
	} else if (k == 83) {
		return []any{48, xaAirM4bTmplBytes(lut, s, alWrap((i + 2)), j)}
	} else if (k == 90) {
		return []any{49, xaAirM4bTmplNum(s, alWrap((i + 2)), j)}
	} else {
		return xaAirM4bTmplCorrupt()
	}
}

// Append a record's static data items to the module in order, as the live compile does. Returns (i . mod).
func xaAirM4bTmplData(lut any, s any, i any, end any, dict any, labels any, mod any) any {
	if ((i >= end) || (!(alAt(s, i) == 46))) {
		return alCons(i, mod)
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		return xaAirM4bTmplData(
			lut,
			s,
			alWrap((j + 1)),
			end,
			dict,
			labels,
			xaCmodEmitData(xaAirM4bTmplDataIns(lut, s, i, j, dict, labels), mod),
		)
	}
}

// Locate the end of the optional dependency token at record offset i.
func xaAirM4bTmplSkipDeps(s any, i any, end any) any {
	if ((i < end) && (alAt(s, i) == 94)) {
		return alWrap((xaAirM4bTmplTokEnd(s, i, end) + 1))
	} else {
		return i
	}
}

// Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
// scanning the rest of a long record line.
func xaAirM4bTmplTokEndNl(s any, i any) any {
	c := alAt(s, i)
	if ((c == 32) || (c == 10)) {
		return i
	} else {
		return xaAirM4bTmplTokEndNl(s, alWrap((i + 1)))
	}
}

// Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices.
func xaAirM4bTmplPushDeps(lut any, dict any, s any, i any, end any, wl any) any {
	if (i == end) {
		return wl
	} else if (alWrap((i + 2)) > end) {
		return xaAirM4bTmplCorrupt()
	} else {
		return xaAirM4bTmplPushDeps(
			lut,
			dict,
			s,
			alWrap((i + 2)),
			end,
			alCons(alAt(dict, xaAirM4bTmplIdx(lut, s, i)), wl),
		)
	}
}

// Read a routine's target-specific dependency prefix without decoding code, data, or events.
// A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
func xaAirM4bTmplDeps(index any, name any, wl any) any {
	start := func() any { if (index == nil) { return nil }; return xaSbGetVal(name, alAt(index, 3)) }()
	if (start == nil) {
		return nil
	} else {
		return xaAirM4bTmplStartDeps(index, start, wl)
	}
}

// Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix.
func xaAirM4bTmplStartDeps(index any, start any, wl any) any {
	sub := alAt(alAt(index, 0), (start & 15))
	s := alAt(sub, 0)
	h := xaAirM4bTmplTokEndNl(s, alWrap((alShr(start, 4) + 3)))
	if ((alAt(s, h) == 32) && (alAt(s, alWrap((h + 1))) == 94)) {
		return alCons(true, xaAirM4bTmplPushDeps(
			alAt(index, 4),
			alAt(sub, 1),
			s,
			alWrap((h + 2)),
			xaAirM4bTmplTokEndNl(s, alWrap((h + 1))),
			wl,
		))
	} else {
		return nil
	}
}

// Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
// alias -> routine map acc.
func xaAirM4bTmplLinkAliases(lut any, dict any, s any, i any, acc any) any {
	if (alAt(s, i) == 10) {
		return acc
	} else {
		j := xaAirM4bTmplTokEndNl(s, alWrap((i + 1)))
		if ((alWrap((j - i)) == 6) && (alAt(s, alWrap((i + 1))) == 126)) {
			return xaAirM4bTmplLinkAliases(
				lut,
				dict,
				s,
				j,
				xaSbPut(
					alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 4)))),
					alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 2)))),
					acc,
				),
			)
		} else {
			return xaAirM4bTmplCorrupt()
		}
	}
}

// Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
// shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
func xaAirM4bTmplLinkInfo(index any, k any, names any, als any) any {
	subs := alAt(index, 0)
	if (k >= alLen(subs)) {
		return alCons(names, als)
	} else {
		sub := alAt(subs, k)
		lk := func() any { if (alLen(sub) > 3) { return alAt(sub, 3) }; return -1 }()
		if (lk < 0) {
			return nil
		} else {
			s := alAt(sub, 0)
			e := xaAirM4bTmplTokEndNl(s, alWrap((lk + 1)))
			return xaAirM4bTmplLinkInfo(
				index,
				alWrap((k + 1)),
				xaAirM4bTmplPushDeps(alAt(index, 4), alAt(sub, 1), s, alWrap((lk + 1)), e, names),
				xaAirM4bTmplLinkAliases(alAt(index, 4), alAt(sub, 1), s, e, als),
			)
		}
	}
}

// Fail back to live runtime lowering until all alternatives are represented in the template shards.
// local
func xaAirM4bTmplHaveJitAltsP(alts any, recs any) any {
	return alOr(
		(alts == nil),
		func() any {
			return alAnd(
				xaSbHasP(cdar(alts), recs),
				func() any {
					return xaAirM4bTmplHaveJitAltsP(alTail(alts), recs)
				},
			)
		},
	)
}

// Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards.
func xaAirM4bTmplStandaloneLinkInfoAlts(index any, alts any) any {
	li := xaAirM4bTmplLinkInfo(index, 0, nil, map[any]any{})
	recs := alAt(index, 3)
	if (li == nil) {
		return nil
	} else if (alts == nil) {
		return []any{alHead(li), alTail(li), recs}
	} else if alTruthy(xaAirM4bTmplHaveJitAltsP(alts, recs)) {
		link := xaAirRtStandaloneJitAliases(alts, recs, alTail(li))
		return []any{alHead(li), alTail(link), alHead(link)}
	} else {
		return nil
	}
}

// Return (routine-names aliases records), optionally binding the compact static alternatives.
func xaAirM4bTmplStandaloneLinkInfo(index any, compactP any) any {
	return xaAirM4bTmplStandaloneLinkInfoAlts(
		index,
		func() any { if alTruthy(compactP) { return xaAirRtStandaloneJitAlts() }; return nil }(),
	)
}

// Emit original runtime entry labels for the alternatives reached by the standalone dependency walk.
func xaAirM4bStandaloneJitStubs(alts any, rtNames any, acc any) any {
	if (alts == nil) {
		return acc
	} else {
		edge := alHead(alts)
		a := func() any { if alTruthy(xaSbHasP(alTail(edge), rtNames)) { return xaAsm(acc, label(alHead(edge)), jmp(alTail(edge))) }; return acc }()
		return xaAirM4bStandaloneJitStubs(alTail(alts), rtNames, a)
	}
}

// Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc.
func xaAirM4bTmplErrRoots(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirM4bTmplErrRoots(
			alTail(names),
			func() any { if alTruthy(stringEqAt(alHead(names), 0, "rt_err_")) { return alCons(alHead(names), acc) }; return acc }(),
		)
	}
}

// Raw runtime reachability from template dependency prefixes alone, reaching the same set as
// xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
// its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
// other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
func xaAirM4bTmplReach(wl any, visited any, recs any, als any, bcloTbl any, index any) any {
	if (wl == nil) {
		return visited
	} else {
		sym := alHead(wl)
		rest := alTail(wl)
		if ((!stringp(sym)) || alTruthy(xaSbHasP(sym, visited))) {
			return xaAirM4bTmplReach(rest, visited, recs, als, bcloTbl, index)
		} else {
			start0 := xaSbGetVal(sym, recs)
			canon := func() any { if (start0 == nil) { return xaSbGetVal(sym, als) }; return nil }()
			key := func() any { if (canon == nil) { return sym }; return canon }()
			start := func() any { if (canon == nil) { return start0 }; return xaSbGetVal(canon, recs) }()
			if ((!(canon == nil)) && alTruthy(xaSbHasP(key, visited))) {
				return xaAirM4bTmplReach(rest, visited, recs, als, bcloTbl, index)
			} else if (start == nil) {
				clo := func() any { if alTruthy(stringEqAt(key, 0, "rt_clo_")) { return xaSbGetVal(key, bcloTbl) }; return nil }()
				rest1 := func() any { if (clo == nil) { return xaAirRtTrampDeps(key, rest) }; return alCons(alHead(clo), rest) }()
				return xaAirM4bTmplReach(rest1, xaSbPut(key, true, visited), recs, als, bcloTbl, index)
			} else {
				deps := xaAirM4bTmplStartDeps(index, start, rest)
				if (deps == nil) {
					return nil
				} else {
					return xaAirM4bTmplReach(alTail(deps), xaSbPut(key, true, visited), recs, als, bcloTbl, index)
				}
			}
		}
	}
}

// Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
// routine has no -O1 record, so it would have to be lowered live from its raw form.
func xaAirM4bTmplKept(rnames any, visited any, recs any, acc any) any {
	if (rnames == nil) {
		return acc
	} else if (!(alTruthy(xaSbHasP(alHead(rnames), visited)))) {
		return xaAirM4bTmplKept(alTail(rnames), visited, recs, acc)
	} else if alTruthy(xaSbHasP(alHead(rnames), recs)) {
		return xaAirM4bTmplKept(alTail(rnames), visited, recs, alCons(alHead(rnames), acc))
	} else {
		return nil
	}
}

// Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
// and pool of the record's own shard sub-index. Returns (pos . acc).
func xaAirM4bTmplCode(lut any, s any, i any, end any, sub any, pos any, labels any, acc any) any {
	if (i >= end) {
		return alCons(pos, acc)
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		c := alAt(s, i)
		if (c == 64) {
			if (alWrap((j - i)) == 3) {
				label := xaAirM4bTmplLabel(alAt(sub, 1), xaAirM4bTmplIdx(lut, s, alWrap((i + 1))), labels)
				next := alWrap((pos + 4))
				return xaAirM4bTmplCode(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sub,
					next,
					labels,
					alCons(alCons(label, next), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else if (c == 35) {
			if (alWrap((j - i)) == 3) {
				piece := alAt(alAt(sub, 2), xaAirM4bTmplIdx(lut, s, alWrap((i + 1))))
				return xaAirM4bTmplCode(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sub,
					alWrap((pos + alHead(piece))),
					labels,
					xaRevPrepend(alTail(piece), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else {
			return xaAirM4bTmplCode(
				lut,
				s,
				alWrap((j + 1)),
				end,
				sub,
				alWrap((pos + xaAirM4bTmplRunLen(i, j))),
				labels,
				xaAirM4bTmplRun(lut, s, i, j, acc),
			)
		}
	}
}

// Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
// interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
// `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
func xaAirM4bTmplLink(index any, start any, mod any, sst any, sdefs any) any {
	sub := alAt(alAt(index, 0), (start & 15))
	s := alAt(sub, 0)
	dict := alAt(sub, 1)
	lut := alAt(index, 4)
	off := alShr(start, 4)
	end := stringFind(s, "\n", off)
	h := alWrap((off + 3))
	hend := xaAirM4bTmplTokEnd(s, h, end)
	kind := alAt(s, h)
	ev := xaAirM4bTmplEvents(
		lut,
		s,
		xaAirM4bTmplSkipDeps(s, alWrap((hend + 1)), end),
		end,
		dict,
		1,
		mod,
		nil,
	)
	labels := nth(2, ev)
	bc := xaAirM4bTmplBclos(lut, s, alHead(ev), end, dict, nil)
	sst1 := xaAirM4bTmplAlignAk(
		sst,
		func() any {
			if (kind == 66) {
				return 32
			} else if (kind == 65) {
				return 16
			} else if (kind == 85) {
				return 0
			} else {
				return xaAirM4bTmplCorrupt()
			}
		}(),
		mod,
	)
	pos := alHead(sst1)
	df := xaAirM4bTmplDefs(lut, s, alHead(bc), end, dict, labels, pos, nth(1, sst1), sdefs)
	dt := xaAirM4bTmplData(lut, s, alHead(df), end, dict, labels, nth(1, ev))
	code := xaAirM4bTmplCode(lut, s, alHead(dt), end, sub, pos, labels, nth(2, sst1))
	m1 := alTail(dt)
	gap := alWrap((xaAirM4bTmplNum(s, alWrap((h + 1)), hend) - nth(3, ev)))
	if (gap < 0) {
		return xaAirM4bTmplCorrupt()
	} else {
		return []any{
			xaAirM4bCmodSetId(m1, alWrap((xaCmodXcmid(m1) + gap))),
			[]any{alHead(code), nth(1, df), alTail(code)},
			nth(2, df),
			alTail(bc),
		}
	}
}

// Return every generated shard table in the order the packed record starts number them: one shard per portable
// runtime source module, so a regeneration rewrites only the shards whose routines changed.
func xaAirM4bTmplTexts() any {
	return []any{
		xaAirM4bTmplTextCore(),
		xaAirM4bTmplTextNum(),
		xaAirM4bTmplTextData(),
		xaAirM4bTmplTextSys(),
		xaAirM4bTmplTextSb(),
		xaAirM4bTmplTextPar(),
		xaAirM4bTmplTextPal(),
	}
}

// Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live.
func xaAirM4bTmplAnyTextP(texts any) any {
	if (texts == nil) {
		return nil
	} else if (alLen(alHead(texts)) > 0) {
		return true
	} else {
		return xaAirM4bTmplAnyTextP(alTail(texts))
	}
}

// Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime.
func xaAirM4bTmplHaveP() any {
	return xaAirM4bTmplAnyTextP(xaAirM4bTmplTexts())
}

// An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
// immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
// Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
// JIT/sandbox capability still takes the full-runtime path.
func xaAirM4bFullRuntimeRefP(ref any) any {
	return alAnd(
		xaAirRtJitRefP(ref),
		func() any {
			return ((!(alEqual(ref, "rt_b_xa_jit_call"))) && (!(alEqual(ref, "rt_clo_xa_jit_call"))))
		},
	)
}

// Detect runtime references that require the reflective export table, not just a JIT-related name.
func xaAirM4bAnyFullRuntimeRefP(refs any) any {
	if (refs == nil) {
		return nil
	} else if alTruthy(xaAirM4bFullRuntimeRefP(alHead(refs))) {
		return true
	} else {
		return xaAirM4bAnyFullRuntimeRefP(alTail(refs))
	}
}

// Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks.
func xaAirM4bModUsesJitP(lmod any, bclos any) any {
	return alOr(
		xaAirRtAnyJitFnP(xaAirModFuncs(lmod)),
		func() any {
			return alOr(
				xaAirM4bAnyFullRuntimeRefP(xaAirRtShakeScanModFns(xaAirModFuncs(lmod), nil)),
				func() any {
					return xaAirM4bAnyFullRuntimeRefP(bclos)
				},
			)
		},
	)
}

// Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
// A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
func xaAirM4bUnbackedJitRoots(refs any, bclos any, roots any, compactP any) any {
	if (alTruthy(xaAirRtM4bStrInP("rt_b_xa_jit_call", refs)) ||
		alTruthy(xaAirRtM4bStrInP("rt_clo_xa_jit_call", bclos))) {
		return alCons("rt_w2s_jit_cli_exec", func() any { if alTruthy(compactP) { return roots }; return alCons("rt_w2s_jit_cli_cleanup", roots) }())
	} else {
		return roots
	}
}

