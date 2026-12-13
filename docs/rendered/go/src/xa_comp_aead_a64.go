// [Alien pure view (go) | 107 fns, 0 structs | 0 effectful]
package alien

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
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }

// Emit `dst = SubWord(src)` for a 32-bit word: broadcast it to all four columns so ShiftRows is the identity, then
// AESE against the zero key in v6 (clobbers v7).
// local
func xaA64aeSubword(acc any, dst any, src any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-dup-gpr"), alSym("s4"), 7, src}, __th_1)
	__th_3 := alCons([]any{alSym("v-aese"), 7, 6}, __th_2)
	return alCons([]any{alSym("v-umov-s"), dst, 7, 0}, __th_3)
}

// Store 32-bit words from registers `regs` to consecutive `[sp + off]` slots.
// local
func xaA64aeStoreWords(acc any, regs any, off any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaA64aeStoreWords(
			alCons([]any{alSym("str-w"), alHead(regs), 31, off}, acc),
			alTail(regs),
			(off + 4),
		)
	}
}

// Load 32-bit words from `[base + off]` into registers `regs`.
// local
func xaA64aeLoadWords(acc any, regs any, base any, off any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaA64aeLoadWords(
			alCons([]any{alSym("ldr-w"), alHead(regs), base, off}, acc),
			alTail(regs),
			base,
			(off + 4),
		)
	}
}

// Apply the FIPS 197 prefix chain `w[0] ^= t; w[i] ^= w[i-1]` over registers `regs`.
// local
func xaA64aeChain(acc any, prev any, regs any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaA64aeChain(
			alCons([]any{alSym("eor-r"), alHead(regs), alHead(regs), prev}, acc),
			alHead(regs),
			alTail(regs),
		)
	}
}

// Emit one expansion step: `t` = SubWord(`src`) (rotated with rcon when `rcon` > 0), chain over `regs`, store at
// `[sp + off]` (uses x9, x10).
// local
func xaA64aeExpStep(acc any, src any, rcon any, regs any, off any) any {
	a0 := xaA64aeSubword(acc, 9, src)
	a1 := func() any {
		if (rcon > 0) {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("ror-i32"), 9, 9, 8}, __th_1)
			__th_3 := alCons([]any{alSym("movz"), 10, rcon, 0}, __th_2)
			return alCons([]any{alSym("eor-r"), 9, 9, 10}, __th_3)
		} else {
			return a0
		}
	}()
	return xaA64aeStoreWords(xaA64aeChain(a1, 9, regs), regs, off)
}

// AES-128 schedule rounds from words x1..x4 into `[sp + off]`.
// local
func xaA64aeExp128Loop(acc any, rcons any, off any) any {
	if (rcons == nil) {
		return acc
	} else {
		return xaA64aeExp128Loop(
			xaA64aeExpStep(acc, 4, alHead(rcons), []any{1, 2, 3, 4}, off),
			alTail(rcons),
			(off + 16),
		)
	}
}

// AES-256 schedule rounds from words x1..x8: even keys from SubWord(RotWord(w7)) + rcon, odd keys from SubWord(w3).
// local
func xaA64aeExp256Loop(acc any, rcons any, off any) any {
	a1 := xaA64aeExpStep(acc, 8, alHead(rcons), []any{1, 2, 3, 4}, off)
	if (alTail(rcons) == nil) {
		return a1
	} else {
		return xaA64aeExp256Loop(
			xaA64aeExpStep(a1, 4, 0, []any{5, 6, 7, 8}, (off + 16)),
			alTail(rcons),
			(off + 32),
		)
	}
}

// Load round keys rk[i..nr] from `[sp + 16 * i]` into v(16 + i).
// local
func xaA64aeLoadKeys(acc any, i any, nr any) any {
	if (i > nr) {
		return acc
	} else {
		return xaA64aeLoadKeys(alCons([]any{alSym("ldr-q"), (16 + i), 31, (16 * i)}, acc), (i + 1), nr)
	}
}

// Expand the AES key at `[x11]` (`nr` = 10: 16 bytes, 14: 32 bytes) into `[sp + 0..]` and v16..v(16 + nr).
// Clobbers x1..x10, v6 and v7.
// local
func xaA64aeExpand(acc any, nr any) any {
	a0 := alCons([]any{alSym("v-movi0"), 6}, acc)
	return xaA64aeLoadKeys(
		func() any {
			if (nr == 14) {
				return xaA64aeExp256Loop(
					xaA64aeStoreWords(
						xaA64aeLoadWords(a0, []any{1, 2, 3, 4, 5, 6, 7, 8}, 11, 0),
						[]any{1, 2, 3, 4, 5, 6, 7, 8},
						0,
					),
					[]any{1, 2, 4, 8, 16, 32, 64},
					32,
				)
			} else {
				return xaA64aeExp128Loop(
					xaA64aeStoreWords(xaA64aeLoadWords(a0, []any{1, 2, 3, 4}, 11, 0), []any{1, 2, 3, 4}, 0),
					[]any{1, 2, 4, 8, 16, 32, 64, 128, 27, 54},
					16,
				)
			}
		}(),
		0,
		nr,
	)
}

// Apply AES rounds r..nr to block register `b` (AESE + AESMC pairs, final AESE + EOR with rk[nr]).
// local
func xaA64aeEnc1Loop(acc any, b any, r any, nr any) any {
	if (r == (nr - 1)) {
		return alCons([]any{alSym("v-eor"), b, b, (16 + nr)}, alCons([]any{alSym("v-aese"), b, (16 + r)}, acc))
	} else {
		return xaA64aeEnc1Loop(
			alCons([]any{alSym("v-aesmc"), b, b}, alCons([]any{alSym("v-aese"), b, (16 + r)}, acc)),
			b,
			(r + 1),
			nr,
		)
	}
}

// Encrypt block register `b` in place with `nr` rounds.
// local
func xaA64aeEnc1(acc any, b any, nr any) any {
	return xaA64aeEnc1Loop(acc, b, 0, nr)
}

// Emit one round across v0..v3, keeping each AESE/AESMC pair adjacent except in the final round.
// local
func xaA64aeRound4(acc any, r any, nr any, b any) any {
	if (b == 4) {
		return acc
	} else {
		return xaA64aeRound4(
			alCons(func() any { if (r == (nr - 1)) { return []any{alSym("v-eor"), b, b, (16 + nr)} }; return []any{alSym("v-aesmc"), b, b} }(), alCons([]any{alSym("v-aese"), b, (16 + r)}, acc)),
			r,
			nr,
			(b + 1),
		)
	}
}

// Emit rounds in [r, end) of the four independent counter blocks.
// local
func xaA64aeEnc4(acc any, r any, end any, nr any) any {
	if (r == end) {
		return acc
	} else {
		return xaA64aeEnc4(xaA64aeRound4(acc, r, nr, 0), (r + 1), end, nr)
	}
}

// Emit one carry-less product, initializing or XORing into its accumulator. v31 is the temporary for accumulation.
// local
func xaA64aeProduct(acc any, op any, dst any, a any, h any, first any) any {
	if alTruthy(first) {
		return alCons([]any{op, dst, a, h}, acc)
	} else {
		__th_1 := acc
		__th_2 := alCons([]any{op, 31, a, h}, __th_1)
		return alCons([]any{alSym("v-eor"), dst, dst, 31}, __th_2)
	}
}

// Accumulate a Karatsuba product in v4/v5/v6. The cross term is reconstructed once after all products are summed.
// Clobbers `a` and v31; PMULL reduces four half-products to three using (a.lo ^ a.hi) * (h.lo ^ h.hi).
// local
func xaA64aeMul(acc any, a any, h any, first any) any {
	a0 := xaA64aeProduct(acc, alSym("v-pmull"), 4, a, h, first)
	a1 := xaA64aeProduct(a0, alSym("v-pmull2"), 5, a, h, first)
	return xaA64aeProduct(
		func() any {
			__th_1 := a1
			__th_2 := alCons([]any{alSym("v-ext"), 31, a, a, 8}, __th_1)
			__th_3 := alCons([]any{alSym("v-eor"), a, a, 31}, __th_2)
			__th_4 := alCons([]any{alSym("v-ext"), 31, h, h, 8}, __th_3)
			return alCons([]any{alSym("v-eor"), 31, 31, h}, __th_4)
		}(),
		alSym("v-pmull"),
		6,
		a,
		31,
		first,
	)
}

// Recover the middle term and fold word 3 then word 2 by 0x87 (v15) to reduce to 128 bits.
// local
func xaA64aeReduce(acc any, out any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-eor"), 6, 6, 4}, __th_1)
	__th_3 := alCons([]any{alSym("v-eor"), 6, 6, 5}, __th_2)
	__th_4 := alCons([]any{alSym("v-ext"), 7, 4, 5, 8}, __th_3)
	__th_5 := alCons([]any{alSym("v-eor"), 6, 6, 7}, __th_4)
	__th_6 := alCons([]any{alSym("v-pmull2"), 7, 5, 15}, __th_5)
	__th_7 := alCons([]any{alSym("v-eor"), 6, 6, 7}, __th_6)
	__th_8 := alCons([]any{alSym("v-pmull2"), 7, 6, 15}, __th_7)
	__th_9 := alCons([]any{alSym("v-zip1-d"), out, 4, 6}, __th_8)
	return alCons([]any{alSym("v-eor"), out, out, 7}, __th_9)
}

// GHASH one raw block in v0 into X (v8): X = (X ^ rbit(v0)) * H.
// local
func xaA64aeHash1(acc any) any {
	return xaA64aeReduce(
		xaA64aeMul(
			func() any {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("v-rbit"), 0, 0}, __th_1)
				return alCons([]any{alSym("v-eor"), 0, 0, 8}, __th_2)
			}(),
			0,
			11,
			true,
		),
		8,
	)
}

// GHASH four blocks at [ptr]: (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H, followed by one reduction.
// In the stitched seal loop, emit an AES round before each product and before the reduction of the previous batch.
// local
func xaA64aeHash4(acc any, ptr any, i any, nr any) any {
	a0 := func() any { if (nr > 0) { return xaA64aeRound4(acc, i, nr, 0) }; return acc }()
	if (i == 4) {
		return xaA64aeReduce(a0, 8)
	} else {
		a1 := func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("ldr-q"), 7, ptr, (16 * i)}, __th_1)
			return alCons([]any{alSym("v-rbit"), 7, 7}, __th_2)
		}()
		a2 := func() any { if (i == 0) { return alCons([]any{alSym("v-eor"), 7, 7, 8}, a1) }; return a1 }()
		return xaA64aeHash4(xaA64aeMul(a2, 7, (14 - i), (i == 0)), ptr, (i + 1), nr)
	}
}

// Copy `cnt` (1..15) bytes from `[src]` into the zeroed `[sp + 240]` block and load it into v0. The up-counting
// frame index x16 = 240 + i < 240 + cnt bounds every stack store to the block (clobbers `src`, `cnt`, x16, x17).
// local
func xaA64aePartial(acc any, lbl any, src any, cnt any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("str-x"), 31, 31, 240}, __th_1)
	__th_3 := alCons([]any{alSym("str-x"), 31, 31, 248}, __th_2)
	__th_4 := alCons([]any{alSym("movz"), 16, 240, 0}, __th_3)
	__th_5 := alCons([]any{alSym("sub-i"), src, src, 240}, __th_4)
	__th_6 := alCons([]any{alSym("add-i"), cnt, cnt, 240}, __th_5)
	__th_7 := alCons([]any{alSym("lbl"), lbl}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-rb"), 17, src, 16, 0}, __th_7)
	__th_9 := alCons([]any{alSym("str-rb"), 17, 31, 16, 0}, __th_8)
	__th_10 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_9)
	__th_11 := alCons([]any{alSym("cmp-r"), 16, cnt}, __th_10)
	__th_12 := alCons([]any{alSym("bcond"), "lo", lbl}, __th_11)
	return alCons([]any{alSym("ldr-q"), 0, 31, 240}, __th_12)
}

// GHASH `len` bytes at `[ptr]` (4-block aggregated, then 1-block, then zero-padded partial) into X; label prefix
// `p` must be unique per call site. Clobbers `ptr` and `len` (the partial-block copy leaves them biased, not at
// the buffer end), so callers reload them before reuse.
// local
func xaA64aeHashBuf(acc any, p any, ptr any, len_2 any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "4")}, __th_1)
		__th_3 := alCons([]any{alSym("cmp-i"), len_2, 64}, __th_2)
		return alCons([]any{alSym("bcond"), "lo", alCat(p, "1")}, __th_3)
	}()
	a1 := func() any {
		__th_1 := xaA64aeHash4(a0, ptr, 0, 0)
		__th_2 := alCons([]any{alSym("add-i"), ptr, ptr, 64}, __th_1)
		__th_3 := alCons([]any{alSym("sub-i"), len_2, len_2, 64}, __th_2)
		__th_4 := alCons([]any{alSym("b"), alCat(p, "4")}, __th_3)
		__th_5 := alCons([]any{alSym("lbl"), alCat(p, "1")}, __th_4)
		__th_6 := alCons([]any{alSym("cmp-i"), len_2, 16}, __th_5)
		__th_7 := alCons([]any{alSym("bcond"), "lo", alCat(p, "r")}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-q"), 0, ptr, 0}, __th_7)
		__th_9 := alCons([]any{alSym("add-i"), ptr, ptr, 16}, __th_8)
		return alCons([]any{alSym("sub-i"), len_2, len_2, 16}, __th_9)
	}()
	a2 := func() any {
		__th_1 := xaA64aeHash1(a1)
		__th_2 := alCons([]any{alSym("b"), alCat(p, "1")}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), alCat(p, "r")}, __th_2)
		return alCons([]any{alSym("cbz"), len_2, alCat(p, "d")}, __th_3)
	}()
	return alCons([]any{alSym("lbl"), alCat(p, "d")}, xaA64aeHash1(xaA64aePartial(a2, alCat(p, "c"), ptr, len_2)))
}

// Advance the CTR state and write the next big-endian counter block into `b`.
// local
func xaA64aeCtrNext(acc any, b any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-add"), alSym("s4"), 9, 9, 10}, __th_1)
	return alCons([]any{alSym("v-rev32"), b, 9}, __th_2)
}

// Load round keys rk[i..nr] from `[base + off + 16*i]` into v(16 + i).
// local
func xaA64aeLoadKeysBase(acc any, base any, off any, i any, nr any) any {
	if (i > nr) {
		return acc
	} else {
		return xaA64aeLoadKeysBase(
			alCons([]any{alSym("ldr-q"), (16 + i), base, (off + (16 * i))}, acc),
			base,
			off,
			(i + 1),
			nr,
		)
	}
}

// Store round keys v(16 + i)..v(16 + nr) into `[base + off + 16*i]`.
// local
func xaA64aeStoreKeysBase(acc any, base any, off any, i any, nr any) any {
	if (i > nr) {
		return acc
	} else {
		return xaA64aeStoreKeysBase(
			alCons([]any{alSym("str-q"), (16 + i), base, (off + (16 * i))}, acc),
			base,
			off,
			(i + 1),
			nr,
		)
	}
}

