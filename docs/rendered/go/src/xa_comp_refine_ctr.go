// [Alien pure view (go) | 94 fns, 0 structs | 0 effectful]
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

// True for the length index of a length-indexed `(vec E N)`: an integer literal, a length variable symbol, or a
// compound linear length expression headed by `+`, `-` or `*`.
func xaRefLenIdxP(x any) any {
	return alOr(
		(numberp(x) && (!f64p(x))),
		func() any {
			return alOr(
				(symbolp(x) && (!(x == nil))),
				func() any {
					return alAnd(
						pairp(x),
						func() any {
							return alAnd(
								xaAsmProperListP(x),
								func() any {
									return alAnd(
										symbolp(alHead(x)),
										func() any {
											return alAnd((!(alHead(x) == nil)), func() any { return xaStrIn(alStr(alHead(x)), "+", "-", "*") })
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

// Splits a container annotation whose element types may carry refinements into `(kind key-type elem-type)`:
// `(list E)`, `(vec E)`, `(vec E N)`, `(&vec E)`, `(&vec E N)`, `(pvec E)` give a nil key type and `(map K V)` /
// `(&map K V)` give both; a unique `(!vec E)` / `(!vec E N)` / `(!map K V)` reports kind `"uniq"`. Nil for every
// other type, including a head the unit declares itself.
func xaRefCtrParts(rawt any, tnames any) any {
	if (pairp(rawt) &&
		alTruthy(xaAsmProperListP(rawt)) &&
		symbolp(alHead(rawt)) &&
		(!(alHead(rawt) == nil))) {
		h := xaRefLow(alHead(rawt))
		n := xaListLen(rawt)
		if (!(xaSbHasP(h, tnames) == nil)) {
			return nil
		} else if (alEqual(n, 2) && alTruthy(xaStrIn(h, "list", "vec", "pvec"))) {
			return []any{h, nil, nth(1, rawt)}
		} else if (alEqual(n, 2) && alTruthy(xaStrIn(h, "vector", "&vec"))) {
			return []any{"vec", nil, nth(1, rawt)}
		} else if (alEqual(n, 3) &&
			alTruthy(xaStrIn(h, "vec", "vector", "&vec")) &&
			alTruthy(xaRefLenIdxP(nth(2, rawt)))) {
			return []any{"vec", nil, nth(1, rawt)}
		} else if (alEqual(n, 3) && alTruthy(xaStrIn(h, "map", "&map"))) {
			return []any{"map", nth(1, rawt), nth(2, rawt)}
		} else if (alEqual(n, 2) && alEqual(h, "!vec")) {
			return []any{"uniq", nil, nth(1, rawt)}
		} else if (alEqual(n, 3) && alEqual(h, "!vec") && alTruthy(xaRefLenIdxP(nth(2, rawt)))) {
			return []any{"uniq", nil, nth(1, rawt)}
		} else if (alEqual(n, 3) && alEqual(h, "!map")) {
			return []any{"uniq", nth(1, rawt), nth(2, rawt)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True for an alias target the container-alias table follows: a non-borrow container form (whose head the unit does
// not redeclare), a nullable `(? T)`, or another alias name (`(type MorePorts Ports)`).
func xaRefTaliasTargetP(tgt any, tnames any) any {
	return alAnd(
		(xaBorTypeP(tgt) == nil),
		func() any {
			return alOr(
				(!(xaRefCtrParts(tgt, tnames) == nil)),
				func() any {
					return alOr(
						(symbolp(tgt) && (!(tgt == nil)) && (!(alEq(tgt, true)))),
						func() any {
							return alAnd(
								pairp(tgt),
								func() any {
									return alAnd(
										xaAsmProperListP(tgt),
										func() any {
											return alAnd(alEqual(xaListLen(tgt), 2), func() any { return xaRecSymIsP(alHead(tgt), "?") })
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

// Container-alias table entry of a 0-arity `(type Name T)` whose target `xa-ref-talias-target-p` accepts.
func xaRefCtrAliasEntry(f any, tnames any, acc any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(xaRefLow(alHead(f)), "type") &&
		alTruthy(xaAsmProperListP(f)) &&
		alEqual(xaListLen(f), 3) &&
		symbolp(nth(1, f)) &&
		(!(nth(1, f) == nil)) &&
		alTruthy(xaRefTaliasTargetP(nth(2, f), tnames))) {
		return xaAvlPut(xaRefLow(nth(1, f)), nth(2, f), acc)
	} else {
		return acc
	}
}

// Collects the unit's container-valued aliases (`(type Ports (vec Port))`) so a parameter typed by the alias
// name carries the element refinement of its target.
func xaRefCollectCtrAliases(forms any, tnames any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		return xaRefCollectCtrAliases(alTail(forms), tnames, xaRefCtrAliasEntry(alHead(forms), tnames, acc))
	}
}

// True when expanding the container alias named `nm` (a key of `ctab`) never re-enters an alias on its own expansion
// path, so the element-predicate recursion through `xa-ref-type-pred` and `xa-ref-ctr-alias-pred` is finite. The walk
// reads the types that recursion reads (`xa-ref-ctr-acyc-type`), never a predicate, which is code: a binder `p` of
// `(type P (vec (i64 p (> p 0))))` names no alias.
func xaRefCtrAcyclicP(nm any, ctab any, ratab any, tnames any) any {
	return xaRefCtrAcycWalk([]any{alCons(0, alSym(nm))}, ctab, ratab, tnames, nil, 0)
}

// Depth-first worker of `xa-ref-ctr-acyclic-p` over `(tag . x)` items: tag 0 enters type `x`, tag 1 leaves alias `x`.
// `st` maps each alias on the current path to 1 and each finished one to 2, so an alias two paths share (`X` of
// `(type A (map X X))`) is walked once and is no cycle. The starting name used to be a string the walk never matched,
// so nothing was ever pruned and `(type A (map str A))` overflowed the compiler's stack. Past its node budget the walk
// fails closed instead of dropping the alias's element checks.
func xaRefCtrAcycWalk(stk any, ctab any, ratab any, tnames any, st any, n any) any {
	if (stk == nil) {
		return true
	} else if (n > 65536) {
		panic("Type error: container type alias expansion too large to check for cycles")
	} else if alEqual(alHead(alHead(stk)), 1) {
		return xaRefCtrAcycWalk(
			alTail(stk),
			ctab,
			ratab,
			tnames,
			xaAvlPut(alTail(alHead(stk)), 2, st),
			(n + 1),
		)
	} else {
		return xaRefCtrAcycType(
			alHead(xaRefUnwrapOpt(alTail(alHead(stk)), 0)),
			alTail(stk),
			ctab,
			ratab,
			tnames,
			st,
			(n + 1),
		)
	}
}

// One tag-0 item of `xa-ref-ctr-acyc-walk`, its `(? ...)` wrappers peeled: a container alias name, or a record alias
// name (`xa-rec-refine-target`), is entered unless it is on the path (a cycle) or finished, and any other type pushes
// the types inside it (`xa-ref-type-kids`).
func xaRefCtrAcycType(u any, rem any, ctab any, ratab any, tnames any, st any, n any) any {
	nm := func() any { if (symbolp(u) && (!(u == nil))) { return xaRefLow(u) }; return "" }()
	tgt := func() any {
		if alEqual(nm, "") {
			return nil
		} else if (!(xaSbGetVal(nm, ctab) == nil)) {
			return xaSbGetVal(nm, ctab)
		} else {
			return xaRecRefineTarget(u, ratab)
		}
	}()
	s := func() any { if (tgt == nil) { return nil }; return xaSbGetVal(nm, st) }()
	if alEqual(s, 1) {
		return nil
	} else if alEqual(s, 2) {
		return xaRefCtrAcycWalk(rem, ctab, ratab, tnames, st, n)
	} else if (!(tgt == nil)) {
		return xaRefCtrAcycWalk(
			alCons(alCons(0, tgt), alCons(alCons(1, nm), rem)),
			ctab,
			ratab,
			tnames,
			xaAvlPut(nm, 1, st),
			n,
		)
	} else {
		return xaRefCtrAcycWalk(xaRefCtrAcycPush(xaRefTypeKids(u, tnames), rem), ctab, ratab, tnames, st, n)
	}
}

// Pushes each type of `ts` onto the worklist of `xa-ref-ctr-acyc-walk` as a tag-0 item.
func xaRefCtrAcycPush(ts any, stk any) any {
	if (ts == nil) {
		return stk
	} else {
		return xaRefCtrAcycPush(alTail(ts), alCons(alCons(0, alHead(ts)), stk))
	}
}

// Keeps only the container aliases whose expansion is acyclic (`xa-ref-ctr-acyclic-p`); a cyclic one is left for the
// type-alias expander to reject with its own diagnostic.
func xaRefCtrPrune(names any, ctab any, ratab any, tnames any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaRefCtrPrune(
			alTail(names),
			ctab,
			ratab,
			tnames,
			func() any { if alTruthy(xaRefCtrAcyclicP(alHead(names), ctab, ratab, tnames)) { return xaAvlPut(alHead(names), xaSbGetVal(alHead(names), ctab), acc) }; return acc }(),
		)
	}
}

// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
// field types of an inline record (`xa-ref-rec-leaves`) or the key and element types of a container
// (`xa-ref-ctr-elems`); nil for any other type.
func xaRefTypeKids(u any, tnames any) any {
	if alTruthy(xaRecTypeP(u)) {
		return xaRefRecLeaves([]any{u}, nil)
	} else {
		return xaRefCtrElems(u, tnames)
	}
}

// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
// and element types (`xa-ref-type-kids`): the positions whose refinement specs a record or element check runs.
func xaRefSpecLeaves(stk any, tnames any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(stk), 0))
		ks := xaRefTypeKids(u, tnames)
		if (ks == nil) {
			return xaRefSpecLeaves(alTail(stk), tnames, alCons(u, acc))
		} else {
			return xaRefSpecLeaves(xaAppendFast(ks, alTail(stk)), tnames, acc)
		}
	}
}

// Element variable of the generated element-check `lambda`; each nesting level rebinds the same reserved name,
// and the reserved `__xa_` namespace keeps user code from capturing it.
func xaRefElVar() any {
	return alSym("__xa_re")
}

// `(lambda ((__xa_re any)) pred)` checking one element against `etype`, or nil when the element type is
// unrefined. The binder is typed `any` (the container's own guard already checks element kinds), so
// `--strict-types` accepts the lambda and no alias inside a generated predicate needs expanding.
func xaRefElLam(etype any, rtab any, tnames any, tpset any, ctx any) any {
	if (etype == nil) {
		return nil
	} else {
		r := xaRefTypePred(etype, xaRefElVar(), rtab, tnames, tpset, ctx)
		if (r == nil) {
			return nil
		} else {
			return []any{alSym("lambda"), []any{[]any{xaRefElVar(), alSym("any")}}, alTail(r)}
		}
	}
}

// Rejects an element refinement inside a unique `!vec` / `!map`: the generated all-elements check would read a
// linear value outside its single owner, so it fails closed rather than dropping the predicate.
func xaRefCtrUniqChk(lk any, lv any, ctx any) any {
	if ((lk == nil) && (lv == nil)) {
		return true
	} else {
		panic(alCat("Type error: refined element type in a unique container is not supported in ", alCat(ctx, "; use (vec T) / (map K V)")))
	}
}

// All-elements predicate over `to` of a container split by `xa-ref-ctr-parts`: a call of the shadow-proof,
// tail-recursive `__xa_ref_all_<kind>` loop the desugaring appends to the unit, or nil when no element (or map
// key) type is refined.
func xaRefCtrPred(parts any, to any, rtab any, tnames any, tpset any, ctx any) any {
	kind := nth(0, parts)
	lk := xaRefElLam(nth(1, parts), rtab, tnames, tpset, ctx)
	lv := xaRefElLam(nth(2, parts), rtab, tnames, tpset, ctx)
	if alEqual(kind, "uniq") {
		_u := xaRefCtrUniqChk(lk, lv, ctx)
		return nil
	} else if ((lk == nil) && (lv == nil)) {
		return nil
	} else if alEqual(kind, "list") {
		return []any{alSym("__xa_ref_all_list"), to, lv}
	} else if alEqual(kind, "vec") {
		return []any{alSym("__xa_ref_all_vec"), to, lv, 0, []any{alSym("__xa_b_len"), to}}
	} else if alEqual(kind, "pvec") {
		return []any{alSym("__xa_ref_all_pvec"), to, lv}
	} else {
		return []any{alSym("__xa_ref_all_map"), to, []any{alSym("__xa_b_map-keys"), to}, lk, lv}
	}
}

// `(base . pred)` of a container annotation with a refined element type, the base keeping its spelling with inline
// element refinements stripped (`xa-rec-strip-ref`); nil when nothing inside is refined.
func xaRefCtrTypePred(rawt any, to any, rtab any, tnames any, tpset any, ctx any) any {
	parts := xaRefCtrParts(rawt, tnames)
	if (parts == nil) {
		return nil
	} else {
		p := xaRefCtrPred(parts, to, rtab, tnames, tpset, ctx)
		if (p == nil) {
			return nil
		} else {
			return alCons(xaRecStripRef(rawt, tnames, tpset), p)
		}
	}
}

// `(Name . pred)` for an alias name of the container-alias table (`Ports` from `(type Ports (vec Port))`, a chained
// `(type MorePorts Ports)`, a nullable `(type OptPorts (? (vec Port)))`), or nil. The table is pruned acyclic, so
// the recursion through `xa-ref-type-pred` is finite.
func xaRefCtrAliasPred(rawt any, to any, rtab any, tnames any, tpset any, ctx any) any {
	tgt := xaSbGetVal(xaRefLow(rawt), xaSbGetVal(" ?ctralias", rtab))
	if (tgt == nil) {
		return nil
	} else {
		r := xaRefTypePred(tgt, to, rtab, tnames, tpset, ctx)
		if (r == nil) {
			return nil
		} else {
			return alCons(rawt, alTail(r))
		}
	}
}

// Final non-alias target of a container-alias chain from `t0` (following alias names and peeling `(? ...)`),
// bounded by 32 hops; `t0` itself when it is no alias.
func xaRefCtabFinal(t0 any, rtab any, n any) any {
	t1 := alHead(xaRefUnwrapOpt(t0, 0))
	if (symbolp(t1) && (!(t1 == nil)) && (n < 32)) {
		tgt := xaSbGetVal(xaRefLow(t1), xaSbGetVal(" ?ctralias", rtab))
		if (tgt == nil) {
			return t1
		} else {
			return xaRefCtabFinal(tgt, rtab, (n + 1))
		}
	} else {
		return t1
	}
}

// Strips inline element refinements out of a container annotation (`(vec (i64 p (> p 0)))` -> `(vec i64)`) at
// any depth, through `xa-rec-strip-ref` so records nested in elements and containers nested in record fields agree.
func xaRefCtrStrip(rawt any, tnames any, tpset any) any {
	return alCons(alHead(rawt), xaRefCtrStripItems(alTail(rawt), tnames, tpset, nil))
}

// Strips each type argument of a container annotation.
func xaRefCtrStripItems(xs any, tnames any, tpset any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaRefCtrStripItems(
			alTail(xs),
			tnames,
			tpset,
			alCons(xaRecStripRef(alHead(xs), tnames, tpset), acc),
		)
	}
}

// True when a type nests a list of 3+ items inside a container element position (also under `(? ...)` and
// record fields), the shallow signal that an inline element refinement may be present.
func xaRefCtrScanP(typ any) any {
	return xaRefCtrScanLoop([]any{alCons(typ, nil)}, 0)
}

// Worklist worker of `xa-ref-ctr-scan-p`; each item is `(type . inside-element-p)`.
func xaRefCtrScanLoop(stk any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		x := alHead(alHead(stk))
		inel := alTail(alHead(stk))
		rem := alTail(stk)
		parts := xaRefCtrParts(x, nil)
		if (!(parts == nil)) {
			return xaRefCtrScanLoop(
				alCons(alCons(nth(2, parts), true), alCons(alCons(nth(1, parts), true), rem)),
				(n + 1),
			)
		} else if (alAnd(pairp(x), func() any { return xaAsmProperListP(x) }) == nil) {
			return xaRefCtrScanLoop(rem, (n + 1))
		} else if (alEqual(xaListLen(x), 2) && alTruthy(xaRecSymIsP(alHead(x), "?"))) {
			return xaRefCtrScanLoop(alCons(alCons(nth(1, x), inel), rem), (n + 1))
		} else if alTruthy(xaRecTypeP(x)) {
			return xaRefCtrScanLoop(xaRefCtrScanRec(alTail(x), rem), (n + 1))
		} else if (alTruthy(inel) && alTruthy(xaRefSpecMaybeP(x))) {
			return true
		} else {
			return xaRefCtrScanLoop(rem, (n + 1))
		}
	}
}

// Pushes the field types of a record's items onto the container scan worklist (not as element positions).
func xaRefCtrScanRec(items any, stk any) any {
	if (pairp(items) == nil) {
		return stk
	} else if (pairp(alHead(items)) &&
		alTruthy(xaAsmProperListP(alHead(items))) &&
		(xaListLen(alHead(items)) >= 2)) {
		return xaRefCtrScanRec(alTail(items), alCons(alCons(alHead(reverse(alHead(items))), nil), stk))
	} else {
		return xaRefCtrScanRec(alTail(items), stk)
	}
}

// Collects, as a lookup set, every generated `__xa_ref_all_<kind>` loop name the worklist `stk` of rewritten forms
// mentions outside quoted data.
func xaRefCtrUsed(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		x := alHead(stk)
		if (symbolp(alHead(x)) && alTruthy(xaStrIn(xaRefLow(alHead(x)), "quote", "quasiquote"))) {
			return xaRefCtrUsed(alTail(stk), acc)
		} else {
			return xaRefCtrUsed(alCons(alHead(x), alCons(alTail(x), alTail(stk))), acc)
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xaRefPrefixP(alStr(alHead(stk)), "__xa_ref_all_"))) {
		return xaRefCtrUsed(alTail(stk), xaAvlPut(alStr(alHead(stk)), true, acc))
	} else {
		return xaRefCtrUsed(alTail(stk), acc)
	}
}

// Generated all-elements loop of one container kind: tail recursive, element reads through the shadow-proof
// `__xa_b_` builtins (a `pvec` through the private stdlib readers `xa-pvec-len` / `xa-pvec-ref`, which no user
// definition may replace, read inside the top-level helper so no local binding can shadow them either), and a map
// checks each key and value test that is present.
func xaRefCtrHelper(nm any) any {
	if alEqual(nm, "__xa_ref_all_list") {
		return []any{
			alSym("def-"),
			alSym("__xa_ref_all_list"),
			[]any{alSym("xs"), alSym("f")},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_pairp"), alSym("xs")},
				[]any{
					alSym("if"),
					[]any{alSym("__xa_b_funcall"), alSym("f"), []any{alSym("__xa_b_car"), alSym("xs")}},
					[]any{alSym("__xa_ref_all_list"), []any{alSym("__xa_b_cdr"), alSym("xs")}, alSym("f")},
					nil,
				},
				true,
			},
		}
	} else if alEqual(nm, "__xa_ref_all_vec") {
		return []any{
			alSym("def-"),
			alSym("__xa_ref_all_vec"),
			[]any{[]any{alSym("v"), alSym("&vec")}, alSym("f"), alSym("i"), alSym("n")},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_fx<"), alSym("i"), alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("__xa_b_funcall"), alSym("f"), []any{alSym("__xa_b_at"), alSym("v"), alSym("i")}},
					[]any{
						alSym("__xa_ref_all_vec"),
						alSym("v"),
						alSym("f"),
						[]any{alSym("__xa_b_fx+"), alSym("i"), 1},
						alSym("n"),
					},
					nil,
				},
				true,
			},
		}
	} else if alEqual(nm, "__xa_ref_all_pvec") {
		return []any{
			alSym("def-"),
			alSym("__xa_ref_all_pvec"),
			[]any{alSym("v"), alSym("f")},
			[]any{
				alSym("__xa_ref_all_pvec_l"),
				alSym("v"),
				alSym("f"),
				0,
				[]any{alSym("xa-pvec-len"), alSym("v")},
			},
		}
	} else if alEqual(nm, "__xa_ref_all_pvec_l") {
		return []any{
			alSym("def-"),
			alSym("__xa_ref_all_pvec_l"),
			[]any{alSym("v"), alSym("f"), alSym("i"), alSym("n")},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_fx<"), alSym("i"), alSym("n")},
				[]any{
					alSym("if"),
					[]any{alSym("__xa_b_funcall"), alSym("f"), []any{alSym("xa-pvec-ref"), alSym("v"), alSym("i")}},
					[]any{
						alSym("__xa_ref_all_pvec_l"),
						alSym("v"),
						alSym("f"),
						[]any{alSym("__xa_b_fx+"), alSym("i"), 1},
						alSym("n"),
					},
					nil,
				},
				true,
			},
		}
	} else {
		return []any{
			alSym("def-"),
			alSym("__xa_ref_all_map"),
			[]any{[]any{alSym("m"), alSym("&map")}, alSym("ks"), alSym("kf"), alSym("vf")},
			[]any{
				alSym("if"),
				[]any{alSym("__xa_b_pairp"), alSym("ks")},
				[]any{
					alSym("if"),
					[]any{
						alSym("if"),
						[]any{alSym("__xa_b_null"), alSym("kf")},
						true,
						[]any{alSym("__xa_b_funcall"), alSym("kf"), []any{alSym("__xa_b_car"), alSym("ks")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("if"),
							[]any{alSym("__xa_b_null"), alSym("vf")},
							true,
							[]any{
								alSym("__xa_b_funcall"),
								alSym("vf"),
								[]any{alSym("__xa_b_map-get"), alSym("m"), []any{alSym("__xa_b_car"), alSym("ks")}},
							},
						},
						[]any{
							alSym("__xa_ref_all_map"),
							alSym("m"),
							[]any{alSym("__xa_b_cdr"), alSym("ks")},
							alSym("kf"),
							alSym("vf"),
						},
						nil,
					},
					nil,
				},
				true,
			},
		}
	}
}

// True when the unit already defines `nm` at top level (a second desugaring run over its own output).
func xaRefDefinesP(forms any, nm any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		pairp(alTail(alHead(forms))) &&
		symbolp(nth(1, alHead(forms))) &&
		alEqual(alStr(nth(1, alHead(forms))), nm)) {
		return true
	} else {
		return xaRefDefinesP(alTail(forms), nm)
	}
}

// Appends the generated loop of every container kind the rewritten unit references and does not define yet.
func xaRefCtrAddHelpers(forms any) any {
	used := xaRefCtrUsed(forms, nil)
	if (used == nil) {
		return forms
	} else {
		return xaAppendFast(
			forms,
			xaRefCtrHelpersFor(
				[]any{
					"__xa_ref_all_list",
					"__xa_ref_all_vec",
					"__xa_ref_all_pvec",
					"__xa_ref_all_pvec_l",
					"__xa_ref_all_map",
				},
				used,
				forms,
				nil,
			),
		)
	}
}

// Helper definitions for the used, not yet defined loop names of `nms`.
func xaRefCtrHelpersFor(nms any, used any, forms any, acc any) any {
	if (nms == nil) {
		return reverse(acc)
	} else if (((!(xaSbHasP(alHead(nms), used) == nil)) ||
			(alEqual(alHead(nms), "__xa_ref_all_pvec_l") && (!(xaSbHasP("__xa_ref_all_pvec", used) == nil)))) &&
		(xaRefDefinesP(forms, alHead(nms)) == nil)) {
		return xaRefCtrHelpersFor(alTail(nms), used, forms, alCons(xaRefCtrHelper(alHead(nms)), acc))
	} else {
		return xaRefCtrHelpersFor(alTail(nms), used, forms, acc)
	}
}

// Value variable of a generated write check; reserved, so user code can neither bind nor capture it.
func xaRefWrVar() any {
	return alSym("__xa_rv")
}

// Container parts `(kind key-type elem-type)` a declared binder type denotes, peeling `(? ...)` and following
// container-alias chains; nil when the type is no container.
func xaRefWrParts(rawt any, rtab any, tnames any) any {
	return xaRefCtrParts(xaRefCtabFinal(rawt, rtab, 0), tnames)
}

// Name a `let` / `let*` binding, `lambda` parameter or `bind` variable entry introduces (`x`, `(x T)`, `(x init)`,
// `((x T) init)`), with its declared type when the entry carries one: `(name . type-or-nil)`, or nil.
func xaRefWrBnd(b any, letP any) any {
	if (symbolp(b) && (!(b == nil))) {
		return alCons(b, nil)
	} else if (pairp(b) == nil) {
		return nil
	} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b))) && pairp(alTail(alHead(b)))) {
		return alCons(alHead(alHead(b)), nth(1, alHead(b)))
	} else if (symbolp(alHead(b)) && alTruthy(letP)) {
		return alCons(alHead(b), nil)
	} else if (symbolp(alHead(b)) && pairp(alTail(b))) {
		return alCons(alHead(b), nth(1, b))
	} else if symbolp(alHead(b)) {
		return alCons(alHead(b), nil)
	} else {
		return nil
	}
}

// Extends the write-check scope with one binder: a typed binder records its declared type, an untyped one
// shadows any outer tracked binder of the same name.
func xaRefWrEnvAdd(env any, nb any) any {
	if ((nb == nil) || (alHead(nb) == nil)) {
		return env
	} else {
		return xaAvlPut(
			xaRefLow(alHead(nb)),
			func() any { if (alTail(nb) == nil) { return " ?sh" }; return alTail(nb) }(),
			env,
		)
	}
}

// Receiver a write or alias names, seen through `(progn ... last)` wrappers: the symbol or the original form.
func xaRefWrRecv(c any) any {
	if (pairp(c) &&
		symbolp(alHead(c)) &&
		alEqual(xaRefLow(alHead(c)), "progn") &&
		pairp(alTail(c)) &&
		alTruthy(xaAsmProperListP(c))) {
		return xaRefWrRecv(alHead(reverse(c)))
	} else {
		return c
	}
}

// One `let` binding `(nm init)` as a scope entry: an untyped binding whose initializer names a tracked binder of
// `oenv` (directly or through `progn`) inherits that binder's declared type, so `(let ((ys xs)) ...)` keeps the
// write check; every other entry goes through `xa-ref-wr-bnd`.
func xaRefWrLetBnd(b any, oenv any) any {
	init := func() any { if (pairp(b) && symbolp(alHead(b)) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) { return xaRefWrRecv(nth(1, b)) }; return nil }()
	ty := func() any { if (symbolp(init) && (!(init == nil))) { return xaSbGetVal(xaRefLow(init), oenv) }; return nil }()
	if ((ty == nil) || alEqual(ty, " ?sh")) {
		return xaRefWrBnd(b, true)
	} else {
		return alCons(alHead(b), ty)
	}
}

// Extends `env` with every binding of a parallel `let` list, initializers read in the outer scope `oenv`.
func xaRefWrEnvLets(env any, bs any, oenv any) any {
	if (pairp(bs) == nil) {
		return env
	} else {
		return xaRefWrEnvLets(xaRefWrEnvAdd(env, xaRefWrLetBnd(alHead(bs), oenv)), alTail(bs), oenv)
	}
}

// Extends the scope with every entry of a binding or parameter list.
func xaRefWrEnvAdds(env any, bs any, letP any) any {
	if (pairp(bs) == nil) {
		return env
	} else {
		return xaRefWrEnvAdds(xaRefWrEnvAdd(env, xaRefWrBnd(alHead(bs), letP)), alTail(bs), letP)
	}
}

// Shadows every variable a pattern (a `match`/`recv-match`/`if-match`/`when-match` pattern or loop spec) binds,
// handling `record` puns/sub-patterns and `(: pat T)` type patterns without shadowing default expressions or types.
func xaRefWrEnvShadow(stk any, env any) any {
	if (stk == nil) {
		return env
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		hn := func() any { if symbolp(alHead(p)) { return xaRefLow(alHead(p)) }; return "" }()
		if alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit")) {
			return xaRefWrEnvShadow(alTail(stk), env)
		} else if alEqual(hn, "record") {
			return xaRefWrEnvShadow(xaRefFvPushRecItems(alTail(p), alTail(stk)), env)
		} else if (alEqual(hn, ":") && alTruthy(xaAsmProperListP(p)) && alEqual(xaListLen(p), 3)) {
			return xaRefWrEnvShadow(alCons(nth(1, p), alTail(stk)), env)
		} else {
			return xaRefWrEnvShadow(alCons(alHead(p), alCons(alTail(p), alTail(stk))), env)
		}
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		return xaRefWrEnvShadow(alTail(stk), xaAvlPut(xaRefLow(alHead(stk)), " ?sh", env))
	} else {
		return xaRefWrEnvShadow(alTail(stk), env)
	}
}

// Plan items walking every element of `xs` as an expression under `env` (an improper tail stays verbatim).
func xaRefWrItems(xs any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), xs)})
	} else {
		return xaRefWrItems(alTail(xs), env, alCons([]any{alSym("e"), alHead(xs), env}, acc))
	}
}

// Plan items of a parallel `let` binding list: each initializer under the outer scope.
func xaRefWrLetItems(bs any, env any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else if (pairp(bs) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), bs)})
	} else if (pairp(alHead(bs)) &&
		alTruthy(xaAsmProperListP(alHead(bs))) &&
		alEqual(xaListLen(alHead(bs)), 2)) {
		return xaRefWrLetItems(
			alTail(bs),
			env,
			alCons([]any{
				alSym("s"),
				[]any{alCons(alSym("r"), alHead(alHead(bs))), []any{alSym("e"), nth(1, alHead(bs)), env}},
			}, acc),
		)
	} else {
		return xaRefWrLetItems(alTail(bs), env, alCons(alCons(alSym("r"), alHead(bs)), acc))
	}
}

