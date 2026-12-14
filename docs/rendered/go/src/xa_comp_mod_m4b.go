// [Alien pure view (go) | 221 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Smallest cons-cell count shipped as a global-DAG static image; 16 packs medium quoted lists off the startup heap.
func xaQsMinCells() any {
	return 16
}

// Whether the global static quote DAG totals 64Ki+ cells, the compiler-sized case `xa-qs-prefault-ir` serves.
func xaQsPrefaultP(ncells any) any {
	return (ncells >= 65536)
}

// Direct-spine cons-cell counter for static quote eligibility: walks `x` with work stack `stk`, returning total cons
// cells or -1 at the first vector/map/other non-encodable value without pushing nil/atom tails onto `stk`.
// local
func xaQsCellsWalk(x any, stk any, n int64) int64 {
	if pairp(x) {
		hd := alHead(x)
		tl := alTail(x)
		if alTruthy(xaQsMarkerP(hd)) {
			return -1
		} else if pairp(hd) {
			if pairp(tl) {
				return xaQsCellsWalk(hd, alCons(tl, stk), alWrap((n + 1)))
			} else if ((tl == nil) || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl)) {
				return xaQsCellsWalk(hd, stk, alWrap((n + 1)))
			} else {
				return -1
			}
		} else if ((hd == nil) || numberp(hd) || f64p(hd) || stringp(hd) || symbolp(hd)) {
			if pairp(tl) {
				return xaQsCellsWalk(tl, stk, alWrap((n + 1)))
			} else if ((tl == nil) || numberp(tl) || f64p(tl) || stringp(tl) || symbolp(tl)) {
				if (stk == nil) {
					return alWrap((n + 1))
				} else {
					return xaQsCellsWalk(alHead(stk), alTail(stk), alWrap((n + 1)))
				}
			} else {
				return -1
			}
		} else {
			return -1
		}
	} else if ((x == nil) || numberp(x) || f64p(x) || stringp(x) || symbolp(x)) {
		if (stk == nil) {
			return n
		} else {
			return xaQsCellsWalk(alHead(stk), alTail(stk), n)
		}
	} else {
		return -1
	}
}

// Count the cons cells of the quoted data on the work stack `stk` while every atom has a static encoding (nil,
// numbers, strings, symbols); -1 at the first vector or map literal or other value.
func xaQsCellsLoop(stk any, n any) any {
	if (stk == nil) {
		return n
	} else {
		return xaQsCellsWalk(alHead(stk), alTail(stk), n)
	}
}

// True when quoted datum `qv` ships as a lazily unpacked static image: an encodable pair of at least
// `xa-qs-min-cells` cells.
func xaQsStaticP(qv any) any {
	return (pairp(qv) && (xaQsCellsLoop([]any{qv}, 0) >= xaQsMinCells()))
}

// Static quote slot labels added to the quote list `qs` in front of the pre-compile list `old`.
func xaQsNewLbls(qs any, old any, mod any, acc any) any {
	if ((qs == nil) || alEq(qs, old)) {
		return acc
	} else {
		ent := alHead(qs)
		return xaQsNewLbls(
			alTail(qs),
			old,
			mod,
			func() any { if alTruthy(xaQsStaticP(alTail(ent))) { return alCons(xaObjSym("xq_", alHead(ent), mod), acc) }; return acc }(),
		)
	}
}

// True when slot label `s` appears in `lbls`.
func xaQsLblInP(s any, lbls any) any {
	if (lbls == nil) {
		return nil
	} else if alEqual(s, alHead(lbls)) {
		return true
	} else {
		return xaQsLblInP(s, alTail(lbls))
	}
}

// True when an instruction's operand list `ops` references any static quote slot in `lbls`.
func xaQsInsHasP(ops any, lbls any) any {
	if (!pairp(ops)) {
		return nil
	} else if (stringp(alHead(ops)) && alTruthy(xaQsLblInP(alHead(ops), lbls))) {
		return true
	} else {
		return xaQsInsHasP(alTail(ops), lbls)
	}
}

// Rewrite one function's final IR so every instruction touching a static quote slot first runs `call xa_qs_chk`,
// which leaves the flags and all registers intact.
func xaQsRewriteIr(ir any, lbls any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		hit := alAnd(pairp(ins), func() any { return xaQsInsHasP(alTail(ins), lbls) })
		return xaQsRewriteIr(
			alTail(ir),
			lbls,
			alCons(ins, func() any { if alTruthy(hit) { return alCons([]any{9, "xa_qs_chk"}, acc) }; return acc }()),
		)
	}
}

// Resolve non-pair, non-nil, non-small-fixnum atom `x` to `(list lbl tag qmod1 wide-m1 wide-rev1 nwide1)` for `xa-qs-hc-u`.
// local
func xaQsAtomInfo(x any, qmod any, wideM any, wideRev any, nwide any) any {
	if f64p(x) {
		pr := xaCmodAddQuote(x, qmod)
		return []any{xaObjSym("xq_", alHead(pr), alTail(pr)), 2, alTail(pr), wideM, wideRev, nwide}
	} else if numberp(x) {
		if alTruthy(xaFixnumFits(x)) {
			hit := alGet(wideM, x)
			if (!(hit == nil)) {
				return []any{hit, 2, qmod, wideM, wideRev, nwide}
			} else {
				lbl := xaObjSym("xqw_", nwide, qmod)
				return []any{
					lbl,
					2,
					qmod,
					alPut(wideM, x, lbl),
					alCons(alCons(lbl, (x * 8)), wideRev),
					alWrap((nwide + 1)),
				}
			}
		} else {
			pr := xaCmodInternBig(alStr(x), qmod)
			return []any{xaObjSym("xbig_", alHead(pr), alTail(pr)), 2, alTail(pr), wideM, wideRev, nwide}
		}
	} else if stringp(x) {
		if (alLen(x) == 0) {
			return []any{"rt_val_empty_str", 2, qmod, wideM, wideRev, nwide}
		} else {
			pr := xaCmodInternStr(x, qmod)
			return []any{xaObjSym("xstr_", alHead(pr), alTail(pr)), 4, alTail(pr), wideM, wideRev, nwide}
		}
	} else {
		low := stringDowncase(alStr(x))
		if alEqual(low, "t") {
			return []any{"rt_val_t", 2, qmod, wideM, wideRev, nwide}
		} else {
			pr := xaCmodInternSym(low, qmod)
			return []any{xaObjSym("xsym_", alHead(pr), alTail(pr)), 2, alTail(pr), wideM, wideRev, nwide}
		}
	}
}

// Little-endian 8-byte image word for wide fixnum `w` (may exceed fixnum range, split into two 32-bit halves).
func xaQsWordBytes(w any) any {
	if ((w >= -1152921504606846976) && (w <= 1152921504606846975)) {
		return bytesU64(w)
	} else {
		lo := alMod(w, 4294967296)
		hi := alMod(alDiv((w - lo), 4294967296), 4294967296)
		return bytesConcat([]any{bytesU32(lo), bytesU32(hi)})
	}
}

// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
func xaQsPushCell(carW any, cdrW any, acc any) any {
	if (cdrW < 268435456) {
		return alCons(bytesU64((carW | alWrap(alShl(cdrW, 32)))), acc)
	} else {
		return alCons(bytesU32(cdrW), alCons(bytesU32(carW), acc))
	}
}

// Fused in-place `!map`/`!vec` bottom-up DAG hash-conser for static quotes using unique `(vec)` sentinel `mark`
// (collision-free since `xa-qs-static-p` rejects vectors), eliminating per-pair vector/HAMT copies and tag conses.
// local
// !unique: srcM: !map, hcF: !map, hcS: !map, misc: !vec
func xaQsHcU(sq any, rootsRev any, qid any, stk any, wStk any, mark any, srcM map[any]any, hcF map[any]any, hcS map[any]any, misc []any, bytesRev any, ncells int64) any {
	if (stk == nil) {
		roots1 := alCons(alCons(qid, alShr(alHead(wStk), 3)), rootsRev)
		if (sq == nil) {
			return []any{
				reverse(roots1),
				[]any{
					alAt(misc, 0),
					srcM,
					alAt(misc, 1),
					alAt(misc, 2),
					alAt(misc, 3),
					alAt(misc, 4),
					alAt(misc, 5),
					hcF,
					hcS,
					bytesRev,
					ncells,
				},
			}
		} else {
			ent := alHead(sq)
			return xaQsHcU(
				alTail(sq),
				roots1,
				alHead(ent),
				[]any{alTail(ent)},
				nil,
				mark,
				srcM,
				hcF,
				hcS,
				misc,
				bytesRev,
				ncells,
			)
		}
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		if alEq(top, mark) {
			cdrW := alHead(wStk)
			w1 := alTail(wStk)
			carW := alHead(w1)
			w2 := alTail(w1)
			fastP := ((carW < 1073741824) && (cdrW < 1073741824))
			k := func() any { if alTruthy(fastP) { return (alWrap(alShl(carW, 30)) | cdrW) }; return ((carW * 4294967296) + cdrW) }()
			hit := func() any { if alTruthy(fastP) { return alGet(hcF, k) }; return alGet(hcS, k) }()
			if (!(hit == nil)) {
				return xaQsHcU(
					sq,
					rootsRev,
					qid,
					rem,
					alCons((alWrap(alShl(hit, 3)) | 1), w2),
					mark,
					srcM,
					hcF,
					hcS,
					misc,
					bytesRev,
					ncells,
				)
			} else {
				_chk := func() any { if (ncells >= 536870912) { return func() any { panic("xa-qs-intern-pair: DAG cell index overflow") }() }; return nil }()
				return xaQsHcU(
					sq,
					rootsRev,
					qid,
					rem,
					alCons((alWrap(alShl(ncells, 3)) | 1), w2),
					mark,
					srcM,
					func() any { if alTruthy(fastP) { return alPut(hcF, k, ncells) }; return hcF }(),
					func() any { if alTruthy(fastP) { return hcS }; return alPut(hcS, k, ncells) }(),
					misc,
					xaQsPushCell(carW, cdrW, bytesRev),
					alWrap((ncells + 1)),
				)
			}
		} else if pairp(top) {
			return xaQsHcU(
				sq,
				rootsRev,
				qid,
				alCons(alHead(top), alCons(alTail(top), alCons(mark, rem))),
				wStk,
				mark,
				srcM,
				hcF,
				hcS,
				misc,
				bytesRev,
				ncells,
			)
		} else if (top == nil) {
			return xaQsHcU(sq, rootsRev, qid, rem, alCons(7, wStk), mark, srcM, hcF, hcS, misc, bytesRev, ncells)
		} else if (numberp(top) && (!f64p(top)) && (top >= -268435456) && (top <= 268435455)) {
			w0 := alWrap((top * 8))
			return xaQsHcU(
				sq,
				rootsRev,
				qid,
				rem,
				alCons(func() any { if (w0 < 0) { return (w0 + 4294967296) }; return w0 }(), wStk),
				mark,
				srcM,
				hcF,
				hcS,
				misc,
				bytesRev,
				ncells,
			)
		} else {
			info := xaQsAtomInfo(top, alAt(misc, 0), alAt(misc, 3), alAt(misc, 4), alAt(misc, 5))
			lbl := nth(0, info)
			tag := nth(1, info)
			var m1 []any = vecSet(
				vecSet(vecSet(vecSet(misc, 0, nth(2, info)), 3, nth(3, info)), 4, nth(4, info)),
				5,
				nth(5, info),
			) // !unique
			hit := alGet(srcM, lbl)
			if (!(hit == nil)) {
				return xaQsHcU(
					sq,
					rootsRev,
					qid,
					rem,
					alCons((alWrap(alShl(hit, 3)) | tag), wStk),
					mark,
					srcM,
					hcF,
					hcS,
					m1,
					bytesRev,
					ncells,
				)
			} else {
				idx := alAt(m1, 2)
				_chk := func() any { if (idx >= 536870912) { return func() any { panic("xa-qs-src-word: source table index overflow") }() }; return nil }()
				var m2 []any = vecSet(vecSet(m1, 1, alCons(lbl, alAt(m1, 1))), 2, alWrap((idx + 1))) // !unique
				return xaQsHcU(
					sq,
					rootsRev,
					qid,
					rem,
					alCons((alWrap(alShl(idx, 3)) | tag), wStk),
					mark,
					alPut(srcM, lbl, idx),
					hcF,
					hcS,
					m2,
					bytesRev,
					ncells,
				)
			}
		}
	}
}

// Hash-cons every static quote of `sq` (`(qid . datum)` entries) into one shared DAG; returns `#(roots-fwd st)`.
func xaQsImagesLoop(sq any, rootsRev any, st any) any {
	if (sq == nil) {
		return []any{reverse(rootsRev), st}
	} else {
		ent := alHead(sq)
		s1 := alAt(st, 1)
		s7 := alAt(st, 7)
		s8 := alAt(st, 8)
		var srcM map[any]any = func() any { if (alLen(s1) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(s1), s1, map[any]any{}) }() // !unique
		var hcF map[any]any = func() any { if (alLen(s7) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(s7), s7, map[any]any{}) }() // !unique
		var hcS map[any]any = func() any { if (alLen(s8) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(s8), s8, map[any]any{}) }() // !unique
		var misc []any = []any{alAt(st, 0), alAt(st, 2), alAt(st, 3), alAt(st, 4), alAt(st, 5), alAt(st, 6)} // !unique
		return xaQsHcU(
			alTail(sq),
			rootsRev,
			alHead(ent),
			[]any{alTail(ent)},
			nil,
			[]any{},
			srcM,
			hcF,
			hcS,
			misc,
			alAt(st, 9),
			alAt(st, 10),
		)
	}
}

// Static quote entries of the emission-ordered quote list `rquos`, kept in order.
func xaQsStaticQuos(rquos any, acc any) any {
	if (rquos == nil) {
		return reverse(acc)
	} else if alTruthy(xaQsStaticP(alTail(alHead(rquos)))) {
		return xaQsStaticQuos(alTail(rquos), alCons(alHead(rquos), acc))
	} else {
		return xaQsStaticQuos(alTail(rquos), acc)
	}
}

// Build a map of static quote IDs for O(1) filtering in `xa-qs-eager-quos`.
func xaQsQidSet(sq any, m any) any {
	if (sq == nil) {
		return m
	} else {
		return xaQsQidSet(alTail(sq), alPut(m, alHead(alHead(sq)), true))
	}
}

// The emission-ordered quote list `rquos` without the static entries in `sq-m`: the quotes `xa_init_program` builds.
func xaQsEagerQuos(rquos any, sqM any, acc any) any {
	if (rquos == nil) {
		return reverse(acc)
	} else if alHas(sqM, alHead(alHead(rquos))) {
		return xaQsEagerQuos(alTail(rquos), sqM, acc)
	} else {
		return xaQsEagerQuos(alTail(rquos), sqM, alCons(alHead(rquos), acc))
	}
}

// Prepend wide-fixnum 8-byte data slots onto reversed data accumulator `acc`.
// local
func xaQsWideItems(ws any, acc any) any {
	if (ws == nil) {
		return acc
	} else {
		w := alHead(ws)
		return xaQsWideItems(
			alTail(ws),
			alCons([]any{48, xaQsWordBytes(alTail(w))}, alCons([]any{0, alHead(w)}, acc)),
		)
	}
}

// Prepend `(root-byte-off+1, &xq_<qid>)` pairs for each static quote onto reversed data accumulator `acc`.
// local
func xaQsRootItems(roots any, mod any, acc any) any {
	if (roots == nil) {
		return acc
	} else {
		r := alHead(roots)
		return xaQsRootItems(
			alTail(roots),
			mod,
			alCons([]any{47, xaObjSym("xq_", alHead(r), mod)}, alCons([]any{46, alWrap((alWrap((alTail(r) * 24)) + 1))}, acc)),
		)
	}
}

// Prepend the source table entries (labels in index order) onto `acc`.
func xaQsSrcItems(lbls any, acc any) any {
	if (lbls == nil) {
		return acc
	} else {
		return xaQsSrcItems(alTail(lbls), alCons([]any{47, alHead(lbls)}, acc))
	}
}

// User-data records for the compact global DAG (`xa_qs_state`, wide fixnums, `xa_qs_src`, `xa_qs_roots`, `xqp_all`)
// followed by the 16-aligned `.bss` target buffer `xa_qs_cells` (moved to NOBITS by `xa-rt-bss-split`).
func xaQsData(roots any, wideRev any, srcs any, packedBytes any, ncells any, mod any) any {
	bssBytes := (alWrap((alWrap((ncells * 24)) + 15)) & -16)
	return reverse(
		func() any {
			__th_1 := []any{
				[]any{46, bssBytes},
				[]any{46, xaListLen(roots)},
				[]any{46, ncells},
				[]any{46, 0},
				[]any{46, 0},
				[]any{46, 0},
				[]any{0, "xa_qs_state"},
				[]any{50},
			}
			__th_2 := xaQsWideItems(reverse(wideRev), __th_1)
			__th_3 := alCons([]any{0, "xa_qs_src"}, __th_2)
			__th_4 := xaQsSrcItems(srcs, __th_3)
			__th_5 := alCons([]any{0, "xa_qs_roots"}, __th_4)
			__th_6 := xaQsRootItems(roots, mod, __th_5)
			__th_7 := alCons([]any{0, "xqp_all"}, __th_6)
			__th_8 := alCons([]any{48, packedBytes}, __th_7)
			__th_9 := alCons([]any{51}, __th_8)
			__th_10 := alCons([]any{0, "xa_qs_cells"}, __th_9)
			return alCons([]any{49, bssBytes}, __th_10)
		}(),
	)
}

// Append one field unpack of `xa_qs_fix`: load u32 `[rdi+src-off]`, decode tag 1 (DAG cell), 2 (source slot),
// 4 (static string), or sign-extended small fixnum / nil (7), and store the 64-bit value at `[rdx+dst-off]`.
func xaQsFixFieldIr(srcOff any, dstOff any, sfx any, acc any) any {
	la := alCat(".Lxa_qs_fa", sfx)
	lb := alCat(".Lxa_qs_fb", sfx)
	lc := alCat(".Lxa_qs_fc", sfx)
	le := alCat(".Lxa_qs_fe", sfx)
	return xaAsm(
		acc,
		movRm32(0, 7, srcOff),
		movRr(9, 0),
		andRi(9, 7),
		cmpRi(9, 1),
		jcc("ne", la),
		shrRi(0, 3),
		imulRri(0, 0, 24),
		addRr(0, 6),
		addRi(0, 1),
		jmp(le),
		label(la),
		cmpRi(9, 2),
		jcc("ne", lb),
		shrRi(0, 3),
		movRx64(0, 8, 0),
		movRm(0, 0, 0),
		jmp(le),
		label(lb),
		cmpRi(9, 4),
		jcc("ne", lc),
		shrRi(0, 3),
		movRx64(0, 8, 0),
		addRi(0, 2),
		jmp(le),
		label(lc),
		shlRi(0, 32),
		sarRi(0, 32),
		label(le),
		movMr(2, dstOff, 0),
	)
}

// Raw `xa_qs_chk` / `xa_qs_fix` routines (forward IR). `xa_qs_chk` returns immediately when `[xa_qs_state]` is set;
// otherwise it takes the spin lock at `[xa_qs_state+8]`, optionally kicks `rt_w2s_qs_pf_kick` on `xa_qs_cells`,
// runs `xa_qs_fix` to unpack `xqp_all` into `.bss` `xa_qs_cells` and populate all `xq_*` root slots, publishes the
// flag and unlocks while preserving flags and every register.
func xaQsRoutinesIr() any {
	pushfq := bytesByte(156)
	popfq := bytesByte(157)
	a0 := xaAsm(
		nil,
		label("xa_qs_chk"),
		ascii(pushfq),
		push(0),
		movRrip(0, "xa_qs_state"),
		testRr(0, 0),
		jcc("e", ".Lxa_qs_slow"),
		pop(0),
		ascii(popfq),
		ret(),
		label(".Lxa_qs_slow"),
		push(3),
		push(1),
		push(2),
		push(6),
		push(7),
		push(8),
		push(9),
		push(10),
		push(11),
		leaRip(3, "xa_qs_state"),
		movRm(0, 3, 16),
		cmpRi(0, 1),
		jcc("ne", ".Lxa_qs_retry"),
		movRgs(0, 224),
		push(0),
		movRr(3, 4),
		andRi(4, -16),
		leaRip(7, "xa_qs_state"),
		addRi(7, 16),
		leaRip(6, "xa_qs_cells"),
		movRm(2, 7, 24),
		addRr(2, 6),
		call("rt_w2s_qs_pf_kick"),
		movRr(4, 3),
		pop(0),
		movGsr(224, 0),
		leaRip(3, "xa_qs_state"),
		label(".Lxa_qs_retry"),
		movRm(0, 3, 0),
		testRr(0, 0),
		jcc("ne", ".Lxa_qs_out"),
		movRi(0, 0),
		movRi(1, 1),
		lockCmpxchgMr(3, 8, 1),
		jcc("ne", ".Lxa_qs_spin"),
		movRm(0, 3, 0),
		testRr(0, 0),
		jcc("ne", ".Lxa_qs_unlock"),
		call("xa_qs_fix"),
		movRi(0, 1),
		movMr(3, 0, 0),
		label(".Lxa_qs_unlock"),
		movRi(0, 0),
		movMr(3, 8, 0),
		jmp(".Lxa_qs_out"),
		label(".Lxa_qs_spin"),
		pause(),
		jmp(".Lxa_qs_retry"),
		label(".Lxa_qs_out"),
		pop(11),
		pop(10),
		pop(9),
		pop(8),
		pop(7),
		pop(6),
		pop(2),
		pop(1),
		pop(3),
		pop(0),
		ascii(popfq),
		ret(),
	)
	return xaQsFixIr(a0)
}

// Append leaf `xa_qs_fix` IR onto reversed accumulator `a0` and return the combined forward IR list.
// Unpacks `xqp_all` into `.bss` `xa_qs_cells` and populates `xa_qs_roots` without touching `rsp`/`rbp`/XMM.
func xaQsFixIr(a0 any) any {
	a1 := xaAsm(
		a0,
		label("xa_qs_fix"),
		leaRip(6, "xa_qs_cells"),
		movRr(2, 6),
		leaRip(7, "xqp_all"),
		movRm(1, 3, 24),
		leaRip(8, "xa_qs_src"),
		movRi(11, 6152),
		label(".Lxa_qs_cell"),
		testRr(1, 1),
		jcc("e", ".Lxa_qs_roots"),
		movMr(2, 0, 11),
	)
	a2 := xaQsFixFieldIr(4, 16, "d", xaQsFixFieldIr(0, 8, "a", a1))
	return reverse(
		xaAsm(
			a2,
			addRi(7, 8),
			addRi(2, 24),
			subRi(1, 1),
			jmp(".Lxa_qs_cell"),
			label(".Lxa_qs_roots"),
			leaRip(7, "xa_qs_roots"),
			movRm(1, 3, 32),
			label(".Lxa_qs_rloop"),
			testRr(1, 1),
			jcc("e", ".Lxa_qs_done"),
			movRm(0, 7, 0),
			addRr(0, 6),
			movRm(9, 7, 8),
			movMr(9, 0, 0),
			addRi(7, 16),
			subRi(1, 1),
			jmp(".Lxa_qs_rloop"),
			label(".Lxa_qs_done"),
			ret(),
		),
	)
}

// Startup IR run first in `xa_init_program` when the global DAG has 64Ki+ cells: it calls `rt_w2s_qs_prefault`
// over the `.bss` cell buffer `[xa_qs_cells, xa_qs_cells + bss_bytes)`.
func xaQsPrefaultIr() any {
	return reverse(
		xaAsm(
			nil,
			leaRip(7, "xa_qs_state"),
			addRi(7, 16),
			leaRip(6, "xa_qs_cells"),
			movRm(2, 7, 24),
			addRr(2, 6),
			call("rt_w2s_qs_prefault"),
		),
	)
}

// `xa-air-m4b-compile-init-program` for the par-fused M4b paths, whose workers rewrote every static quote slot load
// (`xa-qs-rewrite-ir`). Returns `((cmod . sst) . qs-data)`: static quotes are hash-consed into one compact global
// DAG unpacked lazily into `.bss` `xa_qs_cells`, while small quotes stay in `xa_init_program`.
func xaAirM4bCompileInitProgramQs(cmod any, topFn any, sst any) any {
	qmod0 := xaCmodUpd(cmod, _code, nil, _cold, nil)
	sq := xaQsStaticQuos(reverse(xaCmodXcmquos(qmod0)), nil)
	if (sq == nil) {
		return alCons(xaAirM4bInitProgramCore(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, sst, nil), nil)
	} else {
		st0 := []any{qmod0, map[any]any{}, nil, 0, map[any]any{}, nil, 0, map[any]any{}, map[any]any{}, nil, 0}
		ir := xaQsImagesLoop(sq, nil, st0)
		st1 := alAt(ir, 1)
		qmod1 := alAt(st1, 0)
		ncells := alAt(st1, 10)
		preIr := func() any { if alTruthy(xaQsPrefaultP(ncells)) { return xaQsPrefaultIr() }; return nil }()
		eager := xaQsEagerQuos(reverse(xaCmodXcmquos(qmod1)), xaQsQidSet(sq, map[any]any{}), nil)
		ipr := xaAirM4bInitProgramCore(qmod1, eager, topFn, sst, preIr)
		sst2 := xaStreamAddIr(xaQsRoutinesIr(), 4194304, alTail(ipr))
		packed := bytesConcat(reverse(alAt(st1, 9)))
		return alCons(alCons(alHead(ipr), sst2), xaQsData(alAt(ir, 0), alAt(st1, 5), reverse(alAt(st1, 2)), packed, ncells, qmod1))
	}
}

// Build pooled AOT data, then append the separately laid-out static quote images when present.
func xaAirM4bUserDataQs(mod any, qsd any) any {
	data := xaBuildUserDataPooled(mod)
	if (qsd == nil) {
		return data
	} else {
		return xaAppendFast(data, qsd)
	}
}

// Compile `xa_init_program` for M4b ELF binaries, honoring `rt_opt_sbworker` skip and 16-byte stack alignment.
func xaAirM4bCompileInitProgram(cmod any, topFn any, sst any) any {
	qmod0 := xaCmodUpd(cmod, _code, nil, _cold, nil)
	return xaAirM4bInitProgramCore(qmod0, reverse(xaCmodXcmquos(qmod0)), topFn, sst, nil)
}

