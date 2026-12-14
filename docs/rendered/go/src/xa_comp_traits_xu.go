// [Alien pure view (go) | 114 fns, 0 structs | 0 effectful]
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

// Name of the template one default method of a trait is published under: the shared naming contract's z-encoded
// trait and method base name, in the reserved `__xat_` namespace no source definition can take.
func xaTrxuTdefName(tlow any, m any) any {
	return alCat("__xat_tdef_", alCat(xaTrZenc(tlow), alCat("_", xaTrZenc(xaTrBaseName(stringDowncase(m))))))
}

// Tests whether a lowered name is a default-method template.
func xaTrxuTdefNameP(nm any) any {
	return (stringp(nm) && (alLen(nm) > 11) && alEqual(alSub(nm, 0, 11), "__xat_tdef_"))
}

// Tests whether a head names a parameterized-impl transport record or its refusal.
func xaTrxuPimplHeadP(h any) any {
	return xaStrIn(h, "__xa_pimpl_meta", "__xa_pimpl_none")
}

// Tests whether a head names a default-method transport record or its refusal.
func xaTrxuTdefHeadP(h any) any {
	return xaStrIn(h, "__xa_tdef_meta", "__xa_tdef_none")
}

// Records the variant field types of a sibling ADT from its `__xa_data_meta` (`vf:` entries, as a local `data`
// declaration does): slot 3 names each variant's fields, slot 6 keeps their raw types under the slot 5 type
// parameters. Pass B then types a sibling's variant arguments and wraps its nullary `(C)` at an expected instance
// (`xa-trdyn-null-wrap`); the checker still proves the callee a generated constructor. No `acc:` entry is added: a
// sibling accessor's result is instantiated from its interface stub (`xa-trxu-xf-ty`), never read as an open `a`.
func xaTrxuSeedVfields(f any, tlow any, ctx any) any {
	vs := xaNthSafe(3, f)
	raws := xaNthSafe(6, f)
	tps := xaNthSafe(5, f)
	if ((pairp(vs) == nil) ||
		(pairp(raws) == nil) ||
		(xaAsmProperListP(tps) == nil) ||
		(xaTrxuStrsP(tps) == nil)) {
		return ctx
	} else {
		return xaTrxuNoteVfields(tlow, xaTrxuMetaVdecls(vs, raws, nil), xaTrLowList(tps, nil), ctx)
	}
}

// `vf:<variant>` field records of rebuilt sibling variant declarations `(C (field T) ...)`.
func xaTrxuNoteVfields(tlow any, vds any, tvs any, ctx any) any {
	if (vds == nil) {
		return ctx
	} else {
		return xaTrxuNoteVfields(
			tlow,
			alTail(vds),
			tvs,
			xaTrmpNoteFields(
				alCat("vf:", stringDowncase(alStr(alHead(alHead(vds))))),
				tlow,
				tvs,
				alTail(alHead(vds)),
				ctx,
			),
		)
	}
}