// Plan items of a sequential `let*` binding list: each initializer under the scope its predecessors extend;
// returns `(items . body-env)`.
func xaRefWrLetstarItems(bs any, env any, acc any) any {
	if (bs == nil) {
		return alCons(reverse(acc), env)
	} else if (pairp(bs) == nil) {
		return alCons(xaRevPrepend(acc, []any{alCons(alSym("tail"), bs)}), env)
	} else if (pairp(alHead(bs)) &&
		alTruthy(xaAsmProperListP(alHead(bs))) &&
		alEqual(xaListLen(alHead(bs)), 2)) {
		return xaRefWrLetstarItems(
			alTail(bs),
			xaRefWrEnvAdd(env, xaRefWrLetBnd(alHead(bs), env)),
			alCons([]any{
				alSym("s"),
				[]any{alCons(alSym("r"), alHead(alHead(bs))), []any{alSym("e"), nth(1, alHead(bs)), env}},
			}, acc),
		)
	} else {
		return xaRefWrLetstarItems(
			alTail(bs),
			xaRefWrEnvAdd(env, xaRefWrBnd(alHead(bs), true)),
			alCons(alCons(alSym("r"), alHead(bs)), acc),
		)
	}
}

// Plan items of `match` / `case` / `recv-match` clauses: a `match`/`recv-match` pattern walks record default
// expressions under `env` and shadows its bound variables for the guard and body; `case` keys stay verbatim.
func xaRefWrClauseItems(cls any, env any, patP any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), cls)})
	} else if (pairp(alHead(cls)) && alTruthy(xaAsmProperListP(alHead(cls)))) {
		cenv := func() any { if alTruthy(patP) { return xaRefWrEnvShadow([]any{alHead(alHead(cls))}, env) }; return env }()
		hitem := func() any { if alTruthy(patP) { return []any{alSym("p"), alHead(alHead(cls)), env} }; return alCons(alSym("r"), alHead(alHead(cls))) }()
		return xaRefWrClauseItems(
			alTail(cls),
			env,
			patP,
			alCons([]any{alSym("s"), alCons(hitem, xaRefWrItems(alTail(alHead(cls)), cenv, nil))}, acc),
		)
	} else {
		return xaRefWrClauseItems(alTail(cls), env, patP, alCons(alCons(alSym("r"), alHead(cls)), acc))
	}
}