// Init program body over the code-reset module `qmod0`, building the emission-ordered quotes `rquos`; the forward
// IR `pre-ir` runs right after the prologue, before symbol interning.
func xaAirM4bInitProgramCore(qmod0 any, rquos any, topFn any, sst any, preIr any) any {
	initregs := []any{3, 14, 15}
	ctx0 := makeXaFnctx("", "", nil, nil, 0, 0, nil, nil, nil, nil, nil, initregs, 0, nil)
	if (xaListLen(rquos) >= 16) {
		pi := xaInitPreinternQuotes(rquos, 0, 0, 0, nil, qmod0)
		maxs := nth(0, pi)
		totw := nth(1, pi)
		wquos := nth(2, pi)
		smod2 := nth(3, pi)
		nslots0 := (3 + maxs)
		nslots := func() any { if ((nslots0 & 1) == 0) { return alWrap((nslots0 + 1)) }; return nslots0 }()
		objpfx := xaCmodXcmobjpfx(smod2)
		pbuf0 := xaAsm(nil, label("xa_init_program"))
		pbuf1 := xaRtProWith(nslots, 0, pbuf0)
		pbuf2 := xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, xaRevPrepend(preIr, pbuf1))
		pbuf3 := xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, pbuf2)
		sst1 := xaStreamAddIr(xaPeepholeForMod(reverse(pbuf3), smod2), 4194304, sst)
		sst2 := xaInitStreamParQuotes(wquos, rquos, totw, 0, xaCmodO2P(smod2), smod2, 4194304, sst1)
		fbuf := xaAsm(nil, call("rt_freeze_const_globals"))
		topcode := func() any { if (xaCmodXcmtops(smod2) == nil) { return nil }; return xaAsm(nil, call(alCat("xfn_", topFn))) }()
		tpr := xaEmitInitTopcode(topcode, true, smod2, fbuf)
		smod2b := alTail(tpr)
		tbuf := xaRtEpiOnto(alHead(tpr))
		sst3 := xaStreamAddIr(xaPeepholeForMod(reverse(tbuf), smod2b), 4194304, sst2)
		smod3 := xaCmodUpd(smod2b, _code, nil)
		return alCons(smod3, sst3)
	} else {
		rq := xaInitQuotesLoop(rquos, ctx0, qmod0)
		ctx2 := alHead(rq)
		qmod1 := alTail(rq)
		quocode := reverse(xaCmodXcmcode(qmod1))
		smod2 := xaCmodUpd(qmod1, _code, nil)
		objpfx := xaCmodXcmobjpfx(smod2)
		nslots0 := (3 + xaFnctxXfcmaxslot(ctx2))
		nslots := func() any { if ((nslots0 & 1) == 0) { return alWrap((nslots0 + 1)) }; return nslots0 }()
		buf := xaAsm(nil, label("xa_init_program"))
		buf_2 := xaRtProWith(nslots, 0, buf)
		buf_3 := xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, xaRevPrepend(preIr, buf_2))
		buf_4 := xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_3)
		buf_5 := xaRevPrepend(quocode, buf_4)
		buf_6 := xaAsm(buf_5, call("rt_freeze_const_globals"))
		topcode := func() any { if (xaCmodXcmtops(smod2) == nil) { return nil }; return xaAsm(nil, call(alCat("xfn_", topFn))) }()
		tpr := xaEmitInitTopcode(topcode, true, smod2, buf_6)
		smod2b := alTail(tpr)
		buf_7 := xaRtEpiOnto(alHead(tpr))
		opt := xaPeepholeForMod(reverse(buf_7), smod2b)
		sst2 := xaStreamAddIr(opt, 4194304, sst)
		smod3 := xaCmodUpd(smod2b, _code, nil)
		return alCons(smod3, sst2)
	}
}

// Resolve referenced builtin closure labels (`rt_clo_*`) to their underlying runtime function names as tree-shaking roots.
func xaAirM4bBcloTargetFns(refs any, tbl any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		hit := xaSbGet(alHead(refs), tbl)
		if (hit == nil) {
			return xaAirM4bBcloTargetFns(alTail(refs), tbl, acc)
		} else {
			return xaAirM4bBcloTargetFns(alTail(refs), tbl, alCons(nth(0, alTail(hit)), acc))
		}
	}
}

// Deduplicate a concatenated list of builtin closure label names while preserving first-seen order.
func xaAirM4bMergeBclosLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (xaSbGet(x, seen) == nil) {
			return xaAirM4bMergeBclosLoop(alTail(xs), xaSbPut(x, true, seen), alCons(x, acc))
		} else {
			return xaAirM4bMergeBclosLoop(alTail(xs), seen, acc)
		}
	}
}

// Merge two builtin-closure reference lists without duplicates.
func xaAirM4bMergeBclos(a any, b any) any {
	return xaAirM4bMergeBclosLoop(xaAppendFast(a, b), map[any]any{}, nil)
}

// Runtime functions the fixed M4b trampolines, startup and CLI paths call in every static ELF, whatever the program.
func xaAirM4bStaticRtRoots() any {
	return []any{
		"rt_gc_run",
		"rt_intern_buf",
		"rt_err_notfn",
		"rt_err_arity",
		"rt_err_arity_clo",
		"rt_err_type",
		"rt_err_i64_val",
		"rt_err_catch_depth",
		"rt_fatal_str",
		"rt_b_vec",
		"rt_arena_unwind_to",
		"rt_arena_unwind_to_depth",
		"rt_sigaction_ign_pipe",
		"rt_init_main_stk",
		"rt_w1s_init_heap",
		"rt_freeze_const_globals",
		"rt_find_export",
		"rt_write_cstr",
		"rt_write_all",
		"rt_w1s_str_from_cstr",
		"rt_b_cons",
		"rt_b_reverse",
		"rt_prim_oob",
		"rt_sb_stack_err",
		"rt_alloc",
		"rt_alloc_slow",
		"rt_rem_slot",
		"rt_cli_env_telemetry",
		"rt_print_profile",
	}
}

// Minimal startup roots for compact shaken static ELFs (`dd-p` adds `m4b_parse_cli_dashdash` deps when `cli-args` is live).
func xaAirM4bStaticRtRootsCompact(ddP any) any {
	base := []any{
		"rt_intern_buf",
		"rt_freeze_const_globals",
		"rt_sigaction_ign_pipe",
		"rt_init_main_stk",
		"rt_w1s_init_heap",
		"rt_find_export",
		"rt_write_cstr",
		"rt_write_all",
		"rt_cli_env_telemetry",
		"rt_print_profile",
		"rt_fatal_str",
		"rt_call_clo",
	}
	if alTruthy(ddP) {
		return alCons("rt_w1s_str_from_cstr", alCons("rt_b_cons", base))
	} else {
		return base
	}
}

// Runtime calls only the generic startup dispatcher emits; an exported xa-cli-main already owns argument handling.
func xaAirM4bGenericCliRoots() any {
	return []any{
		"rt_cstr_to_num",
		"rt_b_parse_lisp",
		"rt_cli_args_list",
		"rt_apply_list",
		"rt_w1s_str_from_cstr",
		"rt_b_cons",
		"rt_b_reverse",
		"rt_cli_file_arg",
		"rt_cli_aln_file_arg",
		"rt_cli_aln_manifest",
		"rt_cli_validate_flags",
		"rt_cli_run_repl",
		"rt_cli_run_comp_daemon",
		"rt_cli_emit_result",
	}
}

// Check every exported function in `names` against `funs`: mode `'zero` requires arity == 0, `'repl` checks arity == 2 or -1.
// local
func xaAirM4bExportsArityLoop(names any, cmod any, funs any, mode any) any {
	if (names == nil) {
		return alEq(mode, alSym("zero"))
	} else {
		nm := alHead(names)
		if (!(alTruthy(xaAirM4bExportP(cmod, nm)))) {
			return xaAirM4bExportsArityLoop(alTail(names), cmod, funs, mode)
		} else {
			rec := xaSbGetVal(nm, funs)
			ar := func() any { if pairp(rec) { return nth(1, rec) }; return -1 }()
			if alEq(mode, alSym("zero")) {
				if (numberp(ar) && (ar == 0)) {
					return xaAirM4bExportsArityLoop(alTail(names), cmod, funs, mode)
				} else {
					return nil
				}
			} else if (numberp(ar) && ((ar == 2) || (ar == -1))) {
				return true
			} else {
				return xaAirM4bExportsArityLoop(alTail(names), cmod, funs, mode)
			}
		}
	}
}

// True when every exported function in `cmod` has fixed arity 0 (so CLI argument flags cannot invoke any export).
func xaAirM4bExportsAllZeroP(cmod any) any {
	return alAnd(
		(!(cmod == nil)),
		func() any {
			return xaAirM4bExportsArityLoop(xaCmodXcmfunord(cmod), cmod, xaCmodXcmfuns(cmod), alSym("zero"))
		},
	)
}

// True when at least one exported function in `cmod` can serve as a 2-arg `--repl-step` handler (arity 2 or variadic).
func xaAirM4bExportsHasReplStepP(cmod any) any {
	return alAnd(
		(!(cmod == nil)),
		func() any {
			return xaAirM4bExportsArityLoop(xaCmodXcmfunord(cmod), cmod, xaCmodXcmfuns(cmod), alSym("repl"))
		},
	)
}