// Emit the leaf prologue: frame, d8..d15 saves, ctx in x15.
// Supports expanded schedule cache via ctx[88]=cep, ctx[96]=cmode (2=HIT: load rk[0..nr] & H^1..H^4 from cep;
// 1=FILL: expand rk[0..nr] & H^1..H^4 and save into [cep+64] / [cep+304]; 0=uncached).
// local
func xaA64aeGcmPrologue(acc any, nr any, p any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 352}, __th_1)
		__th_3 := alCons([]any{alSym("stp-d-off"), 8, 9, 31, 36}, __th_2)
		__th_4 := alCons([]any{alSym("stp-d-off"), 10, 11, 31, 38}, __th_3)
		__th_5 := alCons([]any{alSym("stp-d-off"), 12, 13, 31, 40}, __th_4)
		__th_6 := alCons([]any{alSym("stp-d-off"), 14, 15, 31, 42}, __th_5)
		__th_7 := alCons([]any{alSym("mov-rr"), 15, 0}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 9, 135, 0}, __th_7)
		__th_9 := alCons([]any{alSym("v-dup-gpr"), alSym("d2"), 15, 9}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 11, 15, 88}, __th_9)
		__th_11 := alCons([]any{alSym("ldr-x"), 12, 15, 96}, __th_10)
		__th_12 := alCons([]any{alSym("cmp-i"), 12, 2}, __th_11)
		return alCons([]any{alSym("bcond"), "ne", alCat(p, "_kexp")}, __th_12)
	}()
	a1 := func() any {
		__th_1 := xaA64aeLoadKeysBase(a0, 11, 64, 0, nr)
		__th_2 := alCons([]any{alSym("ldr-q"), 11, 11, 304}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 12, 11, 320}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-q"), 13, 11, 336}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-q"), 14, 11, 352}, __th_4)
		__th_6 := alCons([]any{alSym("b"), alCat(p, "_kdone")}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), alCat(p, "_kexp")}, __th_6)
		return alCons([]any{alSym("ldr-x"), 11, 15, 0}, __th_7)
	}()
	a2 := func() any {
		__th_1 := xaA64aeEnc1(alCons([]any{alSym("v-movi0"), 0}, xaA64aeExpand(a1, nr)), 0, nr)
		__th_2 := alCons([]any{alSym("v-rbit"), 11, 0}, __th_1)
		return alCons([]any{alSym("v-mov"), 0, 11}, __th_2)
	}()
	a3 := xaA64aeReduce(xaA64aeMul(a2, 0, 11, true), 12)
	a4 := xaA64aeReduce(xaA64aeMul(alCons([]any{alSym("v-mov"), 0, 12}, a3), 0, 11, true), 13)
	a5 := func() any {
		__th_1 := xaA64aeReduce(xaA64aeMul(alCons([]any{alSym("v-mov"), 0, 13}, a4), 0, 11, true), 14)
		__th_2 := alCons([]any{alSym("ldr-x"), 11, 15, 88}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 12, 15, 96}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 12, 1}, __th_3)
		return alCons([]any{alSym("bcond"), "ne", alCat(p, "_kdone")}, __th_4)
	}()
	a6 := func() any {
		__th_1 := xaA64aeStoreKeysBase(a5, 11, 64, 0, nr)
		__th_2 := alCons([]any{alSym("str-q"), 11, 11, 304}, __th_1)
		__th_3 := alCons([]any{alSym("str-q"), 12, 11, 320}, __th_2)
		__th_4 := alCons([]any{alSym("str-q"), 13, 11, 336}, __th_3)
		__th_5 := alCons([]any{alSym("str-q"), 14, 11, 352}, __th_4)
		return alCons([]any{alSym("lbl"), alCat(p, "_kdone")}, __th_5)
	}()
	return a6
}

// Compute J0 in big-endian byte order into v9 (12-byte fast path or SP 800-38D §7.1 GHASH over arbitrary IV).
// Keeps x15 = ctx and v11..v15 intact; uses [sp + 240..255] scratch.
// local
func xaA64aeGcmJ0(acc any, p any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("ldr-x"), 2, 15, 8}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 3, 15, 80}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 3, 12}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "ne", alCat(p, "_j0_iv")}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 10, 2, 0}, __th_5)
		__th_7 := alCons([]any{alSym("ldr-w"), 11, 2, 8}, __th_6)
		__th_8 := alCons([]any{alSym("str-x"), 10, 31, 240}, __th_7)
		__th_9 := alCons([]any{alSym("str-w"), 11, 31, 248}, __th_8)
		__th_10 := alCons([]any{alSym("movz"), 12, 256, 1}, __th_9)
		__th_11 := alCons([]any{alSym("str-w"), 12, 31, 252}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-q"), 9, 31, 240}, __th_11)
		__th_13 := alCons([]any{alSym("b"), alCat(p, "_j0_done")}, __th_12)
		__th_14 := alCons([]any{alSym("lbl"), alCat(p, "_j0_iv")}, __th_13)
		return alCons([]any{alSym("v-movi0"), 8}, __th_14)
	}()
	a1 := func() any {
		__th_1 := xaA64aeHashBuf(a0, alCat(p, "_iv"), 2, 3)
		__th_2 := alCons([]any{alSym("str-x"), 31, 31, 240}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 14, 15, 80}, __th_2)
		__th_4 := alCons([]any{alSym("ubfm"), 14, 14, 61, 60}, __th_3)
		__th_5 := alCons([]any{alSym("rev"), 14, 14}, __th_4)
		__th_6 := alCons([]any{alSym("str-x"), 14, 31, 248}, __th_5)
		return alCons([]any{alSym("ldr-q"), 0, 31, 240}, __th_6)
	}()
	__th_1 := xaA64aeHash1(a1)
	__th_2 := alCons([]any{alSym("v-rbit"), 9, 8}, __th_1)
	return alCons([]any{alSym("lbl"), alCat(p, "_j0_done")}, __th_2)
}

// Emit GCM setup: J0, E(K, J0) at `[sp + 256]`, CTR state, increment, zero X, ctx fields in x3..x9.
// Round keys v16..v(16+nr), H^1..H^4 (v11..v14), and G (v15) are already populated by xa-a64ae-gcm-prologue.
// local
func xaA64aeGcmSetup(acc any, nr any, p any) any {
	a4 := alCons([]any{alSym("v-mov"), 0, 9}, xaA64aeGcmJ0(acc, p))
	__th_1 := xaA64aeEnc1(a4, 0, nr)
	__th_2 := alCons([]any{alSym("str-q"), 0, 31, 256}, __th_1)
	__th_3 := alCons([]any{alSym("v-rev32"), 9, 9}, __th_2)
	__th_4 := alCons([]any{alSym("v-movi0"), 10}, __th_3)
	__th_5 := alCons([]any{alSym("movz"), 12, 1, 0}, __th_4)
	__th_6 := alCons([]any{alSym("v-ins-s"), 10, 12, 3}, __th_5)
	__th_7 := alCons([]any{alSym("v-movi0"), 8}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-x"), 3, 15, 16}, __th_7)
	__th_9 := alCons([]any{alSym("ldr-x"), 4, 15, 24}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-x"), 5, 15, 32}, __th_9)
	__th_11 := alCons([]any{alSym("ldr-x"), 6, 15, 40}, __th_10)
	__th_12 := alCons([]any{alSym("ldr-x"), 7, 15, 48}, __th_11)
	__th_13 := alCons([]any{alSym("ldr-x"), 8, 15, 56}, __th_12)
	return alCons([]any{alSym("ldr-x"), 9, 15, 64}, __th_13)
}

// Emit the next batch of CTR blocks in v0..v3, then load all input before storing any output.
// local
func xaA64aeCtr4Blocks(acc any, b any) any {
	if (b == 4) {
		return acc
	} else {
		return xaA64aeCtr4Blocks(xaA64aeCtrNext(acc, b), (b + 1))
	}
}

// XOR the four input blocks against the just-encrypted counters and store the resulting batch.
// local
func xaA64aeCtr4Store(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("ldr-q"), 4, 10, 0}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-q"), 5, 10, 16}, __th_2)
	__th_4 := alCons([]any{alSym("ldr-q"), 6, 10, 32}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-q"), 7, 10, 48}, __th_4)
	__th_6 := alCons([]any{alSym("v-eor"), 0, 0, 4}, __th_5)
	__th_7 := alCons([]any{alSym("v-eor"), 1, 1, 5}, __th_6)
	__th_8 := alCons([]any{alSym("v-eor"), 2, 2, 6}, __th_7)
	__th_9 := alCons([]any{alSym("v-eor"), 3, 3, 7}, __th_8)
	__th_10 := alCons([]any{alSym("str-q"), 0, 12, 0}, __th_9)
	__th_11 := alCons([]any{alSym("str-q"), 1, 12, 16}, __th_10)
	__th_12 := alCons([]any{alSym("str-q"), 2, 12, 32}, __th_11)
	return alCons([]any{alSym("str-q"), 3, 12, 48}, __th_12)
}

// Pipeline AES for the next batch with GHASH of the preceding batch (seal only). x13 is the pending output
// pointer, or zero for the first batch and for every open batch, since open authenticates before this loop.
// local
func xaA64aeGcmCtr4(acc any, nr any, p any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "_ctr")}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 10, 5}, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 11, 6}, __th_3)
		__th_5 := alCons([]any{alSym("mov-rr"), 12, 7}, __th_4)
		__th_6 := alCons([]any{alSym("movz"), 13, 0, 0}, __th_5)
		__th_7 := alCons([]any{alSym("lbl"), alCat(p, "_b4")}, __th_6)
		__th_8 := alCons([]any{alSym("cmp-i"), 11, 64}, __th_7)
		return alCons([]any{alSym("bcond"), "lo", alCat(p, "_drain")}, __th_8)
	}()
	a1 := alCons([]any{alSym("cbnz"), 13, alCat(p, "_stitched")}, xaA64aeCtr4Blocks(a0, 0))
	a2 := func() any {
		__th_1 := xaA64aeEnc4(a1, 0, 5, nr)
		__th_2 := alCons([]any{alSym("b"), alCat(p, "_aes_rest")}, __th_1)
		return alCons([]any{alSym("lbl"), alCat(p, "_stitched")}, __th_2)
	}()
	a3 := alCons([]any{alSym("lbl"), alCat(p, "_aes_rest")}, xaA64aeHash4(a2, 13, 0, nr))
	a4 := func() any {
		__th_1 := xaA64aeCtr4Store(xaA64aeEnc4(a3, 5, nr, nr))
		__th_2 := alCons([]any{alSym("cbnz"), 9, alCat(p, "_next4")}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 13, 12}, __th_2)
		__th_4 := alCons([]any{alSym("lbl"), alCat(p, "_next4")}, __th_3)
		__th_5 := alCons([]any{alSym("add-i"), 10, 10, 64}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 12, 12, 64}, __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 11, 11, 64}, __th_6)
		__th_8 := alCons([]any{alSym("b"), alCat(p, "_b4")}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), alCat(p, "_drain")}, __th_8)
		return alCons([]any{alSym("cbz"), 13, alCat(p, "_b1")}, __th_9)
	}()
	return xaA64aeHash4(a4, 13, 0, 0)
}

// Hash any remaining complete ciphertext blocks on seal; on open only XOR the keystream.
// local
func xaA64aeGcmCtrBulk(acc any, nr any, p any) any {
	a3 := func() any {
		__th_1 := xaA64aeGcmCtr4(acc, nr, p)
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "_b1")}, __th_1)
		__th_3 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_2)
		return alCons([]any{alSym("bcond"), "lo", alCat(p, "_rem")}, __th_3)
	}()
	a4 := func() any {
		__th_1 := xaA64aeEnc1(xaA64aeCtrNext(a3, 0), 0, nr)
		__th_2 := alCons([]any{alSym("ldr-q"), 4, 10, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-eor"), 0, 0, 4}, __th_2)
		__th_4 := alCons([]any{alSym("str-q"), 0, 12, 0}, __th_3)
		__th_5 := alCons([]any{alSym("add-i"), 10, 10, 16}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 12, 12, 16}, __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 11, 11, 16}, __th_6)
		return alCons([]any{alSym("cbnz"), 9, alCat(p, "_b1")}, __th_7)
	}()
	return alCons([]any{alSym("b"), alCat(p, "_b1")}, xaA64aeHash1(a4))
}

// Emit the 0..15 byte CTR tail plus optional zero-copy 1-byte TLS 1.3 trailer (`ctx[104] = 256 | ict`, seal only).
// Keystream lives at `[sp + 240]` and zero-padded ciphertext copy at `[sp + 272]`. Up-counting index
// x16 = 240 + i (x17 = x16 + 32) keeps every stack access strictly inside `[sp + 240..287]`.
// local
func xaA64aeGcmCtrTail(acc any, nr any, p any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "_rem")}, __th_1)
		__th_3 := alCons([]any{alSym("cbnz"), 11, alCat(p, "_hasrem")}, __th_2)
		__th_4 := alCons([]any{alSym("cbnz"), 9, alCat(p, "_pdone")}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-x"), 13, 15, 104}, __th_4)
		__th_6 := alCons([]any{alSym("cbz"), 13, alCat(p, "_pdone")}, __th_5)
		return alCons([]any{alSym("lbl"), alCat(p, "_hasrem")}, __th_6)
	}()
	a1 := func() any {
		__th_1 := xaA64aeEnc1(xaA64aeCtrNext(a0, 0), 0, nr)
		__th_2 := alCons([]any{alSym("str-q"), 0, 31, 240}, __th_1)
		__th_3 := alCons([]any{alSym("str-x"), 31, 31, 272}, __th_2)
		__th_4 := alCons([]any{alSym("str-x"), 31, 31, 280}, __th_3)
		__th_5 := alCons([]any{alSym("movz"), 16, 240, 0}, __th_4)
		__th_6 := alCons([]any{alSym("sub-i"), 10, 10, 240}, __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 12, 12, 240}, __th_6)
		__th_8 := alCons([]any{alSym("add-i"), 11, 11, 240}, __th_7)
		__th_9 := alCons([]any{alSym("cmp-r"), 16, 11}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "hs", alCat(p, "_rtrl")}, __th_9)
		__th_11 := alCons([]any{alSym("lbl"), alCat(p, "_rlp")}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-rb"), 13, 10, 16, 0}, __th_11)
		__th_13 := alCons([]any{alSym("ldr-rb"), 14, 31, 16, 0}, __th_12)
		__th_14 := alCons([]any{alSym("eor-r"), 13, 13, 14}, __th_13)
		__th_15 := alCons([]any{alSym("str-rb"), 13, 12, 16, 0}, __th_14)
		__th_16 := alCons([]any{alSym("add-i"), 17, 16, 32}, __th_15)
		__th_17 := alCons([]any{alSym("str-rb"), 13, 31, 17, 0}, __th_16)
		__th_18 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_17)
		__th_19 := alCons([]any{alSym("cmp-r"), 16, 11}, __th_18)
		__th_20 := alCons([]any{alSym("bcond"), "lo", alCat(p, "_rlp")}, __th_19)
		__th_21 := alCons([]any{alSym("lbl"), alCat(p, "_rtrl")}, __th_20)
		__th_22 := alCons([]any{alSym("cbnz"), 9, alCat(p, "_ok")}, __th_21)
		__th_23 := alCons([]any{alSym("ldr-x"), 13, 15, 104}, __th_22)
		__th_24 := alCons([]any{alSym("cbz"), 13, alCat(p, "_rhash")}, __th_23)
		__th_25 := alCons([]any{alSym("ubfm"), 13, 13, 0, 7}, __th_24)
		__th_26 := alCons([]any{alSym("ldr-rb"), 14, 31, 16, 0}, __th_25)
		__th_27 := alCons([]any{alSym("eor-r"), 13, 13, 14}, __th_26)
		__th_28 := alCons([]any{alSym("str-rb"), 13, 12, 16, 0}, __th_27)
		__th_29 := alCons([]any{alSym("add-i"), 17, 16, 32}, __th_28)
		__th_30 := alCons([]any{alSym("str-rb"), 13, 31, 17, 0}, __th_29)
		__th_31 := alCons([]any{alSym("lbl"), alCat(p, "_rhash")}, __th_30)
		return alCons([]any{alSym("ldr-q"), 0, 31, 272}, __th_31)
	}()
	__th_1 := xaA64aeHash1(a1)
	__th_2 := alCons([]any{alSym("lbl"), alCat(p, "_pdone")}, __th_1)
	return alCons([]any{alSym("cbnz"), 9, alCat(p, "_ok")}, __th_2)
}

