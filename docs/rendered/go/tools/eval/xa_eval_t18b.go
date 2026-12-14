// [Alien pure view (go) | 227 fns, 0 structs | 2 effectful]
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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
func alApply(fn any, args any) any { _ = args; return fn }
func alValues(xs ...any) []any { return xs }

// True when `texpr` is a `(dyn ...)` proper list form.
func xaeT18bDynFormP(texpr any) bool {
	return (pairp(texpr) &&
		alTruthy(xaeCaseProperP(texpr)) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "dyn"))
}

// True when `x` is a `!`-prefixed effect symbol (excluding FBIP uniqueness bases like `!vec`).
func xaeT18bEffAtomP(x any) bool {
	return xaeEffSymShapeP(x)
}

// True when every element of a non-empty proper list `xs` is a `!`-prefixed effect atom (or nested effect list).
// local
func xaeT18bEffListElemsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return ((alTruthy(xaeT18bEffAtomP(alHead(xs))) ||
				(pairp(alHead(xs)) && alTruthy(xaeT18bEffListElemsP(alHead(xs))))) &&
			alTruthy(xaeT18bEffListElemsP(alTail(xs))))
	} else {
		return nil
	}
}

// True when `x` has the syntactic shape of an effect argument: `!cap`, `!pure`, `!e`, or `(!cap ...)`.
func xaeT18bEffArgP(x any) bool {
	return (alTruthy(xaeT18bEffAtomP(x)) || (pairp(x) && alTruthy(xaeT18bEffListElemsP(x))))
}

// Counts the non-effect type parameters in a raw trait header parameter list.
func xaeT18bHdrTpCount(ps any) int64 {
	return xaeT18bHdrTpCountLoop(ps, 0)
}

// Tail-recursive counter skipping `!`-prefixed effect parameters in a trait header.
// local
func xaeT18bHdrTpCountLoop(ps any, acc int64) int64 {
	if (!pairp(ps)) {
		return acc
	} else {
		p := alHead(ps)
		return xaeT18bHdrTpCountLoop(
			alTail(ps),
			func() any { if (alTruthy(xaeSymBangP(p)) || (pairp(p) && alTruthy(xaeSymBangP(alHead(p))))) { return acc }; return alWrap((acc + 1)) }(),
		)
	}
}

// Extracts lowercased non-effect type parameter names from a trait header parameter list.
func xaeT18bStripEffSyms(ps any) any {
	return xaeT18bStripEffSymsLoop(ps, nil)
}

// Accumulates lowercased non-effect symbols from `ps`.
// local
func xaeT18bStripEffSymsLoop(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if (symbolp(p) && (!(p == nil)) && (!alTruthy(xaeSymBangP(p)))) {
			return xaeT18bStripEffSymsLoop(alTail(ps), alCons(stringDowncase(alStr(p)), acc))
		} else {
			return xaeT18bStripEffSymsLoop(alTail(ps), acc)
		}
	}
}

// Splits an impl target or `:where` argument list into `(values type-args eff-args bad-order-p)`.
func xaeT18bSplitEffArgs(xs any) any {
	return xaeT18bSplitEffLoop(xs, nil, nil, nil)
}

// Walks `xs`, collecting leading type arguments and trailing effect arguments; flags any type after an effect.
// local
func xaeT18bSplitEffLoop(xs any, tacc any, eacc any, inEff bool) (any, any, any) {
	if (!pairp(xs)) {
		return reverse(tacc), reverse(eacc), nil
	} else {
		x := alHead(xs)
		if alTruthy(xaeT18bEffArgP(x)) {
			return xaeT18bSplitEffLoop(alTail(xs), tacc, alCons(x, eacc), true)
		} else if alTruthy(inEff) {
			return reverse(tacc), reverse(eacc), true
		} else {
			return xaeT18bSplitEffLoop(alTail(xs), alCons(x, tacc), eacc, nil)
		}
	}
}

// Strips trailing effect arguments from an impl target list or `:where` constraint argument list.
func xaeT18bStripEffArgs(xs any) any {
	targs, _, _ := xaeT18bSplitEffArgs(xs)
	return targs
}

// Returns the lowercase type-parameter name when `:where` trait constraint `w` has one bare type arg in `tpset`.
func xaeT18bUnaryWconTp(w any, tpset any) any {
	if (!(alEq(alAt(w, 0), alSym("trait")))) {
		return nil
	} else {
		targs := xaeT18bStripEffArgs(alAt(w, 2))
		if (pairp(targs) &&
			(alTail(targs) == nil) &&
			symbolp(alHead(targs)) &&
			(!(alHead(targs) == nil)) &&
			alHas(tpset, stringDowncase(alStr(alHead(targs))))) {
			return stringDowncase(alStr(alHead(targs)))
		} else {
			return nil
		}
	}
}

// Lexicographic byte comparison `a < b` on strings for canonical effect sorting.
// local
func xaeT18bStrLtLoop(a string, b string, i int64, na int64, nb int64) bool {
	if ((i >= na) && (i >= nb)) {
		return nil
	} else if (i >= na) {
		return true
	} else if (i >= nb) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xaeT18bStrLtLoop(a, b, alWrap((i + 1)), na, nb)
	}
}

// True when string `a` sorts strictly before string `b`.
// local
func xaeT18bStrLtP(a string, b string) bool {
	return xaeT18bStrLtLoop(a, b, 0, alLen(a), alLen(b))
}

// Inserts string `s` into a sorted, deduplicated list of strings.
// local
func xaeT18bInsertSorted(s string, xs any) any {
	if (xs == nil) {
		return []any{s}
	} else if alEqual(s, alHead(xs)) {
		return xs
	} else if alTruthy(xaeT18bStrLtP(s, alHead(xs))) {
		return alCons(s, xs)
	} else {
		return alCons(alHead(xs), xaeT18bInsertSorted(s, alTail(xs)))
	}
}

// Inserts every string from `items` into sorted deduplicated list `acc`.
// local
func xaeT18bInsertAll(items any, acc any) any {
	if (!pairp(items)) {
		return acc
	} else {
		return xaeT18bInsertAll(alTail(items), xaeT18bInsertSorted(alHead(items), acc))
	}
}

// Flattens an effect expression with substitution map `sub` (`"!e"` -> list of cap/var strings) into raw strings.
// local
func xaeT18bFlattenEff(e any, sub any, acc any) any {
	if (e == nil) {
		return acc
	} else if symbolp(e) {
		low := stringDowncase(alStr(e))
		if alEqual(low, "!pure") {
			return acc
		} else if alHas(sub, low) {
			return xaeT18bInsertAll(alGet(sub, low), acc)
		} else {
			return xaeT18bInsertSorted(low, acc)
		}
	} else if pairp(e) {
		return xaeT18bFlattenEff(alTail(e), sub, xaeT18bFlattenEff(alHead(e), sub, acc))
	} else {
		return acc
	}
}

// Normalizes an effect specification under substitution `sub`: substituted, flattened, `!pure` dropped, deduped, sorted.
func xaeT18bNormEff(e any, sub any) any {
	return xaeT18bFlattenEff(e, sub, nil)
}

// Formats a normalized effect list (`nil` -> `"!pure"`, singleton -> `"!fs"`, multi -> `"(!fs !io)"`).
func xaeT18bFmtEff(nf any) string {
	if (nf == nil) {
		return "!pure"
	} else if (alTail(nf) == nil) {
		return alHead(nf)
	} else {
		return alCat("(", stringJoin(nf, " "), ")")
	}
}

// Converts a normalized effect list back to surface syntax (`!pure`, `!cap`, or `(!cap1 !cap2)`).
// local
func xaeT18bNfToSexp(nf any) any {
	if (nf == nil) {
		return alSym("!pure")
	} else if (alTail(nf) == nil) {
		return alSym(alHead(nf))
	} else {
		return xaeSymsOf(nf, nil)
	}
}

// Checks whether normalized impl effects `eff-nf` satisfy required `req-nf` under variance `v` (`'co`, `'contra`, `'inv`).
func xaeT18bEffVarOkP(effNf any, reqNf any, v AlSym) bool {
	if alEq(v, alSym("co")) {
		return xaeEffSubsetP(effNf, reqNf)
	} else if alEq(v, alSym("contra")) {
		return xaeEffSubsetP(reqNf, effNf)
	} else {
		return alEqual(effNf, reqNf)
	}
}

// Renders variance symbol `'co` / `'contra` / `'inv` as diagnostic prose (`covariant` / `contravariant` / `invariant`).
// local
func xaeT18bVarName(v AlSym) string {
	if alEq(v, alSym("co")) {
		return "covariant"
	} else if alEq(v, alSym("contra")) {
		return "contravariant"
	} else {
		return "invariant"
	}
}

// Reads the Wave-T18B trait effect metadata `#(eps vars super-effs)` from `smap`, or nil if none.
func xaeT18bTraitEffRec(tname string, smap any) any {
	return alGet(smap, alSym(alCat("__trait_eff:", tname)))
}

// Returns the declared effect parameter list of trait `tname` (or nil).
func xaeT18bTraitEps(tname string, smap any) any {
	r := xaeT18bTraitEffRec(tname, smap)
	if (r == nil) {
		return nil
	} else {
		return alAt(r, 0)
	}
}

// Returns the per-effect-parameter variance list of trait `tname` (or nil).
func xaeT18bTraitVars(tname string, smap any) any {
	r := xaeT18bTraitEffRec(tname, smap)
	if (r == nil) {
		return nil
	} else {
		return alAt(r, 1)
	}
}

// True when any element in normalized effect list `nf` is an effect variable (not a builtin capability).
// local
func xaeT18bNfHasVarP(nf any) bool {
	if (!pairp(nf)) {
		return nil
	} else if alTruthy(func() any {
		s := alHead(nf)
		b := func() any { if (alLen(s) > 1) { return alSub(s, 1, alLen(s)) }; return "" }()
		return (!alTruthy(xaeCapNameValidP(b)))
	}()) {
		return true
	} else {
		return xaeT18bNfHasVarP(alTail(nf))
	}
}

// Returns the first effect variable in a raw effect expression (not `!pure` and not a valid capability), or nil.
// local
func xaeT18bFirstEffVar(e any) any {
	if (e == nil) {
		return nil
	} else if symbolp(e) {
		low := stringDowncase(alStr(e))
		base := func() any { if ((alLen(low) > 1) && (alAt(low, 0) == 33)) { return alSub(low, 1, alLen(low)) }; return "" }()
		if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base))) {
			return nil
		} else {
			return low
		}
	} else if pairp(e) {
		h := xaeT18bFirstEffVar(alHead(e))
		if (!(h == nil)) {
			return h
		} else {
			return xaeT18bFirstEffVar(alTail(e))
		}
	} else {
		return nil
	}
}

// Pads trailing missing effect arguments up to `want` with `'!pure`.
// local
func xaeT18bPadEffs(es any, want int64) any {
	got := xaeProperListLenLoop(es, 0)
	if (got >= want) {
		return es
	} else {
		return append(es, xaeT18bRepeatPure(alWrap((want - got)), nil))
	}
}

// Builds a list of `n` `'!pure` symbols.
// local
func xaeT18bRepeatPure(n int64, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaeT18bRepeatPure(alWrap((n - 1)), alCons(alSym("!pure"), acc))
	}
}

// True when a raw `(trait (Name ...) ...)` header includes any `!`-prefixed effect parameter or `(!e ...)` form.
func xaeT18bTraitHasEffP(args any) bool {
	return (pairp(args) &&
		pairp(alHead(args)) &&
		alTruthy(xaeCaseProperP(alHead(args))) &&
		alTruthy(xaeT18bListHasEffParamP(alTail(alHead(args)))))
}

// Scans header parameter list `ps` for any `!`-prefixed symbol or pair headed by one.
// local
func xaeT18bListHasEffParamP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if (alTruthy(xaeSymBangP(alHead(ps))) ||
		(pairp(alHead(ps)) && alTruthy(xaeSymBangP(alHead(alHead(ps)))))) {
		return true
	} else {
		return xaeT18bListHasEffParamP(alTail(ps))
	}
}

// Validates a single effect token in a trait method's effect clause against capabilities, `!pure`, and `effset`.
// local
func xaeT18bChkMethodEffAtom(x any, effset any, mlow string, tname string) bool {
	if (!(symbolp(x) && (!(x == nil)) && alTruthy(xaeSymBangP(x)))) {
		return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
	} else {
		low := stringDowncase(alStr(x))
		base := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
		if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base)) || alHas(effset, low)) {
			return true
		} else {
			return xaeRaise(alCat("Trait error: undeclared effect variable ", low, " in method ", mlow, " of trait ", tname))
		}
	}
}

// Validates every element of a parenthesized method effect list.
// local
func xaeT18bChkMethodEffList(xs any, effset any, mlow string, tname string) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
	} else {
		if pairp(alHead(xs)) {
			xaeT18bChkMethodEffList(alHead(xs), effset, mlow, tname)
		} else {
			xaeT18bChkMethodEffAtom(alHead(xs), effset, mlow, tname)
		}
		return xaeT18bChkMethodEffList(alTail(xs), effset, mlow, tname)
	}
}

// Validates a trait method's effect clause for any trait (with or without effect parameters), rejecting undeclared `!e`.
func xaeT18bChkMethodEff(eff any, effset any, mlow string, tname string) bool {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		return xaeT18bChkMethodEffAtom(eff, effset, mlow, tname)
	} else if (pairp(eff) && alTruthy(xaeCaseProperP(eff))) {
		return xaeT18bChkMethodEffList(eff, effset, mlow, tname)
	} else {
		return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " has a malformed effect clause"))
	}
}

// Partitions trait header parameters into `(values tps eps)` with Wave-T18B rule 1 diagnostics.
// local
func xaeT18bParseTraitParams(ps any, tname string, seen any, tpacc any, epacc any) (any, any) {
	if (!pairp(ps)) {
		if (tpacc == nil) {
			return xaeRaise(alCat("Trait error: trait ", tname, " expects at least 1 type parameter"))
		} else {
			return reverse(tpacc), reverse(epacc)
		}
	} else {
		p := alHead(ps)
		if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && alTruthy(xaeSymBangP(alHead(p)))) {
			return xaeRaise(alCat("Trait error: effect parameter ", stringDowncase(alStr(alHead(p))), " of trait ", tname, " cannot carry trait constraints"))
		} else if (!(symbolp(p) && (!(p == nil)))) {
			return xaeRaise(alCat("Trait error: invalid type parameter in trait ", tname))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if alTruthy(xaeSymBangP(p)) {
				base := func() any { if (alLen(low) > 1) { return alSub(low, 1, alLen(low)) }; return "" }()
				if ((alLen(base) == 0) ||
					alEqual(base, "pure") ||
					alEqual(base, "unique") ||
					alTruthy(xaeCapNameValidP(base)) ||
					alTruthy(xaeTypeFbipBaseP(base)) ||
					(stringFind(raw, "/", 0) >= 0)) {
					return xaeRaise(alCat("Trait error: invalid effect parameter ", low, " in the header of trait ", tname))
				} else if alHas(seen, low) {
					return xaeRaise(alCat("Trait error: trait ", tname, " declares effect parameter ", low, " twice"))
				} else {
					return xaeT18bParseTraitParams(alTail(ps), tname, alPut(seen, low, true), tpacc, alCons(low, epacc))
				}
			} else if alTruthy(xaeT15KwSymP(low)) {
				return xaeRaise(alCat("Type error: keyword ", low, " is not a type parameter"))
			} else if (alTruthy(xaeKnownTypeSymP(p)) || (stringFind(raw, "/", 0) >= 0)) {
				return xaeRaise(alCat("Trait error: invalid type parameter ", low, " in trait ", tname))
			} else if alHas(seen, low) {
				return xaeRaise(alCat("Trait error: trait ", tname, " declares type parameter ", low, " twice"))
			} else {
				return xaeT18bParseTraitParams(alTail(ps), tname, alPut(seen, low, true), alCons(low, tpacc), epacc)
			}
		}
	}
}

// Parses a Wave-T18B trait header `(Name tp ... ep ...)` into `(values tname tps eps)`.
// local
func xaeT18bParseTraitHdr(hdr any, smap any) any {
	if ((!pairp(hdr)) ||
		(!alTruthy(xaeCaseProperP(hdr))) ||
		(!symbolp(alHead(hdr))) ||
		(alHead(hdr) == nil) ||
		(!pairp(alTail(hdr)))) {
		return xaeRaise("Trait error: expected (trait (Name a ...) ...)")
	} else {
		raw := alStr(alHead(hdr))
		_sp := xaeT15ChkNoLeadSpace(raw)
		low := stringDowncase(raw)
		if (alTruthy(xaeSymBangP(alHead(hdr))) ||
			alTruthy(xaeUserTypeNameClashP(alSym(xaeBaseName(low)))) ||
			alTruthy(xaeT15KwSymP(xaeBaseName(low))) ||
			(!alTruthy(xaeQualNameOkP(low)))) {
			return xaeRaise(alCat("Trait error: invalid trait name ", low))
		} else if (!(xaeLookupTrait(low, smap) == nil)) {
			return xaeRaise(alCat("Trait error: duplicate trait ", low))
		} else if ((!(alGet(smap, alSym(alCat("__stype:", low))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", low))) == nil)) ||
			(!(xaeLookupAlias(low, smap) == nil))) {
			return xaeRaise(alCat("Trait error: trait ", low, " conflicts with an existing type"))
		} else {
			tps, eps := xaeT18bParseTraitParams(alTail(hdr), low, map[any]any{}, nil, nil)
			return alValues(low, tps, eps)
		}
	}
}

// Validates an effect argument expression against capabilities, `!pure`, and declared `effset`.
// local
func xaeT18bChkEffArg(e any, effset any, ctx string) bool {
	if (e == nil) {
		return true
	} else if symbolp(e) {
		if (!alTruthy(xaeT18bEffAtomP(e))) {
			return xaeRaise(alCat("Type error: invalid effect argument ", xaeFormatSexp(e), " in ", ctx))
		} else {
			low := stringDowncase(alStr(e))
			base := alSub(low, 1, alLen(low))
			if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base)) || alHas(effset, low)) {
				return true
			} else {
				return xaeRaise(alCat("Type error: unknown effect ", low))
			}
		}
	} else if (pairp(e) && alTruthy(xaeCaseProperP(e))) {
		return xaeT18bChkEffArgList(e, effset, ctx)
	} else {
		return xaeRaise(alCat("Type error: invalid effect argument ", xaeFormatSexp(e), " in ", ctx))
	}
}

// Validates each effect argument in a list against `effset`.
// local
func xaeT18bChkEffArgList(es any, effset any, ctx string) bool {
	if (!pairp(es)) {
		return true
	} else {
		xaeT18bChkEffArg(alHead(es), effset, ctx)
		return xaeT18bChkEffArgList(alTail(es), effset, ctx)
	}
}

// Parses `:super` entries that may carry trailing effect arguments into `(values sups smaps seffs)`.
// local
func xaeT18bParseSupers(es any, tname string, tps any, effset any, smap any, seen any, nacc any, macc any, eacc any) (any, any, any) {
	if (!pairp(es)) {
		return reverse(nacc), reverse(macc), reverse(eacc)
	} else {
		e := alHead(es)
		if (!(pairp(e) &&
			alTruthy(xaeCaseProperP(e)) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			pairp(alTail(e)))) {
			return xaeRaise(alCat("Trait error: malformed supertrait ", xaeFormatSexp(e), " in trait ", tname))
		} else {
			sn := stringDowncase(alStr(alHead(e)))
			strec := xaeLookupTrait(sn, smap)
			if alEqual(sn, tname) {
				return xaeRaise(alCat("Trait error: supertrait cycle: ", tname, " -> ", tname))
			} else if (strec == nil) {
				return xaeRaise(alCat("Trait error: unknown supertrait ", sn, " of trait ", tname))
			} else {
				targs, eargs, bad := xaeT18bSplitEffArgs(alTail(e))
				wantT := xaeProperListLenLoop(xaeT15TrecTps(strec), 0)
				gotT := xaeProperListLenLoop(targs, 0)
				wantE := xaeProperListLenLoop(xaeT18bTraitEps(sn, smap), 0)
				gotE := xaeProperListLenLoop(eargs, 0)
				if alTruthy(bad) {
					return xaeRaise(alCat("Trait error: malformed supertrait ", xaeFormatSexp(e), " in trait ", tname))
				} else if (!(wantT == gotT)) {
					return xaeRaise(alCat("Type error: trait ", sn, " expects ", alStr(wantT), " type arguments, got ", alStr(gotT)))
				} else if (gotE > wantE) {
					return xaeRaise(alCat("Trait error: supertrait ", sn, " of trait ", tname, " expects at most ", alStr(wantE), " effect arguments, got ", alStr(gotE)))
				} else {
					_ec := xaeT18bChkEffArgList(eargs, effset, alCat("supertrait ", sn))
					idxs := xaeT15SuperArgIdxs(targs, tps, sn, tname, nil)
					skey := alCat(sn, ":", xaeFormatSexp(idxs))
					padded := xaeT18bPadEffs(eargs, wantE)
					if alHas(seen, skey) {
						return xaeRaise(alCat("Trait error: duplicate supertrait ", sn, " in trait ", tname))
					} else {
						return xaeT18bParseSupers(
							alTail(es),
							tname,
							tps,
							effset,
							smap,
							alPut(seen, skey, true),
							func() any { if alTruthy(xaeEffMemberP(sn, nacc)) { return nacc }; return alCons(sn, nacc) }(),
							alCons(alCons(sn, idxs), macc),
							alCons(alCons(sn, padded), eacc),
						)
					}
				}
			}
		}
	}
}

// Validates every `(name type)` entry of a trait method signature under both `tpset` and `effset`.
// local
func xaeT18bChkMethodParams(ps any, mlow string, tname string, smap any, tpset any, effset any) bool {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return xaeRaise(alCat("Trait error: malformed parameter list of method ", mlow, " in trait ", tname))
	} else {
		p := alHead(ps)
		if ((!pairp(p)) ||
			(!(xaeProperListLenLoop(p, 0) == 2)) ||
			(!symbolp(alHead(p))) ||
			(alHead(p) == nil)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " requires typed parameters ((x a) ...)"))
		} else {
			xaeValidateAndExpandRetType(alHead(alTail(p)), smap, tpset, effset)
			return xaeT18bChkMethodParams(alTail(ps), mlow, tname, smap, tpset, effset)
		}
	}
}

