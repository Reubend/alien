// [Alien pure view (go) | 173 fns, 0 structs | 19 effectful]
// effects: sys-exec=1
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }

// Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external.
func xaXaoTextRel5(opc any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	if (!(alTruthy(xaSbHasP(lbl, tbl)))) {
		return xaXaoTextLoop(
			rem,
			(pos + 5),
			tbl,
			alCons(xaPk1U32(opc, 0), chs),
			defs,
			alCons(alCons((pos + 1), lbl), rels),
		)
	} else {
		return xaXaoTextLoop(rem, (pos + 5), tbl, xaEncRel5Raw(opc, lbl, pos, tbl, chs), defs, rels)
	}
}

// Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations.
func xaXaoTextJcc(cc any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	if (!(alTruthy(xaSbHasP(lbl, tbl)))) {
		return xaXaoTextJccExt(cc, lbl, pos, rem, tbl, chs, defs, rels)
	} else {
		return xaXaoTextLoop(rem, (pos + 6), tbl, xaEncJccRaw(cc, lbl, pos, tbl, chs), defs, rels)
	}
}

// Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry.
func xaXaoTextJccExt(cc any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	ccnum := xaCcCode(cc)
	opc2 := (128 + ccnum)
	pk := xaPk2U32(15, opc2, 0)
	return xaXaoTextLoop(rem, (pos + 6), tbl, alCons(pk, chs), defs, alCons(alCons((pos + 2), lbl), rels))
}

// Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external.
func xaXaoTextRipop(opc any, r any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	if (!(alTruthy(xaSbHasP(lbl, tbl)))) {
		return xaXaoTextRipopExt(opc, r, lbl, pos, rem, tbl, chs, defs, rels)
	} else {
		return xaXaoTextLoop(rem, (pos + 7), tbl, xaEncRipopRaw(opc, r, lbl, pos, tbl, chs), defs, rels)
	}
}

// Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry.
func xaXaoTextRipopExt(opc any, r any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	rex := xaRex(1, xaRegHi(r), 0, 0)
	mrm := xaModrm(0, xaRegLo(r), 5)
	pk := xaPk3U32(rex, opc, mrm, 0)
	return xaXaoTextLoop(rem, (pos + 7), tbl, alCons(pk, chs), defs, alCons(alCons((pos + 3), lbl), rels))
}

// Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external.
func xaXaoTextMovdquXrip(xmm any, lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	sz := func() any { if (xaRegHi(xaChkReg16(xmm, "movdqu-xrip")) == 1) { return 9 }; return 8 }()
	if (!(alTruthy(xaSbHasP(lbl, tbl)))) {
		return xaXaoTextLoop(
			rem,
			(pos + sz),
			tbl,
			xaEncMovdquXripExt(xmm, chs),
			defs,
			alCons(alCons((pos + (sz - 4)), lbl), rels),
		)
	} else {
		return xaXaoTextLoop(rem, (pos + sz), tbl, xaEncMovdquXripRaw(xmm, lbl, pos, tbl, chs), defs, rels)
	}
}

// Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations.
func xaXaoTextLoop(insts any, pos any, tbl any, chs any, defs any, rels any) any {
	if (insts == nil) {
		return []any{pos, reverse(chs), reverse(defs), reverse(rels)}
	} else {
		ins := alHead(insts)
		rem := alTail(insts)
		op := alHead(ins)
		if alEqual(op, 0) {
			return xaXaoTextLbl(nth(1, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 7) {
			return xaXaoTextRel5(233, nth(1, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 9) {
			return xaXaoTextRel5(232, nth(1, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 5) {
			return xaXaoTextJcc(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 15) {
			return xaXaoTextRipop(141, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 16) {
			return xaXaoTextRipop(139, nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 17) {
			return xaXaoTextRipop(137, nth(2, ins), nth(1, ins), pos, rem, tbl, chs, defs, rels)
		} else if alEqual(op, 180) {
			return xaXaoTextMovdquXrip(nth(1, ins), nth(2, ins), pos, rem, tbl, chs, defs, rels)
		} else {
			sz := xaInstSize(ins, pos)
			nchs := xaEncInstRaw(ins, pos, tbl, chs)
			return xaXaoTextLoop(rem, (pos + sz), tbl, nchs, defs, rels)
		}
	}
}

// Record a string-named label's `.text` byte offset into the XAO symbol-definition list.
func xaXaoTextLbl(lbl any, pos any, rem any, tbl any, chs any, defs any, rels any) any {
	if stringp(lbl) {
		return xaXaoTextLoop(rem, pos, tbl, chs, alCons(alCons(lbl, pos), defs), rels)
	} else {
		return xaXaoTextLoop(rem, pos, tbl, chs, defs, rels)
	}
}

// Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations.
func xaXaoEncTextChs(codeinsts any) any {
	rel := xaRelaxCodeChunk(codeinsts, 0, 0, nil)
	tbl := nth(1, rel)
	rcode := nth(2, rel)
	return xaXaoTextLoop(rcode, 0, tbl, nil, nil, nil)
}

// Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
func xaXaoEncText(codeinsts any) any {
	r := xaXaoEncTextChs(codeinsts)
	return []any{nth(0, r), xaChunksToHexLoop(nth(1, r), nil), nth(2, r), nth(3, r)}
}

// Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
func xaXaoEncTextBin(codeinsts any) any {
	r := xaXaoEncTextChs(codeinsts)
	return []any{nth(0, r), xaChunksToBytes(nth(1, r)), nth(2, r), nth(3, r)}
}

// Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations.
func xaXaoDataLoop(insts any, pos any, chs any, defs any, rels any) any {
	if (insts == nil) {
		return []any{pos, reverse(chs), reverse(defs), reverse(rels)}
	} else {
		ins := alHead(insts)
		rem := alTail(insts)
		op := alHead(ins)
		if alEqual(op, 0) {
			return xaXaoDataLbl(nth(1, ins), pos, rem, chs, defs, rels)
		} else if alEqual(op, 47) {
			return xaXaoDataLoop(rem, (pos + 8), alCons(-8, chs), defs, alCons(alCons(pos, nth(1, ins)), rels))
		} else {
			sz := xaInstSize(ins, pos)
			nchs := xaEncInstRaw(ins, pos, nil, chs)
			return xaXaoDataLoop(rem, (pos + sz), nchs, defs, rels)
		}
	}
}

// Record a string-named label's data-section byte offset into the XAO symbol-definition list.
func xaXaoDataLbl(lbl any, pos any, rem any, chs any, defs any, rels any) any {
	if stringp(lbl) {
		return xaXaoDataLoop(rem, pos, chs, alCons(alCons(lbl, pos), defs), rels)
	} else {
		return xaXaoDataLoop(rem, pos, chs, defs, rels)
	}
}

// Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations.
func xaXaoEncDataChs(datainsts any) any {
	dnorm := xaNormInsts(datainsts)
	return xaXaoDataLoop(dnorm, 0, nil, nil, nil)
}

// Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
func xaXaoEncData(datainsts any) any {
	r := xaXaoEncDataChs(datainsts)
	return []any{nth(0, r), xaChunksToHexLoop(nth(1, r), nil), nth(2, r), nth(3, r)}
}

// Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
func xaXaoEncDataBin(datainsts any) any {
	r := xaXaoEncDataChs(datainsts)
	return []any{nth(0, r), xaChunksToBytes(nth(1, r)), nth(2, r), nth(3, r)}
}

// XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
// (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
func xaXaoEscRep(c any) any {
	if alEqual(c, 92) {
		return "\\\\"
	} else if alEqual(c, 32) {
		return "\\s"
	} else if alEqual(c, 9) {
		return "\\t"
	} else if alEqual(c, 10) {
		return "\\n"
	} else if alEqual(c, 13) {
		return "\\r"
	} else {
		return nil
	}
}

// Iteratively escape whitespace/backslash characters in an XAO1 symbol token.
func xaXaoEscLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		return xaJoinRev(alCons(alSub(s, start, n), acc))
	} else {
		r := xaXaoEscRep(alAt(s, i))
		if (r == nil) {
			return xaXaoEscLoop(s, (i + 1), n, start, acc)
		} else {
			return xaXaoEscLoop(s, (i + 1), n, (i + 1), alCons(r, alCons(alSub(s, start, i), acc)))
		}
	}
}

// Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`).
func xaXaoEsc(s any) any {
	if alEqual(alLen(s), 0) {
		return "\\e"
	} else {
		return xaXaoEscLoop(s, 0, alLen(s), 0, nil)
	}
}

// Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines.
func xaXaoFmtDefs(tag any, defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		ln := xaCat5(tag, " ", xaXaoEsc(alHead(d)), " ", alCat(alStr(alTail(d)), "\n"))
		return xaXaoFmtDefs(tag, alTail(defs), alCons(ln, acc))
	}
}

// Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines.
func xaXaoFmtRels(tag any, rels any, acc any) any {
	if (rels == nil) {
		return acc
	} else {
		r := alHead(rels)
		ln := xaCat5(tag, " ", alStr(alHead(r)), " ", alCat(xaXaoEsc(alTail(r)), "\n"))
		return xaXaoFmtRels(tag, alTail(rels), alCons(ln, acc))
	}
}

// Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines.
func xaXaoFmtExports(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		arity := nth(1, frec)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		p1 := xaCat4("EXPORT ", xaXaoEsc(fname), " ", xaXaoEsc(clbl))
		p2 := xaCat5(" ", xaXaoEsc(elbl), " ", alStr(arity), "\n")
		return xaXaoFmtExports(alTail(names), mod, alCons(alCat(p1, p2), acc))
	}
}

// Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs.
func xaXaoExtractUserTextEnd(defs any, lbl any, acc any) any {
	if (defs == nil) {
		return alCons(nil, reverse(acc))
	} else {
		d := alHead(defs)
		if alEqual(alHead(d), lbl) {
			return alCons(alTail(d), xaRevPrepend(acc, alTail(defs)))
		} else {
			return xaXaoExtractUserTextEnd(alTail(defs), lbl, alCons(d, acc))
		}
	}
}

// Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`).
func xaXaoFmtBtblFuns(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		ln := xaCat5("BTBL ", xaXaoEsc(clbl), " ", xaXaoEsc(elbl), "\n")
		return xaXaoFmtBtblFuns(alTail(names), mod, alCons(ln, acc))
	}
}

// Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions.
func xaXaoFmtBtblLams(items any, mod any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(alHead(it), 0) && pairp(alTail(it)) && stringp(nth(1, it))) {
			clbl := nth(1, it)
			fid := xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod))
			if (fid == nil) {
				return xaXaoFmtBtblLams(alTail(items), mod, acc)
			} else {
				elbl := xaObjSym("xen_", fid, mod)
				ln := xaCat5("BTBL ", xaXaoEsc(clbl), " ", xaXaoEsc(elbl), "\n")
				return xaXaoFmtBtblLams(alTail(items), mod, alCons(ln, acc))
			}
		} else {
			return xaXaoFmtBtblLams(alTail(items), mod, acc)
		}
	}
}

// Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded.
func xaXaoFmtUserTextEnd(ute any, acc any) any {
	if (ute == nil) {
		return acc
	} else {
		return alCons(xaCat3("USER_TEXT_END ", alStr(ute), "\n"), acc)
	}
}

// Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
// `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
func xaXaoPuMask(pu any, idx any, acc any) any {
	if (pu == nil) {
		return acc
	} else {
		nacc := func() any { if ((idx < 60) && stringp(alHead(pu))) { return (acc | alWrap(alShl(1, idx))) }; return acc }()
		return xaXaoPuMask(alTail(pu), (idx + 1), nacc)
	}
}

// Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters.
func xaXaoFmtUniqExports(names any, utbl any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		uhit := func() any {
			if (utbl == nil) {
				return nil
			} else {
				h1 := xaSbGet(fname, utbl)
				if (h1 == nil) {
					return xaSbGet(stringDowncase(fname), utbl)
				} else {
					return h1
				}
			}
		}()
		if ((uhit == nil) || (alTail(uhit) == nil)) {
			return xaXaoFmtUniqExports(alTail(names), utbl, acc)
		} else {
			umask := xaXaoPuMask(alHead(alTail(uhit)), 0, 0)
			if (umask > 0) {
				ln := xaCat5("UNIQ_EXPORT ", xaXaoEsc(stringDowncase(fname)), " ", alStr(umask), "\n")
				return xaXaoFmtUniqExports(alTail(names), utbl, alCons(ln, acc))
			} else {
				return xaXaoFmtUniqExports(alTail(names), utbl, acc)
			}
		}
	}
}

// Insertion-sort helper placing a `(key . val)` pair in lexicographical key order.
func xaXaoInsPairLoop[V any](p struct{ Head string; Tail V }, xs XaCompStrAlist[V], revpfx XaCompStrAlist[V]) XaCompStrAlist[V] {
	if ((xs == nil) || (xaStrCmp(p.Head, alHead(alHead(xs))) <= 0)) {
		return xaRevPrepend(revpfx, alCons(p, xs))
	} else {
		return xaXaoInsPairLoop(p, alTail(xs), alCons(alHead(xs), revpfx))
	}
}

// Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible.
func xaXaoSortPairs[V any](xs XaCompStrAlist[V], acc XaCompStrAlist[V]) XaCompStrAlist[V] {
	if (xs == nil) {
		return acc
	} else {
		return xaXaoSortPairs(alTail(xs), xaXaoInsPairLoop(alHead(xs), acc, nil))
	}
}

// Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map.
func xaXaoCollectCheckedUniq(ks any, globs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if ((alLen(k) >= 6) && alEqual(alSub(k, 0, 5), " ?xu ")) {
			vhit := xaSbGet(k, globs)
			umask := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			if (numberp(umask) && (umask > 0)) {
				return xaXaoCollectCheckedUniq(alTail(ks), globs, alCons(alCons(alSub(k, 5, alLen(k)), umask), acc))
			} else {
				return xaXaoCollectCheckedUniq(alTail(ks), globs, acc)
			}
		} else {
			return xaXaoCollectCheckedUniq(alTail(ks), globs, acc)
		}
	}
}

// Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines.
func xaXaoEmitUniqChecked(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		ln := xaCat5("UNIQ_CHECKED ", xaXaoEsc(alHead(p)), " ", alStr(alTail(p)), "\n")
		return xaXaoEmitUniqChecked(alTail(pairs), alCons(ln, acc))
	}
}

// Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs.
func xaXaoFmtUniqChecked(mod any, acc any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return acc
	} else {
		pairs := xaXaoCollectCheckedUniq(mapKeys(globs), globs, nil)
		if (pairs == nil) {
			return acc
		} else {
			return xaXaoEmitUniqChecked(xaXaoSortPairs(pairs, nil), acc)
		}
	}
}

// Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask.
func xaXaoFmtCapExports(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		low := stringDowncase(fname)
		globs := xaCmodXcmglobs(mod)
		xhit := func() any { if (globs == nil) { return nil }; return xaSbGet(alCat(" ?xf ", low), globs) }()
		xmask := func() any { if (xhit == nil) { return 0 }; return alTail(xhit) }()
		fchit := xaSbGet(fname, xaCmodFncaps(mod))
		dcaps := func() any { if ((fchit == nil) || (alTail(fchit) == nil)) { return nil }; return alHead(alTail(fchit)) }()
		cmask := (xmask | xaCapsToMask(dcaps))
		if (cmask > 0) {
			ln := xaCat5("CAP_EXPORT ", xaXaoEsc(low), " ", alStr(cmask), "\n")
			return xaXaoFmtCapExports(alTail(names), mod, alCons(ln, acc))
		} else {
			return xaXaoFmtCapExports(alTail(names), mod, acc)
		}
	}
}

// Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map.
func xaXaoCollectCheckedCapsMap(ks any, globs any, mp any) any {
	if (ks == nil) {
		return mp
	} else {
		k := alHead(ks)
		if ((alLen(k) >= 6) && alEqual(alSub(k, 0, 5), " ?xc ")) {
			vhit := xaSbGet(k, globs)
			cmask := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			if (numberp(cmask) && (cmask > 0)) {
				nm := alSub(k, 5, alLen(k))
				prev := alGet(mp, nm)
				nv := func() any { if (prev == nil) { return cmask }; return (prev | cmask) }()
				return xaXaoCollectCheckedCapsMap(alTail(ks), globs, alPut(mp, nm, nv))
			} else {
				return xaXaoCollectCheckedCapsMap(alTail(ks), globs, mp)
			}
		} else if ((alLen(k) >= 8) && alEqual(alSub(k, 0, 7), " ?xcok ")) {
			vhit := xaSbGet(k, globs)
			cmask := func() any { if (vhit == nil) { return 0 }; return alTail(vhit) }()
			if (numberp(cmask) && (cmask > 0)) {
				nm := alSub(k, 7, alLen(k))
				prev := alGet(mp, nm)
				nv := (65536 | func() any { if (prev == nil) { return cmask }; return (prev | cmask) }())
				return xaXaoCollectCheckedCapsMap(alTail(ks), globs, alPut(mp, nm, nv))
			} else {
				return xaXaoCollectCheckedCapsMap(alTail(ks), globs, mp)
			}
		} else {
			return xaXaoCollectCheckedCapsMap(alTail(ks), globs, mp)
		}
	}
}

// Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization.
func xaXaoMapToPairs(ks any, mp any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaXaoMapToPairs(alTail(ks), mp, alCons(alCons(k, alGet(mp, k)), acc))
	}
}

// Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs.
func xaXaoCollectCheckedCaps(ks any, globs any, acc any) any {
	mp := xaXaoCollectCheckedCapsMap(ks, globs, map[any]any{})
	return xaXaoMapToPairs(mapKeys(mp), mp, acc)
}

// Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines.
func xaXaoEmitCapChecked(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		ln := xaCat5("CAP_CHECKED ", xaXaoEsc(alHead(p)), " ", alStr(alTail(p)), "\n")
		return xaXaoEmitCapChecked(alTail(pairs), alCons(ln, acc))
	}
}

// Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees.
func xaXaoFmtCapChecked(mod any, acc any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return acc
	} else {
		pairs := xaXaoCollectCheckedCaps(mapKeys(globs), globs, nil)
		if (pairs == nil) {
			return acc
		} else {
			return xaXaoEmitCapChecked(xaXaoSortPairs(pairs, nil), acc)
		}
	}
}

// Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals.
func xaXaoFmtGlobFlag(mod any, key any, line any, acc any) any {
	globs := xaCmodXcmglobs(mod)
	hit := func() any { if (globs == nil) { return nil }; return xaSbGet(key, globs) }()
	if ((!(hit == nil)) && alEqual(alTail(hit), 1)) {
		return alCons(line, acc)
	} else {
		return acc
	}
}

// Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`.
func xaXaoFormat(objid any, initsym any, tres any, gres any, mres any, cres any, expnames any, mod any, userTextEnd any) any {
	a0 := alCons(xaCat3("XAO1 ", objid, "\n"), nil)
	a1 := alCons(xaCat3("INIT ", initsym, "\n"), a0)
	a2 := alCons(xaCat3("TEXT_LEN ", alStr(alHead(tres)), "\n"), a1)
	a3 := alCons(xaCat3("TEXT_HEX ", nth(1, tres), "\n"), a2)
	a4 := xaXaoFmtDefs("TEXT_DEF", nth(2, tres), a3)
	a5 := xaXaoFmtRels("TEXT_REL32", nth(3, tres), a4)
	a6 := alCons(xaCat3("GDATA_LEN ", alStr(alHead(gres)), "\n"), a5)
	a7 := alCons(xaCat3("GDATA_HEX ", nth(1, gres), "\n"), a6)
	a8 := xaXaoFmtDefs("GDATA_DEF", nth(2, gres), a7)
	a8b := alCons(xaCat3("MDATA_LEN ", alStr(alHead(mres)), "\n"), a8)
	a8c := alCons(xaCat3("MDATA_HEX ", nth(1, mres), "\n"), a8b)
	a8d := xaXaoFmtDefs("MDATA_DEF", nth(2, mres), a8c)
	a9 := alCons(xaCat3("CDATA_LEN ", alStr(alHead(cres)), "\n"), a8d)
	a10 := alCons(xaCat3("CDATA_HEX ", nth(1, cres), "\n"), a9)
	a11 := xaXaoFmtDefs("CDATA_DEF", nth(2, cres), a10)
	a12 := xaXaoFmtRels("CDATA_REL64", nth(3, cres), a11)
	a13 := xaXaoFmtExports(expnames, mod, a12)
	a13b := xaXaoFmtBtblFuns(xaCmodXcmfunord(mod), mod, a13)
	a13c := xaXaoFmtBtblLams(xaCmodXcmdata(mod), mod, a13b)
	a13d := xaXaoFmtUserTextEnd(userTextEnd, a13c)
	pubs := xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil)
	__th_1 := a13d
	__th_2 := xaXaoFmtUniqExports(pubs, xaCmodUtbl(mod), __th_1)
	__th_3 := xaXaoFmtUniqChecked(mod, __th_2)
	__th_4 := xaBorFmtXao(pubs, mod, __th_3)
	__th_5 := xaTrmpFmtCapGid(pubs, mod, objid, __th_4)
	__th_6 := xaXaoFmtCapChecked(mod, __th_5)
	__th_7 := xaXaoFmtGlobFlag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6)
	__th_8 := xaXaoFmtGlobFlag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7)
	__th_9 := alCons("END\n", __th_8)
	return xaJoinRev(__th_9)
}

// Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
// `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
// `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
// private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
func xaXaoGenStdRefs(funs any) any {
	plp := []any{alCons("xa-std-proper-list-p", 1)}
	if (xaSbGet("__xa_ref_all_pvec_l", funs) == nil) {
		return plp
	} else {
		return alCons(alCons("xa-pvec-len", 1), alCons(alCons("xa-pvec-ref", 2), plp))
	}
}

// Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
// imports as an extern.
func xaXaoSeedGenRefs(refs any, mod any) any {
	if (refs == nil) {
		return mod
	} else if (!(xaSbGet(alHead(alHead(refs)), xaCmodXcmfuns(mod)) == nil)) {
		return xaXaoSeedGenRefs(alTail(refs), mod)
	} else {
		return xaXaoSeedGenRefs(alTail(refs), xaXaoSeedExterns([]any{alHead(refs)}, mod))
	}
}

// `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front.
func xaXaoGenRefExterns(refs any, localSet any, extalist any) any {
	if (refs == nil) {
		return extalist
	} else if (!(xaSbGet(alHead(alHead(refs)), localSet) == nil)) {
		return xaXaoGenRefExterns(alTail(refs), localSet, extalist)
	} else {
		return xaXaoGenRefExterns(alTail(refs), localSet, alCons(alHead(refs), extalist))
	}
}

// Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
// An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
// mask is recorded under ` ?xb <name>` (cmask may then be 0).
func xaXaoSeedExterns(extlist any, mod any) any {
	if (extlist == nil) {
		return mod
	} else {
		ent := alHead(extlist)
		sym := alHead(ent)
		raw := alTail(ent)
		ar := func() any { if pairp(raw) { return alHead(raw) }; return raw }()
		rest := func() any { if pairp(raw) { return alTail(raw) }; return 0 }()
		umask := func() any { if pairp(rest) { return alHead(rest) }; return rest }()
		crest := func() any { if pairp(rest) { return alTail(rest) }; return 0 }()
		cmask0 := func() any { if pairp(crest) { return alHead(crest) }; return crest }()
		cmask := func() any { if numberp(cmask0) { return cmask0 }; return 0 }()
		bmask0 := func() any { if pairp(crest) { return alTail(crest) }; return 0 }()
		bmask := func() any { if numberp(bmask0) { return bmask0 }; return 0 }()
		nm := xaXaoExtName(sym)
		if alEqual(ar, -2) {
			panic(alCat("Pure error: extern mutable globals are not supported: ", nm))
		} else {
			rec := []any{0, ar, nil, nil}
			nfuns := xaSbPut(nm, rec, xaCmodXcmfuns(mod))
			nglobs0 := func() any { if ((ar > 0) && numberp(umask) && (umask > 0)) { return xaSbPut(alCat(" ?xu ", nm), umask, xaCmodXcmglobs(mod)) }; return xaCmodXcmglobs(mod) }()
			nglobs1 := xaSbPut(alCat(" ?xc ", nm), cmask, nglobs0)
			nglobs := func() any { if ((ar > 0) && (bmask > 0)) { return xaSbPut(alCat(" ?xb ", nm), bmask, nglobs1) }; return nglobs1 }()
			mod2 := xaCmodUpd(mod, _funs, nfuns, _globs, nglobs)
			return xaXaoSeedExterns(alTail(extlist), mod2)
		}
	}
}

// Normalize an external symbol or string name to lowercase for XAO extern table lookup.
func xaXaoExtName(sym any) any {
	if symbolp(sym) {
		return stringDowncase(alStr(sym))
	} else {
		return stringDowncase(sym)
	}
}

// Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads.
func xaZeroBytesLoop(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else if (n >= 8) {
		return xaZeroBytesLoop(alWrap((n - 8)), alCons(bytesU64(0), acc))
	} else if (n >= 4) {
		return xaZeroBytesLoop(alWrap((n - 4)), alCons(bytesU32(0), acc))
	} else {
		return xaZeroBytesLoop(alWrap((n - 1)), alCons(bytesByte(0), acc))
	}
}

// Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks.
func xaPkBytesLoop(val any, cnt any, acc any) any {
	if (cnt <= 0) {
		return acc
	} else if (cnt >= 4) {
		return xaPkBytesLoop(alShr(val, 32), alWrap((cnt - 4)), alCons(bytesU32((val & 4294967295)), acc))
	} else {
		return xaPkBytesLoop(alShr(val, 8), alWrap((cnt - 1)), alCons(bytesByte((val & 255)), acc))
	}
}

// Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order.
// local
func xaPvecChunkBytesLoop(pvec any, plen any, rvec any, rlen any, pi any, ri any, acc any) any {
	if (pi >= plen) {
		return acc
	} else {
		hasRel := ((ri < rlen) && (pi == alVecRef(rvec, ri)))
		v := func() any { if alTruthy(hasRel) { return alVecRef(rvec, alWrap((ri + 1))) }; return alVecRef(pvec, pi) }()
		nri := func() any { if alTruthy(hasRel) { return alWrap((ri + 2)) }; return ri }()
		acc1 := func() any { if (v < 0) { return xaZeroBytesLoop((0 - v), acc) }; return xaPkBytesLoop(v, alShr(v, 56), acc) }()
		return xaPvecChunkBytesLoop(pvec, plen, rvec, rlen, alWrap((pi + 1)), nri, acc1)
	}
}

// Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string.
func xaChunksToBytesLoop(xs any, acc any) any {
	if (xs == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		ch := alHead(xs)
		if stringp(ch) {
			return xaChunksToBytesLoop(alTail(xs), alCons(ch, acc))
		} else if vecp(ch) {
			pvec := alAt(ch, 0)
			rvec := alAt(ch, 1)
			return xaChunksToBytesLoop(
				alTail(xs),
				xaPvecChunkBytesLoop(pvec, alLen(pvec), rvec, alLen(rvec), 0, 0, acc),
			)
		} else if (ch < 0) {
			return xaChunksToBytesLoop(alTail(xs), xaZeroBytesLoop((0 - ch), acc))
		} else {
			cnt := alShr(ch, 56)
			if (cnt == 4) {
				return xaChunksToBytesLoop(alTail(xs), alCons(bytesU32((ch & 4294967295)), acc))
			} else {
				return xaChunksToBytesLoop(alTail(xs), xaPkBytesLoop(ch, cnt, acc))
			}
		}
	}
}

// Entry point materializing an assembler chunk list into a contiguous raw binary string.
func xaChunksToBytes(xs any) any {
	return xaChunksToBytesLoop(xs, nil)
}

// Lexicographically compare two strings byte-by-byte up to `lim`.
func xaXao6StrCmpLoop(a any, b any, i any, lim any) any {
	if (i >= lim) {
		return 0
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca == cb) {
			return xaXao6StrCmpLoop(a, b, alWrap((i + 1)), lim)
		} else if (ca < cb) {
			return -1
		} else {
			return 1
		}
	}
}

// Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting.
func xaXao6StrLt(a any, b any) any {
	la := alLen(a)
	lb := alLen(b)
	lim := func() any { if (la < lb) { return la }; return lb }()
	c := xaXao6StrCmpLoop(a, b, 0, lim)
	if (c == 0) {
		return (la < lb)
	} else {
		return (c < 0)
	}
}