// Emit tag computation, seal store / open constant-time compare, and the common epilogue. Erase all 32 vector
// registers before restoring only the AAPCS64-preserved D halves, then erase the entire frame.
// local
func xaA64aeGcmFinal(acc any, p any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "_len")}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 13, 15, 24}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 14, 15, 40}, __th_3)
		__th_5 := alCons([]any{alSym("cbnz"), 9, alCat(p, "_len_nt")}, __th_4)
		__th_6 := alCons([]any{alSym("ldr-x"), 16, 15, 104}, __th_5)
		__th_7 := alCons([]any{alSym("cbz"), 16, alCat(p, "_len_nt")}, __th_6)
		__th_8 := alCons([]any{alSym("add-i"), 14, 14, 1}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), alCat(p, "_len_nt")}, __th_8)
		__th_10 := alCons([]any{alSym("ubfm"), 13, 13, 61, 60}, __th_9)
		__th_11 := alCons([]any{alSym("ubfm"), 14, 14, 61, 60}, __th_10)
		__th_12 := alCons([]any{alSym("rev"), 13, 13}, __th_11)
		__th_13 := alCons([]any{alSym("rev"), 14, 14}, __th_12)
		__th_14 := alCons([]any{alSym("str-x"), 13, 31, 240}, __th_13)
		__th_15 := alCons([]any{alSym("str-x"), 14, 31, 248}, __th_14)
		return alCons([]any{alSym("ldr-q"), 0, 31, 240}, __th_15)
	}()
	__th_1 := xaA64aeHash1(a0)
	__th_2 := alCons([]any{alSym("v-rbit"), 0, 8}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-q"), 1, 31, 256}, __th_2)
	__th_4 := alCons([]any{alSym("v-eor"), 0, 0, 1}, __th_3)
	__th_5 := alCons([]any{alSym("cbz"), 9, alCat(p, "_st")}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-q"), 1, 8, 0}, __th_5)
	__th_7 := alCons([]any{alSym("v-eor"), 0, 0, 1}, __th_6)
	__th_8 := alCons([]any{alSym("v-umov-d"), 13, 0, 0}, __th_7)
	__th_9 := alCons([]any{alSym("v-umov-d"), 14, 0, 1}, __th_8)
	__th_10 := alCons([]any{alSym("orr-r"), 13, 13, 14}, __th_9)
	__th_11 := alCons([]any{alSym("cbz"), 13, alCat(p, "_ctr")}, __th_10)
	__th_12 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_11)
	__th_13 := alCons([]any{alSym("b"), alCat(p, "_ret")}, __th_12)
	__th_14 := alCons([]any{alSym("lbl"), alCat(p, "_st")}, __th_13)
	__th_15 := alCons([]any{alSym("str-q"), 0, 8, 0}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), alCat(p, "_ok")}, __th_15)
	__th_17 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_16)
	__th_18 := alCons([]any{alSym("lbl"), alCat(p, "_ret")}, __th_17)
	__th_19 := xaA64aeWipeAllVregs(__th_18)
	__th_20 := alCons([]any{alSym("ldp-d-off"), 8, 9, 31, 36}, __th_19)
	__th_21 := alCons([]any{alSym("ldp-d-off"), 10, 11, 31, 38}, __th_20)
	__th_22 := alCons([]any{alSym("ldp-d-off"), 12, 13, 31, 40}, __th_21)
	__th_23 := alCons([]any{alSym("ldp-d-off"), 14, 15, 31, 42}, __th_22)
	__th_24 := xaA64aeWipeGcmFrame(__th_23)
	__th_25 := alCons([]any{alSym("movz"), 1, 0, 0}, __th_24)
	__th_26 := alCons([]any{alSym("movz"), 13, 0, 0}, __th_25)
	__th_27 := alCons([]any{alSym("movz"), 14, 0, 0}, __th_26)
	__th_28 := alCons([]any{alSym("movz"), 17, 0, 0}, __th_27)
	__th_29 := alCons([]any{alSym("add-i"), 31, 31, 352}, __th_28)
	__th_30 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_29)
	return alCons([]any{alSym("ret")}, __th_30)
}

// Emit a complete AES-GCM leaf at label `lbl` for `nr` rounds with local label prefix `p`.
// Flow: AAD hash; open hashes the ciphertext, verifies, then runs CTR; seal runs CTR + hash, then the tag.
// local
func xaA64aeGcmIr(lbl any, nr any, p any) any {
	a0 := xaA64aeGcmSetup(xaA64aeGcmPrologue([]any{[]any{alSym("lbl"), lbl}}, nr, p), nr, p)
	a1 := alCons([]any{alSym("cbz"), 9, alCat(p, "_ctr")}, xaA64aeHashBuf(a0, alCat(p, "_aad"), 3, 4))
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("mov-rr"), 10, 5}, __th_1)
		return alCons([]any{alSym("mov-rr"), 11, 6}, __th_2)
	}()
	a3 := alCons([]any{alSym("b"), alCat(p, "_len")}, xaA64aeHashBuf(a2, alCat(p, "_auth"), 10, 11))
	a4 := xaA64aeGcmCtrTail(xaA64aeGcmCtrBulk(a3, nr, p), nr, p)
	return reverse(xaA64aeGcmFinal(a4, p))
}

// Zero v0..v7 and v16..v31, then store v0 over the frame `[sp + 0, n)` (round keys and scratch blocks), so no key
// schedule, keystream or GHASH state survives a leaf's return.
// local
func xaA64aeWipeTail(n any, acc any) any {
	return xaA64aeWipeFrame(
		xaA64aeZeroVregs(
			acc,
			[]any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31},
		),
		0,
		n,
	)
}

// Wipe all vector registers, before restoring the eight callee-saved D halves.
// local
func xaA64aeWipeAllVregs(acc any) any {
	return xaA64aeZeroVregs(
		acc,
		[]any{
			0,
			1,
			2,
			3,
			4,
			5,
			6,
			7,
			8,
			9,
			10,
			11,
			12,
			13,
			14,
			15,
			16,
			17,
			18,
			19,
			20,
			21,
			22,
			23,
			24,
			25,
			26,
			27,
			28,
			29,
			30,
			31,
		},
	)
}

// Erase the entire GCM frame, including the now-restored saved D register pairs.
// local
func xaA64aeWipeGcmFrame(acc any) any {
	return xaA64aeWipeFrame(acc, 0, 352)
}

// Emit zero stores of v0 over `[sp + off, n)` in 16-byte steps.
// local
func xaA64aeWipeFrame(acc any, off any, n any) any {
	if (off >= n) {
		return acc
	} else {
		return xaA64aeWipeFrame(alCons([]any{alSym("str-q"), 0, 31, off}, acc), (off + 16), n)
	}
}

// Clear scalar registers that held key schedule words, limbs, or tag differences.
// local
func xaA64aeZeroGprs(regs any, acc any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaA64aeZeroGprs(alTail(regs), alCons([]any{alSym("movz"), alHead(regs), 0, 0}, acc))
	}
}

// Apply ARMv8 AES decryption rounds r down to 1 on block register `b` (forward round keys in v16..v(16+nr), scratch v7).
// local
func xaA64aeDec1Loop(acc any, b any, r any) any {
	if (r == 1) {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-aesimc"), 7, 17}, __th_1)
		__th_3 := alCons([]any{alSym("v-aesd"), b, 7}, __th_2)
		return alCons([]any{alSym("v-eor"), b, b, 16}, __th_3)
	} else {
		return xaA64aeDec1Loop(
			func() any {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("v-aesimc"), 7, (16 + r)}, __th_1)
				__th_3 := alCons([]any{alSym("v-aesd"), b, 7}, __th_2)
				return alCons([]any{alSym("v-aesimc"), b, b}, __th_3)
			}(),
			b,
			(r - 1),
		)
	}
}

// Decrypt block register `b` in place with `nr` rounds (10 or 14) from forward round keys in v16..v(16+nr).
// local
func xaA64aeDec1(acc any, b any, nr any) any {
	return xaA64aeDec1Loop(
		func() any {
			__th_1 := acc
			__th_2 := alCons([]any{alSym("v-aesd"), b, (16 + nr)}, __th_1)
			return alCons([]any{alSym("v-aesimc"), b, b}, __th_2)
		}(),
		b,
		(nr - 1),
	)
}

// Emit `rt_aead_aes_ecb_hw(x0 = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
// local
func xaA64aeEcbGenIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 240}, __th_1)
		__th_3 := alCons([]any{alSym("mov-rr"), 15, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 11, 15, 0}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-x"), 14, 15, 24}, __th_4)
		__th_6 := alCons([]any{alSym("cmp-i"), 14, 14}, __th_5)
		return alCons([]any{alSym("bcond"), "eq", ".La_aecb_256"}, __th_6)
	}()
	a1 := func() any {
		__th_1 := xaA64aeExpand(a0, 10)
		__th_2 := alCons([]any{alSym("ldr-x"), 12, 15, 8}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 0, 12, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 14, 15, 32}, __th_3)
		return alCons([]any{alSym("cbnz"), 14, ".La_aecb_128d"}, __th_4)
	}()
	a2 := func() any {
		__th_1 := xaA64aeEnc1(a1, 0, 10)
		__th_2 := alCons([]any{alSym("b"), ".La_aecb_st"}, __th_1)
		return alCons([]any{alSym("lbl"), ".La_aecb_128d"}, __th_2)
	}()
	a3 := func() any {
		__th_1 := xaA64aeDec1(a2, 0, 10)
		__th_2 := alCons([]any{alSym("b"), ".La_aecb_st"}, __th_1)
		return alCons([]any{alSym("lbl"), ".La_aecb_256"}, __th_2)
	}()
	a4 := func() any {
		__th_1 := xaA64aeExpand(a3, 14)
		__th_2 := alCons([]any{alSym("ldr-x"), 12, 15, 8}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 0, 12, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 14, 15, 32}, __th_3)
		return alCons([]any{alSym("cbnz"), 14, ".La_aecb_256d"}, __th_4)
	}()
	a5 := func() any {
		__th_1 := xaA64aeEnc1(a4, 0, 14)
		__th_2 := alCons([]any{alSym("b"), ".La_aecb_st"}, __th_1)
		return alCons([]any{alSym("lbl"), ".La_aecb_256d"}, __th_2)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeDec1(a5, 0, 14)
			__th_2 := alCons([]any{alSym("lbl"), ".La_aecb_st"}, __th_1)
			__th_3 := alCons([]any{alSym("ldr-x"), 13, 15, 16}, __th_2)
			__th_4 := alCons([]any{alSym("str-q"), 0, 13, 0}, __th_3)
			__th_5 := xaA64aeWipeTail(240, __th_4)
			__th_6 := xaA64aeZeroGprs([]any{1, 2, 3, 4, 5, 6, 7, 8, 9}, __th_5)
			__th_7 := alCons([]any{alSym("add-i"), 31, 31, 240}, __th_6)
			__th_8 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_7)
			__th_9 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_8)
			return alCons([]any{alSym("ret")}, __th_9)
		}(),
	)
}

// Emit `rt_aead_aes128_cbcmac_hw(x0 = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
// local
func xaA64aeCbcmacIr(lbl any) any {
	a0 := xaA64aeExpand(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 176}, __th_1)
			__th_3 := alCons([]any{alSym("mov-rr"), 15, 0}, __th_2)
			return alCons([]any{alSym("ldr-x"), 11, 15, 0}, __th_3)
		}(),
		10,
	)
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{alSym("ldr-x"), 12, 15, 8}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 0, 12, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 12, 15, 16}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-x"), 13, 15, 24}, __th_4)
		__th_6 := alCons([]any{alSym("lbl"), ".La_cm_lp"}, __th_5)
		__th_7 := alCons([]any{alSym("cbz"), 13, ".La_cm_dn"}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-q"), 1, 12, 0}, __th_7)
		return alCons([]any{alSym("v-eor"), 0, 0, 1}, __th_8)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeEnc1(a1, 0, 10)
			__th_2 := alCons([]any{alSym("add-i"), 12, 12, 16}, __th_1)
			__th_3 := alCons([]any{alSym("sub-i"), 13, 13, 1}, __th_2)
			__th_4 := alCons([]any{alSym("b"), ".La_cm_lp"}, __th_3)
			__th_5 := alCons([]any{alSym("lbl"), ".La_cm_dn"}, __th_4)
			__th_6 := alCons([]any{alSym("ldr-x"), 13, 15, 32}, __th_5)
			__th_7 := alCons([]any{alSym("str-q"), 0, 13, 0}, __th_6)
			__th_8 := xaA64aeWipeTail(176, __th_7)
			__th_9 := xaA64aeZeroGprs([]any{1, 2, 3, 4, 9}, __th_8)
			__th_10 := alCons([]any{alSym("add-i"), 31, 31, 176}, __th_9)
			__th_11 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_10)
			__th_12 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_11)
			return alCons([]any{alSym("ret")}, __th_12)
		}(),
	)
}

// Emit `rt_aead_aes128_ctr_hw(x0 = ctx {key, iv, in, in_len, out}) -> 0` (4-block CTR32BE, full wipe).
// local
func xaA64aeCtrIr(lbl any) any {
	a0 := xaA64aeExpand(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 192}, __th_1)
			__th_3 := alCons([]any{alSym("mov-rr"), 15, 0}, __th_2)
			return alCons([]any{alSym("ldr-x"), 11, 15, 0}, __th_3)
		}(),
		10,
	)
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{alSym("ldr-x"), 12, 15, 8}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 27, 12, 0}, __th_2)
		__th_4 := alCons([]any{alSym("v-rev32"), 27, 27}, __th_3)
		__th_5 := alCons([]any{alSym("v-movi0"), 28}, __th_4)
		__th_6 := alCons([]any{alSym("movz"), 12, 1, 0}, __th_5)
		__th_7 := alCons([]any{alSym("v-ins-s"), 28, 12, 3}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-x"), 10, 15, 16}, __th_7)
		__th_9 := alCons([]any{alSym("ldr-x"), 11, 15, 24}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-x"), 12, 15, 32}, __th_9)
		__th_11 := alCons([]any{alSym("lbl"), ".La_ctr_b4"}, __th_10)
		__th_12 := alCons([]any{alSym("cmp-i"), 11, 64}, __th_11)
		__th_13 := alCons([]any{alSym("bcond"), "lo", ".La_ctr_b1"}, __th_12)
		__th_14 := alCons([]any{alSym("v-rev32"), 0, 27}, __th_13)
		__th_15 := alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_14)
		__th_16 := alCons([]any{alSym("v-rev32"), 1, 27}, __th_15)
		__th_17 := alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_16)
		__th_18 := alCons([]any{alSym("v-rev32"), 2, 27}, __th_17)
		__th_19 := alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_18)
		__th_20 := alCons([]any{alSym("v-rev32"), 3, 27}, __th_19)
		return alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_20)
	}()
	a2 := func() any {
		__th_1 := xaA64aeCtr4Store(xaA64aeEnc4(a1, 0, 10, 10))
		__th_2 := alCons([]any{alSym("add-i"), 10, 10, 64}, __th_1)
		__th_3 := alCons([]any{alSym("add-i"), 12, 12, 64}, __th_2)
		__th_4 := alCons([]any{alSym("sub-i"), 11, 11, 64}, __th_3)
		__th_5 := alCons([]any{alSym("b"), ".La_ctr_b4"}, __th_4)
		__th_6 := alCons([]any{alSym("lbl"), ".La_ctr_b1"}, __th_5)
		__th_7 := alCons([]any{alSym("cmp-i"), 11, 16}, __th_6)
		__th_8 := alCons([]any{alSym("bcond"), "lo", ".La_ctr_rem"}, __th_7)
		__th_9 := alCons([]any{alSym("v-rev32"), 0, 27}, __th_8)
		return alCons([]any{alSym("v-add"), alSym("s4"), 27, 27, 28}, __th_9)
	}()
	a3 := func() any {
		__th_1 := xaA64aeEnc1(a2, 0, 10)
		__th_2 := alCons([]any{alSym("ldr-q"), 4, 10, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-eor"), 0, 0, 4}, __th_2)
		__th_4 := alCons([]any{alSym("str-q"), 0, 12, 0}, __th_3)
		__th_5 := alCons([]any{alSym("add-i"), 10, 10, 16}, __th_4)
		__th_6 := alCons([]any{alSym("add-i"), 12, 12, 16}, __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 11, 11, 16}, __th_6)
		__th_8 := alCons([]any{alSym("b"), ".La_ctr_b1"}, __th_7)
		__th_9 := alCons([]any{alSym("lbl"), ".La_ctr_rem"}, __th_8)
		__th_10 := alCons([]any{alSym("cbz"), 11, ".La_ctr_dn"}, __th_9)
		return alCons([]any{alSym("v-rev32"), 0, 27}, __th_10)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeEnc1(a3, 0, 10)
			__th_2 := alCons([]any{alSym("str-q"), 0, 31, 176}, __th_1)
			__th_3 := alCons([]any{alSym("movz"), 16, 176, 0}, __th_2)
			__th_4 := alCons([]any{alSym("sub-i"), 10, 10, 176}, __th_3)
			__th_5 := alCons([]any{alSym("sub-i"), 12, 12, 176}, __th_4)
			__th_6 := alCons([]any{alSym("add-i"), 11, 11, 176}, __th_5)
			__th_7 := alCons([]any{alSym("lbl"), ".La_ctr_rlp"}, __th_6)
			__th_8 := alCons([]any{alSym("ldr-rb"), 13, 10, 16, 0}, __th_7)
			__th_9 := alCons([]any{alSym("ldr-rb"), 14, 31, 16, 0}, __th_8)
			__th_10 := alCons([]any{alSym("eor-r"), 13, 13, 14}, __th_9)
			__th_11 := alCons([]any{alSym("str-rb"), 13, 12, 16, 0}, __th_10)
			__th_12 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_11)
			__th_13 := alCons([]any{alSym("cmp-r"), 16, 11}, __th_12)
			__th_14 := alCons([]any{alSym("bcond"), "lo", ".La_ctr_rlp"}, __th_13)
			__th_15 := alCons([]any{alSym("lbl"), ".La_ctr_dn"}, __th_14)
			__th_16 := xaA64aeWipeTail(192, __th_15)
			__th_17 := xaA64aeZeroGprs([]any{1, 2, 3, 4, 9, 13, 14}, __th_16)
			__th_18 := alCons([]any{alSym("add-i"), 31, 31, 192}, __th_17)
			__th_19 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_18)
			__th_20 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_19)
			return alCons([]any{alSym("ret")}, __th_20)
		}(),
	)
}