// Parses one method signature or default method of an effect-parameterized trait.
// local
func xaeT18bParseTraitMethod(item any, tname string, tps any, tpset any, effset any, amap any, seen any, smap any) any {
	isDef := alAnd(pairp(item), func() any { return xaeImplDefHeadP(alHead(item)) })
	msig := func() any { if alTruthy(isDef) { return alTail(item) }; return item }()
	n := func() any { if pairp(msig) { return xaeProperListLenLoop(msig, 0) }; return -1 }()
	if ((!pairp(msig)) || (!symbolp(alHead(msig))) || (alHead(msig) == nil)) {
		return xaeRaise(alCat("Trait error: malformed method signature in trait ", tname))
	} else {
		mraw := alStr(alHead(msig))
		mlow := stringDowncase(mraw)
		params0 := func() any { if (n >= 2) { return alHead(alTail(msig)) }; return nil }()
		arrow := func() any { if (n >= 3) { return nth(2, msig) }; return nil }()
		ret0 := func() any { if (n >= 4) { return nth(3, msig) }; return nil }()
		tail := func() any { if (n >= 4) { return alTail(alTail(alTail(alTail(msig)))) }; return nil }()
		hasEff := alAnd(pairp(tail), func() any { return xaeTraitCapFormP(alHead(tail)) })
		eff := func() any { if alTruthy(hasEff) { return alHead(tail) }; return nil }()
		rest := func() any { if alTruthy(hasEff) { return alTail(tail) }; return tail }()
		owner := xaeTraitOfMethod(mlow, smap)
		if ((alLen(mraw) == 0) || (!alTruthy(xaeQualNameOkP(mlow))) || alTruthy(xaeSymBangP(alHead(msig)))) {
			return xaeRaise(alCat("Trait error: invalid method name ", mlow, " in trait ", tname))
		} else if (alHas(seen, mlow) ||
			(!(owner == nil)) ||
			(!(alGet(smap, alSym(alCat("__trait_at:", mlow))) == nil))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " collides with an existing trait member"))
		} else if ((n < 4) || (!symbolp(arrow)) || (!(alEqual(stringDowncase(alStr(arrow)), "->")))) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " must declare a return type"))
		} else if (xaeProperListLenLoop(params0, 0) < 1) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " requires at least 1 parameter"))
		} else if alTruthy(xaeParamsBindResultP(params0)) {
			return xaeRaise(alCat("Trait error: method ", mlow, " of trait ", tname, " may not name a parameter result"))
		} else {
			_rn := xaeChkReservedName(alSym(mlow))
			_ef := xaeT18bChkMethodEff(eff, effset, mlow, tname)
			params := xaeT15ExpandParamsAssoc(params0, amap, tps, nil)
			ret := xaeT15ExpandBareAssoc(ret0, amap, tps)
			_uq := xaeTraitChkUnique(params, ret, mlow, tname)
			_pc := xaeT18bChkMethodParams(params, mlow, tname, smap, tpset, effset)
			_rc := xaeValidateAndExpandRetType(
				alHead(xaeSplitRetRefinement(ret, smap, tpset)),
				smap,
				tpset,
				effset,
			)
			_mn := xaeT15ChkMethodMentionsAll(tps, params, ret, mlow, tname, smap)
			self := func() any {
				si := xaeTraitSelfIdx(params, alHead(tps), 0)
				if (si < 0) {
					return 0
				} else {
					return si
				}
			}()
			ar := xaeProperListLenLoop(params, 0)
			if alTruthy(isDef) {
				ctrs, body := xaeTraitSplitCtrs(rest, nil)
				if (!pairp(body)) {
					return xaeRaise(alCat("Trait error: default method ", mlow, " of trait ", tname, " has no body"))
				} else {
					_bv := xaeValidateExprsTypes(body, smap, tpset, effset)
					return []any{
						mlow,
						params,
						ret,
						eff,
						self,
						ar,
						ctrs,
						[]any{func() any { if alTruthy(hasEff) { return []any{eff} }; return nil }(), body},
					}
				}
			} else {
				xaeTraitChkContracts(rest, mlow, tname)
				return []any{mlow, params, ret, eff, self, ar, rest}
			}
		}
	}
}

// Parses all methods of an effect-parameterized trait in declaration order.
// local
func xaeT18bParseTraitMethods(ms any, tname string, tps any, tpset any, effset any, amap any, seen any, smap any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else {
		rec := xaeT18bParseTraitMethod(alHead(ms), tname, tps, tpset, effset, amap, seen, smap)
		return xaeT18bParseTraitMethods(
			alTail(ms),
			tname,
			tps,
			tpset,
			effset,
			amap,
			alPut(seen, alAt(rec, 0), true),
			smap,
			alCons(rec, acc),
		)
	}
}

// True when any method in `ms` mentions effect parameter `ep` in its params, return type, or effect clause.
// local
func xaeT18bMsUseEpP(ms any, ep string) bool {
	if (!pairp(ms)) {
		return nil
	} else if alTruthy(func() any {
		m := alHead(ms)
		return alOr(
			xaeT12MentionsP(alAt(m, 3), ep),
			func() any {
				return alOr(xaeT12MentionsP(alAt(m, 2), ep), func() any { return xaeT12MentionsP(alAt(m, 1), ep) })
			},
		)
	}()) {
		return true
	} else {
		return xaeT18bMsUseEpP(alTail(ms), ep)
	}
}

// True when any supertrait effect argument list in `seffs` mentions effect parameter `ep`.
// local
func xaeT18bSeffsUseEpP(seffs any, ep string) bool {
	if (!pairp(seffs)) {
		return nil
	} else if alTruthy(xaeT12MentionsP(alTail(alHead(seffs)), ep)) {
		return true
	} else {
		return xaeT18bSeffsUseEpP(alTail(seffs), ep)
	}
}

// Rejects any declared trait effect parameter not mentioned by any method or supertrait effect argument.
// local
func xaeT18bChkEparamsUsed(eps any, ms any, seffs any, tname string) bool {
	if (!pairp(eps)) {
		return true
	} else if (alTruthy(xaeT18bMsUseEpP(ms, alHead(eps))) || alTruthy(xaeT18bSeffsUseEpP(seffs, alHead(eps)))) {
		return xaeT18bChkEparamsUsed(alTail(eps), ms, seffs, tname)
	} else {
		return xaeRaise(alCat("Trait error: effect parameter ", alHead(eps), " of trait ", tname, " is not used by any method"))
	}
}

// Polarity walk for trait effect-parameter variance, supporting `fn`, `dyn`, `record`, containers, and user types.
// local
func xaeT18bEvarWalk(ty any, pol int64, effps any, smap any, acc any) any {
	if alTruthy(xaeSymBangP(ty)) {
		return xaeEvarMark(ty, pol, effps, acc)
	} else if (!pairp(ty)) {
		return acc
	} else if (!alTruthy(xaeCaseProperP(ty))) {
		return acc
	} else if alTruthy(xaeT18bEffArgP(ty)) {
		return xaeT18bEvarWalkList(ty, pol, effps, smap, acc)
	} else if (!(symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return xaeT18bEvarWalkList(ty, 3, effps, smap, acc)
	} else {
		h := xaeUnbangTypeStr(alHead(ty))
		as := alTail(ty)
		if (alEqual(h, "fn") || alEqual(h, "function")) {
			a1 := xaeT18bEvarWalkList(
				func() any { if (pairp(as) && pairp(alHead(as))) { return alHead(as) }; return nil }(),
				xaeEvarFlip(pol),
				effps,
				smap,
				acc,
			)
			a2 := func() any { if (pairp(as) && pairp(alTail(as))) { return xaeT18bEvarWalk(alHead(alTail(as)), pol, effps, smap, a1) }; return a1 }()
			if (pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as)))) {
				return xaeT18bEvarWalk(nth(2, as), pol, effps, smap, a2)
			} else {
				return a2
			}
		} else if alEqual(h, "dyn") {
			return xaeT18bEvarWalkDyn(as, pol, effps, smap, acc)
		} else if alEqual(h, "record") {
			return xaeT18bEvarWalkRec(as, pol, effps, smap, acc)
		} else if (alEqual(h, "vec") || alEqual(h, "map")) {
			return xaeT18bEvarWalkList(as, 3, effps, smap, acc)
		} else if alTruthy(xaeBuiltinTypeCtorP(h)) {
			return xaeT18bEvarWalkList(as, pol, effps, smap, acc)
		} else {
			return xaeT18bEvarWalkUargs(as, alGet(smap, xaeEvarKey(h)), pol, effps, smap, acc)
		}
	}
}

// Walks a list of type expressions at one polarity.
// local
func xaeT18bEvarWalkList(ts any, pol int64, effps any, smap any, acc any) any {
	if (!pairp(ts)) {
		return acc
	} else {
		return xaeT18bEvarWalkList(
			alTail(ts),
			pol,
			effps,
			smap,
			xaeT18bEvarWalk(alHead(ts), pol, effps, smap, acc),
		)
	}
}

// Walks user-type arguments using recorded variance list `vl`.
// local
func xaeT18bEvarWalkUargs(as any, vl any, pol int64, effps any, smap any, acc any) any {
	if (!pairp(as)) {
		return acc
	} else {
		p := func() any { if (alTruthy(xaeT18bEffArgP(alHead(as))) && pairp(vl) && alEq(alHead(vl), alSym("co"))) { return pol }; return 3 }()
		return xaeT18bEvarWalkUargs(
			alTail(as),
			func() any { if pairp(vl) { return alTail(vl) }; return nil }(),
			pol,
			effps,
			smap,
			xaeT18bEvarWalk(alHead(as), p, effps, smap, acc),
		)
	}
}

// Walks `(record (:k T) ...)` field types at polarity `pol`.
// local
func xaeT18bEvarWalkRec(as any, pol int64, effps any, smap any, acc any) any {
	if (!pairp(as)) {
		return acc
	} else {
		f := alHead(as)
		ft := func() any {
			if (pairp(f) && (xaeProperListLenLoop(f, 0) == 2)) {
				return alHead(alTail(f))
			} else if (pairp(f) && (xaeProperListLenLoop(f, 0) == 3)) {
				return nth(2, f)
			} else {
				return nil
			}
		}()
		return xaeT18bEvarWalkRec(
			alTail(as),
			pol,
			effps,
			smap,
			func() any { if (ft == nil) { return acc }; return xaeT18bEvarWalk(ft, pol, effps, smap, acc) }(),
		)
	}
}

// Walks `(dyn (Tr E ... (= (A) T) ...))` using `Tr`'s own effect variances and invariant associated types.
// local
func xaeT18bEvarWalkDyn(as any, pol int64, effps any, smap any, acc any) any {
	if (!pairp(as)) {
		return acc
	} else {
		sp := xaeT18bTryParseDynSpec(alHead(as))
		if (sp == nil) {
			return acc
		} else {
			vars := xaeT18bTraitVars(alAt(sp, 0), smap)
			a1 := xaeT18bEvarWalkSeffArgs(alAt(sp, 1), vars, pol, effps, smap, acc)
			return xaeT18bEvarWalkAssocBinds(alAt(sp, 2), effps, smap, a1)
		}
	}
}

// Walks effect arguments against a trait's variance list (`'co`, `'contra`, `'inv`).
// local
func xaeT18bEvarWalkSeffArgs(es any, vars any, pol int64, effps any, smap any, acc any) any {
	if (!pairp(es)) {
		return acc
	} else {
		v := func() any { if pairp(vars) { return alHead(vars) }; return alSym("inv") }()
		p := func() any {
			if alEq(v, alSym("co")) {
				return pol
			} else if alEq(v, alSym("contra")) {
				return xaeEvarFlip(pol)
			} else {
				return 3
			}
		}()
		return xaeT18bEvarWalkSeffArgs(
			alTail(es),
			func() any { if pairp(vars) { return alTail(vars) }; return nil }(),
			pol,
			effps,
			smap,
			xaeT18bEvarWalk(alHead(es), p, effps, smap, acc),
		)
	}
}

// Walks bound associated types in a `dyn` spec at invariant polarity `3`.
// local
func xaeT18bEvarWalkAssocBinds(abinds any, effps any, smap any, acc any) any {
	if (!pairp(abinds)) {
		return acc
	} else {
		return xaeT18bEvarWalkAssocBinds(
			alTail(abinds),
			effps,
			smap,
			xaeT18bEvarWalk(alTail(alHead(abinds)), 3, effps, smap, acc),
		)
	}
}

// Walks all methods of a trait to accumulate per-effect-parameter polarities.
// local
func xaeT18bEvarWalkMethods(ms any, effps any, tpset any, smap any, acc any) any {
	if (!pairp(ms)) {
		return acc
	} else {
		m := alHead(ms)
		ptys := xaeEvarExpand(xaeT15ParamTys(alAt(m, 1), nil), smap, tpset, nil)
		rty := xaeExpandType(alAt(m, 2), smap, tpset, map[any]any{}, map[any]any{})
		__th_1 := acc
		__th_2 := xaeT18bEvarWalkList(ptys, 2, effps, smap, __th_1)
		__th_3 := xaeT18bEvarWalk(rty, 1, effps, smap, __th_2)
		__th_4 := xaeT18bEvarWalk(alAt(m, 3), 1, effps, smap, __th_3)
		return xaeT18bEvarWalkMethods(alTail(ms), effps, tpset, smap, __th_4)
	}
}

// Propagates supertrait effect variances onto a subtrait's effect parameters.
// local
func xaeT18bEvarWalkSupers(seffs any, effps any, smap any, acc any) any {
	if (!pairp(seffs)) {
		return acc
	} else {
		se := alHead(seffs)
		svars := xaeT18bTraitVars(alHead(se), smap)
		return xaeT18bEvarWalkSupers(
			alTail(seffs),
			effps,
			smap,
			xaeT18bEvarWalkSeffArgs(alTail(se), svars, 1, effps, smap, acc),
		)
	}
}

// Converts recorded polarities (1 -> `'co`, 2 -> `'contra`, 3 -> `'inv`) into a variance list matching `eps`.
// local
func xaeT18bPolsToVars(eps any, pols any, acc any) any {
	if (!pairp(eps)) {
		return reverse(acc)
	} else {
		p := alMapGetOr(pols, alHead(eps), 0)
		return xaeT18bPolsToVars(
			alTail(eps),
			pols,
			alCons(func() any {
				if (p == 2) {
					return alSym("contra")
				} else if (p == 3) {
					return alSym("inv")
				} else {
					return alSym("co")
				}
			}(), acc),
		)
	}
}

// Computes the variance list (`'co`, `'contra`, `'inv`) for each effect parameter of a trait.
// local
func xaeT18bComputeTraitVars(eps any, ms any, seffs any, tpset any, smap any) any {
	effps := xaeTparamSet(eps, map[any]any{})
	p1 := xaeT18bEvarWalkMethods(ms, effps, tpset, smap, map[any]any{})
	p2 := xaeT18bEvarWalkSupers(seffs, effps, smap, p1)
	return xaeT18bPolsToVars(eps, p2, nil)
}

// Evaluates an effect-parameterized `(trait (Name tp ... !e ...) [:super ...] ...)` declaration.
func xaeT18bEvalTrait(args any, genv any) (any, any) {
	smap := xaeGenvStructs(genv)
	tname, tps, eps := xaeT18bParseTraitHdr(alHead(args), smap)
	tpset := xaeTparamSet(tps, map[any]any{})
	effset := xaeTparamSet(eps, map[any]any{})
	body := alTail(args)
	hasSup := alAnd(pairp(body), func() any { return xaeSuperKwP(alHead(body)) })
	supEs := func() any {
		if alTruthy(hasSup) {
			if (!pairp(alTail(body))) {
				return xaeRaise(alCat("Trait error: :super of trait ", tname, " names no supertrait"))
			} else {
				es := xaeSuperSpecEntries(alHead(alTail(body)))
				if (es == nil) {
					return xaeRaise(alCat("Trait error: malformed :super clause in trait ", tname))
				} else {
					return es
				}
			}
		} else {
			return nil
		}
	}()
	rawItems := func() any { if alTruthy(hasSup) { return alTail(alTail(body)) }; return body }()
	sups, smaps, seffs := xaeT18bParseSupers(supEs, tname, tps, effset, smap, map[any]any{}, nil, nil, nil)
	aes, mitems := xaeT15SplitTraitItems(rawItems, nil, nil)
	if ((mitems == nil) && (sups == nil) && (aes == nil)) {
		return xaeRaise(alCat("Trait error: trait ", tname, " declares no methods"))
	} else {
		assocs := xaeT15ParseAssocs(aes, tname, tps, tpset, smap, map[any]any{}, nil)
		smap1 := xaeT15RegAssocs(assocs, tname, xaeProperListLenLoop(tps, 0), smap)
		amap := xaeT15AssocMap(assocs, map[any]any{})
		ms := xaeT18bParseTraitMethods(mitems, tname, tps, tpset, effset, amap, map[any]any{}, smap1, nil)
		_eu := xaeT18bChkEparamsUsed(eps, ms, seffs, tname)
		_mm := xaeTraitChkMethodMods(ms, tname)
		_fr := xaeTraitChkFree(ms, tname, genv)
		vars := xaeT18bComputeTraitVars(eps, ms, seffs, tpset, smap1)
		trec := []any{tname, alHead(tps), ms, sups, tps, assocs, smaps}
		smap2 := alPut(alPut(alPut(smap1, alSym("__xat_any_trait"), true), xaeTraitKey(tname), trec), alSym(alCat("__trait_eff:", tname)), []any{eps, vars, seffs})
		g1 := xaeGenvWithStructs(genv, smap2)
		g2 := xaeTraitRegisterMethods(ms, tname, g1)
		_dc := func() any { if (alTail(tps) == nil) { return xaeTraitChkDefaults(ms, tname, alHead(tps), sups, xaeGenvStructs(g2)) }; return true }()
		return alSym(tname), g2
	}
}

// Rejects shorthand `(a Tr ...)` constraints on an effect-parameterized trait in a `def` or `impl` header.
func xaeT18bChkHdrShorthand(hdr any, ctx string, smap any) bool {
	if (!pairp(hdr)) {
		return true
	} else {
		ps := func() any { if (symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) { return alTail(hdr) }; return hdr }()
		return xaeT18bChkShorthandList(ps, ctx, smap)
	}
}

// Walks raw header items before `:where`, rejecting `(a Tr)` when `Tr` declares effect parameters.
// local
func xaeT18bChkShorthandList(ps any, ctx string, smap any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		p := alHead(ps)
		if (symbolp(p) && (!(p == nil)) && alEqual(stringDowncase(alStr(p)), ":where")) {
			return true
		} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			xaeT18bChkShorthandTraits(alTail(p), stringDowncase(alStr(alHead(p))), ctx, smap)
			return xaeT18bChkShorthandList(alTail(ps), ctx, smap)
		} else {
			return xaeT18bChkShorthandList(alTail(ps), ctx, smap)
		}
	}
}

// Rejects any trait in `trs` that declares effect parameters with the Section 3.2 rule 10 diagnostic.
// local
func xaeT18bChkShorthandTraits(trs any, tp string, ctx string, smap any) bool {
	if (!pairp(trs)) {
		return true
	} else {
		tr := alHead(trs)
		if (symbolp(tr) && (!(tr == nil)) && pairp(xaeT18bTraitEps(stringDowncase(alStr(tr)), smap))) {
			tn := stringDowncase(alStr(tr))
			return xaeRaise(alCat("Type error: constraint (", tp, " ", tn, ") in ", ctx, " must give the effect arguments of trait ", tn, "; write :where (", tn, " ", tp, " !e)"))
		} else {
			return xaeT18bChkShorthandTraits(alTail(trs), tp, ctx, smap)
		}
	}
}

// Validates `:where` constraints of a `def` or parameterized `impl` header, accepting trailing effect arguments.
func xaeT18bValidateWhereCons(wcons any, ctx string, tpset any, effset any, smap any) bool {
	if (!pairp(wcons)) {
		return true
	} else {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("trait")) {
			tr := alAt(c, 1)
			trec := xaeLookupTrait(tr, smap)
			if (trec == nil) {
				return xaeRaise(alCat("Type error: unknown trait ", tr, " in :where of ", ctx))
			} else {
				targs, eargs, bad := xaeT18bSplitEffArgs(alAt(c, 2))
				wantT := xaeProperListLenLoop(xaeT15TrecTps(trec), 0)
				gotT := xaeProperListLenLoop(targs, 0)
				wantE := xaeProperListLenLoop(xaeT18bTraitEps(tr, smap), 0)
				gotE := xaeProperListLenLoop(eargs, 0)
				if alTruthy(bad) {
					return xaeRaise(alCat("Type error: malformed :where constraint for trait ", tr, " in ", ctx))
				} else if (!(gotT == wantT)) {
					return xaeRaise(alCat("Type error: trait ", tr, " expects ", alStr(wantT), " type arguments, got ", alStr(gotT)))
				} else if (gotE > wantE) {
					return xaeRaise(alCat("Type error: trait ", tr, " expects at most ", alStr(wantE), " effect arguments, got ", alStr(gotE)))
				} else {
					xaeT18bChkEffArgList(eargs, effset, ctx)
					return xaeT18bValidateWhereCons(alTail(wcons), ctx, tpset, effset, smap)
				}
			}
		} else {
			anm := alAt(c, 1)
			arec := xaeT15LookupAssoc(anm, smap)
			if (arec == nil) {
				return xaeRaise(alCat("Type error: unknown associated type ", anm, " in :where of ", ctx))
			} else {
				return xaeT18bValidateWhereCons(alTail(wcons), ctx, tpset, effset, smap)
			}
		}
	}
}

// True when an `(impl ...)` form involves Wave-T18B effect traits, impl effect args, impl effect params, or `:where`.
func xaeT18bImplNeedsP(args any, smap any) bool {
	if (!(pairp(args) && alTruthy(xaeCaseProperP(args)))) {
		return nil
	} else {
		isp := alAnd(
			xaeT15ImplParFormP(args),
			func() any {
				return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
			},
		)
		hdr := func() any { if alTruthy(isp) { return alHead(alTail(args)) }; return alHead(args) }()
		tname := func() any { if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) { return stringDowncase(alStr(alHead(hdr))) }; return "" }()
		return (((!(alEqual(tname, ""))) && (!(xaeT18bTraitEffRec(tname, smap) == nil))) ||
			(pairp(hdr) && alTruthy(xaeT18bListHasEffArgP(alTail(hdr)))) ||
			(alTruthy(isp) && pairp(alHead(args)) && alTruthy(xaeT18bParHdrHasT18bP(alHead(args)))))
	}
}

// True when `xs` contains any effect argument shape.
// local
func xaeT18bListHasEffArgP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT18bEffArgP(alHead(xs))) {
		return true
	} else {
		return xaeT18bListHasEffArgP(alTail(xs))
	}
}

// True when a parameterized impl parameter list declares an `!e` effect parameter or a `:where` tail.
// local
func xaeT18bParHdrHasT18bP(ps any) bool {
	if (!pairp(ps)) {
		return nil
	} else if alTruthy(xaeSymBangP(alHead(ps))) {
		return true
	} else if (symbolp(alHead(ps)) &&
		(!(alHead(ps) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ps))), ":where")) {
		return true
	} else {
		return xaeT18bParHdrHasT18bP(alTail(ps))
	}
}

// Builds an effect substitution map `ep_i -> norm(earg_i)`.
// local
func xaeT18bBuildEsub(eps any, eargs any, acc any) any {
	if ((!pairp(eps)) || (!pairp(eargs))) {
		return acc
	} else {
		return xaeT18bBuildEsub(
			alTail(eps),
			alTail(eargs),
			alPut(acc, alHead(eps), xaeT18bNormEff(alHead(eargs), map[any]any{})),
		)
	}
}

// Normalizes every effect argument in `eargs` into a list of sorted capability-name lists.
// local
func xaeT18bNormEffList(eargs any, acc any) any {
	if (!pairp(eargs)) {
		return reverse(acc)
	} else {
		return xaeT18bNormEffList(alTail(eargs), alCons(xaeT18bNormEff(alHead(eargs), map[any]any{}), acc))
	}
}

// Substitutes effect variables in `esub` inside `fn`, `dyn`, and user-type effect slots of surface type `texpr`.
// local
func xaeT18bSubstEffType(texpr any, esub any) any {
	if (alLen(esub) == 0) {
		return texpr
	} else if alTruthy(xaeSymBangP(texpr)) {
		low := stringDowncase(alStr(texpr))
		if alHas(esub, low) {
			return xaeT18bNfToSexp(alGet(esub, low))
		} else {
			return texpr
		}
	} else if (!pairp(texpr)) {
		return texpr
	} else if (!alTruthy(xaeCaseProperP(texpr))) {
		return texpr
	} else if alTruthy(xaeT18bEffArgP(texpr)) {
		return xaeT18bNfToSexp(xaeT18bNormEff(texpr, esub))
	} else if (symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		hs := stringDowncase(alStr(alHead(texpr)))
		as := alTail(texpr)
		if ((alEqual(hs, "fn") || alEqual(hs, "function")) && pairp(as) && pairp(alTail(as))) {
			nps := xaeT18bSubstEffTypeList(alHead(as), esub, nil)
			nr := xaeT18bSubstEffType(alHead(alTail(as)), esub)
			if pairp(alTail(alTail(as))) {
				nf := xaeT18bNormEff(nth(2, as), esub)
				if (nf == nil) {
					return []any{alHead(texpr), nps, nr}
				} else {
					return []any{alHead(texpr), nps, nr, xaeT18bNfToSexp(nf)}
				}
			} else {
				return []any{alHead(texpr), nps, nr}
			}
		} else if alEqual(hs, "dyn") {
			return alCons(alHead(texpr), xaeT18bSubstEffTypeList(as, esub, nil))
		} else {
			return alCons(alHead(texpr), xaeT18bSubstEffTypeList(as, esub, nil))
		}
	} else {
		return xaeT18bSubstEffTypeList(texpr, esub, nil)
	}
}

