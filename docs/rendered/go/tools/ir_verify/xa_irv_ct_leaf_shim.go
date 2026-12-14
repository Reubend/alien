// [Alien pure view (go) | 36 fns, 0 structs | 0 effectful]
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

// Table of the 8 zero-copy C-ABI crypto exports: (c-sym fast-rt alien-export aead12-p).
func xclShimOps() any {
	return []any{
		[]any{
			"alien_aes128_gcm_seal",
			"rt_zc_aes128_gcm_seal_ctx",
			"crypto_cabi/alien-aes128-gcm-seal",
			true,
		},
		[]any{
			"alien_aes128_gcm_open",
			"rt_zc_aes128_gcm_open_ctx",
			"crypto_cabi/alien-aes128-gcm-open",
			true,
		},
		[]any{
			"alien_aes256_gcm_seal",
			"rt_zc_aes256_gcm_seal_ctx",
			"crypto_cabi/alien-aes256-gcm-seal",
			true,
		},
		[]any{
			"alien_aes256_gcm_open",
			"rt_zc_aes256_gcm_open_ctx",
			"crypto_cabi/alien-aes256-gcm-open",
			true,
		},
		[]any{
			"alien_chacha20_poly1305_seal",
			"rt_zc_chacha20_poly1305_seal_ctx",
			"crypto_cabi/alien-chacha20-poly1305-seal",
			true,
		},
		[]any{
			"alien_chacha20_poly1305_open",
			"rt_zc_chacha20_poly1305_open_ctx",
			"crypto_cabi/alien-chacha20-poly1305-open",
			true,
		},
		[]any{"alien_sha256", "rt_zc_sha256_raw", "crypto_cabi/alien-sha256", nil},
		[]any{"alien_hmac_sha256", "rt_zc_hmac_sha256_raw", "crypto_cabi/alien-hmac-sha256", nil},
	}
}

// Look up an entry in `xcl-shim-ops` by base C symbol name, or nil.
// local
func xclShimOpFind(tbl any, base string) any {
	if (tbl == nil) {
		return nil
	} else if alEqual(caar(tbl), base) {
		return alHead(tbl)
	} else {
		return xclShimOpFind(alTail(tbl), base)
	}
}

// Resolve shim policy (vec pk 0 op-row) for a C-ABI shim or AArch64 TC helper, or nil.
func xclShimPolicy(arch string, name string) any {
	if (alEqual(arch, "aarch64") &&
		(alEqual(name, "__xa_a64_tramp_tc_save") || alEqual(name, "__xa_a64_tramp_tc_rest"))) {
		return []any{7, 0, nil}
	} else if ((alLen(name) > 11) && alEqual(alSub(name, 0, 11), "xa_lf_fast_")) {
		row := xclShimOpFind(xclShimOps(), alSub(name, 11, alLen(name)))
		if (row == nil) {
			return nil
		} else {
			return []any{5, 0, row}
		}
	} else if ((alLen(name) > 11) && alEqual(alSub(name, 0, 11), "xa_lf_slow_")) {
		row := xclShimOpFind(xclShimOps(), alSub(name, 11, alLen(name)))
		if (row == nil) {
			return nil
		} else {
			return []any{6, 0, row}
		}
	} else {
		row := xclShimOpFind(xclShimOps(), name)
		if (row == nil) {
			return nil
		} else {
			return []any{4, 0, row}
		}
	}
}

// List of all C-ABI shim symbol names (plus AArch64 TC helpers) for default `--ct-leaf` discovery.
func xclShimKnownNames(arch string) any {
	return xclShimKnownLoop(
		xclShimOps(),
		func() any { if alEqual(arch, "aarch64") { return []any{"__xa_a64_tramp_tc_save", "__xa_a64_tramp_tc_rest"} }; return nil }(),
	)
}

// Accumulate `(base xa_lf_fast_<base> xa_lf_slow_<base>)` for every row of `xcl-shim-ops`.
// local
func xclShimKnownLoop(rows any, acc any) any {
	if (rows == nil) {
		return acc
	} else {
		b := caar(rows)
		return xclShimKnownLoop(
			alTail(rows),
			alCons(b, alCons(alCat("xa_lf_fast_", b), alCons(alCat("xa_lf_slow_", b), acc))),
		)
	}
}

// True when `v` is a `GLOBAL` pointer (plain `27` or catch-tagged `27 + 64*(ci+1)`).
func xclGlobalP(v int64) bool {
	return ((v & 63) == 27)
}

// Extract catch-handler instruction index from a catch-tagged `GLOBAL(ci)`, or -1 if untagged.
func xclGlobalCi(v int64) int64 {
	if (alTruthy(xclGlobalP(v)) && (v > 27)) {
		return alWrap((alShr(v, 6) - 1))
	} else {
		return -1
	}
}

// Tag `GLOBAL` with catch-handler instruction index `ci` (`ci >= 0`).
func xclGlobalWithCi(ci int64) int64 {
	return alWrap((27 + alWrap((64 * alWrap((ci + 1))))))
}

// Build a section-scoped reverse map `(addr -> sym-name | 'dup)` over executable symbols in section `want-shndx`
// (or all executable sections when `want-shndx < 0` on linked ELFs). Collisions record `'dup` fail-closed.
func xclAddrSymMapSec(syms any, wantShndx int64) any {
	return xclAddrSymLoop(mapKeys(syms), syms, wantShndx, map[any]any{})
}

// Backwards-compatible wrapper over `xcl-addr-sym-map-sec` without section filtering.
func xclAddrSymMap(syms any) any {
	return xclAddrSymMapSec(syms, -1)
}

