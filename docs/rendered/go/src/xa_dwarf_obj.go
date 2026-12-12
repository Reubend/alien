// [Alien pure view (go) | 79 fns, 0 structs | 6 effectful]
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

// Unsigned little-endian integer of `n` bytes at `off`.
func xaDwoRd(b any, off any, n any) any {
	return xaDwoRdLoop(b, off, alWrap((n - 1)), 0)
}

// Accumulate bytes from the most significant one down.
func xaDwoRdLoop(b any, off any, k any, acc any) any {
	if (k < 0) {
		return acc
	} else {
		return xaDwoRdLoop(b, off, alWrap((k - 1)), alWrap((alWrap((acc * 256)) + alAt(b, alWrap((off + k))))))
	}
}

// NUL-terminated string of `b` at `off`.
func xaDwoCstrAt(b any, off any) any {
	e := stringFind(b, bytesByte(0), off)
	return alSub(b, off, func() any { if (e < 0) { return alLen(b) }; return e }())
}

// Section header `i` as `#(name type flags addr off size link info align entsize)` (name is the shstrtab offset).
func xaDwoShdr(b any, shoff any, i any) any {
	h := alWrap((shoff + alWrap((i * 64))))
	return []any{
		xaDwoRd(b, h, 4),
		xaDwoRd(b, alWrap((h + 4)), 4),
		xaDwoRd(b, alWrap((h + 8)), 8),
		xaDwoRd(b, alWrap((h + 16)), 8),
		xaDwoRd(b, alWrap((h + 24)), 8),
		xaDwoRd(b, alWrap((h + 32)), 8),
		xaDwoRd(b, alWrap((h + 40)), 4),
		xaDwoRd(b, alWrap((h + 44)), 4),
		xaDwoRd(b, alWrap((h + 48)), 8),
		xaDwoRd(b, alWrap((h + 56)), 8),
	}
}

// All section headers of the object, in index order.
func xaDwoShdrs(b any, shoff any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaDwoShdrs(b, shoff, alWrap((i + 1)), n, alCons(xaDwoShdr(b, shoff, i), acc))
	}
}

// Contents of a section header record ("" for SHT_NOBITS).
func xaDwoSecData(b any, h any) any {
	if (alAt(h, 1) == 8) {
		return ""
	} else {
		return alSub(b, alAt(h, 4), alWrap((alAt(h, 4) + alAt(h, 5))))
	}
}

// Names of the sections, resolved through `.shstrtab`.
func xaDwoSecNames(b any, hs any, stroff any, acc any) any {
	if (hs == nil) {
		return reverse(acc)
	} else {
		return xaDwoSecNames(
			b,
			alTail(hs),
			stroff,
			alCons(xaDwoCstrAt(b, alWrap((stroff + alAt(alHead(hs), 0)))), acc),
		)
	}
}

// True when the object has exactly the ten-section layout the Alien object writer emits for x86-64 (EM_X86_64) and
// AArch64 (EM_AARCH64), optionally followed by the Wave 4A-1 `.note.alien.leaf` leaf metadata section.
func xaDwoLayoutOkP(b any, names any) any {
	return alAnd(
		(alLen(b) >= 64),
		func() any {
			return alAnd(
				stringEqAt(b, 0, alCat(bytesByte(127), "ELF")),
				func() any {
					return alAnd(
						(xaDwoRd(b, 16, 2) == 1),
						func() any {
							return alAnd(
								((xaDwoRd(b, 18, 2) == 62) || (xaDwoRd(b, 18, 2) == 183)),
								func() any {
									return func() any {
										base := []any{
											"",
											".text",
											".data",
											".bss",
											".rela.text",
											".rela.data",
											".symtab",
											".strtab",
											".shstrtab",
											".note.GNU-stack",
										}
										return (alEqual(names, base) || alEqual(names, xaAppendFast(base, []any{".note.alien.leaf"})))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Symbols of `.symtab` as `#(name info other shndx value size)` records, in index order.
func xaDwoSyms(st any, strs any, off any, acc any) any {
	if (alWrap((off + 24)) > alLen(st)) {
		return reverse(acc)
	} else {
		return xaDwoSyms(
			st,
			strs,
			alWrap((off + 24)),
			alCons([]any{
				xaDwoCstrAt(strs, xaDwoRd(st, off, 4)),
				alAt(st, alWrap((off + 4))),
				alAt(st, alWrap((off + 5))),
				xaDwoRd(st, alWrap((off + 6)), 2),
				xaDwoRd(st, alWrap((off + 8)), 8),
				xaDwoRd(st, alWrap((off + 16)), 8),
			}, acc),
		)
	}
}

// Address -> labels map of the `.text` function symbols (jump-table landing and dot labels excluded).
func xaDwoCodeLabels(syms any, m any) any {
	if (syms == nil) {
		return m
	} else {
		s := alHead(syms)
		return xaDwoCodeLabels(
			alTail(syms),
			func() any { if (((alAt(s, 1) & 15) == 2) && (alAt(s, 3) == 1) && alTruthy(xaDwFnLabelP(alAt(s, 0)))) { return alPut(m, alAt(s, 4), alCons(alAt(s, 0), alGet(m, alAt(s, 4)))) }; return m }(),
		)
	}
}

// fid -> source name map from the `xen_<fid>` name strings in `.data`.
func xaDwoFidNames(syms any, data any, m any) any {
	if (syms == nil) {
		return m
	} else {
		s := alHead(syms)
		fid := func() any { if ((alAt(s, 3) == 2) && alTruthy(xaDwPrefixP(alAt(s, 0), "xen_"))) { return xaDwDigits(alAt(s, 0), 4) }; return nil }()
		return xaDwoFidNames(
			alTail(syms),
			data,
			func() any { if (alTruthy(fid) && (alAt(s, 4) < alLen(data))) { return alPut(m, fid, xaDwoCstrAt(data, alAt(s, 4))) }; return m }(),
		)
	}
}

// Names of all symbols, for the lambda-owner scan.
func xaDwoSymNames(syms any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xaDwoSymNames(alTail(syms), alCons(alAt(alHead(syms), 0), acc))
	}
}

// Split `xdbg_*` debug labels out of an ObjBundle's `locals` symbol list: returns `(clean-bundle . xdbg-tbl)`
// where `xdbg-tbl` maps each `xdbg_*` label name to its `.text` offset. Non-`-g` bundles have no `xdbg_*` labels.
func xaDwoSplitXdbgLocals(locals any, keep any, tbl any) any {
	if (locals == nil) {
		return alCons(reverse(keep), tbl)
	} else {
		s := alHead(locals)
		nm := xaObjSymName(s)
		if (stringp(nm) && alTruthy(xaDwPrefixP(nm, "xdbg_"))) {
			return xaDwoSplitXdbgLocals(alTail(locals), keep, alPut(tbl, nm, xaObjSymOff(s)))
		} else {
			return xaDwoSplitXdbgLocals(alTail(locals), alCons(s, keep), tbl)
		}
	}
}

// Return `(clean-bundle . xdbg-tbl)` with all `xdbg_*` symbols moved out of `bundle`'s `locals` list.
func xaDwoSplitXdbgBundle(bundle any) any {
	sp := xaDwoSplitXdbgLocals(xaObjBLocals(bundle), nil, map[any]any{})
	if (alLen(alTail(sp)) == 0) {
		return alCons(bundle, alTail(sp))
	} else {
		return alCons(xaDwoSetNth(bundle, 12, alHead(sp), 0, nil), alTail(sp))
	}
}

// Parameter DIEs with `DW_FORM_strp` and optional `.debug_loc` / `.debug_str` relocations (`elf-rel` true for
// ELF64/COFF, nil for Mach-O 64): returns `#(bytes st1 rels1)`.
func xaDwoParamDies(ps any, tyMap any, pos any, elfRel any, st any, acc any, rel any) any {
	if (ps == nil) {
		return []any{xaDwJoin(reverse(acc)), st, rel}
	} else {
		p := alHead(ps)
		sr := xaDwStrtabAdd(alHead(p), st)
		ty := xaDwParamTy(p, tyMap)
		lo := xaDwParamLoc(p)
		hasLoc := (!(lo == nil))
		die := func() any { if alTruthy(hasLoc) { return xaDwJoin([]any{xaDwU8(5), xaDwU32(alHead(sr)), xaDwU32(ty), xaDwU32(lo)}) }; return xaDwJoin([]any{xaDwU8(6), xaDwU32(alHead(sr)), xaDwU32(ty)}) }()
		rel0 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, rel) }; return rel }()
		rel1 := func() any { if (alTruthy(elfRel) && alTruthy(hasLoc)) { return alCons([]any{alWrap((pos + 9)), 10, alSym("loc"), lo}, rel0) }; return rel0 }()
		return xaDwoParamDies(
			alTail(ps),
			tyMap,
			alWrap((pos + alLen(die))),
			elfRel,
			alTail(sr),
			alCons(die, acc),
			rel1,
		)
	}
}

// Local variable DIEs with `DW_FORM_strp`, optional `.debug_loc`, `.debug_str`, and `DW_TAG_lexical_block`
// `low_pc` relocations: returns `#(bytes st1 rels1)`.
func xaDwoVarDies(vs any, tyMap any, pos any, elfRel any, mrel1 any, st any, acc any, rel any) any {
	if (vs == nil) {
		return []any{xaDwJoin(reverse(acc)), st, rel}
	} else {
		v := alHead(vs)
		sr := xaDwStrtabAdd(alAt(v, 0), st)
		ty0 := alGet(tyMap, alAt(v, 3))
		ty := func() any { if numberp(ty0) { return ty0 }; return alGet(tyMap, "val") }()
		file := func() any { if (alAt(v, 1) > 0) { return alAt(v, 1) }; return 1 }()
		line := func() any { if (alAt(v, 2) > 0) { return alAt(v, 2) }; return 1 }()
		expr := alAt(v, 5)
		vdie := func() any {
			if stringp(expr) {
				return xaDwJoin(
					[]any{
						xaDwU8(9),
						xaDwU32(alHead(sr)),
						xaDwUleb(file),
						xaDwUleb(line),
						xaDwU32(ty),
						xaDwUleb(alLen(expr)),
						expr,
					},
				)
			} else {
				return xaDwJoin(
					[]any{
						xaDwU8(8),
						xaDwU32(alHead(sr)),
						xaDwUleb(file),
						xaDwUleb(line),
						xaDwU32(ty),
						xaDwU32(alAt(v, 4)),
					},
				)
			}
		}()
		blkP := alAnd((alLen(v) > 8), func() any { return alAt(v, 6) })
		vpos := func() any { if alTruthy(blkP) { return alWrap((pos + 13)) }; return pos }()
		die := func() any {
			if alTruthy(blkP) {
				return xaDwJoin(
					[]any{
						xaDwU8(13),
						xaDwU64(alAt(v, 7)),
						xaDwU32(alWrap((alAt(v, 8) - alAt(v, 7)))),
						vdie,
						xaDwU8(0),
					},
				)
			} else {
				return vdie
			}
		}()
		rel0 := func() any { if alTruthy(blkP) { return alCons(func() any { if (mrel1 == nil) { return []any{alWrap((pos + 1)), 1, alSym("text"), alAt(v, 7)} }; return alCons(alWrap((pos + 1)), mrel1) }(), rel) }; return rel }()
		rel1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((vpos + 1)), 10, alSym("str"), alHead(sr)}, rel0) }; return rel0 }()
		rel2 := func() any { if (alTruthy(elfRel) && (!stringp(expr))) { return alCons([]any{alWrap((vpos + alWrap((alLen(vdie) - 4)))), 10, alSym("loc"), alAt(v, 4)}, rel1) }; return rel1 }()
		return xaDwoVarDies(
			alTail(vs),
			tyMap,
			alWrap((pos + alLen(die))),
			elfRel,
			mrel1,
			alTail(sr),
			alCons(die, acc),
			rel2,
		)
	}
}

// Mutual helper for nested `DW_TAG_inlined_subroutine` DIEs with relocations (`mrel1` non-nil for Mach-O 64).
func xaDwoInlDiesKids(kids any, absMap any, pos any, mrel1 any, rel any) any {
	return xaDwoInlDies(kids, absMap, pos, mrel1, nil, rel)
}

// `DW_TAG_inlined_subroutine` DIEs with `DW_AT_low_pc` relocations (ELF64 when `mrel1` is nil, Mach-O 64 otherwise).
func xaDwoInlDies(nodes any, absMap any, pos any, mrel1 any, acc any, rel any) any {
	if (nodes == nil) {
		return alCons(xaDwJoin(reverse(acc)), rel)
	} else {
		nd := alHead(nodes)
		aoff := alGet(absMap, alAt(nd, 0))
		kids := alAt(nd, 5)
		cf := func() any { if (alAt(nd, 1) > 0) { return alAt(nd, 1) }; return 1 }()
		cl := func() any { if (alAt(nd, 2) > 0) { return alAt(nd, 2) }; return 1 }()
		lo := alAt(nd, 3)
		hi := alAt(nd, 4)
		if ((!numberp(aoff)) || (lo >= hi)) {
			return xaDwoInlDies(alTail(nodes), absMap, pos, mrel1, acc, rel)
		} else {
			head := xaDwJoin(
				[]any{
					xaDwU8(func() any { if (kids == nil) { return 11 }; return 12 }()),
					xaDwU32(aoff),
					xaDwU64(lo),
					xaDwU32(alWrap((hi - lo))),
					xaDwUleb(cf),
					xaDwUleb(cl),
				},
			)
			lp := alWrap((pos + 5))
			rel1 := alCons(func() any { if (mrel1 == nil) { return []any{lp, 1, alSym("text"), lo} }; return alCons(lp, mrel1) }(), rel)
			kr := func() any { if (kids == nil) { return alCons("", rel1) }; return xaDwoInlDiesKids(kids, absMap, alWrap((pos + alLen(head))), mrel1, rel1) }()
			die := func() any { if (kids == nil) { return head }; return xaDwJoin([]any{head, alHead(kr), xaDwU8(0)}) }()
			return xaDwoInlDies(
				alTail(nodes),
				absMap,
				alWrap((pos + alLen(die))),
				mrel1,
				alCons(die, acc),
				alTail(kr),
			)
		}
	}
}

// Subprogram DIEs of the records from DIE offset `pos` with optional children (`pm`, `vm`, `inlm`), threading
// `.debug_str` builder `st`: returns `#(bytes-list st1 rels1)`.
func xaDwoDies(fs any, pm any, vm any, inlm any, tyMap any, absMap any, pos any, mrel1 any, st any, parts any, rel any) any {
	if (fs == nil) {
		return []any{reverse(parts), st, rel}
	} else {
		f := alHead(fs)
		elfRel := (mrel1 == nil)
		hasLine := (alAt(f, 5) > 0)
		ps := func() any { if (alTruthy(hasLine) && mapp(pm)) { return alGet(pm, alAt(f, 0)) }; return nil }()
		vs := func() any { if (alTruthy(hasLine) && mapp(vm)) { return alGet(vm, alAt(f, 0)) }; return nil }()
		inls := func() any { if (alTruthy(hasLine) && mapp(inlm)) { return alGet(inlm, alAt(f, 0)) }; return nil }()
		lp := alWrap((5 + func() any { if alTruthy(hasLine) { return alWrap((alLen(xaDwUleb(alAt(f, 4))) + alLen(xaDwUleb(alAt(f, 5))))) }; return 0 }()))
		r0 := alCons(func() any { if alTruthy(elfRel) { return []any{alWrap((pos + lp)), 1, alSym("text"), alAt(f, 0)} }; return alCons(alWrap((pos + lp)), mrel1) }(), rel)
		if ((ps == nil) && (vs == nil) && (inls == nil)) {
			dr := xaDwSubprogramDie(f, st)
			die := alHead(dr)
			r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), xaDwoRd(die, 1, 4)}, r0) }; return r0 }()
			return xaDwoDies(
				alTail(fs),
				pm,
				vm,
				inlm,
				tyMap,
				absMap,
				alWrap((pos + alLen(die))),
				mrel1,
				alTail(dr),
				alCons(die, parts),
				r1,
			)
		} else {
			sr := xaDwStrtabAdd(alAt(f, 2), st)
			hdr := xaDwJoin(
				[]any{
					xaDwU8(4),
					xaDwU32(alHead(sr)),
					xaDwUleb(alAt(f, 4)),
					xaDwUleb(alAt(f, 5)),
					xaDwU64(alAt(f, 0)),
					xaDwU32(alWrap((alAt(f, 1) - alAt(f, 0)))),
					xaDwU8(1),
					xaDwU8(156),
				},
			)
			r1 := func() any { if alTruthy(elfRel) { return alCons([]any{alWrap((pos + 1)), 10, alSym("str"), alHead(sr)}, r0) }; return r0 }()
			p1 := alWrap((pos + alLen(hdr)))
			pr := func() any { if (ps == nil) { return []any{"", alTail(sr), r1} }; return xaDwoParamDies(ps, tyMap, p1, elfRel, alTail(sr), nil, r1) }()
			p2 := alWrap((p1 + alLen(alAt(pr, 0))))
			vs1 := func() any { if (vs == nil) { return nil }; return xaDwFilterVarBlocks(vs, xaDwInlRanges(inls, nil), nil) }()
			vr := func() any { if (vs1 == nil) { return []any{"", alAt(pr, 1), alAt(pr, 2)} }; return xaDwoVarDies(vs1, tyMap, p2, elfRel, mrel1, alAt(pr, 1), nil, alAt(pr, 2)) }()
			p3 := alWrap((p2 + alLen(alAt(vr, 0))))
			ir := func() any { if (inls == nil) { return alCons("", alAt(vr, 2)) }; return xaDwoInlDies(inls, absMap, p3, mrel1, nil, alAt(vr, 2)) }()
			die := xaDwJoin([]any{hdr, alAt(pr, 0), alAt(vr, 0), alHead(ir), xaDwU8(0)})
			return xaDwoDies(
				alTail(fs),
				pm,
				vm,
				inlm,
				tyMap,
				absMap,
				alWrap((pos + alLen(die))),
				mrel1,
				alAt(vr, 1),
				alCons(die, parts),
				alTail(ir),
			)
		}
	}
}