// Variant declarations `(C (field T) ...)` rebuilt from a data meta's descriptors `("c" tag (field ...) ...)` and raw
// variants `("c" T ...)`, pairing them by name; a variant whose field names and types disagree in count is skipped.
func xaTrxuMetaVdecls(vs any, raws any, acc any) any {
	if ((pairp(vs) == nil) || (pairp(raws) == nil)) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		r := alHead(raws)
		ok := alAnd(
			pairp(v),
			func() any {
				return alAnd(
					stringp(alHead(v)),
					func() any {
						return alAnd(
							pairp(alTail(v)),
							func() any {
								return alAnd(
									pairp(r),
									func() any {
										return alAnd(
											stringp(alHead(r)),
											func() any {
												return alAnd(
													alEqual(alHead(v), alHead(r)),
													func() any {
														return alAnd(
															xaAsmProperListP(xaNthSafe(2, v)),
															func() any {
																return alAnd(
																	xaAsmProperListP(alTail(r)),
																	func() any {
																		return alEqual(xaListLen(xaNthSafe(2, v)), xaListLen(alTail(r)))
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
		return xaTrxuMetaVdecls(
			alTail(vs),
			alTail(raws),
			func() any { if alTruthy(ok) { return alCons(alCons(alSym(alHead(v)), xaTrxuZipFields(xaNthSafe(2, v), alTail(r), nil)), acc) }; return acc }(),
		)
	}
}

// `(name type)` field entries from parallel name and raw type lists.
func xaTrxuZipFields(ns any, ts any, acc any) any {
	if ((ns == nil) || (ts == nil)) {
		return reverse(acc)
	} else {
		return xaTrxuZipFields(alTail(ns), alTail(ts), alCons([]any{alHead(ns), alHead(ts)}, acc))
	}
}

// Tests whether a metadata form is any Wave-T18E transport record.
func xaTrxuMetaP(m any) any {
	h := xaMpatHn(m)
	return alOr(xaTrxuPimplHeadP(h), func() any { return xaTrxuTdefHeadP(h) })
}

// Lowercase names of the traits a unit declares at its top level (module flattening already ran).
func xaTrxuOwnTraits(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(xaMpatHn(alHead(forms)), "trait") &&
		pairp(alTail(alHead(forms))) &&
		pairp(nth(1, alHead(forms))) &&
		symbolp(alHead(nth(1, alHead(forms)))) &&
		(!(alHead(nth(1, alHead(forms))) == nil))) {
		return xaTrxuOwnTraits(
			alTail(forms),
			alCons(stringDowncase(alStr(alHead(nth(1, alHead(forms))))), acc),
		)
	} else {
		return xaTrxuOwnTraits(alTail(forms), acc)
	}
}

// Pass A result `(forms . ctx)` extended with one default-method template per defaulted method of every trait the
// unit declares, and the `" ?tdefs"` list `((trait method template) ...)` the template planner reads back.
func xaTrxuPassAPost(forms any, r any) any {
	ts := xaTrxuOwnTraits(forms, nil)
	if (ts == nil) {
		return r
	} else {
		tr := xaTrxuTdefTraits(ts, alTail(r), nil, nil)
		if (alHead(tr) == nil) {
			return r
		} else {
			return alCons(xaAppendFast(alHead(r), alHead(tr)), xaAvlPut(" ?tdefs", alTail(tr), alTail(r)))
		}
	}
}

// Walks the declared traits: `(templates . infos)`.
func xaTrxuTdefTraits(ts any, ctx any, defs any, infos any) any {
	if (ts == nil) {
		return alCons(reverse(defs), reverse(infos))
	} else {
		trec := xaTrmpTrec(alHead(ts), ctx)
		r := func() any { if (trec == nil) { return alCons(defs, infos) }; return xaTrxuTdefMethods(nth(2, trec), alHead(ts), trec, defs, infos) }()
		return xaTrxuTdefTraits(alTail(ts), ctx, alHead(r), alTail(r))
	}
}

// Adds the template of each defaulted method record of one trait.
func xaTrxuTdefMethods(recs any, tlow any, trec any, defs any, infos any) any {
	if (recs == nil) {
		return alCons(defs, infos)
	} else if (xaNthSafe(7, alHead(recs)) == nil) {
		return xaTrxuTdefMethods(alTail(recs), tlow, trec, defs, infos)
	} else {
		m := xaTrBaseName(nth(0, alHead(recs)))
		nm := xaTrxuTdefName(tlow, m)
		return xaTrxuTdefMethods(
			alTail(recs),
			tlow,
			trec,
			alCons(xaTrxuTdefDef(nm, tlow, trec, alHead(recs)), defs),
			alCons([]any{tlow, m, nm}, infos),
		)
	}
}

// The default-method template of one method record: a constrained generic over the trait's own parameters (`(a T)`
// for one parameter, `a b :where (T a b)` for several or when the trait declares effect parameters, which then
// follow its type parameters, `a !e :where (T a !e)`, as rule 10 requires), with the method's parameters, return
// type, capability clause, `requires`/`ensures` clauses and body exactly as the trait declares them.
func xaTrxuTdefDef(nm any, tlow any, trec any, mrec any) any {
	tps := xaTrmpTrecTps(trec)
	eps := xaTrefTrecEps(trec)
	vs := xaAppendFast(xaMacStrsToSyms(tps, nil), xaMacStrsToSyms(eps, nil))
	hdr := func() any { if ((alTail(tps) == nil) && (eps == nil)) { return []any{alSym(nm), []any{alSym(alHead(tps)), alSym(tlow)}} }; return xaAppendFast(alCons(alSym(nm), vs), []any{alSym(":where"), alCons(alSym(tlow), vs)}) }()
	ps := xaTrDefaultParams(nth(2, mrec), nil, nil, nil)
	cap_2 := xaTrDefaultCaps(nth(4, mrec))
	body := xaAppendFast(xaTrCarryCtrs(xaNthSafe(6, mrec), nil, nil), nth(7, mrec))
	tail := func() any { if (cap_2 == nil) { return body }; return alCons(cap_2, body) }()
	return alCons(alSym("defun"), alCons(hdr, alCons(ps, alCons(alSym("->"), alCons(nth(3, mrec), tail)))))
}

// Drops the default-method templates from a unit's forms before its own Pass B: they exist only to be published
// (and planned), never compiled or checked in the declaring unit, whose impls inherit defaults through Pass A.
func xaTrxuDropTdefs(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrxuTdefNameP(xaTgxDefName(xaTgxUnwrap(alHead(forms))))) {
		return xaTrxuDropTdefs(alTail(forms), acc)
	} else {
		return xaTrxuDropTdefs(alTail(forms), alCons(alHead(forms), acc))
	}
}

// Tests whether any form of a list is a default-method template.
func xaTrxuHasTdefsP(forms any) any {
	if (forms == nil) {
		return nil
	} else if alTruthy(xaTrxuTdefNameP(xaTgxDefName(xaTgxUnwrap(alHead(forms))))) {
		return true
	} else {
		return xaTrxuHasTdefsP(alTail(forms))
	}
}

// Forms without default-method templates, sharing the input list when it holds none.
func xaTrxuStripTdefs(forms any) any {
	if alTruthy(xaTrxuHasTdefsP(forms)) {
		return xaTrxuDropTdefs(forms, nil)
	} else {
		return forms
	}
}

// Cheap gate extension of `xa-tgx-maybe-p`: a parameterized impl or a trait with a default method may need
// publishing.
func xaTrxuMaybeFormP(hn any, f any) any {
	if alEqual(hn, "impl") {
		return xaTrPimplFormP(f)
	} else if alEqual(hn, "trait") {
		return xaTrxuAnyDmethodP(alTail(alTail(f)))
	} else {
		return nil
	}
}

// Tests whether a trait body holds a default method entry.
func xaTrxuAnyDmethodP(ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if alTruthy(xaTrDmethodP(alHead(ms))) {
		return true
	} else {
		return xaTrxuAnyDmethodP(alTail(ms))
	}
}

// Every `__xat_bimpl_` and `__xat_tdef_` template of an expanded unit, by name.
func xaTrxuSpecTable(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := xaTgxUnwrap(alHead(forms))
		nm := xaTgxDefName(f)
		return xaTrxuSpecTable(
			alTail(forms),
			func() any { if (alTruthy(nm) && (alTruthy(xaTrBimplNameP(nm)) || alTruthy(xaTrxuTdefNameP(nm)))) { return xaAvlPut(nm, f, acc) }; return acc }(),
		)
	}
}

// The parameterized impls the unit lowered itself, `((trait comp targets ivars) ...)`: Wave-T15 records with a
// mangled component (seeded ones have none) and Wave-T11 `p:` records of single-parameter traits.
func xaTrxuLocalPimpls(ks any, ctx any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaTrxuLocalPimpls(
			alTail(ks),
			ctx,
			func() any {
				if ((alLen(k) > 3) && alEqual(alSub(k, 0, 3), "pp:")) {
					return xaTrxuPpRecs(alSub(k, 3, alLen(k)), alTail(xaAvlGet(k, ctx)), acc)
				} else if ((alLen(k) > 2) && alEqual(alSub(k, 0, 2), "p:")) {
					return xaTrxuPRec(k, alTail(xaAvlGet(k, ctx)), ctx, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Adds the local records of one `pp:` entry.
func xaTrxuPpRecs(tlow any, recs any, acc any) any {
	if (pairp(recs) == nil) {
		return acc
	} else if stringp(nth(4, alHead(recs))) {
		return xaTrxuPpRecs(
			tlow,
			alTail(recs),
			alCons([]any{tlow, nth(4, alHead(recs)), nth(5, alHead(recs)), nth(1, alHead(recs))}, acc),
		)
	} else {
		return xaTrxuPpRecs(tlow, alTail(recs), acc)
	}
}

// Adds one Wave-T11 `p:<xa-tr-k2 trait ctor>` record (a Wave-T15 trait's `p:` twin of a `pp:` record is skipped).
func xaTrxuPRec(k any, rec any, ctx any, acc any) any {
	parts := xaTrK2Split(k, 2)
	tlow := func() any { if (parts == nil) { return "" }; return alHead(parts) }()
	trec := xaTrmpTrec(tlow, ctx)
	if ((parts == nil) ||
		(trec == nil) ||
		alTruthy(xaTrmpMpTrecP(trec)) ||
		(pairp(nth(2, rec)) == nil)) {
		return acc
	} else {
		return alCons([]any{tlow, xaTrZenc(alTail(parts)), []any{nth(2, rec)}, nth(0, rec)}, acc)
	}
}

// Lowercase, list-shaped impl variables `(("a" "ord") ...)` of a `((name . traits) ...)` declaration.
func xaTrxuPubIvars(ivs any, acc any) any {
	if (pairp(ivs) == nil) {
		return reverse(acc)
	} else {
		return xaTrxuPubIvars(
			alTail(ivs),
			alCons(alCons(stringDowncase(alHead(alHead(ivs))), xaTrLowList(alTail(alHead(ivs)), nil)), acc),
		)
	}
}

// Looks up the templates of a list of names, skipping absent ones.
func xaTrxuPickDefs(names any, stab any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		hit := xaAvlGet(alHead(names), stab)
		return xaTrxuPickDefs(
			alTail(names),
			stab,
			func() any { if (hit == nil) { return acc }; return alCons(alTail(hit), acc) }(),
		)
	}
}

// Method template names of one parameterized impl: one per method of its trait.
func xaTrxuBimplNames(recs any, tlow any, comp any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		return xaTrxuBimplNames(
			alTail(recs),
			tlow,
			comp,
			alCons(xaTrBimplName(tlow, comp, nth(0, alHead(recs))), acc),
		)
	}
}

// Template closure of several root templates: `(templates . functions)` as `xa-tgx-closure` returns it.
func xaTrxuRootsClosure(defs any, dtab any, work any, fs any) any {
	if (defs == nil) {
		return xaTgxClosure(work, dtab, nil, fs)
	} else {
		r := xaTgxClassify(xaTgxDefSyms(alHead(defs)), "", dtab, work, fs)
		return xaTrxuRootsClosure(alTail(defs), dtab, alHead(r), alTail(r))
	}
}

// Link list of a group of templates: one entry per ordinary unit function any of their bodies names.
func xaTrxuGroupLinks(defs any, dtab any, privmap any) any {
	return xaTgxLinks(
		xaAvlKeysStk([]any{xaTgxSyms(xaStdUndecoRev(defs, nil), nil)}, nil),
		"",
		dtab,
		privmap,
		nil,
	)
}

// Sorted union of the free references of a group of templates.
func xaTrxuGroupFrees(defs any, dtab any, acc any) any {
	if (defs == nil) {
		return xaAvlKeysStk([]any{acc}, nil)
	} else {
		return xaTrxuGroupFrees(alTail(defs), dtab, xaStrListToAvl(xaTgxFrees(alHead(defs), dtab), acc))
	}
}

// Plans the parameterized impls of a unit: `(records templates functions)`, the transport (or refusal) records and
// the template and function sets grown by the closures of the published ones.
func xaTrxuPlanPimpls(pis any, stab any, dtab any, privmap any, ctx any, ts any, fs any, acc any) any {
	if (pis == nil) {
		return []any{reverse(acc), ts, fs}
	} else {
		pi := alHead(pis)
		trec := xaTrmpTrec(nth(0, pi), ctx)
		names := func() any { if (trec == nil) { return nil }; return xaTrxuBimplNames(nth(2, trec), nth(0, pi), nth(1, pi), nil) }()
		defs := xaTrxuPickDefs(names, stab, nil)
		if (defs == nil) {
			return xaTrxuPlanPimpls(alTail(pis), stab, dtab, privmap, ctx, ts, fs, acc)
		} else {
			c := xaTrxuRootsClosure(defs, dtab, nil, nil)
			fks := xaAvlKeysStk([]any{alTail(c)}, nil)
			nk := xaTgxFirstUnlinkable(fks, dtab, privmap)
			own := xaAvlGet(alCat("io:", alHead(names)), ctx)
			return xaTrxuPlanPimpls(
				alTail(pis),
				stab,
				dtab,
				privmap,
				ctx,
				func() any { if (nk == nil) { return xaStrListToAvl(xaAvlKeysStk([]any{alHead(c)}, nil), ts) }; return ts }(),
				func() any { if (nk == nil) { return xaStrListToAvl(fks, fs) }; return fs }(),
				alCons(func() any {
					if (xaTrxuPimplShapeOkP(nth(1, pi), nth(2, pi), nth(3, pi)) == nil) {
						return []any{
							alSym("__xa_pimpl_none"),
							nth(0, pi),
							nth(1, pi),
							"its target types have no transportable shape",
						}
					} else if (nk == nil) {
						return []any{
							alSym("__xa_pimpl_meta"),
							nth(0, pi),
							nth(1, pi),
							nth(2, pi),
							xaTrxuPubIvars(nth(3, pi), nil),
							func() any { if (own == nil) { return "" }; return alTail(own) }(),
							defs,
							xaTrxuGroupLinks(defs, dtab, privmap),
							xaTrxuGroupFrees(defs, dtab, nil),
						}
					} else {
						return []any{alSym("__xa_pimpl_none"), nth(0, pi), nth(1, pi), xaTrxuRefusal(nk)}
					}
				}(), acc),
			)
		}
	}
}

// Reason a template cannot be published: the first function of its closure no sibling unit can link.
func xaTrxuRefusal(nk any) any {
	return alCat("it calls ", alCat(nk, ", which no sibling unit can link (a private top-level helper, or a variadic or effect-polymorphic one)"))
}

// Plans the default-method templates of a unit (`" ?tdefs"` infos): `(records templates functions)`.
func xaTrxuPlanTdefs(tds any, stab any, dtab any, privmap any, ts any, fs any, acc any) any {
	if (tds == nil) {
		return []any{reverse(acc), ts, fs}
	} else {
		td := alHead(tds)
		hit := xaAvlGet(nth(2, td), stab)
		if (hit == nil) {
			return xaTrxuPlanTdefs(alTail(tds), stab, dtab, privmap, ts, fs, acc)
		} else {
			defs := []any{alTail(hit)}
			c := xaTrxuRootsClosure(defs, dtab, nil, nil)
			fks := xaAvlKeysStk([]any{alTail(c)}, nil)
			nk := xaTgxFirstUnlinkable(fks, dtab, privmap)
			own := xaTrNameMod(nth(0, td))
			return xaTrxuPlanTdefs(
				alTail(tds),
				stab,
				dtab,
				privmap,
				func() any { if (nk == nil) { return xaStrListToAvl(xaAvlKeysStk([]any{alHead(c)}, nil), ts) }; return ts }(),
				func() any { if (nk == nil) { return xaStrListToAvl(fks, fs) }; return fs }(),
				alCons(func() any {
					if (nk == nil) {
						return []any{
							alSym("__xa_tdef_meta"),
							nth(0, td),
							nth(1, td),
							func() any { if (own == nil) { return "" }; return own }(),
							alTail(hit),
							xaTrxuGroupLinks(defs, dtab, privmap),
							xaTrxuGroupFrees(defs, dtab, nil),
						}
					} else {
						return []any{alSym("__xa_tdef_none"), nth(0, td), nth(1, td), xaTrxuRefusal(nk)}
					}
				}(), acc),
			)
		}
	}
}

// Wave-T18E part of `xa-tgx-plan`: `(records templates functions)` for the unit's parameterized impls and default
// methods, given the Wave-T14 template and function sets `ts` / `fs` (AVL name sets) it extends.
func xaTrxuPlanXu(forms any, dtab any, privmap any, ctx any, ts any, fs any) any {
	if (ctx == nil) {
		return []any{nil, ts, fs}
	} else {
		stab := xaTrxuSpecTable(forms, nil)
		pis := func() any { if (stab == nil) { return nil }; return xaTrxuLocalPimpls(xaAvlKeysStk([]any{ctx}, nil), ctx, nil) }()
		r1 := xaTrxuPlanPimpls(pis, stab, dtab, privmap, ctx, ts, fs, nil)
		tdh := xaAvlGet(" ?tdefs", ctx)
		r2 := xaTrxuPlanTdefs(
			func() any { if ((tdh == nil) || (stab == nil)) { return nil }; return alTail(tdh) }(),
			stab,
			dtab,
			privmap,
			nth(1, r1),
			nth(2, r1),
			nil,
		)
		return []any{xaAppendFast(nth(0, r1), nth(0, r2)), nth(1, r2), nth(2, r2)}
	}
}

// Seeds one sibling default-method record into Pass A's trait table: `td:<trait>|<method>` -> `(template owner)`,
// or for a refusal `tdn:<trait>|<method>` -> reason, read by `xa-trxu-inherit-x`.
func xaTrxuSeedTdef(f any, ctx any) any {
	k := xaTrK2(nth(1, f), nth(2, f))
	if alEqual(xaMpatHn(f), "__xa_tdef_meta") {
		return xaAvlPut(alCat("td:", k), []any{xaTrxuTdefName(nth(1, f), nth(2, f)), nth(3, f)}, ctx)
	} else {
		return xaAvlPut(alCat("tdn:", k), nth(3, f), ctx)
	}
}

// Inherited definition of a defaulted method an impl omits, when its trait comes from a sibling unit: a forwarding
// helper under the impl helper name whose body calls the sibling's published default template with the method's
// own parameters, so Pass B instantiates the template at the impl's types and every instance is checked like local
// code. A refused default and a defaulted method no record covers are errors.
func xaTrxuInheritX(mrec any, tlow any, tp any, tdisp any, tycomp any, tydisp any, tysym any, hps any, ctx any) any {
	k := xaTrK2(tlow, xaTrBaseName(nth(0, mrec)))
	hit := xaAvlGet(alCat("td:", k), ctx)
	nh := func() any { if (hit == nil) { return xaAvlGet(alCat("tdn:", k), ctx) }; return nil }()
	if alTruthy(hit) {
		return xaTrDefaultDef(xaTrxuFwdMrec(mrec, nth(0, alTail(hit))), tlow, tp, tycomp, tysym, hps, ctx)
	} else if alTruthy(nh) {
		panic(alCat("Impl error: default method ", alCat(nth(1, mrec), alCat(" of trait ", alCat(tdisp, alCat(" cannot be inherited from its separately compiled unit: ", alCat(alTail(nh), "; define it in this impl")))))))
	} else {
		panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" is missing method ", nth(1, mrec)))))))
	}
}

// A method record whose default body is one call of the published template with the method's parameters.
func xaTrxuFwdMrec(mrec any, tname any) any {
	return []any{
		nth(0, mrec),
		nth(1, mrec),
		nth(2, mrec),
		nth(3, mrec),
		nth(4, mrec),
		nth(5, mrec),
		nil,
		[]any{alCons(alSym(tname), xaTrxuParamSyms(nth(2, mrec), nil))},
	}
}

// Parameter name symbols of a `(name . type)` list.
func xaTrxuParamSyms(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrxuParamSyms(alTail(ps), alCons(alSym(alHead(alHead(ps))), acc))
	}
}

// Tests whether a defaulted method of a seeded trait is covered by a sibling default-method record.
func xaTrxuTdefKnownP(tlow any, m any, ctx any) any {
	return xaSbHasP(alCat("td:", xaTrK2(tlow, xaTrBaseName(m))), ctx)
}

// Rewrites a list of Wave-T14/T18E records into the Wave-T14 import shape `(__xa_tgen_meta <name> t <def> <links>
// <frees>)`, one per transported template (the link list rides on a group's first template); refusals are dropped
// (Pass B seeding turns them into diagnostics) and Wave-T14 records pass through.
func xaTrxuNormRecs(recs any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		h := xaMpatHn(r)
		return xaTrxuNormRecs(
			alTail(recs),
			func() any {
				if alEqual(h, "__xa_pimpl_meta") {
					return xaTrxuNormDefs(nth(6, r), nth(7, r), nth(8, r), acc)
				} else if alEqual(h, "__xa_tdef_meta") {
					return alCons([]any{alSym("__xa_tgen_meta"), xaTgxDefName(nth(4, r)), true, nth(4, r), nth(5, r), nth(6, r)}, acc)
				} else if (alEqual(h, "__xa_pimpl_none") || alEqual(h, "__xa_tdef_none")) {
					return acc
				} else {
					return alCons(r, acc)
				}
			}(),
		)
	}
}

// One import-shape record per template of a group.
func xaTrxuNormDefs(defs any, links any, frees any, acc any) any {
	if (pairp(defs) == nil) {
		return acc
	} else {
		return xaTrxuNormDefs(
			alTail(defs),
			nil,
			frees,
			alCons([]any{alSym("__xa_tgen_meta"), xaTgxDefName(alHead(defs)), true, alHead(defs), links, frees}, acc),
		)
	}
}

// Pass B trait table extended with a sibling's transported impls and defaults: each parameterized impl becomes
// instantiable here (a Wave-T11 `p:` record, or the mangled component of the seeded Wave-T15 `pp:` record), its
// refusal is kept for the diagnostic, and every transported template records its owning module (`io:`), so the
// instances it yields keep that module's privacy.
func xaTrxuSeedB(recs any, ctx any) any {
	if (recs == nil) {
		return ctx
	} else {
		r := alHead(recs)
		h := xaMpatHn(r)
		return xaTrxuSeedB(
			alTail(recs),
			func() any {
				if alEqual(h, "__xa_pimpl_meta") {
					return xaTrxuOwners(nth(6, r), nth(5, r), xaTrxuSeedPimpl(r, ctx))
				} else if alEqual(h, "__xa_pimpl_none") {
					return xaAvlPut(alCat("pn:", xaTrK2(nth(1, r), nth(2, r))), nth(3, r), ctx)
				} else if (alEqual(h, "__xa_tdef_meta") && (alLen(nth(3, r)) > 0)) {
					return xaAvlPut(alCat("io:", xaTgxDefName(nth(4, r))), nth(3, r), ctx)
				} else {
					return ctx
				}
			}(),
		)
	}
}

// Records the owning module of each template of a group (none for a top-level impl).
func xaTrxuOwners(defs any, own any, ctx any) any {
	if ((pairp(defs) == nil) || alEqual(own, "")) {
		return ctx
	} else {
		return xaTrxuOwners(alTail(defs), own, xaAvlPut(alCat("io:", xaTgxDefName(alHead(defs))), own, ctx))
	}
}

// Makes one sibling parameterized impl instantiable here.
func xaTrxuSeedPimpl(r any, ctx any) any {
	tlow := nth(1, r)
	trec := xaTrmpTrec(tlow, ctx)
	if (trec == nil) {
		return ctx
	} else if alTruthy(xaTrmpMpTrecP(trec)) {
		return xaTrxuSeedPp(tlow, r, ctx)
	} else {
		return xaTrxuSeedP1(tlow, nth(3, r), nth(4, r), ctx)
	}
}

// Wave-T11 path: registers `p:<trait>|<ctor>` exactly as `xa-tr-lower-pimpl` would for a local impl.
func xaTrxuSeedP1(tlow any, targets any, ivars any, ctx any) any {
	tysym := alHead(targets)
	chead := xaTrTyHead(tysym)
	pkey := alCat("p:", xaTrK2(tlow, func() any { if (chead == nil) { return "" }; return chead }()))
	if ((chead == nil) ||
		(pairp(tysym) == nil) ||
		(xaTrxuSymListP(alTail(tysym)) == nil) ||
		(alEqual(xaListLen(alTail(tysym)), xaListLen(ivars)) == nil)) {
		panic(alCat("Impl error: malformed parameterized impl record of trait ", tlow))
	} else if alTruthy(xaSbHasP(pkey, ctx)) {
		panic(alCat("Impl error: overlapping impls of trait ", alCat(tlow, alCat(" for ", alCat(xaTrTyShow(tysym), " and for an impl of the same constructor in a separately compiled unit")))))
	} else {
		return xaAvlPut(pkey, []any{ivars, xaTrLows(alTail(tysym), nil), tysym, xaTrTyShow(tysym)}, ctx)
	}
}

// Tests whether a list holds only non-nil symbols.
func xaTrxuSymListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaTrxuSymListP(alTail(xs))
	} else {
		return nil
	}
}

// Wave-T15 path: the seeded `pp:` record whose patterns mangle to the transport's component gets that component
// (making it instantiable) and is re-registered through `xa-trmp-reg-pimpl`, so a single-parameter trait gets its `p:`
// twin. A trait this unit declares itself seeds no sibling impl records (they are read before its own traits), so the
// transport is left unused there. For a sibling trait, a pure impl its unit published as the 5-slot Wave-T11 record
// seeds its record from the transport (`xa-trxu-seed-pp-old`); a transport without any impl record is malformed.
func xaTrxuSeedPp(tlow any, r any, ctx any) any {
	comp := nth(2, r)
	old := xaAvlGet(alCat("pp:", tlow), ctx)
	sp := xaTrxuSplitPp(
		func() any { if (old == nil) { return nil }; return alTail(old) }(),
		comp,
		nil,
		nil,
	)
	ifm := xaAvlGet(" ?ifm", ctx)
	ms := func() any { if (ifm == nil) { return nil }; return alTail(ifm) }()
	if ((alHead(sp) == nil) && (xaTrxuFindTraitMeta(tlow, ms) == nil)) {
		return ctx
	} else if ((alHead(sp) == nil) &&
		alTruthy(xaTrxuFindOldPimpl(tlow, xaTrBimplChead(alHead(nth(3, r))), ms))) {
		return xaTrxuSeedPpOld(tlow, r, ctx)
	} else if (alHead(sp) == nil) {
		panic(alCat("Impl error: parameterized impl record of trait ", alCat(tlow, " has no matching impl record")))
	} else {
		rec := alHead(sp)
		return xaTrmpRegPimpl(
			[]any{tlow, tlow, nth(0, rec), nth(5, rec), nth(2, rec), nth(1, rec), nth(3, rec), comp},
			xaAvlPut(alCat("pp:", tlow), alTail(sp), ctx),
		)
	}
}

// The 5-slot Wave-T11 `__xa_impl_meta` record a sibling published for a parameterized impl of `tlow` at the
// constructor `chead`, among interface metas, or nil.
func xaTrxuFindOldPimpl(tlow any, chead any, ifm any) any {
	if ((chead == nil) || (pairp(ifm) == nil)) {
		return nil
	} else if (alEqual(xaMpatHn(alHead(ifm)), "__xa_impl_meta") &&
		alEqual(xaListLen(alHead(ifm)), 5) &&
		alEqual(nth(1, alHead(ifm)), tlow) &&
		alEqual(nth(2, alHead(ifm)), chead)) {
		return alHead(ifm)
	} else {
		return xaTrxuFindOldPimpl(tlow, chead, alTail(ifm))
	}
}

// Seeds the `pp:` record of a sibling's pure parameterized impl of a Wave-T15 trait, which its unit, not seeing the
// trait, published as the effect-free 5-slot Wave-T11 record that `xa-tr-seed-impl` skips (`xa-trmp-seed-note-old`
// covers the concrete case): the transport's one target `(C v ...)`, whose arguments must be exactly its impl
// variables, becomes the `(k c v ...)` pattern a local impl yields, instantiable at the transport's component and
// joined to the overlap check. No `pe:` record is written, so `xa-tref-inst-effs` reads every instance as pure.
func xaTrxuSeedPpOld(tlow any, r any, ctx any) any {
	targets := nth(3, r)
	ty := alHead(targets)
	ivars := nth(4, r)
	vs := func() any { if pairp(ty) { return xaTrLows(alTail(ty), nil) }; return nil }()
	pats := []any{alCons(alSym("k"), alCons(xaTrBimplChead(ty), vs))}
	tydisp := xaTrTyShow(ty)
	if (pairp(alTail(targets)) ||
		(vs == nil) ||
		(xaTrxuSymListP(alTail(ty)) == nil) ||
		(alEqual(xaListLen(vs), xaListLen(ivars)) == nil) ||
		(xaTrmpAllInP(xaTrBinderSyms(ivars, nil), vs) == nil) ||
		(alEqual(xaTrmpPatternsComp(pats, nil), nth(2, r)) == nil)) {
		panic(alCat("Impl error: malformed parameterized impl record of trait ", tlow))
	} else {
		_ov := xaTrmpChkOverlap(pats, tydisp, tlow, xaTrmpIpOf(tlow, ctx))
		return xaTrmpRegPimpl(
			[]any{tlow, tlow, pats, targets, tydisp, ivars, nil, nth(2, r)},
			xaTrmpNoteIp(tlow, pats, tydisp, ctx),
		)
	}
}

// Splits a `pp:` list into `(matching-seeded-record . others)`.
func xaTrxuSplitPp(recs any, comp any, hit any, acc any) any {
	if (pairp(recs) == nil) {
		return alCons(hit, reverse(acc))
	} else if ((hit == nil) &&
		(nth(4, alHead(recs)) == nil) &&
		alEqual(xaTrmpPatternsComp(nth(0, alHead(recs)), nil), comp)) {
		return xaTrxuSplitPp(alTail(recs), comp, alHead(recs), acc)
	} else {
		return xaTrxuSplitPp(alTail(recs), comp, hit, alCons(alHead(recs), acc))
	}
}

// The refusal reason a sibling recorded for its parameterized impl of a trait at a component, or nil.
func xaTrxuPimplRefusal(tlow any, comp any, ctx any) any {
	h := xaAvlGet(alCat("pn:", xaTrK2(tlow, comp)), ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Error for an instantiation of a sibling parameterized impl its unit could not publish.
func xaTrxuRefused(tdisp any, tydisp any, reason any) any {
	panic(alCat("Type error: ", alCat(tdisp, alCat(" ", alCat(tydisp, alCat(" from a separately compiled unit cannot be instantiated across units: ", reason))))))
}

// Owning module of a transported default-method template (Pass B worklist owner), or nil.
func xaTrxuGenOwner(hn any, ctx any) any {
	if alTruthy(xaTrxuTdefNameP(hn)) {
		h := xaAvlGet(alCat("io:", hn), ctx)
		if (h == nil) {
			return nil
		} else {
			return alTail(h)
		}
	} else {
		return nil
	}
}

// Validates a published trait name: a non-empty lowercase string, a plain or `mod/name` name outside `__xat_`.
func xaTrxuTnameP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) > 0),
				func() any {
					return alAnd(
						alEqual(s, stringDowncase(s)),
						func() any {
							return alAnd(xaTrQualNameOkP(s), func() any { return (xaTrReservedNameP(s) == nil) })
						},
					)
				},
			)
		},
	)
}

// Validates a mangled component: a non-empty string of lowercase letters, digits and `_`.
func xaTrxuCompP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd((alLen(s) > 0), func() any { return xaTrxuCompLoop(s, 0, alLen(s)) })
		},
	)
}