// Maps `xae-t18b-subst-eff-type` across a list.
// local
func xaeT18bSubstEffTypeList(xs any, esub any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT18bSubstEffTypeList(alTail(xs), esub, alCons(xaeT18bSubstEffType(alHead(xs), esub), acc))
	}
}

// Checks that every effect variable in `eps` appears in the effect position of at least one `:where` trait constraint.
// local
func xaeT18bChkImplDet(eps any, wcons any, tname string) bool {
	if (!pairp(eps)) {
		return true
	} else if alTruthy(xaeT18bWconsDetEpP(wcons, alHead(eps))) {
		return xaeT18bChkImplDet(alTail(eps), wcons, tname)
	} else {
		return xaeRaise(alCat("Impl error: effect parameter ", alHead(eps), " of impl of trait ", tname, " is not determined by a :where constraint"))
	}
}

// True when `ep` occurs in the trailing effect arguments of some `:where` trait constraint in `wcons`.
// local
func xaeT18bWconsDetEpP(wcons any, ep string) bool {
	if (!pairp(wcons)) {
		return nil
	} else {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("trait")) {
			_, ea, _ := xaeT18bSplitEffArgs(alAt(c, 2))
			if alTruthy(xaeT12MentionsP(ea, ep)) {
				return true
			} else {
				return xaeT18bWconsDetEpP(alTail(wcons), ep)
			}
		} else {
			return xaeT18bWconsDetEpP(alTail(wcons), ep)
		}
	}
}

// Compiles and installs each `(def m ...)` of a Wave-T18B impl, enforcing normalized effect agreement under `esub`.
// local
func xaeT18bInstallImplDefs(dfs any, trec any, tname string, key string, tpset any, effset any, esub any, abinds any, genv any, tbl any) (any, any) {
	if (!pairp(dfs)) {
		return tbl, genv
	} else {
		d := alHead(dfs)
		if (!(pairp(d) &&
			alTruthy(xaeCaseProperP(d)) &&
			alTruthy(xaeImplDefHeadP(alHead(d))) &&
			pairp(alTail(d)) &&
			symbolp(alHead(alTail(d))) &&
			(!(alHead(alTail(d)) == nil)))) {
			return xaeRaise(alCat("Impl error: malformed method definition in impl of trait ", tname))
		} else {
			mlow := stringDowncase(alStr(alHead(alTail(d))))
			rec := xaeTraitMethodRec(alAt(trec, 2), mlow)
			if (rec == nil) {
				return xaeRaise(alCat("Impl error: trait ", tname, " has no method ", mlow))
			} else if alHas(tbl, alSym(alAt(rec, 0))) {
				return xaeRaise(alCat("Impl error: duplicate method ", alAt(rec, 0), " in impl of trait ", tname, " for ", key))
			} else {
				mnm := alAt(rec, 0)
				paramsRaw := nth(2, d)
				_ar := xaeImplChkArity(paramsRaw, rec, mnm, tname, key)
				after := alTail(alTail(alTail(d)))
				hasRet := xaeReturnArrowP(after)
				rawret := func() any { if alTruthy(hasRet) { return xaeReturnTypeWithBody(after, "impl") }; return nil }()
				after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
				implEff := xaeDefunCapSpec(after1)
				rem := xaeSplitDefunCap(after1, effset)
				expNf := xaeT18bNormEff(alAt(rec, 3), esub)
				gotNf := xaeT18bNormEff(implEff, map[any]any{})
				_ec := func() any { if alEqual(expNf, gotNf) { return true }; return xaeRaise(alCat("Impl error: method ", mnm, " of trait ", tname, " for ", key, " declares effects that differ from the trait")) }()
				cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
				body := alAt(cinfo, 3)
				smap := xaeGenvStructs(genv)
				pinfo := xaeParseParamsWithReqs(paramsRaw, "impl", smap, tpset, effset)
				_rv := func() any { if (alAt(pinfo, 2) >= 0) { return xaeRaise(alCat("Impl error: method ", mnm, " of trait ", tname, " cannot take &rest parameters")) }; return true }()
				_rtv := func() any {
					if alTruthy(hasRet) {
						return xaeValidateAndExpandRetType(
							alHead(xaeSplitRetRefinement(rawret, smap, tpset)),
							smap,
							tpset,
							effset,
						)
					} else {
						return true
					}
				}()
				_bv := xaeValidateExprsTypes(body, smap, tpset, effset)
				binds := xaeTraitCtrBinds(alAt(rec, 1), paramsRaw, nil)
				tctrs := func() any { if (alLen(rec) >= 7) { return alAt(rec, 6) }; return nil }()
				treqs := xaeTraitCtrPreds(tctrs, "requires", binds, nil)
				tens := xaeTraitCtrPreds(tctrs, "ensures", binds, nil)
				preqs := append(alAt(pinfo, 1), append(treqs, alAt(cinfo, 0)))
				pens := append(tens, alAt(cinfo, 1))
				clenv := func() any { if ((alLen(tpset) > 0) || (alLen(effset) > 0)) { return []any{alCons(alSym("__xa_tscope"), alCons(tpset, effset))} }; return nil }()
				clo := xaeMakeCloTr(
					alAt(pinfo, 0),
					body,
					clenv,
					genv,
					alCat(tname, ":", key, ":", mnm),
					preqs,
					pens,
					alAt(cinfo, 2),
					xaeOptPts(xaeParamsPtypes(paramsRaw, tpset, smap)),
					func() any { if alTruthy(hasRet) { return xaeRetMarker(alHead(xaeSplitRetRefinement(rawret, smap, tpset)), tpset, smap) }; return nil }(),
					-1,
				)
				ng := xaeEnvDefineGlobal(
					alSym(xaeXatImplName(tname, key, mnm)),
					clo,
					xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv),
				)
				return xaeT18bInstallImplDefs(
					alTail(dfs),
					trec,
					tname,
					key,
					tpset,
					effset,
					esub,
					abinds,
					ng,
					alPut(tbl, alSym(mnm), true),
				)
			}
		}
	}
}

// Installs omitted default methods on a Wave-T18B impl after substituting type targets, assocs, and effects.
// local
func xaeT18bFillDefaults(ms any, tname string, key string, submap any, esub any, tpset any, effset any, genv any, tbl any) (any, any) {
	if (!pairp(ms)) {
		return tbl, genv
	} else {
		rec := alHead(ms)
		mnm := alAt(rec, 0)
		if ((!(alGet(tbl, alSym(mnm)) == nil)) || (alLen(rec) < 8) || (!(vecp(alAt(rec, 7))))) {
			return xaeT18bFillDefaults(alTail(ms), tname, key, submap, esub, tpset, effset, genv, tbl)
		} else {
			dvec := alAt(rec, 7)
			paramsRaw := xaeT18bSubstEffType(xaeT15SubstMany(alAt(rec, 1), submap), esub)
			retRaw := xaeT18bSubstEffType(xaeT15SubstMany(alAt(rec, 2), submap), esub)
			smap := xaeGenvStructs(genv)
			pinfo := xaeParseParamsWithReqs(paramsRaw, "impl", smap, tpset, effset)
			clo := xaeMakeCloTr(
				alAt(pinfo, 0),
				alAt(dvec, 1),
				nil,
				genv,
				alCat(tname, ":", key, ":", mnm),
				alAt(pinfo, 1),
				nil,
				nil,
				xaeOptPts(xaeParamsPtypes(paramsRaw, tpset, smap)),
				xaeRetMarker(retRaw, tpset, smap),
				-1,
			)
			ng := xaeEnvDefineGlobal(
				alSym(xaeXatImplName(tname, key, mnm)),
				clo,
				xaeEnvDefineGlobal(xaeImplFnSym(tname, key, mnm), clo, genv),
			)
			return xaeT18bFillDefaults(
				alTail(ms),
				tname,
				key,
				submap,
				esub,
				tpset,
				effset,
				ng,
				alPut(tbl, alSym(mnm), true),
			)
		}
	}
}

// Evaluates a Wave-T18B concrete or parameterized `(impl ...)` with effect arguments and/or `:where`.
func xaeT18bEvalImpl(args any, genv any) any {
	smap := xaeGenvStructs(genv)
	isp := alAnd(
		xaeT15ImplParFormP(args),
		func() any {
			return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
		},
	)
	hdr := func() any { if alTruthy(isp) { return alHead(alTail(args)) }; return alHead(args) }()
	items := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
	if (!(pairp(hdr) && alTruthy(xaeCaseProperP(hdr)) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil)))) {
		return xaeRaise("Impl error: expected (impl (Trait Type ...) ...)")
	} else {
		tname := stringDowncase(alStr(alHead(hdr)))
		trec := xaeLookupTrait(tname, smap)
		if (trec == nil) {
			return xaeRaise(alCat("Impl error: unknown trait ", tname))
		} else {
			targets, eargs, bad := xaeT18bSplitEffArgs(alTail(hdr))
			tps := xaeT15TrecTps(trec)
			eps := xaeT18bTraitEps(tname, smap)
			wantT := xaeProperListLenLoop(tps, 0)
			gotT := xaeProperListLenLoop(targets, 0)
			wantE := xaeProperListLenLoop(eps, 0)
			gotE := xaeProperListLenLoop(eargs, 0)
			if alTruthy(bad) {
				return xaeRaise(alCat("Impl error: malformed impl header for trait ", tname))
			} else if (!(wantT == gotT)) {
				return xaeRaise(alCat("Type error: trait ", tname, " expects ", alStr(wantT), " type arguments, got ", alStr(gotT)))
			} else if (gotE > wantE) {
				return xaeRaise(alCat("Impl error: trait ", tname, " expects at most ", alStr(wantE), " effect arguments, got ", alStr(gotE)))
			} else if alTruthy(isp) {
				return xaeT18bEvalImplPar(
					alHead(args),
					targets,
					xaeT18bPadEffs(eargs, wantE),
					items,
					trec,
					tname,
					eps,
					smap,
					genv,
				)
			} else {
				return xaeT18bEvalImplConc(targets, xaeT18bPadEffs(eargs, wantE), items, trec, tname, eps, smap, genv)
			}
		}
	}
}

// Checks concrete impl effect arguments for forbidden effect variables before normalizing.
// local
func xaeT18bChkConcEffs(eargs any, tname string, key string) bool {
	if (!pairp(eargs)) {
		return true
	} else {
		fv := xaeT18bFirstEffVar(alHead(eargs))
		if (!(fv == nil)) {
			return xaeRaise(alCat("Impl error: concrete impl of trait ", tname, " for ", key, " cannot use effect variable ", fv))
		} else {
			return xaeT18bChkConcEffs(alTail(eargs), tname, key)
		}
	}
}

// Evaluates a concrete Wave-T18B impl `(impl (Trait T1 ... [E1 ...]) ...)`.
// local
func xaeT18bEvalImplConc(targets any, eargs any, items any, trec any, tname string, eps any, smap any, genv any) (any, any) {
	tys := xaeT15ChkConcTargets(targets, tname, smap, nil)
	key := xaeT15TupleKey(tys)
	_ce := xaeT18bChkConcEffs(eargs, tname, key)
	pats := xaeT15ConcPats(tys, nil)
	_ov := xaeT15ChkOverlap(pats, key, tname, smap)
	_dp := func() any { if (xaeLookupImpl(tname, key, smap) == nil) { return true }; return xaeRaise(alCat("Impl error: duplicate impl of trait ", tname, " for ", key)) }()
	esub := xaeT18bBuildEsub(eps, eargs, map[any]any{})
	neffs := xaeT18bNormEffList(eargs, nil)
	abs, dfs := xaeT15SplitTraitItems(items, nil, nil)
	abinds := xaeT15ParseImplAssocs(abs, trec, tname, key, map[any]any{}, smap, map[any]any{})
	submap := xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, map[any]any{})
	tbl1, g1 := xaeT18bInstallImplDefs(
	dfs,
	trec,
	tname,
	key,
	map[any]any{},
	map[any]any{},
	esub,
	abinds,
	genv,
	map[any]any{},
)
	tbl2, g2 := xaeT18bFillDefaults(
	alAt(trec, 2),
	tname,
	key,
	submap,
	esub,
	map[any]any{},
	map[any]any{},
	g1,
	tbl1,
)
	_cm := xaeImplChkComplete(alAt(trec, 2), tbl2, tname, key)
	sm0 := xaeGenvStructs(g2)
	oldPs := alMapGetOr(sm0, alSym(alCat("__impl_pats:", tname)), nil)
	ent := []any{key, pats, nil, abinds, targets}
	pend := []any{tname, key, targets, map[any]any{}, nil, abinds, trec}
	sm1 := alPut(alPut(alPut(alPut(alPut(sm0, xaeImplKey(tname, key), tbl2), alSym(alCat("__impl_pats:", tname)), alCons(ent, oldPs)), alSym(alCat("__impl_at:", tname, ":", key)), abinds), alSym(alCat("__impl_eff:", tname, ":", key)), []any{alSym("conc"), neffs}), alSym("__xat_t15_pending"), alCons(pend, alMapGetOr(sm0, alSym("__xat_t15_pending"), nil)))
	return alSym(alCat(tname, ":", key)), xaeGenvWithStructs(g2, sm1)
}

// Evaluates a parameterized Wave-T18B impl `(impl (iparam ... [:where ...]) (Trait P ... [E ...]) ...)`.
// local
func xaeT18bEvalImplPar(tpdecls any, targets any, eargs any, items any, trec any, tname string, traitEps any, smap any, genv any) (any, any) {
	_sh := xaeT18bChkShorthandList(tpdecls, alCat("impl ", tname), smap)
	tps, eps, cns, wcons := xaeParseFnTparamsLoop(tpdecls, alCat("impl ", tname), map[any]any{}, nil, nil, nil)
	if (tps == nil) {
		return xaeRaise(alCat("Impl error: parameterized impl of trait ", tname, " declares no type parameters"))
	} else {
		tpset := xaeTparamSet(tps, map[any]any{})
		effset := xaeTparamSet(eps, map[any]any{})
		cns2 := xaeT15MergeUnaryWcons(wcons, tpset, cns)
		_wc := xaeT18bValidateWhereCons(wcons, alCat("impl ", tname), tpset, effset, smap)
		_dt := xaeT18bChkImplDet(eps, wcons, tname)
		_ea := xaeT18bChkEffArgList(eargs, effset, alCat("impl ", tname))
		pats, _ := xaeT15ParsePatTuple(targets, tpset, tname, smap, map[any]any{}, nil, nil)
		key := xaeT15PatKey(pats, nil)
		_ov := xaeT15ChkOverlap(pats, key, tname, smap)
		_dp := func() any { if (xaeLookupImpl(tname, key, smap) == nil) { return true }; return xaeRaise(alCat("Impl error: duplicate impl of trait ", tname, " for ", key)) }()
		_cv := xaeImplParChkCons(cns2, tname, key, smap)
		esub := xaeT18bBuildEsub(traitEps, eargs, map[any]any{})
		abs, dfs := xaeT15SplitTraitItems(items, nil, nil)
		abinds := xaeT15ParseImplAssocs(abs, trec, tname, key, tpset, smap, map[any]any{})
		submap := xaeT15BuildSubmap(xaeT15TrecTps(trec), targets, abinds, map[any]any{})
		tbl1, g1 := xaeT18bInstallImplDefs(dfs, trec, tname, key, tpset, effset, esub, abinds, genv, map[any]any{})
		tbl2, g2 := xaeT18bFillDefaults(alAt(trec, 2), tname, key, submap, esub, tpset, effset, g1, tbl1)
		_cm := xaeImplChkComplete(alAt(trec, 2), tbl2, tname, key)
		sm0 := xaeGenvStructs(g2)
		oldPs := alMapGetOr(sm0, alSym(alCat("__impl_pats:", tname)), nil)
		ent := []any{key, pats, cns2, abinds, targets}
		pend := []any{tname, key, targets, tpset, cns2, abinds, trec}
		sm1 := alPut(alPut(alPut(alPut(alPut(sm0, xaeImplKey(tname, key), tbl2), alSym(alCat("__impl_pats:", tname)), alCons(ent, oldPs)), alSym(alCat("__impl_at:", tname, ":", key)), abinds), alSym(alCat("__impl_eff:", tname, ":", key)), []any{alSym("par"), tps, eps, wcons, eargs, pats}), alSym("__xat_t15_pending"), alCons(pend, alMapGetOr(sm0, alSym("__xat_t15_pending"), nil)))
		return alSym(alCat(tname, ":", key)), xaeGenvWithStructs(g2, sm1)
	}
}

// Rejects `!dyn` anywhere inside a `dyn` effect argument with the Section 4.2 diagnostic.
// local
func xaeT18bChkNoDynEff(e any, tname string) bool {
	if (e == nil) {
		return true
	} else if symbolp(e) {
		if alEqual(stringDowncase(alStr(e)), "!dyn") {
			return xaeRaise(alCat("Type error: !dyn is not an effect argument of (dyn ", tname, ")"))
		} else {
			return true
		}
	} else if pairp(e) {
		xaeT18bChkNoDynEff(alHead(e), tname)
		return xaeT18bChkNoDynEff(alTail(e), tname)
	} else {
		return true
	}
}

// Parses `(= (Assoc) T)` inside a `dyn` spec into `(anm . T)`, or raises a malformed dyn diagnostic.
// local
func xaeT18bParseDynAssoc(x any, tname string) any {
	if (pairp(x) &&
		alTruthy(xaeCaseProperP(x)) &&
		(xaeProperListLenLoop(x, 0) == 3) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(x))), "=") &&
		pairp(alHead(alTail(x))) &&
		alTruthy(xaeCaseProperP(alHead(alTail(x)))) &&
		(xaeProperListLenLoop(alHead(alTail(x)), 0) == 1) &&
		symbolp(alHead(alHead(alTail(x)))) &&
		(!(alHead(alHead(alTail(x))) == nil))) {
		return alCons(stringDowncase(alStr(alHead(alHead(alTail(x))))), nth(2, x))
	} else {
		return xaeRaise(alCat("Type error: malformed dyn binding ", xaeFormatSexp(x), " in (dyn ", tname, ")"))
	}
}

// Walks `(cdr spec)` of `(Trait E ... (= (Assoc) T) ...)` into `(values eff-args assoc-binds)`.
// local
func xaeT18bParseDynItems(xs any, tname string, eacc any, aacc any, seen any, inAssoc bool) (any, any) {
	if (!pairp(xs)) {
		return reverse(eacc), reverse(aacc)
	} else {
		x := alHead(xs)
		if ((!alTruthy(inAssoc)) && alTruthy(xaeT18bEffArgP(x))) {
			xaeT18bChkNoDynEff(x, tname)
			return xaeT18bParseDynItems(alTail(xs), tname, alCons(x, eacc), aacc, seen, nil)
		} else if (pairp(x) &&
			symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "=")) {
			ab := xaeT18bParseDynAssoc(x, tname)
			if alHas(seen, alHead(ab)) {
				return xaeRaise(alCat("Type error: duplicate associated type binding ", alHead(ab), " in (dyn ", tname, ")"))
			} else {
				return xaeT18bParseDynItems(
					alTail(xs),
					tname,
					eacc,
					alCons(ab, aacc),
					alPut(seen, alHead(ab), true),
					true,
				)
			}
		} else {
			return xaeRaise(alCat("Type error: malformed dyn type (dyn (", tname, " ...))"))
		}
	}
}