// Compute the shaken x86-64 trampoline bitmask from `cli-main-p`, kept runtime set `rt-kept`, `u-refs`, and `bclo-refs0`.
func xaAirM4bTrampMaskFromKept(cliMainP any, rtKept any, uRefs any, bcloRefs0 any) any {
	m0 := func() any { if alTruthy(cliMainP) { return 1 }; return 0 }()
	m1 := func() any { if alTruthy(xaSbHasP("rt_gc_run", rtKept)) { return (m0 | 2) }; return m0 }()
	tryP := alOr(
		xaSbHasP("rt_b_xa_try", rtKept),
		func() any {
			return alOr(
				xaAirRtRefsUseTryP(uRefs),
				func() any {
					return alOr(
						xaSbHasP("rt_w2p_try_fresh_arena", rtKept),
						func() any {
							return xaSbHasP("rt_w2p_exec_future_inline_try", rtKept)
						},
					)
				},
			)
		},
	)
	catchP := alAnd(
		(!alTruthy(tryP)),
		func() any {
			return alOr(
				xaSbHasP("rt_catch_barrier", rtKept),
				func() any {
					return alOr(
						xaSbHasP("rt_unwind_return", rtKept),
						func() any {
							return alOr(
								xaSbHasP("rt_bad_ret", rtKept),
								func() any {
									return alOr(
										xaSbHasP("rt_w2p_call_clo_barrier", rtKept),
										func() any {
											return alOr(
												xaAirRtInListP("rt_catch_barrier", uRefs),
												func() any {
													return xaAirRtInListP("rt_unwind_return", uRefs)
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
	m2 := func() any {
		if alTruthy(tryP) {
			return (m1 | 4)
		} else if alTruthy(catchP) {
			return (m1 | 1024)
		} else {
			return m1
		}
	}()
	m3 := func() any {
		if (alTruthy(xaSbHasP("rt_clone_thread", rtKept)) ||
			alTruthy(xaSbHasP("rt_pal_spawn_thread", rtKept)) ||
			alTruthy(xaSbHasP("rt_pal_thread_spawn", rtKept))) {
			return (m2 | 8)
		} else {
			return m2
		}
	}()
	m4 := func() any {
		if (alTruthy(xaSbHasP("rt_tail_guard", rtKept)) ||
			alTruthy(xaSbHasP("rt_tail_guard_chk", rtKept)) ||
			alTruthy(xaAirRtInListP("rt_tail_guard", uRefs))) {
			return (m3 | 32)
		} else {
			return m3
		}
	}()
	m5 := func() any {
		if (alTruthy(xaSbHasP("rt_call_clo_vec", rtKept)) ||
			alTruthy(xaSbHasP("rt_b_apply", rtKept)) ||
			alTruthy(xaSbHasP("rt_w1s_apply", rtKept)) ||
			alTruthy(xaSbHasP("rt_apply_list", rtKept)) ||
			alTruthy(xaSbHasP("rt_apply_list_plain", rtKept)) ||
			alTruthy(xaSbHasP("rt_w2p_task_vec_entry", rtKept)) ||
			alTruthy(xaSbHasP("rt_call_clo_task_vec", rtKept))) {
			return (m4 | 64)
		} else {
			return m4
		}
	}()
	m6 := func() any {
		if (alTruthy(xaSbHasP("rt_b_cli_args", rtKept)) ||
			alTruthy(xaAirRtInListP("rt_b_cli_args", uRefs)) ||
			alTruthy(xaAirRtInListP("rt_clo_cli_args", bcloRefs0))) {
			return (m5 | 128)
		} else {
			return m5
		}
	}()
	sbljP := alOr(
		tryP,
		func() any {
			return alOr(
				xaSbHasP("rt_fatal_str", rtKept),
				func() any {
					return alOr(
						xaSbHasP("rt_b_error", rtKept),
						func() any {
							return alOr(
								xaSbHasP("rt_w2s_error_uncaught", rtKept),
								func() any {
									return alOr(
										xaSbHasP("rt_sb_longjmp", rtKept),
										func() any {
											return alOr(
												xaSbHasP("rt_jit_invoke_tramp", rtKept),
												func() any {
													return xaSbHasP("rt_w2p_actor_catch", rtKept)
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
	m7 := func() any { if alTruthy(sbljP) { return (m6 | 256) }; return m6 }()
	m8 := func() any { if (alTruthy(xaSbHasP("rt_crc32c_raw", rtKept)) || alTruthy(xaSbHasP("rt_crc32c_hw", rtKept))) { return (m7 | 512) }; return m7 }()
	m9 := func() any {
		if (alTruthy(xaSbHasP("rt_w1d_vec_writable", rtKept)) ||
			alTruthy(xaSbHasP("rt_x64_wr_slow", rtKept)) ||
			alTruthy(xaAirRtInListP("rt_w1d_vec_writable", uRefs))) {
			return (m8 | 2048)
		} else {
			return m8
		}
	}()
	m10 := func() any {
		if (alTruthy(xaSbHasP("rt_soft_f64_floor", rtKept)) ||
			alTruthy(xaSbHasP("rt_soft_f64_ceil", rtKept)) ||
			alTruthy(xaSbHasP("rt_soft_f64_trunc", rtKept)) ||
			alTruthy(xaSbHasP("rt_soft_f64_round", rtKept)) ||
			alTruthy(xaSbHasP("rt_b_f64_floor", rtKept)) ||
			alTruthy(xaSbHasP("rt_b_f64_ceil", rtKept)) ||
			alTruthy(xaSbHasP("rt_b_f64_trunc", rtKept)) ||
			alTruthy(xaAirRtInListP("rt_soft_f64_floor", uRefs)) ||
			alTruthy(xaAirRtInListP("rt_soft_f64_ceil", uRefs)) ||
			alTruthy(xaAirRtInListP("rt_soft_f64_trunc", uRefs)) ||
			alTruthy(xaAirRtInListP("rt_has_sse41", uRefs))) {
			return (m9 | 4096)
		} else {
			return m9
		}
	}()
	if alTruthy(xaAirRtInListP("rt_has_avx512vl_dq", uRefs)) {
		return (m10 | 8192)
	} else {
		return m10
	}
}

// Prove the startup lookup for export name `nm` succeeds using the exact export rules of `xa-build-user-data`.
func xaAirM4bExportP(cmod any, nm any) any {
	return alAnd(
		xaSbHasP(nm, xaCmodXcmfuns(cmod)),
		func() any {
			return alAnd(
				xaStrInListP(nm, xaCmodXcmfunord(cmod)),
				func() any {
					return func() any {
						exps := xaCmodXcmexports(cmod)
						if (exps == nil) {
							return (xaSbGetVal(nm, xaCmodXcmlocals(cmod)) == nil)
						} else {
							return xaStrInListP(nm, exps)
						}
					}()
				},
			)
		},
	)
}

// Prove the startup lookup succeeds using the same export rules as xa-build-user-data, not mere name presence.
func xaAirM4bMainExportP(cmod any) any {
	return xaAirM4bExportP(cmod, "xa-cli-main")
}

// True when `cmod` exports both `--compile-daemon` hooks (`xa-daemon-prefix` and `xa-daemon-compile`).
func xaAirM4bDaemonExportP(cmod any) any {
	return alAnd(
		xaAirM4bExportP(cmod, "xa-daemon-prefix"),
		func() any {
			return xaAirM4bExportP(cmod, "xa-daemon-compile")
		},
	)
}

// Build the set of runtime functions directly called by M4b trampolines, quote/bignum init, and builtin closures for RT tree-shaking.
func xaAirM4bExtraRootsOpts(cmod any, bcloRefs any, bcloTbl any, usesJitP any) any {
	base := xaAirM4bStaticRtRoots()
	r0a := func() any { if alTruthy(xaAirM4bMainExportP(cmod)) { return base }; return xaRevPrepend(xaAirM4bGenericCliRoots(), base) }()
	r0 := func() any { if alTruthy(usesJitP) { return alCons("rt_sandbox_worker_main", alCons("rt_w2s_jit_cli_exec", alCons("rt_w2s_jit_cli_cleanup", r0a))) }; return r0a }()
	__th_1 := func() any { if (xaCmodXcmbigord(cmod) == nil) { return r0 }; return alCons("rt_cstr_to_num", r0) }()
	__th_2 := xaAirRtScanQuosRoots(xaCmodXcmquos(cmod), nil, __th_1)
	return xaAirM4bBcloTargetFns(bcloRefs, bcloTbl, __th_2)
}

// True when the shaken runtime retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
// local
func xaRtShaniNeededP(rtNames any) any {
	return xaAirM4bRtShaniNeededP(rtNames)
}

// Emit minimal fallback stubs for shaken-out JIT/sandbox CLI entrypoints (`rt_sandbox_worker_main`, `rt_w2s_jit_cli_*`) in non-JIT M4b builds.
// `rt-names` is the name -> t membership map of the kept runtime routines.
func xaAirM4bNonjitStubsIr(rtNames any) any {
	a0 := nil
	a1 := func() any { if (xaSbHasP("rt_sandbox_worker_main", rtNames) == nil) { return xaAsm(a0, label("rt_sandbox_worker_main"), movRi(7, 1), movRi(0, 231), syscall()) }; return a0 }()
	a2 := func() any {
		if (!(alTruthy(xaSbHasP("rt_w2s_jit_cli_exec", rtNames)) ||
			alTruthy(xaSbHasP("rt_aot_jit_cli_exec", rtNames)))) {
			return xaAsm(a1, label("rt_w2s_jit_cli_exec"), movRi(7, 1), movRi(0, 231), syscall())
		} else {
			return a1
		}
	}()
	a3 := func() any { if (xaSbHasP("rt_w2s_jit_cli_cleanup", rtNames) == nil) { return xaAsm(a2, label("rt_w2s_jit_cli_cleanup"), ret()) }; return a2 }()
	base := reverse(xaAirM4bStandaloneJitStubs(xaAirRtStandaloneJitAlts(), rtNames, a3))
	withShani := func() any { if alTruthy(xaRtShaniNeededP(rtNames)) { return xaAppendFast(base, reverse(xaAirM4bTrampShaniOnlyIr(nil))) }; return base }()
	withAead := func() any { if alTruthy(xaRtAeadNeededP(rtNames)) { return xaAppendFast(withShani, xaRtAeadX64Ir()) }; return withShani }()
	withEcc := func() any { if alTruthy(xaRtEccNeededP(rtNames)) { return xaAppendFast(withAead, xaRtEccX64Ir()) }; return withAead }()
	withModexp := func() any { if alTruthy(xaRtModexpNeededP(rtNames)) { return xaAppendFast(withEcc, xaRtModexpX64Ir()) }; return withEcc }()
	if alTruthy(xaRtFfiBmi2NeededP(rtNames)) {
		return xaAppendFast(withModexp, xaRtFfiBmi2X64Ir())
	} else {
		return withModexp
	}
}

// Emit the 16 `rt_err_i64_r0..15` compatibility stubs jumping to `rt_err_not_num` for JIT-emitted code in M4b binaries.
func xaAirM4bJitErrI64Stubs(i any, acc any) any {
	if (i > 15) {
		return acc
	} else {
		return xaAirM4bJitErrI64Stubs(
			(i + 1),
			xaAsm(acc, label(alCat("rt_err_i64_r", alStr(i))), jmp("rt_err_not_num")),
		)
	}
}

// Emit JIT runtime compatibility bridges (`rt_bytes_notstr`, `rt_cons_slow`, `rt_f64_xmm0_to_int`, `rt_err_i64_r*`) and AEAD + ECC HW leaves for M4b.
func xaAirM4bJitCompatIr() any {
	return xaAppendFast(
		reverse(
			xaAirM4bJitErrI64Stubs(
				0,
				xaAsm(
					nil,
					label("rt_bytes_notstr"),
					jmp("rt_err_not_str"),
					label("rt_f64_xmm0_to_int"),
					movqRx(1, 0),
					shrRi(1, 52),
					andRi(1, 2047),
					cmpRi(1, 2047),
					jcc("e", "rt_err_type"),
					cvttsd2siRx(7, 0),
					movRi(1, 1),
					shlRi(1, 63),
					cmpRr(7, 1),
					jcc("ne", "rt_i64_to_val"),
					movqRx(1, 0),
					movRi(2, 50144),
					shlRi(2, 48),
					cmpRr(1, 2),
					jcc("ne", "rt_err_type"),
					jmp("rt_i64_to_val"),
				),
			),
		),
		xaAppendFast(
			reverse(xaAirM4bTrampShaniOnlyIr(nil)),
			xaAppendFast(
				xaRtAeadX64Ir(),
				xaAppendFast(xaRtEccX64Ir(), xaAppendFast(xaRtModexpX64Ir(), xaRtFfiBmi2X64Ir())),
			),
		),
	)
}

// Append unseen string references from `xs` into `acc` while updating the deduplication map `seen`.
func xaAirM4bDedupRefsLoop(xs any, seen any, acc any) any {
	if (xs == nil) {
		return alCons(seen, acc)
	} else {
		x := alHead(xs)
		if (stringp(x) && (xaSbGet(x, seen) == nil)) {
			return xaAirM4bDedupRefsLoop(alTail(xs), xaSbPut(x, true, seen), alCons(x, acc))
		} else {
			return xaAirM4bDedupRefsLoop(alTail(xs), seen, acc)
		}
	}
}

// Scan newly prepended prefix `[cur .. stop)` of a bclo accumulator for full-runtime references in O(delta).
// local
func xaAirM4bAnyFullRtUntilP(cur any, stop any) any {
	if ((cur == nil) || alEq(cur, stop)) {
		return nil
	} else if alTruthy(xaAirM4bFullRuntimeRefP(alHead(cur))) {
		return true
	} else {
		return xaAirM4bAnyFullRtUntilP(alTail(cur), stop)
	}
}

// Lower one fused worker chunk `hfuncs` through H-opt -> H2L -> L-opt -> optional `--profile` fid tag,
// collecting runtime-shaker refs, builtin-closure refs (or raw `"rt_clo_*"` candidates when `bclo-tbl` is `'raw`),
// optional `hrel` param metadata (`meta`), and JIT usage. Returns `(list lfuncs jit bseen bacc rt-acc meta)`.
// local
func xaAirM4bParFusedLowerLoop(hfuncs any, dataKinds any, bcloTbl any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any, pctx any, kdCtx any, meta any, acc any) any {
	if (hfuncs == nil) {
		return []any{reverse(acc), jitP, bcloSeen, bcloAcc, rtAcc, meta}
	} else {
		it := alHead(hfuncs)
		afn2 := func() any { if alEq(alHead(it), alSym("ptw-l")) { return xaAirOptKdApplyOne(alTail(it), kdCtx) }; return xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds), kdCtx) }()
		meta1 := func() any { if (meta == nil) { return nil }; return xaAirM4bHrelMetaPush(afn2, kdCtx, meta) }()
		afn3 := func() any { if alEq(alHead(it), alSym("ptw-l")) { return xaAirM4bOptLFnPostRo(afn2, nil) }; return xaAirM4bOptLFn(afn2) }()
		afn4 := func() any { if (pctx == nil) { return afn3 }; return xaAirAttachProfFidOne(afn3, alHead(pctx), alTail(pctx)) }()
		blks := xaAirFnBlocks(afn3)
		nb := xaAirVNblks(blks)
		fnRefs := func() any { if alTruthy(jitP) { return nil }; return xaAirRtShakeScanBlks(blks, 0, nb, nil) }()
		br := func() any { if alTruthy(jitP) { return alCons(bcloSeen, bcloAcc) }; return xaAirM4bCollectBlksBclos(blks, nb, bcloTbl, bcloSeen, bcloAcc) }()
		nbSeen := alHead(br)
		nbAcc := alTail(br)
		jit1 := alOr(
			jitP,
			func() any {
				return alOr(
					xaAirRtJitFnNameP(xaAirFnName(afn3)),
					func() any {
						return alOr(
							xaAirM4bAnyFullRuntimeRefP(fnRefs),
							func() any {
								return xaAirM4bAnyFullRtUntilP(nbAcc, bcloAcc)
							},
						)
					},
				)
			},
		)
		rr := func() any { if alTruthy(jit1) { return alCons(rtSeen, rtAcc) }; return xaAirM4bDedupRefsLoop(fnRefs, rtSeen, rtAcc) }()
		return xaAirM4bParFusedLowerLoop(
			alTail(hfuncs),
			dataKinds,
			bcloTbl,
			jit1,
			nbSeen,
			nbAcc,
			alHead(rr),
			alTail(rr),
			pctx,
			kdCtx,
			meta1,
			alCons(afn4, acc),
		)
	}
}

// Compile and stream already-lowered chunk `lfuncs` with chunk-wide GC and no-heap-regs facts.
// local
func xaAirM4bParFusedBeLoop(lfuncs any, fnLblMap any, dataMap any, mod any, sst any, sdefs any, target any, nogcFns any, nhrCtx any) any {
	if (lfuncs == nil) {
		return []any{mod, sst, sdefs}
	} else {
		res := xaBeX64CompileFnWithFactsNhr(
			alHead(lfuncs),
			fnLblMap,
			dataMap,
			mod,
			nil,
			nil,
			target,
			nil,
			nogcFns,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newMod := nth(1, payload)
			opt0 := xaPeepholeO2(irList)
			nq := xaCmodXcmquos(newMod)
			qsl := func() any { if alEq(nq, xaCmodXcmquos(mod)) { return nil }; return xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, nil) }()
			opt := func() any { if (qsl == nil) { return opt0 }; return xaQsRewriteIr(opt0, qsl, nil) }()
			streamed := xaParStreamFn(opt, sst, sdefs)
			nsst := alHead(streamed)
			nsdefs := alTail(streamed)
			return xaAirM4bParFusedBeLoop(
				alTail(lfuncs),
				fnLblMap,
				dataMap,
				xaParResetCode(newMod),
				nsst,
				nsdefs,
				target,
				nogcFns,
				nhrCtx,
			)
		}
	}
}

// Fast 1-pass streaming fused M4b worker loop for known full-JIT builds (`jit-p` already true, `meta` nil), skipping dead
// runtime-shaker and builtin-closure scans per function while preserving exact output code and quote rewrites.
// local
func xaAirM4bParFusedStreamJitLoop(hfuncs any, dataKinds any, fnLblMap any, dataMap any, mod any, sst any, sdefs any, target any, ptwNogc any, nhrCtx any, bcloSeen any, bcloAcc any, rtAcc any, pctx any, kdCtx any) any {
	if (hfuncs == nil) {
		return []any{mod, sst, sdefs, true, bcloSeen, bcloAcc, rtAcc, nil}
	} else {
		it := alHead(hfuncs)
		afn2 := func() any {
			if alEq(alHead(it), alSym("ptw-l")) {
				if (kdCtx == nil) {
					return alTail(it)
				} else {
					return xaAirOptKdApplyOne(alTail(it), kdCtx)
				}
			} else {
				l0 := xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds)
				if (kdCtx == nil) {
					return l0
				} else {
					return xaAirOptKdApplyOne(l0, kdCtx)
				}
			}
		}()
		afn3 := func() any { if alEq(alHead(it), alSym("ptw-l")) { return xaAirM4bOptLFnPostRo(afn2, nil) }; return xaAirM4bOptLFn(afn2) }()
		afn4 := func() any { if (pctx == nil) { return afn3 }; return xaAirAttachProfFidOne(afn3, alHead(pctx), alTail(pctx)) }()
		res := xaBeX64CompileFnWithFactsNhr(
			afn4,
			fnLblMap,
			dataMap,
			mod,
			nil,
			nil,
			target,
			nil,
			ptwNogc,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newMod := nth(1, payload)
			opt0 := xaPeepholeO2(irList)
			nq := xaCmodXcmquos(newMod)
			qsl := func() any { if alEq(nq, xaCmodXcmquos(mod)) { return nil }; return xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, nil) }()
			opt := func() any { if (qsl == nil) { return opt0 }; return xaQsRewriteIr(opt0, qsl, nil) }()
			streamed := xaParStreamFn(opt, sst, sdefs)
			return xaAirM4bParFusedStreamJitLoop(
				alTail(hfuncs),
				dataKinds,
				fnLblMap,
				dataMap,
				xaParResetCode(newMod),
				alHead(streamed),
				alTail(streamed),
				target,
				ptwNogc,
				nhrCtx,
				bcloSeen,
				bcloAcc,
				rtAcc,
				pctx,
				kdCtx,
			)
		}
	}
}

// Streaming 1-pass fused M4b worker loop for large chunks (>128 fns): drops each AIR-L function immediately after
// codegen so nursery/GC pressure stays O(1), while forwarding whole-PTW `ptw-nogc` + `nhr-ctx` facts.
// local
func xaAirM4bParFusedStreamLoop(hfuncs any, dataKinds any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, sdefs any, target any, ptwNogc any, nhrCtx any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any, pctx any, kdCtx any, meta any) any {
	if (hfuncs == nil) {
		return []any{mod, sst, sdefs, jitP, bcloSeen, bcloAcc, rtAcc, meta}
	} else if (alTruthy(jitP) && (meta == nil)) {
		return xaAirM4bParFusedStreamJitLoop(
			hfuncs,
			dataKinds,
			fnLblMap,
			dataMap,
			mod,
			sst,
			sdefs,
			target,
			ptwNogc,
			nhrCtx,
			bcloSeen,
			bcloAcc,
			rtAcc,
			pctx,
			kdCtx,
		)
	} else {
		it := alHead(hfuncs)
		afn2 := func() any { if alEq(alHead(it), alSym("ptw-l")) { return xaAirOptKdApplyOne(alTail(it), kdCtx) }; return xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(it, dataKinds), dataKinds), kdCtx) }()
		meta1 := func() any { if (meta == nil) { return nil }; return xaAirM4bHrelMetaPush(afn2, kdCtx, meta) }()
		afn3 := func() any { if alEq(alHead(it), alSym("ptw-l")) { return xaAirM4bOptLFnPostRo(afn2, nil) }; return xaAirM4bOptLFn(afn2) }()
		afn4 := func() any { if (pctx == nil) { return afn3 }; return xaAirAttachProfFidOne(afn3, alHead(pctx), alTail(pctx)) }()
		blks := xaAirFnBlocks(afn3)
		nb := xaAirVNblks(blks)
		fnRefs := func() any { if alTruthy(jitP) { return nil }; return xaAirRtShakeScanBlks(blks, 0, nb, nil) }()
		br := func() any { if alTruthy(jitP) { return alCons(bcloSeen, bcloAcc) }; return xaAirM4bCollectBlksBclos(blks, nb, bcloTbl, bcloSeen, bcloAcc) }()
		nbSeen := alHead(br)
		nbAcc := alTail(br)
		jit1 := alOr(
			jitP,
			func() any {
				return alOr(
					xaAirRtJitFnNameP(xaAirFnName(afn3)),
					func() any {
						return alOr(
							xaAirM4bAnyFullRuntimeRefP(fnRefs),
							func() any {
								return xaAirM4bAnyFullRtUntilP(nbAcc, bcloAcc)
							},
						)
					},
				)
			},
		)
		rr := func() any { if alTruthy(jit1) { return alCons(rtSeen, rtAcc) }; return xaAirM4bDedupRefsLoop(fnRefs, rtSeen, rtAcc) }()
		afn4b := func() any { if ((!alTruthy(jitP)) && (!alTruthy(jit1)) && (!(kdCtx == nil)) && (xaCmodSandboxP(mod) == nil)) { return xaAirOptNoSb2Fn(afn4) }; return afn4 }()
		res := xaBeX64CompileFnWithFactsNhr(
			afn4b,
			fnLblMap,
			dataMap,
			mod,
			nil,
			nil,
			target,
			nil,
			ptwNogc,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newMod := nth(1, payload)
			opt0 := xaPeepholeO2(irList)
			nq := xaCmodXcmquos(newMod)
			qsl := func() any { if alEq(nq, xaCmodXcmquos(mod)) { return nil }; return xaQsNewLbls(nq, xaCmodXcmquos(mod), newMod, nil) }()
			opt := func() any { if (qsl == nil) { return opt0 }; return xaQsRewriteIr(opt0, qsl, nil) }()
			streamed := xaParStreamFn(opt, sst, sdefs)
			return xaAirM4bParFusedStreamLoop(
				alTail(hfuncs),
				dataKinds,
				fnLblMap,
				dataMap,
				bcloTbl,
				xaParResetCode(newMod),
				alHead(streamed),
				alTail(streamed),
				target,
				ptwNogc,
				nhrCtx,
				jit1,
				nbSeen,
				nbAcc,
				alHead(rr),
				alTail(rr),
				pctx,
				kdCtx,
				meta1,
			)
		}
	}
}

// Union two optional string-set maps (`a` and `b`), returning nil when both are empty.
// local
func xaAirM4bUnionSets(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		return xaAirM4bUnionKeys(mapKeys(b), a)
	}
}

// local
func xaAirM4bUnionKeys(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirM4bUnionKeys(alTail(ks), alPut(acc, alHead(ks), true))
	}
}

// Merge chunk-local `nhr-ctx` with precomputed whole-PTW `nhr-m` (`nil` or map).
// local
func xaAirM4bMergeNhrCtx(nhrCtx any, ptwNhr any, target any) any {
	if (ptwNhr == nil) {
		return nhrCtx
	} else if (pairp(nhrCtx) && alTruthy(xaCmodMapP(alHead(nhrCtx)))) {
		return alCons(xaAirM4bUnionSets(alHead(nhrCtx), ptwNhr), alTail(nhrCtx))
	} else {
		return alCons(ptwNhr, xaAirRaTargetX64ForNhr(target))
	}
}

// Fused M4b worker inner loop with optional precomputed whole-PTW facts and optional `hrel` metadata capture (`want-meta`).
func xaAirM4bParFusedChunkLoopMeta(hfuncs any, dataKinds any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, sdefs any, target any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any, pctx any, kdCtx any, ptwFacts any, wantMeta any) any {
	ptwNogc := func() any { if pairp(ptwFacts) { return alHead(ptwFacts) }; return nil }()
	ptwNhr := func() any { if pairp(ptwFacts) { return alTail(ptwFacts) }; return nil }()
	meta0 := func() any { if alTruthy(wantMeta) { return []any{alSym("meta")} }; return nil }()
	if (xaListLen(hfuncs) > 128) {
		return xaAirM4bParFusedStreamLoop(
			hfuncs,
			dataKinds,
			fnLblMap,
			dataMap,
			bcloTbl,
			mod,
			sst,
			sdefs,
			target,
			ptwNogc,
			func() any { if (ptwNhr == nil) { return alCons(alSym("local"), xaAirRaTargetX64ForNhr(target)) }; return alCons(ptwNhr, xaAirRaTargetX64ForNhr(target)) }(),
			jitP,
			bcloSeen,
			bcloAcc,
			rtSeen,
			rtAcc,
			pctx,
			kdCtx,
			meta0,
		)
	} else {
		lr := xaAirM4bParFusedLowerLoop(
			hfuncs,
			dataKinds,
			bcloTbl,
			jitP,
			bcloSeen,
			bcloAcc,
			rtSeen,
			rtAcc,
			pctx,
			kdCtx,
			meta0,
			nil,
		)
		lfuncs0 := nth(0, lr)
		lfuncs := func() any {
			if ((!alTruthy(jitP)) &&
				(!(alTruthy(nth(1, lr)))) &&
				(!(kdCtx == nil)) &&
				(xaCmodSandboxP(mod) == nil)) {
				return xaAirOptNoSb2Fns(lfuncs0, nil)
			} else {
				return lfuncs0
			}
		}()
		nogcFns := xaAirM4bUnionSets(xaBeX64ComputeNogcFns(lfuncs), ptwNogc)
		nhrCtx := xaAirM4bMergeNhrCtx(xaBeX64MkNhrCtx(lfuncs, target), ptwNhr, target)
		br := xaAirM4bParFusedBeLoop(lfuncs, fnLblMap, dataMap, mod, sst, sdefs, target, nogcFns, nhrCtx)
		return []any{
			nth(0, br),
			nth(1, br),
			nth(2, br),
			nth(1, lr),
			nth(2, lr),
			nth(3, lr),
			nth(4, lr),
			nth(5, lr),
		}
	}
}

// Fused M4b worker inner loop with optional precomputed whole-PTW `(ptw-nogc . ptw-nhr)` facts.
func xaAirM4bParFusedChunkLoopEx(hfuncs any, dataKinds any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, sdefs any, target any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any, pctx any, kdCtx any, ptwFacts any) any {
	return xaAirM4bParFusedChunkLoopMeta(
		hfuncs,
		dataKinds,
		fnLblMap,
		dataMap,
		bcloTbl,
		mod,
		sst,
		sdefs,
		target,
		jitP,
		bcloSeen,
		bcloAcc,
		rtSeen,
		rtAcc,
		pctx,
		kdCtx,
		ptwFacts,
		nil,
	)
}

// Fused M4b worker inner loop (wrapper without precomputed PTW facts).
func xaAirM4bParFusedChunkLoop(hfuncs any, dataKinds any, fnLblMap any, dataMap any, bcloTbl any, mod any, sst any, sdefs any, target any, jitP any, bcloSeen any, bcloAcc any, rtSeen any, rtAcc any, pctx any, kdCtx any) any {
	return xaAirM4bParFusedChunkLoopEx(
		hfuncs,
		dataKinds,
		fnLblMap,
		dataMap,
		bcloTbl,
		mod,
		sst,
		sdefs,
		target,
		jitP,
		bcloSeen,
		bcloAcc,
		rtSeen,
		rtAcc,
		pctx,
		kdCtx,
		nil,
	)
}

// Whether source-level instrumentation requires preserving M4b calls as written.
func xaAirM4bNoInlineP(cmod any, prof any) any {
	return alOr(
		prof,
		func() any {
			return alOr(xaCmodTraceFn(cmod), func() any { return xaCmodContractsP(cmod) })
		},
	)
}

// Find private inlinees using the -O2 inliner's 95-node AST screen, without admitting a self-recursive peel.
func xaAirM4bInlineCandidates(names any, funs any, counts any, utbl any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		count := xaO2CcGet(name, counts)
		rec := xaSbGetVal(name, funs)
		body := nth(3, rec)
		uniq := alTail(xaUqUtblGet(name, utbl))
		cost := func() any {
			if ((count > 0) &&
				(count <= 3) &&
				(nth(1, rec) <= 6) &&
				pairp(body) &&
				(alTail(body) == nil) &&
				(uniq == nil)) {
				return xaO2InlineAstLoop(body, name, funs, 0, 0, 0)
			} else {
				return nil
			}
		}()
		return xaAirM4bInlineCandidates(
			alTail(names),
			funs,
			counts,
			utbl,
			func() any { if (alTruthy(cost) && (nth(1, cost) == 0) && ((count == 1) || (alHead(cost) <= 35))) { return alPut(acc, name, count) }; return acc }(),
		)
	}
}

// Thin inlinee screen over every definition the private screen did not pick: called at least once, non-recursive, at
// most 8 parameters, none unique, and a single-form body of at most 16 AST nodes (accessor-style getters and the thin
// wrappers a module exports over its private kernels). Maps a private name to 0 and any other name to -1; the lowered
// body must still fit the thin AIR budget (`xa-air-m4b-thin-fits-p`).
// local
func xaAirM4bInlineThinCands(names any, funs any, counts any, utbl any, privs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		rec := xaSbGetVal(name, funs)
		body := nth(3, rec)
		cost := func() any {
			if ((!(alHas(acc, name))) &&
				(xaO2CcGet(name, counts) > 0) &&
				numberp(nth(1, rec)) &&
				(nth(1, rec) <= 8) &&
				pairp(body) &&
				(alTail(body) == nil) &&
				(alTail(xaUqUtblGet(name, utbl)) == nil)) {
				return xaO2InlineAstLoop(body, name, funs, 0, 0, 0)
			} else {
				return nil
			}
		}()
		return xaAirM4bInlineThinCands(
			alTail(names),
			funs,
			counts,
			utbl,
			privs,
			func() any {
				if (alTruthy(cost) &&
					(nth(1, cost) == 0) &&
					(alHead(cost) <= func() any { if alTruthy(xaSbHasP(name, privs)) { return 28 }; return 16 }())) {
					return alPut(acc, name, func() any { if alTruthy(xaSbHasP(name, privs)) { return 0 }; return -1 }())
				} else {
					return acc
				}
			}(),
		)
	}
}

// Reuse the -O2 inliner's call-site cost estimate for private callees (count >= 1) and add the thin screen's entries
// (0 for private, -1 for exported names). Dead-definition removal separately proves there are no references.
func xaAirM4bInlinePlan(cmod any) any {
	locals := xaCmodXcmlocals(cmod)
	names := xaCmodXcmfunord(cmod)
	exports := xaBuildNameSet(xaCmodXcmexports(cmod), nil)
	private := xaAirM4bInlinePrivate(names, locals, exports, nil)
	funs := xaCmodXcmfuns(cmod)
	utbl := xaCmodUtbl(cmod)
	counts := xaO2CcDefuns(names, funs, xaO2CcScan(xaCmodXcmtops(cmod), "", funs, map[any]any{}))
	return xaAirM4bInlineThinCands(
		names,
		funs,
		counts,
		utbl,
		xaBuildNameSet(private, nil),
		func() any { if (private == nil) { return map[any]any{} }; return xaAirM4bInlineCandidates(private, funs, counts, utbl, map[any]any{}) }(),
	)
}

// Collect only private definitions which are not named in an explicit export list.
func xaAirM4bInlinePrivate(names any, locals any, exports any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		name := alHead(names)
		return xaAirM4bInlinePrivate(
			alTail(names),
			locals,
			exports,
			func() any { if (alTruthy(xaSbGetVal(name, locals)) && (!(alTruthy(xaSbHasP(name, exports))))) { return alCons(name, acc) }; return acc }(),
		)
	}
}

// Reject context-sensitive ops and ownership facts before reusing the AIR-H instruction cloner.
func xaAirM4bInlineSafeInsts(insts any, i any, n any, vt any, kinds any) any {
	if (i >= n) {
		return true
	} else {
		ins := alAt(insts, i)
		op := xaAirInstOp(ins)
		return alAnd(
			(!(alEqual(op, "h.catch.enter") ||
				alEqual(op, "h.catch.exit") ||
				alEqual(op, "h.arena.enter") ||
				alEqual(op, "h.arena.exit") ||
				alEqual(op, "h.clo.new") ||
				alEqual(op, "h.case") ||
				alEqual(op, "call.clo") ||
				alEqual(op, "h.mv.call") ||
				(alEqual(op, "call.rt") && alTruthy(xaAirVFbipRtP(xaAirVCalleeName(xaAirInstArgs(ins))))))),
			func() any {
				return alAnd(
					(!alTruthy(xaAirVIsConsumingP(ins))),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirOptHInlineDstsUniqueP(xaAirInstDsts(ins), vt)))),
									func() any {
										return alAnd(
											xaAirM4bInlineDataOkP(xaAirInstArgs(ins), kinds),
											func() any {
												return xaAirM4bInlineSafeInsts(insts, alWrap((i + 1)), n, vt, kinds)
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
}

// `xa-air-opt-h-inline-data-ok-p` that also admits a boxed `f64` literal (immutable shared data, as the single M4b data
// list makes every label module-wide), so an `f64` kernel comparing against `0.0` stays inlinable.
// local
func xaAirM4bInlineDataOkP(args any, kinds any) any {
	if (args == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) &&
		alEqual(alGet(kinds, alStr(xaAirVOpArg1(alHead(args)))), "f64")) {
		return xaAirM4bInlineDataOkP(alTail(args), kinds)
	} else if alTruthy(xaAirOptHInlineDataOkP([]any{alHead(args)}, kinds)) {
		return xaAirM4bInlineDataOkP(alTail(args), kinds)
	} else {
		return nil
	}
}

// Normalize a fixed-width forwarding tail call so each cloned exit can jump to the caller's continuation.
func xaAirM4bInlineReturningBlock(blk any, sigs any, nrets any, rets any, used any, next any) any {
	term := xaAirBlkTerm(blk)
	args := xaAirTermArgs(term)
	op := xaAirTermOp(term)
	sig := func() any { if alEqual(op, "tailcall") { return xaSbGetVal(xaAirVCalleeName(args), sigs) }; return nil }()
	tret := func() any { if (alTruthy(sig) && (xaListLen(sig) > 5) && pairp(nth(5, sig))) { return alTail(nth(5, sig)) }; return "val" }()
	if (!alTruthy(xaAirVTailcallOpP(op))) {
		return alCons(blk, next)
	} else if (alTruthy(sig) &&
		(xaAirTermAttrs(term) == nil) &&
		(nth(1, sig) == nrets) &&
		(((nrets == 1) && alEqual(tret, alHead(rets))) || ((nrets > 1) && alTruthy(nth(4, sig))))) {
		fr := xaAirM4bInlineResults(rets, used, next, nil)
		dsts := alHead(fr)
		c := xaAirMkInst(
			dsts,
			"call",
			args,
			xaAirM4bInlineCallFacts(sig, nrets, tret),
			xaAirTermSrc(term),
			func() any { if (nrets > 1) { return []any{[]any{"mv-exact", true}} }; return nil }(),
		)
		insts := xaAirBlkInsts(blk)
		ni := xaAirListToVec(reverse(alCons(c, xaAirOptVecToRevList(insts, 0, alLen(insts), nil))))
		ret := xaAirMkTerm("ret", xaAirM4bInlineResultOps(dsts, nil), xaAirTermSrc(term), nil)
		return alCons(xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), xaAirBlkParams(blk), ni, ret, xaAirBlkAttrs(blk)), alTail(fr))
	} else {
		return nil
	}
}

// The fact a normalized single-value `val` tail call's result carries: the one its target's single return guard proves
// (as `xa-air-l-emit-call1` gives every direct call), so a join of an inlined chain keeps the result's `f64` kind.
// local
func xaAirM4bInlineCallFacts(sig any, nrets any, tret any) any {
	rg := func() any { if ((nrets == 1) && alEqual(tret, "val")) { return nth(3, sig) }; return nil }()
	f := func() any { if (pairp(rg) && (alTail(rg) == nil)) { return xaAirLRetguardFact(alHead(rg)) }; return nil }()
	if (f == nil) {
		return nil
	} else {
		return []any{f}
	}
}

// Make collision-free AIR destinations preserving exact return types for a fixed-width tail call.
func xaAirM4bInlineResults(rets any, used any, next any, acc any) any {
	if (rets == nil) {
		return alCons(reverse(acc), next)
	} else {
		fr := xaAirOptFreshVar("inlret", next, used)
		return xaAirM4bInlineResults(
			alTail(rets),
			used,
			alTail(fr),
			alCons([]any{alHead(fr), alHead(rets)}, acc),
		)
	}
}

// Project SSA variables from a fixed-width result list.
func xaAirM4bInlineResultOps(dsts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		return xaAirM4bInlineResultOps(alTail(dsts), alCons([]any{alSym("var"), alHead(alHead(dsts))}, acc))
	}
}

// Validate an acyclic lowered body and normalize its fixed-width exits for the existing AIR cloner.
func xaAirM4bInlineCalleeBlocks(blocks any, i any, n any, vt any, kinds any, sigs any, nrets any, rets any, next any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		blk := alAt(blocks, i)
		ins := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		op := xaAirTermOp(term)
		if ((!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			alTruthy(xaAirOptHInlineParamsOkP(xaAirBlkParams(blk), vt)) &&
			alTruthy(xaAirM4bInlineSafeInsts(ins, 0, alLen(ins), vt, kinds)) &&
			alTruthy(func() any {
				if alEqual(op, "ret") {
					return ((xaAirTermAttrs(term) == nil) && (xaListLen(xaAirTermArgs(term)) == nrets))
				} else {
					return alOr(
						alEqual(op, "jump"),
						func() any {
							return alOr(
								alEqual(op, "br"),
								func() any {
									return alOr(
										alEqual(op, "switch"),
										func() any {
											return alOr(alEqual(op, "trap"), func() any { return xaAirVTailcallOpP(op) })
										},
									)
								},
							)
						},
					)
				}
			}())) {
			r := xaAirM4bInlineReturningBlock(blk, sigs, nrets, rets, vt, next)
			if alTruthy(r) {
				return xaAirM4bInlineCalleeBlocks(
					blocks,
					alWrap((i + 1)),
					n,
					vt,
					kinds,
					sigs,
					nrets,
					rets,
					alTail(r),
					alCons(alHead(r), acc),
				)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Index private fixed-width callees with bounded, acyclic AIR bodies; keep all of their lowered type checks. A callee
// must also pass xa-air-m4b-inline-capfree-p (`fmap` maps names to functions), so a clone never moves a capability.
func xaAirM4bInlineAirCandidates(fns any, plan any, sigs any, kinds any, fmap any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		name := xaAirFnName(fn)
		sig := func() any { if alHas(plan, name) { return xaSbGetVal(name, sigs) }; return nil }()
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		rets := xaAirFnRets(fn)
		nrets := func() any { if alTruthy(sig) { return nth(1, sig) }; return 0 }()
		new_2 := func() any {
			if (alTruthy(sig) &&
				(nrets > 0) &&
				(xaListLen(rets) == nrets) &&
				((nrets == 1) || alTruthy(nth(4, sig))) &&
				(nb <= 16) &&
				(xaAirFnCaps(fn) == 0) &&
				(!alTruthy(xaAirOptHInlineFnForbiddenAttrP(fn))) &&
				alTruthy(xaAirOptHInlineAcyclicP(blocks, xaAirFnBlkidx(fn))) &&
				alTruthy(xaAirM4bInlineCapfreeP(fn, fmap))) {
				return xaAirM4bInlineCalleeBlocks(blocks, 0, nb, xaAirFnValtbl(fn), kinds, sigs, nrets, rets, 0, nil)
			} else {
				return nil
			}
		}()
		return xaAirM4bInlineAirCandidates(
			alTail(fns),
			plan,
			sigs,
			kinds,
			fmap,
			func() any { if alTruthy(new_2) { return alPut(acc, name, xaAirOptRebuildFn(fn, xaAirListToVec(new_2))) }; return acc }(),
		)
	}
}

// True when `fn` is pure under an empty capability grant: the AIR verifier's capability walk (xa-air-v-caps-eff-blks,
// zero caps, unprivileged) finds no `(cap ...)` / `(caps ...)` attribute, privileged op, unproven-pure dynamic call or
// call of a function holding a capability (`fmap` maps names to functions). Inlining such a body into any caller,
// under any `--caps` grant, adds no capability use to it.
// local
func xaAirM4bInlineCapfreeP(fn any, fmap any) any {
	bs := xaAirFnBlocks(fn)
	return (alTail(xaAirVCapsEffBlks(bs, 0, alLen(bs), nil, 0, fmap, xaAirFnName(fn), 0, nil)) == nil)
}

// The inline plan `acc` with the raw worker of each dual-entry function among `names` (the xa-air-l-dual-target of its
// signature in `sigs`) given its wrapper's plan entry: every direct call of the function enters the worker, so the
// inliner takes the worker there, and a call site it skips still passes `f64` arguments unboxed.
// local
func xaAirM4bInlinePlanDuals(names any, sigs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		w := xaAirLDualTarget(xaSbGetVal(alHead(names), sigs))
		return xaAirM4bInlinePlanDuals(
			alTail(names),
			sigs,
			func() any { if stringp(w) { return alPut(acc, w, alGet(acc, alHead(names))) }; return acc }(),
		)
	}
}

// Thin AIR budget: a normalized private `def-` inlinee of at most 20 instructions over at most 10 blocks (or an
// exported cross-module thin callee of at most 8 instructions over at most 8 blocks).
// local
func xaAirM4bThinFitsP(fn any, privP any) any {
	blocks := xaAirFnBlocks(fn)
	return ((alLen(blocks) <= func() any { if alTruthy(privP) { return 10 }; return 8 }()) &&
		(xaAirOptHInlineCountInstsBlks(blocks, 0, alLen(blocks), 0) <= func() any { if alTruthy(privP) { return 20 }; return 8 }()))
}

// Split the normalized candidates `cands` (names `names`): thin ones join the thin set and inline under the per-caller
// thin cap, other ones stay only when the private screen picked them (plan count >= 1). Returns `(cands . thin)`.
// local
func xaAirM4bInlineThinSplit(names any, cands any, plan any, acc any, thin any) any {
	if (names == nil) {
		return alCons(acc, thin)
	} else {
		nm := alHead(names)
		fn := alGet(cands, nm)
		pv := alGet(plan, nm)
		tp := xaAirM4bThinFitsP(fn, (numberp(pv) && (pv >= 0)))
		return xaAirM4bInlineThinSplit(
			alTail(names),
			cands,
			plan,
			func() any { if (alTruthy(tp) || (numberp(pv) && (pv > 0))) { return alPut(acc, nm, fn) }; return acc }(),
			func() any { if alTruthy(tp) { return alPut(thin, nm, true) }; return thin }(),
		)
	}
}

// The entries of map `m` whose names `keep` holds.
// local
func xaAirM4bInlineSubMap(names any, m any, keep any, acc any) any {
	if (names == nil) {
		return acc
	} else if alHas(keep, alHead(names)) {
		return xaAirM4bInlineSubMap(alTail(names), m, keep, alPut(acc, alHead(names), alGet(m, alHead(names))))
	} else {
		return xaAirM4bInlineSubMap(alTail(names), m, keep, acc)
	}
}

// Collapse thin-to-thin chains once, keeping an expanded body within the private (28/14) or exported (16/12) cap.
// local
func xaAirM4bInlineThinChain(names any, cands any, thin any, tcands any, plan any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		fn := alGet(cands, nm)
		pv := alGet(plan, nm)
		privP := (numberp(pv) && (pv >= 0))
		nf := func() any { if alHas(thin, nm) { return alHead(xaAirM4bInlineAirFns([]any{fn}, tcands, thin, nil)) }; return fn }()
		nbs := xaAirFnBlocks(nf)
		return xaAirM4bInlineThinChain(
			alTail(names),
			cands,
			thin,
			tcands,
			plan,
			alPut(acc, nm, func() any {
				if ((!(alEq(nf, fn))) &&
					(alLen(nbs) <= func() any { if alTruthy(privP) { return 14 }; return 12 }()) &&
					(xaAirOptHInlineCountInstsBlks(nbs, 0, alLen(nbs), 0) <= func() any { if alTruthy(privP) { return 28 }; return 16 }())) {
					return nf
				} else {
					return fn
				}
			}()),
		)
	}
}

// Final candidate set for one compile: the private picks plus thin callees with their thin chains collapsed.
// Returns `(cands . thin)`.
// local
func xaAirM4bInlineFinalCands(cands0 any, plan any) any {
	ct := xaAirM4bInlineThinSplit(mapKeys(cands0), cands0, plan, map[any]any{}, map[any]any{})
	cands := alHead(ct)
	thin := alTail(ct)
	if (alLen(thin) == 0) {
		return ct
	} else {
		return alCons(xaAirM4bInlineThinChain(
			mapKeys(cands),
			cands,
			thin,
			xaAirM4bInlineSubMap(mapKeys(cands), cands, thin, map[any]any{}),
			plan,
			map[any]any{},
		), thin)
	}
}

// Pick an ordinary direct call whose result ABI agrees exactly with the normalized inlinee.
func xaAirM4bInlineCallCandidate(ins any, caller any, candidates any) any {
	args := xaAirInstArgs(ins)
	name := func() any { if alEqual(xaAirInstOp(ins), "call") { return xaAirVCalleeName(args) }; return nil }()
	cand := func() any { if (alTruthy(name) && (!(alEqual(name, xaAirFnName(caller))))) { return alGet(candidates, name) }; return nil }()
	attrs := xaAirInstAttrs(ins)
	dsts := xaAirInstDsts(ins)
	vt := xaAirFnValtbl(caller)
	if (alTruthy(cand) &&
		((attrs == nil) || alEqual(attrs, []any{[]any{"mv-exact", true}})) &&
		(!(alTruthy(xaAirVHasFactP(xaAirInstFacts(ins), "unique")))) &&
		(!(alTruthy(xaAirOptHInlineDstsUniqueP(dsts, vt)))) &&
		alTruthy(xaAirOptHInlineDstsMatchP(dsts, xaAirFnRets(cand))) &&
		alTruthy(xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(cand), vt))) {
		return cand
	} else {
		return nil
	}
}

// Split the original block once per selected call. Never rescan a cloned body, including mutual recursion.
// `ctx` is `(vt cnt used-bnames b-cnt out n-private thin n-thin cold)`: at most 3 private and 16 thin sites per caller,
// and no thin site in a cold block (`cold` marks the original block being scanned), where inlining buys nothing.
func xaAirM4bInlineBlock(ins any, i any, n any, curName any, params any, attrs any, term any, caller any, candidates any, acc any, ctx any) any {
	if (i >= n) {
		return []any{
			alCons(xaAirMkBlk(0, curName, params, xaAirListToVec(reverse(acc)), term, attrs), nth(4, ctx)),
			nth(0, ctx),
			nth(1, ctx),
			nth(2, ctx),
			nth(3, ctx),
			nth(5, ctx),
			nth(7, ctx),
		}
	} else {
		site := alAt(ins, i)
		cand0 := xaAirM4bInlineCallCandidate(site, caller, candidates)
		thinP := alAnd(cand0, func() any { return alHas(nth(6, ctx), xaAirFnName(cand0)) })
		cand := func() any {
			if (cand0 == nil) {
				return nil
			} else if alTruthy(thinP) {
				if ((nth(7, ctx) < 16) && (!(alTruthy(nth(8, ctx))))) {
					return cand0
				} else {
					return nil
				}
			} else if (nth(5, ctx) < 3) {
				return cand0
			} else {
				return nil
			}
		}()
		if (cand == nil) {
			return xaAirM4bInlineBlock(
				ins,
				alWrap((i + 1)),
				n,
				curName,
				params,
				attrs,
				term,
				caller,
				candidates,
				alCons(site, acc),
				ctx,
			)
		} else {
			blocks := xaAirFnBlocks(cand)
			src := xaAirInstSrc(site)
			abn := xaAirOptHInlineAllocBnames(blocks, 0, alLen(blocks), nth(2, ctx), nth(3, ctx), map[any]any{})
			bmap := nth(2, abn)
			post := xaAirOptFreshVar("inljoin", nth(1, abn), nth(0, abn))
			entry := alGet(bmap, xaAirBlkName(alAt(blocks, 0)))
			args := alTail(xaAirInstArgs(site))
			bp := xaAirOptHInlineBindParams(
				xaAirFnParams(cand),
				args,
				src,
				nth(0, ctx),
				xaAirFnValtbl(caller),
				nth(1, ctx),
				map[any]any{},
				acc,
				0,
			)
			jmp := xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), entry, nil}}, src, nil)
			pre := xaAirMkBlk(0, curName, params, xaAirListToVec(reverse(nth(4, bp))), jmp, attrs)
			crpo := alHead(xaAirOptBlksRpo(blocks, xaAirFnBlkidx(cand)))
			cl := xaAirOptHInlineCloneBlksRpo(
				crpo,
				blocks,
				bmap,
				alHead(post),
				xaDwsInlCtx(src, xaAirFnName(cand), alHead(post)),
				nth(0, bp),
				nth(1, bp),
				nth(2, bp),
				nth(3, bp),
				0,
				map[any]any{},
			)
			out := xaAirM4bInlineClones(nth(5, cl), 0, nth(4, cl), alCons(pre, nth(4, ctx)))
			postParams := xaAirM4bInlinePostParams(xaAirInstDsts(site), xaAirInstFacts(site), nil)
			next := []any{
				nth(0, cl),
				nth(2, cl),
				alPut(nth(0, abn), alHead(post), true),
				alTail(post),
				out,
				func() any { if alTruthy(thinP) { return nth(5, ctx) }; return alWrap((nth(5, ctx) + 1)) }(),
				nth(6, ctx),
				func() any { if alTruthy(thinP) { return alWrap((nth(7, ctx) + 1)) }; return nth(7, ctx) }(),
				nth(8, ctx),
			}
			return xaAirM4bInlineBlock(
				ins,
				alWrap((i + 1)),
				n,
				alHead(post),
				postParams,
				nil,
				term,
				caller,
				candidates,
				nil,
				next,
			)
		}
	}
}

// Append cloned CFG blocks in RPO to the reversed output; rebuild assigns the final block IDs.
func xaAirM4bInlineClones(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirM4bInlineClones(blks, alWrap((i + 1)), n, alCons(alGet(blks, i), acc))
	}
}

// Bind the original call result names, including all MV slots, on the continuation block.
func xaAirM4bInlinePostParams(dsts any, facts any, acc any) any {
	if (dsts == nil) {
		return reverse(acc)
	} else {
		d := alHead(dsts)
		return xaAirM4bInlinePostParams(
			alTail(dsts),
			facts,
			alCons([]any{xaAirVDstName(d), xaAirVDstType(d), facts}, acc),
		)
	}
}

// Walk only original blocks and preserve the original function when no call was changed.
func xaAirM4bInlineBlocks(blocks any, i any, n any, caller any, candidates any, ctx any) any {
	if (i >= n) {
		if ((nth(5, ctx) == 0) && (nth(7, ctx) == 0)) {
			return caller
		} else {
			return xaAirOptRebuildFn(caller, xaAirListToVec(reverse(nth(4, ctx))))
		}
	} else {
		blk := alAt(blocks, i)
		ins := xaAirBlkInsts(blk)
		r := xaAirM4bInlineBlock(
			ins,
			0,
			alLen(ins),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirBlkAttrs(blk),
			xaAirBlkTerm(blk),
			caller,
			candidates,
			nil,
			ctx,
		)
		return xaAirM4bInlineBlocks(
			blocks,
			alWrap((i + 1)),
			n,
			caller,
			candidates,
			[]any{
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				nth(0, r),
				nth(5, r),
				nth(6, ctx),
				nth(6, r),
				alAnd(
					(alWrap((i + 1)) < n),
					func() any {
						return xaAirVHasAttrP(xaAirBlkAttrs(alAt(blocks, alWrap((i + 1)))), "cold")
					},
				),
			},
		)
	}
}

// Rewrite one caller with a small per-function expansion budget (`thin` names thin callees) and jump merging,
// skipping callers with zero matching `call` sites before allocating block-name maps.
func xaAirM4bInlineAirOne(fn any, candidates any, thin any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb <= 0) ||
		(!(alTruthy(xaAirOptHInlineHasSiteP(blocks, 0, nb, candidates, xaAirFnName(fn)))))) {
		return fn
	} else {
		nf := xaAirM4bInlineBlocks(
			blocks,
			0,
			nb,
			fn,
			candidates,
			[]any{
				xaAirFnValtbl(fn),
				0,
				xaAirOptHInlineSeedBnames(blocks, 0, nb, map[any]any{}),
				0,
				nil,
				0,
				thin,
				0,
				xaAirVHasAttrP(xaAirBlkAttrs(alAt(blocks, 0)), "cold"),
			},
		)
		if alEq(nf, fn) {
			return fn
		} else {
			return xaAirM4bMergeJumps(nf)
		}
	}
}

// Rewrite callers with a small per-function expansion budget (`thin` names the thin callees), retaining original
// exported definitions.
func xaAirM4bInlineAirFns(fns any, candidates any, thin any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirM4bInlineAirFns(
			alTail(fns),
			candidates,
			thin,
			alCons(xaAirM4bInlineAirOne(alHead(fns), candidates, thin), acc),
		)
	}
}

// Count each terminator edge into a block (`blk-ref`, also inside `sw-arm`) in `cnt`.
// local
func xaAirM4bMjCount(ops any, cnt any) any {
	if (ops == nil) {
		return cnt
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("blk-ref"))) {
		o := alGet(cnt, nth(1, alHead(ops)))
		return xaAirM4bMjCount(
			alTail(ops),
			alPut(cnt, nth(1, alHead(ops)), func() any { if (o == nil) { return 1 }; return alWrap((o + 1)) }()),
		)
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("sw-arm"))) {
		return xaAirM4bMjCount(alCons(nth(2, alHead(ops)), alTail(ops)), cnt)
	} else {
		return xaAirM4bMjCount(alTail(ops), cnt)
	}
}

// True when an instruction of `insts` from `i` on opens or closes a catch or arena region or names a block (`h.case`).
// local
func xaAirM4bMjRegionP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		return (alEqual(op, "h.catch.enter") ||
			alEqual(op, "h.catch.exit") ||
			alEqual(op, "h.arena.enter") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.case"))
	}()) {
		return true
	} else {
		return xaAirM4bMjRegionP(insts, alWrap((i + 1)), n)
	}
}