// Byte loop of `xa-trxu-comp-p`.
func xaTrxuCompLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alTruthy(xaTrMangleOkP(alAt(s, i))) || alEqual(alAt(s, i), 95)) {
		return xaTrxuCompLoop(s, (i + 1), n)
	} else {
		return nil
	}
}

// Validates an owner slot: "" or a valid module name.
func xaTrxuOwnerP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alOr(alEqual(s, ""), func() any { return xaModValidNameP(s) })
		},
	)
}

// Validates the impl variable slot: proper lists of non-empty lowercase strings, distinct variable names without a
// module qualifier, each constraint a valid trait name.
func xaTrxuIvarsP(es any, seen any) any {
	if (es == nil) {
		return true
	} else if (pairp(es) == nil) {
		return nil
	} else if (pairp(alHead(es)) &&
		alTruthy(xaAsmProperListP(alHead(es))) &&
		alTruthy(xaTrxuStrsP(alHead(es))) &&
		alTruthy(xaTrxuMethP(alHead(alHead(es)))) &&
		alTruthy(xaTrxuTnamesP(alTail(alHead(es)))) &&
		(xaSbHasP(alHead(alHead(es)), seen) == nil)) {
		return xaTrxuIvarsP(alTail(es), xaAvlPut(alHead(alHead(es)), true, seen))
	} else {
		return nil
	}
}

