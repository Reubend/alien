// [Alien pure view (go) | 102 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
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
func alSliceHeadOpt[T any](xs []T) *T {
	if len(xs) == 0 { return nil }
	v := xs[0]
	return &v
}

// Byte-wise `<` on two strings, used to canonicalize symbol-union member lists so
// two spellings of one closed union produce the identical internal kind.
// local
func xalT12StrLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if (i >= na) {
		return (nb > na)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca < cb) {
			return true
		} else if (ca > cb) {
			return nil
		} else {
			return xalT12StrLtLoop(a, b, alWrap((i + 1)), na, nb)
		}
	}
}

// Total order on member names; `xal-t12-sort-strs` relies on it for a canonical kind.
// local
func xalT12StrLtP(a string, b string) bool {
	return xalT12StrLtLoop(a, b, 0, alLen(a), alLen(b))
}

// Inserts one name into an already sorted list, keeping the ascending order.
// local
func xalT12InsertStr(x string, xs []string, acc []string) []string {
	if (xs == nil) {
		return xalRevAppend(acc, []any{x})
	} else if alTruthy(xalT12StrLtP(x, alHead(xs))) {
		return xalRevAppend(acc, alCons(x, xs))
	} else {
		return xalT12InsertStr(x, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Insertion-sorts member names; unions are tiny, so the quadratic cost is irrelevant.
// local
func xalT12SortStrs(xs []string, acc []string) []string {
	if (xs == nil) {
		return acc
	} else {
		return xalT12SortStrs(alTail(xs), xalT12InsertStr(alHead(xs), acc, nil))
	}
}

// Reports the first name repeated in a sorted list, so a duplicate union arm is rejected
// instead of being silently de-duplicated.
// local
func xalT12SortedDup(xs []string) *string {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return nil
	} else if alEqual(alHead(xs), alHead(alTail(xs))) {
		return alSliceHeadOpt(xs)
	} else {
		return xalT12SortedDup(alTail(xs))
	}
}

// A singleton symbol literal names a REAL symbol: `'nil`, `'t` and an empty name are not types.
// local
func xalT12SymOkP(s any) bool {
	return (symbolp(s) && (!(s == nil)) && (!(alEq(s, true))) && (alLen(alStr(s)) > 0))
}

// Recognizes the reader form of `'x`, whatever the quoted datum turns out to be.
// local
func xalT12QuoteFormP(ty any) bool {
	return (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) == 2) &&
		alEq(alHead(ty), alSym("quote")))
}

// Interned name of a valid singleton symbol literal type, or nil when the quoted datum is
// not a real symbol (`'nil`, `'t`, `'(a b)`, `'"s"`, `'3` all yield nil).
func xalT12SymlitName(ty any) *string {
	if (alTruthy(xalT12QuoteFormP(ty)) && alTruthy(xalT12SymOkP(alHead(alTail(ty))))) {
		return alStr(alHead(alTail(ty)))
	} else {
		panic("non-exhaustive")
	}
}

// Collects member names of a union whose arms are ALL singleton symbol literals;
// nil as soon as one arm is an ordinary type, which marks the union as mixed, not closed.
// local
func xalT12UnionNames(xs any, acc []string) *[]string {
	if (xs == nil) {
		return reverse(acc)
	} else if (!pairp(xs)) {
		return nil
	} else {
		nm := xalT12SymlitName(alHead(xs))
		if (nm == nil) {
			return nil
		} else {
			return xalT12UnionNames(alTail(xs), alCons(nm, acc))
		}
	}
}

// Is this type expression an `(or ...)` head, under any accepted spelling?
// local
func xalT12OrHeadP(ty any) bool {
	return (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alEq(alHead(ty), true))) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "or"))
}

// Raw (unsorted, possibly duplicated) member names of a closed singleton symbol union,
// covering both the one-member spelling `'ok` and `(or 'get 'post)`.
// local
func xalT12RawSymset(ty any) *[]string {
	one := xalT12SymlitName(ty)
	if (!(one == nil)) {
		return []any{one}
	} else if alTruthy(xalT12OrHeadP(ty)) {
		return xalT12UnionNames(alTail(ty), nil)
	} else {
		return nil
	}
}

