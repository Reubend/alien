// [Alien pure view (go) | 234 fns, 0 structs | 0 effectful]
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

// Work budget shared by projection normalization, bound checking and parameterized-impl search per resolution.
func xaTrmpBudget() any {
	return 4096
}

// Every type parameter of a trait record, in declaration order (a Wave-T11 record carries only the first).
func xaTrmpTrecTps(trec any) any {
	tps := xaNthSafe(4, trec)
	if pairp(tps) {
		return tps
	} else {
		return []any{nth(1, trec)}
	}
}

// Number of type parameters of a trait record.
func xaTrmpTrecN(trec any) any {
	return xaListLen(xaTrmpTrecTps(trec))
}

// Supertraits of a trait record as `(super-low index ...)` entries; a Wave-T11 record maps its identity supers.
func xaTrmpTrecSmaps(trec any) any {
	sm := xaNthSafe(5, trec)
	if pairp(sm) {
		return sm
	} else {
		return xaTrmpIdentSmaps(xaNthSafe(3, trec), nil)
	}
}

// Identity index maps `(s 0)` of the Wave-T11 supertrait names of a single-parameter trait.
func xaTrmpIdentSmaps(ss any, acc any) any {
	if (pairp(ss) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpIdentSmaps(alTail(ss), alCons([]any{alHead(ss), 0}, acc))
	}
}

// Associated type declarations of a trait record, `((name-low disp (bound-low ...)) ...)`.
func xaTrmpTrecAssocs(trec any) any {
	return xaNthSafe(6, trec)
}

// Trait record of a lowercase trait name, or nil.
func xaTrmpTrec(tlow any, ctx any) any {
	h := xaAvlGet(alCat("t:", tlow), ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Tests whether a trait takes the Wave-T15 path: several parameters, associated types or index-mapped supers.
func xaTrmpMpTrecP(trec any) any {
	return pairp(xaNthSafe(4, trec))
}

// Tests whether a datum is a keyword symbol such as `:type` or `:where`.
func xaTrmpKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && (alLen(alStr(x)) > 1) && alEqual(alAt(alStr(x), 0), 58))
}

// Tests whether a datum is the `:type` keyword that heads an associated type entry.
func xaTrmpTypeKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":type"))
}

// Tests whether a trait or impl body entry is an associated type entry `(:type ...)`.
func xaTrmpAssocEntryP(e any) any {
	return alAnd(pairp(e), func() any { return xaTrmpTypeKwP(alHead(e)) })
}

// Position of a string in a list, or -1.
func xaTrmpIndexOf(s any, xs any, i any) any {
	if (pairp(xs) == nil) {
		return -1
	} else if alEqual(s, alHead(xs)) {
		return i
	} else {
		return xaTrmpIndexOf(s, alTail(xs), (i + 1))
	}
}

// Elements of `xs` at each index of `is`, in index order (nil for an out-of-range index).
func xaTrmpPick(xs any, is any, acc any) any {
	if (pairp(is) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpPick(xs, alTail(is), alCons(xaNthSafe(alHead(is), xs), acc))
	}
}

// AVL substitution binding each name of `ns` to the element of `tys` in the same position.
func xaTrmpZipAvl(ns any, tys any, acc any) any {
	if ((pairp(ns) == nil) || (pairp(tys) == nil)) {
		return acc
	} else {
		return xaTrmpZipAvl(alTail(ns), alTail(tys), xaAvlPut(alHead(ns), alHead(tys), acc))
	}
}

// Joins a list of strings with a separator.
func xaTrmpJoin(xs any, sep any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else if alEqual(acc, "") {
		return xaTrmpJoin(alTail(xs), sep, alHead(xs))
	} else {
		return xaTrmpJoin(alTail(xs), sep, alCat(acc, alCat(sep, alHead(xs))))
	}
}

// Display form of a type tuple in diagnostics: `(i64 str)`.
func xaTrmpTupleShow(tys any) any {
	return formatSexp(tys)
}

// Canonical identity of a concrete type tuple: the Wave-T11 identity for one position, else the printed list
// of the per-position structural keys (printing is injective under the One Reader rule).
func xaTrmpTupleIdent(tys any) any {
	if (alTail(tys) == nil) {
		return xaTrTyIdent(alHead(tys))
	} else {
		return formatSexp(xaTrmpKeys(tys, nil))
	}
}

// Structural keys of every type of a list.
func xaTrmpKeys(tys any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpKeys(alTail(tys), alCons(xaTrTyKey(alHead(tys)), acc))
	}
}

// Mangled component of a type tuple: per-position components joined by `__`, or nil when one has none.
func xaTrmpTupleComp(tys any, acc any) any {
	if (pairp(tys) == nil) {
		return acc
	} else {
		c := xaTrTyComp(alHead(tys))
		if (c == nil) {
			return nil
		} else if (acc == nil) {
			return xaTrmpTupleComp(alTail(tys), c)
		} else {
			return xaTrmpTupleComp(alTail(tys), alCat(acc, alCat("__", c)))
		}
	}
}

// Validates the type parameter list of a multi-parameter trait header into lowercase names.
func xaTrmpChkTparams(xs any, disp any, seen any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		panic(alCat("Trait error: malformed header of trait ", disp))
	} else {
		p := alHead(xs)
		raw := func() any { if (symbolp(p) && (!(p == nil))) { return alStr(p) }; return "" }()
		low := stringDowncase(raw)
		if alTruthy(xaTrmpKwP(p)) {
			panic(alCat("Type error: keyword ", alCat(raw, " is not a type parameter")))
		} else if alTruthy(xaSymBangP(p)) {
			panic(alCat("Trait error: invalid effect parameter ", alCat(raw, alCat(" in the header of trait ", disp))))
		} else if (alEqual(raw, "") ||
			alTruthy(xaPrimTypeNameP(low)) ||
			(stringFind(raw, "/", 0) >= 0) ||
			alEqual(alAt(raw, 0), 32)) {
			panic(alCat("Trait error: invalid type parameter ", alCat(func() any { if alEqual(raw, "") { return formatSexp(p) }; return raw }(), alCat(" in trait ", disp))))
		} else if alTruthy(xaSbHasP(low, seen)) {
			panic(alCat("Trait error: trait ", alCat(disp, alCat(" declares type parameter ", alCat(raw, " twice")))))
		} else {
			return xaTrmpChkTparams(alTail(xs), disp, xaAvlPut(low, true, seen), alCons(low, acc))
		}
	}
}