// Tests whether a proper list holds only non-empty lowercase strings.
func xaTrxuStrsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) &&
		stringp(alHead(xs)) &&
		(alLen(alHead(xs)) > 0) &&
		alEqual(alHead(xs), stringDowncase(alHead(xs)))) {
		return xaTrxuStrsP(alTail(xs))
	} else {
		return nil
	}
}

// Validates the target slot: a non-empty proper list of type expressions.
func xaTrxuTargetsP(ts any) any {
	return alAnd(
		pairp(ts),
		func() any {
			return alAnd(xaAsmProperListP(ts), func() any { return xaTrmpTgxTyxP([]any{ts}) })
		},
	)
}

// Validates one parameterized-impl method template: a proper definition whose header names a template of this
// impl (`__xat_bimpl_<trait>_<comp>_<m>`) over valid generic parameters, with proper parameters and a body.
func xaTrxuBdefP(f any, pfx any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				xaAsmProperListP(f),
				func() any {
					return alAnd(
						(xaListLen(f) >= 4),
						func() any {
							return alAnd(
								symbolp(alHead(f)),
								func() any {
									return alAnd(
										(!(alHead(f) == nil)),
										func() any {
											return alAnd(
												xaStrIn(stringDowncase(alStr(alHead(f))), "def", "def-", "defun", "defun-local"),
												func() any {
													return alAnd(
														pairp(nth(1, f)),
														func() any {
															return alAnd(
																xaAsmProperListP(nth(1, f)),
																func() any {
																	return alAnd(
																		symbolp(alHead(nth(1, f))),
																		func() any {
																			return alAnd(
																				(!(alHead(nth(1, f)) == nil)),
																				func() any {
																					return alAnd(
																						func() any {
																							nm := stringDowncase(alStr(alHead(nth(1, f))))
																							return alAnd(
																								(alLen(nm) > alLen(pfx)),
																								func() any {
																									return alAnd(
																										alEqual(alSub(nm, 0, alLen(pfx)), pfx),
																										func() any {
																											return xaTrxuCompP(alSub(nm, alLen(pfx), alLen(nm)))
																										},
																									)
																								},
																							)
																						}(),
																						func() any {
																							return alAnd(
																								pairp(alTail(nth(1, f))),
																								func() any {
																									return alAnd(
																										xaTgxValidTpsP(alTail(nth(1, f))),
																										func() any {
																											return alAnd(
																												xaAsmProperListP(nth(2, f)),
																												func() any {
																													return xaTgxHasBodyP(alTail(alTail(alTail(f))))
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
						},
					)
				},
			)
		},
	)
}

// Validates every template of a group, with distinct names.
func xaTrxuBdefsP(ds any, pfx any, seen any) any {
	if (ds == nil) {
		return true
	} else if (pairp(ds) == nil) {
		return nil
	} else if (alTruthy(xaTrxuBdefP(alHead(ds), pfx)) && (xaSbHasP(xaTgxDefName(alHead(ds)), seen) == nil)) {
		return xaTrxuBdefsP(alTail(ds), pfx, xaAvlPut(xaTgxDefName(alHead(ds)), true, seen))
	} else {
		return nil
	}
}

// Validates a transported group's link list: Wave-T14 entry shapes (`xa-tgx-valid-links-p` per entry, against the
// entry's own module), and a private entry only for a module-qualified function of the owning module.
func xaTrxuLinksP(ls any, own any) any {
	if (ls == nil) {
		return true
	} else if (pairp(ls) == nil) {
		return nil
	} else if (pairp(alHead(ls)) &&
		alTruthy(xaAsmProperListP(alHead(ls))) &&
		alEqual(xaListLen(alHead(ls)), 6) &&
		alTruthy(xaTgxValidNameP(nth(0, alHead(ls)))) &&
		alTruthy(xaTgxValidLinksP([]any{alHead(ls)}, xaTrNameMod(nth(0, alHead(ls))))) &&
		(alEqual(nth(4, alHead(ls)), true) ||
			((alLen(own) > 0) && alEqual(xaTrNameMod(nth(0, alHead(ls))), own)))) {
		return xaTrxuLinksP(alTail(ls), own)
	} else {
		return nil
	}
}

// Validates a sibling's Wave-T18E record before it may seed this unit (`xa-xao-chk-ifitems`): every slot well
// formed, and a transport's component exactly the one its targets mangle to, with every impl variable used in them
// and constrained only by valid trait names. The linker's `xal-xu-valid-p` applies the same rules to the record text
// (whose head spelling it also checks: this reader folds symbol case), and its `xal-xu-unit` ties each record to
// the unit that publishes the trait or impl.
func xaTrxuValidMetaP(m any) any {
	h := xaMpatHn(m)
	return alAnd(
		xaAsmProperListP(m),
		func() any {
			return alAnd(
				xaTrxuTnameP(nth(1, m)),
				func() any {
					return func() any {
						if alEqual(h, "__xa_pimpl_meta") {
							return alAnd(
								alEqual(xaListLen(m), 9),
								func() any {
									return alAnd(
										xaTrxuCompP(nth(2, m)),
										func() any {
											return alAnd(
												xaTrxuTargetsP(nth(3, m)),
												func() any {
													return alAnd(
														xaAsmProperListP(nth(4, m)),
														func() any {
															return alAnd(
																xaTrxuIvarsP(nth(4, m), nil),
																func() any {
																	return alAnd(
																		xaTrxuOwnerP(nth(5, m)),
																		func() any {
																			return alAnd(
																				xaTrxuIvarsInP(nth(4, m), nth(3, m)),
																				func() any {
																					return alAnd(
																						alEqual(xaTrxuTargetsComp(nth(3, m), xaTrBinderSyms(nth(4, m), nil), nil), nth(2, m)),
																						func() any {
																							return alAnd(
																								pairp(nth(6, m)),
																								func() any {
																									return alAnd(
																										xaTrxuBdefsP(nth(6, m), xaTrBimplName(nth(1, m), nth(2, m), ""), nil),
																										func() any {
																											return alAnd(xaTrxuLinksP(nth(7, m), nth(5, m)), func() any { return xaTgxValidFreesP(nth(8, m)) })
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
						} else if alEqual(h, "__xa_tdef_meta") {
							return alAnd(
								alEqual(xaListLen(m), 7),
								func() any {
									return alAnd(
										xaTrxuMethP(nth(2, m)),
										func() any {
											return alAnd(
												xaTrxuOwnerP(nth(3, m)),
												func() any {
													return alAnd(
														alEqual(nth(3, m), func() any {
															md := xaTrNameMod(nth(1, m))
															if (md == nil) {
																return ""
															} else {
																return md
															}
														}()),
														func() any {
															return alAnd(
																xaTgxValidDefP(nth(4, m), xaTrxuTdefName(nth(1, m), nth(2, m))),
																func() any {
																	return alAnd(xaTrxuLinksP(nth(5, m), nth(3, m)), func() any { return xaTgxValidFreesP(nth(6, m)) })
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
						} else if alEqual(h, "__xa_pimpl_none") {
							return alAnd(
								alEqual(xaListLen(m), 4),
								func() any {
									return alAnd(
										xaTrxuCompP(nth(2, m)),
										func() any {
											return (stringp(nth(3, m)) && (alLen(nth(3, m)) > 0))
										},
									)
								},
							)
						} else if alEqual(h, "__xa_tdef_none") {
							return alAnd(
								alEqual(xaListLen(m), 4),
								func() any {
									return alAnd(
										xaTrxuMethP(nth(2, m)),
										func() any {
											return (stringp(nth(3, m)) && (alLen(nth(3, m)) > 0))
										},
									)
								},
							)
						} else {
							return nil
						}
					}()
				},
			)
		},
	)
}

// Validates a published default-method name: a non-empty lowercase base name outside `__xat_`.
func xaTrxuMethP(s any) any {
	return (stringp(s) &&
		(alLen(s) > 0) &&
		alEqual(s, stringDowncase(s)) &&
		(stringFind(s, "/", 0) < 0) &&
		(xaTrReservedNameP(s) == nil))
}

// Interface `def`s of a unit's impls extended with one `def` per default method a concrete impl inherits that no
// earlier pass published: from a trait the unit declares itself (a single-parameter trait; `xa-trmp-inh-defs`
// covers the Wave-T15 impls) or from a sibling trait whose default the sibling published (`__xa_tdef_meta` in
// `ifm`), so a third unit calling the inherited method links against a published `S` stub.
func xaTrxuIfaceInh(forms any, ifm any, defs any) any {
	return xaTrxuInhWalk(forms, forms, ifm, defs)
}

// Walk of `xa-trxu-iface-inh`.
func xaTrxuInhWalk(fs any, forms any, ifm any, acc any) any {
	if (pairp(fs) == nil) {
		return acc
	} else {
		f := alHead(fs)
		ok := alAnd(xaTrmImplFormP(f), func() any { return (xaTrmpPimplFormP(f) == nil) })
		h := func() any { if alTruthy(ok) { return xaTrmpImplHdr(f) }; return nil }()
		tlow := func() any { if (pairp(h) && symbolp(alHead(h)) && (!(alHead(h) == nil)) && pairp(alTail(h))) { return stringDowncase(alStr(alHead(h))) }; return nil }()
		tf := func() any { if (tlow == nil) { return nil }; return xaTrmpFindTraitForm(tlow, forms) }()
		return xaTrxuInhWalk(
			alTail(fs),
			forms,
			ifm,
			func() any {
				if (tlow == nil) {
					return acc
				} else if alTruthy(tf) {
					if alTruthy(xaTrmpIfaceMpImplP(f)) {
						return acc
					} else {
						return xaAppendFast(acc, xaTrmpInhStubs(f, h, tf))
					}
				} else {
					return xaAppendFast(acc, xaTrxuXinhStubs(f, h, tlow, ifm))
				}
			}(),
		)
	}
}

// The sibling trait record of `tlow` among interface metas, or nil.
func xaTrxuFindTraitMeta(tlow any, ifm any) any {
	if (pairp(ifm) == nil) {
		return nil
	} else if (alTruthy(xaStrIn(xaMpatHn(alHead(ifm)), "__xa_trait_meta", "__xa_trait_meta2")) &&
		alEqual(nth(1, alHead(ifm)), tlow)) {
		return alHead(ifm)
	} else {
		return xaTrxuFindTraitMeta(tlow, alTail(ifm))
	}
}

// Method names whose defaults a sibling published for `tlow`.
func xaTrxuTdefMethodsOf(tlow any, ifm any, acc any) any {
	if (pairp(ifm) == nil) {
		return acc
	} else if (alEqual(xaMpatHn(alHead(ifm)), "__xa_tdef_meta") && alEqual(nth(1, alHead(ifm)), tlow)) {
		return xaTrxuTdefMethodsOf(tlow, alTail(ifm), alCons(nth(2, alHead(ifm)), acc))
	} else {
		return xaTrxuTdefMethodsOf(tlow, alTail(ifm), acc)
	}
}

// Stubs of the sibling defaults one concrete impl inherits: the trait's method signature with its parameters
// instantiated at the impl's targets and its projections at the impl's associated type bindings. An impl whose
// targets are not all named types is invalid (its compile reports why), so it publishes none.
func xaTrxuXinhStubs(f any, h any, tlow any, ifm any) any {
	tm := func() any { if alTruthy(xaTrxuSymListP(alTail(h))) { return xaTrxuFindTraitMeta(tlow, ifm) }; return nil }()
	dms := func() any { if (tm == nil) { return nil }; return xaTrxuTdefMethodsOf(tlow, ifm, nil) }()
	if (dms == nil) {
		return nil
	} else {
		mp := alEqual(xaMpatHn(tm), "__xa_trait_meta2")
		tps := func() any { if alTruthy(mp) { return nth(3, tm) }; return []any{nth(3, tm)} }()
		env := xaTrBindTyArgs(xaTrLowList(tps, nil), alTail(h), nil)
		body := alTail(alTail(f))
		bm := xaTrmpIfaceBinds(alHead(xaTrmpSplitAssocs(body, nil, nil)), nil)
		comp := func() any { if alTruthy(mp) { return xaTrmpTupleComp(alTail(h), nil) }; return xaTrZenc(xaTrTyname(nth(1, h))) }()
		have := xaTrmpIfaceMethods(body, tlow, comp, nil, nil)
		sg := xaTrxuXinhSigma(f, func() any { if alTruthy(mp) { return xaNthSafe(8, tm) }; return nil }())
		if (comp == nil) {
			return nil
		} else {
			return xaTrxuXinhLoop(nth(4, tm), dms, have, tlow, comp, env, bm, sg, nil)
		}
	}
}

// Effect substitution of the inherited stubs of a concrete impl: each effect parameter of the trait's meta2 `:eff`
// slot `s` bound to the impl's effect argument (pure when omitted), or nil for a trait without effect parameters.
func xaTrxuXinhSigma(f any, s any) any {
	return xaTrxuImplSigma(f, func() any { if pairp(s) { return nth(1, s) }; return nil }())
}

// Effect substitution of a concrete impl `f` of a trait with the effect parameters `eps` (`"!e"` strings in header
// order), read from the impl form alone: the substitution `xa-tref-impl-eff` builds in Pass A, nil without any.
func xaTrxuImplSigma(f any, eps any) any {
	if pairp(eps) {
		return xaTrefMkSigma(
			eps,
			xaTrefPad(xaTrefMetaSets(xaTrefImplEffargs(f), nil), xaListLen(eps), nil),
			nil,
		)
	} else {
		return nil
	}
}

// One stub per published default method the impl does not define.
func xaTrxuXinhLoop(ms any, dms any, have any, tlow any, comp any, env any, bm any, sg any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		nm := xaTrBaseName(stringDowncase(nth(0, alHead(ms))))
		return xaTrxuXinhLoop(
			alTail(ms),
			dms,
			have,
			tlow,
			comp,
			env,
			bm,
			sg,
			func() any { if ((xaStrInListP(nm, dms) == nil) || alTruthy(xaTrmpMsHasP(nm, have))) { return acc }; return alCons(xaTrxuXinhStub(alHead(ms), alSym(xaTrImplNameC(tlow, comp, nm)), env, bm, sg), acc) }(),
		)
	}
}

// Body-less `def` of one inherited method from its trait metadata tuple `("<m>" (("<p>" T) ...) R (eff ...) ...)`,
// the trait's effect parameters instantiated at the impl's effect arguments (`sg`) in its clause and in its parameter
// and return types (a callback's `fn` effects, a `dyn` effect argument), as `xa-tref-sigma-recs` instantiates the
// helper the impl's unit compiles.
func xaTrxuXinhStub(mt any, nm any, env any, bm any, sg any) any {
	ps := xaTrxuStubParams(nth(1, mt), env, bm, sg, nil)
	cap_2 := xaTrDefaultCaps(func() any { if (sg == nil) { return nth(3, mt) }; return xaTrefNorm(nth(3, mt), sg) }())
	tail := func() any { if (cap_2 == nil) { return []any{nil} }; return []any{cap_2, nil} }()
	return alCons(alSym("def"), alCons(nm, alCons(ps, alCons(alSym("->"), alCons(xaTrefSubst(xaTrxuSubst(nth(2, mt), env, bm), sg), tail)))))
}

// Typed parameters `((x T) ...)` of a stub.
func xaTrxuStubParams(ps any, env any, bm any, sg any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrxuStubParams(
			alTail(ps),
			env,
			bm,
			sg,
			alCons([]any{alSym(nth(0, alHead(ps))), xaTrefSubst(xaTrxuSubst(nth(1, alHead(ps)), env, bm), sg)}, acc),
		)
	}
}

// Substitutes trait parameters (`env`) and associated type projections (`bm`, `(("<assoc>" T) ...)` matched by
// base name) inside a published type expression.
func xaTrxuSubst(ty any, env any, bm any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		hit := xaAvlGet(stringDowncase(alStr(ty)), env)
		if (hit == nil) {
			return ty
		} else {
			return alTail(hit)
		}
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xaTrxuBindOf(alHead(ty), bm))) {
		return nth(1, xaTrxuBindOf(alHead(ty), bm))
	} else if pairp(ty) {
		return alCons(xaTrxuSubst1(alHead(ty), env, bm), xaTrxuSubst1(alTail(ty), env, bm))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trxu-subst` free of non-tail direct self-recursion.
func xaTrxuSubst1(ty any, env any, bm any) any {
	return xaTrxuSubst(ty, env, bm)
}

// Binding entry of an associated type name, matched by lowercase base name.
func xaTrxuBindOf(s any, bm any) any {
	if (pairp(bm) == nil) {
		return nil
	} else if alEqual(xaTrBaseName(stringDowncase(alHead(alHead(bm)))), xaTrBaseName(stringDowncase(alStr(s)))) {
		return alHead(bm)
	} else {
		return xaTrxuBindOf(s, alTail(bm))
	}
}

// A unit's trait and impl metadata records with each concrete impl record's method list extended by the default
// methods it inherits (from a trait the unit declares or a sibling default published in `ifm`), so a sibling
// seeding the impl dispatches those methods to helpers the unit publishes.
func xaTrxuMetasInh(metas any, forms any, ifm any, acc any) any {
	if (pairp(metas) == nil) {
		return reverse(acc)
	} else {
		return xaTrxuMetasInh(alTail(metas), forms, ifm, alCons(xaTrxuMetaInh(alHead(metas), forms, ifm), acc))
	}
}

// One record of `xa-trxu-metas-inh`.
func xaTrxuMetaInh(m any, forms any, ifm any) any {
	h := xaMpatHn(m)
	conc := ((alEqual(h, "__xa_impl_meta") && alEqual(xaListLen(m), 4)) ||
		(alEqual(h, "__xa_impl_meta2") && (nth(4, m) == nil)))
	ms := func() any { if alTruthy(conc) { return nth(3, m) }; return nil }()
	dms := func() any { if pairp(ms) { return xaTrxuDefaultedOf(nth(1, m), forms, ifm) }; return nil }()
	pfx := func() any { if (dms == nil) { return nil }; return xaTrxuMangledPfx(alHead(ms)) }()
	if (pfx == nil) {
		return m
	} else {
		ms2 := xaTrxuAddInh(dms, ms, pfx, ms)
		if alEqual(xaListLen(ms2), xaListLen(ms)) {
			return m
		} else {
			return alCons(nth(0, m), alCons(nth(1, m), alCons(nth(2, m), alCons(ms2, alTail(alTail(alTail(alTail(m))))))))
		}
	}
}

// Default method base names of a trait: from the unit's own trait form, else from sibling default records.
func xaTrxuDefaultedOf(tlow any, forms any, ifm any) any {
	tf := xaTrmpFindTraitForm(tlow, forms)
	if alTruthy(tf) {
		return xaTrxuFormDefaults(alTail(alTail(tf)), nil)
	} else {
		return xaTrxuTdefMethodsOf(tlow, ifm, nil)
	}
}

// Base names of the default method entries of a trait body.
func xaTrxuFormDefaults(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else if alTruthy(xaTrDmethodP(alHead(ms))) {
		return xaTrxuFormDefaults(
			alTail(ms),
			alCons(xaTrBaseName(stringDowncase(alStr(nth(1, alHead(ms))))), acc),
		)
	} else {
		return xaTrxuFormDefaults(alTail(ms), acc)
	}
}

// Mangled-name prefix `__xat_impl_<trait>_<comp>_` of an impl record, from one `("<m>" "<mangled>")` entry.
func xaTrxuMangledPfx(e any) any {
	m := xaTrZenc(xaTrBaseName(nth(0, e)))
	mg := nth(1, e)
	if (stringp(mg) &&
		(alLen(mg) > alLen(m)) &&
		alEqual(alSub(mg, (alLen(mg) - alLen(m)), alLen(mg)), m)) {
		return alSub(mg, 0, (alLen(mg) - alLen(m)))
	} else {
		return nil
	}
}

// Appends `("<m>" "<prefix><m>")` for each defaulted method the list does not name.
func xaTrxuAddInh(dms any, ms any, pfx any, acc any) any {
	if (dms == nil) {
		return acc
	} else if alTruthy(xaTrmpMsHasP(alHead(dms), ms)) {
		return xaTrxuAddInh(alTail(dms), ms, pfx, acc)
	} else {
		return xaTrxuAddInh(
			alTail(dms),
			ms,
			pfx,
			xaAppendFast(acc, []any{[]any{alHead(dms), alCat(pfx, xaTrZenc(alHead(dms)))}}),
		)
	}
}

// Identity context of a unit's generated functions, `(sigs . table)`: `table` maps the lowercase name of every
// member of a self- or mutually recursive group of generated (`__xat_`) functions to its group identity; any other
// generated function keeps its own identity (`xa-trmp-gid-of`).
func xaTrxuGidCtx(names any, funs any, sigs any, objid any) any {
	gen := xaTrxuGenList(names, funs, sigs, objid, nil)
	gset := xaTrxuGenSet(gen, nil)
	rmap := xaTrxuRefMap(gen, gset, nil)
	return alCons(sigs, xaTrxuGroupLoop(gen, rmap, nil, nil))
}

// Generated identity of one function from an identity context.
func xaTrxuGid(nm any, hit any, gctx any, objid any) any {
	h := xaAvlGet(stringDowncase(nm), alTail(gctx))
	if (h == nil) {
		return xaTrmpGidOf(nm, hit, alHead(gctx), objid)
	} else {
		return alTail(h)
	}
}

// `((low name text sig-text body) ...)` of every generated function of a unit, its text normalized as
// `xa-trmp-gid-of` normalizes it.
func xaTrxuGenList(names any, funs any, sigs any, objid any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		nm := alHead(names)
		low := stringDowncase(nm)
		hit := func() any { if (stringFind(low, "__xat_", 0) >= 0) { return xaSbGet(nm, funs) }; return nil }()
		return xaTrxuGenList(
			alTail(names),
			funs,
			sigs,
			objid,
			func() any {
				if (hit == nil) {
					return acc
				} else {
					sh := func() any { if (sigs == nil) { return nil }; return xaSbGet(nm, sigs) }()
					stx := func() any { if (sh == nil) { return "-" }; return formatSexp(alTail(sh)) }()
					body := xaTrmpFnBodyRec(hit)
					return alCons([]any{low, nm, xaTrmpUnprefix(formatSexp(body), objid, 0, ""), stx, body}, acc)
				}
			}(),
		)
	}
}

// Lowercase name set of a generated list.
func xaTrxuGenSet(gen any, acc any) any {
	if (gen == nil) {
		return acc
	} else {
		return xaTrxuGenSet(alTail(gen), xaAvlPut(nth(0, alHead(gen)), true, acc))
	}
}

// Maps each generated function to the sorted generated names its body mentions.
func xaTrxuRefMap(gen any, gset any, acc any) any {
	if (gen == nil) {
		return acc
	} else {
		ms := xaTrxuMentions([]any{nth(4, alHead(gen))}, gset, nil)
		return xaTrxuRefMap(
			alTail(gen),
			gset,
			xaAvlPut(nth(0, alHead(gen)), xaAvlKeysStk([]any{ms}, nil), acc),
		)
	}
}

// Explicit-stack walk collecting the lowercase symbol and string atoms of a form that name generated functions.
func xaTrxuMentions(stk any, gset any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xaTrxuMentions(alCons(alHead(x), alCons(alTail(x), alTail(stk))), gset, acc)
		} else if ((symbolp(x) && (!(x == nil))) || stringp(x)) {
			l := stringDowncase(alStr(x))
			return xaTrxuMentions(
				alTail(stk),
				gset,
				func() any { if alTruthy(xaSbHasP(l, gset)) { return xaAvlPut(l, true, acc) }; return acc }(),
			)
		} else {
			return xaTrxuMentions(alTail(stk), gset, acc)
		}
	}
}

// Names reachable from a worklist through at least one reference edge, as an AVL set.
func xaTrxuReach(work any, rmap any, seen any) any {
	if (work == nil) {
		return seen
	} else {
		h := xaAvlGet(alHead(work), rmap)
		return xaTrxuReach(
			xaTrxuPushNew(
				func() any { if (h == nil) { return nil }; return alTail(h) }(),
				seen,
				alTail(work),
			),
			rmap,
			xaStrListToAvl(func() any { if (h == nil) { return nil }; return alTail(h) }(), seen),
		)
	}
}

// Pushes the names of a list not yet in `seen` onto a worklist.
func xaTrxuPushNew(xs any, seen any, work any) any {
	if (xs == nil) {
		return work
	} else if alTruthy(xaSbHasP(alHead(xs), seen)) {
		return xaTrxuPushNew(alTail(xs), seen, work)
	} else {
		return xaTrxuPushNew(alTail(xs), seen, alCons(alHead(xs), work))
	}
}

// Assigns the group identity of every recursive generated function not yet assigned.
func xaTrxuGroupLoop(gen any, rmap any, all any, tbl any) any {
	if (gen == nil) {
		return tbl
	} else if alTruthy(xaSbHasP(nth(0, alHead(gen)), tbl)) {
		return xaTrxuGroupLoop(alTail(gen), rmap, all, tbl)
	} else {
		v := nth(0, alHead(gen))
		rv := xaTrxuReach([]any{v}, rmap, nil)
		if (xaSbHasP(v, rv) == nil) {
			return xaTrxuGroupLoop(
				alTail(gen),
				rmap,
				func() any { if (all == nil) { return xaTrxuAllGen(gen, nil) }; return all }(),
				tbl,
			)
		} else {
			full := func() any { if (all == nil) { return xaTrxuAllGen(gen, nil) }; return all }()
			mem := xaTrxuSccMembers(xaAvlKeysStk([]any{rv}, nil), v, rmap, full, nil)
			return xaTrxuGroupLoop(alTail(gen), rmap, full, xaTrxuGroupPut(mem, tbl))
		}
	}
}

// Index `low -> entry` of the generated list (built once, at the first function it is needed for).
func xaTrxuAllGen(gen any, acc any) any {
	if (gen == nil) {
		return acc
	} else {
		return xaTrxuAllGen(alTail(gen), xaAvlPut(nth(0, alHead(gen)), alHead(gen), acc))
	}
}

// Entries of the strongly connected component of `v`: `v` and every name it reaches that reaches it back.
func xaTrxuSccMembers(ks any, v any, rmap any, full any, acc any) any {
	if (ks == nil) {
		return acc
	} else if (alEqual(alHead(ks), v) || alTruthy(xaSbHasP(v, xaTrxuReach([]any{alHead(ks)}, rmap, nil)))) {
		h := xaAvlGet(alHead(ks), full)
		return xaTrxuSccMembers(
			alTail(ks),
			v,
			rmap,
			full,
			func() any { if (h == nil) { return acc }; return alCons(alTail(h), acc) }(),
		)
	} else {
		return xaTrxuSccMembers(alTail(ks), v, rmap, full, acc)
	}
}

// Gives every member of one group its identity: members ordered by canonical signature, then by body text with
// member references made anonymous, then by name; member references replaced by their local index; the group
// text hashed with the member's own index, so two units' groups fold member by member exactly when the whole
// groups agree.
func xaTrxuGroupPut(mem any, tbl any) any {
	ord := xaTrxuOrder(mem)
	txt := xaTrxuGroupText(ord, ord, 0, "")
	return xaTrxuGroupAssign(ord, txt, 0, tbl)
}

// Members sorted by `(signature, anonymized body, name)`. Each key renders a member's text once per group member,
// which is quadratic in the group size; trait instances form small groups.
func xaTrxuOrder(mem any) any {
	km := xaTrxuOrderKeys(mem, mem, nil)
	return xaTrmpEnvVals(xaAvlKeysStk([]any{km}, nil), km, nil)
}

// AVL map from each member's sort key to its entry.
func xaTrxuOrderKeys(ms any, all any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		e := alHead(ms)
		return xaTrxuOrderKeys(
			alTail(ms),
			all,
			xaAvlPut(
				alCat(nth(3, e), alCat(" |b ", alCat(xaTrxuAnon(nth(2, e), all, "#<grp>"), alCat(" |n ", nth(0, e))))),
				e,
				acc,
			),
		)
	}
}

// A text with every whole-token occurrence of each member's name replaced by `rep`.
func xaTrxuAnon(s any, ms any, rep any) any {
	if (ms == nil) {
		return s
	} else {
		return xaTrxuAnon(xaTrxuReplace(s, nth(1, alHead(ms)), rep, 0, ""), alTail(ms), rep)
	}
}

// Replaces every whole-token occurrence of `pat` in `s` (delimited by start, end, space, quote or a paren).
func xaTrxuReplace(s any, pat any, rep any, i any, acc any) any {
	j := func() any { if alEqual(alLen(pat), 0) { return -1 }; return stringFind(s, pat, i) }()
	if (j < 0) {
		return alCat(acc, alSub(s, i, alLen(s)))
	} else if (alTruthy(xaTrxuDelimP(s, (j - 1))) && alTruthy(xaTrxuDelimP(s, (j + alLen(pat))))) {
		return xaTrxuReplace(s, pat, rep, (j + alLen(pat)), alCat(acc, alCat(alSub(s, i, j), rep)))
	} else {
		return xaTrxuReplace(s, pat, rep, (j + alLen(pat)), alCat(acc, alSub(s, i, (j + alLen(pat)))))
	}
}

// Tests whether position `k` of `s` is outside it or a token delimiter.
func xaTrxuDelimP(s any, k any) any {
	return alOr(
		(k < 0),
		func() any {
			return alOr(
				(k >= alLen(s)),
				func() any {
					return func() any {
						c := alAt(s, k)
						return (alEqual(c, 32) ||
							alEqual(c, 34) ||
							alEqual(c, 40) ||
							alEqual(c, 41) ||
							alEqual(c, 10) ||
							alEqual(c, 58))
					}()
				},
			)
		},
	)
}

// Canonical text of an ordered group: each member's name, signature and body with member references as local
// indices. The names keep two groups whose bodies agree but whose members are different symbols (`{even, odd1}`
// against `{even, odd2}`) apart; references outside the group stay spelled by name in the bodies.
func xaTrxuGroupText(ord any, all any, i any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		return xaTrxuGroupText(
			alTail(ord),
			all,
			(i + 1),
			alCat(acc, alCat(" |m ", alCat(nth(0, alHead(ord)), alCat(" |s ", alCat(nth(3, alHead(ord)), alCat(" |b ", xaTrxuIndexRefs(nth(2, alHead(ord)), all, 0))))))),
		)
	}
}

// A member text with each member name replaced by `#<grp:i>`, `i` its position in the order.
func xaTrxuIndexRefs(s any, all any, i any) any {
	if (all == nil) {
		return s
	} else {
		return xaTrxuIndexRefs(
			xaTrxuReplace(s, nth(1, alHead(all)), alCat("#<grp:", alCat(alStr(i), ">")), 0, ""),
			alTail(all),
			(i + 1),
		)
	}
}

// Records `low -> identity` for each ordered member.
func xaTrxuGroupAssign(ord any, txt any, i any, tbl any) any {
	if (ord == nil) {
		return tbl
	} else {
		return xaTrxuGroupAssign(
			alTail(ord),
			txt,
			(i + 1),
			xaAvlPut(nth(0, alHead(ord)), (1 | xaTrmpGenIdent(alCat(txt, alCat(" |self ", alStr(i))))), tbl),
		)
	}
}

// Tests whether every string of a list is a valid published trait name.
func xaTrxuTnamesP(xs any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaTrxuTnameP(alHead(xs))) {
		return xaTrxuTnamesP(alTail(xs))
	} else {
		return nil
	}
}

// Tests whether every impl variable of a slot occurs in the targets.
func xaTrxuIvarsInP(es any, ts any) any {
	if (pairp(es) == nil) {
		return true
	} else if alTruthy(xaSbHasP(alHead(alHead(es)), xaTgxSyms([]any{ts}, nil))) {
		return xaTrxuIvarsInP(alTail(es), ts)
	} else {
		return nil
	}
}

// The mangled component a target list stands for under the parameterized-impl naming contract: per position `zv`
// for an impl variable, the z-encoded name of a named type, the z-encoded head of a constructor pattern, joined by
// `__`; nil for any other shape. It mirrors `xa-trmp-patterns-comp` (and `xa-tr-zenc` of the constructor for a
// single-parameter trait), and the linker's `xal-xu-targets-comp`.
func xaTrxuTargetsComp(ts any, ivs any, acc any) any {
	if (pairp(ts) == nil) {
		return acc
	} else {
		t0 := alHead(ts)
		c := func() any {
			if (symbolp(t0) && (!(t0 == nil)) && alTruthy(xaStrInListP(stringDowncase(alStr(t0)), ivs))) {
				return "zv"
			} else if (symbolp(t0) && (!(t0 == nil))) {
				return xaTrZenc(alStr(t0))
			} else if (pairp(t0) && symbolp(alHead(t0)) && (!(alHead(t0) == nil))) {
				return xaTrZenc(alStr(alHead(t0)))
			} else {
				return nil
			}
		}()
		if (c == nil) {
			return nil
		} else {
			return xaTrxuTargetsComp(
				alTail(ts),
				ivs,
				func() any { if (acc == nil) { return c }; return alCat(acc, alCat("__", c)) }(),
			)
		}
	}
}

// Tests whether a parameterized impl can be transported: its targets mangle to its own component under
// `xa-trxu-targets-comp` (an exotic target such as a record type is refused instead).
func xaTrxuPimplShapeOkP(comp any, targets any, ivars any) any {
	return alEqual(xaTrxuTargetsComp(targets, xaTrLowList(xaTrBinderSyms(ivars, nil), nil), nil), comp)
}

// Drops the Wave-T18E records of traits a module keeps private, exactly as `xa-xif-pub-trait-metas` drops their
// trait and impl records (the linker ties every such record to a published trait or impl record), keeping every
// Wave-T14 record.
func xaTrxuPubRecs(recs any, privmap any, sigTypes any, acc any) any {
	if (privmap == nil) {
		return recs
	} else if (pairp(recs) == nil) {
		return reverse(acc)
	} else if (xaTrxuMetaP(alHead(recs)) == nil) {
		return xaTrxuPubRecs(alTail(recs), privmap, sigTypes, alCons(alHead(recs), acc))
	} else {
		nm := stringDowncase(nth(1, alHead(recs)))
		return xaTrxuPubRecs(
			alTail(recs),
			privmap,
			sigTypes,
			func() any { if ((xaModPrivHit(nm, privmap) == nil) || alTruthy(xaSbHasP(nm, sigTypes))) { return alCons(alHead(recs), acc) }; return acc }(),
		)
	}
}

// Rejects a link entry of an imported template that claims a module-qualified function public (`pub` = t) while
// that module, as this unit sees its `__xa_mod_meta`, does not export it, or while this unit sees no such module:
// a forged claim would let the instance link another module's private helper. A private entry is tied to the
// record's own module by validation, and the linker checks the same claims against the publishing unit.
func xaTrxuChkPubLink(nm any, pub any, mods any) any {
	m := xaTrNameMod(nm)
	if ((pub == nil) || (m == nil)) {
		return true
	} else if alTruthy(func() any {
		hit := xaAvlGet(m, mods)
		return alAnd(hit, func() any { return xaSbHasP(alTail(xaSplitModPrefix(nm)), nth(0, alTail(hit))) })
	}()) {
		return true
	} else {
		panic(alCat("Module error: ", alCat(nm, " is linked as a public function by a template of a separately compiled unit, but its module does not export it")))
	}
}

// Pass B call-result types of sibling functions (Wave-T20): each plain `xif-sig` stub, its aliases expanded and its
// dyn types rewritten to this unit's nominals, is recorded as `xf:<name>`, a fallback `xa-tr-call-ty` reads only
// when no local definition answers, so `(read-key (mk-mem) "k")` dispatches on a sibling's `(dyn Source)` result.
func xaTrxuSeedSigs(items any, ifm any, ctx any) any {
	if (items == nil) {
		return ctx
	} else {
		it := alHead(items)
		return xaTrxuSeedSigs(
			alTail(items),
			ifm,
			func() any {
				if (alTruthy(xaXifItemKindP(it, "xif-sig")) &&
					stringp(nth(1, it)) &&
					pairp(alTail(alTail(alTail(it))))) {
					return xaTrxuSeedSig(nth(1, it), nth(3, it), ifm, ctx)
				} else {
					return ctx
				}
			}(),
		)
	}
}

// Records one sibling stub `(def hdr params -> ret ...)` under its interface name and its header name.
func xaTrxuSeedSig(nm any, stub0 any, ifm any, ctx any) any {
	stub1 := func() any {
		if (ifm == nil) {
			return stub0
		} else {
			ex := xaExpandTypeAliasesIf([]any{stub0}, ifm)
			if pairp(ex) {
				return alHead(ex)
			} else {
				return stub0
			}
		}
	}()
	specs := xaTrdynCollect([]any{stub1}, nil, alSym("all"))
	ctx0 := func() any { if (specs == nil) { return ctx }; return xaTrdynNoteNoms(xaTrdynCollect([]any{stub1}, nil, ctx), ctx) }()
	stub := func() any { if (specs == nil) { return stub1 }; return xaTrdynRw(stub1, ctx0) }()
	hdr := func() any { if (pairp(stub) && pairp(alTail(stub))) { return nth(1, stub) }; return nil }()
	sig := func() any { if (pairp(hdr) && (xaTrxuPlainHdrP(alTail(hdr)) == nil)) { return nil }; return xaTrxuStubSig(stub, hdr) }()
	if (sig == nil) {
		return ctx0
	} else {
		c1 := xaAvlPut(alCat("xf:", stringDowncase(nm)), sig, ctx0)
		hn := xaDefHdrName(hdr)
		if (symbolp(hn) && (!(hn == nil))) {
			return xaAvlPut(alCat("xf:", stringDowncase(alStr(hn))), sig, c1)
		} else {
			return c1
		}
	}
}

// `(params ret-or-nil tpset ret)` of a stub with a declared return, the `f:` record shape; nil otherwise.
func xaTrxuStubSig(stub any, hdr any) any {
	sig := func() any { if pairp(alTail(alTail(stub))) { return xaSplitDefunSig(alTail(alTail(alTail(stub)))) }; return nil }()
	tpset := func() any { if pairp(hdr) { return xaStrListToAvl(xaFevSymNames(alTail(hdr), nil), nil) }; return nil }()
	ret := func() any { if (alTruthy(sig) && alTruthy(nth(0, sig))) { return nth(1, sig) }; return nil }()
	if (ret == nil) {
		return nil
	} else {
		return []any{
			nth(2, stub),
			func() any { if alTruthy(xaTrTyOpenP(ret, tpset)) { return nil }; return ret }(),
			tpset,
			ret,
		}
	}
}

// True when a generic stub header lists only type and effect parameter names (no constraint, no keyword).
func xaTrxuPlainHdrP(xs any) any {
	if (xs == nil) {
		return true
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEqual(alAt(alStr(alHead(xs)), 0), 58)))) {
		return xaTrxuPlainHdrP(alTail(xs))
	} else {
		return nil
	}
}

// `xa-tr-call-ty` fallback for a name no local definition, constructor or accessor answers: a sibling function's
// recorded result (instantiated at the call's argument types when generic), else the builtin's type.
func xaTrxuXfTy(hn0 any, hn any, tys any, ctx any) any {
	xf := xaAvlGet(alCat("xf:", hn0), ctx)
	if (xf == nil) {
		return xaTrBuiltinTy(hn, tys)
	} else if (nth(2, alTail(xf)) == nil) {
		return nth(1, alTail(xf))
	} else {
		return xaTrInstRet(nth(3, alTail(xf)), nth(0, alTail(xf)), tys, nth(2, alTail(xf)))
	}
}

