// [Alien pure view (go) | 46 fns, 0 structs | 0 effectful]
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

// Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
// little-endian below).
func xaBeLeafGmNops(n any) any {
	return xaDwcBytes(xaBeLeafGmUnpack(reverse(xaPushNopsRaw(n, nil)), nil))
}

// Reversed byte list of packed fill entries pks pushed onto acc.
func xaBeLeafGmUnpack(pks any, acc any) any {
	if (pks == nil) {
		return acc
	} else {
		return xaBeLeafGmUnpack(
			alTail(pks),
			xaBeLeafGmUnpack1((alHead(pks) & 72057594037927935), alShr(alHead(pks), 56), acc),
		)
	}
}

// Push the low cnt bytes of v (little-endian) onto reversed acc.
func xaBeLeafGmUnpack1(v any, cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else {
		return xaBeLeafGmUnpack1(alShr(v, 8), alWrap((cnt - 1)), alCons((v & 255), acc))
	}
}

// Round p up to a multiple of a.
func xaBeLeafGmUp(p any, a any) any {
	return alWrap((alDiv(alWrap((p + alWrap((a - 1)))), a) * a))
}

// True when bytes [p, b) of text are all zero.
func xaBeLeafGmZerosP(text any, p any, b any) any {
	if (p >= b) {
		return true
	} else if (alAt(text, p) == 0) {
		return xaBeLeafGmZerosP(text, alWrap((p + 1)), b)
	} else {
		return nil
	}
}

// True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
// `align8` zero bytes. A zero-length gap is fill.
func xaBeLeafGmX64FillP(text any, p any, b any) any {
	return alOr(
		(p == b),
		func() any {
			return alOr(
				(((xaBeLeafGmUp(p, 16) == b) || (xaBeLeafGmUp(p, 32) == b)) &&
					alEqual(alSub(text, p, b), xaBeLeafGmNops(alWrap((b - p))))),
				func() any {
					return alAnd((xaBeLeafGmUp(p, 8) == b), func() any { return xaBeLeafGmZerosP(text, p, b) })
				},
			)
		},
	)
}

// Little-endian u32 of text at p.
func xaBeLeafGmW(text any, p any) any {
	return xaBeLeafMdRd(text, p, 4)
}

// True when words [p, b) are all `nop` (0xd503201f).
func xaBeLeafGmNopwP(text any, p any, b any) any {
	if (p >= b) {
		return true
	} else if (xaBeLeafGmW(text, p) == 3573751839) {
		return xaBeLeafGmNopwP(text, alWrap((p + 4)), b)
	} else {
		return nil
	}
}

// True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
// `align8` / `align16` zero words. A zero-length gap is fill.
func xaBeLeafGmA64FillP(text any, p any, b any) any {
	return alOr(
		(p == b),
		func() any {
			return alOr(
				alAnd((xaBeLeafGmUp(p, 32) == b), func() any { return xaBeLeafGmNopwP(text, p, b) }),
				func() any {
					return alAnd(
						((xaBeLeafGmUp(p, 8) == b) || (xaBeLeafGmUp(p, 16) == b)),
						func() any {
							return xaBeLeafGmZerosP(text, p, b)
						},
					)
				},
			)
		},
	)
}

// Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
// exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
func xaBeLeafGmBounds(text any, isa any, p any, b any, acc any) any {
	if (p == b) {
		return reverse(alCons(p, acc))
	} else if (p > b) {
		return nil
	} else if alEqual(isa, "x86-64") {
		n := xaDwcPkLen(xaDwcDecode(text, p, b))
		if (n <= 0) {
			return nil
		} else {
			return xaBeLeafGmBounds(text, isa, alWrap((p + n)), b, alCons(p, acc))
		}
	} else {
		return xaBeLeafGmBounds(text, isa, alWrap((p + 4)), b, alCons(p, acc))
	}
}

// End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
// exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
func xaBeLeafGmEnd(text any, isa any, start any, b any) any {
	if ((start < 0) || (start > b) || (b > alLen(text))) {
		return -1
	} else {
		return xaBeLeafGmFirstFill(text, isa, xaBeLeafGmBounds(text, isa, start, b, nil), b)
	}
}