// Parses a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `#(tname eff-args assoc-binds)`.
func xaeT18bParseDynSpec(spec any) any {
	if (symbolp(spec) && (!(spec == nil))) {
		return []any{stringDowncase(alStr(spec)), nil, nil}
	} else if (pairp(spec) &&
		alTruthy(xaeCaseProperP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		tname := stringDowncase(alStr(alHead(spec)))
		eargs, abinds := xaeT18bParseDynItems(alTail(spec), tname, nil, nil, map[any]any{}, nil)
		return []any{tname, eargs, abinds}
	} else {
		return xaeRaise(alCat("Type error: malformed dyn type (dyn ", xaeFormatSexp(spec), ")"))
	}
}

// Non-throwing version of `xae-t18b-parse-dyn-spec` for predicate and variance walkers; returns nil if malformed.
func xaeT18bTryParseDynSpec(spec any) any {
	if (symbolp(spec) && (!(spec == nil))) {
		return []any{stringDowncase(alStr(spec)), nil, nil}
	} else if (pairp(spec) &&
		alTruthy(xaeCaseProperP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		return xaeT18bTryDynItems(alTail(spec), stringDowncase(alStr(alHead(spec))), nil, nil, nil)
	} else {
		return nil
	}
}

// Non-throwing parser for `dyn-spec` trailing items.
// local
func xaeT18bTryDynItems(xs any, tname string, eacc any, aacc any, inAssoc bool) any {
	if (!pairp(xs)) {
		return []any{tname, reverse(eacc), reverse(aacc)}
	} else {
		x := alHead(xs)
		if ((!alTruthy(inAssoc)) && alTruthy(xaeT18bEffArgP(x))) {
			return xaeT18bTryDynItems(alTail(xs), tname, alCons(x, eacc), aacc, nil)
		} else if (pairp(x) &&
			alTruthy(xaeCaseProperP(x)) &&
			(xaeProperListLenLoop(x, 0) == 3) &&
			symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "=") &&
			pairp(alHead(alTail(x))) &&
			alTruthy(xaeCaseProperP(alHead(alTail(x)))) &&
			(xaeProperListLenLoop(alHead(alTail(x)), 0) == 1) &&
			symbolp(alHead(alHead(alTail(x)))) &&
			(!(alHead(alHead(alTail(x))) == nil))) {
			return xaeT18bTryDynItems(
				alTail(xs),
				tname,
				eacc,
				alCons(alCons(stringDowncase(alStr(alHead(alHead(alTail(x))))), nth(2, x)), aacc),
				true,
			)
		} else {
			return nil
		}
	}
}

// Validates bangs inside `(dyn ...)` for `xae-validate-type-expr-bangs-in`.
func xaeT18bValidateDynBangs(texpr any, args any) bool {
	if (!(pairp(args) && (alTail(args) == nil))) {
		return xaeRaise("Type error: dyn expects 1 type argument")
	} else {
		sp := xaeT18bParseDynSpec(alHead(args))
		return xaeT18bValidateDynAbindsBangs(alAt(sp, 2))
	}
}

// Validates bangs on every bound associated type `T` of a `dyn` spec (disallowing `!` inside).
// local
func xaeT18bValidateDynAbindsBangs(abinds any) bool {
	if (!pairp(abinds)) {
		return true
	} else {
		xaeValidateTypeExprBangsIn(alTail(alHead(abinds)), nil, nil)
		return xaeT18bValidateDynAbindsBangs(alTail(abinds))
	}
}

// True when any bound associated type in `(dyn ...)` carries a `!` uniqueness annotation.
func xaeT18bDynHasUniqueP(texpr any) bool {
	if (!(pairp(alTail(texpr)) && (alTail(alTail(texpr)) == nil))) {
		return nil
	} else {
		sp := xaeT18bTryParseDynSpec(alHead(alTail(texpr)))
		if (sp == nil) {
			return nil
		} else {
			return xaeT18bAbindsHaveUniqueP(alAt(sp, 2))
		}
	}
}

// Walks bound associated types checking `xae-type-has-unique-p`.
// local
func xaeT18bAbindsHaveUniqueP(abinds any) bool {
	if (!pairp(abinds)) {
		return nil
	} else if alTruthy(xaeTypeHasUniqueP(alTail(alHead(abinds)))) {
		return true
	} else {
		return xaeT18bAbindsHaveUniqueP(alTail(abinds))
	}
}

// Shape check for `(dyn ...)` inside `xae-type-expr-p`.
func xaeT18bDynTypeExprP(args any, smap any, tpset any) bool {
	return (pairp(args) &&
		(alTail(args) == nil) &&
		alTruthy(func() any {
			sp := xaeT18bTryParseDynSpec(alHead(args))
			return alAnd((!(sp == nil)), func() any { return xaeT18bAbindsTypeExprP(alAt(sp, 2), smap, tpset) })
		}()))
}

// Checks every bound associated type in `abinds` satisfies `xae-type-expr-p`.
// local
func xaeT18bAbindsTypeExprP(abinds any, smap any, tpset any) bool {
	if (!pairp(abinds)) {
		return true
	} else if alTruthy(xaeTypeExprP(alTail(alHead(abinds)), smap, tpset)) {
		return xaeT18bAbindsTypeExprP(alTail(abinds), smap, tpset)
	} else {
		return nil
	}
}

// Collects alias references inside bound associated types of `(dyn ...)`.
func xaeT18bAliasRefsDyn(texpr any, tpset any, smap any, acc any) any {
	if (!(pairp(alTail(texpr)) && (alTail(alTail(texpr)) == nil))) {
		return acc
	} else {
		sp := xaeT18bTryParseDynSpec(alHead(alTail(texpr)))
		if (sp == nil) {
			return acc
		} else {
			return xaeT18bAliasRefsAbinds(alAt(sp, 2), tpset, smap, acc)
		}
	}
}

// Accumulates alias references across `abinds`.
// local
func xaeT18bAliasRefsAbinds(abinds any, tpset any, smap any, acc any) any {
	if (!pairp(abinds)) {
		return acc
	} else {
		return xaeT18bAliasRefsAbinds(
			alTail(abinds),
			tpset,
			smap,
			xaeAliasRefsLoop(alTail(alHead(abinds)), tpset, smap, acc),
		)
	}
}

// Expands type aliases and effect-parameter substitutions inside `(dyn ...)` for `xae-expand-type-in`.
func xaeT18bExpandDynIn(texpr any, smap any, tpset any, submap any, visiting any, budget int64) (any, any, any) {
	args := alTail(texpr)
	if (!(pairp(args) && (alTail(args) == nil))) {
		return texpr, 1, budget
	} else {
		spec := alHead(args)
		if symbolp(spec) {
			return texpr, 1, budget
		} else if (!(pairp(spec) && alTruthy(xaeCaseProperP(spec)) && symbolp(alHead(spec)))) {
			return texpr, 1, budget
		} else {
			nitems, sz, b1 := xaeT18bExpandDynItems(alTail(spec), smap, tpset, submap, visiting, budget, nil, 1)
			return []any{alHead(texpr), alCons(alHead(spec), nitems)}, alWrap((1 + sz)), b1
		}
	}
}

// Expands effect arguments and `(= (A) T)` entries inside a `dyn` spec.
// local
func xaeT18bExpandDynItems(xs any, smap any, tpset any, submap any, visiting any, budget int64, acc any, sz int64) (any, any, any) {
	if (!pairp(xs)) {
		return reverse(acc), sz, budget
	} else {
		x := alHead(xs)
		if alTruthy(xaeT18bEffArgP(x)) {
			se0 := func() any { if symbolp(x) { return xaeSubstEff(x, submap) }; return xaeSubstEffElems(x, submap, nil) }()
			se := func() any { if (se0 == nil) { return alSym("!pure") }; return se0 }()
			return xaeT18bExpandDynItems(
				alTail(xs),
				smap,
				tpset,
				submap,
				visiting,
				budget,
				alCons(se, acc),
				alWrap((sz + 1)),
			)
		} else if (pairp(x) &&
			(xaeProperListLenLoop(x, 0) == 3) &&
			symbolp(alHead(x)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "=")) {
			et, esz, b1 := xaeExpandTypeIn(nth(2, x), smap, tpset, submap, visiting, budget)
			return xaeT18bExpandDynItems(
				alTail(xs),
				smap,
				tpset,
				submap,
				visiting,
				b1,
				alCons([]any{alHead(x), alHead(alTail(x)), et}, acc),
				alWrap((sz + esz)),
			)
		} else {
			return xaeT18bExpandDynItems(
				alTail(xs),
				smap,
				tpset,
				submap,
				visiting,
				budget,
				alCons(x, acc),
				alWrap((sz + 1)),
			)
		}
	}
}

// Module-flattens a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`).
func xaeT18bModRwDynSpec(spec any, tpset any, env any) any {
	if (symbolp(spec) && (!(spec == nil))) {
		return xaeModRwSym(spec, map[any]any{}, nil, env)
	} else if (pairp(spec) &&
		alTruthy(xaeCaseProperP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		return alCons(xaeModRwSym(alHead(spec), map[any]any{}, nil, env), xaeT18bModRwDynItems(alTail(spec), tpset, env, nil))
	} else {
		return spec
	}
}

// Module-flattens the effect and associated-type binding items of a `dyn-spec`.
// local
func xaeT18bModRwDynItems(xs any, tpset any, env any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		return xaeT18bModRwDynItems(
			alTail(xs),
			tpset,
			env,
			alCons(func() any {
				if (pairp(x) &&
					(xaeProperListLenLoop(x, 0) == 3) &&
					symbolp(alHead(x)) &&
					alEqual(stringDowncase(alStr(alHead(x))), "=") &&
					pairp(alHead(alTail(x))) &&
					symbolp(alHead(alHead(alTail(x))))) {
					return []any{
						alHead(x),
						[]any{xaeModRwSym(alHead(alHead(alTail(x))), map[any]any{}, nil, env)},
						xaeModRwType(nth(2, x), tpset, env),
					}
				} else {
					return x
				}
			}(), acc),
		)
	}
}

// Module-flattens a `(dyn ...)` type expression.
func xaeT18bModRwDynType(texpr any, tpset any, env any) any {
	if (pairp(alTail(texpr)) && (alTail(alTail(texpr)) == nil)) {
		return []any{alHead(texpr), xaeT18bModRwDynSpec(alHead(alTail(texpr)), tpset, env)}
	} else {
		return texpr
	}
}

// Module-flattens a `(pack-dyn spec expr)` expression.
func xaeT18bModRwPackDyn(hd any, args any, lex any, env any) any {
	if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) {
		return []any{
			hd,
			xaeT18bModRwDynSpec(alHead(args), xaeModEnvTpset(env), env),
			xaeModRwExpr(alHead(alTail(args)), lex, env),
		}
	} else {
		return alCons(hd, xaeModRwExprs(args, lex, env))
	}
}

// True when `texpr` mentions type parameter `tp` outside direct `(Assoc tp)` associated-type projections.
// local
func xaeT18bMentionsSelfP(texpr any, tp string, smap any) bool {
	if (symbolp(texpr) && (!(texpr == nil))) {
		return alEqual(stringDowncase(alStr(texpr)), tp)
	} else if (alTruthy(xaeT12QuoteTypeP(texpr)) || alTruthy(xaeSymBangP(texpr))) {
		return nil
	} else if (pairp(texpr) && symbolp(alHead(texpr)) && (!(alHead(texpr) == nil))) {
		hs := stringDowncase(alStr(alHead(texpr)))
		if ((!(xaeT15LookupAssoc(hs, smap) == nil)) &&
			pairp(alTail(texpr)) &&
			(alTail(alTail(texpr)) == nil) &&
			symbolp(alHead(alTail(texpr))) &&
			(!(alHead(alTail(texpr)) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(texpr)))), tp)) {
			return nil
		} else if alTruthy(xaeT15RecordHeadP(hs)) {
			return xaeT18bRecMentionsSelfP(alTail(texpr), tp, smap)
		} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
			return ((pairp(alTail(texpr)) && alTruthy(xaeT18bListMentionsSelfP(alHead(alTail(texpr)), tp, smap))) ||
				(pairp(alTail(texpr)) &&
					pairp(alTail(alTail(texpr))) &&
					alTruthy(xaeT18bMentionsSelfP(nth(2, texpr), tp, smap))))
		} else {
			return xaeT18bListMentionsSelfP(alTail(texpr), tp, smap)
		}
	} else if pairp(texpr) {
		return (alTruthy(xaeT18bMentionsSelfP(alHead(texpr), tp, smap)) ||
			alTruthy(xaeT18bMentionsSelfP(alTail(texpr), tp, smap)))
	} else {
		return nil
	}
}

// Checks whether any field type in a raw `(record ...)` body mentions `tp`.
// local
func xaeT18bRecMentionsSelfP(xs any, tp string, smap any) bool {
	if (!pairp(xs)) {
		return nil
	} else {
		f := alHead(xs)
		ft := func() any {
			if (pairp(f) && (xaeProperListLenLoop(f, 0) == 2)) {
				return alHead(alTail(f))
			} else if (pairp(f) && (xaeProperListLenLoop(f, 0) == 3)) {
				return nth(2, f)
			} else {
				return nil
			}
		}()
		if ((!(ft == nil)) && alTruthy(xaeT18bMentionsSelfP(ft, tp, smap))) {
			return true
		} else {
			return xaeT18bRecMentionsSelfP(alTail(xs), tp, smap)
		}
	}
}

// Checks whether any element in `xs` mentions `tp` outside direct associated-type projections.
// local
func xaeT18bListMentionsSelfP(xs any, tp string, smap any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaeT18bMentionsSelfP(alHead(xs), tp, smap)) {
		return true
	} else {
		return xaeT18bListMentionsSelfP(alTail(xs), tp, smap)
	}
}

// Returns nil when trait `tname` is object safe, or the exact Section 4.2 reason string when it is not.
// local
func xaeT18bObjSafeReason(tname string, smap any, seen any) any {
	trec := xaeLookupTrait(tname, smap)
	if (trec == nil) {
		return nil
	} else if alHas(seen, tname) {
		return nil
	} else {
		own := xaeT18bOwnSafeReason(trec, smap)
		if (!(own == nil)) {
			return own
		} else {
			return xaeT18bSupersObjSafeReason(alAt(trec, 3), smap, alPut(seen, tname, true))
		}
	}
}

// Rules O1 to O3 for one trait record alone (one type parameter, every method dispatching on Self and mentioning it
// nowhere else), or nil when it passes them.
// local
func xaeT18bOwnSafeReason(trec any, smap any) any {
	tps := xaeT15TrecTps(trec)
	ntps := xaeProperListLenLoop(tps, 0)
	if (!(ntps == 1)) {
		return alCat("it has ", alStr(ntps), " type parameters (dyn needs exactly one)")
	} else {
		return xaeT18bMethodsObjSafeReason(alAt(trec, 2), alHead(tps), smap)
	}
}

// Checks rules O2 and O3 across every method of a 1-parameter trait, returning the first failure reason or nil.
// local
func xaeT18bMethodsObjSafeReason(ms any, tp string, smap any) any {
	if (!pairp(ms)) {
		return nil
	} else {
		m := alHead(ms)
		mnm := alAt(m, 0)
		ps := alAt(m, 1)
		ret := alAt(m, 2)
		p0ok := (pairp(ps) &&
			pairp(alHead(ps)) &&
			pairp(alTail(alHead(ps))) &&
			symbolp(alHead(alTail(alHead(ps)))) &&
			(!(alHead(alTail(alHead(ps))) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(alHead(ps))))), tp))
		restPtys := func() any { if pairp(ps) { return xaeT15ParamTys(alTail(ps), nil) }; return nil }()
		if (!alTruthy(p0ok)) {
			return alCat("method ", mnm, " does not take Self as its first parameter")
		} else if (alTruthy(xaeT18bListMentionsSelfP(restPtys, tp, smap)) ||
			alTruthy(xaeT18bMentionsSelfP(ret, tp, smap))) {
			return alCat("method ", mnm, " mentions Self outside its receiver")
		} else {
			return xaeT18bMethodsObjSafeReason(alTail(ms), tp, smap)
		}
	}
}

// Checks rule O4 as the compiler does (`xa-trdyn-chk-supers`): every transitive supertrait, breadth-first with first-visit
// de-duplication, must take no effect parameters and pass O1 to O3 itself; the reason names the first one that fails.
// local
func xaeT18bSupersObjSafeReason(sups any, smap any, seen any) any {
	if (!pairp(sups)) {
		return nil
	} else {
		s := alHead(sups)
		trec := xaeLookupTrait(s, smap)
		if alHas(seen, s) {
			return xaeT18bSupersObjSafeReason(alTail(sups), smap, seen)
		} else if (pairp(xaeT18bTraitEps(s, smap)) ||
			(alTruthy(trec) && (!(xaeT18bOwnSafeReason(trec, smap) == nil)))) {
			return alCat("supertrait ", s, " is not object safe")
		} else {
			return xaeT18bSupersObjSafeReason(
				append(alTail(sups), func() any { if (trec == nil) { return nil }; return alAt(trec, 3) }()),
				smap,
				alPut(seen, s, true),
			)
		}
	}
}

// Enforces Section 4.2 object safety (O1-O4) on trait `tname`, raising the exact Trait error on failure.
func xaeT18bChkObjectSafe(tname string, smap any) bool {
	trec := xaeLookupTrait(tname, smap)
	if (trec == nil) {
		return xaeRaise(alCat("Type error: unknown trait ", tname, " in a dyn type"))
	} else {
		reason := xaeT18bObjSafeReason(tname, smap, map[any]any{})
		if (reason == nil) {
			return true
		} else {
			return xaeRaise(alCat("Trait error: trait ", tname, " is not object safe: ", reason))
		}
	}
}

// Returns canonical DFS pre-order trait list with first-visit deduplication starting from `tname`.
// local
func xaeT18bDfsTraits(tname string, smap any) any {
	ord, _ := xaeT18bDfsVisit(tname, smap, map[any]any{}, nil)
	return reverse(ord)
}

// Recursive DFS pre-order visitor collecting trait names in `acc` (reversed) with visited set `vis`.
// local
func xaeT18bDfsVisit(tname string, smap any, vis any, acc any) (any, any) {
	if alHas(vis, tname) {
		return acc, vis
	} else {
		trec := xaeLookupTrait(tname, smap)
		if (trec == nil) {
			return acc, vis
		} else {
			return xaeT18bDfsVisitList(alAt(trec, 3), smap, alPut(vis, tname, true), alCons(tname, acc))
		}
	}
}

// Visits each supertrait in `:super` declaration order, threading `vis` and `acc`.
// local
func xaeT18bDfsVisitList(sups any, smap any, vis any, acc any) (any, any) {
	if (!pairp(sups)) {
		return acc, vis
	} else {
		a1, v1 := xaeT18bDfsVisit(alHead(sups), smap, vis, acc)
		return xaeT18bDfsVisitList(alTail(sups), smap, v1, a1)
	}
}

// Returns canonical DFS pre-order vtable method slots `#(owner-tr mname arity)` for `(dyn tname)`.
func xaeT18bDynSlots(tname string, smap any) any {
	return xaeT18bCollectSlots(xaeT18bDfsTraits(tname, smap), smap, nil)
}

// Appends each trait's methods in declaration order across canonical trait list `trs`.
// local
func xaeT18bCollectSlots(trs any, smap any, acc any) any {
	if (!pairp(trs)) {
		return reverse(acc)
	} else {
		trec := xaeLookupTrait(alHead(trs), smap)
		return xaeT18bCollectSlots(
			alTail(trs),
			smap,
			func() any { if (trec == nil) { return acc }; return xaeT18bAppendMslots(alHead(trs), alAt(trec, 2), acc) }(),
		)
	}
}

// Prepends `#(owner-tr mname arity)` for each method record in `ms` onto `acc`.
// local
func xaeT18bAppendMslots(tr string, ms any, acc any) any {
	if (!pairp(ms)) {
		return acc
	} else {
		m := alHead(ms)
		return xaeT18bAppendMslots(tr, alTail(ms), alCons([]any{tr, alAt(m, 0), alAt(m, 5)}, acc))
	}
}

// Finds the 0-based vtable slot index of method `(want-tr, mname)` in `(dyn dyn-tr)`, or -1 if absent.
func xaeT18bDynMethodSlot(dynTr string, wantTr string, mname string, smap any) int64 {
	return xaeT18bFindSlot(xaeT18bDynSlots(dynTr, smap), wantTr, mname, 0)
}

// Linear search over canonical vtable slots for `(want-tr, mname)`.
// local
func xaeT18bFindSlot(slots any, wantTr string, mname string, idx int64) int64 {
	if (!pairp(slots)) {
		return -1
	} else {
		s := alHead(slots)
		if (alEqual(alAt(s, 0), wantTr) && alEqual(alAt(s, 1), mname)) {
			return idx
		} else {
			return xaeT18bFindSlot(alTail(slots), wantTr, mname, alWrap((idx + 1)))
		}
	}
}

// Collects map `anm -> owner-tr` of all associated types declared by `tname` and its transitive supertraits.
// local
func xaeT18bAllDynAssocs(tname string, smap any) any {
	return xaeT18bAllAssocsLoop(xaeT18bDfsTraits(tname, smap), smap, map[any]any{})
}

// Inserts each trait's associated types into `acc`.
// local
func xaeT18bAllAssocsLoop(trs any, smap any, acc any) any {
	if (!pairp(trs)) {
		return acc
	} else {
		trec := xaeLookupTrait(alHead(trs), smap)
		return xaeT18bAllAssocsLoop(
			alTail(trs),
			smap,
			func() any { if (trec == nil) { return acc }; return xaeT18bPutAssocs(xaeT15TrecAssocs(trec), alHead(trs), acc) }(),
		)
	}
}

// Records each associated type vector `#(anm bounds)` under `anm -> owner-tr`.
// local
func xaeT18bPutAssocs(as any, tr string, acc any) any {
	if (!pairp(as)) {
		return acc
	} else {
		return xaeT18bPutAssocs(alTail(as), tr, alPut(acc, alAt(alHead(as), 0), tr))
	}
}

// Builds lowercase lookup map from `((anm . T) ...)` assoc bindings.
// local
func xaeT18bAbindMap(abinds any, acc any) any {
	if (!pairp(abinds)) {
		return acc
	} else {
		return xaeT18bAbindMap(alTail(abinds), alPut(acc, alHead(alHead(abinds)), alTail(alHead(abinds))))
	}
}

// Checks that every associated type in `abinds` belongs to `amap` and every used associated type is bound.
func xaeT18bChkDynAssocs(tname string, abinds any, smap any) bool {
	amap := xaeT18bAllDynAssocs(tname, smap)
	bmap := xaeT18bAbindMap(abinds, map[any]any{})
	xaeT18bChkAbindsKnown(abinds, amap, tname)
	return xaeT18bChkDynAssocsTrs(xaeT18bDfsTraits(tname, smap), tname, amap, bmap, smap)
}

// Rejects any `(= (Assoc) T)` binding in `(dyn tname)` whose `Assoc` is not declared by `tname` or a supertrait.
// local
func xaeT18bChkAbindsKnown(abinds any, amap any, tname string) bool {
	if (!pairp(abinds)) {
		return true
	} else if (!(alHas(amap, alHead(alHead(abinds))))) {
		return xaeRaise(alCat("Type error: trait ", tname, " has no associated type ", alHead(alHead(abinds))))
	} else {
		return xaeT18bChkAbindsKnown(alTail(abinds), amap, tname)
	}
}

// Checks every method across `trs` binds every associated type it mentions in `bmap`.
// local
func xaeT18bChkDynAssocsTrs(trs any, root string, amap any, bmap any, smap any) bool {
	if (!pairp(trs)) {
		return true
	} else {
		trec := xaeLookupTrait(alHead(trs), smap)
		if (trec == nil) {
			_ = true
		} else {
			xaeT18bChkDynAssocsMs(alAt(trec, 2), root, amap, bmap)
		}
		return xaeT18bChkDynAssocsTrs(alTail(trs), root, amap, bmap, smap)
	}
}

// Checks every method record in `ms` for unbound associated types referenced in params or return type.
// local
func xaeT18bChkDynAssocsMs(ms any, root string, amap any, bmap any) bool {
	if (!pairp(ms)) {
		return true
	} else {
		m := alHead(ms)
		mnm := alAt(m, 0)
		u1 := xaeT18bFirstUnboundAssoc(xaeT15ParamTys(alAt(m, 1), nil), amap, bmap)
		u2 := func() any { if (u1 == nil) { return xaeT18bFirstUnboundAssoc(alAt(m, 2), amap, bmap) }; return u1 }()
		if (!(u2 == nil)) {
			return xaeRaise(alCat("Type error: (dyn ", root, ") must bind associated type ", u2, " used by method ", mnm, "; write (dyn (", root, " (= (", u2, ") T)))"))
		} else {
			return xaeT18bChkDynAssocsMs(alTail(ms), root, amap, bmap)
		}
	}
}

// Finds the first associated type in `amap` referenced in `x` that is absent from `bmap`.
// local
func xaeT18bFirstUnboundAssoc(x any, amap any, bmap any) any {
	if (symbolp(x) && (!(x == nil))) {
		low := stringDowncase(alStr(x))
		if (alHas(amap, low) && (!(alHas(bmap, low)))) {
			return low
		} else {
			return nil
		}
	} else if pairp(x) {
		h := xaeT18bFirstUnboundAssoc(alHead(x), amap, bmap)
		if (!(h == nil)) {
			return h
		} else {
			return xaeT18bFirstUnboundAssoc(alTail(x), amap, bmap)
		}
	} else {
		return nil
	}
}

// Validates a `(dyn ...)` type expression (syntax, `!dyn` ban, effect vars, bound types, and when traits are loaded,
// object safety, effect arg count, and associated type bindings).
func xaeT18bValidateDynType(args any, smap any, tpset any, effset any) bool {
	if (!(pairp(args) && (alTail(args) == nil))) {
		return xaeRaise("Type error: dyn expects 1 type argument")
	} else {
		sp := xaeT18bParseDynSpec(alHead(args))
		tname := alAt(sp, 0)
		eargs := alAt(sp, 1)
		abinds := alAt(sp, 2)
		_ea := xaeT18bChkEffArgList(eargs, effset, alCat("(dyn ", tname, ")"))
		_ab := xaeT18bValidateAbindTys(abinds, smap, tpset, effset)
		trec := xaeLookupTrait(tname, smap)
		if (trec == nil) {
			return true
		} else {
			wantE := xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0)
			gotE := xaeProperListLenLoop(eargs, 0)
			if (gotE > wantE) {
				return xaeRaise(alCat("Type error: (dyn ", tname, ") expects at most ", alStr(wantE), " effect arguments, got ", alStr(gotE)))
			} else {
				xaeT18bChkObjectSafe(tname, smap)
				return xaeT18bChkDynAssocs(tname, abinds, smap)
			}
		}
	}
}

// Validates each bound type `T` in `abinds` with `xae-validate-type-expr`.
// local
func xaeT18bValidateAbindTys(abinds any, smap any, tpset any, effset any) bool {
	if (!pairp(abinds)) {
		return true
	} else {
		xaeValidateTypeExpr(alTail(alHead(abinds)), smap, tpset, effset, true, nil)
		return xaeT18bValidateAbindTys(alTail(abinds), smap, tpset, effset)
	}
}

// Validates a `(pack-dyn spec expr)` expression during `xae-validate-expr-types` (a T21A.6 impl-key marker may follow).
func xaeT18bValidatePackDynExpr(args any, smap any, tpset any, effset any) bool {
	if (!(pairp(args) &&
		pairp(alTail(args)) &&
		((alTail(alTail(args)) == nil) || (!(alEqual(xaeT21nPackOkey(args), "")))))) {
		return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
	} else {
		xaeT18bValidateDynType([]any{alHead(args)}, smap, tpset, effset)
		return xaeValidateExprTypes(alHead(alTail(args)), smap, tpset, effset)
	}
}

// Normalizes `(dyn spec)` into runtime guard descriptor `"dyn:<tname>"`.
func xaeT18bNormDyn(typ any, smap any) string {
	if (pairp(alTail(typ)) && (alTail(alTail(typ)) == nil)) {
		sp := xaeT18bTryParseDynSpec(alHead(alTail(typ)))
		if (sp == nil) {
			return "vec"
		} else {
			return alCat("dyn:", alAt(sp, 0))
		}
	} else {
		return "vec"
	}
}

// Tag text after `__struct_ dyn:` of a dyn over trait `tname`, the compiler's nominal (`xa-trdyn-nom-name`): a plain
// name (non-empty, not `|`-led, no `|(`) as is, any other length-prefixed as `|<len>:<tname>`, so a printed dyn value
// is identical in both engines.
func xaeT18bDynNom(tname string) string {
	if ((alLen(tname) > 0) && (!(alAt(tname, 0) == 124)) && (stringFind(tname, "|(", 0) < 0)) {
		return tname
	} else {
		return alCat("|", alStr(alLen(tname)), ":", tname)
	}
}