// Tests whether a trait declaration needs the Wave-T15 path: several header parameters, an associated type entry,
// or a supertrait applied to anything but the trait's single parameter.
func xaTrmpTraitFormP(f any) any {
	hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
	return alAnd(
		pairp(hdr),
		func() any {
			return alAnd(
				xaProperListP(hdr),
				func() any {
					return alAnd(
						pairp(alTail(hdr)),
						func() any {
							return alOr(
								pairp(alTail(alTail(hdr))),
								func() any {
									return alOr(
										xaTrmpKwP(nth(1, hdr)),
										func() any {
											return alOr(
												xaDeclNameBadP(alHead(hdr)),
												func() any {
													return alOr(
														xaDeclNameBadP(nth(1, hdr)),
														func() any {
															return alOr(
																xaTrmpHasAssocP(alTail(alTail(f))),
																func() any {
																	return xaTrmpNonidentSuperP(alTail(alTail(f)), nth(1, hdr))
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
}

// Tests whether a trait body declares an associated type.
func xaTrmpHasAssocP(xs any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if alTruthy(xaTrmpAssocEntryP(alHead(xs))) {
		return true
	} else {
		return xaTrmpHasAssocP(alTail(xs))
	}
}

// Tests whether a `:super` clause applies a supertrait to anything other than the single parameter `tp`.
func xaTrmpNonidentSuperP(xs any, tp any) any {
	if (alAnd(
		pairp(xs),
		func() any {
			return alAnd(xaTrSuperKwP(alHead(xs)), func() any { return (pairp(alTail(xs)) && pairp(nth(1, xs))) })
		},
	) == nil) {
		return nil
	} else {
		spec := nth(1, xs)
		return xaTrmpNonidentLoop(
			func() any { if symbolp(alHead(spec)) { return []any{spec} }; return spec }(),
			tp,
		)
	}
}

// Scans supertrait entries for one that is not a single-argument `(Super x)` (the Wave-T11 path validates those,
// with its own diagnostics, when the declaring trait has one parameter).
func xaTrmpNonidentLoop(es any, tp any) any {
	if (pairp(es) == nil) {
		return nil
	} else if (pairp(alHead(es)) && pairp(alTail(alHead(es))) && (alTail(alTail(alHead(es))) == nil)) {
		return xaTrmpNonidentLoop(alTail(es), tp)
	} else {
		return true
	}
}

// Validates one `(Super tpi ... [E ...])` supertrait entry of a Wave-T15 trait into `(super-low index ...)`: the
// supertrait must be declared, applied at its own arity, to parameters of the declaring trait (trailing effect
// arguments, Wave-T18 rule 15, are validated and recorded by `xa-tref-super-effs`).
func xaTrmpSuperEntry(e any, disp any, low any, tps any, ctx any) any {
	_sh := func() any {
		if (pairp(e) &&
			alTruthy(xaProperListP(e)) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			pairp(alTail(e))) {
			return true
		} else {
			panic(alCat("Trait error: trait ", alCat(disp, " has a malformed :super clause")))
		}
	}()
	sdisp := alStr(alHead(e))
	slow := stringDowncase(sdisp)
	_self := func() any { if alEqual(slow, low) { return func() any { panic(alCat("Trait error: trait ", alCat(disp, " is its own supertrait"))) }() }; return true }()
	srec := xaTrmpTrec(slow, ctx)
	prov := alAnd((srec == nil), func() any { return xaSbHasP(" ?iface", ctx) })
	_k := func() any { if ((srec == nil) && (prov == nil)) { return func() any { panic(alCat("Trait error: unknown supertrait ", alCat(sdisp, alCat(" of trait ", disp)))) }() }; return true }()
	targs := alTail(xaTrefStripApp(e))
	_ar := func() any { if alTruthy(prov) { return true }; return xaTrmpChkArity(sdisp, xaTrmpTrecN(srec), xaListLen(targs)) }()
	idx := xaTrmpSuperIdxs(targs, tps, sdisp, disp, nil)
	_cy := func() any { if alTruthy(xaTrEffMemberP(low, xaTrmpSuperNamesClose([]any{slow}, ctx))) { return func() any { panic(alCat("Trait error: supertrait cycle between ", alCat(disp, alCat(" and ", sdisp)))) }() }; return true }()
	return alCons(slow, idx)
}

// Fails with the Section 2.9 arity diagnostic unless a trait application has the trait's own arity.
func xaTrmpChkArity(tdisp any, want any, got any) any {
	if alEqual(want, got) {
		return true
	} else {
		panic(alCat("Type error: trait ", alCat(tdisp, alCat(" expects ", alCat(alStr(want), alCat(func() any { if alEqual(want, 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(got)))))))
	}
}

// Indices into the declaring trait's parameters of every argument of a supertrait entry.
func xaTrmpSuperIdxs(xs any, tps any, sdisp any, disp any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		a := alHead(xs)
		i := func() any { if symbolp(a) { return xaTrmpIndexOf(stringDowncase(alStr(a)), tps, 0) }; return -1 }()
		if (i < 0) {
			panic(alCat("Trait error: supertrait ", alCat(sdisp, alCat(" of trait ", alCat(disp, alCat(" must be applied to type parameters of ", disp))))))
		} else {
			return xaTrmpSuperIdxs(alTail(xs), tps, sdisp, disp, alCons(i, acc))
		}
	}
}

// Transitive supertrait names of a work list (each visited once, the walk bounded), over index-mapped records.
func xaTrmpSuperNamesClose(work any, ctx any) any {
	return xaTrmpSncLoop(work, ctx, nil, nil, 0)
}

// Breadth-first walk of `xa-trmp-super-names-close`.
func xaTrmpSncLoop(work any, ctx any, seen any, acc any, n any) any {
	if ((pairp(work) == nil) || (n > xaTrSuperCap())) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(alHead(work), seen)) {
		return xaTrmpSncLoop(alTail(work), ctx, seen, acc, (n + 1))
	} else {
		r := xaTrmpTrec(alHead(work), ctx)
		return xaTrmpSncLoop(
			xaAppendFast(
				alTail(work),
				func() any { if (r == nil) { return nil }; return xaTrmpSmapNames(xaTrmpTrecSmaps(r), nil) }(),
			),
			ctx,
			xaAvlPut(alHead(work), true, seen),
			alCons(alHead(work), acc),
			(n + 1),
		)
	}
}

// Supertrait names of a list of index-mapped entries.
func xaTrmpSmapNames(sm any, acc any) any {
	if (pairp(sm) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSmapNames(alTail(sm), alCons(alHead(alHead(sm)), acc))
	}
}

// Validates every supertrait entry of a Wave-T15 trait, dropping an exact repeat.
func xaTrmpSuperEntries(es any, disp any, low any, tps any, ctx any, acc any) any {
	if (pairp(es) == nil) {
		return reverse(acc)
	} else {
		e := xaTrmpSuperEntry(alHead(es), disp, low, tps, ctx)
		return xaTrmpSuperEntries(
			alTail(es),
			disp,
			low,
			tps,
			ctx,
			func() any { if alTruthy(xaTrmpEntryMemberP(e, acc)) { return acc }; return alCons(e, acc) }(),
		)
	}
}

// Tests whether an index-mapped supertrait entry is already in a list.
func xaTrmpEntryMemberP(e any, es any) any {
	if (pairp(es) == nil) {
		return nil
	} else if alEqual(formatSexp(e), formatSexp(alHead(es))) {
		return true
	} else {
		return xaTrmpEntryMemberP(e, alTail(es))
	}
}

// Wave-T11 identity supertrait names of a single-parameter trait: entries applying a unary super to index 0.
func xaTrmpIdentNames(sm any, n any, acc any) any {
	if ((pairp(sm) == nil) || (n > 1)) {
		return reverse(acc)
	} else if (alEqual(xaListLen(alHead(sm)), 2) && alEqual(nth(1, alHead(sm)), 0)) {
		return xaTrmpIdentNames(alTail(sm), n, alCons(alHead(alHead(sm)), acc))
	} else {
		return xaTrmpIdentNames(alTail(sm), n, acc)
	}
}

// Splits a trait body into `(assoc-entries . method-entries)`, keeping source order inside each.
func xaTrmpSplitAssocs(xs any, as any, ms any) any {
	if (pairp(xs) == nil) {
		return alCons(reverse(as), reverse(ms))
	} else if alTruthy(xaTrmpAssocEntryP(alHead(xs))) {
		return xaTrmpSplitAssocs(alTail(xs), alCons(alHead(xs), as), ms)
	} else {
		return xaTrmpSplitAssocs(alTail(xs), as, alCons(alHead(xs), ms))
	}
}

// Validates the Wave-T15 trait form `(trait (T a b ...) [:super ...] [(:type A ...)] method ...)` into the trait
// table, with its methods (`m:`) and associated type names (`at:`) in the program-wide member namespace.
func xaTrmpAddTrait(f any, ctx any) any {
	hdr := nth(1, f)
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			(!(alHead(hdr) == nil))) {
			return true
		} else {
			panic("Trait error: expected (trait (Name a) (method ((x a) ...) -> R) ...)")
		}
	}()
	disp := alStr(alHead(hdr))
	low := stringDowncase(disp)
	_sp := xaRecChkDeclName(disp)
	_nmok := func() any {
		if (alTruthy(xaBuiltinTypeNameP(xaTrBaseName(low))) ||
			(xaTrQualNameOkP(low) == nil) ||
			alTruthy(xaDeclNameBadP(alHead(hdr)))) {
			panic(alCat("Trait error: invalid trait name ", disp))
		} else {
			return true
		}
	}()
	eps := xaTrefHdrEps(alTail(hdr), disp, nil, nil)
	thdr := xaTrefHdrTypes(alTail(hdr), nil)
	_np := func() any { if pairp(thdr) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " expects at least 1 type parameter"))) }() }()
	tps := xaTrmpChkTparams(thdr, disp, nil, nil)
	_dup := func() any { if alTruthy(xaSbHasP(alCat("t:", low), ctx)) { return func() any { panic(alCat("Trait error: duplicate trait ", disp)) }() }; return true }()
	sp := xaTrSplitSuper(alTail(alTail(f)), disp)
	smaps := xaTrmpSuperEntries(alHead(sp), disp, low, tps, ctx, nil)
	sa := xaTrmpSplitAssocs(alTail(sp), nil, nil)
	assocs := xaTratParseDecls(alHead(sa), disp, low, tps, ctx, nil, nil)
	ms := alTail(sa)
	_m0 := func() any { if pairp(ms) { return true }; return func() any { panic(alCat("Trait error: trait ", alCat(disp, " declares no methods"))) }() }()
	ms2 := xaTratExpandBareMs(ms, assocs, tps, nil)
	tp1 := func() any { if (alTail(tps) == nil) { return alHead(tps) }; return nil }()
	actx := xaTratAddNames(assocs, low, ctx)
	recs0 := xaTrExpRecs(xaTrParseMethods(ms2, disp, tp1, actx, nil, nil), tps, actx, nil)
	recs := xaTrmpMethodDets(recs0, tps, disp, actx, nil)
	_mm := xaTrChkMethodMods(recs, xaTrNameMod(low), disp)
	eff := xaTrefWithSuperEffs(
		xaTrefChkTrait(recs, eps, disp),
		xaTrefSuperEffs(alHead(sp), eps, disp, ctx, nil),
	)
	rec := xaTrefTrecWithEff(
		[]any{disp, alHead(tps), recs, xaTrmpIdentNames(smaps, xaListLen(tps), nil), tps, smaps, assocs},
		eff,
	)
	ctx1 := xaAvlPut(alCat("t:", low), rec, actx)
	return xaTrAddMethods(recs, low, ctx1)
}

// Determinacy and mention check of each method of a Wave-T15 trait: every trait parameter must occur in a
// parameter type or the return type outside projection arguments. Slot 5 becomes the first-parameter dispatch
// index of the first trait parameter (-1 when none) and slot 8 the record `((tp . arg-index-or-nil) ...)`.
func xaTrmpMethodDets(recs any, tps any, disp any, ctx any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		dets := xaTrmpDetsOf(tps, nth(2, r), nth(3, r), nth(1, r), disp, ctx, nil)
		single := (alTail(tps) == nil)
		idx := func() any { if alTruthy(single) { return nth(5, r) }; return xaTrDispIdx(nth(2, r), alHead(tps), 0) }()
		return xaTrmpMethodDets(
			alTail(recs),
			tps,
			disp,
			ctx,
			alCons([]any{
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				idx,
				xaNthSafe(6, r),
				xaNthSafe(7, r),
				dets,
			}, acc),
		)
	}
}

// Determinacy entries of one method: the first parameter whose type mentions each trait parameter, nil when only
// the return type mentions it, and the Section 2.9 diagnostic when neither does.
func xaTrmpDetsOf(tps any, ps any, ret any, mdisp any, disp any, ctx any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		tp := alHead(tps)
		i := xaTrmpParamMention(ps, tp, 0, ctx)
		_m := func() any { if ((i >= 0) || alTruthy(xaTrmpMentionsP(ret, tp, ctx))) { return true }; return func() any { panic(alCat("Trait error: method ", alCat(mdisp, alCat(" of trait ", alCat(disp, alCat(" does not mention type parameter ", tp)))))) }() }()
		return xaTrmpDetsOf(
			alTail(tps),
			ps,
			ret,
			mdisp,
			disp,
			ctx,
			alCons(alCons(tp, func() any { if (i >= 0) { return i }; return nil }()), acc),
		)
	}
}

// Index of the first `(name . type)` parameter whose type mentions `tp` outside projections, or -1.
func xaTrmpParamMention(ps any, tp any, i any, ctx any) any {
	if (pairp(ps) == nil) {
		return -1
	} else if alTruthy(xaTrmpMentionsP(alTail(alHead(ps)), tp, ctx)) {
		return i
	} else {
		return xaTrmpParamMention(alTail(ps), tp, (i + 1), ctx)
	}
}

// Tests whether a type expression mentions the type variable `tp` outside the arguments of a projection.
func xaTrmpMentionsP(ty any, tp any, ctx any) any {
	return xaTrmpMentionsLoop([]any{ty}, tp, ctx)
}

// Explicit-stack walk of `xa-trmp-mentions-p`.
func xaTrmpMentionsLoop(stk any, tp any, ctx any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrmpMentionsLoop(rem, tp, ctx)
		} else if symbolp(x) {
			if alEqual(stringDowncase(alStr(x)), tp) {
				return true
			} else {
				return xaTrmpMentionsLoop(rem, tp, ctx)
			}
		} else if (pairp(x) && alTruthy(xaTratProjP(x, ctx))) {
			return xaTrmpMentionsLoop(rem, tp, ctx)
		} else if pairp(x) {
			return xaTrmpMentionsLoop(alCons(alHead(x), alCons(alTail(x), rem)), tp, ctx)
		} else {
			return xaTrmpMentionsLoop(rem, tp, ctx)
		}
	}
}

// Environment mode of `xa-tr-subst-tp` (a nil type parameter): with a `" ?bare"` entry the bare associated type
// names of the map it holds are expanded, otherwise every trait parameter is substituted at once through the
// AVL map `env`, which is how an impl of a multi-parameter trait instantiates its signatures and default bodies.
func xaTrmpSubstMode(ty any, env any) any {
	h := xaAvlGet(" ?bare", env)
	nm := xaAvlGet(" ?norm", env)
	if (!(h == nil)) {
		return xaTratBareTy(ty, alTail(h))
	} else if (nm == nil) {
		return xaTrSubstEnv(ty, env)
	} else {
		n := alTail(nm)
		return xaTratNormalize(xaTrSubstEnv(ty, env), nth(0, n), []any{nth(1, n), nth(2, n), nth(3, n)})
	}
}

// Tests whether an `(impl X Y ...)` form is parameterized: `Y` is a proper list headed by a symbol that is no
// definition keyword (`def`, `defun`, `def-`, `defun-local`, by base name) and no keyword such as `:type`. Every
// reader of impl headers shares this rule, so `(impl (T i64) (def- m ...))` is a concrete impl everywhere.
func xaTrmpPimplFormP(f any) any {
	return alAnd(
		pairp(alTail(f)),
		func() any {
			return alAnd(
				pairp(alTail(alTail(f))),
				func() any {
					return alAnd(
						pairp(nth(1, f)),
						func() any {
							return alAnd(
								pairp(nth(2, f)),
								func() any {
									return alAnd(
										xaProperListP(nth(2, f)),
										func() any {
											return (symbolp(alHead(nth(2, f))) &&
												(!(alHead(nth(2, f)) == nil)) &&
												(xaTrmpKwP(alHead(nth(2, f))) == nil) &&
												(xaStrIn(
													xaTrBaseName(stringDowncase(alStr(alHead(nth(2, f))))),
													"def",
													"defun",
													"def-",
													"defun-local",
												) == nil))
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

// Trait application header of an impl form (`(Trait T ...)`), whichever of the two shapes it takes.
func xaTrmpImplHdr(f any) any {
	if alTruthy(xaTrmpPimplFormP(f)) {
		return xaTrefStripApp(nth(2, f))
	} else if pairp(alTail(f)) {
		return xaTrefStripApp(nth(1, f))
	} else {
		return nil
	}
}

// Target types of an impl form, `(T1 ... Tn)`.
func xaTrmpImplTargets(f any) any {
	h := xaTrmpImplHdr(f)
	if pairp(h) {
		return alTail(h)
	} else {
		return nil
	}
}

// Wave-T15 A+B: rejects an impl any of whose target positions is a structural record type, written directly or
// through a type alias (impl variables shadow aliases of the same name). Records are not impl targets this wave.
func xaTrmpChkRecTargets(f any, ctx any) any {
	ivs := func() any { if alTruthy(xaTrmpPimplFormP(f)) { return xaTrmpRecIvars(nth(1, f), nil) }; return nil }()
	return xaTrmpChkRecTargetsLoop(xaTrmpImplTargets(f), ivs, ctx)
}

// Walks the target positions of `xa-trmp-chk-rec-targets`, expanding aliases before the record test.
func xaTrmpChkRecTargetsLoop(tys any, ivs any, ctx any) any {
	if (pairp(tys) == nil) {
		return true
	} else if (alTruthy(xaRecTypeP(alHead(tys))) ||
		(((symbolp(alHead(tys)) && (!(alHead(tys) == nil))) ||
				(pairp(alHead(tys)) && alTruthy(xaProperListP(alHead(tys))) && symbolp(alHead(alHead(tys))))) &&
			alTruthy(xaRecTypeP(xaTrExpTy(alHead(tys), ivs, ctx))))) {
		panic("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
	} else {
		return xaTrmpChkRecTargetsLoop(alTail(tys), ivs, ctx)
	}
}

// Lowercase names of a parameterized impl's variables, from `(a (b Trait ...) ...)`; malformed entries are skipped
// here and reported by the impl's own validation.
func xaTrmpRecIvars(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaTrmpRecIvars(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else if (pairp(alHead(xs)) && symbolp(alHead(alHead(xs))) && (!(alHead(alHead(xs)) == nil))) {
		return xaTrmpRecIvars(alTail(xs), alCons(stringDowncase(alStr(alHead(alHead(xs)))), acc))
	} else {
		return xaTrmpRecIvars(alTail(xs), acc)
	}
}

// Tests whether an impl form takes the Wave-T15 lowering: its trait is a Wave-T15 trait, or its body binds an
// associated type (rejected there when the trait declares none).
func xaTrmpImplFormP(f any, ctx any) any {
	h := xaTrmpImplHdr(f)
	trec := func() any { if (pairp(h) && symbolp(alHead(h)) && (!(alHead(h) == nil))) { return xaTrmpTrec(stringDowncase(alStr(alHead(h))), ctx) }; return nil }()
	return alOr(
		alAnd(trec, func() any { return xaTrmpMpTrecP(trec) }),
		func() any {
			return xaTrmpHasAssocP(func() any { if alTruthy(xaTrmpPimplFormP(f)) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }())
		},
	)
}

// Parses one target position of an impl into its pattern; `ivs` names the impl's own variables.
func xaTrmpParsePattern(ty any, ivs any, tdisp any, tydisp any, ctx any) any {
	nm := xaTrTyname(ty)
	if (alTruthy(nm) && alTruthy(xaStrInListP(nm, ivs))) {
		return []any{alSym("v"), nm}
	} else if (alTruthy(nm) && (alTruthy(xaTrPrimTypeP(nm)) || alTruthy(xaSbHasP(alCat("ty:", nm), ctx)))) {
		return []any{alSym("c"), ty}
	} else if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		pairp(alTail(ty)) &&
		pairp(ivs)) {
		h := stringDowncase(alStr(alHead(ty)))
		vs := xaTrLows(alTail(ty), nil)
		_ok := func() any { if (alEqual(xaListLen(vs), xaListLen(alTail(ty))) && alTruthy(xaTrmpAllInP(vs, ivs))) { return true }; return func() any { panic(alCat("Impl error: target ", alCat(tydisp, alCat(" of trait ", alCat(tdisp, " must apply each constructor to distinct impl variables"))))) }() }()
		_ca := xaTrChkCtor(h, xaListLen(vs), tdisp, tydisp, ctx)
		return alCons(alSym("k"), alCons(h, vs))
	} else {
		panic(alCat("Impl error: invalid target type ", alCat(xaTrTyShow(ty), alCat(" for trait ", alCat(tdisp, func() any { if pairp(ivs) { return "" }; return "; a structured target is implemented by (impl ((a Trait) ...) (Trait (C a ...)) ...)" }())))))
	}
}

// Tests whether every name of `xs` occurs in `ys`.
func xaTrmpAllInP(xs any, ys any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaStrInListP(alHead(xs), ys)) {
		return xaTrmpAllInP(alTail(xs), ys)
	} else {
		return nil
	}
}

// Parses every target position of an impl into patterns.
func xaTrmpParsePatterns(tys any, ivs any, tdisp any, tydisp any, ctx any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpParsePatterns(
			alTail(tys),
			ivs,
			tdisp,
			tydisp,
			ctx,
			alCons(xaTrmpParsePattern(alHead(tys), ivs, tdisp, tydisp, ctx), acc),
		)
	}
}

// Impl variables a list of patterns mentions, in order and with repeats.
func xaTrmpPatternVars(pats any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else if alEq(alHead(alHead(pats)), alSym("v")) {
		return xaTrmpPatternVars(alTail(pats), alCons(nth(1, alHead(pats)), acc))
	} else if alEq(alHead(alHead(pats)), alSym("k")) {
		return xaTrmpPatternVars(alTail(pats), xaTrRevOnto(reverse(alTail(alTail(alHead(pats)))), acc))
	} else {
		return xaTrmpPatternVars(alTail(pats), acc)
	}
}

// Linearity: no impl variable occurs twice across the target positions.
func xaTrmpChkLinear(vs any, seen any, tdisp any) any {
	if (vs == nil) {
		return true
	} else if alTruthy(xaSbHasP(alHead(vs), seen)) {
		panic(alCat("Impl error: impl variable ", alCat(alHead(vs), alCat(" occurs twice in the target of trait ", tdisp))))
	} else {
		return xaTrmpChkLinear(alTail(vs), xaAvlPut(alHead(vs), true, seen), tdisp)
	}
}

// Every declared impl variable must occur in the target, which is what binds it at an instance.
func xaTrmpChkUsed(ivs any, vs any, tdisp any) any {
	if (ivs == nil) {
		return true
	} else if alTruthy(xaStrInListP(alHead(ivs), vs)) {
		return xaTrmpChkUsed(alTail(ivs), vs, tdisp)
	} else {
		panic(alCat("Impl error: impl variable ", alCat(alHead(ivs), alCat(" does not occur in the target of trait ", tdisp))))
	}
}

// Anchoring: a parameterized impl needs at least one concrete or constructor position.
func xaTrmpChkAnchor(pats any, tdisp any) any {
	if (pats == nil) {
		panic(alCat("Impl error: impl of ", alCat(tdisp, " must anchor at least one position")))
	} else if alEq(alHead(alHead(pats)), alSym("v")) {
		return xaTrmpChkAnchor(alTail(pats), tdisp)
	} else {
		return true
	}
}

// Mangled component of one pattern: a concrete type's component, a constructor's z-encoded head, or `zv`.
func xaTrmpPatternComp(p any) any {
	if alEq(alHead(p), alSym("c")) {
		return xaTrTyComp(nth(1, p))
	} else if alEq(alHead(p), alSym("k")) {
		return xaTrZenc(nth(1, p))
	} else {
		return "zv"
	}
}

// Component of a pattern tuple: per-position components joined by `__`.
func xaTrmpPatternsComp(pats any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xaTrmpPatternsComp(
			alTail(pats),
			func() any { if (acc == nil) { return xaTrmpPatternComp(alHead(pats)) }; return alCat(acc, alCat("__", xaTrmpPatternComp(alHead(pats)))) }(),
		)
	}
}

// Tests whether two target patterns unify: a variable unifies with anything, two concrete types iff equal, two
// constructor patterns iff their heads (and arities) agree; a concrete named type never unifies with one.
func xaTrmpPatOverlapP(p any, q any) any {
	if (alEq(alHead(p), alSym("v")) || alEq(alHead(q), alSym("v"))) {
		return true
	} else if (alEq(alHead(p), alSym("c")) && alEq(alHead(q), alSym("c"))) {
		return alEqual(xaTrTyKey(nth(1, p)), xaTrTyKey(nth(1, q)))
	} else if (alEq(alHead(p), alSym("k")) && alEq(alHead(q), alSym("k"))) {
		return (alEqual(nth(1, p), nth(1, q)) && alEqual(xaListLen(p), xaListLen(q)))
	} else {
		return nil
	}
}

// Tests whether two pattern tuples overlap position-wise (O(N)).
func xaTrmpOverlapP(ps any, qs any) any {
	if ((ps == nil) || (qs == nil)) {
		return true
	} else if alTruthy(xaTrmpPatOverlapP(alHead(ps), alHead(qs))) {
		return xaTrmpOverlapP(alTail(ps), alTail(qs))
	} else {
		return nil
	}
}

// Impl targets of one trait registered so far, `((patterns . tuple-display) ...)` (local and seeded).
func xaTrmpIpOf(tlow any, ctx any) any {
	h := xaAvlGet(alCat("ip:", tlow), ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Local coherence: rejects an impl whose target tuple unifies with one already registered for the trait.
func xaTrmpChkOverlap(pats any, tydisp any, tdisp any, ips any) any {
	if (ips == nil) {
		return true
	} else if alTruthy(xaTrmpOverlapP(pats, alHead(alHead(ips)))) {
		panic(alCat("Impl error: overlapping impls of trait ", alCat(tdisp, alCat(" for ", alCat(alTail(alHead(ips)), alCat(" and ", tydisp))))))
	} else {
		return xaTrmpChkOverlap(pats, tydisp, tdisp, alTail(ips))
	}
}

// Registers one impl target for the overlap check.
func xaTrmpNoteIp(tlow any, pats any, tydisp any, ctx any) any {
	return xaAvlPut(alCat("ip:", tlow), alCons(alCons(pats, tydisp), xaTrmpIpOf(tlow, ctx)), ctx)
}

// Names of an impl's `((name trait ...) ...)` variable declarations.
func xaTrmpCars(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpCars(alTail(xs), alCons(alHead(alHead(xs)), acc))
	}
}

// Substitution an impl of a Wave-T15 trait instantiates the trait's signatures with: every trait parameter
// bound to its target type, plus the `" ?norm"` entry through which `xa-trmp-subst-mode` normalizes the
// projections the substitution exposes (this impl's own bindings first, then every registered impl).
func xaTrmpImplEnv(tps any, targets any, tlow any, pats any, binds any, ctx any) any {
	return xaAvlPut(" ?norm", []any{ctx, tlow, pats, binds}, xaTrmpZipAvl(tps, targets, nil))
}

// Validates and lowers one impl of a Wave-T15 trait, concrete `(impl (T A B) ...)` or parameterized
// `(impl (a (b Show)) (T (pair a b) str) ...)`, returning `(lowered-defs . ctx)`.
func xaTrmpLowerImpl(f any, ctx any) any {
	pimpl := xaTrmpPimplFormP(f)
	hdr := xaTrmpImplHdr(f)
	_sh := func() any {
		if (alTruthy(xaProperListP(f)) &&
			pairp(hdr) &&
			alTruthy(xaProperListP(hdr)) &&
			symbolp(alHead(hdr)) &&
			(!(alHead(hdr) == nil)) &&
			pairp(alTail(hdr))) {
			return true
		} else {
			panic("Impl error: expected (impl (Trait T ...) (def method ((x T) ...) -> R body) ...)")
		}
	}()
	tdisp := alStr(alHead(hdr))
	tlow := stringDowncase(tdisp)
	trec := xaTrmpTrec(tlow, ctx)
	_tk := func() any { if (trec == nil) { return func() any { panic(alCat("Impl error: unknown trait ", tdisp)) }() }; return true }()
	targets := alTail(hdr)
	_ar := xaTrmpChkArity(tdisp, xaTrmpTrecN(trec), xaListLen(targets))
	psplit := func() any { if alTruthy(pimpl) { return xaTrefPimplSplit(nth(1, f), tdisp, nil, nil, nil) }; return nil }()
	ivars0 := func() any { if alTruthy(pimpl) { return xaTrPimplTps(alHead(psplit), tdisp, nil, nil) }; return nil }()
	_ct := xaTrChkPimplTps(ivars0, tdisp, ctx)
	_cs := xaTrefChkShorthand(ivars0, alCat("impl of trait ", tdisp), ctx)
	ivs := xaTrmpCars(ivars0, nil)
	tydisp := func() any { if (alTail(targets) == nil) { return xaTrTyShow(alHead(targets)) }; return xaTrmpTupleShow(targets) }()
	ie := xaTrefImplEff(f, trec, tdisp, tydisp, pimpl, nth(1, psplit), nth(2, psplit), ctx)
	ivars := xaTrefMergeIvars(ivars0, nth(3, ie), nil)
	srecs := func() any { if (nth(0, ie) == nil) { return nth(2, trec) }; return xaTrefSigmaRecs(nth(2, trec), nth(0, ie), nil) }()
	pats := xaTrmpParsePatterns(targets, ivs, tdisp, tydisp, ctx, nil)
	pvs := xaTrmpPatternVars(pats, nil)
	_ln := xaTrmpChkLinear(pvs, nil, tdisp)
	_us := xaTrmpChkUsed(ivs, pvs, tdisp)
	_an := func() any { if alTruthy(pimpl) { return xaTrmpChkAnchor(pats, tdisp) }; return true }()
	_ov := xaTrmpChkOverlap(pats, tydisp, tdisp, xaTrmpIpOf(tlow, ctx))
	sa := xaTrmpSplitAssocs(
		func() any { if alTruthy(pimpl) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }(),
		nil,
		nil,
	)
	binds := xaTratParseBindings(alHead(sa), trec, tdisp, tydisp, ivs, ctx, nil)
	ds := xaTratExpandBareMs(alTail(sa), xaTrmpTrecAssocs(trec), nil, binds)
	env := xaTrmpImplEnv(xaTrmpTrecTps(trec), targets, tlow, pats, binds, ctx)
	tycomp := func() any { if alTruthy(pimpl) { return xaTrmpPatternsComp(pats, nil) }; return xaTrmpTupleComp(targets, nil) }()
	hps := func() any { if alTruthy(pimpl) { return xaTrefPimplHps(xaTrPimplHps(ivars0, nil), nth(1, psplit), nth(2, psplit)) }; return nil }()
	lr := xaTrLowerMethods(
		ds,
		[]any{tdisp, nil, srecs},
		tlow,
		tdisp,
		tycomp,
		tydisp,
		env,
		hps,
		nil,
		nil,
		ctx,
	)
	_sdf := xaTrmpChkSeededDefaults(xaNthSafe(7, trec), alTail(lr), tdisp, tlow, ctx)
	inh := xaTrInheritMethods(srecs, alTail(lr), tlow, nil, tdisp, tycomp, tydisp, env, hps, ctx, nil)
	info := []any{tlow, tdisp, pats, targets, tydisp, ivars, binds, tycomp}
	return alCons(xaAppendFast(alHead(lr), inh), xaTrmpNoteDc(
		inh,
		xaTrmpConsOf(alCons(tlow, targets), ivars, ctx),
		xaTrNoteInherited(
			inh,
			xaTrNameMod(tlow),
			xaTrefReg(
				tlow,
				trec,
				pimpl,
				xaTrmpTupleIdent(targets),
				tycomp,
				ie,
				xaTrmpRegImpl(info, trec, ctx),
			),
		),
	))
}

// Registers one lowered Wave-T15 impl: its target for the overlap check, its concrete tuple (`i:`, `im:`,
// `ab:`) or parameterized record (`pp:`, and `p:` for a single-parameter trait so Wave-T11 dispatch finds it),
// and a note for the supertrait check that runs once the whole top level is lowered.
func xaTrmpRegImpl(info any, trec any, ctx any) any {
	tlow := nth(0, info)
	pats := nth(2, info)
	targets := nth(3, info)
	tydisp := nth(4, info)
	ivars := nth(5, info)
	ctx1 := xaAvlPut(" ?mpimpls", alCons(info, xaTrmpNotes(ctx)), xaTrmpNoteIp(tlow, pats, tydisp, ctx))
	if (ivars == nil) {
		ident := xaTrmpTupleIdent(targets)
		return xaAvlPut(
			alCat("ab:", xaTrK2(tlow, ident)),
			nth(6, info),
			xaTrRegImplMethods(
				nth(2, trec),
				tlow,
				ident,
				nth(7, info),
				xaAvlPut(alCat("i:", xaTrK2(tlow, ident)), tydisp, ctx1),
			),
		)
	} else {
		return xaTrmpRegPimpl(info, ctx1)
	}
}

// Registers a parameterized Wave-T15 impl under `pp:<trait>` as `(patterns ivars tydisp binds comp targets)`.
func xaTrmpRegPimpl(info any, ctx any) any {
	tlow := nth(0, info)
	pats := nth(2, info)
	rec := []any{pats, nth(5, info), nth(4, info), nth(6, info), nth(7, info), nth(3, info)}
	old := xaAvlGet(alCat("pp:", tlow), ctx)
	ctx1 := xaAvlPut(
		alCat("pp:", tlow),
		alCons(rec, func() any { if (old == nil) { return nil }; return alTail(old) }()),
		ctx,
	)
	p0 := alHead(pats)
	if ((alTail(pats) == nil) && alEq(alHead(p0), alSym("k")) && alTruthy(nth(7, info))) {
		return xaAvlPut(
			alCat("p:", xaTrK2(tlow, nth(1, p0))),
			[]any{nth(5, info), alTail(alTail(p0)), alHead(nth(3, info)), nth(4, info), nth(6, info)},
			ctx1,
		)
	} else {
		return ctx1
	}
}

// Wave-T15 impls noted for the supertrait check.
func xaTrmpNotes(ctx any) any {
	h := xaAvlGet(" ?mpimpls", ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Records the in-scope constraints of each inherited default method (`dc:<helper>`), which Section 2.6 step 3
// resolves its still-undetermined trait calls against.
func xaTrmpNoteDc(ds any, cl any, ctx any) any {
	if (ds == nil) {
		return ctx
	} else {
		nm := xaTrDefName(alHead(ds))
		return xaTrmpNoteDc(
			alTail(ds),
			cl,
			func() any { if (nm == nil) { return ctx }; return xaAvlPut(alCat("dc:", nm), cl, ctx) }(),
		)
	}
}

// Closed constraint set of an impl: its own trait application, the unary bounds of its variables, and the
// supertrait closure of both, as `((trait-low . args) ...)`.
func xaTrmpConsOf(self any, ivars any, ctx any) any {
	return xaTrmpCloseCons(alCons(self, xaTrmpUnaryCons(ivars, nil)), ctx)
}

// Constraints `(trait-low var)` of `((var Trait ...) ...)` bound declarations.
func xaTrmpUnaryCons(cps any, acc any) any {
	if (cps == nil) {
		return reverse(acc)
	} else {
		return xaTrmpUnaryCons(alTail(cps), xaTrmpUnaryCons1(alHead(alHead(cps)), alTail(alHead(cps)), acc))
	}
}

// Pushes `(trait-low var)` for each trait of one variable's bound list.
func xaTrmpUnaryCons1(v any, ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaTrmpUnaryCons1(v, alTail(ts), alCons([]any{stringDowncase(alHead(ts)), alSym(v)}, acc))
	}
}

// Supertrait closure of a constraint list through the index maps, each constraint kept once and the walk
// bounded by `xa-tr-super-cap`.
func xaTrmpCloseCons(cs any, ctx any) any {
	return xaTrmpCloseLoop(cs, ctx, nil, nil, 0)
}

// Work-list walk of `xa-trmp-close-cons`.
func xaTrmpCloseLoop(work any, ctx any, seen any, acc any, n any) any {
	if ((work == nil) || (n > xaTrSuperCap())) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(xaTrmpConKey(alHead(work)), seen)) {
		return xaTrmpCloseLoop(alTail(work), ctx, seen, acc, (n + 1))
	} else {
		c := alHead(work)
		r := xaTrmpTrec(alHead(c), ctx)
		more := func() any { if (r == nil) { return nil }; return xaTrmpSuperInsts(xaTrmpTrecSmaps(r), alTail(c), nil) }()
		return xaTrmpCloseLoop(
			xaAppendFast(alTail(work), more),
			ctx,
			xaAvlPut(xaTrmpConKey(c), true, seen),
			alCons(c, acc),
			(n + 1),
		)
	}
}

// Key of one constraint: its trait and the structural keys of its arguments.
func xaTrmpConKey(c any) any {
	return xaTrK2(alHead(c), formatSexp(xaTrmpKeys(alTail(c), nil)))
}

// The supertrait constraints one constraint's arguments induce through a trait's index maps.
func xaTrmpSuperInsts(sm any, args any, acc any) any {
	if (sm == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSuperInsts(
			alTail(sm),
			args,
			alCons(alCons(alHead(alHead(sm)), xaTrmpPick(args, alTail(alHead(sm)), nil)), acc),
		)
	}
}

// Checks the supertrait obligations of every Wave-T15 impl the unit lowered, once the whole top level is lowered.
func xaTrmpChkSupers(notes any, ctx any) any {
	if (notes == nil) {
		return true
	} else {
		info := alHead(notes)
		trec := xaTrmpTrec(nth(0, info), ctx)
		_c := xaTrmpChkSuperList(xaTrmpTrecSmaps(trec), info, ctx)
		_b := xaTrmpChkAssocBounds(xaTrmpTrecAssocs(trec), info, ctx)
		return xaTrmpChkSupers(alTail(notes), ctx)
	}
}

// Section 3.3 item 5: the type an impl binds each associated type to implements every bound the trait declares
// on it (a bare impl variable through the impl's own constraints), checked once every impl is registered.
func xaTrmpChkAssocBounds(assocs any, info any, ctx any) any {
	if (pairp(assocs) == nil) {
		return true
	} else {
		a := alHead(assocs)
		b := xaTratBindOfBase(alHead(a), nth(6, info))
		bad := func() any { if (b == nil) { return nil }; return xaTrmpFirstUnmet(nth(2, a), b, nth(5, info), ctx) }()
		if (bad == nil) {
			return xaTrmpChkAssocBounds(alTail(assocs), info, ctx)
		} else {
			panic(alCat("Impl error: associated type ", alCat(nth(1, a), alCat(" of impl of trait ", alCat(nth(1, info), alCat(" for ", alCat(nth(4, info), alCat(" is bound to ", alCat(xaTrTyShow(b), alCat(", which does not implement its bound ", xaTrTraitDisp(bad, ctx)))))))))))
		}
	}
}

// The first trait of `trs` the type `ty` is not known to implement under the impl constraints `cps`, or nil.
func xaTrmpFirstUnmet(trs any, ty any, cps any, ctx any) any {
	if (pairp(trs) == nil) {
		return nil
	} else if alTruthy(xaTrmpEntailTy([]any{alHead(trs)}, ty, cps, ctx)) {
		return xaTrmpFirstUnmet(alTail(trs), ty, cps, ctx)
	} else {
		return alHead(trs)
	}
}

// Supertrait obligation of one Wave-T15 impl: a concrete impl needs a real impl of the required tuple (element
// constraints of a matching parameterized impl included); a parameterized impl needs an impl whose own element
// constraints its bounds entail (Section 2.4, mirroring `xa-tr-psuper-ok-p`).
func xaTrmpSuperOkP(slow any, req any, info any, ctx any) any {
	if (nth(5, info) == nil) {
		return xaTrmpHasImplP(slow, req, ctx, 0)
	} else if (alTruthy(xaTrmpClosedTupleP(req)) &&
		alTruthy(xaSbHasP(alCat("i:", xaTrK2(slow, xaTrmpTupleIdent(req))), ctx))) {
		return true
	} else {
		pm := xaTrmpMatchPimpl(req, xaTrmpPpOf(slow, ctx))
		return alAnd(
			pm,
			func() any {
				return xaTrmpEntailPcps(nth(1, alHead(pm)), alTail(pm), nth(5, info), ctx)
			},
		)
	}
}

// Tests that every element constraint `(var trait ...)` of a matched parameterized impl holds for the type its
// variable is bound to, under the requiring impl's own constraints `cps`.
func xaTrmpEntailPcps(scps any, env any, cps any, ctx any) any {
	if (pairp(scps) == nil) {
		return true
	} else if alTruthy(xaTrmpEntailTy(alTail(alHead(scps)), alTail(xaAvlGet(alHead(alHead(scps)), env)), cps, ctx)) {
		return xaTrmpEntailPcps(alTail(scps), env, cps, ctx)
	} else {
		return nil
	}
}

// Tests that a type implements every trait of `need`: an impl variable through the bounds `cps` declares for it
// (supertrait closure included), a closed type through a real impl; any other open type entails nothing.
func xaTrmpEntailTy(need any, ty any, cps any, ctx any) any {
	nm := func() any { if (symbolp(ty) && (!(ty == nil))) { return stringDowncase(alStr(ty)) }; return nil }()
	if (ty == nil) {
		return nil
	} else if (alTruthy(nm) && alTruthy(xaTrCpAssoc(nm, cps))) {
		return xaTrEntailOne(need, ty, cps, ctx)
	} else if alTruthy(xaTrmpMentionsCpsP(ty, cps)) {
		return nil
	} else {
		return xaTrHasTraitsP(need, ty, ctx, 0)
	}
}

// Tests whether a type mentions a variable some constraint entry of `cps` declares.
func xaTrmpMentionsCpsP(ty any, cps any) any {
	if (pairp(cps) == nil) {
		return nil
	} else if alTruthy(xaTrmpTyMentionsP([]any{ty}, alHead(alHead(cps)))) {
		return true
	} else {
		return xaTrmpMentionsCpsP(ty, alTail(cps))
	}
}

// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of types.
func xaTrmpTyMentionsP(stk any, nm any) any {
	if (stk == nil) {
		return nil
	} else if symbolp(alHead(stk)) {
		if (alTruthy(alHead(stk)) && alEqual(stringDowncase(alStr(alHead(stk))), nm)) {
			return true
		} else {
			return xaTrmpTyMentionsP(alTail(stk), nm)
		}
	} else if pairp(alHead(stk)) {
		return xaTrmpTyMentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), nm)
	} else {
		return xaTrmpTyMentionsP(alTail(stk), nm)
	}
}

// Fails closed when one Wave-T15 impl's target tuple lacks an impl of one of its trait's direct supertraits.
func xaTrmpChkSuperList(sm any, info any, ctx any) any {
	if (sm == nil) {
		return true
	} else {
		slow := alHead(alHead(sm))
		req := xaTrmpPick(nth(3, info), alTail(alHead(sm)), nil)
		srec := xaTrmpTrec(slow, ctx)
		ok := func() any {
			if (srec == nil) {
				return nil
			} else if alTruthy(xaTrmpMpTrecP(srec)) {
				return xaTrmpSuperOkP(slow, req, info, ctx)
			} else if (nth(5, info) == nil) {
				return xaTrHasAnyImplP(slow, alHead(req), ctx)
			} else {
				return xaTrPsuperOkP(slow, alHead(req), nth(5, info), ctx)
			}
		}()
		if alTruthy(ok) {
			return xaTrmpChkSuperList(alTail(sm), info, ctx)
		} else {
			panic(alCat("Impl error: ", alCat(func() any { if (alTail(req) == nil) { return "type " }; return "types " }(), alCat(func() any { if (alTail(req) == nil) { return xaTrTyShow(alHead(req)) }; return xaTrmpTupleShow(req) }(), alCat(" must implement supertrait ", alCat(xaTrTraitDisp(slow, ctx), alCat(" required by ", nth(1, info))))))))
		}
	}
}

// Parameterized impl records of a Wave-T15 trait, `((patterns ivars tydisp binds comp targets) ...)`.
func xaTrmpPpOf(tlow any, ctx any) any {
	h := xaAvlGet(alCat("pp:", tlow), ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Tests whether every type of a tuple has a canonical identity (no unknown position).
func xaTrmpClosedTupleP(tys any) any {
	if (tys == nil) {
		return true
	} else if (xaTrTyIdent(alHead(tys)) == nil) {
		return nil
	} else {
		return xaTrmpClosedTupleP(alTail(tys))
	}
}

// Matches a pattern tuple against a type tuple, returning the AVL binding of the impl variables or `'fail`.
func xaTrmpPatsMatch(pats any, tys any, env any) any {
	if ((pats == nil) && (tys == nil)) {
		return env
	} else if ((pats == nil) || (pairp(tys) == nil)) {
		return alSym("fail")
	} else {
		p := alHead(pats)
		ty := alHead(tys)
		env1 := func() any {
			if (ty == nil) {
				return alSym("fail")
			} else if alEq(alHead(p), alSym("v")) {
				return xaAvlPut(nth(1, p), ty, env)
			} else if alEq(alHead(p), alSym("c")) {
				if alEqual(xaTrTyKey(nth(1, p)), xaTrTyKey(ty)) {
					return env
				} else {
					return alSym("fail")
				}
			} else if (pairp(ty) &&
				alTruthy(xaProperListP(ty)) &&
				alEqual(xaTrTyHead(ty), nth(1, p)) &&
				alEqual(xaListLen(alTail(ty)), xaListLen(alTail(alTail(p))))) {
				return xaTrmpZipAvl(alTail(alTail(p)), alTail(ty), env)
			} else {
				return alSym("fail")
			}
		}()
		if alEq(env1, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaTrmpPatsMatch(alTail(pats), alTail(tys), env1)
		}
	}
}

// The unique parameterized impl of a trait whose patterns match a tuple, as `(record . env)`, or nil.
func xaTrmpMatchPimpl(tys any, pps any) any {
	if (pps == nil) {
		return nil
	} else {
		env := xaTrmpPatsMatch(alHead(alHead(pps)), tys, nil)
		if alEq(env, alSym("fail")) {
			return xaTrmpMatchPimpl(tys, alTail(pps))
		} else {
			return alCons(alHead(pps), env)
		}
	}
}

// Wildcard marker an expected type carries for a callee type variable it cannot fix (`" ?want"` hygiene).
func xaTrmpWild() any {
	return alSym("__xat_w")
}

// Expected type of the expression being rewritten, or nil.
func xaTrmpWantGet(tps any) any {
	h := xaAvlGet(" ?want", tps)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// The mode map with `w` as the expected type (unchanged when both are nil, so want-free code pays nothing).
func xaTrmpWantPut(tps any, w any) any {
	if ((w == nil) && (xaTrmpWantGet(tps) == nil)) {
		return tps
	} else {
		return xaAvlPut(" ?want", w, tps)
	}
}

// The mode map with the expected type cleared.
func xaTrmpWantClear(tps any) any {
	return xaTrmpWantPut(tps, nil)
}

// Replaces every callee type variable of `tpset` still free in an expected type by the wildcard, so a caller
// variable can never be captured by a callee parameter of the same name.
func xaTrmpWantHyg(ty any, tpset any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		if alTruthy(xaSbHasP(stringDowncase(alStr(ty)), tpset)) {
			return xaTrmpWild()
		} else {
			return ty
		}
	} else if pairp(ty) {
		return alCons(xaTrmpWantHyg1(alHead(ty), tpset), xaTrmpWantHyg1(alTail(ty), tpset))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trmp-want-hyg` free of non-tail direct self-recursion.
func xaTrmpWantHyg1(ty any, tpset any) any {
	return xaTrmpWantHyg(ty, tpset)
}

// Tests whether an inferred or expected type is imprecise and binds nothing: unknown, `any`, the wildcard, or a
// bare container name.
func xaTrmpWildP(ty any) any {
	return alOr(
		(ty == nil),
		func() any {
			return alOr(
				alEq(ty, 0),
				func() any {
					return alAnd(
						symbolp(ty),
						func() any {
							return xaStrIn(stringDowncase(alStr(ty)), "any", "__xat_w", "map", "vec", "list", "pvec")
						},
					)
				},
			)
		},
	)
}

// Declared parameter types of a `((x T) ...)` / `(x ...)` binder list, nil for an untyped one.
func xaTrmpPtys(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpPtys(
			alTail(ps),
			alCons(func() any { if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) { return nth(1, alHead(ps)) }; return nil }(), acc),
		)
	}
}

// Expected types of the arguments of a constructor under the expected type `w` of the whole call (Section 2.6
// table): `cons` / `list` / `vec` / `values` / `map` / `?` and struct or ADT constructors; nil when none.
func xaTrmpWantCtor(hn0 any, n any, w0 any, ctx any) any {
	hn := xaBiName(hn0)
	w := xaTrmpUnopt(w0)
	wh := func() any { if (pairp(w) && symbolp(alHead(w))) { return stringDowncase(alStr(alHead(w))) }; return nil }()
	wa := func() any { if pairp(w) { return alTail(w) }; return nil }()
	if (w == nil) {
		return nil
	} else if alEqual(hn, "cons") {
		if alEqual(wh, "pair") {
			return []any{nth(0, wa), xaNthSafe(1, wa)}
		} else if alEqual(wh, "list") {
			return []any{alHead(wa), w}
		} else {
			return nil
		}
	} else if alTruthy(xaStrIn(hn, "list", "vec")) {
		if alTruthy(xaStrIn(wh, "list", "vec", "pvec")) {
			return xaTrmpRepeat(alHead(wa), n, nil)
		} else if alEqual(wh, "tuple") {
			return wa
		} else {
			return nil
		}
	} else if alEqual(hn, "values") {
		if alEqual(wh, "values") {
			return wa
		} else {
			return nil
		}
	} else if alEqual(hn, "map") {
		if alEqual(wh, "map") {
			return xaTrmpMapWants(xaNthSafe(1, wa), n, 0, nil)
		} else {
			return nil
		}
	} else if alEqual(hn, "map-put") {
		if alEqual(wh, "map") {
			return []any{w, nil, xaNthSafe(1, wa)}
		} else {
			return nil
		}
	} else {
		return xaTrmpWantFields(hn0, w, ctx)
	}
}

// `n` copies of one expected type.
func xaTrmpRepeat(x any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaTrmpRepeat(x, (n - 1), alCons(x, acc))
	}
}

// Expected types of a `(map k v ...)` literal's arguments: nothing for each key, `v` for each value.
func xaTrmpMapWants(v any, n any, i any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaTrmpMapWants(
			v,
			n,
			(i + 1),
			alCons(func() any { if alEqual((i - (2 * alDiv(i, 2))), 1) { return v }; return nil }(), acc),
		)
	}
}

// Expected types of the arguments of a struct constructor `make-T` or ADT variant: the declared field types,
// with the owner's type parameters bound from the expected type and any other left as the wildcard.
func xaTrmpWantFields(hn any, w any, ctx any) any {
	h := alOr(xaAvlGet(alCat("mkf:", hn), ctx), func() any { return xaAvlGet(alCat("vf:", hn), ctx) })
	if ((h == nil) || (xaTrmpWantOwnerP(alHead(alTail(h)), w) == nil)) {
		return nil
	} else {
		tvs := alHead(alTail(alTail(h)))
		env := xaTrmpZipAvl(tvs, func() any { if pairp(w) { return alTail(w) }; return nil }(), nil)
		return xaTrmpWantHygList(alTail(alTail(alTail(h))), env, xaStrListToAvl(tvs, nil), nil)
	}
}

// Tests whether an expected type names the type a constructor builds (its head or bare name), so an unrelated
// expected type (a union, another struct) never lends the constructor its arguments.
func xaTrmpWantOwnerP(owner any, w any) any {
	wh := func() any {
		if (symbolp(w) && (!(w == nil))) {
			return w
		} else if (pairp(w) && symbolp(alHead(w)) && (!(alHead(w) == nil))) {
			return alHead(w)
		} else {
			return nil
		}
	}()
	return alAnd(wh, func() any { return alEqual(stringDowncase(alStr(wh)), owner) })
}

// The payload type of an optional `(? T)` expected type; any other type unchanged.
func xaTrmpUnopt(w any) any {
	if (pairp(w) && symbolp(alHead(w)) && alEqual(alStr(alHead(w)), "?") && pairp(alTail(w))) {
		return nth(1, w)
	} else {
		return w
	}
}

// Instantiates and sanitizes each declared field type of `xa-trmp-want-fields`.
func xaTrmpWantHygList(tys any, env any, tpset any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpWantHygList(
			alTail(tys),
			env,
			tpset,
			alCons(xaTrmpWantHyg(xaTrSubstEnv(alHead(tys), env), tpset), acc),
		)
	}
}

// Records the ordered field types of a struct constructor or ADT variant (`mkf:` / `vf:`) for constructor wants.
func xaTrmpNoteFields(key any, owner any, tvs any, fields any, ctx any) any {
	return xaAvlPut(
		key,
		alCons(owner, alCons(tvs, xaTrmpFieldTys(fields, tvs, alEqual(alSub(key, 0, 3), "vf:"), ctx, nil))),
		ctx,
	)
}

// Declared types of `(f T)` field entries, after alias expansion; nil for an untyped field. An ADT variant (`adt`)
// may also list positional types.
func xaTrmpFieldTys(fs any, tvs any, adt any, ctx any, acc any) any {
	if (pairp(fs) == nil) {
		return reverse(acc)
	} else {
		f := alHead(fs)
		return xaTrmpFieldTys(
			alTail(fs),
			tvs,
			adt,
			ctx,
			alCons(func() any {
				if (pairp(f) && pairp(alTail(f)) && ((adt == nil) || (xaTrmpFieldTyHeadP(alHead(f), ctx) == nil))) {
					return xaTrExpTy(xaNtStripMarker(nth(1, f)), tvs, ctx)
				} else if (pairp(f) && pairp(alTail(f))) {
					return xaTrExpTy(f, tvs, ctx)
				} else if (alTruthy(adt) &&
					symbolp(f) &&
					(!(f == nil)) &&
					(alTruthy(xaPrimTypeNameP(stringDowncase(alStr(f)))) ||
						alTruthy(xaStrInListP(stringDowncase(alStr(f)), tvs)) ||
						alTruthy(xaSbHasP(alCat("ty:", stringDowncase(alStr(f))), ctx)))) {
					return xaTrExpTy(f, tvs, ctx)
				} else {
					return nil
				}
			}(), acc),
		)
	}
}

// Tests whether the head of a field entry names a type constructor, so `(list i64)` is a positional ADT field type
// rather than a field named `list`.
func xaTrmpFieldTyHeadP(h any, ctx any) any {
	return alAnd(
		symbolp(h),
		func() any {
			return alAnd(
				(!(h == nil)),
				func() any {
					return alOr(
						xaBuiltinTypeCtorP(stringDowncase(alStr(h))),
						func() any {
							return xaSbHasP(alCat("ty:", stringDowncase(alStr(h))), ctx)
						},
					)
				},
			)
		},
	)
}

// Rewrites call arguments left to right, giving argument `i` the expected type of declared type `i` instantiated
// with the bindings the earlier arguments gave the callee's type variables `tpset` (best effort, never failing);
// returns `(arguments types state)` like `xa-tr-rw-args`.
func xaTrmpRwArgsW(xs any, dts any, tpset any, ienv any, env any, tps any, ctx any, st any, acc any, tacc any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(acc), reverse(tacc), st}
	} else {
		dt := func() any { if pairp(dts) { return alHead(dts) }; return nil }()
		w := func() any { if (dt == nil) { return nil }; return xaTrSubstEnv(xaTrmpWantHygUnbound(dt, tpset, ienv), ienv) }()
		r := xaTrRwExpr(alHead(xs), env, xaTrmpWantPut(tps, w), ctx, st)
		ienv1 := func() any { if ((dt == nil) || (tpset == nil)) { return ienv }; return xaTrUnify(dt, nth(1, r), tpset, ienv) }()
		return xaTrmpRwArgsW(
			alTail(xs),
			func() any { if pairp(dts) { return alTail(dts) }; return nil }(),
			tpset,
			ienv1,
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(nth(0, r), acc),
			alCons(nth(1, r), tacc),
		)
	}
}

// Replaces each callee type variable of `tpset` that `ienv` does not bind yet by the wildcard, before the
// bound ones are substituted, so a caller variable sharing a callee parameter's name is never wildcarded.
func xaTrmpWantHygUnbound(ty any, tpset any, ienv any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		nm := stringDowncase(alStr(ty))
		if (alTruthy(xaSbHasP(nm, tpset)) && (xaAvlGet(nm, ienv) == nil)) {
			return xaTrmpWild()
		} else {
			return ty
		}
	} else if pairp(ty) {
		return alCons(xaTrmpWantHygUnbound1(alHead(ty), tpset, ienv), xaTrmpWantHygUnbound1(alTail(ty), tpset, ienv))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trmp-want-hyg-unbound` free of non-tail direct self-recursion.
func xaTrmpWantHygUnbound1(ty any, tpset any, ienv any) any {
	return xaTrmpWantHygUnbound(ty, tpset, ienv)
}

// Rewrites the arguments of one call with the expected types its callee gives them: an ordinary or plain generic
// function's declared parameters, a trait method's parameters over the trait's type parameters, a constrained
// generic's parameters, or a constructor's components under the call's own expected type.
func xaTrmpRwCallArgs(hn any, xs any, env any, tps any, ctx any, st any) any {
	tc := xaTrmpWantClear(tps)
	w := xaTrmpWantGet(tps)
	fh := func() any { if alTruthy(xaTrEnvHasP(hn, env)) { return nil }; return xaAvlGet(alCat("f:", hn), ctx) }()
	mh := func() any { if (alTruthy(fh) || alTruthy(xaTrEnvHasP(hn, env))) { return nil }; return xaAvlGet(alCat("m:", hn), ctx) }()
	gh := func() any { if (alTruthy(fh) || alTruthy(mh) || alTruthy(xaTrEnvHasP(hn, env))) { return nil }; return xaAvlGet(alCat("g:", hn), ctx) }()
	if alTruthy(xaTrEnvHasP(hn, env)) {
		return xaTrRwArgs(xs, env, tc, ctx, st, nil, nil)
	} else if (alTruthy(xaSbHasP(alCat("mkf:", hn), ctx)) || alTruthy(xaSbHasP(alCat("vf:", hn), ctx))) {
		return xaTrmpRwArgsW(
			xs,
			xaTrmpWantFields(hn, xaTrmpUnopt(w), ctx),
			nil,
			nil,
			env,
			tc,
			ctx,
			st,
			nil,
			nil,
		)
	} else if alTruthy(fh) {
		return xaTrmpRwArgsW(
			xs,
			xaTrmpPtys(nth(0, alTail(fh)), nil),
			nth(2, alTail(fh)),
			nil,
			env,
			tc,
			ctx,
			st,
			nil,
			nil,
		)
	} else if alTruthy(mh) {
		trec := xaTrmpTrec(alTail(mh), ctx)
		mrec := xaTrFindMethod(nth(2, trec), hn)
		return xaTrmpRwArgsW(
			xs,
			xaTrmpPairTys(nth(2, mrec), nil),
			xaStrListToAvl(xaTrmpTrecTps(trec), nil),
			nil,
			env,
			tc,
			ctx,
			st,
			nil,
			nil,
		)
	} else if alTruthy(gh) {
		return xaTrmpRwArgsW(
			xs,
			xaTrmpPtys(nth(2, alTail(gh)), nil),
			nth(9, alTail(gh)),
			nil,
			env,
			tc,
			ctx,
			st,
			nil,
			nil,
		)
	} else {
		return xaTrmpRwArgsW(
			xs,
			xaTrmpWantCtor(hn, xaListLen(xs), w, ctx),
			nil,
			nil,
			env,
			tc,
			ctx,
			st,
			nil,
			nil,
		)
	}
}

// Declared types of a trait method's `(name . type)` parameter pairs.
func xaTrmpPairTys(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpPairTys(alTail(ps), alCons(alTail(alHead(ps)), acc))
	}
}

// Matches a declared type over the parameter set `tpset` against an inferred type. Unlike `xa-tr-unify` it fails
// (returning `'fail`) on a constructor mismatch, an arity mismatch or a second binding of one parameter to a
// different type key; imprecise inferred types are wildcards, and projections are skipped (matched last by the
// caller once their arguments are bound). Returns the extended AVL environment.
func xaTrmpMatch(pat any, ty any, tpset any, env any, ctx any) any {
	return xaTrmpMatchLoop([]any{alCons(pat, ty)}, tpset, env, ctx)
}

// Explicit-stack loop of `xa-trmp-match` over `(pattern . type)` pairs.
func xaTrmpMatchLoop(stk any, tpset any, env any, ctx any) any {
	if (stk == nil) {
		return env
	} else {
		pat := alHead(alHead(stk))
		ty := alTail(alHead(stk))
		rem := alTail(stk)
		if ((pat == nil) || alTruthy(xaTrmpWildP(ty))) {
			return xaTrmpMatchLoop(rem, tpset, env, ctx)
		} else if (numberp(pat) && alEqual(pat, ty)) {
			return xaTrmpMatchLoop(rem, tpset, env, ctx)
		} else if (pairp(pat) && alTruthy(xaTratProjP(pat, ctx))) {
			return xaTrmpMatchLoop(rem, tpset, env, ctx)
		} else if alTruthy(xaTrefEffargP(pat)) {
			return xaTrmpMatchLoop(rem, tpset, env, ctx)
		} else if symbolp(pat) {
			return xaTrmpMatchSym(pat, ty, rem, tpset, env, ctx)
		} else if alTruthy(xaTrStructRefP(pat)) {
			return xaTrmpMatchLoop(alCons(alCons(nth(1, pat), ty), rem), tpset, env, ctx)
		} else if (alTruthy(xaRecTypeP(pat)) && alTruthy(xaRecTypeP(ty))) {
			prs := xaTrmpRecPairs(pat, ty, true)
			if alEq(prs, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaTrmpMatchLoop(xaTrRevOnto(prs, rem), tpset, env, ctx)
			}
		} else if (pairp(pat) &&
			pairp(ty) &&
			alTruthy(xaProperListP(pat)) &&
			alTruthy(xaProperListP(ty)) &&
			alEqual(xaTrTyHead(pat), xaTrTyHead(ty)) &&
			alEqual(xaListLen(pat), xaListLen(ty))) {
			return xaTrmpMatchLoop(xaTrmpZipPairs(alTail(pat), alTail(ty), rem), tpset, env, ctx)
		} else {
			return alSym("fail")
		}
	}
}

// One symbol position of the checked matcher: binds or checks a parameter, or compares a concrete name.
func xaTrmpMatchSym(pat any, ty any, rem any, tpset any, env any, ctx any) any {
	s := stringDowncase(alStr(pat))
	h := func() any { if alTruthy(xaSbHasP(s, tpset)) { return xaAvlGet(s, env) }; return nil }()
	if (alTruthy(xaSbHasP(s, tpset)) && (h == nil)) {
		return xaTrmpMatchLoop(rem, tpset, xaAvlPut(s, ty, env), ctx)
	} else if alTruthy(xaSbHasP(s, tpset)) {
		if (alTruthy(xaTrmpWildP(alTail(h))) || alEqual(xaTrTyKey(alTail(h)), xaTrTyKey(ty))) {
			return xaTrmpMatchLoop(
				rem,
				tpset,
				func() any { if alTruthy(xaTrmpWildP(alTail(h))) { return xaAvlPut(s, ty, env) }; return env }(),
				ctx,
			)
		} else {
			return alSym("fail")
		}
	} else if alEqual(s, xaTrTyKey(ty)) {
		return xaTrmpMatchLoop(rem, tpset, env, ctx)
	} else if alEqual(s, "any") {
		return xaTrmpMatchLoop(rem, tpset, env, ctx)
	} else {
		return alSym("fail")
	}
}

// Pushes the position-wise `(pattern . type)` pairs of two argument lists onto the stack.
func xaTrmpZipPairs(ps any, ts any, rem any) any {
	if ((pairp(ps) == nil) || (pairp(ts) == nil)) {
		return rem
	} else {
		return xaTrmpZipPairs(alTail(ps), alTail(ts), alCons(alCons(alHead(ps), alHead(ts)), rem))
	}
}

// Structural records are order-insensitive: the `(pattern-field-type . field-type)` pairs of two record types
// aligned by key label. With `strict` (the checked matcher) it is `'fail` on a different head, a required pattern
// field the type lacks, or a closed pattern the type has extra fields for; otherwise only shared labels pair.
func xaTrmpRecPairs(pat any, ty any, strict any) any {
	pp := xaRecParse(pat)
	tfs := xaRecPFields(xaRecParse(ty))
	r := xaTrmpRecPairsLoop(xaRecPFields(pp), tfs, strict, 0, nil)
	if (strict == nil) {
		return alTail(r)
	} else if (alEq(alHead(r), alSym("fail")) || (alEqual(xaRecHeadName(pat), xaRecHeadName(ty)) == nil)) {
		return alSym("fail")
	} else if ((xaRecPOpen(pp) == nil) && (alHead(r) < xaListLen(tfs))) {
		return alSym("fail")
	} else {
		return alTail(r)
	}
}

// Walk of `xa-trmp-rec-pairs` over the pattern's fields, returning `(matched-count . pairs)` or `('fail . nil)`.
func xaTrmpRecPairsLoop(pfs any, tfs any, strict any, n any, acc any) any {
	if (pfs == nil) {
		return alCons(n, reverse(acc))
	} else {
		f := xaRecFieldOf(tfs, alHead(alHead(pfs)))
		if (!(f == nil)) {
			return xaTrmpRecPairsLoop(
				alTail(pfs),
				tfs,
				strict,
				(n + 1),
				alCons(alCons(nth(2, alHead(pfs)), nth(2, f)), acc),
			)
		} else if (alTruthy(strict) && alTruthy(nth(1, alHead(pfs)))) {
			return alCons(alSym("fail"), nil)
		} else {
			return xaTrmpRecPairsLoop(alTail(pfs), tfs, strict, n, acc)
		}
	}
}

// Matches every argument of a call against its declared parameter type, failing at the first contradiction with
// the Section 2.9 argument diagnostic; projection-typed parameters are checked afterwards.
func xaTrmpMatchArgs(ps any, tys any, tpset any, env any, mdisp any, i any, ctx any) any {
	if ((pairp(ps) == nil) || (pairp(tys) == nil)) {
		return env
	} else {
		env1 := xaTrmpMatch(alTail(alHead(ps)), alHead(tys), tpset, env, ctx)
		if alEq(env1, alSym("fail")) {
			panic(alCat("Type error: argument ", alCat(alStr((i + 1)), alCat(" of trait method ", alCat(mdisp, alCat(" expects ", alCat(xaTrTyShow(xaTrSubstEnv(alTail(alHead(ps)), env)), alCat(" but got ", xaTrTyShow(alHead(tys))))))))))
		} else {
			return xaTrmpMatchArgs(alTail(ps), alTail(tys), tpset, env1, mdisp, (i + 1), ctx)
		}
	}
}

// Step 2: binds still-unbound parameters from the expected type against the declared return type; a mismatch
// binds nothing (the typechecker reports it).
func xaTrmpMatchWant(ret any, want any, tpset any, env any, ctx any) any {
	if ((want == nil) || (ret == nil)) {
		return env
	} else {
		w := func() any { if (alTruthy(xaTrmpOptTyP(want)) && (xaTrmpOptTyP(ret) == nil)) { return nth(1, want) }; return want }()
		env1 := xaTrmpMatch(ret, w, tpset, env, ctx)
		if alEq(env1, alSym("fail")) {
			return env
		} else {
			return env1
		}
	}
}

// Tests whether a type is a `(? T)` nullable type: its value position expects `T` (Section 2.6 table).
func xaTrmpOptTyP(ty any) any {
	return (pairp(ty) && symbolp(alHead(ty)) && alEqual(alStr(alHead(ty)), "?") && pairp(alTail(ty)))
}

// Names of the parameters of `tps` that `env` leaves unbound or bound only to a wildcard, in order.
func xaTrmpUnbound(tps any, env any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else if alTruthy(func() any {
		h := xaAvlGet(alHead(tps), env)
		return alOr((h == nil), func() any { return xaTrmpWildP(alTail(h)) })
	}()) {
		return xaTrmpUnbound(alTail(tps), env, alCons(alHead(tps), acc))
	} else {
		return xaTrmpUnbound(alTail(tps), env, acc)
	}
}

// Step 3: the unique in-scope constraint (`" ?cons"`) of trait `tlow` whose already-known positions match the
// call binds the remaining parameters; zero or several matches leave them unbound.
func xaTrmpScopeResolve(tlow any, ttps any, env any, tps any) any {
	h := xaAvlGet(" ?cons", tps)
	if ((h == nil) || (xaTrmpUnbound(ttps, env, nil) == nil)) {
		return env
	} else {
		hits := xaTrmpScopeHits(tlow, ttps, env, alTail(h), nil)
		if (pairp(hits) && (alTail(hits) == nil)) {
			return xaTrmpZipAvl(ttps, alTail(alHead(hits)), env)
		} else {
			return env
		}
	}
}

// Constraints of trait `tlow` whose arguments agree with every bound parameter (distinct by key).
func xaTrmpScopeHits(tlow any, ttps any, env any, cs any, acc any) any {
	if (cs == nil) {
		return acc
	} else if (alEqual(alHead(alHead(cs)), tlow) &&
		alTruthy(xaTrmpAgreeP(ttps, alTail(alHead(cs)), env)) &&
		(xaTrmpConInP(alHead(cs), acc) == nil)) {
		return xaTrmpScopeHits(tlow, ttps, env, alTail(cs), alCons(alHead(cs), acc))
	} else {
		return xaTrmpScopeHits(tlow, ttps, env, alTail(cs), acc)
	}
}

// Tests whether a constraint (by key) is in a list.
func xaTrmpConInP(c any, cs any) any {
	if (cs == nil) {
		return nil
	} else if alEqual(xaTrmpConKey(c), xaTrmpConKey(alHead(cs))) {
		return true
	} else {
		return xaTrmpConInP(c, alTail(cs))
	}
}

// Tests whether every parameter `env` binds agrees with the constraint argument in its position.
func xaTrmpAgreeP(ttps any, args any, env any) any {
	if (ttps == nil) {
		return true
	} else if (pairp(args) == nil) {
		return nil
	} else if alTruthy(func() any {
		h := xaAvlGet(alHead(ttps), env)
		return alOr(
			(h == nil),
			func() any {
				return alOr(
					xaTrmpWildP(alTail(h)),
					func() any {
						return alEqual(xaTrTyKey(alTail(h)), xaTrTyKey(alHead(args)))
					},
				)
			},
		)
	}()) {
		return xaTrmpAgreeP(alTail(ttps), alTail(args), env)
	} else {
		return nil
	}
}

// Step 4: the bound tuple of the trait's parameters, or the determinacy diagnostic for the first unbound one.
func xaTrmpTupleOf(ttps any, env any, tdisp any, mdisp any) any {
	ub := xaTrmpUnbound(ttps, env, nil)
	if pairp(ub) {
		panic(alCat("Type error: cannot determine type parameter ", alCat(alHead(ub), alCat(" of trait ", alCat(tdisp, alCat(" at call to ", alCat(mdisp, "; annotate the expected result type")))))))
	} else {
		return xaTrmpEnvVals(ttps, env, nil)
	}
}

// Values `env` binds for each name, in order.
func xaTrmpEnvVals(ns any, env any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaTrmpEnvVals(alTail(ns), env, alCons(alTail(xaAvlGet(alHead(ns), env)), acc))
	}
}

// Name of the definition being rewritten (diagnostics), from the mode map.
func xaTrmpCurFn(tps any) any {
	h := xaAvlGet(" ?fn", tps)
	if (h == nil) {
		return "this definition"
	} else {
		return alTail(h)
	}
}

// Tests whether a type tuple mentions a type variable of the definition being rewritten.
func xaTrmpTupleOpenP(tys any, tps any) any {
	if (tys == nil) {
		return nil
	} else if alTruthy(xaTrTyOpenP(alHead(tys), tps)) {
		return true
	} else {
		return xaTrmpTupleOpenP(alTail(tys), tps)
	}
}

// Display of a constraint `(Trait T ...)`.
func xaTrmpConShow(tdisp any, tys any) any {
	return formatSexp(alCons(alSym(tdisp), tys))
}

// Entailment of an open constraint inside a template: an in-scope constraint with the same key, or a
// parameterized impl whose patterns match it and whose element constraints are themselves entailed.
func xaTrmpChkEntailed(tlow any, tdisp any, tys any, tps any, ctx any) any {
	if alTruthy(xaTrmpEntailedP(tlow, tys, tps, ctx, 0)) {
		return true
	} else {
		panic(alCat("Type error: constraint ", alCat(xaTrmpConShow(tdisp, tys), alCat(" is not entailed in ", xaTrmpCurFn(tps)))))
	}
}

// Tests whether a constraint `(tlow tys ...)` holds inside a template: in scope, closed and implemented, or
// matched by a parameterized impl of a Wave-T15 trait whose element constraints hold in turn (bounded depth).
func xaTrmpEntailedP(tlow any, tys any, tps any, ctx any, d any) any {
	h := xaAvlGet(" ?cons", tps)
	trec := xaTrmpTrec(tlow, ctx)
	if (d > xaTrDepthCap()) {
		return nil
	} else if (alTruthy(h) && alTruthy(xaTrmpConInP(alCons(tlow, tys), alTail(h)))) {
		return true
	} else if (xaTrmpTupleOpenP(tys, tps) == nil) {
		return xaTrmpHasImplP(tlow, tys, ctx, 0)
	} else if ((trec == nil) || (xaTrmpMpTrecP(trec) == nil)) {
		return xaTrmpEntailUnary(tlow, alHead(tys), tps, ctx, (d + 1))
	} else {
		pm := xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx))
		return alAnd(
			pm,
			func() any {
				return xaTrmpEntailTcps(nth(1, alHead(pm)), alTail(pm), tps, ctx, (d + 1))
			},
		)
	}
}

// Each element constraint `(var trait ...)` of a matched parameterized impl, entailed at its bound type.
func xaTrmpEntailTcps(cps any, env any, tps any, ctx any, d any) any {
	if (pairp(cps) == nil) {
		return true
	} else if alTruthy(xaTrmpEntailTraits(alTail(alHead(cps)), alTail(xaAvlGet(alHead(alHead(cps)), env)), tps, ctx, d)) {
		return xaTrmpEntailTcps(alTail(cps), env, tps, ctx, d)
	} else {
		return nil
	}
}

// Each trait of a list entailed for one type inside a template.
func xaTrmpEntailTraits(trs any, ty any, tps any, ctx any, d any) any {
	if (pairp(trs) == nil) {
		return true
	} else if alTruthy(xaTrmpEntailedP1(stringDowncase(alHead(trs)), []any{ty}, tps, ctx, d)) {
		return xaTrmpEntailTraits(alTail(trs), ty, tps, ctx, d)
	} else {
		return nil
	}
}

// Indirection keeping `xa-trmp-entailed-p` free of non-tail direct self-recursion.
func xaTrmpEntailedP1(tlow any, tys any, tps any, ctx any, d any) any {
	return xaTrmpEntailedP(tlow, tys, tps, ctx, d)
}

// Entailment of an open single-parameter (Wave-T11) constraint the scope does not list: the parameterized impl of
// the type's constructor (`p:`), or a matching Wave-T15 parameterized impl, exists AND each of its element
// constraints is entailed in turn at the type arguments it binds.
func xaTrmpEntailUnary(tlow any, ty any, tps any, ctx any, d any) any {
	head := func() any { if (pairp(ty) && alTruthy(xaProperListP(ty))) { return xaTrTyHead(ty) }; return nil }()
	pr := func() any { if (head == nil) { return nil }; return xaAvlGet(alCat("p:", xaTrK2(tlow, head)), ctx) }()
	pm := func() any { if (pr == nil) { return xaTrmpMatchPimpl([]any{ty}, xaTrmpPpOf(tlow, ctx)) }; return nil }()
	if (!(pr == nil)) {
		return alAnd(
			alEqual(xaListLen(nth(1, alTail(pr))), xaListLen(alTail(ty))),
			func() any {
				return xaTrmpEntailTcps(
					nth(0, alTail(pr)),
					xaTrmpZipAvl(nth(1, alTail(pr)), alTail(ty), nil),
					tps,
					ctx,
					d,
				)
			},
		)
	} else if (!(pm == nil)) {
		return xaTrmpEntailTcps(nth(1, alHead(pm)), alTail(pm), tps, ctx, d)
	} else {
		return nil
	}
}

// Checks the projection-typed parameters of a resolved call once every trait parameter is bound.
func xaTrmpChkProjArgs(ps any, tys any, env any, tps any, ctx any, mdisp any, i any) any {
	if ((pairp(ps) == nil) || (pairp(tys) == nil)) {
		return true
	} else {
		dt := alTail(alHead(ps))
		want := func() any { if alTruthy(xaTratHasProjP(dt, ctx)) { return xaTratFixTy(xaTrSubstEnv(dt, env), tps, ctx) }; return nil }()
		got := alHead(tys)
		if (alTruthy(want) &&
			(xaTratHasProjP(want, ctx) == nil) &&
			(xaTrmpWildP(got) == nil) &&
			(alEqual(xaTrTyKey(want), xaTrTyKey(got)) == nil)) {
			panic(alCat("Type error: argument ", alCat(alStr((i + 1)), alCat(" of trait method ", alCat(mdisp, alCat(" expects ", alCat(xaTrTyShow(want), alCat(" but got ", xaTrTyShow(got)))))))))
		} else {
			return xaTrmpChkProjArgs(alTail(ps), alTail(tys), env, tps, ctx, mdisp, (i + 1))
		}
	}
}

// Instantiates every declared parameter type of a method at the trait parameter binding `env`, projections fixed.
func xaTrmpInstPtys(ps any, env any, tps any, ctx any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpInstPtys(
			alTail(ps),
			env,
			tps,
			ctx,
			alCons(xaTratFixTy(xaTrSubstEnv(alTail(alHead(ps)), env), tps, ctx), acc),
		)
	}
}

// Resolves one call of a Wave-T15 trait method: checked matching of the arguments, the expected type, in-scope
// constraints, then a concrete impl, the unique matching parameterized impl, or (inside a template, on an open
// tuple) a typed stub. Returns `(form type state)` like `xa-tr-rw-method`.
func xaTrmpRwMethod(hn any, args any, tys any, tps any, ctx any, st any) any {
	tlow := alTail(xaAvlGet(alCat("m:", hn), ctx))
	trec := xaTrmpTrec(tlow, ctx)
	tdisp := nth(0, trec)
	ttps := xaTrmpTrecTps(trec)
	mrec := xaTrFindMethod(nth(2, trec), hn)
	ps := nth(2, mrec)
	mdisp := nth(1, mrec)
	_ar := func() any { if alEqual(xaListLen(args), xaListLen(ps)) { return true }; return func() any { panic(alCat("Type error: trait method ", alCat(mdisp, alCat(" expects ", alCat(alStr(xaListLen(ps)), " arguments"))))) }() }()
	tpset := xaStrListToAvl(ttps, nil)
	env0 := xaTrmpMatchArgs(ps, tys, tpset, nil, mdisp, 0, ctx)
	env1 := xaTrmpMatchWant(nth(3, mrec), xaTrmpWantGet(tps), tpset, env0, ctx)
	env2 := xaTrmpScopeResolve(tlow, ttps, env1, tps)
	tuple := xaTrmpTupleOf(ttps, env2, tdisp, mdisp)
	_pj := xaTrmpChkProjArgs(ps, tys, env2, tps, ctx, mdisp, 0)
	rty := xaTratFixTy(xaTrSubstEnv(nth(3, mrec), env2), tps, ctx)
	if (xaTrmpTupleOpenP(tuple, tps) == nil) {
		return xaTrmpRwConc(hn, args, tlow, tdisp, trec, tuple, rty, ctx, st)
	} else if alTruthy(xaTrAbsP(tps)) {
		_e := xaTrmpChkEntailed(tlow, tdisp, tuple, tps, ctx)
		return xaTrefStub(
			tlow,
			trec,
			mrec,
			xaTrmpInstPtys(ps, env2, tps, ctx, nil),
			rty,
			args,
			tuple,
			tps,
			ctx,
			st,
		)
	} else {
		return xaTrmpRwOpenLive(hn, args, tlow, tdisp, trec, tuple, rty, tps, ctx, st, mdisp)
	}
}

// An open tuple in live code (an unconstrained generic, a row-polymorphic function, or a specialization that keeps
// a free parameter) is compiled once for every instantiation, so it must never become a runtime stub: it resolves
// to the unique parameterized impl that covers every instantiation (instantiated with each impl variable bound to
// an open type erased to `any`), or is rejected at compile time.
func xaTrmpRwOpenLive(hn any, args any, tlow any, tdisp any, trec any, tuple any, rty any, tps any, ctx any, st any, mdisp any) any {
	pm := xaTrmpMatchPimpl(tuple, xaTrmpPpOf(tlow, ctx))
	env := func() any { if (pm == nil) { return alSym("fail") }; return xaTrmpEraseEnv(alHead(alHead(pm)), nth(1, alHead(pm)), tuple, alTail(pm), tps) }()
	if alEq(env, alSym("fail")) {
		panic(alCat("Type error: trait method ", alCat(mdisp, alCat(" cannot be resolved at open type ", alCat(xaTrmpConShow(tdisp, tuple), alCat(" in ", alCat(xaTrmpCurFn(tps), "; no impl covers every instantiation, so add a :where constraint")))))))
	} else {
		return xaTrmpRwConc(
			hn,
			args,
			tlow,
			tdisp,
			trec,
			xaTrmpPatsInst(alHead(alHead(pm)), env, nil),
			rty,
			ctx,
			st,
		)
	}
}

// Checks that a parameterized impl matched against an open tuple holds for every instantiation of the open
// variables (no concrete position meets an open type, no constrained impl variable is bound to one) and returns
// its binding with every open-bound impl variable erased to `any`; `'fail` otherwise.
func xaTrmpEraseEnv(pats any, ivars any, tys any, env any, tps any) any {
	if alTruthy(xaTrmpOpenCP(pats, tys, tps)) {
		return alSym("fail")
	} else {
		return xaTrmpEraseLoop(ivars, env, tps)
	}
}

// Tests whether some concrete pattern position of a match meets an open type.
func xaTrmpOpenCP(pats any, tys any, tps any) any {
	if ((pats == nil) || (pairp(tys) == nil)) {
		return nil
	} else if (alEq(alHead(alHead(pats)), alSym("c")) && alTruthy(xaTrTyOpenP(alHead(tys), tps))) {
		return true
	} else {
		return xaTrmpOpenCP(alTail(pats), alTail(tys), tps)
	}
}

// Erases each impl variable bound to an open type to `any`, failing when that variable carries element constraints.
func xaTrmpEraseLoop(ivars any, env any, tps any) any {
	if (ivars == nil) {
		return env
	} else {
		nm := alHead(alHead(ivars))
		h := xaAvlGet(nm, env)
		if ((h == nil) || (xaTrTyOpenP(alTail(h), tps) == nil)) {
			return xaTrmpEraseLoop(alTail(ivars), env, tps)
		} else if pairp(alTail(alHead(ivars))) {
			return alSym("fail")
		} else {
			return xaTrmpEraseLoop(alTail(ivars), xaAvlPut(nm, alSym("any"), env), tps)
		}
	}
}

// Concrete tuple a pattern tuple denotes at an impl-variable binding (constructor heads as lowercase symbols).
func xaTrmpPatsInst(pats any, env any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else {
		p := alHead(pats)
		return xaTrmpPatsInst(
			alTail(pats),
			env,
			alCons(func() any {
				if alEq(alHead(p), alSym("v")) {
					return alTail(xaAvlGet(nth(1, p), env))
				} else if alEq(alHead(p), alSym("c")) {
					return nth(1, p)
				} else {
					return alCons(alSym(nth(1, p)), xaTrmpEnvVals(alTail(alTail(p)), env, nil))
				}
			}(), acc),
		)
	}
}

// Typed stub of a trait call on an open tuple inside a template's abstract check copy (`xa-tr-stub-call` with
// the parameter types already instantiated).
func xaTrmpStubCall(mrec any, ptys any, rty any, args any) any {
	fty := []any{alSym("fn"), ptys, rty, xaTrStubCaps(nth(4, mrec))}
	lam := []any{
		alSym("lambda"),
		xaTrStubParams(ptys, 0, nil),
		alSym("->"),
		rty,
		[]any{alSym("error"), alCat("unreachable trait method stub ", nth(1, mrec))},
	}
	tmps := xaTrStubTmps(args, 0, nil)
	return []any{
		alSym("let"),
		tmps,
		[]any{
			alSym("let"),
			[]any{[]any{alSym("__xat_stub"), []any{alSym("__xa_uniq"), nil, lam, []any{alSym("quote"), fty}}}},
			alCons(alSym("funcall"), alCons(alSym("__xat_stub"), xaTrBinderSyms(tmps, nil))),
		},
	}
}

// Concrete resolution of a fully bound tuple: the concrete impl helper, else an instance of the unique matching
// parameterized impl (element constraints and supertrait obligations checked per instance).
func xaTrmpRwConc(hn any, args any, tlow any, tdisp any, trec any, tuple any, rty any, ctx any, st any) any {
	ident := xaTrmpTupleIdent(tuple)
	im := func() any { if (ident == nil) { return nil }; return xaAvlGet(alCat("im:", xaTrK3(tlow, ident, hn)), ctx) }()
	pm := func() any { if alTruthy(im) { return nil }; return xaTrmpMatchPimpl(tuple, xaTrmpPpOf(tlow, ctx)) }()
	if (!(im == nil)) {
		return []any{alCons(alSym(alTail(im)), args), rty, st}
	} else if (pm == nil) {
		return xaTrmpNoImpl(tdisp, tuple, ctx)
	} else {
		rec := alHead(pm)
		_sd := xaTrmpChkNotSeeded(rec, tdisp, tlow, ctx)
		ivars := nth(1, rec)
		itys := xaTrEnvTys(ivars, alTail(pm), nil)
		_el := xaTrChkImpls(ivars, itys, ctx)
		_sp := xaTrmpChkConcSupers(xaTrmpTrecSmaps(trec), tuple, tdisp, ctx)
		comp := xaTrmpTupleComp(tuple, nil)
		_c := func() any { if (comp == nil) { return func() any { panic(alCat("Type error: types ", alCat(xaTrmpTupleShow(tuple), alCat(" cannot instantiate trait ", tdisp)))) }() }; return true }()
		tmpl := xaTrBimplName(tlow, nth(4, rec), hn)
		own := xaAvlGet(alCat("io:", tmpl), ctx)
		spec := xaTrImplNameC(tlow, comp, hn)
		st1 := xaTrEnqueue(
			tmpl,
			spec,
			[]any{ident},
			itys,
			alTail(pm),
			func() any { if (own == nil) { return nil }; return alTail(own) }(),
			st,
		)
		return []any{alCons(alSym(spec), args), rty, st1}
	}
}

// Section 2.9 missing-impl diagnostic.
func xaTrmpNoImpl(tdisp any, tuple any, ctx any) any {
	if (alTail(tuple) == nil) {
		panic(alCat("Type error: type ", alCat(xaTrTyDispOf(alHead(tuple), ctx), alCat(" does not implement trait ", tdisp))))
	} else {
		panic(alCat("Type error: types ", alCat(xaTrmpTupleShow(tuple), alCat(" do not implement trait ", tdisp))))
	}
}

// Tests whether a concrete tuple implements a trait: a concrete impl, or the unique matching parameterized impl
// whose element constraints hold in turn (the Wave-T11 test for a trait that is not a Wave-T15 trait).
func xaTrmpHasImplP(tlow any, tys any, ctx any, d any) any {
	trec := xaTrmpTrec(tlow, ctx)
	if (trec == nil) {
		return nil
	} else if (xaTrmpMpTrecP(trec) == nil) {
		return alAnd((alTail(tys) == nil), func() any { return xaTrHasImplP(tlow, alHead(tys), ctx, d) })
	} else if (d > xaTrDepthCap()) {
		return nil
	} else if alTruthy(xaSbHasP(alCat("i:", xaTrK2(tlow, xaTrmpTupleIdent(tys))), ctx)) {
		return true
	} else {
		pm := xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx))
		return alAnd(
			pm,
			func() any {
				return xaTrHasCpsP(nth(1, alHead(pm)), xaTrEnvTys(nth(1, alHead(pm)), alTail(pm), nil), ctx, (d + 1))
			},
		)
	}
}

// Re-checks the supertrait obligations of a trait at the concrete tuple one parameterized impl is instantiated at.
func xaTrmpChkConcSupers(sm any, tuple any, tdisp any, ctx any) any {
	if (sm == nil) {
		return true
	} else {
		req := xaTrmpPick(tuple, alTail(alHead(sm)), nil)
		if alTruthy(xaTrmpHasImplP(alHead(alHead(sm)), req, ctx, 0)) {
			return xaTrmpChkConcSupers(alTail(sm), tuple, tdisp, ctx)
		} else {
			panic(alCat("Type error: ", alCat(func() any { if (alTail(req) == nil) { return "type " }; return "types " }(), alCat(func() any { if (alTail(req) == nil) { return xaTrTyShow(alHead(req)) }; return xaTrmpTupleShow(req) }(), alCat(" must implement supertrait ", alCat(xaTrTraitDisp(alHead(alHead(sm)), ctx), alCat(" required by ", tdisp)))))))
		}
	}
}

// The constraint tail of a generic header after `:where`, or nil.
func xaTrmpSplitWhere(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), ":where")) {
		return alTail(ps)
	} else {
		return xaTrmpSplitWhere(alTail(ps))
	}
}

// Tests whether a constraint is an equality constraint `(= (Assoc T ...) T)`.
func xaTrmpEqConP(c any) any {
	return (pairp(c) && symbolp(alHead(c)) && (!(alHead(c) == nil)) && alEqual(alStr(alHead(c)), "="))
}

// Parses the `:where` constraints of a header against the generic's type parameters `alltp`: returns
// `(unary multi eqs)` where `unary` lists `(var trait-disp)` for a single-parameter constraint on a bare header
// variable (the shorthand's meaning), `multi` every other trait constraint as `(trait-low . args)` and `eqs` the
// equality constraints as `(projection . type)`.
func xaTrmpWhereCons(cs any, fname any, alltp any, ctx any, un any, mu any, eqs any) any {
	if (pairp(cs) == nil) {
		return []any{reverse(un), reverse(mu), reverse(eqs)}
	} else {
		c := alHead(cs)
		if alTruthy(xaTrmpEqConP(c)) {
			if (alTruthy(xaProperListP(c)) &&
				alEqual(xaListLen(c), 3) &&
				alTruthy(xaTratProjP(nth(1, c), ctx))) {
				return xaTrmpWhereCons(
					alTail(cs),
					fname,
					alltp,
					ctx,
					un,
					mu,
					alCons(alCons(nth(1, c), nth(2, c)), eqs),
				)
			} else {
				panic(alCat("Type error: malformed equality constraint ", alCat(formatSexp(c), alCat(" in ", fname))))
			}
		} else if (alAnd(
			pairp(c),
			func() any {
				return alAnd(
					xaProperListP(c),
					func() any {
						return (symbolp(alHead(c)) && (!(alHead(c) == nil)) && pairp(alTail(c)))
					},
				)
			},
		) == nil) {
			panic(alCat("Type error: invalid constraint ", alCat(formatSexp(c), alCat(" in ", fname))))
		} else {
			c_2 := alCons(alHead(c), alHead(xaTrefSplitArgs(alTail(c))))
			tdisp := alStr(alHead(c_2))
			tlow := stringDowncase(tdisp)
			trec := xaTrmpTrec(tlow, ctx)
			_k := func() any { if (trec == nil) { return func() any { panic(alCat("Type error: unknown trait ", alCat(tdisp, alCat(" in constraint of ", fname)))) }() }; return true }()
			_a := xaTrmpChkArity(tdisp, xaTrmpTrecN(trec), xaListLen(alTail(c_2)))
			a1 := nth(1, c_2)
			unary := alAnd(
				(alTail(alTail(c_2)) == nil),
				func() any {
					return alAnd(
						symbolp(a1),
						func() any {
							return alAnd((!(a1 == nil)), func() any { return xaStrInListP(stringDowncase(alStr(a1)), alltp) })
						},
					)
				},
			)
			if alTruthy(unary) {
				return xaTrmpWhereCons(
					alTail(cs),
					fname,
					alltp,
					ctx,
					alCons([]any{stringDowncase(alStr(a1)), tdisp}, un),
					mu,
					eqs,
				)
			} else {
				return xaTrmpWhereCons(alTail(cs), fname, alltp, ctx, un, alCons(alCons(tlow, alTail(c_2)), mu), eqs)
			}
		}
	}
}

// Header type variables a constraint list mentions (anywhere in its arguments).
func xaTrmpConsVars(cs any, alltp any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xaTrmpConsVars(alTail(cs), alltp, xaTrmpVarsIn([]any{alTail(alHead(cs))}, alltp, acc))
	}
}

// Header type variables occurring in a list of type expressions, accumulated into `acc` (no duplicates).
func xaTrmpVarsIn(stk any, alltp any, acc any) any {
	if (stk == nil) {
		return acc
	} else if symbolp(alHead(stk)) {
		s := func() any { if (alHead(stk) == nil) { return "" }; return stringDowncase(alStr(alHead(stk))) }()
		return xaTrmpVarsIn(
			alTail(stk),
			alltp,
			func() any { if (alTruthy(xaStrInListP(s, alltp)) && (xaStrInListP(s, acc) == nil)) { return alCons(s, acc) }; return acc }(),
		)
	} else if pairp(alHead(stk)) {
		return xaTrmpVarsIn(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), alltp, acc)
	} else {
		return xaTrmpVarsIn(alTail(stk), alltp, acc)
	}
}

// Merges the shorthand constraints, the unary `:where` constraints and the variables the other constraints
// mention into one `((var trait-disp ...) ...)` list in header declaration order: the constrained parameters a
// specialization is keyed by.
func xaTrmpMergeCps(alltp any, cps0 any, un any, mvars any, acc any) any {
	if (alltp == nil) {
		return reverse(acc)
	} else {
		v := alHead(alltp)
		h := xaTrCpAssoc(v, cps0)
		ts := xaAppendFast(
			func() any { if (h == nil) { return nil }; return alTail(h) }(),
			xaTrmpUnTraits(v, un, nil),
		)
		return xaTrmpMergeCps(
			alTail(alltp),
			cps0,
			un,
			mvars,
			func() any { if (alTruthy(h) || pairp(ts) || alTruthy(xaStrInListP(v, mvars))) { return alCons(alCons(v, ts), acc) }; return acc }(),
		)
	}
}

// Trait names the unary `:where` constraints give one variable.
func xaTrmpUnTraits(v any, un any, acc any) any {
	if (un == nil) {
		return reverse(acc)
	} else if alEqual(v, alHead(alHead(un))) {
		return xaTrmpUnTraits(v, alTail(un), alCons(nth(1, alHead(un)), acc))
	} else {
		return xaTrmpUnTraits(v, alTail(un), acc)
	}
}

// Header ambiguity check (Decision A10): every header type variable of a constrained generic must occur in a
// parameter type or the return type outside projection arguments.
func xaTrmpChkHdrDetermined(alltp any, ptys any, ret any, fname any, ctx any) any {
	if (alltp == nil) {
		return true
	} else if (alTruthy(xaTrmpMentionsP(ptys, alHead(alltp), ctx)) ||
		alTruthy(xaTrmpMentionsP(ret, alHead(alltp), ctx))) {
		return xaTrmpChkHdrDetermined(alTail(alltp), ptys, ret, fname, ctx)
	} else {
		panic(alCat("Type error: type parameter ", alCat(alHead(alltp), alCat(" of ", alCat(fname, " is not determined by its parameters or result (it appears only in :where or inside projections)")))))
	}
}

// Projection entailment of a signature: every projection over header variables needs a constraint (with its
// supertrait closure) of the trait owning the associated type at the same arguments.
func xaTrmpChkProjEntail(stk any, cl any, alltp any, ctx any) any {
	if (stk == nil) {
		return true
	} else if (pairp(alHead(stk)) == nil) {
		return xaTrmpChkProjEntail(alTail(stk), cl, alltp, ctx)
	} else if (alTruthy(xaTratProjP(alHead(stk), ctx)) &&
		pairp(xaTrmpVarsIn([]any{alTail(alHead(stk))}, alltp, nil))) {
		p := alHead(stk)
		tlow := xaTratOwner(stringDowncase(alStr(alHead(p))), ctx)
		if alTruthy(xaTrmpConInP(alCons(tlow, alTail(p)), cl)) {
			return xaTrmpChkProjEntail(alCons(alTail(p), alTail(stk)), cl, alltp, ctx)
		} else {
			panic(alCat("Type error: projection ", alCat(stringDowncase(formatSexp(p)), alCat(" requires a ", alCat(xaTrmpConShow(xaTrTraitDisp(tlow, ctx), alTail(p)), alCat(" constraint on ", xaTrTyShow(nth(1, p))))))))
		}
	} else {
		return xaTrmpChkProjEntail(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			cl,
			alltp,
			ctx,
		)
	}
}

// Rejects a projection in a signature outside a trait-constrained scope (a plain definition).
func xaTrmpChkNoProj(ptys any, ret any, fname any, ctx any) any {
	p := xaTrmpFirstProj([]any{ptys, ret}, ctx)
	if (p == nil) {
		return true
	} else {
		panic(alCat("Type error: projection ", alCat(stringDowncase(formatSexp(p)), " used outside a trait-constrained scope")))
	}
}

// First projection inside a list of type expressions, or nil.
func xaTrmpFirstProj(stk any, ctx any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaTrmpFirstProj(alTail(stk), ctx)
	} else if alTruthy(xaTratProjP(alHead(stk), ctx)) {
		return alHead(stk)
	} else {
		return xaTrmpFirstProj(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), ctx)
	}
}

// Signature analysis of one constrained generic `(def (f a b :where ...) ...)`: returns `(cps multi eqs)` with
// `cps` the merged constrained parameters, after the ambiguity and projection-entailment checks.
func xaTrmpGenericCons(hdr any, fname any, alltp any, cps0 any, ps any, ret any, ctx any) any {
	if ((xaSbHasP(" ?hasat", ctx) == nil) &&
		(alAnd(pairp(hdr), func() any { return xaTrmpSplitWhere(alTail(hdr)) }) == nil)) {
		_hd := func() any { if (cps0 == nil) { return true }; return xaTrmpChkHdrDetermined(alltp, xaTrmpPtys(ps, nil), ret, fname, ctx) }()
		return []any{cps0, nil, nil}
	} else {
		return xaTrmpGenericCons1(hdr, fname, alltp, cps0, ps, ret, ctx)
	}
}

// Full path of `xa-trmp-generic-cons` for a header with `:where` constraints or a program with associated types.
func xaTrmpGenericCons1(hdr any, fname any, alltp any, cps0 any, ps any, ret any, ctx any) any {
	wc := xaTrmpWhereCons(
		func() any { if pairp(hdr) { return xaTrmpSplitWhere(alTail(hdr)) }; return nil }(),
		fname,
		alltp,
		ctx,
		nil,
		nil,
		nil,
	)
	mu := nth(1, wc)
	eqs := nth(2, wc)
	mvars := xaTrmpVarsIn([]any{xaTrmpEqTypes(eqs, nil)}, alltp, xaTrmpConsVars(mu, alltp, nil))
	cps := xaTrmpMergeCps(alltp, cps0, nth(0, wc), mvars, nil)
	ptys := xaTrmpPtys(ps, nil)
	if (cps == nil) {
		_np := xaTrmpChkNoProj(ptys, ret, fname, ctx)
		return []any{nil, nil, nil}
	} else {
		_hd := xaTrmpChkHdrDetermined(alltp, ptys, ret, fname, ctx)
		cl := xaTrmpCloseCons(xaAppendFast(xaTrmpUnaryCons(cps, nil), mu), ctx)
		_pe := xaTrmpChkProjEntail([]any{ptys, ret, xaTrmpEqTypes(eqs, nil)}, cl, alltp, ctx)
		return []any{cps, mu, eqs}
	}
}

// Both sides of every equality constraint, as one list of types.
func xaTrmpEqTypes(eqs any, acc any) any {
	if (eqs == nil) {
		return acc
	} else {
		return xaTrmpEqTypes(alTail(eqs), alCons(alHead(alHead(eqs)), alCons(alTail(alHead(eqs)), acc)))
	}
}

// Rewrites the arguments of an `if`: the test with no expected type, both branches with the form's own.
func xaTrmpRwIfArgs(args any, env any, tps any, ctx any, st any) any {
	if (pairp(args) == nil) {
		return []any{args, nil, st}
	} else {
		rt := xaTrRwExpr(alHead(args), env, xaTrmpWantClear(tps), ctx, st)
		rb := xaTrmpRwKeep(alTail(args), env, tps, ctx, nth(2, rt), nil, nil)
		return []any{alCons(nth(0, rt), nth(0, rb)), alCons(nth(1, rt), nth(1, rb)), nth(2, rb)}
	}
}

// Expected type of a `bind` / `mv-let` producer: `(values T1 ...)` when every binder is typed, else nil.
func xaTrmpValuesWant(bnds any) any {
	ts := func() any { if alTruthy(xaProperListP(bnds)) { return xaTrmpPtys(bnds, nil) }; return nil }()
	if (pairp(ts) && (xaStrInListP("nil", xaTrmpNilMarks(ts, nil)) == nil)) {
		return alCons(alSym("values"), ts)
	} else {
		return nil
	}
}

// Marks each element of a type list `"nil"` when absent, for the all-typed test.
func xaTrmpNilMarks(ts any, acc any) any {
	if (ts == nil) {
		return acc
	} else {
		return xaTrmpNilMarks(
			alTail(ts),
			alCons(func() any { if (alHead(ts) == nil) { return "nil" }; return "t" }(), acc),
		)
	}
}

// Rewrites each expression of a list under the same mode map (expected type kept): the branches of an `if`.
func xaTrmpRwKeep(xs any, env any, tps any, ctx any, st any, acc any, tacc any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(acc), reverse(tacc), st}
	} else {
		r := xaTrRwExpr(alHead(xs), env, tps, ctx, st)
		return xaTrmpRwKeep(
			alTail(xs),
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(nth(0, r), acc),
			alCons(nth(1, r), tacc),
		)
	}
}

// Checked matching of a constrained generic's arguments (used when it carries `:where` multi-parameter or
// equality constraints), failing at the first contradiction.
func xaTrmpMatchGargs(ps any, tys any, tpset any, env any, fname any, i any, ctx any) any {
	if ((pairp(ps) == nil) || (pairp(tys) == nil)) {
		return env
	} else {
		dt := func() any { if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) { return nth(1, alHead(ps)) }; return nil }()
		env1 := xaTrmpMatch(dt, alHead(tys), tpset, env, ctx)
		if alEq(env1, alSym("fail")) {
			panic(alCat("Type error: argument ", alCat(alStr((i + 1)), alCat(" of constrained generic ", alCat(fname, alCat(" expects ", alCat(xaTrTyShow(xaTrSubstEnv(dt, env)), alCat(" but got ", xaTrTyShow(alHead(tys))))))))))
		} else {
			return xaTrmpMatchGargs(alTail(ps), alTail(tys), tpset, env1, fname, (i + 1), ctx)
		}
	}
}

// Checks the multi-parameter and equality constraints of one constrained generic call at the binding `benv`:
// inside a template an open constraint must be entailed, otherwise each must have an impl; each equality
// constraint must hold after projection normalization.
func xaTrmpChkGcons(mu any, eqs any, benv any, tps any, ctx any, fname any) any {
	_m := xaTrmpChkGconsMu(mu, benv, tps, ctx)
	return xaTrmpChkGconsEq(eqs, benv, tps, ctx, fname)
}

// Multi-parameter constraint loop of `xa-trmp-chk-gcons`.
func xaTrmpChkGconsMu(mu any, benv any, tps any, ctx any) any {
	if (mu == nil) {
		return true
	} else {
		tlow := alHead(alHead(mu))
		tdisp := xaTrTraitDisp(tlow, ctx)
		args := xaTrmpFixList(alTail(alHead(mu)), benv, tps, ctx, nil)
		_c := func() any {
			if alTruthy(xaTrmpTupleOpenP(args, tps)) {
				return xaTrmpChkEntailed(tlow, tdisp, args, tps, ctx)
			} else if alTruthy(xaTrmpHasImplP(tlow, args, ctx, 0)) {
				return true
			} else {
				return xaTrmpNoImpl(tdisp, args, ctx)
			}
		}()
		return xaTrmpChkGconsMu(alTail(mu), benv, tps, ctx)
	}
}

// Instantiates each type of a list at `benv` and fixes its projections.
func xaTrmpFixList(tys any, benv any, tps any, ctx any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpFixList(
			alTail(tys),
			benv,
			tps,
			ctx,
			alCons(xaTratFixTy(xaTrSubstEnv(alHead(tys), benv), tps, ctx), acc),
		)
	}
}

