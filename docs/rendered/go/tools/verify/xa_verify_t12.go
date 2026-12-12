// [Alien pure view (go) | 173 fns, 0 structs | 0 effectful]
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

// Recognize any one-argument (quote X) form in type position so a non-symbol datum such as '3 or '(a b) is
// diagnosed as a bad singleton symbol type instead of falling through to the generic invalid-type message.
// Wave-T12 resource bounds. A closed symbol union is sorted by insertion and a refinement's predicates each
// become a contract clause, so both are quadratic in the pipeline downstream: cap them so a pathological
// annotation fails closed with a clear message instead of running the verifier out of time.
func xanT12MaxUnionArms() any {
	return 512
}

// Longest chain of refinement aliases that may be closed over, matching the depth cap alien-lean and
// alien-opt already apply to alias chains.
func xanT12MaxRefDepth() any {
	return 32
}

// Most predicates one refinement may declare, each of which becomes its own implicit contract clause.
func xanT12MaxRefPreds() any {
	return 64
}

func xanT12QuotedP(x any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				xanProperListP(x),
				func() any {
					return (alEq(alHead(x), alSym("quote")) && (xanProperListLen(alTail(x)) == 1))
				},
			)
		},
	)
}

// A singleton symbol literal type 'ok: a quoted real symbol with a non-empty name, never nil, t, a list, a
// string or a number, matching the Wave-T12 grammar lock.
func xanT12SymlitP(x any) any {
	return alAnd(
		xanT12QuotedP(x),
		func() any {
			return alAnd(
				xanNameSymP(alHead(alTail(x))),
				func() any {
					return (alLen(alStr(alHead(alTail(x)))) > 0)
				},
			)
		},
	)
}

// Member name of a singleton symbol literal type, case-folded exactly as the reader interns symbols.
func xanT12SymlitName(x any) any {
	return stringDowncase(alStr(alHead(alTail(x))))
}

// True when at least one arm of a union is a quoted form, which switches the union onto the singleton-symbol path.
func xanT12AnyQuotedP(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xanT12QuotedP(alHead(xs))) {
		return true
	} else {
		return xanT12AnyQuotedP(alTail(xs))
	}
}

// True when every quoted arm of a union is a well-formed singleton symbol literal; non-quoted arms pass through.
func xanT12QuotedArmsOkP(xs any) any {
	if (!pairp(xs)) {
		return true
	} else if (alTruthy(xanT12QuotedP(alHead(xs))) && (!alTruthy(xanT12SymlitP(alHead(xs))))) {
		return nil
	} else {
		return xanT12QuotedArmsOkP(alTail(xs))
	}
}

// Collect the sorted de-duplicated member names of a type's singleton symbol arms, failing closed on a repeat so
// a union can never silently drop an arm.
func xanT12SymlitNames(xs any, acc any) any {
	if (!pairp(xs)) {
		return alCons(true, acc)
	} else if (xanProperListLen(acc) > xanT12MaxUnionArms()) {
		return alCons(nil, alCat("Singleton symbol union exceeds the ", alStr(xanT12MaxUnionArms()), " arm cap"))
	} else if (!alTruthy(xanT12SymlitP(alHead(xs)))) {
		return xanT12SymlitNames(alTail(xs), acc)
	} else {
		nm := xanT12SymlitName(alHead(xs))
		if alTruthy(member(nm, acc)) {
			return alCons(nil, alCat("Duplicate singleton symbol union arm '", nm, "'"))
		} else {
			return xanT12SymlitNames(alTail(xs), xanInsertStrSorted(nm, acc))
		}
	}
}

// Drop the singleton symbol arms of a union so the pre-existing ordinary member validator sees only ordinary types.
func xanT12DropQuoted(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xanT12DropQuoted(
			alTail(xs),
			func() any { if alTruthy(xanT12QuotedP(alHead(xs))) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Gate the singleton symbol arms of a (or ...) type: every quoted arm must be a real symbol literal, the arms
// must be pairwise distinct, and they are only admitted where the caller discharges the membership fact
// (parameter, return, field and alias positions, never nested inside a container).
func xanT12OrSymlitsOkP(xs any, allowSymlit any) any {
	if (!alTruthy(xanT12AnyQuotedP(xs))) {
		return true
	} else {
		return alAnd(
			(!(allowSymlit == nil)),
			func() any {
				return alAnd(
					xanT12QuotedArmsOkP(xs),
					func() any {
						return (!(alHead(xanT12SymlitNames(xs, nil)) == nil))
					},
				)
			},
		)
	}
}

// True for a type expression that is exactly a CLOSED singleton symbol union: 'ok, or an (or ...) whose arms are
// all singleton symbol literals. Only a closed union carries a membership fact and drives case exhaustiveness.
func xanT12ClosedSymsetTypeP(ty any) any {
	if alTruthy(xanT12SymlitP(ty)) {
		return true
	} else if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "or") &&
		(xanProperListLen(alTail(ty)) >= 2)) {
		return alAnd(
			xanT12QuotedArmsOkP(alTail(ty)),
			func() any {
				return ((xanT12DropQuoted(alTail(ty), nil) == nil) &&
					(!(alHead(xanT12SymlitNames(alTail(ty), nil)) == nil)))
			},
		)
	} else {
		return nil
	}
}

// Sorted de-duplicated member names of a closed singleton symbol type, or nil when the type is not one.
func xanT12ClosedSymsetNames(ty any) any {
	if alTruthy(xanT12SymlitP(ty)) {
		return []any{xanT12SymlitName(ty)}
	} else if alTruthy(xanT12ClosedSymsetTypeP(ty)) {
		r := xanT12SymlitNames(alTail(ty), nil)
		if (alHead(r) == nil) {
			return nil
		} else {
			return alTail(r)
		}
	} else {
		return nil
	}
}

// Build the internal singleton-symbol-union kind from an already sorted de-duplicated member-name list.
func xanT12SymsetKind(names any) any {
	if (names == nil) {
		return nil
	} else {
		return alCons(alSym("symset"), names)
	}
}

// True for a singleton-symbol-union semantic kind: declared `(symset "a" ...)` or inferred/narrowed `(symset-inf "a" ...)`.
func xanT12SymsetKP(k any) any {
	return (pairp(k) &&
		(alEq(alHead(k), alSym("symset")) || alEq(alHead(k), alSym("symset-inf"))) &&
		pairp(alTail(k)) &&
		stringp(alHead(alTail(k))))
}

// True when a singleton-symbol-union kind comes from inference or flow narrowing rather than a declared annotation.
func xanT12SymsetInfP(k any) any {
	return (pairp(k) &&
		alEq(alHead(k), alSym("symset-inf")) &&
		pairp(alTail(k)) &&
		stringp(alHead(alTail(k))))
}

// A singleton-symbol-union value is exactly a symbol at runtime, so every runtime value-shape query views one as
// a plain sym; the closed membership refinement rides on the implicit requires fact, never on the runtime shape.
func xanT12SymView(k any) any {
	if alTruthy(xanT12SymsetKP(k)) {
		return alSym("sym")
	} else {
		return k
	}
}

// Semantic kind of a quoted symbol literal VALUE: an inferred singleton set holding that symbol, so a literal
// flows into a declared singleton or closed-union type while staying open under a catch-all `case`.
func xanT12SymLitKind(qv any) any {
	if alTruthy(xanNameSymP(qv)) {
		return alCons(alSym("symset-inf"), []any{stringDowncase(alStr(qv))})
	} else {
		return alSym("sym")
	}
}

// True when every member of one sorted name list also appears in the other, the only direction along which a
// singleton symbol union flows into another.
func xanT12NamesSubsetP(as any, bs any) any {
	if (as == nil) {
		return true
	} else if alTruthy(member(alHead(as), bs)) {
		return xanT12NamesSubsetP(alTail(as), bs)
	} else {
		return nil
	}
}

// Collect the member names of every symset kind in a flattened union member list, merged and sorted.
func xanT12CollectSymsetNames(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else if alTruthy(xanT12SymsetKP(alHead(ks))) {
		return xanT12CollectSymsetNames(alTail(ks), xanT12MergeNames(alTail(alHead(ks)), acc))
	} else {
		return xanT12CollectSymsetNames(alTail(ks), acc)
	}
}

// Fold one sorted name list into another, keeping the result sorted and de-duplicated.
func xanT12MergeNames(ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xanT12MergeNames(alTail(ns), xanInsertStrSorted(alHead(ns), acc))
	}
}

// Drop every symset member from a flattened union member list, preserving the order of the ordinary members.
func xanT12DropSymsets(ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xanT12DropSymsets(
			alTail(ks),
			func() any { if alTruthy(xanT12SymsetKP(alHead(ks))) { return acc }; return alCons(alHead(ks), acc) }(),
		)
	}
}

// Merge every singleton-symbol member of a flattened union into ONE symset kind, so a closed union collapses to a
// single symset and a mixed union such as (or 'ok str) keeps exactly one symset member beside its ordinary ones.
func xanT12MergeSymsets(ks any) any {
	names := xanT12CollectSymsetNames(ks, nil)
	if (names == nil) {
		return ks
	} else {
		return alCons(alCons(alSym("symset"), names), xanT12DropSymsets(ks, nil))
	}
}

// Build the eq test one union arm contributes to a subject's membership fact.
func xanT12SymEq(subj any, nm any) any {
	return []any{alSym("eq"), subj, []any{alSym("quote"), alSym(nm)}}
}

// Build the per-arm eq tests of a closed union's membership fact, in sorted member order.
func xanT12SymEqs(subj any, names any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xanT12SymEqs(subj, alTail(names), alCons(xanT12SymEq(subj, alHead(names)), acc))
	}
}

// Build the membership fact a closed singleton symbol type asserts about a subject term: a single eq test, or the
// disjunction of the eq tests of the union's arms. This is the whole proof content of feature #4.
func xanT12SymsetFact(subj any, names any) any {
	if (names == nil) {
		return nil
	} else if (alTail(names) == nil) {
		return xanT12SymEq(subj, alHead(names))
	} else {
		return alCons(alSym("or"), xanT12SymEqs(subj, names, nil))
	}
}

// Membership fact contributed by one declared type when it is a closed singleton symbol type, else nil.
func xanT12SymsetTypeFact(ty any, subj any) any {
	ns := xanT12ClosedSymsetNames(ty)
	if (ns == nil) {
		return nil
	} else {
		return xanT12SymsetFact(subj, ns)
	}
}