// Trait name of the tag text after `__struct_ dyn:` (`xae-t18b-dyn-nom` inverted).
func xaeT18bDynUnnom(s string) string {
	c := func() any { if ((alLen(s) > 2) && (alAt(s, 0) == 124)) { return stringFind(s, ":", 1) }; return -1 }()
	n := func() any { if (c > 1) { return xaeParseUintLoop(s, 1, c, 0) }; return -1 }()
	if ((n >= 0) && (n <= alWrap((alLen(s) - alWrap((c + 1)))))) {
		return alSub(s, alWrap((c + 1)), alWrap((c + alWrap((1 + n)))))
	} else {
		return s
	}
}

// Runtime guard for `"dyn:<tname>"`: plain vector of length `N + 2` with exact slot-0 tag
// `|__struct_ dyn:<nom>|`, `<nom>` the `xae-t18b-dyn-nom` spelling of `tname`.
func xaeT18bDynOkP(pt string, v any, smap any) bool {
	tname := alSub(pt, 4, alLen(pt))
	slots := xaeT18bDynSlots(tname, smap)
	tag := alSym(alCat("__struct_ dyn:", xaeT18bDynNom(tname)))
	return (alTruthy(xaePlainVecP(v)) &&
		(alLen(v) == alWrap((xaeProperListLenLoop(slots, 0) + 2))) &&
		alEq(alAt(v, 0), tag))
}

// True when runtime value `v` is a plain vector carrying a `|__struct_ dyn:<trait>|` tag in slot 0.
func xaeT18bDynValP(v any) bool {
	return (alTruthy(xaePlainVecP(v)) &&
		(alLen(v) >= 2) &&
		symbolp(alAt(v, 0)) &&
		alTruthy(xaeStrPfxP(stringDowncase(alStr(alAt(v, 0))), "__struct_ dyn:")))
}

// Runtime dispatch for calling trait method `(tr, m)` on a `dyn` value `dval`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18bDispDyn(dval any, tr string, m string, argVals any, smap any, genv any, d int64) any {
	tags := stringDowncase(alStr(alAt(dval, 0)))
	dynTr := xaeT18bDynUnnom(alSub(tags, 14, alLen(tags)))
	sidx := xaeT18bDynMethodSlot(dynTr, tr, m, smap)
	if (sidx < 0) {
		return xaeRaise(alCat("Type error: type (dyn ", dynTr, ") does not implement trait ", tr, " (calling trait method ", m, ")"))
	} else if (alWrap((2 + sidx)) >= alLen(dval)) {
		return xaeRaise("Runtime type error")
	} else {
		return xaeApplyTailD(alAt(dval, alWrap((2 + sidx))), argVals, genv, d)
	}
}

// Generates thunk parameter symbols `(_a1 _a2 ...)` for the `k` non-receiver parameters of a method.
// local
func xaeT18bThunkArgSyms(k int64, i int64, acc any) any {
	if (i > k) {
		return reverse(acc)
	} else {
		return xaeT18bThunkArgSyms(k, alWrap((i + 1)), alCons(alSym(alCat("_a", alStr(i))), acc))
	}
}

// Generates a list of `k` zeros (unconstrained parameter guard slots for thunk extra args).
// local
func xaeT18bZeroList(k int64, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaeT18bZeroList(alWrap((k - 1)), alCons(0, acc))
	}
}

// Builds the interpreter closure thunks for every canonical DFS vtable slot of `(dyn tname)` on receiver `self-val`;
// a non-empty `okey` (the static impl key of a newtype operand, T21A.6) replaces run-time impl resolution, and a slot
// whose parameterized-impl method has a specialization in `ospecs` (xae-t21n-pack-slot-fn) calls it instead of the
// generic impl method. Such a slot runs only the run-time element check of its check marker (xae-t21n-pack-slot-chk,
// the positions bound to bare template variables): the static pass emits the specialization list only after checking
// every constraint of the instantiation at the operand's static type (xae-t21n-chk-pack) at a closed binding or over
// an erased element (xae-t21n-pack-tr-specs), while the erased value would show a run-time check only the newtype's
// base type (wrongly rejecting `(pack-dyn W (list u))` for a `UserId` u when only `UserId`, not `i64`, implements W).
// local
func xaeT18bBuildThunks(slots any, tname string, selfVal any, smap any, genv any, okey string, ospecs any, acc any) any {
	if (!pairp(slots)) {
		return reverse(acc)
	} else {
		sl := alHead(slots)
		otr := alAt(sl, 0)
		mnm := alAt(sl, 1)
		ar := alAt(sl, 2)
		rkey := func() any { if alEqual(okey, "") { return xaeTraitResolveVal(otr, selfVal, smap) }; return okey }()
		sfn := func() any { if ((rkey == nil) || (!pairp(ospecs))) { return nil }; return xaeT21nPackSlotFn(ospecs, otr, rkey, mnm) }()
		if (rkey == nil) {
			return xaeRaise(alCat("Type error: type ", xaeTraitValTyname(selfVal, smap), " does not implement trait ", otr))
		} else {
			_pc := func() any { if (sfn == nil) { return xaeTraitParChk(otr, rkey, selfVal, smap) }; return xaeT21nPackSlotChk(ospecs, otr, rkey, selfVal, smap) }()
			callee := func() any { if (sfn == nil) { return xaeImplFnSym(otr, rkey, mnm) }; return sfn }()
			fn := alGet(xaeGenvBindings(genv), callee)
			if (!alTruthy(functionp(fn))) {
				return xaeRaise(alCat("Type error: impl of trait ", otr, " for type ", rkey, " defines no method ", mnm))
			} else {
				extras := xaeT18bThunkArgSyms(alWrap((ar - 1)), 1, nil)
				params := alCons(alSym("_d"), extras)
				body := []any{alCons(callee, alCons([]any{alSym("__xae_b_vec-ref"), alSym("_d"), 1}, extras))}
				ptypes := alCons(alCat("dyn:", tname), xaeT18bZeroList(alWrap((ar - 1)), nil))
				clo := xaeMakeCloT(
					params,
					body,
					nil,
					genv,
					alCat("__xat_dyn_", tname, "_", rkey, "_", mnm),
					nil,
					nil,
					nil,
					ptypes,
					nil,
				)
				return xaeT18bBuildThunks(alTail(slots), tname, selfVal, smap, genv, okey, ospecs, alCons(clo, acc))
			}
		}
	}
}

// Runtime check on concrete impl effects and associated types at `pack-dyn` (catches top-level mismatches pre-call).
// local
func xaeT18bRtChkPack(tname string, spec any, eargs any, abinds any, selfVal any, smap any, okey string) bool {
	rkey := func() any { if alEqual(okey, "") { return xaeTraitResolveVal(tname, selfVal, smap) }; return okey }()
	eps := xaeT18bTraitEps(tname, smap)
	vars := xaeT18bTraitVars(tname, smap)
	padded := xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0))
	ierec := func() any { if (rkey == nil) { return nil }; return alGet(smap, alSym(alCat("__impl_eff:", tname, ":", rkey))) }()
	specStr := stringDowncase(xaeFormatSexp([]any{alSym("dyn"), spec}))
	if ((!(ierec == nil)) && alEq(alAt(ierec, 0), alSym("conc"))) {
		xaeT18bChkPackEffsLoop(eps, vars, alAt(ierec, 1), padded, tname, rkey, specStr)
	} else {
		_ = true
	}
	if ((!(rkey == nil)) && pairp(abinds)) {
		amap := xaeT18bAllDynAssocs(tname, smap)
		return xaeT18bRtChkPackAssocs(abinds, amap, tname, rkey, specStr, smap)
	} else {
		return true
	}
}

// Checks concrete impl associated-type bindings against `abinds` at runtime `pack-dyn`.
// local
func xaeT18bRtChkPackAssocs(abinds any, amap any, tname string, rkey string, specStr string, smap any) bool {
	if (!pairp(abinds)) {
		return true
	} else {
		anm := alHead(alHead(abinds))
		reqTy := xaeExpandType(alTail(alHead(abinds)), smap, map[any]any{}, map[any]any{}, map[any]any{})
		otr := alMapGetOr(amap, anm, tname)
		ikey := xaeTraitResolveName(otr, rkey, smap)
		im := func() any { if (ikey == nil) { return nil }; return alGet(smap, alSym(alCat("__impl_at:", otr, ":", ikey))) }()
		gotRaw := func() any { if (im == nil) { return nil }; return alGet(im, anm) }()
		if ((!(gotRaw == nil)) && (!(alTruthy(xaeT15HasOpenTyP(gotRaw, map[any]any{}, smap))))) {
			gotTy := xaeExpandType(gotRaw, smap, map[any]any{}, map[any]any{}, map[any]any{})
			if (!(alEqual(stringDowncase(xaeFormatSexp(gotTy)), stringDowncase(xaeFormatSexp(reqTy))))) {
				return xaeRaise(alCat("Type error: pack-dyn: impl ", tname, " for ", rkey, " binds ", anm, " to ", stringDowncase(xaeFormatSexp(gotTy)), ", but ", specStr, " requires ", stringDowncase(xaeFormatSexp(reqTy))))
			} else {
				return xaeT18bRtChkPackAssocs(alTail(abinds), amap, tname, rkey, specStr, smap)
			}
		} else {
			return xaeT18bRtChkPackAssocs(alTail(abinds), amap, tname, rkey, specStr, smap)
		}
	}
}

// Evaluates `(pack-dyn dyn-spec expr)` into `#(|__struct_ dyn:<trait>| self th1 ... thN)`; the T21A.6 pass may
// append an unforgeable impl-key marker for a newtype operand (`xae-t21n-pack-okey`).
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT18bEvalPackDynD(args any, lenv any, genv any, d int64) (any, any) {
	if (!(pairp(args) &&
		pairp(alTail(args)) &&
		((alTail(alTail(args)) == nil) || (!(alEqual(xaeT21nPackOkey(args), "")))))) {
		return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
	} else {
		smap := xaeGenvStructs(genv)
		spec := alHead(args)
		sp := xaeT18bParseDynSpec(spec)
		tname := alAt(sp, 0)
		eargs := alAt(sp, 1)
		abinds := alAt(sp, 2)
		_os := xaeT18bChkObjectSafe(tname, smap)
		_ab := xaeT18bChkDynAssocs(tname, abinds, smap)
		wantE := xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0)
		if (xaeProperListLenLoop(eargs, 0) > wantE) {
			return xaeRaise(alCat("Type error: (dyn ", tname, ") expects at most ", alStr(wantE), " effect arguments"))
		} else {
			selfVal, ng1 := xaeEvalNtD(alHead(alTail(args)), lenv, genv, d)
			smap1 := xaeGenvStructs(ng1)
			slots := xaeT18bDynSlots(tname, smap1)
			okey := xaeT21nPackOkey(args)
			thunks := xaeT18bBuildThunks(slots, tname, selfVal, smap1, ng1, okey, xaeT21nPackOspecs(args), nil)
			_rc := xaeT18bRtChkPack(tname, spec, eargs, abinds, selfVal, smap1, okey)
			tag := alSym(alCat("__struct_ dyn:", xaeT18bDynNom(tname)))
			return alApply(vec, alCons(tag, alCons(selfVal, thunks))), ng1
		}
	}
}

// Checks impl effect list `got-nfs` against required `req-es` per effect parameter and variance for `pack-dyn`.
// local
func xaeT18bChkPackEffsLoop(eps any, vars any, gotNfs any, reqEs any, tname string, cstr string, specStr string) bool {
	if ((!pairp(eps)) || (!pairp(reqEs))) {
		return true
	} else {
		ep := alHead(eps)
		v := func() any { if pairp(vars) { return alHead(vars) }; return alSym("inv") }()
		gnf := func() any { if pairp(gotNfs) { return alHead(gotNfs) }; return nil }()
		rnf := xaeT18bNormEff(alHead(reqEs), map[any]any{})
		if (alTruthy(xaeT18bNfHasVarP(gnf)) ||
			alTruthy(xaeT18bNfHasVarP(rnf)) ||
			alTruthy(xaeT18bEffVarOkP(gnf, rnf, v))) {
			return xaeT18bChkPackEffsLoop(
				alTail(eps),
				func() any { if pairp(vars) { return alTail(vars) }; return nil }(),
				func() any { if pairp(gotNfs) { return alTail(gotNfs) }; return nil }(),
				alTail(reqEs),
				tname,
				cstr,
				specStr,
			)
		} else {
			return xaeRaise(alCat("Type error: pack-dyn: impl ", tname, " for ", cstr, " has effects ", xaeT18bFmtEff(gnf), " incompatible with ", specStr, " (", xaeT18bVarName(v), " effect parameter ", ep, ")"))
		}
	}
}

// Checks impl effect list `got-nfs` against required `req-es` for a `:where` call constraint (Section 3.2 rule 12).
// local
func xaeT18bChkWhereEffsLoop(eps any, vars any, gotNfs any, reqEs any, tname string, cstr string, fnm string) bool {
	if ((!pairp(eps)) || (!pairp(reqEs))) {
		return true
	} else {
		ep := alHead(eps)
		v := func() any { if pairp(vars) { return alHead(vars) }; return alSym("inv") }()
		gnf := func() any { if pairp(gotNfs) { return alHead(gotNfs) }; return nil }()
		rnf := xaeT18bNormEff(alHead(reqEs), map[any]any{})
		if (alTruthy(xaeT18bNfHasVarP(gnf)) ||
			alTruthy(xaeT18bNfHasVarP(rnf)) ||
			alTruthy(xaeT18bEffVarOkP(gnf, rnf, v))) {
			return xaeT18bChkWhereEffsLoop(
				alTail(eps),
				func() any { if pairp(vars) { return alTail(vars) }; return nil }(),
				func() any { if pairp(gotNfs) { return alTail(gotNfs) }; return nil }(),
				alTail(reqEs),
				tname,
				cstr,
				fnm,
			)
		} else {
			return xaeRaise(alCat("Type error: impl ", tname, " for ", cstr, " has effects ", xaeT18bFmtEff(gnf), " incompatible with ", xaeT18bFmtEff(rnf), " required by ", fnm, " (", xaeT18bVarName(v), " effect parameter ", ep, ")"))
		}
	}
}

// Matches concrete raw type `cty` against a single impl pattern `pat`, returning `(values ok binds)`.
// local
func xaeT18bMatchPat(pat any, cty any, binds any) any {
	k := alAt(pat, 0)
	if alEq(k, alSym("var")) {
		return alValues(true, alPut(binds, alAt(pat, 1), cty))
	} else if alEq(k, alSym("conc")) {
		if (symbolp(cty) && (!(cty == nil)) && alEqual(stringDowncase(alStr(cty)), alAt(pat, 1))) {
			return alValues(true, binds)
		} else {
			return alValues(nil, binds)
		}
	} else if alEq(k, alSym("ctor")) {
		if (pairp(cty) &&
			symbolp(alHead(cty)) &&
			(!(alHead(cty) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(cty))), alAt(pat, 1)) &&
			(xaeProperListLenLoop(alTail(cty), 0) == xaeProperListLenLoop(alAt(pat, 2), 0))) {
			return alValues(true, xaeT18bZipBinds(alAt(pat, 2), alTail(cty), binds))
		} else {
			return alValues(nil, binds)
		}
	} else {
		return alValues(nil, binds)
	}
}

// Binds each pattern variable name in `vars` to the corresponding concrete type argument in `args`.
func xaeT18bZipBinds(vars any, args any, binds any) any {
	if ((!pairp(vars)) || (!pairp(args))) {
		return binds
	} else {
		return xaeT18bZipBinds(alTail(vars), alTail(args), alPut(binds, alHead(vars), alHead(args)))
	}
}

// Matches a tuple of concrete types `ctys` against pattern tuple `pats`.
// local
func xaeT18bMatchPats(pats any, ctys any, binds any) any {
	if ((pats == nil) && (ctys == nil)) {
		return alValues(true, binds)
	} else if ((pats == nil) || (ctys == nil)) {
		return alValues(nil, binds)
	} else {
		ok, b1 := xaeT18bMatchPat(alHead(pats), alHead(ctys), binds)
		if alTruthy(ok) {
			return xaeT18bMatchPats(alTail(pats), alTail(ctys), b1)
		} else {
			return alValues(nil, binds)
		}
	}
}

// Finds the matching registered impl entry `(values key binds abinds)` for `(tname, ctys)` in `smap`.
// local
func xaeT18bFindImplEntry(tname string, ctys any, smap any) any {
	hit := xaeT18bFindInPats(alMapGetOr(smap, alSym(alCat("__impl_pats:", tname)), nil), ctys)
	if (!(hit == nil)) {
		return hit
	} else if (pairp(ctys) && (alTail(ctys) == nil) && symbolp(alHead(ctys)) && (!(alHead(ctys) == nil))) {
		rk := xaeTraitResolveName(tname, stringDowncase(alStr(alHead(ctys))), smap)
		if (rk == nil) {
			return nil
		} else {
			return []any{
				rk,
				map[any]any{},
				alMapGetOr(smap, alSym(alCat("__impl_at:", tname, ":", rk)), map[any]any{}),
			}
		}
	} else if (pairp(ctys) && (alTail(ctys) == nil) && pairp(alHead(ctys)) && symbolp(alHead(alHead(ctys)))) {
		hd := stringDowncase(alStr(alHead(alHead(ctys))))
		rk := xaeTraitResolveName(tname, hd, smap)
		if (rk == nil) {
			return nil
		} else {
			return []any{
				rk,
				map[any]any{},
				alMapGetOr(smap, alSym(alCat("__impl_at:", tname, ":", rk)), map[any]any{}),
			}
		}
	} else {
		return nil
	}
}

// Scans `__impl_pats` entries for one matching `ctys`, returning `#(key binds abinds)` or nil.
// local
func xaeT18bFindInPats(entries any, ctys any) any {
	if (!pairp(entries)) {
		return nil
	} else {
		e := alHead(entries)
		ok, b := xaeT18bMatchPats(alAt(e, 1), ctys, map[any]any{})
		if alTruthy(ok) {
			return []any{alAt(e, 0), b, alAt(e, 3)}
		} else {
			return xaeT18bFindInPats(alTail(entries), ctys)
		}
	}
}

// Resolves `Eff(tname, ctys)` as `(t . norm-eff-list)` when an impl matches, or `nil` when no impl exists.
func xaeT18bEffOf(tname string, ctys any, smap any, depth int64) any {
	if (depth > 16) {
		return nil
	} else {
		hit := xaeT18bFindImplEntry(tname, ctys, smap)
		if (hit == nil) {
			return nil
		} else {
			key := alAt(hit, 0)
			tbinds := alAt(hit, 1)
			ierec := alGet(smap, alSym(alCat("__impl_eff:", tname, ":", key)))
			want := xaeProperListLenLoop(xaeT18bTraitEps(tname, smap), 0)
			if (ierec == nil) {
				return alCons(true, xaeT18bEmptyEffLists(want, nil))
			} else if alEq(alAt(ierec, 0), alSym("conc")) {
				return alCons(true, alAt(ierec, 1))
			} else {
				wcons := alAt(ierec, 3)
				rawEa := alAt(ierec, 4)
				esub := xaeT18bSolveParEsub(wcons, tbinds, smap, alWrap((depth + 1)), map[any]any{})
				return alCons(true, xaeT18bEvalEffList(rawEa, esub, nil))
			}
		}
	}
}

// Builds a list of `n` empty (`!pure`) normalized effect lists.
// local
func xaeT18bEmptyEffLists(n int64, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaeT18bEmptyEffLists(alWrap((n - 1)), alCons(nil, acc))
	}
}

// Evaluates each effect argument in `eargs` under `esub` into normalized cap lists.
// local
func xaeT18bEvalEffList(eargs any, esub any, acc any) any {
	if (!pairp(eargs)) {
		return reverse(acc)
	} else {
		return xaeT18bEvalEffList(alTail(eargs), esub, alCons(xaeT18bNormEff(alHead(eargs), esub), acc))
	}
}

// Solves determined effect parameters of a parameterized impl from its `:where` constraints via `xae-t18b-eff-of`.
// local
func xaeT18bSolveParEsub(wcons any, tbinds any, smap any, depth int64, acc any) any {
	if (!pairp(wcons)) {
		return acc
	} else {
		c := alHead(wcons)
		if (!(alEq(alAt(c, 0), alSym("trait")))) {
			return xaeT18bSolveParEsub(alTail(wcons), tbinds, smap, depth, acc)
		} else {
			targs, eargs, _ := xaeT18bSplitEffArgs(alAt(c, 2))
			tr := alAt(c, 1)
			subTargs := xaeT15SubstManyList(targs, tbinds, nil)
			effs := xaeT18bEffOf(tr, subTargs, smap, depth)
			return xaeT18bSolveParEsub(
				alTail(wcons),
				tbinds,
				smap,
				depth,
				func() any { if (effs == nil) { return acc }; return xaeT18bBindEffVars(eargs, alTail(effs), acc) }(),
			)
		}
	}
}