// Drops repeated names from an already sorted list, so the canonical kind really is duplicate
// free (the duplicate-preserving sort is what `xal-t12-symtype-error` needs to REPORT them).
// local
func xalT12DedupSorted(xs []string, acc []string) []string {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(acc) && alEqual(alHead(xs), alHead(acc))) {
		return xalT12DedupSorted(alTail(xs), acc)
	} else {
		return xalT12DedupSorted(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Cross-tool parity caps from the shared SPEC: at most 512 arms in a closed symbol union and at
// most 64 predicates in a refinement, so no tool can be driven past another's limit.
func xalT12MaxUnionArms() int64 {
	return 512
}

// Predicate-count cap of one refinement, shared with `alien-verify` and `alien-opt`.
func xalT12MaxPreds() int64 {
	return 64
}

// Canonical internal kind `(symset "a" "b" ...)` of a closed singleton symbol union, with
// members sorted and de-duplicated; nil for every other type expression (a mixed union
// included, since only a closed union drives `case` exhaustiveness).
func xalT12SymsetKind(ty any) any {
	raw := xalT12RawSymset(ty)
	if (raw == nil) {
		return nil
	} else {
		return alCons(alSym("symset"), xalT12DedupSorted(xalT12SortStrs(raw, nil), nil))
	}
}

// Does this internal kind descriptor carry a closed singleton symbol union?
func xalT12SymsetKindP(k any) bool {
	return (pairp(k) &&
		alTruthy(xalProperListP(k)) &&
		alEq(alHead(k), alSym("symset")) &&
		pairp(alTail(k)))
}

// Member name list of a `(symset ...)` kind.
func xalT12SymsetMembers(k any) []string {
	if alTruthy(xalT12SymsetKindP(k)) {
		return alTail(k)
	} else {
		panic("non-exhaustive")
	}
}

// Is `x` one of the member names? Membership drives both `case` reachability and subkinding.
func xalT12MemberP(x string, xs []string) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(x, alHead(xs)) {
		return true
	} else {
		return xalT12MemberP(x, alTail(xs))
	}
}

// Keeps a typed call site that passes a symbol literal (or a branch over several) to a
// closed-symbol-union position on the typed lane instead of dropping the caller to the AVal
// model. Every receiving position of a closed union carries its membership as a kernel-checked
// obligation (a parameter as `_h_reqN`, a return or a constructor field as a `_spec` conjunct),
// so a member argument is discharged and a non-member such as `'delete` is REFUTED by the Lean
// kernel rather than silently skipped. Membership is deliberately not pre-filtered here: the
// kernel, not this classifier, is what decides it.
func xalT12SymsetFlowOkP(actual any, expected any) bool {
	return (alTruthy(xalT12SymsetKindP(actual)) && alTruthy(xalT12SymsetKindP(expected)))
}

// Least upper bound of two closed-symbol-union kinds at a control-flow merge, so
// `(if c 'get 'post)` is kinded `(symset "get" "post")` rather than failing to join two
// one-member kinds; members stay sorted and de-duplicated to keep kinds comparable with `equal`.
func xalT12SymsetJoin(a any, b any) any {
	if (!(alTruthy(xalT12SymsetKindP(a)) && alTruthy(xalT12SymsetKindP(b)))) {
		return nil
	} else {
		return alCons(alSym("symset"), xalT12DedupSorted(
			xalT12SortStrs(xalAppendFast(xalT12SymsetMembers(a), xalT12SymsetMembers(b)), nil),
			nil,
		))
	}
}

// Rejects the malformed singleton-symbol spellings with a precise message; nil when the type
// expression is either a well-formed closed union or simply not a symbol-literal type at all.
func xalT12SymtypeError(ty any) *string {
	if (alTruthy(xalT12QuoteFormP(ty)) && (xalT12SymlitName(ty) == nil)) {
		return alCat("Type error: singleton symbol literal type must quote a real symbol, not ", formatSexp(alHead(alTail(ty))))
	} else if (alTruthy(xalT12OrHeadP(ty)) && (xalProperListLen(alTail(ty)) > xalT12MaxUnionArms())) {
		return alCat("Type error: singleton symbol union exceeds the ", alStr(xalT12MaxUnionArms()), " arm cap")
	} else if (!alTruthy(xalT12OrHeadP(ty))) {
		return nil
	} else if (alTruthy(xalT12UnionHasNestedOrP(alTail(ty))) && alTruthy(xalT12MentionsSymlitP(ty))) {
		return alCat("Type error: nested union ", formatSexp(ty), " may not carry singleton symbol literals; write one flat (or ...)")
	} else if (!(xalT12UnionDupError(ty) == nil)) {
		return xalT12UnionDupError(ty)
	} else {
		raw := xalT12RawSymset(ty)
		if (raw == nil) {
			return nil
		} else if (xalProperListLen(raw) == 1) {
			return alCat("Type error: one-arm singleton symbol union ", formatSexp(ty), " is not a union; write ", formatSexp(alHead(alTail(ty))))
		} else {
			dup := xalT12SortedDup(xalT12SortStrs(raw, nil))
			if (dup == nil) {
				return nil
			} else {
				return alCat("Type error: duplicate member '", dup, " in singleton symbol union ", formatSexp(ty))
			}
		}
	}
}

// Message naming a symbol-literal arm repeated in a union, whether or not the union is closed.
// local
func xalT12UnionDupError(ty any) *string {
	dup := xalT12SortedDup(xalT12SortStrs(xalT12UnionSymlits(alTail(ty), nil), nil))
	if (dup == nil) {
		return nil
	} else {
		return alCat("Type error: duplicate member '", dup, " in singleton symbol union ", formatSexp(ty))
	}
}

// Member names of the singleton symbol arms of a union, ordinary type arms skipped.  A duplicate
// among them is rejected whether or not the union is closed.
// local
func xalT12UnionSymlits(xs any, acc []string) []string {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		nm := xalT12SymlitName(alHead(xs))
		return xalT12UnionSymlits(
			alTail(xs),
			func() any { if (nm == nil) { return acc }; return alCons(nm, acc) }(),
		)
	}
}

// Is one of this union's arms itself an `(or ...)`?  A nested union carrying symbol literals is
// rejected rather than flattened, so both tools read one flat member list.
// local
func xalT12UnionHasNestedOrP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT12OrHeadP(alHead(xs))) {
		return true
	} else {
		return xalT12UnionHasNestedOrP(alTail(xs))
	}
}

// Does a type expression mention a singleton symbol literal anywhere?
// local
func xalT12MentionsSymlitP(ty any) bool {
	if (!(xalT12SymlitName(ty) == nil)) {
		return true
	} else if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else {
		return xalT12MentionsSymlitList(alTail(ty))
	}
}

// Scans a type-argument list for a singleton symbol literal.
// local
func xalT12MentionsSymlitList(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT12MentionsSymlitP(alHead(xs))) {
		return true
	} else {
		return xalT12MentionsSymlitList(alTail(xs))
	}
}

// Does any nested position of a type expression hold a quoted symbol? A singleton symbol type
// is only valid in parameter, return, field and alias-target position, so a nested one is rejected.
func xalT12NestedSymlitP(ty any, topP bool) bool {
	if alTruthy(xalT12QuoteFormP(ty)) {
		return (!alTruthy(topP))
	} else if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else if (alTruthy(topP) && alTruthy(xalT12OrHeadP(ty))) {
		return xalT12NestedSymlitTopList(alTail(ty))
	} else {
		return xalT12NestedSymlitList(alTail(ty))
	}
}

// Applies the nested-position test to union arms, which inherit the union's own position.
func xalT12NestedSymlitTopList(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT12NestedSymlitP(alHead(xs), true)) {
		return true
	} else {
		return xalT12NestedSymlitTopList(alTail(xs))
	}
}

// Scans a type-argument list for a quoted symbol in a position nothing can discharge.
func xalT12NestedSymlitList(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT12NestedSymlitP(alHead(xs), nil)) {
		return true
	} else {
		return xalT12NestedSymlitList(alTail(xs))
	}
}

// A binder must be a real symbol that is not a builtin type name.  It deliberately does NOT have
// to differ from a declared type name: Alien folds symbol case, so `(type P (i64 p ...))` reads as
// `(type p (i64 p ...))`, and there the binder SHADOWS the alias inside the predicate.  The base is
// constrained separately by `xal-t12-atomic-base-p`, so nothing is confused by allowing this.
// local
func xalT12BinderOkP(b any, tmap any) bool {
	return (symbolp(b) &&
		(!(b == nil)) &&
		(!(alEq(b, true))) &&
		(!(alEq(b, alSym("_")))) &&
		(alLen(alStr(b)) > 0) &&
		(!alTruthy(xalKnownTypeSymP(b))) &&
		(true || (tmap == nil)))
}