// Plan items of `cond` clauses: every element of a clause (test and body) is walked as an expression, but the
// clause list itself is never a call, so `(cond (vec-set xs 0 0) ...)` is not mistaken for a write.
func xaRefWrCondItems(cls any, env any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else if (pairp(cls) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), cls)})
	} else if pairp(alHead(cls)) {
		return xaRefWrCondItems(
			alTail(cls),
			env,
			alCons([]any{alSym("s"), xaRefWrItems(alHead(cls), env, nil)}, acc),
		)
	} else {
		return xaRefWrCondItems(alTail(cls), env, alCons(alCons(alSym("r"), alHead(cls)), acc))
	}
}

// Plan items of a `lambda`: parameters and an optional `-> T` stay verbatim, the body is walked under the
// parameters' scope (a typed refined-container parameter is tracked).
func xaRefWrLamItems(x any, env any) any {
	benv := xaRefWrEnvAdds(env, nth(1, x), nil)
	rest := alTail(alTail(x))
	arrow := (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(xaRefLow(alHead(rest)), "->") &&
		pairp(alTail(rest)))
	return alCons(alCons(alSym("r"), alHead(x)), alCons(alCons(alSym("r"), nth(1, x)), func() any { if alTruthy(arrow) { return alCons(alCons(alSym("r"), alHead(rest)), alCons(alCons(alSym("r"), nth(1, rest)), xaRefWrItems(alTail(alTail(rest)), benv, nil))) }; return xaRefWrItems(rest, benv, nil) }()))
}