// Emit `rt_aead_aes128_ecb_hw(x0 = ctx {key, in, out}) -> 0`, wiping the scalar and vector schedule and its frame.
// local
func xaA64aeEcbIr(lbl any) any {
	a0 := xaA64aeExpand(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 176}, __th_1)
			return alCons([]any{alSym("ldr-x"), 11, 0, 0}, __th_2)
		}(),
		10,
	)
	return reverse(
		func() any {
			__th_1 := xaA64aeEnc1(
				func() any {
					__th_1 := a0
					__th_2 := alCons([]any{alSym("ldr-x"), 12, 0, 8}, __th_1)
					return alCons([]any{alSym("ldr-q"), 0, 12, 0}, __th_2)
				}(),
				0,
				10,
			)
			__th_2 := alCons([]any{alSym("ldr-x"), 13, 0, 16}, __th_1)
			__th_3 := alCons([]any{alSym("str-q"), 0, 13, 0}, __th_2)
			__th_4 := xaA64aeWipeTail(176, __th_3)
			__th_5 := xaA64aeZeroGprs([]any{1, 2, 3, 4, 9}, __th_4)
			__th_6 := alCons([]any{alSym("add-i"), 31, 31, 176}, __th_5)
			__th_7 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_6)
			__th_8 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_7)
			return alCons([]any{alSym("ret")}, __th_8)
		}(),
	)
}

// Little-endian 32-bit word of the bytes of `s` at `off..off+3`, zero past the end.
// local
func xaA64aeStrU32(s any, off any) any {
	b0 := func() any { if (off < alLen(s)) { return alAt(s, off) }; return 0 }()
	b1 := func() any { if ((off + 1) < alLen(s)) { return alAt(s, (off + 1)) }; return 0 }()
	b2 := func() any { if ((off + 2) < alLen(s)) { return alAt(s, (off + 2)) }; return 0 }()
	b3 := func() any { if ((off + 3) < alLen(s)) { return alAt(s, (off + 3)) }; return 0 }()
	return (b0 + (256 * (b1 + (256 * (b2 + (256 * b3))))))
}

// Materialize the NUL-terminated string `s` at `[sp + off..]` with movz/movk + str-w (uses x12).
// local
func xaA64aeStackStr(acc any, s any, off any) any {
	if (off > alLen(s)) {
		return acc
	} else {
		return xaA64aeStackStr(
			alCons([]any{alSym("str-w"), 12, 31, off}, xaBeA64EmitImm64Onto(12, xaA64aeStrU32(s, off), acc)),
			s,
			(off + 4),
		)
	}
}

// Emit `x = rotl(x, n)` on 4 lanes through the temporary `t` (rotate by 16 is one REV32 on halfwords).
// local
func xaA64ccRot(acc any, x any, t any, n any) any {
	if (n == 16) {
		return alCons([]any{alSym("v-rev32-h"), x, x}, acc)
	} else {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-shl-s4"), t, x, n}, __th_1)
		__th_3 := alCons([]any{alSym("v-sri-s4"), t, x, (32 - n)}, __th_2)
		return alCons([]any{alSym("v-mov"), x, t}, __th_3)
	}
}

// Emit `w[x] += w[y]` (4 lanes) for every quarter round in `qs`.
// local
func xaA64ccAdds(acc any, qs any, x any, y any) any {
	if (qs == nil) {
		return acc
	} else {
		return xaA64ccAdds(
			alCons([]any{alSym("v-add"), alSym("s4"), nth(x, alHead(qs)), nth(x, alHead(qs)), nth(y, alHead(qs))}, acc),
			alTail(qs),
			x,
			y,
		)
	}
}

// Emit `w[z] ^= w[x]` for every quarter round in `qs`.
// local
func xaA64ccEors(acc any, qs any, z any, x any) any {
	if (qs == nil) {
		return acc
	} else {
		return xaA64ccEors(
			alCons([]any{alSym("v-eor"), nth(z, alHead(qs)), nth(z, alHead(qs)), nth(x, alHead(qs))}, acc),
			alTail(qs),
			z,
			x,
		)
	}
}

// Rotate word `z` of every quarter round in `qs` by `n`, each through its own temporary from v`t`.
// local
func xaA64ccRots(acc any, qs any, z any, n any, t any) any {
	if (qs == nil) {
		return acc
	} else {
		return xaA64ccRots(xaA64ccRot(acc, nth(z, alHead(qs)), t, n), alTail(qs), z, n, (t + 1))
	}
}

// Emit one ChaCha20 step `w[x] += w[y]; w[z] ^= w[x]; w[z] <<<= n` for every quarter round in `qs` (temporaries
// v16..v19).
// local
func xaA64ccStep(acc any, qs any, x any, y any, z any, n any) any {
	return xaA64ccRots(xaA64ccEors(xaA64ccAdds(acc, qs, x, y), qs, z, x), qs, z, n, 16)
}

// Emit the 4 quarter rounds `qs` (each (a b c d) word registers) interleaved step by step.
// local
func xaA64ccQr4(acc any, qs any) any {
	a0 := xaA64ccStep(acc, qs, 0, 1, 3, 16)
	a1 := xaA64ccStep(a0, qs, 2, 3, 1, 12)
	a2 := xaA64ccStep(a1, qs, 0, 1, 3, 8)
	return xaA64ccStep(a2, qs, 2, 3, 1, 7)
}

// Emit one double round: 4 column quarter rounds, then 4 diagonal ones.
// local
func xaA64ccDround(acc any) any {
	return xaA64ccQr4(
		xaA64ccQr4(
			acc,
			[]any{[]any{0, 4, 8, 12}, []any{1, 5, 9, 13}, []any{2, 6, 10, 14}, []any{3, 7, 11, 15}},
		),
		[]any{[]any{0, 5, 10, 15}, []any{1, 6, 11, 12}, []any{2, 7, 8, 13}, []any{3, 4, 9, 14}},
	)
}

// Emit `[sp + off] = splat(w9)` through v16.
// local
func xaA64ccSplat(acc any, off any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-dup-gpr"), alSym("s4"), 16, 9}, __th_1)
	return alCons([]any{alSym("str-q"), 16, 31, off}, __th_2)
}

// Emit the splats of the 32-bit words at `[base + 4 i]`, i = 0.., into frame slots from `off`.
// local
func xaA64ccSplatWords(acc any, base any, i any, n any, off any) any {
	if (i >= n) {
		return acc
	} else {
		return xaA64ccSplatWords(
			xaA64ccSplat(alCons([]any{alSym("ldr-w"), 9, base, (4 * i)}, acc), (off + (16 * i))),
			base,
			(i + 1),
			n,
			off,
		)
	}
}

// Emit the sigma constant splats into frame slots 0..3.
// local
func xaA64ccSigma(acc any, ws any, i any) any {
	if (ws == nil) {
		return acc
	} else {
		return xaA64ccSigma(
			xaA64ccSplat(xaBeA64EmitImm64Onto(9, alHead(ws), acc), (16 * i)),
			alTail(ws),
			(i + 1),
		)
	}
}

// Emit the initial state splats, with block counters 0..3 (x15 = ctx).
// local
func xaA64ccSetup(acc any) any {
	a0 := xaA64ccSigma(acc, []any{1634760805, 857760878, 2036477234, 1797285236}, 0)
	a1 := xaA64ccSplatWords(alCons([]any{alSym("ldr-x"), 10, 15, 0}, a0), 10, 0, 8, 64)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-dup-gpr"), alSym("s4"), 16, 9}, __th_2)
		__th_4 := alCons([]any{alSym("movz"), 10, 1, 0}, __th_3)
		__th_5 := alCons([]any{alSym("v-ins-s"), 16, 10, 1}, __th_4)
		__th_6 := alCons([]any{alSym("movz"), 10, 2, 0}, __th_5)
		__th_7 := alCons([]any{alSym("v-ins-s"), 16, 10, 2}, __th_6)
		__th_8 := alCons([]any{alSym("movz"), 10, 3, 0}, __th_7)
		__th_9 := alCons([]any{alSym("v-ins-s"), 16, 10, 3}, __th_8)
		return alCons([]any{alSym("str-q"), 16, 31, 192}, __th_9)
	}()
	return xaA64ccSplatWords(alCons([]any{alSym("ldr-x"), 10, 15, 8}, a2), 10, 0, 3, 208)
}

// Load two starting words at a time, or add them back to the corresponding round results.
// local
func xaA64ccWords(acc any, i any, add any) any {
	if (i >= 16) {
		return acc
	} else {
		return xaA64ccWords(
			func() any {
				if alTruthy(add) {
					__th_1 := acc
					__th_2 := alCons([]any{alSym("ldp-q-off"), 16, 17, 31, i}, __th_1)
					__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), i, i, 16}, __th_2)
					return alCons([]any{alSym("v-add"), alSym("s4"), (i + 1), (i + 1), 17}, __th_3)
				} else {
					return alCons([]any{alSym("ldp-q-off"), i, (i + 1), 31, i}, acc)
				}
			}(),
			(i + 2),
			add,
		)
	}
}

// Transpose words 4g..4g+3 into group g of each of the four consecutive keystream blocks.
// local
func xaA64ccOutGroup(acc any, g any) any {
	w := (4 * g)
	off := (256 + (16 * g))
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-zip1-s4"), 16, w, (w + 1)}, __th_1)
	__th_3 := alCons([]any{alSym("v-zip2-s4"), 17, w, (w + 1)}, __th_2)
	__th_4 := alCons([]any{alSym("v-zip1-s4"), 18, (w + 2), (w + 3)}, __th_3)
	__th_5 := alCons([]any{alSym("v-zip2-s4"), 19, (w + 2), (w + 3)}, __th_4)
	__th_6 := alCons([]any{alSym("v-zip1-d"), 20, 16, 18}, __th_5)
	__th_7 := alCons([]any{alSym("v-zip2-d"), 21, 16, 18}, __th_6)
	__th_8 := alCons([]any{alSym("v-zip1-d"), 22, 17, 19}, __th_7)
	__th_9 := alCons([]any{alSym("v-zip2-d"), 23, 17, 19}, __th_8)
	__th_10 := alCons([]any{alSym("str-q"), 20, 31, off}, __th_9)
	__th_11 := alCons([]any{alSym("str-q"), 21, 31, (off + 64)}, __th_10)
	__th_12 := alCons([]any{alSym("str-q"), 22, 31, (off + 128)}, __th_11)
	return alCons([]any{alSym("str-q"), 23, 31, (off + 192)}, __th_12)
}

// Generate one four-block keystream batch (label prefix `p`) and continue with the pending payload chunk: `.La_cc`
// returns to `.La_cc_chunk` (x4 = 3: the first batch, back to `.La_cc_otk`), `.La_cd` to the open decrypt loop.
// local
func xaA64ccBatch(acc any, p any) any {
	a0 := xaA64ccWords(alCons([]any{alSym("lbl"), alCat(p, "_batch")}, acc), 0, nil)
	a1 := xaA64ccDround(
		func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("movz"), 14, 10, 0}, __th_1)
			return alCons([]any{alSym("lbl"), alCat(p, "_round")}, __th_2)
		}(),
	)
	a2 := xaA64ccWords(
		func() any {
			__th_1 := a1
			__th_2 := alCons([]any{alSym("sub-i"), 14, 14, 1}, __th_1)
			return alCons([]any{alSym("cbnz"), 14, alCat(p, "_round")}, __th_2)
		}(),
		0,
		true,
	)
	a3 := func() any {
		__th_1 := xaA64ccOutGroup(xaA64ccOutGroup(xaA64ccOutGroup(xaA64ccOutGroup(a2, 0), 1), 2), 3)
		__th_2 := alCons([]any{alSym("movz"), 14, 4, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-dup-gpr"), alSym("s4"), 16, 14}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-q"), 17, 31, 192}, __th_3)
		__th_5 := alCons([]any{alSym("v-add"), alSym("s4"), 17, 17, 16}, __th_4)
		__th_6 := alCons([]any{alSym("str-q"), 17, 31, 192}, __th_5)
		return alCons([]any{alSym("movz"), 3, 256, 0}, __th_6)
	}()
	if alEqual(p, ".La_cd") {
		return alCons([]any{alSym("b"), ".La_cd_chunk"}, a3)
	} else {
		__th_1 := a3
		__th_2 := alCons([]any{alSym("cmp-i"), 4, 3}, __th_1)
		__th_3 := alCons([]any{alSym("bcond"), "eq", ".La_cc_otk"}, __th_2)
		return alCons([]any{alSym("b"), ".La_cc_chunk"}, __th_3)
	}
}

// Clamp the one-time r from keystream block 0, save the pad s at [sp + 528], and zero the Poly1305 accumulator.
// local
func xaA64ccPolyKey(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_cc_otk"}, __th_1)
	__th_3 := alCons([]any{alSym("ldr-x"), 6, 31, 272}, __th_2)
	__th_4 := alCons([]any{alSym("ldr-x"), 7, 31, 280}, __th_3)
	__th_5 := alCons([]any{alSym("str-x"), 6, 31, 528}, __th_4)
	__th_6 := alCons([]any{alSym("str-x"), 7, 31, 536}, __th_5)
	__th_7 := xaBeA64EmitImm64Onto(16, 1152921487695413247, __th_6)
	__th_8 := alCons([]any{alSym("ldr-x"), 11, 31, 256}, __th_7)
	__th_9 := alCons([]any{alSym("ldr-x"), 12, 31, 264}, __th_8)
	__th_10 := alCons([]any{alSym("and-r"), 11, 11, 16}, __th_9)
	__th_11 := alCons([]any{alSym("and-r"), 12, 12, 16}, __th_10)
	__th_12 := alCons([]any{alSym("and-bm"), 12, 12, 62, 61}, __th_11)
	__th_13 := alCons([]any{alSym("add-r-lsr"), 13, 12, 12, 2}, __th_12)
	__th_14 := alCons([]any{alSym("movz"), 8, 0, 0}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 9, 0, 0}, __th_14)
	return alCons([]any{alSym("movz"), 10, 0, 0}, __th_15)
}

// Add block x7:x6 and its implicit 2^128 bit, then multiply by r and fold bits above 130 back with factor 5.
// r1 is a multiple of four, hence terms crossing bit 128 use s1 = 5*r1/4. As on x86-64, the reduced high limb
// is at most 4, so before multiplication h2 <= 6 and h2*r0, h2*s1 and the top product word fit in 64 bits.
// local
func xaA64ccPolyBlock(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_cc_poly"}, __th_1)
	__th_3 := alCons([]any{alSym("adds-r"), 8, 8, 6}, __th_2)
	__th_4 := alCons([]any{alSym("adcs"), 9, 9, 7}, __th_3)
	__th_5 := alCons([]any{alSym("adc"), 10, 10, 31}, __th_4)
	__th_6 := alCons([]any{alSym("add-i"), 10, 10, 1}, __th_5)
	__th_7 := alCons([]any{alSym("mul"), 14, 8, 11}, __th_6)
	__th_8 := alCons([]any{alSym("umulh"), 16, 8, 11}, __th_7)
	__th_9 := alCons([]any{alSym("mul"), 7, 9, 13}, __th_8)
	__th_10 := alCons([]any{alSym("umulh"), 6, 9, 13}, __th_9)
	__th_11 := alCons([]any{alSym("adds-r"), 14, 14, 7}, __th_10)
	__th_12 := alCons([]any{alSym("adc"), 16, 16, 6}, __th_11)
	__th_13 := alCons([]any{alSym("mul"), 7, 8, 12}, __th_12)
	__th_14 := alCons([]any{alSym("umulh"), 17, 8, 12}, __th_13)
	__th_15 := alCons([]any{alSym("mul"), 6, 9, 11}, __th_14)
	__th_16 := alCons([]any{alSym("umulh"), 9, 9, 11}, __th_15)
	__th_17 := alCons([]any{alSym("adds-r"), 7, 7, 6}, __th_16)
	__th_18 := alCons([]any{alSym("adc"), 17, 17, 9}, __th_17)
	__th_19 := alCons([]any{alSym("mul"), 6, 10, 13}, __th_18)
	__th_20 := alCons([]any{alSym("adds-r"), 7, 7, 6}, __th_19)
	__th_21 := alCons([]any{alSym("adc"), 17, 17, 31}, __th_20)
	__th_22 := alCons([]any{alSym("mul"), 6, 10, 11}, __th_21)
	__th_23 := alCons([]any{alSym("adds-r"), 9, 16, 7}, __th_22)
	__th_24 := alCons([]any{alSym("adc"), 17, 17, 6}, __th_23)
	__th_25 := alCons([]any{alSym("ubfm"), 6, 17, 2, 63}, __th_24)
	__th_26 := alCons([]any{alSym("and-bm"), 10, 17, 0, 1}, __th_25)
	__th_27 := alCons([]any{alSym("add-r-lsl"), 6, 6, 6, 2}, __th_26)
	__th_28 := alCons([]any{alSym("adds-r"), 8, 14, 6}, __th_27)
	__th_29 := alCons([]any{alSym("adcs"), 9, 9, 31}, __th_28)
	__th_30 := alCons([]any{alSym("adc"), 10, 10, 31}, __th_29)
	__th_31 := alCons([]any{alSym("cmp-i"), 4, 2}, __th_30)
	return alCons([]any{alSym("bcond"), "ne", ".La_cc_next"}, __th_31)
}

