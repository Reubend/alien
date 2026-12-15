// [Alien pure view (go) | 49 fns, 0 structs | 0 effectful]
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
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts)))
// macro
func xavAmirNeg(name any, fnLbl any, metaNgc any, noguard any, insts ...any) any {
	return alQuasiquote(alList(alSym("cons"), alUnquote(name), alList(alSym("list"), alList(alSym("quote"), alSym("xa-air-mir-dump")), "neg", nil, nil, alList(alSym("list"), alList(alSym("list"), alUnquote(fnLbl), alUnquote(metaNgc), 80, alUnquote(noguard), alList(alSym("list"), alUnquoteSplice(insts)))))))
}

// Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
// Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
// macro
func xavCdAdr(cd any) any {
	return alQuasiquote(alList(alSym("fxand"), alList(alSym("fxshr"), alUnquote(cd), 21), 65535))
}

// Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`.
// macro
func xavCdPtr60(cd any) any {
	return alQuasiquote(alList(alSym("fxand"), alList(alSym("fxshr"), alUnquote(cd), 37), 65535))
}

// Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`.
// macro
func xavCdK57P(cd any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd), 9007199254740992), 0)))
}

// Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`.
// macro
func xavCdK58P(cd any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd), 18014398509481984), 0)))
}

// Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`.
// macro
func xavCdK59P(cd any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd), 36028797018963968), 0)))
}

// Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it.
// macro
func xavCdNp60P(cd any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd), 72057594037927936), 0)))
}

// Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`.
// macro
func xavCdClrAdr(cd any, mask any) any {
	return alQuasiquote(alList(alSym("fxand"), alUnquote(cd), alList(alSym("fxxor"), alList(alSym("fxshl"), alUnquote(mask), 21), -1)))
}

// Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`.
// macro
func xavCdClrPtr60(cd any, mask any) any {
	return alQuasiquote(alList(alSym("fxand"), alUnquote(cd), alList(alSym("fxxor"), alList(alSym("fxshl"), alUnquote(mask), 37), -1)))
}

// True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
// pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
// macro
func xavNilmP(nfx any, r any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alList(alSym("fxshr"), alUnquote(nfx), 16), alList(alSym("xav-bitm"), alUnquote(r))), 0)))
}

// Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0.
// local
func xavNilsmBit(roff int64) int64 {
	if (((roff & 7) == 0) && (roff <= -16) && (roff >= -232)) {
		return alWrap(alShl(1, alWrap((32 + alShr(alWrap((-16 - roff)), 3)))))
	} else {
		return 0
	}
}

// True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59).
func xavNilsmP(nfx int64, roff int64) bool {
	b := xavNilsmBit(roff)
	return ((!(b == 0)) && (!((nfx & b) == 0)))
}

// Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5).
func xavNilmPut(nfx int64, r int64, flag bool) int64 {
	b := alWrap(alShl(xavBitm(r), 16))
	if (alTruthy(flag) && (!(r == 4)) && (!(r == 5))) {
		return (nfx | b)
	} else {
		return (nfx & (b ^ -1))
	}
}

// Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`.
func xavNilsmPut(nfx int64, roff int64, flag bool) int64 {
	b := xavNilsmBit(roff)
	if (b == 0) {
		return nfx
	} else if alTruthy(flag) {
		return (nfx | b)
	} else {
		return (nfx & (b ^ -1))
	}
}

// Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`.
// local
func xavNilsmClrRangeLoop(nfx int64, o int64, hi int64) int64 {
	if ((o >= hi) || (o > -16)) {
		return nfx
	} else {
		return xavNilsmClrRangeLoop((nfx & (xavNilsmBit(o) ^ -1)), alWrap((o + 8)), hi)
	}
}

// Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`.
func xavNilsmClrRange(nfx int64, lo int64, hi int64) int64 {
	if ((alShr(nfx, 32) == 0) || (lo >= hi) || (lo >= -8) || (hi <= -232)) {
		return nfx
	} else {
		o0 := xavAlignDown8(lo)
		return xavNilsmClrRangeLoop(nfx, func() any { if (o0 < -232) { return -232 }; return o0 }(), hi)
	}
}

// Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`).
func xavNilsmClrSlots(slots XaiIntList, nfx int64) int64 {
	if ((slots == nil) || (alShr(nfx, 32) == 0)) {
		return nfx
	} else {
		return xavNilsmClrSlots(alTail(slots), xavNilsmPut(nfx, alHead(slots), nil))
	}
}

// Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59).
func xavNfxClrMask(nfx int64, m int64) int64 {
	m16 := (m & 65535)
	return (nfx & ((m16 | alWrap(alShl(m16, 16))) ^ -1))
}

// Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`).
func xavNfxMerge(a int64, b int64) int64 {
	return (((a & 65535) | (b & 65535)) | ((a & b) & -65536))
}

// Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`).
func xavNilmStepPop(nfx int64, r int64, framed bool, poff int64, rtag any) int64 {
	n0 := xavNfxPut(
		nfx,
		r,
		alAnd(
			framed,
			func() any {
				return ((!(r == 5)) && (poff <= -16) && (alEq(rtag, alSym("nfx")) || alEq(rtag, alSym("nfx-nil"))))
			},
		),
	)
	if (r == 5) {
		return (n0 & 4294967295)
	} else {
		return xavNilsmPut(
			xavNilmPut(
				n0,
				r,
				alAnd(
					framed,
					func() any {
						return alAnd((poff <= -16), func() any { return xavNilsmP(nfx, poff) })
					},
				),
			),
			poff,
			nil,
		)
	}
}

// Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
// Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
// only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
func xavAmirStepNilm(ins []any, st XaiAmirSt, wmask int64, nfx0 int64) int64 {
	op := alHead(ins)
	old := alAt(st, 9)
	if ((alShr(old, 16) == 0) &&
		(!((op == 4) && alEqual(xavI2(ins), 7))) &&
		(!((op == 142) && alEqual(xavI3(ins), 7)))) {
		return (nfx0 & 65535)
	} else {
		rsp := alAt(st, 0)
		framed := xavFlagPm(alAt(st, 2), 1)
		fpm := alAt(st, 10)
		base := ((nfx0 & 65535) | (old & ((65535 | alWrap(alShl((wmask & 65535), 16))) ^ -1)))
		__xar_case_k := op
		switch __xar_case_k {
		case 4:
			if alEqual(xavI2(ins), 7) {
				return xavNilmPut(base, xavI1(ins), true)
			} else {
				return base
			}
		case 1:
			return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI2(ins)))
		case 2:
			be := xavFpBaseEa(xavI2(ins), rsp, framed, fpm)
			if (alTruthy(framed) && numberp(be)) {
				return xavNilmPut(base, xavI1(ins), xavNilsmP(old, alWrap((alWrap((be + xavI3(ins))) + 8))))
			} else {
				return base
			}
		case 3, 142:
			be := xavFpBaseEa(xavI1(ins), rsp, framed, fpm)
			if (alEq(be, alSym("raw")) || ((!alTruthy(framed)) && (!(be == nil)))) {
				return (base & 4294967295)
			} else if (alTruthy(framed) && numberp(be)) {
				roff := alWrap((alWrap((be + xavI2(ins))) + 8))
				if (!(xavNilsmBit(roff) == 0)) {
					return xavNilsmPut(
						base,
						roff,
						func() any { if (op == 142) { return alEqual(xavI3(ins), 7) }; return xavNilmP(old, xavI3(ins)) }(),
					)
				} else {
					return xavNilsmClrRange(base, roff, alWrap((roff + 8)))
				}
			} else {
				return base
			}
		case 76:
			return xavNilmPut(
				base,
				xavI2(ins),
				alAnd(xavNilmP(old, xavI2(ins)), func() any { return xavNilmP(old, xavI3(ins)) }),
			)
		case 11, 12, 32, 33:
			if alEqual(xavI2(ins), 0) {
				return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI1(ins)))
			} else {
				return base
			}
		case 34, 35, 36:
			if (func() any { if (op == 34) { return (xavI2(ins) & 63) }; return xavI2(ins) }() == 0) {
				return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI1(ins)))
			} else {
				return base
			}
		case 14:
			if alEqual(xavI3(ins), 0) {
				return xavNilmPut(base, xavI1(ins), xavNilmP(old, xavI2(ins)))
			} else {
				return base
			}
		case 63, 64:
			return (base & 4294967295)
		default:
			mkind, mb, md, mw := xavAmirMemInfo(ins)
			if (mkind == 7) {
				return (base & 4294967295)
			} else if ((mkind == 4) || (mkind == 5)) {
				be := xavFpBaseEa(mb, rsp, framed, fpm)
				if (alEq(be, alSym("raw")) || ((!alTruthy(framed)) && (!(be == nil)))) {
					return (base & 4294967295)
				} else if (alTruthy(framed) && numberp(be)) {
					roff := alWrap((alWrap((be + md)) + 8))
					return xavNilsmClrRange(base, roff, alWrap((roff + mw)))
				} else {
					return base
				}
			} else {
				return base
			}
		}
	}
}

// Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
// (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
// so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
func xavAmirFixedAdrMask(fpm XaiFpMap) int64 {
	if alTruthy(xavFpmBareP(fpm)) {
		return 12336
	} else {
		nhr := alMapGetOr(fpm, 39, 0)
		return (48 | (func() any { if ((nhr & 1) == 0) { return 4096 }; return 0 }() | func() any { if ((nhr & 2) == 0) { return 8192 }; return 0 }()))
	}
}

// True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
// `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
// local
func xavAmirAdrRegP(r int64, amask int64, aux int64, fpm XaiFpMap, cd int64) bool {
	b := xavBitm(r)
	if alTruthy(xavFpmBareP(fpm)) {
		return (!(((12336 | (amask | ((alShr(aux, 32) & 65535) | xavCdAdr(cd)))) & b) == 0))
	} else {
		return ((!(((xavAmirFixedAdrMask(fpm) | (amask | ((alShr(aux, 32) & 65535) | xavCdAdr(cd)))) & b) == 0)) ||
			alHas(fpm, r) ||
			alHas(fpm, alWrap((r + 16))) ||
			(!(((alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) & b) == 0)))
	}
}

// Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`.
// local
func xavAmirAdrFpmAnyP(mask int64, fpm XaiFpMap, r int64) bool {
	if ((r >= 16) || (mask == 0)) {
		return nil
	} else if ((!((mask & xavBitm(r)) == 0)) && (alHas(fpm, r) || alHas(fpm, alWrap((r + 16))))) {
		return true
	} else {
		return xavAmirAdrFpmAnyP(mask, fpm, alWrap((r + 1)))
	}
}

// True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first.
// local
func xavAmirAdrAnyP(mask int64, amask int64, aux int64, fpm XaiFpMap, cd int64, r int64) bool {
	if (mask == 0) {
		return nil
	} else {
		emptyP := xavFpmBareP(fpm)
		fastMask := (func() any { if alTruthy(emptyP) { return 12336 }; return xavAmirFixedAdrMask(fpm) }() | (amask | ((alShr(aux, 32) & 65535) | (xavCdAdr(cd) | func() any { if alTruthy(emptyP) { return 0 }; return (alMapGetOr(fpm, 36, 0) | alMapGetOr(fpm, 37, 0)) }()))))
		if (!((mask & fastMask) == 0)) {
			return true
		} else if alTruthy(emptyP) {
			return nil
		} else {
			return xavAmirAdrFpmAnyP(mask, fpm, r)
		}
	}
}

// True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
// as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
func xavAmirNfxPtrP(nfx int64, cd int64, r int64) bool {
	return (!(((nfx & xavCdPtr60(cd)) & xavBitm(r)) == 0))
}

// True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot.
// local
func xavAmirAdrXmmWordsP(o int64, end int64, rslots XaiRslotsMap) bool {
	if (o >= end) {
		return nil
	} else if (((o >= -8) && (o < 16)) ||
		alTruthy(func() any {
			rt := xavRsGet(rslots, o)
			return (alEq(rt, alSym("adr")) || alEq(rt, alSym("clob")) || alEq(rt, alSym("nfx")))
		}())) {
		return true
	} else {
		return xavAmirAdrXmmWordsP(alWrap((o + 8)), end, rslots)
	}
}