// One compile unit at `.debug_info` offset `base`, threading `.debug_str` builder `st`: returns `#(bytes st1 relocs)`,
// with relocations for the abbreviation offset, CU strings, CU base address, range list, line program, and optional
// params/locals/inlines/structs (`uext`).
func xaDwoCuInfo(fs any, name any, compDir any, rangesOff any, lineOff any, base any, uext any, st any) any {
	sp0 := xaDwStrtabAdd(xaDwProducer(), st)
	sp1 := xaDwStrtabAdd(name, alTail(sp0))
	sp2 := xaDwStrtabAdd(compDir, alTail(sp1))
	cuBase := alWrap((base + 11))
	lowpc := alWrap((cuBase + 15))
	cu := xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU32(alHead(sp0)),
			xaDwU16(xaDwLang()),
			xaDwU32(alHead(sp1)),
			xaDwU32(alHead(sp2)),
			xaDwU64(0),
			xaDwU32(rangesOff),
			xaDwU32(lineOff),
		},
	)
	pm := func() any { if vecp(uext) { return alAt(uext, 0) }; return nil }()
	vm := func() any { if vecp(uext) { return alAt(uext, 1) }; return nil }()
	inlm := func() any { if vecp(uext) { return alAt(uext, 2) }; return nil }()
	lmap := func() any { if vecp(uext) { return alAt(uext, 3) }; return nil }()
	structs := func() any { if (vecp(uext) && (alLen(uext) > 6)) { return alAt(uext, 6) }; return nil }()
	off0 := alWrap((cuBase + alLen(cu)))
	cuOff0 := alWrap((11 + alLen(cu)))
	needBt := ((!(structs == nil)) || (mapp(pm) && (alLen(pm) > 0)) || (mapp(vm) && (alLen(vm) > 0)))
	bt := func() any { if alTruthy(needBt) { return xaDwBaseTypesSt(cuOff0, off0, alTail(sp2), true, nil) }; return []any{"", map[any]any{}, alTail(sp2), nil} }()
	btLen := alLen(alAt(bt, 0))
	cuOff1 := alWrap((cuOff0 + btLen))
	off1 := alWrap((off0 + btLen))
	stTy := func() any { if (structs == nil) { return []any{"", alAt(bt, 1), alAt(bt, 2), alAt(bt, 3)} }; return xaDwStructTypesSt(structs, alAt(bt, 1), cuOff1, off1, 8, alAt(bt, 2), true, alAt(bt, 3), nil) }()
	stLen := alLen(alAt(stTy, 0))
	cuOff2 := alWrap((cuOff1 + stLen))
	off2 := alWrap((off1 + stLen))
	callees := func() any { if (mapp(inlm) && (alLen(inlm) > 0)) { return xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, map[any]any{}, nil) }; return nil }()
	ab := func() any {
		if (callees == nil) {
			return []any{"", map[any]any{}, alAt(stTy, 2), alAt(stTy, 3)}
		} else {
			return xaDwAbstractSubsSt(
				callees,
				lmap,
				cuOff2,
				off2,
				alAt(stTy, 2),
				true,
				alAt(stTy, 3),
				nil,
				map[any]any{},
			)
		}
	}()
	dies := xaDwoDies(
		fs,
		pm,
		vm,
		inlm,
		alAt(stTy, 1),
		alAt(ab, 1),
		alWrap((off2 + alLen(alAt(ab, 0)))),
		nil,
		alAt(ab, 2),
		nil,
		alAt(ab, 3),
	)
	body := xaDwJoin(alCons(cu, alCons(alAt(bt, 0), alCons(alAt(stTy, 0), alCons(alAt(ab, 0), append(alAt(dies, 0), []any{xaDwU8(0)}))))))
	hdr := xaDwJoin([]any{xaDwU16(4), xaDwU32(0), xaDwU8(8)})
	headRels := []any{
		[]any{alWrap((base + 6)), 10, alSym("abbrev"), 0},
		[]any{alWrap((cuBase + 1)), 10, alSym("str"), alHead(sp0)},
		[]any{alWrap((cuBase + 7)), 10, alSym("str"), alHead(sp1)},
		[]any{alWrap((cuBase + 11)), 10, alSym("str"), alHead(sp2)},
		[]any{lowpc, 1, alSym("text"), 0},
		[]any{alWrap((lowpc + 8)), 10, alSym("ranges"), rangesOff},
		[]any{alWrap((lowpc + 12)), 10, alSym("line"), lineOff},
	}
	return []any{
		xaDwJoin([]any{xaDwU32(alWrap((alLen(hdr) + alLen(body)))), hdr, body}),
		alAt(dies, 1),
		append(headRels, alAt(dies, 2)),
	}
}