// True when no instruction of `insts` from `i` on is pinned (`h.refine` or a flag-4 op): the AIR verifier keeps those
// in the leading prefix of their own block, justified by its entry edge.
// local
func xaAirM4bMjUnpinnedP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		op := xaAirInstOp(alVecRef(insts, i))
		info := xaAirOpInfo(op)
		return ((info == nil) || alEqual(alStr(op), "h.refine") || (!((xaAirVOpFlags(info) & 4) == 0)))
	}()) {
		return nil
	} else {
		return xaAirM4bMjUnpinnedP(insts, alWrap((i + 1)), n)
	}
}

// Predecessor-edge count of every block name, and whether some instruction opens a region or names a block (such a
// function is left alone). Returns `(cnt . region)`.
// local
func xaAirM4bMjScan(blocks any, b any, nb any, cnt any, region any) any {
	if (b >= nb) {
		return alCons(cnt, region)
	} else {
		blk := alVecRef(blocks, b)
		term := xaAirBlkTerm(blk)
		insts := xaAirBlkInsts(blk)
		return xaAirM4bMjScan(
			blocks,
			alWrap((b + 1)),
			nb,
			func() any { if (term == nil) { return cnt }; return xaAirM4bMjCount(xaAirTermArgs(term), cnt) }(),
			alOr(region, func() any { return xaAirM4bMjRegionP(insts, 0, alLen(insts)) }),
		)
	}
}

// True when every fact of `pfs` (a block parameter's facts) is `equal` to one of `afs` (its argument's facts).
// local
func xaAirM4bMjFactsInP(pfs any, afs any) any {
	if (pfs == nil) {
		return true
	} else if alTruthy(xaAirM4bMjMemP(alHead(pfs), afs)) {
		return xaAirM4bMjFactsInP(alTail(pfs), afs)
	} else {
		return nil
	}
}

// True when `x` is `equal` to an element of `xs`.
// local
func xaAirM4bMjMemP(x any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xaAirM4bMjMemP(x, alTail(xs))
	}
}

// Facts value `nm` is known to carry: its value-table facts, plus the kind an `h.check` defining it proves (the check
// traps otherwise), which AIR-H facts only record later.
// local
func xaAirM4bMjArgFacts(nm any, vt any, blocks any) any {
	ve := xaAirVValEntry(nm, vt)
	fs := nth(2, ve)
	ins := func() any { if (pairp(ve) && alEqual(nth(5, ve), "h.check") && numberp(nth(3, ve)) && numberp(nth(4, ve))) { return alVecRef(xaAirBlkInsts(alVecRef(blocks, nth(3, ve))), nth(4, ve)) }; return nil }()
	a0 := func() any { if (ins == nil) { return nil }; return alHead(xaAirInstArgs(ins)) }()
	k := func() any { if (pairp(a0) && alEq(xaAirVOpTag(a0), alSym("imm-kind"))) { return alStr(xaAirVOpArg1(a0)) }; return nil }()
	if (k == nil) {
		return fs
	} else if alEqual(k, "fix") {
		return alCons("fix", fs)
	} else {
		return alCons([]any{"kind", k}, fs)
	}
}

// Bind the parameters `ps` of a block being absorbed to its edge arguments `args` (resolved through the substitution
// built so far) in `subst`; nil when an argument is not a variable or is not known (`xa-air-m4b-mj-arg-facts`) to carry
// a fact its parameter carries, so no fact is ever lost.
// local
func xaAirM4bMjBind(ps any, args any, vt any, blocks any, subst any) any {
	a := func() any { if pairp(args) { return xaAirOptSubstResolve(alHead(args), subst, 0) }; return nil }()
	if ((ps == nil) && (args == nil)) {
		return subst
	} else if ((ps == nil) || (args == nil)) {
		return nil
	} else if (!(alEq(xaAirVOpTag(a), alSym("var")))) {
		return nil
	} else if (!(alTruthy(xaAirM4bMjFactsInP(nth(2, alHead(ps)), xaAirM4bMjArgFacts(xaAirVOpArg1(a), vt, blocks))))) {
		return nil
	} else {
		return xaAirM4bMjBind(alTail(ps), alTail(args), vt, blocks, alPut(subst, nth(0, alHead(ps)), a))
	}
}

// Index of the block that terminator `term` of block `self` may absorb: the target of an unconditional `jump` that no
// other edge enters, holding no pinned instruction, and neither the entry, a handler nor a loop header; else nil.
// local
func xaAirM4bMjTarget(term any, self any, entry any, blocks any, blkidx any, cnt any, absorbed any) any {
	targs := func() any { if ((!(term == nil)) && alEqual(alStr(xaAirTermOp(term)), "jump")) { return xaAirTermArgs(term) }; return nil }()
	r := func() any {
		if (pairp(targs) &&
			(alTail(targs) == nil) &&
			pairp(alHead(targs)) &&
			alEq(alHead(alHead(targs)), alSym("blk-ref"))) {
			return alHead(targs)
		} else {
			return nil
		}
	}()
	nm := func() any { if (r == nil) { return nil }; return nth(1, r) }()
	ci := func() any { if (nm == nil) { return nil }; return alGet(blkidx, nm) }()
	c := func() any { if (ci == nil) { return nil }; return alVecRef(blocks, ci) }()
	if ((!(c == nil)) &&
		(!(alEqual(nm, self))) &&
		(!(alEqual(nm, entry))) &&
		alEqual(alGet(cnt, nm), 1) &&
		(!(alHas(absorbed, ci))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(c), "handler")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(c), "loop-header")))) &&
		alTruthy(xaAirM4bMjUnpinnedP(xaAirBlkInsts(c), 0, alLen(xaAirBlkInsts(c))))) {
		return ci
	} else {
		return nil
	}
}

// Absorb the chain of single-entry jump targets that follows block `self` (reversed instructions `insts-rev`, current
// terminator `term`), at most `fuel` blocks. Returns `(insts-rev term absorbed subst)`.
// local
func xaAirM4bMjChain(self any, instsRev any, term any, blocks any, blkidx any, entry any, cnt any, vt any, absorbed any, subst any, fuel any) any {
	ci := func() any { if (fuel <= 0) { return nil }; return xaAirM4bMjTarget(term, self, entry, blocks, blkidx, cnt, absorbed) }()
	c := func() any { if (ci == nil) { return nil }; return alVecRef(blocks, ci) }()
	s2 := func() any { if (c == nil) { return nil }; return xaAirM4bMjBind(xaAirBlkParams(c), nth(2, alHead(xaAirTermArgs(term))), vt, blocks, subst) }()
	if (s2 == nil) {
		return []any{instsRev, term, absorbed, subst}
	} else {
		return xaAirM4bMjChain(
			self,
			xaAirOptVecToRevList(xaAirBlkInsts(c), 0, alLen(xaAirBlkInsts(c)), instsRev),
			xaAirBlkTerm(c),
			blocks,
			blkidx,
			entry,
			cnt,
			vt,
			alPut(absorbed, ci, true),
			s2,
			alWrap((fuel - 1)),
		)
	}
}

// Visit the blocks of `rpo` in order, each absorbing its chain (absorbed blocks are skipped; a block's only
// predecessor precedes it in RPO). Returns `(rewritten-map absorbed subst)`.
// local
func xaAirM4bMjLoop(rpo any, blocks any, blkidx any, entry any, cnt any, vt any, out any, absorbed any, subst any) any {
	if (rpo == nil) {
		return []any{out, absorbed, subst}
	} else if alHas(absorbed, alHead(rpo)) {
		return xaAirM4bMjLoop(alTail(rpo), blocks, blkidx, entry, cnt, vt, out, absorbed, subst)
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirM4bMjChain(
			xaAirBlkName(blk),
			xaAirOptVecToRevList(insts, 0, alLen(insts), nil),
			xaAirBlkTerm(blk),
			blocks,
			blkidx,
			entry,
			cnt,
			vt,
			absorbed,
			subst,
			64,
		)
		return xaAirM4bMjLoop(
			alTail(rpo),
			blocks,
			blkidx,
			entry,
			cnt,
			vt,
			func() any {
				if alEq(nth(1, r), xaAirBlkTerm(blk)) {
					return out
				} else {
					return alPut(out, b, xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						xaAirListToVec(reverse(nth(0, r))),
						nth(1, r),
						xaAirBlkAttrs(blk),
					))
				}
			}(),
			nth(2, r),
			nth(3, r),
		)
	}
}

// Blocks `b`..`nb`-1 with the rewritten ones of `out`, dropping the absorbed ones.
// local
func xaAirM4bMjKeep(blocks any, b any, nb any, out any, absorbed any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else if alHas(absorbed, b) {
		return xaAirM4bMjKeep(blocks, alWrap((b + 1)), nb, out, absorbed, acc)
	} else {
		return xaAirM4bMjKeep(
			blocks,
			alWrap((b + 1)),
			nb,
			out,
			absorbed,
			alCons(func() any {
				o := alGet(out, b)
				if (o == nil) {
					return alVecRef(blocks, b)
				} else {
					return o
				}
			}(), acc),
		)
	}
}

// In a function the M4b inliner rewrote, merge every block that a single unconditional `jump` enters into the block
// ending in that jump, binding its parameters to the edge arguments. Inlining splits the caller around each clone; this
// removes the split, the clone's entry-to-body hand-off and a single-return continuation, so the f64 join analysis
// (`xa-air-h2l-fp-select`) sees no single-entry parameter that would keep an inlined helper's float boxed. A function
// with a catch, arena or `h.case` region is left unchanged.
// local
func xaAirM4bMergeJumps(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	blkidx := xaAirFnBlkidx(fn)
	sc := xaAirM4bMjScan(blocks, 0, nb, map[any]any{}, nil)
	r := func() any {
		if alTruthy(alTail(sc)) {
			return []any{nil, map[any]any{}, nil}
		} else {
			return xaAirM4bMjLoop(
				alHead(xaAirOptBlksRpo(blocks, blkidx)),
				blocks,
				blkidx,
				xaAirBlkName(alVecRef(blocks, 0)),
				alHead(sc),
				xaAirFnValtbl(fn),
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
		}
	}()
	if (alLen(nth(1, r)) == 0) {
		return fn
	} else {
		kept := xaAirM4bMjKeep(blocks, 0, nb, nth(0, r), nth(1, r), nil)
		return xaAirM4bF64Clean(
			xaAirOptRebuildFn(fn, xaAirOptApplySubstBlks(kept, 0, alLen(kept), nth(2, r), nil)),
			nil,
		)
	}
}

// Direct-spine AST node weight walker skipping atoms and single-tail pushes, capping at `lim`.
// local
func xaAirExprWeightWalk(x any, stk any, w int64, lim int64) int64 {
	if (w >= lim) {
		return w
	} else if pairp(x) {
		hd := alHead(x)
		tl := alTail(x)
		if alEq(hd, alSym("quote")) {
			w2 := alWrap((w + 2))
			if ((w2 >= lim) || (stk == nil)) {
				return w2
			} else {
				return xaAirExprWeightWalk(alHead(stk), alTail(stk), w2, lim)
			}
		} else if pairp(hd) {
			return xaAirExprWeightWalk(
				hd,
				func() any { if pairp(tl) { return alCons(tl, stk) }; return stk }(),
				alWrap((w + 1)),
				lim,
			)
		} else if pairp(tl) {
			return xaAirExprWeightWalk(tl, stk, alWrap((w + 1)), lim)
		} else if (stk == nil) {
			return alWrap((w + 1))
		} else {
			return xaAirExprWeightWalk(alHead(stk), alTail(stk), alWrap((w + 1)), lim)
		}
	} else if (stk == nil) {
		return w
	} else {
		return xaAirExprWeightWalk(alHead(stk), alTail(stk), w, lim)
	}
}

// Estimate unquoted AST node weight of an expression, skipping inside `(quote ...)` and capping at `lim`.
func xaAirExprWeightLoop(stk any, w any, lim any) any {
	if ((stk == nil) || (w >= lim)) {
		return w
	} else {
		return xaAirExprWeightWalk(alHead(stk), alTail(stk), w, lim)
	}
}

// Compute unquoted AST compilation weight for a scanned definition record `(fname params retcnt caps body ...)`.
func xaAirDefWeight(d any) any {
	return xaAirExprWeightLoop([]any{nth(4, d)}, 1, 2500)
}

// Sum AIR block instruction counts across a function's block vector to weight parallel compilation chunks.
func xaAirHfnBlksWeight(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirHfnBlksWeight(
			blks,
			alWrap((i + 1)),
			n,
			alWrap((acc + alWrap((2 + alLen(xaAirBlkInsts(alAt(blks, i))))))),
		)
	}
}

// Compute total AIR instruction weight for an already-lowered AIR-H function (or `'ptw-l` pre-lowered entry).
func xaAirHfnWeight(afn any) any {
	blks := xaAirFnBlocks(func() any { if alEq(alHead(afn), alSym("ptw-l")) { return alTail(afn) }; return afn }())
	return xaAirHfnBlksWeight(blks, 0, alLen(blks), 1)
}

// Sum total AIR-H instruction counts across a list of lowered functions for O(n) inline size guarding.
func xaAirM4bCountFnsInsts(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirM4bCountFnsInsts(alTail(fns), alWrap((acc + xaAirHfnWeight(alHead(fns)))))
	}
}

// Stable descending merge of two `(weight . item)` lists sorted by non-increasing fixnum weight.
func xaAirWmergeDesc(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(a)) >= alHead(alHead(b))) {
		return xaAirWmergeDesc(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirWmergeDesc(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Merge adjacent pairs of descending sorted runs into a single pass of bottom-up merge sort.
func xaAirWmergePassDesc(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaAirWmergePassDesc(
			alTail(alTail(runs)),
			alCons(xaAirWmergeDesc(alHead(runs), nth(1, runs), nil), acc),
		)
	}
}

// Split `(weight . item)` pairs into maximal non-increasing runs for bottom-up natural merge sort.
func xaAirWrunsDesc(xs any, curRev any, runs any) any {
	if (xs == nil) {
		return reverse(func() any { if (curRev == nil) { return runs }; return alCons(reverse(curRev), runs) }())
	} else if ((curRev == nil) || (alHead(alHead(curRev)) >= alHead(alHead(xs)))) {
		return xaAirWrunsDesc(alTail(xs), alCons(alHead(xs), curRev), runs)
	} else {
		return xaAirWrunsDesc(alTail(xs), []any{alHead(xs)}, alCons(reverse(curRev), runs))
	}
}

// Repeatedly merge descending run lists until a single globally sorted list remains.
func xaAirWmsortRunsDesc(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirWmsortRunsDesc(xaAirWmergePassDesc(runs, nil))
	}
}

// Deterministically sort `(weight . item)` pairs by non-increasing fixnum weight (preserving input order on ties).
func xaAirWsortDesc(xs any) any {
	return xaAirWmsortRunsDesc(xaAirWrunsDesc(xs, nil, nil))
}

// Attach unquoted AST weights to scanned defs in module order.
func xaAirWeightDefsLoop(defs any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		return xaAirWeightDefsLoop(alTail(defs), alCons(alCons(xaAirDefWeight(d), d), acc))
	}
}