// Collect, in parameter order, the membership facts a pure function's singleton symbol parameter types assume,
// mirroring the literal length index: the entry guard establishes them, so assuming them is sound.
func xanT12SymsetParamFacts(names any, types any, acc any) any {
	if ((names == nil) || (types == nil)) {
		return reverse(acc)
	} else {
		f := xanT12SymsetTypeFact(alHead(types), alHead(names))
		return xanT12SymsetParamFacts(
			alTail(names),
			alTail(types),
			func() any { if (f == nil) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Build the membership obligation a singleton symbol return type adds, so the result is PROVEN to be a member of
// the declared union rather than assumed.
func xanT12SymsetRetEns(ty any) any {
	f := xanT12SymsetTypeFact(ty, alSym("result"))
	if (f == nil) {
		return nil
	} else {
		return []any{f}
	}
}

// True for a case clause head that is the catch-all marker t or else, which always satisfies coverage.
func xanT12CaseDefaultP(keys any) any {
	return (alEq(keys, alSym("else")) || alEq(keys, true))
}

// Normalize one case clause head into its list of literal key datums, matching the reader's key-list form.
func xanT12CaseKeyList(keys any) any {
	if pairp(keys) {
		return keys
	} else if (keys == nil) {
		return nil
	} else {
		return []any{keys}
	}
}

// True when any clause of a case is the t/else catch-all.
func xanT12CaseHasDefaultP(cls any) any {
	if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && alTruthy(xanT12CaseDefaultP(alHead(alHead(cls))))) {
		return true
	} else {
		return xanT12CaseHasDefaultP(alTail(cls))
	}
}

// Reject every case key that can never match a symbol-kinded scrutinee. A quoted key is the two-element LIST
// (quote s) at runtime (case keys are unevaluated datums), so it never equals a symbol: it is named explicitly so
// the author writes the bare key instead of getting a vacuously unreachable arm.
func xanT12CaseCheckKeys(ks any, names any) any {
	if (!pairp(ks)) {
		return alCons(true, nil)
	} else if alTruthy(xanT12QuotedP(alHead(ks))) {
		return alCons(nil, alCat("Quoted-symbol case key ", alStr(alHead(ks)), " can never match a symbol scrutinee (case keys are literal datums, so it is the list (quote ", alStr(alHead(alTail(alHead(ks)))), ")); write the bare key (", alStr(alHead(alTail(alHead(ks)))), " ...)"))
	} else if (!symbolp(alHead(ks))) {
		return alCons(nil, alCat("Case key ", alStr(alHead(ks)), " can never match a symbol scrutinee"))
	} else if ((!(names == nil)) && (!(alTruthy(member(stringDowncase(alStr(alHead(ks))), names))))) {
		return alCons(nil, alCat("Unreachable case arm: key '", alStr(alHead(ks)), "' is not a member of the closed symbol union of the scrutinee"))
	} else {
		return xanT12CaseCheckKeys(alTail(ks), names)
	}
}

// Validate every non-default clause of a case over a symbol-kinded scrutinee and accumulate the covered members.
func xanT12CaseScanClauses(cls any, names any, cov any) any {
	if (!pairp(cls)) {
		return alCons(true, cov)
	} else {
		cl := alHead(cls)
		if ((!pairp(cl)) || alTruthy(xanT12CaseDefaultP(alHead(cl)))) {
			return xanT12CaseScanClauses(alTail(cls), names, cov)
		} else {
			return xanLetOk(
				(_k(xanT12CaseCheckKeys(xanT12CaseKeyList(alHead(cl)), names)))(),
				xanT12CaseScanClauses(alTail(cls), names, xanT12CaseAddCov(xanT12CaseKeyList(alHead(cl)), cov)),
			)
		}
	}
}

// Record the union members one clause's key list covers.
func xanT12CaseAddCov(ks any, cov any) any {
	if (!pairp(ks)) {
		return cov
	} else {
		return xanT12CaseAddCov(
			alTail(ks),
			func() any { if symbolp(alHead(ks)) { return alCons(stringDowncase(alStr(alHead(ks))), cov) }; return cov }(),
		)
	}
}

// Name the first member of a closed union no arm covers, or nil when the case is exhaustive.
func xanT12CaseMissing(names any, cov any) any {
	if (names == nil) {
		return nil
	} else if alTruthy(member(alHead(names), cov)) {
		return xanT12CaseMissing(alTail(names), cov)
	} else {
		return alHead(names)
	}
}

// Enforce feature #4's case rules on a scrutinee of symbol kind: declared 2+ member unions keep the
// unreachable-arm check even under a `t`/`else` catch-all, while inferred/narrowed unions (`symset-inf`) and
// lone singletons stay open under a catch-all (still rejecting quoted keys and enforcing coverage without one).
func xanT12CaseSymsetCheck(cls any, sk any) any {
	k := xanStripUtd(sk)
	if alTruthy(xanT12SymsetKP(k)) {
		hasdef := xanT12CaseHasDefaultP(cls)
		isopen := alAnd(
			hasdef,
			func() any {
				return alOr(xanT12SymsetInfP(k), func() any { return (!pairp(alTail(alTail(k)))) })
			},
		)
		chkNames := func() any { if alTruthy(isopen) { return nil }; return alTail(k) }()
		return xanLetOk(
			(cv(xanT12CaseScanClauses(cls, chkNames, nil)))(),
			func() any {
				miss := func() any { if alTruthy(hasdef) { return nil }; return xanT12CaseMissing(alTail(k), cv) }()
				if (miss == nil) {
					return alCons(true, nil)
				} else {
					return alCons(nil, alCat("Non-exhaustive case over closed symbol union: no arm covers '", miss, "' and there is no t/else arm"))
				}
			}(),
		)
	} else if alEq(k, alSym("sym")) {
		return xanT12CaseScanClauses(cls, nil, nil)
	} else {
		return alCons(true, nil)
	}
}

// Drop one symbol name from a sorted symset member list, used by false-branch `(eq x 'nm)` narrowing.
func xanT12DropSymName(ms any, nm any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ms), nm) {
		return xanT12DropSymName(alTail(ms), nm, acc)
	} else {
		return xanT12DropSymName(alTail(ms), nm, alCons(alHead(ms), acc))
	}
}

// Narrow one symbol-kinded variable binding under `(eq v 'nm)` / `(equal v 'nm)` and branch polarity.
func xanT12NarrowSymKind(k any, nm any, polarity any) any {
	utd := xanUtdP(k)
	bk := xanStripUtd(k)
	isopt := (pairp(bk) && alEq(alHead(bk), alSym("opt")))
	in := func() any { if alTruthy(isopt) { return alTail(bk) }; return bk }()
	if alTruthy(xanT12SymsetKP(in)) {
		ms := alTail(in)
		if alTruthy(polarity) {
			if alTruthy(member(nm, ms)) {
				nk := []any{alSym("symset-inf"), nm}
				if alTruthy(utd) {
					return alCons(alSym("utd"), nk)
				} else {
					return nk
				}
			} else {
				return k
			}
		} else {
			rest := xanT12DropSymName(ms, nm, nil)
			if (rest == nil) {
				return k
			} else {
				nk0 := alCons(alSym("symset-inf"), rest)
				nk1 := func() any { if alTruthy(isopt) { return alCons(alSym("opt"), nk0) }; return nk0 }()
				if alTruthy(utd) {
					return alCons(alSym("utd"), nk1)
				} else {
					return nk1
				}
			}
		}
	} else if (alTruthy(polarity) && alEq(in, alSym("sym"))) {
		nk := []any{alSym("symset-inf"), nm}
		if alTruthy(utd) {
			return alCons(alSym("utd"), nk)
		} else {
			return nk
		}
	} else {
		return k
	}
}

// Narrow a local variable in `(env . state)` pairs through an `(eq v 's)` / `(equal 's v)` test.
func xanT12NarrowSymEqEsts(a any, b any, polarity any, ests any, acc any) any {
	v := func() any {
		if (symbolp(a) && alTruthy(xanT12SymlitP(b))) {
			return a
		} else if (symbolp(b) && alTruthy(xanT12SymlitP(a))) {
			return b
		} else {
			return nil
		}
	}()
	nm := func() any {
		if (symbolp(a) && alTruthy(xanT12SymlitP(b))) {
			return xanT12SymlitName(b)
		} else if (symbolp(b) && alTruthy(xanT12SymlitP(a))) {
			return xanT12SymlitName(a)
		} else {
			return nil
		}
	}()
	if ((v == nil) || (nm == nil)) {
		return ests
	} else {
		return xanT12NarrowSymEqLoop(v, nm, polarity, ests, acc)
	}
}

// Worker rewriting `v`'s kind in each `(env . state)` pair.
func xanT12NarrowSymEqLoop(v any, nm any, polarity any, ests any, acc any) any {
	if (ests == nil) {
		return reverse(acc)
	} else {
		es := alHead(ests)
		env := alHead(es)
		st := alTail(es)
		if (!(alHas(env, v))) {
			return xanT12NarrowSymEqLoop(v, nm, polarity, alTail(ests), alCons(es, acc))
		} else {
			bk := alGet(env, v)
			nk := xanT12NarrowSymKind(alTail(bk), nm, polarity)
			return xanT12NarrowSymEqLoop(
				v,
				nm,
				polarity,
				alTail(ests),
				alCons(alCons(alPut(env, v, alCons(alHead(bk), nk)), st), acc),
			)
		}
	}
}

// Every implicit entry assumption a pure function's parameter types contribute, in declaration order: the
// Wave-T9B literal length indexes first, then the Wave-T12 singleton symbol memberships.
func xanT12ImplicitParamFacts(names any, types any) any {
	return xanAppendFast(xanTylenParamFacts(names, types, nil), xanT12SymsetParamFacts(names, types, nil))
}

// Every implicit return obligation a function's return type contributes, so each is PROVEN, never assumed.
func xanT12ImplicitRetEns(ty any) any {
	return xanAppendFast(xanTylenRetEns(ty), xanT12SymsetRetEns(ty))
}

// Term kinds the kernel compares structurally must never distinguish a closed singleton symbol union or refined
// ADT type argument from the runtime kind it refines: the refinement lives in path hypotheses, never in a term's
// runtime kind, so refined and unrefined values stay congruent in the SMT term table.
func xanT12TermKindView(k any) any {
	if alTruthy(xanT12SymsetKP(k)) {
		return alSym("sym")
	} else if alTruthy(xanT12RefKP(k)) {
		return xanT12TermKindView(alHead(alTail(k)))
	} else if (!pairp(k)) {
		return k
	} else {
		return alCons(xanT12TermKindView(alHead(k)), xanT12TermKindView(alTail(k)))
	}
}

// A length slot the verifier admits in a validated type: today's literal index, or a Wave-T12 length VARIABLE
// bound by the enclosing generic def/def- header. A free symbol is rejected, so no length is ever unanchored.
func xanT12TylenSlotP(x any, tpSet any) any {
	return alOr(
		xanTylenLitP(x),
		func() any {
			return alOr(
				alAnd(xanNameSymP(x), func() any { return ((!(tpSet == nil)) && alHas(tpSet, x)) }),
				func() any {
					return xanT21cLinSlotP(x, tpSet)
				},
			)
		},
	)
}

// Length slot as seen when canonicalizing an ALREADY VALIDATED type into a kind, where the binding scope is no
// longer available: the length never enters the kind, so admitting any bound name here loses nothing.
func xanT12TylenSlotKP(x any) any {
	return alOr(
		xanTylenLitP(x),
		func() any {
			return alOr(xanNameSymP(x), func() any { return xanT21cLinShapeP(x) })
		},
	)
}

// The top-level length index expression of a length-indexed vector type, or nil when the type carries none.
func xanT12TylenIndex(ty any) any {
	if (!(pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else {
		bs := xanUnbangTypeStr(alHead(ty))
		n := xanProperListLen(alTail(ty))
		if (alEqual(bs, "vec") && (n == 2)) {
			return nth(2, ty)
		} else if (alTruthy(xanPackedVecBaseP(bs)) && (n == 1)) {
			return alHead(alTail(ty))
		} else {
			return nil
		}
	}
}

// True when a type's top-level length index is a literal, which keeps today's exact Wave-T9B behaviour and
// today's exact error messages (including the hard float-lane rejection).
func xanT12TylenLiteralIndexP(ty any) any {
	return xanTylenLitP(xanT12TylenIndex(ty))
}

// The length VARIABLE a type's top-level index names, or nil when the index is literal, absent or unbound.
func xanT12TylenVar(ty any, tpSet any) any {
	ix := xanT12TylenIndex(ty)
	if (alTruthy(xanNameSymP(ix)) && (!(tpSet == nil)) && alHas(tpSet, ix)) {
		return ix
	} else {
		return nil
	}
}

// The length builtin modelling a length-indexed type's base, or nil for the unmodelled float lanes.
func xanT12TylenOp(ty any) any {
	if (pairp(ty) && symbolp(alHead(ty))) {
		return xanTylenLenOp(xanUnbangTypeStr(alHead(ty)))
	} else {
		return nil
	}
}

// Drop the top-level length index from a type so the remaining positions can be scanned for ordinary type
// parameter uses; this is how a header symbol used as BOTH a length and an element type is caught.
func xanT12StripLenIndex(ty any) any {
	if (!(pairp(ty) && alTruthy(xanProperListP(ty)) && symbolp(alHead(ty)))) {
		return ty
	} else {
		bs := xanUnbangTypeStr(alHead(ty))
		n := xanProperListLen(alTail(ty))
		if (alEqual(bs, "vec") && (n == 2)) {
			return []any{alHead(ty), alHead(alTail(ty))}
		} else if (alTruthy(xanPackedVecBaseP(bs)) && (n == 1)) {
			return []any{alHead(ty)}
		} else {
			return ty
		}
	}
}

// Collect every bound type parameter a type expression mentions, with an explicit stack so deep types are safe.
func xanT12TvarsLoop(stk any, tps any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (symbolp(e) && (!(member(e, tps) == nil))) {
			return xanT12TvarsLoop(rem, tps, alCons(e, acc))
		} else if pairp(e) {
			return xanT12TvarsLoop(alCons(alHead(e), alCons(alTail(e), rem)), tps, acc)
		} else {
			return xanT12TvarsLoop(rem, tps, acc)
		}
	}
}

// Collect the type parameters a signature uses in ordinary (non length-slot) positions.
func xanT12ElemTvars(tys any, tps any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xanT12ElemTvars(
			alTail(tys),
			tps,
			xanT12TvarsLoop([]any{xanT12StripLenIndex(alHead(tys))}, tps, acc),
		)
	}
}

// Name the first header parameter used BOTH as a vector length index and as an ordinary type parameter, which
// the Wave-T12 grammar forbids outright, or nil when the signature is clean.
func xanT12VlenTvarConflict(tys any, tps any, tpSet any) any {
	return xanT12FirstMember(xanT12LenTvars(tys, tpSet, nil), xanT12ElemTvars(tys, tps, nil))
}

// Collect the type parameters a signature uses as top-level vector length indexes.
func xanT12LenTvars(tys any, tpSet any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xanT12LenTvars(alTail(tys), tpSet, xanT21cTypeLenVars(alHead(tys), tpSet, acc))
	}
}

// First element of one list that also occurs in the other, or nil when the two are disjoint.
func xanT12FirstMember(xs any, ys any) any {
	if (xs == nil) {
		return nil
	} else if (!(member(alHead(xs), ys) == nil)) {
		return alHead(xs)
	} else {
		return xanT12FirstMember(alTail(xs), ys)
	}
}

// Collect, in declaration order, the (name . len-op) pairs of the parameters a length variable indexes on a base
// whose length the verifier models; float lanes are skipped because no fact about them could ever be discharged.
func xanT12VlenAnchors(names any, types any, nv any, tpSet any, acc any) any {
	if ((names == nil) || (types == nil)) {
		return reverse(acc)
	} else {
		v := xanT12TylenVar(alHead(types), tpSet)
		op := xanT12TylenOp(alHead(types))
		return xanT12VlenAnchors(
			alTail(names),
			alTail(types),
			nv,
			tpSet,
			func() any { if ((!(v == nil)) && alEq(v, nv) && (!(op == nil))) { return alCons(alCons(alHead(names), op), acc) }; return acc }(),
		)
	}
}

// Build the entry length-equality preconditions one length variable contributes: every later indexed parameter
// must have the same modelled length as the anchor. Only the RELATION is assumed, never an absolute length,
// which is exactly what the compiler's runtime entry guard establishes.
func xanT12VlenEqs(anchor any, rest any, acc any) any {
	if (rest == nil) {
		return reverse(acc)
	} else {
		return xanT12VlenEqs(
			anchor,
			alTail(rest),
			alCons([]any{
				alSym("="),
				[]any{alTail(alHead(rest)), alHead(alHead(rest))},
				[]any{alTail(anchor), alHead(anchor)},
			}, acc),
		)
	}
}