// One compile unit at `.debug_info` offset `base` with optional parameter map `pm`.
func xaDwoCuInfoPm(fs any, name any, compDir any, rangesOff any, lineOff any, base any, pm any) any {
	r := xaDwoCuInfo(
		fs,
		name,
		compDir,
		rangesOff,
		lineOff,
		base,
		func() any { if (pm == nil) { return nil }; return []any{pm, nil, nil, nil, "", nil, nil} }(),
		xaDwStrtabNew(),
	)
	return alCons(alAt(r, 0), alAt(r, 2))
}

// Line-program rows with relocations: like `xa-dw-line-rows`, tracking byte position `pos` so every sequence
// start's address operand gets a `.text` relocation, and emitting statement rows `ss` when present.
func xaDwoLineRows(fs any, ss any, st any, pos any, acc any, rel any) any {
	if ((fs == nil) && (st == nil)) {
		return alCons(acc, rel)
	} else if ((fs == nil) ||
		(alAt(alHead(fs), 5) == 0) ||
		(pairp(st) && (!(nth(3, st) == alAt(alHead(fs), 0))))) {
		if (st == nil) {
			return xaDwoLineRows(alTail(fs), ss, nil, pos, acc, rel)
		} else {
			c := xaDwLineClose(st)
			return xaDwoLineRows(fs, ss, nil, alWrap((pos + alLen(c))), alCons(c, acc), rel)
		}
	} else {
		f := alHead(fs)
		row := xaDwLineRow(f, st)
		rel1 := func() any { if (st == nil) { return alCons([]any{alWrap((pos + 3)), 1, alSym("text"), alAt(f, 0)}, rel) }; return rel }()
		pos1 := alWrap((pos + alLen(row)))
		st1 := []any{alAt(f, 0), alAt(f, 4), alAt(f, 5), alAt(f, 1)}
		sr := func() any { if (ss == nil) { return []any{nil, st1, nil} }; return xaDwStmtRows(xaDwRowsFrom(ss, alWrap((alAt(f, 0) + 1))), alAt(f, 1), st1, nil) }()
		sbytes := func() any { if (nth(2, sr) == nil) { return "" }; return xaDwJoin(reverse(nth(2, sr))) }()
		return xaDwoLineRows(
			alTail(fs),
			alHead(sr),
			alHead(alTail(sr)),
			alWrap((pos1 + alLen(sbytes))),
			func() any { if (alLen(sbytes) > 0) { return alCons(sbytes, alCons(row, acc)) }; return alCons(row, acc) }(),
			rel1,
		)
	}
}

// One line program at `.debug_line` offset `base` (the `xa-dw-line` layout): `(bytes . relocs)`.
func xaDwoLine(fs any, paths any, ss any, base any) any {
	fixed := xaDwcBytes(reverse([]any{1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0}))
	hrest := alCat(fixed, xaDwLineFiles(paths, nil))
	rows := xaDwoLineRows(fs, ss, nil, alWrap((alWrap((base + 10)) + alLen(hrest))), nil, nil)
	prog := xaDwJoin(reverse(alHead(rows)))
	afterLen := xaDwJoin([]any{xaDwU16(4), xaDwU32(alLen(hrest)), hrest, prog})
	return alCons(alCat(xaDwU32(alLen(afterLen)), afterLen), alTail(rows))
}

// One `.debug_aranges` set at offset `base` for the CU at `.debug_info` offset `cu-off`: `(bytes . relocs)`.
func xaDwoAranges(runs any, cuOff any, base any) any {
	return alCons(xaDwAranges(runs, cuOff), alCons([]any{alWrap((base + 6)), 10, alSym("info"), cuOff}, xaDwoArangesRel(runs, alWrap((base + 16)), nil)))
}

// `.text` relocations of the aranges tuple addresses from offset `pos`.
func xaDwoArangesRel(runs any, pos any, acc any) any {
	if (runs == nil) {
		return acc
	} else {
		return xaDwoArangesRel(
			alTail(runs),
			alWrap((pos + 16)),
			alCons([]any{pos, 1, alSym("text"), alHead(alHead(runs))}, acc),
		)
	}
}

// Relocations of `.debug_frame` from the builder's `(field-offset . code-offset)` list: each FDE's CIE pointer
// (into `.debug_frame`) and initial location (into `.text`).
func xaDwoFrameRel(locs any, acc any) any {
	if (locs == nil) {
		return acc
	} else {
		l := alHead(locs)
		return xaDwoFrameRel(
			alTail(locs),
			alCons([]any{alWrap((alHead(l) - 4)), 10, alSym("frame"), 0}, alCons([]any{alHead(l), 1, alSym("text"), alTail(l)}, acc)),
		)
	}
}

// The DWARF sections of the program CU (`ufs`, `usrcs`, `comp-dir`) and the runtime CU (`rfs`, `rsrcs`,
// `rt-comp-dir`) with their relocations: `#(info info-rel line line-rel ranges aranges aranges-rel)`.
// Byte-string half of a `(bytes . relocs)` pair, narrowed for XAO1 unit compilation.
func xaDwoBytes(p any) any {
	s := alHead(p)
	if stringp(s) {
		return s
	} else {
		return ""
	}
}

func xaDwoDebugSections(ufs any, uss any, uext any, usrcs any, rfs any, rsrcs any, compDir any, rtCompDir any) any {
	l1 := xaDwoLine(ufs, usrcs, uss, 0)
	l1b := xaDwoBytes(l1)
	l2 := xaDwoLine(rfs, rsrcs, nil, alLen(l1b))
	uRuns := xaDwoRelRuns(ufs)
	rRuns := xaDwoRelRuns(rfs)
	rg1 := xaDwRanges(uRuns, nil)
	i1 := xaDwoCuInfo(
		ufs,
		func() any { if (usrcs == nil) { return "<unknown>" }; return alHead(usrcs) }(),
		compDir,
		0,
		0,
		0,
		uext,
		xaDwStrtabNew(),
	)
	i1b := alAt(i1, 0)
	i2 := xaDwoCuInfo(
		rfs,
		"<alien-runtime>",
		rtCompDir,
		alLen(rg1),
		alLen(l1b),
		alLen(i1b),
		nil,
		alAt(i1, 1),
	)
	irels := append(alAt(i1, 2), alAt(i2, 2))
	a1 := xaDwoAranges(xaDwRuns(ufs, 0, nil, nil), 0, 0)
	a1b := xaDwoBytes(a1)
	a2 := xaDwoAranges(xaDwRuns(rfs, 0, nil, nil), alLen(i1b), alLen(a1b))
	return []any{
		xaDwoZero(alCat(i1b, alAt(i2, 0)), irels),
		irels,
		xaDwoZero(alCat(l1b, xaDwoBytes(l2)), append(alTail(l1), alTail(l2))),
		append(alTail(l1), alTail(l2)),
		alCat(rg1, xaDwRanges(rRuns, nil)),
		xaDwoZero(alCat(a1b, xaDwoBytes(a2)), append(alTail(a1), alTail(a2))),
		append(alTail(a1), alTail(a2)),
		func() any { if vecp(uext) { return alAt(uext, 4) }; return "" }(),
		xaDwStrtabBytes(alAt(i2, 1)),
	}
}

// Bytes of `s` with every relocated field zeroed (8 bytes for R_X86_64_64, 4 for R_X86_64_32): the value lives in
// the RELA addend only, as assemblers write it, so linkers that add the field's contents to the addend agree with
// those that do not.
func xaDwoZero(s any, rels any) any {
	m := xaDwoFieldMap(rels, map[any]any{})
	return xaDwoZeroLoop(s, xaDwcIsort(mapKeys(m)), m, 0, nil)
}

// Offset -> field size map of relocations.
func xaDwoFieldMap(rels any, m any) any {
	if (rels == nil) {
		return m
	} else {
		return xaDwoFieldMap(
			alTail(rels),
			alPut(m, nth(0, alHead(rels)), func() any { if (nth(1, alHead(rels)) == 1) { return 8 }; return 4 }()),
		)
	}
}

// Copy `s` from `pos`, replacing the field at each ascending offset of `offs` with zeros.
func xaDwoZeroLoop(s any, offs any, m any, pos any, acc any) any {
	if (offs == nil) {
		return xaDwJoin(reverse(alCons(alSub(s, pos, alLen(s)), acc)))
	} else {
		o := alHead(offs)
		return xaDwoZeroLoop(
			s,
			alTail(offs),
			m,
			alWrap((o + alGet(m, o))),
			alCons(xaDwZeros(alGet(m, o)), alCons(alSub(s, pos, o), acc)),
		)
	}
}

// Range-list runs of the records: absolute `.text` offsets, which are relative to the CU base (`.text` + 0).
func xaDwoRelRuns(fs any) any {
	return xaDwRuns(fs, 0, nil, nil)
}

// New index of the object's symbol `i`.
func xaDwoSymIndex(i any) any {
	if (i < 1) {
		return i
	} else if (i < 4) {
		return alWrap((i + 1))
	} else {
		return alWrap((i + 8))
	}
}

// Symbol index of a relocation target key.
func xaDwoTargetSym(k any) any {
	if alEq(k, alSym("text")) {
		return 2
	} else if alEq(k, alSym("abbrev")) {
		return 5
	} else if alEq(k, alSym("info")) {
		return 6
	} else if alEq(k, alSym("line")) {
		return 7
	} else if alEq(k, alSym("ranges")) {
		return 8
	} else if alEq(k, alSym("frame")) {
		return 9
	} else if alEq(k, alSym("loc")) {
		return 10
	} else {
		return 11
	}
}

// `.rela` bytes of relocations `(offset type target addend)`, type 1 (64-bit absolute), 2 (32-bit PC-relative),
// or 10 (32-bit absolute), written as R_X86_64_64/PC32/32, or R_AARCH64_ABS64/PREL32/ABS32 (257/261/258) when `a64`.
func xaDwoRela(rels any, acc any, a64 any) any {
	if (rels == nil) {
		return xaDwJoin(reverse(acc))
	} else {
		r := alHead(rels)
		rt := nth(1, r)
		ty := func() any {
			if alTruthy(a64) {
				if (rt == 1) {
					return 257
				} else if (rt == 2) {
					return 261
				} else {
					return 258
				}
			} else {
				return rt
			}
		}()
		return xaDwoRela(
			alTail(rels),
			alCons(xaDwJoin([]any{xaDwU64(nth(0, r)), xaDwU32(ty), xaDwU32(xaDwoTargetSym(nth(2, r))), xaDwU64(nth(3, r))}), acc),
			a64,
		)
	}
}

// Existing `.rela` bytes with every symbol index renumbered by `xa-dwo-sym-index`.
func xaDwoShiftRela(r any, off any, acc any) any {
	if (alWrap((off + 24)) > alLen(r)) {
		return xaDwJoin(reverse(acc))
	} else {
		sym := xaDwoRd(r, alWrap((off + 12)), 4)
		return xaDwoShiftRela(
			r,
			alWrap((off + 24)),
			alCons(xaDwJoin(
				[]any{
					alSub(r, off, alWrap((off + 12))),
					xaDwU32(xaDwoSymIndex(sym)),
					alSub(r, alWrap((off + 16)), alWrap((off + 24))),
				},
			), acc),
		)
	}
}