// Read a whole AAD or payload chunk: phase 0 (AAD, or the open ciphertext pass) only authenticates it, the seal
// payload (phase 1) is transformed and the output authenticated.
// local
func xaA64ccChunks(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_cc_next"}, __th_1)
	__th_3 := alCons([]any{alSym("cbz"), 2, ".La_cc_phase"}, __th_2)
	__th_4 := alCons([]any{alSym("cbz"), 4, ".La_cc_chunk"}, __th_3)
	__th_5 := alCons([]any{alSym("cmp-i"), 3, 512}, __th_4)
	__th_6 := alCons([]any{alSym("bcond"), "hs", ".La_cc_batch"}, __th_5)
	__th_7 := alCons([]any{alSym("lbl"), ".La_cc_chunk"}, __th_6)
	__th_8 := alCons([]any{alSym("cmp-i"), 2, 16}, __th_7)
	__th_9 := alCons([]any{alSym("bcond"), "lo", ".La_cc_tail"}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-q"), 24, 0, 0}, __th_9)
	__th_11 := alCons([]any{alSym("add-i"), 0, 0, 16}, __th_10)
	__th_12 := alCons([]any{alSym("sub-i"), 2, 2, 16}, __th_11)
	__th_13 := alCons([]any{alSym("cbz"), 4, ".La_cc_auth"}, __th_12)
	__th_14 := alCons([]any{alSym("ubfm"), 17, 3, 0, 8}, __th_13)
	__th_15 := alCons([]any{alSym("ldr-rq"), 25, 31, 17, 0}, __th_14)
	__th_16 := alCons([]any{alSym("v-eor"), 25, 25, 24}, __th_15)
	__th_17 := alCons([]any{alSym("str-q"), 25, 1, 0}, __th_16)
	__th_18 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_17)
	__th_19 := alCons([]any{alSym("add-i"), 3, 3, 16}, __th_18)
	__th_20 := alCons([]any{alSym("v-mov"), 24, 25}, __th_19)
	__th_21 := alCons([]any{alSym("lbl"), ".La_cc_auth"}, __th_20)
	__th_22 := alCons([]any{alSym("v-umov-d"), 6, 24, 0}, __th_21)
	__th_23 := alCons([]any{alSym("v-umov-d"), 7, 24, 1}, __th_22)
	return alCons([]any{alSym("b"), ".La_cc_poly"}, __th_23)
}

// Transform the last 1..15 bytes without accessing past either buffer, and zero-pad the authentication block.
// local
func xaA64ccTail(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_cc_tail"}, __th_1)
	__th_3 := alCons([]any{alSym("str-x"), 31, 31, 512}, __th_2)
	__th_4 := alCons([]any{alSym("str-x"), 31, 31, 520}, __th_3)
	__th_5 := alCons([]any{alSym("movz"), 16, 0, 0}, __th_4)
	__th_6 := alCons([]any{alSym("lbl"), ".La_cc_tail_byte"}, __th_5)
	__th_7 := alCons([]any{alSym("ldr-rb"), 6, 0, 16, 0}, __th_6)
	__th_8 := alCons([]any{alSym("cbz"), 4, ".La_cc_tail_auth"}, __th_7)
	__th_9 := alCons([]any{alSym("add-r"), 17, 3, 16}, __th_8)
	__th_10 := alCons([]any{alSym("ubfm"), 17, 17, 0, 8}, __th_9)
	__th_11 := alCons([]any{alSym("ldr-rb"), 7, 31, 17, 0}, __th_10)
	__th_12 := alCons([]any{alSym("eor-r"), 7, 7, 6}, __th_11)
	__th_13 := alCons([]any{alSym("str-rb"), 7, 1, 16, 0}, __th_12)
	__th_14 := alCons([]any{alSym("cmp-i"), 5, 0}, __th_13)
	__th_15 := alCons([]any{alSym("csel"), 6, 7, 6, "eq"}, __th_14)
	__th_16 := alCons([]any{alSym("lbl"), ".La_cc_tail_auth"}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 14, 16, 512}, __th_16)
	__th_18 := alCons([]any{alSym("str-rb"), 6, 31, 14, 0}, __th_17)
	__th_19 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_18)
	__th_20 := alCons([]any{alSym("cmp-i"), 16, 15}, __th_19)
	__th_21 := alCons([]any{alSym("bcond"), "hs", ".La_cc_tail_done"}, __th_20)
	__th_22 := alCons([]any{alSym("cmp-r"), 16, 2}, __th_21)
	__th_23 := alCons([]any{alSym("bcond"), "lo", ".La_cc_tail_byte"}, __th_22)
	__th_24 := alCons([]any{alSym("lbl"), ".La_cc_tail_done"}, __th_23)
	__th_25 := alCons([]any{alSym("movz"), 2, 0, 0}, __th_24)
	__th_26 := alCons([]any{alSym("ldr-x"), 6, 31, 512}, __th_25)
	__th_27 := alCons([]any{alSym("ldr-x"), 7, 31, 520}, __th_26)
	return alCons([]any{alSym("b"), ".La_cc_poly"}, __th_27)
}

// End a phase: after the AAD, seal starts its payload and open hashes the input ciphertext first (x4 = 0, x3 = 1);
// then authenticate the original lengths as a final full block.
// local
func xaA64ccPhase(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_cc_phase"}, __th_1)
	__th_3 := alCons([]any{alSym("cbnz"), 4, ".La_cc_lengths"}, __th_2)
	__th_4 := alCons([]any{alSym("cmp-i"), 3, 1}, __th_3)
	__th_5 := alCons([]any{alSym("bcond"), "eq", ".La_cc_lengths"}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-x"), 0, 15, 32}, __th_5)
	__th_7 := alCons([]any{alSym("ldr-x"), 2, 15, 40}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 3, 1, 0}, __th_7)
	__th_9 := alCons([]any{alSym("cbnz"), 5, ".La_cc_next"}, __th_8)
	__th_10 := alCons([]any{alSym("movz"), 4, 1, 0}, __th_9)
	__th_11 := alCons([]any{alSym("ldr-x"), 1, 15, 48}, __th_10)
	__th_12 := alCons([]any{alSym("movz"), 3, 320, 0}, __th_11)
	__th_13 := alCons([]any{alSym("b"), ".La_cc_next"}, __th_12)
	__th_14 := alCons([]any{alSym("lbl"), ".La_cc_lengths"}, __th_13)
	__th_15 := alCons([]any{alSym("movz"), 4, 2, 0}, __th_14)
	__th_16 := alCons([]any{alSym("ldr-x"), 6, 15, 24}, __th_15)
	return alCons([]any{alSym("ldr-x"), 7, 15, 40}, __th_16)
}

// Freeze h modulo 2^130-5 and add the pad modulo 2^128. The open verdict follows both tag-word comparisons.
// local
func xaA64ccTag(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("movz"), 14, 5, 0}, __th_1)
	__th_3 := alCons([]any{alSym("adds-r"), 6, 8, 14}, __th_2)
	__th_4 := alCons([]any{alSym("adcs"), 7, 9, 31}, __th_3)
	__th_5 := alCons([]any{alSym("adc"), 10, 10, 31}, __th_4)
	__th_6 := alCons([]any{alSym("cmp-i"), 10, 4}, __th_5)
	__th_7 := alCons([]any{alSym("csel"), 8, 6, 8, "hs"}, __th_6)
	__th_8 := alCons([]any{alSym("csel"), 9, 7, 9, "hs"}, __th_7)
	__th_9 := alCons([]any{alSym("ldr-x"), 6, 31, 528}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-x"), 7, 31, 536}, __th_9)
	__th_11 := alCons([]any{alSym("adds-r"), 8, 8, 6}, __th_10)
	__th_12 := alCons([]any{alSym("adc"), 9, 9, 7}, __th_11)
	__th_13 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_12)
	__th_14 := alCons([]any{alSym("cbnz"), 5, ".La_cc_verify"}, __th_13)
	__th_15 := alCons([]any{alSym("ldr-x"), 14, 15, 56}, __th_14)
	__th_16 := alCons([]any{alSym("str-x"), 8, 14, 0}, __th_15)
	__th_17 := alCons([]any{alSym("str-x"), 9, 14, 8}, __th_16)
	__th_18 := alCons([]any{alSym("b"), ".La_cc_exit"}, __th_17)
	__th_19 := alCons([]any{alSym("lbl"), ".La_cc_verify"}, __th_18)
	__th_20 := alCons([]any{alSym("ldr-x"), 14, 15, 56}, __th_19)
	__th_21 := alCons([]any{alSym("ldr-x"), 6, 14, 0}, __th_20)
	__th_22 := alCons([]any{alSym("ldr-x"), 7, 14, 8}, __th_21)
	__th_23 := alCons([]any{alSym("eor-r"), 8, 8, 6}, __th_22)
	__th_24 := alCons([]any{alSym("eor-r"), 9, 9, 7}, __th_23)
	__th_25 := alCons([]any{alSym("orr-r"), 8, 8, 9}, __th_24)
	return alCons([]any{alSym("cbz"), 8, ".La_cc_decrypt"}, __th_25)
}

// A mismatch returns 0 with the output untouched (open has written nothing). A match decrypts the input into the
// output in a keystream-only loop of its own (from the kept first batch at offset 320, then `.La_cd_batch`), which
// never reaches the hashing or verdict code again, and returns 1.
// local
func xaA64ccOpenEnd(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("movz"), 0, 0, 0}, __th_1)
	__th_3 := alCons([]any{alSym("b"), ".La_cc_exit"}, __th_2)
	__th_4 := alCons([]any{alSym("lbl"), ".La_cc_decrypt"}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-x"), 0, 15, 32}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-x"), 2, 15, 40}, __th_5)
	__th_7 := alCons([]any{alSym("ldr-x"), 1, 15, 48}, __th_6)
	__th_8 := alCons([]any{alSym("movz"), 3, 320, 0}, __th_7)
	__th_9 := alCons([]any{alSym("lbl"), ".La_cd_next"}, __th_8)
	__th_10 := alCons([]any{alSym("cbz"), 2, ".La_cd_done"}, __th_9)
	__th_11 := alCons([]any{alSym("cmp-i"), 3, 512}, __th_10)
	__th_12 := alCons([]any{alSym("bcond"), "hs", ".La_cd_batch"}, __th_11)
	__th_13 := alCons([]any{alSym("lbl"), ".La_cd_chunk"}, __th_12)
	__th_14 := alCons([]any{alSym("cmp-i"), 2, 16}, __th_13)
	__th_15 := alCons([]any{alSym("bcond"), "lo", ".La_cd_tail"}, __th_14)
	__th_16 := alCons([]any{alSym("ldr-q"), 24, 0, 0}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 0, 0, 16}, __th_16)
	__th_18 := alCons([]any{alSym("sub-i"), 2, 2, 16}, __th_17)
	__th_19 := alCons([]any{alSym("ubfm"), 17, 3, 0, 8}, __th_18)
	__th_20 := alCons([]any{alSym("ldr-rq"), 25, 31, 17, 0}, __th_19)
	__th_21 := alCons([]any{alSym("v-eor"), 25, 25, 24}, __th_20)
	__th_22 := alCons([]any{alSym("str-q"), 25, 1, 0}, __th_21)
	__th_23 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_22)
	__th_24 := alCons([]any{alSym("add-i"), 3, 3, 16}, __th_23)
	__th_25 := alCons([]any{alSym("b"), ".La_cd_next"}, __th_24)
	__th_26 := alCons([]any{alSym("lbl"), ".La_cd_tail"}, __th_25)
	__th_27 := alCons([]any{alSym("movz"), 16, 0, 0}, __th_26)
	__th_28 := alCons([]any{alSym("lbl"), ".La_cd_byte"}, __th_27)
	__th_29 := alCons([]any{alSym("ldr-rb"), 6, 0, 16, 0}, __th_28)
	__th_30 := alCons([]any{alSym("add-r"), 17, 3, 16}, __th_29)
	__th_31 := alCons([]any{alSym("ubfm"), 17, 17, 0, 8}, __th_30)
	__th_32 := alCons([]any{alSym("ldr-rb"), 7, 31, 17, 0}, __th_31)
	__th_33 := alCons([]any{alSym("eor-r"), 7, 7, 6}, __th_32)
	__th_34 := alCons([]any{alSym("str-rb"), 7, 1, 16, 0}, __th_33)
	__th_35 := alCons([]any{alSym("add-i"), 16, 16, 1}, __th_34)
	__th_36 := alCons([]any{alSym("cmp-r"), 16, 2}, __th_35)
	__th_37 := alCons([]any{alSym("bcond"), "lo", ".La_cd_byte"}, __th_36)
	__th_38 := alCons([]any{alSym("lbl"), ".La_cd_done"}, __th_37)
	return alCons([]any{alSym("movz"), 0, 1, 0}, __th_38)
}

// Wipe starting words and keystream two vectors at a time with zero in v0.
// local
func xaA64ccWipePairs(acc any, i any) any {
	if (i >= 32) {
		return alCons([]any{alSym("str-q"), 0, 31, 528}, alCons([]any{alSym("str-q"), 0, 31, 512}, acc))
	} else {
		return xaA64ccWipePairs(alCons([]any{alSym("stp-q-off"), 0, 0, 31, i}, acc), (i + 2))
	}
}

// Emit the fused leaf with one NEON round loop, one Poly1305 block body and a shared wipe epilogue.
// local
func xaA64ccIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 64}, __th_1)
		__th_3 := alCons([]any{alSym("stp-d-off"), 8, 9, 31, 0}, __th_2)
		__th_4 := alCons([]any{alSym("stp-d-off"), 10, 11, 31, 2}, __th_3)
		__th_5 := alCons([]any{alSym("stp-d-off"), 12, 13, 31, 4}, __th_4)
		__th_6 := alCons([]any{alSym("stp-d-off"), 14, 15, 31, 6}, __th_5)
		__th_7 := alCons([]any{alSym("sub-i"), 31, 31, 544}, __th_6)
		return alCons([]any{alSym("mov-rr"), 15, 0}, __th_7)
	}()
	a1 := func() any {
		__th_1 := xaA64ccPolyKey(
			func() any {
				__th_1 := xaA64ccSetup(a0)
				__th_2 := alCons([]any{alSym("movz"), 4, 3, 0}, __th_1)
				return alCons([]any{alSym("b"), ".La_cc_batch"}, __th_2)
			}(),
		)
		__th_2 := alCons([]any{alSym("ldr-x"), 0, 15, 16}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-x"), 2, 15, 24}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-x"), 5, 15, 64}, __th_3)
		return alCons([]any{alSym("movz"), 4, 0, 0}, __th_4)
	}()
	a2 := xaA64ccPhase(xaA64ccTail(xaA64ccChunks(a1)))
	a3 := xaA64ccOpenEnd(xaA64ccTag(xaA64ccPolyBlock(a2)))
	wiped := xaA64ccWipePairs(xaA64aeWipeAllVregs(alCons([]any{alSym("lbl"), ".La_cc_exit"}, a3)), 0)
	a4 := func() any {
		__th_1 := wiped
		__th_2 := alCons([]any{alSym("add-i"), 31, 31, 544}, __th_1)
		__th_3 := alCons([]any{alSym("ldp-d-off"), 8, 9, 31, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldp-d-off"), 10, 11, 31, 2}, __th_3)
		__th_5 := alCons([]any{alSym("ldp-d-off"), 12, 13, 31, 4}, __th_4)
		__th_6 := alCons([]any{alSym("ldp-d-off"), 14, 15, 31, 6}, __th_5)
		__th_7 := alCons([]any{alSym("stp-q-off"), 0, 0, 31, 0}, __th_6)
		return alCons([]any{alSym("stp-q-off"), 0, 0, 31, 2}, __th_7)
	}()
	a5 := xaA64aeZeroGprs([]any{6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17}, a4)
	return reverse(
		xaA64ccBatch(
			xaA64ccBatch(
				func() any {
					__th_1 := a5
					__th_2 := alCons([]any{alSym("cmp-i"), 0, 0}, __th_1)
					__th_3 := alCons([]any{alSym("add-i"), 31, 31, 64}, __th_2)
					__th_4 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_3)
					return alCons([]any{alSym("ret")}, __th_4)
				}(),
				".La_cc",
			),
			".La_cd",
		),
	)
}