// Binder hygiene: a refinement binder may not shadow a declared type, struct, ADT or variant name,
// nor a builtin operation.  The alias's OWN name is the one exemption, because Alien folds symbol
// case and module flattening qualifies a binder and its alias to the same symbol, so
// `(type P (i64 p (>= p 1)))` is a legitimate shadow of the alias inside its own predicate.
func xalT12BinderHygieneError(b any, blocked map[any]bool, self any) *string {
	if ((!(self == nil)) && alEq(b, self)) {
		return nil
	} else if alHas(blocked, b) {
		return alCat("Type error: refinement binder ", alStr(b), " shadows a declared type, struct, ADT or variant name")
	} else if (alTruthy(xalPureBuiltinP(b)) || alTruthy(xalImpureOpP(b))) {
		return alCat("Type error: refinement binder ", alStr(b), " shadows the builtin operation ", alStr(b))
	} else {
		return nil
	}
}

// Reports a refinement that declares more predicates than the shared cross-tool cap allows.
func xalT12PredCapError(ty any) *string {
	if (xalProperListLen(alTail(alTail(ty))) <= xalT12MaxPreds()) {
		return nil
	} else {
		return alCat("Type error: refinement ", formatSexp(alHead(ty)), " exceeds the ", alStr(xalT12MaxPreds()), " predicate cap")
	}
}

// A refinement base must name an ATOMIC type: a builtin scalar, or a declared 0-arity user type or
// refinement alias.  Container and length-indexed heads are excluded, so `(i64-vec N)` and
// `(map a (> a 1))` keep their ordinary readings instead of being parsed as refinements.
// local
func xalT12AtomicBaseP(b any, tmap any) bool {
	if (!(symbolp(b) && (!(b == nil)) && (!(alEq(b, true))))) {
		return nil
	} else {
		s := stringDowncase(alStr(b))
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "integer") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			((!alTruthy(xalKnownTypeSymP(b))) &&
				(!(tmap == nil)) &&
				alHas(tmap, b) &&
				alTruthy(xalTmapEntryIsZeroP(alGet(tmap, b)))))
	}
}

// Recognizes the GRAMMAR-LOCKed refinement shape: a proper list of length >= 3 whose head is a
// symbol naming a base type, whose second element is a fresh binder and whose remaining
// elements are all pairs (pure boolean contract expressions over the binder).
func xalT12RefineFormP(ty any, tmap any) bool {
	return (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) >= 3) &&
		alTruthy(xalT12AtomicBaseP(alHead(ty), tmap)) &&
		alTruthy(xalT12BinderOkP(alHead(alTail(ty)), tmap)) &&
		alTruthy(xalT12AllPairsP(alTail(alTail(ty)))))
}

// Every predicate of a refinement must be a compound form; a bare symbol or literal is not one.
func xalT12AllPairsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!pairp(alHead(xs))) {
		return nil
	} else {
		return xalT12AllPairsP(alTail(xs))
	}
}

// Flags the length-2 spelling `(i64 p)`, which carries no predicate and is therefore rejected
// rather than silently treated as an ordinary alias with a stray binder.
func xalT12RefineZeroPredP(ty any, tmap any) bool {
	return (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) == 2) &&
		alTruthy(xalT12AtomicBaseP(alHead(ty), tmap)) &&
		alTruthy(xalT12BinderOkP(alHead(alTail(ty)), tmap)))
}

// Collects every symbol occurring anywhere in a form, used to build the parameter and
// lexically-bound name sets the pass compares against.
func xalT12SymsLoop(work []any, acc map[any]bool) map[any]bool {
	if (work == nil) {
		return acc
	} else {
		e := alHead(work)
		rem := alTail(work)
		if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true)))) {
			return xalT12SymsLoop(rem, alPut(acc, e, true))
		} else if pairp(e) {
			return xalT12SymsLoop(alCons(alHead(e), alCons(alTail(e), rem)), acc)
		} else {
			return xalT12SymsLoop(rem, acc)
		}
	}
}

// Is every value position of a refinement predicate the binder, a literal or a name a predicate `let` binds
// (Wave-T21 Section 5.5; such names are renamed fresh before substitution)? Any other name is REJECTED:
// substituting the subject for the binder would capture it and yield a vacuous hypothesis such as `x < x`.
func xalT12PredClosedP(e any, binder any) bool {
	return xalT21PredClosedP(e, binder)
}

// Applies the closed-predicate test across an argument or predicate list.
func xalT12PredClosedList(xs any, binder any) bool {
	if (!pairp(xs)) {
		return true
	} else if alTruthy(xalT12PredClosedP(alHead(xs), binder)) {
		return xalT12PredClosedList(alTail(xs), binder)
	} else {
		return nil
	}
}

// Reports the refinement whose predicates are not closed over their own binder, naming the
// offending type so the author can see which predicate leaks a free name.
func xalT12RefineOpenError(ty any) *string {
	if alTruthy(xalT12PredClosedList(alTail(alTail(ty)), alHead(alTail(ty)))) {
		return nil
	} else {
		return alCat("Type error: refinement predicate in ", formatSexp(ty), " mentions a name other than its ", "binder ", alStr(alHead(alTail(ty))), "; a refinement predicate must be closed over its binder")
	}
}

// Rewrites every occurrence of the refinement binder to the concrete subject expression.
// Quoted data is rewritten too only when it is not a `quote` form, so `'p` keeps its meaning.
func xalT12Subst(e any, from any, to_2 any) any {
	if alEq(e, from) {
		return to_2
	} else if alTruthy(xalT12QuoteFormP(e)) {
		return e
	} else if pairp(e) {
		return alCons(xalT12Subst(alHead(e), from, to_2), xalT12Subst(alTail(e), from, to_2))
	} else {
		return e
	}
}

// Substitutes the binder across a whole predicate list.
func xalT12SubstList(xs any, from any, to_2 any, acc []any) []any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xalT12SubstList(alTail(xs), from, to_2, alCons(xalT12Subst(alHead(xs), from, to_2), acc))
	}
}

// Folds a predicate list into one contract expression: a single predicate stays as written and
// several become the implicit conjunction the grammar lock prescribes.
func xalT12Conj(preds any) any {
	if (!pairp(preds)) {
		return nil
	} else if (alTail(preds) == nil) {
		return alHead(preds)
	} else {
		return alCons(alSym("and"), preds)
	}
}

// The six Wave-T9B length-indexed families and nothing else: `(vec T N)` plus the five packed
// lanes.  Returns the canonical family name for a type head, or nil.
func xalT12VecFamily(hd any) *string {
	if (!symbolp(hd)) {
		return nil
	} else {
		s := xalUnbangTypeStr(hd)
		if (alEqual(s, "vec") || alEqual(s, "vector")) {
			return "vec"
		} else if alEqual(s, "i64-vec") {
			return "i64-vec"
		} else if alEqual(s, "i32-vec") {
			return "i32-vec"
		} else if alEqual(s, "u8-vec") {
			return "u8-vec"
		} else if alEqual(s, "f32-vec") {
			return "f32-vec"
		} else if alEqual(s, "f64-vec") {
			return "f64-vec"
		} else {
			return nil
		}
	}
}