// Plan of the binding forms (`let`, `let*`, `par-let`, `lambda`, `bind`, `mv-let`) for the write-check walk.
func xaRefWrPlanBind(x any, hs any, env any) any {
	if alEqual(hs, "lambda") {
		return xaRefWrLamItems(x, env)
	} else if alTruthy(xaStrIn(hs, "let", "par-let")) {
		return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("s"), xaRefWrLetItems(nth(1, x), env, nil)}, xaRefWrItems(alTail(alTail(x)), xaRefWrEnvLets(env, nth(1, x), env), nil)))
	} else if alEqual(hs, "let*") {
		r := xaRefWrLetstarItems(nth(1, x), env, nil)
		return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("s"), alHead(r)}, xaRefWrItems(alTail(alTail(x)), alTail(r), nil)))
	} else {
		return alCons(alCons(alSym("r"), alHead(x)), alCons(alCons(alSym("r"), nth(1, x)), alCons([]any{alSym("e"), nth(2, x), env}, xaRefWrItems(alTail(alTail(alTail(x))), xaRefWrEnvAdds(env, nth(1, x), nil), nil))))
	}
}

// Plan of `if-some` / `when-some` for the write-check walk: tracks typed refined-container bindings in the
// then-branch while keeping the else-branch under the outer scope `env`.
func xaRefWrPlanSome(x any, hs any, env any) any {
	bs0 := nth(1, x)
	rest := alTail(alTail(x))
	isIf := alEqual(hs, "if-some")
	thenEs := func() any { if alTruthy(isIf) { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
	elseEs := func() any { if (alTruthy(isIf) && pairp(rest)) { return alTail(rest) }; return nil }()
	if (pairp(bs0) &&
		symbolp(alHead(bs0)) &&
		alTruthy(xaAsmProperListP(bs0)) &&
		alEqual(xaListLen(bs0), 2)) {
		benv := xaRefWrEnvAdd(env, xaRefWrLetBnd(bs0, env))
		return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("s"), []any{alCons(alSym("r"), alHead(bs0)), []any{alSym("e"), nth(1, bs0), env}}}, xaAppendFast(xaRefWrItems(thenEs, benv, nil), xaRefWrItems(elseEs, env, nil))))
	} else if pairp(bs0) {
		r := xaRefWrLetstarItems(bs0, env, nil)
		return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("s"), alHead(r)}, xaAppendFast(xaRefWrItems(thenEs, alTail(r), nil), xaRefWrItems(elseEs, env, nil))))
	} else {
		return xaRefWrItems(x, env, nil)
	}
}

// Plan of `if-match` / `when-match` for the write-check walk: walks record pattern defaults and the scrutinee
// under `env`, shadows pattern binders in the then-branch, and keeps any else-branch under `env`.
func xaRefWrPlanIfm(x any, hs any, env any) any {
	pat := nth(1, x)
	scrut := nth(2, x)
	rest := alTail(alTail(alTail(x)))
	isIf := alEqual(hs, "if-match")
	penv := xaRefWrEnvShadow([]any{pat}, env)
	thenEs := func() any { if alTruthy(isIf) { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
	elseEs := func() any { if (alTruthy(isIf) && pairp(rest)) { return alTail(rest) }; return nil }()
	return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("p"), pat, env}, alCons([]any{alSym("e"), scrut, env}, xaAppendFast(xaRefWrItems(thenEs, penv, nil), xaRefWrItems(elseEs, env, nil)))))
}

// Plan items of one pair node: how each element is rebuilt (`r` verbatim, `e` walked under a scope, `p` pattern
// walked for record defaults, `s` a nested list of items, `tail` an improper tail). Quoted data is never walked.
func xaRefWrPlan(x any, env any) any {
	hs := func() any { if symbolp(alHead(x)) { return xaRefLow(alHead(x)) }; return "" }()
	if (xaAsmProperListP(x) == nil) {
		return xaRefWrItems(x, env, nil)
	} else if alTruthy(xaStrIn(hs, "quote", "quasiquote")) {
		return nil
	} else if (alTruthy(xaStrIn(hs, "let", "let*", "par-let", "lambda")) &&
		pairp(alTail(x)) &&
		pairp(alTail(alTail(x)))) {
		return xaRefWrPlanBind(x, hs, env)
	} else if (alTruthy(xaStrIn(hs, "bind", "mv-let")) && (xaListLen(x) >= 3)) {
		return xaRefWrPlanBind(x, hs, env)
	} else if (alTruthy(xaStrIn(hs, "if-some", "when-some")) && (xaListLen(x) >= 3)) {
		return xaRefWrPlanSome(x, hs, env)
	} else if (alTruthy(xaStrIn(hs, "if-match", "when-match")) && (xaListLen(x) >= 4)) {
		return xaRefWrPlanIfm(x, hs, env)
	} else if (alTruthy(xaStrIn(hs, "match", "case")) && pairp(alTail(x))) {
		return alCons(alCons(alSym("r"), alHead(x)), alCons([]any{alSym("e"), nth(1, x), env}, xaRefWrClauseItems(alTail(alTail(x)), env, alEqual(hs, "match"), nil)))
	} else if alEqual(hs, "recv-match") {
		return alCons(alCons(alSym("r"), alHead(x)), xaRefWrClauseItems(alTail(x), env, true, nil))
	} else if alEqual(hs, "cond") {
		return alCons(alCons(alSym("r"), alHead(x)), xaRefWrCondItems(alTail(x), env, nil))
	} else if (alTruthy(xaStrIn(hs, "for", "dolist", "dotimes", "do")) && pairp(alTail(x))) {
		benv := xaRefWrEnvShadow([]any{nth(1, x)}, env)
		return alCons(alCons(alSym("r"), alHead(x)), alCons(alCons(alSym("r"), nth(1, x)), xaRefWrItems(alTail(alTail(x)), benv, nil)))
	} else {
		return xaRefWrItems(x, env, nil)
	}
}

// Wraps a written element `expr` in the `__xa_contract_check` marker testing it against `etype` (lowered to an
// active check under `--check-contracts`, to `expr` itself otherwise); unchanged when `etype` is unrefined.
func xaRefWrWrap(expr any, etype any, cx any, hs any, nm any) any {
	p := func() any { if (etype == nil) { return nil }; return xaRefTypePred(etype, xaRefWrVar(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx)) }()
	if (p == nil) {
		return expr
	} else {
		return []any{
			alSym("__xa_contract_check"),
			expr,
			xaRefWrVar(),
			alTail(p),
			alCat("Contract violation: ", alCat(hs, alCat(" element written into ", alCat(alStr(nm), " failed refinement check")))),
		}
	}
}

// Rewrites one rebuilt write `(vec-set c i v)`, `(vec-push c v)`, `(vec-append c other)`, `(put c k v)`,
// `(map-put m k v)`, `(pvec-set c i v)`, `(pvec-push c v)` or `(map-merge m other)`, also called through
// `(funcall vec-set ...)`, whose container is a binder in scope with a refined-element container type, so the written
// key and element are checked; every other node is returned unchanged.
func xaRefWrFix(node any, env any, cx any) any {
	hs := func() any { if (pairp(node) && symbolp(alHead(node))) { return xaRefLow(alHead(node)) }; return "" }()
	if (alEqual(hs, "funcall") &&
		pairp(alTail(node)) &&
		symbolp(nth(1, node)) &&
		(!(nth(1, node) == nil)) &&
		(xaSbGetVal("funcall", env) == nil)) {
		return alCons(alHead(node), xaRefWrFixDirect(alTail(node), env, cx))
	} else {
		return xaRefWrFixDirect(node, env, cx)
	}
}

// Looks up the container parts `(kind key-type elem-type)` of receiver expression `c` in scope `env`, or nil.
func xaRefWrRecvParts(c any, hs any, env any, cx any) any {
	rc := xaRefWrRecv(c)
	ty := func() any { if (symbolp(rc) && (!(rc == nil)) && (xaSbGetVal(hs, env) == nil)) { return xaSbGetVal(xaRefLow(rc), env) }; return nil }()
	if ((ty == nil) || alEqual(ty, " ?sh")) {
		return nil
	} else {
		return alCons(rc, xaRefWrParts(ty, nth(0, cx), nth(1, cx)))
	}
}

// Rewrites a 2-container merge/append `(vec-append a b)` or `(map-merge a b)` checking whichever operand joins a
// refined binder of matching container kind `want` (`"vec"` or `"map"`).
func xaRefWrMergeFix(node any, hs any, want any, env any, cx any) any {
	a := nth(1, node)
	b := nth(2, node)
	pa := xaRefWrRecvParts(a, hs, env, cx)
	pb := xaRefWrRecvParts(b, hs, env, cx)
	aOk := ((!(pa == nil)) && (!(alTail(pa) == nil)) && alEqual(nth(0, alTail(pa)), want))
	bOk := ((!(pb == nil)) && (!(alTail(pb) == nil)) && alEqual(nth(0, alTail(pb)), want))
	if (alTruthy(aOk) && alTruthy(bOk)) {
		return []any{
			alHead(node),
			xaRefWrWrapAll(a, alTail(pb), cx, hs, alHead(pb)),
			xaRefWrWrapAll(b, alTail(pa), cx, hs, alHead(pa)),
		}
	} else if alTruthy(aOk) {
		return []any{alHead(node), a, xaRefWrWrapAll(b, alTail(pa), cx, hs, alHead(pa))}
	} else if alTruthy(bOk) {
		return []any{alHead(node), xaRefWrWrapAll(a, alTail(pb), cx, hs, alHead(pb)), b}
	} else {
		return node
	}
}

