// [Alien pure view (go) | 193 fns, 0 structs | 0 effectful]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults.
func xalValidCaseClausesP(cls any, seenDef any) any {
	if (cls == nil) {
		return true
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)) && (xalProperListLen(cl) >= 2))) {
			return nil
		} else {
			k := alHead(cl)
			if (alEq(k, alSym("else")) || alEq(k, true)) {
				if alTruthy(seenDef) {
					return nil
				} else {
					return xalValidCaseClausesP(alTail(cls), true)
				}
			} else if (pairp(k) && (!alTruthy(xalProperListP(k)))) {
				return nil
			} else {
				return xalValidCaseClausesP(alTail(cls), seenDef)
			}
		}
	}
}

// Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause.
func xalCaseBareVecKeyLoop(cls any) any {
	if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && vecp(alHead(alHead(cls)))) {
		return true
	} else {
		return xalCaseBareVecKeyLoop(alTail(cls))
	}
}

// Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
// the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
func xalCaseBareVecKeyP(args any) any {
	return alAnd(pairp(args), func() any { return xalCaseBareVecKeyLoop(alTail(args)) })
}

// Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
// alternatives (each compared with `equal`), nil / () is the empty set (never matches).
// Collects the alternative datums from a parenthesized `case` key list.
func xalCaseKeyList(xs any, acc any) any {
	if pairp(xs) {
		return xalCaseKeyList(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return reverse(acc)
	}
}

// Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`).
func xalCaseKeyAlts(key any, acc any) any {
	if (key == nil) {
		return nil
	} else if pairp(key) {
		return xalCaseKeyList(key, acc)
	} else {
		return []any{key}
	}
}

// Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`.
func xalEmitCaseClauses(clauses any, nf any, intVars any, tenv any, bvars any) any {
	if (clauses == nil) {
		return "AVal.nil"
	} else {
		cl := alHead(clauses)
		key := alHead(cl)
		body := xalEmitProgn(alTail(cl), nf, intVars, tenv, bvars)
		if (alEq(key, alSym("else")) || alEq(key, true)) {
			return body
		} else {
			return alCat("(if aTruth (aCaseHit __xal_sc [", xalJoin(xalEmitDatumList(xalCaseKeyAlts(key, nil), nil), ", "), "])", " then ", body, " else ", xalEmitCaseClauses(alTail(clauses), nf, intVars, tenv, bvars), ")")
		}
	}
}

// Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns.
func xalDesugarListPatRev(rpats any, acc any) any {
	if (rpats == nil) {
		return acc
	} else {
		return xalDesugarListPatRev(alTail(rpats), []any{alSym("cons"), alHead(rpats), acc})
	}
}

// Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`.
func xalDesugarListPat(pats any) any {
	return xalDesugarListPatRev(reverse(pats), nil)
}

// Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields.
func xalAvalPatVecConds(pats any, sv any, idx any, vmap any, smap any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		acc1 := xalAvalPatConds(
			alHead(pats),
			alCat("(aVecRef ", sv, " (AVal.int ", alStr(idx), "))"),
			vmap,
			smap,
			acc,
		)
		return xalAvalPatVecConds(alTail(pats), sv, alWrap((idx + 1)), vmap, smap, acc1)
	}
}

// Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`.
func xalAvalJoinPatConds(conds any) any {
	return xalFoldLeft("aPatAnd", alTail(conds), alHead(conds))
}

// Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern.
func xalAvalOrConds(alts any, sv any, vmap any, smap any, acc any) any {
	if (alts == nil) {
		return reverse(acc)
	} else {
		cs := reverse(xalAvalPatConds(alHead(alts), sv, vmap, smap, nil))
		cstr := func() any { if (cs == nil) { return "(some true)" }; return xalAvalJoinPatConds(cs) }()
		return xalAvalOrConds(alTail(alts), sv, vmap, smap, alCons(cstr, acc))
	}
}

// Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled).
func xalAvalPatConds(pat any, sv any, vmap any, smap any, acc any) any {
	if alTruthy(xalT18aPatP(pat)) {
		return xalT18aPatConds(pat, sv, vmap, smap, acc)
	} else if (pat == nil) {
		return alCons(alCat("(some (decide (", sv, " = AVal.nil)))"), acc)
	} else if alEq(pat, true) {
		return alCons(alCat("(some (decide (", sv, " = aTrue)))"), acc)
	} else if (numberp(pat) || stringp(pat)) {
		return alCons(alCat("(some (decide (", sv, " = ", xalEmitDatum(pat), ")))"), acc)
	} else if vecp(pat) {
		return alCons(alCat("(aPatEq ", sv, " ", xalEmitDatum(pat), ")"), acc)
	} else if symbolp(pat) {
		if alEq(pat, alSym("_")) {
			return acc
		} else if ((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
			vi := alGet(vmap, pat)
			tag := xalDataTag(alAt(vi, 0), alAt(vi, 1))
			c0 := alCat("(some (aTruth (aVecP ", sv, ")))")
			c1 := alCat("(some (decide (aVecLen ", sv, " = AVal.int 1)))")
			c2 := alCat("(aPatDataTag ", sv, " ", xalLeanStr(tag), ")")
			return alCons(c2, alCons(c1, alCons(c0, acc)))
		} else {
			return acc
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		args := alTail(pat)
		if (alEq(hd, alSym("quote")) && (xalProperListLen(args) == 1)) {
			return alCons(alCat("(aPatEq ", sv, " ", xalEmitDatum(alHead(args)), ")"), acc)
		} else if alEq(hd, alSym("__xa_vec_lit")) {
			return alCons(alCat("(aPatEq ", sv, " ", xalEmitDatum(pat), ")"), acc)
		} else if alEq(hd, alSym("or")) {
			if (args == nil) {
				return alCons("(some false)", acc)
			} else {
				aconds := xalAvalOrConds(args, sv, vmap, smap, nil)
				return alCons(xalFoldLeft("aPatOr", alTail(aconds), alHead(aconds)), acc)
			}
		} else if alEq(hd, alSym("list")) {
			return xalAvalPatConds(xalDesugarListPat(args), sv, vmap, smap, acc)
		} else if (alEq(hd, alSym("cons")) && (xalProperListLen(args) == 2)) {
			__th_1 := acc
			__th_2 := alCons(alCat("(some (aTruth (aPairp ", sv, ")))"), __th_1)
			__th_3 := xalAvalPatConds(nth(0, args), alCat("(aCar ", sv, ")"), vmap, smap, __th_2)
			return xalAvalPatConds(nth(1, args), alCat("(aCdr ", sv, ")"), vmap, smap, __th_3)
		} else if alEq(hd, alSym("vec")) {
			k := xalProperListLen(args)
			acc1 := alCons(alCat("(some (decide (aVecLen ", sv, " = AVal.int ", alStr(k), ")))"), alCons(alCat("(some (aTruth (aVecP ", sv, ")))"), acc))
			return xalAvalPatVecConds(args, sv, 0, vmap, smap, acc1)
		} else if ((!(vmap == nil)) && alHas(vmap, hd)) {
			vi := alGet(vmap, hd)
			k := xalProperListLen(alAt(vi, 2))
			if (!(xalProperListLen(args) == k)) {
				return alCons("(some false)", acc)
			} else {
				tag := xalDataTag(alAt(vi, 0), alAt(vi, 1))
				c0 := alCat("(some (aTruth (aVecP ", sv, ")))")
				c1 := alCat("(some (decide (aVecLen ", sv, " = AVal.int ", alStr(alWrap((k + 1))), ")))")
				c2 := alCat("(aPatDataTag ", sv, " ", xalLeanStr(tag), ")")
				return xalAvalPatVecConds(args, sv, 1, vmap, smap, alCons(c2, alCons(c1, alCons(c0, acc))))
			}
		} else if ((!(smap == nil)) && alHas(smap, hd)) {
			sr := alGet(smap, hd)
			k := xalProperListLen(alAt(sr, 1))
			if (!(xalProperListLen(args) == k)) {
				return alCons("(some false)", acc)
			} else {
				gpred := xalStructGuardPred(hd, sr)
				c0 := alCat("(some (", gpred, " ", sv, "))")
				return xalAvalPatVecConds(args, sv, 1, vmap, smap, alCons(c0, acc))
			}
		} else {
			return alCons("(some false)", acc)
		}
	} else {
		return alCons("(some false)", acc)
	}
}

// Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern.
func xalAvalPatVecBinds(pats any, sv any, idx any, vmap any, smap any, bnds any, bvs any) any {
	if (pats == nil) {
		return alCons(bnds, bvs)
	} else {
		res := xalAvalPatBinds(
			alHead(pats),
			alCat("(aVecRef ", sv, " (AVal.int ", alStr(idx), "))"),
			vmap,
			smap,
			bnds,
			bvs,
		)
		return xalAvalPatVecBinds(alTail(pats), sv, alWrap((idx + 1)), vmap, smap, alHead(res), alTail(res))
	}
}

// Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
// `xal-mnorm-pat` binds like any variable).
func xalAvalPatBinds(pat any, sv any, vmap any, smap any, bnds any, bvs any) any {
	if alTruthy(xalT18aPatP(pat)) {
		return xalT18aPatBinds(pat, sv, vmap, smap, bnds, bvs)
	} else if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return alCons(bnds, bvs)
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) ||
			((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return alCons(bnds, bvs)
		} else {
			return alCons(alCons(alCons(xalLeanVar(pat), sv), bnds), alCons(pat, bvs))
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		args := alTail(pat)
		if alEq(hd, alSym("quote")) {
			return alCons(bnds, bvs)
		} else if alEq(hd, alSym("list")) {
			return xalAvalPatBinds(xalDesugarListPat(args), sv, vmap, smap, bnds, bvs)
		} else if (alEq(hd, alSym("cons")) && (xalProperListLen(args) == 2)) {
			r1 := xalAvalPatBinds(nth(0, args), alCat("(aCar ", sv, ")"), vmap, smap, bnds, bvs)
			return xalAvalPatBinds(nth(1, args), alCat("(aCdr ", sv, ")"), vmap, smap, alHead(r1), alTail(r1))
		} else if alEq(hd, alSym("vec")) {
			return xalAvalPatVecBinds(args, sv, 0, vmap, smap, bnds, bvs)
		} else if (((!(vmap == nil)) && alHas(vmap, hd)) || ((!(smap == nil)) && alHas(smap, hd))) {
			return xalAvalPatVecBinds(args, sv, 1, vmap, smap, bnds, bvs)
		} else {
			return alCons(bnds, bvs)
		}
	} else {
		return alCons(bnds, bvs)
	}
}

// Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables.
func xalAvalWrapBindsRev(rbnds any, bstr any) any {
	if (rbnds == nil) {
		return bstr
	} else {
		b := alHead(rbnds)
		return xalAvalWrapBindsRev(
			alTail(rbnds),
			alCat("(let ", alHead(b), " := ", alTail(b), "; ", bstr, ")"),
		)
	}
}

// Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor.
func xalPatListHasAdtP(pats any, vmap any) any {
	if (pats == nil) {
		return nil
	} else if alTruthy(xalPatHasAdtP(alHead(pats), vmap)) {
		return true
	} else {
		return xalPatListHasAdtP(alTail(pats), vmap)
	}
}

// Checks whether a single pattern references a `data` variant constructor (including inside `or`).
func xalPatHasAdtP(pat any, vmap any) any {
	if (symbolp(pat) &&
		(!(alEq(pat, true))) &&
		(!(alEq(pat, alSym("else")))) &&
		(!(alEq(pat, alSym("_")))) &&
		alHas(vmap, pat)) {
		return true
	} else if (pairp(pat) &&
		symbolp(alHead(pat)) &&
		alTruthy(xalnTagP(pat, alSym("or"))) &&
		alTruthy(xalProperListP(pat))) {
		return xalPatListHasAdtP(alTail(pat), vmap)
	} else if (pairp(pat) && symbolp(alHead(pat)) && alHas(vmap, alHead(pat))) {
		return true
	} else {
		return nil
	}
}

// Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics.
func xalMatchHasAdtP(clauses any, vmap any) any {
	if ((clauses == nil) || (vmap == nil)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xalMatchHasAdtP(alTail(clauses), vmap)
		} else if alTruthy(xalPatHasAdtP(alHead(cl), vmap)) {
			return true
		} else {
			return xalMatchHasAdtP(alTail(clauses), vmap)
		}
	}
}

// Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
// alternative is an ordinary binder).
func xalPatOrLitTP(pat any) any {
	return alEq(pat, true)
}

// Tags each match clause with whether it originated from an expanded `(or ...)` pattern.
func xalTagMatchClauses(clauses any, fromOr any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		return xalTagMatchClauses(alTail(clauses), fromOr, alCons([]any{alHead(clauses), fromOr}, acc))
	}
}

// Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal.
func xalMatchExpandOrTaggedRev(ralts any, restCl any, rest any) any {
	if (ralts == nil) {
		return rest
	} else {
		return xalMatchExpandOrTaggedRev(
			alTail(ralts),
			restCl,
			alCons([]any{alCons(alHead(ralts), restCl), true}, rest),
		)
	}
}

// Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body.
func xalMatchExpandOrClausesRev(ralts any, restCl any, rest any) any {
	if (ralts == nil) {
		return rest
	} else {
		return xalMatchExpandOrClausesRev(alTail(ralts), restCl, alCons(alCons(alHead(ralts), restCl), rest))
	}
}

// Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`.
func xalOrPatFlatAlts(pats any, acc any) any {
	if (pats == nil) {
		return reverse(acc)
	} else if (pairp(alHead(pats)) &&
		alTruthy(xalProperListP(alHead(pats))) &&
		alTruthy(xalnTagP(alHead(pats), alSym("or")))) {
		return xalOrPatFlatAlts(alTail(pats), xalRevAppend(xalOrPatFlatAlts(cdar(pats), nil), acc))
	} else {
		return xalOrPatFlatAlts(alTail(pats), alCons(alHead(pats), acc))
	}
}

// One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range.
func xalDigestStep(h any, b any, p any) any {
	return (alWrap(((h ^ b) * p)) & 4294967295)
}

// Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
// practically never shares a digest.
func xalDigestBytes(s any, i any, n any, h0 any, h1 any, h2 any, h3 any) any {
	if (i >= n) {
		return []any{h0, h1, h2, h3}
	} else {
		b := alAt(s, i)
		return xalDigestBytes(
			s,
			alWrap((i + 1)),
			n,
			xalDigestStep(h0, b, 16777619),
			xalDigestStep(h1, b, 16777639),
			xalDigestStep(h2, b, 16777213),
			xalDigestStep(h3, b, 16777259),
		)
	}
}

// Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
// are carried in the tag so no other fragment triple can re-associate into the same digest input.
func xalArmDigest(cstr any, bstr any, rstr any) any {
	h0 := xalDigestBytes(cstr, 0, alLen(cstr), 2166136261, 2166136287, 2166136243, 2166136301)
	h1 := xalDigestBytes(bstr, 0, alLen(bstr), alAt(h0, 0), alAt(h0, 1), alAt(h0, 2), alAt(h0, 3))
	h2 := xalDigestBytes(rstr, 0, alLen(rstr), alAt(h1, 0), alAt(h1, 1), alAt(h1, 2), alAt(h1, 3))
	return alCat(alStr(alLen(cstr)), "-", alStr(alLen(bstr)), "-", alStr(alLen(rstr)), "-", alStr(alAt(h2, 0)), "-", alStr(alAt(h2, 1)), "-", alStr(alAt(h2, 2)), "-", alStr(alAt(h2, 3)))
}

// Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
// undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
// `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
// the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
// may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
func xalMatchPatTestAs(cstr any, bstr any, dstr any, rstr any) any {
	return alCat("(if aTruth (aPatTake ", cstr, " (aUnmodelled \"match:", xalArmDigest(cstr, bstr, dstr), "\" __xal_m)) then ", bstr, " else ", rstr, ")")
}

// Emits an arm test whose fallthrough text is also the digested fallthrough.
func xalMatchPatTest(cstr any, bstr any, rstr any) any {
	return xalMatchPatTestAs(cstr, bstr, rstr, rstr)
}

// Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
// guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
// whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
func xalEmitOrGuardAlts(alts any, guard any, body any, nf any, intVars any, tenv any, bvars any) any {
	if (alts == nil) {
		return "__xal_ofall ()"
	} else {
		pat := alHead(alts)
		vmap := xalTenvVmap(tenv)
		smap := xalTenvSmap(tenv)
		isWild := alEq(pat, alSym("_"))
		conds := func() any { if alTruthy(isWild) { return nil }; return reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, nil)) }()
		bres := func() any { if alTruthy(isWild) { return alCons(nil, nil) }; return xalAvalPatBinds(pat, "__xal_m", vmap, smap, nil, nil) }()
		newBvs := xalAppendFast(alTail(bres), bvars)
		iv2 := xalRemoveSyms(alTail(bres), intVars)
		arm := xalAvalWrapBindsRev(
			alHead(bres),
			alCat("(if aTruth ", xalEmitExpr(guard, nf, iv2, tenv, newBvs), " then ", xalEmitProgn(body, nf, iv2, tenv, newBvs), " else __xal_ofall ())"),
		)
		if (conds == nil) {
			return arm
		} else {
			cstr := xalAvalJoinPatConds(conds)
			rstr := xalEmitOrGuardAlts(alTail(alts), guard, body, nf, intVars, tenv, bvars)
			return xalMatchPatTest(cstr, arm, rstr)
		}
	}
}

// Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`).
func xalDistPatOr(pat any, cap_2 any) any {
	if (cap_2 <= 0) {
		return []any{pat}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && alEq(alHead(pat), alSym("or"))) {
		return xalDistPatOrAlts(alTail(pat), cap_2, nil)
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(!(alEq(alHead(pat), alSym("quote")))) &&
		(!(alEq(alHead(pat), alSym("__xa_vec_lit"))))) {
		argLists := xalDistPatArgs(alTail(pat), cap_2)
		return xalWrapCtorArgLists(alHead(pat), argLists, nil)
	} else {
		return []any{pat}
	}
}

// Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution.
func xalDistPatOrAlts(alts any, cap_2 any, acc any) any {
	if ((alts == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		xs := xalDistPatOr(alHead(alts), cap_2)
		n := xalProperListLen(xs)
		return xalDistPatOrAlts(alTail(alts), alWrap((cap_2 - n)), xalRevAppend(xs, acc))
	}
}

// Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`.
func xalDistPatArgs(args any, cap_2 any) any {
	if (args == nil) {
		return []any{nil}
	} else {
		heads := xalDistPatOr(alHead(args), cap_2)
		tails := xalDistPatArgs(alTail(args), cap_2)
		return xalCartConsPats(heads, tails, cap_2, nil)
	}
}

// Prepends each head pattern onto every tail pattern list up to `cap` total rows.
func xalCartConsPats(heads any, tails any, cap_2 any, acc any) any {
	if ((heads == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		row := xalConsEachTail(alHead(heads), tails, cap_2, nil)
		n := xalProperListLen(row)
		return xalCartConsPats(alTail(heads), tails, alWrap((cap_2 - n)), xalRevAppend(row, acc))
	}
}

// Prepends one head pattern onto each tail list up to `cap` entries.
func xalConsEachTail(h any, tails any, cap_2 any, acc any) any {
	if ((tails == nil) || (cap_2 <= 0)) {
		return reverse(acc)
	} else {
		return xalConsEachTail(h, alTail(tails), alWrap((cap_2 - 1)), alCons(alCons(h, alHead(tails)), acc))
	}
}

// Wraps each distributed constructor argument list back with its constructor head symbol.
func xalWrapCtorArgLists(hd any, argLists any, acc any) any {
	if (argLists == nil) {
		return reverse(acc)
	} else {
		return xalWrapCtorArgLists(hd, alTail(argLists), alCons(alCons(hd, alHead(argLists)), acc))
	}
}

// Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
// 128-bit running digest `rh` of the entire remaining fallthrough chain.
// local
func xalArmDigestMerkle(cstr string, bstr string, remLen int64, rh any) string {
	rsig := alCat(alStr(remLen), "-", alStr(alAt(rh, 0)), "-", alStr(alAt(rh, 1)), "-", alStr(alAt(rh, 2)), "-", alStr(alAt(rh, 3)))
	h0 := xalDigestBytes(cstr, 0, alLen(cstr), 2166136261, 2166136287, 2166136243, 2166136301)
	h1 := xalDigestBytes(bstr, 0, alLen(bstr), alAt(h0, 0), alAt(h0, 1), alAt(h0, 2), alAt(h0, 3))
	h2 := xalDigestBytes(rsig, 0, alLen(rsig), alAt(h1, 0), alAt(h1, 1), alAt(h1, 2), alAt(h1, 3))
	return alCat(alStr(alLen(cstr)), "-", alStr(alLen(bstr)), "-", alStr(remLen), "-", alStr(alAt(h2, 0)), "-", alStr(alAt(h2, 1)), "-", alStr(alAt(h2, 2)), "-", alStr(alAt(h2, 3)))
}

// Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests.
// local
func xalEmitMatchFoldExact(frames any, acc string) string {
	if (frames == nil) {
		return acc
	} else {
		fr := alHead(frames)
		kind := alAt(fr, 0)
		a := alAt(fr, 1)
		b := alAt(fr, 2)
		nxt := func() any {
			if alEq(kind, alSym("plain")) {
				return xalMatchPatTest(a, b, acc)
			} else if alEq(kind, alSym("or-guard")) {
				return alCat("(let __xal_ofall := fun (_ : Unit) => ", acc, "; ", a, ")")
			} else if (a == nil) {
				return alCat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", b, ")")
			} else {
				return alCat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", xalMatchPatTestAs(a, b, acc, "__xal_fall ()"), ")")
			}
		}()
		return xalEmitMatchFoldExact(alTail(frames), nxt)
	}
}

// Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`.
// local
func xalEmitMatchFoldFast(frames any, base string, remLen int64, rh any, pfxs any, revSfxs any) string {
	if (frames == nil) {
		return bytesConcat(xalRevAppend(reverse(pfxs), alCons(base, reverse(revSfxs))))
	} else {
		fr := alHead(frames)
		kind := alAt(fr, 0)
		a := alAt(fr, 1)
		b := alAt(fr, 2)
		ps := func() any {
			if alEq(kind, alSym("plain")) {
				tag := xalArmDigestMerkle(a, b, remLen, rh)
				return alCons(alCat("(if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else "), ")")
			} else if alEq(kind, alSym("or-guard")) {
				return alCons("(let __xal_ofall := fun (_ : Unit) => ", alCat("; ", a, ")"))
			} else if (a == nil) {
				return alCons("(let __xal_fall := fun (_ : Unit) => ", alCat("; ", b, ")"))
			} else {
				tag := xalArmDigestMerkle(a, b, remLen, rh)
				return alCons("(let __xal_fall := fun (_ : Unit) => ", alCat("; (if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else __xal_fall ()))"))
			}
		}()
		pfx := alHead(ps)
		sfx := alTail(ps)
		nlen := alWrap((remLen + alWrap((alLen(pfx) + alLen(sfx)))))
		h1 := xalDigestBytes(pfx, 0, alLen(pfx), alAt(rh, 0), alAt(rh, 1), alAt(rh, 2), alAt(rh, 3))
		h2 := xalDigestBytes(sfx, 0, alLen(sfx), alAt(h1, 0), alAt(h1, 1), alAt(h1, 2), alAt(h1, 3))
		return xalEmitMatchFoldFast(alTail(frames), base, nlen, h2, alCons(pfx, pfxs), alCons(sfx, revSfxs))
	}
}

// Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches.
// local
func xalEmitMatchFinish(frames any, nFr int64, base string) string {
	if (nFr <= 64) {
		return xalEmitMatchFoldExact(frames, base)
	} else {
		bh := xalDigestBytes(base, 0, alLen(base), 2166136261, 2166136287, 2166136243, 2166136301)
		return xalEmitMatchFoldFast(frames, base, alLen(base), bh, nil, nil)
	}
}

// Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base.
// local
func xalEmitMatchCollect(clauses any, nf any, intVars any, tenv any, bvars any, isAdt any, nFr int64, frames any) string {
	if (clauses == nil) {
		return xalEmitMatchFinish(frames, nFr, "AVal.nil")
	} else {
		item := alHead(clauses)
		cl := func() any { if vecp(item) { return alAt(item, 0) }; return item }()
		fromOr := func() any { if vecp(item) { return alAt(item, 1) }; return nil }()
		sr := xalSplitMatchClause(cl)
		if (alAt(sr, 0) == nil) {
			return xalEmitMatchCollect(alTail(clauses), nf, intVars, tenv, bvars, isAdt, nFr, frames)
		} else if alTruthy(xalT18aClauseP(sr)) {
			if alEq(alAt(sr, 1), alSym("__xt18a_end")) {
				return xalEmitMatchFinish(frames, nFr, "(AVal.err \"Match failure\")")
			} else {
				pr := xalT18aPrepClause(sr, nf, intVars, tenv, bvars)
				return xalEmitMatchCollect(
					alTail(clauses),
					nf,
					intVars,
					tenv,
					bvars,
					isAdt,
					alWrap((nFr + 1)),
					alCons([]any{alSym("guard"), alHead(pr), alTail(pr)}, frames),
				)
			}
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body0 := alAt(sr, 4)
			body := func() any { if (body0 == nil) { return []any{nil} }; return body0 }()
			topOr := alAnd(
				pairp(pat),
				func() any {
					return alAnd(xalProperListP(pat), func() any { return xalnTagP(pat, alSym("or")) })
				},
			)
			nestedOr := alAnd((!alTruthy(topOr)), func() any { return xalPatHasOrP(pat) })
			if (alTruthy(topOr) || alTruthy(nestedOr)) {
				alts := func() any { if alTruthy(topOr) { return alTail(pat) }; return xalDistPatOr(pat, 64) }()
				if (alts == nil) {
					return xalEmitMatchCollect(alTail(clauses), nf, intVars, tenv, bvars, isAdt, nFr, frames)
				} else if alTruthy(hasg) {
					ob := xalEmitOrGuardAlts(xalOrPatFlatAlts(alts, nil), guard, body, nf, intVars, tenv, bvars)
					return xalEmitMatchCollect(
						alTail(clauses),
						nf,
						intVars,
						tenv,
						bvars,
						isAdt,
						alWrap((nFr + 1)),
						alCons([]any{alSym("or-guard"), ob, ""}, frames),
					)
				} else {
					return xalEmitMatchCollect(
						xalMatchExpandOrTaggedRev(reverse(alts), alTail(cl), alTail(clauses)),
						nf,
						intVars,
						tenv,
						bvars,
						isAdt,
						nFr,
						frames,
					)
				}
			} else {
				vmap := xalTenvVmap(tenv)
				smap := xalTenvSmap(tenv)
				isWild := alOr(
					alEq(pat, alSym("_")),
					func() any {
						return alAnd(
							(!alTruthy(fromOr)),
							func() any {
								return alAnd(alEq(pat, true), func() any { return isAdt })
							},
						)
					},
				)
				conds := func() any { if alTruthy(isWild) { return nil }; return reverse(xalAvalPatConds(pat, "__xal_m", vmap, smap, nil)) }()
				bres := func() any { if alTruthy(isWild) { return alCons(nil, nil) }; return xalAvalPatBinds(pat, "__xal_m", vmap, smap, nil, nil) }()
				rbnds := alHead(bres)
				newBvs := xalAppendFast(alTail(bres), bvars)
				iv2 := xalRemoveSyms(alTail(bres), intVars)
				rawBstr := xalEmitProgn(body, nf, iv2, tenv, newBvs)
				if alTruthy(hasg) {
					gstr := xalEmitExpr(guard, nf, iv2, tenv, newBvs)
					gbody := xalAvalWrapBindsRev(
						rbnds,
						alCat("(if aTruth ", gstr, " then ", rawBstr, " else __xal_fall ())"),
					)
					cstr := func() any { if (conds == nil) { return nil }; return xalAvalJoinPatConds(conds) }()
					return xalEmitMatchCollect(
						alTail(clauses),
						nf,
						intVars,
						tenv,
						bvars,
						isAdt,
						alWrap((nFr + 1)),
						alCons([]any{alSym("guard"), cstr, gbody}, frames),
					)
				} else {
					bstr := xalAvalWrapBindsRev(rbnds, rawBstr)
					if (conds == nil) {
						return xalEmitMatchFinish(frames, nFr, bstr)
					} else {
						return xalEmitMatchCollect(
							alTail(clauses),
							nf,
							intVars,
							tenv,
							bvars,
							isAdt,
							alWrap((nFr + 1)),
							alCons([]any{alSym("plain"), xalAvalJoinPatConds(conds), bstr}, frames),
						)
					}
				}
			}
		}
	}
}

// Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks.
func xalEmitMatchClauses(clauses any, nf any, intVars any, tenv any, bvars any, isAdt any) any {
	return xalEmitMatchCollect(clauses, nf, intVars, tenv, bvars, isAdt, 0, nil)
}

// Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms.
func xalEmitMatch(scrut any, clauses any, nf any, intVars any, tenv any, bvars any) any {
	isAdt := xalMatchHasAdtP(clauses, xalTenvVmap(tenv))
	return alCat("(let __xal_m := ", xalEmitExpr(scrut, nf, intVars, tenv, bvars), "; if aIsErr __xal_m then __xal_m else ", xalEmitMatchClauses(xalTagMatchClauses(clauses, nil, nil), nf, intVars, tenv, bvars, isAdt), ")")
}

// Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`).
func xalRemoveSym(sym any, xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalRemoveSym(
			sym,
			alTail(xs),
			func() any { if alTruthy(xalnTagP(xs, sym)) { return acc }; return alCons(alHead(xs), acc) }(),
		)
	}
}

// Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing.
func xalRemoveSyms(syms any, xs any) any {
	if ((syms == nil) || (xs == nil)) {
		return xs
	} else {
		return xalRemoveSyms(alTail(syms), xalRemoveSym(alHead(syms), xs, nil))
	}
}

// Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars.
func xalEmitLetStar(binds any, body any, nf any, intVars any, tenv any, bvars any) any {
	if (binds == nil) {
		return xalEmitProgn(body, nf, intVars, tenv, bvars)
	} else {
		b := alHead(binds)
		vsym := xalLetLhsSym(alHead(b))
		vname := xalLeanVar(vsym)
		vexpr := xalEmitExpr(alHead(alTail(b)), nf, intVars, tenv, bvars)
		iv2 := xalRemoveSym(vsym, intVars, nil)
		return alCat("(let ", vname, " := ", vexpr, "; ", xalEmitLetStar(alTail(binds), body, nf, iv2, tenv, alCons(vsym, bvars)), ")")
	}
}

// Collects encoded Lean local parameter names for a parallel `let` binding header.
func xalLetParamNames(binds any, acc any) any {
	if (binds == nil) {
		return reverse(acc)
	} else {
		return xalLetParamNames(alTail(binds), alCons(xalLeanVar(xalLetLhsSym(alHead(alHead(binds)))), acc))
	}
}

// Emits all parallel `let` initializer expressions under the outer lexical environment.
func xalLetValExprs(binds any, nf any, intVars any, tenv any, bvars any, acc any) any {
	if (binds == nil) {
		return reverse(acc)
	} else {
		return xalLetValExprs(
			alTail(binds),
			nf,
			intVars,
			tenv,
			bvars,
			alCons(xalEmitExpr(alHead(alTail(alHead(binds))), nf, intVars, tenv, bvars), acc),
		)
	}
}

// Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other.
func xalEmitLet(binds any, body any, nf any, intVars any, tenv any, bvars any) any {
	if (binds == nil) {
		return xalEmitProgn(body, nf, intVars, tenv, bvars)
	} else if (alTail(binds) == nil) {
		return xalEmitLetStar(binds, body, nf, intVars, tenv, bvars)
	} else {
		pnames := xalLetParamNames(binds, nil)
		vexprs := xalLetValExprs(binds, nf, intVars, tenv, bvars, nil)
		bns := xalBindNames(binds, nil)
		bvars2 := xalAppendFast(bns, bvars)
		iv2 := xalRemoveSyms(bns, intVars)
		bstr := xalEmitProgn(body, nf, iv2, tenv, bvars2)
		return alCat("((fun ", xalJoin(pnames, " "), " => ", bstr, ") ", xalJoin(vexprs, " "), ")")
	}
}

// Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form.
func xalEmitMvTmpBinds(es any, idx any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xalEmitMvTmpBinds(
			alTail(es),
			alWrap((idx + 1)),
			alCons(alCat("let __xal_mv", alStr(idx), " := ", alHead(es), "; "), acc),
		)
	}
}

// Runtime semantics (observed): the first variable gets the producer's first value, the remaining
// variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
// (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
func xalEmitMvVars(vars any, idx any, nvals any, bstr any) any {
	if (vars == nil) {
		return bstr
	} else {
		v := xalLeanVar(alHead(vars))
		return alCat("(let ", v, " := ", func() any { if (idx < nvals) { return alCat("__xal_mv", alStr(idx)) }; return "AVal.nil" }(), "; ", xalEmitMvVars(alTail(vars), alWrap((idx + 1)), nvals, bstr), ")")
	}
}

// Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration.
func xalAvalDataTagPreds(tname any, vs any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else {
		v := alHead(vs)
		tag := xalDataTag(tname, alAt(v, 0))
		return xalAvalDataTagPreds(
			tname,
			alTail(vs),
			alCons(alCat("aIsDataTag ", xalLeanStr(tag), " __xal_v"), acc),
		)
	}
}

// Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags.
func xalAvalUnionMemberPred(m any, tenv any) any {
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	tps := func() any { if ((!(tenv == nil)) && (alLen(tenv) >= 5)) { return alAt(tenv, 4) }; return nil }()
	if (m == nil) {
		return "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)"
	} else if symbolp(m) {
		if ((!(tps == nil)) && (!(member(m, tps) == nil))) {
			return "(fun _ => true)"
		} else {
			s := xalUnbangTypeStr(m)
			if (alEqual(s, "any") || alEqual(s, "val")) {
				return "(fun _ => true)"
			} else if (alEqual(s, "bool") || alEqual(s, "boolean")) {
				return "aIsBoolMember"
			} else if alEqual(s, "pid") {
				return "aIsPid"
			} else if (alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "slice") || alEqual(s, "future")) {
				return alCat("(aIsUnmodelledTag ", xalLeanStr(s), ")")
			} else {
				p := xalAvalTypePredFn(m, tenv)
				if (p == nil) {
					return "(aIsUnmodelledTag \"unknown\")"
				} else {
					return p
				}
			}
		}
	} else if (pairp(m) && alTruthy(xalProperListP(m)) && symbolp(alHead(m))) {
		args := alTail(m)
		s := xalUnbangTypeStr(alHead(m))
		if alEqual(s, "pid") {
			return "aIsPid"
		} else if alEqual(s, "?") {
			return alCat("(aIsOpt ", xalAvalUnionMemberPred(alHead(args), tenv), ")")
		} else if alEqual(s, "or") {
			return alCat("(aIsUnion [", xalJoin(xalAvalUnionPreds(args, tenv, nil), ", "), "])")
		} else if (alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "future") || alEqual(s, "values")) {
			return alCat("(aIsUnmodelledTag ", xalLeanStr(s), ")")
		} else if alEqual(s, "struct") {
			nm := func() any { if pairp(args) { return alHead(args) }; return nil }()
			if (symbolp(nm) &&
				(((!(smap == nil)) && alHas(smap, nm)) || ((!(dmap == nil)) && alHas(dmap, nm)))) {
				return xalAvalUnionMemberPred(nm, tenv)
			} else {
				return "(aIsUnmodelledTag \"unknown\")"
			}
		} else {
			p := xalAvalTypePredFn(m, tenv)
			if (p == nil) {
				return "(aIsUnmodelledTag \"unknown\")"
			} else {
				return p
			}
		}
	} else {
		return "(aIsUnmodelledTag \"unknown\")"
	}
}

// Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`.
func xalAvalUnionPreds(ms any, tenv any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		return xalAvalUnionPreds(alTail(ms), tenv, alCons(xalAvalUnionMemberPred(alHead(ms), tenv), acc))
	}
}

// Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists).
func xalAvalTypePredFn(ty any, tenv any) any {
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	tps := func() any { if ((!(tenv == nil)) && (alLen(tenv) >= 5)) { return alAt(tenv, 4) }; return nil }()
	if (ty == nil) {
		return nil
	} else if (!(xalT12SymlitName(ty) == nil)) {
		return alCat("(fun __xal_v => decide (__xal_v = AVal.sym ", xalLeanStr(xalT12SymlitName(ty)), "))")
	} else if symbolp(ty) {
		if ((!(tps == nil)) && (!(member(ty, tps) == nil))) {
			return nil
		} else {
			s := xalUnbangTypeStr(ty)
			if ((alEqual(s, "num") || alEqual(s, "number")) && (!(smap == nil)) && alHas(smap, ty)) {
				return xalStructGuardPred(ty, alGet(smap, ty))
			} else if ((alEqual(s, "num") || alEqual(s, "number")) && (!(dmap == nil)) && alHas(dmap, ty)) {
				disjs := xalAvalDataTagPreds(ty, alAt(alGet(dmap, ty), 1), nil)
				if (disjs == nil) {
					return "(fun _ => false)"
				} else {
					return alCat("(fun __xal_v => ", xalJoin(disjs, " || "), ")")
				}
			} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
				return "aIn61"
			} else if alTruthy(xalT15RecSymOkP(s)) {
				return alCat("aIsRec_", alSub(s, 10, alLen(s)))
			} else if (alEqual(s, "int") || alEqual(s, "integer")) {
				return "aIsInt"
			} else if (alEqual(s, "num") || alEqual(s, "number")) {
				return "aIsNum"
			} else if (alEqual(s, "f64") || alEqual(s, "float")) {
				return "aIsFloat"
			} else if (alEqual(s, "str") || alEqual(s, "string")) {
				return "aIsStr"
			} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
				return "aIsSym"
			} else if (alEqual(s, "bool") || alEqual(s, "boolean") || alEqual(s, "any") || alEqual(s, "val")) {
				return nil
			} else if alEqual(s, "pid") {
				return "aIsPid"
			} else if alEqual(s, "pair") {
				return "aIsPair"
			} else if alEqual(s, "list") {
				return "aIsList"
			} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
				return "aIsVec"
			} else if alEqual(s, "pvec") {
				return "aIsPvec"
			} else if alEqual(s, "map") {
				return "aIsMap"
			} else if alEqual(s, "i64-vec") {
				return "aIsI64Vec"
			} else if alEqual(s, "f64-vec") {
				return "aIsF64Vec"
			} else if alEqual(s, "f32-vec") {
				return "aIsF32Vec"
			} else if alEqual(s, "i32-vec") {
				return "aIsI32Vec"
			} else if alEqual(s, "u8-vec") {
				return "aIsU8Vec"
			} else if alEqual(s, "strbuf") {
				return "aIsStrbuf"
			} else if ((!(smap == nil)) && alHas(smap, ty)) {
				return xalStructGuardPred(ty, alGet(smap, ty))
			} else if ((!(dmap == nil)) && alHas(dmap, ty)) {
				disjs := xalAvalDataTagPreds(ty, alAt(alGet(dmap, ty), 1), nil)
				if (disjs == nil) {
					return "(fun _ => false)"
				} else {
					return alCat("(fun __xal_v => ", xalJoin(disjs, " || "), ")")
				}
			} else {
				return nil
			}
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		args := alTail(ty)
		s := xalUnbangTypeStr(alHead(ty))
		if alTruthy(xalT18CtrTypeP(ty)) {
			return xalT18CtrAvalPred(ty)
		} else if alEqual(s, "?") {
			ip := xalAvalTypePredFn(alHead(args), tenv)
			if (ip == nil) {
				return nil
			} else {
				return alCat("(aIsOpt ", ip, ")")
			}
		} else if alEqual(s, "pid") {
			return "aIsPid"
		} else if alEqual(s, "or") {
			return alCat("(aIsUnion [", xalJoin(xalAvalUnionPreds(args, tenv, nil), ", "), "])")
		} else if alEqual(s, "tuple") {
			return alCat("(aIsTuple ", alStr(xalProperListLen(args)), ")")
		} else if alEqual(s, "list") {
			return "aIsList"
		} else if alEqual(s, "pair") {
			return "aIsPair"
		} else if alEqual(s, "vec") {
			if ((xalProperListLen(args) == 2) && alTruthy(xalVecLenLitP(alHead(alTail(args))))) {
				return alCat("(aIsVecLen ", alStr(alHead(alTail(args))), ")")
			} else {
				return "aIsVec"
			}
		} else if alEqual(s, "vector") {
			return "aIsVec"
		} else if alEqual(s, "i64-vec") {
			if ((xalProperListLen(args) == 1) && alTruthy(xalVecLenLitP(alHead(args)))) {
				return alCat("(aIsI64VecLen ", alStr(alHead(args)), ")")
			} else {
				return "aIsI64Vec"
			}
		} else if alEqual(s, "i32-vec") {
			if ((xalProperListLen(args) == 1) && alTruthy(xalVecLenLitP(alHead(args)))) {
				return alCat("(aIsI32VecLen ", alStr(alHead(args)), ")")
			} else {
				return "aIsI32Vec"
			}
		} else if alEqual(s, "u8-vec") {
			if ((xalProperListLen(args) == 1) && alTruthy(xalVecLenLitP(alHead(args)))) {
				return alCat("(aIsU8VecLen ", alStr(alHead(args)), ")")
			} else {
				return "aIsU8Vec"
			}
		} else if alEqual(s, "f64-vec") {
			if ((xalProperListLen(args) == 1) && alTruthy(xalVecLenLitP(alHead(args)))) {
				return alCat("(aIsF64VecLen ", alStr(alHead(args)), ")")
			} else {
				return "aIsF64Vec"
			}
		} else if alEqual(s, "f32-vec") {
			if ((xalProperListLen(args) == 1) && alTruthy(xalVecLenLitP(alHead(args)))) {
				return alCat("(aIsF32VecLen ", alStr(alHead(args)), ")")
			} else {
				return "aIsF32Vec"
			}
		} else if alEqual(s, "pvec") {
			return "aIsPvec"
		} else if alEqual(s, "map") {
			return "aIsMap"
		} else if alEqual(s, "struct") {
			nm := func() any { if pairp(args) { return alHead(args) }; return nil }()
			if (symbolp(nm) &&
				(((!(smap == nil)) && alHas(smap, nm)) || ((!(dmap == nil)) && alHas(dmap, nm)))) {
				return xalAvalTypePredFn(nm, tenv)
			} else {
				return nil
			}
		} else if ((!(smap == nil)) && alHas(smap, hd)) {
			return xalStructGuardPred(hd, alGet(smap, hd))
		} else if ((!(dmap == nil)) && alHas(dmap, hd)) {
			disjs := xalAvalDataTagPreds(hd, alAt(alGet(dmap, hd), 1), nil)
			if (disjs == nil) {
				return "(fun _ => false)"
			} else {
				return alCat("(fun __xal_v => ", xalJoin(disjs, " || "), ")")
			}
		} else {
			return "(fun _ => false)"
		}
	} else {
		return "(fun _ => false)"
	}
}

// Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
// bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
// and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
func xalAvalWrapValGuard(ty any, valExpr any, bodyExpr any, tenv any, allowBig any) any {
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	tps := func() any { if ((!(tenv == nil)) && (alLen(tenv) >= 5)) { return alAt(tenv, 4) }; return nil }()
	u := xalUnwrapOptType(ty, nil)
	isOpt := alHead(u)
	raw := alTail(u)
	inner := xalUnwrapStructType(
		func() any { if alTruthy(xalT14RefTypeP(raw)) { return alHead(alTail(raw)) }; return raw }(),
		tenv,
	)
	unmFn := func() any { if alTruthy(isOpt) { return "aGuardOptUnmodelled" }; return "aGuardUnmodelled" }()
	if (inner == nil) {
		return bodyExpr
	} else if symbolp(inner) {
		if ((!(tps == nil)) && (!(member(inner, tps) == nil))) {
			return bodyExpr
		} else {
			s := xalUnbangTypeStr(inner)
			if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
				if alTruthy(isOpt) {
					return alCat("(aGuardTy (aIsOpt aIn61 ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
				} else {
					return alCat("(aGuard (", func() any { if alTruthy(allowBig) { return "aIn64" }; return "aIn61" }(), " ", valExpr, ") ", bodyExpr, ")")
				}
			} else if (alEqual(s, "bool") || alEqual(s, "boolean") || alEqual(s, "any") || alEqual(s, "val")) {
				return bodyExpr
			} else if (alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "slice") || alEqual(s, "future")) {
				return alCat("(", unmFn, " ", xalLeanStr(alCat("guard-", s)), " ", valExpr, " ", bodyExpr, ")")
			} else {
				p := xalAvalTypePredFn(inner, tenv)
				if (p == nil) {
					return alCat("(", unmFn, " \"guard-unknown\" ", valExpr, " ", bodyExpr, ")")
				} else if alTruthy(isOpt) {
					return alCat("(aGuardTy (aIsOpt ", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
				} else {
					return alCat("(aGuardTy (", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
				}
			}
		}
	} else if (pairp(inner) && alTruthy(xalProperListP(inner)) && symbolp(alHead(inner))) {
		hd := alHead(inner)
		args := alTail(inner)
		s := xalUnbangTypeStr(alHead(inner))
		if alTruthy(xalT18CtrTypeP(inner)) {
			p := xalT18CtrAvalPred(inner)
			if alTruthy(isOpt) {
				return alCat("(aGuardTy (aIsOpt ", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardTy (", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else if (!(xalT12SymlitName(inner) == nil)) {
			p := xalAvalTypePredFn(inner, tenv)
			if alTruthy(isOpt) {
				return alCat("(aGuardTy (aIsOpt ", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardTy (", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else if (alEqual(s, "values") || alEqual(s, "struct")) {
			return bodyExpr
		} else if alEqual(s, "pid") {
			if alTruthy(isOpt) {
				return alCat("(aGuardTy (aIsOpt aIsPid ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardTy (aIsPid ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else if alEqual(s, "or") {
			p := xalAvalTypePredFn(inner, tenv)
			if alTruthy(isOpt) {
				return alCat("(aGuardUnion (aIsOpt ", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardUnion (", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else if alEqual(s, "tuple") {
			n := xalProperListLen(args)
			if alTruthy(isOpt) {
				return alCat("(aGuardTy (aIsOpt (aIsTuple ", alStr(n), ") ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardTy (aIsTuple ", alStr(n), " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else if (alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "future")) {
			return alCat("(", unmFn, " ", xalLeanStr(alCat("guard-", s)), " ", valExpr, " ", bodyExpr, ")")
		} else if (alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alTruthy(xalPackedVecBaseP(s)) ||
			((!(smap == nil)) && alHas(smap, hd)) ||
			((!(dmap == nil)) && alHas(dmap, hd))) {
			p := xalAvalTypePredFn(inner, tenv)
			if (p == nil) {
				return alCat("(", unmFn, " \"guard-unknown\" ", valExpr, " ", bodyExpr, ")")
			} else if alTruthy(isOpt) {
				return alCat("(aGuardTy (aIsOpt ", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			} else {
				return alCat("(aGuardTy (", p, " ", valExpr, ") ", valExpr, " ", bodyExpr, ")")
			}
		} else {
			return alCat("(", unmFn, " \"guard-unknown\" ", valExpr, " ", bodyExpr, ")")
		}
	} else {
		return alCat("(", unmFn, " \"guard-unknown\" ", valExpr, " ", bodyExpr, ")")
	}
}

// Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists.
func xalAvalWrapParamsGuards(names any, types any, bodyExpr any, tenv any, allowBig any) any {
	if ((names == nil) || (!pairp(types))) {
		return bodyExpr
	} else {
		inner := xalAvalWrapParamsGuards(alTail(names), alTail(types), bodyExpr, tenv, allowBig)
		return xalAvalWrapValGuard(alHead(types), alHead(names), inner, tenv, allowBig)
	}
}

// Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`).
func xalAvalWrapRetGuardDef(retTy any, bstr any, tenv any) any {
	if (retTy == nil) {
		return bstr
	} else if alTruthy(xalI64TypeP(retTy)) {
		return alCat("(aRet61 ", bstr, ")")
	} else {
		g := xalAvalWrapValGuard(retTy, "__xal_ret", "__xal_ret", tenv, nil)
		if alEqual(g, "__xal_ret") {
			return bstr
		} else {
			return alCat("(let __xal_ret := ", bstr, "; ", g, ")")
		}
	}
}

// Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT).
func xalEmitMvLet(vars any, prod any, body any, nf any, intVars any, tenv any, bvars any) any {
	vs := xalMvBinderSyms(vars, nil)
	litVals := alAnd(
		pairp(prod),
		func() any {
			return alAnd(xalnTagP(prod, alSym("values")), func() any { return xalProperListP(prod) })
		},
	)
	pes := func() any { if alTruthy(litVals) { return xalEmitExprList(alTail(prod), nf, intVars, tenv, bvars, nil) }; return []any{xalEmitExpr(prod, nf, intVars, tenv, bvars)} }()
	bvars2 := xalAppendFast(vs, bvars)
	iv2 := xalRemoveSyms(vs, intVars)
	bstr := xalEmitProgn(body, nf, iv2, tenv, bvars2)
	nvals := xalProperListLen(pes)
	return alCat("(", xalJoin(xalEmitMvTmpBinds(pes, 0, nil), ""), xalEmitMvVars(vs, 0, nvals, bstr), ")")
}

// Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`.
func xalEmitMapLit(es any, acc any) any {
	if (es == nil) {
		return acc
	} else if (alTail(es) == nil) {
		return acc
	} else {
		return xalEmitMapLit(
			alTail(alTail(es)),
			alCat("(aMapPut ", acc, " ", alHead(es), " ", alHead(alTail(es)), ")"),
		)
	}
}

// Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
func xalBuiltinUnary(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("car"):
		return "aCar"
	case alSym("cdr"):
		return "aCdr"
	case alSym("cadr"):
		return "aCadr"
	case alSym("cddr"):
		return "aCddr"
	case alSym("caar"):
		return "aCaar"
	case alSym("cdar"):
		return "aCdar"
	case alSym("null"):
		return "aNull"
	case alSym("not"):
		return "aNot"
	case alSym("pairp"):
		return "aPairp"
	case alSym("numberp"):
		return "aNumP"
	case alSym("fixnump"):
		return "aIsFix61"
	case alSym("symbolp"):
		return "aSymP"
	case alSym("stringp"):
		return "aStrP"
	case alSym("vecp"):
		return "aVecP"
	case alSym("mapp"):
		return "aMapP"
	case alSym("reverse"):
		return "aReverse"
	case alSym("length"):
		return "aLength"
	case alSym("vec-len"):
		return "aVecLen"
	case alSym("vec-tail"):
		return "aVecTail"
	case alSym("map-len"):
		return "aMapLen"
	case alSym("len"):
		return "aLen"
	case alSym("string-length"):
		return "aStrLen"
	case alSym("symbol-to-string"):
		return "aSymToStr"
	case alSym("string-to-symbol"):
		return "aStrToSym"
	case alSym("sym"):
		return "aSym"
	case alSym("number-to-string"):
		return "aNumToStr"
	case alSym("str"):
		return "aStr"
	case alSym("string-to-number"):
		return "aInt"
	case alSym("int"):
		return "aInt"
	case alSym("i64-vec-from-list"):
		return "aI64VecFromList"
	case alSym("i64-vec-len"):
		return "aI64VecLen"
	case alSym("i64-vec-sum"):
		return "aI64VecSum"
	case alSym("i64-vecp"):
		return "aI64VecP"
	case alSym("f64-vecp"):
		return "aF64VecP"
	case alSym("f32-vec-from-list"):
		return "aF32VecFromList"
	case alSym("f32-vec-len"):
		return "aF32VecLen"
	case alSym("f32-vec-sum"):
		return "aF32VecSum"
	case alSym("f32-vecp"):
		return "aF32VecP"
	case alSym("i32-vec-from-list"):
		return "aI32VecFromList"
	case alSym("i32-vec-len"):
		return "aI32VecLen"
	case alSym("i32-vec-sum"):
		return "aI32VecSum"
	case alSym("i32-vecp"):
		return "aI32VecP"
	case alSym("u8-vec-from-list"):
		return "aU8VecFromList"
	case alSym("u8-vec-len"):
		return "aU8VecLen"
	case alSym("u8-vec-sum"):
		return "aU8VecSum"
	case alSym("u8-vecp"):
		return "aU8VecP"
	default:
		return xalBytesBuiltinUnary(op)
	}
}

// Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
func xalBuiltinBinary(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("cons"):
		return "aCons"
	case alSym("/"):
		return "aDiv"
	case alSym("mod"):
		return "aMod"
	case alSym("fx/"):
		return "aFxDiv"
	case alSym("fxmod"):
		return "aFxMod"
	case alSym("fxand"):
		return "aFxAnd"
	case alSym("fxor"):
		return "aFxOr"
	case alSym("fxxor"):
		return "aFxXor"
	case alSym("fxshl"):
		return "aFxShl"
	case alSym("fxshr"):
		return "aFxShr"
	case alSym("fxmulhi"):
		return "aFxMulHi"
	case alSym("<"):
		return "aLt"
	case alSym(">"):
		return "aGt"
	case alSym("<="):
		return "aLe"
	case alSym(">="):
		return "aGe"
	case alSym("="):
		return "aNumEq"
	case alSym("fx<"):
		return "aFxLt"
	case alSym("fx>"):
		return "aFxGt"
	case alSym("fx<="):
		return "aFxLe"
	case alSym("fx>="):
		return "aFxGe"
	case alSym("fx="):
		return "aFxEq"
	case alSym("eq"):
		return "aEq"
	case alSym("equal"):
		return "aEqual"
	case alSym("map-get"):
		return "aMapGet"
	case alSym("get"):
		return "aMapGet"
	case alSym("map-has"):
		return "aMapHas"
	case alSym("has"):
		return "aMapHas"
	case alSym("map-del"):
		return "aMapDel"
	case alSym("del"):
		return "aMapDel"
	case alSym("char-code-at"):
		return "aCharCodeAt"
	case alSym("byte"):
		return "aCharCodeAt"
	case alSym("vec-ref"):
		return "aVecRef"
	case alSym("vec-append"):
		return "aVecAppend"
	case alSym("vec-push"):
		return "aVecPush"
	case alSym("vec-take"):
		return "aVecTake"
	case alSym("vec-drop"):
		return "aVecDrop"
	case alSym("at"):
		return "aAt"
	case alSym("nth"):
		return "aNth"
	case alSym("assoc"):
		return "aAssoc"
	case alSym("member"):
		return "aMember"
	case alSym("list-head-or"):
		return "aListHeadOr"
	case alSym("i64-vec-make"):
		return "aI64VecMake"
	case alSym("i64-vec-ref"):
		return "aI64VecRef"
	case alSym("f32-vec-make"):
		return "aF32VecMake"
	case alSym("f32-vec-ref"):
		return "aF32VecRef"
	case alSym("f32-vec-dot"):
		return "aF32VecDot"
	case alSym("f32-vec-add"):
		return "aF32VecAdd"
	case alSym("f32-vec-scale"):
		return "aF32VecScale"
	case alSym("i32-vec-make"):
		return "aI32VecMake"
	case alSym("i32-vec-ref"):
		return "aI32VecRef"
	case alSym("i32-vec-add"):
		return "aI32VecAdd"
	case alSym("i32-vec-dot"):
		return "aI32VecDot"
	case alSym("u8-vec-make"):
		return "aU8VecMake"
	case alSym("u8-vec-ref"):
		return "aU8VecRef"
	default:
		return xalBytesBuiltinBinary(op)
	}
}

// Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names.
func xalBuiltinTernary(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("map-get-or"):
		return "aMapGetOr"
	case alSym("get-or"):
		return "aMapGetOr"
	case alSym("vec-get-or"):
		return "aVecGetOr"
	case alSym("vec-sub"):
		return "aVecSub"
	case alSym("f32-vec-set"):
		return "aF32VecSet"
	case alSym("i32-vec-set"):
		return "aI32VecSet"
	case alSym("u8-vec-set"):
		return "aU8VecSet"
	case alSym("u8-vec-find"):
		return "aU8VecFind"
	default:
		return xalBytesBuiltinTernary(op)
	}
}

// Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
func xalBuiltinQuaternary(op any) any {
	return xalBytesBuiltinQuaternary(op)
}

// Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
func xalBuiltinQuinary(op any) any {
	return xalBytesBuiltinQuinary(op)
}

// Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments.
func xalEmitLambdaCaptureVals(bvars any, seen any, intVars any, acc any) any {
	if (bvars == nil) {
		return reverse(acc)
	} else {
		v := alHead(bvars)
		if alHas(seen, v) {
			return xalEmitLambdaCaptureVals(alTail(bvars), seen, intVars, acc)
		} else {
			vstr := func() any { if ((!(intVars == nil)) && alTruthy(member(v, intVars))) { return alCat("(AVal.int ", xalLeanVar(v), ")") }; return xalLeanVar(v) }()
			return xalEmitLambdaCaptureVals(alTail(bvars), alPut(seen, v, true), intVars, alCons(vstr, acc))
		}
	}
}

// Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return.
func xalEmitLambdaGuarded(li any, nf any, intVars any, tenv any, bvars any) any {
	params := alAt(li, 0)
	ptypes := alAt(li, 1)
	hasRet := alAt(li, 2)
	retTy := alAt(li, 3)
	body := alAt(li, 4)
	pnames := xalListMap(
		func(p any) any {
			return xalLeanVar(p)
		},
		params,
	)
	bvars2 := xalAppendFast(params, bvars)
	iv2 := xalRemoveSyms(params, intVars)
	raw := xalEmitProgn(body, nf, iv2, tenv, bvars2)
	rbody := func() any { if alTruthy(hasRet) { return xalAvalWrapRetGuardDef(retTy, raw, tenv) }; return raw }()
	return xalAvalWrapParamsGuards(pnames, ptypes, rbody, tenv, nil)
}

// Lower the scoped and control-flow forms before considering ordinary value calls.
// local
func xalEmitExprSpecial(hd any, expr any, args any, nf any, intVars any, tenv any, bvars any) any {
	if (pairp(hd) && alEq(alHead(hd), alSym("lambda"))) {
		li := xalParseLambdaForm(hd)
		if (li == nil) {
			return "(aUnmodelled \"lambda\" AVal.nil)"
		} else {
			params := alAt(li, 0)
			gbody := xalEmitLambdaGuarded(li, nf, intVars, tenv, bvars)
			if (params == nil) {
				return gbody
			} else {
				es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
				return alCat("((fun ", xalFmtParamsLoop(params, "AVal", nil), " => ", gbody, ") ", xalJoin(es, " "), ")")
			}
		}
	} else if alEq(hd, alSym("quote")) {
		return xalEmitDatum(alHead(args))
	} else if (alEq(hd, alSym("__xa_vec_lit")) && alTruthy(xalProperListP(args))) {
		return alCat("(AVal.vec [", xalJoin(xalEmitDatumList(args, nil), ", "), "])")
	} else if alEq(hd, alSym("lambda")) {
		li := xalParseLambdaForm(expr)
		if (li == nil) {
			return alCat("(aUnmodelled ", xalLeanStr(alCat("lambda:", formatSexp(expr))), " AVal.nil)")
		} else {
			params := alAt(li, 0)
			gbody := xalEmitLambdaGuarded(li, nf, intVars, tenv, bvars)
			tag := xalLeanStr(alCat("lambda:", formatSexp(expr)))
			caps := xalEmitLambdaCaptureVals(bvars, map[any]any{}, intVars, nil)
			cval := func() any { if (caps == nil) { return "AVal.nil" }; return alCat("(AVal.vec [", xalJoin(caps, ", "), "])") }()
			if (params == nil) {
				return alCat("(let _ : Unit -> AVal := fun () => ", gbody, "; aUnmodelled ", tag, " ", cval, ")")
			} else {
				return alCat("(let _ := fun ", xalFmtParamsLoop(params, "AVal", nil), " => ", gbody, "; aUnmodelled ", tag, " ", cval, ")")
			}
		}
	} else if alEq(hd, alSym("if")) {
		c := xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars)
		tbr := xalEmitExpr(nth(1, args), nf, intVars, tenv, bvars)
		fbr := func() any { if (xalProperListLen(args) >= 3) { return xalEmitExpr(nth(2, args), nf, intVars, tenv, bvars) }; return "AVal.nil" }()
		return alCat("(if aTruth ", c, " then ", tbr, " else ", fbr, ")")
	} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) {
		return xalEmitLet(alHead(args), alTail(args), nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("let*")) {
		return xalEmitLetStar(alHead(args), alTail(args), nf, intVars, tenv, bvars)
	} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
		return xalEmitMvLet(alHead(args), alHead(alTail(args)), alTail(alTail(args)), nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("values")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "AVal.nil"
		} else if (alTail(es) == nil) {
			return alHead(es)
		} else {
			return alCat("(aList [", xalJoin(es, ", "), "])")
		}
	} else if (alEq(hd, alSym("progn")) || alEq(hd, alSym("with-arena"))) {
		return xalEmitProgn(args, nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("and")) {
		return xalEmitAnd(args, nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("or")) {
		return xalEmitOr(args, nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("cond")) {
		return xalEmitCond(args, nf, intVars, tenv, bvars)
	} else if alEq(hd, alSym("case")) {
		return alCat("(let __xal_sc := ", xalEmitExpr(alHead(args), nf, intVars, tenv, bvars), "; ", xalEmitCaseClauses(alTail(args), nf, intVars, tenv, bvars), ")")
	} else if alEq(hd, alSym("match")) {
		return xalEmitMatch(alHead(args), alTail(args), nf, intVars, tenv, bvars)
	} else {
		return xalEmitExprPrimitives(hd, args, nf, intVars, tenv, bvars)
	}
}

// Emit variadic arithmetic, list and map forms, and specialized updates.
// local
func xalEmitExprPrimitives(hd any, args any, nf any, intVars any, tenv any, bvars any) any {
	if alEq(hd, alSym("+")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 0)"
		} else if (alTail(es) == nil) {
			return alHead(es)
		} else {
			return xalFoldLeft("aAdd", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("fx+")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 0)"
		} else if (alTail(es) == nil) {
			return alCat("(aFxAdd (AVal.int 0) ", alHead(es), ")")
		} else {
			return xalFoldLeft("aFxAdd", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("*")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 1)"
		} else if (alTail(es) == nil) {
			return alHead(es)
		} else {
			return xalFoldLeft("aMul", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("fx*")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 1)"
		} else if (alTail(es) == nil) {
			return alCat("(aFxMul (AVal.int 1) ", alHead(es), ")")
		} else {
			return xalFoldLeft("aFxMul", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("-")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 0)"
		} else if (alTail(es) == nil) {
			return alCat("(aSub (AVal.int 0) ", alHead(es), ")")
		} else {
			return xalFoldLeft("aSub", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("fx-")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.int 0)"
		} else if (alTail(es) == nil) {
			return alCat("(aFxSub (AVal.int 0) ", alHead(es), ")")
		} else {
			return xalFoldLeft("aFxSub", alTail(es), alHead(es))
		}
	} else if alEq(hd, alSym("list")) {
		return alCat("(aList [", xalJoin(xalEmitExprList(args, nf, intVars, tenv, bvars, nil), ", "), "])")
	} else if alEq(hd, alSym("vec")) {
		return alCat("(AVal.vec [", xalJoin(xalEmitExprList(args, nf, intVars, tenv, bvars, nil), ", "), "])")
	} else if alEq(hd, alSym("append")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "AVal.nil"
		} else if (alTail(es) == nil) {
			return alHead(es)
		} else {
			rev := reverse(es)
			return xalFoldRightRev("aAppend", alTail(rev), alHead(rev))
		}
	} else if (alEq(hd, alSym("string-append")) || alEq(hd, alSym("cat"))) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		if (es == nil) {
			return "(AVal.str [])"
		} else if (alTail(es) == nil) {
			return alHead(es)
		} else {
			return xalFoldLeft("aStrAppend", alTail(es), alHead(es))
		}
	} else if (alEq(hd, alSym("substring")) || alEq(hd, alSym("sub"))) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return alCat("(aSubstring ", xalJoin(es, " "), ")")
	} else if alEq(hd, alSym("make-map")) {
		return "aMapEmpty"
	} else if alEq(hd, alSym("map")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return xalEmitMapLit(es, "aMapEmpty")
	} else if alEq(hd, alSym("map-put")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return alCat("(aMapPut ", xalJoin(es, " "), ")")
	} else if alEq(hd, alSym("put")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return alCat("(aPut ", xalJoin(es, " "), ")")
	} else if alEq(hd, alSym("vec-set")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return alCat("(aVecSet ", xalJoin(es, " "), ")")
	} else if alEq(hd, alSym("i64-vec-set")) {
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		return alCat("(aI64VecSet ", xalJoin(es, " "), ")")
	} else {
		return xalEmitExprCall(hd, args, nf, intVars, tenv, bvars)
	}
}

// Resolve builtin arities, data constructors, and user function calls with optional fuel.
// local
func xalEmitExprCall(hd any, args any, nf any, intVars any, tenv any, bvars any) any {
	if (alEq(hd, alSym("pidp")) && (xalProperListLen(args) == 1)) {
		return alCat("(if aIsPid ", xalEmitExpr(alHead(args), nf, intVars, tenv, bvars), " then aTrue else AVal.nil)")
	} else if ((!(xalBuiltinUnary(hd) == nil)) && (xalProperListLen(args) == 1)) {
		return alCat("(", xalBuiltinUnary(hd), " ", xalEmitExpr(alHead(args), nf, intVars, tenv, bvars), ")")
	} else if ((alEq(hd, alSym("fxshl")) || alEq(hd, alSym("fxshr"))) &&
		(xalProperListLen(args) == 2) &&
		numberp(nth(1, args)) &&
		(!(alTruthy(xalSafeConstForCmp(nth(1, args), true))))) {
		return alCat("(", func() any { if alEq(hd, alSym("fxshl")) { return "aFxShlLit" }; return "aFxShrLit" }(), " ", xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars), " ", xalLeanInt(nth(1, args)), ")")
	} else if ((!(xalBuiltinBinary(hd) == nil)) && (xalProperListLen(args) == 2)) {
		return alCat("(", xalBuiltinBinary(hd), " ", xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(1, args), nf, intVars, tenv, bvars), ")")
	} else if ((!(xalBuiltinTernary(hd) == nil)) && (xalProperListLen(args) == 3)) {
		return alCat("(", xalBuiltinTernary(hd), " ", xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(1, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(2, args), nf, intVars, tenv, bvars), ")")
	} else if ((!(xalBuiltinQuaternary(hd) == nil)) && (xalProperListLen(args) == 4)) {
		return alCat("(", xalBuiltinQuaternary(hd), " ", xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(1, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(2, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(3, args), nf, intVars, tenv, bvars), ")")
	} else if ((!(xalBuiltinQuinary(hd) == nil)) && (xalProperListLen(args) == 5)) {
		return alCat("(", xalBuiltinQuinary(hd), " ", xalEmitExpr(nth(0, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(1, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(2, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(3, args), nf, intVars, tenv, bvars), " ", xalEmitExpr(nth(4, args), nf, intVars, tenv, bvars), ")")
	} else if alTruthy(func() any {
		vmap := xalTenvVmap(tenv)
		return ((!(vmap == nil)) &&
			alHas(vmap, hd) &&
			(xalProperListLen(args) == xalProperListLen(alAt(alGet(vmap, hd), 2))))
	}()) {
		vi := alGet(xalTenvVmap(tenv), hd)
		tag := xalDataTag(alAt(vi, 0), alAt(vi, 1))
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		tenvV := xalTenvWithTparams(tenv, alAt(vi, 4))
		return xalDataCtorWrap(tag, alAt(vi, 3), es, tenvV)
	} else {
		lname := xalLeanIdent(hd)
		es := xalEmitExprList(args, nf, intVars, tenv, bvars, nil)
		needF := alHas(nf, hd)
		allArgs := func() any { if alTruthy(needF) { return alCons("fuel", es) }; return es }()
		if (allArgs == nil) {
			return lname
		} else {
			return alCat("(", lname, " ", xalJoin(allArgs, " "), ")")
		}
	}
}

// Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls.
func xalEmitExpr(expr any, nf any, intVars any, tenv any, bvars any) any {
	if (expr == nil) {
		return "AVal.nil"
	} else if alEq(expr, true) {
		return "aTrue"
	} else if numberp(expr) {
		return alCat("(AVal.int ", xalLeanInt(expr), ")")
	} else if stringp(expr) {
		return alCat("(AVal.str ", xalLeanBytes(expr), ")")
	} else if symbolp(expr) {
		if ((!(intVars == nil)) && alTruthy(member(expr, intVars))) {
			return alCat("(AVal.int ", xalLeanVar(expr), ")")
		} else if alTruthy(member(expr, bvars)) {
			return xalLeanVar(expr)
		} else {
			vmap := xalTenvVmap(tenv)
			if ((!(vmap == nil)) && alHas(vmap, expr) && (alAt(alGet(vmap, expr), 2) == nil)) {
				return "(aUnmodelled \"nullary-ctor-fn\" AVal.nil)"
			} else {
				return xalLeanIdent(expr)
			}
		}
	} else if vecp(expr) {
		return xalEmitDatum(expr)
	} else if (!pairp(expr)) {
		return "AVal.nil"
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		return xalEmitExprSpecial(hd, expr, args, nf, intVars, tenv, bvars)
	}
}

// Direct unboxed Int expression emitter (for auto-detected pure integer functions)
// Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
func xalFxBinIntFn(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx+"):
		return "aFxAddInt"
	case alSym("fx-"):
		return "aFxSubInt"
	case alSym("fx*"):
		return "aFxMulInt"
	case alSym("fx/"):
		return "aFxDivInt"
	case alSym("fxmod"):
		return "aFxModInt"
	case alSym("fxand"):
		return "aFxAndInt"
	case alSym("fxor"):
		return "aFxOrInt"
	case alSym("fxxor"):
		return "aFxXorInt"
	case alSym("fxshl"):
		return "aFxShlInt"
	case alSym("fxshr"):
		return "aFxShrInt"
	case alSym("fxmulhi"):
		return "aFxMulHiInt"
	default:
		return nil
	}
}

// Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`.
func xalFxCmpOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx<"):
		return true
	case alSym("fx>"):
		return true
	case alSym("fx<="):
		return true
	case alSym("fx>="):
		return true
	case alSym("fx="):
		return true
	default:
		return nil
	}
}

// Maps unbounded arithmetic and comparison operators to Lean infix operator tokens.
func xalIntOpStr(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return "+"
	case alSym("-"):
		return "-"
	case alSym("*"):
		return "*"
	case alSym("<"):
		return "<"
	case alSym("fx<"):
		return "<"
	case alSym(">"):
		return ">"
	case alSym("fx>"):
		return ">"
	case alSym("<="):
		return "<="
	case alSym("fx<="):
		return "<="
	case alSym(">="):
		return ">="
	case alSym("fx>="):
		return ">="
	case alSym("="):
		return "="
	case alSym("fx="):
		return "="
	default:
		return "+"
	}
}

// Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms.
func xalEmitIntArgs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalEmitIntArgs(alTail(xs), alCons(xalEmitIntExpr(alHead(xs)), acc))
	}
}

// Left-folds an infix Lean operator string across emitted `Int` operand strings.
func xalFoldInfix(op any, items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xalFoldInfix(op, alTail(items), alCat("(", acc, " ", op, " ", alHead(items), ")"))
	}
}

// Emits sequential `let*` bindings inside unboxed `Int` companion functions.
func xalEmitIntLetStar(binds any, body any) any {
	if (binds == nil) {
		return xalEmitIntExpr(body)
	} else {
		b := alHead(binds)
		return alCat("(let ", xalLeanVar(xalLetLhsSym(alHead(b))), " := ", xalEmitIntExpr(alHead(alTail(b))), "; ", xalEmitIntLetStar(alTail(binds), body), ")")
	}
}

// Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion.
func xalIntLetValExprs(binds any, acc any) any {
	if (binds == nil) {
		return reverse(acc)
	} else {
		return xalIntLetValExprs(alTail(binds), alCons(xalEmitIntExpr(alHead(alTail(alHead(binds)))), acc))
	}
}

// Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions.
func xalEmitIntLet(binds any, body any) any {
	if (binds == nil) {
		return xalEmitIntExpr(body)
	} else if (alTail(binds) == nil) {
		return xalEmitIntLetStar(binds, body)
	} else {
		pnames := xalLetParamNames(binds, nil)
		vexprs := xalIntLetValExprs(binds, nil)
		bstr := xalEmitIntExpr(body)
		return alCat("((fun ", xalJoin(pnames, " "), " => ", bstr, ") ", xalJoin(vexprs, " "), ")")
	}
}

// Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic.
func xalEmitIntExpr(expr any) any {
	if numberp(expr) {
		return xalLeanInt(expr)
	} else if symbolp(expr) {
		return xalLeanVar(expr)
	} else if pairp(expr) {
		hd := alHead(expr)
		args := alTail(expr)
		if alEq(hd, alSym("if")) {
			c := nth(0, args)
			cop := xalIntOpStr(alHead(c))
			cl0 := xalEmitIntExpr(nth(1, c))
			cr0 := xalEmitIntExpr(nth(2, c))
			isFx := xalFxCmpOpP(alHead(c))
			cl := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", cl0, ")") }; return cl0 }()
			cr := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", cr0, ")") }; return cr0 }()
			return alCat("(if ", cl, " ", cop, " ", cr, " then ", xalEmitIntExpr(nth(1, args)), " else ", xalEmitIntExpr(nth(2, args)), ")")
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) {
			return xalEmitIntLet(alHead(args), alHead(alTail(args)))
		} else if alEq(hd, alSym("let*")) {
			return xalEmitIntLetStar(alHead(args), alHead(alTail(args)))
		} else if (alEq(hd, alSym("-")) && (xalProperListLen(args) == 1)) {
			return alCat("(0 - ", xalEmitIntExpr(alHead(args)), ")")
		} else if (alEq(hd, alSym("fx-")) && (xalProperListLen(args) == 1)) {
			return alCat("(aFxSubInt 0 ", xalEmitIntExpr(alHead(args)), ")")
		} else if alEq(hd, alSym("/")) {
			es := xalEmitIntArgs(args, nil)
			return alCat("(Int.fdiv ", nth(0, es), " ", nth(1, es), ")")
		} else if alEq(hd, alSym("mod")) {
			es := xalEmitIntArgs(args, nil)
			return alCat("(Int.fmod ", nth(0, es), " ", nth(1, es), ")")
		} else if (!(xalFxBinIntFn(hd) == nil)) {
			es := xalEmitIntArgs(args, nil)
			fxop := xalFxBinIntFn(hd)
			if (alTail(es) == nil) {
				return alCat("(aFxWrap ", alHead(es), ")")
			} else {
				return xalFoldLeft(fxop, alTail(es), alHead(es))
			}
		} else {
			es := xalEmitIntArgs(args, nil)
			if (alTail(es) == nil) {
				return alHead(es)
			} else {
				return xalFoldInfix(xalIntOpStr(hd), alTail(es), alHead(es))
			}
		}
	} else {
		return "0"
	}
}

// Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces.
func xalFmtParamsLoop(params any, ty any, acc any) any {
	if (params == nil) {
		return xalJoin(reverse(acc), " ")
	} else {
		return xalFmtParamsLoop(
			alTail(params),
			ty,
			alCons(alCat("(", xalLeanVar(alHead(params)), " : ", ty, ")"), acc),
		)
	}
}

// Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier.
func xalLeanPascalLoop(s any, i any, n any, cap_2 any, acc any) any {
	if (i >= n) {
		res := bytesConcat(reverse(acc))
		if (alLen(res) == 0) {
			return "StructVal"
		} else {
			return res
		}
	} else {
		c := alAt(s, i)
		if ((c == 45) || (c == 95) || (c == 46) || (c == 47)) {
			return xalLeanPascalLoop(s, alWrap((i + 1)), n, true, acc)
		} else if (alTruthy(cap_2) && (c >= 97) && (c <= 122)) {
			return xalLeanPascalLoop(s, alWrap((i + 1)), n, nil, alCons(bytesByte(alWrap((c - 32))), acc))
		} else if alTruthy(xalIsIdentChar(c)) {
			return xalLeanPascalLoop(s, alWrap((i + 1)), n, nil, alCons(stringRef(s, i), acc))
		} else {
			return xalLeanPascalLoop(s, alWrap((i + 1)), n, nil, alCons(xalSanChar(c), acc))
		}
	}
}

// Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit.
func xalLeanPascalIdent(sym any) any {
	raw := func() any { if symbolp(sym) { return alStr(sym) }; return sym }()
	p := xalLeanPascalLoop(raw, 0, alLen(raw), true, nil)
	c0 := alAt(p, 0)
	if ((c0 >= 48) && (c0 <= 57)) {
		return alCat("S", p)
	} else {
		return p
	}
}

// Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions.
func xalLeanTypeIdent(sym any) any {
	p := xalLeanPascalIdent(sym)
	if (alEqual(p, "Type") ||
		alEqual(p, "Prop") ||
		alEqual(p, "Sort") ||
		alEqual(p, "Int") ||
		alEqual(p, "Bool") ||
		alEqual(p, "String") ||
		alEqual(p, "Float") ||
		alEqual(p, "Nat") ||
		alEqual(p, "List") ||
		alEqual(p, "Option") ||
		alEqual(p, "AVal") ||
		alEqual(p, "Unit") ||
		alEqual(p, "Char")) {
		return alCat(p, "Val")
	} else {
		return p
	}
}

// Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier.
func xalLeanVariantIdent(sym any) any {
	return xalLeanIdent(sym)
}

// Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags.
func xalScalarKind(ty any) any {
	if (!symbolp(ty)) {
		return nil
	} else {
		s := stringDowncase(alStr(ty))
		if (alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "integer") || alEqual(s, "fixnum")) {
			return alSym("int")
		} else if (alEqual(s, "f64") || alEqual(s, "float")) {
			return alSym("float")
		} else if alEqual(s, "bool") {
			return alSym("bool")
		} else if (alEqual(s, "str") || alEqual(s, "string")) {
			return alSym("str")
		} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
			return alSym("sym")
		} else {
			return nil
		}
	}
}

// Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`.
func xalListKindP(k any) any {
	return alAnd(pairp(k), func() any { return xalnTagP(k, alSym("list")) })
}

// Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`).
func xalOptKindP(k any) any {
	return alAnd(
		pairp(k),
		func() any {
			return alAnd(
				xalnTagP(k, alSym("opt")),
				func() any {
					return (pairp(alTail(k)) && (alTail(alTail(k)) == nil))
				},
			)
		},
	)
}

// Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind.
func xalKindTargs(k any) any {
	if (pairp(k) &&
		(alTruthy(xalnTagP(k, alSym("data"))) || alTruthy(xalnTagP(k, alSym("struct")))) &&
		pairp(alTail(k)) &&
		pairp(alTail(alTail(k)))) {
		return nth(2, k)
	} else {
		return nil
	}
}

// Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg.
func xalTypeKindList(tys any, tpEnv any, smap any, dmap any, allowAval any, acc any) any {
	if (tys == nil) {
		return alCons(true, reverse(acc))
	} else {
		k := xalTypeKindIn(alHead(tys), tpEnv, smap, dmap, allowAval)
		if (k == nil) {
			return alCons(nil, nil)
		} else {
			return xalTypeKindList(alTail(tys), tpEnv, smap, dmap, allowAval, alCons(k, acc))
		}
	}
}

// Returns the ordered header parameter list (type + effect params) of a parsed struct record.
// local
func xalSrecAllParams(srec any) any {
	if (alLen(srec) >= 7) {
		return alAt(srec, 6)
	} else {
		return alAt(srec, 4)
	}
}

// Returns the ordered header parameter list (type + effect params) of a parsed data record.
// local
func xalDarecAllParams(darec any) any {
	if (alLen(darec) >= 5) {
		return alAt(darec, 4)
	} else {
		return alAt(darec, 2)
	}
}

// Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor.
func xalTypeKindIn(ty any, tpEnv any, smap any, dmap any, allowAval any) any {
	if alTruthy(xalT18CtrTypeP(ty)) {
		return xalT18CtrKind(ty)
	} else if alTruthy(xalT14RefTypeP(ty)) {
		return alOr(
			xalT14RefKind(ty, tpEnv, smap, dmap),
			func() any {
				return xalTypeKindIn(alHead(alTail(ty)), tpEnv, smap, dmap, allowAval)
			},
		)
	} else if (ty == nil) {
		if alTruthy(allowAval) {
			return alSym("aval")
		} else {
			return nil
		}
	} else if symbolp(ty) {
		if ((!(tpEnv == nil)) && alHas(tpEnv, ty)) {
			return alGet(tpEnv, ty)
		} else {
			sk := xalScalarKind(ty)
			if (!(sk == nil)) {
				return sk
			} else {
				s := xalUnbangTypeStr(ty)
				if alTruthy(xalT15RecSymOkP(s)) {
					return []any{alSym("rec"), s}
				} else if alEqual(s, "i64-vec") {
					return alSym("i64vec")
				} else if alEqual(s, "f64-vec") {
					return alSym("f64vec")
				} else if alEqual(s, "f32-vec") {
					return alSym("f32vec")
				} else if alEqual(s, "i32-vec") {
					return alSym("i32vec")
				} else if alEqual(s, "u8-vec") {
					return alSym("u8vec")
				} else if alEqual(s, "list") {
					return []any{alSym("list"), alSym("aval")}
				} else if ((!(dmap == nil)) && alHas(dmap, ty) && (xalDarecAllParams(alGet(dmap, ty)) == nil)) {
					return []any{alSym("data"), ty, nil}
				} else if ((!(smap == nil)) &&
					alHas(smap, ty) &&
					alTruthy(alAt(alGet(smap, ty), 3)) &&
					(xalSrecAllParams(alGet(smap, ty)) == nil)) {
					return []any{alSym("struct"), ty, nil}
				} else {
					if alTruthy(allowAval) {
						return alSym("aval")
					} else {
						return nil
					}
				}
			}
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		targs := alTail(ty)
		tlen := xalProperListLen(alTail(ty))
		hs := xalUnbangTypeStr(alHead(ty))
		if (!(xalT12SymsetKind(ty) == nil)) {
			return xalT12SymsetKind(ty)
		} else if (alEqual(stringDowncase(alStr(hd)), "list") && (tlen == 1)) {
			ik := xalTypeKindIn(alHead(targs), tpEnv, smap, dmap, true)
			return []any{alSym("list"), func() any { if (ik == nil) { return alSym("aval") }; return ik }()}
		} else if (alEqual(hs, "i64-vec") && (tlen == 1) && alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alSym("i64vec")
		} else if (alEqual(hs, "f64-vec") && (tlen == 1) && alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alSym("f64vec")
		} else if (alEqual(hs, "f32-vec") && (tlen == 1) && alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alSym("f32vec")
		} else if (alEqual(hs, "i32-vec") && (tlen == 1) && alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alSym("i32vec")
		} else if (alEqual(hs, "u8-vec") && (tlen == 1) && alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alSym("u8vec")
		} else if ((allowAval == nil) &&
			alEqual(hs, "vec") &&
			(tlen == 2) &&
			(alTruthy(xalT12LenSymP(alHead(alTail(targs)))) ||
				alTruthy(xalT21cLinShapeP(alHead(alTail(targs)))))) {
			return alSym("bvec")
		} else if ((allowAval == nil) && alEqual(hs, "?") && (tlen == 1)) {
			ik := xalTypeKindIn(alHead(targs), tpEnv, smap, dmap, nil)
			if ((!(ik == nil)) &&
				(alEq(ik, alSym("int")) ||
					alEq(ik, alSym("str")) ||
					alEq(ik, alSym("float")) ||
					alEq(ik, alSym("sym")) ||
					alTruthy(xalT12SymsetKindP(ik)) ||
					alTruthy(xalT21aNtOptInnerP(ik, smap)))) {
				return []any{alSym("opt"), ik}
			} else {
				return nil
			}
		} else if ((alEqual(hs, "vec") && ((tlen == 1) || (tlen == 2))) ||
			((alEqual(hs, "pvec") || alEqual(hs, "?") || alEqual(hs, "pid")) && (tlen == 1)) ||
			((alEqual(hs, "map") || alEqual(hs, "pair")) && (tlen == 2)) ||
			((alEqual(hs, "tuple") || alEqual(hs, "values")) && (tlen >= 1)) ||
			(alEqual(hs, "or") && (tlen >= 2))) {
			if alTruthy(allowAval) {
				return alSym("aval")
			} else {
				return nil
			}
		} else if ((!(dmap == nil)) && alHas(dmap, hd)) {
			allPs := xalDarecAllParams(alGet(dmap, hd))
			if ((!(allPs == nil)) &&
				(tlen == xalProperListLen(allPs)) &&
				alTruthy(xalEffArgsPureP(targs, allPs))) {
				vtargs := xalFilterTypeArgs(targs, allPs, nil)
				return xalLetOkNil(
					(ksr(xalTypeKindList(vtargs, tpEnv, smap, dmap, allowAval, nil)))(),
					[]any{alSym("data"), hd, ksr},
				)
			} else {
				return nil
			}
		} else if ((!(smap == nil)) && alHas(smap, hd) && alTruthy(alAt(alGet(smap, hd), 3))) {
			allPs := xalSrecAllParams(alGet(smap, hd))
			if ((!(allPs == nil)) &&
				(tlen == xalProperListLen(allPs)) &&
				alTruthy(xalEffArgsPureP(targs, allPs))) {
				vtargs := xalFilterTypeArgs(targs, allPs, nil)
				return xalLetOkNil(
					(ksr(xalTypeKindList(vtargs, tpEnv, smap, dmap, allowAval, nil)))(),
					[]any{alSym("struct"), hd, ksr},
				)
			} else {
				return nil
			}
		} else {
			if alTruthy(allowAval) {
				return alSym("aval")
			} else {
				return nil
			}
		}
	} else {
		if alTruthy(allowAval) {
			return alSym("aval")
		} else {
			return nil
		}
	}
}

// Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types).
func xalTypeKind(ty any, smap any, dmap any) any {
	return xalTypeKindIn(ty, nil, smap, dmap, nil)
}

// Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`.
func xalFieldTypeKindIn(ty any, tpEnv any, smap any, dmap any) any {
	if (ty == nil) {
		return alSym("aval")
	} else {
		k := xalTypeKindIn(ty, tpEnv, smap, dmap, true)
		if (k == nil) {
			return alSym("aval")
		} else {
			return k
		}
	}
}

// Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard.
func xalAvalFieldGuardedP(ty any, tps any, tpEnv any, smap any, dmap any) any {
	if alTruthy(xalT14RefTypeP(ty)) {
		return alAnd(
			(xalT14RefKind(ty, tpEnv, smap, dmap) == nil),
			func() any {
				return xalAvalFieldGuardedP(alHead(alTail(ty)), tps, tpEnv, smap, dmap)
			},
		)
	} else if (ty == nil) {
		return nil
	} else if (!(xalVecTypeLen(ty) == nil)) {
		return true
	} else if symbolp(ty) {
		if ((!(tps == nil)) && (!(member(ty, tps) == nil))) {
			return nil
		} else {
			s := xalUnbangTypeStr(ty)
			if (alEqual(s, "any") || alEqual(s, "val") || alEqual(s, "bool") || alEqual(s, "boolean")) {
				return nil
			} else {
				return (xalTypeKindIn(ty, tpEnv, smap, dmap, nil) == nil)
			}
		}
	} else {
		return (xalTypeKindIn(ty, tpEnv, smap, dmap, nil) == nil)
	}
}

// Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type.
func xalAnyAvalFieldGuardedP(ftypes any, tps any, tpEnv any, smap any, dmap any) any {
	if (ftypes == nil) {
		return nil
	} else if alTruthy(xalAvalFieldGuardedP(alHead(ftypes), tps, tpEnv, smap, dmap)) {
		return true
	} else {
		return xalAnyAvalFieldGuardedP(alTail(ftypes), tps, tpEnv, smap, dmap)
	}
}

// Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback.
func xalFieldTypeKind(ty any, smap any, dmap any) any {
	return xalFieldTypeKindIn(ty, nil, smap, dmap)
}

// Renders a list of type-argument kinds as parenthesized Lean type argument strings.
func xalKindLeanArgs(ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xalKindLeanArgs(alTail(ks), alCons(xalKindLeanTypeInner(alHead(ks), nil), acc))
	}
}

// Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position.
func xalKindLeanTypeInner(k any, topP any) any {
	if (pairp(k) && alTruthy(xalnTagP(k, alSym("utd")))) {
		return xalKindLeanTypeInner(alTail(k), topP)
	} else if alTruthy(xalT14RefKindP(k)) {
		return alCat("(Subtype (α := ", xalKindLeanType(alHead(alTail(k))), ") ", alHead(alTail(alTail(k))), ")")
	} else if alEq(k, alSym("int")) {
		return "Int"
	} else if alEq(k, alSym("float")) {
		return "Float"
	} else if (alEq(k, alSym("bool")) || alEq(k, alSym("tbool"))) {
		return "Bool"
	} else if alEq(k, alSym("str")) {
		if alTruthy(topP) {
			return "List UInt8"
		} else {
			return "(List UInt8)"
		}
	} else if alEq(k, alSym("aval")) {
		return "AVal"
	} else if (alEq(k, alSym("i64vec")) || alEq(k, alSym("i32vec")) || alEq(k, alSym("u8vec"))) {
		if alTruthy(topP) {
			return "List Int"
		} else {
			return "(List Int)"
		}
	} else if alEq(k, alSym("bvec")) {
		if alTruthy(topP) {
			return "List AVal"
		} else {
			return "(List AVal)"
		}
	} else if (alEq(k, alSym("f32vec")) || alEq(k, alSym("f64vec"))) {
		if alTruthy(topP) {
			return "List Float"
		} else {
			return "(List Float)"
		}
	} else if alTruthy(xalOptKindP(k)) {
		inner := alCat("Option ", xalKindLeanTypeInner(alHead(alTail(k)), nil))
		if alTruthy(topP) {
			return inner
		} else {
			return alCat("(", inner, ")")
		}
	} else if alTruthy(xalListKindP(k)) {
		inner := alCat("List ", xalKindLeanTypeInner(alHead(alTail(k)), nil))
		if alTruthy(topP) {
			return inner
		} else {
			return alCat("(", inner, ")")
		}
	} else if (pairp(k) && (alTruthy(xalnTagP(k, alSym("data"))) || alTruthy(xalnTagP(k, alSym("struct"))))) {
		base := xalLeanTypeIdent(alHead(alTail(k)))
		targs := xalKindTargs(k)
		if (targs == nil) {
			return base
		} else {
			inner := alCat(base, " ", xalJoin(xalKindLeanArgs(targs, nil), " "))
			if alTruthy(topP) {
				return inner
			} else {
				return alCat("(", inner, ")")
			}
		}
	} else {
		return "AVal"
	}
}

// Renders a top-level internal type-kind descriptor as a Lean 4 type string.
func xalKindLeanType(k any) any {
	return xalKindLeanTypeInner(k, true)
}

// Translates a list of Alien type expressions into non-top-level Lean type argument strings.
func xalTypeToLeanArgs(tys any, tpset any, smap any, dmap any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xalTypeToLeanArgs(
			alTail(tys),
			tpset,
			smap,
			dmap,
			alCons(xalTypeToLeanInner(alHead(tys), tpset, smap, dmap, nil), acc),
		)
	}
}

// Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax.
func xalTypeToLeanInner(ty any, tpset any, smap any, dmap any, topP any) any {
	if alTruthy(xalT14RefTypeP(ty)) {
		k := xalT14RefKind(ty, nil, smap, dmap)
		if (k == nil) {
			return xalTypeToLeanInner(alHead(alTail(ty)), tpset, smap, dmap, topP)
		} else {
			return xalKindLeanType(k)
		}
	} else if (ty == nil) {
		return "AVal"
	} else if symbolp(ty) {
		if ((!(tpset == nil)) && (!(member(ty, tpset) == nil))) {
			return xalLeanIdent(ty)
		} else {
			s := xalUnbangTypeStr(ty)
			if (alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "integer") || alEqual(s, "fixnum")) {
				return "Int"
			} else if alEqual(s, "bool") {
				return "Bool"
			} else if (alEqual(s, "str") || alEqual(s, "string")) {
				if alTruthy(topP) {
					return "List UInt8"
				} else {
					return "(List UInt8)"
				}
			} else if (alEqual(s, "f64") || alEqual(s, "float")) {
				return "Float"
			} else if (alEqual(s, "i64-vec") || alEqual(s, "i32-vec") || alEqual(s, "u8-vec")) {
				if alTruthy(topP) {
					return "List Int"
				} else {
					return "(List Int)"
				}
			} else if (alEqual(s, "f32-vec") || alEqual(s, "f64-vec")) {
				if alTruthy(topP) {
					return "List Float"
				} else {
					return "(List Float)"
				}
			} else if alEqual(s, "list") {
				if alTruthy(topP) {
					return "List AVal"
				} else {
					return "(List AVal)"
				}
			} else if ((!(smap == nil)) && alHas(smap, ty) && (xalSrecAllParams(alGet(smap, ty)) == nil)) {
				return xalLeanTypeIdent(ty)
			} else if ((!(dmap == nil)) && alHas(dmap, ty) && (xalDarecAllParams(alGet(dmap, ty)) == nil)) {
				return xalLeanTypeIdent(ty)
			} else {
				return "AVal"
			}
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		targs := alTail(ty)
		tlen := xalProperListLen(alTail(ty))
		hs := xalUnbangTypeStr(alHead(ty))
		if (alEqual(stringDowncase(alStr(hd)), "list") && (tlen == 1)) {
			inner := alCat("List ", xalTypeToLeanInner(alHead(targs), tpset, smap, dmap, nil))
			if alTruthy(topP) {
				return inner
			} else {
				return alCat("(", inner, ")")
			}
		} else if ((alEqual(hs, "i64-vec") || alEqual(hs, "i32-vec") || alEqual(hs, "u8-vec")) &&
			(tlen == 1) &&
			alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			if alTruthy(topP) {
				return "List Int"
			} else {
				return "(List Int)"
			}
		} else if ((alEqual(hs, "f32-vec") || alEqual(hs, "f64-vec")) &&
			(tlen == 1) &&
			alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			if alTruthy(topP) {
				return "List Float"
			} else {
				return "(List Float)"
			}
		} else if ((alEqual(hs, "vec") && ((tlen == 1) || (tlen == 2))) ||
			((alEqual(hs, "pvec") || alEqual(hs, "?") || alEqual(hs, "pid")) && (tlen == 1)) ||
			((alEqual(hs, "map") || alEqual(hs, "pair")) && (tlen == 2)) ||
			((alEqual(hs, "tuple") || alEqual(hs, "values")) && (tlen >= 1)) ||
			(alEqual(hs, "or") && (tlen >= 2))) {
			return "AVal"
		} else if ((!(dmap == nil)) &&
			alHas(dmap, hd) &&
			(tlen == xalProperListLen(xalDarecAllParams(alGet(dmap, hd))))) {
			base := xalLeanTypeIdent(hd)
			vtargs := xalFilterTypeArgs(targs, xalDarecAllParams(alGet(dmap, hd)), nil)
			astrs := xalTypeToLeanArgs(vtargs, tpset, smap, dmap, nil)
			if (astrs == nil) {
				return base
			} else {
				inner := alCat(base, " ", xalJoin(astrs, " "))
				if alTruthy(topP) {
					return inner
				} else {
					return alCat("(", inner, ")")
				}
			}
		} else if ((!(smap == nil)) &&
			alHas(smap, hd) &&
			alTruthy(alAt(alGet(smap, hd), 3)) &&
			(tlen == xalProperListLen(xalSrecAllParams(alGet(smap, hd))))) {
			base := xalLeanTypeIdent(hd)
			vtargs := xalFilterTypeArgs(targs, xalSrecAllParams(alGet(smap, hd)), nil)
			astrs := xalTypeToLeanArgs(vtargs, tpset, smap, dmap, nil)
			if (astrs == nil) {
				return base
			} else {
				inner := alCat(base, " ", xalJoin(astrs, " "))
				if alTruthy(topP) {
					return inner
				} else {
					return alCat("(", inner, ")")
				}
			}
		} else {
			return "AVal"
		}
	} else {
		return "AVal"
	}
}

// Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type.
func xalTypeToLean(ty any, smap any, dmap any) any {
	return xalTypeToLeanInner(ty, nil, smap, dmap, nil)
}

// Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type.
func xalTypeToLeanTop(ty any, smap any, dmap any) any {
	return xalTypeToLeanInner(ty, nil, smap, dmap, true)
}

// Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations.
func xalTypeDecidableEqMemo(ty any, tpset any, smap any, dmap any, depth any, memo any) any {
	if (depth <= 0) {
		return alValues(true, memo)
	} else if (ty == nil) {
		return alValues(true, memo)
	} else if symbolp(ty) {
		if ((!(tpset == nil)) && (!(member(ty, tpset) == nil))) {
			return alValues(true, memo)
		} else {
			s := xalUnbangTypeStr(ty)
			if (alEqual(s, "f64") || alEqual(s, "float") || alEqual(s, "f32-vec") || alEqual(s, "f64-vec")) {
				return alValues(nil, memo)
			} else if ((!(smap == nil)) &&
				alHas(smap, ty) &&
				alTruthy(alAt(alGet(smap, ty), 3)) &&
				(xalSrecAllParams(alGet(smap, ty)) == nil)) {
				return xalDeclDecidableEqMemo(alSym("struct"), alGet(smap, ty), smap, dmap, alWrap((depth - 1)), memo)
			} else if ((!(dmap == nil)) && alHas(dmap, ty) && (xalDarecAllParams(alGet(dmap, ty)) == nil)) {
				return xalDeclDecidableEqMemo(alSym("data"), alGet(dmap, ty), smap, dmap, alWrap((depth - 1)), memo)
			} else {
				return alValues(true, memo)
			}
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		targs := alTail(ty)
		tlen := xalProperListLen(alTail(ty))
		hs := xalUnbangTypeStr(alHead(ty))
		if (alEqual(stringDowncase(alStr(hd)), "list") && (tlen == 1)) {
			return xalTypeDecidableEqMemo(alHead(targs), tpset, smap, dmap, alWrap((depth - 1)), memo)
		} else if ((alEqual(hs, "f32-vec") || alEqual(hs, "f64-vec")) &&
			(tlen == 1) &&
			alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alValues(nil, memo)
		} else if ((alEqual(hs, "i64-vec") || alEqual(hs, "i32-vec") || alEqual(hs, "u8-vec")) &&
			(tlen == 1) &&
			alTruthy(xalT21cLenSlotKP(alHead(targs)))) {
			return alValues(true, memo)
		} else if ((alEqual(hs, "vec") && ((tlen == 1) || (tlen == 2))) ||
			((alEqual(hs, "pvec") || alEqual(hs, "?") || alEqual(hs, "pid")) && (tlen == 1)) ||
			((alEqual(hs, "map") || alEqual(hs, "pair")) && (tlen == 2)) ||
			((alEqual(hs, "tuple") || alEqual(hs, "values")) && (tlen >= 1)) ||
			(alEqual(hs, "or") && (tlen >= 2))) {
			return alValues(true, memo)
		} else if ((!(smap == nil)) &&
			alHas(smap, hd) &&
			alTruthy(alAt(alGet(smap, hd), 3)) &&
			(tlen == xalProperListLen(xalSrecAllParams(alGet(smap, hd))))) {
			vtargs := xalFilterTypeArgs(targs, xalSrecAllParams(alGet(smap, hd)), nil)
			ok, next := xalDeclDecidableEqMemo(alSym("struct"), alGet(smap, hd), smap, dmap, alWrap((depth - 1)), memo)
			if alTruthy(ok) {
				return xalAllDecidableEqMemo(vtargs, tpset, smap, dmap, alWrap((depth - 1)), next)
			} else {
				return alValues(nil, next)
			}
		} else if ((!(dmap == nil)) &&
			alHas(dmap, hd) &&
			(tlen == xalProperListLen(xalDarecAllParams(alGet(dmap, hd))))) {
			vtargs := xalFilterTypeArgs(targs, xalDarecAllParams(alGet(dmap, hd)), nil)
			ok, next := xalDeclDecidableEqMemo(alSym("data"), alGet(dmap, hd), smap, dmap, alWrap((depth - 1)), memo)
			if alTruthy(ok) {
				return xalAllDecidableEqMemo(vtargs, tpset, smap, dmap, alWrap((depth - 1)), next)
			} else {
				return alValues(nil, next)
			}
		} else {
			return alValues(true, memo)
		}
	} else {
		return alValues(true, memo)
	}
}

// Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
// Fields use the declaration's own type parameters; caller type arguments are checked separately.
func xalDeclDecidableEqMemo(tag any, rec any, smap any, dmap any, depth any, memo any) (any, any) {
	key := []any{tag, alAt(rec, 0), depth}
	hit := alGet(memo, key)
	if (hit == nil) {
		ok, next := func() any { if alEq(tag, alSym("struct")) { return xalAllDecidableEqMemo(alAt(rec, 2), alAt(rec, 4), smap, dmap, depth, memo) }; return xalDataDecidableEqMemo(alAt(rec, 1), alAt(rec, 2), smap, dmap, depth, memo) }()
		return ok, alPut(next, key, func() any { if alTruthy(ok) { return alSym("yes") }; return alSym("no") }())
	} else {
		return alEq(hit, alSym("yes")), memo
	}
}

// Check every field in order, keeping memo entries from earlier siblings.
func xalAllDecidableEqMemo(ftypes any, tpset any, smap any, dmap any, depth any, memo any) (any, any) {
	if (ftypes == nil) {
		return true, memo
	} else {
		ok, next := xalTypeDecidableEqMemo(alHead(ftypes), tpset, smap, dmap, depth, memo)
		if alTruthy(ok) {
			return xalAllDecidableEqMemo(alTail(ftypes), tpset, smap, dmap, depth, next)
		} else {
			return nil, next
		}
	}
}

// Check equality eligibility for the fields of a struct using a fresh memo.
func xalAllDecidableEqPWith(ftypes any, tpset any, smap any, dmap any, depth any) any {
	ok, _ := xalAllDecidableEqMemo(ftypes, tpset, smap, dmap, depth, map[any]any{})
	return ok
}

// Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float).
func xalKindListDecidableEqP(ks any, smap any, dmap any) any {
	if (ks == nil) {
		return true
	} else if (alEq(alHead(ks), alSym("bool")) || alEq(alHead(ks), alSym("tbool"))) {
		return nil
	} else if alTruthy(xalKindDecidableEqP(alHead(ks), smap, dmap)) {
		return xalKindListDecidableEqP(alTail(ks), smap, dmap)
	} else {
		return nil
	}
}

// Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
// any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
func xalTyexprHasBoolP(ty any, smap any, dmap any, depth any) any {
	if (depth <= 0) {
		return true
	} else if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		s := xalUnbangTypeStr(ty)
		if alEqual(s, "bool") {
			return true
		} else if ((!(smap == nil)) && alHas(smap, ty) && alTruthy(alAt(alGet(smap, ty), 3))) {
			return xalTyexprListHasBoolP(alAt(alGet(smap, ty), 2), smap, dmap, alWrap((depth - 1)))
		} else if ((!(dmap == nil)) && alHas(dmap, ty)) {
			return xalVariantsHaveBoolP(alAt(alGet(dmap, ty), 1), smap, dmap, alWrap((depth - 1)))
		} else {
			return nil
		}
	} else if pairp(ty) {
		return alOr(
			xalTyexprHasBoolP(alHead(ty), smap, dmap, depth),
			func() any {
				return xalTyexprHasBoolP(alTail(ty), smap, dmap, depth)
			},
		)
	} else {
		return nil
	}
}

// Checks whether any type expression in a list transitively contains a `bool` field.
func xalTyexprListHasBoolP(tys any, smap any, dmap any, depth any) any {
	if (tys == nil) {
		return nil
	} else if alTruthy(xalTyexprHasBoolP(alHead(tys), smap, dmap, depth)) {
		return true
	} else {
		return xalTyexprListHasBoolP(alTail(tys), smap, dmap, depth)
	}
}

// Checks whether any variant of a `data` declaration transitively stores a `bool` field.
func xalVariantsHaveBoolP(vs any, smap any, dmap any, depth any) any {
	if (vs == nil) {
		return nil
	} else if alTruthy(xalTyexprListHasBoolP(alAt(alHead(vs), 2), smap, dmap, depth)) {
		return true
	} else {
		return xalVariantsHaveBoolP(alTail(vs), smap, dmap, depth)
	}
}

// Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`.
func xalKindDecidableEqP(k any, smap any, dmap any) any {
	if (alEq(k, alSym("float")) ||
		alEq(k, alSym("f32vec")) ||
		alEq(k, alSym("f64vec")) ||
		alEq(k, alSym("tbool"))) {
		return nil
	} else if alTruthy(xalListKindP(k)) {
		return alAnd(
			(!(alEq(alHead(alTail(k)), alSym("bool")))),
			func() any {
				return alAnd(
					(!(alEq(alHead(alTail(k)), alSym("tbool")))),
					func() any {
						return xalKindDecidableEqP(alHead(alTail(k)), smap, dmap)
					},
				)
			},
		)
	} else if (pairp(k) && alTruthy(xalnTagP(k, alSym("struct")))) {
		sn := alHead(alTail(k))
		targs := xalKindTargs(k)
		if ((!(smap == nil)) && alHas(smap, sn)) {
			return alAnd(
				(!(alTruthy(xalTyexprListHasBoolP(alAt(alGet(smap, sn), 2), smap, dmap, 16)))),
				func() any {
					return alAnd(
						xalAllDecidableEqPWith(alAt(alGet(smap, sn), 2), alAt(alGet(smap, sn), 4), smap, dmap, 16),
						func() any {
							return xalKindListDecidableEqP(targs, smap, dmap)
						},
					)
				},
			)
		} else {
			return nil
		}
	} else if (pairp(k) && alTruthy(xalnTagP(k, alSym("data")))) {
		tn := alHead(alTail(k))
		targs := xalKindTargs(k)
		if ((!(dmap == nil)) && alHas(dmap, tn)) {
			return alAnd(
				(!(alTruthy(xalVariantsHaveBoolP(alAt(alGet(dmap, tn), 1), smap, dmap, 16)))),
				func() any {
					return alAnd(
						xalDataDecidableEqPWith(alAt(alGet(dmap, tn), 1), alAt(alGet(dmap, tn), 2), smap, dmap, 16),
						func() any {
							return xalKindListDecidableEqP(targs, smap, dmap)
						},
					)
				},
			)
		} else {
			return nil
		}
	} else {
		return true
	}
}

// Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments.
func xalFmtDocParamsLoop(params XalSymlist, ptypes []any, tpset any, smap any, dmap any, acc XalStrlist) XalStrlist {
	if (params == nil) {
		return reverse(acc)
	} else {
		pn := xalLeanIdent(alHead(params))
		pt := alListHeadOr(ptypes, nil)
		ptStr := xalTypeToLeanInner(pt, tpset, smap, dmap, true)
		seg := alCat("(", pn, " : ", ptStr, ") -> ")
		return xalFmtDocParamsLoop(
			alTail(params),
			func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }(),
			tpset,
			smap,
			dmap,
			alCons(seg, acc),
		)
	}
}

// Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions.
func xalEmitDefunDoc(d any, smap any, dmap any) any {
	if (alAt(d, 5) == nil) {
		return ""
	} else {
		params := alAt(d, 1)
		ptypes := alAt(d, 3)
		retTy := alAt(d, 4)
		tpset := alAt(d, 12)
		psegs := xalFmtDocParamsLoop(params, ptypes, tpset, smap, dmap, nil)
		rstr := xalTypeToLeanInner(retTy, tpset, smap, dmap, true)
		return alCat("/-- Alien type: ", bytesConcat(psegs), rstr, " -/\n")
	}
}

// Typed / Untyped Defstruct & Inductive Data ADT Emission
// Formats generic type parameters as Lean `(T : Type)` declaration binders.
func xalFmtTparamBindersLoop(tps any, acc any) any {
	if (tps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalFmtTparamBindersLoop(
			alTail(tps),
			alCons(alCat(" (", xalLeanIdent(alHead(tps)), " : Type)"), acc),
		)
	}
}

// Formats generic type parameters as space-prefixed type arguments for inductive return signatures.
func xalFmtTparamAppLoop(tps any, acc any) any {
	if (tps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalFmtTparamAppLoop(alTail(tps), alCons(alCat(" ", xalLeanIdent(alHead(tps))), acc))
	}
}

// Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`.
func xalStructFieldLines(fields XalSymlist, ftypes []any, tpset any, smap any, dmap any, acc XalStrlist) string {
	if (fields == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fn := xalLeanIdent(alHead(fields))
		ft := alListHeadOr(ftypes, nil)
		lt := xalTypeToLeanInner(ft, tpset, smap, dmap, true)
		ln := alCat("  ", fn, " : ", lt, "\n")
		return xalStructFieldLines(
			alTail(fields),
			func() any { if pairp(ftypes) { return alTail(ftypes) }; return nil }(),
			tpset,
			smap,
			dmap,
			alCons(ln, acc),
		)
	}
}

// Encodes struct field names as Lean parameter variables for the `AVal` vector constructor.
func xalStructMkElems(fields XalSymlist, acc XalStrlist) XalStrlist {
	return xalRevAppend(
		acc,
		xalListMap(
			func(f any) any {
				return xalLeanVar(f)
			},
			fields,
		),
	)
}

// Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard.
func xalStructAccFns(sn any, gpred any, fields any, ftypes any, allowBig any, tenvS any, idx any, acc any) any {
	if (fields == nil) {
		return bytesConcat(reverse(acc))
	} else {
		aname := xalLeanIdent(xalStructOpSymGet(sn, alHead(fields)))
		uname := xalLeanIdent(xalStructOpSymSet(sn, alHead(fields)))
		istr := alStr(idx)
		ft := alListHeadOr(ftypes, nil)
		rref := alCat("(aVecRef v (AVal.int ", istr, "))")
		rbody := func() any { if alTruthy(allowBig) { return rref }; return xalAvalWrapRetGuardDef(ft, rref, tenvS) }()
		adef := alCat("@[simp] def ", aname, " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int ", istr, ") | _ => aGuardTy (", gpred, " v) v ", rbody, "\n")
		setv := alCat("(aVecSet v (AVal.int ", istr, ") nv)")
		uinner := xalAvalWrapValGuard(ft, "nv", setv, tenvS, allowBig)
		udef := alCat("@[simp] def ", uname, " (v : AVal) (nv : AVal) : AVal := aGuardTy (", gpred, " v) v ", uinner, "\n")
		return xalStructAccFns(
			sn,
			gpred,
			alTail(fields),
			func() any { if pairp(ftypes) { return alTail(ftypes) }; return nil }(),
			allowBig,
			tenvS,
			alWrap((idx + 1)),
			alCons(udef, alCons(adef, acc)),
		)
	}
}

// Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate.
func xalStructWilds(n int64, acc XalStrlist) XalStrlist {
	if (n <= 0) {
		return acc
	} else {
		return xalStructWilds(alWrap((n - 1)), alCons("_", acc))
	}
}

// Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters.
func xalEmitStruct(srec any, smap any, dmap any) any {
	sn := alAt(srec, 0)
	pname := xalLeanTypeIdent(sn)
	fields := alAt(srec, 1)
	ftypes := alAt(srec, 2)
	hasT := alAt(srec, 3)
	tparams := alAt(srec, 4)
	tpBind := xalFmtTparamBindersLoop(tparams, nil)
	tag := alCat("__struct_", alStr(sn))
	nf := xalProperListLen(fields)
	sdef := func() any {
		if alTruthy(hasT) {
			der := func() any { if alTruthy(xalAllDecidableEqPWith(ftypes, tparams, smap, dmap, 16)) { return "deriving Repr, DecidableEq\n\n" }; return "deriving Repr\n\n" }()
			return alCat("structure ", pname, tpBind, " where\n", xalStructFieldLines(fields, ftypes, tparams, smap, dmap, nil), "  ", der)
		} else {
			return ""
		}
	}()
	mkLname := xalLeanIdent(xalStructOpSymMake(sn))
	pLname := xalLeanIdent(xalStructOpSymPred(sn))
	mkPstr := xalFmtParamsLoop(fields, "AVal", nil)
	fieldVars := xalStructMkElems(fields, nil)
	tenvS := []any{smap, dmap, nil, nil, tparams}
	isRawI64 := xalStructRawI64P(srec)
	isRawF64 := xalStructRawF64P(srec)
	allowBig := isRawI64
	mkVal := func() any {
		if alTruthy(isRawI64) {
			return alCat("(AVal.rawStruct 0 ", xalLeanStr(tag), " [", xalJoin(fieldVars, ", "), "])")
		} else if alTruthy(isRawF64) {
			return alCat("(AVal.rawStruct 1 ", xalLeanStr(tag), " [", xalJoin(fieldVars, ", "), "])")
		} else {
			return alCat("(AVal.vec [", xalJoin(alCons(alCat("AVal.sym ", xalLeanStr(tag)), fieldVars), ", "), "])")
		}
	}()
	mkBody := xalFieldConds(ftypes, fieldVars, mkVal, tenvS, allowBig)
	mkDef := func() any { if (alLen(mkPstr) == 0) { return alCat("@[simp] def ", mkLname, " : AVal := ", mkBody, "\n") }; return alCat("@[simp] def ", mkLname, " ", mkPstr, " : AVal := ", mkBody, "\n") }()
	wilds := xalStructWilds(nf, nil)
	patElems := alCons(alCat("AVal.sym ", xalLeanStr(tag)), wilds)
	pDef := func() any {
		if alTruthy(isRawI64) {
			return alCat("@[simp] def ", pLname, " : AVal -> AVal\n", "  | AVal.rawStruct 0 ", xalLeanStr(tag), " [", xalJoin(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n")
		} else if alTruthy(isRawF64) {
			return alCat("@[simp] def ", pLname, " : AVal -> AVal\n", "  | AVal.rawStruct 1 ", xalLeanStr(tag), " [", xalJoin(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n")
		} else {
			return alCat("@[simp] def ", pLname, " : AVal -> AVal\n", "  | AVal.vec [", xalJoin(patElems, ", "), "] => aTrue\n", "  | _ => AVal.nil\n")
		}
	}()
	gpred := xalStructGuardPred(sn, srec)
	fdefs := xalStructAccFns(sn, gpred, fields, ftypes, allowBig, tenvS, 1, nil)
	if alTruthy(xalT21aNtSrecP(srec)) {
		return alCat(sdef, xalT21aEmitNtAval(srec, smap, dmap))
	} else {
		return alCat(sdef, mkDef, pDef, fdefs, "\n")
	}
}

// Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
// parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
func xalDataCtorParams(fields XalSymlist, ftypes []any, tpset any, smap any, dmap any, acc XalStrlist) XalStrlist {
	if (fields == nil) {
		return reverse(acc)
	} else {
		fn0 := xalLeanIdent(alHead(fields))
		fn := func() any { if alTruthy(xalTparamIdentClashP(fn0, tpset)) { return alCat("__xal_f_", fn0) }; return fn0 }()
		ft := alListHeadOr(ftypes, nil)
		lt := xalTypeToLeanInner(ft, tpset, smap, dmap, true)
		seg := alCat("(", fn, " : ", lt, ")")
		return xalDataCtorParams(
			alTail(fields),
			func() any { if pairp(ftypes) { return alTail(ftypes) }; return nil }(),
			tpset,
			smap,
			dmap,
			alCons(seg, acc),
		)
	}
}

// Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters?
func xalTparamIdentClashP(ident any, tps any) any {
	if (!pairp(tps)) {
		return nil
	} else if alEqual(ident, xalLeanIdent(alHead(tps))) {
		return true
	} else {
		return xalTparamIdentClashP(ident, alTail(tps))
	}
}

// Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration.
func xalDataVariantLines(tretStr any, vs any, tpset any, smap any, dmap any, acc any) any {
	if (vs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(vs)
		vn := xalLeanVariantIdent(alAt(v, 0))
		fields := alAt(v, 1)
		ftypes := alAt(v, 2)
		pstrs := xalDataCtorParams(fields, ftypes, tpset, smap, dmap, nil)
		line := func() any { if (pstrs == nil) { return alCat("  | ", vn, " : ", tretStr, "\n") }; return alCat("  | ", vn, " ", xalJoin(pstrs, " "), " : ", tretStr, "\n") }()
		return xalDataVariantLines(tretStr, alTail(vs), tpset, smap, dmap, alCons(line, acc))
	}
}

// Check all variants, sharing completed type checks across their fields.
func xalDataDecidableEqMemo(vs any, tpset any, smap any, dmap any, depth any, memo any) (any, any) {
	if (vs == nil) {
		return true, memo
	} else {
		ok, next := xalAllDecidableEqMemo(alAt(alHead(vs), 2), tpset, smap, dmap, depth, memo)
		if alTruthy(ok) {
			return xalDataDecidableEqMemo(alTail(vs), tpset, smap, dmap, depth, next)
		} else {
			return nil, next
		}
	}
}

// Check equality eligibility for an inductive type using a fresh memo.
func xalDataDecidableEqPWith(vs any, tpset any, smap any, dmap any, depth any) any {
	ok, _ := xalDataDecidableEqMemo(vs, tpset, smap, dmap, depth, map[any]any{})
	return ok
}

// Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type.
func xalEmitData(darec any, smap any, dmap any) any {
	tn := alAt(darec, 0)
	tnameStr := xalLeanTypeIdent(tn)
	vs := alAt(darec, 1)
	tparams := alAt(darec, 2)
	tpBind := xalFmtTparamBindersLoop(tparams, nil)
	tretStr := alCat(tnameStr, xalFmtTparamAppLoop(tparams, nil))
	der := func() any { if alTruthy(xalDataDecidableEqPWith(vs, tparams, smap, dmap, 16)) { return "  deriving Repr, DecidableEq\n\n" }; return "  deriving Repr\n\n" }()
	return alCat("inductive ", tnameStr, tpBind, " where\n", xalDataVariantLines(tretStr, vs, tparams, smap, dmap, nil), der)
}

// Emits all topologically sorted struct and data declarations in dependency order.
func xalEmitTypeDeclsLoop(tdecls any, smap any, dmap any, acc any) any {
	if (tdecls == nil) {
		return bytesConcat(reverse(acc))
	} else {
		td := alHead(tdecls)
		s := func() any { if alTruthy(xalnTagP(td, alSym("data"))) { return xalEmitData(alTail(td), smap, dmap) }; return xalEmitStruct(alTail(td), smap, dmap) }()
		return xalEmitTypeDeclsLoop(alTail(tdecls), smap, dmap, alCons(s, acc))
	}
}

// Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
// Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
func xalVtGetNzMap(vt map[any]any, isFx bool) map[any]any {
	return alNarrow[map[any]any](alMapGetOr(vt, func() any { if alTruthy(isFx) { return 1 }; return 0 }(), map[any]any{}))
}

// Tests whether a variable symbol is statically known to be nonzero in the current branch.
func xalVtIsNzP(vt map[any]any, sym any, isFx bool) bool {
	return (symbolp(sym) && alHas(xalVtGetNzMap(vt, isFx), sym))
}

// Records that a variable symbol is proven nonzero under the current branch condition.
func xalVtMarkNz(vt map[any]any, sym any, isFx bool) map[any]any {
	k := func() any { if alTruthy(isFx) { return 1 }; return 0 }()
	return alNarrow[map[any]any](alPut(vt, k, alPut(xalVtGetNzMap(vt, isFx), sym, true)))
}

// Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`.
func xalVtGetFixMap(vt map[any]any) map[any]any {
	return alNarrow[map[any]any](alMapGetOr(vt, 2, map[any]any{}))
}

// Tests whether a variable is statically known to be a valid 61-bit fixnum.
func xalVtIsFixP(vt map[any]any, sym any) bool {
	return (symbolp(sym) && alHas(xalVtGetFixMap(vt), sym))
}

// Records that a variable is proven to be within the 61-bit signed fixnum range.
func xalVtMarkFix(vt map[any]any, sym any) map[any]any {
	return alNarrow[map[any]any](alPut(vt, 2, alPut(xalVtGetFixMap(vt), sym, true)))
}

// Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
// range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
func xalVtMarkExactInt(vt map[any]any, sym any) map[any]any {
	return alNarrow[map[any]any](alPut(vt, 16, alPut(alMapGetOr(vt, 16, map[any]any{}), sym, true)))
}

// Tests whether a variable was declared with the exact arbitrary-precision `int` type.
func xalVtIsExactIntP(vt map[any]any, sym any) bool {
	return (symbolp(sym) && alHas(alMapGetOr(vt, 16, map[any]any{}), sym))
}

// Vector bounds & integer interval tracking inside vt (integer keys:
// 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
// 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
// 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
// 15=i64-returning typed fns map)
// Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
func xalI64vecMaxLen() any {
	return 33554432
}

// Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking.
func xalI32vecMaxLen() any {
	return 134217724
}

// Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking.
func xalF32vecMaxLen() any {
	return 134217724
}

// Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking.
func xalU8vecMaxLen() any {
	return 268435456
}

// Lowest packed i64 lane, used to bound writes and reads in the extractor.
func xalI64MinVal() any {
	return -9223372036854775808
}

// Highest packed i64 lane, used to bound writes and reads in the extractor.
func xalI64MaxVal() any {
	return 9223372036854775807
}

// Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks.
func xalI32MinVal() any {
	return (0 - 2147483648)
}

// Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks.
func xalI32MaxVal() any {
	return 2147483647
}

// Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map.
func xalVtGetMapK(vt map[any]any, k int64) map[any]any {
	return alNarrow[map[any]any](alMapGetOr(vt, k, map[any]any{}))
}

// Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment.
func xalVtGetListK(vt any, k any) any {
	return alGet(vt, k)
}

// Tests whether a variable is statically known to be non-negative in `vt`.
func xalVtIsNonnegP(vt any, sym any) any {
	return (symbolp(sym) && alHas(xalVtGetMapK(vt, 3), sym))
}

// Records a non-negativity fact for a variable in `vt`.
func xalVtMarkNonneg(vt any, sym any) any {
	return alPut(vt, 3, alPut(xalVtGetMapK(vt, 3), sym, true))
}

// Tests whether a variable is known to be within the safe `i64-vec` capacity cap.
func xalVtIsCapOkP(vt any, sym any) any {
	return (symbolp(sym) && alHas(xalVtGetMapK(vt, 4), sym))
}

// Marks a variable as bounded below the `i64-vec` allocation limit.
func xalVtMarkCapOk(vt any, sym any) any {
	return alPut(vt, 4, alPut(xalVtGetMapK(vt, 4), sym, true))
}

// Checks whether an `(a . b)` symbol pair appears in a relational fact list.
func xalAlistHasPairP(xs any, a any, b any) any {
	if (xs == nil) {
		return nil
	} else {
		p := alHead(xs)
		if (alTruthy(xalnTagP(p, a)) && alEq(alTail(p), b)) {
			return true
		} else {
			return xalAlistHasPairP(alTail(xs), a, b)
		}
	}
}

// Drops every relational pair mentioning a shadowed symbol from a `vt` association list.
func xalAlistDropSym(xs any, sym any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		p := alHead(xs)
		if (alTruthy(xalnTagP(p, sym)) || alEq(alTail(p), sym)) {
			return xalAlistDropSym(alTail(xs), sym, acc)
		} else {
			return xalAlistDropSym(alTail(xs), sym, alCons(p, acc))
		}
	}
}

// Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases).
func xalAlistGetSym(xs any, sym any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xalnTagP(alHead(xs), sym)) {
		return alTail(alHead(xs))
	} else {
		return xalAlistGetSym(alTail(xs), sym)
	}
}

// Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs.
func xalVtMarkLtVlen(vt any, isym any, vsym any) any {
	xs := xalVtGetListK(vt, 5)
	if alTruthy(xalAlistHasPairP(xs, isym, vsym)) {
		return vt
	} else {
		return alPut(vt, 5, alCons(alCons(isym, vsym), xs))
	}
}

// Queries whether `isym` is statically known to be strictly less than `vsym`'s length.
func xalVtIsLtVlenP(vt any, isym any, vsym any) any {
	return alAnd(
		symbolp(isym),
		func() any {
			return alAnd(symbolp(vsym), func() any { return xalAlistHasPairP(xalVtGetListK(vt, 5), isym, vsym) })
		},
	)
}

// Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`.
func xalVtMarkLeVlen(vt any, isym any, vsym any) any {
	xs := xalVtGetListK(vt, 10)
	if alTruthy(xalAlistHasPairP(xs, isym, vsym)) {
		return vt
	} else {
		return alPut(vt, 10, alCons(alCons(isym, vsym), xs))
	}
}

// Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length.
func xalVtIsLeVlenP(vt any, isym any, vsym any) any {
	return alAnd(
		symbolp(isym),
		func() any {
			return alAnd(
				symbolp(vsym),
				func() any {
					return alOr(
						xalAlistHasPairP(xalVtGetListK(vt, 10), isym, vsym),
						func() any {
							return xalAlistHasPairP(xalVtGetListK(vt, 5), isym, vsym)
						},
					)
				},
			)
		},
	)
}

// Returns the statically known minimum length of a vector symbol, defaulting to 0.
func xalVtGetVlenMin(vt any, vsym any) any {
	if (!symbolp(vsym)) {
		return 0
	} else {
		v := alGet(xalVtGetMapK(vt, 6), vsym)
		if (v == nil) {
			return 0
		} else {
			return v
		}
	}
}

// Tightens the known minimum length of a vector symbol monotonically in `vt`.
func xalVtMarkVlenMin(vt any, vsym any, k any) any {
	m := xalVtGetMapK(vt, 6)
	cur := alGet(m, vsym)
	best := func() any { if ((!(cur == nil)) && (cur >= k)) { return cur }; return k }()
	return alPut(vt, 6, alPut(m, vsym, best))
}

// Returns the statically known exact length of a vector symbol, or nil if unknown.
func xalVtGetVlenExact(vt any, vsym any) any {
	if (!symbolp(vsym)) {
		return nil
	} else {
		return alGet(xalVtGetMapK(vt, 11), vsym)
	}
}

// Records an exact known length for a vector symbol and updates its minimum-length bound.
func xalVtMarkVlenExact(vt any, vsym any, k any) any {
	vt1 := xalVtMarkVlenMin(vt, vsym, k)
	return alPut(vt1, 11, alPut(xalVtGetMapK(vt1, 11), vsym, k))
}

// Records that a bound vector symbol shares the same length as an existing base vector symbol.
func xalVtMarkVlenAlias(vt any, asym any, tsym any) any {
	xs := xalVtGetListK(vt, 7)
	return alPut(vt, 7, alCons(alCons(asym, tsym), xs))
}

// Records that two vector symbols have equal length and propagates any known exact length between them.
func xalVtMarkEqVlen(vt any, a any, b any) any {
	if ((!symbolp(a)) || (!symbolp(b)) || alEq(a, b)) {
		return vt
	} else {
		xs := xalVtGetListK(vt, 12)
		vt1 := func() any { if (alTruthy(xalAlistHasPairP(xs, a, b)) || alTruthy(xalAlistHasPairP(xs, b, a))) { return vt }; return alPut(vt, 12, alCons(alCons(a, b), xs)) }()
		ea := xalVtGetVlenExact(vt1, a)
		eb := xalVtGetVlenExact(vt1, b)
		if (!(ea == nil)) {
			return xalVtMarkVlenExact(vt1, b, ea)
		} else if (!(eb == nil)) {
			return xalVtMarkVlenExact(vt1, a, eb)
		} else {
			return vt1
		}
	}
}

// Returns the integer variable symbol known to equal a vector's length, if any.
func xalVtGetVlenSym(vt any, vsym any) any {
	if (!symbolp(vsym)) {
		return nil
	} else {
		return alGet(xalVtGetMapK(vt, 13), vsym)
	}
}

// Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`.
func xalVtLinkVlenSymLoop(keys any, m any, vsym any, lsym any, vt any) any {
	if (keys == nil) {
		return vt
	} else {
		k := alHead(keys)
		vt1 := func() any { if ((!(alEq(k, vsym))) && alEq(alGet(m, k), lsym)) { return xalVtMarkEqVlen(vt, vsym, k) }; return vt }()
		return xalVtLinkVlenSymLoop(alTail(keys), m, vsym, lsym, vt1)
	}
}

// Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable.
func xalVtMarkVlenSym(vt any, vsym any, lsym any) any {
	if ((!symbolp(vsym)) || (!symbolp(lsym))) {
		return vt
	} else {
		m := xalVtGetMapK(vt, 13)
		m1 := alPut(m, vsym, lsym)
		vt1 := alPut(vt, 13, m1)
		return xalVtLinkVlenSymLoop(mapKeys(m1), m1, vsym, lsym, vt1)
	}
}

// Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags.
func xalVtGetIbound(vt any, sym any) any {
	if (!symbolp(sym)) {
		return alCons(nil, nil)
	} else {
		b := alGet(xalVtGetMapK(vt, 9), sym)
		lo0 := func() any { if (b == nil) { return nil }; return alHead(b) }()
		hi0 := func() any { if (b == nil) { return nil }; return alTail(b) }()
		lo1 := func() any { if ((lo0 == nil) && alTruthy(xalVtIsNonnegP(vt, sym))) { return 0 }; return lo0 }()
		hi1 := func() any { if ((hi0 == nil) && alTruthy(xalVtIsCapOkP(vt, sym))) { return xalI64vecMaxLen() }; return hi0 }()
		return alCons(lo1, hi1)
	}
}

// Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags.
func xalVtRefineIbound(vt any, sym any, nlo any, nhi any) any {
	if (!symbolp(sym)) {
		return vt
	} else {
		cur := xalVtGetIbound(vt, sym)
		clo := alHead(cur)
		chi := alTail(cur)
		lo := func() any {
			if (nlo == nil) {
				return clo
			} else if (clo == nil) {
				return nlo
			} else if (clo >= nlo) {
				return clo
			} else {
				return nlo
			}
		}()
		hi := func() any {
			if (nhi == nil) {
				return chi
			} else if (chi == nil) {
				return nhi
			} else if (chi <= nhi) {
				return chi
			} else {
				return nhi
			}
		}()
		vt1 := alPut(vt, 9, alPut(xalVtGetMapK(vt, 9), sym, alCons(lo, hi)))
		vt2 := func() any { if ((!(lo == nil)) && (lo >= 0)) { return xalVtMarkNonneg(vt1, sym) }; return vt1 }()
		if ((!(hi == nil)) && (hi <= xalI64vecMaxLen())) {
			return xalVtMarkCapOk(vt2, sym)
		} else {
			return vt2
		}
	}
}

// Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding.
func xalMapDropVlenSymVal(keys any, m any, sym any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		v := alGet(m, k)
		if (alEq(k, sym) || alEq(v, sym)) {
			return xalMapDropVlenSymVal(alTail(keys), m, sym, acc)
		} else {
			return xalMapDropVlenSymVal(alTail(keys), m, sym, alPut(acc, k, v))
		}
	}
}

// Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable.
func xalVtClearNz(vt any, sym any) any {
	m0 := xalVtGetNzMap(vt, nil)
	m1 := xalVtGetNzMap(vt, true)
	m2 := xalVtGetFixMap(vt)
	m3 := xalVtGetMapK(vt, 3)
	m4 := xalVtGetMapK(vt, 4)
	l5 := xalVtGetListK(vt, 5)
	m6 := xalVtGetMapK(vt, 6)
	l7 := xalVtGetListK(vt, 7)
	m9 := xalVtGetMapK(vt, 9)
	l10 := xalVtGetListK(vt, 10)
	m11 := xalVtGetMapK(vt, 11)
	l12 := xalVtGetListK(vt, 12)
	m13 := xalVtGetMapK(vt, 13)
	vt1 := func() any { if alHas(m0, sym) { return alPut(vt, 0, alDel(m0, sym)) }; return vt }()
	vt2 := func() any { if alHas(m1, sym) { return alPut(vt1, 1, alDel(m1, sym)) }; return vt1 }()
	vt3 := func() any { if alHas(m2, sym) { return alPut(vt2, 2, alDel(m2, sym)) }; return vt2 }()
	vt4 := func() any { if alHas(m3, sym) { return alPut(vt3, 3, alDel(m3, sym)) }; return vt3 }()
	vt5 := func() any { if alHas(m4, sym) { return alPut(vt4, 4, alDel(m4, sym)) }; return vt4 }()
	vt6 := func() any { if (l5 == nil) { return vt5 }; return alPut(vt5, 5, xalAlistDropSym(l5, sym, nil)) }()
	vt7 := func() any { if alHas(m6, sym) { return alPut(vt6, 6, alDel(m6, sym)) }; return vt6 }()
	vt8 := func() any { if (l7 == nil) { return vt7 }; return alPut(vt7, 7, xalAlistDropSym(l7, sym, nil)) }()
	vt9 := func() any { if alHas(m9, sym) { return alPut(vt8, 9, alDel(m9, sym)) }; return vt8 }()
	vt10 := func() any { if (l10 == nil) { return vt9 }; return alPut(vt9, 10, xalAlistDropSym(l10, sym, nil)) }()
	vt11 := func() any { if alHas(m11, sym) { return alPut(vt10, 11, alDel(m11, sym)) }; return vt10 }()
	vt12 := func() any { if (l12 == nil) { return vt11 }; return alPut(vt11, 12, xalAlistDropSym(l12, sym, nil)) }()
	vt13 := func() any { if (mapKeys(m13) == nil) { return vt12 }; return alPut(vt12, 13, xalMapDropVlenSymVal(mapKeys(m13), m13, sym, map[any]any{})) }()
	vt14 := xalT18VtClear(vt13, sym)
	if alHas(vt14, sym) {
		return alDel(vt14, sym)
	} else {
		return vt14
	}
}

// Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound.
func xalVtClearSyms(vt any, syms any) any {
	if (syms == nil) {
		return vt
	} else {
		return xalVtClearSyms(xalVtClearNz(vt, alHead(syms)), alTail(syms))
	}
}

// Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol.
func xalVtPutVar(vt any, sym any, kind any) any {
	return alPut(xalVtClearNz(vt, sym), sym, kind)
}

// Returns the maximum runtime element capacity associated with a typed vector length primitive.
func xalVecLenOpMax(hd any) any {
	if alEq(hd, alSym("i64-vec-len")) {
		return xalI64vecMaxLen()
	} else if (alEq(hd, alSym("i32-vec-len")) || alEq(hd, alSym("f32-vec-len"))) {
		return xalI32vecMaxLen()
	} else if alEq(hd, alSym("u8-vec-len")) {
		return xalU8vecMaxLen()
	} else {
		return nil
	}
}

// Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol.
func xalVecBaseSym(vexpr any, vt any) any {
	if symbolp(vexpr) {
		al := xalAlistGetSym(xalVtGetListK(vt, 7), vexpr)
		if (al == nil) {
			return vexpr
		} else {
			return al
		}
	} else if (pairp(vexpr) && alTruthy(xalProperListP(vexpr))) {
		hd := alHead(vexpr)
		alen := xalProperListLen(vexpr)
		if (((alEq(hd, alSym("i64-vec-set")) ||
					alEq(hd, alSym("i32-vec-set")) ||
					alEq(hd, alSym("u8-vec-set")) ||
					alEq(hd, alSym("f32-vec-set"))) &&
				(alen == 4)) ||
			(alEq(hd, alSym("vec-set")) &&
				(alen == 4) &&
				alTruthy(func() any {
					b := xalVecBaseSym(nth(1, vexpr), vt)
					return ((!(b == nil)) &&
						pairp(alMapGetOr(vt, b, nil)) &&
						alEq(alHead(alMapGetOr(vt, b, nil)), alSym("rvec")))
				}())) ||
			((alEq(hd, alSym("i32-vec-add")) ||
					alEq(hd, alSym("f32-vec-add")) ||
					alEq(hd, alSym("f32-vec-scale"))) &&
				(alen == 3))) {
			return xalVecBaseSym(nth(1, vexpr), vt)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Alias delegating base-vector symbol resolution to `xal-vec-base-sym`.
func xalI64vecBaseSym(vexpr any, vt any) any {
	return xalVecBaseSym(vexpr, vt)
}

// Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression.
func xalVecLenExprSym(expr any, vt any) any {
	if (pairp(expr) &&
		alTruthy(xalProperListP(expr)) &&
		(xalProperListLen(expr) == 2) &&
		(alTruthy(xalnTagP(expr, alSym("i64-vec-len"))) ||
			alTruthy(xalnTagP(expr, alSym("i32-vec-len"))) ||
			alTruthy(xalnTagP(expr, alSym("u8-vec-len"))) ||
			alTruthy(xalnTagP(expr, alSym("f32-vec-len"))) ||
			alTruthy(xalnTagP(expr, alSym("vec-len"))) ||
			alTruthy(xalnTagP(expr, alSym("len"))))) {
		return xalVecBaseSym(nth(1, expr), vt)
	} else {
		return nil
	}
}

// Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`.
func xalI64vecLenExprSym(expr any, vt any) any {
	return xalVecLenExprSym(expr, vt)
}

// Extracts an integer constant value from a numeric literal or unary `(- n)` literal.
func xalConstIntVal(e any) any {
	if numberp(e) {
		return e
	} else if (pairp(e) &&
		alTruthy(xalnTagP(e, alSym("-"))) &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil) &&
		numberp(alHead(alTail(e)))) {
		return (0 - alHead(alTail(e)))
	} else {
		return nil
	}
}

// Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range.
func xalSafeConstForCmp(c any, isFx any) any {
	return alAnd(
		numberp(c),
		func() any {
			return func() any {
				if alTruthy(isFx) {
					half := xalFxHalfConst()
					return ((c >= (0 - half)) && (c < half))
				} else {
					return true
				}
			}()
		},
	)
}

// Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison.
func xalSafeBoundForCmp(c any, isFx any) any {
	if (c == nil) {
		return nil
	} else if alTruthy(isFx) {
		return xalSafeConstForCmp(c, true)
	} else {
		return true
	}
}

// Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches.
func xalExprIbound(expr any, vt any) any {
	if numberp(expr) {
		return alCons(expr, expr)
	} else if symbolp(expr) {
		return xalVtGetIbound(vt, expr)
	} else if (pairp(expr) && alTruthy(xalProperListP(expr)) && symbolp(alHead(expr))) {
		hd := alHead(expr)
		alen := xalProperListLen(expr)
		if (alEq(hd, alSym("-")) && (alen == 2)) {
			b := xalExprIbound(nth(1, expr), vt)
			return alCons(func() any { if (alTail(b) == nil) { return nil }; return (0 - alTail(b)) }(), func() any { if (alHead(b) == nil) { return nil }; return (0 - alHead(b)) }())
		} else if (alEq(hd, alSym("+")) && (alen == 3)) {
			ba := xalExprIbound(nth(1, expr), vt)
			bb := xalExprIbound(nth(2, expr), vt)
			return alCons(func() any { if ((alHead(ba) == nil) || (alHead(bb) == nil)) { return nil }; return (alHead(ba) + alHead(bb)) }(), func() any { if ((alTail(ba) == nil) || (alTail(bb) == nil)) { return nil }; return (alTail(ba) + alTail(bb)) }())
		} else if (alEq(hd, alSym("-")) && (alen == 3)) {
			ba := xalExprIbound(nth(1, expr), vt)
			bb := xalExprIbound(nth(2, expr), vt)
			return alCons(func() any { if ((alHead(ba) == nil) || (alTail(bb) == nil)) { return nil }; return (alHead(ba) - alTail(bb)) }(), func() any { if ((alTail(ba) == nil) || (alHead(bb) == nil)) { return nil }; return (alTail(ba) - alHead(bb)) }())
		} else if (alEq(hd, alSym("u8-vec-ref")) && (alen == 3)) {
			return alCons(0, 255)
		} else if (alEq(hd, alSym("i64-vec-ref")) && (alen == 3)) {
			return alCons(xalI64MinVal(), xalI64MaxVal())
		} else if (alEq(hd, alSym("i32-vec-ref")) && (alen == 3)) {
			return alCons(xalI32MinVal(), xalI32MaxVal())
		} else {
			lmax := func() any { if (alen == 2) { return xalVecLenOpMax(hd) }; return nil }()
			if (!(lmax == nil)) {
				r := xalVecKnownLenRange(nth(1, expr), vt)
				if (!(alTail(r) == nil)) {
					return alCons(alTail(r), alTail(r))
				} else {
					return alCons(alHead(r), lmax)
				}
			} else if ((alEq(hd, alSym("len")) || alEq(hd, alSym("length")) || alEq(hd, alSym("string-length"))) &&
				(alen == 2)) {
				return alCons(0, nil)
			} else if (alEq(hd, alSym("if")) && (alen == 4)) {
				bt := xalExprIbound(nth(2, expr), xalVtAddNzFromPred(nth(1, expr), vt))
				bf := xalExprIbound(nth(3, expr), xalVtAddNzFromPred([]any{alSym("not"), nth(1, expr)}, vt))
				lo := func() any {
					if ((alHead(bt) == nil) || (alHead(bf) == nil)) {
						return nil
					} else if (alHead(bt) <= alHead(bf)) {
						return alHead(bt)
					} else {
						return alHead(bf)
					}
				}()
				hi := func() any {
					if ((alTail(bt) == nil) || (alTail(bf) == nil)) {
						return nil
					} else if (alTail(bt) >= alTail(bf)) {
						return alTail(bt)
					} else {
						return alTail(bf)
					}
				}()
				return alCons(lo, hi)
			} else {
				return alCons(nil, nil)
			}
		}
	} else {
		return alCons(nil, nil)
	}
}

// Returns the maximum safe allocation length for a typed `*-vec-make` constructor.
func xalVecMakeMax(hd any) any {
	if alEq(hd, alSym("i64-vec-make")) {
		return xalI64vecMaxLen()
	} else if (alEq(hd, alSym("i32-vec-make")) || alEq(hd, alSym("f32-vec-make"))) {
		return xalI32vecMaxLen()
	} else if alEq(hd, alSym("u8-vec-make")) {
		return xalU8vecMaxLen()
	} else {
		return nil
	}
}

// Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks.
func xalLiteralListElems(expr any) any {
	if (expr == nil) {
		return alCons(true, nil)
	} else if (pairp(expr) && alTruthy(xalProperListP(expr))) {
		hd := alHead(expr)
		if (alEq(hd, alSym("quote")) && pairp(alTail(expr)) && (alTail(alTail(expr)) == nil)) {
			q := alHead(alTail(expr))
			if ((q == nil) || (pairp(q) && alTruthy(xalProperListP(q)))) {
				return alCons(true, q)
			} else {
				return alCons(nil, nil)
			}
		} else if alEq(hd, alSym("list")) {
			return alCons(true, alTail(expr))
		} else {
			return alCons(nil, nil)
		}
	} else {
		return alCons(nil, nil)
	}
}

// Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor.
func xalVecFromListMax(hd any) any {
	if alEq(hd, alSym("i64-vec-from-list")) {
		return xalI64vecMaxLen()
	} else if (alEq(hd, alSym("i32-vec-from-list")) || alEq(hd, alSym("f32-vec-from-list"))) {
		return xalI32vecMaxLen()
	} else if alEq(hd, alSym("u8-vec-from-list")) {
		return xalU8vecMaxLen()
	} else {
		return nil
	}
}

// Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops.
func xalVecKnownLenRange(vexpr any, vt any) any {
	if symbolp(vexpr) {
		al0 := xalAlistGetSym(xalVtGetListK(vt, 7), vexpr)
		al := func() any { if (al0 == nil) { return vexpr }; return al0 }()
		d := xalVtGetVlenMin(vt, vexpr)
		a := xalVtGetVlenMin(vt, al)
		ml := func() any { if (d >= a) { return d }; return a }()
		ed := xalVtGetVlenExact(vt, vexpr)
		ea := xalVtGetVlenExact(vt, al)
		ex := func() any { if (!(ed == nil)) { return ed }; return ea }()
		ml2 := func() any { if ((!(ex == nil)) && (ex > ml)) { return ex }; return ml }()
		return alCons(ml2, ex)
	} else if (pairp(vexpr) && alTruthy(xalProperListP(vexpr))) {
		hd := alHead(vexpr)
		alen := xalProperListLen(vexpr)
		mmax := func() any { if (alen == 3) { return xalVecMakeMax(hd) }; return nil }()
		if (!(mmax == nil)) {
			nb := xalExprIbound(nth(1, vexpr), vt)
			lo := alHead(nb)
			hi := alTail(nb)
			if ((!(lo == nil)) && (lo >= 0) && (!(hi == nil)) && (hi <= mmax)) {
				return alCons(lo, func() any { if (lo == hi) { return lo }; return nil }())
			} else {
				return alCons(0, nil)
			}
		} else {
			flmax := func() any { if (alen == 2) { return xalVecFromListMax(hd) }; return nil }()
			if (!(flmax == nil)) {
				lr := xalLiteralListElems(nth(1, vexpr))
				if alTruthy(alHead(lr)) {
					k := xalProperListLen(alTail(lr))
					if ((k >= 0) && (k <= flmax)) {
						return alCons(k, k)
					} else {
						return alCons(0, nil)
					}
				} else {
					return alCons(0, nil)
				}
			} else if (((alEq(hd, alSym("i64-vec-set")) ||
						alEq(hd, alSym("i32-vec-set")) ||
						alEq(hd, alSym("u8-vec-set")) ||
						alEq(hd, alSym("f32-vec-set"))) &&
					(alen == 4)) ||
				(alEq(hd, alSym("f32-vec-scale")) && (alen == 3))) {
				return xalVecKnownLenRange(nth(1, vexpr), vt)
			} else if ((alEq(hd, alSym("i32-vec-add")) || alEq(hd, alSym("f32-vec-add"))) && (alen == 3)) {
				ra := xalVecKnownLenRange(nth(1, vexpr), vt)
				rb := xalVecKnownLenRange(nth(2, vexpr), vt)
				ml := func() any { if (alHead(ra) >= alHead(rb)) { return alHead(ra) }; return alHead(rb) }()
				ex := func() any { if (!(alTail(ra) == nil)) { return alTail(ra) }; return alTail(rb) }()
				return alCons(ml, ex)
			} else if alTruthy(xalT21cVecxOpP(hd)) {
				return xalT21cVecKnownLenRange(hd, alTail(vexpr), vt)
			} else if (symbolp(hd) && alHas(xalVtGetMapK(vt, 14), hd)) {
				ent := alGet(xalVtGetMapK(vt, 14), hd)
				fnLen := alHead(ent)
				pvlens := alTail(ent)
				if ((!(fnLen == nil)) && alTruthy(xalCallVlensOkP(alTail(vexpr), pvlens, vt, nil))) {
					return alCons(fnLen, fnLen)
				} else {
					return alCons(0, nil)
				}
			} else {
				return alCons(0, nil)
			}
		}
	} else {
		return alCons(0, nil)
	}
}

// Returns the statically guaranteed minimum length of a vector expression.
func xalI64vecKnownMinLen(vexpr any, vt any) any {
	return alHead(xalVecKnownLenRange(vexpr, vt))
}

// Recovers a symbolic integer variable known to equal a vector expression's length.
func xalVecExprLenSym(vexpr any, vt any) any {
	bs := xalVecBaseSym(vexpr, vt)
	s1 := func() any { if symbolp(vexpr) { return xalVtGetVlenSym(vt, vexpr) }; return nil }()
	if (!(s1 == nil)) {
		return s1
	} else {
		s2 := func() any { if (!(bs == nil)) { return xalVtGetVlenSym(vt, bs) }; return nil }()
		if (!(s2 == nil)) {
			return s2
		} else if (pairp(vexpr) && alTruthy(xalProperListP(vexpr))) {
			hd := alHead(vexpr)
			alen := xalProperListLen(vexpr)
			if ((alen == 3) && (!(xalVecMakeMax(hd) == nil)) && symbolp(nth(1, vexpr))) {
				return nth(1, vexpr)
			} else if (((alEq(hd, alSym("i64-vec-set")) ||
						alEq(hd, alSym("i32-vec-set")) ||
						alEq(hd, alSym("u8-vec-set")) ||
						alEq(hd, alSym("f32-vec-set"))) &&
					(alen == 4)) ||
				((alEq(hd, alSym("i32-vec-add")) ||
						alEq(hd, alSym("f32-vec-add")) ||
						alEq(hd, alSym("f32-vec-scale"))) &&
					(alen == 3))) {
				return xalVecExprLenSym(nth(1, vexpr), vt)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively.
func xalEqVlenReachLoop(work any, visited any, target any, pairs any) any {
	if (work == nil) {
		return nil
	} else {
		cur := alHead(work)
		rem := alTail(work)
		if alEq(cur, target) {
			return true
		} else if alHas(visited, cur) {
			return xalEqVlenReachLoop(rem, visited, target, pairs)
		} else {
			next := xalEqVlenNeighbors(pairs, cur, rem)
			return xalEqVlenReachLoop(next, alPut(visited, cur, true), target, pairs)
		}
	}
}

// Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph.
func xalEqVlenNeighbors(pairs any, cur any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		p := alHead(pairs)
		a := alHead(p)
		b := alTail(p)
		acc1 := func() any {
			if alEq(a, cur) {
				return alCons(b, acc)
			} else if alEq(b, cur) {
				return alCons(a, acc)
			} else {
				return acc
			}
		}()
		return xalEqVlenNeighbors(alTail(pairs), cur, acc1)
	}
}

// Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var).
func xalVecSameLenP(va any, vb any, vt any) any {
	ra := xalVecKnownLenRange(va, vt)
	rb := xalVecKnownLenRange(vb, vt)
	if ((!(alTail(ra) == nil)) && (!(alTail(rb) == nil)) && (alTail(ra) == alTail(rb))) {
		return true
	} else {
		ba := xalVecBaseSym(va, vt)
		bb := xalVecBaseSym(vb, vt)
		if ((!(ba == nil)) &&
			(!(bb == nil)) &&
			(alEq(ba, bb) ||
				alTruthy(xalEqVlenReachLoop([]any{ba}, map[any]any{}, bb, xalVtGetListK(vt, 12))))) {
			return true
		} else {
			sa := xalVecExprLenSym(va, vt)
			sb := xalVecExprLenSym(vb, vt)
			return ((!(sa == nil)) && (!(sb == nil)) && alEq(sa, sb))
		}
	}
}

// Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable.
func xalVtBindI64vecInfoIn(vt any, sym any, valExpr any, evVt any, boundSet any) any {
	rg := xalVecKnownLenRange(valExpr, evVt)
	ml := alHead(rg)
	ex := alTail(rg)
	bs := xalVecBaseSym(valExpr, evVt)
	lsym := xalVecExprLenSym(valExpr, evVt)
	vt1 := func() any { if (ml > 0) { return xalVtMarkVlenMin(vt, sym, ml) }; return vt }()
	vt2 := func() any { if (!(ex == nil)) { return xalVtMarkVlenExact(vt1, sym, ex) }; return vt1 }()
	vt3 := func() any { if ((!(bs == nil)) && (!(alEq(bs, sym))) && ((boundSet == nil) || (!(alHas(boundSet, bs))))) { return xalVtMarkVlenAlias(vt2, sym, bs) }; return vt2 }()
	vt4 := func() any { if ((!(lsym == nil)) && (!(alEq(lsym, sym))) && ((boundSet == nil) || (!(alHas(boundSet, lsym))))) { return xalVtMarkVlenSym(vt3, sym, lsym) }; return vt3 }()
	vt5 := func() any {
		if (pairp(valExpr) &&
			alTruthy(xalProperListP(valExpr)) &&
			(xalProperListLen(valExpr) == 2) &&
			(!(xalVecLenOpMax(alHead(valExpr)) == nil))) {
			arg1 := nth(1, valExpr)
			varg := xalVecBaseSym(arg1, evVt)
			if ((!(varg == nil)) &&
				(!(alEq(varg, sym))) &&
				((boundSet == nil) ||
					((!(alHas(boundSet, varg))) && (!(symbolp(arg1) && alHas(boundSet, arg1)))))) {
				return xalVtMarkVlenSym(vt4, varg, sym)
			} else {
				return vt4
			}
		} else {
			return vt4
		}
	}()
	ib := xalExprIbound(valExpr, evVt)
	if ((bs == nil) && ((!(alHead(ib) == nil)) || (!(alTail(ib) == nil)))) {
		return xalVtRefineIbound(vt5, sym, alHead(ib), alTail(ib))
	} else {
		return vt5
	}
}

// Convenience wrapper propagating vector/interval facts for a single sequential binding.
func xalVtBindI64vecInfo(vt any, sym any, valExpr any, evVt any) any {
	return xalVtBindI64vecInfoIn(vt, sym, valExpr, evVt, nil)
}