// Merge two sorted lists of strings in ascending lexicographical order.
func xaXao6MergeStr(a XaCompStrList, b XaCompStrList, acc XaCompStrList) XaCompStrList {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if alTruthy(xaXao6StrLt(alHead(b), alHead(a))) {
		return xaXao6MergeStr(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaXao6MergeStr(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Perform one bottom-up natural merge-sort pass over sorted string runs.
func xaXao6MergeStrPass(runs []XaCompStrList, acc []XaCompStrList) []XaCompStrList {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaXao6MergeStrPass(
			alTail(alTail(runs)),
			alCons(xaXao6MergeStr(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Partition a string list into ascending runs for bottom-up natural merge sort.
func xaXao6RunsStr(xs XaCompStrList, curRev XaCompStrList, runs []XaCompStrList) []XaCompStrList {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else {
		x := alHead(xs)
		if ((curRev == nil) || (!(alTruthy(xaXao6StrLt(x, alHead(curRev)))))) {
			return xaXao6RunsStr(alTail(xs), alCons(x, curRev), runs)
		} else {
			return xaXao6RunsStr(alTail(xs), []any{x}, alCons(reverse(curRev), runs))
		}
	}
}

// Repeatedly merge string runs until a single sorted list remains.
func xaXao6MsortStrRuns(runs []XaCompStrList) XaCompStrList {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaXao6MsortStrRuns(xaXao6MergeStrPass(runs, nil))
	}
}

// Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps.
func xaXao6SortStrList(xs XaCompStrList) XaCompStrList {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaXao6MsortStrRuns(xaXao6RunsStr(xs, nil, nil))
	}
}

// Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`.
func xaXao6MergeFx[V any](a XaCompFxAlist[V], b XaCompFxAlist[V], acc XaCompFxAlist[V]) XaCompFxAlist[V] {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(b)) < alHead(alHead(a))) {
		return xaXao6MergeFx(a, alTail(b), alCons(alHead(b), acc))
	} else {
		return xaXao6MergeFx(alTail(a), b, alCons(alHead(a), acc))
	}
}

// Perform one pairwise merge pass over sorted fixnum-keyed runs.
func xaXao6MergeFxPass[V any](runs []XaCompFxAlist[V], acc []XaCompFxAlist[V]) []any {
	result := func() []any {
		if (runs == nil) {
			return reverse(acc)
		} else if (alTail(runs) == nil) {
			return reverse(alCons(alHead(runs), acc))
		} else {
			return xaXao6MergeFxPass(
				alTail(alTail(runs)),
				alCons(xaXao6MergeFx(alHead(runs), alHead(alTail(runs)), nil), acc),
			)
		}
	}()
	alAssert(alTruthy(xaCompFxAlist(v)), "ensures")
	return result
}

// Split a fixnum-keyed pair list into ascending runs for natural merge sort.
func xaXao6RunsFx[V any](xs XaCompFxAlist[V], curRev XaCompFxAlist[V], runs []XaCompFxAlist[V]) []any {
	result := func() []any {
		if (xs == nil) {
			return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
		} else {
			x := alHead(xs)
			if ((curRev == nil) || (alHead(x) >= alHead(alHead(curRev)))) {
				return xaXao6RunsFx(alTail(xs), alCons(x, curRev), runs)
			} else {
				return xaXao6RunsFx(alTail(xs), []any{x}, alCons(reverse(curRev), runs))
			}
		}
	}()
	alAssert(alTruthy(xaCompFxAlist(v)), "ensures")
	return result
}

// Iteratively merge fixnum-keyed runs until one sorted list remains.
func xaXao6MsortFxRuns[V any](runs []XaCompFxAlist[V]) XaCompFxAlist[V] {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaXao6MsortFxRuns(xaXao6MergeFxPass(runs, nil))
	}
}

// Sort relocation pairs ascending by byte offset via natural merge sort.
func xaXao6SortByCarFx[V any](xs XaCompFxAlist[V]) XaCompFxAlist[V] {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return xs
	} else {
		return xaXao6MsortFxRuns(xaXao6RunsFx(xs, nil, nil))
	}
}

// Detect whether a `.text` symbol table defines `_start` (identifying the runtime object).
func xaXao6HasStartDef(defs any) any {
	if (defs == nil) {
		return nil
	} else if alEqual(alHead(alHead(defs)), "_start") {
		return true
	} else {
		return xaXao6HasStartDef(alTail(defs))
	}
}

// Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`.
func xaXao6ObjHasLocalPfx(objId any) any {
	n := alLen(objId)
	return ((n >= 3) &&
		(!(alEqual(objId, "_runtime"))) &&
		(alAt(objId, 0) == 111) &&
		(alAt(objId, alWrap((n - 1))) == 95))
}

// Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label).
func xaXao6IsPrivateSym(sym any, objId any, hasPfx any, isText any) any {
	return alOr(
		alAnd(hasPfx, func() any { return stringEqAt(sym, 0, objId) }),
		func() any {
			return alAnd(isText, func() any { return stringEqAt(sym, 0, "xbody:") })
		},
	)
}

// Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`.
func xaXao6SplitDefsLoop(defs any, objId any, hasPfx any, sec any, secLen any, locMap any, gacc any) any {
	if (defs == nil) {
		return alCons(func() any { if (gacc == nil) { return "" }; return bytesConcat(reverse(gacc)) }(), locMap)
	} else {
		d := alHead(defs)
		sym := alHead(d)
		off := alTail(d)
		if ((off < 0) ||
			(off > secLen) ||
			(off >= 536870912) ||
			(((sec == 1) || (sec == 2)) && (secLen == 0))) {
			panic(alCat("Object ", alCat(objId, alCat(": def ", alCat(sym, alCat(" offset ", alCat(alStr(off), " out of range")))))))
		} else if alTruthy(xaXao6IsPrivateSym(sym, objId, hasPfx, (sec == 0))) {
			code := (2147483648 | (alWrap(alShl(sec, 29)) | off))
			return xaXao6SplitDefsLoop(alTail(defs), objId, hasPfx, sec, secLen, alPut(locMap, sym, code), gacc)
		} else {
			return xaXao6SplitDefsLoop(
				alTail(defs),
				objId,
				hasPfx,
				sec,
				secLen,
				locMap,
				alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(off), gacc))),
			)
		}
	}
}

// Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs.
func xaXao6SplitCdataDefsLoop(defs any, objId any, hasPfx any, clen any, locMap any, xcloMap any, gacc any, xacc any) any {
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
			panic(alCat("Object ", alCat(objId, alCat(": CDATA_DEF ", alCat(sym, alCat(" offset ", alCat(alStr(off), " out of range")))))))
		} else if alTruthy(xaXao6IsPrivateSym(sym, objId, hasPfx, nil)) {
			code := (2147483648 | (1610612736 | off))
			return xaXao6SplitCdataDefsLoop(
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
			return xaXao6SplitCdataDefsLoop(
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
			return xaXao6SplitCdataDefsLoop(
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

// Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3).
func xaXao6A64RelKind(tag any) any {
	if alEqual(tag, "TEXT_REL_A64_CALL26") {
		return 0
	} else if alEqual(tag, "TEXT_REL_A64_JUMP26") {
		return 1
	} else if alEqual(tag, "TEXT_REL_A64_ADR21") {
		return 2
	} else if alEqual(tag, "TEXT_REL_A64_ABS64") {
		return 3
	} else {
		panic(alCat("Unknown AArch64 reloc tag: ", tag))
	}
}

// Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`.
func xaXao6PackA64Trels(rels any, acc any) any {
	if (rels == nil) {
		return reverse(acc)
	} else {
		r := alHead(rels)
		kind := xaXao6A64RelKind(nth(0, r))
		off := nth(1, r)
		sym := nth(2, r)
		if ((off >= 0) && (off < 536870912) && ((kind == 3) || ((off & 3) == 0))) {
			return xaXao6PackA64Trels(alTail(rels), alCons(alCons((alWrap(alShl(kind, 29)) | off), sym), acc))
		} else {
			panic(alCat("Malformed AArch64 XAO7 text reloc offset: ", alStr(off)))
		}
	}
}

// Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`.
func xaXao6InternRelsLoop(rels any, locMap any, smap any, srev any, cnt any, out any) any {
	if (rels == nil) {
		return []any{reverse(out), smap, srev, cnt}
	} else {
		r := alHead(rels)
		off := alHead(r)
		sym := alTail(r)
		lv := alGet(locMap, sym)
		if alTruthy(lv) {
			return xaXao6InternRelsLoop(alTail(rels), locMap, smap, srev, cnt, alCons(alCons(off, lv), out))
		} else {
			sv := alGet(smap, sym)
			if alTruthy(sv) {
				return xaXao6InternRelsLoop(alTail(rels), locMap, smap, srev, cnt, alCons(alCons(off, sv), out))
			} else {
				return xaXao6InternRelsLoop(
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

// Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records.
func xaXao6PackRelPairsLoop(rps any, acc any) any {
	if (rps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		p := alHead(rps)
		return xaXao6PackRelPairsLoop(
			alTail(rps),
			alCons(bytesU32(alTail(p)), alCons(bytesU32(alHead(p)), acc)),
		)
	}
}

// Sort x86-64 relocations by offset and serialize them into `XAO7` binary format.
func xaXao6PackRelPairs(rps any) any {
	if (rps == nil) {
		return ""
	} else {
		return xaXao6PackRelPairsLoop(xaXao6SortByCarFx(rps), nil)
	}
}

// Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key.
func xaXao6TagOff29(rps any, acc any) any {
	if (rps == nil) {
		return reverse(acc)
	} else {
		p := alHead(rps)
		return xaXao6TagOff29(alTail(rps), alCons(alCons((alHead(p) & 536870911), p), acc))
	}
}

// Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations.
func xaXao6UntagRelPairs(tagged any, acc any) any {
	if (tagged == nil) {
		return reverse(acc)
	} else {
		return xaXao6UntagRelPairs(alTail(tagged), alCons(alTail(alHead(tagged)), acc))
	}
}

// Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format.
func xaXao6PackRelPairsA64(rps any) any {
	if (rps == nil) {
		return ""
	} else {
		return xaXao6PackRelPairsLoop(
			xaXao6UntagRelPairs(xaXao6SortByCarFx(xaXao6TagOff29(rps, nil)), nil),
			nil,
		)
	}
}

// Serialize the deduplicated external relocation symbol table as length-prefixed binary strings.
func xaXao6PackSymsLoop(syms any, acc any) any {
	if (syms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := alHead(syms)
		return xaXao6PackSymsLoop(alTail(syms), alCons(s, alCons(bytesU32(alLen(s)), acc)))
	}
}

// Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible.
func xaXao6PackExportsLoop(names any, mod any, locMap any, xcloMap any, acc any) any {
	if (names == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		fn := alHead(names)
		frec := alTail(xaSbGet(fn, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		ar := nth(1, frec)
		clo := xaCloLblOf(fid, fn, mod)
		cstr := xaObjSym("xen_", fid, mod)
		a0 := alCons(fn, alCons(bytesU32(alLen(fn)), acc))
		xoff := alGet(xcloMap, clo)
		a1 := func() any { if alTruthy(xoff) { return alCons(bytesU32(xoff), a0) }; return alCons(clo, alCons(bytesU32(alLen(clo)), alCons(bytesU32(4294967295), a0))) }()
		lv := alGet(locMap, cstr)
		if (alTruthy(lv) && ((alShr(lv, 29) & 3) == 3)) {
			coff := (lv & 536870911)
			return xaXao6PackExportsLoop(
				alTail(names),
				mod,
				locMap,
				xcloMap,
				alCons(bytesU32(ar), alCons(bytesU32(coff), a1)),
			)
		} else {
			return xaXao6PackExportsLoop(
				alTail(names),
				mod,
				locMap,
				xcloMap,
				alCons(bytesU32(ar), alCons(cstr, alCons(bytesU32(alLen(cstr)), alCons(bytesU32(4294967295), a1)))),
			)
		}
	}
}

// Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records.
func xaXao6PackU64MapLoop(keys XaCompStrList, mp XaCompU64Map, acc XaCompStrList) string {
	if (keys == nil) {
		if (acc == nil) {
			return ""
		} else {
			return bytesConcat(reverse(acc))
		}
	} else {
		k := alHead(keys)
		return xaXao6PackU64MapLoop(
			alTail(keys),
			mp,
			alCons(bytesU64(alGet(mp, k)), alCons(k, alCons(bytesU32(alLen(k)), acc))),
		)
	}
}

// Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections.
func xaXao6PackU64Map(mp XaCompU64Map) string {
	keys := mapKeys(mp)
	if (keys == nil) {
		return ""
	} else {
		return xaXao6PackU64MapLoop(xaXao6SortStrList(keys), mp, nil)
	}
}

// Collect exported functions' unique-parameter bitmasks into a map for `XAO7`.
func xaXao6CollectUexp(names any, utbl any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		uhit := func() any {
			if (utbl == nil) {
				return nil
			} else {
				h1 := xaSbGet(fname, utbl)
				if (h1 == nil) {
					return xaSbGet(stringDowncase(fname), utbl)
				} else {
					return h1
				}
			}
		}()
		if ((uhit == nil) || (alTail(uhit) == nil)) {
			return xaXao6CollectUexp(alTail(names), utbl, acc)
		} else {
			umask := xaXaoPuMask(alHead(alTail(uhit)), 0, 0)
			return xaXao6CollectUexp(
				alTail(names),
				utbl,
				func() any { if (umask > 0) { return alPut(acc, stringDowncase(fname), umask) }; return acc }(),
			)
		}
	}
}

// Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization.
func xaXao6PairsToMap[V any](pairs XaCompStrAlist[V], mp map[string]V) map[string]V {
	if (pairs == nil) {
		return mp
	} else {
		p := alHead(pairs)
		return xaXao6PairsToMap(alTail(pairs), alPut(mp, stringDowncase(alHead(p)), alTail(p)))
	}
}

// Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`.
func xaXao6CollectUchk(mod any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return map[any]any{}
	} else {
		return xaXao6PairsToMap(xaXaoCollectCheckedUniq(mapKeys(globs), globs, nil), map[any]any{})
	}
}

// Collect exported functions' required capability bitmasks into a map for `XAO7`.
func xaXao6CollectCexp(names any, mod any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		low := stringDowncase(fname)
		globs := xaCmodXcmglobs(mod)
		xhit := func() any { if (globs == nil) { return nil }; return xaSbGet(alCat(" ?xf ", low), globs) }()
		xmask := func() any { if (xhit == nil) { return 0 }; return alTail(xhit) }()
		fchit := xaSbGet(fname, xaCmodFncaps(mod))
		dcaps := func() any { if ((fchit == nil) || (alTail(fchit) == nil)) { return nil }; return alHead(alTail(fchit)) }()
		cmask := (xmask | xaCapsToMask(dcaps))
		return xaXao6CollectCexp(
			alTail(names),
			mod,
			func() any { if (cmask > 0) { return alPut(acc, low, cmask) }; return acc }(),
		)
	}
}

// Collect caller-checked extern capability bitmasks into a map for `XAO7`.
func xaXao6CollectCchk(mod any) any {
	globs := xaCmodXcmglobs(mod)
	if (globs == nil) {
		return map[any]any{}
	} else {
		return xaXao6PairsToMap(xaXaoCollectCheckedCaps(mapKeys(globs), globs, nil), map[any]any{})
	}
}

// Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map.
func xaXao6GlobFlagP(mod any, key any) any {
	globs := xaCmodXcmglobs(mod)
	hit := func() any { if (globs == nil) { return nil }; return xaSbGet(key, globs) }()
	return ((!(hit == nil)) && alEqual(alTail(hit), 1))
}

// Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing.
func xaXao7BuildCdataMap(defs any, mp any) any {
	if (defs == nil) {
		return mp
	} else {
		d := alHead(defs)
		return xaXao7BuildCdataMap(alTail(defs), alPut(mp, alHead(d), alTail(d)))
	}
}

// Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name.
func xaXao7PackBtblField(sym any, cmap any, clen any, need any, acc any) any {
	off := alGet(cmap, sym)
	if (!(off == nil)) {
		if ((off >= 0) && (alWrap((off + need)) <= clen)) {
			return alCons(bytesU32(off), acc)
		} else {
			panic(alCat("Malformed XAO7 BTBL local .cdata offset: ", sym))
		}
	} else {
		return alCons(sym, alCons(bytesU32(alLen(sym)), alCons(bytesU32(4294967295), acc)))
	}
}

// Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks.
func xaXao7PackBtblFuns(names any, mod any, cmap any, clen any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		fid := alHead(frec)
		clbl := xaCloLblOf(fid, fname, mod)
		elbl := xaObjSym("xen_", fid, mod)
		__th_1 := acc
		__th_2 := xaXao7PackBtblField(clbl, cmap, clen, 16, __th_1)
		__th_3 := xaXao7PackBtblField(elbl, cmap, clen, 1, __th_2)
		return xaXao7PackBtblFuns(alTail(names), mod, cmap, clen, __th_3)
	}
}

// Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks.
func xaXao7PackBtblLams(items any, mod any, cmap any, clen any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(alHead(it), 0) && pairp(alTail(it)) && stringp(nth(1, it))) {
			clbl := nth(1, it)
			fid := xaParseLamBtblFid(clbl, xaCmodXcmobjpfx(mod))
			if (fid == nil) {
				return xaXao7PackBtblLams(alTail(items), mod, cmap, clen, acc)
			} else {
				elbl := xaObjSym("xen_", fid, mod)
				__th_1 := acc
				__th_2 := xaXao7PackBtblField(clbl, cmap, clen, 16, __th_1)
				__th_3 := xaXao7PackBtblField(elbl, cmap, clen, 1, __th_2)
				return xaXao7PackBtblLams(alTail(items), mod, cmap, clen, __th_3)
			}
		} else {
			return xaXao7PackBtblLams(alTail(items), mod, cmap, clen, acc)
		}
	}
}

// Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps).
func xaXao7Format(objid any, initsym any, isRt any, tres any, gres any, mres any, cres any, expnames any, mod any, isA64 any, userTextEnd any) any {
	tb := nth(1, tres)
	tdefs := nth(2, tres)
	trels0 := nth(3, tres)
	gb := nth(1, gres)
	gdefs := nth(2, gres)
	mb := nth(1, mres)
	mdefs := nth(2, mres)
	cb := nth(1, cres)
	cdefs := nth(2, cres)
	crels := nth(3, cres)
	rt := alOr(
		isRt,
		func() any {
			return alOr(
				alEqual(objid, "_runtime"),
				func() any {
					return alOr(
						alEqual(objid, "rt"),
						func() any {
							return alOr(alEqual(objid, "runtime"), func() any { return xaXao6HasStartDef(tdefs) })
						},
					)
				},
			)
		},
	)
	hasPfx := alAnd((!alTruthy(rt)), func() any { return xaXao6ObjHasLocalPfx(objid) })
	tdPr := xaXao6SplitDefsLoop(tdefs, objid, hasPfx, 0, alLen(tb), map[any]any{}, nil)
	gdPr := xaXao6SplitDefsLoop(gdefs, objid, hasPfx, 1, alLen(gb), alTail(tdPr), nil)
	mdPr := xaXao6SplitDefsLoop(mdefs, objid, hasPfx, 2, alLen(mb), alTail(gdPr), nil)
	cdRes := xaXao6SplitCdataDefsLoop(cdefs, objid, hasPfx, alLen(cb), alTail(mdPr), map[any]any{}, nil, nil)
	lm4 := nth(2, cdRes)
	xcloMap := nth(3, cdRes)
	trels := func() any { if alTruthy(isA64) { return xaXao6PackA64Trels(trels0, nil) }; return trels0 }()
	ir1 := xaXao6InternRelsLoop(trels, lm4, map[any]any{}, nil, 0, nil)
	ir2 := xaXao6InternRelsLoop(crels, lm4, nth(1, ir1), nth(2, ir1), nth(3, ir1), nil)
	trBin := func() any { if alTruthy(isA64) { return xaXao6PackRelPairsA64(nth(0, ir1)) }; return xaXao6PackRelPairs(nth(0, ir1)) }()
	crBin := xaXao6PackRelPairs(nth(0, ir2))
	srev2 := nth(2, ir2)
	rsBin := func() any { if (srev2 == nil) { return "" }; return xaXao6PackSymsLoop(reverse(srev2), nil) }()
	exBin := func() any { if (expnames == nil) { return "" }; return xaXao6PackExportsLoop(expnames, mod, lm4, xcloMap, nil) }()
	cmap := xaXao7BuildCdataMap(cdefs, map[any]any{})
	btAcc0 := xaXao7PackBtblFuns(xaCmodXcmfunord(mod), mod, cmap, alLen(cb), nil)
	btAcc1 := xaXao7PackBtblLams(xaCmodXcmdata(mod), mod, cmap, alLen(cb), btAcc0)
	btBin := func() any { if (btAcc1 == nil) { return "" }; return bytesConcat(reverse(btAcc1)) }()
	uteU32 := func() any { if (userTextEnd == nil) { return 4294967295 }; return userTextEnd }()
	tdBin := alHead(tdPr)
	gdBin := alHead(gdPr)
	mdBin := alHead(mdPr)
	cdBin := nth(0, cdRes)
	xcBin := nth(1, cdRes)
	pubs := xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil)
	ueBin := xaXao6PackU64Map(xaXao6CollectUexp(pubs, xaCmodUtbl(mod), map[any]any{}))
	ucBin := xaXao6PackU64Map(xaXao6CollectUchk(mod))
	ceBin := xaXao6PackU64Map(xaTrmpCexpGid(pubs, mod, objid))
	ccBin := xaXao6PackU64Map(xaXao6CollectCchk(mod))
	beBin := xaXao6PackU64Map(xaXao6PairsToMap(xaBorCollectBexp(pubs, xaCmodUtbl(mod), nil), map[any]any{}))
	bcBin := xaXao6PackU64Map(xaXao6PairsToMap(xaBorModBchk(mod), map[any]any{}))
	is8 := ((alLen(beBin) > 0) || (alLen(bcBin) > 0))
	effEsc := xaXao6GlobFlagP(mod, " ?xe ")
	pureInd := xaXao6GlobFlagP(mod, " ?xi ")
	initS := func() any { if alTruthy(initsym) { return initsym }; return "" }()
	flags := (func() any { if alTruthy(rt) { return 1 }; return 0 }() | (func() any { if alTruthy(initsym) { return 2 }; return 0 }() | (func() any { if alTruthy(effEsc) { return 4 }; return 0 }() | (func() any { if alTruthy(pureInd) { return 8 }; return 0 }() | func() any { if alTruthy(isA64) { return 16 }; return 0 }()))))
	return bytesConcat(
		[]any{
			func() any { if alTruthy(is8) { return "XAO8" }; return "XAO7" }(),
			bytesU32(flags),
			bytesU32(alLen(objid)),
			bytesU32(alLen(initS)),
			bytesU32(alLen(tb)),
			bytesU32(alLen(gb)),
			bytesU32(alLen(mb)),
			bytesU32(alLen(cb)),
			bytesU32(alLen(tdBin)),
			bytesU32(alLen(gdBin)),
			bytesU32(alLen(mdBin)),
			bytesU32(alLen(cdBin)),
			bytesU32(alLen(trBin)),
			bytesU32(alLen(crBin)),
			bytesU32(alLen(rsBin)),
			bytesU32(alLen(exBin)),
			bytesU32(alLen(xcBin)),
			bytesU32(alLen(ueBin)),
			bytesU32(alLen(ucBin)),
			bytesU32(alLen(ceBin)),
			bytesU32(alLen(ccBin)),
			bytesU32(alLen(btBin)),
			func() any { if alTruthy(is8) { return bytesConcat([]any{bytesU32(alLen(beBin)), bytesU32(alLen(bcBin))}) }; return "" }(),
			bytesU32(uteU32),
			objid,
			initS,
			tb,
			gb,
			mb,
			cb,
			tdBin,
			gdBin,
			mdBin,
			cdBin,
			trBin,
			crBin,
			rsBin,
			exBin,
			xcBin,
			ueBin,
			ucBin,
			ceBin,
			ccBin,
			btBin,
			beBin,
			bcBin,
		},
	)
}

// Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders).
func xaXaoMvBndNames(bnds any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		b := alHead(bnds)
		if (symbolp(b) && (!(b == nil))) {
			return xaXaoMvBndNames(alTail(bnds), alCons(b, acc))
		} else if (pairp(b) && symbolp(alHead(b)) && (!(alHead(b) == nil))) {
			return xaXaoMvBndNames(alTail(bnds), alCons(alHead(b), acc))
		} else {
			return xaXaoMvBndNames(alTail(bnds), acc)
		}
	}
}

// Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping.
func xaXaoMkEtaParams(idx any, n any, acc any) any {
	if (idx >= n) {
		return reverse(acc)
	} else {
		return xaXaoMkEtaParams((idx + 1), n, alCons(alSym(alCat("__xa_ep", alStr(idx))), acc))
	}
}

// Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none.
func xaXaoEffpolyParamMask(rawps any, anyp any, acc any) any {
	if (rawps == nil) {
		if alTruthy(anyp) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		ef := xaFncapRawtFnEff(alHead(rawps))
		isep := ((!(ef == nil)) && ((nth(1, ef) > 0) || (!(nth(2, ef) == nil))))
		return xaXaoEffpolyParamMask(alTail(rawps), alOr(anyp, func() any { return isep }), alCons(isep, acc))
	}
}

// Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern).
func xaXaoFnCapMask(nm any, globs any) any {
	low := stringDowncase(nm)
	lh := xaSbGet(alCat(" ?xf ", low), globs)
	if (!(lh == nil)) {
		return alTail(lh)
	} else {
		xh := xaFncapExtLookup(nm, globs)
		if (xh == nil) {
			return 0
		} else {
			return alTail(xh)
		}
	}
}

// Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible.
func xaXaoEffFnArity(arg any, shad any, funs any, globs any) any {
	if ((symbolp(arg) == nil) || (arg == nil) || alEq(arg, true)) {
		return -1
	} else {
		nm := alStr(arg)
		low := stringDowncase(nm)
		if (alTruthy(xaSbHasP(nm, shad)) || alTruthy(xaSbHasP(low, shad))) {
			return -1
		} else {
			frec := func() any {
				h := xaSbGetVal(nm, funs)
				if (h == nil) {
					return xaSbGetVal(low, funs)
				} else {
					return h
				}
			}()
			if ((frec == nil) || (numberp(nth(1, frec)) == nil) || (nth(1, frec) < 0)) {
				return -1
			} else if (xaXaoFnCapMask(nm, globs) > 0) {
				return nth(1, frec)
			} else {
				return -1
			}
		}
	}
}

// Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`.
func xaXaoEtaWrapFn(arg any, shad any, funs any, globs any) any {
	ar := xaXaoEffFnArity(arg, shad, funs, globs)
	if (ar >= 0) {
		ps := xaXaoMkEtaParams(0, ar, nil)
		return []any{alSym("lambda"), ps, alCons(arg, ps)}
	} else {
		return arg
	}
}

// Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`.
func xaXaoEtaWrapCallArgs(args any, epmask any, shad any, funs any, globs any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		isep := alAnd(pairp(epmask), func() any { return alHead(epmask) })
		na := func() any { if alTruthy(isep) { return xaXaoEtaWrapFn(a, shad, funs, globs) }; return a }()
		return xaXaoEtaWrapCallArgs(
			alTail(args),
			func() any { if pairp(epmask) { return alTail(epmask) }; return nil }(),
			shad,
			funs,
			globs,
			alCons(na, acc),
		)
	}
}

// Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched).
func xaXaoEtaWrapApplyArgs(args any, npos any, epmask any, shad any, funs any, globs any, acc any) any {
	if ((args == nil) || (npos <= 0)) {
		return xaRevPrepend(acc, args)
	} else {
		a := alHead(args)
		isep := alAnd(pairp(epmask), func() any { return alHead(epmask) })
		na := func() any { if alTruthy(isep) { return xaXaoEtaWrapFn(a, shad, funs, globs) }; return a }()
		return xaXaoEtaWrapApplyArgs(
			alTail(args),
			(npos - 1),
			func() any { if pairp(epmask) { return alTail(epmask) }; return nil }(),
			shad,
			funs,
			globs,
			alCons(na, acc),
		)
	}
}

// Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`).
func xaXaoCalleeEffMask(cname any, nargs any, isApply any, shad any, stypes any) any {
	low := stringDowncase(cname)
	if (alTruthy(xaSbHasP(cname, shad)) || alTruthy(xaSbHasP(low, shad)) || (stypes == nil)) {
		return nil
	} else {
		gh := xaSbGetVal(alCat(" ?gfn:", low), stypes)
		if ((!(gh == nil)) &&
			alTruthy(func() any { if alTruthy(isApply) { return (nargs <= xaListLen(alHead(gh))) }; return alEqual(nargs, xaListLen(alHead(gh))) }())) {
			return xaXaoEffpolyParamMask(alHead(gh), nil, nil)
		} else {
			return nil
		}
	}
}

// Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units.
func xaXaoEtaEval(expr any, shad any, funs any, globs any, stypes any, kstk any) any {
	if (pairp(expr) == nil) {
		return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaXaoEtaEval(hd, shad, funs, globs, stypes, alCons([]any{0, shad, nil, args, nil}, kstk))
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
			} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (xaProperListP(alHead(args)) == nil)) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					bnds := alHead(args)
					bnames := xaO2LetBndNames(bnds, nil)
					nshad := xaSymSetAddList(bnames, shad)
					if (bnds == nil) {
						return xaXaoEtaEval(
							alHead(alTail(args)),
							nshad,
							funs,
							globs,
							stypes,
							alCons([]any{2, hd, nil, nshad, nil, alTail(alTail(args))}, kstk),
						)
					} else {
						b0 := alHead(bnds)
						if (pairp(b0) && pairp(alTail(b0))) {
							return xaXaoEtaEval(
								nth(1, b0),
								shad,
								funs,
								globs,
								stypes,
								alCons([]any{1, hd, nil, alHead(b0), alTail(bnds), shad, nshad, alTail(args), nil}, kstk),
							)
						} else {
							return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
						}
					}
				}
			} else if alEqual(hn, "let*") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (xaProperListP(alHead(args)) == nil)) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					bnds := alHead(args)
					if (bnds == nil) {
						return xaXaoEtaEval(
							alHead(alTail(args)),
							shad,
							funs,
							globs,
							stypes,
							alCons([]any{2, hd, nil, shad, nil, alTail(alTail(args))}, kstk),
						)
					} else {
						b0 := alHead(bnds)
						if (pairp(b0) && pairp(alTail(b0))) {
							return xaXaoEtaEval(
								nth(1, b0),
								shad,
								funs,
								globs,
								stypes,
								alCons([]any{1, hd, nil, alHead(b0), alTail(bnds), shad, shad, alTail(args), true}, kstk),
							)
						} else {
							return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
						}
					}
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					bvars := alHead(args)
					bnames := func() any { if alTruthy(xaProperListP(bvars)) { return xaXaoMvBndNames(bvars, nil) }; return nil }()
					nshad := xaSymSetAddList(bnames, shad)
					return xaXaoEtaEval(
						nth(1, args),
						shad,
						funs,
						globs,
						stypes,
						alCons([]any{3, hd, bvars, nshad, alTail(alTail(args))}, kstk),
					)
				}
			} else if alEqual(hn, "lambda") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					lh := xaParseLambdaHdr(args)
					nshad := xaSymSetAddList(nth(1, lh), shad)
					body := nth(4, lh)
					pfx := func() any { if alTruthy(nth(2, lh)) { return []any{hd, alHead(args), alSym("->"), nth(3, lh)} }; return []any{hd, alHead(args)} }()
					if (body == nil) {
						return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
					} else {
						return xaXaoEtaEval(
							alHead(body),
							nshad,
							funs,
							globs,
							stypes,
							alCons([]any{4, pfx, nshad, nil, alTail(body)}, kstk),
						)
					}
				}
			} else if alEqual(hn, "cond") {
				if (args == nil) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					return xaXaoEtaCondStart(args, shad, nil, funs, globs, stypes, kstk)
				}
			} else if alEqual(hn, "case") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					return xaXaoEtaEval(
						alHead(args),
						shad,
						funs,
						globs,
						stypes,
						alCons([]any{6, hd, shad, alTail(args)}, kstk),
					)
				}
			} else {
				lowhn := stringDowncase(hn)
				args1 := func() any {
					if ((alEqual(lowhn, "funcall") || alEqual(lowhn, "__xa_b_funcall")) &&
						(xaSbHasP(hn, shad) == nil) &&
						(xaSbHasP(lowhn, shad) == nil) &&
						pairp(args) &&
						symbolp(alHead(args)) &&
						(!(alHead(args) == nil))) {
						callee := alHead(args)
						cargs := alTail(args)
						epmask := xaXaoCalleeEffMask(alStr(callee), xaListLen(cargs), nil, shad, stypes)
						wcallee := xaXaoEtaWrapFn(callee, shad, funs, globs)
						wcargs := func() any { if (epmask == nil) { return cargs }; return xaXaoEtaWrapCallArgs(cargs, epmask, shad, funs, globs, nil) }()
						return alCons(wcallee, wcargs)
					} else if ((alEqual(lowhn, "apply") || alEqual(lowhn, "__xa_b_apply")) &&
						(xaSbHasP(hn, shad) == nil) &&
						(xaSbHasP(lowhn, shad) == nil) &&
						pairp(args) &&
						pairp(alTail(args)) &&
						symbolp(alHead(args)) &&
						(!(alHead(args) == nil))) {
						callee := alHead(args)
						cargs := alTail(args)
						npos := (xaListLen(cargs) - 1)
						epmask := func() any { if (npos > 0) { return xaXaoCalleeEffMask(alStr(callee), npos, true, shad, stypes) }; return nil }()
						wcallee := xaXaoEtaWrapFn(callee, shad, funs, globs)
						wcargs := func() any { if (epmask == nil) { return cargs }; return xaXaoEtaWrapApplyArgs(cargs, npos, epmask, shad, funs, globs, nil) }()
						return alCons(wcallee, wcargs)
					} else {
						epmask := xaXaoCalleeEffMask(hn, xaListLen(args), nil, shad, stypes)
						if (epmask == nil) {
							return args
						} else {
							return xaXaoEtaWrapCallArgs(args, epmask, shad, funs, globs, nil)
						}
					}
				}()
				if (args1 == nil) {
					return xaXaoEtaCont(expr, funs, globs, stypes, kstk)
				} else {
					return xaXaoEtaEval(
						alHead(args1),
						shad,
						funs,
						globs,
						stypes,
						alCons([]any{0, shad, []any{hd}, alTail(args1), true}, kstk),
					)
				}
			}
		}
	}
}

