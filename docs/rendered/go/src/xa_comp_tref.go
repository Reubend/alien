// [Alien pure view (go) | 149 fns, 0 structs | 0 effectful]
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

// Tests whether a lowercase effect token is the explicit empty effect set, which the effect normal form drops.
func xaTrefPureTokP(e any) any {
	return alEqual(e, "!pure")
}

// Lowercase name (without `!`) of a symbol that is a valid effect variable, the def-header classifier's rule:
// not `!pure`, `!unique`, a capability or an FBIP base; nil for anything else.
func xaTrefEvarName(x any) any {
	if (symbolp(x) && (!(x == nil))) {
		raw := alStr(x)
		if ((alLen(raw) < 2) || (alEqual(alAt(raw, 0), 33) == nil) || (stringFind(raw, "/", 0) >= 0)) {
			return nil
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			if (alEqual(low, "pure") ||
				alEqual(low, "unique") ||
				alTruthy(xaCapNameValidP(low)) ||
				alTruthy(xaTypeFbipBaseP(low))) {
				return nil
			} else {
				return low
			}
		}
	} else {
		return nil
	}
}

// Tests whether a datum is an effect token symbol: a capability, `!pure` or an effect variable (never an FBIP base).
func xaTrefEfftokP(x any) any {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(!(xaEffTokenName(x) == nil)) &&
		(alEqual(stringDowncase(alStr(x)), "!unique") == nil))
}

// Tests whether every element of a proper list is an effect token or a nested effect list.
func xaTrefEfflistP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if alTruthy(xaTrefEfftokP(alHead(xs))) {
		return xaTrefEfflistP(alTail(xs))
	} else if (pairp(alHead(xs)) && alTruthy(xaTrefEfflistP1(alHead(xs)))) {
		return xaTrefEfflistP(alTail(xs))
	} else {
		return nil
	}
}

// Indirection keeping `xa-tref-efflist-p` free of non-tail direct self-recursion.
func xaTrefEfflistP1(xs any) any {
	return xaTrefEfflistP(xs)
}

// Tests whether a datum is an effect argument of an impl head or a constraint: an effect token, or a non-empty
// list of them (`(!io !fs)`). A type target never qualifies (uniqueness-annotated types are not effect tokens).
func xaTrefEffargP(x any) any {
	if symbolp(x) {
		return xaTrefEfftokP(x)
	} else if pairp(x) {
		return alAnd(xaAsmProperListP(x), func() any { return xaTrefEfflistP(x) })
	} else {
		return nil
	}
}

// Splits trailing effect arguments off an application's argument list, returning `(types . effect-args)`.
func xaTrefSplitArgs(xs any) any {
	return xaTrefSplitArgsLoop(reverse(xs), nil)
}

// Walk of `xa-tref-split-args` over the reversed list, collecting effect arguments from the end.
func xaTrefSplitArgsLoop(rxs any, effs any) any {
	if (pairp(rxs) && alTruthy(xaTrefEffargP(alHead(rxs)))) {
		return xaTrefSplitArgsLoop(alTail(rxs), alCons(alHead(rxs), effs))
	} else {
		return alCons(reverse(rxs), effs)
	}
}

// Tests whether string `a` sorts strictly before string `b` by byte value.
func xaTrefStrLt(a any, b any) any {
	return xaTrefStrLtLoop(a, b, 0, alLen(a), alLen(b))
}

// Byte walk of `xa-tref-str-lt`.
func xaTrefStrLtLoop(a any, b any, i any, na any, nb any) any {
	if (i >= nb) {
		return nil
	} else if (i >= na) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xaTrefStrLtLoop(a, b, (i + 1), na, nb)
	}
}