// Length operator the verifier MODELS for a family; nil for the two float lanes, whose length
// is unmodelled and therefore contributes neither an assumption nor an obligation.
func xalT12FamilyLenop(fam string) *AlSym {
	if alEqual(fam, "vec") {
		return alSym("vec-len")
	} else if alEqual(fam, "i64-vec") {
		return alSym("i64-vec-len")
	} else if alEqual(fam, "i32-vec") {
		return alSym("i32-vec-len")
	} else if alEqual(fam, "u8-vec") {
		return alSym("u8-vec-len")
	} else {
		return nil
	}
}

// Index position of the length slot for a family: `(vec T N)` carries it second, the packed
// lanes first.  Returns -1 when the arity does not match a length-indexed spelling.
// local
func xalT12LenSlot(fam string, nargs int64) int64 {
	if (alEqual(fam, "vec") && (nargs == 2)) {
		return 1
	} else if ((!(alEqual(fam, "vec"))) && (nargs == 1)) {
		return 0
	} else {
		return -1
	}
}

// Splits a top-level length-indexed vector type into `(family . length-expression)`, or nil when
// the type is not one of the six families applied with a length slot.
func xalT12VecTypeParts(ty any) any {
	if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)))) {
		return nil
	} else {
		fam := xalT12VecFamily(alHead(ty))
		args := alTail(ty)
		n := xalProperListLen(args)
		if (fam == nil) {
			return nil
		} else {
			slot := xalT12LenSlot(fam, n)
			if (slot < 0) {
				return nil
			} else {
				return alCons(fam, nth(slot, args))
			}
		}
	}
}

// Length variable carried at the top level of a type, when that symbol is bound by the enclosing
// generic header.  A literal length, an unbound symbol and a non-vector type all yield nil.
func xalT12TypeLenvar(ty any, tparams any) *AlSym {
	parts := xalT12VecTypeParts(ty)
	if (parts == nil) {
		return nil
	} else {
		lv := alTail(parts)
		if (symbolp(lv) && (!(lv == nil)) && (!(alEq(lv, true))) && (!(member(lv, tparams) == nil))) {
			return lv
		} else {
			panic("non-exhaustive")
		}
	}
}

// A length slot holding a symbol the enclosing header does NOT bind is a free length variable and
// must be rejected fail closed rather than read as an element type or ignored.
func xalT12FreeLenvar(ty any, tparams any) *AlSym {
	parts := xalT12VecTypeParts(ty)
	if (parts == nil) {
		return nil
	} else {
		lv := alTail(parts)
		if (symbolp(lv) &&
			(!(lv == nil)) &&
			(!(alEq(lv, true))) &&
			(!(alEq(lv, alSym("_")))) &&
			(member(lv, tparams) == nil) &&
			(xalVecLenLitP(lv) == nil)) {
			return lv
		} else {
			panic("non-exhaustive")
		}
	}
}

// Type arguments of a length-indexed type with its LENGTH slot removed, so a length variable can
// be looked for in every other position of the same type.
// local
func xalT12VecNonlenArgs(ty any, idx int64, slot int64, acc []any) []any {
	if (!pairp(ty)) {
		return reverse(acc)
	} else {
		return xalT12VecNonlenArgs(
			alTail(ty),
			alWrap((idx + 1)),
			slot,
			func() any { if (idx == slot) { return acc }; return alCons(alHead(ty), acc) }(),
		)
	}
}

// Does a type mention `lv` anywhere OTHER than in its own top-level length slot?  A header
// parameter is either a length variable or an element type variable, never both, so any such
// mention is a clash and is rejected fail closed.
func xalT12TyNonlenMentionsP(ty any, lv any) bool {
	if alEq(ty, lv) {
		return true
	} else if (!pairp(ty)) {
		return nil
	} else if (!alTruthy(xalProperListP(ty))) {
		return nil
	} else {
		parts := xalT12VecTypeParts(ty)
		if (parts == nil) {
			return xalT12TyNonlenList(alTail(ty), lv)
		} else {
			return xalT12TyNonlenList(xalT12VecNonlenArgs(alTail(ty), 0, xalT12LenSlotOf(ty), nil), lv)
		}
	}
}

// Scans a type-argument list for a non-length mention of a length variable.
func xalT12TyNonlenList(xs any, lv any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xalT12TyNonlenMentionsP(alHead(xs), lv)) {
		return true
	} else {
		return xalT12TyNonlenList(alTail(xs), lv)
	}
}

// Argument index of the length slot of a length-indexed type (`-1` when it has none).
func xalT12LenSlotOf(ty any) int64 {
	if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)))) {
		return -1
	} else {
		fam := xalT12VecFamily(alHead(ty))
		if (fam == nil) {
			return -1
		} else {
			return xalT12LenSlot(fam, xalProperListLen(alTail(ty)))
		}
	}
}

// Builds the modelled length term `(<lenop> subject)` for a length-indexed type, or nil on an
// unmodelled float lane.
func xalT12LenTerm(ty any, subject any) any {
	parts := xalT12VecTypeParts(ty)
	if (parts == nil) {
		return nil
	} else {
		op := xalT12FamilyLenop(alHead(parts))
		if (op == nil) {
			return nil
		} else {
			return []any{op, subject}
		}
	}
}

// Could this length slot hold a symbolic length variable? Used where the enclosing header is not
// available; the signature audit still rejects a symbol the header does not bind.
func xalT12LenSymP(n any) bool {
	return (symbolp(n) &&
		(!(n == nil)) &&
		(!(alEq(n, true))) &&
		(!(alEq(n, alSym("_")))) &&
		(!alTruthy(xalKnownTypeSymP(n))))
}

// Accepts a length slot that is either a literal within the existing cap or a symbol the type
// environment binds as a 0-arity parameter, so a genuinely free symbol stays rejected.
func xalT12VlenSlotOkP(n any, tmap any) bool {
	return ((!(xalVecLenLitP(n) == nil)) ||
		(alTruthy(xalT12LenSymP(n)) &&
			(!(tmap == nil)) &&
			alHas(tmap, n) &&
			alTruthy(xalTmapEntryIsZeroP(alGet(tmap, n)))) ||
		alTruthy(xalT21cLinSlotOkP(n, tmap)))
}