// Source name for a local `xfn_*` function symbol (nil to keep the name): the record at its address when that
// record is user code.
func xaDwoNewName(s any, recs any) any {
	if (((alAt(s, 1) & 15) == 2) &&
		(alShr(alAt(s, 1), 4) == 0) &&
		alTruthy(xaDwPrefixP(alAt(s, 0), "xfn"))) {
		f := alGet(recs, alAt(s, 4))
		if (alTruthy(f) && alTruthy(alAt(f, 3))) {
			return alAt(f, 2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// New `.symtab` and `.strtab`: the null symbol, an STT_FILE symbol named `file`, the three section symbols, the
// seven debug section symbols (including `.debug_str`), then the object's other symbols (local `xfn_*` functions
// renamed). Names are appended to the original `.strtab`.
func xaDwoSymtab(st any, strs any, syms any, recs any, file any) any {
	sec := func(shndx any) any {
		return xaDwJoin([]any{xaDwU32(0), xaDwU8(3), xaDwU8(0), xaDwU16(shndx), xaDwU64(0), xaDwU64(0)})
	}
	fsym := xaDwJoin([]any{xaDwU32(alLen(strs)), xaDwU8(4), xaDwU8(0), xaDwU16(65521), xaDwU64(0), xaDwU64(0)})
	head := xaDwJoin(
		[]any{
			alSub(st, 0, 24),
			fsym,
			alSub(st, 24, 96),
			sec(10),
			sec(11),
			sec(13),
			sec(15),
			sec(18),
			sec(20),
			sec(21),
		},
	)
	spos := alWrap((alWrap((alLen(strs) + alLen(file))) + 1))
	rest := xaDwoSymtabRest(st, alTail(alTail(alTail(alTail(syms)))), 96, recs, spos, nil, nil)
	return alCons(alCat(head, alHead(rest)), xaDwJoin([]any{strs, xaDwCstr(file), alTail(rest)}))
}

// Copy symbol entries from offset `off`, renaming user functions with names appended at `.strtab` offset `spos`.
func xaDwoSymtabRest(st any, syms any, off any, recs any, spos any, parts any, names any) any {
	if (syms == nil) {
		return alCons(xaDwJoin(reverse(parts)), xaDwJoin(reverse(names)))
	} else {
		nn := xaDwoNewName(alHead(syms), recs)
		ent := alSub(st, off, alWrap((off + 24)))
		if (nn == nil) {
			return xaDwoSymtabRest(st, alTail(syms), alWrap((off + 24)), recs, spos, alCons(ent, parts), names)
		} else {
			return xaDwoSymtabRest(
				st,
				alTail(syms),
				alWrap((off + 24)),
				recs,
				alWrap((alWrap((spos + alLen(nn))) + 1)),
				alCons(alCat(xaDwU32(spos), alSub(ent, 4, 24)), parts),
				alCons(xaDwCstr(nn), names),
			)
		}
	}
}

// Address -> record map of the function records.
func xaDwoRecMap(fs any, m any) any {
	if (fs == nil) {
		return m
	} else {
		return xaDwoRecMap(alTail(fs), alPut(m, alAt(alHead(fs), 0), alHead(fs)))
	}
}

// The original section `h` (named `nm`) as a section record carrying data `d` (nil for SHT_NOBITS).
func xaDwoKeep(h any, nm any, d any) any {
	return xaDwSec(
		nm,
		alAt(h, 1),
		alAt(h, 2),
		alAt(h, 3),
		0,
		alAt(h, 5),
		alAt(h, 6),
		alAt(h, 7),
		alAt(h, 8),
		alAt(h, 9),
		d,
	)
}

// Section records of the rewritten object (`.shstrtab` data filled in by `xa-dwo-assemble`).
func xaDwoSections(b any, hs any, names any, dw any, frames any, frel any, eh any, ehrel any, symtab any, a64 any) any {
	h := func(i any) any {
		return nth(i, hs)
	}
	d := func(i any) any {
		return xaDwoSecData(b, nth(i, hs))
	}
	return xaBeLeafDropNils(
		[]any{
			xaDwSec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, nil),
			xaDwoKeep(h(1), ".text", d(1)),
			xaDwoKeep(h(2), ".data", d(2)),
			xaDwoKeep(h(3), ".bss", nil),
			xaDwoKeep(h(4), ".rela.text", xaDwoShiftRela(d(4), 0, nil)),
			xaDwoKeep(h(5), ".rela.data", xaDwoShiftRela(d(5), 0, nil)),
			xaDwSec(".symtab", 2, 0, 0, 0, 0, 7, alWrap((alAt(h(6), 7) + 8)), 8, 24, alHead(symtab)),
			xaDwSec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, alTail(symtab)),
			xaDwSec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, ""),
			xaDwoKeep(h(9), ".note.GNU-stack", ""),
			xaDwSec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xaDwAbbrev()),
			xaDwSec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 0)),
			xaDwSec(".rela.debug_info", 4, 64, 0, 0, 0, 6, 11, 8, 24, xaDwoRela(alAt(dw, 1), nil, a64)),
			xaDwSec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 2)),
			xaDwSec(".rela.debug_line", 4, 64, 0, 0, 0, 6, 13, 8, 24, xaDwoRela(alAt(dw, 3), nil, a64)),
			xaDwSec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 4)),
			xaDwSec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 5)),
			xaDwSec(".rela.debug_aranges", 4, 64, 0, 0, 0, 6, 16, 8, 24, xaDwoRela(alAt(dw, 6), nil, a64)),
			xaDwSec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, frames),
			xaDwSec(".rela.debug_frame", 4, 64, 0, 0, 0, 6, 18, 8, 24, xaDwoRela(frel, nil, a64)),
			xaDwSec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, alAt(dw, 7)),
			xaDwSec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, alAt(dw, 8)),
			xaDwSec(
				".eh_frame",
				func() any { if alTruthy(a64) { return 1 }; return 1879048193 }(),
				2,
				0,
				0,
				0,
				0,
				0,
				8,
				0,
				eh,
			),
			xaDwSec(".rela.eh_frame", 4, 64, 0, 0, 0, 6, 22, 8, 24, xaDwoRela(ehrel, nil, a64)),
			func() any { if (xaListLen(hs) == 11) { return xaDwoKeep(h(10), ".note.alien.leaf", d(10)) }; return nil }(),
		},
		nil,
	)
}

// Lay the sections out after the original ELF header `ehdr`, put `.bss` right after `.data`, append the section
// header table and point the header at it.
func xaDwoAssemble(ehdr any, secs0 any) any {
	names := xaDwShstrtab(secs0, 0, nil, nil)
	secs1 := xaDwoSetNth(secs0, 8, xaDwSetData(nth(8, secs0), alHead(names)), 0, nil)
	pl := xaDwPlace(secs1, 64, nil, nil)
	data := nth(2, alTail(pl))
	bss := nth(3, alTail(pl))
	secs2 := xaDwoSetNth(
		alTail(pl),
		3,
		xaDwSec(
			alAt(bss, 0),
			alAt(bss, 1),
			alAt(bss, 2),
			alAt(bss, 3),
			alWrap((alAt(data, 4) + alAt(data, 5))),
			alAt(bss, 5),
			alAt(bss, 6),
			alAt(bss, 7),
			alAt(bss, 8),
			alAt(bss, 9),
			nil,
		),
		0,
		nil,
	)
	endpos := alWrap((64 + alLen(alHead(pl))))
	pad := xaDwPad(endpos, 8)
	shoff := alWrap((endpos + alLen(pad)))
	return xaDwJoin(
		[]any{
			xaDwPatchEhdrN(ehdr, shoff, alLen(secs2), 8),
			alHead(pl),
			pad,
			xaDwShdrs(secs2, alTail(names), nil),
		},
	)
}

// List `xs` with element `n` replaced by `v`.
func xaDwoSetNth(xs any, n any, v any, i any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaDwoSetNth(
			alTail(xs),
			n,
			v,
			alWrap((i + 1)),
			alCons(func() any { if (i == n) { return v }; return alHead(xs) }(), acc),
		)
	}
}

// ELF header bytes with e_shoff, e_shnum and e_shstrndx replaced (e_shentsize kept).
func xaDwPatchEhdrN(h any, shoff any, shnum any, shstrndx any) any {
	return xaDwJoin([]any{alSub(h, 0, 40), xaDwU64(shoff), alSub(h, 48, 60), xaDwU16(shnum), xaDwU16(shstrndx)})
}

// Build `uext` (`#(pm vm inlm lmap loc-bytes loc-rels structs)`) and statement rows `uss` for an object when
// `extra` (`#(tbl dctx funs ftypes)`) is provided; returns `(uss . uext)`.
func xaDwoBuildExtra(ufs any, text any, sc any, extra any, a64 any, rel1 any, structs any) any {
	if (!vecp(extra)) {
		if (structs == nil) {
			return alCons(nil, nil)
		} else {
			return alCons(nil, []any{map[any]any{}, map[any]any{}, map[any]any{}, alAt(sc, 0), "", nil, structs})
		}
	} else {
		tbl := alAt(extra, 0)
		dctx := alAt(extra, 1)
		funs := alAt(extra, 2)
		ftypes := alAt(extra, 3)
		tsz := alLen(text)
		uss := func() any { if mapp(tbl) { return xaDwsLabelRows(tbl, 0, tsz) }; return nil }()
		inlMap := func() any { if (vecp(dctx) && (alLen(dctx) > 3) && vecp(alAt(dctx, 3))) { return alAt(alAt(dctx, 3), 1) }; return nil }()
		fnLocs := func() any { if (vecp(dctx) && (alLen(dctx) > 4)) { return alAt(dctx, 4) }; return nil }()
		vstarts := func() any { if mapp(tbl) { return xaDwsVarStarts(mapKeys(tbl), tbl, 0, tsz, map[any]any{}) }; return map[any]any{} }()
		jts := func() any { if mapp(tbl) { return xaDwlJtAddrs(mapKeys(tbl), tbl, 0, tsz, nil) }; return nil }()
		inlm := func() any { if mapp(tbl) { return xaDwsInlineSpans(tbl, inlMap, ufs, 0, tsz) }; return map[any]any{} }()
		va := xaDwlCuAll(
			ufs,
			funs,
			ftypes,
			text,
			0,
			fnLocs,
			vstarts,
			jts,
			a64,
			rel1,
			map[any]any{},
			map[any]any{},
			0,
			nil,
			nil,
		)
		return alCons(uss, []any{alAt(va, 0), alAt(va, 1), inlm, alAt(sc, 0), alAt(va, 2), alAt(va, 3), structs})
	}
}

// Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`,
// with optional in-memory `extra` (`#(tbl dctx funs ftypes)`) for statement lines, params, locals and inlined frames.
// !caps: (!fs-ro !try)
func xaDwarfObjAddExt(b any, dbg any, extra any) any {
	if ((alLen(b) >= 32) && (xaDwoRd(b, 0, 4) == 4277009103)) {
		return xaDwarfObjMachoAddExt(b, dbg, nil, extra)
	} else {
		shoff := xaDwoRd(b, 40, 8)
		hs := xaDwoShdrs(b, shoff, 0, xaDwoRd(b, 60, 2), nil)
		names := xaDwoSecNames(b, hs, alAt(nth(xaDwoRd(b, 62, 2), hs), 4), nil)
		if (!(alTruthy(xaDwoLayoutOkP(b, names)))) {
			panic("-g: debug info supports the x86-64/AArch64 ELF and Apple Mach-O 64 objects of the Alien object writer only")
		} else {
			return xaDwoAddChecked(b, hs, dbg, (xaDwoRd(b, 18, 2) == 183), extra)
		}
	}
}

// Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`.
// !caps: (!fs-ro !try)
func xaDwarfObjAdd(b any, dbg any) any {
	return xaDwarfObjAddExt(b, dbg, nil)
}