// Fold helper for `xcl-addr-sym-map-sec`.
// local
func xclAddrSymLoop(ks any, syms any, wantShndx int64, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		nm := alHead(ks)
		e := alGet(syms, nm)
		ok := (vecp(e) && ((wantShndx < 0) || ((alLen(e) > 3) && (alAt(e, 3) == wantShndx))))
		if (!alTruthy(ok)) {
			return xclAddrSymLoop(alTail(ks), syms, wantShndx, acc)
		} else {
			a := alAt(e, 1)
			prev := alGet(acc, a)
			nv := func() any {
				if (prev == nil) {
					return nm
				} else if alEqual(prev, nm) {
					return nm
				} else {
					return alSym("dup")
				}
			}()
			return xclAddrSymLoop(alTail(ks), syms, wantShndx, alPut(acc, a, nv))
		}
	}
}

// Find section index matching `name` in ELF section header string table with strict bounds checking, or -1.
// local
func xclFindSecNamed(s string, shoff int64, shnum int64, shstrOff int64, i int64, name string) int64 {
	if (i >= shnum) {
		return -1
	} else {
		noff := bytesU32At(s, alWrap((shoff + alWrap((i * 64)))))
		p := alWrap((shstrOff + noff))
		if ((noff >= 0) && (p < alLen(s)) && alEqual(xclCstr(s, p), name)) {
			return i
		} else {
			return xclFindSecNamed(s, shoff, shnum, shstrOff, alWrap((i + 1)), name)
		}
	}
}

// Collect ALL `.rela.text` relocation records for `ET_REL` validation and catch-handler discovery:
// returns `(vec etype text-idx relas)` where each entry in `relas` is
// `(vec r-off r-type sym-type sym-shndx sym-val addend)` (or `'bad` on truncated/overflowing fields).
func xclElfTextRelas(s string, shoff int64, shnum int64, etype int64) any {
	shstrIdx := bytesU16At(s, 62)
	if ((shstrIdx <= 0) || (shstrIdx >= shnum)) {
		return []any{etype, -1, nil}
	} else {
		shstrSh := xclShdr(s, shoff, shstrIdx)
		shstrOff := alAt(shstrSh, 3)
		textIdx := xclFindSecNamed(s, shoff, shnum, shstrOff, 0, ".text")
		relaIdx := xclFindSecNamed(s, shoff, shnum, shstrOff, 0, ".rela.text")
		symIdx := xclFindSymtab(s, shoff, 0, shnum)
		if ((textIdx < 0) || (relaIdx < 0) || (symIdx < 0)) {
			return []any{etype, textIdx, nil}
		} else {
			rsh := xclShdr(s, shoff, relaIdx)
			ssh := xclShdr(s, shoff, symIdx)
			roff := alAt(rsh, 3)
			rsz := alAt(rsh, 4)
			soff := alAt(ssh, 3)
			ssz := alAt(ssh, 4)
			if ((roff < 0) ||
				(rsz < 0) ||
				(alWrap((roff + rsz)) > alLen(s)) ||
				(soff < 0) ||
				(ssz < 0) ||
				(alWrap((soff + ssz)) > alLen(s))) {
				return []any{etype, textIdx, alSym("bad")}
			} else {
				return []any{
					etype,
					textIdx,
					xclElfRelaLoop(s, roff, alWrap(alDiv(rsz, 24)), soff, alWrap(alDiv(ssz, 24)), 0, nil),
				}
			}
		}
	}
}

// Scan every `.rela.text` entry safely using `bytes-u32-at` (`r_type`, `r_sym`) and signed `bytes-i64-at` (`r_addend`).
// local
func xclElfRelaLoop(s string, roff int64, rn int64, soff int64, sn int64, i int64, acc any) any {
	if (i >= rn) {
		return reverse(acc)
	} else {
		e := alWrap((roff + alWrap((i * 24))))
		off := bytesU64At(s, e)
		rt := bytesU32At(s, alWrap((e + 8)))
		si := bytesU32At(s, alWrap((e + 12)))
		addend := bytesI64At(s, alWrap((e + 16)))
		if (!(alTruthy(fixnump(off)) && alTruthy(fixnump(addend)) && (off >= 0) && (si >= 0) && (si < sn))) {
			return xclElfRelaLoop(s, roff, rn, soff, sn, alWrap((i + 1)), alCons([]any{-1, rt, -1, -1, 0, 0}, acc))
		} else {
			se := alWrap((soff + alWrap((si * 24))))
			stType := (alAt(s, alWrap((se + 4))) & 15)
			stShndx := bytesU16At(s, alWrap((se + 6)))
			stVal := bytesU64At(s, alWrap((se + 8)))
			if (!alTruthy(fixnump(stVal))) {
				return xclElfRelaLoop(
					s,
					roff,
					rn,
					soff,
					sn,
					alWrap((i + 1)),
					alCons([]any{off, rt, -1, -1, 0, 0}, acc),
				)
			} else {
				return xclElfRelaLoop(
					s,
					roff,
					rn,
					soff,
					sn,
					alWrap((i + 1)),
					alCons([]any{off, rt, stType, stShndx, stVal, addend}, acc),
				)
			}
		}
	}
}

// Find the instruction index containing byte offset `rel-off` (`0 <= rel-off < size`), or -1.
// local
func xclFindInsAtOff(im any, n int64, relOff int64, i int64) int64 {
	if (i >= n) {
		return -1
	} else {
		ins := alGet(im, i)
		ioff := alAt(ins, 11)
		ilen := alAt(ins, 0)
		if ((relOff >= ioff) && (relOff < alWrap((ioff + ilen)))) {
			return i
		} else {
			return xclFindInsAtOff(im, n, relOff, alWrap((i + 1)))
		}
	}
}