// Is this internal kind a symbol-valued one? Both plain `sym` and a closed `(symset ...)` are
// `AVal` in Lean, so equality between them is ordinary AVal equality.
func xalT12SymishP(k any) bool {
	return (alEq(k, alSym("sym")) || alTruthy(xalT12SymsetKindP(k)))
}

// Are two operand kinds admissible for `eq` / `equal` as symbol values? `AVal` has decidable
// equality in the prelude and the runtime compares interned symbols by value, so the model agrees.
func xalT12SymCmpOkP(a any, b any) bool {
	return (alTruthy(xalT12SymishP(a)) && alTruthy(xalT12SymishP(b)))
}

// Every bare-symbol key of one `case` arm, or nil when the arm carries a key the closed-union
// translation cannot turn into an `AVal.sym` test.
// local
func xalT12ArmKeyNames(ks any, acc []string) *[]string {
	if (!pairp(ks)) {
		return reverse(acc)
	} else if alTruthy(xalT12SymOkP(alHead(ks))) {
		return xalT12ArmKeyNames(alTail(ks), alCons(alStr(alHead(ks)), acc))
	} else {
		return nil
	}
}

// Accumulates the member names an arm list covers; nil as soon as an arm is a catch-all or carries
// a key that is not a bare symbol, since neither case needs the last-arm rewrite.
// local
func xalT12CoverLoop(cls any, acc map[string]bool) *map[string]bool {
	if (!pairp(cls)) {
		return acc
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && pairp(alTail(cl)))) {
			return nil
		} else if (alEq(alHead(cl), true) || alEq(alHead(cl), alSym("else"))) {
			return nil
		} else {
			keys := alHead(cl)
			nms := xalT12ArmKeyNames(
				func() any { if (pairp(keys) && alTruthy(xalProperListP(keys))) { return keys }; return []any{keys} }(),
				nil,
			)
			if (nms == nil) {
				return nil
			} else {
				return xalT12CoverLoop(alTail(cls), xalT12PutNames(nms, acc))
			}
		}
	}
}

// Adds a list of covered member names to the coverage set.
// local
func xalT12PutNames(nms []string, acc map[string]bool) map[string]bool {
	if (nms == nil) {
		return acc
	} else {
		return xalT12PutNames(alTail(nms), alPut(acc, alHead(nms), true))
	}
}

// Is every member of the closed union covered by the accumulated arm keys?
// local
func xalT12CoversAllP(members []string, seen map[string]bool) bool {
	if (members == nil) {
		return true
	} else if alHas(seen, alHead(members)) {
		return xalT12CoversAllP(alTail(members), seen)
	} else {
		return nil
	}
}

// Replaces the key list of the final clause with `else`.
// local
func xalT12LastAsElse(cls any, acc []any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else if (alTail(cls) == nil) {
		return xalRevAppend(acc, []any{alCons(alSym("else"), alTail(alHead(cls)))})
	} else {
		return xalT12LastAsElse(alTail(cls), alCons(alHead(cls), acc))
	}
}