// `xa-dwarf-obj-add` once the layout is known (`a64` for an AArch64 object): function model, CFI, DWARF, symbol
// table and the rewritten object.
// !caps: (!fs-ro !try)
func xaDwoAddChecked(b any, hs any, dbg any, a64 any, extra any) any {
	text := xaDwoSecData(b, nth(1, hs))
	data := xaDwoSecData(b, nth(2, hs))
	st := xaDwoSecData(b, nth(6, hs))
	strs := xaDwoSecData(b, nth(7, hs))
	syms := xaDwoSyms(st, strs, 0, nil)
	lmap := xaDwoCodeLabels(syms, map[any]any{})
	usrcs := nth(1, dbg)
	rsrcs := nth(2, dbg)
	sc := xaDwScanSources(usrcs)
	ctx := []any{
		lmap,
		xaDwoFidNames(syms, data, map[any]any{}),
		xaDwLamOwners(xaDwoSymNames(syms, nil), map[any]any{}),
		alAt(sc, 0),
		alAt(sc, 1),
		xaDwScanRtSources(rsrcs, 1, map[any]any{}, a64),
		alWrap((alLen(rsrcs) + 1)),
	}
	fs := xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), alLen(text), ctx, nil), alAt(sc, 2))
	recs := xaBeLeafExtraRecs(extra)
	cf := xaBeLeafCfiFuncs(xaDwCfiFuncs(fs, 0, nil), recs, nil)
	fr := xaDwDebugFrame(text, 0, cf, a64)
	frel := xaDwoFrameRel(alAt(fr, 3), nil)
	eh := xaDwEhFrame(text, cf, a64)
	disp := xaDwDisplay(dbg)
	ufs := xaDwFilterUser(fs, true, nil)
	ex := xaDwoBuildExtra(ufs, text, sc, extra, a64, nil, xaDwScanStructs(usrcs))
	dw := xaDwoDebugSections(
		ufs,
		alHead(ex),
		alTail(ex),
		alAt(disp, 1),
		xaDwFilterUser(fs, nil, nil),
		append(alAt(disp, 3), []any{"<alien-runtime>"}),
		alAt(disp, 0),
		alAt(disp, 2),
	)
	return xaDwoAssemble(
		alSub(b, 0, 64),
		xaDwoSections(
			b,
			hs,
			nil,
			dw,
			xaDwoZero(alAt(fr, 0), frel),
			frel,
			alAt(eh, 0),
			alAt(eh, 3),
			xaDwoSymtab(
				st,
				strs,
				syms,
				xaDwoRecMap(fs, map[any]any{}),
				func() any { if (alAt(disp, 1) == nil) { return "<unknown>" }; return alHead(alAt(disp, 1)) }(),
			),
			a64,
		),
	)
}

// True when `b` has the exact 4-command ARM64 `MH_OBJECT` layout of `xa-obj-macho-emit`: 3 sections, or 4 when
// the Wave 4A-1 `__ALIEN,__leaf` metadata section follows `__bss` (`xa-dwo-m-leaf-d` gives the command shift).
func xaDwoMLayoutOkP(b any) any {
	d := xaDwoMLeafD(b)
	return ((alLen(b) >= alWrap((480 + d))) &&
		(xaDwoRd(b, 0, 4) == 4277009103) &&
		(xaDwoRd(b, 4, 4) == 16777228) &&
		(xaDwoRd(b, 12, 4) == 1) &&
		(xaDwoRd(b, 16, 4) == 4) &&
		(xaDwoRd(b, 20, 4) == alWrap((440 + d))) &&
		(xaDwoRd(b, 32, 4) == 25) &&
		(xaDwoRd(b, 36, 4) == alWrap((312 + d))) &&
		(xaDwoRd(b, 96, 4) == func() any { if (d == 0) { return 3 }; return 4 }()) &&
		(xaDwoRd(b, alWrap((344 + d)), 4) == 50) &&
		(xaDwoRd(b, alWrap((368 + d)), 4) == 2) &&
		(xaDwoRd(b, alWrap((392 + d)), 4) == 11))
}

// Load-command shift of a writer object: 80 when its segment holds the fourth section `__ALIEN,__leaf` (no
// relocations, `S_ATTR_DEBUG`), else 0.
func xaDwoMLeafD(b any) any {
	if ((alLen(b) >= 560) &&
		(xaDwoRd(b, 96, 4) == 4) &&
		alEqual(alSub(b, 344, 360), xaDwoMName16("__leaf")) &&
		alEqual(alSub(b, 360, 376), xaDwoMName16("__ALIEN")) &&
		(xaDwoRd(b, 404, 4) == 0) &&
		(xaDwoRd(b, 408, 4) == 33554432)) {
		return 80
	} else {
		return 0
	}
}

// 16-byte NUL-padded Mach-O section or segment name field of s.
func xaDwoMName16(s any) any {
	return xaMachoBlistStrLoop(reverse(xaMachoPushFixedStr(s, 16, nil)), nil, 0, nil)
}

// Parse `n` `nlist_64` records starting at `off` in `b`, resolving names through `strtab`, into a list of
// `#(name n_type n_sect n_desc n_value)` records.
func xaDwoMNlists(b any, off any, i any, n any, strtab any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		p := alWrap((off + alWrap((i * 16))))
		strx := xaDwoRd(b, p, 4)
		nm := func() any { if (strx < alLen(strtab)) { return xaDwoCstrAt(strtab, strx) }; return "" }()
		return xaDwoMNlists(
			b,
			off,
			alWrap((i + 1)),
			n,
			strtab,
			alCons([]any{
				nm,
				alAt(b, alWrap((p + 4))),
				alAt(b, alWrap((p + 5))),
				xaDwoRd(b, alWrap((p + 6)), 2),
				xaDwoRd(b, alWrap((p + 8)), 8),
			}, acc),
		)
	}
}

// Pack `r_word1` of a section-relative `ARM64_RELOC_UNSIGNED` (type 0, length 3 = 8-byte, extern = 0, pcrel = 0)
// targeting 1-based section ordinal `sect-ord` (1 = `__TEXT,__text`), matching `llvm-mc`.
func xaDwoMRel1(sectOrd any) any {
	return ((sectOrd & 16777215) | 100663296)
}

// Build `lmap` (`offset -> label-list`), `fidn` (`fid -> source-name`) and `all-names` from ObjBundle `locals`/`globals`.
func xaDwoMBundleSyms(defs any, data any, lmap any, fidn any, names any) any {
	if (defs == nil) {
		return []any{lmap, fidn, names}
	} else {
		d := alHead(defs)
		nm := xaObjSymName(d)
		sec := xaObjSymSec(d)
		off := xaObjSymOff(d)
		lmap1 := func() any { if (alEq(sec, alSym("text")) && alTruthy(xaDwFnLabelP(nm))) { return alPut(lmap, off, alCons(nm, alGet(lmap, off))) }; return lmap }()
		fid := func() any { if (alEq(sec, alSym("data")) && alTruthy(xaDwPrefixP(nm, "xen_"))) { return xaDwDigits(nm, 4) }; return nil }()
		fidn1 := func() any { if (alTruthy(fid) && (off < alLen(data))) { return alPut(fidn, fid, xaDwoCstrAt(data, off)) }; return fidn }()
		return xaDwoMBundleSyms(alTail(defs), data, lmap1, fidn1, alCons(nm, names))
	}
}

// Build fallback `lmap` from Mach-O `LC_SYMTAB` `__text` symbols when called without ObjBundle metadata.
func xaDwoMSymtabLmap(syms any, m any) any {
	if (syms == nil) {
		return m
	} else {
		s := alHead(syms)
		nm0 := alAt(s, 0)
		nty := alAt(s, 1)
		nm := func() any { if (((nty & 1) == 1) && (alLen(nm0) > 1) && (alAt(nm0, 0) == 95)) { return alSub(nm0, 1, alLen(nm0)) }; return nm0 }()
		return xaDwoMSymtabLmap(
			alTail(syms),
			func() any { if ((alAt(s, 2) == 1) && ((nty & 14) == 14) && alTruthy(xaDwFnLabelP(nm))) { return alPut(m, alAt(s, 4), alCons(nm, alGet(m, alAt(s, 4)))) }; return m }(),
		)
	}
}

// One Mach-O compile unit at `__debug_info` offset `base`, threading `.debug_str` builder `st`: returns
// `#(bytes st1 relocs)`. Cross-section offsets are in-place; CU `DW_AT_low_pc` is unrelocated 0.
func xaDwoMCuInfo(fs any, name any, compDir any, rangesOff any, lineOff any, base any, rel1 any, uext any, st any) any {
	sp0 := xaDwStrtabAdd(xaDwProducer(), st)
	sp1 := xaDwStrtabAdd(name, alTail(sp0))
	sp2 := xaDwStrtabAdd(compDir, alTail(sp1))
	cu := xaDwJoin(
		[]any{
			xaDwU8(1),
			xaDwU32(alHead(sp0)),
			xaDwU16(xaDwLang()),
			xaDwU32(alHead(sp1)),
			xaDwU32(alHead(sp2)),
			xaDwU64(0),
			xaDwU32(rangesOff),
			xaDwU32(lineOff),
		},
	)
	pm := func() any { if vecp(uext) { return alAt(uext, 0) }; return nil }()
	vm := func() any { if vecp(uext) { return alAt(uext, 1) }; return nil }()
	inlm := func() any { if vecp(uext) { return alAt(uext, 2) }; return nil }()
	lmap := func() any { if vecp(uext) { return alAt(uext, 3) }; return nil }()
	structs := func() any { if (vecp(uext) && (alLen(uext) > 6)) { return alAt(uext, 6) }; return nil }()
	cuOff0 := alWrap((11 + alLen(cu)))
	needBt := ((!(structs == nil)) || (mapp(pm) && (alLen(pm) > 0)) || (mapp(vm) && (alLen(vm) > 0)))
	bt := func() any { if alTruthy(needBt) { return xaDwBaseTypesSt(cuOff0, 0, alTail(sp2), nil, nil) }; return []any{"", map[any]any{}, alTail(sp2), nil} }()
	cuOff1 := alWrap((cuOff0 + alLen(alAt(bt, 0))))
	stTy := func() any { if (structs == nil) { return []any{"", alAt(bt, 1), alAt(bt, 2), nil} }; return xaDwStructTypesSt(structs, alAt(bt, 1), cuOff1, 0, 8, alAt(bt, 2), nil, nil, nil) }()
	cuOff2 := alWrap((cuOff1 + alLen(alAt(stTy, 0))))
	callees := func() any { if (mapp(inlm) && (alLen(inlm) > 0)) { return xaDwAllInlCallees(xaDwcIsort(mapKeys(inlm)), inlm, map[any]any{}, nil) }; return nil }()
	ab := func() any { if (callees == nil) { return []any{"", map[any]any{}, alAt(stTy, 2), nil} }; return xaDwAbstractSubsSt(callees, lmap, cuOff2, 0, alAt(stTy, 2), nil, nil, nil, map[any]any{}) }()
	dies := xaDwoDies(
		fs,
		pm,
		vm,
		inlm,
		alAt(stTy, 1),
		alAt(ab, 1),
		alWrap((base + alWrap((cuOff2 + alLen(alAt(ab, 0)))))),
		rel1,
		alAt(ab, 2),
		nil,
		nil,
	)
	body := xaDwJoin(alCons(cu, alCons(alAt(bt, 0), alCons(alAt(stTy, 0), alCons(alAt(ab, 0), append(alAt(dies, 0), []any{xaDwU8(0)}))))))
	hdr := xaDwJoin([]any{xaDwU16(4), xaDwU32(0), xaDwU8(8)})
	return []any{
		xaDwJoin([]any{xaDwU32(alWrap((alLen(hdr) + alLen(body)))), hdr, body}),
		alAt(dies, 1),
		alAt(dies, 2),
	}
}