// `xa-ref-wr-fix` of a direct call node (also the callee-and-arguments tail of `(funcall vec-set ...)`): the
// container is a refined binder in scope, named directly or through `progn` (and an untyped `let` alias of one,
// see `xa-ref-wr-let-bnd`). `(map-merge a b)` and `(vec-append a b)` check entries joined into a refined binder.
func xaRefWrFixDirect(node any, env any, cx any) any {
	hs := func() any { if (pairp(node) && symbolp(alHead(node))) { return xaRefLow(alHead(node)) }; return "" }()
	n := func() any {
		if alTruthy(xaStrIn(
			hs,
			"vec-set",
			"vec-push",
			"vec-append",
			"put",
			"map-put",
			"pvec-set",
			"pvec-push",
			"map-merge",
		)) {
			return xaListLen(node)
		} else {
			return 0
		}
	}()
	if (alEqual(n, 3) && alEqual(hs, "vec-append")) {
		return xaRefWrMergeFix(node, hs, "vec", env, cx)
	} else if (alEqual(n, 3) && alEqual(hs, "map-merge")) {
		return xaRefWrMergeFix(node, hs, "map", env, cx)
	} else if (n <= 2) {
		return node
	} else {
		c := nth(1, node)
		rp := xaRefWrRecvParts(c, hs, env, cx)
		rc := func() any { if (rp == nil) { return nil }; return alHead(rp) }()
		parts := func() any { if (rp == nil) { return nil }; return alTail(rp) }()
		kind := func() any { if (parts == nil) { return "" }; return nth(0, parts) }()
		if (alEqual(n, 4) && alEqual(kind, "vec") && alTruthy(xaStrIn(hs, "vec-set", "put"))) {
			return []any{alHead(node), c, nth(2, node), xaRefWrWrap(nth(3, node), nth(2, parts), cx, hs, rc)}
		} else if (alEqual(n, 3) && alEqual(kind, "vec") && alEqual(hs, "vec-push")) {
			return []any{alHead(node), c, xaRefWrWrap(nth(2, node), nth(2, parts), cx, hs, rc)}
		} else if (alEqual(n, 4) && alEqual(kind, "map") && alTruthy(xaStrIn(hs, "put", "map-put"))) {
			return []any{
				alHead(node),
				c,
				xaRefWrWrap(nth(2, node), nth(1, parts), cx, hs, rc),
				xaRefWrWrap(nth(3, node), nth(2, parts), cx, hs, rc),
			}
		} else if (alEqual(n, 4) && alEqual(kind, "pvec") && alEqual(hs, "pvec-set")) {
			return []any{alHead(node), c, nth(2, node), xaRefWrWrap(nth(3, node), nth(2, parts), cx, hs, rc)}
		} else if (alEqual(n, 3) && alEqual(kind, "pvec") && alEqual(hs, "pvec-push")) {
			return []any{alHead(node), c, xaRefWrWrap(nth(2, node), nth(2, parts), cx, hs, rc)}
		} else {
			return node
		}
	}
}

// Wraps a whole merged-in map `expr` in a `__xa_contract_check` of the refined map's all-entries predicate.
func xaRefWrWrapAll(expr any, parts any, cx any, hs any, nm any) any {
	p := xaRefCtrPred(parts, xaRefWrVar(), nth(0, cx), nth(1, cx), nth(2, cx), nth(3, cx))
	if (p == nil) {
		return expr
	} else {
		return []any{
			alSym("__xa_contract_check"),
			expr,
			xaRefWrVar(),
			p,
			alCat("Contract violation: ", alCat(hs, alCat(" entries merged into ", alCat(alStr(nm), " failed refinement check")))),
		}
	}
}

// Starts walking expression `x` under scope `env`: a leaf or quoted datum is a finished value, a pair pushes a
// node frame `(n items acc env tail)` holding its rebuild plan.
func xaRefWrEval(x any, env any, cx any, kstk any) any {
	if (pairp(x) == nil) {
		return xaRefWrCont(x, cx, kstk)
	} else if (symbolp(alHead(x)) && alTruthy(xaStrIn(xaRefLow(alHead(x)), "quote", "quasiquote"))) {
		return xaRefWrCont(x, cx, kstk)
	} else {
		return xaRefWrStep(cx, alCons([]any{alSym("n"), xaRefWrPlan(x, env), nil, env, nil}, kstk))
	}
}

// Plan items walking sub-patterns of a compound pattern for nested record default expressions.
func xaRefWrPatItems(xs any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), xs)})
	} else {
		return xaRefWrPatItems(alTail(xs), env, alCons([]any{alSym("p"), alHead(xs), env}, acc))
	}
}

// Plan items walking `(record ...)` field items: default expressions (`n = 4`) are walked as code under `env`,
// nested sub-patterns (`n = 2` / `n = 3`) are walked as patterns, and keys/puns/`&open` stay verbatim.
func xaRefWrPatRecItems(its any, env any, acc any) any {
	if (its == nil) {
		return reverse(acc)
	} else if (pairp(its) == nil) {
		return xaRevPrepend(acc, []any{alCons(alSym("tail"), its)})
	} else if ((pairp(alHead(its)) == nil) || (xaAsmProperListP(alHead(its)) == nil)) {
		return xaRefWrPatRecItems(alTail(its), env, alCons(alCons(alSym("r"), alHead(its)), acc))
	} else {
		it := alHead(its)
		n := xaListLen(it)
		item := func() any {
			if alEqual(n, 4) {
				return []any{
					alSym("s"),
					[]any{
						alCons(alSym("r"), nth(0, it)),
						alCons(alSym("r"), nth(1, it)),
						alCons(alSym("r"), nth(2, it)),
						[]any{alSym("e"), nth(3, it), env},
					},
				}
			} else if alEqual(n, 3) {
				return []any{
					alSym("s"),
					[]any{
						alCons(alSym("r"), nth(0, it)),
						alCons(alSym("r"), nth(1, it)),
						[]any{alSym("p"), nth(2, it), env},
					},
				}
			} else if alEqual(n, 2) {
				return []any{alSym("s"), []any{alCons(alSym("r"), nth(0, it)), []any{alSym("p"), nth(1, it), env}}}
			} else {
				return alCons(alSym("r"), it)
			}
		}()
		return xaRefWrPatRecItems(alTail(its), env, alCons(item, acc))
	}
}

// Walks a pattern `p` for record default expressions under `env`, skipping patterns with no record/type slots.
func xaRefWrPat(p any, env any, cx any, kstk any) any {
	if ((pairp(p) == nil) || (xaMpatPslotsP(p) == nil)) {
		return xaRefWrCont(p, cx, kstk)
	} else {
		hn := xaMpatHn(p)
		if alEqual(hn, "record") {
			return xaRefWrStep(
				cx,
				alCons([]any{
					alSym("s"),
					alCons(alCons(alSym("r"), alHead(p)), xaRefWrPatRecItems(alTail(p), env, nil)),
					nil,
					nil,
					nil,
				}, kstk),
			)
		} else if (alEqual(hn, ":") && alTruthy(xaAsmProperListP(p)) && alEqual(xaListLen(p), 3)) {
			return xaRefWrStep(
				cx,
				alCons([]any{
					alSym("s"),
					[]any{
						alCons(alSym("r"), alHead(p)),
						[]any{alSym("p"), nth(1, p), env},
						alCons(alSym("r"), nth(2, p)),
					},
					nil,
					nil,
					nil,
				}, kstk),
			)
		} else {
			return xaRefWrStep(
				cx,
				alCons([]any{
					alSym("s"),
					alCons(alCons(alSym("r"), alHead(p)), xaRefWrPatItems(alTail(p), env, nil)),
					nil,
					nil,
					nil,
				}, kstk),
			)
		}
	}
}

// Advances the top frame by one plan item; a finished node frame is rebuilt and passed through
// `xa-ref-wr-fix`, a finished nested list frame is rebuilt as is.
func xaRefWrStep(cx any, kstk any) any {
	fr := alHead(kstk)
	items := nth(1, fr)
	acc := nth(2, fr)
	rem := alTail(kstk)
	if (items == nil) {
		v := xaRevPrepend(acc, nth(4, fr))
		return xaRefWrCont(
			func() any { if alEq(alHead(fr), alSym("n")) { return xaRefWrFix(v, nth(3, fr), cx) }; return v }(),
			cx,
			rem,
		)
	} else {
		it := alHead(items)
		nfr := []any{alHead(fr), alTail(items), acc, nth(3, fr), nth(4, fr)}
		if alEq(alHead(it), alSym("r")) {
			return xaRefWrStep(
				cx,
				alCons([]any{alHead(fr), alTail(items), alCons(alTail(it), acc), nth(3, fr), nth(4, fr)}, rem),
			)
		} else if alEq(alHead(it), alSym("tail")) {
			return xaRefWrStep(cx, alCons([]any{alHead(fr), alTail(items), acc, nth(3, fr), alTail(it)}, rem))
		} else if alEq(alHead(it), alSym("s")) {
			return xaRefWrStep(cx, alCons([]any{alSym("s"), nth(1, it), nil, nil, nil}, alCons(nfr, rem)))
		} else if alEq(alHead(it), alSym("p")) {
			return xaRefWrPat(nth(1, it), nth(2, it), cx, alCons(nfr, rem))
		} else {
			return xaRefWrEval(nth(1, it), nth(2, it), cx, alCons(nfr, rem))
		}
	}
}

// Hands a finished value to the frame below it (or returns it when the stack is empty).
func xaRefWrCont(v any, cx any, kstk any) any {
	if (kstk == nil) {
		return v
	} else {
		fr := alHead(kstk)
		return xaRefWrStep(
			cx,
			alCons([]any{alHead(fr), nth(1, fr), alCons(v, nth(2, fr)), nth(3, fr), nth(4, fr)}, alTail(kstk)),
		)
	}
}

// True when a definition's parameters declare a container type, the cheap gate for the write-check walk.
func xaRefWrAnyCtrP(ps any, rtab any, tnames any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		(!(xaRefWrParts(nth(1, alHead(ps)), rtab, tnames) == nil))) {
		return true
	} else {
		return xaRefWrAnyCtrP(alTail(ps), rtab, tnames)
	}
}