func xaBeLeafGmFirstFill(text any, isa any, bs any, b any) any {
	if (bs == nil) {
		return -1
	} else if alTruthy(func() any { if alEqual(isa, "x86-64") { return xaBeLeafGmX64FillP(text, alHead(bs), b) }; return xaBeLeafGmA64FillP(text, alHead(bs), b) }()) {
		return alHead(bs)
	} else {
		return xaBeLeafGmFirstFill(text, isa, alTail(bs), b)
	}
}

// Offset of the global text symbol named nm, or -1.
func xaBeLeafGmGoff(globals any, nm any) any {
	return xaBeLeafMdOff(globals, nm)
}

// Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
// bailout label, else 1.
func xaBeLeafGmTier(bodies any, cSym any, isa any) any {
	b := xaBeLeafGmBody(bodies, cSym)
	if (b == nil) {
		return 0
	} else if alTruthy(xaBeLeafMdHasLblP(alTail(b), isa, xaBeLeafBailLbl(cSym))) {
		return 2
	} else {
		return 1
	}
}

// The `(c-sym . insts)` entry of bodies for c-sym, or nil.
func xaBeLeafGmBody(bodies any, cSym any) any {
	if (bodies == nil) {
		return nil
	} else if alEqual(alHead(alHead(bodies)), cSym) {
		return alHead(bodies)
	} else {
		return xaBeLeafGmBody(alTail(bodies), cSym)
	}
}

// One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
// cannot be derived exactly (the gate then reports the missing record).
func xaBeLeafGmRecord(cSym any, tier any, defs any, globals any, text any, isa any) any {
	tsz := alLen(text)
	cOff := xaBeLeafGmGoff(globals, cSym)
	fOff := func() any { if (tier > 0) { return xaBeLeafMdOff(defs, xaBeLeafFastLbl(cSym)) }; return 0 }()
	sOff := func() any { if (tier > 0) { return xaBeLeafMdOff(defs, xaBeLeafSlowLbl(cSym)) }; return 0 }()
	if (cOff < 0) {
		return nil
	} else if (tier == 0) {
		ce := xaBeLeafGmEnd(text, isa, cOff, xaBeLeafMdNext(defs, cOff, tsz))
		if (ce <= cOff) {
			return nil
		} else {
			return []any{cSym, 0, cOff, alWrap((ce - cOff)), 0, 0, 0, 0}
		}
	} else if ((fOff <= cOff) || (sOff <= fOff)) {
		return nil
	} else {
		ce := xaBeLeafGmEnd(text, isa, cOff, fOff)
		fe := xaBeLeafGmEnd(text, isa, fOff, sOff)
		se := xaBeLeafGmEnd(text, isa, sOff, xaBeLeafMdNext(defs, sOff, tsz))
		if ((ce <= cOff) ||
			(fe <= fOff) ||
			(se <= sOff) ||
			(!(xaBeLeafMdNext(defs, cOff, tsz) == fOff)) ||
			(!(xaBeLeafMdNext(defs, fOff, tsz) == sOff))) {
			return nil
		} else {
			return []any{
				cSym,
				tier,
				cOff,
				alWrap((ce - cOff)),
				fOff,
				alWrap((fe - fOff)),
				sOff,
				alWrap((se - sOff)),
			}
		}
	}
}

// Records of every export of exps (nil records dropped), sorted by c_off.
func xaBeLeafGmRecords(exps any, bodies any, defs any, globals any, text any, isa any, acc any) any {
	if (exps == nil) {
		return xaBeLeafGmSort(acc)
	} else {
		c := alHead(exps)
		r := xaBeLeafGmRecord(c, xaBeLeafGmTier(bodies, c, isa), defs, globals, text, isa)
		return xaBeLeafGmRecords(
			alTail(exps),
			bodies,
			defs,
			globals,
			text,
			isa,
			func() any { if (r == nil) { return acc }; return alCons(r, acc) }(),
		)
	}
}

// Insertion sort of records by c_off.
func xaBeLeafGmSort(rs any) any {
	return xaBeLeafGmSortLoop(rs, nil)
}

func xaBeLeafGmSortLoop(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafGmSortLoop(alTail(rs), xaBeLeafGmIns(alHead(rs), acc, nil))
	}
}