// Drops one member name from a sorted singleton-symbol member list, used by false-branch `(eq x 's)` narrowing.
func xalT12DropMember(nm string, xs []string, acc []string) []string {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), nm) {
		return xalT12DropMember(nm, alTail(xs), acc)
	} else {
		return xalT12DropMember(nm, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Narrows a `(symset ...)` or `sym` variable in `vt` under an `(eq x 's)` / `(equal 's x)` test and polarity.
func xalT12VtNarrowSymEq(a any, b any, truth bool, vt map[any]any) map[any]any {
	an := xalT12SymlitName(a)
	bn := xalT12SymlitName(b)
	v := func() any {
		if (symbolp(a) && (!(bn == nil))) {
			return a
		} else if (symbolp(b) && (!(an == nil))) {
			return b
		} else {
			return nil
		}
	}()
	nm := func() any { if (an == nil) { return bn }; return an }()
	if ((v == nil) || (nm == nil) || (!(alHas(vt, v)))) {
		return vt
	} else {
		k := alGet(vt, v)
		if alTruthy(xalT12SymsetKindP(k)) {
			ms := xalT12SymsetMembers(k)
			if alTruthy(truth) {
				if alTruthy(xalT12MemberP(nm, ms)) {
					return alNarrow[map[any]any](alPut(vt, v, []any{alSym("symset"), nm}))
				} else {
					return vt
				}
			} else {
				rest := xalT12DropMember(nm, ms, nil)
				if (rest == nil) {
					return vt
				} else {
					return alNarrow[map[any]any](alPut(vt, v, alCons(alSym("symset"), rest)))
				}
			}
		} else if (alTruthy(truth) && alEq(k, alSym("sym"))) {
			return alNarrow[map[any]any](alPut(vt, v, []any{alSym("symset"), nm}))
		} else {
			return vt
		}
	}
}

// Turns the LAST arm of a `case` that is exhaustive over a closed singleton symbol union into the
// final `else` branch.  Sound only because the audit pass statically enforces exhaustiveness and
// the entry membership disjunction is a hypothesis on every theorem about the definition; the
// clause list is returned unchanged whenever either condition is not met, which fails closed.
func xalT12CaseExhaustiveElse(clauses any, sk any) any {
	if (!alTruthy(xalT12SymsetKindP(sk))) {
		return clauses
	} else {
		seen := xalT12CoverLoop(clauses, map[any]any{})
		if ((!(seen == nil)) && alTruthy(xalT12CoversAllP(xalT12SymsetMembers(sk), seen))) {
			return xalT12LastAsElse(clauses, nil)
		} else {
			return clauses
		}
	}
}

// Private type node; the raw-source reserved-name check excludes it before desugaring.
func xalT14RefType(base any, binder AlSym, preds []any) any {
	return alCons(alSym("__xat_match_field"), alCons(base, alCons(binder, preds)))
}

// Recognizes proof-carrying type nodes produced by field and ADT argument lowering.
func xalT14RefTypeP(ty any) bool {
	return (pairp(ty) && alEq(alHead(ty), alSym("__xat_match_field")))
}

// Turns a closed union in a stored ADT position into a representation with a membership proof.
func xalT14StoreSymset(ty any) any {
	k := xalT12SymsetKind(ty)
	b := alSym("__xal_t12_fv")
	if (k == nil) {
		return ty
	} else {
		return xalT14RefType(ty, b, []any{xalT14MemberProp(xalT12SymsetMembers(k), b, nil)})
	}
}

// Builds the membership predicate in the existing contract expression language.
// local
func xalT14MemberProp(members []string, binder AlSym, acc []any) any {
	if (members == nil) {
		if (alTail(acc) == nil) {
			return alHead(acc)
		} else {
			return alCons(alSym("or"), reverse(acc))
		}
	} else {
		return xalT14MemberProp(
			alTail(members),
			binder,
			alCons([]any{alSym("eq"), binder, []any{alSym("quote"), xalSymPerm(alHead(members))}}, acc),
		)
	}
}

// Identifies a Lean subtype kind, distinct from the kind of its underlying Alien value.
func xalT14RefKindP(k any) bool {
	return (pairp(k) && alEq(alHead(k), alSym("t14-ref")))
}

// Builds a subtype using the same kernel-level predicate as the ordinary requires emitter.
func xalT14RefKind(ty any, tpEnv any, smap any, dmap any) any {
	base := xalTypeKindIn(alHead(alTail(ty)), tpEnv, smap, dmap, nil)
	binder := alHead(alTail(alTail(ty)))
	vt := func() any {
		if (alEq(base, alSym("int")) ||
			alEq(base, alSym("str")) ||
			alTruthy(xalT12SymishP(base)) ||
			alTruthy(xalT21aNtKindP(base, smap))) {
			return alPut(map[any]any{}, binder, base)
		} else {
			return nil
		}
	}()
	pred := func() any {
		if (vt == nil) {
			return nil
		} else {
			return xalContractProp(
				xalT12Conj(alTail(alTail(alTail(ty)))),
				vt,
				map[any]any{},
				xalT21aRefTenv(base, smap, dmap),
			)
		}
	}()
	if (pred == nil) {
		return nil
	} else {
		return []any{alSym("t14-ref"), base, alCat("(fun ", xalLeanVar(binder), " => ", pred, ")")}
	}
}

// Packages a constructor argument only after Lean proves the stored predicate at that value.
func xalT14Pack(rk any, term string) string {
	if alTruthy(xalT14RefKindP(rk)) {
		return alCat("(⟨", term, ", by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega)⟩ : ", xalKindLeanType(rk), ")")
	} else {
		return term
	}
}

// Unwraps stored values at source value positions, leaving compound type arguments intact.
func xalT14ValueKind(k any) any {
	if alTruthy(xalT14RefKindP(k)) {
		return alHead(alTail(k))
	} else {
		return k
	}
}

// Resolves a refined pattern into its value and an actual proof bound by the Lean subtype constructor.
func xalT14Subpat(p any, fk any, vt any, tenv any) struct{ Head bool; Tail any } {
	if (!alTruthy(xalT14RefKindP(fk))) {
		return xalTypedMatchPat(p, xalUtdKind(fk), vt, tenv, nil, nil)
	} else if alEq(p, alSym("_")) {
		return struct{ Head bool; Tail any }{Head: true, Tail: []any{"_", vt}}
	} else if (symbolp(p) &&
		(!(p == nil)) &&
		(!(alEq(p, true))) &&
		(!(alTruthy(xalT14NullaryCtorP(p, tenv))))) {
		pstr := xalLeanVar(p)
		return struct{ Head bool; Tail any }{Head: true, Tail: []any{alCat("⟨", pstr, ", _h_t14", pstr, "⟩"), xalVtPutVar(vt, p, xalT14ValueKind(fk))}}
	} else {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	}
}

// A nullary constructor name is a literal pattern, not a refined scalar binder.
// local
func xalT14NullaryCtorP(p AlSym, tenv any) bool {
	vmap := xalTenvVmap(tenv)
	v := func() any { if (vmap == nil) { return nil }; return alGet(vmap, p) }()
	return ((!(v == nil)) && (alAt(v, 2) == nil))
}

// Indexes already flattened ADT names to distinguish stored type args from ordinary containers.
func xalT14DataNames(forms any, acc map[any]bool) map[any]bool {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		h := func() any { if (pairp(f) && alEq(alHead(f), alSym("data")) && pairp(alTail(f))) { return xalParseTypeHeader(alHead(alTail(f))) }; return nil }()
		return xalT14DataNames(
			alTail(forms),
			func() any { if (h == nil) { return acc }; return alPut(acc, alAt(h, 0), true) }(),
		)
	}
}

// Only a resolved application of a declared ADT may turn a union type argument into stored evidence.
func xalT14StoreAdtArgs(head AlSym, args []any, amap any) []any {
	names := func() any { if (amap == nil) { return nil }; return alGet(amap, 0) }()
	if ((!(names == nil)) && alHas(names, head)) {
		return xalListMap(
			func(ty any) any {
				return xalT14StoreSymset(ty)
			},
			args,
		)
	} else {
		return args
	}
}

// Collects variant field types for the typed-only signature check.
// local
func xalT14FieldTypes(vs []any, work []any) []any {
	if (vs == nil) {
		return work
	} else {
		return xalT14FieldTypes(alTail(vs), xalRevAppend(alAt(alHead(vs), 2), work))
	}
}

// Finds a stored proof in a type or any of its declared fields, following recursive types once.
// local
func xalT14TypeProofP(work []any, seen map[any]bool, tenv any) bool {
	if (work == nil) {
		return nil
	} else {
		ty := alHead(work)
		rem := alTail(work)
		name := func() any { if pairp(ty) { return alHead(ty) }; return ty }()
		args := func() any { if (pairp(ty) && alTruthy(xalProperListP(ty))) { return alTail(ty) }; return nil }()
		if alTruthy(xalT14RefTypeP(ty)) {
			return true
		} else if ((!symbolp(name)) || (name == nil) || alEq(name, true) || alHas(seen, name)) {
			return xalT14TypeProofP(xalRevAppend(args, rem), seen, tenv)
		} else {
			s := alGet(xalTenvSmap(tenv), name)
			d := alGet(xalTenvDmap(tenv), name)
			fs := func() any {
				if (!(d == nil)) {
					return xalT14FieldTypes(alAt(d, 1), rem)
				} else if (!(s == nil)) {
					return xalRevAppend(alAt(s, 2), rem)
				} else {
					return rem
				}
			}()
			visited := func() any { if ((!(d == nil)) || (!(s == nil))) { return alPut(seen, name, true) }; return seen }()
			return xalT14TypeProofP(xalRevAppend(args, fs), visited, tenv)
		}
	}
}

// Proof-backed types cannot be consumed or produced through the untyped AVal companion.
func xalT14SignatureProofP(d any, tenv any) bool {
	return xalT14TypeProofP(alCons(alAt(d, 4), alAt(d, 3)), map[any]any{}, tenv)
}

// True when a declared field type stores a proof anywhere, including inside generic type arguments.
// local
func xalT14FtypesProofP(ftypes any) bool {
	return xalHasSymLoop([]any{ftypes}, alSym("__xat_match_field"))
}

// Adds each constructor, struct maker or struct updater whose stored fields carry a proof.
// local
func xalT14CtorLoop(ks []any, m any, acc map[any]bool) map[any]bool {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(m, alHead(ks))
		hit := func() any {
			if (!vecp(e)) {
				return nil
			} else if ((alLen(e) >= 4) && symbolp(alAt(e, 0)) && (!(alAt(e, 0) == nil))) {
				if alEq(alAt(e, 0), alSym("make")) {
					return xalT14FtypesProofP(alAt(e, 3))
				} else if alEq(alAt(e, 0), alSym("set")) {
					return xalT14FtypesProofP(alAt(e, 3))
				} else if alEq(alAt(e, 0), alSym("get")) {
					return nil
				} else {
					return xalT14FtypesProofP(alAt(e, 3))
				}
			} else {
				return nil
			}
		}()
		return xalT14CtorLoop(
			alTail(ks),
			m,
			func() any { if alTruthy(hit) { return alPut(acc, alHead(ks), true) }; return acc }(),
		)
	}
}