// True when a body mentions a lambda or typed binder that may declare a container (a cheap textual gate: any
// `lambda`, `let`, `let*`, `par-let`, `bind`, `mv-let`, `if-some` or `when-some` head outside quoted data).
func xaRefWrBindersP(stk any, n any) any {
	if ((stk == nil) || (n > 200000)) {
		return (n > 200000)
	} else if pairp(alHead(stk)) {
		x := alHead(stk)
		if (symbolp(alHead(x)) && alTruthy(xaStrIn(xaRefLow(alHead(x)), "quote", "quasiquote"))) {
			return xaRefWrBindersP(alTail(stk), (n + 1))
		} else if (symbolp(alHead(x)) &&
			alTruthy(xaStrIn(
				xaRefLow(alHead(x)),
				"lambda",
				"let",
				"let*",
				"par-let",
				"bind",
				"mv-let",
				"if-some",
				"when-some",
			))) {
			return true
		} else {
			return xaRefWrBindersP(alCons(alHead(x), alCons(alTail(x), alTail(stk))), (n + 1))
		}
	} else {
		return xaRefWrBindersP(alTail(stk), (n + 1))
	}
}

// Write-check walk of one definition body (a list of forms) under the scope of its raw parameter list `ps`.
func xaRefWrBody(body any, ps any, rtab any, tnames any, tpset any, ctx any) any {
	if ((xaRefWrAnyCtrP(ps, rtab, tnames) == nil) && (xaRefWrBindersP([]any{body}, 0) == nil)) {
		return body
	} else {
		return xaRefWrEval(body, xaRefWrEnvAdds(nil, ps, nil), []any{rtab, tnames, tpset, ctx}, nil)
	}
}

// Node budget of one serialized refinement mark, so a hostile interface record cannot make validation loop.
func xaRefMarkLim() any {
	return 4096
}

// True when the worklist `stk` holds no symbol in the reserved `__xa_` namespace and fits the node budget.
func xaRefMarkCleanP(stk any, n any) any {
	if (stk == nil) {
		return true
	} else if (n > xaRefMarkLim()) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaRefMarkCleanP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), (n + 1))
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xaRefPrefixP(xaRefLow(alHead(stk)), "__xa_"))) {
		return nil
	} else {
		return xaRefMarkCleanP(alTail(stk), (n + 1))
	}
}

// Fails closed on a malformed refinement mark of foreign alias `nm`.
func xaRefMarkErr(nm any) any {
	panic(alCat("Type error: malformed refinement predicate in __xa_type_meta record for ", nm))
}

// Validates one serialized chain level `(binder pred ...)` of foreign alias `nm` exactly as a local refined alias
// is validated (binder shape, predicate grammar, free variables, and the frontend's internal-op scan).
func xaRefChkLevel(lv any, nm any) any {
	if (alAnd(
		pairp(lv),
		func() any {
			return alAnd(
				xaAsmProperListP(lv),
				func() any {
					return alAnd(
						(xaListLen(lv) >= 2),
						func() any {
							return alAnd(xaRefBinderSymP(alHead(lv)), func() any { return xaRefPredsShapeP(alTail(lv)) })
						},
					)
				},
			)
		},
	) == nil) {
		return xaRefMarkErr(nm)
	} else {
		_fv := xaRefFvChkPreds(alTail(lv), alHead(lv), alCat("type ", nm), nil)
		_fe := xaFeScanFormsOpts(alTail(lv), nil)
		return true
	}
}

// Validates every chain level of a `(refine lv ...)` mark.
func xaRefChkLevels(lvs any, nm any) any {
	if (lvs == nil) {
		return true
	} else if (pairp(lvs) == nil) {
		return xaRefMarkErr(nm)
	} else {
		_l := xaRefChkLevel(alHead(lvs), nm)
		return xaRefChkLevels(alTail(lvs), nm)
	}
}

// Validates slot 5 of a foreign `__xa_type_meta`: `(refine lv ...)` (a refined alias with its base-first chain
// levels) or `(ctr T)` (a container alias whose raw target carries element refinements); returns the mark.
func xaRefChkMark(nm any, mark any) any {
	if (alAnd(
		pairp(mark),
		func() any {
			return alAnd(
				xaAsmProperListP(mark),
				func() any {
					return alAnd(pairp(alTail(mark)), func() any { return xaRefMarkCleanP([]any{mark}, 0) })
				},
			)
		},
	) == nil) {
		return xaRefMarkErr(nm)
	} else if (symbolp(alHead(mark)) && alEqual(xaRefLow(alHead(mark)), "refine")) {
		_c := xaRefChkLevels(alTail(mark), nm)
		return mark
	} else if (symbolp(alHead(mark)) &&
		alEqual(xaRefLow(alHead(mark)), "ctr") &&
		(alTail(alTail(mark)) == nil) &&
		alTruthy(xaRefMarkTopTypeP(nth(1, mark)))) {
		_t := xaRefChkTypeMark([]any{nth(1, mark)}, nm, 0)
		return mark
	} else {
		return xaRefMarkErr(nm)
	}
}

// True for the top of a `(ctr T)` mark: a non-borrow container, a nullable `(? container)` or `(? Name)`, or a record form.
func xaRefMarkTopTypeP(x any) any {
	uw := xaRefUnwrapOpt(x, 0)
	t0 := alHead(uw)
	return alAnd(
		(xaBorTypeP(t0) == nil),
		func() any {
			return alOr(
				xaRecTypeP(t0),
				func() any {
					return (((alTail(uw) > 0) && symbolp(t0) && (!(t0 == nil)) && (!(alEq(t0, true)))) ||
						((!(xaRefCtrParts(t0, nil) == nil)) && (!(alEqual(alHead(xaRefCtrParts(t0, nil)), "uniq")))))
				},
			)
		},
	)
}

// Validates every type node of a `(ctr T)` mark: names, length indices, containers (never unique or borrow), `(? T)`,
// record forms and inline refinement specs, each spec's predicates checked like a `(refine ...)` level.
func xaRefChkTypeMark(stk any, nm any, n any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (n > xaRefMarkLim()) {
			return xaRefMarkErr(nm)
		} else if alTruthy(xaBorTypeP(x)) {
			return xaRefMarkErr(nm)
		} else if (symbolp(x) || alTruthy(xaRefLenIdxP(x))) {
			return xaRefChkTypeMark(rem, nm, (n + 1))
		} else if (alAnd(pairp(x), func() any { return xaAsmProperListP(x) }) == nil) {
			return xaRefMarkErr(nm)
		} else if (!(xaRefCtrParts(x, nil) == nil)) {
			if alEqual(alHead(xaRefCtrParts(x, nil)), "uniq") {
				return xaRefMarkErr(nm)
			} else {
				return xaRefChkTypeMark(xaAppendFast(alTail(x), rem), nm, (n + 1))
			}
		} else if (alEqual(xaListLen(x), 2) && alTruthy(xaRecSymIsP(alHead(x), "?"))) {
			return xaRefChkTypeMark(alCons(nth(1, x), rem), nm, (n + 1))
		} else if alTruthy(xaRecTypeP(x)) {
			return xaRefChkTypeMark(xaRecRefScanItems(alTail(x), rem), nm, (n + 1))
		} else if alEqual(xaRefSpecKind(x, nil, nil), 2) {
			_l := xaRefChkLevel(alCons(nth(1, x), alTail(alTail(x))), nm)
			return xaRefChkTypeMark(alCons(alHead(x), rem), nm, (n + 1))
		} else {
			return xaRefMarkErr(nm)
		}
	}
}

// Shallow shape of a slot-5 refinement mark, the interface-reader check (`xa-ta-valid-meta-p`); the full
// validation runs when a unit's refinement pass seeds itself from the record (`xa-ref-chk-mark`).
func xaRefMarkShapeP(mark any) any {
	return alAnd(
		pairp(mark),
		func() any {
			return alAnd(
				xaAsmProperListP(mark),
				func() any {
					return alAnd(
						symbolp(alHead(mark)),
						func() any {
							return alAnd(
								pairp(alTail(mark)),
								func() any {
									return xaStrIn(xaRefLow(alHead(mark)), "refine", "ctr")
								},
							)
						},
					)
				},
			)
		},
	)
}

// Raw foreign alias tables `(alias-table . container-table)` read from the sibling interface metas `ifm`: every
// `__xa_type_meta` maps to `(own-levels . target)` (own levels from a validated `(refine ...)` mark, else nil), and a
// validated `(ctr T)` mark maps the alias to its raw container target.
func xaRefForeignRaw(ifm any, at any, ct any) any {
	if (pairp(ifm) == nil) {
		return alCons(at, ct)
	} else {
		m := alHead(ifm)
		if (pairp(m) &&
			symbolp(alHead(m)) &&
			alEqual(xaRefLow(alHead(m)), "__xa_type_meta") &&
			alTruthy(xaAsmProperListP(m)) &&
			(xaListLen(m) >= 5) &&
			stringp(nth(1, m))) {
			nm := stringDowncase(nth(1, m))
			mark := func() any { if (alEqual(xaListLen(m), 6) && pairp(nth(5, m))) { return xaRefChkMark(nm, nth(5, m)) }; return nil }()
			refp := ((!(mark == nil)) && alEqual(xaRefLow(alHead(mark)), "refine"))
			at1 := xaAvlPut(
				nm,
				alCons(func() any { if alTruthy(refp) { return alTail(mark) }; return nil }(), nth(4, m)),
				at,
			)
			ctgt := func() any {
				if alTruthy(refp) {
					return nil
				} else if (!(mark == nil)) {
					return nth(1, mark)
				} else {
					return xaRefPlainCtrTarget(nth(4, m))
				}
			}()
			return xaRefForeignRaw(
				alTail(ifm),
				at1,
				func() any { if (ctgt == nil) { return ct }; return xaAvlPut(nm, ctgt, ct) }(),
			)
		} else {
			return xaRefForeignRaw(alTail(ifm), at, ct)
		}
	}
}

// Container-alias table target an UNMARKED foreign alias contributes: its target when it is an alias name, a
// nullable, container or record form carrying no inline refinement spec (an interface written before a sibling's
// refined element alias was known keeps that name, so the importer still resolves it); else nil.
func xaRefPlainCtrTarget(tgt any) any {
	if (symbolp(tgt) && (!(tgt == nil)) && (!(alEq(tgt, true)))) {
		return tgt
	} else if ((xaRefMarkTopTypeP(tgt) == nil) ||
		alTruthy(xaRefCtrScanP(tgt)) ||
		alTruthy(xaRecRefScanP(tgt))) {
		return nil
	} else if (xaRefMarkCleanP([]any{tgt}, 0) == nil) {
		return nil
	} else {
		return tgt
	}
}