func xaBeLeafGmIns(r any, xs any, pre any) any {
	if (xs == nil) {
		return xaRevPrepend(pre, []any{r})
	} else if (alVecRef(r, 2) <= alVecRef(alHead(xs), 2)) {
		return xaRevPrepend(pre, alCons(r, xs))
	} else {
		return xaBeLeafGmIns(r, alTail(xs), alCons(alHead(xs), pre))
	}
}

// Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed).
func xaBeLeafGmExports(gdefs any, libP any, libPfx any) any {
	if (!alTruthy(libP)) {
		return nil
	} else {
		return xaBeLeafGmMinus(gdefs, xaFfiLifecycleNames(libPfx), nil)
	}
}

func xaBeLeafGmMinus(xs any, drop any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeLeafGmInP(alHead(xs), drop)) {
		return xaBeLeafGmMinus(alTail(xs), drop, acc)
	} else {
		return xaBeLeafGmMinus(alTail(xs), drop, alCons(alHead(xs), acc))
	}
}

// True when string x equals some element of xs.
func xaBeLeafGmInP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaBeLeafGmInP(x, alTail(xs))
	}
}

// Encode records as the section payload: header, 40-byte records, string table (exact size, no padding).
func xaBeLeafGmEncode(recs any) any {
	__th_1 := xaBeLeafMdU(xaListLen(recs), 4, xaBeLeafMdU(1, 4, xaBeLeafMdStr("ALNLEAF1", 0, nil)))
	__th_2 := xaBeLeafGmEncRecs(recs, 0, __th_1)
	__th_3 := xaBeLeafGmEncStrs(recs, __th_2)
	return xaDwcBytes(__th_3)
}

func xaBeLeafGmEncRecs(rs any, noff any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		return xaBeLeafGmEncRecs(
			alTail(rs),
			alWrap((noff + alWrap((alLen(alVecRef(r, 0)) + 1)))),
			func() any {
				__th_1 := acc
				__th_2 := xaBeLeafMdU(noff, 4, __th_1)
				__th_3 := xaBeLeafMdU(alVecRef(r, 1), 4, __th_2)
				__th_4 := xaBeLeafMdU(1, 4, __th_3)
				__th_5 := xaBeLeafMdU(0, 4, __th_4)
				__th_6 := xaBeLeafMdU(alVecRef(r, 2), 4, __th_5)
				__th_7 := xaBeLeafMdU(alVecRef(r, 3), 4, __th_6)
				__th_8 := xaBeLeafMdU(alVecRef(r, 4), 4, __th_7)
				__th_9 := xaBeLeafMdU(alVecRef(r, 5), 4, __th_8)
				__th_10 := xaBeLeafMdU(alVecRef(r, 6), 4, __th_9)
				return xaBeLeafMdU(alVecRef(r, 7), 4, __th_10)
			}(),
		)
	}
}

func xaBeLeafGmEncStrs(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafGmEncStrs(alTail(rs), alCons(0, xaBeLeafMdStr(alVecRef(alHead(rs), 0), 0, acc)))
	}
}

// NUL-terminated string of s at p (stopping at lim), or nil when unterminated.
func xaBeLeafGmCstr(s any, p any, lim any) any {
	e := xaBeLeafGmNul(s, p, lim)
	if (e < 0) {
		return nil
	} else {
		return alSub(s, p, e)
	}
}

func xaBeLeafGmNul(s any, p any, lim any) any {
	if (p >= lim) {
		return -1
	} else if (alAt(s, p) == 0) {
		return p
	} else {
		return xaBeLeafGmNul(s, alWrap((p + 1)), lim)
	}
}

// Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
// when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
// in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
func xaBeLeafGmDecode(s any) any {
	if ((!stringp(s)) ||
		(alLen(s) < 16) ||
		(!(alEqual(alSub(s, 0, 8), "ALNLEAF1"))) ||
		(!(xaBeLeafMdRd(s, 8, 4) == 1))) {
		return nil
	} else {
		n := xaBeLeafMdRd(s, 12, 4)
		sb := alWrap((16 + alWrap((40 * n))))
		sz := alLen(s)
		if ((sb > sz) ||
			((n > 0) && ((sb == sz) || (!(alAt(s, alWrap((sz - 1))) == 0)))) ||
			((n == 0) && (!(sb == sz)))) {
			return nil
		} else {
			rs := xaBeLeafGmDecRecs(s, 16, n, sb, sz, nil)
			if ((!(alEq(rs, alSym("bad")))) && alTruthy(xaBeLeafGmShapeOkP(rs, -1, nil))) {
				return rs
			} else {
				return nil
			}
		}
	}
}