// Rotating working-state register roles (i0 i1 i2 i3 i4) of double round `d` (period 5).
// local
func xaA64aeSha512Roles(d any) any {
	return nth(
		alMod(d, 5),
		[]any{
			[]any{0, 1, 2, 3, 4},
			[]any{3, 0, 4, 2, 1},
			[]any{2, 3, 1, 4, 0},
			[]any{4, 2, 0, 1, 3},
			[]any{1, 4, 3, 0, 2},
		},
	)
}

// Message register holding words 2(d + k) and 2(d + k) + 1.
// local
func xaA64aeSha512Wreg(d any, k any) any {
	return (24 + alMod((d + k), 8))
}

// Emit double round `d` (rounds 2d, 2d + 1): add K + W, SHA512H / SHA512H2, and for d < 32 the SHA512SU0 / SHA512SU1
// expansion of the message pair used 8 double rounds later (K table base in x4).
// local
func xaA64aeSha512Dround(acc any, d any) any {
	r := xaA64aeSha512Roles(d)
	i0 := nth(0, r)
	i1 := nth(1, r)
	i2 := nth(2, r)
	i3 := nth(3, r)
	i4 := nth(4, r)
	w0 := xaA64aeSha512Wreg(d, 0)
	w1 := xaA64aeSha512Wreg(d, 1)
	w2 := xaA64aeSha512Wreg(d, 7)
	w3 := xaA64aeSha512Wreg(d, 4)
	w4 := xaA64aeSha512Wreg(d, 5)
	su := (d < 32)
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("ldr-q"), 16, 4, (16 * d)}, __th_1)
		__th_3 := alCons([]any{alSym("v-add"), alSym("d2"), 5, 16, w0}, __th_2)
		__th_4 := alCons([]any{alSym("v-ext"), 6, i2, i3, 8}, __th_3)
		__th_5 := alCons([]any{alSym("v-ext"), 5, 5, 5, 8}, __th_4)
		__th_6 := alCons([]any{alSym("v-ext"), 7, i1, i2, 8}, __th_5)
		return alCons([]any{alSym("v-add"), alSym("d2"), i3, i3, 5}, __th_6)
	}()
	a1 := func() any {
		if alTruthy(su) {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("v-ext"), 5, w3, w4, 8}, __th_1)
			return alCons([]any{alSym("v-sha512su0"), w0, w1}, __th_2)
		} else {
			return a0
		}
	}()
	a2 := alCons([]any{alSym("v-sha512h"), i3, 6, 7}, a1)
	a3 := func() any { if alTruthy(su) { return alCons([]any{alSym("v-sha512su1"), w0, w2, 5}, a2) }; return a2 }()
	__th_1 := a3
	__th_2 := alCons([]any{alSym("v-add"), alSym("d2"), i4, i1, i3}, __th_1)
	return alCons([]any{alSym("v-sha512h2"), i3, i1, i0}, __th_2)
}

// Emit double rounds d..39.
// local
func xaA64aeSha512Drounds(acc any, d any) any {
	if (d > 39) {
		return acc
	} else {
		return xaA64aeSha512Drounds(xaA64aeSha512Dround(acc, d), (d + 1))
	}
}

// Load message pair i..7 from `[x1 + 16 i]` into v(24 + i) and byte-reverse each 64-bit word.
// local
func xaA64aeLoadWq(acc any, i any) any {
	if (i > 7) {
		return acc
	} else {
		return xaA64aeLoadWq(
			func() any {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("ldr-q"), (24 + i), 1, (16 * i)}, __th_1)
				return alCons([]any{alSym("v-rev64"), (24 + i), (24 + i)}, __th_2)
			}(),
			(i + 1),
		)
	}
}

// Emit `movi vN.2d, #0` for each register in `regs`.
// local
func xaA64aeZeroVregs(acc any, regs any) any {
	if (regs == nil) {
		return acc
	} else {
		return xaA64aeZeroVregs(alCons([]any{alSym("v-movi0"), alHead(regs)}, acc), alTail(regs))
	}
}

// Emit `rt_sha512_blocks_hw` at label `lbl`; the scratch vector registers are zeroed before return.
// local
func xaA64aeSha512Ir(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("ldr-q"), 20, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 21, 0, 16}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-q"), 22, 0, 32}, __th_3)
		__th_5 := alCons([]any{alSym("ldr-q"), 23, 0, 48}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 4, 3}, __th_5)
		return alCons([]any{alSym("lbl"), ".La_sha512_blk"}, __th_6)
	}()
	a1 := xaA64aeLoadWq(a0, 0)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("add-i"), 1, 1, 128}, __th_1)
		__th_3 := alCons([]any{alSym("v-mov"), 0, 20}, __th_2)
		__th_4 := alCons([]any{alSym("v-mov"), 1, 21}, __th_3)
		__th_5 := alCons([]any{alSym("v-mov"), 2, 22}, __th_4)
		return alCons([]any{alSym("v-mov"), 3, 23}, __th_5)
	}()
	a3 := func() any {
		__th_1 := xaA64aeSha512Drounds(a2, 0)
		__th_2 := alCons([]any{alSym("v-add"), alSym("d2"), 20, 20, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-add"), alSym("d2"), 21, 21, 1}, __th_2)
		__th_4 := alCons([]any{alSym("v-add"), alSym("d2"), 22, 22, 2}, __th_3)
		__th_5 := alCons([]any{alSym("v-add"), alSym("d2"), 23, 23, 3}, __th_4)
		__th_6 := alCons([]any{alSym("sub-i"), 2, 2, 1}, __th_5)
		__th_7 := alCons([]any{alSym("cbnz"), 2, ".La_sha512_blk"}, __th_6)
		__th_8 := alCons([]any{alSym("str-q"), 20, 0, 0}, __th_7)
		__th_9 := alCons([]any{alSym("str-q"), 21, 0, 16}, __th_8)
		__th_10 := alCons([]any{alSym("str-q"), 22, 0, 32}, __th_9)
		return alCons([]any{alSym("str-q"), 23, 0, 48}, __th_10)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeZeroVregs(
				a3,
				[]any{0, 1, 2, 3, 4, 5, 6, 7, 16, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31},
			)
			__th_2 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_1)
			__th_3 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_2)
			return alCons([]any{alSym("ret")}, __th_3)
		}(),
	)
}

// Add flags for each required AT_HWCAP bit, stopping at the first missing bit.
// local
func xaA64aeCapFlags(caps any, retLbl any, acc any) any {
	if (caps == nil) {
		return acc
	} else {
		return xaA64aeCapFlags(
			alTail(caps),
			retLbl,
			alCons([]any{alSym("movz"), 0, nth(1, alHead(caps)), 0}, alCons([]any{alSym("tbz"), 11, caar(caps), retLbl}, acc)),
		)
	}
}

// Emit a Linux feature probe with an exact environment override. An embedding without saved envp stays portable.
// local
func xaA64aeCapProbe(lbl any, env any, caps any) any {
	a0 := xaA64aeStackStr(
		alCons([]any{alSym("sub-i"), 31, 31, 32}, []any{[]any{alSym("lbl"), lbl}}),
		env,
		0,
	)
	p := alCat(".La_", lbl)
	envLbl := alCat(p, "_env")
	cmpLbl := alCat(p, "_cmp")
	auxLbl := alCat(p, "_aux")
	retLbl := alCat(p, "_ret")
	return reverse(
		func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("adr-lbl"), 9, "rt_cli_envp"}, __th_1)
			__th_3 := alCons([]any{alSym("ldr-x"), 9, 9, 0}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_3)
			__th_5 := alCons([]any{alSym("cbz"), 9, retLbl}, __th_4)
			__th_6 := alCons([]any{alSym("lbl"), envLbl}, __th_5)
			__th_7 := alCons([]any{alSym("ldr-x"), 10, 9, 0}, __th_6)
			__th_8 := alCons([]any{alSym("add-i"), 9, 9, 8}, __th_7)
			__th_9 := alCons([]any{alSym("cbz"), 10, auxLbl}, __th_8)
			__th_10 := alCons([]any{alSym("movz"), 11, 0, 0}, __th_9)
			__th_11 := alCons([]any{alSym("lbl"), cmpLbl}, __th_10)
			__th_12 := alCons([]any{alSym("ldr-b"), 12, 10, 0}, __th_11)
			__th_13 := alCons([]any{alSym("ldr-rb"), 13, 31, 11, 0}, __th_12)
			__th_14 := alCons([]any{alSym("cmp-r"), 12, 13}, __th_13)
			__th_15 := alCons([]any{alSym("bcond"), "ne", envLbl}, __th_14)
			__th_16 := alCons([]any{alSym("cbz"), 13, retLbl}, __th_15)
			__th_17 := alCons([]any{alSym("add-i"), 10, 10, 1}, __th_16)
			__th_18 := alCons([]any{alSym("add-i"), 11, 11, 1}, __th_17)
			__th_19 := alCons([]any{alSym("cmp-i"), 11, (1 + alLen(env))}, __th_18)
			__th_20 := alCons([]any{alSym("bcond"), "lo", cmpLbl}, __th_19)
			__th_21 := alCons([]any{alSym("b"), retLbl}, __th_20)
			__th_22 := alCons([]any{alSym("lbl"), auxLbl}, __th_21)
			__th_23 := alCons([]any{alSym("ldr-x"), 10, 9, 0}, __th_22)
			__th_24 := alCons([]any{alSym("ldr-x"), 11, 9, 8}, __th_23)
			__th_25 := alCons([]any{alSym("add-i"), 9, 9, 16}, __th_24)
			__th_26 := alCons([]any{alSym("cbz"), 10, retLbl}, __th_25)
			__th_27 := alCons([]any{alSym("cmp-i"), 10, 16}, __th_26)
			__th_28 := alCons([]any{alSym("bcond"), "ne", auxLbl}, __th_27)
			__th_29 := xaA64aeCapFlags(caps, retLbl, __th_28)
			__th_30 := alCons([]any{alSym("lbl"), retLbl}, __th_29)
			__th_31 := alCons([]any{alSym("add-i"), 31, 31, 32}, __th_30)
			__th_32 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_31)
			return alCons([]any{alSym("ret")}, __th_32)
		}(),
	)
}

// Load or store the 25 lanes as individual 64-bit words, without reaching past the 200-byte state.
// local
func xaA64kkLanes(acc any, op any, i any) any {
	if (i == 25) {
		return acc
	} else {
		return xaA64kkLanes(alCons([]any{op, i, 0, (8 * i)}, acc), op, (i + 1))
	}
}

// Compute all five original column parities before changing any state lane.
// local
func xaA64kkParity(acc any, x any) any {
	if (x == 5) {
		return acc
	} else {
		c := (25 + x)
		return xaA64kkParity(
			func() any {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("v-eor3"), c, x, (x + 5), (x + 10)}, __th_1)
				return alCons([]any{alSym("v-eor3"), c, c, (x + 15), (x + 20)}, __th_2)
			}(),
			(x + 1),
		)
	}
}

// XOR theta's column adjustment into each of the five lanes of the column.
// local
func xaA64kkXorColumn(acc any, i any) any {
	if (i >= 25) {
		return acc
	} else {
		return xaA64kkXorColumn(alCons([]any{alSym("v-eor"), i, i, 30}, acc), (i + 5))
	}
}

// Apply theta to each column with D[x] = C[x-1] ^ rotl(C[x+1], 1).
// local
func xaA64kkTheta(acc any, x any) any {
	if (x == 5) {
		return acc
	} else {
		a0 := alCons([]any{alSym("v-rax1"), 30, (25 + alMod((x + 4), 5)), (25 + alMod((x + 1), 5))}, acc)
		return xaA64kkTheta(xaA64kkXorColumn(a0, x), (x + 1))
	}
}

// Walk the single 24-lane pi cycle backwards, so the source still holds its original value. Lane 0 is fixed;
// lane 1 was saved in v30 before it was overwritten on the first iteration.
// local
func xaA64kkRhopi(acc any, dst any, rho any) any {
	y := alMod(dst, 5)
	x := alMod((75 + (3 * (alWrap(alDiv((dst - y), 5)) - (3 * y)))), 5)
	src := (x + (5 * y))
	a0 := alCons([]any{
		alSym("v-xar"),
		dst,
		func() any { if (src == 1) { return 30 }; return src }(),
		31,
		(64 - nth(src, rho)),
	}, acc)
	if (src == 1) {
		return a0
	} else {
		return xaA64kkRhopi(a0, src, rho)
	}
}

// Update chi one row at a time, saving its first two lanes for the wraparound operands.
// local
func xaA64kkChi(acc any, i any) any {
	if (i == 25) {
		return acc
	} else {
		x := alMod(i, 5)
		a0 := func() any {
			if (x == 0) {
				__th_1 := acc
				__th_2 := alCons([]any{alSym("v-mov"), 25, i}, __th_1)
				return alCons([]any{alSym("v-mov"), 26, (i + 1)}, __th_2)
			} else {
				return acc
			}
		}()
		b1 := func() any { if (x == 4) { return 25 }; return (i + 1) }()
		b2 := func() any {
			if (x == 3) {
				return 25
			} else if (x == 4) {
				return 26
			} else {
				return (i + 2)
			}
		}()
		return xaA64kkChi(alCons([]any{alSym("v-bcax"), i, i, b2, b1}, a0), (i + 1))
	}
}

// Emit a constant-time 24-round Keccak permutation for rt_keccak1x_hw(stp, round-constants).
// local
func xaA64kkIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("sub-i"), 31, 31, 64}, __th_1)
		__th_3 := alCons([]any{alSym("stp-d-off"), 8, 9, 31, 0}, __th_2)
		__th_4 := alCons([]any{alSym("stp-d-off"), 10, 11, 31, 2}, __th_3)
		__th_5 := alCons([]any{alSym("stp-d-off"), 12, 13, 31, 4}, __th_4)
		return alCons([]any{alSym("stp-d-off"), 14, 15, 31, 6}, __th_5)
	}()
	a1 := func() any {
		__th_1 := xaA64kkLanes(a0, alSym("ldr-d"), 0)
		__th_2 := alCons([]any{alSym("movz"), 2, 24, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-movi0"), 31}, __th_2)
		return alCons([]any{alSym("lbl"), ".La_keccak_round"}, __th_3)
	}()
	a2 := alCons([]any{alSym("v-mov"), 30, 1}, xaA64kkTheta(xaA64kkParity(a1, 0), 0))
	a3 := func() any {
		__th_1 := xaA64kkChi(xaA64kkRhopi(a2, 1, xaAirRtW1dKkRho()), 0)
		__th_2 := alCons([]any{alSym("ldr-d"), 30, 1, 0}, __th_1)
		__th_3 := alCons([]any{alSym("v-eor"), 0, 0, 30}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 1, 1, 8}, __th_3)
		__th_5 := alCons([]any{alSym("sub-i"), 2, 2, 1}, __th_4)
		return alCons([]any{alSym("cbnz"), 2, ".La_keccak_round"}, __th_5)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeWipeAllVregs(xaA64kkLanes(a3, alSym("str-d"), 0))
			__th_2 := alCons([]any{alSym("ldp-d-off"), 8, 9, 31, 0}, __th_1)
			__th_3 := alCons([]any{alSym("ldp-d-off"), 10, 11, 31, 2}, __th_2)
			__th_4 := alCons([]any{alSym("ldp-d-off"), 12, 13, 31, 4}, __th_3)
			__th_5 := alCons([]any{alSym("ldp-d-off"), 14, 15, 31, 6}, __th_4)
			__th_6 := alCons([]any{alSym("str-q"), 0, 31, 0}, __th_5)
			__th_7 := alCons([]any{alSym("str-q"), 0, 31, 16}, __th_6)
			__th_8 := alCons([]any{alSym("str-q"), 0, 31, 32}, __th_7)
			__th_9 := alCons([]any{alSym("str-q"), 0, 31, 48}, __th_8)
			__th_10 := alCons([]any{alSym("add-i"), 31, 31, 64}, __th_9)
			__th_11 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_10)
			__th_12 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_11)
			return alCons([]any{alSym("ret")}, __th_12)
		}(),
	)
}

// Form the low 64 bits of each product from the low product and the two cross products.
// local
func xaA64pqMul(d any, a any, b any, acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("v-rev64-s4"), 16, b}, __th_1)
	__th_3 := alCons([]any{alSym("v-mul"), alSym("s4"), 16, a, 16}, __th_2)
	__th_4 := alCons([]any{alSym("v-addp-s4"), 16, 16, 16}, __th_3)
	__th_5 := alCons([]any{alSym("v-uzp1-s4"), 17, a, a}, __th_4)
	__th_6 := alCons([]any{alSym("v-uzp1-s4"), 18, b, b}, __th_5)
	__th_7 := alCons([]any{alSym("v-umull-s2"), d, 17, 18}, __th_6)
	__th_8 := alCons([]any{alSym("v-shll-s2"), 16, 16}, __th_7)
	return alCons([]any{alSym("v-add"), alSym("d2"), d, d, 16}, __th_8)
}