// Base-first refinement levels of foreign alias `nm`: its own serialized levels after those of the foreign alias
// its target names, followed through plain and refined foreign aliases alike (an interface written before its
// siblings were known keeps a chained base unexpanded); a cycle stops the walk for the alias validator to reject.
func xaRefForeignResolve(nm any, at any, seen any, acc any) any {
	e := xaSbGetVal(nm, at)
	if ((e == nil) || (!(xaSbHasP(nm, seen) == nil))) {
		return acc
	} else {
		acc1 := xaAppendFast(alHead(e), acc)
		tg := alTail(e)
		if (symbolp(tg) && (!(tg == nil))) {
			return xaRefForeignResolve(xaRefLow(tg), at, xaAvlPut(nm, true, seen), acc1)
		} else {
			return acc1
		}
	}
}

// Resolved foreign levels table over every name of the raw alias table, keeping the refined ones.
func xaRefForeignLevels(names any, at any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		lvs := xaRefForeignResolve(alHead(names), at, nil, nil)
		return xaRefForeignLevels(
			alTail(names),
			at,
			func() any { if (lvs == nil) { return acc }; return xaAvlPut(alHead(names), lvs, acc) }(),
		)
	}
}

// Foreign refinement tables `(levels-table . container-table)` seeded from the sibling interface metas `ifm`,
// validating every serialized mark; nil tables when no sibling publishes a refinement.
func xaRefForeignTabs(ifm any, lt any, ct any) any {
	raw := xaRefForeignRaw(ifm, nil, ct)
	at := alHead(raw)
	return alCons(func() any { if (at == nil) { return lt }; return xaRefForeignLevels(xaAvlKeysStk([]any{at}, nil), at, lt) }(), alTail(raw))
}

// Type names (with arities) the sibling metas `ifm` declare, so the pass reads a foreign `Score` as a whole-program
// compile would: unseen, `(struct Wrap (x Score))` was spliced as two bare fields ("make-wrap expects 2 arguments").
func xaRefForeignTnames(ifm any, acc any) any {
	if (pairp(ifm) == nil) {
		return acc
	} else {
		m := alHead(ifm)
		hd := func() any { if (pairp(m) && symbolp(alHead(m)) && pairp(alTail(m)) && stringp(nth(1, m))) { return xaRefLow(alHead(m)) }; return "" }()
		ar := func() any {
			if alTruthy(xaStrIn(hd, "__xa_type_meta", "__xa_newtype_meta")) {
				return xaNthSafe(2, m)
			} else if alTruthy(xaStrIn(hd, "__xa_struct_meta", "__xa_data_meta")) {
				if numberp(xaNthSafe(4, m)) {
					return nth(4, m)
				} else {
					return 0
				}
			} else {
				return nil
			}
		}()
		return xaRefForeignTnames(
			alTail(ifm),
			func() any { if numberp(ar) { return xaAvlPut(stringDowncase(nth(1, m)), ar, acc) }; return acc }(),
		)
	}
}

// Copies every foreign alias's levels into the resolved table unless the unit resolved that name itself.
func xaRefAddForeign(names any, lt any, rtab any) any {
	if (names == nil) {
		return rtab
	} else {
		return xaRefAddForeign(
			alTail(names),
			lt,
			func() any { if (xaSbHasP(alHead(names), rtab) == nil) { return xaAvlPut(alHead(names), xaSbGetVal(alHead(names), lt), rtab) }; return rtab }(),
		)
	}
}

// Foreign container-alias table entries (every non-record target of the foreign table `ct`).
func xaRefForeignCtrAliases(ct any, tnames any) any {
	return xaRefForeignSplit(xaAvlKeysStk([]any{ct}, nil), ct, nil, tnames, nil)
}

// Record alias table seeded with the record-form targets of the foreign table `ct`.
func xaRefForeignRecAliases(ct any, ratab any) any {
	return xaRefForeignSplit(xaAvlKeysStk([]any{ct}, nil), ct, true, nil, ratab)
}

// Worker of the two foreign splits: copies the record-form targets when `rec-p`, every other accepted target
// otherwise, keeping an entry the unit already declares.
func xaRefForeignSplit(names any, ct any, recP any, tnames any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		tg := xaSbGetVal(alHead(names), ct)
		isrec := xaRecTypeP(tg)
		take := alAnd(
			(xaSbHasP(alHead(names), acc) == nil),
			func() any {
				return func() any { if alTruthy(recP) { return isrec }; return alAnd((isrec == nil), func() any { return xaRefTaliasTargetP(tg, tnames) }) }()
			},
		)
		return xaRefForeignSplit(
			alTail(names),
			ct,
			recP,
			tnames,
			func() any { if alTruthy(take) { return xaAvlPut(alHead(names), tg, acc) }; return acc }(),
		)
	}
}

// Builds `(rtab tnames rtabl tnr raw)` for a unit seeded with the foreign tables `ft`: local refined aliases (a local
// alias whose chain reaches a foreign refined alias inherits its levels) and foreign refined aliases, their predicates'
// `lambda`s and typed binders lowered (`xa-ref-lower-lams`), record aliases, and local plus foreign container aliases.
// The alias audits run first: a refined alias's predicate may name no refined, record or container alias
// (`xa-ref-chk-no-self`; `(let (((v Evens) ...)) t)` there was never lowered, so a `let` or `lambda` binder typed with
// such an alias dropped the container check), a record alias's field specs no record alias and no container alias that
// reaches one (`xa-ref-chk-rec-self`), a container alias's element specs neither (`xa-ref-chk-ctr-self`), and record
// alias declarations and exported aliases take the hygiene, type-parameter and private-helper checks. Those bans layer
// the lowering: refined aliases first, then container alias targets over them (`xa-ref-lower-ctab`), then record alias
// field specs over both (`xa-ref-lower-ratab`), so `rtabl`, `rtab` with the lowered container and record tables, holds
// every nested refined `let`, `bind` and `lambda` already lowered for the lambda pass, which never walks the checks it
// synthesizes. `tnr` is the type names carrying the raw record and container alias tables for the use-site hygiene walk
// (`xa-ref-hy-push-recal`), and `raw` the table with every predicate as written, which the unit's interface marks
// publish (`xa-ref-export-marks`). `ftn` seeds the type names with the sibling units' (`xa-ref-foreign-tnames`).
func xaRefBuildTabs(forms any, ft any, ftn any) any {
	tnames := xaRefCollectVars(forms, xaRefCollectTnames(forms, ftn))
	col := xaRefCollectRefs(forms, tnames, nil, nil, nil)
	lt := alHead(ft)
	tab := func() any { if (lt == nil) { return nth(0, col) }; return xaAvlPut(" ?foreign", lt, nth(0, col)) }()
	rtab00 := xaRefResolveAll(nth(2, col), tab, nth(1, col), nil)
	rtab0 := func() any { if (lt == nil) { return rtab00 }; return xaRefAddForeign(xaAvlKeysStk([]any{lt}, nil), lt, rtab00) }()
	ratab := xaRefForeignRecAliases(alTail(ft), xaRecCollectAliases(forms, nil))
	ctab0 := xaRefCollectCtrAliases(forms, tnames, xaRefForeignCtrAliases(alTail(ft), tnames))
	cks := xaAvlKeysStk([]any{ctab0}, nil)
	ctab := func() any { if (ctab0 == nil) { return nil }; return xaRefCtrPrune(cks, ctab0, ratab, tnames, nil) }()
	rset := xaRefRecAliasSet(forms, xaAvlKeysStk([]any{ratab}, nil))
	_self := xaRefChkNoSelf(
		nth(2, col),
		rtab0,
		xaStrListToAvl(cks, xaStrListToAvl(xaAvlKeysStk([]any{rset}, nil), rtab0)),
	)
	_rself := xaRefChkRecSelf(forms, xaRefCtrRecSet(cks, ctab0, rset, ratab, tnames), tnames)
	_cself := xaRefChkCtrSelf(forms, ctab0, xaStrListToAvl(cks, rset), tnames)
	rtab1 := xaRefLowerLams(xaAppendFast(nth(2, col), xaAvlKeysStk([]any{lt}, nil)), rtab0, tnames, rtab0)
	ctabl := func() any { if (ctab == nil) { return nil }; return xaRefLowerCtab(xaAvlKeysStk([]any{ctab}, nil), ctab, rtab1, tnames, nil) }()
	rtab2 := func() any { if (ratab == nil) { return rtab1 }; return xaAvlPut(" ?recalias", ratab, rtab1) }()
	rtab := func() any { if (ctab == nil) { return rtab2 }; return xaAvlPut(" ?ctralias", ctab, rtab2) }()
	raw2 := func() any { if (ratab == nil) { return rtab0 }; return xaAvlPut(" ?recalias", ratab, rtab0) }()
	raw := func() any { if (ctab == nil) { return raw2 }; return xaAvlPut(" ?ctralias", ctab, raw2) }()
	tnr0 := func() any { if (ratab == nil) { return tnames }; return xaAvlPut(" ?recalias", ratab, tnames) }()
	tnr := func() any { if (ctab == nil) { return tnr0 }; return xaAvlPut(" ?ctralias", ctab, tnr0) }()
	_rcyc := xaRefChkRecCycles(forms, ratab, ctab0, tnames)
	_tfv := xaRefFvChkTypeForms(forms, tnames)
	_dec := xaRefChkRecDecls(forms, rtab, tnames)
	_exp := xaRefChkExported(forms, nth(2, col), rtab, tnames)
	rtabc := func() any { if (ctabl == nil) { return rtab1 }; return xaAvlPut(" ?ctralias", ctabl, rtab1) }()
	rtabl0 := func() any { if (ctabl == nil) { return rtab }; return xaAvlPut(" ?ctralias", ctabl, rtab) }()
	rtabl := func() any {
		if (ratab == nil) {
			return rtabl0
		} else {
			return xaAvlPut(
				" ?recalias",
				xaRefLowerRatab(xaAvlKeysStk([]any{ratab}, nil), ratab, rtabc, tnames, nil),
				rtabl0,
			)
		}
	}()
	return []any{rtab, tnames, rtabl, tnr, raw}
}

// The container alias table with every target's inline element specs lowered by the lambda pass under `rtab1`, the
// lowered refined aliases (`xa-ref-lower-rec`), as `xa-ref-lower-ratab` lowers a record alias's field specs: a `let` or
// `lambda` binder typed `(type Vs (vec (i64 p (let (((z Even) p)) t))))` got an element check whose `z` binder was never
// lowered, so `Even` was silently dropped. Those specs name no container or record alias (`xa-ref-chk-ctr-self`).
func xaRefLowerCtab(ks any, ctab any, rtab1 any, tnames any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaRefLowerCtab(
			alTail(ks),
			ctab,
			rtab1,
			tnames,
			xaAvlPut(alHead(ks), xaRefLowerRec(xaSbGetVal(alHead(ks), ctab), rtab1, tnames, nil), acc),
		)
	}
}