// Inserts one string into a sorted, duplicate-free list.
func xaTrefIns(s any, xs any, acc any) any {
	if (xs == nil) {
		return xaObjWasmBs(acc, []any{s})
	} else if alEqual(s, alHead(xs)) {
		return xaObjWasmBs(acc, xs)
	} else if alTruthy(xaTrefStrLt(s, alHead(xs))) {
		return xaObjWasmBs(acc, alCons(s, xs))
	} else {
		return xaTrefIns(s, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Normal form of a raw effect clause under the substitution `sigma` (an AVL from `"!e"` to a normal-form set):
// symbols, strings and nested lists are flattened, each variable in `sigma` replaced by its (already normal) set,
// which is never substituted again, `!pure` dropped, duplicates removed and the result sorted. A variable `sigma`
// does not bind stays as its own `"!e"` atom.
func xaTrefNorm(raw any, sigma any) any {
	return xaTrefNormLoop([]any{raw}, sigma, nil)
}

// Explicit-stack walk of `xa-tref-norm`.
func xaTrefNormLoop(stk any, sigma any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrefNormLoop(rem, sigma, acc)
		} else if pairp(x) {
			return xaTrefNormLoop(alCons(alHead(x), alCons(alTail(x), rem)), sigma, acc)
		} else if (symbolp(x) || stringp(x)) {
			s := stringDowncase(alStr(x))
			h := func() any { if (sigma == nil) { return nil }; return xaAvlGet(s, sigma) }()
			if alTruthy(xaTrefPureTokP(s)) {
				return xaTrefNormLoop(rem, sigma, acc)
			} else if (!(h == nil)) {
				return xaTrefNormLoop(rem, sigma, xaTrefUnion(alTail(h), acc))
			} else {
				return xaTrefNormLoop(rem, sigma, xaTrefIns(s, acc, nil))
			}
		} else {
			return xaTrefNormLoop(rem, sigma, acc)
		}
	}
}

// Union of two normal-form sets.
func xaTrefUnion(as any, bs any) any {
	if (as == nil) {
		return bs
	} else {
		return xaTrefUnion(alTail(as), xaTrefIns(alHead(as), bs, nil))
	}
}

// Tests whether two normal-form sets are equal.
func xaTrefSetEqP(as any, bs any) any {
	return alEqual(formatSexp(as), formatSexp(bs))
}

// Display text of a normal-form set for diagnostics: `!pure`, `!fs` or `(!fs !io)`.
func xaTrefShow(set any) any {
	if (set == nil) {
		return "!pure"
	} else if (alTail(set) == nil) {
		return alHead(set)
	} else {
		return alCat("(", alCat(xaTrmpJoin(set, " ", ""), ")"))
	}
}

// Tests whether a normal-form set satisfies a required set under a variance: subset (covariant), superset
// (contravariant) or equality (invariant).
func xaTrefVarOkP(var_ any, eff any, req any) any {
	if alEqual(var_, "co") {
		return xaTrEffSubsetP(eff, req)
	} else if alEqual(var_, "contra") {
		return xaTrEffSubsetP(req, eff)
	} else {
		return xaTrefSetEqP(eff, req)
	}
}

// Diagnostic word of a variance string.
func xaTrefVarWord(var_ any) any {
	if alEqual(var_, "co") {
		return "covariant"
	} else if alEqual(var_, "contra") {
		return "contravariant"
	} else {
		return "invariant"
	}
}

// Effect parameters of a trait header `(T a ... !e ...)` as lowercase `"!e"` strings, validated: an effect
// parameter carries no constraints, is a valid effect variable name and is declared once.
func xaTrefHdrEps(xs any, disp any, seen any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if (pairp(alHead(xs)) && alTruthy(xaSymBangP(alHead(alHead(xs))))) {
		panic(alCat("Trait error: effect parameter ", alCat(alStr(alHead(alHead(xs))), alCat(" of trait ", alCat(disp, " cannot carry trait constraints")))))
	} else if (xaSymBangP(alHead(xs)) == nil) {
		return xaTrefHdrEps(alTail(xs), disp, seen, acc)
	} else {
		nm := xaTrefEvarName(alHead(xs))
		s := stringDowncase(alStr(alHead(xs)))
		if (nm == nil) {
			panic(alCat("Trait error: invalid effect parameter ", alCat(alStr(alHead(xs)), alCat(" in the header of trait ", disp))))
		} else if alTruthy(xaSbHasP(s, seen)) {
			panic(alCat("Trait error: trait ", alCat(disp, alCat(" declares effect parameter ", alCat(alStr(alHead(xs)), " twice")))))
		} else {
			return xaTrefHdrEps(alTail(xs), disp, xaAvlPut(s, true, seen), alCons(s, acc))
		}
	}
}

// The header of a trait with its effect parameters removed (the type parameter part `xa-trmp-chk-tparams` reads).
func xaTrefHdrTypes(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if alTruthy(xaSymBangP(alHead(xs))) {
		return xaTrefHdrTypes(alTail(xs), acc)
	} else if (pairp(alHead(xs)) && alTruthy(xaSymBangP(alHead(alHead(xs))))) {
		return xaTrefHdrTypes(alTail(xs), acc)
	} else {
		return xaTrefHdrTypes(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Effect parameters `("!e" ...)` of a trait header read from the form alone (declaration-only: Pass A validates
// them with `xa-tref-hdr-eps`), so a unit's interface instantiates them without the trait record.
func xaTrefHdrEvars(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrefEvarName(alHead(xs))) {
		return xaTrefHdrEvars(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else {
		return xaTrefHdrEvars(alTail(xs), acc)
	}
}

// Tests whether a normalized effect name is acceptable in a method clause: a capability, `!pure` or a declared
// effect parameter of the trait.
func xaTrefEffOkP(e any, eps any) any {
	return alOr(
		xaTrefPureTokP(e),
		func() any {
			return alOr(
				xaStrInListP(e, eps),
				func() any {
					return alAnd(
						(alLen(e) > 1),
						func() any {
							return alAnd(alEqual(alAt(e, 0), 33), func() any { return xaCapNameValidP(alSub(e, 1, alLen(e))) })
						},
					)
				},
			)
		},
	)
}

// Rule 2: every entry of a method effect clause is a capability, `!pure` or a declared effect parameter.
func xaTrefChkClause(effs any, eps any, mdisp any, tdisp any) any {
	if (pairp(effs) == nil) {
		return true
	} else if alTruthy(xaTrefEffOkP(alHead(effs), eps)) {
		return xaTrefChkClause(alTail(effs), eps, mdisp, tdisp)
	} else {
		panic(alCat("Trait error: undeclared effect variable ", alCat(alHead(effs), alCat(" in method ", alCat(mdisp, alCat(" of trait ", tdisp))))))
	}
}

// Rule 3 companion: every effect variable written inside a method signature type (a `fn` effect slot) is a
// declared effect parameter of the trait.
func xaTrefChkSigVars(stk any, eps any, mdisp any, tdisp any) any {
	if (stk == nil) {
		return true
	} else if pairp(alHead(stk)) {
		return xaTrefChkSigVars(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			eps,
			mdisp,
			tdisp,
		)
	} else if (alTruthy(xaTrefEvarName(alHead(stk))) &&
		(xaStrInListP(stringDowncase(alStr(alHead(stk))), eps) == nil)) {
		panic(alCat("Trait error: undeclared effect variable ", alCat(stringDowncase(alStr(alHead(stk))), alCat(" in method ", alCat(mdisp, alCat(" of trait ", tdisp))))))
	} else {
		return xaTrefChkSigVars(alTail(stk), eps, mdisp, tdisp)
	}
}

// Polarity walk of rule 5 over `((type . polarity) ...)`: an effect parameter in a `fn` effect slot or a method
// clause is recorded at the current polarity, a `fn` parameter flips it. Returns the AVL `"!e|+"` / `"!e|-"`.
func xaTrefOccLoop(stk any, eps any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		ty := alHead(alHead(stk))
		pol := alTail(alHead(stk))
		rem := alTail(stk)
		if (ty == nil) {
			return xaTrefOccLoop(rem, eps, acc)
		} else if (symbolp(ty) || stringp(ty)) {
			s := stringDowncase(alStr(ty))
			return xaTrefOccLoop(
				rem,
				eps,
				func() any { if alTruthy(xaStrInListP(s, eps)) { return xaAvlPut(alCat(s, func() any { if alTruthy(pol) { return "|+" }; return "|-" }()), true, acc) }; return acc }(),
			)
		} else if (pairp(ty) &&
			symbolp(alHead(ty)) &&
			alEqual(stringDowncase(alStr(alHead(ty))), "fn") &&
			pairp(alTail(ty))) {
			return xaTrefOccLoop(xaTrefOccFn(ty, pol, rem), eps, acc)
		} else if (pairp(ty) &&
			(alTruthy(xaTrefCovHeadP(alHead(ty))) ||
				alTruthy(xaTrefStrsP(ty)) ||
				alTruthy(xaTrefEfflistP(ty)))) {
			return xaTrefOccLoop(xaFfiPushEnvExprs(ty, pol, rem), eps, acc)
		} else if pairp(ty) {
			return xaTrefOccLoop(
				xaFfiPushEnvExprs(alTail(ty), pol, xaFfiPushEnvExprs(alTail(ty), (!alTruthy(pol)), rem)),
				eps,
				acc,
			)
		} else {
			return xaTrefOccLoop(rem, eps, acc)
		}
	}
}

// Tests whether a list holds only strings (a parsed method effect clause).
func xaTrefStrsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && stringp(alHead(xs))) {
		return xaTrefStrsP(alTail(xs))
	} else {
		return nil
	}
}

// Tests whether a type constructor head is a builtin container whose element types are read only (covariant
// positions). Every other applied type, a user struct or data type or a dyn nominal whose own effect parameters
// may be contravariant, counts its arguments at both polarities, so an effect parameter there is invariant.
func xaTrefCovHeadP(h any) any {
	return alAnd(
		symbolp(h),
		func() any {
			return alAnd(
				(!(h == nil)),
				func() any {
					return xaStrIn(
						stringDowncase(alStr(h)),
						"list",
						"vec",
						"pvec",
						"?",
						"or",
						"tuple",
						"values",
						"map",
						"record",
						"future",
					)
				},
			)
		},
	)
}

// Pushes the parts of a `(fn (A ...) R [E])` type: arguments at the flipped polarity, result and effect slot at
// the current one.
func xaTrefOccFn(ty any, pol any, rem any) any {
	args := nth(1, ty)
	tail := alTail(alTail(ty))
	return xaFfiPushEnvExprs(
		func() any { if alTruthy(xaAsmProperListP(args)) { return args }; return []any{args} }(),
		(!alTruthy(pol)),
		xaFfiPushEnvExprs(tail, pol, rem),
	)
}

// Seeds the polarity walk with each method: its clause and result positive, its parameters negative.
func xaTrefOccSeed(recs any, acc any) any {
	if (recs == nil) {
		return acc
	} else {
		r := alHead(recs)
		return xaTrefOccSeed(
			alTail(recs),
			alCons(alCons(nth(4, r), true), alCons(alCons(nth(3, r), true), xaFfiPushEnvExprs(xaTrmpPairTys(nth(2, r), nil), nil, acc))),
		)
	}
}

// Variance strings of each effect parameter from the polarity table, failing on a parameter no method uses.
func xaTrefVariances(eps any, occ any, tdisp any, acc any) any {
	if (eps == nil) {
		return reverse(acc)
	} else {
		e := alHead(eps)
		p := xaSbHasP(alCat(e, "|+"), occ)
		n := xaSbHasP(alCat(e, "|-"), occ)
		if ((p == nil) && (n == nil)) {
			panic(alCat("Trait error: effect parameter ", alCat(e, alCat(" of trait ", alCat(tdisp, " is not used by any method")))))
		} else {
			return xaTrefVariances(
				alTail(eps),
				occ,
				tdisp,
				alCons(func() any {
					if (alTruthy(p) && alTruthy(n)) {
						return "inv"
					} else if alTruthy(p) {
						return "co"
					} else {
						return "contra"
					}
				}(), acc),
			)
		}
	}
}

// Rules 2 to 5 over the parsed method records of one trait: validates every clause and signature effect variable
// and returns the record slot `(eps variances)`, or nil for a trait without effect parameters.
func xaTrefChkTrait(recs any, eps any, tdisp any) any {
	_c := xaTrefChkRecs(recs, eps, tdisp)
	if (eps == nil) {
		return nil
	} else {
		return []any{eps, xaTrefVariances(eps, xaTrefOccLoop(xaTrefOccSeed(recs, nil), eps, nil), tdisp, nil)}
	}
}

// Clause and signature checks of every method record.
func xaTrefChkRecs(recs any, eps any, tdisp any) any {
	if (recs == nil) {
		return true
	} else {
		r := alHead(recs)
		_c := xaTrefChkClause(nth(4, r), eps, nth(1, r), tdisp)
		_s := xaTrefChkSigVars([]any{xaTrmpPairTys(nth(2, r), nil), nth(3, r)}, eps, nth(1, r), tdisp)
		return xaTrefChkRecs(alTail(recs), eps, tdisp)
	}
}

// Effect slot `(eps variances)` of a trait record, or nil.
func xaTrefTrecEff(trec any) any {
	return xaNthSafe(8, trec)
}

// Effect parameters `("!e" ...)` of a trait record.
func xaTrefTrecEps(trec any) any {
	s := xaTrefTrecEff(trec)
	if pairp(s) {
		return alHead(s)
	} else {
		return nil
	}
}

// Variances of a trait record's effect parameters, in header order.
func xaTrefTrecVars(trec any) any {
	s := xaTrefTrecEff(trec)
	if pairp(s) {
		return nth(1, s)
	} else {
		return nil
	}
}

// A Wave-T15 trait record extended with its effect slot (slot 7 keeps the seeded defaulted list or nil).
func xaTrefTrecWithEff(rec any, eff any) any {
	if (eff == nil) {
		return rec
	} else {
		return xaAppendFast(
			rec,
			func() any { if alEqual(xaListLen(rec), 7) { return []any{nil, eff} }; return []any{eff} }(),
		)
	}
}

// Substitutes the effect variables of `sigma` (an AVL `"!e"` -> normal-form set) inside a type or body: a bare
// variable becomes its rendered set, an effect list mentioning one is re-normalized; quoted data is left alone.
func xaTrefSubst(x any, sigma any) any {
	if (sigma == nil) {
		return x
	} else if (x == nil) {
		return x
	} else if symbolp(x) {
		h := xaAvlGet(stringDowncase(alStr(x)), sigma)
		if (alTruthy(h) && alTruthy(xaSymBangP(x))) {
			return xaTrStubCaps(alTail(h))
		} else {
			return x
		}
	} else if pairp(x) {
		if (symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "quote")) {
			return x
		} else if (alTruthy(xaAsmProperListP(x)) &&
			alTruthy(xaTrefEfflistP(x)) &&
			alTruthy(xaTrefMentionsP(x, sigma))) {
			return xaTrStubCaps(xaTrefNorm(x, sigma))
		} else if (symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "lambda")) {
			return xaTrefDropPureClause(xaTrefSubstElems(x, sigma, nil), nil)
		} else {
			return xaTrefSubstElems(x, sigma, nil)
		}
	} else {
		return x
	}
}

// Substitutes inside each element of a list (an improper tail is kept as written), so only a whole list in an
// element position is ever read as an effect list, never the tail of an enclosing one.
func xaTrefSubstElems(xs any, sigma any, acc any) any {
	if pairp(xs) {
		return xaTrefSubstElems(alTail(xs), sigma, alCons(xaTrefSubst1(alHead(xs), sigma), acc))
	} else {
		return xaObjWasmBs(acc, xs)
	}
}

// Tests whether a datum is the `!pure` symbol, which a definition or lambda clause may not spell out.
func xaTrefPureSymP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), "!pure"))
}

// Removes a `!pure` clause written right after `-> R` in a lambda form (left there by substituting a pure set).
func xaTrefDropPureClause(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return xaObjWasmBs(acc, xs)
	} else if (symbolp(alHead(xs)) &&
		alEqual(alStr(alHead(xs)), "->") &&
		pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		alTruthy(xaTrefPureSymP(nth(2, xs)))) {
		return xaObjWasmBs(acc, alCons(alHead(xs), alCons(nth(1, xs), alTail(alTail(alTail(xs))))))
	} else {
		return xaTrefDropPureClause(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Indirection keeping `xa-tref-subst` free of non-tail direct self-recursion.
func xaTrefSubst1(x any, sigma any) any {
	return xaTrefSubst(x, sigma)
}

// Tests whether a flat or nested effect list names a variable bound by `sigma`.
func xaTrefMentionsP(x any, sigma any) any {
	if (x == nil) {
		return nil
	} else if pairp(x) {
		return alOr(
			xaTrefMentionsP1(alHead(x), sigma),
			func() any {
				return xaTrefMentionsP1(alTail(x), sigma)
			},
		)
	} else if symbolp(x) {
		return (!(xaAvlGet(stringDowncase(alStr(x)), sigma) == nil))
	} else {
		return nil
	}
}

// Indirection keeping `xa-tref-mentions-p` free of non-tail direct self-recursion.
func xaTrefMentionsP1(x any, sigma any) any {
	return xaTrefMentionsP(x, sigma)
}

// Substitutes `sigma` in the declared types of a parsed parameter list `((name . type) ...)`.
func xaTrefSubstPs(ps any, sigma any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrefSubstPs(
			alTail(ps),
			sigma,
			alCons(alCons(alHead(alHead(ps)), xaTrefSubst(alTail(alHead(ps)), sigma)), acc),
		)
	}
}

// Replaces element `i` of a list.
func xaTrefPutNth(xs any, i any, v any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if alEqual(i, 0) {
		return xaObjWasmBs(acc, alCons(v, alTail(xs)))
	} else {
		return xaTrefPutNth(alTail(xs), (i - 1), v, alCons(alHead(xs), acc))
	}
}

// Trait method records instantiated at one impl's effect substitution (rules 8 and 15): parameter and result
// types, the effect clause (in normal form) and a default body all see `sigma`.
func xaTrefSigmaRecs(recs any, sigma any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		r2 := xaTrefPutNth(r, 2, xaTrefSubstPs(nth(2, r), sigma, nil), nil)
		r3 := xaTrefPutNth(r2, 3, xaTrefSubst(nth(3, r), sigma), nil)
		r4 := xaTrefPutNth(r3, 4, xaTrefNorm(nth(4, r), sigma), nil)
		r7 := func() any { if (xaNthSafe(7, r) == nil) { return r4 }; return xaTrefPutNth(r4, 7, xaTrefSubst(nth(7, r), sigma), nil) }()
		return xaTrefSigmaRecs(alTail(recs), sigma, alCons(r7, acc))
	}
}