// Attach AIR instruction weights to lowered AIR-H functions in module order.
func xaAirWeightHfnsLoop(hfns any, acc any) any {
	if (hfns == nil) {
		return reverse(acc)
	} else {
		f := alHead(hfns)
		return xaAirWeightHfnsLoop(alTail(hfns), alCons(alCons(xaAirHfnWeight(f), f), acc))
	}
}

// Maps each pre-certification function name to its original weight so LPT chunking preserves exact baseline layout.
// local
// !unique: acc: !map, -> !map
func xaAirHfnWeightMap(hfns any, acc map[any]any) map[any]any {
	if (hfns == nil) {
		return acc
	} else {
		f := alHead(hfns)
		return xaAirHfnWeightMap(alTail(hfns), alPut(acc, xaAirFnName(f), xaAirHfnWeight(f)))
	}
}

// Pairs each function in `hfns` with its pre-certification weight from `wmap` (falling back to current weight).
// local
func xaAirWeightHfnsOrigLoop(hfns any, wmap any, acc any) any {
	if (hfns == nil) {
		return reverse(acc)
	} else {
		f := alHead(hfns)
		af := func() any { if alEq(alHead(f), alSym("ptw-l")) { return alTail(f) }; return f }()
		w0 := alGet(wmap, xaAirFnName(af))
		return xaAirWeightHfnsOrigLoop(
			alTail(hfns),
			wmap,
			alCons(alCons(func() any { if (w0 == nil) { return xaAirHfnWeight(af) }; return w0 }(), f), acc),
		)
	}
}

// Find the bucket index in `[0, k)` with minimum current load (breaking ties by smallest index).
func xaAirLptMinIdx(loads any, i any, k any, bestI any, bestV any) any {
	if (i >= k) {
		return bestI
	} else {
		v := alVecRef(loads, i)
		if (v < bestV) {
			return xaAirLptMinIdx(loads, alWrap((i + 1)), k, i, v)
		} else {
			return xaAirLptMinIdx(loads, alWrap((i + 1)), k, bestI, bestV)
		}
	}
}

// Greedily assign descending weighted items to the lightest of `k` buckets (deterministic LPT scheduling).
func xaAirLptAssign(witems any, loads any, bmap any, k any) any {
	if (witems == nil) {
		return alCons(loads, bmap)
	} else {
		wi := alHead(witems)
		w := alHead(wi)
		it := alTail(wi)
		bi := xaAirLptMinIdx(loads, 1, k, 0, alVecRef(loads, 0))
		nloads := i64VecSet(loads, bi, alWrap((alVecRef(loads, bi) + w)))
		cur := xaSbGetVal(bi, bmap)
		nbmap := xaSbPut(bi, alCons(it, cur), bmap)
		return xaAirLptAssign(alTail(witems), nloads, nbmap, k)
	}
}

// Collect non-empty LPT buckets as `(load . forward-items)` pairs for heaviest-first work-stealing ordering.
func xaAirLptCollect(loads any, bmap any, i any, k any, acc any) any {
	if (i >= k) {
		return reverse(acc)
	} else {
		rev := xaSbGetVal(i, bmap)
		if (rev == nil) {
			return xaAirLptCollect(loads, bmap, alWrap((i + 1)), k, acc)
		} else {
			return xaAirLptCollect(
				loads,
				bmap,
				alWrap((i + 1)),
				k,
				alCons(alCons(alVecRef(loads, i), reverse(rev)), acc),
			)
		}
	}
}

// Strip total-load keys from sorted LPT buckets to produce the final chunk list (heaviest chunk first).
func xaAirLptStripLoads(wbuckets any, acc any) any {
	if (wbuckets == nil) {
		return reverse(acc)
	} else {
		return xaAirLptStripLoads(alTail(wbuckets), alCons(alTail(alHead(wbuckets)), acc))
	}
}

// Scan `!i64-vec` `loads[i..k)` for the lightest bucket, update `loads` and `!map` `bmap` in place, and continue `xa-air-lpt-assign-u`.
// local
// !unique: loads: !i64-vec, bmap: !map
func xaAirLptScanU(witems any, loads []int64, bmap map[any]any, i int64, k int64, bi int64, bv int64) any {
	if (i >= k) {
		wi := alHead(witems)
		nw := alWrap((bv + alHead(wi)))
		cur := alGet(bmap, bi)
		return xaAirLptAssignU(
			alTail(witems),
			i64VecSet(loads, bi, nw),
			alPut(bmap, bi, alCons(alTail(wi), cur)),
			k,
		)
	} else {
		v := alVecRef(loads, i)
		if (v < bv) {
			return xaAirLptScanU(witems, loads, bmap, alWrap((i + 1)), k, i, v)
		} else {
			return xaAirLptScanU(witems, loads, bmap, alWrap((i + 1)), k, bi, bv)
		}
	}
}

// Greedily assign descending weighted items to the lightest of `k` buckets using in-place `!i64-vec` and `!map` updates.
// local
// !unique: loads: !i64-vec, bmap: !map
func xaAirLptAssignU(witems any, loads []int64, bmap map[any]any, k int64) any {
	if (witems == nil) {
		return alCons(loads, bmap)
	} else {
		v0 := alVecRef(loads, 0)
		return xaAirLptScanU(witems, loads, bmap, 1, k, 0, v0)
	}
}

// Partition weighted items into up to `nchunks` (clamped >= 1) deterministic LPT buckets ordered heaviest-first for `pmap-vec`.
func xaAirLptPartition(witems any, nchunks any) any {
	if (witems == nil) {
		return nil
	} else {
		n := xaListLen(witems)
		nc := func() any { if (nchunks < 1) { return 1 }; return nchunks }()
		k := func() any { if (n < nc) { return n }; return nc }()
		sorted := xaAirWsortDesc(witems)
		var loads []int64 = i64VecMake(k, 0) // !unique
		var bmap map[any]any = map[any]any{} // !unique
		res := xaAirLptAssignU(sorted, loads, bmap, k)
		rawB := xaAirLptCollect(alHead(res), alTail(res), 0, k, nil)
		return xaAirLptStripLoads(xaAirWsortDesc(rawB), nil)
	}
}

// Choose deterministic user chunk count: compiler-scale unified-JIT builds use 64 chunks so each chunk stays
// L3-resident inside the 16 MiB worker nursery and avoids wave-tail stragglers; all non-JIT builds keep exact layout.
func xaAirChooseNchunks(n any, unifiedJitP any) any {
	if (alTruthy(unifiedJitP) && (n >= 4096)) {
		return 64
	} else if (n >= 256) {
		return 16
	} else if (n >= 48) {
		if alTruthy(unifiedJitP) {
			return 11
		} else {
			return 12
		}
	} else if alTruthy(unifiedJitP) {
		return 7
	} else {
		return 8
	}
}

// Lower a list of scanned definitions to AIR-H, using LPT-balanced parallel chunks from 64 defs on.
func xaAirM4bLowerDefsPar(defs any, sigs any, topFn any, pureClo any) any {
	n := xaListLen(defs)
	if (n >= 64) {
		k := func() any { if (n >= 160) { return 16 }; return 8 }()
		chunks := xaAirLptPartition(xaAirWeightDefsLoop(defs, nil), k)
		tasks := xaAirMkLowerTasks(chunks, 0, sigs, topFn, pureClo, nil)
		return xaAirMergeLowerChunks(pmapVec(xaAirParLowerChunk, tasks), 0, nil, nil)
	} else {
		r := xaAirParLowerChunk([]any{0, defs, sigs, topFn, pureClo})
		if alTruthy(xaAirErrP(r)) {
			panic(alTail(r))
		} else {
			return alTail(r)
		}
	}
}

// Pack LPT def chunks into a vector of `xa-air-par-lower-chunk` tasks with disjoint data-label base IDs.
func xaAirMkLowerTasks(chunks any, idx any, sigs any, topFn any, pureClo any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirMkLowerTasks(
			alTail(chunks),
			alWrap((idx + 1)),
			sigs,
			topFn,
			pureClo,
			alCons([]any{(alWrap((idx + 1)) * 1000000), alHead(chunks), sigs, topFn, pureClo}, acc),
		)
	}
}

// Prove a private definition has no remaining direct call, tail call, or closure reference.
func xaAirM4bInlineLiveName(op any, args any, candidates any, live any) any {
	if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "h.clo.new")) {
		name := xaAirVCalleeName(args)
		if alHas(candidates, name) {
			return alPut(live, name, true)
		} else {
			return live
		}
	} else {
		return live
	}
}

// Accumulate candidate references in one lowered instruction vector.
func xaAirM4bInlineLiveInsts(ins any, i any, n any, candidates any, live any) any {
	if (i >= n) {
		return live
	} else {
		in := alAt(ins, i)
		return xaAirM4bInlineLiveInsts(
			ins,
			alWrap((i + 1)),
			n,
			candidates,
			xaAirM4bInlineLiveName(xaAirInstOp(in), xaAirInstArgs(in), candidates, live),
		)
	}
}

// Include terminators so a surviving tail call keeps its target and closure metadata.
func xaAirM4bInlineLiveBlocks(blocks any, i any, n any, candidates any, live any) any {
	if (i >= n) {
		return live
	} else {
		b := alAt(blocks, i)
		ins := xaAirBlkInsts(b)
		term := xaAirBlkTerm(b)
		next := xaAirM4bInlineLiveName(xaAirTermOp(term), xaAirTermArgs(term), candidates, live)
		return xaAirM4bInlineLiveBlocks(
			blocks,
			alWrap((i + 1)),
			n,
			candidates,
			xaAirM4bInlineLiveInsts(ins, 0, alLen(ins), candidates, next),
		)
	}
}

// Scan all rewritten functions, including top-level and lifted closures, before filtering any definitions.
func xaAirM4bInlineLiveFns(fns any, candidates any, live any) any {
	if (fns == nil) {
		return live
	} else {
		blocks := xaAirFnBlocks(alHead(fns))
		return xaAirM4bInlineLiveFns(
			alTail(fns),
			candidates,
			xaAirM4bInlineLiveBlocks(blocks, 0, alLen(blocks), candidates, live),
		)
	}
}

// Keep emitted code in order; retain runtime hooks even when they have no source-level callers.
func xaAirM4bInlineShakeFns(fns any, candidates any, live any, dead any, kept any) any {
	if (fns == nil) {
		return alCons(reverse(kept), dead)
	} else {
		fn := alHead(fns)
		name := xaAirFnName(fn)
		if (alHas(candidates, name) &&
			(!(alHas(live, name))) &&
			(!alTruthy(xaFpStdHookP(name))) &&
			(!alTruthy(xaAirRtJitFnNameP(name)))) {
			return xaAirM4bInlineShakeFns(alTail(fns), candidates, live, alPut(dead, name, true), kept)
		} else {
			return xaAirM4bInlineShakeFns(alTail(fns), candidates, live, dead, alCons(fn, kept))
		}
	}
}

// Drop closure and backtrace data for the private definitions removed from codegen.
func xaAirM4bInlineKeepOrd(names any, dead any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaAirM4bInlineKeepOrd(
			alTail(names),
			dead,
			func() any { if alHas(dead, alHead(names)) { return acc }; return alCons(alHead(names), acc) }(),
		)
	}
}

// Keep just the codegen flags and literal IDs that M4b fused workers consume; the parent retains analysis state.
func xaAirM4bWorkerCmod(mod any, prof any) any {
	return makeXaCmod(
		nil,
		nil,
		xaCmodXcmid(mod),
		func() any { if alTruthy(prof) { return xaCmodXcmfuns(mod) }; return nil }(),
		nil,
		nil,
		nil,
		nil,
		nil,
		xaCmodXcmsyms(mod),
		nil,
		xaCmodXcmstrs(mod),
		nil,
		xaCmodXcmbigs(mod),
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		xaCmodXcmprof(mod),
		xaCmodXcmobjpfx(mod),
		xaCmodXcmpure(mod),
		xaCmodO2P(mod),
		xaCmodXcmqlbls(mod),
		xaCmodXcmdbg(mod),
	)
}

// Fused M4b parallel worker: lowers a slice of defs to AIR, specializes known local closures when inline-p is set,
// registers lifted lambdas, and compiles each function into a packed x86-64 chunk.
func xaAirM4bParFusedChunk(task any) any {
	k := nth(0, task)
	baseId := nth(1, task)
	baseDid := nth(2, task)
	chunkDefs := nth(3, task)
	cmodp := nth(4, task)
	fnSigs := nth(5, task)
	flmIn := nth(6, task)
	fnLblMap0 := func() any { if ((!(flmIn == nil)) && alHas(flmIn, alSym("xa-fpx-preconditions"))) { return flmIn }; return xaBeX64FpxLabelMap(flmIn) }()
	topFn := nth(7, task)
	wopts := nth(8, task)
	initJitP := nth(0, wopts)
	prof := nth(1, wopts)
	inlineP := nth(2, wopts)
	pureClo := nth(3, wopts)
	wt4 := alTail(alTail(alTail(alTail(wopts))))
	hoistBclo := func() any { if pairp(wt4) { return alHead(wt4) }; return nil }()
	hoistTgt := func() any { if (pairp(wt4) && pairp(alTail(wt4))) { return alHead(alTail(wt4)) }; return nil }()
	o1Ctx := func() any { if (pairp(wt4) && pairp(alTail(wt4)) && pairp(alTail(alTail(wt4)))) { return alHead(alTail(alTail(wt4))) }; return nil }()
	st0 := xaAirLMkSt(fnSigs, map[any]any{}, nil, baseDid)
	st0a := xaAirLStSetOpts(st0, pureClo, nil, nil, topFn)
	lr := xaAirLLowerDefsLoop(chunkDefs, st0a, nil)
	if alTruthy(xaAirErrP(lr)) {
		panic(alTail(lr))
	} else {
		hfuncs0 := alHead(alTail(lr))
		chunkData := alTail(alTail(lr))
		leafData := func() any { if (o1Ctx == nil) { return nil }; return nth(2, o1Ctx) }()
		dm0 := xaAirBuildDataMapLoop(chunkData, map[any]any{})
		dataMap := func() any { if (leafData == nil) { return dm0 }; return xaAirBuildDataMapLoop(leafData, dm0) }()
		dk0 := xaAirH2lBuildDataKinds(chunkData, map[any]any{})
		dataKinds := func() any { if (leafData == nil) { return dk0 }; return xaAirH2lBuildDataKinds(leafData, dk0) }()
		hfuncs1 := func() any {
			if alTruthy(inlineP) {
				return xaAirOptHKnownCloLocal(hfuncs0)
			} else if (!(o1Ctx == nil)) {
				return xaAirM4bO1ChunkOpt(hfuncs0, o1Ctx, dataKinds)
			} else {
				return hfuncs0
			}
		}()
		objpfx := xaCat3("_c", alStr(k), "_")
		fnLblMap := xaAirRegLiftedLamsPfxLoop(hfuncs1, fnLblMap0, objpfx, 0)
		m0 := xaCmodUpd(
			cmodp,
			_code,
			nil,
			_cold,
			nil,
			_id,
			baseId,
			_lams,
			nil,
			_symord,
			nil,
			_strord,
			nil,
			_bigord,
			nil,
			_quos,
			nil,
			_data,
			xaAirEmitLamClosLoop(hfuncs1, fnLblMap, topFn, fnLblMap0, nil),
			_dbg,
			xaDwsDbgWorker(xaCmodXcmdbg(cmodp), baseId),
		)
		bcloTbl := func() any {
			if alTruthy(initJitP) {
				return map[any]any{}
			} else if (!(hoistBclo == nil)) {
				return hoistBclo
			} else {
				return xaAirRtBcloTable()
			}
		}()
		target := func() any { if (hoistTgt == nil) { return xaAirRaTargetX64() }; return hoistTgt }()
		pctx := func() any { if (prof == nil) { return nil }; return alCons(xaCmodXcmfuns(m0), topFn) }()
		res := xaAirM4bParFusedChunkLoop(
			hfuncs1,
			dataKinds,
			fnLblMap,
			dataMap,
			bcloTbl,
			m0,
			xaStreamNew(0, nil),
			nil,
			target,
			initJitP,
			map[any]any{},
			nil,
			map[any]any{},
			nil,
			pctx,
			nil,
		)
		mf := nth(0, res)
		csst := nth(1, res)
		sdefs := nth(2, res)
		jit0 := nth(3, res)
		bseen0 := nth(4, res)
		bacc0 := nth(5, res)
		rtRefs := nth(6, res)
		b1 := func() any { if (alTruthy(jit0) || (chunkData == nil)) { return alCons(bseen0, bacc0) }; return xaAirM4bScanSexpBclos(chunkData, bcloTbl, bseen0, bacc0) }()
		mfd := xaCmodXcmdata(mf)
		mfq := xaCmodXcmquos(mf)
		b2 := func() any { if (alTruthy(jit0) || (mfd == nil)) { return b1 }; return xaAirM4bScanSexpBclos(mfd, bcloTbl, alHead(b1), alTail(b1)) }()
		b3 := func() any { if (alTruthy(jit0) || (mfq == nil)) { return b2 }; return xaAirM4bScanSexpBclos(mfq, bcloTbl, alHead(b2), alTail(b2)) }()
		bclos := func() any { if alTruthy(jit0) { return nil }; return reverse(alTail(b3)) }()
		jitF := alOr(jit0, func() any { return xaAirM4bAnyFullRuntimeRefP(bclos) })
		cpos0 := alHead(csst)
		cpad := func() any { if alTruthy(xaCmodO2P(mf)) { return xaAlign32Pad(cpos0) }; return 0 }()
		cpos := alWrap((cpos0 + cpad))
		cacc := xaPushNops(cpad, nth(2, csst))
		packed := xaParPackCacc(cacc, 0, nil, nil)
		pchunk := []any{
			cpos,
			nth(0, packed),
			nth(1, packed),
			nth(2, packed),
			sdefs,
			xaCmodXcmcold(mf),
			xaCmodXcmsymord(mf),
			xaCmodXcmstrord(mf),
			xaCmodXcmbigord(mf),
			mfq,
			mfd,
			xaCmodXcmdbg(mf),
		}
		return []any{pchunk, jitF, bclos, func() any { if alTruthy(jitF) { return nil }; return rtRefs }()}
	}
}

// Sum cons-cell counts of all static quote images (`>= xa-qs-min-cells` cells) in `(qid . qv)` list `quos`.
// local
func xaAirM4bQsCellsSum(quos any, acc any) any {
	if (quos == nil) {
		return acc
	} else {
		qv := alTail(alHead(quos))
		n := func() any { if pairp(qv) { return xaQsCellsLoop([]any{qv}, 0) }; return -1 }()
		return xaAirM4bQsCellsSum(
			alTail(quos),
			func() any { if (n >= xaQsMinCells()) { return alWrap((acc + n)) }; return acc }(),
		)
	}
}

// True when `call.rt` callee `rtn` always allocates and returns a fresh boxed `f64` value (`rt_b_f64` is excluded
// because it returns an existing `f64` argument unchanged, preserving `eq` identity).
// local
func xaAirM4bF64RtFreshP(op any, args any) any {
	return alAnd(
		alEqual(op, "call.rt"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(
						alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
						func() any {
							return func() any {
								rtn := alStr(xaAirVOpArg1(alHead(args)))
								return (alEqual(rtn, "rt_b_f64_add") ||
									alEqual(rtn, "rt_b_f64_sub") ||
									alEqual(rtn, "rt_b_f64_mul") ||
									alEqual(rtn, "rt_b_f64_div") ||
									alEqual(rtn, "rt_b_f64_sqrt") ||
									alEqual(rtn, "rt_b_f64_floor") ||
									alEqual(rtn, "rt_b_f64_ceil") ||
									alEqual(rtn, "rt_b_f64_trunc") ||
									alEqual(rtn, "rt_b_f64_vec_ref") ||
									alEqual(rtn, "rt_b_f32_vec_ref"))
							}()
						},
					)
				},
			)
		},
	)
}