// Names whose untyped use could build a value with a stored field invariant that no proof checked: constructors,
// makers and updaters with proof-carrying fields, and every constructor of a generic ADT that some signature or
// field instantiates with a proof-carrying type argument (`(Good (- 0 5))` for a `(Result Port str)` consumer).
func xalT14ProofCtorNames(tenv any, defuns []any) map[any]bool {
	vmap := xalTenvVmap(tenv)
	sop := xalTenvSop(tenv)
	a1 := func() any { if (vmap == nil) { return map[any]any{} }; return xalT14CtorLoop(mapKeys(vmap), vmap, map[any]any{}) }()
	a2 := func() any { if (sop == nil) { return a1 }; return xalT14CtorLoop(mapKeys(sop), sop, a1) }()
	gen := xalT14ProofGenericAdts(xalT14SigAndFieldTypes(defuns, vmap, sop), tenv, map[any]any{})
	if ((vmap == nil) || (alLen(gen) == 0)) {
		return a2
	} else {
		return xalT14GenericCtors(mapKeys(vmap), vmap, gen, a2)
	}
}

// Every declared parameter and return type, constructor field type and struct-op field type of the program.
// local
func xalT14SigAndFieldTypes(defuns []any, vmap any, sop any) []any {
	a0 := xalT14DefunTypes(defuns, nil)
	return xalT14EntryTypes(
		func() any { if (sop == nil) { return nil }; return mapKeys(sop) }(),
		sop,
		xalT14EntryTypes(
			func() any { if (vmap == nil) { return nil }; return mapKeys(vmap) }(),
			vmap,
			a0,
		),
	)
}

// Signature types of each function record.
// local
func xalT14DefunTypes(defuns []any, acc []any) []any {
	if (defuns == nil) {
		return acc
	} else {
		return xalT14DefunTypes(
			alTail(defuns),
			alCons(alAt(alHead(defuns), 4), alCons(alAt(alHead(defuns), 3), acc)),
		)
	}
}

// Field types of each constructor or struct-op table entry.
// local
func xalT14EntryTypes(ks []any, m any, acc []any) []any {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(m, alHead(ks))
		return xalT14EntryTypes(
			alTail(ks),
			m,
			func() any { if (vecp(e) && (alLen(e) >= 4)) { return alCons(alAt(e, 3), acc) }; return acc }(),
		)
	}
}

// Generic ADT names applied anywhere in the type worklist to an argument that stores a proof.
// local
func xalT14ProofGenericAdts(stk []any, tenv any, acc map[any]bool) map[any]bool {
	if (stk == nil) {
		return acc
	} else {
		ty := alHead(stk)
		if (!pairp(ty)) {
			return xalT14ProofGenericAdts(alTail(stk), tenv, acc)
		} else if (symbolp(alHead(ty)) &&
			(!(alHead(ty) == nil)) &&
			(!(alGet(xalTenvDmap(tenv), alHead(ty)) == nil)) &&
			alTruthy(xalProperListP(ty)) &&
			alTruthy(xalHasSymLoop([]any{alTail(ty)}, alSym("__xat_match_field")))) {
			return xalT14ProofGenericAdts(xalRevAppend(ty, alTail(stk)), tenv, alPut(acc, alHead(ty), true))
		} else {
			return xalT14ProofGenericAdts(alCons(alHead(ty), alCons(alTail(ty), alTail(stk))), tenv, acc)
		}
	}
}

// Adds every constructor of a flagged generic ADT.
// local
func xalT14GenericCtors(ks []any, vmap any, gen map[any]bool, acc map[any]bool) map[any]bool {
	if (ks == nil) {
		return acc
	} else {
		e := alGet(vmap, alHead(ks))
		return xalT14GenericCtors(
			alTail(ks),
			vmap,
			gen,
			func() any { if (vecp(e) && alHas(gen, alAt(e, 0))) { return alPut(acc, alHead(ks), true) }; return acc }(),
		)
	}
}

// Functions whose signature carries a stored proof, so every caller must supply checked values.
// local
func xalT14ProofFnNames(defuns []any, tenv any, acc map[any]bool) map[any]bool {
	if (defuns == nil) {
		return acc
	} else {
		return xalT14ProofFnNames(
			alTail(defuns),
			tenv,
			func() any { if alTruthy(xalT14SignatureProofP(alHead(defuns), tenv)) { return alPut(acc, alAt(alHead(defuns), 0), true) }; return acc }(),
		)
	}
}

// Merges the second name set into the first.
func xalT14UnionNames(a map[any]bool, b map[any]bool) map[any]bool {
	return xalT14UnionLoop(mapKeys(b), a)
}

// Folds a key list into a name set.
// local
func xalT14UnionLoop(ks []any, acc map[any]bool) map[any]bool {
	if (ks == nil) {
		return acc
	} else {
		return xalT14UnionLoop(alTail(ks), alPut(acc, alHead(ks), true))
	}
}

// Bodies the Lean model never extracts: top-level expressions and effectful functions.
// local
func xalT14Unextracted(parsed []any, topOther []any, acc []any) []any {
	if (parsed == nil) {
		return xalT14DropTypes(topOther, acc)
	} else {
		it := alHead(parsed)
		return xalT14Unextracted(
			alTail(parsed),
			topOther,
			func() any { if (alEq(alAt(it, 0), alSym("defun")) && alEq(alAt(alAt(it, 2), 9), alSym("effect"))) { return alCons(alAt(alAt(it, 2), 2), acc) }; return acc }(),
		)
	}
}