// Emit a signed right shift, optionally wrapping its input to a signed 61-bit fixnum first.
// local
func xaA64pqShift(d any, src any, sh any, wrap any, acc any) any {
	if alTruthy(wrap) {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-shl-d2"), d, src, 3}, __th_1)
		return alCons([]any{alSym("v-sshr"), alSym("d2"), d, d, (sh + 3)}, __th_2)
	} else {
		return alCons([]any{alSym("v-sshr"), alSym("d2"), d, src, sh}, acc)
	}
}

// Emit Montgomery reduction using q in v21.2s and the low-word inverse in v22.2s.
// local
func xaA64pqMont(d any, src any, kem any, wrap any, acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-uzp1-s4"), 16, src, src}, __th_1)
		return alCons([]any{alSym("v-mul"), alSym("s2"), 16, 16, 22}, __th_2)
	}()
	a1 := func() any {
		if alTruthy(kem) {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("v-shl-s2"), 16, 16, 16}, __th_1)
			return alCons([]any{alSym("v-sshr"), alSym("s2"), 16, 16, 16}, __th_2)
		} else {
			return a0
		}
	}()
	return xaA64pqShift(
		d,
		d,
		func() any { if alTruthy(kem) { return 16 }; return 32 }(),
		wrap,
		func() any {
			__th_1 := a1
			__th_2 := alCons([]any{alSym("v-smull-s2"), 16, 16, 21}, __th_1)
			return alCons([]any{alSym("v-sub"), alSym("d2"), d, src, 16}, __th_2)
		}(),
	)
}

// Broadcast a nonnegative 32-bit constant through x12.
// local
func xaA64pqConst(arr any, vd any, n any, acc any) any {
	a0 := alCons([]any{alSym("movz"), 12, (n & 65535), 0}, acc)
	return alCons([]any{alSym("v-dup-gpr"), arr, vd, 12}, func() any { if (n > 65535) { return alCons([]any{alSym("movk"), 12, alShr(n, 16), 1}, a0) }; return a0 }())
}

// Set up the modulus, Montgomery inverse and rounded reduction constants.
// local
func xaA64pqConstants(kem any, acc any) any {
	q := func() any { if alTruthy(kem) { return 3329 }; return 8380417 }()
	__th_1 := acc
	__th_2 := xaA64pqConst(alSym("d2"), 20, q, __th_1)
	__th_3 := alCons([]any{alSym("v-dup-gpr"), alSym("s2"), 21, 12}, __th_2)
	__th_4 := xaA64pqConst(
		alSym("s2"),
		22,
		func() any { if alTruthy(kem) { return 62209 }; return 58728449 }(),
		__th_3,
	)
	return xaA64pqConst(
		alSym("d2"),
		23,
		func() any { if alTruthy(kem) { return 33554432 }; return 4194304 }(),
		__th_4,
	)
}

// Emit ML-DSA reduce32 or ML-KEM Barrett on d. Wrapped reduce32 is used by pqmul.
// local
func xaA64pqReduce(d any, kem any, wrap any, acc any) any {
	a0 := func() any { if alTruthy(kem) { return xaA64pqMul(19, d, 24, acc) }; return alCons([]any{alSym("v-mov"), 19, d}, acc) }()
	a1 := func() any {
		__th_1 := a0
		__th_2 := alCons([]any{alSym("v-add"), alSym("d2"), 19, 19, 23}, __th_1)
		__th_3 := xaA64pqShift(19, 19, func() any { if alTruthy(kem) { return 26 }; return 23 }(), wrap, __th_2)
		__th_4 := xaA64pqMul(19, 19, 20, __th_3)
		return alCons([]any{alSym("v-sub"), alSym("d2"), d, d, 19}, __th_4)
	}()
	if alTruthy(wrap) {
		return xaA64pqShift(d, d, 0, true, a1)
	} else {
		return a1
	}
}

// Emit one butterfly on v0, v1 using the broadcast twiddle in v25.
// The two ML-KEM inverse layers that reduce their sum are selected by public step.
// local
func xaA64pqButterfly(p any, kem any, inv any, acc any) any {
	if alTruthy(inv) {
		a0 := func() any {
			__th_1 := acc
			__th_2 := alCons([]any{alSym("v-add"), alSym("d2"), 2, 0, 1}, __th_1)
			__th_3 := alCons(func() any { if alTruthy(kem) { return []any{alSym("v-sub"), alSym("d2"), 1, 1, 0} }; return []any{alSym("v-sub"), alSym("d2"), 1, 0, 1} }(), __th_2)
			__th_4 := xaA64pqMul(1, 1, 25, __th_3)
			return xaA64pqMont(1, 1, kem, nil, __th_4)
		}()
		a1 := func() any {
			if alTruthy(kem) {
				__th_1 := a0
				__th_2 := alCons([]any{alSym("cmp-i"), 3, 64}, __th_1)
				__th_3 := alCons([]any{alSym("bcond"), "eq", alCat(p, "red")}, __th_2)
				__th_4 := alCons([]any{alSym("cmp-i"), 3, 256}, __th_3)
				__th_5 := alCons([]any{alSym("bcond"), "ne", alCat(p, "sum")}, __th_4)
				return alCons([]any{alSym("lbl"), alCat(p, "red")}, __th_5)
			} else {
				return a0
			}
		}()
		__th_1 := a1
		__th_2 := xaA64pqReduce(2, kem, nil, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), alCat(p, "sum")}, __th_2)
		return alCons([]any{alSym("v-mov"), 0, 2}, __th_3)
	} else {
		a0 := func() any {
			__th_1 := acc
			__th_2 := xaA64pqMul(1, 1, 25, __th_1)
			__th_3 := xaA64pqMont(1, 1, kem, nil, __th_2)
			__th_4 := alCons([]any{alSym("v-sub"), alSym("d2"), 2, 0, 1}, __th_3)
			__th_5 := alCons([]any{alSym("v-add"), alSym("d2"), 0, 0, 1}, __th_4)
			return alCons([]any{alSym("v-mov"), 1, 2}, __th_5)
		}()
		if alTruthy(kem) {
			return a0
		} else {
			__th_1 := a0
			__th_2 := xaA64pqReduce(0, nil, nil, __th_1)
			return xaA64pqReduce(1, nil, nil, __th_2)
		}
	}
}

// Load or store the two butterfly sides. ML-DSA's step 1 uses one lane from each side.
// local
func xaA64pqNttIo(p any, kem any, store any, acc any) any {
	qop := func() any { if alTruthy(store) { return alSym("str-q") }; return alSym("ldr-q") }()
	dop := func() any { if alTruthy(store) { return alSym("str-d") }; return alSym("ldr-d") }()
	wide := alCat(p, func() any { if alTruthy(store) { return "storeq" }; return "loadq" }())
	end := alCat(p, func() any { if alTruthy(store) { return "stored" }; return "loadd" }())
	a0 := func() any {
		if alTruthy(kem) {
			return acc
		} else {
			__th_1 := acc
			__th_2 := alCons([]any{alSym("cmp-i"), 3, 8}, __th_1)
			__th_3 := alCons([]any{alSym("bcond"), "ne", wide}, __th_2)
			__th_4 := alCons([]any{dop, 0, 4, 0}, __th_3)
			__th_5 := alCons([]any{dop, 1, 5, 0}, __th_4)
			__th_6 := alCons([]any{alSym("b"), end}, __th_5)
			return alCons([]any{alSym("lbl"), wide}, __th_6)
		}
	}()
	__th_1 := a0
	__th_2 := alCons([]any{qop, 0, 4, 0}, __th_1)
	__th_3 := alCons([]any{qop, 1, 5, 0}, __th_2)
	return alCons([]any{alSym("lbl"), end}, __th_3)
}

// Emit the public layer, block and butterfly loops for one transform.
// x3 is step in bytes, x4/x5 walk each block, x6 is the lower half's end and x9 walks zetas.
// local
func xaA64pqNttLayers(p any, kem any, inv any, acc any) any {
	a0 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("add-i"), 7, 0, 2048}, __th_1)
		__th_3 := alCons([]any{
			alSym("movz"),
			3,
			func() any { if alTruthy(inv) { return func() any { if alTruthy(kem) { return 16 }; return 8 }() }; return 1024 }(),
			0,
		}, __th_2)
		__th_4 := alCons(func() any { if alTruthy(inv) { return []any{alSym("movz"), 10, func() any { if alTruthy(kem) { return 127 }; return 255 }(), 0} }; return []any{alSym("add-i"), 9, 2, 4} }(), __th_3)
		__th_5 := alCons([]any{alSym("lbl"), alCat(p, "layer")}, __th_4)
		__th_6 := alCons([]any{alSym("mov-rr"), 4, 0}, __th_5)
		return alCons([]any{alSym("movz"), 11, 16, 0}, __th_6)
	}()
	a1 := func() any {
		if alTruthy(kem) {
			return a0
		} else {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("cmp-i"), 3, 8}, __th_1)
			__th_3 := alCons([]any{alSym("bcond"), "ne", alCat(p, "stride")}, __th_2)
			__th_4 := alCons([]any{alSym("movz"), 11, 8, 0}, __th_3)
			return alCons([]any{alSym("lbl"), alCat(p, "stride")}, __th_4)
		}
	}()
	a2 := func() any { if alTruthy(inv) { return alCons([]any{alSym("add-r-lsl"), 9, 2, 10, 2}, a1) }; return a1 }()
	a3 := func() any {
		__th_1 := a2
		__th_2 := alCons([]any{alSym("lbl"), alCat(p, "block")}, __th_1)
		__th_3 := alCons([]any{alSym("add-r"), 5, 4, 3}, __th_2)
		__th_4 := alCons([]any{alSym("mov-rr"), 6, 5}, __th_3)
		__th_5 := alCons([]any{alSym("ldrsw-x"), 12, 9, 0}, __th_4)
		return alCons(func() any { if alTruthy(inv) { return []any{alSym("sub-i"), 9, 9, 4} }; return []any{alSym("add-i"), 9, 9, 4} }(), __th_5)
	}()
	a4 := func() any { if (alTruthy(inv) && (!alTruthy(kem))) { return alCons([]any{alSym("neg-r"), 12, 12}, a3) }; return a3 }()
	a5 := func() any {
		__th_1 := a4
		__th_2 := alCons([]any{alSym("v-dup-gpr"), alSym("d2"), 25, 12}, __th_1)
		__th_3 := alCons([]any{alSym("lbl"), alCat(p, "pair")}, __th_2)
		__th_4 := xaA64pqNttIo(p, kem, nil, __th_3)
		__th_5 := xaA64pqButterfly(p, kem, inv, __th_4)
		__th_6 := xaA64pqNttIo(p, kem, true, __th_5)
		__th_7 := alCons([]any{alSym("add-r"), 4, 4, 11}, __th_6)
		__th_8 := alCons([]any{alSym("add-r"), 5, 5, 11}, __th_7)
		__th_9 := alCons([]any{alSym("cmp-r"), 4, 6}, __th_8)
		__th_10 := alCons([]any{alSym("bcond"), "ne", alCat(p, "pair")}, __th_9)
		__th_11 := alCons([]any{alSym("mov-rr"), 4, 5}, __th_10)
		__th_12 := alCons([]any{alSym("cmp-r"), 4, 7}, __th_11)
		return alCons([]any{alSym("bcond"), "ne", alCat(p, "block")}, __th_12)
	}()
	if alTruthy(inv) {
		__th_1 := a5
		__th_2 := alCons([]any{alSym("ubfm"), 10, 10, 1, 63}, __th_1)
		__th_3 := alCons([]any{alSym("add-r"), 3, 3, 3}, __th_2)
		__th_4 := alCons([]any{alSym("cmp-i"), 3, func() any { if alTruthy(kem) { return 1024 }; return 2048 }()}, __th_3)
		return alCons([]any{alSym("bcond"), "ne", alCat(p, "layer")}, __th_4)
	} else {
		__th_1 := a5
		__th_2 := alCons([]any{alSym("ubfm"), 3, 3, 1, 63}, __th_1)
		__th_3 := alCons([]any{alSym("cmp-i"), 3, func() any { if alTruthy(kem) { return 16 }; return 8 }()}, __th_2)
		return alCons([]any{alSym("bcond"), "hs", alCat(p, "layer")}, __th_3)
	}
}

// Finish the ML-KEM inverse with layer 128 fused with its two Montgomery scales.
// local
func xaA64pqKemInvFinal(acc any, p any) any {
	__th_1 := acc
	__th_2 := xaA64pqConst(alSym("d2"), 25, 1441, __th_1)
	__th_3 := xaA64pqConst(alSym("d2"), 26, 1397, __th_2)
	__th_4 := alCons([]any{alSym("mov-rr"), 4, 0}, __th_3)
	__th_5 := alCons([]any{alSym("add-i"), 5, 0, 1024}, __th_4)
	__th_6 := alCons([]any{alSym("mov-rr"), 6, 5}, __th_5)
	__th_7 := alCons([]any{alSym("lbl"), alCat(p, "scale")}, __th_6)
	__th_8 := alCons([]any{alSym("ldr-q"), 0, 4, 0}, __th_7)
	__th_9 := alCons([]any{alSym("ldr-q"), 1, 5, 0}, __th_8)
	__th_10 := alCons([]any{alSym("v-add"), alSym("d2"), 2, 0, 1}, __th_9)
	__th_11 := alCons([]any{alSym("v-sub"), alSym("d2"), 1, 1, 0}, __th_10)
	__th_12 := xaA64pqMul(0, 2, 25, __th_11)
	__th_13 := xaA64pqMul(1, 1, 26, __th_12)
	__th_14 := xaA64pqMont(0, 0, true, nil, __th_13)
	__th_15 := xaA64pqMont(1, 1, true, nil, __th_14)
	__th_16 := alCons([]any{alSym("str-q"), 0, 4, 0}, __th_15)
	__th_17 := alCons([]any{alSym("str-q"), 1, 5, 0}, __th_16)
	__th_18 := alCons([]any{alSym("add-i"), 4, 4, 16}, __th_17)
	__th_19 := alCons([]any{alSym("add-i"), 5, 5, 16}, __th_18)
	__th_20 := alCons([]any{alSym("cmp-r"), 4, 6}, __th_19)
	return alCons([]any{alSym("bcond"), "ne", alCat(p, "scale")}, __th_20)
}

// Finish the remaining modes with the scalar routine's last reduction/scale and fixnum normalization.
// local
func xaA64pqNttFinal(p any, kem any, inv any, acc any) any {
	if (alTruthy(kem) && alTruthy(inv)) {
		return xaA64pqKemInvFinal(acc, p)
	} else {
		a0 := func() any { if alTruthy(inv) { return xaA64pqConst(alSym("d2"), 25, 41978, acc) }; return acc }()
		a1 := func() any {
			__th_1 := a0
			__th_2 := alCons([]any{alSym("mov-rr"), 4, 0}, __th_1)
			__th_3 := alCons([]any{alSym("lbl"), alCat(p, "scale")}, __th_2)
			return alCons([]any{alSym("ldr-q"), 0, 4, 0}, __th_3)
		}()
		a2 := func() any {
			if alTruthy(inv) {
				__th_1 := a1
				__th_2 := xaA64pqMul(0, 0, 25, __th_1)
				return xaA64pqMont(0, 0, nil, nil, __th_2)
			} else if alTruthy(kem) {
				return xaA64pqReduce(0, true, nil, a1)
			} else {
				return a1
			}
		}()
		__th_1 := a2
		__th_2 := xaA64pqShift(0, 0, 0, true, __th_1)
		__th_3 := alCons([]any{alSym("str-q"), 0, 4, 0}, __th_2)
		__th_4 := alCons([]any{alSym("add-i"), 4, 4, 16}, __th_3)
		__th_5 := alCons([]any{alSym("cmp-r"), 4, 7}, __th_4)
		return alCons([]any{alSym("bcond"), "ne", alCat(p, "scale")}, __th_5)
	}
}

// Emit one NTT mode and share register clearing and return across all four modes.
// local
func xaA64pqNttMode(p any, kem any, inv any, acc any) any {
	a0 := xaA64pqConstants(kem, alCons([]any{alSym("lbl"), p}, acc))
	a1 := func() any { if alTruthy(kem) { return xaA64pqConst(alSym("d2"), 24, 20159, a0) }; return a0 }()
	__th_1 := a1
	__th_2 := xaA64pqNttLayers(p, kem, inv, __th_1)
	__th_3 := xaA64pqNttFinal(p, kem, inv, __th_2)
	return alCons([]any{alSym("b"), ".La_pqn_done"}, __th_3)
}

