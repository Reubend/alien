// [Alien pure view (go) | 16 fns, 2 structs | 0 effectful]
package acr_huff

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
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

// module acr_huff

// export: hufftable, make-hufftable, hufftable-codes, hufftable-lens, hufftable-left, hufftable-right, hufftable-syms, acr-huff-build-table, acr-huff-encode-with, acr-huff-encode, acr-huff-decode-range-with, acr-huff-decode-limit, acr-huff-decode

// import result as res

// Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie.
type HuffTable struct {
	Codes []int64
	Lens []int64
	Left []int64
	Right []int64
	Syms []int64
}

func makeHufftable(codes []int64, lens []int64, left []int64, right []int64, syms []int64) HuffTable {
	return HuffTable{Codes: codes, Lens: lens, Left: left, Right: right, Syms: syms}
}

// Mutable-style accumulator record passed while building the 520-node Huffman decode trie.
type HuffTrieAcc struct {
	Left []int64
	Right []int64
	Syms []int64
	Alloc int64
}

func makeHufftrieacc(left []int64, right []int64, syms []int64, alloc int64) HuffTrieAcc {
	return HuffTrieAcc{Left: left, Right: right, Syms: syms, Alloc: alloc}
}

// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
// local
func huffBitlensVec() []int64 {
	return []any{
		13,
		23,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		24,
		30,
		28,
		28,
		30,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		30,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		28,
		6,
		10,
		10,
		12,
		13,
		6,
		8,
		11,
		10,
		10,
		8,
		11,
		8,
		6,
		6,
		6,
		5,
		5,
		5,
		6,
		6,
		6,
		6,
		6,
		6,
		6,
		7,
		8,
		15,
		6,
		12,
		10,
		13,
		6,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		7,
		8,
		7,
		8,
		13,
		19,
		13,
		14,
		6,
		15,
		5,
		6,
		5,
		6,
		5,
		6,
		6,
		6,
		5,
		7,
		7,
		6,
		6,
		6,
		5,
		6,
		7,
		6,
		5,
		5,
		6,
		7,
		7,
		7,
		7,
		7,
		15,
		11,
		14,
		13,
		28,
		20,
		22,
		20,
		20,
		22,
		22,
		22,
		23,
		22,
		23,
		23,
		23,
		23,
		23,
		24,
		23,
		24,
		24,
		22,
		23,
		24,
		23,
		23,
		23,
		23,
		21,
		22,
		23,
		22,
		23,
		23,
		24,
		22,
		21,
		20,
		22,
		22,
		23,
		23,
		21,
		23,
		22,
		22,
		24,
		21,
		22,
		23,
		23,
		21,
		21,
		22,
		21,
		23,
		22,
		23,
		23,
		20,
		22,
		22,
		22,
		23,
		22,
		22,
		23,
		26,
		26,
		20,
		19,
		22,
		23,
		22,
		25,
		26,
		26,
		26,
		27,
		27,
		26,
		24,
		25,
		19,
		21,
		26,
		27,
		27,
		26,
		27,
		24,
		21,
		21,
		26,
		26,
		28,
		27,
		27,
		27,
		20,
		24,
		20,
		21,
		22,
		21,
		21,
		23,
		22,
		22,
		25,
		25,
		24,
		24,
		26,
		23,
		26,
		27,
		26,
		26,
		27,
		27,
		27,
		27,
		27,
		28,
		27,
		27,
		27,
		27,
		27,
		26,
		30,
	}
}

// Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
// local
func swapU32(w int64) int64 {
	return ((alWrap(alShl((w & 255), 24)) | alWrap(alShl((alShr(w, 8) & 255), 16))) | (alWrap(alShl((alShr(w, 16) & 255), 8)) | (alShr(w, 24) & 255)))
}

// Encode an unsigned 32-bit word as 4 big-endian bytes.
// local
func u32Be(w int64) string {
	return bytesU32(swapU32(w))
}

// Count how many Huffman symbols occupy each bit length 1..30.
// local
func huffCountLens(lens []int64, i int64, counts []int64) []int64 {
	if (i >= 257) {
		return counts
	} else {
		bl := alAt(lens, i)
		c1 := i64VecSet(counts, bl, alWrap((alVecRef(counts, bl) + 1)))
		return huffCountLens(lens, alWrap((i + 1)), c1)
	}
}

// Compute the starting canonical Huffman codeword for each bit length 1..30.
// local
func huffNextCodes(counts []int64, bl int64, code int64, nextC []int64) []int64 {
	if (bl > 30) {
		return nextC
	} else {
		nc := alWrap(alShl(alWrap((code + alVecRef(counts, alWrap((bl - 1))))), 1))
		nextC1 := i64VecSet(nextC, bl, nc)
		return huffNextCodes(counts, alWrap((bl + 1)), nc, nextC1)
	}
}

// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
// local
func huffAssignCodes(lens []int64, nextC []int64, i int64, codes []int64) []int64 {
	if (i >= 257) {
		return codes
	} else {
		bl := alAt(lens, i)
		c := alVecRef(nextC, bl)
		codes1 := i64VecSet(codes, i, c)
		nextC1 := i64VecSet(nextC, bl, alWrap((c + 1)))
		return huffAssignCodes(lens, nextC1, alWrap((i + 1)), codes1)
	}
}

// Insert one symbol codeword into the binary Huffman decode trie.
// local
func huffTrieInsertBits(left []int64, right []int64, syms []int64, node int64, code int64, bitIdx int64, sym int64, alloc int64) HuffTrieAcc {
	if (bitIdx < 0) {
		return makeHufftrieacc(left, right, i64VecSet(syms, node, sym), alloc)
	} else {
		b := (alShr(code, bitIdx) & 1)
		child := func() any { if (b == 0) { return alVecRef(left, node) }; return alVecRef(right, node) }()
		if (child >= 0) {
			return huffTrieInsertBits(left, right, syms, child, code, alWrap((bitIdx - 1)), sym, alloc)
		} else {
			nn := alloc
			if (b == 0) {
				return huffTrieInsertBits(
					i64VecSet(left, node, nn),
					right,
					syms,
					nn,
					code,
					alWrap((bitIdx - 1)),
					sym,
					alWrap((alloc + 1)),
				)
			} else {
				return huffTrieInsertBits(
					left,
					i64VecSet(right, node, nn),
					syms,
					nn,
					code,
					alWrap((bitIdx - 1)),
					sym,
					alWrap((alloc + 1)),
				)
			}
		}
	}
}

// Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols.
// local
func huffTrieBuild(codes []int64, lens []int64, left []int64, right []int64, syms []int64, i int64, alloc int64) HuffTrieAcc {
	if (i >= 257) {
		return makeHufftrieacc(left, right, syms, alloc)
	} else {
		acc1 := huffTrieInsertBits(
			left,
			right,
			syms,
			0,
			alVecRef(codes, i),
			alWrap((alAt(lens, i) - 1)),
			i,
			alloc,
		)
		return huffTrieBuild(
			codes,
			lens,
			hufftrieaccLeft(acc1),
			hufftrieaccRight(acc1),
			hufftrieaccSyms(acc1),
			alWrap((i + 1)),
			hufftrieaccAlloc(acc1),
		)
	}
}

// Build the complete RFC 7541 Appendix B Huffman encode/decode table.
func acrHuffBuildTable() HuffTable {
	lens := huffBitlensVec()
	counts := huffCountLens(lens, 0, i64VecMake(32, 0))
	nextC := huffNextCodes(counts, 1, 0, i64VecMake(32, 0))
	codes := huffAssignCodes(lens, nextC, 0, i64VecMake(257, 0))
	tacc := huffTrieBuild(codes, lens, i64VecMake(520, -1), i64VecMake(520, -1), i64VecMake(520, -1), 0, 1)
	return makeHufftable(codes, lens, hufftrieaccLeft(tacc), hufftrieaccRight(tacc), hufftrieaccSyms(tacc))
}

// Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
// Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
// local
// !unique: sb: !strbuf
func huffEncodeLoop(s string, i int64, n int64, codes []int64, lens []int64, acc int64, nbits int64, sb Strbuf) string {
	if (nbits >= 8) {
		rem := alWrap((nbits - 8))
		oct := (alShr(acc, rem) & 255)
		acc1 := func() any { if (rem == 0) { return 0 }; return (acc & alWrap((alWrap(alShl(1, rem)) - 1))) }()
		return huffEncodeLoop(s, i, n, codes, lens, acc1, rem, strbufPushByteBang(sb, oct))
	} else if (i >= n) {
		if (nbits == 0) {
			return strbufToStr(sb)
		} else {
			pad := alWrap((8 - nbits))
			oct := (alWrap(alShl(acc, pad)) | alWrap((alWrap(alShl(1, pad)) - 1)))
			return strbufToStr(strbufPushByteBang(sb, (oct & 255)))
		}
	} else {
		b := alAt(s, i)
		bl := alAt(lens, b)
		if ((bl < 1) || (bl > 30)) {
			return ""
		} else {
			acc1 := (alWrap(alShl(acc, bl)) | alVecRef(codes, b))
			nb1 := alWrap((nbits + bl))
			return huffEncodeLoop(s, alWrap((i + 1)), n, codes, lens, acc1, nb1, sb)
		}
	}
}

// Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table).
func acrHuffEncodeWith(ht HuffTable, s string) string {
	codes := hufftableCodes(ht)
	lens := hufftableLens(ht)
	if ((alLen(codes) < 256) || (alLen(lens) < 256)) {
		return ""
	} else {
		return huffEncodeLoop(s, 0, alLen(s), codes, lens, 0, 0, strbufNew(alLen(s)))
	}
}

// Encode s using RFC 7541 Appendix B Huffman coding.
func acrHuffEncode(s string) string {
	return acrHuffEncodeWith(acrHuffBuildTable(), s)
}

// Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte.
// local
// !unique: sb: !strbuf
func huffDecodeLoop(s string, i int64, end int64, oct int64, bitIdx int64, node int64, bitsInSym int64, allOnes bool, left []int64, right []int64, syms []int64, tlen int64, sb Strbuf, count int64, limit int64) res.Result[string, string] {
	if (bitIdx < 0) {
		if (i >= end) {
			if ((bitsInSym <= 7) && ((bitsInSym == 0) || alTruthy(allOnes))) {
				return res.ok(strbufToStr(sb))
			} else {
				return res.err("huff: invalid RFC 7541 padding")
			}
		} else {
			return huffDecodeLoop(
				s,
				alWrap((i + 1)),
				end,
				alAt(s, i),
				7,
				node,
				bitsInSym,
				allOnes,
				left,
				right,
				syms,
				tlen,
				sb,
				count,
				limit,
			)
		}
	} else {
		b := (alShr(oct, bitIdx) & 1)
		next := func() any { if (b == 0) { return alVecRef(left, node) }; return alVecRef(right, node) }()
		bit1 := alWrap((bitIdx - 1))
		if ((next < 0) || (next >= tlen)) {
			return res.err("huff: invalid codeword")
		} else {
			symbol := alVecRef(syms, next)
			if (symbol == 256) {
				return res.err("huff: unexpected EOS symbol")
			} else if (symbol < 0) {
				return huffDecodeLoop(
					s,
					i,
					end,
					oct,
					bit1,
					next,
					alWrap((bitsInSym + 1)),
					alAnd(allOnes, func() any { return (b == 1) }),
					left,
					right,
					syms,
					tlen,
					sb,
					count,
					limit,
				)
			} else if (symbol > 255) {
				return res.err("huff: invalid Huffman table")
			} else if (count >= limit) {
				return res.err("huff: decoded length exceeds budget")
			} else {
				return huffDecodeLoop(
					s,
					i,
					end,
					oct,
					bit1,
					0,
					0,
					true,
					left,
					right,
					syms,
					tlen,
					strbufPushByteBang(sb, symbol),
					alWrap((count + 1)),
					limit,
				)
			}
		}
	}
}

// Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit.
func acrHuffDecodeRangeWith(ht HuffTable, s string, start int64, end int64, limit int64) res.Result[string, string] {
	left := hufftableLeft(ht)
	right := hufftableRight(ht)
	syms := hufftableSyms(ht)
	tlen := alLen(left)
	if ((start < 0) || (end < start) || (end > alLen(s))) {
		return res.err("huff: invalid slice bounds")
	} else if (limit < 0) {
		return res.err("huff: negative limit")
	} else if ((tlen <= 0) || (!(alLen(right) == tlen)) || (!(alLen(syms) == tlen))) {
		return res.err("huff: invalid Huffman table")
	} else {
		effLim := func() any { if (limit > 67108864) { return 67108864 }; return limit }()
		rawLen := alWrap((end - start))
		initCap := func() any { if (rawLen < effLim) { return rawLen }; return effLim }()
		return huffDecodeLoop(
			s,
			start,
			end,
			0,
			-1,
			0,
			0,
			true,
			left,
			right,
			syms,
			tlen,
			strbufNew(initCap),
			0,
			effLim,
		)
	}
}

// Decode a Huffman-encoded string with an explicit decoded-byte budget limit.
func acrHuffDecodeLimit(s string, limit int64) res.Result[string, string] {
	return acrHuffDecodeRangeWith(acrHuffBuildTable(), s, 0, alLen(s), limit)
}

// Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB).
func acrHuffDecode(s string) *string {
	n := alLen(s)
	maxOut := alWrap(alDiv(alWrap((alWrap((n * 8)) + 4)), 5))
	cap_2 := func() any { if (maxOut > 67108864) { return 67108864 }; return maxOut }()
	_ = acrHuffDecodeLimit(s, cap_2)
	if false {
		return v
	}
	if false {
		return nil
	}
	panic("non-exhaustive")
}