// A `def` tail `(params [-> R] [clause] body ...)` instantiated at `sigma` as `xa-tref-sigma-recs` instantiates a
// method record: parameter and result types substituted, the clause in normal form (a pure one dropped, as a `def`
// may not spell `!pure`) and the body kept as written. A nil `sigma` keeps the tail unchanged.
func xaTrefSigTail(tl any, sigma any) any {
	if ((sigma == nil) || (pairp(tl) == nil)) {
		return tl
	} else {
		sig := xaSplitDefunSig(alTail(tl))
		set := func() any { if alTruthy(nth(2, sig)) { return xaTrefNorm(nth(3, sig), sigma) }; return nil }()
		rest := func() any { if (set == nil) { return nth(4, sig) }; return alCons(xaTrStubCaps(set), nth(4, sig)) }()
		return alCons(xaTrefSubst(alHead(tl), sigma), func() any { if alTruthy(alHead(sig)) { return alCons(alSym("->"), alCons(xaTrefSubst(nth(1, sig), sigma), rest)) }; return rest }())
	}
}

// Builds the substitution AVL from parallel lists of effect parameter names and normal-form sets.
func xaTrefMkSigma(eps any, sets any, acc any) any {
	if (eps == nil) {
		return acc
	} else {
		return xaTrefMkSigma(
			alTail(eps),
			func() any { if pairp(sets) { return alTail(sets) }; return nil }(),
			xaAvlPut(alHead(eps), func() any { if pairp(sets) { return alHead(sets) }; return nil }(), acc),
		)
	}
}

// The trait application of an impl form exactly as written (effect arguments included).
func xaTrefImplRawHdr(f any) any {
	if alTruthy(xaTrmpPimplFormP(f)) {
		return nth(2, f)
	} else if pairp(alTail(f)) {
		return nth(1, f)
	} else {
		return nil
	}
}

// Strips trailing effect arguments from a trait application `(Trait T ... E ...)`.
func xaTrefStripApp(h any) any {
	if (pairp(h) && pairp(alTail(h))) {
		return alCons(alHead(h), alHead(xaTrefSplitArgs(alTail(h))))
	} else {
		return h
	}
}

// Trailing effect arguments of an impl form's trait application.
func xaTrefImplEffargs(f any) any {
	h := xaTrefImplRawHdr(f)
	if (pairp(h) && pairp(alTail(h))) {
		return alTail(xaTrefSplitArgs(alTail(h)))
	} else {
		return nil
	}
}

// Tests whether a datum is the `:where` keyword.
func xaTrefWhereKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":where"))
}

// Splits a parameterized impl's parameter list into `(type-params effect-params where-constraints)`, the effect
// parameters as validated lowercase `"!e"` strings.
func xaTrefPimplSplit(xs any, tdisp any, tps any, eps any, seen any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(tps), reverse(eps), nil}
	} else if alTruthy(xaTrefWhereKwP(alHead(xs))) {
		return []any{reverse(tps), reverse(eps), alTail(xs)}
	} else if alTruthy(xaSymBangP(alHead(xs))) {
		nm := xaTrefEvarName(alHead(xs))
		s := stringDowncase(alStr(alHead(xs)))
		if ((nm == nil) || alTruthy(xaSbHasP(s, seen))) {
			panic(alCat("Impl error: invalid effect parameter ", alCat(alStr(alHead(xs)), alCat(" of impl of trait ", tdisp))))
		} else {
			return xaTrefPimplSplit(alTail(xs), tdisp, tps, alCons(s, eps), xaAvlPut(s, true, seen))
		}
	} else {
		return xaTrefPimplSplit(alTail(xs), tdisp, alCons(alHead(xs), tps), eps, seen)
	}
}

// Normal form of one effect argument, every variable it names checked against the declared effect parameters
// `ieps` (a concrete impl declares none, so any variable fails with the rule 7 message).
func xaTrefEffargSet(a any, ieps any, tdisp any, tydisp any, pimpl any) any {
	set := xaTrefNorm(a, nil)
	return xaTrefChkSetVars(set, set, ieps, tdisp, tydisp, pimpl)
}

// Variable check of `xa-tref-effarg-set`, returning the set.
func xaTrefChkSetVars(xs any, set any, ieps any, tdisp any, tydisp any, pimpl any) any {
	if (xs == nil) {
		return set
	} else if (alTruthy(xaTrefEffOkP(alHead(xs), nil)) || alTruthy(xaStrInListP(alHead(xs), ieps))) {
		return xaTrefChkSetVars(alTail(xs), set, ieps, tdisp, tydisp, pimpl)
	} else if (pimpl == nil) {
		panic(alCat("Impl error: concrete impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" cannot use effect variable ", alHead(xs)))))))
	} else {
		panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" uses undeclared effect variable ", alHead(xs)))))))
	}
}

// Normal-form sets of a list of effect arguments.
func xaTrefEffargSets(as any, ieps any, tdisp any, tydisp any, pimpl any, acc any) any {
	if (pairp(as) == nil) {
		return reverse(acc)
	} else {
		return xaTrefEffargSets(
			alTail(as),
			ieps,
			tdisp,
			tydisp,
			pimpl,
			alCons(xaTrefEffargSet(alHead(as), ieps, tdisp, tydisp, pimpl), acc),
		)
	}
}

// Pads a list of sets with pure sets up to length n.
func xaTrefPad(sets any, n any, acc any) any {
	if (n <= 0) {
		return reverse(acc)
	} else if pairp(sets) {
		return xaTrefPad(alTail(sets), (n - 1), alCons(alHead(sets), acc))
	} else {
		return xaTrefPad(nil, (n - 1), alCons(nil, acc))
	}
}

// Parses the `:where` effect constraints of a parameterized impl or a generic header into
// `((trait-low (type ...) (set ...)) ...)`; equality constraints are skipped and every variable a set names
// must be one of `ieps`.
func xaTrefWcons(cs any, ieps any, ctxname any, ctx any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else if ((pairp(alHead(cs)) == nil) ||
		alTruthy(xaTrmpEqConP(alHead(cs))) ||
		(symbolp(alHead(alHead(cs))) == nil)) {
		return xaTrefWcons(alTail(cs), ieps, ctxname, ctx, acc)
	} else {
		c := alHead(cs)
		tlow := stringDowncase(alStr(alHead(c)))
		sp := xaTrefSplitArgs(alTail(c))
		trec := xaTrmpTrec(tlow, ctx)
		n := xaListLen(xaTrefTrecEps(trec))
		_n := func() any { if (xaListLen(alTail(sp)) > n) { return func() any { panic(alCat("Type error: constraint ", alCat(formatSexp(c), alCat(" in ", alCat(ctxname, alCat(" gives more effect arguments than trait ", alCat(alStr(alHead(c)), " declares"))))))) }() }; return true }()
		sets := xaTrefPad(xaTrefWcSets(alTail(sp), ieps, c, ctxname, nil), n, nil)
		return xaTrefWcons(alTail(cs), ieps, ctxname, ctx, alCons([]any{tlow, alHead(sp), sets}, acc))
	}
}

// Normal-form effect arguments of one constraint, variables checked against `ieps`.
func xaTrefWcSets(as any, ieps any, c any, ctxname any, acc any) any {
	if (pairp(as) == nil) {
		return reverse(acc)
	} else {
		set := xaTrefNorm(alHead(as), nil)
		bad := xaTrefFirstUndeclared(set, ieps)
		if alTruthy(bad) {
			panic(alCat("Type error: undeclared effect variable ", alCat(bad, alCat(" in constraint ", alCat(formatSexp(c), alCat(" of ", ctxname))))))
		} else {
			return xaTrefWcSets(alTail(as), ieps, c, ctxname, alCons(set, acc))
		}
	}
}

// First entry of a set that is neither a capability nor one of `ieps`, or nil.
func xaTrefFirstUndeclared(set any, ieps any) any {
	if (set == nil) {
		return nil
	} else if (alTruthy(xaTrefEffOkP(alHead(set), nil)) || alTruthy(xaStrInListP(alHead(set), ieps))) {
		return xaTrefFirstUndeclared(alTail(set), ieps)
	} else {
		return alHead(set)
	}
}

// Tests whether an effect parameter occurs in the effect position of a parsed constraint list.
func xaTrefDeterminedP(e any, wcons any) any {
	if (wcons == nil) {
		return nil
	} else if alTruthy(xaTrefInSetsP(e, nth(2, alHead(wcons)))) {
		return true
	} else {
		return xaTrefDeterminedP(e, alTail(wcons))
	}
}

// Tests whether a name occurs in any set of a list.
func xaTrefInSetsP(e any, sets any) any {
	if (sets == nil) {
		return nil
	} else if alTruthy(xaStrInListP(e, alHead(sets))) {
		return true
	} else {
		return xaTrefInSetsP(e, alTail(sets))
	}
}

// Rule 9: every effect parameter of a parameterized impl is determined by one of its `:where` constraints.
func xaTrefChkDetermined(ieps any, wcons any, tdisp any) any {
	if (ieps == nil) {
		return true
	} else if alTruthy(xaTrefDeterminedP(alHead(ieps), wcons)) {
		return xaTrefChkDetermined(alTail(ieps), wcons, tdisp)
	} else {
		panic(alCat("Impl error: effect parameter ", alCat(alHead(ieps), alCat(" of impl of trait ", alCat(tdisp, " is not determined by a :where constraint")))))
	}
}