func xaBeLeafGmDecRecs(s any, p any, k any, sb any, sz any, acc any) any {
	if (k <= 0) {
		return reverse(acc)
	} else {
		no := xaBeLeafGmF(s, p, 0)
		nm := func() any { if (alWrap((sb + no)) < sz) { return xaBeLeafGmCstr(s, alWrap((sb + no)), sz) }; return nil }()
		if ((nm == nil) ||
			(alLen(nm) == 0) ||
			(!(xaBeLeafGmF(s, p, 2) == 1)) ||
			(!(xaBeLeafGmF(s, p, 3) == 0))) {
			return alSym("bad")
		} else {
			return xaBeLeafGmDecRecs(
				s,
				alWrap((p + 40)),
				alWrap((k - 1)),
				sb,
				sz,
				alCons([]any{
					nm,
					xaBeLeafGmF(s, p, 1),
					1,
					xaBeLeafGmF(s, p, 4),
					xaBeLeafGmF(s, p, 5),
					xaBeLeafGmF(s, p, 6),
					xaBeLeafGmF(s, p, 7),
					xaBeLeafGmF(s, p, 8),
					xaBeLeafGmF(s, p, 9),
				}, acc),
			)
		}
	}
}

// Field i (u32) of the 40-byte record at p.
func xaBeLeafGmF(s any, p any, i any) any {
	return xaBeLeafMdRd(s, alWrap((p + alWrap((4 * i)))), 4)
}

// True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
// unique names (prev-end the end of the previous record's last range, names the names seen).
func xaBeLeafGmShapeOkP(rs any, prevEnd any, names any) any {
	if (rs == nil) {
		return true
	} else {
		r := alHead(rs)
		tier := alVecRef(r, 1)
		c0 := alVecRef(r, 3)
		cl := alVecRef(r, 4)
		f0 := alVecRef(r, 5)
		fl := alVecRef(r, 6)
		s0 := alVecRef(r, 7)
		sl := alVecRef(r, 8)
		ok := func() any {
			if (tier == 0) {
				return ((cl > 0) && (f0 == 0) && (fl == 0) && (s0 == 0) && (sl == 0))
			} else if ((tier == 1) || (tier == 2)) {
				return ((cl > 0) && (fl > 0) && (sl > 0) && (alWrap((c0 + cl)) <= f0) && (alWrap((f0 + fl)) <= s0))
			} else {
				return nil
			}
		}()
		end := func() any { if (tier == 0) { return alWrap((c0 + cl)) }; return alWrap((s0 + sl)) }()
		return alAnd(
			ok,
			func() any {
				return alAnd(
					(c0 >= prevEnd),
					func() any {
						return alAnd(
							(!(alTruthy(xaBeLeafGmInP(alVecRef(r, 0), names)))),
							func() any {
								return xaBeLeafGmShapeOkP(alTail(rs), end, alCons(alVecRef(r, 0), names))
							},
						)
					},
				)
			},
		)
	}
}

// Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
// libraries without `export-c` stay byte-identical).
func xaBeLeafGmPayload(bundle any, code any, isa any, exps any) any {
	if (exps == nil) {
		return nil
	} else {
		locals := xaObjBLocals(bundle)
		globals := xaObjBGlobals(bundle)
		text := xaObjElfPayloadStr(xaObjBText(bundle))
		bodies := xaBeLeafMdBodies(code, isa, nil)
		return xaBeLeafGmEncode(xaBeLeafGmRecords(exps, bodies, xaAppendFast(locals, globals), globals, text, isa, nil))
	}
}