// True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM.
// local
func xavAmirAdrXmmLdBeP(be any, off int64, w int64, framed bool, rslots XaiRslotsMap) bool {
	return ((!(be == nil)) &&
		(alEq(be, alSym("raw")) ||
			(!alTruthy(framed)) ||
			alTruthy(func() any {
				roff := alWrap((alWrap((be + off)) + 8))
				return alOr(
					(!((roff & 7) == 0)),
					func() any {
						return xavAmirAdrXmmWordsP(roff, alWrap((roff + w)), rslots)
					},
				)
			}())))
}

// Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
// keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
// is marked raw and `cd.adr` while `cd.k57` is set).
func xavAmirAdrStoreRange(o int64, hi int64, rslots XaiRslotsMap) XaiRslotsMap {
	if ((o >= hi) || (o >= -8)) {
		return rslots
	} else if alTruthy(func() any {
		rt := xavRsGet(rslots, o)
		return (alEq(rt, alSym("uninit")) || alEq(rt, alSym("clob")))
	}()) {
		return xavAmirAdrStoreRange(alWrap((o + 8)), hi, rslots)
	} else {
		return xavAmirAdrStoreRange(alWrap((o + 8)), hi, xavRsPut(rslots, o, alSym("adr")))
	}
}

// Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
// keeping `'clob` dead spills at the top of the lattice.
func xavAmirAdrStoreRangeAll(o int64, hi int64, rslots XaiRslotsMap) XaiRslotsMap {
	if ((o >= hi) || (o >= -8)) {
		return rslots
	} else if alEq(xavRsGet(rslots, o), alSym("clob")) {
		return xavAmirAdrStoreRangeAll(alWrap((o + 8)), hi, rslots)
	} else {
		return xavAmirAdrStoreRangeAll(alWrap((o + 8)), hi, xavRsPut(rslots, o, alSym("adr")))
	}
}

// True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
// multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
// local
func xavAmirTcAnyWordP(off int64, w int64) bool {
	end := alWrap((off + w))
	return (((off < 232) && (end > 216)) || ((off < 336) && (end > 328)))
}

// True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word.
// local
func xavAmirTcbAnyWordP(base int64, off int64, w int64, fpm XaiFpMap) bool {
	p := xavFpmTcProv(fpm, base)
	return (pairp(p) &&
		alEq(alHead(p), alSym("tcb")) &&
		numberp(alTail(p)) &&
		numberp(off) &&
		(off >= -1000000000) &&
		(off <= 1000000000) &&
		alTruthy(xavAmirTcAnyWordP(alWrap((alTail(p) + off)), w)))
}

// True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
// pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
// local
func xavAmirAdrTaintSrcP(r int64, rsp int64, framed bool, amask int64, aux int64, nfx int64, fpm XaiFpMap, cd int64) bool {
	return ((alTruthy(xavAmirAdrRegP(r, amask, aux, fpm, cd)) || alTruthy(xavAmirNfxPtrP(nfx, cd, r))) &&
		(xavFpBaseEa(r, rsp, framed, fpm) == nil) &&
		(xavFpmTcProv(fpm, r) == nil))
}

// True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
// (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
// local
func xavAmirAdrSpanBadP(o int64, end int64, rslots XaiRslotsMap) bool {
	if (o >= end) {
		return nil
	} else if (o > -16) {
		return true
	} else {
		rt := xavRsGet(rslots, o)
		if (alEq(rt, true) || alEq(rt, alSym("fx")) || alEq(rt, alSym("nfx-nil"))) {
			return xavAmirAdrSpanBadP(alWrap((o + 8)), end, rslots)
		} else {
			return true
		}
	}
}

// Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup.
// local
func xavAmirAdrCdLoad(ins []any, op int64, st XaiAmirSt, cd int64, wmask int64) int64 {
	rsp := alAt(st, 0)
	flags := alAt(st, 2)
	framed := xavFlagPm(flags, 1)
	rcFrame := xavFlagPm(flags, 1024)
	rslots := alAt(st, 6)
	fpm := alAt(st, 10)
	be := xavFpBaseEa(xavI2(ins), rsp, framed, fpm)
	clr := (alWrap(alShl(wmask, 21)) | alWrap(alShl(wmask, 37)))
	if ((be == nil) && (!alTruthy(xavCdK59P(cd)))) {
		if ((cd & clr) == 0) {
			return cd
		} else {
			return (cd & (clr ^ -1))
		}
	} else if (be == nil) {
		w := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 38:
				return 1
			case 143, 245:
				return 2
			case 135, 261:
				return 4
			default:
				return 8
			}
		}()
		if ((!alTruthy(xavFpmBareP(fpm))) && alTruthy(xavAmirTcbAnyWordP(xavI2(ins), xavI3(ins), w, fpm))) {
			return ((cd & (clr ^ -1)) | alWrap(alShl((wmask & 65487), 21)))
		} else if ((cd & clr) == 0) {
			return cd
		} else {
			return (cd & (clr ^ -1))
		}
	} else if (alEq(be, alSym("raw")) || (!alTruthy(framed))) {
		return ((cd & (clr ^ -1)) | alWrap(alShl((wmask & 65487), 21)))
	} else {
		roff := alWrap((alWrap((be + xavI3(ins))) + 8))
		db := (wmask & 65487)
		if ((roff >= -8) && (roff < 16)) {
			return ((cd & (clr ^ -1)) | alWrap(alShl(db, 21)))
		} else if (!((roff & 7) == 0)) {
			w := func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case 38:
					return 1
				case 143, 245:
					return 2
				case 135, 261:
					return 4
				default:
					return 8
				}
			}()
			if alTruthy(xavAmirAdrSpanBadP(xavAlignDown8(roff), alWrap((roff + w)), rslots)) {
				return ((cd & (clr ^ -1)) | alWrap(alShl(db, 21)))
			} else if ((cd & clr) == 0) {
				return cd
			} else {
				return (cd & (clr ^ -1))
			}
		} else {
			rt := xavRsGet(rslots, roff)
			badLd := alOr(
				alEq(rt, alSym("adr")),
				func() any {
					return alOr(
						alEq(rt, alSym("clob")),
						func() any {
							return alAnd(
								alEq(rt, alSym("uninit")),
								func() any {
									return alOr((!alTruthy(rcFrame)), func() any { return xavCdK57P(cd) })
								},
							)
						},
					)
				},
			)
			isNfx := alAnd(
				(op == 2),
				func() any {
					return alAnd(xavCdNp60P(cd), func() any { return ((roff <= -16) && alEq(rt, alSym("nfx"))) })
				},
			)
			if alTruthy(badLd) {
				return ((cd & (clr ^ -1)) | alWrap(alShl(db, 21)))
			} else if alTruthy(isNfx) {
				return ((cd & (clr ^ -1)) | alWrap(alShl(db, 37)))
			} else {
				if ((cd & clr) == 0) {
					return cd
				} else {
					return (cd & (clr ^ -1))
				}
			}
		}
	}
}

// Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments.
// local
func xavAmirAdrCdRmw(ins []any, op int64, st XaiAmirSt, cd int64, wmask int64) int64 {
	rsp := alAt(st, 0)
	flags := alAt(st, 2)
	framed := xavFlagPm(flags, 1)
	rcFrame := xavFlagPm(flags, 1024)
	amask := alAt(st, 3)
	rslots := alAt(st, 6)
	aux := alAt(st, 8)
	nfx := alAt(st, 9)
	fpm := alAt(st, 10)
	base := xavI1(ins)
	off := xavI2(ins)
	src := xavI3(ins)
	be := xavFpBaseEa(base, rsp, framed, fpm)
	dst := func() any { if (op == 74) { return 0 }; return src }()
	db := (xavBitm(dst) & 65487)
	clr := (alWrap(alShl(wmask, 21)) | alWrap(alShl(wmask, 37)))
	badLd := func() any {
		if (!(be == nil)) {
			return alOr(
				alEq(be, alSym("raw")),
				func() any {
					return alOr(
						(!alTruthy(framed)),
						func() any {
							return func() any {
								roff := alWrap((alWrap((be + off)) + 8))
								return alOr(
									(!((roff & 7) == 0)),
									func() any {
										return alOr(
											((roff >= -8) && (roff < 16)),
											func() any {
												return func() any {
													rt := xavRsGet(rslots, roff)
													return alOr(
														alEq(rt, alSym("adr")),
														func() any {
															return alOr(
																alEq(rt, alSym("clob")),
																func() any {
																	return alAnd(
																		alEq(rt, alSym("uninit")),
																		func() any {
																			return alOr((!alTruthy(rcFrame)), func() any { return xavCdK57P(cd) })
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
							}()
						},
					)
				},
			)
		} else if (alTruthy(xavCdK59P(cd)) && (!alTruthy(xavFpmBareP(fpm)))) {
			return xavAmirTcbAnyWordP(base, off, 8, fpm)
		} else {
			return nil
		}
	}()
	keepRax := alAnd((op == 74), func() any { return xavAmirAdrRegP(0, amask, aux, fpm, cd) })
	setAdr := func() any { if (alTruthy(badLd) || alTruthy(keepRax)) { return alWrap(alShl(db, 21)) }; return 0 }()
	setP60 := func() any { if ((op == 74) && (!((xavCdPtr60(cd) & 1) == 0))) { return alWrap(alShl(1, 37)) }; return 0 }()
	setK59 := func() any {
		if ((!alTruthy(xavCdK59P(cd))) &&
			(!alTruthy(xavFpmBareP(fpm))) &&
			alTruthy(xavAmirTcbAnyWordP(base, off, 8, fpm)) &&
			alTruthy(xavAmirAdrTaintSrcP(src, rsp, framed, amask, aux, nfx, fpm, cd))) {
			return 36028797018963968
		} else {
			return 0
		}
	}()
	return ((cd & (clr ^ -1)) | (setAdr | (setP60 | setK59)))
}

// Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`.
// local
func xavAmirAdrCdPop(ins []any, st XaiAmirSt, cd int64) int64 {
	dst := xavI1(ins)
	if ((dst == 4) || (dst == 5)) {
		return cd
	} else {
		rsp := alAt(st, 0)
		flags := alAt(st, 2)
		framed := xavFlagPm(flags, 1)
		rcFrame := xavFlagPm(flags, 1024)
		rslots := alAt(st, 6)
		db := xavBitm(dst)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		poff := alWrap((rsp + 8))
		rtag := func() any { if (alTruthy(framed) && (poff <= -16)) { return xavRsGet(rslots, poff) }; return nil }()
		badPop := alOr(
			(!alTruthy(framed)),
			func() any {
				return alOr(
					(poff > -16),
					func() any {
						return alOr(
							alEq(rtag, alSym("adr")),
							func() any {
								return alOr(
									alEq(rtag, alSym("clob")),
									func() any {
										return alAnd(
											alEq(rtag, alSym("uninit")),
											func() any {
												return alOr((!alTruthy(rcFrame)), func() any { return xavCdK57P(cd) })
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
		if alTruthy(badPop) {
			return ((cd & (clr ^ -1)) | alWrap(alShl(db, 21)))
		} else if (alTruthy(framed) && alTruthy(xavCdNp60P(cd)) && (poff <= -16) && alEq(rtag, alSym("nfx"))) {
			return ((cd & (clr ^ -1)) | alWrap(alShl(db, 37)))
		} else {
			if ((cd & clr) == 0) {
				return cd
			} else {
				return (cd & (clr ^ -1))
			}
		}
	}
}

// True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
// stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
// local
func xavAmirAdrLaneClearP(d int64, cnt int64, prevIns any, st XaiAmirSt) bool {
	return ((!(prevIns == nil)) &&
		(alHead(prevIns) == 2) &&
		alEqual(xavI1(prevIns), d) &&
		(!(alEqual(xavI2(prevIns), d))) &&
		alTruthy(fixnump(cnt)) &&
		(cnt > 0) &&
		(cnt < 64) &&
		((cnt & 7) == 0) &&
		alTruthy(xavFlagPm(alAt(st, 2), 1)) &&
		alTruthy(func() any {
			be := xavFpBaseEa(xavI2(prevIns), alAt(st, 0), true, alAt(st, 10))
			return alAnd(
				numberp(be),
				func() any {
					return func() any {
						roff := alWrap((alWrap((be + xavI3(prevIns))) + 8))
						keep := alWrap((8 - alShr(cnt, 3)))
						return ((roff <= -16) &&
							(!(alTruthy(xavAmirAdrSpanBadP(xavAlignDown8(roff), alWrap((roff + keep)), alAt(st, 6))))))
					}()
				},
			)
		}()))
}

// Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`).
// local
func xavAmirAdrCdAddLea(ins []any, prevIns any, op int64, st XaiAmirSt, cd int64, codeLbls XaiStrSet) int64 {
	d := xavI1(ins)
	if ((d == 4) || (d == 5)) {
		return cd
	} else {
		amask := alAt(st, 3)
		vk := alAt(st, 5)
		aux := alAt(st, 8)
		fpm := alAt(st, 10)
		db := xavBitm(d)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		baseCd := func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }()
		__xar_case_k := op
		switch __xar_case_k {
		case 11:
			imm := xavI2(ins)
			tagA := ((!((amask & db) == 0)) && (imm >= 1) && (imm <= 6))
			tagS := xavAmirStaticTagP(prevIns, d, imm, codeLbls)
			if (alTruthy(tagA) || alTruthy(tagS)) {
				if alTruthy(xavCdNp60P(cd)) {
					return (baseCd | alWrap(alShl(db, 37)))
				} else {
					return baseCd
				}
			} else if alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)) {
				return (baseCd | alWrap(alShl(db, 21)))
			} else if (alEqual(imm, 0) && (!(xavVkGet(vk, d) == 2)) && (!((xavCdPtr60(cd) & db) == 0))) {
				return (baseCd | alWrap(alShl(db, 37)))
			} else {
				return baseCd
			}
		case 14:
			b := xavI2(ins)
			disp := xavI3(ins)
			bb := xavBitm(b)
			tagA := ((!((amask & bb) == 0)) && (!((disp & 7) == 0)))
			tagS := xavAmirStaticTagP(prevIns, b, disp, codeLbls)
			if (alTruthy(tagA) || alTruthy(tagS)) {
				if alTruthy(xavCdNp60P(cd)) {
					return (baseCd | alWrap(alShl(db, 37)))
				} else {
					return baseCd
				}
			} else if alTruthy(xavAmirAdrRegP(b, amask, aux, fpm, cd)) {
				return (baseCd | alWrap(alShl(db, 21)))
			} else if (alEqual(disp, 0) &&
				((amask & bb) == 0) &&
				(!(xavVkGet(vk, b) == 2)) &&
				(!((xavCdPtr60(cd) & bb) == 0))) {
				return (baseCd | alWrap(alShl(db, 37)))
			} else {
				return baseCd
			}
		case 12, 32, 33:
			if alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)) {
				return (baseCd | alWrap(alShl(db, 21)))
			} else if (alEqual(xavI2(ins), 0) && (!(xavVkGet(vk, d) == 2)) && (!((xavCdPtr60(cd) & db) == 0))) {
				return (baseCd | alWrap(alShl(db, 37)))
			} else {
				return baseCd
			}
		default:
			cnt := xavI2(ins)
			keepP60 := func() any { if (op == 34) { return ((cnt & 63) == 0) }; return (cnt == 0) }()
			laneClr := alAnd((op == 34), func() any { return xavAmirAdrLaneClearP(d, cnt, prevIns, st) })
			setAdr := func() any { if ((!alTruthy(laneClr)) && alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd))) { return alWrap(alShl(db, 21)) }; return 0 }()
			setP60 := func() any { if (alTruthy(keepP60) && (!((xavCdPtr60(cd) & db) == 0))) { return alWrap(alShl(db, 37)) }; return 0 }()
			return (baseCd | (setAdr | setP60))
		}
	}
}

// Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0).
// local
func xavAmirAdrCdXmmLd(ins []any, op int64, st XaiAmirSt, cd int64) int64 {
	rsp := alAt(st, 0)
	framed := xavFlagPm(alAt(st, 2), 1)
	rslots := alAt(st, 6)
	fpm := alAt(st, 10)
	be := xavFpBaseEa(xavI2(ins), rsp, framed, fpm)
	w := func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case 114, 126:
			return 4
		case 95, 111:
			return 8
		case 81, 97, 134, 171:
			return 16
		default:
			return 32
		}
	}()
	if (alTruthy(xavAmirAdrXmmLdBeP(be, xavI3(ins), w, framed, rslots)) ||
		(alTruthy(xavCdK59P(cd)) &&
			(!alTruthy(xavFpmBareP(fpm))) &&
			alTruthy(xavAmirTcbAnyWordP(xavI2(ins), xavI3(ins), w, fpm)))) {
		return (cd | 9007199254740992)
	} else {
		return cd
	}
}

// General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear).
// local
func xavAmirAdrCdAlu(ins []any, prevIns any, op int64, st XaiAmirSt, cd int64, rw int64) int64 {
	wmask := alShr(rw, 16)
	if (wmask == 0) {
		return cd
	} else {
		rmask := (rw & 65535)
		clr := (alWrap(alShl(wmask, 21)) | alWrap(alShl(wmask, 37)))
		baseCd := func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }()
		if ((((op == 24) || (op == 27) || (op == 163)) && alEqual(xavI1(ins), xavI2(ins))) ||
			((op == 141) && alTruthy(xavAmirSetccZextP(ins, prevIns))) ||
			(!(alTruthy(xavAmirAdrAnyP(rmask, alAt(st, 3), alAt(st, 8), alAt(st, 10), cd, 0))))) {
			return baseCd
		} else {
			return (baseCd | alWrap(alShl((wmask & 65487), 21)))
		}
	}
}

// Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
// (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
// 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
// macro
func xavAmirAdrCdFast(ins any, prevIns any, op any, mkind any, base any, st any, cd0 any, fpm any, amask any, aux any, rmask any, wmask any, codeLbls any) any {
	return alQuasiquote(alList(alSym("cond"), alList(alList(alSym("and"), alList(alSym("fx="), alUnquote(wmask), 0), alList(alSym("fx="), alList(alSym("map-len"), alUnquote(fpm)), 0), alList(alSym("not"), alList(alSym("fx="), alUnquote(mkind), 2)), alList(alSym("not"), alList(alSym("or"), alList(alSym("fx="), alUnquote(op), 17), alList(alSym("fx="), alUnquote(op), 71), alList(alSym("fx="), alUnquote(op), 79), alList(alSym("fx="), alUnquote(op), 92), alList(alSym("fx="), alUnquote(op), 259)))), alUnquote(cd0)), alList(alList(alSym("or"), alList(alSym("fx="), alUnquote(op), 9), alList(alSym("fx="), alUnquote(op), 18), alList(alSym("fx="), alUnquote(op), 20), alList(alSym("fx="), alUnquote(op), 59)), alUnquote(cd0)), alList(alList(alSym("or"), alList(alSym("fx="), alUnquote(op), 4), alList(alSym("fx="), alUnquote(op), 15), alList(alSym("fx="), alUnquote(op), 53), alList(alSym("and"), alList(alSym("fx="), alUnquote(op), 2), alList(alSym("fx="), alList(alSym("map-len"), alUnquote(fpm)), 0), alList(alSym("not"), alList(alSym("fx="), alUnquote(base), 4)), alList(alSym("not"), alList(alSym("fx="), alUnquote(base), 5)), alList(alSym("not"), alList(alSym("xav-cd-k59-p"), alUnquote(cd0))))), alList(alSym("let"), alList(alList(alSym("_clr"), alList(alSym("fxor"), alList(alSym("fxshl"), alUnquote(wmask), 21), alList(alSym("fxshl"), alUnquote(wmask), 37)))), alList(alSym("if"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd0), alSym("_clr")), 0), alUnquote(cd0), alList(alSym("fxand"), alUnquote(cd0), alList(alSym("fxxor"), alSym("_clr"), -1))))), alList(alList(alSym("and"), alList(alSym("fx="), alUnquote(op), 1), alList(alSym("fx="), alList(alSym("map-len"), alUnquote(fpm)), 0)), alList(alSym("let"), alList(alList(alSym("_d"), alList(alSym("xav-i1"), alUnquote(ins))), alList(alSym("_s"), alList(alSym("xav-i2"), alUnquote(ins)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("fx="), alSym("_d"), 4), alList(alSym("fx="), alSym("_d"), 5)), alUnquote(cd0), alList(alSym("let*"), alList(alList(alSym("_db"), alList(alSym("xav-bitm"), alSym("_d"))), alList(alSym("_sb"), alList(alSym("xav-bitm"), alSym("_s"))), alList(alSym("_clr"), alList(alSym("fxor"), alList(alSym("fxshl"), alSym("_db"), 21), alList(alSym("fxshl"), alSym("_db"), 37))), alList(alSym("_sa"), alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alList(alSym("fxor"), 12336, alList(alSym("fxor"), alUnquote(amask), alList(alSym("fxor"), alList(alSym("fxand"), alList(alSym("fxshr"), alUnquote(aux), 32), 65535), alList(alSym("xav-cd-adr"), alUnquote(cd0))))), alSym("_sb")), 0))), alList(alSym("_sp"), alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alList(alSym("xav-cd-ptr60"), alUnquote(cd0)), alSym("_sb")), 0)))), alList(alSym("fxor"), alList(alSym("if"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(cd0), alSym("_clr")), 0), alUnquote(cd0), alList(alSym("fxand"), alUnquote(cd0), alList(alSym("fxxor"), alSym("_clr"), -1))), alList(alSym("fxor"), alList(alSym("if"), alSym("_sa"), alList(alSym("fxshl"), alSym("_db"), 21), 0), alList(alSym("if"), alSym("_sp"), alList(alSym("fxshl"), alSym("_db"), 37), 0))))))), alList(true, alList(alSym("xav-amir-adr-cd-step"), alUnquote(ins), alUnquote(prevIns), alUnquote(st), alUnquote(cd0), alList(alSym("fxor"), alUnquote(rmask), alList(alSym("fxshl"), alUnquote(wmask), 16)), alUnquote(codeLbls)))))
}

// Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
// non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
// local
func xavAmirAdrCdStep(ins []any, prevIns any, st XaiAmirSt, cd int64, rw int64, codeLbls XaiStrSet) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 10, 13, 18, 20, 21, 22, 28, 263, 41, 43, 45, 46, 47, 48, 49, 50, 51, 59, 60, 75, 82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102, 105, 108, 109, 110, 112, 113, 116, 117, 118, 119, 123, 124, 125, 129, 130, 131, 133, 142, 150, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 172, 173, 174, 175, 176, 178, 179, 180, 181, 184, 185, 186, 188, 190, 191, 267, 239, 240, 241, 242, 248, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 262, 264, 265, 268, 269, 270:
		return cd
	case 3, 39, 136, 144:
		fpm := alAt(st, 10)
		if (alTruthy(xavFpmBareP(fpm)) || alTruthy(xavCdK59P(cd))) {
			return cd
		} else if (alTruthy(xavAmirTcbAnyWordP(
				xavI1(ins),
				xavI2(ins),
				func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case 39:
						return 1
					case 144:
						return 2
					case 136:
						return 4
					default:
						return 8
					}
				}(),
				fpm,
			)) &&
			alTruthy(xavAmirAdrTaintSrcP(
				xavI3(ins),
				alAt(st, 0),
				xavFlagPm(alAt(st, 2), 1),
				alAt(st, 3),
				alAt(st, 8),
				alAt(st, 9),
				fpm,
				cd,
			))) {
			return (cd | 36028797018963968)
		} else {
			return cd
		}
	case 4, 15, 53:
		wmask := alShr(rw, 16)
		clr := (alWrap(alShl(wmask, 21)) | alWrap(alShl(wmask, 37)))
		if ((cd & clr) == 0) {
			return cd
		} else {
			return (cd & (clr ^ -1))
		}
	case 1:
		d := xavI1(ins)
		s := xavI2(ins)
		if ((d == 4) || (d == 5)) {
			return cd
		} else {
			db := xavBitm(d)
			sb := xavBitm(s)
			clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
			setA := func() any { if alTruthy(xavAmirAdrRegP(s, alAt(st, 3), alAt(st, 8), alAt(st, 10), cd)) { return alWrap(alShl(db, 21)) }; return 0 }()
			setP := func() any { if ((xavCdPtr60(cd) & sb) == 0) { return 0 }; return alWrap(alShl(db, 37)) }()
			return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | (setA | setP))
		}
	case 2, 38, 135, 143, 245, 261:
		return xavAmirAdrCdLoad(ins, op, st, cd, alShr(rw, 16))
	case 72, 73, 74:
		return xavAmirAdrCdRmw(ins, op, st, cd, alShr(rw, 16))
	case 19:
		return xavAmirAdrCdPop(ins, st, cd)
	case 11, 12, 14, 32, 33, 34, 35, 36:
		return xavAmirAdrCdAddLea(ins, prevIns, op, st, cd, codeLbls)
	case 16:
		d := xavI1(ins)
		lbl := xavI2(ins)
		db := xavBitm(d)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any { if (alTruthy(xavCdK58P(cd)) && stringp(lbl) && alTruthy(xavStrStartsWithP(lbl, "xpc_"))) { return alWrap(alShl(db, 21)) }; return 0 }()
		setP := func() any {
			if (alTruthy(xavCdNp60P(cd)) &&
				alTruthy(xavAmirRripValLblP(lbl, codeLbls)) &&
				alTruthy(xavRripNonfxLblP(lbl))) {
				return alWrap(alShl(db, 37))
			} else {
				return 0
			}
		}()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | (setA | setP))
	case 70:
		d := xavI1(ins)
		off := xavI2(ins)
		db := xavBitm(d)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any { if (alTruthy(xavCdK59P(cd)) && numberp(off) && alTruthy(xavAmirTcAnyWordP(off, 8))) { return alWrap(alShl(db, 21)) }; return 0 }()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | setA)
	case 26:
		d := xavI1(ins)
		s := xavI2(ins)
		db := xavBitm(d)
		amask := alAt(st, 3)
		aux := alAt(st, 8)
		nfx := alAt(st, 9)
		fpm := alAt(st, 10)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any {
			if (alTruthy(xavAmirAdrRegP(d, amask, aux, fpm, cd)) ||
				alTruthy(xavAmirAdrRegP(s, amask, aux, fpm, cd)) ||
				((alTruthy(xavAmirNfxPtrP(nfx, cd, d)) || alTruthy(xavAmirNfxPtrP(nfx, cd, s))) &&
					(alTruthy(xavAmirFxHasP(aux, d)) || alTruthy(xavAmirFxHasP(aux, s))))) {
				return alWrap(alShl(db, 21))
			} else {
				return 0
			}
		}()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | setA)
	case 31:
		d := xavI1(ins)
		imm := xavI2(ins)
		db := xavBitm(d)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any {
			if ((!(alEqual(imm, 0))) &&
				(!((imm >= 0) && (imm <= 7))) &&
				(alTruthy(xavAmirNfxPtrP(alAt(st, 9), cd, d)) ||
					alTruthy(xavAmirAdrRegP(d, alAt(st, 3), alAt(st, 8), alAt(st, 10), cd)))) {
				return alWrap(alShl(db, 21))
			} else {
				return 0
			}
		}()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | setA)
	case 78, 139:
		if alTruthy(xavAmirBsxNzP(ins, alAt(st, 10))) {
			d := xavI1(ins)
			s := xavI2(ins)
			db := xavBitm(d)
			clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
			setA := func() any { if alTruthy(xavAmirAdrRegP(s, alAt(st, 3), alAt(st, 8), alAt(st, 10), cd)) { return alWrap(alShl(db, 21)) }; return 0 }()
			return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | setA)
		} else {
			return xavAmirAdrCdAlu(ins, prevIns, op, st, cd, rw)
		}
	case 76:
		d := xavI2(ins)
		s := xavI3(ins)
		db := xavBitm(d)
		sb := xavBitm(s)
		bsxP := xavAmirBsxCmoveP(ins, prevIns)
		a0 := func() any { if alTruthy(bsxP) { return xavI2(prevIns) }; return d }()
		a0b := xavBitm(a0)
		amask := alAt(st, 3)
		aux := alAt(st, 8)
		fpm := alAt(st, 10)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any {
			if (alTruthy(xavAmirAdrRegP(a0, amask, aux, fpm, cd)) ||
				alTruthy(xavAmirAdrRegP(s, amask, aux, fpm, cd))) {
				return alWrap(alShl(db, 21))
			} else {
				return 0
			}
		}()
		setP := func() any { if ((xavCdPtr60(cd) & (a0b | sb)) == 0) { return 0 }; return alWrap(alShl(db, 37)) }()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | (setA | setP))
	case 40, 42, 44, 120, 187, 246, 247:
		rsp := alAt(st, 0)
		framed := xavFlagPm(alAt(st, 2), 1)
		fpm := alAt(st, 10)
		db := (xavBitm(xavI1(ins)) & 65487)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		setA := func() any {
			if ((!(xavFpBaseEa(xavI2(ins), rsp, framed, fpm) == nil)) ||
				(!(xavFpBaseEa(xavI3(ins), rsp, framed, fpm) == nil))) {
				return alWrap(alShl(db, 21))
			} else {
				return 0
			}
		}()
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | setA)
	case 80, 84, 93, 132, 260, 271, 272:
		db := (xavBitm(xavI1(ins)) & 65487)
		clr := (alWrap(alShl(db, 21)) | alWrap(alShl(db, 37)))
		return (func() any { if ((cd & clr) == 0) { return cd }; return (cd & (clr ^ -1)) }() | func() any { if alTruthy(xavCdK57P(cd)) { return alWrap(alShl(db, 21)) }; return 0 }())
	case 79, 92, 259:
		if ((!alTruthy(xavCdK57P(cd))) &&
			(alTruthy(xavAmirAdrRegP(xavI2(ins), alAt(st, 3), alAt(st, 8), alAt(st, 10), cd)) ||
				alTruthy(xavAmirNfxPtrP(alAt(st, 9), cd, xavI2(ins))))) {
			return (cd | 9007199254740992)
		} else {
			return cd
		}
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
		if alTruthy(xavCdK57P(cd)) {
			return cd
		} else {
			return xavAmirAdrCdXmmLd(ins, op, st, cd)
		}
	case 96, 98, 107, 115, 122, 128, 151:
		fpm := alAt(st, 10)
		if (alTruthy(xavCdK57P(cd)) &&
			(!alTruthy(xavCdK59P(cd))) &&
			(!alTruthy(xavFpmBareP(fpm))) &&
			alTruthy(xavAmirTcbAnyWordP(xavI1(ins), xavI2(ins), 1, fpm))) {
			return (cd | 36028797018963968)
		} else {
			return cd
		}
	case 17:
		if ((!alTruthy(xavCdK58P(cd))) &&
			stringp(xavI1(ins)) &&
			alTruthy(xavStrStartsWithP(xavI1(ins), "xpc_")) &&
			(alTruthy(xavAmirAdrRegP(xavI2(ins), alAt(st, 3), alAt(st, 8), alAt(st, 10), cd)) ||
				alTruthy(xavAmirNfxPtrP(alAt(st, 9), cd, xavI2(ins))))) {
			return (cd | 18014398509481984)
		} else {
			return cd
		}
	case 71:
		if ((!alTruthy(xavCdK59P(cd))) &&
			numberp(xavI1(ins)) &&
			alTruthy(xavAmirTcAnyWordP(xavI1(ins), 8)) &&
			alTruthy(xavAmirAdrTaintSrcP(
				xavI2(ins),
				alAt(st, 0),
				xavFlagPm(alAt(st, 2), 1),
				alAt(st, 3),
				alAt(st, 8),
				alAt(st, 9),
				alAt(st, 10),
				cd,
			))) {
			return (cd | 36028797018963968)
		} else {
			return cd
		}
	default:
		return xavAmirAdrCdAlu(ins, prevIns, op, st, cd, rw)
	}
}

// Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3).
// local
func xavAmirVkMovMr(ins []any, rsp int64, framed bool, amask int64, aux int64, vk int64, rslots XaiRslotsMap, nfx int64, fpm XaiFpMap, cd int64) (any, any, any) {
	base := xavI1(ins)
	off := xavI2(ins)
	src := xavI3(ins)
	be := xavFpBaseEa(base, rsp, framed, fpm)
	if (alTruthy(framed) && numberp(be)) {
		roff := alWrap((alWrap((be + off)) + 8))
		if (((roff & 7) == 0) && (roff <= -16)) {
			sk := xavVkGet(vk, src)
			if (!((xavCdDead(cd) & xavBitm(src)) == 0)) {
				return vk, xavRsPut(rslots, roff, alSym("clob")), nfx
			} else if alTruthy(xavAmirAdrRegP(src, amask, aux, fpm, cd)) {
				return vk, xavRsPut(rslots, roff, alSym("adr")), nfx
			} else if ((sk == 1) && alTruthy(xavAmirFxHasP(aux, src))) {
				return vk, xavRsPut(rslots, roff, alSym("fx")), nfx
			} else if ((sk == 2) || (sk == 0)) {
				return vk, xavRsPut(rslots, roff, true), nfx
			} else if alTruthy(xavNfxP(nfx, src)) {
				return vk, xavRsPut(
					rslots,
					roff,
					func() any { if ((!alTruthy(xavCdNp60P(cd))) || alTruthy(xavAmirNfxPtrP(nfx, cd, src))) { return alSym("nfx") }; return alSym("nfx-nil") }(),
				), nfx
			} else {
				return vk, xavRsDel(rslots, roff), nfx
			}
		} else {
			r1 := xavAmirTaintStoreRange(roff, alWrap((roff + 8)), rslots)
			return vk, func() any { if alTruthy(xavAmirAdrRegP(src, amask, aux, fpm, cd)) { return xavAmirAdrStoreRangeAll(xavAlignDown8(roff), alWrap((roff + 8)), r1) }; return r1 }(), nfx
		}
	} else {
		return vk, rslots, nfx
	}
}

// Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
// partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
func xavAmirVkPartialMr(ins []any, width int64, rsp int64, framed bool, amask int64, aux int64, vk int64, rslots XaiRslotsMap, nfx int64, fpm XaiFpMap, cd int64) (any, any, any) {
	base := xavI1(ins)
	off := xavI2(ins)
	src := xavI3(ins)
	be := xavFpBaseEa(base, rsp, framed, fpm)
	if (alTruthy(framed) && numberp(be)) {
		roff := alWrap((alWrap((be + off)) + 8))
		r1 := xavAmirTaintStoreRange(roff, alWrap((roff + width)), rslots)
		return vk, func() any { if alTruthy(xavAmirAdrRegP(src, amask, aux, fpm, cd)) { return xavAmirAdrStoreRangeAll(xavAlignDown8(roff), alWrap((roff + width)), r1) }; return r1 }(), nfx
	} else {
		return vk, rslots, nfx
	}
}

// Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
// and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
func xavAmirRmwRslots(op int64, roff int64, src int64, amask int64, aux int64, nfx int64, rslots XaiRslotsMap, fpm XaiFpMap, cd int64) XaiRslotsMap {
	r1 := xavAmirTaintStoreRange(roff, alWrap((roff + 8)), rslots)
	srcAdr := alOr(
		xavAmirAdrRegP(src, amask, aux, fpm, cd),
		func() any {
			return xavAmirNfxPtrP(nfx, cd, src)
		},
	)
	keepOldAdr := (((op == 72) || (op == 74)) &&
		((roff & 7) == 0) &&
		(roff <= -16) &&
		alEq(xavRsGet(rslots, roff), alSym("adr")))
	if alTruthy(srcAdr) {
		return xavAmirAdrStoreRangeAll(xavAlignDown8(roff), alWrap((roff + 8)), r1)
	} else if alTruthy(keepOldAdr) {
		return xavRsPut(r1, roff, alSym("adr"))
	} else {
		return r1
	}
}

// Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
// treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
func xavAmirVkLeaBorrowedR12(dst int64, disp int64, prevIns any, vk int64, rslots XaiRslotsMap, nfx int64, codeLbls XaiStrSet) (any, any, any) {
	lo := (disp & 7)
	bk := xavVkGet(vk, 12)
	bnfx := xavNfxP(nfx, 12)
	isStaticTag := xavAmirStaticTagP(prevIns, 12, disp, codeLbls)
	k := func() any {
		if alTruthy(isStaticTag) {
			return 1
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
		isStaticTag,
		func() any {
			return alAnd(bnfx, func() any { return ((disp == 0) && (!(k == 2))) })
		},
	)
	return xavVkSet(vk, dst, k), rslots, xavNfxPut(nfx, dst, dnfx)
}

// Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw.
// local
func xavAirNegativeTestsR203() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-adr-shr3-shl3-imul1-rbp",
			"xfn_n3r49_673",
			2,
			true,
			[]any{0, "xfn_n3r49_673"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{4, 11, 1},
			[]any{37, 0, 11},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr3-shl3-rbp",
			"xfn_n3r49_674",
			2,
			true,
			[]any{0, "xfn_n3r49_674"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr3-shl3-guard-rbp",
			"xfn_n3r49_675",
			2,
			true,
			[]any{0, "xfn_n3r49_675"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{13, 0, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{4, 0, 8},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr3-imul8-tcbase",
			"xfn_n3r49_676",
			2,
			true,
			[]any{0, "xfn_n3r49_676"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 0, 0},
			[]any{35, 0, 3},
			[]any{4, 11, 8},
			[]any{37, 0, 11},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr3-imulrri8-rbp",
			"xfn_n3r49_677",
			2,
			true,
			[]any{0, "xfn_n3r49_677"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{77, 3, 0, 8},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-andri-rbp",
			"xfn_n3r49_678",
			2,
			true,
			[]any{0, "xfn_n3r49_678"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-andri-retaddr",
			"xfn_n3r49_679",
			2,
			true,
			[]any{0, "xfn_n3r49_679"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-andri-fresh-ptr",
			"xfn_n3r49_680",
			2,
			true,
			[]any{0, "xfn_n3r49_680"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{14, 0, 12, 1},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sub-neg-shr-shl-rbp",
			"xfn_n3r49_681",
			2,
			true,
			[]any{0, "xfn_n3r49_681"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{4, 1, 0},
			[]any{24, 1, 0},
			[]any{61, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-push-pop-r12",
			"xfn_n3r49_682",
			2,
			true,
			[]any{0, "xfn_n3r49_682"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 12},
			[]any{18, 0},
			[]any{19, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-leasib-scale3-rbp-shr",
			"xfn_n3r61_683",
			2,
			true,
			[]any{0, "xfn_n3r61_683"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{24, 1, 1},
			[]any{148, 3, 1, 0, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-leasib-scale3-rbp",
			"xfn_n3r61_684",
			2,
			true,
			[]any{0, "xfn_n3r61_684"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{24, 1, 1},
			[]any{148, 3, 1, 0, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-leasib-scale3-rbp-d8",
			"xfn_n3r61_685",
			2,
			true,
			[]any{0, "xfn_n3r61_685"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{24, 1, 1},
			[]any{148, 3, 1, 0, 3, 8},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-leasib-scale3-r12",
			"xfn_n3r61_686",
			2,
			true,
			[]any{0, "xfn_n3r61_686"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{148, 3, 1, 12, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-leasib-scale3-retaddr",
			"xfn_n3r61_687",
			2,
			true,
			[]any{0, "xfn_n3r61_687"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{24, 1, 1},
			[]any{148, 3, 1, 0, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr4-shl4-rbp",
			"xfn_n3r61_688",
			2,
			true,
			[]any{0, "xfn_n3r61_688"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 4},
			[]any{34, 0, 4},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-shr3-imulrri16-rbp",
			"xfn_n3r61_689",
			2,
			true,
			[]any{0, "xfn_n3r61_689"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{35, 0, 3},
			[]any{77, 3, 0, 16},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-andrr-rbp",
			"xfn_n3r61_690",
			2,
			true,
			[]any{0, "xfn_n3r61_690"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{4, 1, -8},
			[]any{26, 0, 1},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-andrr-fresh-ptr",
			"xfn_n3r61_691",
			2,
			true,
			[]any{0, "xfn_n3r61_691"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{14, 0, 12, 1},
			[]any{4, 1, -8},
			[]any{26, 0, 1},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery.
// local
func xavAirNegativeTestsR203SibXmm() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-adr-sib44-retaddr-shr-shl",
			"xfn_n3r63_692",
			2,
			true,
			[]any{0, "xfn_n3r63_692"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 8},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-savedrbp-andri",
			"xfn_n3r63_693",
			2,
			true,
			[]any{0, "xfn_n3r63_693"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 0},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-savedrbp-andrr",
			"xfn_n3r63_694",
			2,
			true,
			[]any{0, "xfn_n3r63_694"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 0},
			[]any{4, 2, -8},
			[]any{26, 0, 2},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-retaddr-leasib3",
			"xfn_n3r63_695",
			2,
			true,
			[]any{0, "xfn_n3r63_695"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 8},
			[]any{35, 0, 3},
			[]any{24, 2, 2},
			[]any{148, 3, 2, 0, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-retaddr-imul8",
			"xfn_n3r63_696",
			2,
			true,
			[]any{0, "xfn_n3r63_696"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 8},
			[]any{35, 0, 3},
			[]any{77, 3, 0, 8},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-xmm95-retaddr-shr-shl",
			"xfn_n3r63_697",
			2,
			true,
			[]any{0, "xfn_n3r63_697"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{95, 0, 5, 8},
			[]any{80, 0, 0},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-xmm95-savedrbp-andrr",
			"xfn_n3r63_698",
			2,
			true,
			[]any{0, "xfn_n3r63_698"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{95, 0, 5, 0},
			[]any{80, 0, 0},
			[]any{4, 2, -8},
			[]any{26, 0, 2},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-rspbase-retaddr",
			"xfn_n3r63_699",
			2,
			true,
			[]any{0, "xfn_n3r63_699"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 4, 1, 88},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-r12spill-sib44-shr-shl",
			"xfn_n3r63_700",
			2,
			true,
			[]any{0, "xfn_n3r63_700"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{3, 5, -48, 12},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, -48},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib120-retaddr-shl3",
			"xfn_n3r63_701",
			2,
			true,
			[]any{0, "xfn_n3r63_701"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{120, 0, 5, 1, 8},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-rbpcopy-retaddr",
			"xfn_n3r63_702",
			2,
			true,
			[]any{0, "xfn_n3r63_702"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 2, 5},
			[]any{24, 1, 1},
			[]any{44, 0, 2, 1, 8},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-xmm79-r12-shr-shl",
			"xfn_n3r63_703",
			2,
			true,
			[]any{0, "xfn_n3r63_703"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{79, 0, 12},
			[]any{80, 0, 0},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-retaddr-xmm79-shr-shl",
			"xfn_n3r63_704",
			2,
			true,
			[]any{0, "xfn_n3r63_704"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{80, 0, 0},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-freshptr-xmm79-andri",
			"xfn_n3r63_705",
			2,
			true,
			[]any{0, "xfn_n3r63_705"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{14, 0, 12, 1},
			[]any{79, 0, 0},
			[]any{80, 0, 0},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib40-retaddr-2byte-or",
			"xfn_n3r63_706",
			2,
			true,
			[]any{0, "xfn_n3r63_706"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{40, 0, 5, 1, 8},
			[]any{40, 2, 5, 1, 9},
			[]any{34, 2, 8},
			[]any{25, 0, 2},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib42-retaddr-2dword-or",
			"xfn_n3r63_707",
			2,
			true,
			[]any{0, "xfn_n3r63_707"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{42, 0, 5, 1, 8},
			[]any{42, 2, 5, 1, 12},
			[]any{34, 2, 32},
			[]any{25, 0, 2},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-gcslot-andrr",
			"xfn_n3r63_708",
			2,
			true,
			[]any{0, "xfn_n3r63_708"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, -24},
			[]any{4, 2, -8},
			[]any{26, 0, 2},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-xmm97-retaddr-andrr",
			"xfn_n3r63_709",
			2,
			true,
			[]any{0, "xfn_n3r63_709"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{97, 0, 5, 8},
			[]any{80, 0, 0},
			[]any{4, 2, -8},
			[]any{26, 0, 2},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-xmm114-savedrbp-shl3",
			"xfn_n3r63_710",
			2,
			true,
			[]any{0, "xfn_n3r63_710"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{114, 0, 5, 0},
			[]any{80, 0, 0},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-adr-sib44-retaddr-cmov-andrr",
			"xfn_n3r63_711",
			2,
			true,
			[]any{0, "xfn_n3r63_711"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{24, 1, 1},
			[]any{44, 0, 5, 1, 8},
			[]any{4, 2, 0},
			[]any{13, 1, 7},
			[]any{76, "e", 2, 0},
			[]any{4, 6, -8},
			[]any{26, 2, 6},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r63-deliver-adr-k38",
			"xfn_n3r63_712",
			0,
			true,
			[]any{0, "xfn_n3r63_712"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 0},
			[]any{2, 7, 5, 8},
			[]any{7, "rt_unwind_return"},
		),
	}
}

// Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join.
// local
func xavAirNegativeTestsR65Xmm() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-r65-cvt92-93-retaddr",
			"xfn_n3r65_713",
			2,
			true,
			[]any{0, "xfn_n3r65_713"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{92, 0, 0},
			[]any{93, 0, 0},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-cvt92-93-r12",
			"xfn_n3r65_714",
			2,
			true,
			[]any{0, "xfn_n3r65_714"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{92, 0, 12},
			[]any{93, 0, 0},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-cvt92-93-savedrbp-andri",
			"xfn_n3r65_715",
			2,
			true,
			[]any{0, "xfn_n3r65_715"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 0},
			[]any{92, 1, 0},
			[]any{93, 0, 1},
			[]any{31, 0, -8},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-movq-magic-cvtt-retaddr",
			"xfn_n3r65_716",
			2,
			true,
			[]any{0, "xfn_n3r65_716"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{4, 1, 4841369599423283200},
			[]any{79, 1, 1},
			[]any{83, 0, 1},
			[]any{87, 0, 1},
			[]any{93, 2, 0},
			[]any{35, 2, 3},
			[]any{34, 2, 3},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-pmovmskb84-retaddr",
			"xfn_n3r65_717",
			2,
			true,
			[]any{0, "xfn_n3r65_717"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{84, 1, 0},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-vpmovmskb132-retaddr",
			"xfn_n3r65_718",
			2,
			true,
			[]any{0, "xfn_n3r65_718"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{132, 1, 0},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmmst96-scratch-reload",
			"xfn_n3r65_719",
			2,
			true,
			[]any{0, "xfn_n3r65_719"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{96, 5, -48, 0},
			[]any{2, 1, 5, -48},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmmst151-scratch-reload",
			"xfn_n3r65_720",
			2,
			true,
			[]any{0, "xfn_n3r65_720"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{151, 5, -48, 0},
			[]any{2, 1, 5, -48},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-ymm127-hdr-span-hi",
			"xfn_n3r65_721",
			2,
			true,
			[]any{0, "xfn_n3r65_721"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{127, 0, 5, -16},
			[]any{112, 1, 0, 1},
			[]any{80, 2, 1},
			[]any{35, 2, 3},
			[]any{34, 2, 3},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-ymm106-hdr-span-lane3",
			"xfn_n3r65_722",
			2,
			true,
			[]any{0, "xfn_n3r65_722"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{106, 0, 5, -24},
			[]any{112, 1, 0, 1},
			[]any{153, 1, 1},
			[]any{80, 2, 1},
			[]any{35, 2, 3},
			[]any{34, 2, 3},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmm81-adr-upper-lane",
			"xfn_n3r65_723",
			2,
			true,
			[]any{0, "xfn_n3r65_723"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{3, 5, -48, 0},
			[]any{81, 1, 5, -56},
			[]any{153, 1, 1},
			[]any{80, 2, 1},
			[]any{35, 2, 3},
			[]any{34, 2, 3},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-cvt92-93-freshptr-andri",
			"xfn_n3r65_724",
			2,
			true,
			[]any{0, "xfn_n3r65_724"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{14, 0, 12, 1},
			[]any{92, 0, 0},
			[]any{93, 1, 0},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmmst115-ss-reload",
			"xfn_n3r65_725",
			2,
			true,
			[]any{0, "xfn_n3r65_725"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 5, -48, 0},
			[]any{2, 1, 5, -48},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-ymmst128-scratch-reload",
			"xfn_n3r65_726",
			2,
			true,
			[]any{0, "xfn_n3r65_726"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{128, 5, -80, 0},
			[]any{2, 1, 5, -80},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmm95-nfxslot-andri",
			"xfn_n3r65_727",
			2,
			true,
			[]any{0, "xfn_n3r65_727"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 7, 7},
			[]any{4, 6, 7},
			[]any{9, "rt_b_cons"},
			[]any{0, 50},
			[]any{3, 5, -24, 0},
			[]any{95, 0, 5, -24},
			[]any{80, 1, 0},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmm95-nfxslot-shrshl",
			"xfn_n3r65_728",
			2,
			true,
			[]any{0, "xfn_n3r65_728"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 7, 7},
			[]any{4, 6, 7},
			[]any{9, "rt_b_cons"},
			[]any{0, 50},
			[]any{3, 5, -24, 0},
			[]any{95, 0, 5, -24},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xmm81-nfxslot-lane-andri",
			"xfn_n3r65_729",
			2,
			true,
			[]any{0, "xfn_n3r65_729"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 7, 7},
			[]any{4, 6, 7},
			[]any{9, "rt_b_cons"},
			[]any{0, 50},
			[]any{3, 5, -24, 0},
			[]any{81, 0, 5, -32},
			[]any{153, 0, 0},
			[]any{80, 1, 0},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-join-xmm-taint-one-arm",
			"xfn_n3r65_730",
			2,
			true,
			[]any{0, "xfn_n3r65_730"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{28, 2, 2},
			[]any{5, "e", 77},
			[]any{79, 0, 0},
			[]any{0, 77},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls.
// local
func xavAirNegativeTestsR65XpcTc() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-r65-xpc-retaddr-retag",
			"xfn_n3r65_731",
			2,
			true,
			[]any{0, "xfn_n3r65_731"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{17, "xpc_0", 0},
			[]any{16, 1, "xpc_0"},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xpc-r12-retag",
			"xfn_n3r65_732",
			2,
			true,
			[]any{0, "xfn_n3r65_732"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{17, "xpc_0", 12},
			[]any{16, 1, "xpc_0"},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xpc-join-one-arm",
			"xfn_n3r65_733",
			2,
			true,
			[]any{0, "xfn_n3r65_733"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{28, 2, 2},
			[]any{5, "e", 77},
			[]any{17, "xpc_0", 0},
			[]any{0, 77},
			[]any{16, 1, "xpc_0"},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-xpc-freshptr-andri",
			"xfn_n3r65_734",
			2,
			true,
			[]any{0, "xfn_n3r65_734"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{14, 0, 12, 1},
			[]any{17, "xpc_0", 0},
			[]any{16, 1, "xpc_0"},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-gs328-fuel-retaddr",
			"xfn_n3r65_735",
			2,
			true,
			[]any{0, "xfn_n3r65_735"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-gs216-mvcnt-retaddr",
			"xfn_n3r65_736",
			2,
			true,
			[]any{0, "xfn_n3r65_736"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{71, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-gs328-fuel-r12-andri",
			"xfn_n3r65_737",
			2,
			true,
			[]any{0, "xfn_n3r65_737"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{71, 328, 12},
			[]any{70, 1, 328},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-tcb-fuel-store-reload",
			"xfn_n3r65_738",
			2,
			true,
			[]any{0, "xfn_n3r65_738"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{3, 2, 328, 0},
			[]any{2, 1, 2, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-gs-store-tcb-reload",
			"xfn_n3r65_739",
			2,
			true,
			[]any{0, "xfn_n3r65_739"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{2, 1, 2, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-tcb-store-gs-reload-mvcnt",
			"xfn_n3r65_740",
			2,
			true,
			[]any{0, "xfn_n3r65_740"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{3, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-ptr-path-fxand",
			"xfn_n3r65_741",
			2,
			true,
			[]any{0, "xfn_n3r65_741"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 7, 7},
			[]any{4, 6, 7},
			[]any{9, "rt_b_cons"},
			[]any{0, 50},
			[]any{1, 1, 0},
			[]any{28, 2, 2},
			[]any{5, "e", 77},
			[]any{4, 1, 8},
			[]any{0, 77},
			[]any{31, 1, 1073741816},
			[]any{3, 5, -24, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r65-ptr-spill-fxand",
			"xfn_n3r65_742",
			2,
			true,
			[]any{0, "xfn_n3r65_742"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 7, 7},
			[]any{4, 6, 7},
			[]any{9, "rt_b_cons"},
			[]any{0, 50},
			[]any{3, 5, -24, 0},
			[]any{28, 2, 2},
			[]any{5, "e", 77},
			[]any{142, 5, -24, 7},
			[]any{0, 77},
			[]any{2, 1, 5, -24},
			[]any{31, 1, 1073741816},
			[]any{3, 5, -24, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb.
// local
func xavAirNegativeTestsR67Tc() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xadd72",
			"xfn_n3r67_743",
			2,
			true,
			[]any{0, "xfn_n3r67_743"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{4, 1, 0},
			[]any{72, 2, 328, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xchg73",
			"xfn_n3r67_744",
			2,
			true,
			[]any{0, "xfn_n3r67_744"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{4, 1, 0},
			[]any{73, 2, 328, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-cmpxchg74",
			"xfn_n3r67_745",
			2,
			true,
			[]any{0, "xfn_n3r67_745"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 1, 5, 8},
			[]any{71, 328, 1},
			[]any{4, 0, 0},
			[]any{4, 1, 0},
			[]any{74, 2, 328, 1},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-mvcnt-xchg73",
			"xfn_n3r67_746",
			2,
			true,
			[]any{0, "xfn_n3r67_746"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 216, 0},
			[]any{4, 1, 0},
			[]any{73, 2, 216, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-xadd72-store-gs-reload",
			"xfn_n3r67_747",
			2,
			true,
			[]any{0, "xfn_n3r67_747"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{72, 2, 328, 0},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-xchg73-store-gs-reload",
			"xfn_n3r67_748",
			2,
			true,
			[]any{0, "xfn_n3r67_748"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{73, 2, 328, 0},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload",
			"xfn_n3r67_749",
			2,
			true,
			[]any{0, "xfn_n3r67_749"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 1, 5, 8},
			[]any{4, 0, 0},
			[]any{74, 2, 328, 1},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm95-movq",
			"xfn_n3r67_750",
			2,
			true,
			[]any{0, "xfn_n3r67_750"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{95, 0, 2, 328},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-mvcnt-xmm111-movq",
			"xfn_n3r67_751",
			2,
			true,
			[]any{0, "xfn_n3r67_751"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 216, 0},
			[]any{111, 0, 2, 216},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm114-shl3",
			"xfn_n3r67_752",
			2,
			true,
			[]any{0, "xfn_n3r67_752"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{114, 0, 2, 328},
			[]any{80, 1, 0},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-mvcnt-xmm126-shl3",
			"xfn_n3r67_753",
			2,
			true,
			[]any{0, "xfn_n3r67_753"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 216, 0},
			[]any{126, 0, 2, 216},
			[]any{80, 1, 0},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm81-span16",
			"xfn_n3r67_754",
			2,
			true,
			[]any{0, "xfn_n3r67_754"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{81, 0, 2, 320},
			[]any{153, 0, 0},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm97-span16",
			"xfn_n3r67_755",
			2,
			true,
			[]any{0, "xfn_n3r67_755"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{97, 0, 2, 320},
			[]any{153, 0, 0},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm134-span16",
			"xfn_n3r67_756",
			2,
			true,
			[]any{0, "xfn_n3r67_756"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{134, 0, 2, 320},
			[]any{153, 0, 0},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm171-span16",
			"xfn_n3r67_757",
			2,
			true,
			[]any{0, "xfn_n3r67_757"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{171, 0, 2, 320},
			[]any{153, 0, 0},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm95-cvtt93",
			"xfn_n3r67_758",
			2,
			true,
			[]any{0, "xfn_n3r67_758"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{95, 0, 2, 328},
			[]any{93, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84",
			"xfn_n3r67_759",
			2,
			true,
			[]any{0, "xfn_n3r67_759"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 328, 0},
			[]any{95, 0, 2, 328},
			[]any{84, 1, 0},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-xmm-st96-tcb-fuel-reload",
			"xfn_n3r67_760",
			2,
			true,
			[]any{0, "xfn_n3r67_760"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{96, 2, 328, 0},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-xmm-st115-tcb-fuel-reload",
			"xfn_n3r67_761",
			2,
			true,
			[]any{0, "xfn_n3r67_761"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 2, 328, 0},
			[]any{70, 1, 328},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload",
			"xfn_n3r67_762",
			2,
			true,
			[]any{0, "xfn_n3r67_762"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{98, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload",
			"xfn_n3r67_763",
			2,
			true,
			[]any{0, "xfn_n3r67_763"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{151, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
// 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
// (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
// mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
// local
func xavAirNegativeTestsR67Tc216() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-w87-tcb-mvcnt-store-reload",
			"xfn_w87t_975",
			2,
			true,
			[]any{0, "xfn_w87t_975"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{3, 2, 216, 0},
			[]any{2, 1, 2, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-gs-mvcnt-store-tcb-reload",
			"xfn_w87t_976",
			2,
			true,
			[]any{0, "xfn_w87t_976"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{71, 216, 0},
			[]any{2, 1, 2, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload",
			"xfn_w87t_977",
			2,
			true,
			[]any{0, "xfn_w87t_977"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{72, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload",
			"xfn_w87t_978",
			2,
			true,
			[]any{0, "xfn_w87t_978"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{73, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload",
			"xfn_w87t_979",
			2,
			true,
			[]any{0, "xfn_w87t_979"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 1, 5, 8},
			[]any{4, 0, 0},
			[]any{74, 2, 216, 1},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload",
			"xfn_w87t_980",
			2,
			true,
			[]any{0, "xfn_w87t_980"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{96, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload",
			"xfn_w87t_981",
			2,
			true,
			[]any{0, "xfn_w87t_981"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 2, 216, 0},
			[]any{70, 1, 216},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-w87-tcb-mvcnt-xmm95-movq",
			"xfn_w87t_982",
			2,
			true,
			[]any{0, "xfn_w87t_982"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{70, 2, 0},
			[]any{2, 0, 5, 8},
			[]any{3, 2, 216, 0},
			[]any{95, 0, 2, 216},
			[]any{80, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering.
// local
func xavAirNegativeTestsR69W10Ror() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-r69-adr-ror183-shl3-rbp",
			"xfn_n3r69_764",
			2,
			true,
			[]any{0, "xfn_n3r69_764"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 0, 5},
			[]any{183, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r69-nhr-r12-before-overwrite",
			"xfn_n3r69_765",
			0,
			true,
			[]any{0, "xfn_n3r69_765"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{1, 7, 12},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r69-nhr-r13-before-overwrite",
			"xfn_n3r69_766",
			0,
			true,
			[]any{0, "xfn_n3r69_766"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870722},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 13},
			[]any{1, 7, 13},
			[]any{31, 7, -8},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r69-nhr-r12-one-arm-launder",
			"xfn_n3r69_767",
			0,
			true,
			[]any{0, "xfn_n3r69_767"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{28, 7, 7},
			[]any{5, "e", 76},
			[]any{7, 77},
			[]any{0, 76},
			[]any{4, 12, 40},
			[]any{0, 77},
			[]any{1, 7, 12},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r69-nhr-r12-saved-slot-reload",
			"xfn_n3r69_768",
			0,
			true,
			[]any{0, "xfn_n3r69_768"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{4, 12, 40},
			[]any{2, 7, 5, -16},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r69-nhr-r12-after-restore",
			"xfn_n3r69_769",
			0,
			true,
			[]any{0, "xfn_n3r69_769"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{4, 12, 40},
			[]any{2, 12, 5, -16},
			[]any{1, 7, 12},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r69-adr-retaddr-fxguard",
			"xfn_n3r69_770",
			2,
			true,
			[]any{0, "xfn_n3r69_770"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 0, 5, 8},
			[]any{13, 0, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 0},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{4, 0, 8},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
// running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
// local
func xavAirNegativeTestsR71RmwPartial() any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-r71-rmw-xchg-retaddr",
			"xfn_n3r71_771",
			2,
			true,
			[]any{0, "xfn_n3r71_771"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{4, 0, 40},
			[]any{3, 5, -40, 0},
			[]any{73, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-xadd-retaddr",
			"xfn_n3r71_772",
			2,
			true,
			[]any{0, "xfn_n3r71_772"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{4, 0, 0},
			[]any{3, 5, -40, 0},
			[]any{72, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-cmpxchg-retaddr",
			"xfn_n3r71_773",
			2,
			true,
			[]any{0, "xfn_n3r71_773"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{4, 0, 0},
			[]any{3, 5, -40, 0},
			[]any{74, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-xchg-r12copy",
			"xfn_n3r71_774",
			2,
			true,
			[]any{0, "xfn_n3r71_774"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 1, 12},
			[]any{4, 0, 40},
			[]any{3, 5, -40, 0},
			[]any{73, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-xchg-savedrbp",
			"xfn_n3r71_775",
			2,
			true,
			[]any{0, "xfn_n3r71_775"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 0},
			[]any{4, 0, 40},
			[]any{3, 5, -40, 0},
			[]any{73, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-xadd-old-adr",
			"xfn_n3r71_776",
			2,
			true,
			[]any{0, "xfn_n3r71_776"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{72, 5, -40, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rmw-cmpxchg-old-adr",
			"xfn_n3r71_777",
			2,
			true,
			[]any{0, "xfn_n3r71_777"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{74, 5, -40, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-partial8-over-adr",
			"xfn_n3r71_778",
			2,
			true,
			[]any{0, "xfn_n3r71_778"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{39, 5, -40, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-partial16-over-adr",
			"xfn_n3r71_779",
			2,
			true,
			[]any{0, "xfn_n3r71_779"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{144, 5, -34, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-partial32hi-over-adr",
			"xfn_n3r71_780",
			2,
			true,
			[]any{0, "xfn_n3r71_780"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{136, 5, -36, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-partial32hi-over-adr-r12",
			"xfn_n3r71_781",
			2,
			true,
			[]any{0, "xfn_n3r71_781"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{1, 1, 12},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{136, 5, -36, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-xmm-movss-over-adr",
			"xfn_n3r71_782",
			2,
			true,
			[]any{0, "xfn_n3r71_782"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{4, 0, 0},
			[]any{79, 0, 0},
			[]any{115, 5, -36, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-xchg-hp",
			"xfn_n3r71_783",
			0,
			true,
			[]any{0, "xfn_n3r71_783"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 40},
			[]any{3, 5, -16, 12},
			[]any{4, 0, 40},
			[]any{3, 5, -24, 0},
			[]any{73, 5, -24, 12},
			[]any{2, 7, 5, -24},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-xadd-hp",
			"xfn_n3r71_784",
			0,
			true,
			[]any{0, "xfn_n3r71_784"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 40},
			[]any{3, 5, -16, 12},
			[]any{4, 0, 0},
			[]any{3, 5, -24, 0},
			[]any{72, 5, -24, 12},
			[]any{2, 7, 5, -24},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-cmpxchg-hpcopy",
			"xfn_n3r71_785",
			0,
			true,
			[]any{0, "xfn_n3r71_785"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 40},
			[]any{3, 5, -16, 12},
			[]any{1, 6, 12},
			[]any{4, 0, 0},
			[]any{3, 5, -24, 0},
			[]any{74, 5, -24, 6},
			[]any{2, 7, 5, -24},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-partial32hi-hp",
			"xfn_n3r71_786",
			0,
			true,
			[]any{0, "xfn_n3r71_786"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 40},
			[]any{3, 5, -16, 12},
			[]any{3, 5, -24, 12},
			[]any{4, 0, 0},
			[]any{136, 5, -20, 0},
			[]any{2, 7, 5, -24},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-xchg-unsaved-r13",
			"xfn_n3r71_787",
			0,
			true,
			[]any{0, "xfn_n3r71_787"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 40},
			[]any{3, 5, -16, 12},
			[]any{1, 6, 13},
			[]any{4, 0, 40},
			[]any{3, 5, -24, 0},
			[]any{73, 5, -24, 6},
			[]any{2, 7, 5, -24},
			[]any{35, 7, 3},
			[]any{34, 7, 3},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-unaligned-movmr-r12",
			"xfn_n3r71_788",
			2,
			true,
			[]any{0, "xfn_n3r71_788"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{3, 5, -44, 12},
			[]any{2, 1, 5, -48},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-partial32-store-r12",
			"xfn_n3r71_789",
			2,
			true,
			[]any{0, "xfn_n3r71_789"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{136, 5, -40, 12},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-r12-lea0-ptr60-andri",
			"xfn_n3r71_790",
			0,
			true,
			[]any{0, "xfn_n3r71_790"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{16, 12, "xsym_0"},
			[]any{14, 7, 12, 0},
			[]any{31, 7, -8},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-nhr-r12-lea1-forge",
			"xfn_n3r71_791",
			0,
			true,
			[]any{0, "xfn_n3r71_791"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 1515870752},
			[]any{12, 4, 24},
			[]any{3, 5, -16, 12},
			[]any{4, 12, 40},
			[]any{14, 7, 12, 1},
			[]any{7, "rt_unwind_return"},
		),
		xavAmirNeg(
			"air-mir-neg-r71-rc-k57-uninit-root",
			"xfn_n3r71_792",
			4,
			true,
			[]any{0, "xfn_n3r71_792"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 5, -64, 0},
			[]any{2, 3, 5, -64},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r71-frameless-key56-right-merge",
			"xfn_n3r71_793",
			0,
			true,
			[]any{0, "xfn_n3r71_793"},
			[]any{28, 7, 7},
			[]any{5, "e", 76},
			[]any{2, 0, 4, 0},
			[]any{7, 77},
			[]any{0, 76},
			[]any{4, 0, 40},
			[]any{0, 77},
			[]any{35, 0, 3},
			[]any{34, 0, 3},
			[]any{1, 7, 0},
			[]any{7, "rt_unwind_return"},
		),
	}
}

// Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
// teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
// local
func xavAirNegativeTestsR73Low1Low2() any {
	callee := []any{
		"xfn_n3r73_callee",
		0,
		80,
		true,
		[]any{[]any{0, "xfn_n3r73_callee"}, []any{4, 0, 8}, []any{21}},
	}
	return []any{
		xavAmirNeg(
			"air-mir-neg-r73-a1-push-add-sub-reload",
			"xfn_n3r73_794",
			2,
			true,
			[]any{0, "xfn_n3r73_794"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{18, 1},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{2, 1, 5, -96},
			[]any{11, 4, 8},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-a2-push-pop-sub-reload",
			"xfn_n3r73_795",
			2,
			true,
			[]any{0, "xfn_n3r73_795"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{18, 1},
			[]any{19, 2},
			[]any{12, 4, 8},
			[]any{2, 1, 5, -96},
			[]any{11, 4, 8},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-a3-spill-add-sub-reload",
			"xfn_n3r73_796",
			2,
			true,
			[]any{0, "xfn_n3r73_796"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -88, 1},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{2, 1, 5, -88},
			[]any{11, 4, 8},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-a4-push-add-sub-pop",
			"xfn_n3r73_797",
			2,
			true,
			[]any{0, "xfn_n3r73_797"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{18, 1},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{19, 1},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-a6-teardown-reframe-reload",
			"xfn_n3r73_798",
			2,
			true,
			[]any{0, "xfn_n3r73_798"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -40, 1},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-n3-rmw-known-ptr-andm8",
			"xfn_n3r73_799",
			2,
			true,
			[]any{0, "xfn_n3r73_799"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{1, 1, 0},
			[]any{4, 0, 40},
			[]any{3, 5, -40, 0},
			[]any{73, 5, -40, 1},
			[]any{2, 1, 5, -40},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-r1-rc-adr-across-gc-root",
			"xfn_n3r73_800",
			4,
			true,
			[]any{0, "xfn_n3r73_800"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 0, 5, 8},
			[]any{3, 5, -64, 0},
			[]any{9, "rt_b_cons"},
			[]any{2, 3, 5, -64},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-r1b-rc-adr-across-gc-launder",
			"xfn_n3r73_801",
			4,
			true,
			[]any{0, "xfn_n3r73_801"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 0, 5, 8},
			[]any{3, 5, -64, 0},
			[]any{9, "rt_b_cons"},
			[]any{2, 3, 5, -64},
			[]any{35, 3, 3},
			[]any{34, 3, 3},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-k1-rc-k57-uninit-pop-root",
			"xfn_n3r73_802",
			4,
			true,
			[]any{0, "xfn_n3r73_802"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 4, 0, 0},
			[]any{19, 3},
			[]any{12, 4, 8},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		alCons("air-mir-neg-r73-e1-join-adr-clob-launder", []any{
			alSym("xa-air-mir-dump"),
			"neg",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_n3r73_803",
					2,
					80,
					true,
					[]any{
						[]any{0, "xfn_n3r73_803"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 2},
						[]any{18, 3},
						[]any{20, 7},
						[]any{12, 4, 64},
						[]any{28, 7, 7},
						[]any{5, "e", 76},
						[]any{2, 1, 5, 8},
						[]any{3, 5, -40, 1},
						[]any{7, 77},
						[]any{0, 76},
						[]any{9, "xfn_n3r73_callee"},
						[]any{3, 5, -40, 1},
						[]any{0, 77},
						[]any{2, 1, 5, -40},
						[]any{35, 1, 3},
						[]any{34, 1, 3},
						[]any{4, 7, 8},
						[]any{4, 6, 16},
						[]any{1, 3, 1},
						[]any{9, "rt_b_cons"},
						[]any{0, 9},
						[]any{2, 3, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				callee,
			},
		}),
		alCons("air-mir-neg-r73-e1b-clob-reload-launder", []any{
			alSym("xa-air-mir-dump"),
			"neg",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_n3r73_804",
					2,
					80,
					true,
					[]any{
						[]any{0, "xfn_n3r73_804"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 2},
						[]any{18, 3},
						[]any{20, 7},
						[]any{12, 4, 64},
						[]any{9, "xfn_n3r73_callee"},
						[]any{3, 5, -40, 1},
						[]any{2, 1, 5, -40},
						[]any{35, 1, 3},
						[]any{34, 1, 3},
						[]any{4, 7, 8},
						[]any{4, 6, 16},
						[]any{1, 3, 1},
						[]any{9, "rt_b_cons"},
						[]any{0, 9},
						[]any{2, 3, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				callee,
			},
		}),
		alCons("air-mir-neg-r73-e1c-join-adr-clob-andm8", []any{
			alSym("xa-air-mir-dump"),
			"neg",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_n3r73_805",
					2,
					80,
					true,
					[]any{
						[]any{0, "xfn_n3r73_805"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 2},
						[]any{18, 3},
						[]any{20, 7},
						[]any{12, 4, 64},
						[]any{28, 7, 7},
						[]any{5, "e", 76},
						[]any{2, 1, 5, 8},
						[]any{3, 5, -40, 1},
						[]any{7, 77},
						[]any{0, 76},
						[]any{9, "xfn_n3r73_callee"},
						[]any{3, 5, -40, 1},
						[]any{0, 77},
						[]any{2, 1, 5, -40},
						[]any{31, 1, -8},
						[]any{4, 7, 8},
						[]any{4, 6, 16},
						[]any{1, 3, 1},
						[]any{9, "rt_b_cons"},
						[]any{0, 9},
						[]any{2, 3, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				callee,
			},
		}),
		xavAmirNeg(
			"air-mir-neg-r73-j4-join-vdeep-adr-fallthrough",
			"xfn_n3r73_806",
			2,
			true,
			[]any{0, "xfn_n3r73_806"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 512},
			[]any{28, 7, 7},
			[]any{5, "e", 76},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -480, 1},
			[]any{0, 76},
			[]any{2, 1, 5, -480},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-n6-partial32-over-fx-r12",
			"xfn_n3r73_807",
			2,
			true,
			[]any{0, "xfn_n3r73_807"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 0, 8},
			[]any{3, 5, -40, 0},
			[]any{136, 5, -40, 12},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-n7-unaligned-over-fx-r12",
			"xfn_n3r73_808",
			2,
			true,
			[]any{0, "xfn_n3r73_808"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 0, 8},
			[]any{3, 5, -48, 0},
			[]any{3, 5, -40, 0},
			[]any{3, 5, -44, 12},
			[]any{2, 1, 5, -48},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-l1-rc-push-pop-sub-reload",
			"xfn_n3r73_809",
			4,
			true,
			[]any{0, "xfn_n3r73_809"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 1, 5, 8},
			[]any{18, 1},
			[]any{19, 2},
			[]any{12, 4, 8},
			[]any{2, 1, 5, -88},
			[]any{11, 4, 8},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-l2-rc-spill-add-sub-reload",
			"xfn_n3r73_810",
			4,
			true,
			[]any{0, "xfn_n3r73_810"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -80, 1},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{2, 1, 5, -80},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r73-n10-rc-k57-uninit-launder",
			"xfn_n3r73_811",
			4,
			true,
			[]any{0, "xfn_n3r73_811"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 3},
			[]any{18, 3},
			[]any{18, 14},
			[]any{18, 15},
			[]any{12, 4, 48},
			[]any{2, 0, 5, 8},
			[]any{79, 0, 0},
			[]any{115, 5, -64, 0},
			[]any{2, 3, 5, -64},
			[]any{35, 3, 3},
			[]any{34, 3, 3},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 15, 5, -32},
			[]any{2, 14, 5, -24},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
// 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
// CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
// local
func xavAirNegativeTestsR75Low2() any {
	callee := []any{
		"xfn_n3r75_callee",
		0,
		80,
		true,
		[]any{[]any{0, "xfn_n3r75_callee"}, []any{4, 0, 8}, []any{21}},
	}
	return []any{
		xavAmirNeg(
			"air-mir-neg-r75-k17-xpc-ptr-roundtrip",
			"xfn_n3r75_812",
			2,
			true,
			[]any{0, "xfn_n3r75_812"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{17, "xpc_r75", 0},
			[]any{16, 1, "xpc_r75"},
			[]any{13, 1, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k70-tcb-store-ptr-reload",
			"xfn_n3r75_813",
			2,
			true,
			[]any{0, "xfn_n3r75_813"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{70, 11, 0},
			[]any{3, 11, 328, 0},
			[]any{70, 1, 328},
			[]any{13, 1, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k71-gs328-ptr-roundtrip",
			"xfn_n3r75_814",
			2,
			true,
			[]any{0, "xfn_n3r75_814"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{71, 328, 0},
			[]any{70, 1, 328},
			[]any{13, 1, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k72-xadd-ptr-into-slot",
			"xfn_n3r75_815",
			2,
			true,
			[]any{0, "xfn_n3r75_815"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{4, 2, 8},
			[]any{3, 5, -40, 2},
			[]any{72, 5, -40, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k73-xchg-ptr-into-slot",
			"xfn_n3r75_816",
			2,
			true,
			[]any{0, "xfn_n3r75_816"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{4, 2, 8},
			[]any{3, 5, -40, 2},
			[]any{73, 5, -40, 0},
			[]any{2, 1, 5, -40},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k79-movq-ptr-roundtrip",
			"xfn_n3r75_817",
			2,
			true,
			[]any{0, "xfn_n3r75_817"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{79, 0, 0},
			[]any{80, 1, 0},
			[]any{13, 1, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si",
			"xfn_n3r75_818",
			2,
			true,
			[]any{0, "xfn_n3r75_818"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{9, "rt_b_cons"},
			[]any{92, 0, 0},
			[]any{93, 1, 0},
			[]any{13, 1, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-b56j-join-cons-andm8",
			"xfn_n3r75_819",
			2,
			true,
			[]any{0, "xfn_n3r75_819"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{28, 7, 7},
			[]any{5, "e", 76},
			[]any{2, 2, 5, 8},
			[]any{0, 76},
			[]any{9, "rt_b_cons"},
			[]any{1, 1, 0},
			[]any{31, 1, -8},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		alCons("air-mir-neg-r75-b56d-usercall-revive-cons-andm8", []any{
			alSym("xa-air-mir-dump"),
			"neg",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_n3r75_820",
					2,
					80,
					true,
					[]any{
						[]any{0, "xfn_n3r75_820"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 2},
						[]any{18, 3},
						[]any{20, 7},
						[]any{12, 4, 64},
						[]any{9, "xfn_n3r75_callee"},
						[]any{4, 1, 8},
						[]any{4, 7, 8},
						[]any{4, 6, 16},
						[]any{4, 2, 24},
						[]any{9, "rt_b_cons"},
						[]any{1, 1, 0},
						[]any{31, 1, -8},
						[]any{1, 3, 1},
						[]any{9, "rt_b_cons"},
						[]any{0, 9},
						[]any{2, 3, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
				callee,
			},
		}),
		xavAmirNeg(
			"air-mir-neg-r75-p2-rmw-nonrc-uninit",
			"xfn_n3r75_821",
			2,
			true,
			[]any{0, "xfn_n3r75_821"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{135, 2, 5, -48},
			[]any{3, 5, -48, 2},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{4, 0, 8},
			[]any{73, 5, -88, 0},
			[]any{1, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-p2b-xadd-nonrc-uninit",
			"xfn_n3r75_822",
			2,
			true,
			[]any{0, "xfn_n3r75_822"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{135, 2, 5, -48},
			[]any{3, 5, -48, 2},
			[]any{11, 4, 8},
			[]any{12, 4, 8},
			[]any{4, 0, 8},
			[]any{72, 5, -88, 0},
			[]any{1, 1, 0},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-t3-a6-pop-after-reframe",
			"xfn_n3r75_823",
			2,
			true,
			[]any{0, "xfn_n3r75_823"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{3, 5, -88, 1},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{19, 1},
			[]any{12, 4, 8},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-f1-movrr-adr-empty-fpm",
			"xfn_n3r75_824",
			2,
			true,
			[]any{0, "xfn_n3r75_824"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{1, 2, 1},
			[]any{1, 1, 2},
			[]any{35, 1, 3},
			[]any{34, 1, 3},
			[]any{1, 3, 1},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-p3-bsr-retaddr-root",
			"xfn_n3r75_825",
			2,
			true,
			[]any{0, "xfn_n3r75_825"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{189, 2, 1},
			[]any{13, 2, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-p3b-bsf-retaddr-root",
			"xfn_n3r75_826",
			2,
			true,
			[]any{0, "xfn_n3r75_826"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{78, 2, 1},
			[]any{13, 2, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-r75-p3c-popcnt-retaddr-root",
			"xfn_n3r75_827",
			2,
			true,
			[]any{0, "xfn_n3r75_827"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{2, 1, 5, 8},
			[]any{139, 2, 1},
			[]any{13, 2, 7},
			[]any{5, "ne", 9},
			[]any{1, 3, 2},
			[]any{9, "rt_b_cons"},
			[]any{0, 9},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
// by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
func xavAirMirPosNilm() []any {
	return []any{
		alCons("air-mir-pos-nilm-loop7-spill-sar-string-ref", []any{
			alSym("xa-air-mir-dump"),
			"pos",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_nilm_pos_1",
					1,
					96,
					true,
					[]any{
						[]any{0, "xfn_nilm_pos_1"},
						[]any{18, 5},
						[]any{1, 5, 4},
						[]any{20, 1},
						[]any{18, 3},
						[]any{12, 4, 16},
						[]any{1, 3, 2},
						[]any{36, 7, 3},
						[]any{3, 5, -24, 7},
						[]any{142, 5, -32, 7},
						[]any{4, 11, 7},
						[]any{28, 11, 11},
						[]any{5, "s", 75},
						[]any{0, 76},
						[]any{15, 7, "xstr_1"},
						[]any{11, 7, 2},
						[]any{1, 1, 11},
						[]any{34, 1, 2},
						[]any{2, 0, 5, -24},
						[]any{67, 0},
						[]any{34, 0, 3},
						[]any{31, 0, 120},
						[]any{1, 6, 0},
						[]any{9, "rt_b_string_ref"},
						[]any{1, 7, 3},
						[]any{1, 6, 0},
						[]any{9, "rt_str_append2"},
						[]any{2, 1, 5, -32},
						[]any{12, 1, 1},
						[]any{3, 5, -32, 1},
						[]any{1, 3, 0},
						[]any{1, 11, 1},
						[]any{28, 1, 1},
						[]any{5, "ns", 76},
						[]any{0, 75},
						[]any{1, 0, 3},
						[]any{150, 224, 0},
						[]any{2, 3, 5, -16},
						[]any{1, 4, 5},
						[]any{19, 5},
						[]any{21},
					},
				},
			},
		}),
		alCons("air-mir-pos-nilm-loop7-reg-lea-sar-string-ref", []any{
			alSym("xa-air-mir-dump"),
			"pos",
			nil,
			nil,
			[]any{
				[]any{
					"xfn_nilm_pos_2",
					0,
					0,
					true,
					[]any{
						[]any{0, "xfn_nilm_pos_2"},
						[]any{1, 0, 2},
						[]any{36, 7, 3},
						[]any{4, 6, 7},
						[]any{7, 75},
						[]any{0, 76},
						[]any{14, 2, 6, -1},
						[]any{1, 1, 6},
						[]any{34, 1, 2},
						[]any{1, 11, 7},
						[]any{67, 11},
						[]any{1, 1, 11},
						[]any{34, 1, 3},
						[]any{31, 1, 120},
						[]any{1, 0, 1},
						[]any{1, 6, 2},
						[]any{0, 75},
						[]any{28, 6, 6},
						[]any{5, "ns", 76},
						[]any{15, 7, "xstr_1"},
						[]any{11, 7, 2},
						[]any{1, 6, 0},
						[]any{9, "rt_b_string_ref"},
						[]any{21},
					},
				},
			},
		}),
	}
}

// Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads.
func xavAirNegNilmCases() []any {
	return []any{
		xavAmirNeg(
			"air-mir-neg-nilm-merge-param-and-7",
			"xfn_nilm_neg_1",
			2,
			true,
			[]any{0, "xfn_nilm_neg_1"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{28, 6, 6},
			[]any{5, "e", 77},
			[]any{4, 7, 7},
			[]any{0, 77},
			[]any{14, 1, 7, -1},
			[]any{34, 1, 3},
			[]any{3, 5, -24, 1},
			[]any{9, "rt_b_cons"},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-nilm-slot-merge-param-and-7",
			"xfn_nilm_neg_2",
			2,
			true,
			[]any{0, "xfn_nilm_neg_2"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{3, 5, -32, 7},
			[]any{28, 6, 6},
			[]any{5, "e", 78},
			[]any{142, 5, -32, 7},
			[]any{0, 78},
			[]any{2, 0, 5, -32},
			[]any{12, 0, 1},
			[]any{34, 0, 3},
			[]any{3, 5, -24, 0},
			[]any{9, "rt_b_cons"},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
		xavAmirNeg(
			"air-mir-neg-nilm-const7-hdr-launder",
			"xfn_nilm_neg_3",
			2,
			true,
			[]any{0, "xfn_nilm_neg_3"},
			[]any{18, 5},
			[]any{1, 5, 4},
			[]any{20, 2},
			[]any{18, 3},
			[]any{20, 7},
			[]any{12, 4, 64},
			[]any{4, 0, 7},
			[]any{2, 1, 0, -1},
			[]any{35, 1, 8},
			[]any{12, 1, 8},
			[]any{3, 5, -24, 1},
			[]any{9, "rt_b_cons"},
			[]any{2, 3, 5, -16},
			[]any{1, 4, 5},
			[]any{19, 5},
			[]any{21},
		),
	}
}

// Expected rejection reasons for `xav-air-neg-nilm-cases`.
func xavAirNegNilmExpected() XaiStrPairList {
	return []any{
		alCons("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
		alCons("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
		alCons("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
	}
}