// Rule 10: a constraint shorthand `(a Trait)` naming an effect-parameterized trait is rejected.
func xaTrefChkShorthand(cps any, ctxname any, ctx any) any {
	if (cps == nil) {
		return true
	} else {
		_c := xaTrefChkShort1(alHead(alHead(cps)), alTail(alHead(cps)), ctxname, ctx)
		return xaTrefChkShorthand(alTail(cps), ctxname, ctx)
	}
}

// Checks the traits of one shorthand-constrained parameter.
func xaTrefChkShort1(v any, ts any, ctxname any, ctx any) any {
	if (ts == nil) {
		return true
	} else if pairp(xaTrefTrecEps(xaTrmpTrec(stringDowncase(alStr(alHead(ts))), ctx))) {
		tn := alStr(alHead(ts))
		panic(alCat("Type error: constraint (", alCat(v, alCat(" ", alCat(tn, alCat(") in ", alCat(ctxname, alCat(" must give the effect arguments of trait ", alCat(tn, alCat("; write :where (", alCat(tn, alCat(" ", alCat(v, " !e)")))))))))))))
	} else {
		return xaTrefChkShort1(v, alTail(ts), ctxname, ctx)
	}
}

// Adds the traits of every unary `:where` constraint `(Trait v)` to the matching impl variable's bound list, so
// instance selection checks them like shorthand bounds.
func xaTrefMergeIvars(ivars any, wcons any, acc any) any {
	if (ivars == nil) {
		return reverse(acc)
	} else {
		v := alHead(ivars)
		return xaTrefMergeIvars(
			alTail(ivars),
			wcons,
			alCons(alCons(alHead(v), xaAppendFast(alTail(v), xaTrefUnaryTraits(alHead(v), wcons, nil))), acc),
		)
	}
}

// Trait names of the unary constraints naming one variable.
func xaTrefUnaryTraits(v any, wcons any, acc any) any {
	if (wcons == nil) {
		return reverse(acc)
	} else if ((alTail(nth(1, alHead(wcons))) == nil) &&
		symbolp(alHead(nth(1, alHead(wcons)))) &&
		alEqual(stringDowncase(alStr(alHead(nth(1, alHead(wcons))))), v)) {
		return xaTrefUnaryTraits(v, alTail(wcons), alCons(alHead(alHead(wcons)), acc))
	} else {
		return xaTrefUnaryTraits(v, alTail(wcons), acc)
	}
}

// Effect analysis of one impl: validates its effect arguments, effect parameters and `:where` constraints and
// returns `(sigma sets ieps wcons)`, `sigma` binding the trait's effect parameters to the impl's arguments.
func xaTrefImplEff(f any, trec any, tdisp any, tydisp any, pimpl any, ieps any, wcs any, ctx any) any {
	teps := xaTrefTrecEps(trec)
	eargs := xaTrefImplEffargs(f)
	_k := func() any { if (xaListLen(eargs) > xaListLen(teps)) { return func() any { panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" gives ", alCat(alStr(xaListLen(eargs)), alCat(" effect arguments, but the trait declares ", alCat(alStr(xaListLen(teps)), " effect parameters"))))))))) }() }; return true }()
	sets := xaTrefPad(xaTrefEffargSets(eargs, ieps, tdisp, tydisp, pimpl, nil), xaListLen(teps), nil)
	wcons := xaTrefWcons(wcs, ieps, alCat("impl of trait ", tdisp), ctx, nil)
	_d := xaTrefChkDetermined(ieps, wcons, tdisp)
	return []any{xaTrefMkSigma(teps, sets, nil), sets, ieps, wcons}
}

// Header symbols a parameterized impl's templates take: its type parameters (shorthand bounds kept), its effect
// parameters and its `:where` tail, so Pass B checks the constraints like any constrained generic.
func xaTrefPimplHps(hps any, ieps any, wcs any) any {
	return xaAppendFast(
		hps,
		xaAppendFast(
			xaMacStrsToSyms(ieps, nil),
			func() any { if pairp(wcs) { return alCons(alSym(":where"), wcs) }; return nil }(),
		),
	)
}

// Registers one impl's effect record: `ie:<trait>|<ident>` -> sets for a concrete impl, `pe:<trait>|<comp>` ->
// `(ieps sets wcons)` for a parameterized one; an impl of a trait without effect parameters records nothing.
func xaTrefReg(tlow any, trec any, pimpl any, ident any, comp any, ie any, ctx any) any {
	if (xaTrefTrecEps(trec) == nil) {
		return ctx
	} else if alTruthy(pimpl) {
		return xaAvlPut(alCat("pe:", xaTrK2(tlow, comp)), []any{nth(2, ie), nth(1, ie), nth(3, ie)}, ctx)
	} else {
		return xaAvlPut(alCat("ie:", xaTrK2(tlow, ident)), nth(1, ie), ctx)
	}
}

// Normal-form effect sets of the instance of a trait at a concrete tuple, one per effect parameter: a concrete
// impl's recorded arguments, a parameterized impl's arguments with its determined parameters bound to the union
// of their constraints' instance effects, and pure sets for an impl with no record (Wave-T11 seeding).
func xaTrefInstEffs(tlow any, tys any, ctx any, d any) any {
	trec := xaTrmpTrec(tlow, ctx)
	n := xaListLen(xaTrefTrecEps(trec))
	ident := xaTrmpTupleIdent(tys)
	ie := func() any { if (alTruthy(ident) && (n > 0)) { return xaAvlGet(alCat("ie:", xaTrK2(tlow, ident)), ctx) }; return nil }()
	if alEqual(n, 0) {
		return nil
	} else if (!(ie == nil)) {
		return alTail(ie)
	} else if ((d > xaTrDepthCap()) ||
		(alTruthy(ident) && alTruthy(xaSbHasP(alCat("i:", xaTrK2(tlow, ident)), ctx)))) {
		return xaTrefPad(nil, n, nil)
	} else {
		return xaTrefPimplEffs(tlow, tys, n, ctx, d)
	}
}

// The parameterized-impl case of `xa-tref-inst-effs`.
func xaTrefPimplEffs(tlow any, tys any, n any, ctx any, d any) any {
	pm := xaTrmpMatchPimpl(tys, xaTrmpPpOf(tlow, ctx))
	pe := func() any { if (pm == nil) { return nil }; return xaAvlGet(alCat("pe:", xaTrK2(tlow, xaTrmpPatternsComp(alHead(alHead(pm)), nil))), ctx) }()
	if (pe == nil) {
		return xaTrefPad(nil, n, nil)
	} else {
		info := alTail(pe)
		sigma := xaTrefDetSigma(nth(0, info), nth(2, info), alTail(pm), ctx, d, nil)
		return xaTrefPad(xaTrefNormSets(nth(1, info), sigma, nil), n, nil)
	}
}

// Normal forms of a list of sets under a substitution.
func xaTrefNormSets(sets any, sigma any, acc any) any {
	if (sets == nil) {
		return reverse(acc)
	} else {
		return xaTrefNormSets(alTail(sets), sigma, alCons(xaTrefNorm(alHead(sets), sigma), acc))
	}
}

// Binds each determined effect parameter to the union, over the constraints naming it, of the constraint
// instance's effects at that position; `env` instantiates the constraints' type arguments.
func xaTrefDetSigma(eps any, wcons any, env any, ctx any, d any, acc any) any {
	if (eps == nil) {
		return acc
	} else {
		return xaTrefDetSigma(
			alTail(eps),
			wcons,
			env,
			ctx,
			d,
			xaAvlPut(alHead(eps), xaTrefDetUnion(alHead(eps), wcons, env, ctx, d, nil), acc),
		)
	}
}

// Union of the instance effects at every constraint position naming one parameter.
func xaTrefDetUnion(e any, wcons any, env any, ctx any, d any, acc any) any {
	if (wcons == nil) {
		return acc
	} else {
		w := alHead(wcons)
		sets := nth(2, w)
		hit := xaTrefInSetsP(e, sets)
		inst := func() any { if alTruthy(hit) { return xaTrefInstEffs1(alHead(w), xaTrefSubstTys(nth(1, w), env, nil), ctx, (d + 1)) }; return nil }()
		return xaTrefDetUnion(
			e,
			alTail(wcons),
			env,
			ctx,
			d,
			func() any { if alTruthy(hit) { return xaTrefUnionAt(e, sets, inst, acc) }; return acc }(),
		)
	}
}

// Indirection keeping `xa-tref-inst-effs` free of direct self-recursion through the determination walk.
func xaTrefInstEffs1(tlow any, tys any, ctx any, d any) any {
	return xaTrefInstEffs(tlow, tys, ctx, d)
}

// Adds to `acc` the instance set of each position whose constraint set names `e`.
func xaTrefUnionAt(e any, sets any, inst any, acc any) any {
	if (sets == nil) {
		return acc
	} else if alTruthy(xaStrInListP(e, alHead(sets))) {
		return xaTrefUnionAt(
			e,
			alTail(sets),
			func() any { if pairp(inst) { return alTail(inst) }; return nil }(),
			xaTrefUnion(func() any { if pairp(inst) { return alHead(inst) }; return nil }(), acc),
		)
	} else {
		return xaTrefUnionAt(
			e,
			alTail(sets),
			func() any { if pairp(inst) { return alTail(inst) }; return nil }(),
			acc,
		)
	}
}

// Instantiates a list of types at a substitution.
func xaTrefSubstTys(tys any, env any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrefSubstTys(alTail(tys), env, alCons(xaTrSubstEnv(alHead(tys), env), acc))
	}
}

// `"!e"` strings of a list of bare effect parameter names (`xa-parse-fn-hdr` reports them without the `!`).
func xaTrefBangNames(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaTrefBangNames(alTail(xs), alCons(alCat("!", alHead(xs)), acc))
	}
}

// Bare names of the header effect parameters `effenv` does not determine (they stay in a specialized header).
func xaTrefUndet(names any, effenv any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(alCat("!", alHead(names)), effenv)) {
		return xaTrefUndet(alTail(names), effenv, acc)
	} else {
		return xaTrefUndet(alTail(names), effenv, alCons(alHead(names), acc))
	}
}

// The determined effect parameters of one specialization (rule 13) as an AVL `"!e"` -> set, after checking every
// effect constraint by variance (rule 12) at the specialization's types.
func xaTrefSpecEffenv(econs any, eps any, tyenv any, fname any, ctx any) any {
	if (econs == nil) {
		return nil
	} else {
		det := xaTrefDetSigma(xaTrefDetOnly(eps, econs, nil), econs, tyenv, ctx, 0, nil)
		_c := xaTrefChkEcons(econs, tyenv, det, fname, ctx)
		return det
	}
}