// The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil.
func xaObjBLeafUnw(b any) any {
	if (xaListLen(b) > 17) {
		m := nth(17, b)
		if (stringp(m) && (alLen(m) > 0)) {
			return m
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw.
func xaBeLeafGmSet(b any, gate any, unw any) any {
	n := xaListLen(b)
	return xaBeLeafMdSetNth(
		xaBeLeafMdSetNth(
			func() any { if (n < 18) { return xaAppendFast(b, xaBeLeafGmNils(alWrap((18 - n)), nil)) }; return b }(),
			16,
			gate,
			0,
			nil,
		),
		17,
		unw,
		0,
		nil,
	)
}

func xaBeLeafGmNils(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeLeafGmNils(alWrap((k - 1)), alCons(nil, acc))
	}
}

// Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
// the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
func xaObjLeafTwinTd(td any, opts any) any {
	m := alGet(opts, "leaf-twin")
	k := func() any { if alTruthy(alGet(opts, "leaf-test-short-catch")) { return []any{alSym("short-catch")} }; return nil }()
	if ((m == nil) && (k == nil)) {
		return td
	} else if ((!(m == nil)) && (!alTruthy(xaTgtAppleP(td)))) {
		panic("--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target")
	} else if (xaListLen(td) >= 9) {
		return xaAppendFast(td, alCons(m, k))
	} else {
		return xaAppendFast(td, alCons(nil, alCons(m, k)))
	}
}

// True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
// never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
// `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
func xaObjLeafShortCatchP(td any) any {
	return (pairp(td) && (xaListLen(td) > 10) && alEq(nth(10, td), alSym("short-catch")))
}

// Twin mode of a target descriptor ('elf, 'manifest, or nil).
func xaObjLeafTwinMode(td any) any {
	if (pairp(td) && (xaListLen(td) > 9)) {
		return nth(9, td)
	} else {
		return nil
	}
}

// The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text.
func xaObjLeafAppleEmit(pb any, td any) any {
	m := xaObjLeafTwinMode(td)
	if alEq(m, alSym("elf")) {
		return xaObjElfEmit(pb)
	} else if alEq(m, alSym("manifest")) {
		return xaObjLeafManifest(pb)
	} else {
		return xaObjMachoEmit(pb)
	}
}

// True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged.
func xaObjLeafTwinBytesP(b any) any {
	return (stringp(b) &&
		(alLen(b) >= 4) &&
		(alEqual(alSub(b, 0, 4), xaDwcBytes([]any{70, 76, 69, 127})) || alEqual(alSub(b, 0, 4), "(ali")))
}

// Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
// symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
func xaObjLeafManifest(b any) any {
	return bytesConcat(
		[]any{
			"(alien-leaf-manifest 1\n (locals",
			xaObjLeafMfSyms(xaObjBLocals(b), nil),
			")\n (globals",
			xaObjLeafMfSyms(xaObjBGlobals(b), nil),
			")\n (exts",
			xaObjLeafMfStrs(xaObjBExts(b), nil),
			")\n (trelocs",
			xaObjLeafMfRels(xaObjBTrelocs(b), nil),
			"))\n",
		},
	)
}

func xaObjLeafMfQ(s any) any {
	return alCat("\"", alStr(s), "\"")
}

func xaObjLeafMfSyms(ss any, acc any) any {
	if (ss == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := alHead(ss)
		return xaObjLeafMfSyms(
			alTail(ss),
			alCons(alCat("\n  (", xaObjLeafMfQ(xaObjSymName(s)), " ", alStr(xaObjSymSec(s)), " ", alStr(xaObjSymOff(s)), " ", func() any {
				k := xaObjSymKind(s)
				if (k == nil) {
					return "none"
				} else {
					return alStr(k)
				}
			}(), ")"), acc),
		)
	}
}

func xaObjLeafMfStrs(ss any, acc any) any {
	if (ss == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xaObjLeafMfStrs(alTail(ss), alCons(alCat(" ", xaObjLeafMfQ(alHead(ss))), acc))
	}
}

func xaObjLeafMfRels(rs any, acc any) any {
	if (rs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		r := alHead(rs)
		return xaObjLeafMfRels(
			alTail(rs),
			alCons(alCat("\n  (", alStr(xaObjTrOff(r)), " ", alStr(xaObjTrKind(r)), " ", alStr(xaObjTrSkind(r)), " ", xaObjLeafMfQ(xaObjLblName(xaObjTrSname(r))), " ", alStr(xaObjTrAddend(r)), ")"), acc),
		)
	}
}