// Build the implicit requires and ensures one length variable of a signature contributes, failing closed when the
// variable reaches the return type with no modelled anchor parameter to discharge it against.
func xanT12VlenOne(names any, types any, retTy any, nv any, tpSet any, ctx any) any {
	anchors := xanT12VlenAnchors(names, types, nv, tpSet, nil)
	retV := xanT12TylenVar(retTy, tpSet)
	retOp := xanT12TylenOp(retTy)
	retHas := ((!(retV == nil)) && alEq(retV, nv))
	if (alTruthy(retHas) && (anchors == nil)) {
		return alCons(nil, alCat("Length variable '", alStr(nv), "' appears in the return type of ", ctx, " with no modelled anchor parameter to discharge it"))
	} else if (alTruthy(retHas) && (retOp == nil)) {
		return alCons(nil, alCat("Length variable '", alStr(nv), "' appears in the return type of ", ctx, " on an unmodelled float lane, where no length obligation can be discharged"))
	} else {
		return alCons(true, alCons(xanT12VlenEqs(alHead(anchors), alTail(anchors), nil), func() any {
			if (alTruthy(retHas) && (!(retOp == nil))) {
				return []any{
					[]any{
						alSym("="),
						[]any{retOp, alSym("result")},
						[]any{alTail(alHead(anchors)), alHead(alHead(anchors))},
					},
				}
			} else {
				return nil
			}
		}()))
	}
}

// Fold the implicit length contracts of every length variable of a signature into one (requires . ensures) pair.
func xanT12VlenFold(names any, types any, retTy any, tps any, tpSet any, ctx any, reqs any, ens any) any {
	if (tps == nil) {
		return alCons(true, alCons(reverse(reqs), reverse(ens)))
	} else {
		return xanLetOk(
			(r(xanT12VlenOne(names, types, retTy, alHead(tps), tpSet, ctx)))(),
			xanT12VlenFold(
				names,
				types,
				retTy,
				alTail(tps),
				tpSet,
				ctx,
				xanRevAppend(alHead(r), reqs),
				xanRevAppend(alTail(r), ens),
			),
		)
	}
}

// Whole-signature entry point for feature #5: reject a header symbol used as both a length index and an element
// type, then return the implicit length preconditions and the implicit length return obligation.
func xanT12VlenSigFacts(names any, types any, retTy any, tps any, ctx any) any {
	if alTruthy(xanT21cSigHasCompoundP(types, retTy)) {
		return xanT21cVlenSigFacts(names, types, retTy, tps, xanModBindSyms(tps, map[any]any{}), ctx)
	} else if (tps == nil) {
		return alCons(true, alCons(nil, nil))
	} else {
		tpSet := xanModBindSyms(tps, map[any]any{})
		allTys := func() any { if (retTy == nil) { return types }; return append(types, []any{retTy}) }()
		bad := xanT12VlenTvarConflict(allTys, tps, tpSet)
		if (!(bad == nil)) {
			return alCons(nil, alCat("Type parameter '", alStr(bad), "' of ", ctx, " is used as both a vector length index and an element type"))
		} else {
			return xanT12VlenFold(names, types, retTy, tps, tpSet, ctx, nil, nil)
		}
	}
}

// Bind every length-only type parameter of a callee to a placeholder kind so signature instantiation resolves
// each formal: a length carries no value kind, and its agreement is enforced by the implicit entry precondition
// plus the static call-site length check, never by kind inference.
func xanT12BindLengthTps(ptypes any, retTy any, tps any, bind any) any {
	tpSet := xanModBindSyms(tps, map[any]any{})
	return xanT12BindLenLoop(
		xanT12LenTvars(
			func() any { if (retTy == nil) { return ptypes }; return append(ptypes, []any{retTy}) }(),
			tpSet,
			nil,
		),
		bind,
	)
}

// Seed one placeholder binding per length variable that unification left unconstrained.
func xanT12BindLenLoop(lvs any, bind any) any {
	if (lvs == nil) {
		return bind
	} else {
		return xanT12BindLenLoop(
			alTail(lvs),
			func() any { if alHas(bind, alHead(lvs)) { return bind }; return alPut(bind, alHead(lvs), alSym("int")) }(),
		)
	}
}

// Static length descriptor of one caller parameter: a literal length taken from its declared type, or a rigid
// length variable the caller's own header binds. Anything else stays UNKNOWN and is simply left to the ordinary
// proof obligation, so an unknown never makes a call pass vacuously.
func xanT12CallerDescrs(names any, types any, tpSet any, acc any) any {
	if ((names == nil) || (types == nil)) {
		return acc
	} else {
		ix := xanT12TylenIndex(alHead(types))
		d := func() any {
			if alTruthy(xanTylenLitP(ix)) {
				return alCons(alSym("lit"), ix)
			} else if (alTruthy(xanNameSymP(ix)) && (!(tpSet == nil)) && alHas(tpSet, ix)) {
				return alCons(alSym("rigid"), ix)
			} else {
				return nil
			}
		}()
		return xanT12CallerDescrs(
			alTail(names),
			alTail(types),
			tpSet,
			func() any { if (d == nil) { return acc }; return alPut(acc, alHead(names), d) }(),
		)
	}
}

// Render a static length descriptor for a call-site mismatch message.
func xanT12DescrStr(d any) any {
	if alEq(alHead(d), alSym("lit")) {
		return alStr(alTail(d))
	} else {
		return alCat("rigid ", alStr(alTail(d)))
	}
}

// Collect the known static descriptors a call site binds to one callee length variable, in argument order.
func xanT12CallDescrs(ptypes any, args any, nv any, tpSet any, denv any, acc any) any {
	if ((ptypes == nil) || (args == nil)) {
		return reverse(acc)
	} else {
		v := xanT12TylenVar(alHead(ptypes), tpSet)
		d := func() any { if (symbolp(alHead(args)) && (!(denv == nil)) && alHas(denv, alHead(args))) { return alGet(denv, alHead(args)) }; return nil }()
		return xanT12CallDescrs(
			alTail(ptypes),
			alTail(args),
			nv,
			tpSet,
			denv,
			func() any { if ((!(v == nil)) && alEq(v, nv) && (!(d == nil))) { return alCons(d, acc) }; return acc }(),
		)
	}
}

// Reject a call that would instantiate one length variable two different ways; equality is transitive, so
// comparing consecutive descriptors is enough to force the whole list to agree.
func xanT12DescrsAgree(ds any, nv any, fname any) any {
	if ((ds == nil) || (alTail(ds) == nil)) {
		return alCons(true, nil)
	} else if alEqual(alHead(ds), alHead(alTail(ds))) {
		return xanT12DescrsAgree(alTail(ds), nv, fname)
	} else {
		return alCons(nil, alCat("Call to ", alStr(fname), " instantiates length variable '", alStr(nv), "' two different ways: ", xanT12DescrStr(alHead(ds)), " and ", xanT12DescrStr(alHead(alTail(ds)))))
	}
}

// Check every length variable one call instantiates.
func xanT12CallCheckTps(tps any, ptypes any, args any, tpSet any, denv any, fname any) any {
	if (tps == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(_u(xanT12CallFloatCheck(alHead(tps), ptypes, args, tpSet, denv, fname)))(
				_r(
					xanT12DescrsAgree(
						xanT12CallDescrs(ptypes, args, alHead(tps), tpSet, denv, nil),
						alHead(tps),
						fname,
					),
				),
			),
			xanT12CallCheckTps(alTail(tps), ptypes, args, tpSet, denv, fname),
		)
	}
}

// Count, for one callee length variable, how many argument positions it binds, how many of those sit on a base
// whose length the verifier models, and how many arguments have no statically known length descriptor.
func xanT12CallLaneStats(ptypes any, args any, nv any, tpSet any, denv any, total any, modelled any, unknown any) any {
	if ((ptypes == nil) || (args == nil)) {
		return []any{total, modelled, unknown}
	} else {
		v := xanT12TylenVar(alHead(ptypes), tpSet)
		if ((v == nil) || (!(alEq(v, nv)))) {
			return xanT12CallLaneStats(alTail(ptypes), alTail(args), nv, tpSet, denv, total, modelled, unknown)
		} else {
			return xanT12CallLaneStats(
				alTail(ptypes),
				alTail(args),
				nv,
				tpSet,
				denv,
				alWrap((total + 1)),
				func() any { if (xanT12TylenOp(alHead(ptypes)) == nil) { return modelled }; return alWrap((modelled + 1)) }(),
				func() any { if (symbolp(alHead(args)) && (!(denv == nil)) && alHas(denv, alHead(args))) { return unknown }; return alWrap((unknown + 1)) }(),
			)
		}
	}
}

// A length variable carried ONLY by unmodelled float lanes contributes no implicit precondition, so no proof
// obligation would catch a disagreement the static descriptors cannot see. Such a call therefore fails closed
// unless every argument bound to that variable has a statically known length.
func xanT12CallFloatCheck(nv any, ptypes any, args any, tpSet any, denv any, fname any) any {
	st := xanT12CallLaneStats(ptypes, args, nv, tpSet, denv, 0, 0, 0)
	if ((alAt(st, 0) >= 2) && (alAt(st, 1) == 0) && (alAt(st, 2) > 0)) {
		return alCons(nil, alCat("Call to ", alStr(fname), " binds length variable '", alStr(nv), "' only to unmodelled float lanes, where no length obligation exists, and cannot tell the", " argument lengths apart statically"))
	} else {
		return alCons(true, nil)
	}
}

// Last element of a non-empty proper list, which is a let binding's right-hand side under every spelling.
func xanT12LastOf(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xanT12LastOf(alTail(xs))
	}
}

// Right-hand sides of a let binding list, which are still scanned for calls under the OUTER environment.
func xanT12LetRhss(bnds any, acc any) any {
	if (!pairp(bnds)) {
		return reverse(acc)
	} else {
		b := alHead(bnds)
		return xanT12LetRhss(
			alTail(bnds),
			func() any { if (pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) >= 2)) { return alCons(xanT12LastOf(b), acc) }; return acc }(),
		)
	}
}

// Extend the call-site descriptor environment with let-bound aliases of a parameter, so renaming a vector
// cannot hide a length disagreement from the static check. Every binding resolves against the OUTER
// environment, which is exact for `let` and conservative (more UNKNOWN, never less) for `let*`.
func xanT12LetDenv(bnds any, denv any, acc any) any {
	if (!pairp(bnds)) {
		return acc
	} else {
		b := alHead(bnds)
		return xanT12LetDenv(
			alTail(bnds),
			denv,
			func() any {
				if (pairp(b) &&
					alTruthy(xanProperListP(b)) &&
					(xanProperListLen(b) >= 2) &&
					alTruthy(xanNameSymP(alHead(b))) &&
					symbolp(xanT12LastOf(b)) &&
					(!(denv == nil)) &&
					alHas(denv, xanT12LastOf(b))) {
					return alPut(acc, alHead(b), alGet(denv, xanT12LastOf(b)))
				} else {
					return acc
				}
			}(),
		)
	}
}

// Check one call form against the callee's length variables.
func xanT12CheckOneCall(hd any, args any, fnmap any, denv any) any {
	d := alGet(fnmap, hd)
	tps := alAt(d, 10)
	if (tps == nil) {
		return alCons(true, nil)
	} else {
		return xanT12CallCheckTps(tps, alAt(d, 2), args, xanModBindSyms(tps, map[any]any{}), denv, hd)
	}
}

// Walk a caller's expressions for calls whose length variables the call site would instantiate two different
// ways. Quoted data is skipped so a datum never looks like a call.
func xanT12WalkCalls(stk any, fnmap any, denv any) any {
	if (stk == nil) {
		return alCons(true, nil)
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if ((!pairp(e)) || (!alTruthy(xanProperListP(e)))) {
			return xanT12WalkCalls(rem, fnmap, denv)
		} else if alEq(alHead(e), alSym("quote")) {
			return xanT12WalkCalls(rem, fnmap, denv)
		} else if (symbolp(alHead(e)) &&
			(alEq(alHead(e), alSym("let")) ||
				alEq(alHead(e), alSym("let*")) ||
				alEq(alHead(e), alSym("par-let"))) &&
			(xanProperListLen(e) >= 2) &&
			alTruthy(xanProperListP(alHead(alTail(e))))) {
			return xanLetOk(
				(_r(xanT12WalkCalls(xanT12LetRhss(alHead(alTail(e)), nil), fnmap, denv)))(_b(xanT12WalkCalls(alTail(alTail(e)), fnmap, xanT12LetDenv(alHead(alTail(e)), denv, denv)))),
				xanT12WalkCalls(rem, fnmap, denv),
			)
		} else if (symbolp(alHead(e)) && (!(fnmap == nil)) && alHas(fnmap, alHead(e))) {
			return xanLetOk(
				(_c(xanT12CheckOneCall(alHead(e), alTail(e), fnmap, denv)))(),
				xanT12WalkCalls(xanAppendFast(alTail(e), rem), fnmap, denv),
			)
		} else {
			return xanT12WalkCalls(xanAppendFast(e, rem), fnmap, denv)
		}
	}
}

// Program-wide entry point for the static call-site length-agreement rule of feature #5.
func xanT12CheckCallVlens(defuns any, fnmap any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		denv := xanT12CallerDescrs(
			alAt(d, 1),
			alAt(d, 2),
			xanModBindSyms(alAt(d, 10), map[any]any{}),
			map[any]any{},
		)
		return xanLetOk(
			(_b(xanT12WalkCalls(alAt(d, 9), fnmap, denv)))(),
			xanT12CheckCallVlens(alTail(defuns), fnmap),
		)
	}
}