// Unions resolved effect lists into `acc` for each bare effect variable in `eargs`.
// local
func xaeT18bBindEffVars(eargs any, effs any, acc any) any {
	if ((!pairp(eargs)) || (!pairp(effs))) {
		return acc
	} else {
		ea := alHead(eargs)
		return xaeT18bBindEffVars(
			alTail(eargs),
			alTail(effs),
			func() any {
				if alTruthy(xaeT18bEffAtomP(ea)) {
					low := stringDowncase(alStr(ea))
					base := alSub(low, 1, alLen(low))
					if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base))) {
						return acc
					} else {
						return alPut(acc, low, xaeT18bInsertAll(alHead(effs), alMapGetOr(acc, low, nil)))
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Audits a parameterized or plain `impl` during `xae-xat-audit-top-form`, passing the impl's `effset` to its methods.
func xaeT18bAuditTopImpl(args any, smap any) bool {
	if (!pairp(args)) {
		return true
	} else {
		isp := alAnd(
			xaeT15ImplParFormP(args),
			func() any {
				return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
			},
		)
		items := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
		if alTruthy(isp) {
			_, eps, _, _ := xaeParseFnTparamsLoop(alHead(args), "impl", map[any]any{}, nil, nil, nil)
			return xaeT18bAuditImplDefs(items, xaeTparamSet(eps, map[any]any{}), smap)
		} else {
			return xaeT18bAuditImplDefs(items, map[any]any{}, smap)
		}
	}
}

// Audits each `(def ...)` inside an impl using the enclosing impl's `effset`.
// local
func xaeT18bAuditImplDefs(dfs any, effset any, smap any) bool {
	if (!pairp(dfs)) {
		return true
	} else {
		d := alHead(dfs)
		if (pairp(d) &&
			alTruthy(xaeImplDefHeadP(alHead(d))) &&
			pairp(alTail(d)) &&
			pairp(alTail(alTail(d))) &&
			pairp(alTail(alTail(alTail(d))))) {
			dargs := alTail(d)
			params := alHead(alTail(dargs))
			tpset := xaeImplicitTpset(smap)
			after := alTail(alTail(dargs))
			hasRet := xaeReturnArrowP(after)
			rpair := func() any { if alTruthy(hasRet) { return xaeSplitRetRefinement(alHead(alTail(after)), smap, tpset) }; return alCons(nil, nil) }()
			rty := func() any { if alTruthy(hasRet) { return xaeXatDeclTyname(alHead(rpair), tpset, smap) }; return "" }()
			after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
			rem := xaeSplitDefunCap(after1, effset)
			cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
			reqs := append(xaeXatParamPreds(params, nil), alAt(cinfo, 0))
			ens := func() any { if (alTail(rpair) == nil) { return alAt(cinfo, 1) }; return alCons(alTail(rpair), alAt(cinfo, 1)) }()
			sh0 := xaeXatShadowParams(params, map[any]any{}, tpset, smap)
			xaeXatAuditDefParts(alAt(cinfo, 3), reqs, ens, alAt(cinfo, 2), sh0, rty, smap, true)
		} else {
			_ = true
		}
		return xaeT18bAuditImplDefs(alTail(dfs), effset, smap)
	}
}

// Fast-path gate: true only when the program mentions `dyn`, `pack-dyn`, or any effect-parameterized trait.
// local
func xaeT18bProgNeedsAuditP(forms any, smap any) bool {
	return (alTruthy(xaeT18bSmapHasEffTraitP(mapKeys(smap))) || alTruthy(xaeT18bFormsMentionDynP(forms)))
}

// Checks whether `smap` holds any `__trait_eff:*` key.
// local
func xaeT18bSmapHasEffTraitP(ks any) bool {
	if (!pairp(ks)) {
		return nil
	} else if alTruthy(xaeStrPfxP(alStr(alHead(ks)), "__trait_eff:")) {
		return true
	} else {
		return xaeT18bSmapHasEffTraitP(alTail(ks))
	}
}

// Scans forms for any `dyn`, `pack-dyn`, or `|__struct_ dyn:...|` symbol (inside pairs or vectors).
// local
func xaeT18bFormsMentionDynP(x any) bool {
	if (symbolp(x) && (!(x == nil))) {
		low := stringDowncase(alStr(x))
		return (alEqual(low, "dyn") || alEqual(low, "pack-dyn") || alTruthy(xaeStrPfxP(low, "__struct_ dyn:")))
	} else if vecp(x) {
		return xaeT18bVecMentionDynP(x, 0, alLen(x))
	} else if pairp(x) {
		if (symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			alTruthy(func() any {
				h := stringDowncase(alStr(alHead(x)))
				return (alEqual(h, "quote") || alEqual(h, "quasiquote"))
			}())) {
			return xaeT18bHasForgedDynP(alTail(x))
		} else {
			return (alTruthy(xaeT18bFormsMentionDynP(alHead(x))) || alTruthy(xaeT18bFormsMentionDynP(alTail(x))))
		}
	} else {
		return nil
	}
}

// Scans vector elements for `dyn`, `pack-dyn`, or `|__struct_ dyn:...|`.
// local
func xaeT18bVecMentionDynP(v any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xaeT18bFormsMentionDynP(alAt(v, i))) {
		return true
	} else {
		return xaeT18bVecMentionDynP(v, alWrap((i + 1)), n)
	}
}

// True when `x` (symbol, vector, or pair tree) contains a forged `|__struct_ dyn:...|` tag symbol.
func xaeT18bHasForgedDynP(x any) bool {
	if (symbolp(x) && (!(x == nil))) {
		return xaeStrPfxP(stringDowncase(alStr(x)), "__struct_ dyn:")
	} else if vecp(x) {
		return xaeT18bVecForgedDynP(x, 0, alLen(x))
	} else if pairp(x) {
		return (alTruthy(xaeT18bHasForgedDynP(alHead(x))) || alTruthy(xaeT18bHasForgedDynP(alTail(x))))
	} else {
		return nil
	}
}

// Scans vector elements for a forged `|__struct_ dyn:...|` tag symbol.
// local
func xaeT18bVecForgedDynP(v any, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xaeT18bHasForgedDynP(alAt(v, i))) {
		return true
	} else {
		return xaeT18bVecForgedDynP(v, alWrap((i + 1)), n)
	}
}

// Collects function signatures, struct constructors/accessors, and ADT constructors into `#(smap fsigs sctors saccs)`.
// local
func xaeT18bCollectCtx(forms any, smap any) any {
	return xaeT18bCollectCtxLoop(forms, smap, map[any]any{}, map[any]any{}, map[any]any{})
}

// Spine loop populating static audit context maps from top-level forms.
// local
func xaeT18bCollectCtxLoop(forms any, smap any, fsigs any, sctors any, saccs any) any {
	if (!pairp(forms)) {
		return []any{smap, fsigs, sctors, saccs, nil}
	} else {
		f := alHead(forms)
		h := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if alEqual(h, "progn") {
			return xaeT18bCollectCtxLoop(append(alTail(f), alTail(forms)), smap, fsigs, sctors, saccs)
		} else if ((alEqual(h, "struct") || alEqual(h, "defstruct")) && pairp(alTail(f))) {
			hi := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
			sn := alAt(hi, 0)
			tps := alAt(hi, 2)
			mp := xaeSplitModPrefix(sn)
			mk := alCat(alHead(mp), "make-", alTail(mp))
			rfs := xaeDefstructRawFields(alTail(alTail(f)), xaeTparamSet(tps, map[any]any{}), smap)
			ftys := xaeT18bStructFtys(rfs, nil)
			sa2 := xaeT18bAddStructAccs(sn, tps, rfs, saccs)
			return xaeT18bCollectCtxLoop(alTail(forms), smap, fsigs, alPut(sctors, mk, []any{sn, tps, ftys}), sa2)
		} else if (alEqual(h, "data") && pairp(alTail(f))) {
			hi := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
			dn := alAt(hi, 0)
			tps := alAt(hi, 2)
			sc2 := xaeT18bAddDataCtors(alTail(alTail(f)), dn, tps, sctors)
			return xaeT18bCollectCtxLoop(alTail(forms), smap, fsigs, sc2, saccs)
		} else if (alTruthy(xaeImplDefHeadP(func() any { if pairp(f) { return alHead(f) }; return nil }())) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			hi := xaeParseFnHdr(alHead(alTail(f)))
			fnm := stringDowncase(alStr(alAt(hi, 0)))
			ptys := xaeT15ParamTys(nth(2, f), nil)
			after := alTail(alTail(alTail(f)))
			rty := func() any { if alTruthy(xaeReturnArrowP(after)) { return alHead(alTail(after)) }; return nil }()
			return xaeT18bCollectCtxLoop(
				alTail(forms),
				smap,
				alPut(fsigs, fnm, []any{fnm, alAt(hi, 1), alAt(hi, 3), ptys, rty, alAt(hi, 5), alVecGetOr(hi, 6, nil)}),
				sctors,
				saccs,
			)
		} else {
			return xaeT18bCollectCtxLoop(alTail(forms), smap, fsigs, sctors, saccs)
		}
	}
}

// Extracts raw field types (defaulting untyped fields to `nil`) from normalized struct raw fields.
// local
func xaeT18bStructFtys(rfs any, acc any) any {
	if (!pairp(rfs)) {
		return reverse(acc)
	} else {
		f := alHead(rfs)
		return xaeT18bStructFtys(
			alTail(rfs),
			alCons(func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }(), acc),
		)
	}
}

// Registers struct field accessors `<sn>-<field>` -> `#(sn tps fty)` in `saccs`.
// local
func xaeT18bAddStructAccs(sn string, tps any, rfs any, acc any) any {
	if (!pairp(rfs)) {
		return acc
	} else {
		f := alHead(rfs)
		fnm := func() any { if pairp(f) { return stringDowncase(alStr(alHead(f))) }; return stringDowncase(alStr(f)) }()
		fty := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		return xaeT18bAddStructAccs(
			sn,
			tps,
			alTail(rfs),
			func() any { if (fty == nil) { return acc }; return alPut(acc, alCat(sn, "-", fnm), []any{sn, tps, fty}) }(),
		)
	}
}

// Registers ADT variant constructors into `sctors`.
// local
func xaeT18bAddDataCtors(vs any, dn string, tps any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		v := alHead(vs)
		if (symbolp(v) && (!(v == nil))) {
			return xaeT18bAddDataCtors(
				alTail(vs),
				dn,
				tps,
				alPut(acc, stringDowncase(alStr(v)), []any{dn, tps, nil}),
			)
		} else if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
			ftys := xaeT18bStructFtys(alTail(v), nil)
			return xaeT18bAddDataCtors(
				alTail(vs),
				dn,
				tps,
				alPut(acc, stringDowncase(alStr(alHead(v))), []any{dn, tps, ftys}),
			)
		} else {
			return xaeT18bAddDataCtors(alTail(vs), dn, tps, acc)
		}
	}
}

// Walks any surface type expression and validates every nested `(dyn ...)` against loaded traits in `smap`.
// local
func xaeT18bAuditTyExpr(texpr any, smap any, tpset any, effset any) bool {
	if (!pairp(texpr)) {
		return true
	} else if alTruthy(xaeT18bDynFormP(texpr)) {
		xaeT18bValidateDynType(alTail(texpr), smap, tpset, effset)
		sp := xaeT18bTryParseDynSpec(alHead(alTail(texpr)))
		if (sp == nil) {
			return true
		} else {
			return xaeT18bAuditAbindTys(alAt(sp, 2), smap, tpset, effset)
		}
	} else if alTruthy(xaeT12QuoteTypeP(texpr)) {
		return true
	} else {
		return xaeT18bAuditTyList(texpr, smap, tpset, effset)
	}
}

// Walks a list of type subexpressions checking nested `(dyn ...)` forms.
// local
func xaeT18bAuditTyList(xs any, smap any, tpset any, effset any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		xaeT18bAuditTyExpr(alHead(xs), smap, tpset, effset)
		return xaeT18bAuditTyList(alTail(xs), smap, tpset, effset)
	}
}

// Walks bound types in `abinds` for nested `(dyn ...)` checks.
// local
func xaeT18bAuditAbindTys(abinds any, smap any, tpset any, effset any) bool {
	if (!pairp(abinds)) {
		return true
	} else {
		xaeT18bAuditTyExpr(alTail(alHead(abinds)), smap, tpset, effset)
		return xaeT18bAuditAbindTys(alTail(abinds), smap, tpset, effset)
	}
}

// Infers a conservative raw surface type for expression `e` under `env`, `tpset`, and audit `ctx`.
func xaeT18bInferTy(e any, env any, tpset any, ctx any) any {
	if (e == nil) {
		return nil
	} else if alEq(e, true) {
		return alSym("bool")
	} else if stringp(e) {
		return alSym("str")
	} else if f64p(e) {
		return alSym("f64")
	} else if numberp(e) {
		if alTruthy(xaeFix61p(e)) {
			return alSym("i64")
		} else {
			return alSym("int")
		}
	} else if symbolp(e) {
		return alMapGetOr(env, stringDowncase(alStr(e)), nil)
	} else if (pairp(e) && alTruthy(xaeCaseProperP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
		return xaeT18bInferCall(stringDowncase(alStr(alHead(e))), alTail(e), env, tpset, ctx)
	} else {
		return nil
	}
}

// Joins two branch types, preserving an `(or ...)` union whenever either branch carries a `(dyn Trait)` type so
// opacity checks still see dyn values flowing through mixed-type conditionals.
// local
func xaeT18bJoinDyn(t1 any, t2 any, smap any, tpset any) any {
	if ((!(t1 == nil)) &&
		(!(t2 == nil)) &&
		alEqual(stringDowncase(xaeFormatSexp(t1)), stringDowncase(xaeFormatSexp(t2)))) {
		return t1
	} else if ((!(xaeT18bDynTraitIn(t1, smap, tpset, 0) == nil)) ||
		(!(xaeT18bDynTraitIn(t2, smap, tpset, 0) == nil))) {
		return []any{
			alSym("or"),
			func() any { if (t1 == nil) { return alSym("any") }; return t1 }(),
			func() any { if (t2 == nil) { return alSym("any") }; return t2 }(),
		}
	} else {
		return nil
	}
}

// Infers the shared raw surface type of an exhaustive `cond` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
func xaeT18bInferCond(cls any, env any, tpset any, ctx any, first any) any {
	if (!pairp(cls)) {
		return nil
	} else {
		cl := alHead(cls)
		rem := alTail(cls)
		if (!(pairp(cl) && alTruthy(xaeCaseProperP(cl)) && pairp(alTail(cl)))) {
			return nil
		} else {
			ty := xaeT18bInferSeq(alTail(cl), env, tpset, ctx)
			acc := func() any { if (first == nil) { return ty }; return xaeT18bJoinDyn(first, ty, alAt(ctx, 0), tpset) }()
			if (acc == nil) {
				return nil
			} else if (rem == nil) {
				if (symbolp(alHead(cl)) &&
					(!(alHead(cl) == nil)) &&
					alTruthy(func() any {
						s := stringDowncase(alStr(alHead(cl)))
						return ((alEqual(s, "t") || alEqual(s, "else")) && (!(alHas(env, s))))
					}())) {
					return acc
				} else if (!(xaeT18bDynTraitIn(acc, alAt(ctx, 0), tpset, 0) == nil)) {
					return []any{alSym("?"), acc}
				} else {
					return nil
				}
			} else {
				return xaeT18bInferCond(rem, env, tpset, ctx, acc)
			}
		}
	}
}

// Infers the shared raw surface type of a `match` under `xae-t18b-infer-ty`, keeping dyn unions.
// local
func xaeT18bInferMatch(cls any, env any, tpset any, ctx any, first any) any {
	if (!pairp(cls)) {
		return first
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaeCaseProperP(cl)) && pairp(alTail(cl)))) {
			return nil
		} else {
			env2 := xaeT18bShadowPat(alHead(cl), env)
			rest := alTail(cl)
			body := func() any {
				if (pairp(rest) &&
					symbolp(alHead(rest)) &&
					(!(alHead(rest) == nil)) &&
					alEqual(stringDowncase(alStr(alHead(rest))), ":when") &&
					pairp(alTail(rest))) {
					return alTail(alTail(rest))
				} else {
					return rest
				}
			}()
			ty := xaeT18bInferSeq(body, env2, tpset, ctx)
			acc := func() any { if (first == nil) { return ty }; return xaeT18bJoinDyn(first, ty, alAt(ctx, 0), tpset) }()
			if (acc == nil) {
				return nil
			} else {
				return xaeT18bInferMatch(alTail(cls), env, tpset, ctx, acc)
			}
		}
	}
}

// Infers the joined raw surface type of a `case` form under `xae-t18b-infer-ty`, keeping dyn unions.
// local
func xaeT18bInferCase(cls any, env any, tpset any, ctx any, first any) any {
	if (!pairp(cls)) {
		return first
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaeCaseProperP(cl)) && pairp(alTail(cl)))) {
			return nil
		} else {
			ty := xaeT18bInferSeq(alTail(cl), env, tpset, ctx)
			acc := func() any { if (first == nil) { return ty }; return xaeT18bJoinDyn(first, ty, alAt(ctx, 0), tpset) }()
			if (acc == nil) {
				return nil
			} else {
				return xaeT18bInferCase(alTail(cls), env, tpset, ctx, acc)
			}
		}
	}
}

// Infers the raw surface type of a call or special form for `pack-dyn` and `:where` auditing.
// local
func xaeT18bInferCall(h string, args any, env any, tpset any, ctx any) any {
	smap := alAt(ctx, 0)
	if alEqual(h, "quote") {
		if (!pairp(args)) {
			return nil
		} else if alEq(alHead(args), true) {
			return alSym("bool")
		} else if (symbolp(alHead(args)) && (!(alHead(args) == nil))) {
			return alSym("sym")
		} else if f64p(alHead(args)) {
			return alSym("f64")
		} else if stringp(alHead(args)) {
			return alSym("str")
		} else if (numberp(alHead(args)) && alTruthy(xaeFix61p(alHead(args)))) {
			return alSym("i64")
		} else {
			return nil
		}
	} else if (alEqual(h, "pack-dyn") && pairp(args)) {
		return []any{alSym("dyn"), alHead(args)}
	} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
		if pairp(args) {
			return xaeT18bInferSeq(
				alTail(args),
				xaeT18bBindLetEnv(alHead(args), env, env, alEqual(h, "let*"), tpset, ctx),
				tpset,
				ctx,
			)
		} else {
			return nil
		}
	} else if (alEqual(h, "progn") || alEqual(h, "with-arena") || alEqual(h, "catch-return")) {
		return xaeT18bInferSeq(args, env, tpset, ctx)
	} else if (alEqual(h, "if") && (xaeProperListLenLoop(args, 0) == 3)) {
		t1 := xaeT18bInferTy(alHead(alTail(args)), env, tpset, ctx)
		t2 := xaeT18bInferTy(nth(2, args), env, tpset, ctx)
		if ((!(t1 == nil)) && (nth(2, args) == nil)) {
			return []any{alSym("?"), t1}
		} else if ((alHead(alTail(args)) == nil) && (!(t2 == nil))) {
			return []any{alSym("?"), t2}
		} else {
			return xaeT18bJoinDyn(t1, t2, smap, tpset)
		}
	} else if (alEqual(h, "if") && (xaeProperListLenLoop(args, 0) == 2)) {
		t1 := xaeT18bInferTy(alHead(alTail(args)), env, tpset, ctx)
		if (!(xaeT18bDynTraitIn(t1, smap, tpset, 0) == nil)) {
			return []any{alSym("?"), t1}
		} else {
			return nil
		}
	} else if alEqual(h, "cond") {
		return xaeT18bInferCond(args, env, tpset, ctx, nil)
	} else if (alEqual(h, "case") && pairp(args) && pairp(alTail(args))) {
		return xaeT18bInferCase(alTail(args), env, tpset, ctx, nil)
	} else if (alEqual(h, "match") && pairp(args) && pairp(alTail(args))) {
		return xaeT18bInferMatch(alTail(args), env, tpset, ctx, nil)
	} else if (alEqual(h, "car") ||
		alEqual(h, "first") ||
		alEqual(h, "list-head-or") ||
		alEqual(h, "cadr") ||
		alEqual(h, "cdr") ||
		alEqual(h, "rest") ||
		alEqual(h, "cddr") ||
		alEqual(h, "at") ||
		alEqual(h, "vec-ref") ||
		alEqual(h, "vec-get-or") ||
		alEqual(h, "elt") ||
		alEqual(h, "nth") ||
		alEqual(h, "pvec-ref") ||
		alEqual(h, "pvec-get") ||
		alEqual(h, "pvec-get-or") ||
		alEqual(h, "get") ||
		alEqual(h, "map-get") ||
		alEqual(h, "get-or") ||
		alEqual(h, "map-get-or") ||
		alEqual(h, "vec-set") ||
		alEqual(h, "pvec-set") ||
		alEqual(h, "pvec-push") ||
		alEqual(h, "put") ||
		alEqual(h, "map-put")) {
		if alHas(env, h) {
			return nil
		} else {
			return xaeT18bInferColl(h, args, env, tpset, ctx)
		}
	} else if alHas(env, h) {
		return nil
	} else if alHas(alAt(ctx, 2), h) {
		return xaeT18bInferCtor(alGet(alAt(ctx, 2), h), args, env, tpset, ctx)
	} else if alHas(alAt(ctx, 3), h) {
		return xaeT18bInferAcc(alGet(alAt(ctx, 3), h), args, env, tpset, ctx)
	} else if alHas(alAt(ctx, 1), h) {
		return xaeT18bInferFnCall(alGet(alAt(ctx, 1), h), args, env, tpset, ctx)
	} else {
		return xaeT18bInferBi(h, args, env, tpset, ctx)
	}
}