// Mach-O line-program rows with section-relative `ARM64_RELOC_UNSIGNED` (`rel1`) and optional statement rows `ss`.
func xaDwoMLineRows(fs any, ss any, st any, pos any, rel1 any, acc any, rel any) any {
	if ((fs == nil) && (st == nil)) {
		return alCons(acc, rel)
	} else if ((fs == nil) ||
		(alAt(alHead(fs), 5) == 0) ||
		(pairp(st) && (!(nth(3, st) == alAt(alHead(fs), 0))))) {
		if (st == nil) {
			return xaDwoMLineRows(alTail(fs), ss, nil, pos, rel1, acc, rel)
		} else {
			c := xaDwLineClose(st)
			return xaDwoMLineRows(fs, ss, nil, alWrap((pos + alLen(c))), rel1, alCons(c, acc), rel)
		}
	} else {
		f := alHead(fs)
		row := xaDwLineRow(f, st)
		rel2 := func() any { if (st == nil) { return alCons(alCons(alWrap((pos + 3)), rel1), rel) }; return rel }()
		pos1 := alWrap((pos + alLen(row)))
		st1 := []any{alAt(f, 0), alAt(f, 4), alAt(f, 5), alAt(f, 1)}
		sr := func() any { if (ss == nil) { return []any{nil, st1, nil} }; return xaDwStmtRows(xaDwRowsFrom(ss, alWrap((alAt(f, 0) + 1))), alAt(f, 1), st1, nil) }()
		sbytes := func() any { if (nth(2, sr) == nil) { return "" }; return xaDwJoin(reverse(nth(2, sr))) }()
		return xaDwoMLineRows(
			alTail(fs),
			alHead(sr),
			alHead(alTail(sr)),
			alWrap((pos1 + alLen(sbytes))),
			rel1,
			func() any { if (alLen(sbytes) > 0) { return alCons(sbytes, alCons(row, acc)) }; return alCons(row, acc) }(),
			rel2,
		)
	}
}

// One Mach-O line program at `__debug_line` offset `base`: `(bytes . relocs)`.
func xaDwoMLine(fs any, paths any, ss any, base any, rel1 any) any {
	fixed := xaDwcBytes(reverse([]any{1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0}))
	hrest := alCat(fixed, xaDwLineFiles(paths, nil))
	rows := xaDwoMLineRows(fs, ss, nil, alWrap((alWrap((base + 10)) + alLen(hrest))), rel1, nil, nil)
	prog := xaDwJoin(reverse(alHead(rows)))
	afterLen := xaDwJoin([]any{xaDwU16(4), xaDwU32(alLen(hrest)), hrest, prog})
	return alCons(alCat(xaDwU32(alLen(afterLen)), afterLen), alTail(rows))
}

// One Mach-O `__debug_ranges` list from offset `pos`: `(bytes . relocs)`, with `ARM64_RELOC_UNSIGNED` on every entry.
func xaDwoMRanges(runs any, pos any, rel1 any, acc any, rel any) any {
	if (runs == nil) {
		return alCons(xaDwJoin(reverse(alCons(xaDwU64(0), alCons(xaDwU64(0), acc)))), rel)
	} else {
		r := alHead(runs)
		return xaDwoMRanges(
			alTail(runs),
			alWrap((pos + 16)),
			rel1,
			alCons(xaDwU64(alTail(r)), alCons(xaDwU64(alHead(r)), acc)),
			alCons(alCons(alWrap((pos + 8)), rel1), alCons(alCons(pos, rel1), rel)),
		)
	}
}

// One Mach-O `__debug_aranges` set at offset `base` for CU at `cu-off`: `(bytes . relocs)`.
func xaDwoMAranges(runs any, cuOff any, base any, rel1 any) any {
	tr := xaDwoMArangesTuples(runs, alWrap((base + 16)), rel1, nil, nil)
	body := xaDwJoin(
		[]any{
			xaDwU16(2),
			xaDwU32(cuOff),
			xaDwU8(8),
			xaDwU8(0),
			xaDwU32(0),
			alHead(tr),
			xaDwU64(0),
			xaDwU64(0),
		},
	)
	return alCons(alCat(xaDwU32(alLen(body)), body), alTail(tr))
}

// Mach-O aranges `(addr, len)` tuple bytes and `ARM64_RELOC_UNSIGNED` relocations from offset `pos`.
func xaDwoMArangesTuples(runs any, pos any, rel1 any, acc any, rel any) any {
	if (runs == nil) {
		return alCons(xaDwJoin(reverse(acc)), rel)
	} else {
		r := alHead(runs)
		return xaDwoMArangesTuples(
			alTail(runs),
			alWrap((pos + 16)),
			rel1,
			alCons(alCat(xaDwU64(alHead(r)), xaDwU64(alWrap((alTail(r) - alHead(r))))), acc),
			alCons(alCons(pos, rel1), rel),
		)
	}
}

// Collect Mach-O `ARM64_RELOC_UNSIGNED` relocation pairs for FDE initial locations (addresses already in place).
func xaDwoMFrameRels(locs any, rel1 any, acc any) any {
	if (locs == nil) {
		return acc
	} else {
		return xaDwoMFrameRels(alTail(locs), rel1, alCons(alCons(alHead(alHead(locs)), rel1), acc))
	}
}

// Build all Mach-O `__DWARF` sections and their `ARM64_RELOC_UNSIGNED` relocation lists:
// `#(info info-rel line line-rel ranges ranges-rel aranges aranges-rel loc loc-rel str)`.
func xaDwoMDebugSections(ufs any, uss any, uext any, usrcs any, rfs any, rsrcs any, compDir any, rtCompDir any, rel1 any) any {
	l1 := xaDwoMLine(ufs, usrcs, uss, 0, rel1)
	l1b := xaDwoBytes(l1)
	l2 := xaDwoMLine(rfs, rsrcs, nil, alLen(l1b), rel1)
	uRuns := xaDwRuns(ufs, 0, nil, nil)
	rRuns := xaDwRuns(rfs, 0, nil, nil)
	rg1 := xaDwoMRanges(uRuns, 0, rel1, nil, nil)
	rg1b := xaDwoBytes(rg1)
	rg2 := xaDwoMRanges(rRuns, alLen(rg1b), rel1, nil, nil)
	i1 := xaDwoMCuInfo(
		ufs,
		func() any { if (usrcs == nil) { return "<unknown>" }; return alHead(usrcs) }(),
		compDir,
		0,
		0,
		0,
		rel1,
		uext,
		xaDwStrtabNew(),
	)
	i1b := alAt(i1, 0)
	i2 := xaDwoMCuInfo(
		rfs,
		"<alien-runtime>",
		rtCompDir,
		alLen(rg1b),
		alLen(l1b),
		alLen(i1b),
		rel1,
		nil,
		alAt(i1, 1),
	)
	a1 := xaDwoMAranges(uRuns, 0, 0, rel1)
	a1b := xaDwoBytes(a1)
	a2 := xaDwoMAranges(rRuns, alLen(i1b), alLen(a1b), rel1)
	return []any{
		alCat(i1b, alAt(i2, 0)),
		append(alAt(i1, 2), alAt(i2, 2)),
		alCat(l1b, xaDwoBytes(l2)),
		append(alTail(l1), alTail(l2)),
		alCat(rg1b, xaDwoBytes(rg2)),
		append(alTail(rg1), alTail(rg2)),
		alCat(a1b, xaDwoBytes(a2)),
		append(alTail(a1), alTail(a2)),
		func() any { if vecp(uext) { return alAt(uext, 4) }; return "" }(),
		func() any { if vecp(uext) { return alAt(uext, 5) }; return nil }(),
		xaDwStrtabBytes(alAt(i2, 1)),
	}
}

// Collect the set of all existing symbol names in parsed `syms` to prevent rename collisions.
func xaDwoMSymNameSet(syms any, m any) any {
	if (syms == nil) {
		return m
	} else {
		return xaDwoMSymNameSet(alTail(syms), alPut(m, alAt(alHead(syms), 0), true))
	}
}

// Map local symbol index -> `"_<source-name>"` for local `xfn_*` user functions, skipping any candidate name that
// collides with an existing symbol (such as `_main`, `export-c` globals, libc undefs, or an earlier rename).
func xaDwoMRenameMap(locals any, syms any, nAnc any, i any, recs any, used any, m any) any {
	if ((locals == nil) || (syms == nil)) {
		return m
	} else {
		d := alHead(locals)
		s := alHead(syms)
		nm := xaObjSymName(d)
		off := xaObjSymOff(d)
		f := func() any {
			if (alEq(xaObjSymSec(d), alSym("text")) &&
				(alAt(s, 2) == 1) &&
				(alAt(s, 4) == off) &&
				alTruthy(xaDwPrefixP(nm, "xfn"))) {
				return alGet(recs, off)
			} else {
				return nil
			}
		}()
		cand := func() any { if (alTruthy(f) && alEq(alAt(f, 3), true)) { return alCat("_", alAt(f, 2)) }; return nil }()
		ok := ((!(cand == nil)) && (!(alHas(used, cand))))
		return xaDwoMRenameMap(
			alTail(locals),
			alTail(syms),
			nAnc,
			alWrap((i + 1)),
			recs,
			func() any { if alTruthy(ok) { return alPut(used, cand, true) }; return used }(),
			func() any { if alTruthy(ok) { return alPut(m, alWrap((nAnc + i)), cand) }; return m }(),
		)
	}
}

// Shift `n_value` of every defined `__DATA,__bss` (`n_sect == 3`, `N_SECT`, non-STAB) symbol by `delta`.
func xaDwoMShiftBssSyms(symList any, delta any, acc any) any {
	if (delta == 0) {
		return symList
	} else if (symList == nil) {
		return reverse(acc)
	} else {
		s := alHead(symList)
		nty := nth(1, s)
		nsec := nth(2, s)
		inBss := (((nty & 224) == 0) && ((nty & 14) == 14) && (nsec == 3))
		return xaDwoMShiftBssSyms(
			alTail(symList),
			delta,
			alCons(func() any { if alTruthy(inBss) { return []any{nth(0, s), nty, nsec, nth(3, s), alWrap((nth(4, s) + delta))} }; return s }(), acc),
		)
	}
}