// Equality constraint loop of `xa-trmp-chk-gcons`.
func xaTrmpChkGconsEq(eqs any, benv any, tps any, ctx any, fname any) any {
	if (eqs == nil) {
		return true
	} else {
		raw := xaTrSubstEnv(alHead(alHead(eqs)), benv)
		lhs := xaTratFixTy(raw, tps, ctx)
		rhs := xaTratFixTy(xaTrSubstEnv(alTail(alHead(eqs)), benv), tps, ctx)
		if alEqual(xaTrTyKey(lhs), xaTrTyKey(rhs)) {
			return xaTrmpChkGconsEq(alTail(eqs), benv, tps, ctx, fname)
		} else {
			panic(alCat("Type error: ", alCat(xaTrTyShow(raw), alCat(" is ", alCat(xaTrTyShow(lhs), alCat(", but ", alCat(fname, alCat(" requires ", xaTrTyShow(rhs)))))))))
		}
	}
}

// True when every synthetic Skolem symbol `__xat_at_*` occurring inside `stk` is declared in caller mode map `tps`.
func xaTrmpSkolemsBoundP(stk any, tps any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrmpSkolemsBoundP(rem, tps)
		} else if symbolp(x) {
			nm := stringDowncase(alStr(x))
			if (alTruthy(stringEqAt(nm, 0, xaTratSkolemPfx())) && (xaSbHasP(nm, tps) == nil)) {
				return nil
			} else {
				return xaTrmpSkolemsBoundP(rem, tps)
			}
		} else if pairp(x) {
			return xaTrmpSkolemsBoundP(alCons(alHead(x), alCons(alTail(x), rem)), tps)
		} else {
			return xaTrmpSkolemsBoundP(rem, tps)
		}
	}
}