// Starts rewriting the next `cond` clause in `xa-xao-eta-eval`.
func xaXaoEtaCondStart(cls any, shad any, done any, funs any, globs any, stypes any, kstk any) any {
	if (cls == nil) {
		return xaXaoEtaCont(alCons(alSym("cond"), reverse(done)), funs, globs, stypes, kstk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaProperListP(cl))) {
			return xaXaoEtaEval(
				alHead(cl),
				shad,
				funs,
				globs,
				stypes,
				alCons([]any{5, shad, done, alTail(cls), nil, alTail(cl)}, kstk),
			)
		} else {
			return xaXaoEtaCondStart(alTail(cls), shad, alCons(cl, done), funs, globs, stypes, kstk)
		}
	}
}

// Starts rewriting the next `case` clause body while leaving its datum keys untouched.
func xaXaoEtaCaseStart(hd any, scrut any, cls any, shad any, done any, funs any, globs any, stypes any, kstk any) any {
	if (cls == nil) {
		return xaXaoEtaCont(alCons(hd, alCons(scrut, reverse(done))), funs, globs, stypes, kstk)
	} else {
		cl := alHead(cls)
		if (pairp(cl) && pairp(alTail(cl))) {
			return xaXaoEtaEval(
				nth(1, cl),
				shad,
				funs,
				globs,
				stypes,
				alCons([]any{7, hd, scrut, shad, done, alTail(cls), alHead(cl), nil, alTail(alTail(cl))}, kstk),
			)
		} else {
			return xaXaoEtaCaseStart(hd, scrut, alTail(cls), shad, alCons(cl, done), funs, globs, stypes, kstk)
		}
	}
}

// Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up.
func xaXaoEtaCont(val any, funs any, globs any, stypes any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		k := alHead(fr)
		if alEqual(k, 0) {
			shad := nth(1, fr)
			ndone := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaXaoEtaCont(reverse(ndone), funs, globs, stypes, rem)
			} else {
				return xaXaoEtaEval(
					alHead(todo),
					shad,
					funs,
					globs,
					stypes,
					alCons([]any{0, shad, ndone, alTail(todo), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(k, 1) {
			hd := nth(1, fr)
			bdone := alCons([]any{nth(3, fr), val}, nth(2, fr))
			btodo := nth(4, fr)
			isstar := nth(8, fr)
			evalshad := func() any { if alTruthy(isstar) { return xaSymSetAddList(xaO2LetBndNames([]any{[]any{nth(3, fr), nil}}, nil), nth(5, fr)) }; return nth(5, fr) }()
			nshad := func() any { if alTruthy(isstar) { return evalshad }; return nth(6, fr) }()
			body := nth(7, fr)
			if (btodo == nil) {
				return xaXaoEtaEval(
					alHead(body),
					nshad,
					funs,
					globs,
					stypes,
					alCons([]any{2, hd, reverse(bdone), nshad, nil, alTail(body)}, rem),
				)
			} else {
				b0 := alHead(btodo)
				if (pairp(b0) && pairp(alTail(b0))) {
					return xaXaoEtaEval(
						nth(1, b0),
						evalshad,
						funs,
						globs,
						stypes,
						alCons([]any{1, hd, bdone, alHead(b0), alTail(btodo), evalshad, nshad, body, isstar}, rem),
					)
				} else {
					return xaXaoEtaCont(alCons(hd, alCons(reverse(bdone), body)), funs, globs, stypes, rem)
				}
			}
		} else if alEqual(k, 2) {
			ndone := alCons(val, nth(4, fr))
			todo := nth(5, fr)
			if (todo == nil) {
				return xaXaoEtaCont(alCons(nth(1, fr), alCons(nth(2, fr), reverse(ndone))), funs, globs, stypes, rem)
			} else {
				return xaXaoEtaEval(
					alHead(todo),
					nth(3, fr),
					funs,
					globs,
					stypes,
					alCons([]any{2, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(todo)}, rem),
				)
			}
		} else if alEqual(k, 3) {
			body := nth(4, fr)
			return xaXaoEtaEval(
				alHead(body),
				nth(3, fr),
				funs,
				globs,
				stypes,
				alCons([]any{4, []any{nth(1, fr), nth(2, fr), val}, nth(3, fr), nil, alTail(body)}, rem),
			)
		} else if alEqual(k, 4) {
			ndone := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				return xaXaoEtaCont(xaAppendFast(nth(1, fr), reverse(ndone)), funs, globs, stypes, rem)
			} else {
				return xaXaoEtaEval(
					alHead(todo),
					nth(2, fr),
					funs,
					globs,
					stypes,
					alCons([]any{4, nth(1, fr), nth(2, fr), ndone, alTail(todo)}, rem),
				)
			}
		} else if alEqual(k, 5) {
			ndone := alCons(val, nth(4, fr))
			todo := nth(5, fr)
			if (todo == nil) {
				return xaXaoEtaCondStart(
					nth(3, fr),
					nth(1, fr),
					alCons(reverse(ndone), nth(2, fr)),
					funs,
					globs,
					stypes,
					rem,
				)
			} else {
				return xaXaoEtaEval(
					alHead(todo),
					nth(1, fr),
					funs,
					globs,
					stypes,
					alCons([]any{5, nth(1, fr), nth(2, fr), nth(3, fr), ndone, alTail(todo)}, rem),
				)
			}
		} else if alEqual(k, 6) {
			return xaXaoEtaCaseStart(nth(1, fr), val, nth(3, fr), nth(2, fr), nil, funs, globs, stypes, rem)
		} else {
			ndone := alCons(val, nth(7, fr))
			todo := nth(8, fr)
			if (todo == nil) {
				return xaXaoEtaCaseStart(
					nth(1, fr),
					nth(2, fr),
					nth(5, fr),
					nth(3, fr),
					alCons(alCons(nth(6, fr), reverse(ndone)), nth(4, fr)),
					funs,
					globs,
					stypes,
					rem,
				)
			} else {
				return xaXaoEtaEval(
					alHead(todo),
					nth(3, fr),
					funs,
					globs,
					stypes,
					alCons([]any{
						7,
						nth(1, fr),
						nth(2, fr),
						nth(3, fr),
						nth(4, fr),
						nth(5, fr),
						nth(6, fr),
						ndone,
						alTail(todo),
					}, rem),
				)
			}
		}
	}
}

// Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`.
func xaXaoEtaExprList(exprs any, shad any, funs any, globs any, stypes any, acc any) any {
	if (exprs == nil) {
		return reverse(acc)
	} else {
		return xaXaoEtaExprList(
			alTail(exprs),
			shad,
			funs,
			globs,
			stypes,
			alCons(xaXaoEtaEval(alHead(exprs), shad, funs, globs, stypes, nil), acc),
		)
	}
}

// Applies `xa-xao-eta-expr-list` across every local function body in `names`.
func xaXaoEtaFunsLoop(names any, funs any, globs any, stypes any, nfuns any) any {
	if (names == nil) {
		return nfuns
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if ((frec == nil) || (nth(3, frec) == nil)) {
			return xaXaoEtaFunsLoop(alTail(names), funs, globs, stypes, nfuns)
		} else {
			shad := xaSymSetAddList(nth(2, frec), nil)
			nbody := xaXaoEtaExprList(nth(3, frec), shad, funs, globs, stypes, nil)
			nrec := []any{nth(0, frec), nth(1, frec), nth(2, frec), nbody}
			return xaXaoEtaFunsLoop(alTail(names), funs, globs, stypes, xaSbPut(fn, nrec, nfuns))
		}
	}
}

// Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`.
func xaXaoEtaWrapEffpolyMod(mod any) any {
	tt := xaCmodTyptbl(mod)
	stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if (stypes == nil) {
		return mod
	} else {
		funs := xaCmodXcmfuns(mod)
		globs := xaCmodXcmglobs(mod)
		nfuns := xaXaoEtaFunsLoop(xaCmodXcmfunord(mod), funs, globs, stypes, funs)
		ntops := xaXaoEtaExprList(xaCmodXcmtops(mod), nil, funs, globs, stypes, nil)
		return xaCmodUpd(mod, _funs, nfuns, _tops, ntops)
	}
}

// Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix.
func xaXaoStdConflict(std any, defs any) any {
	if (std == nil) {
		return nil
	} else {
		f := alHead(std)
		if (pairp(f) && pairp(alTail(f)) && symbolp(nth(1, f))) {
			nm := stringDowncase(alStr(nth(1, f)))
			if (alTruthy(xaPrepStdNameP(nm)) && alTruthy(xaSbHasP(nm, defs))) {
				return nm
			} else {
				return xaXaoStdConflict(alTail(std), defs)
			}
		} else {
			return xaXaoStdConflict(alTail(std), defs)
		}
	}
}

// Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
// self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
func xaXaoChkReservedDefs(forms any) any {
	if (xaXaoHasXaDefP(forms) == nil) {
		return true
	} else {
		defs := xaPrepUserStdDefs(forms, nil)
		std := xaStdEmbeddedForms()
		pdef := xaPrepFirstPrivateDef(forms, xaPrepStdPrivateNames(std, nil))
		conflict := func() any { if (defs == nil) { return nil }; return xaXaoStdConflict(std, defs) }()
		if alTruthy(pdef) {
			panic(alCat("Reserved internal name: ", pdef))
		} else if (alTruthy(conflict) && alTruthy(xaPrepStdMissing(std, defs))) {
			panic(alCat("Reserved internal name: ", conflict))
		} else {
			return true
		}
	}
}

// Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`?
func xaXaoHasXaDefP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		nm := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				pairp(alTail(f)) &&
				alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f)))))) {
				return xaDefHdrName(nth(1, f))
			} else {
				return nil
			}
		}()
		ns := func() any { if (nm == nil) { return "" }; return stringDowncase(alStr(nm)) }()
		if ((alLen(ns) >= 3) && alEqual(alSub(ns, 0, 3), "xa-")) {
			return true
		} else {
			return xaXaoHasXaDefP(alTail(forms))
		}
	}
}

// Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair.
func xaXaoChkExtalist(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		panic("Malformed XAO externs list")
	} else {
		e := alHead(xs)
		if (!pairp(e)) {
			panic("Malformed XAO externs entry")
		} else {
			k := alHead(e)
			v := alTail(e)
			kok := ((symbolp(k) && (!(k == nil))) || stringp(k))
			vok := func() any {
				if numberp(v) {
					return true
				} else if (pairp(v) && numberp(alHead(v))) {
					r := alTail(v)
					return (numberp(r) ||
						(pairp(r) && numberp(alHead(r)) && numberp(alTail(r))) ||
						(pairp(r) &&
							numberp(alHead(r)) &&
							pairp(alTail(r)) &&
							numberp(alHead(alTail(r))) &&
							numberp(alTail(alTail(r)))))
				} else {
					return nil
				}
			}()
			if (alTruthy(kok) && alTruthy(vok)) {
				return xaXaoChkExtalist(alTail(xs))
			} else {
				panic("Malformed XAO externs entry")
			}
		}
	}
}

// Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
// (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
func xaXaoDbasePinOkP(m any) any {
	return alAnd(
		pairp(alTail(m)),
		func() any {
			return alAnd(
				pairp(alTail(alTail(m))),
				func() any {
					return alAnd(
						(alTail(alTail(alTail(m))) == nil),
						func() any {
							return alAnd(
								stringp(nth(1, m)),
								func() any {
									return alAnd(
										(alLen(nth(1, m)) > 0),
										func() any {
											return alAnd(
												numberp(nth(2, m)),
												func() any {
													return alAnd(
														xaFixnumFits(nth(2, m)),
														func() any {
															return ((nth(2, m) >= 1000) && (nth(2, m) < 6401000) && alEqual(alMod((nth(2, m) - 1000), 64), 0))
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
}

// Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot.
func xaXaoT21VecHeadP(hs any) any {
	return (alEqual(hs, "vec") || alEqual(hs, "!vec") || alEqual(hs, "&vec"))
}

// Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings.
func xaXaoT21LenvecHeadP(hs any) any {
	return (alEqual(hs, "f64-vec") ||
		alEqual(hs, "i64-vec") ||
		alEqual(hs, "f32-vec") ||
		alEqual(hs, "i32-vec") ||
		alEqual(hs, "u8-vec") ||
		alEqual(hs, "!f64-vec") ||
		alEqual(hs, "!i64-vec") ||
		alEqual(hs, "!f32-vec") ||
		alEqual(hs, "!i32-vec") ||
		alEqual(hs, "!u8-vec") ||
		alEqual(hs, "&f64-vec") ||
		alEqual(hs, "&i64-vec") ||
		alEqual(hs, "&f32-vec") ||
		alEqual(hs, "&i32-vec") ||
		alEqual(hs, "&u8-vec"))
}

// Recognizes structural record type heads (bare, unique `!`, borrowed `&`).
func xaXaoT21RecHeadP(hs any) any {
	return (alEqual(hs, "record") || alEqual(hs, "!record") || alEqual(hs, "&record"))
}

// Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type.
func xaXaoT21DirectVlinLen(ty any) any {
	if (pairp(ty) && alTruthy(xaProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		hs := stringDowncase(alStr(alHead(ty)))
		if (alTruthy(xaXaoT21VecHeadP(hs)) && alEqual(xaListLen(ty), 3) && pairp(nth(2, ty))) {
			return nth(2, ty)
		} else if (alTruthy(xaXaoT21LenvecHeadP(hs)) && alEqual(xaListLen(ty), 2) && pairp(nth(1, ty))) {
			return nth(1, ty)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9.
func xaXaoT21RecFieldsPush(items any, stk any) any {
	if (pairp(items) == nil) {
		return stk
	} else if (symbolp(alHead(items)) &&
		(!(alHead(items) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(items))), "&open")) {
		return stk
	} else {
		it := alHead(items)
		fty := func() any {
			if ((pairp(it) && pairp(alTail(it))) == nil) {
				return nil
			} else if pairp(alTail(alTail(it))) {
				return nth(2, it)
			} else {
				return nth(1, it)
			}
		}()
		bad := xaXaoT21DirectVlinLen(fty)
		if (!(bad == nil)) {
			panic(alCat("Type error: record field length ", alCat(xaStdFormatSexp(bad), " must be a length variable or a literal")))
		} else {
			return xaXaoT21RecFieldsPush(
				alTail(items),
				func() any { if (fty == nil) { return stk }; return alCons(fty, stk) }(),
			)
		}
	}
}

// Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`.
func xaXaoT21DynPush(items any, stk any) any {
	if (pairp(items) == nil) {
		return stk
	} else if (pairp(alHead(items)) &&
		alTruthy(xaProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 3) &&
		symbolp(alHead(alHead(items))) &&
		alEqual(alStr(alHead(alHead(items))), "=")) {
		return xaXaoT21DynPush(alTail(items), alCons(nth(2, alHead(items)), stk))
	} else {
		return xaXaoT21DynPush(alTail(items), stk)
	}
}

// Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix.
func xaXaoT21DescStrP(s any) any {
	idx := stringFind(s, "#L:", 0)
	if (idx < 0) {
		return nil
	} else {
		slot := xaVlinDescParse(alSub(s, idx, alLen(s)))
		if (slot == nil) {
			panic("Malformed XAO interface meta item")
		} else {
			return true
		}
	}
}

// Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs.
func xaXaoT21TypesChk(stk any, found any) any {
	if (stk == nil) {
		return found
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if stringp(x) {
			return xaXaoT21TypesChk(rem, alOr(found, func() any { return xaXaoT21DescStrP(x) }))
		} else if (alAnd(pairp(x), func() any { return xaProperListP(x) }) == nil) {
			return xaXaoT21TypesChk(rem, found)
		} else if ((symbolp(alHead(x)) && (!(alHead(x) == nil))) == nil) {
			return xaXaoT21TypesChk(xaAppendFast(x, rem), found)
		} else {
			hs := stringDowncase(alStr(alHead(x)))
			if alEqual(hs, "quote") {
				return xaXaoT21TypesChk(rem, found)
			} else if (alTruthy(xaXaoT21VecHeadP(hs)) && alEqual(xaListLen(x), 3)) {
				if pairp(nth(2, x)) {
					_v := xaVlinParse(nth(2, x))
					return xaXaoT21TypesChk(alCons(nth(1, x), rem), true)
				} else {
					return xaXaoT21TypesChk(alCons(nth(1, x), rem), found)
				}
			} else if (alTruthy(xaXaoT21LenvecHeadP(hs)) && alEqual(xaListLen(x), 2)) {
				if pairp(nth(1, x)) {
					_v := xaVlinParse(nth(1, x))
					return xaXaoT21TypesChk(rem, true)
				} else {
					return xaXaoT21TypesChk(rem, found)
				}
			} else if alTruthy(xaXaoT21RecHeadP(hs)) {
				return xaXaoT21TypesChk(xaXaoT21RecFieldsPush(alTail(x), rem), found)
			} else if (alEqual(hs, "fn") && pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
				rem1 := alCons(nth(2, x), rem)
				return xaXaoT21TypesChk(
					func() any { if alTruthy(xaProperListP(nth(1, x))) { return xaAppendFast(nth(1, x), rem1) }; return rem1 }(),
					found,
				)
			} else if (alEqual(hs, "dyn") && pairp(alTail(x)) && pairp(nth(1, x))) {
				return xaXaoT21TypesChk(xaXaoT21DynPush(alTail(nth(1, x)), rem), found)
			} else {
				return xaXaoT21TypesChk(xaAppendFast(alTail(x), rem), found)
			}
		}
	}
}

// Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`.
func xaXaoT21WhereTypes(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":where")) {
		return xaAppendFast(alTail(xs), acc)
	} else {
		return xaXaoT21WhereTypes(alTail(xs), acc)
	}
}

// Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`.
func xaXaoT21DefTypes(f any, acc any) any {
	if ((pairp(f) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) == nil) {
		return acc
	} else {
		hdr := nth(1, f)
		a1 := func() any { if pairp(hdr) { return xaXaoT21WhereTypes(alTail(hdr), acc) }; return acc }()
		a2 := xaXifParamRawTypes(nth(2, f), a1)
		sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
		if (alTruthy(alHead(sig)) && (!(stringp(nth(1, sig))))) {
			return alCons(nth(1, sig), a2)
		} else {
			return a2
		}
	}
}

// Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record.
func xaXaoT21TmethodsTypes(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		m := alHead(ms)
		return xaXaoT21TmethodsTypes(
			alTail(ms),
			func() any { if (pairp(m) && pairp(alTail(m)) && pairp(alTail(alTail(m)))) { return xaXifParamRawTypes(nth(1, m), alCons(nth(2, m), acc)) }; return acc }(),
		)
	}
}

// Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`.
func xaXaoT21BindsTypes(bs any, acc any) any {
	if (pairp(bs) == nil) {
		return acc
	} else {
		return xaXaoT21BindsTypes(
			alTail(bs),
			func() any { if (pairp(alHead(bs)) && pairp(alTail(alHead(bs)))) { return alCons(nth(1, alHead(bs)), acc) }; return acc }(),
		)
	}
}

// Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`.
func xaXaoT21DataTypes(vmeta any, rawvars any, acc any) any {
	if pairp(vmeta) {
		v := alHead(vmeta)
		return xaXaoT21DataTypes(
			alTail(vmeta),
			rawvars,
			func() any { if (pairp(v) && (xaListLen(v) >= 4) && pairp(nth(3, v))) { return xaAppendFast(nth(3, v), acc) }; return acc }(),
		)
	} else if pairp(rawvars) {
		v := alHead(rawvars)
		return xaXaoT21DataTypes(
			nil,
			alTail(rawvars),
			func() any { if (pairp(v) && pairp(alTail(v))) { return xaAppendFast(alTail(v), acc) }; return acc }(),
		)
	} else {
		return acc
	}
}

// Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`.
func xaXaoT21DefsLinksTypes(defs any, links any, acc any) any {
	if pairp(defs) {
		return xaXaoT21DefsLinksTypes(alTail(defs), links, xaXaoT21DefTypes(alHead(defs), acc))
	} else if pairp(links) {
		e := alHead(links)
		return xaXaoT21DefsLinksTypes(
			nil,
			alTail(links),
			func() any { if (pairp(e) && (xaListLen(e) >= 6) && pairp(nth(5, e))) { return xaXaoT21DefTypes(nth(5, e), acc) }; return acc }(),
		)
	} else {
		return acc
	}
}

// Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks.
func xaXaoT21MetaTypes(m any) any {
	mh := stringDowncase(alStr(alHead(m)))
	ml := xaListLen(m)
	if alEqual(mh, "__xa_type_meta") {
		a0 := func() any { if (ml >= 5) { return []any{nth(4, m)} }; return nil }()
		if (alEqual(ml, 6) &&
			pairp(nth(5, m)) &&
			symbolp(alHead(nth(5, m))) &&
			alEqual(stringDowncase(alStr(alHead(nth(5, m)))), "ctr") &&
			pairp(alTail(nth(5, m)))) {
			return alCons(nth(1, nth(5, m)), a0)
		} else {
			return a0
		}
	} else if alEqual(mh, "__xa_struct_meta") {
		a0 := func() any { if ((ml >= 4) && pairp(nth(3, m))) { return nth(3, m) }; return nil }()
		if ((ml >= 6) && pairp(nth(5, m))) {
			return xaAppendFast(nth(5, m), a0)
		} else {
			return a0
		}
	} else if alEqual(mh, "__xa_data_meta") {
		return xaXaoT21DataTypes(
			func() any { if (ml >= 4) { return nth(3, m) }; return nil }(),
			func() any { if (ml >= 7) { return nth(6, m) }; return nil }(),
			nil,
		)
	} else if (alEqual(mh, "__xa_trait_meta") || alEqual(mh, "__xa_trait_meta2")) {
		if (ml >= 5) {
			return xaXaoT21TmethodsTypes(nth(4, m), nil)
		} else {
			return nil
		}
	} else if alEqual(mh, "__xa_impl_meta2") {
		if (ml >= 6) {
			return xaXaoT21BindsTypes(nth(5, m), nil)
		} else {
			return nil
		}
	} else if alEqual(mh, "__xa_tgen_meta") {
		return xaXaoT21DefsLinksTypes(
			func() any { if (ml >= 4) { return []any{nth(3, m)} }; return nil }(),
			func() any { if (ml >= 5) { return nth(4, m) }; return nil }(),
			nil,
		)
	} else if alEqual(mh, "__xa_pimpl_meta") {
		return xaXaoT21DefsLinksTypes(
			func() any { if (ml >= 7) { return nth(6, m) }; return nil }(),
			func() any { if (ml >= 8) { return nth(7, m) }; return nil }(),
			nil,
		)
	} else if alEqual(mh, "__xa_tdef_meta") {
		return xaXaoT21DefsLinksTypes(
			func() any { if (ml >= 5) { return []any{nth(4, m)} }; return nil }(),
			func() any { if (ml >= 6) { return nth(5, m) }; return nil }(),
			nil,
		)
	} else if alEqual(mh, "__xa_newtype_meta") {
		if (ml >= 5) {
			return []any{nth(4, m)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker.
func xaXaoT21MetaNeedsP(m any) any {
	return xaXaoT21TypesChk(xaXaoT21MetaTypes(m), nil)
}

// Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker.
func xaXaoT21StubNeedsP(st any) any {
	return xaXaoT21TypesChk(xaXaoT21DefTypes(st, nil), nil)
}

// Validates a `(xif-unit <index> <t21-p>)` producer boundary item.
func xaXaoT21UnitOkP(it any) any {
	return (pairp(alTail(it)) &&
		pairp(alTail(alTail(it))) &&
		(alTail(alTail(alTail(it))) == nil) &&
		numberp(nth(1, it)) &&
		(f64p(nth(1, it)) == nil) &&
		(nth(1, it) >= 0) &&
		(alEq(nth(2, it), true) || (nth(2, it) == nil)))
}

// Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group.
func xaXaoT21ChkMarker(need any, inGrp any, grpId any, grpT21 any) any {
	if (alTruthy(need) && ((inGrp == nil) || (grpT21 == nil))) {
		panic(alCat("cross-unit interface of ", alCat(func() any { if alTruthy(inGrp) { return grpId }; return "unknown" }(), " uses Wave-T21 records without the t21 marker")))
	} else {
		return true
	}
}

// Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group.
func xaXaoChkMetaItemP(it any, inGrp any, grpT21 any) any {
	return alAnd(
		pairp(alTail(it)),
		func() any {
			return alAnd(
				(alTail(alTail(it)) == nil),
				func() any {
					return func() any {
						m := nth(1, it)
						return alAnd(
							pairp(m),
							func() any {
								return alAnd(
									symbolp(alHead(m)),
									func() any {
										return func() any {
											mh := stringDowncase(alStr(alHead(m)))
											return alAnd(
												(!(alTruthy(inGrp) &&
													(grpT21 == nil) &&
													alEqual(mh, "__xa_xif_feat") &&
													alEqual(alTail(m), []any{"t21"}))),
												func() any {
													return alOr(
														alEqual(mh, "__xa_struct_meta"),
														func() any {
															return alOr(
																alEqual(mh, "__xa_data_meta"),
																func() any {
																	return alOr(
																		alAnd(alEqual(mh, "__xa_data_base"), func() any { return xaXaoDbasePinOkP(m) }),
																		func() any {
																			return alOr(
																				alAnd(alEqual(mh, "__xa_type_meta"), func() any { return xaTaValidMetaP(m) }),
																				func() any {
																					return alOr(
																						alAnd(alEqual(mh, "__xa_mod_meta"), func() any { return xaModValidMetaP(m) }),
																						func() any {
																							return alOr(
																								alAnd(xaTrmpTraitMetaHeadP(mh), func() any { return xaTrValidMetaP(m) }),
																								func() any {
																									return alOr(
																										alAnd(alEqual(mh, "__xa_tgen_meta"), func() any { return xaTgxValidMetaP(m) }),
																										func() any {
																											return alOr(
																												alAnd(alEqual(mh, "__xa_tgen_none"), func() any { return xaTgxValidNoneP(m) }),
																												func() any {
																													return alOr(
																														alAnd(xaTrxuMetaP(m), func() any { return xaTrxuValidMetaP(m) }),
																														func() any {
																															return alOr(
																																alAnd(alEqual(mh, "__xa_newtype_meta"), func() any { return xaNteValidMetaP(m) }),
																																func() any {
																																	return (alEqual(mh, "__xa_xif_feat") &&
																																		(alEqual(alTail(m), []any{"t15"}) ||
																																			alEqual(alTail(m), []any{"t18"}) ||
																																			alEqual(alTail(m), []any{"t21"})))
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
}

// Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance.
func xaXaoChkIfitemsGrp(xs any, inGrp any, grpId any, grpT21 any, seenPre any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		panic("Malformed XAO interface items")
	} else {
		it := alHead(xs)
		if alTruthy(xaXifItemKindP(it, "xif-unit")) {
			if (xaXaoT21UnitOkP(it) == nil) {
				panic("Malformed XAO interface unit item")
			} else if alTruthy(seenPre) {
				panic("Malformed XAO interface items: item before first xif-unit boundary")
			} else {
				return xaXaoChkIfitemsGrp(alTail(xs), true, alStr(nth(1, it)), (!(nth(2, it) == nil)), nil)
			}
		} else if alTruthy(xaXifItemKindP(it, "xif-meta")) {
			if alTruthy(xaXaoChkMetaItemP(it, inGrp, grpT21)) {
				neutral := xaXifDbasePinItemP(it)
				_t21 := func() any { if alTruthy(neutral) { return true }; return xaXaoT21ChkMarker(xaXaoT21MetaNeedsP(nth(1, it)), inGrp, grpId, grpT21) }()
				return xaXaoChkIfitemsGrp(
					alTail(xs),
					inGrp,
					grpId,
					grpT21,
					func() any { if (alTruthy(inGrp) || alTruthy(neutral)) { return seenPre }; return true }(),
				)
			} else {
				panic("Malformed XAO interface meta item")
			}
		} else if alTruthy(xaXifItemKindP(it, "xif-sig")) {
			if (pairp(alTail(it)) &&
				pairp(alTail(alTail(it))) &&
				pairp(alTail(alTail(alTail(it)))) &&
				(alTail(alTail(alTail(alTail(it)))) == nil) &&
				stringp(nth(1, it)) &&
				numberp(nth(2, it)) &&
				alTruthy(func() any {
					st := nth(3, it)
					return alAnd(
						pairp(st),
						func() any {
							return alAnd(
								symbolp(alHead(st)),
								func() any {
									return alAnd(
										func() any {
											sh := stringDowncase(alStr(alHead(st)))
											return (alEqual(sh, "def") || alEqual(sh, "defun"))
										}(),
										func() any {
											return alAnd(
												pairp(alTail(st)),
												func() any {
													return alAnd(
														pairp(alTail(alTail(st))),
														func() any {
															return func() any {
																hdn := xaDefHdrName(nth(1, st))
																return (symbolp(hdn) && alEqual(stringDowncase(alStr(hdn)), stringDowncase(nth(1, it))))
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
				}())) {
				_t21 := xaXaoT21ChkMarker(xaXaoT21StubNeedsP(nth(3, it)), inGrp, grpId, grpT21)
				return xaXaoChkIfitemsGrp(
					alTail(xs),
					inGrp,
					grpId,
					grpT21,
					func() any { if alTruthy(inGrp) { return seenPre }; return true }(),
				)
			} else {
				panic("Malformed XAO interface sig item")
			}
		} else if alTruthy(xaXifItemKindP(it, "xif-ustd")) {
			if (pairp(alTail(it)) &&
				(alTail(alTail(it)) == nil) &&
				stringp(nth(1, it)) &&
				(alLen(nth(1, it)) > 0)) {
				return xaXaoChkIfitemsGrp(alTail(xs), inGrp, grpId, grpT21, seenPre)
			} else {
				panic("Malformed XAO interface ustd item")
			}
		} else {
			panic("Unknown XAO interface item")
		}
	}
}

// Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple.
func xaXaoChkIfitems(xs any) any {
	return xaXaoChkIfitemsGrp(xs, nil, nil, nil, nil)
}

// Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list.
func xaXaoDropUnitItems(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaXifItemKindP(alHead(xs), "xif-unit")) {
		return xaXaoDropUnitItems(alTail(xs), acc)
	} else {
		return xaXaoDropUnitItems(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items.
func xaXaoUnpackExtforms(extforms any) any {
	if (extforms == nil) {
		return alCons(nil, nil)
	} else if (!pairp(extforms)) {
		panic("Malformed XAO extforms")
	} else if (alTail(extforms) == nil) {
		_ok := xaXaoChkExtalist(alHead(extforms))
		return alCons(alHead(extforms), nil)
	} else if (pairp(alTail(extforms)) && (alTail(alTail(extforms)) == nil)) {
		_ok1 := xaXaoChkExtalist(alHead(extforms))
		rawItems := alHead(alTail(extforms))
		_ok2 := xaXaoChkIfitems(rawItems)
		items := xaXaoAbiEntryStaleRebuild(xaNteItems(rawItems))
		_t18 := xaTrefChkItemsT18(items, nil, nil)
		return alCons(alHead(extforms), items)
	} else {
		panic("Malformed XAO extforms: unexpected trailing forms")
	}
}

// Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines.
func xaXaoFmtRelsA64(rels any, acc any) any {
	if (rels == nil) {
		return acc
	} else {
		r := alHead(rels)
		ln := xaCat5(nth(0, r), " ", alStr(nth(1, r)), " ", alCat(xaXaoEsc(nth(2, r)), "\n"))
		return xaXaoFmtRelsA64(alTail(rels), alCons(ln, acc))
	}
}

// Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format.
func xaXaoFormatA64(objid any, initsym any, tres any, gres any, mres any, cres any, expnames any, mod any, userTextEnd any) any {
	a0 := alCons(xaCat3("XAO1 ", objid, "\n"), nil)
	a0a := alCons("ARCH aarch64\n", a0)
	a1 := alCons(xaCat3("INIT ", initsym, "\n"), a0a)
	a2 := alCons(xaCat3("TEXT_LEN ", alStr(alHead(tres)), "\n"), a1)
	a3 := alCons(xaCat3("TEXT_HEX ", nth(1, tres), "\n"), a2)
	a4 := xaXaoFmtDefs("TEXT_DEF", nth(2, tres), a3)
	a5 := xaXaoFmtRelsA64(nth(3, tres), a4)
	a6 := alCons(xaCat3("GDATA_LEN ", alStr(alHead(gres)), "\n"), a5)
	a7 := alCons(xaCat3("GDATA_HEX ", nth(1, gres), "\n"), a6)
	a8 := xaXaoFmtDefs("GDATA_DEF", nth(2, gres), a7)
	a8b := alCons(xaCat3("MDATA_LEN ", alStr(alHead(mres)), "\n"), a8)
	a8c := alCons(xaCat3("MDATA_HEX ", nth(1, mres), "\n"), a8b)
	a8d := xaXaoFmtDefs("MDATA_DEF", nth(2, mres), a8c)
	a9 := alCons(xaCat3("CDATA_LEN ", alStr(alHead(cres)), "\n"), a8d)
	a10 := alCons(xaCat3("CDATA_HEX ", nth(1, cres), "\n"), a9)
	a11 := xaXaoFmtDefs("CDATA_DEF", nth(2, cres), a10)
	a12 := xaXaoFmtRels("CDATA_REL64", nth(3, cres), a11)
	a13 := xaXaoFmtExports(expnames, mod, a12)
	a13b := xaXaoFmtBtblFuns(xaCmodXcmfunord(mod), mod, a13)
	a13c := xaXaoFmtBtblLams(xaCmodXcmdata(mod), mod, a13b)
	a13d := xaXaoFmtUserTextEnd(userTextEnd, a13c)
	pubs := xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil)
	__th_1 := a13d
	__th_2 := xaXaoFmtUniqExports(pubs, xaCmodUtbl(mod), __th_1)
	__th_3 := xaXaoFmtUniqChecked(mod, __th_2)
	__th_4 := xaBorFmtXao(pubs, mod, __th_3)
	__th_5 := xaTrmpFmtCapGid(pubs, mod, objid, __th_4)
	__th_6 := xaXaoFmtCapChecked(mod, __th_5)
	__th_7 := xaXaoFmtGlobFlag(mod, " ?xe ", "EFF_ESCAPE 1\n", __th_6)
	__th_8 := xaXaoFmtGlobFlag(mod, " ?xi ", "PURE_IND_CALL 1\n", __th_7)
	__th_9 := alCons("END\n", __th_8)
	return xaJoinRev(__th_9)
}

// Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
// `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
func xaXaoA64MvRetMap(items any, aliasMetas any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		it := alHead(items)
		if alTruthy(xaXifItemKindP(it, "xif-sig")) {
			nm := stringDowncase(nth(1, it))
			stub0 := nth(3, it)
			stub := func() any {
				if (aliasMetas == nil) {
					return stub0
				} else {
					ex := xaExpandTypeAliasesIf([]any{stub0}, aliasMetas)
					if pairp(ex) {
						return alHead(ex)
					} else {
						return stub0
					}
				}
			}()
			sig := xaSplitDefunSig(alTail(alTail(alTail(stub))))
			rawret := func() any { if alTruthy(alHead(sig)) { return nth(1, sig) }; return nil }()
			rc := func() any { if alTruthy(alHead(sig)) { return xaAirLRetCountFromType(rawret) }; return 1 }()
			sname := func() any { if (pairp(alTail(stub)) && symbolp(nth(1, stub))) { return stringDowncase(alStr(nth(1, stub))) }; return nm }()
			acc1 := func() any { if alTruthy(alHead(sig)) { return xaSbPut(nm, rc, acc) }; return acc }()
			acc2 := func() any { if (alTruthy(alHead(sig)) && (!(alEqual(sname, nm)))) { return xaSbPut(sname, rc, acc1) }; return acc1 }()
			return xaXaoA64MvRetMap(alTail(items), aliasMetas, acc2)
		} else {
			return xaXaoA64MvRetMap(alTail(items), aliasMetas, acc)
		}
	}
}

// Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
// return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
// through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
func xaXaoA64ExtSigsLoop(extlist any, localSet any, mvRetMap any, acc any) any {
	if (extlist == nil) {
		return acc
	} else {
		ent := alHead(extlist)
		sym := alHead(ent)
		raw := alTail(ent)
		ar := func() any { if pairp(raw) { return alHead(raw) }; return raw }()
		rest := func() any { if pairp(raw) { return alTail(raw) }; return 0 }()
		crest := func() any { if pairp(rest) { return alTail(rest) }; return 0 }()
		cmask0 := func() any { if pairp(crest) { return alHead(crest) }; return crest }()
		cmask := func() any { if numberp(cmask0) { return cmask0 }; return 0 }()
		nm := xaXaoExtName(sym)
		if (!(xaSbGet(nm, localSet) == nil)) {
			return xaXaoA64ExtSigsLoop(alTail(extlist), localSet, mvRetMap, acc)
		} else {
			mvh := xaSbGet(nm, mvRetMap)
			rc := func() any { if (mvh == nil) { return -1 }; return alTail(mvh) }()
			return xaXaoA64ExtSigsLoop(alTail(extlist), localSet, mvRetMap, xaSbPut(nm, []any{ar, rc, cmask}, acc))
		}
	}
}

// Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels.
func xaXaoA64ExtLblsLoop(extlist any, localSet any, acc any) any {
	if (extlist == nil) {
		return acc
	} else {
		ent := alHead(extlist)
		sym := alHead(ent)
		raw := alTail(ent)
		ar := func() any { if pairp(raw) { return alHead(raw) }; return raw }()
		nm := xaXaoExtName(sym)
		if (!(xaSbGet(nm, localSet) == nil)) {
			return xaXaoA64ExtLblsLoop(alTail(extlist), localSet, acc)
		} else {
			return xaXaoA64ExtLblsLoop(
				alTail(extlist),
				localSet,
				xaSbPut(nm, []any{alCat("xfn:", nm), alCat("xclo:", nm), ar}, acc),
			)
		}
	}
}

// Overlay local module function labels on top of the extern label map so local definitions shadow externs.
func xaXaoA64OverlayMap[Tk any, Tv any](keys []Tk, src map[Tk]Tv, dst map[Tk]Tv) map[Tk]Tv {
	if (keys == nil) {
		return dst
	} else {
		k := alHead(keys)
		h := xaSbGet(k, src)
		return xaXaoA64OverlayMap(
			alTail(keys),
			src,
			func() any { if (h == nil) { return dst }; return xaSbPut(k, alTail(h), dst) }(),
		)
	}
}

// Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object.
func xaXaoOptHooksA64(localSet any, force any) any {
	if (!(alTruthy(force) || (!(xaSbGet("xa-std-parse-lisp", localSet) == nil)))) {
		return nil
	} else {
		return []any{
			[]any{alSym("lbl"), "xfn___xa_parse_lisp"},
			[]any{alSym("b"), "xfn:xa-std-parse-lisp"},
			[]any{alSym("lbl"), "xfn___xa_format_sexp"},
			[]any{alSym("b"), "xfn:xa-std-format-sexp"},
			[]any{alSym("lbl"), "xfn___xa_format_program"},
			[]any{alSym("b"), "xfn:xa-std-format-program"},
			[]any{alSym("lbl"), "xfn___xa_sort_keys"},
			[]any{alSym("b"), "xfn:xa-std-sort-keys"},
			[]any{alSym("lbl"), "xfn___xa_f64_parse"},
			[]any{alSym("b"), "xfn:xa-std-f64-parse"},
		}
	}
}

// Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`.
// local
func xaAirXaoA64CompilePar(funcs any, modData any, fnLblMap any, dataMap any, cmod any, checkP any) any {
	if (alTruthy(checkP) || (xaListLen(funcs) < 32)) {
		return xaBeA64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, nil, checkP, nil)
	} else {
		cmodp := func() any { if (modData == nil) { return cmod }; return xaAirPreinternDataLoop(modData, cmod) }()
		return xaBeA64CompileModPar(funcs, fnLblMap, dataMap, cmodp, nil, checkP)
	}
}

// Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`.
// !caps: (!jit !io !try)
func xaCompileXaoA64CoreFmt(forms0 any, objid any, extalist any, forcehooks any, ifitems any, xao7P any, xmeP any) any {
	ifm := xaXifPickItemMetas(ifitems, nil)
	unit := xaNtUnit(forms0, xmeP)
	mforms := xaExpandProgramIf(alHead(unit), ifm)
	privmap := xaModUnitPrivmap(alHead(unit), ifm, alTail(unit))
	_pchk := xaCheckPureSyntax(mforms)
	noTc := xaCliNoTypecheckP()
	strictTc := func() any { if alEqual(objid, "std_") { return nil }; return xaCliStrictTypesP() }()
	o2 := xaCliO2P()
	mod0a := xaCmodNew()
	cflags := func() any { if (alTruthy(noTc) || alTruthy(strictTc)) { return xaCflagsWithTc(nil, noTc, strictTc) }; return nil }()
	mod0b := func() any { if (alTruthy(o2) || alTruthy(noTc) || alTruthy(strictTc)) { return xaCmodUpd(mod0a, _o2, []any{o2, nil, nil, cflags}) }; return mod0a }()
	mod0 := xaBeA64CmodWithDotprod(
		xaBeA64CmodWithLse(xaXaoCmodFpContract(xaCmodUpd(mod0b, _objpfx, objid)), xaBeA64CliLseP()),
		xaBeA64CliDotprodP(),
	)
	mod0e := xaXaoSeedExterns(extalist, mod0)
	mod1a := xaXifScanUnit(mforms, objid, xaTgxExtItems(ifitems), ifm, privmap, mod0e)
	_ffi := xaFfiValidateMod(mod1a)
	genRefs := xaXaoGenStdRefs(xaCmodXcmfuns(mod1a))
	mod1 := xaRstlLowerCmod(xaXaoSeedGenRefs(genRefs, mod1a))
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(mod1, nil))
	mod1s0 := xaShakeMod(xaTrmKeepImpls(mod1u), nil)
	mod1s := func() any { if alEq(xaCmodXcmfunord(mod1s0), xaCmodXcmfunord(mod1u)) { return mod1s0 }; return xaCheckFnCapsMod(mod1s0, nil) }()
	mod1f := xaInferFixparams(mod1s)
	mres0 := func() any { if alTruthy(o2) { return xaO2MresBuild(xaCmodXcmfunord(mod1f), xaCmodXcmfuns(mod1f), nil) }; return nil }()
	mod1ty0 := func() any { if alTruthy(o2) { return xaAirPrepCmodCanonTail(mod1f, mres0, true) }; return xaInferTypesMod(mod1f) }()
	mod1ty := xaXaoEtaWrapEffpolyMod(mod1ty0)
	localSet := xaBuildNameSet(xaCmodXcmfunord(mod1ty), nil)
	extalist1 := xaXaoGenRefExterns(genRefs, localSet, extalist)
	aliasMetas := xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm))
	mvRetMap := xaXaoA64MvRetMap(xaTgxExtItems(ifitems), aliasMetas, map[any]any{})
	extSigs := xaXaoA64ExtSigsLoop(extalist1, localSet, mvRetMap, map[any]any{})
	fnLblMapExt := xaXaoA64ExtLblsLoop(extalist1, localSet, map[any]any{})
	topFn := xaAirPickTopFnPfx(xaCmodXcmfuns(mod1ty), fnLblMapExt, alCat("xa_top_", objid), 0)
	lr := xaAirLLowerModCmodOpts(mod1ty, topFn, []any{alCat("xao_", objid), true, extSigs})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	fnLblMapLoc := xaAirBuildFnLblMap(mod1ty, topFn)
	fnLblMap0 := xaXaoA64OverlayMap(mapKeys(fnLblMapLoc), fnLblMapLoc, fnLblMapExt)
	dataMap := xaBeA64BuildDataMapLoop(modData, map[any]any{})
	lmod := xaAirOptCompileHmod(nil, hmod)
	verifyIr := xaCliVerifyIrP()
	_verify := func() any { if alTruthy(verifyIr) { return xaAirM4bRequireVerified(xaAirVerifyModExtOpts(lmod, nil, extSigs)) }; return true }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsPfxLoop(lfuncs, fnLblMap0, objid, 0)
	lamDacc := xaAirEmitLamClosLoop(lfuncs, fnLblMap, topFn, xaCmodXcmfuns(mod1ty), xaCmodXcmdata(mod1ty))
	cmod0b := xaBeA64CmodSetData(mod1ty, lamDacc)
	fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), nil, nil)
	uRes := xaAirXaoA64CompilePar(alHead(fSp), modData, fnLblMap, dataMap, cmod0b, verifyIr)
	uPl := func() any { if alTruthy(xaAirErrP(uRes)) { return func() any { panic(alTail(uRes)) }() }; return alTail(uRes) }()
	uIrs := nth(0, uPl)
	cmod0c1 := xaBeA64CmodResetCode(nth(1, uPl))
	tRes := func() any { if (alTail(fSp) == nil) { return xaAirOk([]any{nil, cmod0c1}) }; return xaAirXaoA64CompilePar(alTail(fSp), modData, fnLblMap, dataMap, cmod0c1, verifyIr) }()
	tPl := func() any { if alTruthy(xaAirErrP(tRes)) { return func() any { panic(alTail(tRes)) }() }; return alTail(tRes) }()
	tIrs := nth(0, tPl)
	cmod0c := xaBeA64CmodResetCode(nth(1, tPl))
	hookIr := xaXaoOptHooksA64(localSet, forcehooks)
	initlbl := alCat("xa_init_", objid)
	ipr := xaBeA64InitProgramIrAs(initlbl, true, cmod0c, topFn, fnLblMap)
	mod5 := alHead(ipr)
	initIr := alTail(ipr)
	btEndLbl := alCat(objid, "xbt_end")
	codeForms := reverse(
		xaRevPrepend(
			initIr,
			xaRevPrepend(
				hookIr,
				xaBeA64FlattenIrs(tIrs, alCons([]any{alSym("lbl"), btEndLbl}, xaBeA64FlattenIrs(uIrs, nil))),
			),
		),
	)
	tres0 := func() any { if alTruthy(xao7P) { return xaBeA64EncTextXaoBin(codeForms) }; return xaBeA64EncTextXao(codeForms) }()
	utePr := xaXaoExtractUserTextEnd(nth(2, tres0), btEndLbl, nil)
	userTextEnd := alHead(utePr)
	tres := []any{nth(0, tres0), nth(1, tres0), alTail(utePr), nth(3, tres0)}
	g2 := xaEmitDataBigslots(reverse(xaCmodXcmbigord(mod5)), mod5, nil)
	g3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod5)), mod5, g2)
	g4 := xaEmitDataSymslots(reverse(xaCmodXcmsymord(mod5)), mod5, g3)
	ga := xaBeA64X86dataToA64Loop(reverse(g4), nil)
	gres := func() any { if alTruthy(xao7P) { return xaBeA64EncDataXaoBin(ga) }; return xaBeA64EncDataXao(ga) }()
	m1 := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod5)), mod5, nil)
	ma := xaBeA64X86dataToA64Loop(reverse(m1), nil)
	mres := func() any { if alTruthy(xao7P) { return xaBeA64EncDataXaoBin(ma) }; return xaBeA64EncDataXao(ma) }()
	c1 := xaEmitDataSymstrs(reverse(xaCmodXcmsymord(mod5)), mod5, nil)
	c2 := xaEmitDataBigstrs(reverse(xaCmodXcmbigord(mod5)), mod5, c1)
	c3 := xaEmitDataStrs(reverse(xaCmodXcmstrord(mod5)), mod5, c2)
	c4 := xaRevPrepend(reverse(xaCmodXcmdata(mod5)), c3)
	c5 := xaEmitDataFnclos(xaCmodXcmfunord(mod5), mod5, c4)
	ca := xaBeA64X86dataToA64Loop(reverse(c5), nil)
	cres := func() any { if alTruthy(xao7P) { return xaBeA64EncDataXaoBin(ca) }; return xaBeA64EncDataXao(ca) }()
	expnames := xaExportNamesFor(mod5)
	return xaXaoAbiDescEmit(
		mod5,
		lmod,
		xao7P,
		func() any { if alTruthy(xao7P) { return xaXao7Format(objid, initlbl, nil, tres, gres, mres, cres, expnames, mod5, true, userTextEnd) }; return xaXaoFormatA64(objid, initlbl, tres, gres, mres, cres, expnames, mod5, userTextEnd) }(),
	)
}

// Compile one AArch64 module into `XAO1` text format.
// !caps: (!jit !io !try)
func xaCompileXaoA64Core(forms0 any, objid any, extalist any, forcehooks any, ifitems any) any {
	return xaCompileXaoA64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, nil, nil)
}

// Compile one AArch64 module into `XAO7` binary format.
// !caps: (!jit !io !try)
func xaCompileXao7A64Core(forms0 any, objid any, extalist any, forcehooks any, ifitems any) any {
	return xaCompileXaoA64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, true, nil)
}

// Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`.
// !caps: (!io !try)
func xaCompileRtXaoA64Fmt(xao7P any) any {
	rtPr := xaAirRtFullModAndLblMap("aarch64")
	rtMod := alHead(rtPr)
	rtFnLblMap := alTail(rtPr)
	cmod0 := xaBeA64CmodWithDotprod(
		xaBeA64CmodWithLse(xaCmodUpd(xaCmodNew(), _objpfx, "_rt_"), xaBeA64CliLseP()),
		xaBeA64CliDotprodP(),
	)
	rtRes := xaBeA64CompileModParOpts(rtMod, rtFnLblMap, cmod0, nil, true, nil, nil)
	rtPl := func() any { if alTruthy(xaAirErrP(rtRes)) { return func() any { panic(alTail(rtRes)) }() }; return alTail(rtRes) }()
	rtIrs := nth(0, rtPl)
	cmod1 := xaBeA64CmodResetCode(nth(1, rtPl))
	rtCode := reverse(xaBeA64FlattenIrs(rtIrs, xaRevPrepend(xaBeA64TrampolineIr(), nil)))
	bcloRefs := mapKeys(xaAirRtBcloTable())
	extraC := xaBeA64X86dataToA64Loop(
		reverse(
			xaRevPrepend(
				reverse(xaCmodXcmdata(cmod1)),
				xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod1)), cmod1, nil),
			),
		),
		nil,
	)
	rtData0 := xaAppendFast(xaBeA64RtDataForOpts(bcloRefs, nil), extraC)
	defLbls := func() any {
		__th_1 := xaSbPut("xa_bss_base", true, map[any]any{})
		__th_2 := xaBeA64CollectLblsInto(rtCode, __th_1)
		return xaBeA64CollectLblsInto(rtData0, __th_2)
	}()
	jitSyms := xaAirRtFilterDefinedSyms(xaAirRtJitSymsFrom(rtFnLblMap), defLbls, nil)
	rtData := xaAppendFast(xaBeA64RtDataForOpts(bcloRefs, jitSyms), extraC)
	tres := func() any { if alTruthy(xao7P) { return xaBeA64EncTextXaoBin(rtCode) }; return xaBeA64EncTextXao(rtCode) }()
	gres := []any{0, "", nil, nil}
	mres := []any{0, "", nil, nil}
	cres := func() any { if alTruthy(xao7P) { return xaBeA64EncDataXaoBin(rtData) }; return xaBeA64EncDataXao(rtData) }()
	if alTruthy(xao7P) {
		return xaXao7Format("_runtime", nil, true, tres, gres, mres, cres, nil, xaCmodNew(), true, 0)
	} else {
		return xaXaoFormatA64("_runtime", "NONE", tres, gres, mres, cres, nil, xaCmodNew(), 0)
	}
}

// Compile the AArch64 runtime into `XAO1` text format.
// !caps: (!io !try)
func xaCompileRtXaoA64() any {
	return xaCompileRtXaoA64Fmt(nil)
}

// Compile the AArch64 runtime into `XAO7` binary format.
// !caps: (!io !try)
func xaCompileRtXao7A64() any {
	return xaCompileRtXaoA64Fmt(true)
}

// Compile the embedded standard library for AArch64 into a `std_` `XAO1` object.
// !caps: (!jit !io !try)
func xaCompileStdlibXaoA64() any {
	return xaCompileXaoA64Core(xaStdEmbeddedForms(), "std_", nil, true, nil)
}

// Compile the embedded standard library for AArch64 into a `std_` `XAO7` object.
// !caps: (!jit !io !try)
func xaCompileStdlibXao7A64() any {
	return xaCompileXao7A64Core(xaStdEmbeddedForms(), "std_", nil, true, nil)
}

// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object.
// !caps: (!jit !io !try)
func xaCompileXaoA64(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoA64Core(forms, objid, alHead(u), nil, alTail(u))
}

// Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object.
// !caps: (!jit !io !try)
func xaCompileXao7A64(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXao7A64Core(forms, objid, alHead(u), nil, alTail(u))
}

// `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
// Stage-0, where sys-argv is unavailable).
// !caps: (!io !try)
func xaCliFpContract() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		return xaCliFpContractLoop(xaObjCliAfterDd(alTail(alAt(r, 1))), nil)
	} else {
		return nil
	}
}

// Last `--fp-contract=` value among the delimited driver flags `av`, or `v`.
func xaCliFpContractLoop(av any, v any) any {
	if (av == nil) {
		return v
	} else if alEqual(alHead(av), "--fp-contract=fast") {
		return xaCliFpContractLoop(alTail(av), "fast")
	} else if alEqual(alHead(av), "--fp-contract=off") {
		return xaCliFpContractLoop(alTail(av), "off")
	} else {
		return xaCliFpContractLoop(alTail(av), v)
	}
}

// Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
// and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
// build-mode suffix, which keys the XAO cache).
func xaXaoFpContractKey(mode any) any {
	if alEqual(mode, "fast") {
		return "fp-contract=fast"
	} else {
		return ""
	}
}

// Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`.
// !caps: (!io !try)
func xaXaoCmodFpContractMode(cmod any, mode any) any {
	eff := func() any { if stringp(mode) { return mode }; return xaCliFpContract() }()
	k := xaXaoFpContractKey(eff)
	if alEqual(k, "") {
		return cmod
	} else {
		return xaCmodSetCflags(cmod, xaXaoCflagsPut11(xaCmodCflags(cmod), 0, k, nil))
	}
}

// XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
// xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
// !caps: (!io !try)
func xaXaoCmodFpContract(cmod any) any {
	return xaXaoCmodFpContractMode(cmod, nil)
}

// Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped).
func xaXaoCflagsPut11(cf any, i any, k any, acc any) any {
	if (i == 11) {
		return reverse(alCons(k, acc))
	} else {
		return xaXaoCflagsPut11(
			func() any { if pairp(cf) { return alTail(cf) }; return nil }(),
			alWrap((i + 1)),
			k,
			alCons(func() any { if pairp(cf) { return alHead(cf) }; return nil }(), acc),
		)
	}
}

// Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off).
func xaCmodFpContractKey(cmod any) any {
	k := xaNthSafe(11, xaCmodCflags(cmod))
	if stringp(k) {
		return k
	} else {
		return ""
	}
}

// Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
// finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
func xaXaoAbiDescEmit(cmod any, lmod any, xao7P any, obj any) any {
	return xaAirDualAbiDesc(cmod, lmod, xao7P, obj)
}

// Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
// XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
func xaXaoAbiEntryStaleRebuild(items any) any {
	return xaXifAbiEntryStaleItems(items)
}

// Verify that `s` is a valid 64-character lowercase hexadecimal digest.
func xaMcHex64Loop(s any, i any) any {
	if (i >= 64) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102))) {
			return xaMcHex64Loop(s, alWrap((i + 1)))
		} else {
			return nil
		}
	}
}

// Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint).
func xaMcValidFpP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) == 64), func() any { return xaMcHex64Loop(s, 0) })
		},
	)
}

// Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory.
// !caps: (!fs-ro !try)
func xaMcDirSafeP(mcDir any) any {
	r := xaTry(
		func() any {
			st := sysLstat(mcDir)
			return alAnd(
				pairp(st),
				func() any {
					return alAnd(
						nth(3, st),
						func() any {
							return (((nth(2, st) & 4095) == 448) && pairp(sysLstat(alCat(mcDir, "/."))))
						},
					)
				},
			)
		},
	)
	return (alEq(alAt(r, 0), alSym("ok")) && (!(alAt(r, 1) == nil)))
}

// Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable.
// !caps: (!fs-ro !try)
func xaMcRandUuid() any {
	r := xaTry(
		func() any {
			return readFile("/proc/sys/kernel/random/uuid")
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)) && (alLen(alAt(r, 1)) >= 36)) {
		return alSub(alAt(r, 1), 0, 36)
	} else {
		return nil
	}
}

// Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil.
// !caps: (!fs-ro !try)
func xaModcacheRead(path any, key any) any {
	sr := xaTry(
		func() any {
			return sysLstat(path)
		},
	)
	if (!(alEq(alAt(sr, 0), alSym("ok")) &&
		pairp(alAt(sr, 1)) &&
		(nth(2, alAt(sr, 1)) == 33152) &&
		(alHead(alAt(sr, 1)) <= 33554432))) {
		return nil
	} else {
		r := xaTry(
			func() any {
				return readFile(path)
			},
		)
		if (!(alEq(alAt(r, 0), alSym("ok")) && stringp(alAt(r, 1)))) {
			return nil
		} else {
			raw := alAt(r, 1)
			n := alLen(raw)
			if ((n < 74) || (!(alEqual(alSub(raw, 0, 7), "ALNMC2\n"))) || (!(alAt(raw, 71) == 10))) {
				return nil
			} else {
				csum := alSub(raw, 7, 71)
				payload := alSub(raw, 72, n)
				want := xaXifSha256Hex(alCat("ALNMC2-SUM\n", alCat(key, alCat("\n", payload))))
				if (!(alEqual(want, csum))) {
					return nil
				} else {
					pr := xaStdParseLispTry(payload)
					if (alEq(alAt(pr, 0), alSym("ok")) && pairp(alAt(pr, 1)) && (alTail(alAt(pr, 1)) == nil)) {
						return alCons(alSym("hit"), alHead(alAt(pr, 1)))
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`.
// !caps: (!fs !exec !try)
func xaModcacheWrite(mcDir any, path any, key any, payload any) any {
	id := xaMcRandUuid()
	if (id == nil) {
		return nil
	} else {
		csum := xaXifSha256Hex(alCat("ALNMC2-SUM\n", alCat(key, alCat("\n", payload))))
		body := alCat("ALNMC2\n", alCat(csum, alCat("\n", payload)))
		tmp := alCat(mcDir, alCat("/.tmp.", alCat(id, ".mc2")))
		wr := xaTry(
			func() any {
				r := sysExec(
					[]any{"/bin/sh", "-c", "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"", "_", tmp, path},
					body,
				)
				return (alHead(r) == 0)
			},
		)
		if (alEq(alAt(wr, 0), alSym("ok")) && alTruthy(alAt(wr, 1))) {
			return true
		} else {
			xaTry(
				func() any {
					return sysUnlink(tmp)
				},
			)
			return nil
		}
	}
}

// Scan a vector's elements onto the explicit non-finite `f64` check worklist.
// local
func xaMcPushVec(v any, i any, n any, stk any) any {
	if (i >= n) {
		return stk
	} else {
		return xaMcPushVec(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), stk))
	}
}

// Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip.
// local
func xaMcNonfiniteF64P(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if f64p(x) {
			if ((x - x) == f64_2(0)) {
				return xaMcNonfiniteF64P(rem)
			} else {
				return true
			}
		} else if pairp(x) {
			return xaMcNonfiniteF64P(alCons(alHead(x), alCons(alTail(x), rem)))
		} else if vecp(x) {
			return xaMcNonfiniteF64P(xaMcPushVec(x, 0, alLen(x), rem))
		} else {
			return xaMcNonfiniteF64P(rem)
		}
	}
}

// Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`.
// !caps: (!fs !exec !try)
func xaModcacheReadFormsFile(mcDir any, compFp any, fpath any) any {
	raw := readFile(fpath)
	srcH := xaXifSha256Hex(raw)
	key := xaXifSha256Hex(alCat("ALNMC2-FORMS\n", alCat(compFp, alCat("\n", alCat(alStr(alLen(raw)), alCat("\n", srcH))))))
	cpath := alCat(mcDir, alCat("/pf_", alCat(key, ".mc2")))
	hit := xaModcacheRead(cpath, key)
	if (pairp(hit) && alEq(alHead(hit), alSym("hit"))) {
		return alTail(hit)
	} else {
		forms := xaStdParseLisp(raw)
		if (xaMcNonfiniteF64P([]any{forms}) == nil) {
			xaModcacheWrite(mcDir, cpath, key, xaStdFormatSexp(forms))
		}
		return forms
	}
}

// Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file.
// !caps: (!fs !exec !try)
func xaModcacheReadFormsLoop(mcDir any, compFp any, paths any, acc any) any {
	if (paths == nil) {
		return acc
	} else {
		fs := xaModcacheReadFormsFile(mcDir, compFp, alHead(paths))
		return xaModcacheReadFormsLoop(mcDir, compFp, alTail(paths), xaAppendFast(acc, fs))
	}
}