// The effect parameters of a list that some constraint determines.
func xaTrefDetOnly(eps any, econs any, acc any) any {
	if (eps == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrefDeterminedP(alHead(eps), econs)) {
		return xaTrefDetOnly(alTail(eps), econs, alCons(alHead(eps), acc))
	} else {
		return xaTrefDetOnly(alTail(eps), econs, acc)
	}
}

// Rule 12 over every effect constraint of a specialization.
func xaTrefChkEcons(econs any, tyenv any, det any, fname any, ctx any) any {
	if (econs == nil) {
		return true
	} else {
		w := alHead(econs)
		tys := xaTrefSubstTys(nth(1, w), tyenv, nil)
		trec := xaTrmpTrec(alHead(w), ctx)
		inst := xaTrefInstEffs(alHead(w), tys, ctx, 0)
		_c := xaTrefChkPositions(
			xaTrefTrecEps(trec),
			xaTrefTrecVars(trec),
			inst,
			nth(2, w),
			det,
			xaTrTraitDisp(alHead(w), ctx),
			tys,
			fname,
		)
		return xaTrefChkEcons(alTail(econs), tyenv, det, fname, ctx)
	}
}

// Variance check of each effect position of one constraint at its instance effects.
func xaTrefChkPositions(teps any, vars any, inst any, sets any, det any, tdisp any, tys any, fname any) any {
	if ((teps == nil) || (pairp(sets) == nil)) {
		return true
	} else {
		eff := func() any { if pairp(inst) { return alHead(inst) }; return nil }()
		req := xaTrefNorm(alHead(sets), det)
		var_ := func() any { if pairp(vars) { return alHead(vars) }; return "inv" }()
		if alTruthy(xaTrefVarOkP(var_, eff, req)) {
			return xaTrefChkPositions(
				alTail(teps),
				func() any { if pairp(vars) { return alTail(vars) }; return nil }(),
				func() any { if pairp(inst) { return alTail(inst) }; return nil }(),
				alTail(sets),
				det,
				tdisp,
				tys,
				fname,
			)
		} else {
			panic(xaFfiJoinStrs(
	[]any{
		"Type error: impl ",
		tdisp,
		" for ",
		func() any { if (alTail(tys) == nil) { return xaTrTyShow(alHead(tys)) }; return xaTrmpTupleShow(tys) }(),
		" has effects ",
		xaTrefShow(eff),
		" incompatible with ",
		xaTrefShow(req),
		" required by ",
		fname,
		" (",
		xaTrefVarWord(var_),
		" effect parameter ",
		alHead(teps),
		")",
	},
	"",
))
		}
	}
}

// Effect constraints `((trait (type ...) (set ...)) ...)` of a definition header's `:where` tail, the variables
// checked against the header's own effect parameters.
func xaTrefHdrEcons(hdr any, eps any, fname any, ctx any) any {
	where := func() any { if pairp(hdr) { return xaTrmpSplitWhere(alTail(hdr)) }; return nil }()
	if (where == nil) {
		return nil
	} else {
		return xaTrefWcons(where, xaTrefBangNames(eps, nil), fname, ctx, nil)
	}
}

// One specialization's pieces with the determined effects substituted: `(params ret-spec clause body)`.
func xaTrefSpecParts(g any, effenv any) any {
	return []any{
		xaTrefSubst(nth(2, g), effenv),
		xaTrefSubst(nth(4, g), effenv),
		xaTrefSubst(nth(6, g), effenv),
		xaTrefSubstBody(nth(7, g), effenv),
	}
}

// Substitutes determined effects inside a body's type positions only: lambda headers (parameter types, result
// type and effect clause), `pack-dyn` specs, and typed `let`/`let*`/`par-let`/`bind`/`mv-let` binders.
// Expressions are walked but never rewritten, so a variable that happens to be spelled `!e` keeps its name.
func xaTrefSubstBody(x any, sigma any) any {
	if ((sigma == nil) || (pairp(x) == nil)) {
		return x
	} else if alTruthy(xaTrdynHeadP(x, "quote")) {
		return x
	} else if (alTruthy(xaTrdynHeadP(x, "pack-dyn")) && pairp(alTail(x)) && alTruthy(xaAsmProperListP(x))) {
		return alCons(alHead(x), alCons(xaTrefSubst(nth(1, x), sigma), xaTrefSubstBodyElems(alTail(alTail(x)), sigma, nil)))
	} else if (alTruthy(xaTrdynHeadP(x, "lambda")) && pairp(alTail(x)) && alTruthy(xaAsmProperListP(x))) {
		body := nth(4, xaParseLambdaHdr(alTail(x)))
		nh := (xaListLen(x) - xaListLen(body))
		return xaTrefDropPureClause(
			xaAppendFast(
				xaTrefSubst(xaListHeadNAcc(x, nh, nil), sigma),
				xaTrefSubstBodyElems(body, sigma, nil),
			),
			nil,
		)
	} else if ((alTruthy(xaTrdynHeadP(x, "let")) ||
			alTruthy(xaTrdynHeadP(x, "let*")) ||
			alTruthy(xaTrdynHeadP(x, "par-let"))) &&
		pairp(alTail(x)) &&
		alTruthy(xaAsmProperListP(nth(1, x)))) {
		return alCons(alHead(x), alCons(xaTrefSubstBnds(nth(1, x), sigma, nil), xaTrefSubstBodyElems(alTail(alTail(x)), sigma, nil)))
	} else if ((alTruthy(xaTrdynHeadP(x, "bind")) || alTruthy(xaTrdynHeadP(x, "mv-let"))) &&
		pairp(alTail(x)) &&
		alTruthy(xaAsmProperListP(nth(1, x)))) {
		return alCons(alHead(x), alCons(xaTrefSubstParams(nth(1, x), sigma, nil), xaTrefSubstBodyElems(alTail(alTail(x)), sigma, nil)))
	} else {
		return xaTrefSubstBodyElems(x, sigma, nil)
	}
}

// Typed `bind` / `mv-let` parameter entries `(name T ...)` with `T` substituted and refinement predicates walked.
func xaTrefSubstParams(ps any, sigma any, acc any) any {
	if (pairp(ps) == nil) {
		return xaRevPrepend(acc, ps)
	} else {
		p := alHead(ps)
		return xaTrefSubstParams(
			alTail(ps),
			sigma,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaTrefSubst(nth(1, p), sigma), xaTrefSubstBodyElems(alTail(alTail(p)), sigma, nil))) }; return p }(), acc),
		)
	}
}