// Result type of an unshadowed builtin call, the table of the compiler's `xa-tr-builtin-ty` (trait Pass B), so a
// `pack-dyn` operand such as `(+ n 1)` or `(< a b)` (one a macro template often splices in) resolves the same
// receiver in both engines; nil for any other builtin.
// local
func xaeT18bInferBi(h string, args any, env any, tpset any, ctx any) any {
	if (xaeStrIndex(h, []any{"len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte"}, 0) >= 0) {
		return alSym("i64")
	} else if (xaeStrIndex(h, []any{"cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp"}, 0) >= 0) {
		return alSym("str")
	} else if alEqual(h, "sym") {
		return alSym("sym")
	} else if (xaeStrIndex(
		h,
		[]any{
			"null",
			"pairp",
			"vecp",
			"mapp",
			"numberp",
			"stringp",
			"symbolp",
			"f64p",
			"not",
			"equal",
			"eq",
			"<",
			">",
			"<=",
			">=",
			"=",
			"fx<",
			"fx>",
			"fx<=",
			"fx>=",
			"fx=",
			"f64<",
			"f64>",
			"f64=",
		},
		0,
	) >= 0) {
		return alSym("bool")
	} else if (xaeStrIndex(h, []any{"f64+", "f64-", "f64*", "f64/", "float"}, 0) >= 0) {
		return alSym("f64")
	} else if alEqual(h, "list") {
		return xaeT18bUniformListTy(xaeT18bInferList(args, env, tpset, ctx, nil), nil)
	} else if (xaeStrIndex(h, []any{"+", "-", "*"}, 0) >= 0) {
		tys := xaeT18bInferList(args, env, tpset, ctx, nil)
		if alTruthy(xaeT18bAllNamedP(tys, "i64")) {
			return alSym("i64")
		} else if alTruthy(xaeT18bAllNamedP(tys, "f64")) {
			return alSym("f64")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when every inferred type of `tys` is the named type `want` (case-insensitive), as `xa-tr-all-ty-p`.
// local
func xaeT18bAllNamedP(tys any, want string) bool {
	if (tys == nil) {
		return true
	} else if (symbolp(alHead(tys)) &&
		(!(alHead(tys) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(tys))), want)) {
		return xaeT18bAllNamedP(alTail(tys), want)
	} else {
		return nil
	}
}

// `(list T)` when every element type of `tys` is known and they all agree, else nil, as `xa-tr-uniform-ty`.
// local
func xaeT18bUniformListTy(tys any, first any) any {
	if (tys == nil) {
		if (first == nil) {
			return nil
		} else {
			return []any{alSym("list"), first}
		}
	} else if (alHead(tys) == nil) {
		return nil
	} else if (first == nil) {
		return xaeT18bUniformListTy(alTail(tys), alHead(tys))
	} else if alEqual(stringDowncase(xaeFormatSexp(alHead(tys))), stringDowncase(xaeFormatSexp(first))) {
		return xaeT18bUniformListTy(alTail(tys), first)
	} else {
		return nil
	}
}

// Looks up the field type of keyword `klow` in a parsed `(record ...)` field list, wrapping optional fields when `wrap-opt`.
func xaeT18bRecFty(fields any, klow string, wrapOpt bool) any {
	if (!pairp(fields)) {
		return nil
	} else if alEqual(alAt(alHead(fields), 0), klow) {
		if (alTruthy(wrapOpt) && alTruthy(alAt(alHead(fields), 1))) {
			return []any{alSym("?"), alAt(alHead(fields), 2)}
		} else {
			return alAt(alHead(fields), 2)
		}
	} else {
		return xaeT18bRecFty(alTail(fields), klow, wrapOpt)
	}
}

// Extracts a lowercase keyword string from a literal `':k` or `:k` expression, or "".
// local
func xaeT18bLitKw(e any) string {
	k := func() any {
		if (pairp(e) &&
			symbolp(alHead(e)) &&
			alEqual(stringDowncase(alStr(alHead(e))), "quote") &&
			pairp(alTail(e)) &&
			(alTail(alTail(e)) == nil)) {
			return alHead(alTail(e))
		} else {
			return e
		}
	}()
	if (symbolp(k) && (!(k == nil)) && alTruthy(xaeT15KwSymP(stringDowncase(alStr(k))))) {
		return stringDowncase(alStr(k))
	} else {
		return ""
	}
}

// Infers element/container result type for standard collection read/update builtins after expanding aliases.
// local
func xaeT18bInferColl(h string, args any, env any, tpset any, ctx any) any {
	if (!pairp(args)) {
		return nil
	} else {
		ct0 := xaeT18bInferTy(alHead(args), env, tpset, ctx)
		ct := func() any { if (ct0 == nil) { return nil }; return xaeExpandType(ct0, alAt(ctx, 0), tpset, map[any]any{}, map[any]any{}) }()
		ch := func() any { if (pairp(ct) && symbolp(alHead(ct)) && (!(alHead(ct) == nil))) { return xaeUnbangTypeStr(alHead(ct)) }; return "" }()
		if (ct == nil) {
			return nil
		} else if (alEqual(h, "car") || alEqual(h, "first") || alEqual(h, "list-head-or") || alEqual(h, "cadr")) {
			if ((alEqual(ch, "list") || alEqual(ch, "pair")) && pairp(alTail(ct))) {
				return alHead(alTail(ct))
			} else {
				return nil
			}
		} else if (alEqual(h, "cdr") || alEqual(h, "rest") || alEqual(h, "cddr")) {
			if alEqual(ch, "list") {
				return ct
			} else if (alEqual(ch, "pair") && pairp(alTail(alTail(ct)))) {
				return nth(2, ct)
			} else {
				return nil
			}
		} else if (alEqual(h, "at") ||
			alEqual(h, "vec-ref") ||
			alEqual(h, "vec-get-or") ||
			alEqual(h, "elt") ||
			alEqual(h, "nth") ||
			alEqual(h, "pvec-ref") ||
			alEqual(h, "pvec-get") ||
			alEqual(h, "pvec-get-or")) {
			if ((alEqual(ch, "vec") || alEqual(ch, "vector") || alEqual(ch, "pvec") || alEqual(ch, "list")) &&
				pairp(alTail(ct))) {
				return alHead(alTail(ct))
			} else if ((alEqual(ch, "tuple") || alEqual(ch, "pair")) &&
				pairp(alTail(args)) &&
				alTruthy(integerp(alHead(alTail(args)))) &&
				(alHead(alTail(args)) >= 0)) {
				slots := alTail(ct)
				if (alHead(alTail(args)) < xaeProperListLenLoop(slots, 0)) {
					return nth(alHead(alTail(args)), slots)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alEqual(h, "get") || alEqual(h, "map-get") || alEqual(h, "get-or") || alEqual(h, "map-get-or")) {
			isOr := (alEqual(h, "get-or") || alEqual(h, "map-get-or"))
			if (alEqual(ch, "map") && pairp(alTail(alTail(ct)))) {
				if alTruthy(isOr) {
					return nth(2, ct)
				} else {
					return []any{alSym("?"), nth(2, ct)}
				}
			} else if (alTruthy(xaeT15RecordHeadP(ch)) && pairp(alTail(args))) {
				kw := xaeT18bLitKw(alHead(alTail(args)))
				if alEqual(kw, "") {
					return nil
				} else {
					return xaeT18bRecFty(alAt(xaeT15ParseRecord(ct), 1), kw, (!alTruthy(isOr)))
				}
			} else {
				return nil
			}
		} else if (alEqual(h, "vec-set") ||
			alEqual(h, "pvec-set") ||
			alEqual(h, "pvec-push") ||
			alEqual(h, "put") ||
			alEqual(h, "map-put")) {
			return ct0
		} else {
			return nil
		}
	}
}

// local
func xaeT18bInferCtor(crec any, args any, env any, tpset any, ctx any) any {
	sn := alAt(crec, 0)
	tps := alAt(crec, 1)
	ftys := alAt(crec, 2)
	if (tps == nil) {
		return alSym(sn)
	} else {
		ctpset := xaeTparamSet(tps, map[any]any{})
		atys := xaeT18bInferList(args, env, tpset, ctx, nil)
		ok, b := xaeT15MatchTyList(ftys, atys, ctpset, alAt(ctx, 0), map[any]any{})
		if (alTruthy(ok) && alTruthy(xaeT12sSubsetMapP(tps, b))) {
			return alCons(alSym(sn), xaeT18bLookupTps(tps, b, nil))
		} else {
			return nil
		}
	}
}

// Infers the field type of a struct accessor call `(Box-v b)`.
// local
func xaeT18bInferAcc(arec any, args any, env any, tpset any, ctx any) any {
	if (!(pairp(args) && (alTail(args) == nil))) {
		return nil
	} else {
		sn := alAt(arec, 0)
		tps := alAt(arec, 1)
		fty := alAt(arec, 2)
		if (tps == nil) {
			return fty
		} else {
			vt := xaeT18bInferTy(alHead(args), env, tpset, ctx)
			if (pairp(vt) &&
				symbolp(alHead(vt)) &&
				alEqual(stringDowncase(alStr(alHead(vt))), sn) &&
				(xaeProperListLenLoop(alTail(vt), 0) == xaeProperListLenLoop(tps, 0))) {
				return xaeT15SubstMany(fty, xaeT18bZipBinds(tps, alTail(vt), map[any]any{}))
			} else {
				return nil
			}
		}
	}
}

// Infers the return type of a call to a top-level typed `def`.
// local
func xaeT18bInferFnCall(sig any, args any, env any, tpset any, ctx any) any {
	tps := alAt(sig, 1)
	rty := alAt(sig, 4)
	if (rty == nil) {
		return nil
	} else if (tps == nil) {
		return rty
	} else {
		ftpset := xaeTparamSet(tps, map[any]any{})
		atys := xaeT18bInferList(args, env, tpset, ctx, nil)
		ok, b := xaeT15MatchTyList(alAt(sig, 3), atys, ftpset, alAt(ctx, 0), map[any]any{})
		if (alTruthy(ok) && alTruthy(xaeT12sSubsetMapP(tps, b))) {
			return xaeT15SubstMany(rty, b)
		} else {
			return nil
		}
	}
}

// Looks up each type parameter in `b`, preserving order.
// local
func xaeT18bLookupTps(tps any, b any, acc any) any {
	if (!pairp(tps)) {
		return reverse(acc)
	} else {
		return xaeT18bLookupTps(alTail(tps), b, alCons(alGet(b, alHead(tps)), acc))
	}
}

// Infers raw types across an argument list.
// local
func xaeT18bInferList(es any, env any, tpset any, ctx any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeT18bInferList(
			alTail(es),
			env,
			tpset,
			ctx,
			alCons(xaeT18bInferTy(alHead(es), env, tpset, ctx), acc),
		)
	}
}

// Infers the type of the last expression in a sequence.
// local
func xaeT18bInferSeq(es any, env any, tpset any, ctx any) any {
	if (!pairp(es)) {
		return nil
	} else if (alTail(es) == nil) {
		return xaeT18bInferTy(alHead(es), env, tpset, ctx)
	} else {
		return xaeT18bInferSeq(alTail(es), env, tpset, ctx)
	}
}

// Extends `env` with raw types from `let`/`let*`/`par-let` bindings.
// local
func xaeT18bBindLetEnv(bnds any, outer any, cur any, isStar bool, tpset any, ctx any) any {
	if (!pairp(bnds)) {
		return cur
	} else {
		b := alHead(bnds)
		renv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT18bBindLetEnv(alTail(bnds), outer, cur, isStar, tpset, ctx)
		} else {
			lhs := alHead(b)
			if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil)) && pairp(alTail(lhs))) {
				return xaeT18bBindLetEnv(
					alTail(bnds),
					outer,
					alPut(cur, stringDowncase(alStr(alHead(lhs))), alHead(alTail(lhs))),
					isStar,
					tpset,
					ctx,
				)
			} else if (symbolp(lhs) && (!(lhs == nil))) {
				return xaeT18bBindLetEnv(
					alTail(bnds),
					outer,
					alPut(cur, stringDowncase(alStr(lhs)), xaeT18bInferTy(alHead(alTail(b)), renv, tpset, ctx)),
					isStar,
					tpset,
					ctx,
				)
			} else {
				return xaeT18bBindLetEnv(alTail(bnds), outer, cur, isStar, tpset, ctx)
			}
		}
	}
}

// Extends `env` with parameter types from a `((x T) ...)` parameter list (untyped params shadow with `nil`).
// local
func xaeT18bBindParamsEnv(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
			return xaeT18bBindParamsEnv(
				alTail(ps),
				alPut(env, stringDowncase(alStr(alHead(p))), alHead(alTail(p))),
			)
		} else if (symbolp(p) && (!(p == nil))) {
			return xaeT18bBindParamsEnv(alTail(ps), alPut(env, stringDowncase(alStr(p)), nil))
		} else {
			return xaeT18bBindParamsEnv(alTail(ps), env)
		}
	}
}

// Checks whether generic type variable `tp` is constrained by trait `want-tr` (directly or via supertrait).
// local
func xaeT18bTpHasTraitP(tp string, wantTr string, cns any, wcons any, smap any) bool {
	return (alTruthy(xaeT18bTraitsCoverP(xaeTconTraitsOf(cns, tp), wantTr, smap, 0)) ||
		alTruthy(xaeT18bWconsCoverP(wcons, tp, wantTr, smap)))
}

// True when any trait in `trs` equals `want` or inherits `want` as a supertrait.
// local
func xaeT18bTraitsCoverP(trs any, want string, smap any, depth int64) bool {
	if ((!pairp(trs)) || (depth > 16)) {
		return nil
	} else if alEqual(alHead(trs), want) {
		return true
	} else {
		trec := xaeLookupTrait(alHead(trs), smap)
		sups := func() any { if (trec == nil) { return nil }; return alAt(trec, 3) }()
		if alTruthy(xaeT18bTraitsCoverP(sups, want, smap, alWrap((depth + 1)))) {
			return true
		} else {
			return xaeT18bTraitsCoverP(alTail(trs), want, smap, depth)
		}
	}
}

// True when any `:where` trait constraint on bare `tp` covers `want-tr`.
// local
func xaeT18bWconsCoverP(wcons any, tp string, wantTr string, smap any) bool {
	if (!pairp(wcons)) {
		return nil
	} else {
		c := alHead(wcons)
		if (alEq(alAt(c, 0), alSym("trait")) &&
			alTruthy(func() any {
				ta := xaeT18bStripEffArgs(alAt(c, 2))
				return (pairp(ta) &&
					(alTail(ta) == nil) &&
					symbolp(alHead(ta)) &&
					alEqual(stringDowncase(alStr(alHead(ta))), tp))
			}()) &&
			alTruthy(xaeT18bTraitsCoverP([]any{alAt(c, 1)}, wantTr, smap, 0))) {
			return true
		} else {
			return xaeT18bWconsCoverP(alTail(wcons), tp, wantTr, smap)
		}
	}
}

// Finds concrete `:where (tname tp E ...)` effect args for generic type variable `tp`, or nil if none.
// local
func xaeT18bWconEffsOf(wcons any, tp string, tname string) any {
	if (!pairp(wcons)) {
		return nil
	} else {
		c := alHead(wcons)
		if (alEq(alAt(c, 0), alSym("trait")) && alEqual(alAt(c, 1), tname)) {
			ta, ea, _ := xaeT18bSplitEffArgs(alAt(c, 2))
			if (pairp(ta) &&
				(alTail(ta) == nil) &&
				symbolp(alHead(ta)) &&
				alEqual(stringDowncase(alStr(alHead(ta))), tp)) {
				return alCons(true, ea)
			} else {
				return xaeT18bWconEffsOf(alTail(wcons), tp, tname)
			}
		} else {
			return xaeT18bWconEffsOf(alTail(wcons), tp, tname)
		}
	}
}

// Checks static `pack-dyn` rules (known receiver type, impl existence, effect variance, assoc type equality).
// local
func xaeT18bAuditPackDyn(args any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return xaeRaise("Type error: pack-dyn expects (pack-dyn dyn-spec expr)")
	} else {
		smap := alAt(ctx, 0)
		spec := alHead(args)
		sp := xaeT18bParseDynSpec(spec)
		tname := alAt(sp, 0)
		eargs := alAt(sp, 1)
		abinds := alAt(sp, 2)
		_kt := func() any { if (xaeLookupTrait(tname, smap) == nil) { return xaeRaise(alCat("Type error: unknown trait ", tname, " in a dyn type")) }; return true }()
		_vd := xaeT18bValidateDynType([]any{spec}, smap, tpset, effset)
		_ea := xaeT18bAuditExpr(alHead(alTail(args)), env, tpset, effset, cns, wcons, ctx)
		cty0 := xaeT18bInferTy(alHead(alTail(args)), env, tpset, ctx)
		if ((cty0 == nil) || (symbolp(cty0) && alEqual(stringDowncase(alStr(cty0)), "any"))) {
			return xaeRaise(alCat("Type error: pack-dyn needs a statically known receiver type for trait ", tname, "; annotate the operand"))
		} else {
			cty := xaeExpandType(cty0, smap, tpset, map[any]any{}, map[any]any{})
			if (symbolp(cty) && alHas(tpset, stringDowncase(alStr(cty)))) {
				tp := stringDowncase(alStr(cty))
				if (!(alTruthy(xaeT18bTpHasTraitP(tp, tname, cns, wcons, smap)))) {
					return xaeRaise(alCat("Type error: type ", tp, " does not implement trait ", tname))
				} else {
					wres := xaeT18bWconEffsOf(wcons, tp, tname)
					if (wres == nil) {
						return true
					} else {
						eps := xaeT18bTraitEps(tname, smap)
						vars := xaeT18bTraitVars(tname, smap)
						want := xaeProperListLenLoop(eps, 0)
						gnfs := xaeT18bNormEffList(xaeT18bPadEffs(alTail(wres), want), nil)
						req := xaeT18bPadEffs(eargs, want)
						specStr := stringDowncase(xaeFormatSexp([]any{alSym("dyn"), spec}))
						return xaeT18bChkPackEffsLoop(eps, vars, gnfs, req, tname, tp, specStr)
					}
				}
			} else {
				return xaeT18bChkPackConc(tname, spec, eargs, abinds, cty, smap)
			}
		}
	}
}

// Checks concrete receiver type `cty` against `(dyn spec)`: impls (incl. supers), effect variance, and assoc types.
// local
func xaeT18bChkPackConc(tname string, spec any, eargs any, abinds any, cty any, smap any) bool {
	cstr := stringDowncase(xaeFormatSexp(cty))
	specStr := stringDowncase(xaeFormatSexp([]any{alSym("dyn"), spec}))
	eps := xaeT18bTraitEps(tname, smap)
	vars := xaeT18bTraitVars(tname, smap)
	padded := xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0))
	effs := xaeT18bEffOf(tname, []any{cty}, smap, 0)
	if (effs == nil) {
		return xaeRaise(alCat("Type error: type ", cstr, " does not implement trait ", tname))
	} else {
		xaeT18bChkPackEffsLoop(eps, vars, alTail(effs), padded, tname, cstr, specStr)
		xaeT18bChkPackSupers(xaeT18bDfsTraits(tname, smap), cty, cstr, smap)
		return xaeT18bChkPackAssocs(abinds, xaeT18bAllDynAssocs(tname, smap), tname, cty, cstr, specStr, smap)
	}
}

// Checks that concrete type `cty` implements every supertrait in `trs`.
// local
func xaeT18bChkPackSupers(trs any, cty any, cstr string, smap any) bool {
	if (!pairp(trs)) {
		return true
	} else if (xaeT18bFindImplEntry(alHead(trs), []any{cty}, smap) == nil) {
		return xaeRaise(alCat("Type error: type ", cstr, " does not implement trait ", alHead(trs)))
	} else {
		return xaeT18bChkPackSupers(alTail(trs), cty, cstr, smap)
	}
}

// Checks every `(= (A) T)` binding in `abinds` matches `cty`'s impl binding for `A`.
// local
func xaeT18bChkPackAssocs(abinds any, amap any, tname string, cty any, cstr string, specStr string, smap any) bool {
	if (!pairp(abinds)) {
		return true
	} else {
		anm := alHead(alHead(abinds))
		reqTy := xaeExpandType(alTail(alHead(abinds)), smap, map[any]any{}, map[any]any{}, map[any]any{})
		otr := alMapGetOr(amap, anm, tname)
		hit := xaeT18bFindImplEntry(otr, []any{cty}, smap)
		rawGot := func() any { if (hit == nil) { return nil }; return alGet(alAt(hit, 2), anm) }()
		if (rawGot == nil) {
			return xaeT18bChkPackAssocs(alTail(abinds), amap, tname, cty, cstr, specStr, smap)
		} else {
			subGot := xaeT15SubstMany(rawGot, alAt(hit, 1))
			gotTy := xaeExpandType(subGot, smap, map[any]any{}, map[any]any{}, map[any]any{})
			gs := stringDowncase(xaeFormatSexp(gotTy))
			rs := stringDowncase(xaeFormatSexp(reqTy))
			if (!(alEqual(gs, rs))) {
				return xaeRaise(alCat("Type error: pack-dyn: impl ", tname, " for ", cstr, " binds ", anm, " to ", gs, ", but ", specStr, " requires ", rs))
			} else {
				return xaeT18bChkPackAssocs(alTail(abinds), amap, tname, cty, cstr, specStr, smap)
			}
		}
	}
}

// Checks concrete `:where (Tr ... E ...)` effect bounds on a call to a constrained generic `fnm`.
// local
func xaeT18bAuditWhereCall(fnm string, sig any, args any, env any, tpset any, ctx any) bool {
	wcons := alAt(sig, 6)
	if (wcons == nil) {
		return true
	} else {
		smap := alAt(ctx, 0)
		ftps := alAt(sig, 1)
		ftpset := xaeTparamSet(ftps, map[any]any{})
		atys := xaeT18bInferList(args, env, tpset, ctx, nil)
		ok, b := xaeT15MatchTyList(alAt(sig, 3), atys, ftpset, smap, map[any]any{})
		if (!alTruthy(ok)) {
			return true
		} else {
			return xaeT18bChkWhereList(wcons, b, fnm, tpset, smap)
		}
	}
}

// Walks `:where` constraints checking each trait constraint whose target types are concrete against concrete `E`.
// local
func xaeT18bChkWhereList(wcons any, binds any, fnm string, outerTpset any, smap any) bool {
	if (!pairp(wcons)) {
		return true
	} else {
		c := alHead(wcons)
		if alEq(alAt(c, 0), alSym("trait")) {
			targs, eargs, _ := xaeT18bSplitEffArgs(alAt(c, 2))
			tr := alAt(c, 1)
			eps := xaeT18bTraitEps(tr, smap)
			vars := xaeT18bTraitVars(tr, smap)
			if pairp(eps) {
				stargs := xaeT15SubstManyList(targs, binds, nil)
				ctys := xaeT18bExpandTyList(stargs, smap, outerTpset, nil)
				if alTruthy(xaeT18bAllConcTysP(ctys, outerTpset)) {
					padded := xaeT18bPadEffs(eargs, xaeProperListLenLoop(eps, 0))
					effs := xaeT18bEffOf(tr, ctys, smap, 0)
					cstr := func() any { if (pairp(ctys) && (alTail(ctys) == nil)) { return stringDowncase(xaeFormatSexp(alHead(ctys))) }; return stringDowncase(xaeFormatSexp(ctys)) }()
					if (effs == nil) {
						_ = true
					} else {
						xaeT18bChkWhereEffsLoop(eps, vars, alTail(effs), padded, tr, cstr, fnm)
					}
				} else {
					_ = true
				}
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT18bChkWhereList(alTail(wcons), binds, fnm, outerTpset, smap)
	}
}

// Expands aliases across a list of types for concrete `:where` checking.
// local
func xaeT18bExpandTyList(xs any, smap any, tpset any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT18bExpandTyList(
			alTail(xs),
			smap,
			tpset,
			alCons(xaeExpandType(alHead(xs), smap, tpset, map[any]any{}, map[any]any{}), acc),
		)
	}
}

// True when every type in `xs` is non-nil and not an open type parameter in `tpset`.
// local
func xaeT18bAllConcTysP(xs any, tpset any) bool {
	if (!pairp(xs)) {
		return true
	} else if ((alHead(xs) == nil) ||
		(symbolp(alHead(xs)) && alHas(tpset, stringDowncase(alStr(alHead(xs)))))) {
		return nil
	} else {
		return xaeT18bAllConcTysP(alTail(xs), tpset)
	}
}

// Conservatively shadows pattern-bound variable symbols in `env` so a match arm body never inherits a shadowed outer type.
// local
func xaeT18bShadowPat(pat any, env any) any {
	if (symbolp(pat) && (!(pat == nil))) {
		s := stringDowncase(alStr(pat))
		if (alEqual(s, "_") || alEqual(s, "t") || alEqual(s, "nil") || alTruthy(xaeT15KwSymP(s))) {
			return env
		} else {
			return alPut(env, s, nil)
		}
	} else if (!(pairp(pat) && symbolp(alHead(pat)) && (!(alHead(pat) == nil)))) {
		return env
	} else {
		hn := stringDowncase(alStr(alHead(pat)))
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return env
		} else if (alEqual(hn, ":") && pairp(alTail(pat))) {
			return xaeT18bShadowPat(alHead(alTail(pat)), env)
		} else if alEqual(hn, "record") {
			it := xaeT18RecExtractItems(alTail(pat), nil, nil)
			return xaeT18bShadowPatList(alTail(it), xaeT18bShadowPatList(alHead(it), env))
		} else {
			return xaeT18bShadowPatList(alTail(pat), env)
		}
	}
}

// Applies `xae-t18b-shadow-pat` across a list of sub-patterns or binder symbols.
// local
func xaeT18bShadowPatList(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		return xaeT18bShadowPatList(alTail(ps), xaeT18bShadowPat(alHead(ps), env))
	}
}

// Audits `if-some`/`when-some` bindings and branches in `xae-t18b-audit-expr`, peeling `(? T)` on bound values.
// local
func xaeT18bAuditSome(h string, args any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!(pairp(args) && pairp(alTail(args)))) {
		return true
	} else {
		sp := xaeT18ParseSome(h, args)
		env2 := xaeT18bAuditSomeBnds(alAt(sp, 0), env, tpset, effset, cns, wcons, ctx)
		if alEqual(h, "if-some") {
			xaeT18bAuditExpr(alAt(sp, 1), env2, tpset, effset, cns, wcons, ctx)
			if alTruthy(alAt(sp, 2)) {
				return xaeT18bAuditExpr(alAt(sp, 3), env, tpset, effset, cns, wcons, ctx)
			} else {
				return true
			}
		} else {
			return xaeT18bAuditExprs(alAt(sp, 1), env2, tpset, effset, cns, wcons, ctx)
		}
	}
}

// Audits sequential `if-some`/`when-some` bindings and extends `env` with non-nil inferred or declared types.
// local
func xaeT18bAuditSomeBnds(bnds any, env any, tpset any, effset any, cns any, wcons any, ctx any) any {
	if (!pairp(bnds)) {
		return env
	} else {
		b := alHead(bnds)
		var_ := stringDowncase(alStr(alAt(b, 0)))
		dty := alAt(b, 1)
		init := alAt(b, 2)
		_a := func() any { if (dty == nil) { return true }; return xaeT18bAuditTyExpr(dty, alAt(ctx, 0), tpset, effset) }()
		_e := xaeT18bAuditExpr(init, env, tpset, effset, cns, wcons, ctx)
		ity := func() any { if (!(dty == nil)) { return dty }; return xaeT18bInferTy(init, env, tpset, ctx) }()
		nt := func() any {
			if (pairp(ity) &&
				symbolp(alHead(ity)) &&
				(!(alHead(ity) == nil)) &&
				alEqual(stringDowncase(alStr(alHead(ity))), "?") &&
				pairp(alTail(ity))) {
				return alHead(alTail(ity))
			} else {
				return ity
			}
		}()
		return xaeT18bAuditSomeBnds(alTail(bnds), alPut(env, var_, nt), tpset, effset, cns, wcons, ctx)
	}
}

// Audits `if-match`/`when-match` scrutinee, pattern opacity, record defaults, and branches.
// local
func xaeT18bAuditIfmatch(h string, args any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!(pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args))))) {
		return true
	} else {
		sp := xaeT18ParseIfmatch(h, args)
		pat := alAt(sp, 0)
		scrut := alAt(sp, 1)
		_s := xaeT18bAuditExpr(scrut, env, tpset, effset, cns, wcons, ctx)
		sty := xaeT18bInferTy(scrut, env, tpset, ctx)
		_op := xaeT18bChkPatOpaque(pat, sty, 1, alAt(ctx, 0), tpset, ctx)
		_df := xaeT18WalkPatDflts(
			pat,
			func(de any) any {
				return xaeT18bAuditExpr(de, env, tpset, effset, cns, wcons, ctx)
			},
		)
		env2 := xaeT18bShadowPat(pat, env)
		if alEqual(h, "if-match") {
			xaeT18bAuditExpr(alAt(sp, 2), env2, tpset, effset, cns, wcons, ctx)
			if alTruthy(alAt(sp, 3)) {
				return xaeT18bAuditExpr(alAt(sp, 4), env, tpset, effset, cns, wcons, ctx)
			} else {
				return true
			}
		} else {
			return xaeT18bAuditExprs(alAt(sp, 2), env2, tpset, effset, cns, wcons, ctx)
		}
	}
}