// True when `call.rt` callee `rtn` is guaranteed to return a boxed `f64` value (may alias its input, e.g. `rt_b_f64`).
// local
func xaAirM4bF64RtKnownP(op any, args any) any {
	return alOr(
		xaAirM4bF64RtFreshP(op, args),
		func() any {
			return (alEqual(op, "call.rt") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_f64"))
		},
	)
}

// True when instruction `(op args)` consumes boxed `f64` operands without observing `eq` identity or escaping them.
// When `allow-unbox-p` is nil, `h.f64.unbox` is treated as escaping so Rule 2(b) leaves box->unbox chains for Rule 1.
// local
func xaAirM4bF64RtSafeUseP(op any, args any, allowUnboxP any) any {
	return alOr(
		alAnd(allowUnboxP, func() any { return alEqual(op, "h.f64.unbox") }),
		func() any {
			return alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")),
								func() any {
									return func() any {
										rtn := alStr(xaAirVOpArg1(alHead(args)))
										return (alEqual(rtn, "rt_b_f64_add") ||
											alEqual(rtn, "rt_b_f64_sub") ||
											alEqual(rtn, "rt_b_f64_mul") ||
											alEqual(rtn, "rt_b_f64_div") ||
											alEqual(rtn, "rt_b_f64_sqrt") ||
											alEqual(rtn, "rt_b_f64_floor") ||
											alEqual(rtn, "rt_b_f64_ceil") ||
											alEqual(rtn, "rt_b_f64_trunc") ||
											alEqual(rtn, "rt_b_f64_lt") ||
											alEqual(rtn, "rt_b_f64_gt") ||
											alEqual(rtn, "rt_b_f64_eq") ||
											alEqual(rtn, "rt_b_f64_to_int") ||
											alEqual(rtn, "rt_b_f64_vec_set") ||
											alEqual(rtn, "rt_b_f32_vec_set"))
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

// Record every variable referenced in operand list `ops` (including inside `blk-ref` and `sw-arm`) into `esc`.
// local
func xaAirM4bMarkOps(ops any, esc any) any {
	if (ops == nil) {
		return esc
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if alEq(tg, alSym("var")) {
			return xaAirM4bMarkOps(alTail(ops), alPut(esc, xaAirVOpArg1(o), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirM4bMarkOps(xaAppendFast(nth(2, o), alTail(ops)), esc)
		} else if (pairp(o) && alEq(alHead(o), alSym("sw-arm"))) {
			return xaAirM4bMarkOps(alCons(nth(2, o), alTail(ops)), esc)
		} else {
			return xaAirM4bMarkOps(alTail(ops), esc)
		}
	}
}

// Record operands of instructions that may escape or observe identity on a `val` into `esc`.
// local
func xaAirM4bF64EscInsts(insts any, i any, n any, allowUnboxP any, esc any) any {
	if (i >= n) {
		return esc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		return xaAirM4bF64EscInsts(
			insts,
			alWrap((i + 1)),
			n,
			allowUnboxP,
			func() any { if alTruthy(xaAirM4bF64RtSafeUseP(op, args, allowUnboxP)) { return esc }; return xaAirM4bMarkOps(args, esc) }(),
		)
	}
}

// Collect all variables in `blocks` that reach a terminator or any non-f64-consumer instruction.
// local
func xaAirM4bF64EscBlks(blocks any, b any, nb any, allowUnboxP any, esc any) any {
	if (b >= nb) {
		return esc
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		e1 := xaAirM4bF64EscInsts(iv, 0, alLen(iv), allowUnboxP, esc)
		e2 := func() any { if (term == nil) { return e1 }; return xaAirM4bMarkOps(xaAirTermArgs(term), e1) }()
		return xaAirM4bF64EscBlks(blocks, alWrap((b + 1)), nb, allowUnboxP, e2)
	}
}

// Live use count of `nm` from incremental map `rem` (falling back to initial `uses`).
// local
func xaAirM4bLiveUse(nm any, uses any, rem any) any {
	c0 := alGet(rem, nm)
	c := func() any { if (c0 == nil) { return alGet(uses, nm) }; return c0 }()
	if numberp(c) {
		return c
	} else {
		return 0
	}
}

// Update live use counts `rem` when folding instruction `d0 -> tgt` that consumed operand `consumed`.
// local
func xaAirM4bTransferUses(d0 any, consumed any, tgt any, uses any, rem any) any {
	dc := xaAirM4bLiveUse(d0, uses, rem)
	cc := xaAirM4bLiveUse(consumed, uses, rem)
	r1 := alPut(rem, consumed, alWrap((cc - 1)))
	tc := xaAirM4bLiveUse(tgt, uses, r1)
	return alPut(r1, tgt, alWrap((tc + dc)))
}

// Fast check for whether any instruction in `blocks` is `h.f64.box` or `h.f64.unbox`.
// local
func xaAirM4bHasF64BoxInstsP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		return (alEqual(op, "h.f64.box") || alEqual(op, "h.f64.unbox"))
	}()) {
		return true
	} else {
		return xaAirM4bHasF64BoxInstsP(insts, alWrap((i + 1)), n)
	}
}

// Fast scan across all blocks of a function to skip `xa-air-m4b-f64-clean` with zero allocations when absent.
// local
func xaAirM4bHasF64BoxP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirM4bHasF64BoxInstsP(iv, 0, alLen(iv))) {
			return true
		} else {
			return xaAirM4bHasF64BoxP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Fold same-block `(h.f64.unbox (h.f64.box raw))` and `(h.f64.box (h.f64.unbox x))` roundtrips in one block.
// `st` is `(box-src unb-src fresh-f64 known-f64 rem cand-dead sub chg)`. Returns `(insts-vec rem cand-dead sub chg)`.
// local
func xaAirM4bF64CleanInsts(insts any, i any, n any, vt any, kinds any, uses any, esc any, st any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), nth(4, st), nth(5, st), nth(6, st), nth(7, st)}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		sub := nth(6, st)
		args0 := xaAirInstArgs(ins)
		args := func() any { if (alLen(sub) == 0) { return args0 }; return xaAirOptSubstOps(args0, sub, nil) }()
		ins1 := func() any {
			if alEq(args, args0) {
				return ins
			} else {
				return xaAirMkInst(
					xaAirInstDsts(ins),
					xaAirInstOp(ins),
					args,
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			}
		}()
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		uq := alOr(
			xaAirVHasFactP(xaAirInstFacts(ins), "unique"),
			func() any {
				return alAnd(d0, func() any { return xaAirOptHInlineDstsUniqueP(ds, vt) })
			},
		)
		a0v := func() any { if (pairp(args) && (alTail(args) == nil) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) { return xaAirVOpArg1(alHead(args)) }; return nil }()
		if (alTruthy(d0) &&
			(!alTruthy(uq)) &&
			alTruthy(a0v) &&
			alEqual(op, "h.f64.unbox") &&
			alHas(nth(0, st), a0v)) {
			raw := alGet(nth(0, st), a0v)
			rem1 := xaAirM4bTransferUses(d0, a0v, raw, uses, nth(4, st))
			return xaAirM4bF64CleanInsts(
				insts,
				alWrap((i + 1)),
				n,
				vt,
				kinds,
				uses,
				esc,
				[]any{
					nth(0, st),
					nth(1, st),
					nth(2, st),
					nth(3, st),
					rem1,
					alPut(nth(5, st), a0v, true),
					alPut(sub, d0, []any{alSym("var"), raw}),
					true,
				},
				acc,
			)
		} else if (alTruthy(d0) &&
			(!alTruthy(uq)) &&
			alTruthy(a0v) &&
			alEqual(op, "h.f64.box") &&
			alHas(nth(1, st), a0v) &&
			alTruthy(func() any {
				x := alGet(nth(1, st), a0v)
				return alAnd(
					(!(alTruthy(xaAirVHasFactP(xaAirVValFacts(x, vt), "unique")))),
					func() any {
						return alOr(
							(alHas(nth(2, st), x) &&
								(xaAirM4bLiveUse(x, uses, nth(4, st)) == 1) &&
								(xaAirM4bLiveUse(a0v, uses, nth(4, st)) == 1)),
							func() any {
								return alAnd(
									(!(alHas(esc, d0))),
									func() any {
										return alOr(
											alHas(nth(3, st), x),
											func() any {
												return xaAirOptHFactsSatisfyP(xaAirVValFacts(x, vt), "f64")
											},
										)
									},
								)
							},
						)
					},
				)
			}())) {
			x := alGet(nth(1, st), a0v)
			fr1 := func() any { if alHas(nth(2, st), x) { return alDel(nth(2, st), x) }; return nth(2, st) }()
			rem1 := xaAirM4bTransferUses(d0, a0v, x, uses, nth(4, st))
			return xaAirM4bF64CleanInsts(
				insts,
				alWrap((i + 1)),
				n,
				vt,
				kinds,
				uses,
				esc,
				[]any{
					nth(0, st),
					nth(1, st),
					fr1,
					nth(3, st),
					rem1,
					alPut(nth(5, st), a0v, true),
					alPut(sub, d0, []any{alSym("var"), x}),
					true,
				},
				acc,
			)
		} else {
			bs1 := func() any { if (alTruthy(d0) && (!alTruthy(uq)) && alTruthy(a0v) && alEqual(op, "h.f64.box")) { return alPut(nth(0, st), d0, a0v) }; return nth(0, st) }()
			us1 := func() any { if (alTruthy(d0) && (!alTruthy(uq)) && alTruthy(a0v) && alEqual(op, "h.f64.unbox")) { return alPut(nth(1, st), d0, a0v) }; return nth(1, st) }()
			isFr := alAnd(
				d0,
				func() any {
					return alAnd(
						(!alTruthy(uq)),
						func() any {
							return alOr(alEqual(op, "h.f64.box"), func() any { return xaAirM4bF64RtFreshP(op, args) })
						},
					)
				},
			)
			fr1 := func() any { if alTruthy(isFr) { return alPut(nth(2, st), d0, true) }; return nth(2, st) }()
			isKn := alOr(
				isFr,
				func() any {
					return alOr(
						alAnd(
							d0,
							func() any {
								return alAnd((!alTruthy(uq)), func() any { return xaAirM4bF64RtKnownP(op, args) })
							},
						),
						func() any {
							return alAnd(
								d0,
								func() any {
									return ((!(kinds == nil)) &&
										alEqual(op, "h.const") &&
										pairp(args) &&
										alEq(xaAirVOpTag(alHead(args)), alSym("imm-data")) &&
										alEqual(xaSbGetVal(alStr(xaAirVOpArg1(alHead(args))), kinds), "f64"))
								},
							)
						},
					)
				},
			)
			kn1 := func() any { if alTruthy(isKn) { return alPut(nth(3, st), d0, true) }; return nth(3, st) }()
			return xaAirM4bF64CleanInsts(
				insts,
				alWrap((i + 1)),
				n,
				vt,
				kinds,
				uses,
				esc,
				[]any{bs1, us1, fr1, kn1, nth(4, st), nth(5, st), sub, nth(7, st)},
				alCons(ins1, acc),
			)
		}
	}
}

// Filter instructions of `iv` dropping any `cand-dead` def whose final post-substitution use count in `uses2` is 0.
// local
func xaAirM4bPruneDeadInsts(iv any, i any, n any, candDead any, uses2 any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(iv, i)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		drop := alAnd(d0, func() any { return (alHas(candDead, d0) && (alGet(uses2, d0) == nil)) })
		return xaAirM4bPruneDeadInsts(
			iv,
			alWrap((i + 1)),
			n,
			candDead,
			uses2,
			func() any { if alTruthy(drop) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Drop truly dead `cand-dead` box/unbox instructions across all substituted blocks using exact post-subst `uses2`.
// local
func xaAirM4bPruneDeadBlks(blocks any, b any, nb any, candDead any, uses2 any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		niv := xaAirM4bPruneDeadInsts(iv, 0, alLen(iv), candDead, uses2, nil)
		return xaAirM4bPruneDeadBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			candDead,
			uses2,
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				niv,
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Run same-block `h.f64.box`/`h.f64.unbox` cleanup over all blocks of a function.
// local
func xaAirM4bF64CleanBlks(blocks any, b any, nb any, vt any, kinds any, uses any, esc any, rem any, cdead any, sub any, chg any, acc any) any {
	if (b >= nb) {
		return []any{xaAirListToVec(reverse(acc)), cdead, sub, chg}
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirM4bF64CleanInsts(
			iv,
			0,
			alLen(iv),
			vt,
			kinds,
			uses,
			esc,
			[]any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, rem, cdead, sub, chg},
			nil,
		)
		sub1 := nth(3, r)
		term0 := xaAirBlkTerm(blk)
		term1 := func() any { if (alLen(sub1) == 0) { return term0 }; return xaAirOptSubstTerm(term0, sub1) }()
		return xaAirM4bF64CleanBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vt,
			kinds,
			uses,
			esc,
			nth(1, r),
			nth(2, r),
			sub1,
			nth(4, r),
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nth(0, r),
				term1,
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Eliminate redundant same-block `h.f64.box`/`h.f64.unbox` pairs left by M4b jump merging or -O1 `_rmv` unboxing.
func xaAirM4bF64Clean(fn any, kinds any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (!(alTruthy(xaAirM4bHasF64BoxP(blocks, 0, nb)))) {
		return fn
	} else {
		vt := xaAirFnValtbl(fn)
		uses := xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{})
		esc := xaAirM4bF64EscBlks(blocks, 0, nb, nil, map[any]any{})
		r := xaAirM4bF64CleanBlks(
			blocks,
			0,
			nb,
			vt,
			kinds,
			uses,
			esc,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		if (!(alTruthy(nth(3, r)))) {
			return fn
		} else {
			bs1 := nth(0, r)
			cdead := nth(1, r)
			sub := nth(2, r)
			bs2 := func() any { if (alLen(sub) == 0) { return bs1 }; return xaAirOptApplySubstBlks(bs1, 0, alLen(bs1), sub, nil) }()
			bs3 := func() any {
				if (alLen(cdead) == 0) {
					return bs2
				} else {
					return xaAirM4bPruneDeadBlks(
						bs2,
						0,
						alLen(bs2),
						cdead,
						xaAirOptCountUsesBlks(bs2, 0, alLen(bs2), map[any]any{}),
						nil,
					)
				}
			}()
			return xaAirOptRebuildFn(fn, bs3)
		}
	}
}

// True when `fn` is a closed-world `_rmv` / `_rmv6` multi-return worker eligible for in-place `f64` slot unboxing.
// local
func xaAirM4bRmvWorkerP(fn any) any {
	nm := xaAirFnName(fn)
	rets := xaAirFnRets(fn)
	n := xaListLen(rets)
	return alAnd(
		xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world"),
		func() any {
			return alAnd(
				alOr(xaAirW13bEndsWithP(nm, "_rmv"), func() any { return xaAirW13bEndsWithP(nm, "_rmv6") }),
				func() any {
					return alAnd(
						(n >= 2),
						func() any {
							return alAnd((n <= 8), func() any { return xaAirIpaAllValP(rets) })
						},
					)
				},
			)
		},
	)
}

// True when `fns` contains at least one closed-world `_rmv` / `_rmv6` worker.
func xaAirM4bRmvAnyP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(func() any {
		nm := xaAirFnName(alHead(fns))
		return alAnd(
			xaAirVHasAttrP(xaAirFnAttrs(alHead(fns)), "closed-world"),
			func() any {
				return alOr(xaAirW13bEndsWithP(nm, "_rmv"), func() any { return xaAirW13bEndsWithP(nm, "_rmv6") })
			},
		)
	}()) {
		return true
	} else {
		return xaAirM4bRmvAnyP(alTail(fns))
	}
}

// True when any function in `fns` already carries the `raw-mv` attribute (indicating `xa-air-w13b-promote-mod` ran).
func xaAirM4bAnyRawMvP(fns any) any {
	if (fns == nil) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(alHead(fns)), "raw-mv")) {
		return true
	} else {
		return xaAirM4bAnyRawMvP(alTail(fns))
	}
}

// True when S-expression worklist `stk` contains a `(values ...)` form anywhere outside quotes.
// local
func xaAirM4bSexpHasValuesP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaAirM4bSexpHasValuesP(rem)
		} else if alEq(alHead(x), alSym("quote")) {
			return xaAirM4bSexpHasValuesP(rem)
		} else if (symbolp(alHead(x)) &&
			alEqual(alStr(alHead(x)), "values") &&
			pairp(alTail(x)) &&
			pairp(alTail(alTail(x)))) {
			return true
		} else {
			return xaAirM4bSexpHasValuesP(alCons(alHead(x), alCons(alTail(x), rem)))
		}
	}
}

// True when any private `def-` in `names` contains a multi-value `(values ...)` form.
// local
func xaAirM4bPrivHasValuesP(names any, funs any) any {
	if (names == nil) {
		return nil
	} else if alTruthy(func() any {
		rec := xaSbGetVal(alHead(names), funs)
		return alAnd(pairp(rec), func() any { return xaAirM4bSexpHasValuesP(nth(3, rec)) })
	}()) {
		return true
	} else {
		return xaAirM4bPrivHasValuesP(alTail(names), funs)
	}
}

// Fast AST check for whether `-O1` `cmod` can produce any closed-world `_rmv` workers.
func xaAirM4bO1HasRmvP(cmod any) any {
	return alAnd(
		xaAirW13bModeOnP(cmod),
		func() any {
			return func() any {
				exports := xaBuildNameSet(xaCmodXcmexports(cmod), nil)
				priv := xaAirM4bInlinePrivate(xaCmodXcmfunord(cmod), xaCmodXcmlocals(cmod), exports, nil)
				return xaAirM4bPrivHasValuesP(priv, xaCmodXcmfuns(cmod))
			}()
		},
	)
}

// Collect eligible closed-world `_rmv` workers into map `acc`.
// local
func xaAirM4bRmvCollectCands(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		return xaAirM4bRmvCollectCands(
			alTail(fns),
			func() any { if alTruthy(xaAirM4bRmvWorkerP(fn)) { return alPut(acc, xaAirFnName(fn), fn) }; return acc }(),
		)
	}
}

// Bitmask of destination indices `j` in `dsts` whose variable appears in `esc` (cannot unbox `'const` slots).
// local
func xaAirM4bRmvDstEscMask(dsts any, j any, esc any, mask any) any {
	if (dsts == nil) {
		return mask
	} else {
		nm := xaAirVDstName(alHead(dsts))
		return xaAirM4bRmvDstEscMask(
			alTail(dsts),
			alWrap((j + 1)),
			esc,
			func() any { if alHas(esc, nm) { return (mask | alWrap(alShl(1, j))) }; return mask }(),
		)
	}
}

// Scan instructions of one caller block for calls targeting `_rmv` candidates `cands`, updating `(bad . ncm)`.
// local
func xaAirM4bRmvScanInsts(insts any, i any, n any, vt any, esc any, cands any, bad any, ncm any) any {
	if (i >= n) {
		return alCons(bad, ncm)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		cname := func() any {
			if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}()
		cfn := func() any { if (cname == nil) { return nil }; return alGet(cands, cname) }()
		if (cfn == nil) {
			return xaAirM4bRmvScanInsts(insts, alWrap((i + 1)), n, vt, esc, cands, bad, ncm)
		} else {
			ok := alAnd(
				alEqual(op, "call"),
				func() any {
					return alAnd(
						xaAirIpaCallOkP(ins, vt),
						func() any {
							return alAnd(
								(xaAirInstFacts(ins) == nil),
								func() any {
									return alAnd(
										(xaAirVGetAttr(xaAirInstAttrs(ins), "abi") == nil),
										func() any {
											return alAnd(
												xaAirOptHInlineArgsMatchP(alTail(args), xaAirFnParams(cfn), vt),
												func() any {
													return xaAirOptHInlineDstsMatchP(xaAirInstDsts(ins), xaAirFnRets(cfn))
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
			nbad := func() any { if alTruthy(ok) { return bad }; return alPut(bad, cname, true) }()
			m0 := func() any {
				v := alGet(ncm, cname)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}()
			m1 := xaAirM4bRmvDstEscMask(xaAirInstDsts(ins), 0, esc, m0)
			return xaAirM4bRmvScanInsts(insts, alWrap((i + 1)), n, vt, esc, cands, nbad, alPut(ncm, cname, m1))
		}
	}
}

// Scan blocks of one caller for `_rmv` call safety and non-plain `tailcall` / `tailcall.u` into candidates.
// local
func xaAirM4bRmvScanBlks(blocks any, b any, nb any, vt any, esc any, cands any, bad any, ncm any) any {
	if (b >= nb) {
		return alCons(bad, ncm)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirM4bRmvScanInsts(iv, 0, alLen(iv), vt, esc, cands, bad, ncm)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		tc := func() any {
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
				return alStr(xaAirVOpArg1(alHead(targs)))
			} else {
				return nil
			}
		}()
		nbad := func() any {
			if (alTruthy(tc) &&
				alHas(cands, tc) &&
				(alEqual(top, "tailcall.u") || (!(xaAirTermAttrs(term) == nil)))) {
				return alPut(alHead(r), tc, true)
			} else {
				return alHead(r)
			}
		}()
		return xaAirM4bRmvScanBlks(blocks, alWrap((b + 1)), nb, vt, esc, cands, nbad, alTail(r))
	}
}

// Scan all callers in `fns` for unsafe `_rmv` sites and per-slot escape masks. Returns `(bad . ncm)`.
// local
func xaAirM4bRmvScanCallers(fns any, cands any, bad any, ncm any) any {
	if (fns == nil) {
		return alCons(bad, ncm)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		esc := xaAirM4bF64EscBlks(blks, 0, nb, true, map[any]any{})
		r := xaAirM4bRmvScanBlks(blks, 0, nb, xaAirFnValtbl(fn), esc, cands, bad, ncm)
		return xaAirM4bRmvScanCallers(alTail(fns), cands, alHead(r), alTail(r))
	}
}

// True when operand `op` has exact use count 1 at every hop along single-edge params and checks back to a fresh
// non-aliasing producer (rejecting `rt_b_f64` and any box that also escapes into a list, vec, or sibling slot).
// local
func xaAirM4bRmvUniqueChainP(op any, vt any, blocks any, inc1 any, useCnt any, fuel any) any {
	if ((fuel <= 0) || (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
		return nil
	} else {
		nm := xaAirVOpArg1(op)
		if (!(alEqual(alGet(useCnt, nm), 1))) {
			return nil
		} else {
			ve := alGet(vt, nm)
			dop := func() any { if (ve == nil) { return "" }; return nth(5, ve) }()
			if alEqual(dop, "param") {
				blk := alVecRef(blocks, nth(3, ve))
				args := alGet(inc1, xaAirBlkName(blk))
				j := func() any { if (args == nil) { return -1 }; return xaAirIpaParamIdx(xaAirBlkParams(blk), nm, 0) }()
				if ((j < 0) || (j >= xaListLen(args))) {
					return nil
				} else {
					return xaAirM4bRmvUniqueChainP(nth(j, args), vt, blocks, inc1, useCnt, alWrap((fuel - 1)))
				}
			} else if (alEqual(dop, "h.check") || alEqual(dop, "h.refine")) {
				ins := xaAirIpaDefInst(nm, vt, blocks)
				args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
				src := func() any { if alEqual(dop, "h.check") { return nth(1, args) }; return alHead(args) }()
				if (src == nil) {
					return nil
				} else {
					return xaAirM4bRmvUniqueChainP(src, vt, blocks, inc1, useCnt, alWrap((fuel - 1)))
				}
			} else if alEqual(dop, "call.rt") {
				ins := xaAirIpaDefInst(nm, vt, blocks)
				args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
				return (!(pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
					alEqual(alStr(xaAirVOpArg1(alHead(args))), "rt_b_f64")))
			} else {
				return true
			}
		}
	}
}

// Classify slot `j` across all return `sites`: `'f64` when every site is uniquely-used fresh (or fresh/const with >=1
// uniquely-used fresh and `allow-const` true), else `'val`.
// local
func xaAirM4bRmvSlotCls(sites any, j any, ctx any, useCnt any, allowConst any, hasFresh any) any {
	if (sites == nil) {
		if alTruthy(hasFresh) {
			return alSym("f64")
		} else {
			return alSym("val")
		}
	} else {
		op := nth(j, nth(1, alHead(sites)))
		c := xaAirIpaF64Class(op, ctx)
		if (alEq(c, alSym("fresh")) &&
			alTruthy(xaAirM4bRmvUniqueChainP(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), useCnt, 16))) {
			return xaAirM4bRmvSlotCls(alTail(sites), j, ctx, useCnt, allowConst, true)
		} else if (alTruthy(allowConst) && alEq(c, alSym("const"))) {
			return xaAirM4bRmvSlotCls(alTail(sites), j, ctx, useCnt, allowConst, hasFresh)
		} else {
			return alSym("val")
		}
	}
}

// Classify all `n` return slots of a candidate `_rmv` worker from `j` upward.
// local
func xaAirM4bRmvClsLoop(sites any, j any, n any, ctx any, useCnt any, ncm any, acc any) any {
	if (j >= n) {
		return reverse(acc)
	} else {
		allowC := ((ncm & alWrap(alShl(1, j))) == 0)
		return xaAirM4bRmvClsLoop(
			sites,
			alWrap((j + 1)),
			n,
			ctx,
			useCnt,
			ncm,
			alCons(xaAirM4bRmvSlotCls(sites, j, ctx, useCnt, allowC, nil), acc),
		)
	}
}

// True when `cls` fits `raw-mv` hardware registers (`ng <= 4`, `nf <= fp-lim`, `ng + nf <= 8`).
// local
func xaAirM4bRmvLanesOkP(cls any, fpLim any, ng any, nf any) any {
	if (cls == nil) {
		return ((ng <= 4) && (nf <= fpLim) && (alWrap((ng + nf)) <= 8))
	} else if alEq(alHead(cls), alSym("f64")) {
		return xaAirM4bRmvLanesOkP(alTail(cls), fpLim, ng, alWrap((nf + 1)))
	} else {
		return xaAirM4bRmvLanesOkP(alTail(cls), fpLim, alWrap((ng + 1)), nf)
	}
}

// Local multi-return `f64`-unboxing analysis of closed-world `_rmv` worker `fn` (`2..8` slots).
// local
func xaAirM4bRmvLocal(fn any, dk any, ncm any) any {
	nm := xaAirFnName(fn)
	rets := xaAirFnRets(fn)
	n := xaListLen(rets)
	fpLim := func() any { if alTruthy(xaAirW13bEndsWithP(nm, "_rmv6")) { return 6 }; return 8 }()
	if (!(alTruthy(xaAirIpaCalleeOkP(fn, 600)))) {
		return nil
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		inc := xaAirIpaIncBlks(blocks, 0, nb, map[any]any{})
		rc := xaAirIpaRjCands(blocks, 0, nb, n, inc, map[any]any{})
		joins := xaAirIpaRjKeep(mapKeys(rc), rc, alWrap((alLen(rc) + 1)), map[any]any{})
		sf := xaAirIpaRetSites(blocks, 0, nb, joins, nil, nil)
		if ((sf == nil) || ((nth(0, sf) == nil) && (nth(1, sf) == nil))) {
			return nil
		} else {
			vt := xaAirFnValtbl(fn)
			useCnt := xaAirOptCountUsesBlks(blocks, 0, nb, map[any]any{})
			ctx := []any{
				vt,
				blocks,
				xaAirIpaInc1(mapKeys(inc), inc, xaAirBlkName(alVecRef(blocks, 0)), map[any]any{}),
				dk,
			}
			cls := func() any { if (nth(0, sf) == nil) { return nil }; return xaAirM4bRmvClsLoop(nth(0, sf), 0, n, ctx, useCnt, ncm, nil) }()
			sp := func() any {
				if (alTruthy(cls) &&
					alTruthy(xaAirVInListP(alSym("f64"), cls)) &&
					alTruthy(xaAirM4bRmvLanesOkP(cls, fpLim, 0, 0))) {
					return []any{alSym("mv"), cls}
				} else {
					return nil
				}
			}()
			return []any{nth(0, sf), nth(1, sf), joins, sp, ctx, useCnt}
		}
	}
}

// Analyze all non-escaped, non-bad `_rmv` candidates in `names` into `(lcs . specs)`.
// local
func xaAirM4bRmvAnalyze(names any, cands any, esc any, badMv any, bad any, nstail any, ncm any, dk any, lcs any, specs any) any {
	if (names == nil) {
		return alCons(lcs, specs)
	} else {
		nm := alHead(names)
		skip := (alHas(esc, nm) || alHas(badMv, nm) || alHas(bad, nm))
		mask := func() any {
			if alHas(nstail, nm) {
				return -1
			} else {
				v := alGet(ncm, nm)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}
		}()
		lc := func() any { if alTruthy(skip) { return nil }; return xaAirM4bRmvLocal(alGet(cands, nm), dk, mask) }()
		sp0 := func() any { if (lc == nil) { return nil }; return nth(3, lc) }()
		return xaAirM4bRmvAnalyze(
			alTail(names),
			cands,
			esc,
			badMv,
			bad,
			nstail,
			ncm,
			dk,
			func() any { if (lc == nil) { return lcs }; return alPut(lcs, nm, lc) }(),
			func() any {
				if (lc == nil) {
					return specs
				} else if (!(sp0 == nil)) {
					return alPut(specs, nm, sp0)
				} else if (!(nth(1, lc) == nil)) {
					return alPut(specs, nm, alSym("pending"))
				} else {
					return specs
				}
			}(),
		)
	}
}

// Resolve forwarding `fwds` of candidate `nm` against `specs`: returns `cur`, `'pending`, or `nil` (reject).
// local
func xaAirM4bRmvFwdsOk(fwds any, nm any, cur any, specs any) any {
	if (fwds == nil) {
		return cur
	} else {
		tgt := nth(1, alHead(fwds))
		tsp := func() any { if alEqual(tgt, nm) { return cur }; return alGet(specs, tgt) }()
		if alEqual(tgt, nm) {
			return xaAirM4bRmvFwdsOk(alTail(fwds), nm, cur, specs)
		} else if (tsp == nil) {
			return nil
		} else if alEq(tsp, alSym("pending")) {
			return xaAirM4bRmvFwdsOk(
				alTail(fwds),
				nm,
				func() any { if (cur == nil) { return alSym("pending") }; return cur }(),
				specs,
			)
		} else if ((cur == nil) || alEq(cur, alSym("pending"))) {
			return xaAirM4bRmvFwdsOk(alTail(fwds), nm, tsp, specs)
		} else if alEqual(cur, tsp) {
			return xaAirM4bRmvFwdsOk(alTail(fwds), nm, cur, specs)
		} else {
			return nil
		}
	}
}

// True when every tailcall target in `tgts` of caller `caller` agrees with `caller`'s spec in `specs`.
// local
func xaAirM4bRmvTedgeOkP(tgts any, caller any, csp any, specs any) any {
	if (tgts == nil) {
		return true
	} else if alTruthy(func() any {
		tgt := alHead(tgts)
		tsp := func() any { if symbolp(tgt) { return nil }; return alGet(specs, tgt) }()
		return (((!(csp == nil)) && (!(alEqual(csp, tsp)))) || ((!(tsp == nil)) && (!(alEqual(csp, tsp)))))
	}()) {
		return nil
	} else {
		return xaAirM4bRmvTedgeOkP(alTail(tgts), caller, csp, specs)
	}
}

// Demote any candidate in `specs` touched by an inconsistent tailcall edge in `tkeys` / `tedges`.
// local
func xaAirM4bRmvDemoteTedges(tkeys any, tedges any, specs any, chg any) any {
	if (tkeys == nil) {
		return alCons(specs, chg)
	} else {
		caller := alHead(tkeys)
		tgts := alGet(tedges, caller)
		csp := alGet(specs, caller)
		if alTruthy(xaAirM4bRmvTedgeOkP(tgts, caller, csp, specs)) {
			return xaAirM4bRmvDemoteTedges(alTail(tkeys), tedges, specs, chg)
		} else {
			s1 := func() any { if (csp == nil) { return specs }; return alDel(specs, caller) }()
			s2 := xaAirM4bRmvDelTgts(tgts, s1)
			return xaAirM4bRmvDemoteTedges(alTail(tkeys), tedges, s2, true)
		}
	}
}

// Remove every string target in `tgts` present in `specs`.
// local
func xaAirM4bRmvDelTgts(tgts any, specs any) any {
	if (tgts == nil) {
		return specs
	} else {
		t0 := alHead(tgts)
		return xaAirM4bRmvDelTgts(
			alTail(tgts),
			func() any { if (stringp(t0) && alHas(specs, t0)) { return alDel(specs, t0) }; return specs }(),
		)
	}
}

// One pass resolving `fwds` and checking symmetric tailcall agreement across `lcs` and `tedges`.
// local
func xaAirM4bRmvFixStep(names any, lcs any, specs any, acc any, chg any) any {
	if (names == nil) {
		return alCons(acc, chg)
	} else {
		nm := alHead(names)
		old := alGet(specs, nm)
		lc := alGet(lcs, nm)
		cur := func() any { if ((old == nil) || alEq(old, alSym("pending"))) { return nth(3, lc) }; return old }()
		nxt := func() any { if (old == nil) { return nil }; return xaAirM4bRmvFwdsOk(nth(1, lc), nm, cur, specs) }()
		return xaAirM4bRmvFixStep(
			alTail(names),
			lcs,
			specs,
			func() any { if (nxt == nil) { return acc }; return alPut(acc, nm, nxt) }(),
			alOr(chg, func() any { return (!(alEqual(nxt, old))) }),
		)
	}
}

// Drop any unresolved `'pending` entries from `specs`.
// local
func xaAirM4bRmvDropPending(names any, specs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		sp := alGet(specs, alHead(names))
		return xaAirM4bRmvDropPending(
			alTail(names),
			specs,
			func() any { if (pairp(sp) && alEq(alHead(sp), alSym("mv"))) { return alPut(acc, alHead(names), sp) }; return acc }(),
		)
	}
}

// Resolve forwarding `fwds` to fixpoint before dropping unresolved `'pending` entries.
// local
func xaAirM4bRmvResolveLoop(names any, lcs any, specs any, fuel any) any {
	if (fuel <= 0) {
		return xaAirM4bRmvDropPending(mapKeys(specs), specs, map[any]any{})
	} else {
		r := xaAirM4bRmvFixStep(names, lcs, specs, map[any]any{}, nil)
		if (!alTruthy(alTail(r))) {
			return xaAirM4bRmvDropPending(mapKeys(alHead(r)), alHead(r), map[any]any{})
		} else {
			return xaAirM4bRmvResolveLoop(names, lcs, alHead(r), alWrap((fuel - 1)))
		}
	}
}

// Repeatedly demote any candidate in `specs` incident to an inconsistent tailcall edge until fixpoint.
// local
func xaAirM4bRmvDemoteLoop(tkeys any, tedges any, specs any, fuel any) any {
	if (fuel <= 0) {
		return specs
	} else {
		r := xaAirM4bRmvDemoteTedges(tkeys, tedges, specs, nil)
		if (!alTruthy(alTail(r))) {
			return alHead(r)
		} else {
			return xaAirM4bRmvDemoteLoop(tkeys, tedges, alHead(r), alWrap((fuel - 1)))
		}
	}
}

// Iterate `_rmv` spec resolution first, then symmetric tailcall demotion to fixpoint.
// local
func xaAirM4bRmvFix(names any, tkeys any, lcs any, tedges any, specs any, fuel any) any {
	sp1 := xaAirM4bRmvResolveLoop(names, lcs, specs, fuel)
	return xaAirM4bRmvDemoteLoop(tkeys, tedges, sp1, fuel)
}

// Identity map `nm -> nm` for in-place `_rmv` rewrites.
// local
func xaAirM4bIdMap(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirM4bIdMap(alTail(names), alPut(acc, alHead(names), alHead(names)))
	}
}

// Rewrite one surviving `_rmv` worker in place to return raw `f64` lanes for its unboxed slots.
// local
func xaAirM4bRmvRewriteCallee(fn any, sp any, lc any, names any, dk any) any {
	blks := xaAirFnBlocks(fn)
	sm := xaAirIpaByBlk(nth(0, lc), map[any]any{})
	fwm := xaAirIpaByBlk(nth(1, lc), map[any]any{})
	tys := xaAirIpaSpecRets(sp)
	nblks := xaAirIpaCloneBlks(blks, 0, alLen(blks), fn, sp, lc, sm, fwm, names, tys, map[any]any{}, nil)
	eff := (func() any {
		e := xaAirFnEffects(fn)
		if numberp(e) {
			return e
		} else {
			return 0
		}
	}() | xaAirEffBit("trap"))
	nf0 := xaAirMkFn(
		xaAirFnName(fn),
		xaAirFnParams(fn),
		tys,
		eff,
		xaAirFnCaps(fn),
		nblks,
		nil,
		nil,
		nil,
		xaAirFnAttrs(fn),
	)
	return xaAirM4bF64Clean(xaAirOptRebuildFn(nf0, nblks), dk)
}

// Rewrite direct `call` sites targeting in-place unboxed `_rmv` workers in one block's instructions.
// local
func xaAirM4bRmvRwInsts(insts any, i any, n any, specs any, used any, cnt any, chg any, acc any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), used, cnt, chg}
	} else {
		ins := alVecRef(insts, i)
		args := xaAirInstArgs(ins)
		cname := func() any {
			if (alEqual(alStr(xaAirInstOp(ins)), "call") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}()
		sp := func() any { if (cname == nil) { return nil }; return alGet(specs, cname) }()
		if (sp == nil) {
			return xaAirM4bRmvRwInsts(insts, alWrap((i + 1)), n, specs, used, cnt, chg, alCons(ins, acc))
		} else {
			src := xaAirInstSrc(ins)
			mr := xaAirIpaMvDsts(nth(1, sp), xaAirInstDsts(ins), src, used, cnt, nil, nil)
			attrs0 := xaAirInstAttrs(ins)
			attrs := func() any { if alTruthy(xaAirVHasAttrP(attrs0, "mv-exact")) { return attrs0 }; return alCons([]any{"mv-exact", true}, attrs0) }()
			ncall := xaAirMkInst(nth(0, mr), "call", args, nil, src, attrs)
			return xaAirM4bRmvRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				specs,
				nth(2, mr),
				nth(3, mr),
				true,
				xaAppendFast(nth(1, mr), alCons(ncall, acc)),
			)
		}
	}
}

// Rewrite all blocks of one caller for in-place unboxed `_rmv` callees in `specs`.
// local
func xaAirM4bRmvRwBlks(blocks any, b any, nb any, specs any, used any, cnt any, chg any, acc any) any {
	if (b >= nb) {
		return alCons(xaAirListToVec(reverse(acc)), chg)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		r := xaAirM4bRmvRwInsts(iv, 0, alLen(iv), specs, used, cnt, chg, nil)
		return xaAirM4bRmvRwBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			specs,
			nth(1, r),
			nth(2, r),
			nth(3, r),
			alCons(xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nth(0, r),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			), acc),
		)
	}
}

// Rewrite one function in place: first its own return sites if in `specs`, then every direct call to `specs`.
// local
func xaAirM4bRmvRwFn(fn any, specs any, lcs any, names any, dk any) any {
	nm := xaAirFnName(fn)
	sp := alGet(specs, nm)
	f1 := func() any { if (sp == nil) { return fn }; return xaAirM4bRmvRewriteCallee(fn, sp, alGet(lcs, nm), names, dk) }()
	blks := xaAirFnBlocks(f1)
	nb := alLen(blks)
	r := xaAirM4bRmvRwBlks(blks, 0, nb, specs, xaAirFnValtbl(f1), 0, nil, nil)
	if (!alTruthy(alTail(r))) {
		return f1
	} else {
		return xaAirM4bF64Clean(xaAirOptRebuildFn(f1, alHead(r)), dk)
	}
}

// Apply in-place `_rmv` rewrites to all functions of `fns`.
// local
func xaAirM4bRmvRwFns(fns any, specs any, lcs any, names any, dk any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirM4bRmvRwFns(
			alTail(fns),
			specs,
			lcs,
			names,
			dk,
			alCons(xaAirM4bRmvRwFn(alHead(fns), specs, lcs, names, dk), acc),
		)
	}
}

// Strip `"closed-world"` from `attrs` so an excluded `_rmv` worker stays on legacy multi-return.
// local
func xaAirM4bDropCwAttr(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(attrs), "closed-world") ||
		(symbolp(alHead(attrs)) && alEqual(alStr(alHead(attrs)), "closed-world"))) {
		return xaAirM4bDropCwAttr(alTail(attrs), acc)
	} else {
		return xaAirM4bDropCwAttr(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Strip `"closed-world"` from any function in `fns` not in `allow` so cross-chunk callers keep their legacy ABI.
// local
func xaAirM4bRmvKeepCw(fns any, allow any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirM4bRmvKeepCw(
			alTail(fns),
			allow,
			alCons(func() any {
				if (alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world")) &&
					(!(alHas(allow, xaAirFnName(fn))))) {
					return xaAirMkFn(
						xaAirFnName(fn),
						xaAirFnParams(fn),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						xaAirFnBlocks(fn),
						xaAirFnValtbl(fn),
						xaAirFnValord(fn),
						xaAirFnBlkidx(fn),
						xaAirM4bDropCwAttr(xaAirFnAttrs(fn), nil),
					)
				} else {
					return fn
				}
			}(), acc),
		)
	}
}

// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod`.
// When `allow` is non-nil (chunk-0 parallel `-O1`), only workers in `allow` keep `"closed-world"` so non-co-located
// workers (such as `raw-f64-v2` helpers called from other chunks) keep their legacy ABI.
func xaAirM4bO1UnboxRmvFnsAllow(fns any, dataKinds any, allow any) any {
	fns0 := func() any { if (allow == nil) { return fns }; return xaAirM4bRmvKeepCw(fns, allow, nil) }()
	if (!alTruthy(xaAirM4bRmvAnyP(fns0))) {
		if (allow == nil) {
			return xaAirW13bPromoteMod(fns0, dataKinds)
		} else {
			return fns0
		}
	} else {
		cands := xaAirM4bRmvCollectCands(fns0, map[any]any{})
		fns1 := func() any {
			if (alLen(cands) == 0) {
				return fns0
			} else {
				fm := xaAirLBuildFnMap(fns0, map[any]any{})
				sc := xaAirW13bScanMod(fns0, fm, []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}})
				cr := xaAirM4bRmvScanCallers(fns0, cands, map[any]any{}, map[any]any{})
				an := xaAirM4bRmvAnalyze(
					mapKeys(cands),
					cands,
					nth(0, sc),
					nth(3, sc),
					alHead(cr),
					nth(1, sc),
					alTail(cr),
					dataKinds,
					map[any]any{},
					map[any]any{},
				)
				lcs := alHead(an)
				specs := xaAirM4bRmvFix(
					mapKeys(lcs),
					mapKeys(nth(2, sc)),
					lcs,
					nth(2, sc),
					alTail(an),
					alWrap((alLen(lcs) + 4)),
				)
				if (alLen(specs) == 0) {
					return fns0
				} else {
					return xaAirM4bRmvRwFns(fns0, specs, lcs, xaAirM4bIdMap(mapKeys(specs), map[any]any{}), dataKinds, nil)
				}
			}
		}()
		return xaAirW13bPromoteMod(fns1, dataKinds)
	}
}