// `xa-tref-subst-body` over each element of a list (a dotted tail kept as written).
func xaTrefSubstBodyElems(xs any, sigma any, acc any) any {
	if pairp(xs) {
		return xaTrefSubstBodyElems(alTail(xs), sigma, alCons(xaTrefSubstBody1(alHead(xs), sigma), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Indirection keeping `xa-tref-subst-body` free of non-tail direct self-recursion.
func xaTrefSubstBody1(x any, sigma any) any {
	return xaTrefSubstBody(x, sigma)
}

// Typed `let` binders `((name T) init)` with `T` substituted; every init walked as a body.
func xaTrefSubstBnds(bs any, sigma any, acc any) any {
	if (pairp(bs) == nil) {
		return xaRevPrepend(acc, bs)
	} else {
		b := alHead(bs)
		return xaTrefSubstBnds(
			alTail(bs),
			sigma,
			alCons(func() any {
				if (pairp(b) && pairp(alTail(b))) {
					return []any{
						func() any { if (pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return []any{alHead(alHead(b)), xaTrefSubst(nth(1, alHead(b)), sigma)} }; return alHead(b) }(),
						xaTrefSubstBody1(nth(1, b), sigma),
					}
				} else {
					return b
				}
			}(), acc),
		)
	}
}

// Effect sets the in-scope constraint of the current template gives an effect-parameterized trait at a tuple
// (rule 14), or `'none` when no constraint of the template matches it.
func xaTrefScopeSets(tlow any, tuple any, tps any, ctx any) any {
	g := xaAvlGet(alCat("g:", xaTrmpCurFn(tps)), ctx)
	if (g == nil) {
		return alSym("none")
	} else {
		keys := xaTrmpKeys(tuple, nil)
		econs := xaNthSafe(14, alTail(g))
		r := xaTrefFindEcon(tlow, keys, econs)
		if alEq(r, alSym("none")) {
			return xaTrefSuperScope(tlow, keys, econs, econs, ctx)
		} else {
			return r
		}
	}
}

// Sets of the first constraint of a list naming `tlow` at the type keys `keys`, or `'none`.
func xaTrefFindEcon(tlow any, keys any, econs any) any {
	if (econs == nil) {
		return alSym("none")
	} else if (alEqual(alHead(alHead(econs)), tlow) && alEqual(keys, xaTrmpKeys(nth(1, alHead(econs)), nil))) {
		return nth(2, alHead(econs))
	} else {
		return xaTrefFindEcon(tlow, keys, alTail(econs))
	}
}

// Stub of a trait call on an open tuple inside a check copy (rule 14), with the method's effects and signature
// instantiated at the in-scope constraint's effect arguments, as `(form type state)`. The call goes to a generated
// private polymorphic stub function (`xa-tref-stub-fn`), so a callback carrying the template's effect variable is
// an effect-checked argument of a direct call. When no constraint matches, the trait's own variables stay and the
// capability checker rejects them (fail closed).
func xaTrefStub(tlow any, trec any, mrec any, ptys any, rty any, args any, tuple any, tps any, ctx any, st any) any {
	teps := xaTrefTrecEps(trec)
	sets := func() any { if (teps == nil) { return alSym("none") }; return xaTrefScopeSets(tlow, tuple, tps, ctx) }()
	if alEq(sets, alSym("none")) {
		return []any{xaTrmpStubCall(mrec, ptys, rty, args), rty, st}
	} else {
		sigma := xaTrefMkSigma(teps, sets, nil)
		effs := xaTrefNorm(nth(4, mrec), sigma)
		r := xaTrefStubFn(
			tlow,
			nth(1, mrec),
			xaTrefSubst(ptys, sigma),
			xaTrefSubst(rty, sigma),
			effs,
			tps,
			st,
		)
		return []any{
			xaTrefWrapCharge(effs, alCons(alSym(alHead(r)), args)),
			xaTrefSubst(rty, sigma),
			alTail(r),
		}
	}
}

// Wraps a check-copy call so the copy is charged `effs` (rule 14): a zero-argument typed stub of type
// `(fn () i64 effs)` is called first, so a template that does not declare the instantiated effect variables
// fails the capability check however the wrapped call binds its own effect parameters.
func xaTrefWrapCharge(effs any, form any) any {
	if (effs == nil) {
		return form
	} else {
		fty := []any{alSym("fn"), nil, alSym("i64"), xaTrStubCaps(effs)}
		lam := []any{
			alSym("lambda"),
			nil,
			alSym("->"),
			alSym("i64"),
			[]any{alSym("error"), "unreachable effect charge"},
		}
		return []any{
			alSym("progn"),
			[]any{
				alSym("let"),
				[]any{[]any{alSym("__xat_stub"), []any{alSym("__xa_uniq"), nil, lam, []any{alSym("quote"), fty}}}},
				[]any{alSym("funcall"), alSym("__xat_stub")},
			},
			form,
		}
	}
}

// Effects a constrained generic call inside a check copy is charged (rule 14): the callee's declared clause with
// each of its determined effect parameters mapped to the caller's in-scope constraint sets at the call's types;
// parameters no in-scope constraint determines are left to the callee's own call-site binding.
func xaTrefGenCharge(g any, benv any, tps any, ctx any) any {
	econs := xaNthSafe(14, g)
	sigma := func() any { if (econs == nil) { return nil }; return xaTrefGenSigma(econs, benv, tps, ctx, nil) }()
	if (sigma == nil) {
		return nil
	} else {
		return xaTrefNorm(
			xaTrefKeepMapped(xaTrefNorm(nth(6, g), nil), xaTrefBangNames(nth(11, g), nil), sigma, nil),
			sigma,
		)
	}
}

// Maps each callee effect parameter a constraint position names alone to the caller's set at that position.
func xaTrefGenSigma(econs any, benv any, tps any, ctx any, acc any) any {
	if (econs == nil) {
		return acc
	} else {
		w := alHead(econs)
		tys := xaTrefSubstTys(nth(1, w), benv, nil)
		sets := xaTrefScopeSets(alHead(w), tys, tps, ctx)
		return xaTrefGenSigma(
			alTail(econs),
			benv,
			tps,
			ctx,
			func() any { if alEq(sets, alSym("none")) { return acc }; return xaTrefPosMap(nth(2, w), sets, acc) }(),
		)
	}
}

// Binds `"!e"` -> caller set for each position whose callee set is exactly one variable.
func xaTrefPosMap(csets any, sets any, acc any) any {
	if ((csets == nil) || (pairp(sets) == nil)) {
		return acc
	} else if (pairp(alHead(csets)) &&
		(alTail(alHead(csets)) == nil) &&
		alTruthy(xaTrefEvarName(alSym(alHead(alHead(csets)))))) {
		return xaTrefPosMap(
			alTail(csets),
			alTail(sets),
			xaAvlPut(
				alHead(alHead(csets)),
				xaTrefUnion(
					alHead(sets),
					func() any {
						h := xaAvlGet(alHead(alHead(csets)), acc)
						if alTruthy(h) {
							return alTail(h)
						} else {
							return nil
						}
					}(),
				),
				acc,
			),
		)
	} else {
		return xaTrefPosMap(alTail(csets), alTail(sets), acc)
	}
}

// Drops the callee's own effect parameters that `sigma` does not map from a set (before substitution, so a
// caller variable spelled like a callee one is never dropped).
func xaTrefKeepMapped(set any, ceps any, sigma any, acc any) any {
	if (set == nil) {
		return reverse(acc)
	} else if (alTruthy(xaStrInListP(alHead(set), ceps)) && (xaSbHasP(alHead(set), sigma) == nil)) {
		return xaTrefKeepMapped(alTail(set), ceps, sigma, acc)
	} else {
		return xaTrefKeepMapped(alTail(set), ceps, sigma, alCons(alHead(set), acc))
	}
}

// The private stub function for one instantiated method signature, built once per signature: header type
// parameters are the template variables the signature mentions, header effect parameters its effect variables,
// and its body never runs (check copies are dead code). Returns `(name . state)`.
func xaTrefStubFn(tlow any, m any, ptys any, rty any, effs any, tps any, st any) any {
	key := alCat("stb:", formatSexp([]any{tlow, m, ptys, rty, effs}))
	hit := xaAvlGet(key, nth(0, st))
	if alTruthy(hit) {
		return alCons(alTail(hit), st)
	} else {
		old := xaAvlGet(" ?dynths", nth(0, st))
		name := alCat("__xat_stub_", alCat(xaTrZenc(tlow), alCat("_", alCat(xaTrZenc(xaTrBaseName(m)), alCat("_", alStr(xaListLen(func() any { if (old == nil) { return nil }; return alTail(old) }())))))))
		tvs := xaTrefOpenSyms([]any{ptys, rty}, tps, nil)
		evs := xaTrefEvarSyms([]any{ptys, rty, effs}, nil)
		hdr := func() any { if ((tvs == nil) && (evs == nil)) { return alSym(name) }; return alCons(alSym(name), xaAppendFast(tvs, evs)) }()
		body := []any{[]any{alSym("error"), alCat("unreachable trait method stub ", m)}}
		tail := func() any { if (effs == nil) { return body }; return alCons(xaTrStubCaps(effs), body) }()
		f := alCons(alSym("defun-local"), alCons(hdr, alCons(xaTrStubParams(ptys, 0, nil), alCons(alSym("->"), alCons(rty, tail)))))
		s0 := xaAvlPut(key, name, nth(0, st))
		return alCons(name, []any{
			xaAvlPut(
				" ?dynths",
				alCons(f, func() any { if (old == nil) { return nil }; return alTail(old) }()),
				s0,
			),
			nth(1, st),
			nth(2, st),
		})
	}
}

// Template type-variable symbols (keys of the abstract mode map) a type list mentions, in first-seen order.
func xaTrefOpenSyms(stk any, tps any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if pairp(alHead(stk)) {
		return xaTrefOpenSyms(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), tps, acc)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(xaSymBangP(alHead(stk)) == nil) &&
		alTruthy(xaSbHasP(stringDowncase(alStr(alHead(stk))), tps)) &&
		(xaStrInListP(stringDowncase(alStr(alHead(stk))), xaTrefSymNames(acc, nil)) == nil)) {
		return xaTrefOpenSyms(alTail(stk), tps, alCons(alSym(stringDowncase(alStr(alHead(stk)))), acc))
	} else {
		return xaTrefOpenSyms(alTail(stk), tps, acc)
	}
}

// Lowercase names of a symbol list.
func xaTrefSymNames(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaTrefSymNames(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// Effect-variable symbols (`!e`, as symbols or strings) a list of types and sets mentions, without repeats.
func xaTrefEvarSyms(stk any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if pairp(alHead(stk)) {
		return xaTrefEvarSyms(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), acc)
	} else if ((symbolp(alHead(stk)) || stringp(alHead(stk))) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xaTrefEvarName(alSym(alStr(alHead(stk))))) &&
		(xaStrInListP(stringDowncase(alStr(alHead(stk))), xaTrefSymNames(acc, nil)) == nil)) {
		return xaTrefEvarSyms(alTail(stk), alCons(alSym(stringDowncase(alStr(alHead(stk)))), acc))
	} else {
		return xaTrefEvarSyms(alTail(stk), acc)
	}
}

// Optional 9th element of a trait's `__xa_trait_meta2` record: `(:eff ("!e" ...) ("co" ...))`, nil without effects.
func xaTrefMeta2TraitSlot(trec any) any {
	s := xaTrefTrecEff(trec)
	if pairp(s) {
		return []any{[]any{alSym(":eff"), alHead(s), nth(1, s)}}
	} else {
		return nil
	}
}

// Constraint entries `("<trait>" "<tyarg>" ... (set ...) ...)` of a `:where` tail for an impl's meta2 record.
func xaTrefMetaWcons(cs any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else if ((pairp(alHead(cs)) == nil) ||
		alTruthy(xaTrmpEqConP(alHead(cs))) ||
		(symbolp(alHead(alHead(cs))) == nil)) {
		return xaTrefMetaWcons(alTail(cs), acc)
	} else {
		sp := xaTrefSplitArgs(alTail(alHead(cs)))
		return xaTrefMetaWcons(
			alTail(cs),
			alCons(alCons(stringDowncase(alStr(alHead(alHead(cs)))), xaAppendFast(xaTrefMetaTyargs(alHead(sp), nil), xaTrefMetaSets(alTail(sp), nil))), acc),
		)
	}
}

// Lowercase strings of constraint type arguments.
func xaTrefMetaTyargs(tys any, acc any) any {
	if (pairp(tys) == nil) {
		return reverse(acc)
	} else {
		return xaTrefMetaTyargs(
			alTail(tys),
			alCons(func() any { if symbolp(alHead(tys)) { return stringDowncase(alStr(alHead(tys))) }; return stringDowncase(formatSexp(alHead(tys))) }(), acc),
		)
	}
}

// Normal-form sets of raw effect arguments (declaration-only: no validation, that is Pass A's job).
func xaTrefMetaSets(as any, acc any) any {
	if (pairp(as) == nil) {
		return reverse(acc)
	} else {
		return xaTrefMetaSets(alTail(as), alCons(xaTrefNorm(alHead(as), nil), acc))
	}
}

// Optional 7th element of an impl's `__xa_impl_meta2` record, read from the impl form alone:
// `(:eff ("!e" ...) (set ...) (constraint ...))` when the impl declares an effect parameter or writes an effect
// argument, else nil.
func xaTrefMeta2ImplSlot(f any) any {
	pimpl := xaTrmpPimplFormP(f)
	ps := func() any { if alTruthy(pimpl) { return xaTrefPimplSplitRaw(nth(1, f), nil, nil) }; return []any{nil, nil, nil} }()
	eargs := xaTrefImplEffargs(f)
	if ((nth(1, ps) == nil) && (eargs == nil)) {
		return nil
	} else {
		return []any{[]any{alSym(":eff"), nth(1, ps), xaTrefMetaSets(eargs, nil), xaTrefMetaWcons(nth(2, ps), nil)}}
	}
}

// Declaration-only split of a parameterized impl's parameter list into `(type-params effect-params where-tail)`.
func xaTrefPimplSplitRaw(xs any, tps any, eps any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(tps), reverse(eps), nil}
	} else if alTruthy(xaTrefWhereKwP(alHead(xs))) {
		return []any{reverse(tps), reverse(eps), alTail(xs)}
	} else if alTruthy(xaSymBangP(alHead(xs))) {
		return xaTrefPimplSplitRaw(alTail(xs), tps, alCons(stringDowncase(alStr(alHead(xs))), eps))
	} else {
		return xaTrefPimplSplitRaw(alTail(xs), alCons(alHead(xs), tps), eps)
	}
}

// Type-parameter part of a parameterized impl's parameter list (for slot 4 of its meta2 record).
func xaTrefPimplTparams(xs any) any {
	return alHead(xaTrefPimplSplitRaw(xs, nil, nil))
}

// Tests whether interface records need the `(__xa_xif_feat "t18")` marker: a meta2 record carrying an effect slot.
func xaTrefXifT18P(ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if alTruthy(xaTrefMetaEffP(alHead(ms))) {
		return true
	} else {
		return xaTrefXifT18P(alTail(ms))
	}
}

// Tests whether one interface record is a meta2 record with its Wave-T18 effect slot.
func xaTrefMetaEffP(m any) any {
	return (pairp(m) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		((alEqual(stringDowncase(alStr(alHead(m))), "__xa_trait_meta2") && alEqual(xaListLen(m), 9)) ||
			(alEqual(stringDowncase(alStr(alHead(m))), "__xa_impl_meta2") && alEqual(xaListLen(m), 7))))
}

// Tests whether a datum is the `:eff` keyword heading an effect slot.
func xaTrefEffKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":eff"))
}