// Type heads that build a container, function or union type: a refinement's Base is never one of them, so this
// list is what keeps `(pair i64 (vec i64))` from being mistaken for `(Base binder pred)`.
func xanT12CtorHeadP(s any) any {
	return alOr(
		alEqual(s, "vec"),
		func() any {
			return alOr(
				alEqual(s, "vector"),
				func() any {
					return alOr(
						alEqual(s, "list"),
						func() any {
							return alOr(
								alEqual(s, "pvec"),
								func() any {
									return alOr(
										alEqual(s, "map"),
										func() any {
											return alOr(
												alEqual(s, "pair"),
												func() any {
													return alOr(
														alEqual(s, "fn"),
														func() any {
															return alOr(
																alEqual(s, "function"),
																func() any {
																	return alOr(
																		alEqual(s, "?"),
																		func() any {
																			return alOr(
																				alEqual(s, "or"),
																				func() any {
																					return alOr(
																						alEqual(s, "tuple"),
																						func() any {
																							return alOr(
																								alEqual(s, "values"),
																								func() any {
																									return alOr(
																										alEqual(s, "future"),
																										func() any {
																											return alOr(
																												alEqual(s, "pid"),
																												func() any {
																													return alOr(
																														alEqual(s, "struct"),
																														func() any {
																															return alOr(
																																alEqual(s, "quote"),
																																func() any {
																																	return alOr(alEqual(s, "__xan_nom"), func() any { return xanPackedVecBaseP(s) })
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
				},
			)
		},
	)
}

// True when every element of a list is a pair, which is what a refinement's predicate tail must be.
func xanT12AllPairsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!pairp(alHead(xs))) {
		return nil
	} else {
		return xanT12AllPairsP(alTail(xs))
	}
}

// Recognize the Wave-T12 refinement shape `(Base binder pred1 pred2 ...)`: a proper list of length >= 3 whose
// head names an atomic or 0-arity type (never a container head and never a parameterized declared type), whose
// second element is a fresh binder symbol, and whose tail is one or more predicate pairs.
func xanT12RefineShapeP(ty any, tmap any) any {
	return alAnd(
		pairp(ty),
		func() any {
			return alAnd(
				xanProperListP(ty),
				func() any {
					return alAnd(
						(xanProperListLen(ty) >= 3),
						func() any {
							return alAnd(
								symbolp(alHead(ty)),
								func() any {
									return alAnd(
										(!(alHead(ty) == nil)),
										func() any {
											return alAnd(
												(!(alEq(alHead(ty), true))),
												func() any {
													return alAnd(
														(!alTruthy(xanSymBangP(alHead(ty)))),
														func() any {
															return alAnd(
																(!alTruthy(xanT12CtorHeadP(xanUnbangTypeStr(alHead(ty))))),
																func() any {
																	return alAnd(
																		(!((!(tmap == nil)) && alHas(tmap, alHead(ty)) && (xanTmapArity(tmap, alHead(ty)) > 0))),
																		func() any {
																			return alAnd(
																				xanNameSymP(alHead(alTail(ty))),
																				func() any {
																					return alAnd(
																						(!alTruthy(xanBuiltinTypeNameP(stringDowncase(alStr(alHead(alTail(ty))))))),
																						func() any {
																							return xanT12AllPairsP(alTail(alTail(ty)))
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

// Validate and split one refined alias target into its base type, binder and predicate list, rejecting the
// parameterized and zero-predicate forms the grammar lock excludes.
func xanT12SplitRefine(an any, tps any, ty any, tmap any, amap any) any {
	bad := xanT12PredFreeBad(alTail(alTail(ty)), alHead(alTail(ty)))
	if (!(tps == nil)) {
		return alCons(nil, alCat("Refinement type alias '", alStr(an), "' cannot take type parameters"))
	} else if (alTail(alTail(ty)) == nil) {
		return alCons(nil, alCat("Refinement type alias '", alStr(an), "' declares no predicate"))
	} else if (xanProperListLen(alTail(alTail(ty))) > xanT12MaxRefPreds()) {
		return alCons(nil, alCat("Refinement type alias '", alStr(an), "' declares more than ", alStr(xanT12MaxRefPreds()), " predicates"))
	} else if alTruthy(xanT12BadBinderP(alHead(alTail(ty)), tmap, amap, an)) {
		return alCons(nil, alCat("Refinement binder '", alStr(alHead(alTail(ty))), "' of type alias '", alStr(an), "' shadows a declared type or a builtin operation"))
	} else if (!(bad == nil)) {
		return alCons(nil, alCat("Refinement type alias '", alStr(an), "' uses the free name '", alStr(bad), "' in its predicate; a refinement may only constrain its own binder '", alStr(alHead(alTail(ty))), "'"))
	} else {
		return alCons(true, []any{alHead(alTail(ty)), alTail(alTail(ty)), alHead(ty)})
	}
}

// Name the first symbol a predicate list uses as a VALUE (an argument position, never a call head, never inside
// quoted data) other than its own binder or a name a predicate `let` binds (Wave-T21 Section 5.5, scope-aware via
// the shared core). Such a name would mean different things at different use sites, so it is refused.
func xanT12PredFreeBad(stk any, binder any) any {
	return xanT21PredFree(stk, binder)
}

// Walk every alias target, splitting the refined ones out into a raw refinement map and rewriting their alias
// entry to its plain base type, so the pre-existing alias normalizer, cycle detector and size cap still run.
func xanT12CollectRefines(anames any, tmap any, amap any, rawmap any) any {
	if (anames == nil) {
		return alCons(true, alCons(rawmap, amap))
	} else {
		an := alHead(anames)
		arec := alGet(amap, an)
		tps := alAt(arec, 0)
		tgt := alAt(arec, 1)
		if (!(alTruthy(xanT12RefineShapeP(tgt, tmap)))) {
			return xanT12CollectRefines(alTail(anames), tmap, amap, rawmap)
		} else {
			return xanLetOk(
				(sp(xanT12SplitRefine(an, tps, tgt, tmap, amap)))(),
				xanT12CollectRefines(
					alTail(anames),
					tmap,
					alPut(amap, an, []any{tps, alAt(sp, 2)}),
					alPut(rawmap, an, sp),
				),
			)
		}
	}
}

// A plain alias whose target is a bare refined alias must INHERIT that refinement, or the predicate would be
// silently dropped: `(type A Port)` makes `A` an unprotected base type and `(type B (A q ...))` would then
// conjoin only its own predicate. The synthetic record carries no predicate of its own and chains through its
// base, so the closure in xan-t12-ref-close supplies the inherited ones.
func xanT12InheritOne(anames any, amap any, rawmap any, changed any) any {
	if (anames == nil) {
		return alCons(changed, rawmap)
	} else {
		an := alHead(anames)
		arec := alGet(amap, an)
		tgt := func() any { if (arec == nil) { return nil }; return alAt(arec, 1) }()
		if (alHas(rawmap, an) ||
			(arec == nil) ||
			(!(alAt(arec, 0) == nil)) ||
			(!symbolp(tgt)) ||
			(!(alHas(rawmap, tgt)))) {
			return xanT12InheritOne(alTail(anames), amap, rawmap, changed)
		} else {
			return xanT12InheritOne(
				alTail(anames),
				amap,
				alPut(rawmap, an, []any{alSym("__xan_refv"), nil, tgt}),
				true,
			)
		}
	}
}

// Repeat the inheritance pass until it reaches a fixpoint, so a chain of plain aliases over a refined one keeps
// its predicate at every link. One sweep adds at least one record, so the alias count bounds the iteration.
func xanT12InheritRefines(anames any, fuel any, amap any, rawmap any) any {
	r := xanT12InheritOne(anames, amap, rawmap, nil)
	if (alHead(r) == nil) {
		return alCons(true, alTail(r))
	} else if (fuel <= 0) {
		return alCons(nil, alCat("Plain alias chain over a refinement type alias is deeper than ", alStr(xanT12MaxRefDepth()), " links"))
	} else {
		return xanT12InheritRefines(anames, alWrap((fuel - 1)), amap, alTail(r))
	}
}

// Does a predicate mention a symbol anywhere outside a quoted datum? Used both to find the binder and to refuse
// a substitution that would capture a name the predicate already uses.
func xanT12PredMentionsLoop(stk any, s any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, s) {
			return true
		} else if (pairp(e) && alTruthy(xanProperListP(e)) && alEq(alHead(e), alSym("quote"))) {
			return xanT12PredMentionsLoop(rem, s)
		} else if pairp(e) {
			return xanT12PredMentionsLoop(alCons(alHead(e), alCons(alTail(e), rem)), s)
		} else {
			return xanT12PredMentionsLoop(rem, s)
		}
	}
}

// Rewrite a refinement predicate's binder to the concrete subject, leaving quoted data and shadowed `let`/`let*` scopes untouched.
func xanT12SubstPred(p any, binder any, subj any) any {
	if alEq(p, binder) {
		return subj
	} else if (pairp(p) && alTruthy(xanProperListP(p)) && alEq(alHead(p), alSym("quote"))) {
		return p
	} else if (pairp(p) &&
		alTruthy(xanProperListP(p)) &&
		(alEq(alHead(p), alSym("let")) || alEq(alHead(p), alSym("let*"))) &&
		(xanProperListLen(p) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(p))))) {
		isStar := alEq(alHead(p), alSym("let*"))
		br := xanT12SubstLetBinds(alHead(alTail(p)), binder, subj, isStar, nil, nil)
		return alCons(alHead(p), alCons(alHead(br), func() any { if alTruthy(alTail(br)) { return alTail(alTail(p)) }; return xanT12SubstPredList(alTail(alTail(p)), binder, subj, nil) }()))
	} else if pairp(p) {
		return alCons(xanT12SubstPred(alHead(p), binder, subj), xanT12SubstPred(alTail(p), binder, subj))
	} else {
		return p
	}
}

// Substitute `binder -> subj` across `let` / `let*` initializers while preserving binder names and stopping on `let*` shadowing.
// local
func xanT12SubstLetBinds(bs any, binder any, subj any, isStar any, shad any, acc any) any {
	if (bs == nil) {
		return alCons(reverse(acc), shad)
	} else {
		b := alHead(bs)
		nb := func() any { if (pairp(b) && pairp(alTail(b)) && (!(alTruthy(isStar) && alTruthy(shad)))) { return alCons(alHead(b), alCons(xanT12SubstPred(nth(1, b), binder, subj), alTail(alTail(b)))) }; return b }()
		bn := func() any {
			if (pairp(b) && symbolp(alHead(b))) {
				return alHead(b)
			} else if (pairp(b) && pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
				return alHead(alHead(b))
			} else {
				return nil
			}
		}()
		return xanT12SubstLetBinds(
			alTail(bs),
			binder,
			subj,
			isStar,
			alOr(shad, func() any { return alEq(bn, binder) }),
			alCons(nb, acc),
		)
	}
}

// Instantiate every predicate of a refinement on a concrete subject. Substitution is capture-AVOIDING by
// refusing to capture: when the subject name already occurs in the predicate the contract would silently change
// meaning, so the whole annotation fails closed instead.
func xanT12RefineFacts(ref any, subj any, ctx any, acc any) any {
	binder := alAt(ref, 0)
	preds := alAt(ref, 1)
	if ((!(alEq(subj, binder))) && alTruthy(xanT12PredMentionsLoop(preds, subj))) {
		return alCons(nil, alCat("Refinement predicate of ", ctx, " already mentions '", alStr(subj), "', so binding it would capture that name (rename the parameter or the predicate)"))
	} else {
		return alCons(true, xanT12SubstPredList(preds, binder, subj, acc))
	}
}

// Substitute a refinement's binder across its whole predicate list.
func xanT12SubstPredList(preds any, binder any, subj any, acc any) any {
	if (preds == nil) {
		return reverse(acc)
	} else {
		return xanT12SubstPredList(
			alTail(preds),
			binder,
			subj,
			alCons(xanT12SubstPred(alHead(preds), binder, subj), acc),
		)
	}
}

// Close one refined alias over its base chain: a chained alias such as (type PrivPort (Port p (<= p 1023)))
// carries the CONJUNCTION of the base alias's predicates and its own, both expressed over its own binder. The
// visiting set rejects a refinement cycle exactly as the alias cycle detector does for ordinary aliases.
func xanT12RefClose(an any, rawmap any, visiting any, memo any, depth any) any {
	if (depth > xanT12MaxRefDepth()) {
		return alCons(nil, alCat("Refinement type alias chain deeper than ", alStr(xanT12MaxRefDepth()), " at '", alStr(an), "'"))
	} else if alHas(visiting, an) {
		return alCons(nil, alCat("Cyclic refinement type alias involving '", alStr(an), "'"))
	} else if alHas(memo, an) {
		return alCons(true, memo)
	} else if (!(alHas(rawmap, an))) {
		return alCons(true, memo)
	} else {
		rec := alGet(rawmap, an)
		binder := alAt(rec, 0)
		preds := alAt(rec, 1)
		base := alAt(rec, 2)
		if (!(alHas(rawmap, base))) {
			return alCons(true, alPut(memo, an, []any{binder, preds}))
		} else {
			return xanLetOk(
				(m1(xanT12RefClose(base, rawmap, alPut(visiting, an, true), memo, alWrap((depth + 1)))))(),
				func() any {
					brec := alGet(m1, base)
					if (brec == nil) {
						return alCons(true, alPut(m1, an, []any{binder, preds}))
					} else {
						return xanLetOk(
							(bf(xanT12RefineFacts(brec, binder, alCat("type alias '", alStr(an), "'"), nil)))(),
							alCons(true, alPut(m1, an, []any{binder, xanAppendFast(bf, preds)})),
						)
					}
				}(),
			)
		}
	}
}

// Close every refined alias over its base chain and attach the result to the normalized alias record, so the
// type resolver can find a refinement by alias name without changing any existing signature.
func xanT12AttachRefines(anames any, rawmap any, normAmap any, memo any) any {
	if (anames == nil) {
		return alCons(true, normAmap)
	} else {
		an := alHead(anames)
		if (!(alHas(rawmap, an))) {
			return xanT12AttachRefines(alTail(anames), rawmap, normAmap, memo)
		} else {
			return xanLetOk(
				(m1(xanT12RefClose(an, rawmap, map[any]any{}, memo, 0)))(),
				func() any {
					rec := alGet(m1, an)
					narec := alGet(normAmap, an)
					if ((rec == nil) || (narec == nil)) {
						return xanT12AttachRefines(alTail(anames), rawmap, normAmap, m1)
					} else {
						return xanT12AttachRefines(
							alTail(anames),
							rawmap,
							alPut(normAmap, an, []any{alAt(narec, 0), alAt(narec, 1), rec}),
							m1,
						)
					}
				}(),
			)
		}
	}
}

// The refinement a raw type expression carries, or nil: today exactly a bare reference to a refined alias.
func xanT12TypeRefine(ty any, normAmap any) any {
	if (symbolp(ty) && (!(normAmap == nil)) && alHas(normAmap, ty)) {
		rec := alGet(normAmap, ty)
		if (alLen(rec) >= 3) {
			return alAt(rec, 2)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Same as `xan-t12-type-refine`, respecting bound type parameters in `tp-set` so a type parameter shadows an alias.
func xanT12TypeRefineIn(ty any, normAmap any, tpSet any) any {
	if (symbolp(ty) && (!(tpSet == nil)) && alHas(tpSet, ty)) {
		return nil
	} else {
		return xanT12TypeRefine(ty, normAmap)
	}
}

// Does a raw type expression mention a refined alias anywhere at all (skipping bound type parameters in `tp-set`)?
func xanT12MentionsRefineLoop(stk any, normAmap any, tpSet any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (symbolp(e) && (!(xanT12TypeRefineIn(e, normAmap, tpSet) == nil))) {
			return true
		} else if pairp(e) {
			return xanT12MentionsRefineLoop(alCons(alHead(e), alCons(alTail(e), rem)), normAmap, tpSet)
		} else {
			return xanT12MentionsRefineLoop(rem, normAmap, tpSet)
		}
	}
}

// True when every argument of a parameterized ADT type expression is either a bare refined alias or completely free
// of refined aliases, so only direct generic-ADT arguments that the verifier discharges are admitted.
func xanT12DataRefArgsOkP(args any, normAmap any, tpSet any) any {
	if (args == nil) {
		return true
	} else if (!pairp(args)) {
		return nil
	} else if ((!(xanT12TypeRefineIn(alHead(args), normAmap, tpSet) == nil)) ||
		(!(alTruthy(xanT12MentionsRefineLoop([]any{alHead(args)}, normAmap, tpSet))))) {
		return xanT12DataRefArgsOkP(alTail(args), normAmap, tpSet)
	} else {
		return nil
	}
}

// True when `ty` is a top-level application of a declared parameterized `data` type whose arguments are each either
// a bare refined alias or refinement-free, so constructors prove and match binders assume those predicates.
func xanT12DataRefAppP(ty any, tmap any, normAmap any, tpSet any) any {
	return alAnd(
		pairp(ty),
		func() any {
			return alAnd(
				xanProperListP(ty),
				func() any {
					return alAnd(
						symbolp(alHead(ty)),
						func() any {
							return alAnd(
								xanTmapDataP(tmap, alHead(ty)),
								func() any {
									return alAnd(
										(xanTmapArity(tmap, alHead(ty)) > 0),
										func() any {
											return xanT12DataRefArgsOkP(alTail(ty), normAmap, tpSet)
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

// The refinement a nullable `(? Alias)` type expression carries, skipping bound type parameters in `tp-set`.
func xanT12OptTypeRefineIn(ty any, normAmap any, tpSet any) any {
	if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) == 2) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "?")) {
		return xanT12TypeRefineIn(alHead(alTail(ty)), normAmap, tpSet)
	} else {
		return nil
	}
}

// Wrapper preserving the 2-argument signature for callers without `tp-set`.
func xanT12OptTypeRefine(ty any, normAmap any) any {
	return xanT12OptTypeRefineIn(ty, normAmap, nil)
}

// Wrap instantiated refinement predicates in a null guard `(or (null subj) ...)` for nullable `(? Alias)`.
func xanT12OptWrapFacts(fs any, subj any) any {
	if (fs == nil) {
		return nil
	} else if (alTail(fs) == nil) {
		return []any{[]any{alSym("or"), []any{alSym("null"), subj}, alHead(fs)}}
	} else {
		return []any{[]any{alSym("or"), []any{alSym("null"), subj}, alCons(alSym("and"), fs)}}
	}
}

// A refined alias is admitted only where the caller discharges its predicate: the whole type (or nullable
// `(? Alias)`) of a parameter or def return type, or a direct type argument of a top-level parameterized `data`
// type there. Anywhere else the predicate would be erased, so it fails closed.
func xanT12CheckRefinePosIn(ty any, tmap any, normAmap any, tpSet any, ctx any, allowTop any) any {
	top := alAnd(
		allowTop,
		func() any {
			return alOr(
				(!(xanT12TypeRefineIn(ty, normAmap, tpSet) == nil)),
				func() any {
					return alOr(
						(!(xanT12OptTypeRefineIn(ty, normAmap, tpSet) == nil)),
						func() any {
							return alOr(
								xanT12DataRefAppP(ty, tmap, normAmap, tpSet),
								func() any {
									return xanT18RefContainerAppP(ty, normAmap, tpSet)
								},
							)
						},
					)
				},
			)
		},
	)
	if (alTruthy(top) || (!(alTruthy(xanT12MentionsRefineLoop([]any{ty}, normAmap, tpSet))))) {
		return alCons(true, ty)
	} else {
		return alCons(nil, alCat("Refinement type alias in ", ctx, " where nothing discharges its predicate: ", alStr(ty)))
	}
}

// Wrapper preserving the 4-argument signature for callers without `tmap` or `tp-set`.
func xanT12CheckRefinePos(ty any, normAmap any, ctx any, allowTop any) any {
	return xanT12CheckRefinePosIn(ty, nil, normAmap, nil, ctx, allowTop)
}

// Expand one direct argument of a top-level generic `data` type, preserving a bare refined alias as an internal
// `(__xan_ref base binder pred ...)` node so its invariant survives alias expansion into the ADT kind.
func xanT12ExpandDataArg(arg any, normAmap any, tpSet any) any {
	ref := xanT12TypeRefineIn(arg, normAmap, tpSet)
	if (ref == nil) {
		return xanExpandType(arg, normAmap, tpSet)
	} else {
		base := alAt(alGet(normAmap, arg), 1)
		return alCons(true, alCons(alSym("__xan_ref"), alCons(base, alCons(alAt(ref, 0), alAt(ref, 1)))))
	}
}

// Expand all direct arguments of a top-level generic `data` type while preserving bare refined aliases.
func xanT12ExpandDataArgs(args any, normAmap any, tpSet any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(ea(xanT12ExpandDataArg(alHead(args), normAmap, tpSet)))(),
			xanT12ExpandDataArgs(alTail(args), normAmap, tpSet, alCons(ea, acc)),
		)
	}
}

// Expand aliases in a type expression, preserving bare refined aliases placed directly in top-level generic `data`
// arguments when `allow-top` is true so constructors and match binders can track and discharge their invariants.
func xanT12ExpandType(ty any, tmap any, normAmap any, tpSet any, allowTop any) any {
	if (alTruthy(allowTop) && alTruthy(xanT12DataRefAppP(ty, tmap, normAmap, tpSet))) {
		return xanLetOk(
			(eargs(xanT12ExpandDataArgs(alTail(ty), normAmap, tpSet, nil)))(),
			alCons(true, alCons(alHead(ty), eargs)),
		)
	} else if (alTruthy(allowTop) && alTruthy(xanT18RefContainerAppP(ty, normAmap, tpSet))) {
		return xanT18ExpandContainerType(ty, normAmap, tpSet)
	} else {
		return xanExpandType(ty, normAmap, tpSet)
	}
}

// Collect the implicit requires a function's refined parameter types contribute (including nullable `(? Alias)`),
// reading the RAW parameter specs so the alias name, and therefore its predicate, is still visible before alias
// expansion while respecting bound type parameters in `tp-set`.
func xanT12RefineParamFactsIn(ps any, normAmap any, tpSet any, ctx any, acc any) any {
	if (!pairp(ps)) {
		return alCons(true, reverse(acc))
	} else {
		p := alHead(ps)
		if (symbolp(p) && alEqual(stringDowncase(alStr(p)), "&rest")) {
			return alCons(true, reverse(acc))
		} else if (pairp(p) &&
			alTruthy(xanProperListP(p)) &&
			(xanProperListLen(p) >= 2) &&
			alTruthy(xanNameSymP(alHead(p)))) {
			ref := xanT12TypeRefineIn(alHead(alTail(p)), normAmap, tpSet)
			oref := xanT12OptTypeRefineIn(alHead(alTail(p)), normAmap, tpSet)
			if (!(ref == nil)) {
				return xanLetOk(
					(fs(xanT12RefineFacts(ref, alHead(p), ctx, nil)))(),
					xanT12RefineParamFactsIn(alTail(ps), normAmap, tpSet, ctx, xanRevAppend(fs, acc)),
				)
			} else if (!(oref == nil)) {
				return xanLetOk(
					(fs(xanT12RefineFacts(oref, alHead(p), ctx, nil)))(),
					xanT12RefineParamFactsIn(
						alTail(ps),
						normAmap,
						tpSet,
						ctx,
						xanRevAppend(xanT12OptWrapFacts(fs, alHead(p)), acc),
					),
				)
			} else {
				return xanT12RefineParamFactsIn(alTail(ps), normAmap, tpSet, ctx, acc)
			}
		} else {
			return xanT12RefineParamFactsIn(alTail(ps), normAmap, tpSet, ctx, acc)
		}
	}
}

// Wrapper preserving the 4-argument signature for callers without `tp-set`.
func xanT12RefineParamFacts(ps any, normAmap any, ctx any, acc any) any {
	return xanT12RefineParamFactsIn(ps, normAmap, nil, ctx, acc)
}

// The implicit ensures a refined def return type (or nullable `(? Alias)`) contributes, skipping bound type
// parameters in `tp-set`, so the result is PROVEN to satisfy the predicate instead of being assumed to.
func xanT12RefineRetEnsIn(ty any, normAmap any, tpSet any, ctx any) any {
	ref := xanT12TypeRefineIn(ty, normAmap, tpSet)
	oref := xanT12OptTypeRefineIn(ty, normAmap, tpSet)
	if (!(ref == nil)) {
		return xanT12RefineFacts(ref, alSym("result"), ctx, nil)
	} else if (!(oref == nil)) {
		return xanLetOk(
			(fs(xanT12RefineFacts(oref, alSym("result"), ctx, nil)))(),
			alCons(true, xanT12OptWrapFacts(fs, alSym("result"))),
		)
	} else {
		return alCons(true, nil)
	}
}

// Wrapper preserving the 3-argument signature for callers without `tp-set`.
func xanT12RefineRetEns(ty any, normAmap any, ctx any) any {
	return xanT12RefineRetEnsIn(ty, normAmap, nil, ctx)
}

// A raw positional write to a declared struct or ADT value could install a field violating a refinement
// invariant, so it is named explicitly rather than falling through to the generic unmodelled-op message.
func xanT12StructValuedP(a any, env any, smap any, dmap any) any {
	return alAnd(
		symbolp(a),
		func() any {
			return alAnd(
				(!(env == nil)),
				func() any {
					return alAnd(alHas(env, a), func() any { return xanT12KindHasInvP(alTail(alGet(env, a)), smap, dmap) })
				},
			)
		},
	)
}

// Validate a refined field's base type and build its canonical internal form `(__xan_ref base binder pred ...)`.
// The distinguished head keeps a refined field unambiguous everywhere a field type is inspected.
func xanT12MkRefinedField(base any, binder any, preds any, tmap any, amap any, tpSet any, ctx any) any {
	if (preds == nil) {
		return alCons(nil, alCat("Refined field in ", ctx, " declares no predicate"))
	} else if (xanProperListLen(preds) > xanT12MaxRefPreds()) {
		return alCons(nil, alCat("Refined field in ", ctx, " declares more than ", alStr(xanT12MaxRefPreds()), " predicates"))
	} else if alTruthy(xanT12BadBinderP(binder, tmap, amap, nil)) {
		return alCons(nil, alCat("Refinement binder '", alStr(binder), "' in ", ctx, " shadows a declared type or a builtin operation"))
	} else if (!(xanT12PredFreeBad(preds, binder) == nil)) {
		return alCons(nil, alCat("Refined field in ", ctx, " uses the free name '", alStr(xanT12PredFreeBad(preds, binder)), "' in its predicate; a refinement may only constrain its own binder '", alStr(binder), "'"))
	} else if (!(alTruthy(xanTypeExprExpandedP(base, tmap, tpSet, tpSet, nil)))) {
		return alCons(nil, alCat("Invalid base type of refined field in ", ctx, ": ", alStr(base)))
	} else if (!(alTruthy(xanTylenFreeLoop([]any{base}, tpSet)))) {
		return alCons(nil, alCat("Refined field in ", ctx, " may not carry a vector length index: ", alStr(base)))
	} else {
		return alCons(true, alCons(alSym("__xan_ref"), alCons(base, alCons(binder, preds))))
	}
}

// Resolve a struct or ADT field type, keeping any refinement attached so the constructor can PROVE it and the
// accessor or match binder may ASSUME it. Refined aliases, nullable `(? Alias)`, and inline `(Base binder pred ...)`
// are admitted; bound type parameters in `tp-set` always shadow same-named aliases.
func xanT12ResolveFieldType(fty any, tmap any, normAmap any, tpSet any, ctx any) any {
	if (symbolp(fty) && (!(tpSet == nil)) && alHas(tpSet, fty)) {
		return alCons(true, fty)
	} else {
		ref := xanT12TypeRefineIn(fty, normAmap, tpSet)
		oref := xanT12OptTypeRefineIn(fty, normAmap, tpSet)
		if (!(ref == nil)) {
			return xanT12MkRefinedField(
				alAt(alGet(normAmap, fty), 1),
				alAt(ref, 0),
				alAt(ref, 1),
				tmap,
				normAmap,
				tpSet,
				ctx,
			)
		} else if (!(oref == nil)) {
			return xanT12MkRefinedField(
				[]any{alSym("?"), alAt(alGet(normAmap, alHead(alTail(fty))), 1)},
				alAt(oref, 0),
				xanT12OptWrapFacts(alAt(oref, 1), alAt(oref, 0)),
				tmap,
				normAmap,
				tpSet,
				ctx,
			)
		} else if alTruthy(xanT12RefineShapeP(fty, tmap)) {
			if (!(xanT12TypeRefineIn(alHead(fty), normAmap, tpSet) == nil)) {
				return alCons(nil, alCat("Inline refined field in ", ctx, " may not refine another refinement alias; name the chained refinement with (type ...)"))
			} else {
				return xanLetOk(
					(base(xanResolveTypeExpr(alHead(fty), tmap, normAmap, tpSet, tpSet, ctx)))(),
					xanT12MkRefinedField(base, alHead(alTail(fty)), alTail(alTail(fty)), tmap, normAmap, tpSet, ctx),
				)
			}
		} else {
			return xanLetOk(
				(ef(xanResolveTypeExpr(fty, tmap, normAmap, tpSet, tpSet, ctx)))(),
				alCons(true, xanT12WrapSymsetField(ef)),
			)
		}
	}
}

// A struct or ADT field whose type is a CLOSED singleton symbol union carries its membership exactly like a
// feature #6 refinement: the constructor proves it and the accessor hands it downstream (SPEC feature #4).
func xanT12WrapSymsetField(ef any) any {
	ns := xanT12ClosedSymsetNames(ef)
	if (ns == nil) {
		return ef
	} else {
		return alCons(alSym("__xan_ref"), alCons(ef, alCons(alSym("__xan_symv"), []any{xanT12SymsetFact(alSym("__xan_symv"), ns)})))
	}
}

// The (binder preds) refinement a canonical field type carries, or nil for an ordinary field.
func xanT12FtyRef(fty any) any {
	if (pairp(fty) &&
		alTruthy(xanProperListP(fty)) &&
		alEq(alHead(fty), alSym("__xan_ref")) &&
		(xanProperListLen(alTail(fty)) >= 3)) {
		return []any{nth(2, fty), alTail(alTail(alTail(fty)))}
	} else {
		return nil
	}
}

// Strip the refinement wrapper from a field type, leaving the plain base every ordinary type query wants.
func xanT12FtyBase(fty any) any {
	if (xanT12FtyRef(fty) == nil) {
		return fty
	} else {
		return alHead(alTail(fty))
	}
}

// True for the internal refined type-argument kind `(ref base-k binder pred1 ...)` carried inside generic ADT kinds.
func xanT12RefKP(k any) any {
	return (pairp(k) && alEq(alHead(k), alSym("ref")) && pairp(alTail(k)) && pairp(alTail(alTail(k))))
}

// Base semantic kind underlying a refined type-argument kind `(ref base-k binder pred1 ...)`.
func xanT12RefKBase(k any) any {
	return alHead(alTail(k))
}

// Refinement `(vec binder preds)` carried by a refined type-argument kind.
func xanT12RefKRef(k any) any {
	return []any{alHead(alTail(alTail(k))), alTail(alTail(alTail(k)))}
}

// Build a canonical refined type-argument kind, alpha-normalizing the binder to `__xan_refv` when capture-free so
// plain aliases over the same refinement share one structural kind.
func xanT12RefKMake(baseK any, binder any, preds any) any {
	if ((!(alEq(binder, alSym("__xan_refv")))) &&
		alTruthy(xanT12PredMentionsLoop(preds, alSym("__xan_refv")))) {
		return alCons(alSym("ref"), alCons(baseK, alCons(binder, preds)))
	} else {
		return alCons(alSym("ref"), alCons(baseK, alCons(alSym("__xan_refv"), xanT12SubstPredList(preds, binder, alSym("__xan_refv"), nil))))
	}
}

// True when a semantic kind is or contains any refined type-argument kind `(ref ...)`.
func xanT12KindHasRefP(k any) any {
	if alTruthy(xanT12RefKP(k)) {
		return true
	} else if (!pairp(k)) {
		return nil
	} else {
		return alOr(xanT12KindHasRefP(alHead(k)), func() any { return xanT12KindHasRefP(alTail(k)) })
	}
}

// True when any kind in a list is or contains a refined type-argument kind `(ref ...)`.
func xanT12KindsHaveRefP(ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(xanT12KindHasRefP(alHead(ks))) {
		return true
	} else {
		return xanT12KindsHaveRefP(alTail(ks))
	}
}

// True when any ADT type-argument kind carries a refinement or closed singleton symbol union invariant.
func xanT12ArgsHaveInvP(ks any) any {
	if (ks == nil) {
		return nil
	} else if (alTruthy(xanT12RefKP(alHead(ks))) || alTruthy(xanT12SymsetKP(alHead(ks)))) {
		return true
	} else {
		return xanT12ArgsHaveInvP(alTail(ks))
	}
}

// Extract the `(vec binder preds)` invariant a field carries, from its own `(__xan_ref ...)` wrapper or from a bare
// generic type parameter bound in `tp-bind` to a refined `(ref ...)` or closed `(symset ...)` kind.
func xanT12FieldRef(fty any, tpBind any) any {
	own := xanT12FtyRef(fty)
	if (!(own == nil)) {
		return own
	} else if (symbolp(fty) && (!(tpBind == nil)) && alHas(tpBind, fty)) {
		k := alGet(tpBind, fty)
		if alTruthy(xanT12RefKP(k)) {
			return xanT12RefKRef(k)
		} else if alTruthy(xanT12SymsetKP(k)) {
			return []any{alSym("__xan_symv"), []any{xanT12SymsetFact(alSym("__xan_symv"), alTail(k))}}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Collect per-field refinements for every `(name . type)` spec under `tp-bind` (used by constructor retyping).
func xanT12FieldRefs(fspecs any, tpBind any, acc any) any {
	if (fspecs == nil) {
		return reverse(acc)
	} else {
		return xanT12FieldRefs(
			alTail(fspecs),
			tpBind,
			alCons(xanT12FieldRef(alTail(alHead(fspecs)), tpBind), acc),
		)
	}
}

// Prove the field invariants a constructor's or updater's arguments must satisfy, including invariants coming from
// refined or closed-symbol-union type arguments bound in `tp-bind`.
func xanT12ProveFieldInvsIn(fspecs any, tpBind any, aids any, aks any, st any, genv any, ctx any) any {
	if ((fspecs == nil) || (aids == nil) || (aks == nil)) {
		return alCons(true, st)
	} else {
		ref := xanT12FieldRef(alTail(alHead(fspecs)), tpBind)
		if (ref == nil) {
			return xanT12ProveFieldInvsIn(alTail(fspecs), tpBind, alTail(aids), alTail(aks), st, genv, ctx)
		} else {
			return xanLetOk(
				(s1(
					xanVcProvePredsOnSt(
						alAt(ref, 1),
						alPut(map[any]any{}, alAt(ref, 0), alCons(alHead(aids), alHead(aks))),
						xanStEvOff(st),
						genv,
						alCat("field invariant of ", ctx),
					),
				))(),
				xanT12ProveFieldInvsIn(
					alTail(fspecs),
					tpBind,
					alTail(aids),
					alTail(aks),
					xanStEvRestore(s1, st),
					genv,
					ctx,
				),
			)
		}
	}
}

// Prove declared field invariants on monomorphic struct/updater arguments (no generic `tp-bind`).
func xanT12ProveFieldInvs(fspecs any, aids any, aks any, st any, genv any, ctx any) any {
	return xanT12ProveFieldInvsIn(fspecs, nil, aids, aks, st, genv, ctx)
}

// Prove closed-symbol-union membership at a polymorphic call site whose instantiated parameter kind is a `symset`,
// so an unvalidated value cannot enter a recursive generic callee without establishing membership.
func xanT12ProveSymsetArgs(aids any, aks any, pkinds any, st any, genv any, fname any) any {
	if ((aids == nil) || (aks == nil) || (pkinds == nil)) {
		return alCons(true, st)
	} else {
		pk := alHead(pkinds)
		if (!alTruthy(xanT12SymsetKP(pk))) {
			return xanT12ProveSymsetArgs(alTail(aids), alTail(aks), alTail(pkinds), st, genv, fname)
		} else {
			f := xanT12SymsetFact(alSym("__xan_symv"), alTail(pk))
			return xanLetOk(
				(s1(
					xanVcProvePredsOnSt(
						[]any{f},
						alPut(map[any]any{}, alSym("__xan_symv"), alCons(alHead(aids), alHead(aks))),
						xanStEvOff(st),
						genv,
						alCat("requires of ", alStr(fname)),
					),
				))(),
				xanT12ProveSymsetArgs(
					alTail(aids),
					alTail(aks),
					alTail(pkinds),
					xanStEvRestore(s1, st),
					genv,
					fname,
				),
			)
		}
	}
}

// Assume a refined field's invariant on an accessor result, so downstream code may USE it. This is sound only
// because every constructor of the type proved the same predicate for that field.
func xanT12AccessorSts(fty any, gid any, rk any, st any, genv any) any {
	ref := xanT12FtyRef(fty)
	if (ref == nil) {
		return alCons(true, []any{st})
	} else {
		return xanLetOk(
			(sts(
				xanVcAssumePreds(
					alAt(ref, 1),
					alPut(map[any]any{}, alAt(ref, 0), alCons(gid, xanStripUtd(rk))),
					[]any{xanStEvOff(st)},
					genv,
				),
			))(),
			alCons(true, xanStEvRestoreList(sts, st, nil)),
		)
	}
}

// Assume one field refinement `(vec binder preds)` on term `fid` across every state in `sts`, enforcing the branch cap.
func xanT12AssumeRefOnSts(ref any, fid any, fk any, sts any, genv any, acc any) any {
	if (sts == nil) {
		return alCons(true, reverse(acc))
	} else {
		s := alHead(sts)
		return xanLetOk(
			(ns(
				xanVcAssumePreds(
					alAt(ref, 1),
					alPut(map[any]any{}, alAt(ref, 0), alCons(fid, xanStripUtd(fk))),
					[]any{xanStEvOff(s)},
					genv,
				),
			))(),
			func() any {
				nacc := xanRevAppend(xanStEvRestoreList(ns, s, nil), acc)
				if (xanProperListLen(nacc) > 128) {
					return alCons(nil, "Verification failed: branch explosion limit (128) exceeded")
				} else {
					return xanT12AssumeRefOnSts(ref, fid, fk, alTail(sts), genv, nacc)
				}
			}(),
		)
	}
}

// Assume every non-wildcard matched ADT variant field's declared invariant (and closed symbol-union membership) on the
// unpacked field term IDs `fids`, mirroring `xan-t12-accessor-sts` for `match` binders on validated ADT values.
func xanT12MatchFieldInvs(pats any, fspecs any, tpBind any, fids any, fks any, sts any, genv any) any {
	if (sts == nil) {
		return alCons(true, nil)
	} else if ((pats == nil) || (fspecs == nil) || (fids == nil) || (fks == nil)) {
		return alCons(true, sts)
	} else if alEq(alHead(pats), alSym("_")) {
		return xanT12MatchFieldInvs(alTail(pats), alTail(fspecs), tpBind, alTail(fids), alTail(fks), sts, genv)
	} else {
		ref := xanT12FieldRef(alTail(alHead(fspecs)), tpBind)
		if (ref == nil) {
			return xanT12MatchFieldInvs(alTail(pats), alTail(fspecs), tpBind, alTail(fids), alTail(fks), sts, genv)
		} else {
			return xanLetOk(
				(sts1(xanT12AssumeRefOnSts(ref, alHead(fids), alHead(fks), sts, genv, nil)))(),
				xanT12MatchFieldInvs(
					alTail(pats),
					alTail(fspecs),
					tpBind,
					alTail(fids),
					alTail(fks),
					sts1,
					genv,
				),
			)
		}
	}
}

// Record an `utd-arg` path fact for every unvalidated constructor argument so nested `match` patterns on a freshly
// constructed wrapper never launder an unvalidated inner ADT value into a trusted field invariant.
func xanT12AddUtdFacts(st any, aids any, aks any) any {
	if ((aids == nil) || (aks == nil)) {
		return st
	} else if alTruthy(xanUtdP(alHead(aks))) {
		return xanT12AddUtdFacts(
			xanStAddEvFact(st, alSym("utd-arg"), []any{alHead(aids)}),
			alTail(aids),
			alTail(aks),
		)
	} else {
		return xanT12AddUtdFacts(st, alTail(aids), alTail(aks))
	}
}

// Scan an event log for an `utd-arg` fact tagging term ID `tid`.
func xanT12EvUtdArgLoop(tid any, evs any) any {
	if (evs == nil) {
		return nil
	} else if (alEq(alAt(alHead(evs), 0), alSym("utd-arg")) && (alHead(alAt(alHead(evs), 1)) == tid)) {
		return true
	} else {
		return xanT12EvUtdArgLoop(tid, alTail(evs))
	}
}

// True when term `tid` was passed as an unvalidated constructor argument on this path.
func xanT12EvUtdArgP(tid any, st any) any {
	return xanT12EvUtdArgLoop(tid, xanStEvs(st))
}

// True when any field spec of a struct or ADT variant carries a refinement invariant.
func xanT12FspecsRefinedP(fspecs any) any {
	if (fspecs == nil) {
		return nil
	} else if (!(xanT12FtyRef(alTail(alHead(fspecs))) == nil)) {
		return true
	} else {
		return xanT12FspecsRefinedP(alTail(fspecs))
	}
}

// True when any variant of an ADT carries a refined field.
func xanT12VariantsRefinedP(vs any) any {
	if (vs == nil) {
		return nil
	} else if alTruthy(xanT12FspecsRefinedP(alTail(alHead(vs)))) {
		return true
	} else {
		return xanT12VariantsRefinedP(alTail(vs))
	}
}

// True when a semantic kind names a declared struct or ADT that carries at least one field invariant, which is
// exactly when a raw positional write could forge a value no constructor would have been allowed to build.
func xanT12KindHasInvP(k any, smap any, dmap any) any {
	kk := xanStripUtd(k)
	if (!pairp(kk)) {
		return nil
	} else if (alEq(alHead(kk), alSym("struct")) && (!(smap == nil)) && alHas(smap, alHead(alTail(kk)))) {
		return xanT12FspecsRefinedP(alAt(alGet(smap, alHead(alTail(kk))), 1))
	} else if (alEq(alHead(kk), alSym("data")) && (!(dmap == nil)) && alHas(dmap, alHead(alTail(kk)))) {
		return alOr(
			xanT12VariantsRefinedP(alAt(alGet(dmap, alHead(alTail(kk))), 1)),
			func() any {
				return xanT12ArgsHaveInvP(alTail(alTail(kk)))
			},
		)
	} else {
		return nil
	}
}

// True when any argument type expression in `args` is a refined wrapper or closed singleton symbol union.
func xanT12TyArgsHaveInvP(args any) any {
	if (!pairp(args)) {
		return nil
	} else if ((!(xanT12FtyRef(alHead(args)) == nil)) || alTruthy(xanT12ClosedSymsetTypeP(alHead(args)))) {
		return true
	} else {
		return xanT12TyArgsHaveInvP(alTail(args))
	}
}

// Record every generic ADT name in `ty` that is instantiated with a refined or closed-symbol-union type argument.
func xanT12TyCollectInvAdts(ty any, dmap any, acc any) any {
	if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(dmap == nil)) &&
		alHas(dmap, alHead(ty)) &&
		alTruthy(xanT12TyArgsHaveInvP(alTail(ty)))) {
		return alPut(acc, alHead(ty), true)
	} else {
		return acc
	}
}

// Scan a list of signature types for generic ADTs instantiated with refined or closed-symbol-union type arguments.
func xanT12TysCollectInvAdts(tys any, dmap any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xanT12TysCollectInvAdts(alTail(tys), dmap, xanT12TyCollectInvAdts(alHead(tys), dmap, acc))
	}
}

// Scan a list of `(name . type)` field specs for generic ADTs instantiated with refined or closed-symbol-union args.
func xanT12FspecsCollectInvAdts(fspecs any, dmap any, acc any) any {
	if (fspecs == nil) {
		return acc
	} else {
		return xanT12FspecsCollectInvAdts(
			alTail(fspecs),
			dmap,
			xanT12TyCollectInvAdts(xanT12FtyBase(alTail(alHead(fspecs))), dmap, acc),
		)
	}
}

// Scan all struct declarations in `smap` for fields instantiating a generic ADT with invariants.
func xanT12SmapCollectInvAdts(snames any, smap any, dmap any, acc any) any {
	if (snames == nil) {
		return acc
	} else {
		srec := alGet(smap, alHead(snames))
		return xanT12SmapCollectInvAdts(
			alTail(snames),
			smap,
			dmap,
			func() any { if (srec == nil) { return acc }; return xanT12FspecsCollectInvAdts(alAt(srec, 1), dmap, acc) }(),
		)
	}
}

// Scan all variant field lists of one ADT for fields instantiating a generic ADT with invariants.
func xanT12VarsCollectInvAdts(vs any, dmap any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xanT12VarsCollectInvAdts(
			alTail(vs),
			dmap,
			xanT12FspecsCollectInvAdts(alTail(alHead(vs)), dmap, acc),
		)
	}
}

// Scan all `data` declarations in `dmap` for variant fields instantiating a generic ADT with invariants.
func xanT12DmapCollectInvAdts(dnames any, dmap any, acc any) any {
	if (dnames == nil) {
		return acc
	} else {
		drec := alGet(dmap, alHead(dnames))
		return xanT12DmapCollectInvAdts(
			alTail(dnames),
			dmap,
			func() any { if (drec == nil) { return acc }; return xanT12VarsCollectInvAdts(alAt(drec, 1), dmap, acc) }(),
		)
	}
}

// Collect every generic ADT name whose signature or struct/ADT field uses a refined or closed-symbol-union type
// argument anywhere in the program, so effectful bodies cannot construct unchecked instances of those generic ADTs.
func xanT12CollectInvAdts(defuns any, smap any, dmap any, acc any) any {
	a0 := func() any { if (smap == nil) { return acc }; return xanT12SmapCollectInvAdts(mapKeys(smap), smap, dmap, acc) }()
	a1 := func() any { if (dmap == nil) { return a0 }; return xanT12DmapCollectInvAdts(mapKeys(dmap), dmap, a0) }()
	return xanT12DefunsCollectInvAdts(defuns, dmap, a1)
}

// Collect generic ADTs instantiated with invariants across every defun's parameter and return types.
func xanT12DefunsCollectInvAdts(defuns any, dmap any, acc any) any {
	if (defuns == nil) {
		return acc
	} else {
		d := alHead(defuns)
		__th_1 := acc
		__th_2 := xanT12TysCollectInvAdts(alAt(d, 2), dmap, __th_1)
		__th_3 := xanT12TyCollectInvAdts(alAt(d, 3), dmap, __th_2)
		return xanT12DefunsCollectInvAdts(alTail(defuns), dmap, __th_3)
	}
}

// Does a call head construct or functionally update a value whose type carries a declared or instantiated invariant?
func xanT12InvCtorP(hd any, sopmap any, vmap any, invAdts any) any {
	if ((!(sopmap == nil)) && alHas(sopmap, hd)) {
		d := alGet(sopmap, hd)
		return alAnd(
			(alEq(alAt(d, 0), alSym("make")) || alEq(alAt(d, 0), alSym("with"))),
			func() any {
				return alOr(
					xanT12FspecsRefinedP(alAt(alAt(d, 2), 1)),
					func() any {
						return ((!(invAdts == nil)) && alHas(invAdts, alAt(d, 1)))
					},
				)
			},
		)
	} else if ((!(vmap == nil)) && alHas(vmap, hd)) {
		vrec := alGet(vmap, hd)
		return alOr(
			xanT12FspecsRefinedP(alAt(vrec, 2)),
			func() any {
				return ((!(invAdts == nil)) && alHas(invAdts, alAt(vrec, 0)))
			},
		)
	} else {
		return nil
	}
}

// True when any parameter kind in `ks` carries an invariant: a closed symbol union, a refined kind, or a struct or
// ADT kind that carries one through its declaration or type arguments (`inv-set` from `xan-t14-inv-types`).
func xanT12ParamsHaveInvP(ks any, invSet any) any {
	return xanT14KindInvInP(ks, invSet)
}

// Collect every typed pure function in `tsigs` whose entry assumes a precondition or invariant-bearing generic ADT
// parameter, since a non-pure or effect-polymorphic body raises no proof obligations to discharge it.
func xanT12CollectInvFnsLoop(names any, tsigs any, invSet any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		sig := alGet(tsigs, nm)
		hasInv := alAnd(
			(!(sig == nil)),
			func() any {
				return alOr((!(alAt(sig, 3) == nil)), func() any { return xanT12ParamsHaveInvP(alAt(sig, 1), invSet) })
			},
		)
		return xanT12CollectInvFnsLoop(
			alTail(names),
			tsigs,
			invSet,
			func() any { if alTruthy(hasInv) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Map every pure function requiring caller-discharged preconditions or invariant-carrying args to `t`; when any
// declared type carries an invariant, the raw positional writes `vec-set` and `put` join the set, since an
// effectful body could forge a payload with them.
func xanT12CollectInvFns(tsigs any, invSet any) any {
	fns := func() any { if (tsigs == nil) { return map[any]any{} }; return xanT12CollectInvFnsLoop(mapKeys(tsigs), tsigs, invSet, map[any]any{}) }()
	if (alLen(invSet) == 0) {
		return fns
	} else {
		return alPut(alPut(fns, alSym("vec-set"), true), alSym("put"), true)
	}
}

// Extract parameter variable names from a lambda parameter list (bare, typed, refined, or `&rest`).
func xanT12EffLamPnames(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else if (symbolp(alHead(ps)) && alTruthy(xanRestKwP(alHead(ps)))) {
		return xanT12EffLamPnames(alTail(ps), acc)
	} else if alTruthy(xanNameSymP(alHead(ps))) {
		return xanT12EffLamPnames(alTail(ps), alPut(acc, alHead(ps), true))
	} else if (pairp(alHead(ps)) && alTruthy(xanNameSymP(alHead(alHead(ps))))) {
		return xanT12EffLamPnames(alTail(ps), alPut(acc, alHead(alHead(ps)), true))
	} else {
		return xanT12EffLamPnames(alTail(ps), acc)
	}
}

// Skip optional `-> RetType` and `(!eff)` annotations at the head of a lambda body list.
func xanT12EffLamBody(rest any) any {
	r1 := func() any { if (pairp(rest) && alTruthy(xanArrowSymP(alHead(rest))) && pairp(alTail(rest))) { return alTail(alTail(rest)) }; return rest }()
	r2 := func() any { if (pairp(r1) && alTruthy(xanCapFormP(alHead(r1))) && pairp(alTail(r1))) { return alTail(r1) }; return r1 }()
	return r2
}

// Walk a list of expressions inside a non-pure body under lexical binder set `bnd`.
func xanT12WalkEffList(xs any, bnd any, sopmap any, vmap any, invAdts any, invFns any, fname any) any {
	if (!pairp(xs)) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(_r(xanT12WalkEffExpr(alHead(xs), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
			xanT12WalkEffList(alTail(xs), bnd, sopmap, vmap, invAdts, invFns, fname),
		)
	}
}

// Walk `let`/`let*`/`par-let` binding RHSes (skipping type annotations) and return the extended binder map.
func xanT12WalkEffBinds(bs any, bnd any, curBnd any, seqP any, sopmap any, vmap any, invAdts any, invFns any, fname any) any {
	if (!pairp(bs)) {
		return alCons(true, curBnd)
	} else {
		b := alHead(bs)
		if (!(pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) >= 2))) {
			return xanT12WalkEffBinds(alTail(bs), bnd, curBnd, seqP, sopmap, vmap, invAdts, invFns, fname)
		} else {
			lp := func() any { if (xanProperListLen(b) == 2) { return xanLetLhsParts(alHead(b)) }; return nil }()
			vnm := func() any {
				if (!(lp == nil)) {
					return alHead(lp)
				} else if alTruthy(xanNameSymP(alHead(b))) {
					return alHead(b)
				} else {
					return nil
				}
			}()
			rhs := xanT12LastOf(b)
			evalBnd := func() any { if alTruthy(seqP) { return curBnd }; return bnd }()
			return xanLetOk(
				(_r(xanT12WalkEffExpr(rhs, evalBnd, sopmap, vmap, invAdts, invFns, fname)))(),
				xanT12WalkEffBinds(
					alTail(bs),
					bnd,
					func() any { if (vnm == nil) { return curBnd }; return alPut(curBnd, vnm, true) }(),
					seqP,
					sopmap,
					vmap,
					invAdts,
					invFns,
					fname,
				),
			)
		}
	}
}

// Walk `match` clauses in a non-pure body, skipping constructor heads in patterns while checking guards and bodies.
func xanT12WalkEffMatch(cls any, bnd any, sopmap any, vmap any, invAdts any, invFns any, fname any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return xanT12WalkEffMatch(alTail(cls), bnd, sopmap, vmap, invAdts, invFns, fname)
		} else {
			pvars := xanPatVarList(alAt(sr, 1), vmap, nil)
			bnd1 := xanModBindSyms(pvars, bnd)
			return xanLetOk(
				(_g(func() any { if alTruthy(alAt(sr, 2)) { return xanT12WalkEffExpr(alAt(sr, 3), bnd1, sopmap, vmap, invAdts, invFns, fname) }; return alCons(true, nil) }()))(_b(xanT12WalkEffList(alAt(sr, 4), bnd1, sopmap, vmap, invAdts, invFns, fname))),
				xanT12WalkEffMatch(alTail(cls), bnd, sopmap, vmap, invAdts, invFns, fname),
			)
		}
	}
}

// Walk `case` clauses in a non-pure body, skipping literal datum key lists and checking clause bodies.
func xanT12WalkEffCase(cls any, bnd any, sopmap any, vmap any, invAdts any, invFns any, fname any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		return xanLetOk(
			(_b(func() any { if pairp(cl) { return xanT12WalkEffList(alTail(cl), bnd, sopmap, vmap, invAdts, invFns, fname) }; return alCons(true, nil) }()))(),
			xanT12WalkEffCase(alTail(cls), bnd, sopmap, vmap, invAdts, invFns, fname),
		)
	}
}

// Walk one expression in a non-pure or effect-polymorphic body, rejecting any unshadowed reference (direct call,
// `funcall`, `apply`, `#'`, `pmap-vec`, or value use) to an invariant constructor/maker/updater or to a pure
// function whose preconditions or refined generic-ADT parameters cannot be discharged in a non-pure body.
func xanT12WalkEffExpr(e any, bnd any, sopmap any, vmap any, invAdts any, invFns any, fname any) any {
	if symbolp(e) {
		if ((!(bnd == nil)) && alHas(bnd, e)) {
			return alCons(true, nil)
		} else if alTruthy(xanT12InvCtorP(e, sopmap, vmap, invAdts)) {
			return alCons(nil, alCat("Effectful function '", alStr(fname), "' builds or references '", alStr(e), "', whose type declares a field invariant: an effectful body raises no proof", " obligations, so nothing could establish it (construct the value in a pure function)"))
		} else if ((alEq(e, alSym("vec-set")) || alEq(e, alSym("put"))) && (!(invFns == nil)) && alHas(invFns, e)) {
			return alCons(nil, alCat("Effectful function '", alStr(fname), "' uses '", alStr(e), "' in a program whose declared types", " carry field invariants: a raw positional write could forge such a payload (fail closed)"))
		} else if ((!(invFns == nil)) && alHas(invFns, e)) {
			return alCons(nil, alCat("Effectful function '", alStr(fname), "' calls or references '", alStr(e), "', whose precondition or refined parameter invariant cannot be discharged in a", " non-pure body (call it from a pure function)"))
		} else {
			return alCons(true, nil)
		}
	} else if ((!pairp(e)) || (!alTruthy(xanProperListP(e)))) {
		return alCons(true, nil)
	} else if alEq(alHead(e), alSym("quote")) {
		return alCons(true, nil)
	} else if (symbolp(alHead(e)) &&
		(alEq(alHead(e), alSym("let")) ||
			alEq(alHead(e), alSym("let*")) ||
			alEq(alHead(e), alSym("par-let"))) &&
		(xanProperListLen(e) >= 2) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanLetOk(
			(bnd1(
				xanT12WalkEffBinds(
					alHead(alTail(e)),
					bnd,
					bnd,
					alEq(alHead(e), alSym("let*")),
					sopmap,
					vmap,
					invAdts,
					invFns,
					fname,
				),
			))(),
			xanT12WalkEffList(alTail(alTail(e)), bnd1, sopmap, vmap, invAdts, invFns, fname),
		)
	} else if (symbolp(alHead(e)) &&
		(alEq(alHead(e), alSym("bind")) || alEq(alHead(e), alSym("mv-let"))) &&
		(xanProperListLen(e) >= 4) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanLetOk(
			(_p(xanT12WalkEffExpr(nth(2, e), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
			xanT12WalkEffList(
				alTail(alTail(alTail(e))),
				xanT12EffLamPnames(alHead(alTail(e)), bnd),
				sopmap,
				vmap,
				invAdts,
				invFns,
				fname,
			),
		)
	} else if (symbolp(alHead(e)) &&
		alEq(alHead(e), alSym("lambda")) &&
		(xanProperListLen(e) >= 3) &&
		alTruthy(xanProperListP(alHead(alTail(e))))) {
		return xanT12WalkEffList(
			xanT12EffLamBody(alTail(alTail(e))),
			xanT12EffLamPnames(alHead(alTail(e)), bnd),
			sopmap,
			vmap,
			invAdts,
			invFns,
			fname,
		)
	} else if (symbolp(alHead(e)) && alEq(alHead(e), alSym("match")) && (xanProperListLen(e) >= 2)) {
		return xanLetOk(
			(_s(xanT12WalkEffExpr(alHead(alTail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
			xanT12WalkEffMatch(alTail(alTail(e)), bnd, sopmap, vmap, invAdts, invFns, fname),
		)
	} else if (symbolp(alHead(e)) && alEq(alHead(e), alSym("case")) && (xanProperListLen(e) >= 2)) {
		return xanLetOk(
			(_s(xanT12WalkEffExpr(alHead(alTail(e)), bnd, sopmap, vmap, invAdts, invFns, fname)))(),
			xanT12WalkEffCase(alTail(alTail(e)), bnd, sopmap, vmap, invAdts, invFns, fname),
		)
	} else if (symbolp(alHead(e)) && alEq(alHead(e), alSym("the")) && (xanProperListLen(e) == 3)) {
		return xanT12WalkEffExpr(nth(2, e), bnd, sopmap, vmap, invAdts, invFns, fname)
	} else {
		return xanT12WalkEffList(e, bnd, sopmap, vmap, invAdts, invFns, fname)
	}
}

// Walk all non-pure defuns rejecting unchecked invariant constructions and calls into invariant-assuming pure defs.
func xanT12CheckEffCtorsLoop(defuns any, sopmap any, vmap any, invAdts any, invFns any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		if alEq(alAt(d, 4), alSym("pure")) {
			return xanT12CheckEffCtorsLoop(alTail(defuns), sopmap, vmap, invAdts, invFns)
		} else {
			return xanLetOk(
				(_r(
					xanT12WalkEffList(
						alAt(d, 9),
						xanModBindSyms(alAt(d, 1), map[any]any{}),
						sopmap,
						vmap,
						invAdts,
						invFns,
						alAt(d, 0),
					),
				))(),
				xanT12CheckEffCtorsLoop(alTail(defuns), sopmap, vmap, invAdts, invFns),
			)
		}
	}
}

// Program-wide guard: a declared or instantiated invariant may only be established or consumed where the kernel checks it.
func xanT12CheckEffCtorsIn(defuns any, sopmap any, vmap any, smap any, dmap any, tsigs any) any {
	invSet := xanT14InvTypes(smap, dmap)
	return xanT12CheckEffCtorsLoop(
		defuns,
		sopmap,
		vmap,
		xanT12CollectInvAdts(defuns, smap, dmap, invSet),
		xanT12CollectInvFns(tsigs, invSet),
	)
}

// Wrapper preserving the 3-argument signature for callers without `smap`, `dmap`, or `tsigs`.
func xanT12CheckEffCtors(defuns any, sopmap any, vmap any) any {
	return xanT12CheckEffCtorsLoop(defuns, sopmap, vmap, map[any]any{}, map[any]any{})
}

// Does a raw alias target mention any refinement alias name anywhere inside it?
func xanT12RawRefLoop(stk any, rawmap any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (symbolp(e) && (!(rawmap == nil)) && alHas(rawmap, e)) {
			return true
		} else if pairp(e) {
			return xanT12RawRefLoop(alCons(alHead(e), alCons(alTail(e), rem)), rawmap)
		} else {
			return xanT12RawRefLoop(rem, rawmap)
		}
	}
}

// An alias target that MENTIONS a refinement without being one would expand to the bare base and erase the
// predicate at every use of the alias, so it fails closed here beside the existing alias cycle and size checks.
// A bare alias to a refined alias is not caught: the inheritance pass already gave it its own refinement.
func xanT12CheckAliasRefines(anames any, amap any, rawmap any) any {
	if (anames == nil) {
		return alCons(true, nil)
	} else {
		an := alHead(anames)
		arec := alGet(amap, an)
		tgt := func() any { if (arec == nil) { return nil }; return alAt(arec, 1) }()
		if (alHas(rawmap, an) || (arec == nil) || (!(alTruthy(xanT12RawRefLoop([]any{tgt}, rawmap))))) {
			return xanT12CheckAliasRefines(alTail(anames), amap, rawmap)
		} else {
			return alCons(nil, alCat("Type alias '", alStr(an), "' mentions a refinement type alias where its predicate would be erased: ", alStr(tgt)))
		}
	}
}

// Reject a refinement binder that shadows a declared nominal struct/ADT name or a builtin operation: the
// predicate would then read as if it constrained that declaration rather than the refined value. Type aliases
// (`amap`) are scoped per declaration and do not block binders in other aliases.
func xanT12BadBinderP(b any, tmap any, amap any, own any) any {
	return alAnd(
		(!(alEq(b, own))),
		func() any {
			return alOr(
				((!(tmap == nil)) && alHas(tmap, b) && ((amap == nil) || (!(alHas(amap, b))))),
				func() any {
					return xanReservedOpP(b)
				},
			)
		},
	)
}

// True when a field type expression stores an invariant: a refinement or closed symbol union at any depth, or a
// mention of a struct or ADT name already known to carry one.
func xanT14TyInvP(stk any, invSet any) any {
	if (stk == nil) {
		return nil
	} else {
		ty := alHead(stk)
		if (!(xanT12FtyRef(ty) == nil)) {
			return true
		} else if alTruthy(xanT12ClosedSymsetTypeP(ty)) {
			return true
		} else if symbolp(ty) {
			if ((!(ty == nil)) && alHas(invSet, ty)) {
				return true
			} else {
				return xanT14TyInvP(alTail(stk), invSet)
			}
		} else if (pairp(ty) && alTruthy(xanProperListP(ty)) && (!(alEq(alHead(ty), alSym("quote"))))) {
			return xanT14TyInvP(xanRevAppend(ty, alTail(stk)), invSet)
		} else {
			return xanT14TyInvP(alTail(stk), invSet)
		}
	}
}

// Field type expressions of every variant of one ADT record.
func xanT14VariantFtys(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		return xanT14VariantFtys(alTail(vs), xanT14FspecFtys(alTail(alHead(vs)), acc))
	}
}

// Field type expressions of a `(name . type)` field-spec list.
func xanT14FspecFtys(fs any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		return xanT14FspecFtys(alTail(fs), alCons(alTail(alHead(fs)), acc))
	}
}

// One fixpoint round: adds every struct or ADT name whose fields carry an invariant; returns (changed . set).
func xanT14InvRound(names any, smap any, dmap any, set any, changed any) any {
	if (names == nil) {
		return alCons(changed, set)
	} else {
		nm := alHead(names)
		ftys := func() any {
			if ((!(smap == nil)) && alHas(smap, nm)) {
				return xanT14FspecFtys(alAt(alGet(smap, nm), 1), nil)
			} else if ((!(dmap == nil)) && alHas(dmap, nm)) {
				return xanT14VariantFtys(alAt(alGet(dmap, nm), 1), nil)
			} else {
				return nil
			}
		}()
		if (alHas(set, nm) || (!(alTruthy(xanT14TyInvP(ftys, set))))) {
			return xanT14InvRound(alTail(names), smap, dmap, set, changed)
		} else {
			return xanT14InvRound(alTail(names), smap, dmap, alPut(set, nm, true), true)
		}
	}
}

// Iterates the round until no name is added; bounded by the number of declarations.
func xanT14InvFix(names any, smap any, dmap any, set any, fuel any) any {
	r := xanT14InvRound(names, smap, dmap, set, nil)
	if ((alHead(r) == nil) || (fuel <= 0)) {
		return alTail(r)
	} else {
		return xanT14InvFix(names, smap, dmap, alTail(r), alWrap((fuel - 1)))
	}
}

// Every declared struct or ADT whose values carry a field invariant directly or through a nested field, so an
// unchecked value of that type could break an invariant some `match` binder or accessor assumes.
func xanT14InvTypes(smap any, dmap any) any {
	names := xanRevAppend(
		func() any { if (smap == nil) { return nil }; return mapKeys(smap) }(),
		func() any { if (dmap == nil) { return nil }; return mapKeys(dmap) }(),
	)
	return xanT14InvFix(names, smap, dmap, map[any]any{}, alWrap((1 + xanProperListLen(names))))
}

// True when a semantic kind carries an invariant anywhere: a refined or closed-union kind, or a struct or ADT kind
// whose declaration (or any type argument) carries one.
func xanT14KindInvInP(stk any, invSet any) any {
	if (stk == nil) {
		return nil
	} else {
		k := xanStripUtd(alHead(stk))
		if (alTruthy(xanT12RefKP(k)) ||
			alTruthy(xanT12SymsetKP(k)) ||
			alTruthy(xanT18RefContainerKindP(k))) {
			return true
		} else if (!(pairp(k) && alTruthy(xanProperListP(k)))) {
			return xanT14KindInvInP(alTail(stk), invSet)
		} else if ((alEq(alHead(k), alSym("struct")) || alEq(alHead(k), alSym("data"))) &&
			pairp(alTail(k)) &&
			alHas(invSet, alHead(alTail(k)))) {
			return true
		} else {
			return xanT14KindInvInP(xanRevAppend(alTail(k), alTail(stk)), invSet)
		}
	}
}

// True when a parameter or field slot stores a struct or ADT whose invariant the receiver assumes; a bare refined or
// closed-union slot is excluded, since its `requires` is proved at every call site, and container elements stay
// unvalidated in the receiver anyway.
func xanT14SlotInvP(k any, invSet any) any {
	kk := xanStripUtd(k)
	if (!pairp(kk)) {
		return nil
	} else if alTruthy(xanT18RefContainerKindP(kk)) {
		return true
	} else if ((alEq(alHead(kk), alSym("struct")) || alEq(alHead(kk), alSym("data"))) && pairp(alTail(kk))) {
		return alOr(
			alHas(invSet, alHead(alTail(kk))),
			func() any {
				return xanT14KindInvInP(alTail(alTail(kk)), invSet)
			},
		)
	} else if alEq(alHead(kk), alSym("opt")) {
		return xanT14SlotInvP(alTail(kk), invSet)
	} else if (alEq(alHead(kk), alSym("union")) || alEq(alHead(kk), alSym("tuple"))) {
		return xanT14SlotsInvP(alTail(kk), invSet)
	} else {
		return nil
	}
}

// True when any kind in a member list is an invariant-carrying slot.
func xanT14SlotsInvP(ks any, invSet any) any {
	if (!pairp(ks)) {
		return nil
	} else if alTruthy(xanT14SlotInvP(alHead(ks), invSet)) {
		return true
	} else {
		return xanT14SlotsInvP(alTail(ks), invSet)
	}
}

// True when term `tid` is a `match` binder whose field invariant was assumed from a validated scrutinee.
func xanT14EvInvOkP(tid any, evs any) any {
	if (evs == nil) {
		return nil
	} else if (alEq(alAt(alHead(evs), 0), alSym("inv-ok")) && (alHead(alAt(alHead(evs), 1)) == tid)) {
		return true
	} else {
		return xanT14EvInvOkP(tid, alTail(evs))
	}
}

// Rejects an unvalidated argument for a slot that stores an invariant-carrying struct or ADT, unless the argument is
// a `match` binder of a validated scrutinee: the receiver would otherwise assume the invariant of a value nothing
// checked, laundering a forged payload into a trusted one.
func xanT14UtdInvArgs(aks any, aids any, st any, pkinds any, smap any, dmap any, what any) any {
	if (!alTruthy(xanAnyUtdP(aks))) {
		return alCons(true, nil)
	} else {
		return xanT14UtdInvLoop(aks, aids, xanStEvs(st), pkinds, xanT14InvTypes(smap, dmap), what)
	}
}

// Walks argument kinds against slot kinds for `xan-t14-utd-inv-args`.
func xanT14UtdInvLoop(aks any, aids any, evs any, pkinds any, invSet any, what any) any {
	if ((aks == nil) || (pkinds == nil) || (aids == nil)) {
		return alCons(true, nil)
	} else if (alTruthy(xanUtdP(alHead(aks))) &&
		alTruthy(xanT14SlotInvP(alHead(pkinds), invSet)) &&
		(!(alTruthy(xanT14EvInvOkP(alHead(aids), evs))))) {
		return alCons(nil, alCat("Verification error: unvalidated argument passed to ", what, " where the slot type carries a field invariant nothing checked (fail closed)"))
	} else {
		return xanT14UtdInvLoop(alTail(aks), alTail(aids), evs, alTail(pkinds), invSet, what)
	}
}