// Drop the first `k` elements of list `xs`.
func xaDwoMDrop(xs any, k any) any {
	if ((k <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaDwoMDrop(alTail(xs), alWrap((k - 1)))
	}
}

// Convert parsed `#(name n_type n_sect n_desc n_value)` records to `(name n_type n_sect n_desc n_value)` for
// `xa-macho-build-strtab`, applying local symbol renames from `rmap` without changing any index.
func xaDwoMSymsToList(syms any, i any, rmap any, acc any) any {
	if (syms == nil) {
		return reverse(acc)
	} else {
		s := alHead(syms)
		rn := alGet(rmap, i)
		nm := func() any { if (rn == nil) { return alAt(s, 0) }; return rn }()
		return xaDwoMSymsToList(
			alTail(syms),
			alWrap((i + 1)),
			rmap,
			alCons([]any{nm, alAt(s, 1), alAt(s, 2), alAt(s, 3), alAt(s, 4)}, acc),
		)
	}
}

// Sort and serialize a Mach-O relocation list `(r_address . r_word1)` into `(count . flat-bytes)`.
func xaDwoMEncRel(rels any) any {
	sorted := xaMachoSortRelocsDesc(rels)
	return alCons(xaListLen(sorted), xaMachoRelocsStrLoop(sorted, nil, 0, nil))
}

// Emit the Mach-O 64 header and load commands (`LC_SEGMENT_64` with 11 sections, or 12 with `__ALIEN,__leaf`,
// `LC_BUILD_VERSION`, `LC_SYMTAB`, `LC_DYSYMTAB`, 8-byte pad): `hsz` bytes, 1120 or 1200.
func xaDwoMHeader(mhFlags any, lcBver any, lcDysym any, vmsize any, filesize any, sects any, symOff any, nsyms any, strOff any, strSz any, hsz any) any {
	a0 := func() any {
		__th_1 := nil
		__th_2 := xaMachoPushU32(4277009103, __th_1)
		__th_3 := xaMachoPushU32(16777228, __th_2)
		__th_4 := xaMachoPushU32(0, __th_3)
		__th_5 := xaMachoPushU32(1, __th_4)
		__th_6 := xaMachoPushU32(4, __th_5)
		__th_7 := xaMachoPushU32(alWrap((hsz - 40)), __th_6)
		__th_8 := xaMachoPushU32(mhFlags, __th_7)
		return xaMachoPushU32(0, __th_8)
	}()
	a1 := func() any {
		__th_1 := a0
		__th_2 := xaMachoPushU32(25, __th_1)
		__th_3 := xaMachoPushU32(alWrap((hsz - 168)), __th_2)
		__th_4 := xaMachoPushFixedStr("", 16, __th_3)
		__th_5 := xaMachoPushU64(0, __th_4)
		__th_6 := xaMachoPushU64(vmsize, __th_5)
		__th_7 := xaMachoPushU64(hsz, __th_6)
		__th_8 := xaMachoPushU64(filesize, __th_7)
		__th_9 := xaMachoPushU32(7, __th_8)
		__th_10 := xaMachoPushU32(7, __th_9)
		__th_11 := xaMachoPushU32(alDiv(alWrap((hsz - 240)), 80), __th_10)
		return xaMachoPushU32(0, __th_11)
	}()
	a2 := xaDwoMPushSects(sects, a1)
	head := xaMachoBlistStrLoop(reverse(a2), nil, 0, nil)
	symcmd := xaMachoBlistStrLoop(
		reverse(
			func() any {
				__th_1 := nil
				__th_2 := xaMachoPushU32(2, __th_1)
				__th_3 := xaMachoPushU32(24, __th_2)
				__th_4 := xaMachoPushU32(symOff, __th_3)
				__th_5 := xaMachoPushU32(nsyms, __th_4)
				__th_6 := xaMachoPushU32(strOff, __th_5)
				return xaMachoPushU32(strSz, __th_6)
			}(),
		),
		nil,
		0,
		nil,
	)
	return bytesConcat([]any{head, lcBver, symcmd, lcDysym, xaDwZeros(8)})
}

// Push a list of 11 (or 12) section descriptors `#(sect seg addr sz off align reloff nreloc flags)` onto byte accumulator `acc`.
func xaDwoMPushSects(sects any, acc any) any {
	if (sects == nil) {
		return acc
	} else {
		s := alHead(sects)
		return xaDwoMPushSects(
			alTail(sects),
			xaMachoPushSect64(
				alAt(s, 0),
				alAt(s, 1),
				alAt(s, 2),
				alAt(s, 3),
				alAt(s, 4),
				alAt(s, 5),
				alAt(s, 6),
				alAt(s, 7),
				alAt(s, 8),
				acc,
			),
		)
	}
}

// Assemble the rewritten Mach-O 64 object with untouched `__text`/`__data` bytes, 8 `__DWARF` sections (including
// `__debug_str`), relocations, renamed `LC_SYMTAB` and `strtab`. `orig` carries `#(mh-flags lc-bver lc-dysym text
// data bss-addr bss-sz text-pad data-addr trel-n trel-bytes drel-n drel-bytes leaf)` and `dw` carries the 8 DWARF
// blobs + 6 encoded reloc pairs. A non-nil `leaf` (the `__ALIEN,__leaf` payload) is copied verbatim as the fourth
// section, its bytes after `__debug_str`, with `__bss` (zerofill) still last in the address space.
func xaDwoMAssemble(orig any, dw any, symList any) any {
	leaf := alAt(orig, 13)
	hsz := func() any { if (leaf == nil) { return 1120 }; return 1200 }()
	lsz := func() any { if (leaf == nil) { return 0 }; return alLen(leaf) }()
	text := alAt(orig, 3)
	data := alAt(orig, 4)
	textSz := alLen(text)
	dataSz := alLen(data)
	dataAddr := alAt(orig, 8)
	textPad := alAt(orig, 7)
	dataOff := alWrap((hsz + dataAddr))
	bssAddr := alAt(orig, 5)
	bssSz := alAt(orig, 6)
	ab := alAt(dw, 0)
	inf := alAt(dw, 1)
	ln := alAt(dw, 2)
	rg := alAt(dw, 3)
	ar := alAt(dw, 4)
	fr := alAt(dw, 5)
	lc := alAt(dw, 6)
	dstr := alAt(dw, 13)
	afterData := alWrap((dataOff + dataSz))
	d0Off := xaMachoAlignUp(afterData, 8)
	d0Pad := alWrap((d0Off - afterData))
	d0Addr := alWrap((d0Off - hsz))
	abOff := d0Off
	abAddr := d0Addr
	inOff := alWrap((abOff + alLen(ab)))
	inAddr := alWrap((abAddr + alLen(ab)))
	lnOff := alWrap((inOff + alLen(inf)))
	lnAddr := alWrap((inAddr + alLen(inf)))
	rgOff := alWrap((lnOff + alLen(ln)))
	rgAddr := alWrap((lnAddr + alLen(ln)))
	arOff := alWrap((rgOff + alLen(rg)))
	arAddr := alWrap((rgAddr + alLen(rg)))
	arEndOff := alWrap((arOff + alLen(ar)))
	arEndAddr := alWrap((arAddr + alLen(ar)))
	frOff := xaMachoAlignUp(arEndOff, 8)
	frPad := alWrap((frOff - arEndOff))
	frAddr := xaMachoAlignUp(arEndAddr, 8)
	lcOff := alWrap((frOff + alLen(fr)))
	lcAddr := alWrap((frAddr + alLen(fr)))
	dsOff := alWrap((lcOff + alLen(lc)))
	dsAddr := alWrap((lcAddr + alLen(lc)))
	dsEnd0 := alWrap((dsOff + alLen(dstr)))
	lfOff := xaMachoAlignUp(dsEnd0, 4)
	lfPad := func() any { if (leaf == nil) { return 0 }; return alWrap((lfOff - dsEnd0)) }()
	lfAddr := alWrap((lfOff - hsz))
	dsEndOff := alWrap((alWrap((dsEnd0 + lfPad)) + lsz))
	newBssAddr := xaMachoAlignUp(alWrap((dsEndOff - hsz)), 16)
	vmsize := alWrap((newBssAddr + bssSz))
	filesize := alWrap((dsEndOff - hsz))
	rel0 := xaMachoAlignUp(dsEndOff, 8)
	rel0Pad := alWrap((rel0 - dsEndOff))
	tn := alAt(orig, 9)
	tb := alAt(orig, 10)
	dn := alAt(orig, 11)
	db := alAt(orig, 12)
	inR := alAt(dw, 7)
	lnR := alAt(dw, 8)
	rgR := alAt(dw, 9)
	arR := alAt(dw, 10)
	frR := alAt(dw, 11)
	lcR := alAt(dw, 12)
	trelOff := func() any { if (tn > 0) { return rel0 }; return 0 }()
	p1 := alWrap((rel0 + alLen(tb)))
	drelOff := func() any { if (dn > 0) { return p1 }; return 0 }()
	p2 := alWrap((p1 + alLen(db)))
	irelOff := func() any { if (alHead(inR) > 0) { return p2 }; return 0 }()
	p3 := alWrap((p2 + alLen(alTail(inR))))
	lrelOff := func() any { if (alHead(lnR) > 0) { return p3 }; return 0 }()
	p4 := alWrap((p3 + alLen(alTail(lnR))))
	rgrelOff := func() any { if (alHead(rgR) > 0) { return p4 }; return 0 }()
	p5 := alWrap((p4 + alLen(alTail(rgR))))
	arelOff := func() any { if (alHead(arR) > 0) { return p5 }; return 0 }()
	p6 := alWrap((p5 + alLen(alTail(arR))))
	frelOff := func() any { if (alHead(frR) > 0) { return p6 }; return 0 }()
	p7 := alWrap((p6 + alLen(alTail(frR))))
	lcrelOff := func() any { if (alHead(lcR) > 0) { return p7 }; return 0 }()
	p8 := alWrap((p7 + alLen(alTail(lcR))))
	symOff := xaMachoAlignUp(p8, 8)
	symPad := alWrap((symOff - p8))
	symList2 := xaDwoMShiftBssSyms(symList, alWrap((newBssAddr - bssAddr)), nil)
	nsyms := xaListLen(symList2)
	strOff := alWrap((symOff + alWrap((nsyms * 16))))
	stRes := xaMachoBuildStrtab(symList2, 1, []any{bytesByte(0)}, nil)
	sects := []any{
		[]any{"__text", "__TEXT", 0, textSz, hsz, 4, trelOff, tn, 2147484672},
		[]any{"__data", "__DATA", dataAddr, dataSz, dataOff, 4, drelOff, dn, 0},
		[]any{"__bss", "__DATA", newBssAddr, bssSz, 0, 4, 0, 0, 1},
		func() any { if (leaf == nil) { return nil }; return []any{"__leaf", "__ALIEN", lfAddr, lsz, lfOff, 2, 0, 0, 33554432} }(),
		[]any{"__debug_abbrev", "__DWARF", abAddr, alLen(ab), abOff, 0, 0, 0, 33554432},
		[]any{"__debug_info", "__DWARF", inAddr, alLen(inf), inOff, 0, irelOff, alHead(inR), 33554432},
		[]any{"__debug_line", "__DWARF", lnAddr, alLen(ln), lnOff, 0, lrelOff, alHead(lnR), 33554432},
		[]any{"__debug_ranges", "__DWARF", rgAddr, alLen(rg), rgOff, 0, rgrelOff, alHead(rgR), 33554432},
		[]any{"__debug_aranges", "__DWARF", arAddr, alLen(ar), arOff, 0, arelOff, alHead(arR), 33554432},
		[]any{"__debug_frame", "__DWARF", frAddr, alLen(fr), frOff, 3, frelOff, alHead(frR), 33554432},
		[]any{"__debug_loc", "__DWARF", lcAddr, alLen(lc), lcOff, 0, lcrelOff, alHead(lcR), 33554432},
		[]any{"__debug_str", "__DWARF", dsAddr, alLen(dstr), dsOff, 0, 0, 0, 33554432},
	}
	hdr := xaDwoMHeader(
		alAt(orig, 0),
		alAt(orig, 1),
		alAt(orig, 2),
		vmsize,
		filesize,
		xaBeLeafDropNils(sects, nil),
		symOff,
		nsyms,
		strOff,
		nth(0, stRes),
		hsz,
	)
	return bytesConcat(
		[]any{
			hdr,
			text,
			xaDwZeros(textPad),
			data,
			xaDwZeros(d0Pad),
			ab,
			inf,
			ln,
			rg,
			ar,
			xaDwZeros(frPad),
			fr,
			lc,
			dstr,
			xaDwZeros(lfPad),
			func() any { if (leaf == nil) { return "" }; return leaf }(),
			xaDwZeros(rel0Pad),
			tb,
			db,
			alTail(inR),
			alTail(lnR),
			alTail(rgR),
			alTail(arR),
			alTail(frR),
			alTail(lcR),
			xaDwZeros(symPad),
			xaMachoNlistsStrLoop(nth(2, stRes), nil, 0, nil),
			nth(1, stRes),
		},
	)
}

// Add Apple `__DWARF` 4 sections, AArch64 CFI (including callee-saved x19..x28) and `ARM64_RELOC_UNSIGNED`
// relocations to the Mach-O 64 `MH_OBJECT` byte string `b`, with optional `sym-info` and in-memory `extra`.
// !caps: (!fs-ro !try)
func xaDwarfObjMachoAddExt(b any, dbg any, symInfo any, extra any) any {
	if alTruthy(xaObjLeafTwinBytesP(b)) {
		return b
	} else if (!alTruthy(xaDwoMLayoutOkP(b))) {
		panic("-g: debug info supports the ARM64 Mach-O 64 objects of the Alien object writer only")
	} else {
		d := xaDwoMLeafD(b)
		textSz := xaDwoRd(b, 144, 8)
		textOff := xaDwoRd(b, 152, 4)
		trelOff := xaDwoRd(b, 160, 4)
		nTrel := xaDwoRd(b, 164, 4)
		dataAddr := xaDwoRd(b, 216, 8)
		dataSz := xaDwoRd(b, 224, 8)
		dataOff := xaDwoRd(b, 232, 4)
		drelOff := xaDwoRd(b, 240, 4)
		nDrel := xaDwoRd(b, 244, 4)
		bssAddr := xaDwoRd(b, 296, 8)
		bssSz := xaDwoRd(b, 304, 8)
		symOff := xaDwoRd(b, alWrap((376 + d)), 4)
		nsyms := xaDwoRd(b, alWrap((380 + d)), 4)
		strOff := xaDwoRd(b, alWrap((384 + d)), 4)
		strSz := xaDwoRd(b, alWrap((388 + d)), 4)
		nLoc := xaDwoRd(b, alWrap((404 + d)), 4)
		leaf := func() any { if (d == 0) { return nil }; return alSub(b, xaDwoRd(b, 392, 4), alWrap((xaDwoRd(b, 392, 4) + xaDwoRd(b, 384, 8)))) }()
		text := alSub(b, textOff, alWrap((textOff + textSz)))
		data := alSub(b, dataOff, alWrap((dataOff + dataSz)))
		strtab := alSub(b, strOff, alWrap((strOff + strSz)))
		syms := xaDwoMNlists(b, symOff, 0, nsyms, strtab, nil)
		rel1 := xaDwoMRel1(1)
		bs := func() any {
			if pairp(symInfo) {
				return xaDwoMBundleSyms(
					append(alHead(symInfo), alTail(symInfo)),
					data,
					map[any]any{},
					map[any]any{},
					nil,
				)
			} else {
				return []any{xaDwoMSymtabLmap(syms, map[any]any{}), map[any]any{}, nil}
			}
		}()
		lmap := alAt(bs, 0)
		usrcs := nth(1, dbg)
		rsrcs := nth(2, dbg)
		sc := xaDwScanSources(usrcs)
		ctx := []any{
			lmap,
			alAt(bs, 1),
			xaDwLamOwners(alAt(bs, 2), map[any]any{}),
			alAt(sc, 0),
			alAt(sc, 1),
			xaDwScanRtSources(rsrcs, 1, map[any]any{}, true),
			alWrap((alLen(rsrcs) + 1)),
		}
		fs := xaDwFillLines(xaDwFnRecords(xaDwcIsort(mapKeys(lmap)), textSz, ctx, nil), alAt(sc, 2))
		fr0 := xaDwDebugFrame(
			text,
			0,
			xaBeLeafCfiFuncs(xaDwCfiFuncs(fs, 0, nil), xaBeLeafExtraRecs(extra), nil),
			true,
		)
		frels := xaDwoMFrameRels(alAt(fr0, 3), rel1, nil)
		disp := xaDwDisplay(dbg)
		ufs := xaDwFilterUser(fs, true, nil)
		ex := xaDwoBuildExtra(ufs, text, sc, extra, true, rel1, xaDwScanStructs(usrcs))
		dw0 := xaDwoMDebugSections(
			ufs,
			alHead(ex),
			alTail(ex),
			alAt(disp, 1),
			xaDwFilterUser(fs, nil, nil),
			append(alAt(disp, 3), []any{"<alien-runtime>"}),
			alAt(disp, 0),
			alAt(disp, 2),
			rel1,
		)
		nAnc := func() any { if pairp(symInfo) { return alWrap((nLoc - xaListLen(alHead(symInfo)))) }; return -1 }()
		rmap := func() any {
			if (pairp(symInfo) && (nAnc >= 0)) {
				return xaDwoMRenameMap(
					alHead(symInfo),
					xaDwoMDrop(syms, nAnc),
					nAnc,
					0,
					xaDwoRecMap(fs, map[any]any{}),
					xaDwoMSymNameSet(syms, map[any]any{}),
					map[any]any{},
				)
			} else {
				return map[any]any{}
			}
		}()
		symList := xaDwoMSymsToList(syms, 0, rmap, nil)
		orig := []any{
			xaDwoRd(b, 24, 4),
			alSub(b, alWrap((344 + d)), alWrap((368 + d))),
			alSub(b, alWrap((392 + d)), alWrap((472 + d))),
			text,
			data,
			bssAddr,
			bssSz,
			alWrap((dataAddr - textSz)),
			dataAddr,
			nTrel,
			func() any { if (nTrel > 0) { return alSub(b, trelOff, alWrap((trelOff + alWrap((nTrel * 8))))) }; return "" }(),
			nDrel,
			func() any { if (nDrel > 0) { return alSub(b, drelOff, alWrap((drelOff + alWrap((nDrel * 8))))) }; return "" }(),
			leaf,
		}
		dw := []any{
			xaDwAbbrev(),
			alAt(dw0, 0),
			alAt(dw0, 2),
			alAt(dw0, 4),
			alAt(dw0, 6),
			alAt(fr0, 0),
			alAt(dw0, 8),
			xaDwoMEncRel(alAt(dw0, 1)),
			xaDwoMEncRel(alAt(dw0, 3)),
			xaDwoMEncRel(alAt(dw0, 5)),
			xaDwoMEncRel(alAt(dw0, 7)),
			xaDwoMEncRel(frels),
			xaDwoMEncRel(alAt(dw0, 9)),
			alAt(dw0, 10),
		}
		return xaDwoMAssemble(orig, dw, symList)
	}
}

// Build the `-g` source description list from parsed `xa-compile-air-obj-cli` options, or nil when `-g` is off.
func xaDwarfObjCliDbg(opts any) any {
	if (alGet(opts, "debug-comp-dir") == nil) {
		return nil
	} else {
		return []any{
			alGet(opts, "debug-comp-dir"),
			reverse(alGet(opts, "debug-src")),
			reverse(alGet(opts, "debug-rt")),
			reverse(alGet(opts, "debug-map")),
			alGet(opts, "debug-rt-root"),
		}
	}
}

// True for an Apple Mach-O 64 target triple supported by `-g`.
func xaDwoAppleTargetP(tgt any) any {
	return (alEqual(tgt, "aarch64-apple-darwin") ||
		alEqual(tgt, "aarch64-apple-ios") ||
		alEqual(tgt, "aarch64-apple-ios-sim"))
}

// Options of `xa-compile-air-obj-cli` beyond its own table: the `-g` source description (`--debug-comp-dir <dir>`,
// repeated `--debug-src <path>`, `--debug-rt <path>` and `--debug-map OLD=NEW`, and `--debug-rt-root <dir>`), and the
// Apple qualification twin flags `--leaf-twin-elf` / `--leaf-twin-manifest` (`src/xa_be_leaf_meta.aln`); anything
// else is the unknown-option error.
func xaDwarfObjCliOpt(a any, rest any, opts any) any {
	if alEqual(a, "--leaf-twin-elf") {
		return xaObjCliParse(rest, alPut(opts, "leaf-twin", alSym("elf")))
	} else if alEqual(a, "--leaf-twin-manifest") {
		return xaObjCliParse(rest, alPut(opts, "leaf-twin", alSym("manifest")))
	} else if (rest == nil) {
		panic(alCat("xa-compile-air-obj-cli: unknown option: ", alStr(a)))
	} else if alEqual(a, "--debug-comp-dir") {
		return xaObjCliParse(alTail(rest), alPut(opts, "debug-comp-dir", alHead(rest)))
	} else if alEqual(a, "--debug-src") {
		return xaObjCliParse(
			alTail(rest),
			alPut(opts, "debug-src", alCons(alHead(rest), alGet(opts, "debug-src"))),
		)
	} else if alEqual(a, "--debug-rt") {
		return xaObjCliParse(
			alTail(rest),
			alPut(opts, "debug-rt", alCons(alHead(rest), alGet(opts, "debug-rt"))),
		)
	} else if alEqual(a, "--debug-rt-root") {
		return xaObjCliParse(alTail(rest), alPut(opts, "debug-rt-root", alHead(rest)))
	} else if alEqual(a, "--debug-map") {
		eqp := stringFind(alHead(rest), "=", 0)
		if (eqp <= 0) {
			panic(alCat("xa-compile-air-obj-cli: --debug-map expects OLD=NEW, got: ", alHead(rest)))
		} else {
			return xaObjCliParse(
				alTail(rest),
				alPut(opts, "debug-map", alCons(alCons(alSub(alHead(rest), 0, eqp), alSub(alHead(rest), alWrap((eqp + 1)), alLen(alHead(rest)))), alGet(opts, "debug-map"))),
			)
		}
	} else {
		panic(alCat("xa-compile-air-obj-cli: unknown option: ", alStr(a)))
	}
}

// Rewrite object file `path` in place with DWARF debug info using `xa-dwarf-obj-add` (auto-detecting ELF64 or
// Mach-O 64 by magic bytes). Returns 0.
// !caps: (!fs !try)
func xaDwarfObjAddFile(path any, dbg any) any {
	writeFile(path, xaDwarfObjAdd(readFile(path), dbg))
	return 0
}

// After `xa-compile-air-obj-cli` wrote `out-obj`: supported targets (`x86-64-linux`, `aarch64-linux`,
// `x86-64-linux-android`, `aarch64-linux-android`, and Apple Silicon Mach-O 64) already receive full DWARF in
// `xa-obj-finish-*`; unsupported targets fail closed here.
// !caps: (!fs !try)
func xaDwarfObjCliPost(opts any, outObj any) any {
	tgt := alGet(opts, "target")
	if (alGet(opts, "debug-comp-dir") == nil) {
		return 0
	} else if (alTruthy(xaDwoAppleTargetP(tgt)) ||
		alEqual(tgt, "x86-64-linux") ||
		alEqual(tgt, "aarch64-linux") ||
		alEqual(tgt, "x86-64-linux-android") ||
		alEqual(tgt, "aarch64-linux-android")) {
		return 0
	} else {
		panic(alCat("-g: debug info is not supported for --target ", alStr(tgt), " yet"))
	}
}