// Run closed-world in-place `_rmv` `f64` slot unboxing followed by `xa-air-w13b-promote-mod` (`raw-mv` + `(attr abi ...)`).
func xaAirM4bO1UnboxRmvFns(fns any, dataKinds any) any {
	return xaAirM4bO1UnboxRmvFnsAllow(fns, dataKinds, nil)
}

// Fast AST screen for `-O1` tiny trap-free leaf helpers (pre-gated by `xa-air-expr-weight-loop` so large functions exit
// in <= 20 steps with zero full-AST walks): private `def-` (<= 6 args, <= 20 AST nodes) -> 0, exported (<= 4 args,
// <= 12 AST nodes) -> -1.
// local
func xaAirM4bO1LeafAstLoop(names any, funs any, utbl any, privs any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		name := alHead(names)
		privP := xaSbHasP(name, privs)
		rec := xaSbGetVal(name, funs)
		body := nth(3, rec)
		maxAr := func() any { if alTruthy(privP) { return 6 }; return 4 }()
		maxNd := func() any { if alTruthy(privP) { return 20 }; return 12 }()
		cost := func() any {
			if (numberp(nth(1, rec)) &&
				(nth(1, rec) <= maxAr) &&
				pairp(body) &&
				(alTail(body) == nil) &&
				(xaAirExprWeightLoop(body, 0, alWrap((maxNd + 1))) <= maxNd) &&
				(!(alTruthy(xaUqFnHasUparamP(name, utbl))))) {
				return xaO2InlineAstLoop(body, name, funs, 0, 0, 0)
			} else {
				return nil
			}
		}()
		return xaAirM4bO1LeafAstLoop(
			alTail(names),
			funs,
			utbl,
			privs,
			func() any { if (alTruthy(cost) && (nth(1, cost) == 0) && (nth(2, cost) == 0) && (alHead(cost) <= maxNd)) { return alPut(acc, name, func() any { if alTruthy(privP) { return 0 }; return -1 }()) }; return acc }(),
		)
	}
}

// Build the `-O1` tiny leaf inline plan without any whole-module call-count scan.
func xaAirM4bO1InlinePlan(cmod any) any {
	names := xaCmodXcmfunord(cmod)
	exports := xaBuildNameSet(xaCmodXcmexports(cmod), nil)
	privs := xaBuildNameSet(xaAirM4bInlinePrivate(names, xaCmodXcmlocals(cmod), exports, nil), nil)
	if (names == nil) {
		return map[any]any{}
	} else {
		return xaAirM4bO1LeafAstLoop(names, xaCmodXcmfuns(cmod), xaCmodUtbl(cmod), privs, map[any]any{})
	}
}

// True when every instruction in `insts` is strictly trap-free (never traps at runtime, so `-O1` backtraces never drop
// a frame): pure arithmetic/compare on proven params, `h.const`, `h.f64.box`/`unbox`, and compiler struct `l.load`.
// local
func xaAirM4bO1TrapfreeInstsP(insts any, i any, n any, vt any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		ok := func() any {
			if (alEqual(op, "h.const") ||
				alEqual(op, "h.f64.box") ||
				alEqual(op, "h.null?") ||
				alEqual(op, "h.truthy?") ||
				alEqual(op, "h.eq") ||
				alEqual(op, "h.fx.add") ||
				alEqual(op, "h.fx.sub") ||
				alEqual(op, "h.fx.mul") ||
				alEqual(op, "h.fx.and") ||
				alEqual(op, "h.fx.or") ||
				alEqual(op, "h.fx.xor") ||
				alEqual(op, "h.fx.shl") ||
				alEqual(op, "h.fx.shr") ||
				alEqual(op, "h.fx.lt") ||
				alEqual(op, "h.fx.le") ||
				alEqual(op, "h.fx.gt") ||
				alEqual(op, "h.fx.ge") ||
				alEqual(op, "h.fx.eq")) {
				return true
			} else if (alEqual(op, "h.f64.unbox") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
				v := xaAirVOpArg1(alHead(args))
				ve := alGet(vt, v)
				dop := func() any { if (ve == nil) { return "" }; return nth(5, ve) }()
				return alOr(
					alEqual(dop, "h.f64.box"),
					func() any {
						return alOr(
							alEqual(dop, "call.rt"),
							func() any {
								return xaAirOptHFactsSatisfyP(func() any { if (ve == nil) { return nil }; return nth(2, ve) }(), "f64")
							},
						)
					},
				)
			} else if (alEqual(op, "l.load") &&
				(xaListLen(args) == 3) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(1, args)), "__xa_sv")) {
				return true
			} else if (alEqual(op, "call.rt") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				rtn := alStr(xaAirVOpArg1(alHead(args)))
				return (alEqual(rtn, "rt_b_f64_add") ||
					alEqual(rtn, "rt_b_f64_sub") ||
					alEqual(rtn, "rt_b_f64_mul") ||
					alEqual(rtn, "rt_b_f64_div") ||
					alEqual(rtn, "rt_b_f64_sqrt") ||
					alEqual(rtn, "rt_b_f64_floor") ||
					alEqual(rtn, "rt_b_f64_ceil") ||
					alEqual(rtn, "rt_b_f64_trunc") ||
					alEqual(rtn, "rt_b_f64_lt") ||
					alEqual(rtn, "rt_b_f64_gt") ||
					alEqual(rtn, "rt_b_f64_eq") ||
					alEqual(rtn, "rt_b_null") ||
					alEqual(rtn, "rt_b_eq"))
			} else {
				return nil
			}
		}()
		if alTruthy(ok) {
			return xaAirM4bO1TrapfreeInstsP(insts, alWrap((i + 1)), n, vt)
		} else {
			return nil
		}
	}
}

// True when all blocks of `fn` use only strictly trap-free ops and non-trapping terminators.
// local
func xaAirM4bO1LeafBlksP(blocks any, b any, nb any, vt any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		if ((alEqual(top, "ret") || alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) &&
			alTruthy(xaAirM4bO1TrapfreeInstsP(iv, 0, alLen(iv), vt))) {
			return xaAirM4bO1LeafBlksP(blocks, alWrap((b + 1)), nb, vt)
		} else {
			return nil
		}
	}
}