// Resolves a call of a constrained generic to its monomorphized instance (or, inside a check copy, to the
// callee's check copy): Wave-T11 unification, or checked matching when the generic carries `:where`
// multi-parameter or equality constraints; then the expected type fixes still-unbound (return-only) parameters.
// In abstract mode (`__xat__chk`), preserves associated-type and return-only return types via `__xa_uniq` so `gtyp`
// never erases unbound callee Skolem or return-only parameters to gradual `any`.
func xaTrmpRwGeneric(hn any, args any, tys any, tps any, ctx any, st any) any {
	g := alTail(xaAvlGet(alCat("g:", hn), ctx))
	ps := nth(2, g)
	cps := nth(8, g)
	tpset := nth(9, g)
	mu := xaNthSafe(12, g)
	eqs := xaNthSafe(13, g)
	_ar := func() any { if alEqual(xaListLen(args), xaListLen(ps)) { return true }; return func() any { panic(alCat("Type error: constrained generic ", alCat(hn, alCat(" expects ", alCat(alStr(xaListLen(ps)), " arguments"))))) }() }()
	tyenv0 := func() any { if (alTruthy(mu) || alTruthy(eqs)) { return xaTrmpMatchGargs(ps, tys, tpset, nil, hn, 0, ctx) }; return xaTrUnifyParams(ps, tys, tpset, nil) }()
	wset := func() any { if (alTruthy(mu) || alTruthy(eqs)) { return tpset }; return xaTrmpRetOnlySet(nth(10, g), xaTrmpPtys(ps, nil), ctx, nil) }()
	tyenv := func() any { if (alTruthy(nth(3, g)) && alTruthy(wset)) { return xaTrmpMatchWant(nth(4, g), xaTrmpWantGet(tps), wset, tyenv0, ctx) }; return tyenv0 }()
	tyargs := xaTrCpTypes(cps, tyenv, hn, nil)
	rty := xaTratFixTy(
		func() any { if alTruthy(nth(3, g)) { return xaTrInstTy(nth(4, g), tyenv, tpset) }; return nil }(),
		tps,
		ctx,
	)
	benv := xaTrBindCps(cps, tyargs, nil)
	if alTruthy(xaTrAbsP(tps)) {
		_en := xaTrChkEntail(cps, tyargs, tps, ctx, hn)
		_mu := xaTrmpChkGcons(mu, eqs, benv, tps, ctx, hn)
		econs := xaNthSafe(14, g)
		esig := func() any { if (econs == nil) { return nil }; return xaTrefGenSigma(econs, benv, tps, ctx, nil) }()
		rty1 := func() any { if ((rty == nil) || (esig == nil)) { return rty }; return xaTrefSubst(rty, esig) }()
		call := xaTrefWrapCharge(xaTrefGenCharge(g, benv, tps, ctx), alCons(alSym(xaTrChkName(hn)), args))
		needTy := alAnd(
			rty1,
			func() any {
				return alAnd(
					nth(3, g),
					func() any {
						return alAnd(
							(!(pairp(rty1) && symbolp(alHead(rty1)) && alEqual(stringDowncase(alStr(alHead(rty1))), "values"))),
							func() any {
								return alAnd(
									xaTrmpSkolemsBoundP([]any{rty1}, tps),
									func() any {
										return alOr(
											xaTratHasProjP(nth(4, g), ctx),
											func() any {
												return (!(xaTrmpRetOnlySet(nth(10, g), xaTrmpPtys(ps, nil), ctx, nil) == nil))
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
		return []any{
			func() any { if alTruthy(needTy) { return []any{alSym("__xa_uniq"), nil, call, []any{alSym("quote"), rty1}} }; return call }(),
			rty1,
			st,
		}
	} else {
		idents := xaTrCpIdents(tyargs, cps, hn, nil)
		_im := xaTrChkImpls(cps, tyargs, ctx)
		_mu := xaTrmpChkGcons(mu, eqs, benv, tps, ctx, hn)
		effenv := xaTrefSpecEffenv(
			xaNthSafe(14, g),
			xaTrefBangNames(nth(11, g), nil),
			xaTrmpSpecEnv(tyenv, ctx),
			hn,
			ctx,
		)
		rty1 := func() any { if ((rty == nil) || (effenv == nil)) { return rty }; return xaTrefSubst(rty, effenv) }()
		spec := xaTrSpecName(hn, xaTrCpComps(tyargs, cps, hn, nil))
		st1 := xaTrEnqueue(hn, spec, idents, tyargs, nil, xaTrxuGenOwner(hn, ctx), st)
		return []any{alCons(alSym(spec), args), rty1, st1}
	}
}

// Type parameters no parameter type mentions (return-only), as an AVL set: the only ones the expected type may
// fix for a generic whose constraints are all single-parameter (Section 2.6.1 N = 1 parity).
func xaTrmpRetOnlySet(alltp any, ptys any, ctx any, acc any) any {
	if (alltp == nil) {
		return acc
	} else if alTruthy(xaTrmpMentionsP(ptys, alHead(alltp), ctx)) {
		return xaTrmpRetOnlySet(alTail(alltp), ptys, ctx, acc)
	} else {
		return xaTrmpRetOnlySet(alTail(alltp), ptys, ctx, xaAvlPut(alHead(alltp), true, acc))
	}
}

// Closed in-scope constraints of a template or default copy: its unary bounds, its multi-parameter constraints
// and the `dc:` constraints Pass A recorded for an inherited default method, under the supertrait closure.
func xaTrmpScopeCons(fnlow any, g any, ctx any) any {
	dc := xaAvlGet(alCat("dc:", fnlow), ctx)
	return xaTrmpCloseCons(
		xaAppendFast(
			func() any { if (g == nil) { return nil }; return xaAppendFast(xaTrmpUnaryCons(nth(8, g), nil), xaNthSafe(12, g)) }(),
			func() any { if (dc == nil) { return nil }; return alTail(dc) }(),
		),
		ctx,
	)
}

// Puts one entry into a mode map only when its value is non-nil.
func xaTrmpPutSome(k any, v any, tps any) any {
	if (v == nil) {
		return tps
	} else {
		return xaAvlPut(k, v, tps)
	}
}

// Mode map of an ordinary definition: its name for diagnostics and, for an inherited default method, the
// in-scope constraints of its impl (Section 2.6 step 3).
func xaTrmpDefTps(fnlow any, tps any, ctx any) any {
	dc := xaAvlGet(alCat("dc:", fnlow), ctx)
	return xaTrmpPutSome(
		" ?cons",
		func() any { if (dc == nil) { return nil }; return alTail(dc) }(),
		xaAvlPut(" ?fn", fnlow, tps),
	)
}

// Equality constraints as `((normalized-projection-key . type) ...)`, the shape `xa-trat-skolemize` reads.
func xaTrmpEqKeys(eqs any, tps any, ctx any, acc any) any {
	if (eqs == nil) {
		return reverse(acc)
	} else {
		return xaTrmpEqKeys(
			alTail(eqs),
			tps,
			ctx,
			alCons(alCons(xaTrTyKey(xaTrmpNormProt(alHead(alHead(eqs)), tps, ctx)), alTail(alHead(eqs))), acc),
		)
	}
}

// Mode map of a template's abstract check copy: diagnostics name, in-scope constraints, equality constraints,
// the synthetic parameters of its open projections (with their bounds) and a `" ?sub"` whose `" ?fix"` entry
// skolemizes local annotations. Returns `(mode-map . synthetic-header-symbols)`.
func xaTrmpChkTps(fnlow any, g any, tps0 any, ctx any) any {
	tps1 := xaTrmpPutSome(" ?cons", xaTrmpScopeCons(fnlow, g, ctx), xaAvlPut(" ?fn", fnlow, tps0))
	if (xaSbHasP(" ?hasat", ctx) == nil) {
		return alCons(tps1, nil)
	} else {
		tps2 := xaTrmpPutSome(" ?eqs", xaTrmpEqKeys(xaNthSafe(13, g), tps1, ctx, nil), tps1)
		projs := xaTratCollectProjs(
			[]any{
				nth(2, g),
				nth(4, g),
				nth(7, g),
				xaTrmpConsProjs(alTail(xaAvlGet(" ?cons", tps1)), ctx, nil),
				xaTrmpEqRhs(xaNthSafe(13, g), nil),
			},
			tps2,
			ctx,
			nil,
			nil,
		)
		sk := xaTratAddSkolems(xaTrmpNormList(projs, tps2, ctx, nil), tps2, ctx, nil)
		return alCons(xaAvlPut(" ?sub", xaAvlPut(" ?fix", alCons(ctx, alHead(sk)), nil), alHead(sk)), alTail(sk))
	}
}

// Every projection `(Assoc T ...)` an in-scope constraint induces (one per associated type of its trait), so a
// check copy declares a synthetic parameter for a projection a called method returns without the template ever
// writing it.
func xaTrmpConsProjs(cs any, ctx any, acc any) any {
	if (pairp(cs) == nil) {
		return acc
	} else {
		r := xaTrmpTrec(alHead(alHead(cs)), ctx)
		return xaTrmpConsProjs(
			alTail(cs),
			ctx,
			func() any { if (r == nil) { return acc }; return xaTrmpAssocApps(xaTrmpTrecAssocs(r), alTail(alHead(cs)), acc) }(),
		)
	}
}

// `(assoc . args)` for each associated type declaration of a list.
func xaTrmpAssocApps(as any, args any, acc any) any {
	if (pairp(as) == nil) {
		return acc
	} else {
		return xaTrmpAssocApps(alTail(as), args, alCons(alCons(alSym(alHead(alHead(as))), args), acc))
	}
}

// Right-hand sides of equality constraints `((projection . T) ...)`.
func xaTrmpEqRhs(eqs any, acc any) any {
	if (pairp(eqs) == nil) {
		return acc
	} else {
		return xaTrmpEqRhs(alTail(eqs), alCons(alTail(alHead(eqs)), acc))
	}
}

// Normalizes each type of a list, the type parameters of `tps` protected (`xa-trmp-norm-prot`).
func xaTrmpNormList(tys any, tps any, ctx any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xaTrmpNormList(alTail(tys), tps, ctx, alCons(xaTrmpNormProt(alHead(tys), tps, ctx), acc))
	}
}

// Normalizes a type's projections with every bound type parameter of `tps` protected: a parameter is hidden behind
// a reserved placeholder while impls are selected, so `(Elem a)` over a generic `a` never resolves against the impl
// of a declared type `A` (type names are case-insensitive), then restored.
func xaTrmpNormProt(ty any, tps any, ctx any) any {
	if alTruthy(xaTrTyOpenP(ty, tps)) {
		return xaTrmpTvUnhide(xaTratNormalize(xaTrmpTvHide(ty, tps), ctx, nil))
	} else {
		return xaTratNormalize(ty, ctx, nil)
	}
}

// Reserved placeholder prefix of a protected type parameter (`__xat_` names are reserved to the compiler).
func xaTrmpTvPfx() any {
	return "__xat_tv_"
}

// Replaces each type parameter of `tps` inside a type by its placeholder; a `(struct X)` reference names a
// declared type and is kept.
func xaTrmpTvHide(ty any, tps any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		s := alStr(ty)
		if ((alLen(s) > 0) &&
			(alEqual(alAt(s, 0), 32) == nil) &&
			alTruthy(xaSbHasP(stringDowncase(s), tps))) {
			return alSym(alCat(xaTrmpTvPfx(), s))
		} else {
			return ty
		}
	} else if alTruthy(xaTrStructRefP(ty)) {
		return ty
	} else if pairp(ty) {
		return alCons(xaTrmpTvHide1(alHead(ty), tps), xaTrmpTvHide1(alTail(ty), tps))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trmp-tv-hide` free of non-tail direct self-recursion.
func xaTrmpTvHide1(ty any, tps any) any {
	return xaTrmpTvHide(ty, tps)
}

// Restores every placeholder of `xa-trmp-tv-hide` to its type parameter.
func xaTrmpTvUnhide(ty any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		s := alStr(ty)
		n := alLen(xaTrmpTvPfx())
		if ((alLen(s) > n) && alEqual(alSub(s, 0, n), xaTrmpTvPfx())) {
			return alSym(alSub(s, n, alLen(s)))
		} else {
			return ty
		}
	} else if pairp(ty) {
		return alCons(xaTrmpTvUnhide1(alHead(ty)), xaTrmpTvUnhide1(alTail(ty)))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trmp-tv-unhide` free of non-tail direct self-recursion.
func xaTrmpTvUnhide1(ty any) any {
	return xaTrmpTvUnhide(ty)
}

// Fixes the projections of every declared parameter type of a binder list.
func xaTrmpFixParams(ps any, tps any, ctx any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaTrmpFixParams(
			alTail(ps),
			tps,
			ctx,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaTratFixTy(nth(1, p), tps, ctx), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// Substitution map of a specialization, with the `" ?fix"` entry normalizing the projections it exposes when
// the program declares associated types.
func xaTrmpSpecEnv(tyenv any, ctx any) any {
	if alTruthy(xaSbHasP(" ?hasat", ctx)) {
		return xaAvlPut(" ?fix", alCons(ctx, nil), tyenv)
	} else {
		return tyenv
	}
}

// Mode map of a specialization's body: substitution, diagnostics name and in-scope constraints instantiated.
func xaTrmpSpecTps(fnlow any, g any, tyenv any, tps0 any, ctx any) any {
	return xaTrmpPutSome(
		" ?cons",
		xaTrmpSubstCons(xaTrmpScopeCons(fnlow, g, ctx), tyenv, nil),
		xaAvlPut(" ?fn", fnlow, xaAvlPut(" ?sub", tyenv, tps0)),
	)
}

// Instantiates the arguments of each constraint of a list at a substitution.
func xaTrmpSubstCons(cs any, env any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSubstCons(
			alTail(cs),
			env,
			alCons(alCons(alHead(alHead(cs)), xaTrmpSubstAll(alTail(alHead(cs)), env, nil)), acc),
		)
	}
}

// Substitutes every type of a list.
func xaTrmpSubstAll(tys any, env any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSubstAll(alTail(tys), env, alCons(xaTratSubstSub(alHead(tys), env), acc))
	}
}

// Metadata record of a Wave-T15 trait the unit declares, from its validated trait table record.
func xaTrmpMeta2Trait(tlow any, trec any) any {
	return xaAppendFast(
		[]any{
			alSym("__xa_trait_meta2"),
			tlow,
			nth(0, trec),
			xaTrmpTrecTps(trec),
			xaTrmpMeta2Methods(nth(2, trec), nil),
			xaTrmpTrecSmaps(trec),
			xaTrmpMeta2Assocs(xaTrmpTrecAssocs(trec), nil),
			xaTrmpDefaulted(nth(2, trec), nil),
		},
		xaTrefMeta2TraitSlot(trec),
	)
}

// Method tuples of a meta2 trait record (the contract slot always present).
func xaTrmpMeta2Methods(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		return xaTrmpMeta2Methods(
			alTail(recs),
			alCons([]any{nth(1, r), xaTrMetaParams(nth(2, r), nil), nth(3, r), nth(4, r), xaNthSafe(6, r)}, acc),
		)
	}
}

// Associated type tuples `("<assoc>" ("<bound>" ...))` of a meta2 trait record.
func xaTrmpMeta2Assocs(as any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		return xaTrmpMeta2Assocs(alTail(as), alCons([]any{alHead(alHead(as)), nth(2, alHead(as))}, acc))
	}
}

// Names of the methods of a trait that carry a default body.
func xaTrmpDefaulted(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else if (xaNthSafe(7, alHead(recs)) == nil) {
		return xaTrmpDefaulted(alTail(recs), acc)
	} else {
		return xaTrmpDefaulted(alTail(recs), alCons(nth(0, alHead(recs)), acc))
	}
}

// Tests whether an impl form publishes a meta2 record: several target positions, an associated type binding, a
// bare-variable position, a Wave-T15 trait known to this unit, or a Wave-T18 effect slot. The last test reads the
// impl form alone, so an effectful impl of a trait a sibling unit declares keeps its effects in the interface
// instead of the effect-free Wave-T11 record, which importers would read as pure.
func xaTrmpMeta2ImplP(f any, ctx any) any {
	h := xaTrmpImplHdr(f)
	trec := func() any { if (pairp(h) && symbolp(alHead(h)) && (!(alHead(h) == nil))) { return xaTrmpTrec(stringDowncase(alStr(alHead(h))), ctx) }; return nil }()
	return alAnd(
		pairp(h),
		func() any {
			return alAnd(
				pairp(alTail(h)),
				func() any {
					return alOr(
						pairp(alTail(alTail(h))),
						func() any {
							return alOr(
								alAnd(trec, func() any { return xaTrmpMpTrecP(trec) }),
								func() any {
									return alOr(
										xaTrmpHasAssocP(func() any { if alTruthy(xaTrmpPimplFormP(f)) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()),
										func() any {
											return alOr(
												alAnd(xaTrmpPimplFormP(f), func() any { return symbolp(nth(1, h)) }),
												func() any {
													return pairp(xaTrefMeta2ImplSlot(f))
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

// Declaration-only discovery of one impl's record (`xa-xif-discover-traits-impls`): patterns, published method
// names, variable constraints and associated type bindings, read from the impl form alone (no trait or type
// reference is resolved, so a sibling's trait or type stays a plain name).
func xaTrmpMeta2Impl(f any, ctx any) any {
	pimpl := xaTrmpPimplFormP(f)
	h := xaTrmpImplHdr(f)
	tlow := stringDowncase(alStr(alHead(h)))
	ivars := func() any { if alTruthy(pimpl) { return xaTrmpIfaceIvars(xaTrefPimplTparams(nth(1, f)), nil) }; return nil }()
	ivs := xaTrmpCars(ivars, nil)
	pats := xaTrmpIfacePats(alTail(h), ivs, nil)
	comp := func() any { if alTruthy(pimpl) { return xaTrmpIfacePcomp(pats, nil) }; return xaTrmpTupleComp(alTail(h), nil) }()
	body := func() any { if alTruthy(pimpl) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()
	sa := xaTrmpSplitAssocs(body, nil, nil)
	if (comp == nil) {
		return nil
	} else {
		return xaAppendFast(
			[]any{
				alSym("__xa_impl_meta2"),
				tlow,
				pats,
				xaTrmpIfaceInhMethods(
					xaTrmpIfaceMethods(alTail(sa), tlow, comp, pimpl, nil),
					tlow,
					comp,
					pimpl,
					ctx,
				),
				ivars,
				xaTrmpIfaceBinds(alHead(sa), nil),
			},
			xaTrefMeta2ImplSlot(f),
		)
	}
}

// A concrete impl's published method list extended with the trait's defaulted methods the impl inherits (their
// helpers are compiled in this unit too); a parameterized impl's inherited methods are per-instance templates.
func xaTrmpIfaceInhMethods(ms any, tlow any, comp any, pimpl any, ctx any) any {
	r := func() any { if alTruthy(pimpl) { return nil }; return xaTrmpTrec(tlow, ctx) }()
	if (r == nil) {
		return ms
	} else {
		return xaTrmpInhLoop(xaTrmpDefaulted(nth(2, r), nil), ms, tlow, comp, ms)
	}
}

// Appends `(name helper)` for each defaulted method name the method list lacks.
func xaTrmpInhLoop(dfs any, ms any, tlow any, comp any, acc any) any {
	if (pairp(dfs) == nil) {
		return acc
	} else if alTruthy(xaTrmpMsHasP(xaTrBaseName(alHead(dfs)), ms)) {
		return xaTrmpInhLoop(alTail(dfs), ms, tlow, comp, acc)
	} else {
		return xaTrmpInhLoop(
			alTail(dfs),
			ms,
			tlow,
			comp,
			xaAppendFast(
				acc,
				[]any{[]any{xaTrBaseName(alHead(dfs)), xaTrImplNameC(tlow, comp, xaTrBaseName(alHead(dfs)))}},
			),
		)
	}
}

// Tests whether a published method list names a method.
func xaTrmpMsHasP(nm any, ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if alEqual(alHead(alHead(ms)), nm) {
		return true
	} else {
		return xaTrmpMsHasP(nm, alTail(ms))
	}
}

// Interface `def`s of a unit's impls plus, for each concrete Wave-T15 impl of a trait declared in the same unit,
// one `def` per defaulted method it inherits, at its helper name with the trait's parameters instantiated at the
// impl's targets, so a sibling calling an inherited method links against a published `S` stub.
func xaTrmpIfaceAddInherited(forms any, defs any) any {
	return xaTrmpInhDefs(forms, forms, defs)
}

// Walk of `xa-trmp-iface-add-inherited`.
func xaTrmpInhDefs(fs any, forms any, acc any) any {
	if (pairp(fs) == nil) {
		return acc
	} else {
		f := alHead(fs)
		ok := alAnd(
			xaTrmImplFormP(f),
			func() any {
				return alAnd(xaTrmpIfaceMpImplP(f), func() any { return (xaTrmpPimplFormP(f) == nil) })
			},
		)
		h := func() any { if alTruthy(ok) { return xaTrmpImplHdr(f) }; return nil }()
		tf := func() any { if (alTruthy(h) && symbolp(alHead(h))) { return xaTrmpFindTraitForm(stringDowncase(alStr(alHead(h))), forms) }; return nil }()
		return xaTrmpInhDefs(
			alTail(fs),
			forms,
			func() any { if (tf == nil) { return acc }; return xaAppendFast(acc, xaTrmpInhStubs(f, h, tf)) }(),
		)
	}
}

// The `(trait ...)` form of a unit declaring a trait, or nil.
func xaTrmpFindTraitForm(tlow any, fs any) any {
	if (pairp(fs) == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		symbolp(alHead(alHead(fs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(fs)))), "trait") &&
		pairp(alTail(alHead(fs))) &&
		pairp(nth(1, alHead(fs))) &&
		symbolp(alHead(nth(1, alHead(fs)))) &&
		alEqual(stringDowncase(alStr(alHead(nth(1, alHead(fs))))), tlow)) {
		return alHead(fs)
	} else {
		return xaTrmpFindTraitForm(tlow, alTail(fs))
	}
}

// Inherited-method `def`s of one concrete impl `f` (header `h`) of the trait form `tf`: the trait's parameters and
// the impl's `(:type Assoc T)` bindings are both substituted, so a stub never names an associated type, and the
// trait's effect parameters are instantiated at the impl's effect arguments (`xa-tref-sig-tail`).
func xaTrmpInhStubs(f any, h any, tf any) any {
	tlow := stringDowncase(alStr(alHead(h)))
	comp := xaTrmpTupleComp(alTail(h), nil)
	env0 := xaTrmpZipAvl(xaTrLows(xaTrefHdrTypes(alTail(nth(1, tf)), nil), nil), alTail(h), nil)
	env := xaTrmpBindEnv(
		xaTrmpIfaceBinds(alHead(xaTrmpSplitAssocs(alTail(alTail(f)), nil, nil)), nil),
		env0,
	)
	have := xaTrmpIfaceMethods(alTail(alTail(f)), tlow, comp, nil, nil)
	sg := xaTrxuImplSigma(f, xaTrefHdrEvars(alTail(nth(1, tf)), nil))
	if (comp == nil) {
		return nil
	} else {
		return xaTrmpInhStubLoop(alTail(alTail(tf)), have, tlow, comp, env, sg, nil)
	}
}

// Adds each `("<assoc>" T)` binding to a substitution under its lowercase name and its unqualified base name.
func xaTrmpBindEnv(bs any, env any) any {
	if (bs == nil) {
		return env
	} else {
		return xaTrmpBindEnv(
			alTail(bs),
			xaAvlPut(
				xaTrBaseName(alHead(alHead(bs))),
				nth(1, alHead(bs)),
				xaAvlPut(alHead(alHead(bs)), nth(1, alHead(bs)), env),
			),
		)
	}
}

// One `def` per default member of a trait body the impl does not define.
func xaTrmpInhStubLoop(ms any, have any, tlow any, comp any, env any, sg any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		d := alHead(ms)
		nm := func() any {
			if (pairp(d) &&
				symbolp(alHead(d)) &&
				alTruthy(xaProperListP(d)) &&
				pairp(alTail(d)) &&
				pairp(alTail(alTail(d))) &&
				alTruthy(xaTrmDefHeadP(stringDowncase(alStr(alHead(d)))))) {
				return xaTrBaseName(stringDowncase(alStr(xaDefHdrName(nth(1, d)))))
			} else {
				return nil
			}
		}()
		return xaTrmpInhStubLoop(
			alTail(ms),
			have,
			tlow,
			comp,
			env,
			sg,
			func() any { if ((nm == nil) || alTruthy(xaTrmpMsHasP(nm, have))) { return acc }; return alCons(alCons(alSym("def"), alCons(alSym(xaTrImplNameC(tlow, comp, nm)), xaTrefSigTail(xaTrSubstEnv(alTail(alTail(d)), env), sg))), acc) }(),
		)
	}
}

// `("<var>" "<trait>" ...)` entries of an impl's variable declarations, lowercased.
func xaTrmpIfaceIvars(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xaTrmpIfaceIvars(alTail(ps), alCons([]any{stringDowncase(alStr(alHead(ps)))}, acc))
	} else if (pairp(alHead(ps)) && alTruthy(xaProperListP(alHead(ps))) && symbolp(alHead(alHead(ps)))) {
		return xaTrmpIfaceIvars(alTail(ps), alCons(xaTrLows(alHead(ps), nil), acc))
	} else {
		return xaTrmpIfaceIvars(alTail(ps), acc)
	}
}

// Published patterns of an impl's targets: a variable symbol, a `(ctor var ...)` list, or a concrete key string.
func xaTrmpIfacePats(tys any, ivs any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		ty := alHead(tys)
		nm := xaTrTyname(ty)
		return xaTrmpIfacePats(
			alTail(tys),
			ivs,
			alCons(func() any {
				if (alTruthy(nm) && alTruthy(xaStrInListP(nm, ivs))) {
					return alSym(nm)
				} else if (pairp(ty) && pairp(ivs) && symbolp(alHead(ty))) {
					return xaTrSyms(xaTrLows(ty, nil), nil)
				} else {
					return xaTrTyKey(ty)
				}
			}(), acc),
		)
	}
}

// Mangled component of published patterns, the parameterized-impl naming contract.
func xaTrmpIfacePcomp(pats any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		p := alHead(pats)
		c := func() any {
			if stringp(p) {
				return xaTrZenc(p)
			} else if pairp(p) {
				return xaTrZenc(alStr(alHead(p)))
			} else {
				return "zv"
			}
		}()
		return xaTrmpIfacePcomp(
			alTail(pats),
			func() any { if (acc == nil) { return c }; return alCat(acc, alCat("__", c)) }(),
		)
	}
}

// `("<method>" "<mangled>")` pairs of the methods an impl block defines.
func xaTrmpIfaceMethods(ds any, tlow any, comp any, pimpl any, acc any) any {
	if (pairp(ds) == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		nm := func() any {
			if (pairp(d) &&
				symbolp(alHead(d)) &&
				pairp(alTail(d)) &&
				symbolp(nth(1, d)) &&
				(!(nth(1, d) == nil)) &&
				alTruthy(xaTrmDefHeadP(stringDowncase(alStr(alHead(d)))))) {
				return xaTrBaseName(stringDowncase(alStr(nth(1, d))))
			} else {
				return nil
			}
		}()
		return xaTrmpIfaceMethods(
			alTail(ds),
			tlow,
			comp,
			pimpl,
			func() any {
				if (nm == nil) {
					return acc
				} else {
					return alCons([]any{
						nm,
						func() any { if alTruthy(pimpl) { return xaTrBimplName(tlow, comp, nm) }; return xaTrImplNameC(tlow, comp, nm) }(),
					}, acc)
				}
			}(),
		)
	}
}

// `("<assoc>" <type>)` pairs of an impl's associated type bindings.
func xaTrmpIfaceBinds(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else if (alTruthy(xaProperListP(alHead(es))) &&
		alEqual(xaListLen(alHead(es)), 3) &&
		symbolp(nth(1, alHead(es)))) {
		return xaTrmpIfaceBinds(
			alTail(es),
			alCons([]any{stringDowncase(alStr(nth(1, alHead(es)))), nth(2, alHead(es))}, acc),
		)
	} else {
		return xaTrmpIfaceBinds(alTail(es), acc)
	}
}

// Metadata record of one impl form: meta2 when it qualifies, else the Wave-T11 record.
func xaTrmpImplMetaAny(f any, hdr any, ctx any) any {
	if alTruthy(xaTrmpMeta2ImplP(f, ctx)) {
		return xaTrmpMeta2Impl(f, ctx)
	} else {
		return xaTrImplAnyMeta(f, hdr)
	}
}

// Metadata record of one trait the unit declares: meta2 for a Wave-T15 trait, else the Wave-T11 record.
func xaTrmpTraitMetaAny(tlow any, ctx any) any {
	trec := xaTrmpTrec(tlow, ctx)
	if (alTruthy(trec) && alTruthy(xaTrmpMpTrecP(trec))) {
		return xaTrmpMeta2Trait(tlow, trec)
	} else {
		return xaTrTraitMeta(tlow, ctx)
	}
}

// Tests whether a metadata list carries a meta2 record.
func xaTrmpHasMeta2P(ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		symbolp(alHead(alHead(ms))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(ms)))), "__xa_trait_meta2", "__xa_impl_meta2"))) {
		return true
	} else {
		return xaTrmpHasMeta2P(alTail(ms))
	}
}

// Rebuilds a Wave-T15 trait record (and its member names) from a sibling unit's `__xa_trait_meta2` record. The
// defaulted-method list rides in slot 7: those bodies are unit-local, so an impl here must define each of them.
func xaTrmpSeedTrait2(f any, ctx any) any {
	tlow := nth(1, f)
	tps := nth(3, f)
	recs := xaTrmpSeedMethods2(nth(4, f), tps, nil)
	smaps := nth(5, f)
	assocs := xaTrmpSeedAssocs(nth(6, f), nil)
	rec := xaTrefTrecWithEff(
		[]any{
			nth(2, f),
			alHead(tps),
			recs,
			xaTrmpIdentNames(smaps, xaListLen(tps), nil),
			tps,
			smaps,
			assocs,
			nth(7, f),
		},
		func() any { if pairp(xaNthSafe(8, f)) { return alTail(nth(8, f)) }; return nil }(),
	)
	return xaTratAddNames(assocs, tlow, xaTrAddMethods(recs, tlow, xaAvlPut(alCat("t:", tlow), rec, ctx)))
}

// Method records of a seeded meta2 trait.
func xaTrmpSeedMethods2(ms any, tps any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		ps := xaTrSeedParams(nth(1, m), nil)
		return xaTrmpSeedMethods2(
			alTail(ms),
			tps,
			alCons([]any{
				stringDowncase(nth(0, m)),
				nth(0, m),
				ps,
				nth(2, m),
				nth(3, m),
				xaTrDispIdx(ps, alHead(tps), 0),
				xaNthSafe(4, m),
				nil,
				nil,
			}, acc),
		)
	}
}

// Associated type declarations of a seeded meta2 trait.
func xaTrmpSeedAssocs(as any, acc any) any {
	if (as == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSeedAssocs(
			alTail(as),
			alCons([]any{alHead(alHead(as)), alHead(alHead(as)), nth(1, alHead(as))}, acc),
		)
	}
}

// Internal pattern of one published pattern.
func xaTrmpUnpubPat(p any) any {
	if stringp(p) {
		return []any{alSym("c"), alSym(p)}
	} else if pairp(p) {
		return alCons(alSym("k"), xaTrLows(p, nil))
	} else {
		return []any{alSym("v"), stringDowncase(alStr(p))}
	}
}

// Internal patterns of a published pattern list.
func xaTrmpUnpubPats(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaTrmpUnpubPats(alTail(ps), alCons(xaTrmpUnpubPat(alHead(ps)), acc))
	}
}

// Target type expression one published pattern stands for (display and component computation).
func xaTrmpPatType(p any) any {
	if stringp(p) {
		return alSym(p)
	} else if pairp(p) {
		return p
	} else {
		return p
	}
}

// Display tuple of published patterns.
func xaTrmpPatTypes(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaTrmpPatTypes(alTail(ps), alCons(xaTrmpPatType(alHead(ps)), acc))
	}
}

// Registers a sibling unit's `__xa_impl_meta2` record: a concrete tuple dispatches like a local impl (its
// helpers named by the shared contract), a parameterized one is recorded for coherence and rejected at
// instantiation, since its templates are not published; both join the local overlap check.
func xaTrmpSeedImpl2(f any, ctx any) any {
	tlow := nth(1, f)
	trec := xaTrmpTrec(tlow, ctx)
	pats := xaTrmpUnpubPats(nth(2, f), nil)
	tys := xaTrmpPatTypes(nth(2, f), nil)
	tydisp := func() any { if (alTail(tys) == nil) { return xaTrTyShow(alHead(tys)) }; return xaTrmpTupleShow(tys) }()
	binds := xaTrmpSeedBinds(nth(5, f), nil)
	ctx1 := xaTrefSeedImpl(f, tlow, trec, pats, tys, xaTrmpNoteIp(tlow, pats, tydisp, ctx))
	if (trec == nil) {
		return ctx1
	} else if pairp(nth(4, f)) {
		return xaTrmpRegPimpl(
			[]any{tlow, nth(0, trec), pats, tys, tydisp, xaTrmpSeedIvars(nth(4, f), nil), binds, nil},
			ctx1,
		)
	} else {
		ident := xaTrmpTupleIdent(tys)
		return xaAvlPut(
			alCat("ab:", xaTrK2(tlow, ident)),
			binds,
			xaTrRegImplMethods(
				nth(2, trec),
				tlow,
				ident,
				xaTrmpTupleComp(tys, nil),
				xaAvlPut(alCat("i:", xaTrK2(tlow, ident)), tydisp, ctx1),
			),
		)
	}
}

// Lowercase supertrait names of one `:super` spec: a bare name, an applied `(Eq a)` header, or a list of applied
// headers `((Convert a b) (Convert b a))`, prepended to `acc` (interface triggers).
func xaTrmpSuperSpecNames(sp any, acc any) any {
	if (symbolp(sp) && (!(sp == nil))) {
		return alCons(stringDowncase(alStr(sp)), acc)
	} else if (pairp(sp) && symbolp(alHead(sp)) && (!(alHead(sp) == nil))) {
		return alCons(stringDowncase(alStr(alHead(sp))), acc)
	} else if (pairp(sp) && pairp(alHead(sp))) {
		return xaTrmpSuperSpecList(sp, acc)
	} else {
		return acc
	}
}

// Names of each applied header of a supertrait list.
func xaTrmpSuperSpecList(es any, acc any) any {
	if (pairp(es) == nil) {
		return acc
	} else if (pairp(alHead(es)) && symbolp(alHead(alHead(es))) && (!(alHead(alHead(es)) == nil))) {
		return xaTrmpSuperSpecList(alTail(es), alCons(stringDowncase(alStr(alHead(alHead(es)))), acc))
	} else {
		return xaTrmpSuperSpecList(alTail(es), acc)
	}
}

// An old-shape `__xa_impl_meta` record of a sibling (published before the sibling saw the trait's record) for a
// Wave-T15 trait still joins that trait's overlap and supertrait target list.
func xaTrmpSeedNoteOld(f any, trec any, ctx any) any {
	if alTruthy(xaTrmpMpTrecP(trec)) {
		return xaTrmpNoteIp(nth(1, f), []any{[]any{alSym("c"), alSym(nth(2, f))}}, nth(2, f), ctx)
	} else {
		return ctx
	}
}

// `((var trait-disp ...) ...)` declarations of a seeded parameterized impl.
func xaTrmpSeedIvars(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSeedIvars(alTail(es), alCons(alCons(alHead(alHead(es)), alTail(alHead(es))), acc))
	}
}

// `((assoc . type) ...)` bindings of a seeded impl.
func xaTrmpSeedBinds(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaTrmpSeedBinds(alTail(es), alCons(alCons(alHead(alHead(es)), nth(1, alHead(es))), acc))
	}
}

// Fails when a call would instantiate a parameterized impl seeded from a sibling unit that published no template
// (`__xa_pimpl_meta`) for it, with the sibling's refusal reason when it recorded one.
func xaTrmpChkNotSeeded(rec any, tdisp any, tlow any, ctx any) any {
	if (nth(4, rec) == nil) {
		why := xaTrxuPimplRefusal(tlow, xaTrmpPatternsComp(nth(0, rec), nil), ctx)
		if alTruthy(why) {
			return xaTrxuRefused(tdisp, nth(2, rec), why)
		} else {
			panic(alCat("Type error: ", alCat(tdisp, alCat(" ", alCat(nth(2, rec), " from a sibling unit is a template; instantiating it here needs template transport")))))
		}
	} else {
		return true
	}
}

// Cross-unit default rule: an impl of a seeded trait defines every defaulted method itself unless the trait's unit
// published the default (`__xa_tdef_meta`, inherited through `xa-trxu-inherit-x`).
func xaTrmpChkSeededDefaults(dl any, seen any, tdisp any, tlow any, ctx any) any {
	if (pairp(dl) == nil) {
		return true
	} else if (alTruthy(xaSbHasP(alHead(dl), seen)) ||
		alTruthy(xaTrxuTdefKnownP(tlow, alHead(dl), ctx)) ||
		alTruthy(xaSbHasP(alCat("tdn:", xaTrK2(tlow, xaTrBaseName(alHead(dl)))), ctx))) {
		return xaTrmpChkSeededDefaults(alTail(dl), seen, tdisp, tlow, ctx)
	} else {
		panic(alCat("Impl error: default method ", alCat(alHead(dl), alCat(" of trait ", alCat(tdisp, " is defined in another unit; define it in this impl")))))
	}
}