// Clear the vector registers that held polynomial data before returning.
// local
func xaA64pqClear(regs any, acc any) any {
	return xaA64aeZeroVregs(acc, regs)
}

// Emit rt_ntt_avx2 (vp, mode, zetas, x86_aux) -> 1 for a validated mode 0..3.
// local
func xaA64pqNttIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("cbz"), 1, ".La_pqn_df"}, __th_1)
			__th_3 := alCons([]any{alSym("cmp-i"), 1, 1}, __th_2)
			__th_4 := alCons([]any{alSym("bcond"), "eq", ".La_pqn_di"}, __th_3)
			__th_5 := alCons([]any{alSym("cmp-i"), 1, 2}, __th_4)
			__th_6 := alCons([]any{alSym("bcond"), "eq", ".La_pqn_kf"}, __th_5)
			__th_7 := alCons([]any{alSym("b"), ".La_pqn_ki"}, __th_6)
			__th_8 := xaA64pqNttMode(".La_pqn_df", nil, nil, __th_7)
			__th_9 := xaA64pqNttMode(".La_pqn_di", nil, true, __th_8)
			__th_10 := xaA64pqNttMode(".La_pqn_kf", true, nil, __th_9)
			__th_11 := xaA64pqNttMode(".La_pqn_ki", true, true, __th_10)
			__th_12 := alCons([]any{alSym("lbl"), ".La_pqn_done"}, __th_11)
			__th_13 := xaA64pqClear([]any{0, 1, 2, 16, 17, 18, 19, 25}, __th_12)
			__th_14 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_13)
			__th_15 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_14)
			return alCons([]any{alSym("ret")}, __th_15)
		}(),
	)
}

// Emit ML-DSA pointwise multiplication, optionally accumulating with reduce32.
// Offsets are traversed in increasing order as in the portable runtime.
// local
func xaA64pqMulDsa(acc any) any {
	__th_1 := acc
	__th_2 := xaA64pqConstants(nil, __th_1)
	__th_3 := alCons([]any{alSym("add-i"), 6, 0, 2048}, __th_2)
	__th_4 := alCons([]any{alSym("lbl"), ".La_pqm_dsa"}, __th_3)
	__th_5 := alCons([]any{alSym("ldr-q"), 0, 1, 0}, __th_4)
	__th_6 := alCons([]any{alSym("ldr-q"), 1, 2, 0}, __th_5)
	__th_7 := xaA64pqMul(0, 0, 1, __th_6)
	__th_8 := xaA64pqMont(0, 0, nil, true, __th_7)
	__th_9 := alCons([]any{alSym("cbz"), 3, ".La_pqm_store"}, __th_8)
	__th_10 := alCons([]any{alSym("ldr-q"), 1, 0, 0}, __th_9)
	__th_11 := alCons([]any{alSym("v-add"), alSym("d2"), 0, 0, 1}, __th_10)
	__th_12 := xaA64pqReduce(0, nil, true, __th_11)
	__th_13 := alCons([]any{alSym("lbl"), ".La_pqm_store"}, __th_12)
	__th_14 := alCons([]any{alSym("str-q"), 0, 0, 0}, __th_13)
	__th_15 := alCons([]any{alSym("add-i"), 0, 0, 16}, __th_14)
	__th_16 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_15)
	__th_17 := alCons([]any{alSym("add-i"), 2, 2, 16}, __th_16)
	__th_18 := alCons([]any{alSym("cmp-r"), 0, 6}, __th_17)
	__th_19 := alCons([]any{alSym("bcond"), "ne", ".La_pqm_dsa"}, __th_18)
	return alCons([]any{alSym("b"), ".La_pqm_done"}, __th_19)
}

// Emit one ML-KEM coefficient pair at a time, summing products over the public term count first.
// v4 holds S00/S11; v5 holds the two halves of S01 until their horizontal sum.
// local
func xaA64pqMulKem(acc any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("lbl"), ".La_pqm_kem"}, __th_1)
	__th_3 := xaA64pqConstants(true, __th_2)
	__th_4 := alCons([]any{alSym("ubfm"), 3, 3, 2, 63}, __th_3)
	__th_5 := alCons([]any{alSym("add-i"), 6, 0, 2048}, __th_4)
	__th_6 := alCons([]any{alSym("lbl"), ".La_pqm_pair"}, __th_5)
	__th_7 := alCons([]any{alSym("mov-rr"), 7, 1}, __th_6)
	__th_8 := alCons([]any{alSym("mov-rr"), 9, 2}, __th_7)
	__th_9 := alCons([]any{alSym("mov-rr"), 10, 3}, __th_8)
	__th_10 := alCons([]any{alSym("v-movi0"), 4}, __th_9)
	__th_11 := alCons([]any{alSym("v-movi0"), 5}, __th_10)
	__th_12 := alCons([]any{alSym("lbl"), ".La_pqm_term"}, __th_11)
	__th_13 := alCons([]any{alSym("ldr-q"), 0, 7, 0}, __th_12)
	__th_14 := alCons([]any{alSym("ldr-q"), 1, 9, 0}, __th_13)
	__th_15 := xaA64pqMul(2, 0, 1, __th_14)
	__th_16 := alCons([]any{alSym("v-add"), alSym("d2"), 4, 4, 2}, __th_15)
	__th_17 := alCons([]any{alSym("v-ext"), 1, 1, 1, 8}, __th_16)
	__th_18 := xaA64pqMul(2, 0, 1, __th_17)
	__th_19 := alCons([]any{alSym("v-add"), alSym("d2"), 5, 5, 2}, __th_18)
	__th_20 := alCons([]any{alSym("add-r"), 7, 7, 4}, __th_19)
	__th_21 := alCons([]any{alSym("add-i"), 9, 9, 2048}, __th_20)
	__th_22 := alCons([]any{alSym("sub-i"), 10, 10, 1}, __th_21)
	__th_23 := alCons([]any{alSym("cbnz"), 10, ".La_pqm_term"}, __th_22)
	__th_24 := alCons([]any{alSym("ldrsw-x"), 12, 5, 0}, __th_23)
	__th_25 := alCons([]any{alSym("v-dup-gpr"), alSym("d2"), 25, 12}, __th_24)
	__th_26 := alCons([]any{alSym("v-dup-elt"), alSym("d2"), 0, 4, 1}, __th_25)
	__th_27 := xaA64pqMont(0, 0, true, true, __th_26)
	__th_28 := xaA64pqMul(0, 0, 25, __th_27)
	__th_29 := alCons([]any{alSym("v-add"), alSym("d2"), 0, 0, 4}, __th_28)
	__th_30 := alCons([]any{alSym("v-ext"), 1, 5, 5, 8}, __th_29)
	__th_31 := alCons([]any{alSym("v-add"), alSym("d2"), 1, 1, 5}, __th_30)
	__th_32 := xaA64pqMont(0, 0, true, true, __th_31)
	__th_33 := xaA64pqMont(1, 1, true, true, __th_32)
	__th_34 := alCons([]any{alSym("v-zip1-d"), 0, 0, 1}, __th_33)
	__th_35 := alCons([]any{alSym("str-q"), 0, 0, 0}, __th_34)
	__th_36 := alCons([]any{alSym("add-i"), 0, 0, 16}, __th_35)
	__th_37 := alCons([]any{alSym("add-i"), 1, 1, 16}, __th_36)
	__th_38 := alCons([]any{alSym("add-i"), 2, 2, 16}, __th_37)
	__th_39 := alCons([]any{alSym("add-i"), 5, 5, 8}, __th_38)
	__th_40 := alCons([]any{alSym("cmp-r"), 0, 6}, __th_39)
	return alCons([]any{alSym("bcond"), "ne", ".La_pqm_pair"}, __th_40)
}

// Emit rt_pqmul_avx2 (d, a, b, ctl, a_stride, signed_zetas) -> 1 for the validated spec.
// local
func xaA64pqMulIr(lbl any) any {
	return reverse(
		func() any {
			__th_1 := []any{[]any{alSym("lbl"), lbl}}
			__th_2 := alCons([]any{alSym("cmp-i"), 3, 2}, __th_1)
			__th_3 := alCons([]any{alSym("bcond"), "hs", ".La_pqm_kem"}, __th_2)
			__th_4 := xaA64pqMulDsa(__th_3)
			__th_5 := xaA64pqMulKem(__th_4)
			__th_6 := alCons([]any{alSym("lbl"), ".La_pqm_done"}, __th_5)
			__th_7 := xaA64pqClear([]any{0, 1, 2, 4, 5, 16, 17, 18, 19, 25}, __th_6)
			__th_8 := alCons([]any{alSym("movz"), 0, 1, 0}, __th_7)
			__th_9 := alCons([]any{alSym("str-x"), 31, 28, 224}, __th_8)
			return alCons([]any{alSym("ret")}, __th_9)
		}(),
	)
}

// Hand-written AArch64 IR for the `a64-aead-hw` runtime stub `fname`, labelled `lbl`; raises for unknown names.
func xaA64AeadLeafIr(fname any, lbl any) any {
	if alEqual(fname, "rt_aead_hw_probe") {
		return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_AEAD=1", []any{[]any{1, 65}, []any{3, 65}, []any{4, 67}})
	} else if alEqual(fname, "rt_aead_aes128_ecb_hw") {
		return xaA64aeEcbIr(lbl)
	} else if alEqual(fname, "rt_aead_aes_ecb_hw") {
		return xaA64aeEcbGenIr(lbl)
	} else if alEqual(fname, "rt_aead_aes128_cbcmac_hw") {
		return xaA64aeCbcmacIr(lbl)
	} else if alEqual(fname, "rt_aead_aes128_ctr_hw") {
		return xaA64aeCtrIr(lbl)
	} else if alEqual(fname, "rt_aead_aes128_gcm_hw") {
		return xaA64aeGcmIr(lbl, 10, ".La_g128")
	} else if alEqual(fname, "rt_aead_aes256_gcm_hw") {
		return xaA64aeGcmIr(lbl, 14, ".La_g256")
	} else if alEqual(fname, "rt_aead_chacha20_avx2") {
		return xaA64ccIr(lbl)
	} else if alEqual(fname, "rt_sha512_hw_probe") {
		return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_SHA=1", []any{[]any{21, 3}})
	} else if alEqual(fname, "rt_pqc_hw_probe") {
		return xaA64aeCapProbe(lbl, "ALIEN_NO_HW_PQC=1", []any{[]any{1, 3}, []any{17, 7}})
	} else if alEqual(fname, "rt_keccak1x_hw") {
		return xaA64kkIr(lbl)
	} else if alEqual(fname, "rt_ntt_avx2") {
		return alCons([]any{alSym("lbl"), "rt_ntt_a64"}, xaA64pqNttIr(lbl))
	} else if alEqual(fname, "rt_pqmul_avx2") {
		return alCons([]any{alSym("lbl"), "rt_pqmul_a64"}, xaA64pqMulIr(lbl))
	} else if alEqual(fname, "rt_sha512_blocks_hw") {
		return xaA64aeSha512Ir(lbl)
	} else {
		panic(alCat("xa-a64-aead-leaf-ir: unknown AEAD leaf ", fname))
	}
}

// Materialize a 32-bit SHA-1 round constant (`lo` | `hi << 16`) broadcast across all 4S lanes of `vreg`.
// local
func xaA64Sha1K(acc any, vreg any, lo any, hi any) any {
	__th_1 := acc
	__th_2 := alCons([]any{alSym("movz"), 3, lo, 0}, __th_1)
	__th_3 := alCons([]any{alSym("movk"), 3, hi, 1}, __th_2)
	return alCons([]any{alSym("v-dup-gpr"), alSym("s4"), vreg, 3}, __th_3)
}

// Emit one 4-round ARMv8 SHA-1 group g (0..19) with inline SHA1SU0/SHA1SU1 schedule update onto reversed acc.
// local
func xaA64Sha1Group(acc any, g any) any {
	m0 := (4 + (g & 3))
	m1 := (4 + ((g + 1) & 3))
	m2 := (4 + ((g + 2) & 3))
	m3 := (4 + ((g + 3) & 3))
	kreg := (16 + alDiv(g, 5))
	eCur := func() any { if ((g & 1) == 0) { return 1 }; return 2 }()
	eNxt := func() any { if ((g & 1) == 0) { return 2 }; return 1 }()
	op := func() any {
		if (g < 5) {
			return alSym("v-sha1c")
		} else if (g < 10) {
			return alSym("v-sha1p")
		} else if (g < 15) {
			return alSym("v-sha1m")
		} else {
			return alSym("v-sha1p")
		}
	}()
	a1 := func() any {
		__th_1 := acc
		__th_2 := alCons([]any{alSym("v-add"), alSym("s4"), 3, m0, kreg}, __th_1)
		__th_3 := alCons([]any{alSym("v-sha1h"), eNxt, 0}, __th_2)
		return alCons([]any{op, 0, eCur, 3}, __th_3)
	}()
	if (g < 16) {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("v-sha1su0"), m0, m1, m2}, __th_1)
		return alCons([]any{alSym("v-sha1su1"), m0, m3}, __th_2)
	} else {
		return a1
	}
}

// Tail-recursively emit all 20 4-round ARMv8 SHA-1 groups (rounds 0..79).
// local
func xaA64Sha1Groups(acc any, g any) any {
	if (g >= 20) {
		return acc
	} else {
		return xaA64Sha1Groups(xaA64Sha1Group(acc, g), (g + 1))
	}
}

// Emit the frameless ARMv8.0-Crypto multi-block SHA-1 leaf at label `lbl`; zeroes scratch vector regs before ret.
func xaA64Sha1HwIr(lbl any) any {
	a0 := func() any {
		__th_1 := []any{[]any{alSym("lbl"), lbl}}
		__th_2 := alCons([]any{alSym("cmp-i"), 2, 0}, __th_1)
		return alCons([]any{alSym("bcond"), "le", ".La_sha1_done"}, __th_2)
	}()
	a1 := xaA64Sha1K(
		xaA64Sha1K(xaA64Sha1K(xaA64Sha1K(a0, 16, 31129, 23170), 17, 60321, 28377), 18, 48348, 36635),
		19,
		49622,
		51810,
	)
	a2 := func() any {
		__th_1 := a1
		__th_2 := alCons([]any{alSym("movz"), 3, 0, 0}, __th_1)
		__th_3 := alCons([]any{alSym("ldr-q"), 0, 0, 0}, __th_2)
		__th_4 := alCons([]any{alSym("ldr-s"), 1, 0, 16}, __th_3)
		__th_5 := alCons([]any{alSym("lbl"), ".La_sha1_blk"}, __th_4)
		__th_6 := alCons([]any{alSym("v-mov"), 20, 0}, __th_5)
		__th_7 := alCons([]any{alSym("v-mov"), 21, 1}, __th_6)
		__th_8 := alCons([]any{alSym("ldr-q"), 4, 1, 0}, __th_7)
		__th_9 := alCons([]any{alSym("v-rev32"), 4, 4}, __th_8)
		__th_10 := alCons([]any{alSym("ldr-q"), 5, 1, 16}, __th_9)
		__th_11 := alCons([]any{alSym("v-rev32"), 5, 5}, __th_10)
		__th_12 := alCons([]any{alSym("ldr-q"), 6, 1, 32}, __th_11)
		__th_13 := alCons([]any{alSym("v-rev32"), 6, 6}, __th_12)
		__th_14 := alCons([]any{alSym("ldr-q"), 7, 1, 48}, __th_13)
		__th_15 := alCons([]any{alSym("v-rev32"), 7, 7}, __th_14)
		return alCons([]any{alSym("add-i"), 1, 1, 64}, __th_15)
	}()
	a3 := func() any {
		__th_1 := xaA64Sha1Groups(a2, 0)
		__th_2 := alCons([]any{alSym("v-add"), alSym("s4"), 0, 0, 20}, __th_1)
		__th_3 := alCons([]any{alSym("v-add"), alSym("s4"), 1, 1, 21}, __th_2)
		__th_4 := alCons([]any{alSym("subs-i"), 2, 2, 1}, __th_3)
		__th_5 := alCons([]any{alSym("bcond"), "ne", ".La_sha1_blk"}, __th_4)
		__th_6 := alCons([]any{alSym("str-q"), 0, 0, 0}, __th_5)
		return alCons([]any{alSym("str-s"), 1, 0, 16}, __th_6)
	}()
	return reverse(
		func() any {
			__th_1 := xaA64aeZeroVregs(a3, []any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21})
			__th_2 := alCons([]any{alSym("lbl"), ".La_sha1_done"}, __th_1)
			return alCons([]any{alSym("ret")}, __th_2)
		}(),
	)
}