// Appends the top-level expressions to the worklist, skipping alias declarations, which name no values.
// local
func xalT14DropTypes(fs []any, acc []any) []any {
	if (fs == nil) {
		return acc
	} else if (pairp(alHead(fs)) && alTruthy(xalnTagP(alHead(fs), alSym("type")))) {
		return xalT14DropTypes(alTail(fs), acc)
	} else {
		return xalT14DropTypes(alTail(fs), alCons(alHead(fs), acc))
	}
}

// First name from the set used as a value or call, skipping `match` patterns, which only inspect values.
func xalT14FindMention(stk []any, names map[any]bool) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if symbolp(e) {
			if ((!(e == nil)) && alHas(names, e)) {
				return e
			} else {
				return xalT14FindMention(alTail(stk), names)
			}
		} else if (pairp(e) &&
			(alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) &&
			pairp(alTail(e))) {
			return xalT14FindMention(
				alCons(alHead(alTail(e)), xalT14ClauseBodies(alTail(alTail(e)), alTail(stk))),
				names,
			)
		} else if pairp(e) {
			return xalT14FindMention(alCons(alHead(e), alCons(alTail(e), alTail(stk))), names)
		} else {
			return xalT14FindMention(alTail(stk), names)
		}
	}
}

// Pushes each match clause's guard and body, dropping its pattern; a malformed clause is scanned whole.
// local
func xalT14ClauseBodies(cls any, stk []any) []any {
	if (!pairp(cls)) {
		return alCons(cls, stk)
	} else if (pairp(alHead(cls)) && alTruthy(xalT14AfterPatP(caar(cls)))) {
		return xalT14ClauseBodies(alTail(cls), alCons(caar(cls), alCons(cdar(cls), stk)))
	} else if pairp(alHead(cls)) {
		return xalT14ClauseBodies(alTail(cls), alCons(cdar(cls), stk))
	} else {
		return xalT14ClauseBodies(alTail(cls), alCons(alHead(cls), stk))
	}
}

// A `recv-match` timeout head `(:after expr)` is code, not a pattern: its expression runs when the clause fires.
// local
func xalT14AfterPatP(p any) bool {
	return (pairp(p) &&
		symbolp(alHead(p)) &&
		(!(alHead(p) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(p))), ":after"))
}

// Rejects a top-level expression or an effectful function that names a proof-carrying constructor or
// function: the Lean model never sees that code, so a value it builds could break a stored invariant.
func xalT14CheckUnextracted(parsed []any, topOther []any, defuns []any, tenv any, crefs map[any]bool) struct{ Head bool; Tail any } {
	ctors := xalT14UnionNames(xalT14ProofCtorNames(tenv, defuns), crefs)
	fns := xalCollectReqNames(defuns, tenv, xalT14ProofFnNames(defuns, tenv, map[any]any{}))
	u0 := xalT14UnionNames(ctors, fns)
	names0 := xalT14WithWrites(u0, ctors)
	names := func() any { if alTruthy(xalT18HasRefinedTypesP(defuns, xalTenvRmap(tenv))) { return alPut(alPut(alPut(names0, alSym("vec-set"), true), alSym("put"), true), alSym("map-put"), true) }; return names0 }()
	if (alLen(names) == 0) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else {
		hit := xalT14FindMention(xalT14Unextracted(parsed, topOther, nil), names)
		if (hit == nil) {
			return struct{ Head bool; Tail any }{Head: true, Tail: nil}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: a top-level expression or effectful function uses '", alStr(hit), "', which builds, rewrites or assumes a refined ADT, record, container or struct field, or has a precondition", " the Lean model assumes; move the code into a typed pure function so it is proved")}
		}
	}
}

// Adds the raw positional writes `vec-set` and `put` once any constructor stores a proof: applied to such a value
// outside the typed model, either would forge a payload no constructor proof checked.
func xalT14WithWrites(names map[any]bool, ctors map[any]bool) map[any]bool {
	if (alLen(ctors) == 0) {
		return names
	} else {
		return alNarrow[map[any]bool](alPut(alPut(names, alSym("vec-set"), true), alSym("put"), true))
	}
}

// Rejects an untyped function that builds a value with proof-carrying fields: its AVal model checks no
// constructor argument, so the value could break the invariant that typed `match` binders assume.
func xalT14CheckUntypedCtors(defuns []any, tsigs any, tenv any) struct{ Head bool; Tail any } {
	ctors := xalT14ProofCtorNames(tenv, defuns)
	names0 := xalT14WithWrites(ctors, ctors)
	names := func() any { if alTruthy(xalT18HasRefinedTypesP(defuns, xalTenvRmap(tenv))) { return alPut(alPut(alPut(names0, alSym("vec-set"), true), alSym("put"), true), alSym("map-put"), true) }; return names0 }()
	if (alLen(names) == 0) {
		return xalT14CheckTypedProofSigs(defuns, tsigs, tenv)
	} else {
		return xalLetOk(
			(_u(xalT14UntypedCtorLoop(defuns, tsigs, names)))(),
			xalT14CheckTypedProofSigs(defuns, tsigs, tenv),
		)
	}
}

// Rejects a function whose return type carries a stored proof but whose typed model could not be extracted: its AVal
// companion would build such a value unchecked while callers' theorems still assume the proof.
// local
func xalT14CheckTypedProofSigs(defuns []any, tsigs any, tenv any) struct{ Head bool; Tail any } {
	if (defuns == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else if (alHas(tsigs, alAt(alHead(defuns), 0)) ||
		(!(alTruthy(xalT14TypeProofP([]any{alAt(alHead(defuns), 4)}, map[any]any{}, tenv))))) {
		return xalT14CheckTypedProofSigs(alTail(defuns), tsigs, tenv)
	} else {
		return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: function '", alStr(alAt(alHead(defuns), 0)), "' returns a type carrying a refined", " ADT payload but no typed Lean model could be extracted for its body; it fails closed", " instead of building that payload unchecked")}
	}
}

// Scans each untyped function body for a proof-carrying constructor used as a value.
// local
func xalT14UntypedCtorLoop(defuns []any, tsigs any, names map[any]bool) struct{ Head bool; Tail any } {
	if (defuns == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else if alHas(tsigs, alAt(alHead(defuns), 0)) {
		return xalT14UntypedCtorLoop(alTail(defuns), tsigs, names)
	} else {
		hit := xalT14FindMention(alAt(alHead(defuns), 2), names)
		if (hit == nil) {
			return xalT14UntypedCtorLoop(alTail(defuns), tsigs, names)
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: alCat("Lean verify error: untyped function '", alStr(alAt(alHead(defuns), 0)), "' uses '", alStr(hit), "', which builds or rewrites a value whose fields carry a refinement the Lean model", " assumes; add type annotations so its constructor arguments are proved")}
		}
	}
}