// Validate EVERY `.rela.text` relocation overlapping `[addr, addr + size)` in an `ET_REL` object (fail closed on any
// branch/call relocation, symbol-targeted relocation, or unexpected type) and extract intra-function catch leaders
// for slow shims (`pk == 6`). Returns `(vec catch-map catch-leaders errs)`.
func xclShimCheckRelas(relInfo any, im any, om any, n int64, addr int64, size int64, arch string, pk int64, asym any) any {
	if ((relInfo == nil) || (!vecp(relInfo))) {
		return []any{map[any]any{}, nil, nil}
	} else {
		etype := alAt(relInfo, 0)
		textIdx := alAt(relInfo, 1)
		relas := alAt(relInfo, 2)
		if (!(etype == 1)) {
			return []any{map[any]any{}, nil, nil}
		} else if alEq(relas, alSym("bad")) {
			return []any{map[any]any{}, nil, []any{": corrupt .rela.text section in ET_REL object"}}
		} else {
			return xclShimRelaLoop(
				relas,
				textIdx,
				im,
				om,
				n,
				addr,
				alWrap((addr + size)),
				arch,
				pk,
				asym,
				map[any]any{},
				nil,
				nil,
			)
		}
	}
}

// Fold `.rela.text` records overlapping `[addr, end)`, validating each relocation and building `(cm leaders errs)`.
// local
func xclShimRelaLoop(relas any, textIdx int64, im any, om any, n int64, addr int64, end int64, arch string, pk int64, asym any, cm any, leaders any, errs any) any {
	if (relas == nil) {
		return []any{cm, leaders, reverse(errs)}
	} else {
		r := alHead(relas)
		roff := alAt(r, 0)
		rt := alAt(r, 1)
		stTy := alAt(r, 2)
		stSh := alAt(r, 3)
		stVal := alAt(r, 4)
		addend := alAt(r, 5)
		if (roff < 0) {
			return xclShimRelaLoop(
				alTail(relas),
				textIdx,
				im,
				om,
				n,
				addr,
				end,
				arch,
				pk,
				asym,
				cm,
				leaders,
				alCons(": malformed .rela.text entry (out-of-range offset/sym/addend)", errs),
			)
		} else if ((roff < addr) || (roff >= end)) {
			return xclShimRelaLoop(alTail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
		} else {
			ii := xclFindInsAtOff(im, n, alWrap((roff - addr)), 0)
			ins := func() any { if (ii >= 0) { return alGet(im, ii) }; return nil }()
			op := func() any { if (ins == nil) { return -1 }; return alAt(ins, 1) }()
			mem := func() any { if (ins == nil) { return nil }; return alAt(ins, 4) }()
			a64 := alEqual(arch, "aarch64")
			kindOk := alAnd(
				(stTy == 3),
				func() any {
					return func() any { if alTruthy(a64) { return (((rt == 275) || (rt == 277)) && ((op == 12) || (op == 11) || (op == 1))) }; return ((rt == 2) && ((op == 0) || (op == 1) || (op == 12)) && (!(mem == nil)) && (alAt(mem, 0) == -2)) }()
				},
			)
			if (!alTruthy(kindOk)) {
				return xclShimRelaLoop(
					alTail(relas),
					textIdx,
					im,
					om,
					n,
					addr,
					end,
					arch,
					pk,
					asym,
					cm,
					leaders,
					alCons(alCat("+0x", xclHex(alWrap((roff - addr))), ": forbidden or unmodeled .rela.text relocation (type ", alStr(rt), ", sym-type ", alStr(stTy), ") on op ", alStr(op)), errs),
				)
			} else if (stSh == textIdx) {
				tgt := func() any { if alTruthy(a64) { return alWrap((stVal + addend)) }; return alWrap((alWrap((stVal + addend)) + 4)) }()
				tnm := func() any { if (asym == nil) { return nil }; return alGet(asym, tgt) }()
				inFn := ((tgt > addr) && (tgt < end))
				ti := func() any { if alTruthy(inFn) { return alGet(om, alWrap((tgt - addr))) }; return nil }()
				if (!(pk == 6)) {
					return xclShimRelaLoop(
						alTail(relas),
						textIdx,
						im,
						om,
						n,
						addr,
						end,
						arch,
						pk,
						asym,
						cm,
						leaders,
						alCons(alCat("+0x", xclHex(alWrap((roff - addr))), ": .text relocation forbidden outside slow shim"), errs),
					)
				} else if (alTruthy(inFn) && (!(ti == nil))) {
					return xclShimRelaLoop(
						alTail(relas),
						textIdx,
						im,
						om,
						n,
						addr,
						end,
						arch,
						pk,
						asym,
						alPut(cm, ii, ti),
						func() any { if alTruthy(member(ti, leaders)) { return leaders }; return alCons(ti, leaders) }(),
						errs,
					)
				} else if alEqual(tnm, "rt_bad_ret") {
					return xclShimRelaLoop(alTail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
				} else {
					return xclShimRelaLoop(
						alTail(relas),
						textIdx,
						im,
						om,
						n,
						addr,
						end,
						arch,
						pk,
						asym,
						cm,
						leaders,
						alCons(alCat("+0x", xclHex(alWrap((roff - addr))), ": unallowlisted .text relocation target 0x", xclHex(tgt)), errs),
					)
				}
			} else {
				return xclShimRelaLoop(alTail(relas), textIdx, im, om, n, addr, end, arch, pk, asym, cm, leaders, errs)
			}
		}
	}
}

// True when `pol` describes a 12-argument AEAD fast or slow shim (with caller stack arguments).
func xclShimAead12P(pol any) bool {
	pk := alAt(pol, 0)
	return (((pk == 5) || (pk == 6)) &&
		(alLen(pol) > 2) &&
		(!(alAt(pol, 2) == nil)) &&
		alTruthy(nth(3, alAt(pol, 2))))
}

// True when an incoming stack-arg read over `[lo, end)` is inside the exact 12-arg caller window.
func xclShimStackArgOkP(arch string, pol any, lo int64, end int64) bool {
	if (!alTruthy(xclShimAead12P(pol))) {
		return nil
	} else if alEqual(arch, "aarch64") {
		return ((lo >= 0) &&
			(end <= 32) &&
			((lo & 7) == 0) &&
			((alWrap((end - lo)) == 8) || (alWrap((end - lo)) == 16)))
	} else {
		return ((lo >= 8) && (end <= 56) && ((lo & 7) == 0) && (alWrap((end - lo)) == 8))
	}
}

// Check whether an external branch (`op` in 3..5) to symbol `tnm` is exact-allowlisted for `pol`.
// Returns -2 (allowed external transfer checking balanced sp + zero secrets), -3 (noreturn trap), or -1 (reject).
func xclShimExtBranchKind(pol any, op int64, tnm any) int64 {
	pk := alAt(pol, 0)
	row := func() any { if (alLen(pol) > 2) { return alAt(pol, 2) }; return nil }()
	if ((tnm == nil) || (!stringp(tnm)) || (pk < 4)) {
		return -1
	} else if ((pk == 4) &&
		((op == 3) || (op == 4)) &&
		(!(row == nil)) &&
		alEqual(tnm, alCat("xa_lf_slow_", nth(0, row)))) {
		return -2
	} else if ((pk == 5) &&
		(op == 5) &&
		(!(row == nil)) &&
		(!(alTruthy(nth(3, row)))) &&
		alEqual(tnm, nth(1, row))) {
		return -2
	} else if ((pk == 6) && alEqual(tnm, "rt_err_catch_depth")) {
		return -3
	} else {
		return -1
	}
}

// Check whether a direct `call`/`bl` to symbol `tnm` is exact-allowlisted for `pol`, returning its summary tag or nil.
func xclShimCallKind(arch string, pol any, tnm any) any {
	pk := alAt(pol, 0)
	row := func() any { if (alLen(pol) > 2) { return alAt(pol, 2) }; return nil }()
	if ((tnm == nil) || (!stringp(tnm))) {
		return nil
	} else if ((pk == 5) && (!(row == nil)) && alTruthy(nth(3, row)) && alEqual(tnm, nth(1, row))) {
		return alSym("rt-zc")
	} else if (!(pk == 6)) {
		return nil
	} else if (alEqual(tnm, "rt_lib_enter") || alEqual(tnm, "rt_lib_attach_tc")) {
		return alSym("tc-init")
	} else if (alEqual(arch, "aarch64") && alEqual(tnm, "__xa_a64_tramp_tc_save")) {
		return alSym("tc-save")
	} else if (alEqual(arch, "aarch64") && alEqual(tnm, "__xa_a64_tramp_tc_rest")) {
		return alSym("tc-rest")
	} else if (alEqual(tnm, "rt_ffi_u64_to_val") ||
		alEqual(tnm, "rt_ffi_i64_to_val") ||
		alEqual(tnm, "rt_ffi_val_to_i64")) {
		return alSym("ffi-box")
	} else if ((!(row == nil)) && alEqual(tnm, nth(2, row))) {
		return alSym("export")
	} else if (alEqual(tnm, "rt_ffi_cleanup_unwind") ||
		alEqual(tnm, "rt_ffi_set_last_err_val") ||
		alEqual(tnm, "rt_arena_unwind_to_depth")) {
		return alSym("cleanup")
	} else {
		return nil
	}
}

// Check TC-free register discipline on `pk in {4, 5}`: forbid ALL reads, writes, or memory references of
// `r15` (x86-64) or `x28`/`x18` (AArch64). Invoked centrally in `xcl-walk` for every instruction.
func xclShimTcRegErr(arch string, pk int64, ins any) any {
	if (!((pk == 4) || (pk == 5))) {
		return nil
	} else {
		mem := alAt(ins, 4)
		mregs := func() any { if (mem == nil) { return nil }; return xclMregs(mem) }()
		all := xavAppendFast(alAt(ins, 2), xavAppendFast(alAt(ins, 3), mregs))
		if alEqual(arch, "aarch64") {
			if (alTruthy(member(28, all)) || alTruthy(member(18, all))) {
				return "TC-free shim must not read or write x28/x18"
			} else {
				return nil
			}
		} else if alTruthy(member(15, all)) {
			return "TC-free shim must not read or write r15"
		} else {
			return nil
		}
	}
}

// Check callee register-preservation contract on `pk == 7` (`__xa_a64_tramp_tc_{save,rest}`):
// may write ONLY `x16`, `x17`, and `flags (80)` (preserving x0..x15, x18..x30, sp, v0..v31).
func xclShimTcHelperErr(pk int64, ins any) any {
	if (!(pk == 7)) {
		return nil
	} else {
		return xclShimTcHelperDsts(
			xavAppendFast(
				alAt(ins, 2),
				func() any { if (alAt(ins, 8) == nil) { return nil }; return alAt(ins, 8) }(),
			),
		)
	}
}

// Check every destination key in `ds` lies in `'(16 17 80)`.
// local
func xclShimTcHelperDsts(ds any) any {
	if (ds == nil) {
		return nil
	} else if alTruthy(member(alHead(ds), []any{16, 17, 80})) {
		return xclShimTcHelperDsts(alTail(ds))
	} else {
		return "TC save/restore helper must only write x16/x17/flags"
	}
}

// Check whether falling off the end of symbol `sym` at `addr + size` is allowed (only `alien_<op>` -> `xa_lf_fast_<op>`).
func xclShimFallthroughOkP(cx any) bool {
	pol := alGet(cx, "pol")
	pk := alAt(pol, 0)
	row := func() any { if (alLen(pol) > 2) { return alAt(pol, 2) }; return nil }()
	asym := alGet(cx, "asym")
	return ((pk == 4) &&
		(!(row == nil)) &&
		((asym == nil) ||
			alEqual(alGet(asym, alWrap((alGet(cx, "addr") + alGet(cx, "size")))), alCat("xa_lf_fast_", nth(0, row)))))
}

// Apply a caller-saved register clobber set (setting each key to `1` = public P) after an allowlisted call.
// local
func xclShimClobber(st any, ks any) any {
	if (ks == nil) {
		return st
	} else {
		return xclShimClobber(xclSet(st, alHead(ks), 1), alTail(ks))
	}
}

// Check that none of `ks` hold a secret (`2`) before an allowlisted shim call; returns error message or nil.
// local
func xclShimCheckPubRegs(st any, ks any, msg string) any {
	if (ks == nil) {
		return nil
	} else if (xclRv(st, alHead(ks)) == 2) {
		return msg
	} else {
		return xclShimCheckPubRegs(st, alTail(ks), msg)
	}
}

// All caller-saved GPRs + vector registers + flags for SysV x86-64 or AAPCS64.
// local
func xclShimCallClob(a64 bool) any {
	if alTruthy(a64) {
		return xavAppendFast(
			[]any{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 30, 80},
			xavAppendFast(xclRange(32, 40, nil), xclRange(48, 64, nil)),
		)
	} else {
		return xavAppendFast([]any{0, 1, 2, 6, 7, 8, 9, 10, 11, 80}, xclRange(16, 80, nil))
	}
}

// Execute an allowlisted direct `call`/`bl` (`op == 18`) inside a fast or slow shim: returns `(cons st1 errs)`.
// Enforces exact 16B-aligned `sp <= 0`, zero secrets in ALL GPRs/vecs/stack, full 96B `ctx` init on `'rt-zc`,
// and exact `x28=TCB(11)` + bounded `[lo, lo+120) <= 0` on `'tc-save`/`'tc-rest`.
func xclShimStepCall(st any, ins any, cx any) any {
	arch := alGet(cx, "arch")
	a64 := alEqual(arch, "aarch64")
	ck := alAt(ins, 10)
	clob := xclShimCallClob(a64)
	spK := func() any { if alTruthy(a64) { return 31 }; return 4 }()
	sp := xclRv(st, spK)
	spOk := ((xclK(sp) == 5) &&
		(xclSplo(sp) == xclSphi(sp)) &&
		(xclSplo(sp) <= 0) &&
		((xclSplo(sp) & 15) == func() any { if alTruthy(a64) { return 0 }; return 8 }()))
	cs := xclSecKeysC(st, mapKeys(alAt(st, 1)), nil)
	vecKs := xclSecKeys(st, alAt(alGet(cx, "av"), 2), nil)
	gprKs := xclSecKeys(
		st,
		xclRange(0, func() any { if alTruthy(a64) { return 31 }; return 16 }(), []any{80}),
		nil,
	)
	e0 := func() any {
		if (!alTruthy(spOk)) {
			return []any{"call with untracked, positive, or misaligned stack pointer"}
		} else if (!(cs == nil)) {
			return []any{"secret left on stack across shim call"}
		} else if (!(vecKs == nil)) {
			return []any{"secret left in vector register across shim call"}
		} else if (!(gprKs == nil)) {
			return []any{"secret left in GPR/flags across shim call"}
		} else {
			return nil
		}
	}()
	if alEq(ck, alSym("rt-zc")) {
		argk := func() any { if alTruthy(a64) { return 0 }; return 7 }()
		av := xclRv(st, argk)
		lo := func() any { if (xclK(av) == 5) { return xclSplo(av) }; return 1 }()
		ctxOk := alAnd(
			(xclK(av) == 5),
			func() any {
				return alAnd(
					(xclSplo(av) == xclSphi(av)),
					func() any {
						return alAnd(
							spOk,
							func() any {
								return ((lo >= xclSplo(sp)) &&
									(alWrap((lo + 96)) <= 0) &&
									((lo & 3) == 0) &&
									(!(xclCjoinRange(st, xclCkey(lo), xclCkey(alWrap((lo + 95))), 1) == 2)))
							},
						)
					},
				)
			},
		)
		e1 := func() any { if alTruthy(ctxOk) { return e0 }; return alCons("untracked, out-of-frame, or uninitialized/secret 96B ctx passed to rt_zc_*", e0) }()
		st1 := xclSet(xclShimClobber(st, clob), 0, 2)
		return alCons(xclSet(st1, 81, -1), e1)
	} else if alEq(ck, alSym("tc-init")) {
		st0 := xclSet(xclShimClobber(st, clob), 0, 11)
		st1 := func() any { if alTruthy(a64) { return st0 }; return xclSet(xclSet(st0, 2, 43), 85, 1) }()
		return alCons(xclSet(st1, 81, -1), e0)
	} else if (alEq(ck, alSym("tc-save")) || alEq(ck, alSym("tc-rest"))) {
		sv := xclRv(st, 9)
		lo := func() any { if (xclK(sv) == 5) { return xclSplo(sv) }; return 1 }()
		bufOk := alAnd(
			(xclRv(st, 28) == 11),
			func() any {
				return alAnd(
					(xclK(sv) == 5),
					func() any {
						return alAnd(
							(xclSplo(sv) == xclSphi(sv)),
							func() any {
								return alAnd(
									spOk,
									func() any {
										return ((lo >= xclSphi(sp)) && (alWrap((lo + 120)) <= 0) && ((lo & 7) == 0))
									},
								)
							},
						)
					},
				)
			},
		)
		restOk := alOr(
			alEq(ck, alSym("tc-save")),
			func() any {
				return alAnd(
					bufOk,
					func() any {
						return (!(xclCjoinRange(st, xclCkey(lo), xclCkey(alWrap((lo + 119))), 1) == 2))
					},
				)
			},
		)
		e1 := func() any {
			if (!alTruthy(bufOk)) {
				return alCons("invalid x28 (must be TCB) or out-of-frame/unaligned x9 save buffer", e0)
			} else if (!alTruthy(restOk)) {
				return alCons("uninitialized or secret save buffer passed to __xa_a64_tramp_tc_rest", e0)
			} else {
				return e0
			}
		}()
		st0 := func() any { if (alEq(ck, alSym("tc-save")) && alTruthy(bufOk)) { return xclCstore(st, xclCkey(lo), xclCkey(alWrap((lo + 119))), lo, alWrap((lo + 120)), 1, true) }; return st }()
		st1 := xclShimClobber(st0, []any{16, 17, 30, 80})
		return alCons(xclSet(st1, 81, -1), e1)
	} else if (alEq(ck, alSym("ffi-box")) || alEq(ck, alSym("cleanup")) || alEq(ck, alSym("export"))) {
		return alCons(xclSet(xclShimClobber(st, clob), 81, -1), e0)
	} else {
		return alCons(st, alCons("unallowlisted call target in shim", e0))
	}
}

// Propagate post-call throwing state to the active slow-shim catch handler recorded in `st[86]`.
func xclShimPropCatch(cx any, i int64, ins any, stPost any) any {
	pol := alGet(cx, "pol")
	pk := alAt(pol, 0)
	ck := alAt(ins, 10)
	ci := xclRv(stPost, 86)
	if (!((pk == 6) &&
		alTruthy(member(ck, []any{alSym("ffi-box"), alSym("export"), alSym("cleanup")})) &&
		(ci >= 0))) {
		return cx
	} else {
		a64 := alEqual(alGet(cx, "arch"), "aarch64")
		tfp := alMapGetOr(alAt(stPost, 1), -1, 1)
		tsp := alMapGetOr(alAt(stPost, 1), -2, 1)
		if (!((xclK(tfp) == 5) && (xclK(tsp) == 5))) {
			return xclErr(cx, i, "throwing call with untracked TCB_TRAP_FP/SP for catch handler")
		} else {
			st0 := xclSet(xclSet(stPost, 0, 1), 81, -1)
			st1 := func() any { if alTruthy(a64) { return st0 }; return xclSet(xclSet(st0, 5, tfp), 4, tsp) }()
			return xclProp(cx, ci, st1)
		}
	}
}

// Verify the exact 3-instruction linear `arch_prctl(ARCH_SET_GS, old_gs)` syscall sequence at index `i`:
// `mov $0x9e, %eax; mov $0x1001, %edi; syscall` with `rsi == OLD_GS (43)` and zero secrets.
// local
func xclShimStepSyscall(st any, i int64, cx any) any {
	im := alGet(cx, "ins")
	lead := alGet(cx, "lead")
	i1 := func() any { if (i >= 1) { return alGet(im, alWrap((i - 1))) }; return nil }()
	i2 := func() any { if (i >= 2) { return alGet(im, alWrap((i - 2))) }; return nil }()
	seqOk := ((!(i1 == nil)) &&
		(!(i2 == nil)) &&
		(!(alHas(lead, i))) &&
		(!(alHas(lead, alWrap((i - 1))))) &&
		(alAt(i2, 1) == 2) &&
		alEqual(alAt(i2, 2), []any{0}) &&
		(alAt(i2, 9) == 158) &&
		(alAt(i1, 1) == 2) &&
		alEqual(alAt(i1, 2), []any{7}) &&
		(alAt(i1, 9) == 4097) &&
		(xclRv(st, 6) == 43))
	cs := xclSecKeysC(st, mapKeys(alAt(st, 1)), nil)
	vs := xclSecKeys(st, alAt(alGet(cx, "av"), 2), nil)
	gs := xclSecKeys(st, xclRange(0, 16, []any{80}), nil)
	st1 := xclSet(xclShimClobber(st, []any{0, 1, 11, 80}), 85, 0)
	if (!alTruthy(seqOk)) {
		return alCons(st1, []any{"syscall must be exact linear arch_prctl(ARCH_SET_GS, old_gs)"})
	} else if ((!(cs == nil)) || (!(vs == nil)) || (!(gs == nil))) {
		return alCons(st1, []any{"secret live across arch_prctl syscall"})
	} else {
		return alCons(xclSet(st1, 81, -1), nil)
	}
}

// Execute a validated `%gs:[disp32]` load or store (`op == 20`) inside a slow trampoline (`pk == 6`).
// local
func xclShimStepGs(st any, ins any, av any) any {
	mem := alAt(ins, 4)
	dir := alAt(mem, 4)
	disp := alAt(mem, 2)
	ss := alAt(ins, 3)
	if (!(xclRv(st, 85) == 1)) {
		return alCons(st, []any{"%gs: access when %gs.base is not proven to be TCB"})
	} else if (dir == 1) {
		lv := func() any {
			if (disp == 0) {
				return 11
			} else if (disp == 208) {
				return 19
			} else if (disp == 344) {
				return alMapGetOr(alAt(st, 1), -1, 1)
			} else if (disp == 352) {
				return alMapGetOr(alAt(st, 1), -2, 1)
			} else if (disp == 360) {
				return 27
			} else if (disp == 70032) {
				return 43
			} else {
				return 1
			}
		}()
		return xclFinish(st, vecSet(ins, 4, nil), lv, av, nil)
	} else {
		sv := func() any { if (ss == nil) { return xclPv(alAt(ins, 9)) }; return xclJkeys(st, ss, -1) }()
		r := xclStoreEx(st, []any{2, disp, 11}, 8, sv, xclRv(st, 4), 6)
		return alCons(alHead(r), func() any { if (alTail(r) == nil) { return nil }; return []any{alTail(r)} }())
	}
}

// Execute shim-only ops `19..24` (`push imm8`, `%gs:` mov, `wrgsbase`/`syscall`/`lock xadd`, AArch64 `stp-pre`/`ldp-post`,
// `ldaxr`/`stlxr`, `ldar`/`ldarb`). Fails closed whenever `pk` does not admit the opcode.
func xclShimStepOp(st any, ins any, i int64, cx any) any {
	op := alAt(ins, 1)
	pol := alGet(cx, "pol")
	pk := alAt(pol, 0)
	av := alGet(cx, "av")
	arch := alGet(cx, "arch")
	txt := alAt(ins, 6)
	if (op == 19) {
		if (!(pk == 6)) {
			return alCons(st, []any{"push imm8 is only permitted in slow trampolines"})
		} else {
			sp := xclRv(st, 4)
			if (!((xclK(sp) == 5) && (xclSplo(sp) == xclSphi(sp)))) {
				return alCons(st, []any{"push imm8 with untracked stack pointer"})
			} else {
				o := alWrap((xclSplo(sp) - 8))
				return xclFinish(
					xclSet(st, 4, xclSpv(o, o)),
					[]any{0, 0, nil, nil, []any{4, -1, 0, 8, 2, 1}, -1, "", nil, nil, 0, nil, 0},
					xclPv(alAt(ins, 9)),
					av,
					nil,
				)
			}
		}
	} else if (op == 20) {
		if (!(pk == 6)) {
			return alCons(st, []any{"TC-free shim must not access %gs:"})
		} else {
			return xclShimStepGs(st, ins, av)
		}
	} else if (op == 21) {
		if (!(pk == 6)) {
			return alCons(st, []any{"TC-free shim must not execute wrgsbase/syscall/lock"})
		} else if alEqual(txt, "syscall") {
			return xclShimStepSyscall(st, i, cx)
		} else if alEqual(txt, "wrgsbase") {
			sv := xclRv(st, alHead(alAt(ins, 3)))
			if (!(sv == 43)) {
				return alCons(xclSet(st, 85, 0), []any{"wrgsbase requires OLD_GS provenance from rt_lib_enter"})
			} else {
				return alCons(xclSet(st, 85, 0), nil)
			}
		} else if alEqual(txt, "rdgsbase") {
			return xclFinish(st, vecSet(ins, 4, nil), 43, av, nil)
		} else if alEqual(txt, "lock xadd") {
			mem := alAt(ins, 4)
			ea := xclEa(st, mem)
			sv := xclRv(st, alHead(alAt(ins, 3)))
			okM := alAnd(
				(alAt(ea, 0) == 2),
				func() any {
					return alAnd(xclGlobalP(alAt(ea, 2)), func() any { return (alAt(ea, 1) == 0) })
				},
			)
			okV := ((xclK(sv) == 1) || (xclK(sv) == 6))
			if (!alTruthy(okM)) {
				return alCons(st, []any{"lock xadd must target a public GLOBAL address"})
			} else if (!alTruthy(okV)) {
				return alCons(st, []any{"lock xadd operand must be a public scalar"})
			} else {
				return xclFinish(st, vecSet(ins, 4, nil), 1, av, nil)
			}
		} else {
			return alCons(st, []any{alCat("unmodeled op 21: ", txt)})
		}
	} else if (op == 22) {
		if (!((pk == 5) || (pk == 6))) {
			return alCons(st, []any{"writeback stp/ldp is only permitted in shims"})
		} else {
			return xclShimStepA64Pair(st, ins, pol, arch)
		}
	} else if (op == 23) {
		if (!(pk == 6)) {
			return alCons(st, []any{"ldaxr/stlxr is only permitted in slow trampolines"})
		} else {
			rn := alHead(alAt(ins, 3))
			bv := xclRv(st, rn)
			sv := func() any { if pairp(alTail(alAt(ins, 3))) { return xclRv(st, alHead(alTail(alAt(ins, 3)))) }; return 1 }()
			okV := ((xclK(sv) == 1) || (xclK(sv) == 6))
			if (!alTruthy(xclGlobalP(bv))) {
				return alCons(st, []any{"ldaxr/stlxr must target a public GLOBAL address"})
			} else if (!alTruthy(okV)) {
				return alCons(st, []any{"stlxr operand must be a public scalar"})
			} else {
				return xclFinish(st, vecSet(ins, 4, nil), 1, av, nil)
			}
		}
	} else if (op == 24) {
		if (pk < 4) {
			return alCons(st, []any{"ldar/ldarb is only permitted in shims"})
		} else {
			fe := xclA64FrameErr(st, ins, av)
			ml := xclMloadEx(st, ins, nil, pol, arch)
			lv := alHead(ml)
			err := alOr(fe, func() any { return alTail(ml) })
			e0 := func() any { if (err == nil) { return nil }; return []any{err} }()
			return xclFinish(
				st,
				vecSet(ins, 4, nil),
				func() any { if (lv == -1) { return 1 }; return lv }(),
				av,
				e0,
			)
		}
	} else {
		return alCons(st, []any{alCat("unmodeled shim op ", alStr(op))})
	}
}

// Execute AArch64 64-bit GPR `stp-pre` (dir=2) or `ldp-post` (dir=1) using exact raw `(vec rt rt2)` in `ins[10]`,
// enforcing 16-byte SP alignment, exact `xzr` (`31`) slot mapping, and frame / caller-stack-arg bounds.
// local
func xclShimStepA64Pair(st any, ins any, pol any, arch string) any {
	mem := alAt(ins, 4)
	dir := alAt(mem, 4)
	imm := alAt(ins, 9)
	pair := alAt(ins, 10)
	pk := alAt(pol, 0)
	sp := xclRv(st, 31)
	if (!(vecp(pair) && (alAt(mem, 0) == 31) && (xclK(sp) == 5) && (xclSplo(sp) == xclSphi(sp)))) {
		return alCons(st, []any{"writeback stp/ldp with non-sp or untracked stack pointer"})
	} else {
		cur := xclSplo(sp)
		nlo := alWrap((cur + imm))
		rt := alAt(pair, 0)
		rt2 := alAt(pair, 1)
		if (!(((cur & 15) == 0) && ((nlo & 15) == 0) && (nlo <= 0))) {
			return alCons(st, []any{"writeback stp/ldp violates 16-byte SP alignment or entry_sp bound"})
		} else if (dir == 2) {
			if (imm >= 0) {
				return alCons(st, []any{"stp-pre must decrement sp"})
			} else {
				st1 := xclSet(st, 31, xclSpv(nlo, nlo))
				v0 := func() any { if (rt == 31) { return xclPv(0) }; return xclRv(st1, rt) }()
				v1 := func() any { if (rt2 == 31) { return xclPv(0) }; return xclRv(st1, rt2) }()
				r0 := xclStoreEx(st1, []any{0, nlo, nlo}, 8, v0, xclSpv(nlo, nlo), pk)
				r1 := xclStoreEx(
					alHead(r0),
					[]any{0, alWrap((nlo + 8)), alWrap((nlo + 8))},
					8,
					v1,
					xclSpv(nlo, nlo),
					pk,
				)
				e0 := func() any { if (alTail(r0) == nil) { return nil }; return []any{alTail(r0)} }()
				e1 := func() any { if (alTail(r1) == nil) { return e0 }; return alCons(alTail(r1), e0) }()
				return alCons(alHead(r1), e1)
			}
		} else {
			rdOk := alAnd(
				(imm > 0),
				func() any {
					return alOr(
						(alWrap((cur + 16)) <= 0),
						func() any {
							return xclShimStackArgOkP(arch, pol, cur, alWrap((cur + 16)))
						},
					)
				},
			)
			if (!alTruthy(rdOk)) {
				return alCons(st, []any{"ldp-post reads outside frame/stack-arg window or has non-positive imm"})
			} else {
				inArg := (alWrap((cur + 16)) > 0)
				v0a := func() any { if alTruthy(inArg) { return 1 }; return xclLoadEx(st, []any{0, cur, cur}, 8, nil, pk) }()
				v1a := func() any { if alTruthy(inArg) { return 1 }; return xclLoadEx(st, []any{0, alWrap((cur + 8)), alWrap((cur + 8))}, 8, nil, pk) }()
				v0 := func() any { if ((xclK(v0a) == 6) && (!(pk == 6))) { return 1 }; return v0a }()
				v1 := func() any { if ((xclK(v1a) == 6) && (!(pk == 6))) { return 1 }; return v1a }()
				st1 := func() any { if (rt == 31) { return st }; return xclSet(st, rt, v0) }()
				st2 := func() any { if (rt2 == 31) { return st1 }; return xclSet(st1, rt2, v1) }()
				return alCons(xclSet(xclSet(st2, 31, xclSpv(nlo, nlo)), 81, -1), nil)
			}
		}
	}
}

// Decode x86-64 `%gs:`-prefixed 64-bit `[disp32]` `mov` / `movq` (`89`, `8b`, `c7`) as shim op `20`, or fail closed.
// Rejects `0x66`/`0xF0`/`0xF2`/`0xF3` prefixes, non-REX.W partial-width forms, and any register base/index.
func xclX86GsDec(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	if (!(pf == 8)) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "forbidden extra prefix with %gs:")
	} else if ((rex & 8) == 0) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "non-64-bit %gs: mov (REX.W required)")
	} else if (!((b == 137) || (b == 139) || (b == 199))) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "unmodeled %gs:-prefixed instruction")
	} else {
		mr := xclModrm(code, alWrap((q + 1)), end, rex)
		if ((mr == nil) || (alAt(mr, 1) == 3)) {
			return xclBad(0, "truncated or register %gs: mov")
		} else {
			isz := func() any { if (b == 199) { return 4 }; return 0 }()
			ip := alWrap((alWrap((q + 1)) + alAt(mr, 0)))
			n := alWrap((alWrap((ip - p0)) + isz))
			gk := alAt(mr, 2)
			m := alAt(mr, 4)
			if (alWrap((ip + isz)) > end) {
				return xclBad(0, "truncated")
			} else if (!((alAt(m, 0) == -1) && (alAt(m, 1) == -1))) {
				return xclBad(n, "%gs: mov must use absolute [disp32] addressing")
			} else if ((b == 199) && (!((gk & 7) == 0))) {
				return xclBad(n, "unmodeled %gs: C7")
			} else if (b == 139) {
				return xclIns(n, 20, []any{gk}, nil, xclMemw(m, 8, 1), -1, "mov %gs:,r")
			} else if (b == 137) {
				return xclIns(n, 20, nil, []any{gk}, xclMemw(m, 8, 2), -1, "mov r,%gs:")
			} else {
				return vecSet(xclIns(n, 20, nil, nil, xclMemw(m, 8, 2), -1, "movq imm,%gs:"), 9, xclS32(code, ip))
			}
		}
	}
}

// Decode x86-64 64-bit `lock xadd` (`f0 REX.W 0f c1 /r`) as shim op `21`, or fail closed.
func xclX86LockDec(code string, p0 int64, q int64, end int64, pf int64, rex int64) any {
	if (!(pf == 16)) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "forbidden extra prefix with lock")
	} else if ((rex & 8) == 0) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "non-64-bit lock xadd (REX.W required)")
	} else if ((alWrap((q + 1)) >= end) ||
		(!(alAt(code, q) == 15)) ||
		(!(alAt(code, alWrap((q + 1))) == 193))) {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), "unmodeled lock-prefixed instruction")
	} else {
		mr := xclModrm(code, alWrap((q + 2)), end, rex)
		if ((mr == nil) || (alAt(mr, 1) == 3)) {
			return xclBad(0, "truncated or register lock xadd")
		} else {
			n := alWrap((alWrap((q - p0)) + alWrap((2 + alAt(mr, 0)))))
			gk := alAt(mr, 2)
			m := alAt(mr, 4)
			return xclIns(n, 21, []any{gk, 80}, alCons(gk, xclMregs(m)), xclMemw(m, 8, 0), -1, "lock xadd")
		}
	}
}