// `rset` with every container alias of `ks` (keys of `ctab`) added whose expansion reaches a record alias
// (`xa-ref-ctr-reaches-p`): its use expands that record's field contracts, so a record alias's field spec may not name it
// (`xa-ref-chk-rec-self`) any more than the record alias itself, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
func xaRefCtrRecSet(ks any, ctab any, rset any, ratab any, tnames any) any {
	if (ks == nil) {
		return rset
	} else if alTruthy(xaRefCtrReachesP([]any{xaSbGetVal(alHead(ks), ctab)}, ctab, ratab, tnames, nil, 0)) {
		return xaRefCtrRecSet(alTail(ks), ctab, xaAvlPut(alHead(ks), true, rset), ratab, tnames)
	} else {
		return xaRefCtrRecSet(alTail(ks), ctab, rset, ratab, tnames)
	}
}

// True when a type on the worklist names a record (a record alias name or application, `xa-rec-refine-target`),
// directly or through `(? ...)`, container key and element types, inline record field types and container alias names,
// each alias followed once (at most 4096 steps).
func xaRefCtrReachesP(stk any, ctab any, ratab any, tnames any, seen any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return nil
	} else {
		u := alHead(xaRefUnwrapOpt(alHead(stk), 0))
		nm := func() any { if (symbolp(u) && (!(u == nil))) { return xaRefLow(u) }; return "" }()
		ct := func() any { if (alEqual(nm, "") || (!(xaSbHasP(nm, seen) == nil))) { return nil }; return xaSbGetVal(nm, ctab) }()
		if ((xaRecTypeP(u) == nil) && (!(xaRecRefineTarget(u, ratab) == nil))) {
			return true
		} else if (!(ct == nil)) {
			return xaRefCtrReachesP(
				alCons(ct, alTail(stk)),
				ctab,
				ratab,
				tnames,
				xaAvlPut(nm, true, seen),
				(n + 1),
			)
		} else {
			return xaRefCtrReachesP(
				xaAppendFast(xaRefTypeKids(u, tnames), alTail(stk)),
				ctab,
				ratab,
				tnames,
				seen,
				(n + 1),
			)
		}
	}
}

// Rejects a container alias whose inline element specs (through `(? ...)`, nested containers and inline records) name a
// container or record alias (`ban`), itself included: the element specs are lowered once, over the refined aliases only
// (`xa-ref-lower-ctab`), so a nested alias check there would go unlowered or re-enter the alias, as `(type Vs (vec (i64
// p (let (((w Vs) (vec p))) t))))` does. A refined alias stays nameable, as in a record alias's field spec.
func xaRefChkCtrSelf(forms any, ctab any, ban any, tn any) any {
	if ((forms == nil) || (ctab == nil)) {
		return true
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(xaRefLow2(alHead(alHead(forms))), "type") &&
		alTruthy(xaAsmProperListP(alHead(forms))) &&
		alEqual(xaListLen(alHead(forms)), 3) &&
		symbolp(nth(1, alHead(forms))) &&
		pairp(nth(2, alHead(forms))) &&
		(!(xaSbHasP(xaRefLow2(nth(1, alHead(forms))), ctab) == nil))) {
		hit := xaRefRecSelfHit(xaRefSpecLeaves([]any{nth(2, alHead(forms))}, tn, nil), ban, tn, nil)
		if (hit == nil) {
			return xaRefChkCtrSelf(alTail(forms), ctab, ban, tn)
		} else {
			panic(alCat("Type error: refinement predicate of ", alCat(xaRefLow(nth(1, alHead(forms))), alCat(" may not name the refined type alias ", hit))))
		}
	} else {
		return xaRefChkCtrSelf(alTail(forms), ctab, ban, tn)
	}
}

// Runs the free-variable check over the inline refinement specs nested inside every compound `(type Name T)` target
// (container elements, `(? ...)`, record fields): an alias is expanded at every use site, so such a predicate may
// name only its own binder and functions, exactly like a top-level refined alias.
func xaRefFvChkTypeForms(forms any, tnames any) any {
	if (forms == nil) {
		return true
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(xaRefLow(alHead(alHead(forms))), "type") &&
		alTruthy(xaAsmProperListP(alHead(forms))) &&
		alEqual(xaListLen(alHead(forms)), 3) &&
		pairp(nth(2, alHead(forms))) &&
		(!(alEqual(xaRefSpecKind(nth(2, alHead(forms)), tnames, nil), 2)))) {
		_c := xaRefFvChkType(
			[]any{nth(2, alHead(forms))},
			tnames,
			alCat("type ", alStr(nth(1, alHead(forms)))),
			0,
		)
		return xaRefFvChkTypeForms(alTail(forms), tnames)
	} else {
		return xaRefFvChkTypeForms(alTail(forms), tnames)
	}
}

// Worklist worker of `xa-ref-fv-chk-type-forms` over one target's type nodes, bounded by a node budget.
func xaRefFvChkType(stk any, tnames any, ctx any, n any) any {
	if ((stk == nil) || (n > 4096)) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (alAnd(pairp(x), func() any { return xaAsmProperListP(x) }) == nil) {
			return xaRefFvChkType(rem, tnames, ctx, (n + 1))
		} else if (!(xaRefCtrParts(x, tnames) == nil)) {
			return xaRefFvChkType(xaAppendFast(alTail(x), rem), tnames, ctx, (n + 1))
		} else if (alEqual(xaListLen(x), 2) && alTruthy(xaRecSymIsP(alHead(x), "?"))) {
			return xaRefFvChkType(alCons(nth(1, x), rem), tnames, ctx, (n + 1))
		} else if alTruthy(xaRecTypeP(x)) {
			return xaRefFvChkType(xaRecRefScanItems(alTail(x), rem), tnames, ctx, (n + 1))
		} else if alEqual(xaRefSpecKind(x, tnames, nil), 2) {
			_f := xaRefFvChkPreds(alTail(alTail(x)), nth(1, x), ctx, tnames)
			return xaRefFvChkType(rem, tnames, ctx, (n + 1))
		} else {
			return xaRefFvChkType(rem, tnames, ctx, (n + 1))
		}
	}
}

// Slot-5 mark the unit publishes for its own alias `nm`: `(refine lv ...)` when it resolves to refinement levels
// (refined, chained, or a plain alias of a refined one), `(ctr T)` with `T` the raw container (or `(? container)`)
// a container-alias chain ends at, or the raw record form of a record alias, when it carries a refinement; else nil.
func xaRefOwnMark(nm any, rtab any, tnames any) any {
	lvs := xaSbGetVal(nm, rtab)
	ctgt := xaSbGetVal(nm, xaSbGetVal(" ?ctralias", rtab))
	cfin := func() any { if (ctgt == nil) { return nil }; return xaRefCtrFinalForm(ctgt, rtab) }()
	rtgt := xaRecRefineTarget(alSym(nm), xaSbGetVal(" ?recalias", rtab))
	if (!(lvs == nil)) {
		return alCons(alSym("refine"), lvs)
	} else if ((!(cfin == nil)) &&
		(!(alEqual(alHead(xaRefCtrParts(alHead(xaRefUnwrapOpt(cfin, 0)), tnames)), "uniq"))) &&
		(!(xaRefTypePred(cfin, alSym("__xa_re"), rtab, tnames, nil, alCat("type ", nm)) == nil))) {
		return []any{alSym("ctr"), cfin}
	} else if ((!(rtgt == nil)) &&
		(!(xaRecRefinePred(
			rtgt,
			alSym("__xa_re"),
			rtab,
			tnames,
			nil,
			alCat("type ", nm),
			xaSbGetVal(" ?recalias", rtab),
		) == nil))) {
		return []any{alSym("ctr"), rtgt}
	} else {
		return nil
	}
}

// Raw form a container-alias chain ends at, keeping one `(? ...)` wrapper when any link is nullable: the container
// form, `(? container)` or `(? Name)` (a nullable refined alias) a `(ctr T)` mark publishes, or nil otherwise.
func xaRefCtrFinalForm(tgt any, rtab any) any {
	fin := xaRefCtabFinal(tgt, rtab, 0)
	opt := xaRefCtabOptP(tgt, rtab, 0)
	if (alTruthy(opt) && symbolp(fin) && (!(fin == nil))) {
		return []any{alSym("?"), fin}
	} else if (xaRefCtrParts(fin, nil) == nil) {
		return nil
	} else if alTruthy(opt) {
		return []any{alSym("?"), fin}
	} else {
		return fin
	}
}

// True when some link of a container-alias chain from `t0` is a nullable `(? ...)`.
func xaRefCtabOptP(t0 any, rtab any, n any) any {
	if (n > 32) {
		return nil
	} else if (alTail(xaRefUnwrapOpt(t0, 0)) > 0) {
		return true
	} else if (symbolp(t0) && (!(t0 == nil))) {
		tgt := xaSbGetVal(xaRefLow(t0), xaSbGetVal(" ?ctralias", rtab))
		if (tgt == nil) {
			return nil
		} else {
			return xaRefCtabOptP(tgt, rtab, (n + 1))
		}
	} else {
		return nil
	}
}

// Marks of the unit's own `(type Name ...)` aliases as a table name -> mark, read from the RAW forms (the
// desugaring rewrites refined aliases into plain ones) under the foreign tables of `ifm`.
func xaRefExportMarks(forms0 any, ifm any) any {
	ft := xaRefForeignTabs(ifm, nil, nil)
	if ((alHead(ft) == nil) &&
		(alTail(ft) == nil) &&
		(xaRefNeedsTopP(forms0) == nil) &&
		(xaRefCollectCtrAliases(forms0, nil, nil) == nil)) {
		return nil
	} else {
		bt := xaRefBuildTabs(forms0, ft, xaRefForeignTnames(ifm, nil))
		return xaRefExportLoop(forms0, nth(4, bt), nth(1, bt), nil)
	}
}

// Worker of `xa-ref-export-marks`.
func xaRefExportLoop(forms any, rtab any, tnames any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(xaRefLow(alHead(f)), "type") &&
			alTruthy(xaAsmProperListP(f)) &&
			alEqual(xaListLen(f), 3)) {
			nm := stringDowncase(nth(0, xaParseTypeHdr(nth(1, f), "Type error")))
			mk := xaRefOwnMark(nm, rtab, tnames)
			return xaRefExportLoop(
				alTail(forms),
				rtab,
				tnames,
				func() any { if (mk == nil) { return acc }; return xaAvlPut(nm, mk, acc) }(),
			)
		} else {
			return xaRefExportLoop(alTail(forms), rtab, tnames, acc)
		}
	}
}