// Walks one expression checking `(pack-dyn ...)`, forged `|__struct_ dyn:...|` tags (quoted or quasiquoted data
// included, as the compiler's `xa-trdyn-chk-forge`), opacity, `:where` calls, nested `(dyn ...)` and quasiquote holes.
// local
func xaeT18bAuditExpr(e any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if vecp(e) {
		if alTruthy(xaeT18bHasForgedDynP(e)) {
			return xaeRaise("Type error: dyn values are built only by pack-dyn")
		} else {
			return true
		}
	} else if (!(pairp(e) && alTruthy(xaeCaseProperP(e)))) {
		return true
	} else {
		hd := alHead(e)
		args := alTail(e)
		if (!(symbolp(hd) && (!(hd == nil)))) {
			return xaeT18bAuditExprs(e, env, tpset, effset, cns, wcons, ctx)
		} else {
			h := stringDowncase(alStr(hd))
			if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
				if alTruthy(xaeT18bHasForgedDynP(args)) {
					return xaeRaise("Type error: dyn values are built only by pack-dyn")
				} else if alEqual(h, "quasiquote") {
					return xaeT18bAuditExprs(xaeT12QqCode(e), env, tpset, effset, cns, wcons, ctx)
				} else {
					return true
				}
			} else if alEqual(h, "__xa_vec_lit") {
				if alTruthy(xaeT18bHasForgedDynP(args)) {
					return xaeRaise("Type error: dyn values are built only by pack-dyn")
				} else {
					return true
				}
			} else if alEqual(h, "pack-dyn") {
				return xaeT18bAuditPackDyn(args, env, tpset, effset, cns, wcons, ctx)
			} else if (alEqual(h, "vec") &&
				pairp(args) &&
				pairp(alHead(args)) &&
				symbolp(alHead(alHead(args))) &&
				alEqual(stringDowncase(alStr(alHead(alHead(args)))), "quote") &&
				pairp(alTail(alHead(args))) &&
				symbolp(alHead(alTail(alHead(args)))) &&
				alTruthy(xaeStrPfxP(stringDowncase(alStr(alHead(alTail(alHead(args))))), "__struct_ dyn:"))) {
				return xaeRaise("Type error: dyn values are built only by pack-dyn")
			} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
				if pairp(args) {
					env2 := xaeT18bAuditLetBnds(alHead(args), env, env, alEqual(h, "let*"), tpset, effset, cns, wcons, ctx)
					return xaeT18bAuditExprs(alTail(args), env2, tpset, effset, cns, wcons, ctx)
				} else {
					return true
				}
			} else if alEqual(h, "lambda") {
				return xaeT18bAuditLambda(args, env, tpset, effset, cns, wcons, ctx)
			} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
				if (pairp(args) && pairp(alTail(args))) {
					xaeT18bAuditParamTys(alHead(args), alAt(ctx, 0), tpset, effset)
					xaeT18bAuditExpr(alHead(alTail(args)), env, tpset, effset, cns, wcons, ctx)
					return xaeT18bAuditExprs(
						alTail(alTail(args)),
						xaeT18bBindParamsEnv(alHead(args), env),
						tpset,
						effset,
						cns,
						wcons,
						ctx,
					)
				} else {
					return true
				}
			} else if alEqual(h, "cond") {
				return xaeT18bAuditCond(args, env, tpset, effset, cns, wcons, ctx)
			} else if alEqual(h, "case") {
				if pairp(args) {
					xaeT18bAuditExpr(alHead(args), env, tpset, effset, cns, wcons, ctx)
					return xaeT18bAuditCaseCls(alTail(args), env, tpset, effset, cns, wcons, ctx)
				} else {
					return true
				}
			} else if alEqual(h, "match") {
				if pairp(args) {
					_s := xaeT18bAuditExpr(alHead(args), env, tpset, effset, cns, wcons, ctx)
					sty := xaeT18bInferTy(alHead(args), env, tpset, ctx)
					return xaeT18bAuditMatchCls(alTail(args), sty, 1, env, tpset, effset, cns, wcons, ctx)
				} else {
					return true
				}
			} else if alEqual(h, "recv-match") {
				return xaeT18bAuditMatchCls(args, nil, 1, env, tpset, effset, cns, wcons, ctx)
			} else if (alEqual(h, "if-some") || alEqual(h, "when-some")) {
				return xaeT18bAuditSome(h, args, env, tpset, effset, cns, wcons, ctx)
			} else if (alEqual(h, "if-match") || alEqual(h, "when-match")) {
				return xaeT18bAuditIfmatch(h, args, env, tpset, effset, cns, wcons, ctx)
			} else {
				xaeT18bAuditExprs(args, env, tpset, effset, cns, wcons, ctx)
				xaeT18bChkBiOpaque(h, args, env, tpset, ctx)
				if ((!(alHas(env, h))) && alHas(alAt(ctx, 1), h)) {
					return xaeT18bAuditWhereCall(h, alGet(alAt(ctx, 1), h), args, env, tpset, ctx)
				} else {
					return true
				}
			}
		}
	}
}

// Audits a sequence of expressions.
// local
func xaeT18bAuditExprs(es any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(es)) {
		return true
	} else {
		xaeT18bAuditExpr(alHead(es), env, tpset, effset, cns, wcons, ctx)
		return xaeT18bAuditExprs(alTail(es), env, tpset, effset, cns, wcons, ctx)
	}
}

// Audits `let`/`let*`/`par-let` binding annotations and initializers, returning the extended type env.
// local
func xaeT18bAuditLetBnds(bnds any, outer any, cur any, isStar bool, tpset any, effset any, cns any, wcons any, ctx any) any {
	if (!pairp(bnds)) {
		return cur
	} else {
		b := alHead(bnds)
		renv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT18bAuditLetBnds(alTail(bnds), outer, cur, isStar, tpset, effset, cns, wcons, ctx)
		} else {
			lhs := alHead(b)
			if (pairp(lhs) && pairp(alTail(lhs))) {
				xaeT18bAuditTyExpr(alHead(alTail(lhs)), alAt(ctx, 0), tpset, effset)
			} else {
				_ = true
			}
			xaeT18bAuditExprs(alTail(b), renv, tpset, effset, cns, wcons, ctx)
			next := func() any {
				if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil)) && pairp(alTail(lhs))) {
					return alPut(cur, stringDowncase(alStr(alHead(lhs))), alHead(alTail(lhs)))
				} else if (symbolp(lhs) && (!(lhs == nil))) {
					return alPut(cur, stringDowncase(alStr(lhs)), xaeT18bInferTy(alHead(alTail(b)), renv, tpset, ctx))
				} else {
					return cur
				}
			}()
			return xaeT18bAuditLetBnds(alTail(bnds), outer, next, isStar, tpset, effset, cns, wcons, ctx)
		}
	}
}

// Audits a `lambda` form's parameter/return type annotations and body expressions.
// local
func xaeT18bAuditLambda(args any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(args)) {
		return true
	} else {
		ps := alHead(args)
		after := alTail(args)
		hasRet := xaeReturnArrowP(after)
		body := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		xaeT18bAuditParamTys(ps, alAt(ctx, 0), tpset, effset)
		if alTruthy(hasRet) {
			xaeT18bAuditTyExpr(alHead(alTail(after)), alAt(ctx, 0), tpset, effset)
		} else {
			_ = true
		}
		return xaeT18bAuditExprs(body, xaeT18bBindParamsEnv(ps, env), tpset, effset, cns, wcons, ctx)
	}
}

// Audits `cond` clause lists.
// local
func xaeT18bAuditCond(cls any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeT18bAuditExprs(alHead(cls), env, tpset, effset, cns, wcons, ctx)
		} else {
			_ = true
		}
		return xaeT18bAuditCond(alTail(cls), env, tpset, effset, cns, wcons, ctx)
	}
}

// Audits `case` clause bodies.
// local
func xaeT18bAuditCaseCls(cls any, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeT18bAuditExprs(alTail(alHead(cls)), env, tpset, effset, cns, wcons, ctx)
		} else {
			_ = true
		}
		return xaeT18bAuditCaseCls(alTail(cls), env, tpset, effset, cns, wcons, ctx)
	}
}

// Audits `match` / `recv-match` clause patterns (for dyn opacity), record defaults, guards, and bodies.
// local
func xaeT18bAuditMatchCls(cls any, sty any, armIdx int64, env any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			pat := alHead(cl)
			_op := xaeT18bChkPatOpaque(pat, sty, armIdx, alAt(ctx, 0), tpset, ctx)
			_df := xaeT18WalkPatDflts(
				pat,
				func(de any) any {
					return xaeT18bAuditExpr(de, env, tpset, effset, cns, wcons, ctx)
				},
			)
			aenv := xaeT18bShadowPat(pat, env)
			rest := alTail(cl)
			if (pairp(rest) &&
				symbolp(alHead(rest)) &&
				alEqual(stringDowncase(alStr(alHead(rest))), ":when") &&
				pairp(alTail(rest))) {
				xaeT18bAuditExpr(alHead(alTail(rest)), aenv, tpset, effset, cns, wcons, ctx)
				xaeT18bAuditExprs(alTail(alTail(rest)), aenv, tpset, effset, cns, wcons, ctx)
			} else {
				xaeT18bAuditExprs(rest, aenv, tpset, effset, cns, wcons, ctx)
			}
		} else {
			_ = true
		}
		return xaeT18bAuditMatchCls(
			alTail(cls),
			sty,
			alWrap((armIdx + 1)),
			env,
			tpset,
			effset,
			cns,
			wcons,
			ctx,
		)
	}
}

// Audits parameter type annotations in `((x T) ...)` for nested `(dyn ...)` types.
// local
func xaeT18bAuditParamTys(ps any, smap any, tpset any, effset any) bool {
	if (!pairp(ps)) {
		return true
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p))) {
			xaeT18bAuditTyExpr(alHead(alTail(p)), smap, tpset, effset)
		} else {
			_ = true
		}
		return xaeT18bAuditParamTys(alTail(ps), smap, tpset, effset)
	}
}

// Audits one top-level `def` or impl method form under extra `tpset`/`effset`/`cns`/`wcons`.
// local
func xaeT18bAuditDef(f any, extraTpset any, extraEffset any, extraCns any, extraWcons any, ctx any) bool {
	if ((!pairp(alTail(f))) || (!pairp(alTail(alTail(f)))) || (!pairp(alTail(alTail(alTail(f)))))) {
		return true
	} else {
		smap := alAt(ctx, 0)
		hinfo := xaeParseFnHdr(alHead(alTail(f)))
		tpset := mapMerge(extraTpset, alAt(hinfo, 2))
		effset := mapMerge(extraEffset, alAt(hinfo, 4))
		cns := append(extraCns, alAt(hinfo, 5))
		wcons := append(extraWcons, alVecGetOr(hinfo, 6, nil))
		ps := nth(2, f)
		after := alTail(alTail(alTail(f)))
		hasRet := xaeReturnArrowP(after)
		after1 := func() any { if alTruthy(hasRet) { return alTail(alTail(after)) }; return after }()
		hasCap := alAnd(
			pairp(after1),
			func() any {
				return alAnd(pairp(alTail(after1)), func() any { return xaeTraitCapFormP(alHead(after1)) })
			},
		)
		rem := func() any { if alTruthy(hasCap) { return alTail(after1) }; return after1 }()
		cinfo := xaeSplitContractsLoop(rem, nil, nil, nil)
		env0 := xaeT18bBindParamsEnv(ps, map[any]any{})
		fnm := stringDowncase(alStr(alAt(hinfo, 0)))
		ctx1 := alPut(ctx, 4, fnm)
		xaeT18bAuditParamTys(ps, smap, tpset, effset)
		if alTruthy(hasRet) {
			xaeT18bAuditTyExpr(alHead(alTail(after)), smap, tpset, effset)
		} else {
			_ = true
		}
		return xaeT18bAuditExprs(alAt(cinfo, 3), env0, tpset, effset, cns, wcons, ctx1)
	}
}

// Audits one top-level form for Wave-T18B static rules (`dyn` object safety in decls, `pack-dyn`, `:where` effects).
// local
func xaeT18bAuditTop(f any, ctx any) bool {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
		return xaeT18bAuditExpr(f, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil, ctx)
	} else {
		h := stringDowncase(alStr(alHead(f)))
		smap := alAt(ctx, 0)
		if alEqual(h, "progn") {
			return xaeT18bAuditForms(alTail(f), ctx)
		} else if (alEqual(h, "struct") || alEqual(h, "defstruct")) {
			hi := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
			tpset := xaeTparamSet(alAt(hi, 2), map[any]any{})
			effset := xaeEvarEffps(alAt(hi, 2), map[any]any{})
			return xaeT18bAuditTyList(alTail(alTail(f)), smap, tpset, effset)
		} else if alEqual(h, "data") {
			hi := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
			tpset := xaeTparamSet(alAt(hi, 2), map[any]any{})
			effset := xaeEvarEffps(alAt(hi, 2), map[any]any{})
			return xaeT18bAuditTyList(alTail(alTail(f)), smap, tpset, effset)
		} else if alEqual(h, "type") {
			if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				hi := xaeParseTypeAliasHdr(alHead(alTail(f)))
				tps := alAt(hi, 2)
				tpset := xaeTparamSet(tps, map[any]any{})
				effset := xaeEvarEffps(tps, map[any]any{})
				return xaeT18bAuditTyExpr(nth(2, f), smap, tpset, effset)
			} else {
				return true
			}
		} else if alEqual(h, "trait") {
			return true
		} else if alEqual(h, "impl") {
			return xaeT18bAuditImpl(alTail(f), ctx)
		} else if alTruthy(xaeImplDefHeadP(alHead(f))) {
			return xaeT18bAuditDef(f, map[any]any{}, map[any]any{}, nil, nil, ctx)
		} else if (alEqual(h, "export") ||
			alEqual(h, "extern-c") ||
			alEqual(h, "export-c") ||
			alEqual(h, "defmacro") ||
			alEqual(h, "__xa_mod_priv_meta") ||
			alEqual(h, "__xa_type_meta")) {
			return true
		} else {
			return xaeT18bAuditExpr(f, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil, ctx)
		}
	}
}

// Audits all method definitions inside an `impl` form under its impl-level type/effect parameters and constraints.
// local
func xaeT18bAuditImpl(args any, ctx any) bool {
	if (!pairp(args)) {
		return true
	} else {
		smap := alAt(ctx, 0)
		isp := alAnd(
			xaeT15ImplParFormP(args),
			func() any {
				return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
			},
		)
		items := func() any { if alTruthy(isp) { return alTail(alTail(args)) }; return alTail(args) }()
		if alTruthy(isp) {
			tps, eps, cns, wcons := xaeParseFnTparamsLoop(alHead(args), "impl", map[any]any{}, nil, nil, nil)
			tpset := xaeTparamSet(tps, map[any]any{})
			effset := xaeTparamSet(eps, map[any]any{})
			cns2 := xaeT15MergeUnaryWcons(wcons, tpset, cns)
			return xaeT18bAuditImplItems(items, tpset, effset, cns2, wcons, ctx)
		} else {
			return xaeT18bAuditImplItems(items, map[any]any{}, map[any]any{}, nil, nil, ctx)
		}
	}
}

// Audits each `(def ...)` and `(:type ...)` entry inside an `impl` block.
// local
func xaeT18bAuditImplItems(items any, tpset any, effset any, cns any, wcons any, ctx any) bool {
	if (!pairp(items)) {
		return true
	} else {
		it := alHead(items)
		if (pairp(it) && alTruthy(xaeImplDefHeadP(alHead(it)))) {
			xaeT18bAuditDef(it, tpset, effset, cns, wcons, ctx)
		} else if (alTruthy(xaeT15AssocFormP(it)) && (xaeProperListLenLoop(it, 0) == 3)) {
			xaeT18bAuditTyExpr(nth(2, it), alAt(ctx, 0), tpset, effset)
		} else {
			_ = true
		}
		return xaeT18bAuditImplItems(alTail(items), tpset, effset, cns, wcons, ctx)
	}
}

// Audits every top-level form in `forms`.
// local
func xaeT18bAuditForms(forms any, ctx any) bool {
	if (!pairp(forms)) {
		return true
	} else {
		xaeT18bAuditTop(alHead(forms), ctx)
		return xaeT18bAuditForms(alTail(forms), ctx)
	}
}

// Registers both plain and generic struct constructors into `smap` for Wave-T15 raw type inference.
func xaeT18bRegStructCtor(f any, smap any) any {
	hdr := alHead(alTail(f))
	if (symbolp(hdr) && (!(hdr == nil))) {
		sn := stringDowncase(alStr(hdr))
		mp := xaeSplitModPrefix(sn)
		mk := alCat(alHead(mp), "make-", alTail(mp))
		return alPut(smap, alSym(alCat("__t15_ctor:", mk)), alSym(sn))
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		hi := xaeParseTypeHdr(hdr, "Struct error")
		sn := alAt(hi, 0)
		tps := alAt(hi, 2)
		mp := xaeSplitModPrefix(sn)
		mk := alCat(alHead(mp), "make-", alTail(mp))
		rfs := xaeDefstructRawFields(alTail(alTail(f)), xaeTparamSet(tps, map[any]any{}), smap)
		ftys := xaeT18bStructFtys(rfs, nil)
		return alPut(smap, alSym(alCat("__t15_gctor:", mk)), []any{sn, tps, ftys})
	} else {
		return smap
	}
}

// Infers an instantiated generic struct type for `(make-S arg ...)` during Wave-T15 raw type inference.
func xaeT18bInferT15Gctor(grec any, args any, env any, ctx any) any {
	sn := alAt(grec, 0)
	tps := alAt(grec, 1)
	ftys := alAt(grec, 2)
	ctpset := xaeTparamSet(tps, map[any]any{})
	atys := xaeT15InferArgTys(args, env, ctx, nil)
	ok, b := xaeT15MatchTyList(ftys, atys, ctpset, alAt(ctx, 0), map[any]any{})
	if (alTruthy(ok) && alTruthy(xaeT12sSubsetMapP(tps, b))) {
		return alCons(alSym(sn), xaeT18bLookupTps(tps, b, nil))
	} else {
		return nil
	}
}

// Post-load Wave-T18B static audit over `forms` once all traits and impls are registered in `smap`.
func xaeT18bAuditProgram(forms any, smap any) bool {
	if (!(alTruthy(xaeT18bProgNeedsAuditP(forms, smap)))) {
		return true
	} else {
		return xaeT18bAuditForms(forms, xaeT18bCollectCtx(forms, smap))
	}
}

// Constraint entries `#(trait param-index)` of a definition's `:where` clause that determine an effect variable
// of its capability clause: the constraint's first type argument must be the declared type of a parameter
// (index -1 when none is, so the call is charged the trait's upper bound).
func xaeT18bCapsWspec(wcons any, params any, effset any, acc any) any {
	if (!pairp(wcons)) {
		return reverse(acc)
	} else {
		c := alHead(wcons)
		if (vecp(c) &&
			alEq(alAt(c, 0), alSym("trait")) &&
			pairp(alAt(c, 2)) &&
			alTruthy(xaeCapsMentionsP(alTail(alAt(c, 2)), effset))) {
			return xaeT18bCapsWspec(
				alTail(wcons),
				params,
				effset,
				alCons([]any{stringDowncase(alStr(alAt(c, 1))), xaeT18bParamOfType(params, alHead(alAt(c, 2)), 0)}, acc),
			)
		} else {
			return xaeT18bCapsWspec(alTail(wcons), params, effset, acc)
		}
	}
}

// Index of the first parameter annotated exactly with type `ty`, or -1.
func xaeT18bParamOfType(ps any, ty any, i int64) int64 {
	if (!pairp(ps)) {
		return -1
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		alEqual(xaeFormatSexp(alHead(alTail(alHead(ps)))), xaeFormatSexp(ty))) {
		return i
	} else {
		return xaeT18bParamOfType(alTail(ps), ty, alWrap((i + 1)))
	}
}

// Capabilities the instances selected by constraint entries may use: the exact effects of the impl a concrete
// argument selects, else the trait's upper bound (every capability any of its impls names), which bounds every
// instance, parameterized impls included.
func xaeT18bCapsWspecUb(ws any, argVals any, genv any) int64 {
	if (!pairp(ws)) {
		return 0
	} else {
		w := alHead(ws)
		tr := alAt(w, 0)
		i := alAt(w, 1)
		smap := xaeGenvStructs(genv)
		v := func() any { if ((i >= 0) && (i < xaeProperListLenLoop(argVals, 0))) { return nth(i, argVals) }; return nil }()
		ty := func() any { if (i >= 0) { return xaeTraitValTyname(v, smap) }; return nil }()
		r := func() any { if (ty == nil) { return nil }; return xaeT18bEffOf(tr, []any{alSym(ty)}, smap, 0) }()
		m := func() any { if (alTruthy(r) && alTruthy(xaeT18bCapsListsConcreteP(alTail(r)))) { return xaeT18bCapsListsMask(alTail(r), 0) }; return xaeT18bTraitCapsUb(tr, smap) }()
		return (m | xaeT18bCapsWspecUb(alTail(ws), argVals, genv))
	}
}

// True when normalized effect lists name only capabilities (no effect variable left open).
func xaeT18bCapsListsConcreteP(ls any) bool {
	if (!pairp(ls)) {
		return true
	} else if alTruthy(xaeT18bCapsNamesP(alHead(ls))) {
		return xaeT18bCapsListsConcreteP(alTail(ls))
	} else {
		return nil
	}
}

// True when every `"!cap"` of a normalized effect list is a capability name.
func xaeT18bCapsNamesP(xs any) bool {
	if (!pairp(xs)) {
		return true
	} else if (stringp(alHead(xs)) &&
		(alLen(alHead(xs)) > 1) &&
		alTruthy(xaeCapNameValidP(alSub(alHead(xs), 1, alLen(alHead(xs)))))) {
		return xaeT18bCapsNamesP(alTail(xs))
	} else {
		return nil
	}
}

// OR of the capability masks of normalized effect lists.
func xaeT18bCapsListsMask(ls any, acc int64) int64 {
	if (!pairp(ls)) {
		return acc
	} else {
		return xaeT18bCapsListsMask(alTail(ls), (acc | xaeT18bCapsNamesMask(alHead(ls), 0)))
	}
}

// OR of the capability masks of one normalized effect list.
func xaeT18bCapsNamesMask(xs any, acc int64) int64 {
	if (!pairp(xs)) {
		return acc
	} else if (stringp(alHead(xs)) && (alLen(alHead(xs)) > 1)) {
		m := xaeCapNameMask(alSub(alHead(xs), 1, alLen(alHead(xs))))
		return xaeT18bCapsNamesMask(alTail(xs), func() any { if (m > 0) { return (acc | m) }; return acc }())
	} else {
		return xaeT18bCapsNamesMask(alTail(xs), acc)
	}
}

// Upper bound on any instance's effects for trait `tr`: every capability named in an effect argument of any impl.
func xaeT18bTraitCapsUb(tr string, smap any) int64 {
	return xaeT18bImplEffsUb(mapKeys(smap), alCat("__impl_eff:", alCat(tr, ":")), smap, 0)
}

// Worker of `xae-t18b-trait-caps-ub` over the type registry keys.
func xaeT18bImplEffsUb(ks any, pfx string, smap any, acc int64) int64 {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		ks2 := func() any { if symbolp(k) { return alStr(k) }; return "" }()
		hit := ((alLen(ks2) >= alLen(pfx)) && alEqual(alSub(ks2, 0, alLen(pfx)), pfx))
		rec := func() any { if alTruthy(hit) { return alGet(smap, k) }; return nil }()
		m := func() any {
			if (!vecp(rec)) {
				return 0
			} else if alEq(alAt(rec, 0), alSym("conc")) {
				return xaeT18bCapsListsMask(alAt(rec, 1), 0)
			} else {
				return xaeT18bCapsRawMask(alAt(rec, 4), 0)
			}
		}()
		return xaeT18bImplEffsUb(alTail(ks), pfx, smap, (acc | m))
	}
}

// Capability mask of the concrete capabilities in raw impl effect arguments (variables skipped).
func xaeT18bCapsRawMask(xs any, acc int64) int64 {
	if (!pairp(xs)) {
		return acc
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		s := stringDowncase(alStr(alHead(xs)))
		m := func() any { if (alLen(s) > 1) { return xaeCapNameMask(alSub(s, 1, alLen(s))) }; return 0 }()
		return xaeT18bCapsRawMask(alTail(xs), func() any { if (m > 0) { return (acc | m) }; return acc }())
	} else if pairp(alHead(xs)) {
		return xaeT18bCapsRawMask(alTail(xs), xaeT18bCapsRawMask(alHead(xs), acc))
	} else {
		return xaeT18bCapsRawMask(alTail(xs), acc)
	}
}