// Tests whether a string is a published effect parameter `"!name"` with a valid effect variable name.
func xaTrefMetaEpP(s any) any {
	return (stringp(s) && (!(xaTrefEvarName(alSym(s)) == nil)))
}

// Tests whether every element of a list satisfies `xa-tref-meta-ep-p`, without repeats.
func xaTrefMetaEpsP(xs any, seen any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (alTruthy(xaTrefMetaEpP(alHead(xs))) && (xaSbHasP(alHead(xs), seen) == nil)) {
		return xaTrefMetaEpsP(alTail(xs), xaAvlPut(alHead(xs), true, seen))
	} else {
		return nil
	}
}

// Tests whether a list of variance strings is well formed and as long as the parameter list.
func xaTrefMetaVarsP(vs any, eps any) any {
	if ((vs == nil) && (eps == nil)) {
		return true
	} else if ((pairp(vs) == nil) || (pairp(eps) == nil)) {
		return nil
	} else if alTruthy(xaStrIn(alHead(vs), "co", "contra", "inv")) {
		return xaTrefMetaVarsP(alTail(vs), alTail(eps))
	} else {
		return nil
	}
}

// Validates the 9th element of a `__xa_trait_meta2` record and every method effect entry against it.
func xaTrefValidTraitSlotP(m any) any {
	if alEqual(xaListLen(m), 8) {
		return xaTrefValidMethEffsP(nth(4, m), nil)
	} else {
		s := nth(8, m)
		return alAnd(
			pairp(s),
			func() any {
				return alAnd(
					xaAsmProperListP(s),
					func() any {
						return alAnd(
							alEqual(xaListLen(s), 3),
							func() any {
								return alAnd(
									xaTrefEffKwP(alHead(s)),
									func() any {
										return alAnd(
											pairp(nth(1, s)),
											func() any {
												return alAnd(
													xaTrefMetaEpsP(nth(1, s), nil),
													func() any {
														return alAnd(
															xaTrefMetaVarsP(nth(2, s), nth(1, s)),
															func() any {
																return xaTrefValidMethEffsP(nth(4, m), nth(1, s))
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
}

// Tests whether every method tuple's effect list holds only capabilities, `"!pure"` and declared parameters.
func xaTrefValidMethEffsP(ms any, eps any) any {
	if (pairp(ms) == nil) {
		return true
	} else if (pairp(alHead(ms)) && alTruthy(xaTrefSetOkP(xaNthSafe(3, alHead(ms)), eps))) {
		return xaTrefValidMethEffsP(alTail(ms), eps)
	} else {
		return nil
	}
}

// Tests whether a list of strings holds only capabilities, `"!pure"` and listed parameters.
func xaTrefSetOkP(xs any, eps any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (stringp(alHead(xs)) &&
		alEqual(alHead(xs), stringDowncase(alHead(xs))) &&
		alTruthy(xaTrefEffOkP(alHead(xs), eps))) {
		return xaTrefSetOkP(alTail(xs), eps)
	} else {
		return nil
	}
}

// Tests whether one published effect argument is a capability list (listed parameters allowed) or a listed
// parameter string.
func xaTrefMetaEargP(e any, eps any) any {
	if stringp(e) {
		return xaStrInListP(e, eps)
	} else {
		return alAnd(
			xaAsmProperListP(e),
			func() any {
				return alAnd(
					xaTrefSetOkP(e, eps),
					func() any {
						return alAnd(
							(xaStrInListP("!pure", e) == nil),
							func() any {
								return xaTrefSetEqP(e, xaTrefNorm(e, nil))
							},
						)
					},
				)
			},
		)
	}
}

// Tests whether every published effect argument of a list is well formed.
func xaTrefMetaEargsP(es any, eps any) any {
	if (es == nil) {
		return true
	} else if (pairp(es) == nil) {
		return nil
	} else if alTruthy(xaTrefMetaEargP(alHead(es), eps)) {
		return xaTrefMetaEargsP(alTail(es), eps)
	} else {
		return nil
	}
}

// Tests whether one published constraint names a trait, then type-variable strings of slot 4, then effect args.
func xaTrefMetaWconP(c any, eps any, ivs any) any {
	return alAnd(
		pairp(c),
		func() any {
			return alAnd(
				xaAsmProperListP(c),
				func() any {
					return alAnd(
						xaTrmpMetaNameP(alHead(c)),
						func() any {
							return alAnd(
								pairp(alTail(c)),
								func() any {
									return alAnd(
										xaTrefMetaTyargP(nth(1, c), ivs),
										func() any {
											return xaTrefMetaWconArgsP(alTail(c), eps, ivs, nil)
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

// Tests whether a published constraint type argument is a slot-4 type variable name or a printed compound type
// over them (a `"(ctor ...)"` string).
func xaTrefMetaTyargP(x any, ivs any) any {
	return alAnd(
		stringp(x),
		func() any {
			return alAnd(
				(alLen(x) > 0),
				func() any {
					return alAnd(
						alEqual(x, stringDowncase(x)),
						func() any {
							return alOr(xaStrInListP(x, ivs), func() any { return alEqual(alAt(x, 0), 40) })
						},
					)
				},
			)
		},
	)
}

// Argument walk of `xa-tref-meta-wcon-p`: type arguments (slot-4 variables) then, once one effect argument is
// seen, only effect arguments.
func xaTrefMetaWconArgsP(xs any, eps any, ivs any, inEffs any) any {
	if (xs == nil) {
		return true
	} else if ((inEffs == nil) && alTruthy(xaTrefMetaTyargP(alHead(xs), ivs))) {
		return xaTrefMetaWconArgsP(alTail(xs), eps, ivs, nil)
	} else if alTruthy(xaTrefMetaEargP(alHead(xs), eps)) {
		return xaTrefMetaWconArgsP(alTail(xs), eps, ivs, true)
	} else {
		return nil
	}
}

// Tests whether every listed effect parameter occurs in the effect position of at least one constraint.
func xaTrefMetaDetP(eps any, cs any) any {
	if (eps == nil) {
		return true
	} else if alTruthy(xaTrefMetaNamedP(alHead(eps), cs)) {
		return xaTrefMetaDetP(alTail(eps), cs)
	} else {
		return nil
	}
}

// Tests whether some constraint's effect argument names a parameter.
func xaTrefMetaNamedP(e any, cs any) any {
	if (cs == nil) {
		return nil
	} else if alTruthy(xaTrefMetaArgNamesP(e, alTail(alHead(cs)))) {
		return true
	} else {
		return xaTrefMetaNamedP(e, alTail(cs))
	}
}

// Tests whether one constraint's argument list names a parameter in an effect argument.
func xaTrefMetaArgNamesP(e any, xs any) any {
	if (xs == nil) {
		return nil
	} else if (stringp(alHead(xs)) && alEqual(alHead(xs), e)) {
		return true
	} else if (pairp(alHead(xs)) && alTruthy(xaStrInListP(e, alHead(xs)))) {
		return true
	} else {
		return xaTrefMetaArgNamesP(e, alTail(xs))
	}
}

// Validates the optional 7th element of a `__xa_impl_meta2` record (slot 4 type variables `ivs`).
func xaTrefValidImplSlotP(m any, ivs any) any {
	if alEqual(xaListLen(m), 6) {
		return true
	} else {
		s := nth(6, m)
		return alAnd(
			pairp(s),
			func() any {
				return alAnd(
					xaAsmProperListP(s),
					func() any {
						return alAnd(
							alEqual(xaListLen(s), 4),
							func() any {
								return alAnd(
									xaTrefEffKwP(alHead(s)),
									func() any {
										return alAnd(
											xaAsmProperListP(nth(1, s)),
											func() any {
												return alAnd(
													xaTrefMetaEpsP(nth(1, s), nil),
													func() any {
														return alAnd(
															(xaTrefAnyInP(nth(1, s), ivs) == nil),
															func() any {
																return alAnd(
																	(pairp(nth(1, s)) || pairp(nth(2, s))),
																	func() any {
																		return alAnd(
																			xaAsmProperListP(nth(2, s)),
																			func() any {
																				return alAnd(
																					xaTrefMetaEargsP(nth(2, s), nth(1, s)),
																					func() any {
																						return alAnd(
																							xaAsmProperListP(nth(3, s)),
																							func() any {
																								return alAnd(
																									xaTrefMetaWconsP(nth(3, s), nth(1, s), ivs),
																									func() any {
																										return xaTrefMetaDetP(nth(1, s), nth(3, s))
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
}

// Tests whether every published constraint of a list is well formed.
func xaTrefMetaWconsP(cs any, eps any, ivs any) any {
	if (cs == nil) {
		return true
	} else if (pairp(cs) == nil) {
		return nil
	} else if alTruthy(xaTrefMetaWconP(alHead(cs), eps, ivs)) {
		return xaTrefMetaWconsP(alTail(cs), eps, ivs)
	} else {
		return nil
	}
}

// Tests whether any string of a list is in another.
func xaTrefAnyInP(xs any, ys any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaStrInListP(alHead(xs), ys)) {
		return true
	} else {
		return xaTrefAnyInP(alTail(xs), ys)
	}
}

// Tests whether slot 4 of an impl record names no effect parameter and no keyword.
func xaTrefIvarsCleanP(es any) any {
	if (pairp(es) == nil) {
		return true
	} else if (pairp(alHead(es)) &&
		stringp(alHead(alHead(es))) &&
		(alLen(alHead(alHead(es))) > 0) &&
		(alEqual(alAt(alHead(alHead(es)), 0), 33) == nil) &&
		(alEqual(alAt(alHead(alHead(es)), 0), 58) == nil)) {
		return xaTrefIvarsCleanP(alTail(es))
	} else {
		return nil
	}
}

// Normal-form set of one published effect argument.
func xaTrefUnpubSet(e any) any {
	if stringp(e) {
		return []any{e}
	} else {
		return xaTrefNorm(e, nil)
	}
}

// Normal-form sets of published effect arguments.
func xaTrefUnpubSets(es any, acc any) any {
	if (pairp(es) == nil) {
		return reverse(acc)
	} else {
		return xaTrefUnpubSets(alTail(es), alCons(xaTrefUnpubSet(alHead(es)), acc))
	}
}

// Internal constraint `(trait (type-sym ...) (set ...))` of a published one.
func xaTrefUnpubWcon(c any) any {
	return xaTrefUnpubWconLoop(alTail(c), alHead(c), nil, nil)
}

// Argument walk of `xa-tref-unpub-wcon`.
func xaTrefUnpubWconLoop(xs any, tlow any, tys any, sets any) any {
	if (xs == nil) {
		return []any{tlow, reverse(tys), reverse(sets)}
	} else if (stringp(alHead(xs)) && alEqual(alAt(alHead(xs), 0), 40)) {
		return xaTrefUnpubWconLoop(alTail(xs), tlow, alCons(xaTrefReadType(alHead(xs)), tys), sets)
	} else if (stringp(alHead(xs)) && (alEqual(alAt(alHead(xs), 0), 33) == nil)) {
		return xaTrefUnpubWconLoop(alTail(xs), tlow, alCons(alSym(alHead(xs)), tys), sets)
	} else {
		return xaTrefUnpubWconLoop(alTail(xs), tlow, tys, alCons(xaTrefUnpubSet(alHead(xs)), sets))
	}
}

// Internal constraints of a published constraint list.
func xaTrefUnpubWcons(cs any, acc any) any {
	if (pairp(cs) == nil) {
		return reverse(acc)
	} else {
		return xaTrefUnpubWcons(alTail(cs), alCons(xaTrefUnpubWcon(alHead(cs)), acc))
	}
}

// Seeds a sibling impl's effect record from its meta2 slot 6 (absent: every effect parameter pure).
func xaTrefSeedImpl(f any, tlow any, trec any, pats any, tys any, ctx any) any {
	s := xaNthSafe(6, f)
	n := xaListLen(xaTrefTrecEps(trec))
	if ((pairp(s) == nil) || alEqual(n, 0)) {
		return ctx
	} else if pairp(nth(4, f)) {
		return xaAvlPut(
			alCat("pe:", xaTrK2(tlow, xaTrmpPatternsComp(pats, nil))),
			[]any{
				nth(1, s),
				xaTrefPad(xaTrefUnpubSets(nth(2, s), nil), n, nil),
				xaTrefUnpubWcons(nth(3, s), nil),
			},
			ctx,
		)
	} else {
		return xaAvlPut(
			alCat("ie:", xaTrK2(tlow, xaTrmpTupleIdent(tys))),
			xaTrefPad(xaTrefUnpubSets(nth(2, s), nil), n, nil),
			ctx,
		)
	}
}

// Reads a published compound constraint type argument back into a type datum (nil when it does not parse).
func xaTrefReadType(s any) any {
	fs := xaStdParseLisp(s)
	if pairp(fs) {
		return alHead(fs)
	} else {
		return nil
	}
}

// Interface-wide Wave-T18 marker rule: interface items carrying a 9-element `__xa_trait_meta2` or 7-element
// `__xa_impl_meta2` record must also carry `(__xa_xif_feat "t18")` (a pre-Wave-T18 producer never writes one).
func xaTrefChkItemsT18(items any, need any, have any) any {
	if (pairp(items) == nil) {
		if (alTruthy(need) && (have == nil)) {
			panic("Malformed XAO interface meta item")
		} else {
			return true
		}
	} else {
		it := alHead(items)
		m := func() any { if (alTruthy(xaXifItemKindP(it, "xif-meta")) && pairp(alTail(it))) { return nth(1, it) }; return nil }()
		return xaTrefChkItemsT18(
			alTail(items),
			alOr(need, func() any { return xaTrefMetaEffP(m) }),
			alOr(
				have,
				func() any {
					return alAnd(xaTrdynHeadP(m, "__xa_xif_feat"), func() any { return alEqual(alTail(m), []any{"t18"}) })
				},
			),
		)
	}
}

// Effect arguments a trait's `:super` entries pass, `((super-low E ...) ...)` (entries without any omitted): each
// argument is a capability set or one of the declaring trait's effect parameters, at most the supertrait's own
// effect parameter count. A missing trailing argument is `!pure`.
func xaTrefSuperEffs(es any, eps any, disp any, ctx any, acc any) any {
	if (pairp(es) == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		effs := func() any { if (pairp(e) && pairp(alTail(e))) { return alTail(xaTrefSplitArgs(alTail(e))) }; return nil }()
		if (effs == nil) {
			return xaTrefSuperEffs(alTail(es), eps, disp, ctx, acc)
		} else {
			slow := stringDowncase(alStr(alHead(e)))
			srec := xaTrmpTrec(slow, ctx)
			_n := func() any {
				if (xaListLen(effs) > xaListLen(xaTrefTrecEps(srec))) {
					panic(xaFfiJoinStrs(
				[]any{
					"Trait error: supertrait ",
					slow,
					" of trait ",
					stringDowncase(disp),
					" gives more effect arguments than trait ",
					slow,
					" declares",
				},
				"",
			))
				} else {
					return true
				}
			}()
			_v := xaTrefChkSuperArgs(effs, eps, disp)
			return xaTrefSuperEffs(alTail(es), eps, disp, ctx, alCons(alCons(slow, effs), acc))
		}
	}
}

// Fails unless every supertrait effect argument names only capabilities and the declaring trait's parameters.
func xaTrefChkSuperArgs(effs any, eps any, disp any) any {
	if (effs == nil) {
		return true
	} else if (xaTrefEffargP(alHead(effs)) == nil) {
		panic(alCat("Trait error: malformed supertrait effect argument in trait ", stringDowncase(disp)))
	} else if (xaTrefEffOkAllP(
		func() any { if pairp(alHead(effs)) { return alHead(effs) }; return []any{alHead(effs)} }(),
		eps,
	) == nil) {
		panic(alCat("Trait error: supertrait effect argument names an undeclared effect variable in trait ", stringDowncase(disp)))
	} else {
		return xaTrefChkSuperArgs(alTail(effs), eps, disp)
	}
}

// Tests whether every token of an effect list is a capability, `!pure` or one of `eps`.
func xaTrefEffOkAllP(xs any, eps any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaTrefEffOkP(stringDowncase(alStr(alHead(xs))), eps)) {
		return xaTrefEffOkAllP(alTail(xs), eps)
	} else {
		return nil
	}
}

// The trait effect slot `(eps variances)` extended with its supertrait effect arguments: a parameter passed to
// a supertrait becomes invariant (its variance there is the supertrait's, composed conservatively).
func xaTrefWithSuperEffs(eff any, seffs any) any {
	if ((eff == nil) || (seffs == nil)) {
		return eff
	} else {
		return []any{alHead(eff), xaTrefInvMapped(alHead(eff), nth(1, eff), seffs, nil), seffs}
	}
}

// Variances with every parameter a supertrait entry mentions set to `inv`.
func xaTrefInvMapped(eps any, vars any, seffs any, acc any) any {
	if ((eps == nil) || (vars == nil)) {
		return reverse(acc)
	} else {
		return xaTrefInvMapped(
			alTail(eps),
			alTail(vars),
			seffs,
			alCons(func() any { if alTruthy(xaTrefSeffsMentionP(seffs, stringDowncase(alStr(alHead(eps))))) { return "inv" }; return alHead(vars) }(), acc),
		)
	}
}

// Tests whether any supertrait effect argument mentions one parameter name.
func xaTrefSeffsMentionP(seffs any, nm any) any {
	if (seffs == nil) {
		return nil
	} else if alTruthy(xaTrefMentionsNameP(alTail(alHead(seffs)), nm)) {
		return true
	} else {
		return xaTrefSeffsMentionP(alTail(seffs), nm)
	}
}

// Tests whether a datum mentions a bang symbol or string spelled `nm`.
func xaTrefMentionsNameP(x any, nm any) any {
	return xaStrInListP(nm, xaTrefEvarSyms([]any{x}, nil))
}

// Supertrait effect arguments a trait record carries, `((super-low E ...) ...)`.
func xaTrefTrecSeffs(trec any) any {
	s := xaTrefTrecEff(trec)
	if (pairp(s) && pairp(alTail(s))) {
		return xaNthSafe(2, s)
	} else {
		return nil
	}
}

// Sets of a supertrait `tlow` at `keys` derived from an in-scope constraint on one of its subtraits (rule 15): the
// subtrait's constraint sets substituted into the effect arguments its `:super` entry passes; `'none` when no
// in-scope constraint reaches it.
func xaTrefSuperScope(tlow any, keys any, econs any, all any, ctx any) any {
	if (econs == nil) {
		return alSym("none")
	} else {
		w := alHead(econs)
		trec := xaTrmpTrec(alHead(w), ctx)
		hit := func() any { if (trec == nil) { return nil }; return xaAirH2lTrapFind(tlow, xaTrefTrecSeffs(trec)) }()
		srec := func() any { if alTruthy(hit) { return xaTrmpTrec(tlow, ctx) }; return nil }()
		ok := alAnd(
			hit,
			func() any {
				return alAnd(srec, func() any { return alEqual(keys, xaTrmpKeys(nth(1, w), nil)) })
			},
		)
		if alTruthy(ok) {
			sigma := xaTrefMkSigma(xaTrefTrecEps(trec), nth(2, w), nil)
			return xaTrefPad(xaTrefEffargSetsS(alTail(hit), sigma, nil), xaListLen(xaTrefTrecEps(srec)), nil)
		} else {
			return xaTrefSuperScope(tlow, keys, alTail(econs), all, ctx)
		}
	}
}

// Normal-form sets of raw effect arguments under `sigma`.
func xaTrefEffargSetsS(es any, sigma any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaTrefEffargSetsS(
			alTail(es),
			sigma,
			alCons(xaTrefNorm(
				func() any { if pairp(alHead(es)) { return alHead(es) }; return []any{alHead(es)} }(),
				sigma,
			), acc),
		)
	}
}