// True when every parameter of a trap-free `-O1` leaf has a statically proven scalar/struct type (never trapping on entry).
// local
func xaAirM4bO1TrapfreeParamsP(ps any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(alHead(ps))) {
		return nil
	} else if alTruthy(func() any {
		nm := xaAirVParamName(alHead(ps))
		ty := alStr(xaAirVParamType(alHead(ps)))
		fs := xaAirVParamFacts(alHead(ps))
		return alOr(
			alEqual(ty, "f64"),
			func() any {
				return alOr(
					alEqual(ty, "i64"),
					func() any {
						return alOr(
							alEqual(ty, "b1"),
							func() any {
								return alOr(
									xaAirVHasFactP(fs, "fix"),
									func() any {
										return alOr(
											xaAirOptHFactsSatisfyP(fs, "f64"),
											func() any {
												return alAnd(
													alEqual(nm, "__xa_sv"),
													func() any {
														return alOr(
															xaAirOptHFactsSatisfyP(fs, "vec"),
															func() any {
																return alOr(
																	xaAirOptHFactsSatisfyP(fs, "raw-f64-struct"),
																	func() any {
																		return xaAirOptHFactsSatisfyP(fs, "raw-i64-struct")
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
	}()) {
		return xaAirM4bO1TrapfreeParamsP(alTail(ps))
	} else {
		return nil
	}
}

// Filter normalized AIR-H inline candidates `cands` into `(all . micro)` for `-O1`: strictly trap-free single-return
// leaves (`nb <= 2`, private `ni <= 10`, exported `ni <= 6`; `micro` holds size-neutral `ni <= 6` leaves).
func xaAirM4bO1LeafCands(names any, cands any, plan any, all any, micro any) any {
	if (names == nil) {
		return alCons(all, micro)
	} else {
		nm := alHead(names)
		fn := alGet(cands, nm)
		pv := alGet(plan, nm)
		privP := (numberp(pv) && (pv >= 0))
		bs := xaAirFnBlocks(fn)
		nb := alLen(bs)
		ni := xaAirOptHInlineCountInstsBlks(bs, 0, nb, 0)
		nrets := xaListLen(xaAirFnRets(fn))
		ok := alAnd(
			(nrets == 1),
			func() any {
				return alAnd(
					(nb <= 2),
					func() any {
						return alAnd(
							(ni <= func() any { if alTruthy(privP) { return 10 }; return 6 }()),
							func() any {
								return alAnd(
									xaAirM4bO1TrapfreeParamsP(xaAirFnParams(fn)),
									func() any {
										return xaAirM4bO1LeafBlksP(bs, 0, nb, xaAirFnValtbl(fn))
									},
								)
							},
						)
					},
				)
			},
		)
		micP := alAnd(ok, func() any { return (ni <= 6) })
		return xaAirM4bO1LeafCands(
			alTail(names),
			cands,
			plan,
			func() any { if alTruthy(ok) { return alPut(all, nm, fn) }; return all }(),
			func() any { if alTruthy(micP) { return alPut(micro, nm, fn) }; return micro }(),
		)
	}
}

// Build a name -> t set from list `names`.
func xaAirM4bNameSet(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaAirM4bNameSet(alTail(names), alPut(acc, alHead(names), true))
	}
}

// Run `xa-air-m4b-f64-clean` with `kinds` on every function in `fns` whose identity changed during inlining.
func xaAirM4bF64CleanChanged(orig any, cur any, kinds any, acc any) any {
	if (cur == nil) {
		return reverse(acc)
	} else {
		o := alHead(orig)
		c := alHead(cur)
		return xaAirM4bF64CleanChanged(
			alTail(orig),
			alTail(cur),
			kinds,
			alCons(func() any { if alEq(o, c) { return c }; return xaAirM4bF64Clean(c, kinds) }(), acc),
		)
	}
}

// Keep only scanned `defs` in `plan` that are single-return, cap-free, and already pass `xa-air-m4b-o1-trapfree-params-p`
// so untyped defs are never lowered unnecessarily on the parent thread.
func xaAirM4bFilterDefs(defs any, plan any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		return xaAirM4bFilterDefs(
			alTail(defs),
			plan,
			func() any {
				if (alHas(plan, nth(0, d)) &&
					alEqual(nth(2, d), 1) &&
					alTruthy(func() any {
						c := nth(3, d)
						return ((c == nil) || alEqual(c, 0))
					}()) &&
					alTruthy(xaAirM4bO1TrapfreeParamsP(nth(1, d)))) {
					return alCons(d, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collect `_rmv` / `_rmv6` worker names present in `defs` into map `acc`.
// local
func xaAirM4bRmvDefWorkers(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		nm := nth(0, alHead(defs))
		return xaAirM4bRmvDefWorkers(
			alTail(defs),
			func() any { if (alTruthy(xaAirW13bEndsWithP(nm, "_rmv")) || alTruthy(xaAirW13bEndsWithP(nm, "_rmv6"))) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Map every `_rmv` worker and its dual-entry owner name (and lowercased spelling) to its worker name in `acc`.
// local
func xaAirM4bRmvOwnerMap(keys any, sigs any, rmvW any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		w := xaAirLDualTarget(xaSbGetVal(k, sigs))
		if (stringp(w) && alHas(rmvW, w)) {
			return xaAirM4bRmvOwnerMap(
				alTail(keys),
				sigs,
				rmvW,
				alPut(alPut(alPut(alPut(acc, k, w), stringDowncase(k), w), w, w), stringDowncase(w), w),
			)
		} else {
			return xaAirM4bRmvOwnerMap(alTail(keys), sigs, rmvW, acc)
		}
	}
}

// Collect every worker name in `omap` referenced by any symbol in S-expression worklist `stk`.
// local
func xaAirM4bSexpHitOmap(stk any, omap any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := alStr(x)
			w0 := alGet(omap, s)
			w := func() any { if (w0 == nil) { return alGet(omap, stringDowncase(s)) }; return w0 }()
			return xaAirM4bSexpHitOmap(
				rem,
				omap,
				func() any { if (w == nil) { return acc }; return alPut(acc, w, true) }(),
			)
		} else if pairp(x) {
			return xaAirM4bSexpHitOmap(alCons(alHead(x), alCons(alTail(x), rem)), omap, acc)
		} else {
			return xaAirM4bSexpHitOmap(rem, omap, acc)
		}
	}
}

// True when S-expression worklist `stk` contains any symbol present in `omap`.
// local
func xaAirM4bSexpAnyOmapP(stk any, omap any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			s := alStr(x)
			if (alHas(omap, s) || alHas(omap, stringDowncase(s))) {
				return true
			} else {
				return xaAirM4bSexpAnyOmapP(rem, omap)
			}
		} else if pairp(x) {
			return xaAirM4bSexpAnyOmapP(alCons(alHead(x), alCons(alTail(x), rem)), omap)
		} else {
			return xaAirM4bSexpAnyOmapP(rem, omap)
		}
	}
}

// Partition `defs` into `(rmv-defs . rest-defs)`: any def naming or mentioning an `_rmv` worker/owner joins `rmv-defs`.
// local
func xaAirM4bSplitRmvDefs(defs any, omap any, rAcc any, oAcc any) any {
	if (defs == nil) {
		return alCons(reverse(rAcc), reverse(oAcc))
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		hit := alOr(
			alHas(omap, nm),
			func() any {
				return alOr(
					alHas(omap, stringDowncase(nm)),
					func() any {
						return xaAirM4bSexpAnyOmapP([]any{nth(4, d)}, omap)
					},
				)
			},
		)
		return xaAirM4bSplitRmvDefs(
			alTail(defs),
			omap,
			func() any { if alTruthy(hit) { return alCons(d, rAcc) }; return rAcc }(),
			func() any { if alTruthy(hit) { return oAcc }; return alCons(d, oAcc) }(),
		)
	}
}

// Collect any `_rmv` worker names mentioned by `top-defs` into `acc` (excluded from chunk-0 `_rmv` promotion).
// local
func xaAirM4bTopRmvExcl(topDefs any, omap any, acc any) any {
	if (topDefs == nil) {
		return acc
	} else {
		return xaAirM4bTopRmvExcl(
			alTail(topDefs),
			omap,
			xaAirM4bSexpHitOmap([]any{nth(4, alHead(topDefs))}, omap, acc),
		)
	}
}

// Collect `_rmv` / `_rmv6` worker names present in `omap` and not excluded by `rmv-excl` (safe to promote in chunk 0).
// local
func xaAirM4bRmvAllowSet(keys any, omap any, rmvExcl any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		w := alGet(omap, alHead(keys))
		return xaAirM4bRmvAllowSet(
			alTail(keys),
			omap,
			rmvExcl,
			func() any { if (stringp(w) && (!(alHas(rmvExcl, w)))) { return alPut(acc, w, true) }; return acc }(),
		)
	}
}

// Prepare `-O1` parallel fused-chunk metadata on the parent: lower only tiny trap-free leaf defs (with `base-did = 0`)
// and co-locate any `_rmv` workers with all of their referencing defs in chunk 0.
// Returns `(list u-chunks has-rmv-chunk o1-leaves o1-micro leaf-data rmv-allow)`.
func xaAirM4bO1ParPrep(cmod0 any, fnSigs any, defs any, topDefs any, topFn any, pureClo any, nchunks any) any {
	plan0 := xaAirM4bO1InlinePlan(cmod0)
	plan := func() any { if (alLen(plan0) == 0) { return plan0 }; return xaAirM4bInlinePlanDuals(mapKeys(plan0), fnSigs, plan0) }()
	ldefs := func() any { if (alLen(plan) == 0) { return nil }; return xaAirM4bFilterDefs(defs, plan, nil) }()
	lres := func() any {
		if (ldefs == nil) {
			return []any{map[any]any{}, map[any]any{}, nil}
		} else {
			lr := xaAirLLowerDefsLoop(
				ldefs,
				xaAirLStSetOpts(xaAirLMkSt(fnSigs, map[any]any{}, nil, 0), pureClo, nil, nil, topFn),
				nil,
			)
			if alTruthy(xaAirErrP(lr)) {
				return []any{map[any]any{}, map[any]any{}, nil}
			} else {
				lfns := alHead(alTail(lr))
				ldata := alTail(alTail(lr))
				ldk := xaAirOptHInlineBuildDataKinds(ldata, map[any]any{})
				c0 := xaAirM4bInlineAirCandidates(
					lfns,
					plan,
					fnSigs,
					ldk,
					xaAirLBuildFnMap(lfns, map[any]any{}),
					map[any]any{},
				)
				cp := func() any { if (alLen(c0) == 0) { return alCons(map[any]any{}, map[any]any{}) }; return xaAirM4bO1LeafCands(mapKeys(c0), c0, plan, map[any]any{}, map[any]any{}) }()
				return []any{
					alHead(cp),
					alTail(cp),
					func() any { if (alLen(alHead(cp)) == 0) { return nil }; return ldata }(),
				}
			}
		}
	}()
	rmvW := xaAirM4bRmvDefWorkers(defs, map[any]any{})
	omap := func() any { if (alLen(rmvW) == 0) { return map[any]any{} }; return xaAirM4bRmvOwnerMap(mapKeys(fnSigs), fnSigs, rmvW, map[any]any{}) }()
	rmvExcl := func() any { if (alLen(omap) == 0) { return map[any]any{} }; return xaAirM4bTopRmvExcl(topDefs, omap, map[any]any{}) }()
	rmvAllow := func() any { if (alLen(omap) == 0) { return map[any]any{} }; return xaAirM4bRmvAllowSet(mapKeys(omap), omap, rmvExcl, map[any]any{}) }()
	sp := func() any { if (alLen(rmvAllow) == 0) { return nil }; return xaAirM4bSplitRmvDefs(defs, omap, nil, nil) }()
	useRc := ((!(sp == nil)) && (!(alHead(sp) == nil)) && (xaListLen(alHead(sp)) <= 128))
	chunks := func() any {
		if alTruthy(useRc) {
			rc := func() any {
				if (alTail(sp) == nil) {
					return nil
				} else {
					return xaAirLptPartition(
						xaAirWeightDefsLoop(alTail(sp), nil),
						func() any { if (nchunks > 1) { return alWrap((nchunks - 1)) }; return 1 }(),
					)
				}
			}()
			return alCons(alHead(sp), rc)
		} else {
			return xaAirLptPartition(xaAirWeightDefsLoop(defs, nil), nchunks)
		}
	}()
	return []any{chunks, useRc, nth(0, lres), nth(1, lres), nth(2, lres), rmvAllow}
}

// Run per-chunk `-O1` bounded trap-free tiny leaf inlining and (on chunk 0) closed-world `_rmv` unboxing in parallel.
func xaAirM4bO1ChunkOpt(hfuncs any, o1Ctx any, dataKinds any) any {
	leaves := nth(0, o1Ctx)
	micro := nth(1, o1Ctx)
	rmvP := nth(3, o1Ctx)
	rmvAllow := nth(4, o1Ctx)
	h1 := func() any {
		if (alLen(leaves) == 0) {
			return hfuncs
		} else {
			room := alWrap(alDiv(alWrap((15 * alWrap((xaAirM4bFnsInsts(hfuncs, 0) + 200)))), 1000))
			p1 := xaAirM4bThinPass(
				hfuncs,
				leaves,
				xaAirM4bNameSet(mapKeys(leaves), map[any]any{}),
				true,
				room,
				nil,
				nil,
			)
			p2 := func() any {
				if (alLen(micro) == 0) {
					return p1
				} else {
					return xaAirM4bThinPass(
						nth(0, p1),
						micro,
						xaAirM4bNameSet(mapKeys(micro), map[any]any{}),
						nil,
						nth(1, p1),
						nth(2, p1),
						nil,
					)
				}
			}()
			if alTruthy(nth(2, p2)) {
				return xaAirM4bF64CleanChanged(hfuncs, nth(0, p2), dataKinds, nil)
			} else {
				return hfuncs
			}
		}
	}()
	if alTruthy(rmvP) {
		return xaAirM4bO1UnboxRmvFnsAllow(h1, dataKinds, rmvAllow)
	} else {
		return h1
	}
}

// True when `lbl` is an unseen `"rt_clo_*"` candidate string (zero `bclo-tbl` lookup inside parallel workers).
// local
func xaAirM4bRawBcloP(lbl any, seen any) any {
	return alAnd(
		(alLen(lbl) >= 7),
		func() any {
			return alAnd(
				(alAt(lbl, 0) == 114),
				func() any {
					return alAnd(stringEqAt(lbl, 0, "rt_clo_"), func() any { return (!(alTruthy(xaSbHasP(lbl, seen)))) })
				},
			)
		},
	)
}

// Iteratively collect unseen `"rt_clo_*"` candidate strings from S-expression worklist `xs`/`stk` without `bclo-tbl`.
// local
func xaAirM4bScanListRawBclos(xs any, stk any, seen any, acc any) any {
	if (xs == nil) {
		if (stk == nil) {
			return alCons(seen, acc)
		} else {
			return xaAirM4bScanListRawBclos(alHead(stk), alTail(stk), seen, acc)
		}
	} else if pairp(xs) {
		hd := alHead(xs)
		tl := alTail(xs)
		if pairp(hd) {
			h1 := alHead(hd)
			h2 := alTail(hd)
			if (pairp(h2) && (alTail(h2) == nil) && symbolp(h1) && alTruthy(xaAirRtAirTagSymP(h1))) {
				v := alHead(h2)
				if stringp(v) {
					if alTruthy(xaAirM4bRawBcloP(v, seen)) {
						return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(v, true, seen), alCons(v, acc))
					} else {
						return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
					}
				} else if (numberp(v) || (v == nil) || f64p(v)) {
					return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
				} else {
					return xaAirM4bScanListRawBclos(
						h2,
						func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
						seen,
						acc,
					)
				}
			} else {
				return xaAirM4bScanListRawBclos(
					hd,
					func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
					seen,
					acc,
				)
			}
		} else if stringp(hd) {
			if alTruthy(xaAirM4bRawBcloP(hd, seen)) {
				return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(hd, true, seen), alCons(hd, acc))
			} else {
				return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
			}
		} else if symbolp(hd) {
			if alTruthy(xaAirRtAirTagSymP(hd)) {
				return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
			} else {
				s := alStr(hd)
				if alTruthy(xaAirM4bRawBcloP(s, seen)) {
					return xaAirM4bScanListRawBclos(tl, stk, xaSbPut(s, true, seen), alCons(s, acc))
				} else {
					return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
				}
			}
		} else if vecp(hd) {
			return xaAirM4bScanListRawBclos(
				xaAirRtPushVecElems(hd, 0, alLen(hd), nil),
				func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
				seen,
				acc,
			)
		} else {
			return xaAirM4bScanListRawBclos(tl, stk, seen, acc)
		}
	} else if (stringp(xs) || symbolp(xs) || vecp(xs)) {
		return xaAirM4bScanListRawBclos([]any{xs}, stk, seen, acc)
	} else {
		return xaAirM4bScanListRawBclos(nil, stk, seen, acc)
	}
}

// Collect unseen `"rt_clo_*"` candidates from block instructions `insts[i..n)` (including `h.clo.new` callees).
// local
func xaAirM4bCollectInstsRawBclos(insts any, i any, n any, seen any, acc any) any {
	if (i >= n) {
		return alCons(seen, acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaAirInstOp(ins)
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirInstArgs(ins)
		res1 := func() any {
			if ((alLen(op) == 9) && alEqual(op, "h.clo.new")) {
				lbl := xaAirRtResolveCloLbl(xaAirVCalleeName(args))
				if (stringp(lbl) && alTruthy(xaAirM4bRawBcloP(lbl, seen))) {
					return xaAirM4bScanListRawBclos(args, nil, xaSbPut(lbl, true, seen), alCons(lbl, acc))
				} else {
					return xaAirM4bScanListRawBclos(args, nil, seen, acc)
				}
			} else {
				return xaAirM4bScanListRawBclos(args, nil, seen, acc)
			}
		}()
		return xaAirM4bCollectInstsRawBclos(insts, alWrap((i + 1)), n, alHead(res1), alTail(res1))
	}
}

// Collect unseen `"rt_clo_*"` candidates across all blocks and terminators `blks[b..nb)` without `bclo-tbl`.
// local
func xaAirM4bCollectBlksRawBclos(blks any, b any, nb any, seen any, acc any) any {
	if (b >= nb) {
		return alCons(seen, acc)
	} else {
		blk := xaAirVBlkAt(blks, b)
		insts := xaAirBlkInsts(blk)
		r0 := xaAirM4bCollectInstsRawBclos(insts, 0, xaAirVNinsts(insts), seen, acc)
		tm := xaAirBlkTerm(blk)
		r1 := func() any { if (tm == nil) { return r0 }; return xaAirM4bScanListRawBclos(xaAirTermArgs(tm), nil, alHead(r0), alTail(r0)) }()
		return xaAirM4bCollectBlksRawBclos(blks, alWrap((b + 1)), nb, alHead(r1), alTail(r1))
	}
}

// Dispatch S-expression bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-scan-sexp-bclos`.
func xaAirM4bScanSexpBclos(stk any, tbl any, seen any, acc any) any {
	if alEq(tbl, alSym("raw")) {
		return xaAirM4bScanListRawBclos(stk, nil, seen, acc)
	} else {
		return xaAirRtScanSexpBclos(stk, tbl, seen, acc)
	}
}

// Dispatch AIR block bclo scanning to raw `"rt_clo_*"` collection when `tbl` is `'raw`, else `xa-air-rt-collect-blks-bclos`.
func xaAirM4bCollectBlksBclos(blks any, nb any, tbl any, seen any, acc any) any {
	if alEq(tbl, alSym("raw")) {
		return xaAirM4bCollectBlksRawBclos(blks, 0, nb, seen, acc)
	} else {
		return xaAirRtCollectBlksBclos(blks, 0, nb, tbl, seen, acc)
	}
}

// Filter worker raw `"rt_clo_*"` candidate list `xs` against parent `bclo-tbl` while preserving order.
func xaAirM4bFilterBclos(xs any, tbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		return xaAirM4bFilterBclos(
			alTail(xs),
			tbl,
			func() any { if alTruthy(xaSbHasP(x, tbl)) { return alCons(x, acc) }; return acc }(),
		)
	}
}

// Strip trailing `"__pwf"` suffix from a PTW twin function name to match its base function's closed-world key.
func xaAirM4bBaseNm(nm any) any {
	n := alLen(nm)
	if ((n > 5) && alTruthy(stringEqAt(nm, alWrap((n - 5)), "__pwf"))) {
		return alSub(nm, 0, alWrap((n - 5)))
	} else {
		return nm
	}
}

// True when `fn` is an eligible non-entry, non-FFI `mod-local` candidate for closed-world KD/`hrel` seeding.
func xaAirM4bModLocalOkP(fn any) any {
	a := xaAirFnAttrs(fn)
	return alAnd(
		xaAirVHasAttrP(a, "mod-local"),
		func() any {
			return ((!(alTruthy(xaAirVHasAttrP(a, "entry")))) && (!(alTruthy(xaAirVHasAttrP(a, "ffi-export")))))
		},
	)
}

// Capture minimal `(nm fn-params b0-params)` metadata for post-wave `hrel` hit validation when `fn` is eligible.
// local
func xaAirM4bHrelMetaPush(fn any, kdCtx any, meta any) any {
	nm := alStr(xaAirFnName(fn))
	bnm := xaAirM4bBaseNm(nm)
	blks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blks) { return alLen(blks) }; return 0 }()
	if ((nb > 0) &&
		alTruthy(xaAirOptLoopEnabledP(fn)) &&
		((kdCtx == nil) || ((!(alHas(alHead(kdCtx), nm))) && (!(alHas(alHead(kdCtx), bnm))))) &&
		(alTruthy(xaAirM4bModLocalOkP(fn)) || (!(alEqual(nm, bnm))))) {
		return alCons([]any{nm, xaAirFnParams(fn), xaAirBlkParams(alVecRef(blks, 0))}, meta)
	} else {
		return meta
	}
}

// Collect block-index successor list from terminator operands `args` (`blk-ref` and `sw-arm` targets).
// local
func xaAirM4bTermSuccs(args any, blkidx any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		a := alHead(args)
		tg := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tg, alSym("blk-ref")) {
				return a
			} else if alEq(tg, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		tid := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
		return xaAirM4bTermSuccs(
			alTail(args),
			blkidx,
			func() any { if numberp(tid) { return alCons(tid, acc) }; return acc }(),
		)
	}
}

// True when any instruction in `insts[i..n)` is `h.case` or references a block (`blk-ref`) via an abnormal edge.
// local
func xaAirM4bInstsAbnP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "h.case") || alEqual(op, "h.catch.enter")) {
			return true
		} else {
			return xaAirM4bInstsAbnP(insts, alWrap((i + 1)), n)
		}
	}
}

// Iterative 3-color DFS over `!i64-vec` `color` (0=white, 1=gray, 2=black) detecting any cycle reachable from block 0.
// local
// !unique: color: !i64-vec
func xaAirM4bDfsCycle(stk any, color []int64, blocks []any, blkidx any) any {
	if (stk == nil) {
		return nil
	} else {
		top := alHead(stk)
		u := alHead(top)
		ss := alTail(top)
		if (ss == nil) {
			return xaAirM4bDfsCycle(alTail(stk), i64VecSet(color, u, 2), blocks, blkidx)
		} else {
			v := alHead(ss)
			rem := alTail(ss)
			cv := alVecRef(color, v)
			if (cv == 1) {
				return true
			} else if (cv == 2) {
				return xaAirM4bDfsCycle(alCons(alCons(u, rem), alTail(stk)), color, blocks, blkidx)
			} else {
				vblk := alVecRef(blocks, v)
				viv := xaAirBlkInsts(vblk)
				if alTruthy(xaAirM4bInstsAbnP(viv, 0, alLen(viv))) {
					return true
				} else {
					vtm := xaAirBlkTerm(vblk)
					vss := func() any { if (vtm == nil) { return nil }; return xaAirM4bTermSuccs(xaAirTermArgs(vtm), blkidx, nil) }()
					return xaAirM4bDfsCycle(
						alCons(alCons(v, vss), alCons(alCons(u, rem), alTail(stk))),
						i64VecSet(color, v, 1),
						blocks,
						blkidx,
					)
				}
			}
		}
	}
}

// True when `blocks` contains any reachable cycle or abnormal block-target op (`h.case`/`h.catch.enter`) from block 0.
// Uses `xa-air-opt-licm-has-retreat-p` first so forward-ordered DAGs return `nil` with zero `!i64-vec` allocations.
func xaAirM4bBlksHasCycleP(blocks []any, blkidx any) any {
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((nb <= 0) || (blkidx == nil) || (!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx))))) {
		return nil
	} else {
		b0 := alVecRef(blocks, 0)
		iv0 := xaAirBlkInsts(b0)
		if alTruthy(xaAirM4bInstsAbnP(iv0, 0, alLen(iv0))) {
			return true
		} else {
			tm0 := xaAirBlkTerm(b0)
			s0 := func() any { if (tm0 == nil) { return nil }; return xaAirM4bTermSuccs(xaAirTermArgs(tm0), blkidx, nil) }()
			return xaAirM4bDfsCycle([]any{alCons(0, s0)}, i64VecSet(i64VecMake(nb, 0), 0, 1), blocks, blkidx)
		}
	}
}

// Scan instructions `insts[i..n)` setting feature bits: 4=l.sar, 8=l.ult, 16=l.loadx, 32=f64, 64=l.sdiv/udiv, 128=l.load, 256=or/xor/trunc.
// local
func xaAirM4bLOpMaskInsts(insts []any, i int64, n int64, m int64) int64 {
	if ((i >= n) || ((m & 508) == 508)) {
		return m
	} else {
		op := alStr(xaAirInstOp(alVecRef(insts, i)))
		bit := func() any {
			if alEqual(op, "l.sar") {
				return 4
			} else if alEqual(op, "l.ult") {
				return 8
			} else if alEqual(op, "l.loadx") {
				return 16
			} else if alEqual(op, "l.load") {
				return 128
			} else if (alEqual(op, "l.or") || alEqual(op, "l.xor") || alEqual(op, "l.trunc")) {
				return 256
			} else if (alEqual(op, "l.sdiv") || alEqual(op, "l.udiv")) {
				return 64
			} else if (alEqual(op, "l.fcmp") ||
				alEqual(op, "l.fmin") ||
				alEqual(op, "l.fmax") ||
				alEqual(op, "l.fsub") ||
				alEqual(op, "l.fneg") ||
				alEqual(op, "l.fabs") ||
				alEqual(op, "l.fadd") ||
				alEqual(op, "l.fmul") ||
				alEqual(op, "l.fdiv") ||
				alEqual(op, "l.fsqrt") ||
				alEqual(op, "l.ffloor") ||
				alEqual(op, "l.fceil") ||
				alEqual(op, "l.ftrunc") ||
				alEqual(op, "h.f64.box") ||
				alEqual(op, "h.f64.unbox")) {
				return 32
			} else {
				return 0
			}
		}()
		return xaAirM4bLOpMaskInsts(insts, alWrap((i + 1)), n, (m | bit))
	}
}

// Single-pass O(insts) feature bitmask across `blocks[b..nb)` (bit 1=cold/pwf-cold, 2=loop-header, 4..256=opcodes).
// local
func xaAirM4bLScanMaskLoop(blocks []any, b int64, nb int64, m int64) int64 {
	if ((b >= nb) || (m == 511)) {
		return m
	} else {
		blk := alVecRef(blocks, b)
		ba := xaAirBlkAttrs(blk)
		m1 := func() any { if (alTruthy(xaAirVHasAttrP(ba, "cold")) || alTruthy(xaAirVHasAttrP(ba, "pwf-cold"))) { return (m | 1) }; return m }()
		m2 := func() any { if alTruthy(xaAirVHasAttrP(ba, "loop-header")) { return (m1 | 2) }; return m1 }()
		iv := xaAirBlkInsts(blk)
		return xaAirM4bLScanMaskLoop(blocks, alWrap((b + 1)), nb, xaAirM4bLOpMaskInsts(iv, 0, alLen(iv), m2))
	}
}

// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-pre`: skips provably no-op loop/f64/bswap/str-bypass/O2 passes.
func xaAirM4bOptLFnPre(fn0 any) any {
	f00 := xaAirOptLFnCore(xaAirWproofPeerDrop(fn0))
	b00 := xaAirFnBlocks(f00)
	nb0 := func() any { if vecp(b00) { return alLen(b00) }; return 0 }()
	loopP := xaAirOptLoopEnabledP(f00)
	pm := func() any { if (nb0 >= func() any { if alTruthy(loopP) { return 12 }; return 32 }()) { return xaAirM4bLScanMaskLoop(b00, 0, nb0, 0) }; return 511 }()
	if (!alTruthy(loopP)) {
		fa1 := func() any { if ((pm & 260) == 0) { return f00 }; return xaAirOptLBswapFn(f00) }()
		fa2 := xaAirOptLUnswitchFn(fa1)
		f0a := func() any { if (alEq(fa2, f00) && ((pm & 32) == 0)) { return fa2 }; return xaAirOptLFminmaxFn(fa2) }()
		cyc := xaAirM4bBlksHasCycleP(xaAirFnBlocks(f0a), xaAirFnBlkidx(f0a))
		f1 := func() any { if alTruthy(cyc) { return xaAirOptLicmFn(xaAirOptLicmVsumFn(f0a)) }; return f0a }()
		caps1 := xaAirFnCaps(f1)
		f2 := func() any {
			if ((!(alEq(f1, f0a))) &&
				numberp(caps1) &&
				(!((caps1 & 512) == 0)) &&
				(!(alLen(xaAirFnBlocks(f1)) == alLen(xaAirFnBlocks(f0a))))) {
				return xaAirOptLFnCore(f1)
			} else {
				return f1
			}
		}()
		f2a := func() any { if alTruthy(cyc) { return xaAirOptLHoistImm64Fn(xaAirOptLUnrollScanFn(f2)) }; return f2 }()
		return xaAirOptLCseImm64Fn(f2a)
	} else {
		fa1 := func() any { if ((pm & 260) == 0) { return f00 }; return xaAirOptLBswapFn(f00) }()
		fa2 := xaAirOptLicmSinkFn(fa1)
		fa3 := xaAirOptLUnswitchFn(fa2)
		fa4 := func() any { if (alEq(fa3, f00) && (((pm & 8) == 0) || ((pm & 128) == 0))) { return fa3 }; return xaAirOptLStrBypassFn(fa3) }()
		fa5 := func() any { if (alEq(fa4, f00) && ((pm & 32) == 0)) { return fa4 }; return xaAirOptLFminmaxFn(fa4) }()
		f0 := xaAirOptLAlgFoldFn(xaAirOptLIfconvFn(fa5))
		cyc := xaAirM4bBlksHasCycleP(xaAirFnBlocks(f0), xaAirFnBlkidx(f0))
		f1 := func() any { if alTruthy(cyc) { return xaAirOptLicmFn(xaAirOptLicmVsumFn(f0)) }; return f0 }()
		caps1 := xaAirFnCaps(f1)
		f2 := func() any {
			if ((!(alEq(f1, f0))) &&
				numberp(caps1) &&
				(!((caps1 & 512) == 0)) &&
				(!(alLen(xaAirFnBlocks(f1)) == alLen(xaAirFnBlocks(f0))))) {
				return xaAirOptLFnCore(f1)
			} else {
				return f1
			}
		}()
		if alTruthy(xaAirVHasAttrP(xaAirFnAttrs(f2), "opt-size")) {
			return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn(func() any { if alTruthy(cyc) { return xaAirOptLHoistImm64Fn(xaAirOptLO2Pre(f2)) }; return xaAirOptLO2Pre(f2) }()))
		} else if alTruthy(cyc) {
			return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn(xaAirOptLHoistImm64Fn(xaAirOptBwFn(xaAirOptLoopFn(xaAirOptLO2Pre(xaAirOptLUnrollScanFn(f2)))))))
		} else {
			f2p := func() any { if (alEq(f2, f00) && ((pm & 40) == 0)) { return f2 }; return xaAirOptLO2Pre(f2) }()
			f2b := func() any { if (alEq(f2p, f00) && ((pm & 8) == 0)) { return f2p }; return xaAirOptBwFn(f2p) }()
			return xaAirOptLO2PostPre(xaAirOptLCseImm64Fn(f2b))
		}
	}
}

// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn-post-ro`: skips provably no-op DAG `uiv2` rollback loops
// (`c-base == 0`), `-O1`-only skips, and idempotent `r1-sar3` / `r1-sink-br` re-runs.
func xaAirM4bOptLFnPostRo(fn any, roFns any) any {
	nm := alStr(xaAirFnName(fn))
	bnm := xaAirM4bBaseNm(nm)
	if (!(alEqual(nm, bnm))) {
		return xaAirOptLFnPostRo(fn, roFns)
	} else {
		loopP := xaAirOptLoopEnabledP(fn)
		blks := xaAirFnBlocks(fn)
		nb := func() any { if vecp(blks) { return alLen(blks) }; return 0 }()
		probeP := alAnd((nb >= 4), func() any { return xaAirPwfAnyProbeP(blks, 0, nb) })
		cyc := func() any { if (alTruthy(loopP) && (!alTruthy(probeP))) { return xaAirM4bBlksHasCycleP(blks, xaAirFnBlkidx(fn)) }; return true }()
		q0 := func() any { if alTruthy(probeP) { return xaAirOptPwfFnRo(fn, roFns) }; return fn }()
		q1a := func() any {
			if (!alTruthy(loopP)) {
				return q0
			} else if (alTruthy(probeP) || alTruthy(cyc)) {
				return xaAirOptLShlFactorFn(q0)
			} else {
				fb0 := xaAirOptLShlFactorCore(q0)
				fb1 := xaAirOptLColdSinkFn(fb0)
				if (alEq(fb0, q0) && alEq(fb1, fb0)) {
					return fb1
				} else {
					return xaAirOptLShlFactorCore(fb1)
				}
			}
		}()
		q1 := func() any { if ((!alTruthy(loopP)) || alEq(q1a, q0)) { return q1a }; return xaAirOptLDemandedMaskFn(xaAirOptLIdxDispFn(xaAirOptLOvfCseFn(q1a))) }()
		if (!alTruthy(loopP)) {
			q5 := xaAirOptBrSelectFn(xaAirOptSbBatchFn(q1))
			if (xaAirWproofCallsOf(q5) == nil) {
				return q5
			} else {
				return xaAirWproofLCheck(q5)
			}
		} else {
			q6 := xaAirOptR1DedupPhiFn(xaAirOptBrSelectFn(xaAirOptSbBatchFn(xaAirOptLvIdTrampFn(q1))))
			qblks := xaAirFnBlocks(q6)
			qnb := alLen(qblks)
			qm := func() any { if (qnb >= 16) { return xaAirM4bLScanMaskLoop(qblks, 0, qnb, 0) }; return 511 }()
			q7 := xaAirOptR1Sar3Fn(q6)
			s3f1 := alEq(q7, q6)
			q8 := func() any { if ((qm & 2) == 0) { return q7 }; return xaAirOptR1UnboxLhFn(q7) }()
			q9 := func() any { if (alEq(q8, q7) && (((qm & 4) == 0) || ((qm & 8) == 0))) { return q8 }; return xaAirOptR1UltAddFn(q8) }()
			skip10 := alAnd(s3f1, func() any { return (alEq(q8, q7) && alEq(q9, q8)) })
			q10 := func() any { if alTruthy(skip10) { return q9 }; return xaAirOptR1Sar3Fn(q9) }()
			s3f2 := func() any { if alTruthy(skip10) { return true }; return alEq(q10, q9) }()
			q11 := func() any { if (alEq(q10, q6) && ((qm & 8) == 0)) { return q10 }; return xaAirOptR1BceWinFn(q10) }()
			q12 := func() any { if (alEq(q11, q6) && ((qm & 4) == 0)) { return q11 }; return xaAirOptR1UntagUseFn(q11) }()
			q13 := func() any { if (alTruthy(s3f2) && alEq(q11, q10) && alEq(q12, q11)) { return q12 }; return xaAirOptR1Sar3Fn(q12) }()
			q14 := xaAirOptR2PostDomFn(q13)
			q15 := xaAirOptR1SinkBrFn(q14)
			q16 := func() any { if (alEq(q15, q6) && ((qm & 16) == 0)) { return q15 }; return xaAirOptR1Load2WinFn(q15) }()
			q17 := func() any { if (alEq(q15, q14) && alEq(q16, q15)) { return q16 }; return xaAirOptR1SinkBrFn(q16) }()
			q18 := xaAirOptR1SinkColdFn(q17)
			if (xaAirWproofCallsOf(q18) == nil) {
				return q18
			} else {
				return xaAirWproofLCheck(q18)
			}
		}
	}
}

// Prescanned bit-identical M4b twin of `xa-air-opt-l-fn`.
func xaAirM4bOptLFn(fn0 any) any {
	return xaAirM4bOptLFnPostRo(xaAirM4bOptLFnPre(fn0), nil)
}

