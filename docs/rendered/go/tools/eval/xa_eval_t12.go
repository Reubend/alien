// [Alien pure view (go) | 273 fns, 0 structs | 2 effectful]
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

// Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`.
func xaeT12QuoteTypeP(texpr any) bool {
	return (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "quote") &&
		pairp(alTail(texpr)) &&
		(alTail(alTail(texpr)) == nil))
}

// Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
// (a list, string, number, or the reserved nil/t/_ spellings).
func xaeT12SingletonName(texpr any) any {
	p := alHead(alTail(texpr))
	if (symbolp(p) && (!(p == nil))) {
		low := stringDowncase(alStr(p))
		if (alEqual(low, "nil") || alEqual(low, "t") || alEqual(low, "_")) {
			return nil
		} else {
			return low
		}
	} else {
		return nil
	}
}

// Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload.
func xaeT12ChkSingleton(texpr any) any {
	low := xaeT12SingletonName(texpr)
	if (low == nil) {
		return xaeRaise(alCat("Type error: invalid singleton symbol literal type ", xaeFormatSexp(texpr), " (only a plain symbol inhabits a singleton)"))
	} else {
		return low
	}
}

// Runtime descriptor of a validated singleton symbol literal type.
func xaeT12SingletonPt(texpr any) string {
	return alCat("sym:", xaeT12ChkSingleton(texpr))
}

// Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive).
func xaeT12SingletonOkP(pt string, v any) bool {
	return (symbolp(v) && (!(v == nil)) && alEqual(stringDowncase(alStr(v)), alSub(pt, 4, alLen(pt))))
}

// Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N.
func xaeT12LenvarPtP(pt any) bool {
	return (stringp(pt) && alTruthy(xaeStrPfxP(pt, "xlen:")))
}

// Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...).
func xaeT12LenvarHead(pt string) string {
	return alSub(pt, 5, stringFind(pt, ":", 5))
}

// Length-variable name carried by a length-variable descriptor.
func xaeT12LenvarVar(pt string) string {
	return alSub(pt, alWrap((stringFind(pt, ":", 5) + 1)), alLen(pt))
}

// Readable spelling of a length-indexed vector type for guard diagnostics.
func xaeT12LenvarName(pt string) string {
	return alCat("(", xaeT12LenvarHead(pt), " ", xaeT12LenvarVar(pt), ")")
}

// Descriptor prefix a resolved concrete length uses, per length-indexed family.
func xaeT12LenPfx(hd string) string {
	if alEqual(hd, "vec") {
		return "vecn:"
	} else {
		return xaeTypedVecPfx(hd)
	}
}

// Builds the erased length-variable descriptor for one length-indexed container head.
func xaeT12LenvarPt(hd string, x any) string {
	return alCat("xlen:", hd, ":", stringDowncase(alStr(x)))
}

// True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
// is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
func xaeT12LenSymP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(!(alEq(x, true))) &&
		(!alTruthy(xaeSymBangP(x))) &&
		(!alTruthy(xaeKnownTypeSymP(x))))
}

// Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently.
func xaeT12ChkLenvarScope(x any, tpset any, texpr any) any {
	if (alTruthy(xaeT12LenSymP(x)) && (!(alTruthy(xaeLrTpP(tpset, stringDowncase(alStr(x))))))) {
		return xaeRaise(alCat("Type error: undeclared length variable ", stringDowncase(alStr(x)), " in ", xaeFormatSexp(texpr)))
	} else {
		return true
	}
}

// Element count of any length-indexed container value, or -1 when the value carries no length.
func xaeT12ValLen(v any) int64 {
	if f64Vecp(v) {
		return alLen(v)
	} else if i64Vecp(v) {
		return alLen(v)
	} else if f32Vecp(v) {
		return alLen(v)
	} else if i32Vecp(v) {
		return alLen(v)
	} else if u8Vecp(v) {
		return alLen(v)
	} else if alTruthy(xaePlainVecP(v)) {
		return alLen(v)
	} else {
		return -1
	}
}

// True when any parameter descriptor carries a length variable; the only case the entry equality check runs.
func xaeT12AnyLenvarP(pts any) bool {
	return (pairp(pts) &&
		(alTruthy(xaeT12LenvarPtP(alHead(pts))) || alTruthy(xaeT12AnyLenvarP(alTail(pts)))))
}

// Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one.
func xaeT12LookupLenvar(var_ string, pts any, vals any) int64 {
	if ((pts == nil) || (vals == nil)) {
		return -1
	} else if (alTruthy(xaeT12LenvarPtP(alHead(pts))) && alEqual(xaeT12LenvarVar(alHead(pts)), var_)) {
		return xaeT12ValLen(alHead(vals))
	} else {
		return xaeT12LookupLenvar(var_, alTail(pts), alTail(vals))
	}
}

// Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree.
func xaeT12LenvarLoop(pts any, vals any, seen any, cname string) any {
	if ((pts == nil) || (vals == nil)) {
		return true
	} else if (!alTruthy(xaeT12LenvarPtP(alHead(pts)))) {
		return xaeT12LenvarLoop(alTail(pts), alTail(vals), seen, cname)
	} else {
		var_ := xaeT12LenvarVar(alHead(pts))
		l := xaeT12ValLen(alHead(vals))
		prev := alGet(seen, var_)
		if (l < 0) {
			return xaeT12LenvarLoop(alTail(pts), alTail(vals), seen, cname)
		} else if (prev == nil) {
			return xaeT12LenvarLoop(alTail(pts), alTail(vals), alPut(seen, var_, l), cname)
		} else if alEqual(prev, l) {
			return xaeT12LenvarLoop(alTail(pts), alTail(vals), seen, cname)
		} else {
			return xaeRaise(alCat("Type error: length variable ", var_, " in ", cname, ": expected ", alStr(prev), ", got ", alStr(l)))
		}
	}
}

// Entry guard enforcing that every parameter annotated with one length variable has the same length.
func xaeT12CheckLenvars(pts any, vals any, cname string) any {
	if alTruthy(xaeT12AnyLenvarP(pts)) {
		return xaeT12LenvarLoop(pts, vals, map[any]any{}, cname)
	} else {
		return true
	}
}

// Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
// checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
func xaeT12RtLenvar(rt any, pts any, vals any) any {
	if (!alTruthy(xaeT12LenvarPtP(rt))) {
		return rt
	} else {
		hd := xaeT12LenvarHead(rt)
		l := xaeT12LookupLenvar(xaeT12LenvarVar(rt), pts, vals)
		if (l < 0) {
			return hd
		} else {
			return alCat(xaeT12LenPfx(hd), alStr(l))
		}
	}
}

// Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement.
func xaeT12RefineBadHeadP(s string) bool {
	return (alTruthy(xaeBuiltinTypeCtorP(s)) ||
		alTruthy(xaeTypedVecHeadP(s)) ||
		alEqual(s, "quote") ||
		alEqual(s, "record") ||
		alEqual(s, "!record"))
}

// True when every element of a proper list is a pair, the shape each refinement predicate must have.
func xaeT12AllPairsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (!pairp(alHead(xs))) {
		return nil
	} else {
		return xaeT12AllPairsP(alTail(xs))
	}
}

// True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling.
func xaeT12BinderP(b any) bool {
	return (symbolp(b) &&
		(!(b == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(b))
			return ((!(alEqual(s, "t"))) && (!(alEqual(s, "_"))) && (!(alEqual(s, "nil"))))
		}()))
}

// Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult.
func xaeT12RefineShapeP(texpr any) bool {
	return (pairp(texpr) &&
		(xaeProperListLenLoop(texpr, 0) >= 3) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		(!alTruthy(xaeSymBangP(alHead(texpr)))) &&
		(!alTruthy(xaeT12RefineBadHeadP(stringDowncase(alStr(alHead(texpr)))))) &&
		alTruthy(xaeT12BinderP(alHead(alTail(texpr)))) &&
		alTruthy(xaeT12AllPairsP(alTail(alTail(texpr)))))
}

// True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
// another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
func xaeT12RefineBaseP(hd any, smap any, tpset any) bool {
	s := stringDowncase(alStr(hd))
	return ((!(alHas(tpset, s))) &&
		(alTruthy(xaeAtomicTypeSymP(hd)) ||
			alTruthy(func() any {
				ar := xaeLookupTdeclArity(s, smap)
				return ((!(ar == nil)) && (ar == 0))
			}())))
}

// Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope.
func xaeT12RefineP(texpr any, smap any, tpset any) bool {
	return (alTruthy(xaeT12RefineShapeP(texpr)) && alTruthy(xaeT12RefineBaseP(alHead(texpr), smap, tpset)))
}

// True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
// requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
// the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
// written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
// `(type Even (i64 p ...))` beside `(def (g p) ...)`).
func xaeT12BinderTpP(texpr any, smap any, tpset any) bool {
	return (alTruthy(xaeT12RefineP(texpr, smap, tpset)) &&
		alHas(tpset, stringDowncase(alStr(alHead(alTail(texpr))))))
}

// Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
// diagnostic for the type application it spells.
func xaeT12ChkBinderTp(texpr any, smap any, tpset any) any {
	if alTruthy(xaeT12BinderTpP(texpr, smap, tpset)) {
		return xaeT12RaiseTapp(texpr, smap)
	} else {
		return true
	}
}

// Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
// its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
func xaeT12RaiseTapp(texpr any, smap any) any {
	b := stringDowncase(alStr(alHead(texpr)))
	return xaeRaise(alCat("Type error: Type ", func() any { if (xaeLookupAlias(b, smap) == nil) { return "" }; return "alias " }(), b, " expects 0 type arguments, got ", alStr(xaeProperListLenLoop(alTail(texpr), 0))))
}

// `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
// scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
// definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
// checked over the whole program by `xae-t12-sc-walk`.
func xaeT12ChkBinderTpOwn(texpr any, smap any, tpset any) any {
	if (alTruthy(xaeT12BinderTpP(texpr, smap, tpset)) &&
		(!(alHas(alMapGetOr(smap, alSym("__all_tparams"), map[any]any{}), stringDowncase(alStr(alHead(alTail(texpr)))))))) {
		return xaeT12ChkBinderTp(texpr, smap, tpset)
	} else {
		return true
	}
}

// Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched.
func xaeT12SubstSym(e any, from string, to_2 any) any {
	if (symbolp(e) && (!(e == nil)) && alEqual(stringDowncase(alStr(e)), from)) {
		return to_2
	} else if (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alTruthy(func() any {
			hs := stringDowncase(alStr(alHead(e)))
			return (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit"))
		}())) {
		return e
	} else if pairp(e) {
		return alCons(xaeT12SubstSym(alHead(e), from, to_2), xaeT12SubstSym(alTail(e), from, to_2))
	} else {
		return e
	}
}

// True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
// datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
func xaeT12StructuredP(stk any) bool {
	if (!pairp(stk)) {
		return nil
	} else {
		x := alHead(stk)
		hs := func() any { if (pairp(x) && symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		if (!pairp(x)) {
			return xaeT12StructuredP(alTail(stk))
		} else if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return xaeT12StructuredP(alTail(stk))
		} else if (alEqual(hs, "let") ||
			alEqual(hs, "let*") ||
			alEqual(hs, "par-let") ||
			alEqual(hs, "lambda") ||
			alEqual(hs, "bind") ||
			alEqual(hs, "mv-let") ||
			alEqual(hs, "case") ||
			alEqual(hs, "cond") ||
			alEqual(hs, "match") ||
			alEqual(hs, "recv-match") ||
			alEqual(hs, "quasiquote") ||
			alEqual(hs, "def") ||
			alEqual(hs, "def-") ||
			alEqual(hs, "defun") ||
			alEqual(hs, "defun-local") ||
			alEqual(hs, "defmacro")) {
			return true
		} else {
			return xaeT12StructuredP(xaeT12PushElems(x, alTail(stk)))
		}
	}
}

// Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element.
func xaeT12PushElems(xs any, stk any) any {
	if pairp(xs) {
		return xaeT12PushElems(alTail(xs), alCons(alHead(xs), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(xs, stk)
	}
}

// True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter).
func xaeT12MentionsP(e any, nm string) bool {
	if (symbolp(e) && (!(e == nil))) {
		return alEqual(stringDowncase(alStr(e)), nm)
	} else if pairp(e) {
		return (alTruthy(xaeT12MentionsP(alHead(e), nm)) || alTruthy(xaeT12MentionsP(alTail(e), nm)))
	} else {
		return nil
	}
}

// Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
// (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
// compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
// x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
// constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
func xaeT12RebindPred(e any, from string, to_2 any) any {
	if ((symbolp(to_2) &&
			(!(to_2 == nil)) &&
			(!(alEqual(from, stringDowncase(alStr(to_2))))) &&
			alTruthy(xaeT12MentionsP(e, stringDowncase(alStr(to_2))))) ||
		alTruthy(xaeT12StructuredP([]any{e}))) {
		return []any{alSym("let"), []any{[]any{alSym(from), to_2}}, e}
	} else {
		return xaeT12SubstSym(e, from, to_2)
	}
}

// Rewrites every predicate of a refinement's predicate list onto `to`.
func xaeT12SubstPreds(ps any, from string, to_2 any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		return xaeT12SubstPreds(alTail(ps), from, to_2, alCons(xaeT12RebindPred(alHead(ps), from, to_2), acc))
	}
}

// Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
// predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
func xaeT12LvlP(e any) bool {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "__xa_t12_lvl") &&
		pairp(alTail(e)) &&
		symbolp(alHead(alTail(e))) &&
		(!(alHead(alTail(e)) == nil)))
}

// Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
// binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
// base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
// `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
func xaeT12RefineMerge(eb any, b any, preds any, smap any, tpset any) any {
	if alTruthy(xaeT12RefineP(eb, smap, tpset)) {
		return alCons(alHead(eb), alCons(b, append(xaeT12BaseLvls(alTail(alTail(eb)), alHead(alTail(eb)), nil, nil), preds)))
	} else {
		return alCons(eb, alCons(b, preds))
	}
}

// Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
// one level under its binder `bb`.
func xaeT12BaseLvls(ps any, bb any, lacc any, pacc any) any {
	if (!pairp(ps)) {
		return reverse(func() any { if (pacc == nil) { return lacc }; return alCons(alCons(alSym("__xa_t12_lvl"), alCons(bb, reverse(pacc))), lacc) }())
	} else if alTruthy(xaeT12LvlP(alHead(ps))) {
		return xaeT12BaseLvls(alTail(ps), bb, alCons(alHead(ps), lacc), pacc)
	} else {
		return xaeT12BaseLvls(alTail(ps), bb, lacc, alCons(alHead(ps), pacc))
	}
}

// Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
// predicate must be present (the shape test already requires each to be a pair).
func xaeT12ValidateRefine(texpr any, smap any, tpset any, effset any) any {
	xaeValidateTypeExpr(alHead(texpr), smap, tpset, effset, nil, nil)
	if pairp(alTail(alTail(texpr))) {
		return true
	} else {
		return xaeRaise(alCat("Type error: refinement ", xaeFormatSexp(texpr), " needs at least one predicate"))
	}
}

// Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
// arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
func xaeT12ModRefineBaseArityP(hd any, typs any, aliases any, modmap any, tpset any) bool {
	s := stringDowncase(alStr(hd))
	return ((!(alHas(tpset, s))) &&
		(alTruthy(xaeAtomicTypeSymP(hd)) ||
			alTruthy(func() any {
				ar := xaeModLookupTypeArity(s, typs, aliases, modmap)
				return ((!(ar == nil)) && (ar == 0))
			}())))
}

// Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
// included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
// this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
func xaeT12ModRefineBaseP(hd any, tpset any, env any) bool {
	return xaeT12ModRefineBaseArityP(
		hd,
		mapMerge(alVecGetOr(env, 12, map[any]any{}), xaeModAllTypesMap(env)),
		alAt(env, 5),
		alAt(env, 6),
		tpset,
	)
}

// Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
// non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
// keeps reporting its own diagnostic, in its own order.
func xaeT12MaybeRefinedP(texpr any, smap any, tpset any) bool {
	return (alTruthy(xaeT12RefineP(texpr, smap, tpset)) ||
		(symbolp(texpr) &&
			(!(texpr == nil)) &&
			(!alTruthy(xaeSymBangP(texpr))) &&
			(!(alHas(tpset, stringDowncase(alStr(texpr))))) &&
			alTruthy(func() any {
				arec := xaeLookupAlias(stringDowncase(alStr(texpr)), smap)
				return ((!(arec == nil)) && (alAt(arec, 0) == nil))
			}())))
}

// Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise.
func xaeT12RefineOf(texpr any, smap any, tpset any) any {
	if (!(alTruthy(xaeT12MaybeRefinedP(texpr, smap, tpset)))) {
		return nil
	} else {
		et := xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{})
		if alTruthy(xaeT12RefineP(et, smap, tpset)) {
			return alCons(stringDowncase(alStr(alHead(alTail(et)))), alTail(alTail(et)))
		} else {
			return nil
		}
	}
}

// Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
// or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
func xaeT12PredsFor(texpr any, smap any, tpset any, to_2 any) any {
	if (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "?") &&
		pairp(alTail(texpr)) &&
		(alTail(alTail(texpr)) == nil)) {
		inner := xaeT12PredsFor(alHead(alTail(texpr)), smap, tpset, to_2)
		if (inner == nil) {
			return nil
		} else {
			return []any{[]any{alSym("if"), []any{alSym("null"), to_2}, true, xaeT12Conj(inner)}}
		}
	} else {
		r := xaeT12RefineOf(texpr, smap, tpset)
		if (r == nil) {
			rp := xaeT15RecRefinePreds(texpr, smap, tpset, to_2)
			if (rp == nil) {
				return xaeT12eCtrPredsFor(texpr, smap, tpset, to_2, map[any]any{})
			} else {
				return rp
			}
		} else {
			return xaeT12LvlPreds(alTail(r), alHead(r), to_2, nil)
		}
	}
}

// Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
// from `b`, so no level is ever rebound under another level's binder.
func xaeT12LvlPreds(ps any, b string, to_2 any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else if alTruthy(xaeT12LvlP(alHead(ps))) {
		return xaeT12LvlPreds(
			alTail(ps),
			b,
			to_2,
			xaeRevAppend(
				xaeT12SubstPreds(
					alTail(alTail(alHead(ps))),
					stringDowncase(alStr(alHead(alTail(alHead(ps))))),
					to_2,
					nil,
				),
				acc,
			),
		)
	} else {
		return xaeT12LvlPreds(alTail(ps), b, to_2, alCons(xaeT12RebindPred(alHead(ps), b, to_2), acc))
	}
}

// One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
// capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
func xaeT12LvlLets(ps any, b string, to_2 any, acc any, outer any) any {
	if (!pairp(ps)) {
		return reverse(func() any { if (outer == nil) { return acc }; return alCons(alCons(alSym("let"), alCons([]any{[]any{alSym(b), to_2}}, reverse(outer))), acc) }())
	} else if alTruthy(xaeT12LvlP(alHead(ps))) {
		return xaeT12LvlLets(
			alTail(ps),
			b,
			to_2,
			alCons(alCons(alSym("let"), alCons([]any{[]any{alHead(alTail(alHead(ps))), to_2}}, alTail(alTail(alHead(ps))))), acc),
			outer,
		)
	} else {
		return xaeT12LvlLets(alTail(ps), b, to_2, acc, alCons(alHead(ps), outer))
	}
}

// Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none.
func xaeT12Conj(ps any) any {
	if (ps == nil) {
		return nil
	} else if (alTail(ps) == nil) {
		return alHead(ps)
	} else {
		return alCons(alSym("and"), ps)
	}
}

// Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation.
func xaeT12ValuesRetPreds(slots any, idx int64, smap any, tpset any, acc any) any {
	if (!pairp(slots)) {
		return reverse(acc)
	} else {
		rsym := func() any { if (idx == 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }()
		ps := xaeT12PredsFor(alHead(slots), smap, tpset, rsym)
		return xaeT12ValuesRetPreds(alTail(slots), alWrap((idx + 1)), smap, tpset, xaeRevAppend(ps, acc))
	}
}

// Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
// base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
func xaeT12RetRefine(rawret any, smap any, tpset any) any {
	if (pairp(rawret) &&
		symbolp(alHead(rawret)) &&
		(!(alHead(rawret) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rawret))), "values") &&
		pairp(alTail(rawret))) {
		vps := xaeT12ValuesRetPreds(alTail(rawret), 0, smap, tpset, nil)
		if (vps == nil) {
			return nil
		} else {
			return alCons(rawret, xaeT12Conj(vps))
		}
	} else {
		ps := xaeT12PredsFor(rawret, smap, tpset, alSym("result"))
		if (ps == nil) {
			return nil
		} else {
			return alCons(func() any { if alTruthy(xaeT12RefineP(rawret, smap, tpset)) { return alHead(rawret) }; return rawret }(), xaeT12Conj(ps))
		}
	}
}

// Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12CheckTypedBinder(lhs any, lenv XaeLenv, genv any, who string) (any, any) {
	if (alTruthy(xaeGenvCtr(genv)) &&
		pairp(lhs) &&
		symbolp(alHead(lhs)) &&
		(!(alHead(lhs) == nil)) &&
		pairp(alTail(lhs)) &&
		(alTail(alTail(lhs)) == nil)) {
		smap := xaeGenvStructs(genv)
		tsent := xaeLenvFind(alSym("__xa_tscope"), lenv)
		tpset := func() any { if (tsent == nil) { return map[any]any{} }; return alHead(alTail(tsent)) }()
		ps := xaeT12PredsFor(alHead(alTail(lhs)), smap, tpset, alHead(lhs))
		if (ps == nil) {
			return true, genv
		} else {
			return xaeCheckContractList(ps, lenv, genv, who, who)
		}
	} else {
		return true, genv
	}
}

// Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT12CheckBindList(rawVars any, lenv XaeLenv, genv any, who string) (any, any) {
	if ((!alTruthy(xaeGenvCtr(genv))) || (!pairp(rawVars))) {
		return true, genv
	} else {
		_, ng := xaeT12CheckTypedBinder(alHead(rawVars), lenv, genv, who)
		return xaeT12CheckBindList(alTail(rawVars), lenv, ng, who)
	}
}

// Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking.
func xaeT12BindEnsResults(res any, callLenv XaeLenv) XaeLenv {
	if alTruthy(xaeMvp(res)) {
		return xaeT12BindEnsSlots(alTail(res), 0, callLenv)
	} else {
		return alCons(alCons(alSym("result"), xaeSingle(res)), callLenv)
	}
}

// Helper binding positional multi-value slots into `env` for `ensures` evaluation.
func xaeT12BindEnsSlots(vals any, idx int64, env XaeLenv) XaeLenv {
	if (!pairp(vals)) {
		return env
	} else {
		rsym := func() any { if (idx == 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }()
		return xaeT12BindEnsSlots(alTail(vals), alWrap((idx + 1)), alCons(alCons(rsym, alHead(vals)), env))
	}
}

// Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
// given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
// checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
// passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
// `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
func xaeT12RetAlias2(rp any, smap any, tpset any) any {
	if (alTail(rp) == nil) {
		return rp
	} else {
		ps := xaeT12PredsFor(alHead(rp), smap, tpset, alSym("result"))
		if (ps == nil) {
			return rp
		} else {
			return alCons(xaeT12Unrefine(alHead(rp), smap), xaeT12Conj(append(ps, []any{alTail(rp)})))
		}
	}
}

// A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
// signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
// plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
// itself a refinement (`(i64 str (list i64))` only looks like one).
func xaeT12Unrefine(ty any, smap any) any {
	if (!pairp(ty)) {
		return ty
	} else if alTruthy(xaeT12RefineP(ty, smap, map[any]any{})) {
		return xaeT12Unrefine(alHead(ty), smap)
	} else if (symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		pairp(alTail(ty)) &&
		pairp(alHead(alTail(ty))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(ty)))
			return (alEqual(h, "fn") || alEqual(h, "function"))
		}())) {
		return alCons(alHead(ty), alCons(xaeT12UnrefineList(alHead(alTail(ty)), smap, nil), xaeT12UnrefineList(alTail(alTail(ty)), smap, nil)))
	} else {
		return xaeT12UnrefineList(ty, smap, nil)
	}
}

// Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is).
func xaeT12UnrefineList(xs any, smap any, acc any) any {
	if pairp(xs) {
		return xaeT12UnrefineList(alTail(xs), smap, alCons(xaeT12Unrefine(alHead(xs), smap), acc))
	} else {
		return xaeRevOnto(acc, xs)
	}
}

// Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
// field's own constructor parameter, in field order.
func xaeT12FieldReqs(rawFields any, fields any, smap any, tpset any) any {
	if ((!pairp(rawFields)) || (!pairp(fields))) {
		return nil
	} else {
		return append(
			func() any { if (pairp(alHead(rawFields)) && pairp(alTail(alHead(rawFields)))) { return xaeT12PredsFor(alHead(alTail(alHead(rawFields))), smap, tpset, alHead(fields)) }; return nil }(),
			xaeT12FieldReqs(alTail(rawFields), alTail(fields), smap, tpset),
		)
	}
}

// Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
// `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
func xaeT12FieldUpdReqs(rawFields any, smap any, tpset any) any {
	if (!pairp(rawFields)) {
		return nil
	} else {
		return alCons(func() any { if (pairp(alHead(rawFields)) && pairp(alTail(alHead(rawFields)))) { return xaeT12PredsFor(alHead(alTail(alHead(rawFields))), smap, tpset, alSym("__xa_snv")) }; return nil }(), xaeT12FieldUpdReqs(alTail(rawFields), smap, tpset))
	}
}

// Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
// `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
// the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
func xaeT12Tscope(tpset any) any {
	if (alLen(tpset) == 0) {
		return nil
	} else {
		return []any{alCons(alSym("__xa_tscope"), alCons(tpset, map[any]any{}))}
	}
}

// Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`.
func xaeT12BaseType(texpr any, smap any, tpset any) any {
	return xaeTypeUnstruct(xaeT12Unrefine(xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{}), smap))
}

// Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
// method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
// type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
// its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
// Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
// and silently dropped under `--check-contracts` while every compiled build rejected the impl.
func xaeT12TraitSig(params any, ret any, ctrs any, smap any, tpset any) any {
	ps, reqs := xaeT12TraitParams(params, smap, tpset, nil, nil)
	rr := xaeT12TraitRet(ret, smap, tpset)
	return []any{
		ps,
		func() any { if (rr == nil) { return ret }; return alHead(rr) }(),
		append(
			reqs,
			append(
				func() any { if (rr == nil) { return nil }; return []any{[]any{alSym("ensures"), alTail(rr)}} }(),
				ctrs,
			),
		),
	}
}

// Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
// predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
func xaeT12TraitParams(ps any, smap any, tpset any, pacc any, racc any) (any, any) {
	if (!pairp(ps)) {
		return reverse(pacc), reverse(racc)
	} else {
		p := alHead(ps)
		preds := func() any {
			if (pairp(p) &&
				symbolp(alHead(p)) &&
				(!(alHead(p) == nil)) &&
				pairp(alTail(p)) &&
				(alTail(alTail(p)) == nil)) {
				return xaeT12PredsFor(alHead(alTail(p)), smap, tpset, alHead(p))
			} else {
				return nil
			}
		}()
		if (preds == nil) {
			return xaeT12TraitParams(alTail(ps), smap, tpset, alCons(p, pacc), racc)
		} else {
			return xaeT12TraitParams(
				alTail(ps),
				smap,
				tpset,
				alCons([]any{alHead(p), xaeT12BaseType(alHead(alTail(p)), smap, tpset)}, pacc),
				xaeT12ReqsOnto(preds, racc),
			)
		}
	}
}

// Pushes one `(requires p)` clause per predicate onto a reversed clause list.
func xaeT12ReqsOnto(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		return xaeT12ReqsOnto(alTail(ps), alCons([]any{alSym("requires"), alHead(ps)}, acc))
	}
}

// Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
// refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
// nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
// other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
// written.
func xaeT12TraitRet(ret any, smap any, tpset any) any {
	rr := xaeT12RetRefine(ret, smap, tpset)
	if (!(rr == nil)) {
		return alCons(xaeT12BaseType(ret, smap, tpset), alTail(rr))
	} else if (pairp(ret) &&
		(xaeProperListLenLoop(ret, 0) == 2) &&
		(!(alHead(ret) == nil)) &&
		alTruthy(xaeT12RetPredFormP(alHead(alTail(ret)), smap, tpset))) {
		aps := xaeT12PredsFor(alHead(ret), smap, tpset, alSym("result"))
		if (aps == nil) {
			return nil
		} else {
			return alCons(xaeT12BaseType(alHead(ret), smap, tpset), xaeT12Conj(append(aps, []any{alHead(alTail(ret))})))
		}
	} else {
		return nil
	}
}

// True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
// `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
// `result` unless a type parameter or a 0-arity type of that name hides it.
func xaeT12RetPredFormP(p0 any, smap any, tpset any) bool {
	return ((pairp(p0) && (!alTruthy(xaeT12QuoteTypeP(p0)))) ||
		(alEq(p0, alSym("result")) &&
			(!(alHas(tpset, "result"))) &&
			alTruthy(func() any {
				ar := xaeLookupTdeclArity("result", smap)
				return ((ar == nil) || (!(ar == 0)))
			}())))
}

// True when a lowercase name is one of a closed union's singleton members.
func xaeT12MemP(s string, mems any) bool {
	return (pairp(mems) && (alEqual(alHead(mems), s) || alTruthy(xaeT12MemP(s, alTail(mems)))))
}

// Seed a string membership map from `keys` for O(N) missing-member scanning.
// local
func xaeT12KeySet(ks any, m any) any {
	if (!pairp(ks)) {
		return m
	} else {
		return xaeT12KeySet(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Map-backed O(N) loop collecting uncovered singleton union members in declaration order.
// local
func xaeT12MissingSet(mems any, kset any, acc any) any {
	if (!pairp(mems)) {
		return reverse(acc)
	} else if alHas(kset, alHead(mems)) {
		return xaeT12MissingSet(alTail(mems), kset, acc)
	} else {
		return xaeT12MissingSet(alTail(mems), kset, alCons(alHead(mems), acc))
	}
}

// Members of a closed union that no `case` arm key covers, in declaration order.
func xaeT12Missing(mems any, keys any, acc any) any {
	return xaeT12MissingSet(mems, xaeT12KeySet(keys, map[any]any{}), acc)
}

// Collect `'member` chunks in O(N) time for singleton union formatting.
// local
func xaeT12MemsChunks(mems any, acc any) any {
	if (!pairp(mems)) {
		return reverse(acc)
	} else {
		return xaeT12MemsChunks(alTail(mems), alCons(alCat("'", alHead(mems)), acc))
	}
}

// Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic.
func xaeT12MemsName(mems any, acc string) string {
	joined := stringJoin(xaeT12MemsChunks(mems, nil), " | ")
	if alEqual(acc, "") {
		return joined
	} else if alEqual(joined, "") {
		return acc
	} else {
		return alCat(acc, " | ", joined)
	}
}

// Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
// union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
func xaeT12SingletonMembers(ms any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else if (!alTruthy(xaeT12QuoteTypeP(alHead(ms)))) {
		return nil
	} else {
		nm := xaeT12SingletonName(alHead(ms))
		if (nm == nil) {
			return nil
		} else {
			return xaeT12SingletonMembers(alTail(ms), alCons(nm, acc))
		}
	}
}

// Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers.
// local
func xaeT12StaticTyExp(et any, noms any) any {
	if alTruthy(xaeT12QuoteTypeP(et)) {
		nm := xaeT12SingletonName(et)
		if (nm == nil) {
			return nil
		} else {
			return alCons(alSym("syms"), []any{nm})
		}
	} else if (pairp(et) && symbolp(alHead(et)) && (!(alHead(et) == nil))) {
		hd := stringDowncase(alStr(alHead(et)))
		if alEqual(hd, "or") {
			ms := xaeT12SingletonMembers(alTail(et), nil)
			if (ms == nil) {
				nm := xaeT12UnionNom(alTail(et), noms)
				if (nm == nil) {
					return nil
				} else {
					return alCons(alSym("nom"), nm)
				}
			} else {
				return alCons(alSym("syms"), ms)
			}
		} else if (alEqual(hd, "?") && pairp(alTail(et)) && (alTail(alTail(et)) == nil)) {
			in := xaeT12StaticTyExp(alHead(alTail(et)), noms)
			if (in == nil) {
				return nil
			} else {
				return alCons(alSym("opt"), in)
			}
		} else if ((alEqual(hd, "list") || alEqual(hd, "vec") || alEqual(hd, "pvec")) && pairp(alTail(et))) {
			el := xaeT12StaticTyExp(alHead(alTail(et)), noms)
			if (el == nil) {
				return nil
			} else {
				return alCons(alSym("cont"), el)
			}
		} else if (alEqual(hd, "pair") &&
			pairp(alTail(et)) &&
			pairp(alTail(alTail(et))) &&
			(alTail(alTail(alTail(et))) == nil)) {
			a := xaeT12StaticTyExp(alHead(alTail(et)), noms)
			b := xaeT12StaticTyExp(nth(2, et), noms)
			if ((a == nil) && (b == nil)) {
				return nil
			} else {
				return alCons(alSym("pair"), alCons(a, b))
			}
		} else {
			return nil
		}
	} else if (symbolp(et) && (!(et == nil)) && alHas(noms, stringDowncase(alStr(et)))) {
		return alCons(alSym("nom"), stringDowncase(alStr(et)))
	} else {
		return nil
	}
}

// Static type of one annotation for the T12 audits, expanding aliases once at entry.
func xaeT12StaticTy(texpr any, smap any, tpset any, noms any) any {
	return xaeT12StaticTyExp(xaeExpandType(texpr, smap, tpset, map[any]any{}, map[any]any{}), noms)
}

// First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
// struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
func xaeT12UnionNom(ms any, noms any) any {
	if (!pairp(ms)) {
		return nil
	} else if (symbolp(alHead(ms)) &&
		(!(alHead(ms) == nil)) &&
		alHas(noms, stringDowncase(alStr(alHead(ms))))) {
		return stringDowncase(alStr(alHead(ms)))
	} else {
		return xaeT12UnionNom(alTail(ms), noms)
	}
}

func xaeT12CaseKeys(cls any, acc any, dflt any) (any, any) {
	if (!pairp(cls)) {
		return reverse(acc), dflt
	} else {
		cl := alHead(cls)
		if (!pairp(cl)) {
			return xaeT12CaseKeys(alTail(cls), acc, dflt)
		} else {
			chd := alHead(cl)
			if (symbolp(chd) &&
				(!(chd == nil)) &&
				alTruthy(func() any {
					s := stringDowncase(alStr(chd))
					return (alEqual(s, "else") || alEqual(s, "t"))
				}())) {
				return xaeT12CaseKeys(alTail(cls), acc, true)
			} else if (pairp(chd) && alTruthy(xaeCaseProperP(chd))) {
				return xaeT12CaseKeys(alTail(cls), xaeRevAppend(chd, acc), dflt)
			} else if (chd == nil) {
				return xaeT12CaseKeys(alTail(cls), acc, dflt)
			} else {
				return xaeT12CaseKeys(alTail(cls), alCons(chd, acc), dflt)
			}
		}
	}
}

// Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
// list and can never match the symbol the scrutinee holds.
func xaeT12RejectQuotedKey(k any) any {
	nm := xaeT12SingletonName(k)
	return xaeRaise(alCat("Type error: case key ", xaeFormatSexp(k), " never matches a symbol (case keys are unevaluated datums); write the bare key (", func() any { if (nm == nil) { return "sym" }; return nm }(), ")"))
}

// Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
// duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
// singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
// and repeated keys.
func xaeT12ChkCaseKeys(keys any, mems any, seen any, open any) any {
	if (!pairp(keys)) {
		return true
	} else {
		k := alHead(keys)
		if alTruthy(xaeT12QuoteTypeP(k)) {
			return xaeT12RejectQuotedKey(k)
		} else if (alTruthy(open) && (!(symbolp(k) && (!(k == nil))))) {
			return xaeT12ChkCaseKeys(alTail(keys), mems, seen, open)
		} else if (!(symbolp(k) && (!(k == nil)))) {
			return xaeRaise(alCat("Type error: unreachable case arm key ", xaeFormatSexp(k), ": not a member of ", xaeT12MemsName(mems, "")))
		} else if alHas(seen, stringDowncase(alStr(k))) {
			return xaeRaise(alCat("Type error: duplicate case arm key '", stringDowncase(alStr(k))))
		} else if ((!alTruthy(open)) && (!(alTruthy(xaeT12MemP(stringDowncase(alStr(k)), mems))))) {
			return xaeRaise(alCat("Type error: unreachable case arm key '", stringDowncase(alStr(k)), ": not a member of ", xaeT12MemsName(mems, "")))
		} else {
			return xaeT12ChkCaseKeys(alTail(keys), mems, alPut(seen, stringDowncase(alStr(k)), true), open)
		}
	}
}

// Lowercase names of the collected `case` keys, for the coverage comparison against the union's members.
func xaeT12KeyNames(keys any, acc any) any {
	if (!pairp(keys)) {
		return reverse(acc)
	} else {
		return xaeT12KeyNames(alTail(keys), alCons(stringDowncase(alStr(alHead(keys))), acc))
	}
}

// Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
// absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
// while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
func xaeT12ChkCaseArms(mems any, cls any, inf bool) any {
	keys, dflt := xaeT12CaseKeys(cls, nil, nil)
	xaeT12ChkCaseKeys(
		keys,
		mems,
		map[any]any{},
		alAnd(dflt, func() any { return alOr(inf, func() any { return (!pairp(alTail(mems))) }) }),
	)
	if alTruthy(dflt) {
		return true
	} else {
		miss := xaeT12Missing(mems, xaeT12KeyNames(keys, nil), nil)
		if (miss == nil) {
			return true
		} else {
			return xaeRaise(alCat("Type error: non-exhaustive case over ", xaeT12MemsName(mems, ""), ": missing ", xaeT12MemsName(miss, "")))
		}
	}
}

// Looks up the audited static type a name carries in the current scope, or nil for anything untracked.
func xaeT12EnvTy(x any, env any) any {
	if (symbolp(x) && (!(x == nil))) {
		return alGet(env, stringDowncase(alStr(x)))
	} else {
		return nil
	}
}

// Drops one member name from a closed singleton member list.
func xaeT12DropMem(nm string, mems any, acc any) any {
	if (!pairp(mems)) {
		return reverse(acc)
	} else if alEqual(alHead(mems), nm) {
		return xaeT12DropMem(nm, alTail(mems), acc)
	} else {
		return xaeT12DropMem(nm, alTail(mems), alCons(alHead(mems), acc))
	}
}

// Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil.
func xaeT12EqPair(args any) any {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return nil
	} else {
		a := alHead(args)
		b := alHead(alTail(args))
		an := func() any { if alTruthy(xaeT12QuoteTypeP(a)) { return xaeT12SingletonName(a) }; return nil }()
		bn := func() any { if alTruthy(xaeT12QuoteTypeP(b)) { return xaeT12SingletonName(b) }; return nil }()
		if ((an == nil) && (!(bn == nil)) && symbolp(a) && (!(a == nil))) {
			return alCons(stringDowncase(alStr(a)), bn)
		} else if ((bn == nil) && (!(an == nil)) && symbolp(b) && (!(b == nil))) {
			return alCons(stringDowncase(alStr(b)), an)
		} else {
			return nil
		}
	}
}

// Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity.
func xaeT12NarrowSymTy(ty any, nm string, pol bool) any {
	if (!pairp(ty)) {
		return ty
	} else if alEq(alHead(ty), alSym("opt")) {
		in := xaeT12NarrowSymTy(alTail(ty), nm, pol)
		if alTruthy(pol) {
			return in
		} else if (in == nil) {
			return nil
		} else {
			return alCons(alSym("opt"), in)
		}
	} else if (alEq(alHead(ty), alSym("syms")) || alEq(alHead(ty), alSym("syms-inf"))) {
		ms := alTail(ty)
		if alTruthy(pol) {
			if alTruthy(xaeT12MemP(nm, ms)) {
				return alCons(alSym("syms-inf"), []any{nm})
			} else {
				return ty
			}
		} else {
			rest := xaeT12DropMem(nm, ms, nil)
			if (rest == nil) {
				return ty
			} else {
				return alCons(alSym("syms-inf"), rest)
			}
		}
	} else {
		return ty
	}
}

// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
func xaeT12RevPrefix(cs any, acc any) any {
	if (!pairp(cs)) {
		return acc
	} else {
		return xaeT12RevPrefix(alTail(cs), alCons(alHead(cs), acc))
	}
}

// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
func xaeT12PushPol(rcs any, pol bool, stk any) any {
	if (rcs == nil) {
		return stk
	} else {
		return xaeT12PushPol(alTail(rcs), pol, alCons(alCons(alHead(rcs), pol), stk))
	}
}

// Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`.
// local
func xaeT12NarrowWork(stk any, env any) any {
	if ((stk == nil) || (alLen(env) == 0)) {
		return env
	} else {
		condE := alHead(alHead(stk))
		pol := alTail(alHead(stk))
		rest := alTail(stk)
		if (symbolp(condE) && (!(condE == nil))) {
			k := stringDowncase(alStr(condE))
			ty := alGet(env, k)
			return xaeT12NarrowWork(
				rest,
				func() any { if (alTruthy(pol) && pairp(ty) && alEq(alHead(ty), alSym("opt"))) { return alPut(env, k, alTail(ty)) }; return env }(),
			)
		} else if (!(pairp(condE) && symbolp(alHead(condE)) && (!(alHead(condE) == nil)))) {
			return xaeT12NarrowWork(rest, env)
		} else {
			hn := stringDowncase(alStr(alHead(condE)))
			args := alTail(condE)
			if alHas(env, hn) {
				return xaeT12NarrowWork(rest, env)
			} else if (alEqual(hn, "not") && pairp(args) && (alTail(alTail(condE)) == nil)) {
				return xaeT12NarrowWork(alCons(alCons(alHead(args), (!alTruthy(pol))), rest), env)
			} else if (alEqual(hn, "and") && alTruthy(pol)) {
				return xaeT12NarrowWork(xaeT12PushPol(xaeT12RevPrefix(args, nil), true, rest), env)
			} else if (alEqual(hn, "or") && (!alTruthy(pol))) {
				return xaeT12NarrowWork(xaeT12PushPol(xaeT12RevPrefix(args, nil), nil, rest), env)
			} else if (alEqual(hn, "null") &&
				pairp(args) &&
				(alTail(args) == nil) &&
				symbolp(alHead(args)) &&
				(!(alHead(args) == nil))) {
				k := stringDowncase(alStr(alHead(args)))
				ty := alGet(env, k)
				return xaeT12NarrowWork(
					rest,
					func() any { if ((!alTruthy(pol)) && pairp(ty) && alEq(alHead(ty), alSym("opt"))) { return alPut(env, k, alTail(ty)) }; return env }(),
				)
			} else if (alEqual(hn, "eq") || alEqual(hn, "equal")) {
				pr := xaeT12EqPair(args)
				if (pr == nil) {
					return xaeT12NarrowWork(rest, env)
				} else {
					ty := alGet(env, alHead(pr))
					return xaeT12NarrowWork(
						rest,
						func() any { if (ty == nil) { return env }; return alPut(env, alHead(pr), xaeT12NarrowSymTy(ty, alTail(pr), pol)) }(),
					)
				}
			} else {
				return xaeT12NarrowWork(rest, env)
			}
		}
	}
}

// Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`.
func xaeT12NarrowEnv(condE any, pol bool, env any) any {
	if (alLen(env) == 0) {
		return env
	} else {
		return xaeT12NarrowWork([]any{alCons(condE, pol)}, env)
	}
}

// Finds the parameter index whose raw type equals generic type parameter `tp`, or -1.
func xaeT12FindTparamIdx(ptys any, tp string, idx int64) int64 {
	if (!pairp(ptys)) {
		return -1
	} else if (symbolp(alHead(ptys)) &&
		(!(alHead(ptys) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ptys))), tp)) {
		return idx
	} else {
		return xaeT12FindTparamIdx(alTail(ptys), tp, alWrap((idx + 1)))
	}
}

// Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
// or unshadowed annotated/generic call.
func xaeT12ExprTy(e any, env any, fsigs any, smap any, noms any) any {
	if (symbolp(e) && (!(e == nil))) {
		return alGet(env, stringDowncase(alStr(e)))
	} else if (!(pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return nil
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		if alHas(env, hn) {
			return nil
		} else if (alEqual(hn, "car") && pairp(args) && (alTail(args) == nil)) {
			ct := xaeT12ExprTy(alHead(args), env, fsigs, smap, noms)
			if (pairp(ct) && alEq(alHead(ct), alSym("cont"))) {
				return alTail(ct)
			} else if (pairp(ct) && alEq(alHead(ct), alSym("pair"))) {
				return alHead(alTail(ct))
			} else {
				return nil
			}
		} else if (alEqual(hn, "cdr") && pairp(args) && (alTail(args) == nil)) {
			ct := xaeT12ExprTy(alHead(args), env, fsigs, smap, noms)
			if (pairp(ct) && alEq(alHead(ct), alSym("pair"))) {
				return alTail(alTail(ct))
			} else {
				return nil
			}
		} else if ((alEqual(hn, "vec-ref") || alEqual(hn, "pvec-ref") || alEqual(hn, "at")) && pairp(args)) {
			ct := xaeT12ExprTy(alHead(args), env, fsigs, smap, noms)
			if (pairp(ct) && alEq(alHead(ct), alSym("cont"))) {
				return alTail(ct)
			} else {
				return nil
			}
		} else if (alEqual(hn, "nth") && pairp(args) && pairp(alTail(args))) {
			ct := xaeT12ExprTy(alHead(alTail(args)), env, fsigs, smap, noms)
			if (pairp(ct) && alEq(alHead(ct), alSym("cont"))) {
				return alTail(ct)
			} else {
				return nil
			}
		} else if alHas(fsigs, hn) {
			sig := alGet(fsigs, hn)
			tpset := alAt(sig, 0)
			ptys := alAt(sig, 1)
			rty := alAt(sig, 2)
			if (rty == nil) {
				return nil
			} else if (symbolp(rty) && alHas(tpset, stringDowncase(alStr(rty)))) {
				ix := xaeT12FindTparamIdx(ptys, stringDowncase(alStr(rty)), 0)
				if ((ix >= 0) && (ix < xaeProperListLenLoop(args, 0))) {
					return xaeT12ExprTy(nth(ix, args), env, fsigs, smap, noms)
				} else {
					return nil
				}
			} else {
				return xaeT12StaticTy(rty, smap, tpset, noms)
			}
		} else {
			return nil
		}
	}
}

// Collects raw parameter/return types of top-level function definitions for call-return auditing.
func xaeT12CollectFsigs(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			return xaeT12CollectFsigs(alTail(forms), acc)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeCaseProperP(f))) {
				return xaeT12CollectFsigs(alTail(forms), xaeT12CollectFsigs(alTail(f), acc))
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				return xaeT12CollectFsigs(alTail(forms), xaeT12CollectFsigs([]any{nth(2, f)}, acc))
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f)))) {
				hinfo := xaeParseFnHdr(alHead(alTail(f)))
				fnm := stringDowncase(alStr(alAt(hinfo, 0)))
				tpset := alAt(hinfo, 2)
				ptys := xaeT12RawParamTys(nth(2, f), nil)
				rest := alTail(alTail(alTail(f)))
				rty := func() any {
					if (pairp(rest) &&
						symbolp(alHead(rest)) &&
						alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
						pairp(alTail(rest))) {
						return alHead(alTail(rest))
					} else {
						return nil
					}
				}()
				return xaeT12CollectFsigs(alTail(forms), alPut(acc, fnm, []any{tpset, ptys, rty}))
			} else {
				return xaeT12CollectFsigs(alTail(forms), acc)
			}
		}
	}
}

// Extracts raw parameter type expressions (nil for untyped params) in positional order.
func xaeT12RawParamTys(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaeT12RawParamTys(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alHead(alTail(p)) }; return nil }(), acc),
		)
	}
}

// Walks a list of expressions for the T12 static audits.
func xaeT12WalkList(xs any, env any, noms any, smap any, fsigs any) any {
	if pairp(xs) {
		xaeT12Walk(alHead(xs), env, noms, smap, fsigs)
		return xaeT12WalkList(alTail(xs), env, noms, smap, fsigs)
	} else {
		return true
	}
}

// Records one typed binder's audited static type, forgetting any outer name it shadows.
func xaeT12BindOne(p any, env any, noms any, smap any, tpset any) any {
	if (symbolp(p) && (!(p == nil))) {
		return alPut(env, stringDowncase(alStr(p)), nil)
	} else if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil)) && pairp(alTail(p))) {
		return alPut(env, stringDowncase(alStr(alHead(p))), xaeT12StaticTy(alHead(alTail(p)), smap, tpset, noms))
	} else {
		return env
	}
}

// Extends a scope with every binder of a parameter or binder list, typed entries included.
func xaeT12BindParams(ps any, env any, noms any, smap any, tpset any) any {
	if (!pairp(ps)) {
		return env
	} else {
		return xaeT12BindParams(
			alTail(ps),
			xaeT12BindOne(alHead(ps), env, noms, smap, tpset),
			noms,
			smap,
			tpset,
		)
	}
}

// Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters.
func xaeT12WalkDef(args any, env any, noms any, smap any, fsigs any) any {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return true
	} else {
		hinfo := xaeParseFnHdr(alHead(args))
		tpset := alAt(hinfo, 2)
		return xaeT12WalkList(
			alTail(alTail(args)),
			xaeT12BindParams(alHead(alTail(args)), env, noms, smap, tpset),
			noms,
			smap,
			fsigs,
		)
	}
}

// Audits a `lambda` body under a scope extended with its own binders.
func xaeT12WalkLambda(args any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(args)) {
		return true
	} else {
		return xaeT12WalkList(
			alTail(args),
			xaeT12BindParams(alHead(args), env, noms, smap, map[any]any{}),
			noms,
			smap,
			fsigs,
		)
	}
}

// Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`.
func xaeT12WalkLet(hn any, args any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(args)) {
		return true
	} else if alEqual(hn, "let*") {
		return xaeT12WalkLetstarBnds(alHead(args), alTail(args), env, noms, smap, fsigs)
	} else {
		xaeT12WalkBndInits(alHead(args), env, noms, smap, fsigs)
		return xaeT12WalkList(alTail(args), xaeT12BindBnds(alHead(args), env, noms, smap), noms, smap, fsigs)
	}
}

// Walks `let*` bindings sequentially so each binding's static type is visible to later initializers.
func xaeT12WalkLetstarBnds(bnds any, body any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(bnds)) {
		return xaeT12WalkList(body, env, noms, smap, fsigs)
	} else {
		b := alHead(bnds)
		if pairp(b) {
			xaeT12WalkList(alTail(b), env, noms, smap, fsigs)
		} else {
			_ = true
		}
		return xaeT12WalkLetstarBnds(
			alTail(bnds),
			body,
			func() any { if pairp(b) { return xaeT12BindOne(alHead(b), env, noms, smap, map[any]any{}) }; return env }(),
			noms,
			smap,
			fsigs,
		)
	}
}

// Walks the initializer expressions of a binding list.
func xaeT12WalkBndInits(bnds any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(bnds)) {
		return true
	} else {
		if pairp(alHead(bnds)) {
			xaeT12WalkList(alTail(alHead(bnds)), env, noms, smap, fsigs)
		} else {
			_ = true
		}
		return xaeT12WalkBndInits(alTail(bnds), env, noms, smap, fsigs)
	}
}

// Extends a scope with every binding-list left-hand side, typed `(x T)` forms included.
func xaeT12BindBnds(bnds any, env any, noms any, smap any) any {
	if (!pairp(bnds)) {
		return env
	} else {
		return xaeT12BindBnds(
			alTail(bnds),
			func() any { if pairp(alHead(bnds)) { return xaeT12BindOne(alHead(alHead(bnds)), env, noms, smap, map[any]any{}) }; return env }(),
			noms,
			smap,
		)
	}
}

// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one.
func xaeT12WalkBind(args any, env any, noms any, smap any, fsigs any) any {
	if ((!pairp(args)) || (!pairp(alTail(args)))) {
		return true
	} else {
		xaeT12Walk(alHead(alTail(args)), env, noms, smap, fsigs)
		return xaeT12WalkList(
			alTail(alTail(args)),
			xaeT12BindParams(alHead(args), env, noms, smap, map[any]any{}),
			noms,
			smap,
			fsigs,
		)
	}
}

// Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
// pattern variable can never be mistaken for an outer binding.
func xaeT12WalkClBodies(cls any, env any, noms any, smap any, fsigs any, clear_2 bool) any {
	if (!pairp(cls)) {
		return true
	} else {
		if pairp(alHead(cls)) {
			xaeT12WalkList(
				alTail(alHead(cls)),
				func() any { if alTruthy(clear_2) { return map[any]any{} }; return env }(),
				noms,
				smap,
				fsigs,
			)
		} else {
			_ = true
		}
		return xaeT12WalkClBodies(alTail(cls), env, noms, smap, fsigs, clear_2)
	}
}

// Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests.
func xaeT12WalkIf(args any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(args)) {
		return true
	} else {
		c := alHead(args)
		hasT := pairp(alTail(args))
		hasF := pairp(alTail(alTail(args)))
		mT := alAnd(hasT, func() any { return xaeT12ScMatchP(c, true, env) })
		mF := alAnd(
			(!alTruthy(mT)),
			func() any {
				return alAnd(hasF, func() any { return xaeT12ScMatchP(c, nil, env) })
			},
		)
		if alTruthy(mT) {
			et := xaeT12WalkNarrow(c, true, env, noms, smap, fsigs)
			xaeT12Walk(alHead(alTail(args)), et, noms, smap, fsigs)
			if alTruthy(hasF) {
				return xaeT12Walk(nth(2, args), xaeT12NarrowEnv(c, nil, env), noms, smap, fsigs)
			} else {
				return true
			}
		} else if alTruthy(mF) {
			ef := xaeT12WalkNarrow(c, nil, env, noms, smap, fsigs)
			if alTruthy(hasT) {
				xaeT12Walk(alHead(alTail(args)), xaeT12NarrowEnv(c, true, env), noms, smap, fsigs)
			} else {
				_ = true
			}
			return xaeT12Walk(nth(2, args), ef, noms, smap, fsigs)
		} else {
			xaeT12Walk(c, env, noms, smap, fsigs)
			if alTruthy(hasT) {
				xaeT12Walk(alHead(alTail(args)), xaeT12NarrowEnv(c, true, env), noms, smap, fsigs)
			} else {
				_ = true
			}
			if alTruthy(hasF) {
				return xaeT12Walk(nth(2, args), xaeT12NarrowEnv(c, nil, env), noms, smap, fsigs)
			} else {
				return true
			}
		}
	}
}

// Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`.
func xaeT12WalkCond(cls any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(cls)) {
		return true
	} else {
		cl := alHead(cls)
		more := pairp(alTail(cls))
		if (!pairp(cl)) {
			return xaeT12WalkCond(alTail(cls), env, noms, smap, fsigs)
		} else {
			test := alHead(cl)
			hasB := pairp(alTail(cl))
			mT := alAnd(hasB, func() any { return xaeT12ScMatchP(test, true, env) })
			mF := alAnd(
				(!alTruthy(mT)),
				func() any {
					return alAnd(more, func() any { return xaeT12ScMatchP(test, nil, env) })
				},
			)
			if alTruthy(mT) {
				et := xaeT12WalkNarrow(test, true, env, noms, smap, fsigs)
				xaeT12WalkList(alTail(cl), et, noms, smap, fsigs)
				if alTruthy(more) {
					return xaeT12WalkCond(alTail(cls), xaeT12NarrowEnv(test, nil, env), noms, smap, fsigs)
				} else {
					return true
				}
			} else if alTruthy(mF) {
				ef := xaeT12WalkNarrow(test, nil, env, noms, smap, fsigs)
				if alTruthy(hasB) {
					xaeT12WalkList(alTail(cl), xaeT12NarrowEnv(test, true, env), noms, smap, fsigs)
				} else {
					_ = true
				}
				return xaeT12WalkCond(alTail(cls), ef, noms, smap, fsigs)
			} else {
				xaeT12Walk(test, env, noms, smap, fsigs)
				if alTruthy(hasB) {
					xaeT12WalkList(alTail(cl), xaeT12NarrowEnv(test, true, env), noms, smap, fsigs)
				} else {
					_ = true
				}
				if alTruthy(more) {
					return xaeT12WalkCond(alTail(cls), xaeT12NarrowEnv(test, nil, env), noms, smap, fsigs)
				} else {
					return true
				}
			}
		}
	}
}

// Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
// every arm body.
func xaeT12WalkCase(args any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(args)) {
		return true
	} else {
		ty := xaeT12ExprTy(alHead(args), env, fsigs, smap, noms)
		xaeT12Walk(alHead(args), env, noms, smap, fsigs)
		if (pairp(ty) && alEq(alHead(ty), alSym("syms"))) {
			xaeT12ChkCaseArms(alTail(ty), alTail(args), nil)
		} else if (pairp(ty) && alEq(alHead(ty), alSym("syms-inf"))) {
			xaeT12ChkCaseArms(alTail(ty), alTail(args), true)
		} else {
			_ = true
		}
		return xaeT12WalkClBodies(alTail(args), env, noms, smap, fsigs, nil)
	}
}

// Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
// ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
// a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
// `alien-verify` and `alien-lean`.
func xaeT12WalkStore(op any, args any, env any, noms any, smap any, fsigs any) any {
	ty := func() any { if pairp(args) { return xaeT12EnvTy(alHead(args), env) }; return nil }()
	if (pairp(ty) && alEq(alHead(ty), alSym("nom"))) {
		xaeRaise(alCat("Type error: ", alCat(op, alCat(" on a value of struct or ADT type ", alCat(alTail(ty), " is not allowed (it would bypass that type's declared field invariants)")))))
	} else {
		_ = true
	}
	return xaeT12WalkList(args, env, noms, smap, fsigs)
}

// True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
func xaeT12ScMatchP(e any, pol bool, env any) bool {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alTruthy(func() any {
			hn := stringDowncase(alStr(alHead(e)))
			return (alEqual(hn, func() any { if alTruthy(pol) { return "and" }; return "or" }()) &&
				(!(alHas(env, hn))))
		}()))
}

// Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
func xaeT12WalkNarrow(e any, pol bool, env any, noms any, smap any, fsigs any) any {
	if alTruthy(xaeT12ScMatchP(e, pol, env)) {
		return xaeT12WalkScEnv(alTail(e), pol, env, noms, smap, fsigs, true)
	} else {
		xaeT12Walk(e, env, noms, smap, fsigs)
		return xaeT12NarrowEnv(e, pol, env)
	}
}

// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
func xaeT12WalkScEnv(args any, pol bool, env any, noms any, smap any, fsigs any, needEnv bool) any {
	if (!pairp(args)) {
		return env
	} else if (!pairp(alTail(args))) {
		if alTruthy(needEnv) {
			return xaeT12WalkNarrow(alHead(args), pol, env, noms, smap, fsigs)
		} else {
			xaeT12Walk(alHead(args), env, noms, smap, fsigs)
			return env
		}
	} else {
		return xaeT12WalkScEnv(
			alTail(args),
			pol,
			xaeT12WalkNarrow(alHead(args), pol, env, noms, smap, fsigs),
			noms,
			smap,
			fsigs,
			needEnv,
		)
	}
}

// Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward.
func xaeT12WalkSc(args any, pol bool, env any, noms any, smap any, fsigs any) any {
	xaeT12WalkScEnv(args, pol, env, noms, smap, fsigs, nil)
	return true
}

// Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
// closed singleton union or a declared struct/ADT.
func xaeT12Walk(e any, env any, noms any, smap any, fsigs any) any {
	if (!pairp(e)) {
		return true
	} else if (!(symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return xaeT12WalkList(e, env, noms, smap, fsigs)
	} else {
		hn := stringDowncase(alStr(alHead(e)))
		args := alTail(e)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "quasiquote")) {
			return true
		} else if alEqual(hn, "pack-dyn") {
			if (pairp(args) && pairp(alTail(args))) {
				return xaeT12Walk(alHead(alTail(args)), env, noms, smap, fsigs)
			} else {
				return true
			}
		} else if (alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) {
			return xaeT12WalkDef(args, env, noms, smap, fsigs)
		} else if alEqual(hn, "lambda") {
			return xaeT12WalkLambda(args, env, noms, smap, fsigs)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			return xaeT12WalkLet(hn, args, env, noms, smap, fsigs)
		} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
			return xaeT12WalkBind(args, env, noms, smap, fsigs)
		} else if alEqual(hn, "if") {
			return xaeT12WalkIf(args, env, noms, smap, fsigs)
		} else if alEqual(hn, "cond") {
			return xaeT12WalkCond(args, env, noms, smap, fsigs)
		} else if (alEqual(hn, "and") && (!(alHas(env, "and")))) {
			return xaeT12WalkSc(args, true, env, noms, smap, fsigs)
		} else if (alEqual(hn, "or") && (!(alHas(env, "or")))) {
			return xaeT12WalkSc(args, nil, env, noms, smap, fsigs)
		} else if alEqual(hn, "case") {
			return xaeT12WalkCase(args, env, noms, smap, fsigs)
		} else if alEqual(hn, "vec-set") {
			return xaeT12WalkStore("vec-set", args, env, noms, smap, fsigs)
		} else if alEqual(hn, "put") {
			return xaeT12WalkStore("put", args, env, noms, smap, fsigs)
		} else if alEqual(hn, "match") {
			if pairp(args) {
				xaeT12Walk(alHead(args), env, noms, smap, fsigs)
			} else {
				_ = true
			}
			return xaeT12WalkClBodies(alTail(args), env, noms, smap, fsigs, true)
		} else if alEqual(hn, "recv-match") {
			return xaeT12WalkClBodies(args, env, noms, smap, fsigs, true)
		} else if (alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "trait") ||
			alEqual(hn, "export") ||
			alEqual(hn, "import") ||
			alEqual(hn, "defmacro")) {
			return true
		} else {
			return xaeT12WalkList(args, env, noms, smap, fsigs)
		}
	}
}

// Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
// unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
// rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
// declaration carries a refinement field invariant.
func xaeT12CollectNoms(forms any, acc any, smap any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			return xaeT12CollectNoms(alTail(forms), acc, smap)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeCaseProperP(f))) {
				return xaeT12CollectNoms(alTail(forms), xaeT12CollectNoms(alTail(f), acc, smap), smap)
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				return xaeT12CollectNoms(alTail(forms), xaeT12CollectNoms([]any{nth(2, f)}, acc, smap), smap)
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) && pairp(alTail(f))) {
				return xaeT12CollectNoms(alTail(forms), xaeT12AddNom(alHead(alTail(f)), acc), smap)
			} else {
				return xaeT12CollectNoms(alTail(forms), acc, smap)
			}
		}
	}
}

// Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers.
func xaeT12AddNom(hdr any, acc any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return alPut(acc, stringDowncase(alStr(hdr)), true)
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return alPut(acc, stringDowncase(alStr(alHead(hdr))), true)
	} else {
		return acc
	}
}

// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
// the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
// `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
func xaeT12FvLim() any {
	return 2048
}

// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
// their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
// `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
func xaeT12FvBinderHeadP(s string) bool {
	return (alEqual(s, "let") ||
		alEqual(s, "let*") ||
		alEqual(s, "lambda") ||
		alEqual(s, "par-let") ||
		alEqual(s, "bind") ||
		alEqual(s, "mv-let") ||
		alEqual(s, "if-some") ||
		alEqual(s, "when-some") ||
		alEqual(s, "if-match") ||
		alEqual(s, "when-match") ||
		alEqual(s, "case") ||
		alEqual(s, "match") ||
		alEqual(s, "recv-match") ||
		alEqual(s, "cond"))
}

// Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
// template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
// so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
// it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
func xaeT12FvOpaqueHeadP(s string) bool {
	return (alEqual(s, "quote") || alEqual(s, "__xa_vec_lit"))
}

// True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`.
func xaeT12QqFormP(e any) bool {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "quasiquote") &&
		pairp(alTail(e)) &&
		(alTail(alTail(e)) == nil))
}

// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
// other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
func xaeT12QqCode(e any) any {
	if alTruthy(xaeT12QqFormP(e)) {
		return xaeT12QqHoles([]any{alCons(alHead(alTail(e)), 0)}, nil)
	} else {
		return nil
	}
}

// Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
// `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
// element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
// alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
// vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
func xaeT12QqHoles(stk any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		e := alHead(alHead(stk))
		d := alTail(alHead(stk))
		rem := alTail(stk)
		hs := func() any { if (pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return stringDowncase(alStr(alHead(e))) }; return "" }()
		one := (pairp(e) && pairp(alTail(e)) && (alTail(alTail(e)) == nil))
		if vecp(e) {
			return xaeT12QqHoles(xaeT12QqPushVec(e, alWrap((alLen(e) - 1)), d, rem), acc)
		} else if (!pairp(e)) {
			return xaeT12QqHoles(rem, acc)
		} else if alEqual(hs, "__xa_vec_lit") {
			return xaeT12QqHoles(xaeT12QqPushElems(alTail(e), d, rem), acc)
		} else if (alTruthy(one) && (alEqual(hs, "unquote") || alEqual(hs, "unquote-splicing"))) {
			if (d == 0) {
				return xaeT12QqHoles(rem, alCons(alHead(alTail(e)), acc))
			} else {
				return xaeT12QqHoles(alCons(alCons(alHead(alTail(e)), alWrap((d - 1))), rem), acc)
			}
		} else if (alTruthy(one) && alEqual(hs, "quasiquote")) {
			return xaeT12QqHoles(alCons(alCons(alHead(alTail(e)), alWrap((d + 1))), rem), acc)
		} else {
			return xaeT12QqHoles(alCons(alCons(alHead(e), d), alCons(alCons(alTail(e), d), rem)), acc)
		}
	}
}

// Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist.
func xaeT12QqPushVec(v any, i int64, d int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaeT12QqPushVec(v, alWrap((i - 1)), d, alCons(alCons(alAt(v, i), d), stk))
	}
}

// Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
// more element.
func xaeT12QqPushElems(xs any, d int64, stk any) any {
	if pairp(xs) {
		return xaeT12QqPushElems(alTail(xs), d, alCons(alCons(alHead(xs), d), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(alCons(xs, d), stk)
	}
}

// Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
// the compiler's `xa-chk-shape-special-p`.
func xaeT12SpecialP(s string) bool {
	return (alEqual(s, "if") ||
		alEqual(s, "let") ||
		alEqual(s, "par-let") ||
		alEqual(s, "let*") ||
		alEqual(s, "quote") ||
		alEqual(s, "setq") ||
		alEqual(s, "while") ||
		alEqual(s, "lambda") ||
		alEqual(s, "bind") ||
		alEqual(s, "mv-let") ||
		alEqual(s, "case") ||
		alEqual(s, "cond") ||
		alEqual(s, "defvar") ||
		alEqual(s, "match") ||
		alEqual(s, "recv-match") ||
		alEqual(s, "def") ||
		alEqual(s, "defun") ||
		alEqual(s, "def-") ||
		alEqual(s, "defun-local") ||
		alEqual(s, "return-val") ||
		alEqual(s, "progn") ||
		alEqual(s, "and") ||
		alEqual(s, "or") ||
		alEqual(s, "with-arena") ||
		alEqual(s, "catch-return") ||
		alEqual(s, "values") ||
		alEqual(s, "future") ||
		alEqual(s, "->>") ||
		alEqual(s, "quasiquote") ||
		alEqual(s, "unquote") ||
		alEqual(s, "unquote-splicing"))
}

// Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token.
func xaeT12FvLiteralSymP(x any) bool {
	return ((x == nil) ||
		alEq(x, true) ||
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return (alEqual(s, "t") ||
				alEqual(s, "nil") ||
				alEqual(s, "_") ||
				((alLen(s) > 0) && ((alAt(s, 0) == 58) || (alAt(s, 0) == 33))))
		}()))
}

// Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
func xaeT12FvBndName(b any) any {
	if symbolp(b) {
		return b
	} else if (!pairp(b)) {
		return nil
	} else if symbolp(alHead(b)) {
		return alHead(b)
	} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
		return alHead(alHead(b))
	} else {
		return nil
	}
}

// Adds every name a binding or parameter list introduces to the scope map.
func xaeT12FvAddNames(bs any, sc any) any {
	if (!pairp(bs)) {
		return sc
	} else {
		nm := xaeT12FvBndName(alHead(bs))
		return xaeT12FvAddNames(
			alTail(bs),
			func() any { if (symbolp(nm) && (!(nm == nil))) { return alPut(sc, stringDowncase(alStr(nm)), true) }; return sc }(),
		)
	}
}

// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
func xaeT12FvPushInits(bs any, sc any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else {
		b := alHead(bs)
		return xaeT12FvPushInits(
			alTail(bs),
			sc,
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), sc), stk) }; return stk }(),
		)
	}
}

// Pushes every form of a body list onto the scan worklist under scope `sc`.
func xaeT12FvPushBody(es any, sc any, stk any) any {
	if (!pairp(es)) {
		return stk
	} else {
		return xaeT12FvPushBody(alTail(es), sc, alCons(alCons(alHead(es), sc), stk))
	}
}

// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
// bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
func xaeT12FvPushInitsSeq(bs any, sc any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else {
		b := alHead(bs)
		nm := xaeT12FvBndName(b)
		nstk := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), sc), stk) }; return stk }()
		return xaeT12FvPushInitsSeq(
			alTail(bs),
			func() any { if (symbolp(nm) && (!(nm == nil))) { return alPut(sc, stringDowncase(alStr(nm)), true) }; return sc }(),
			nstk,
		)
	}
}

// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
// variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
func xaeT12FvPatVarP(x any, smap any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(!(alEq(x, true))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return ((!(alEqual(s, "_"))) &&
				(!(alEqual(s, "t"))) &&
				(!(alEqual(s, "nil"))) &&
				((alLen(s) == 0) || (!(alAt(s, 0) == 58))) &&
				(stringFind(s, "/", 0) < 0) &&
				(xaeDvarLookup(x, smap) == nil) &&
				(alGet(smap, alSym(alCat("__t12var:", s))) == nil))
		}()))
}

// Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
// tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
func xaeT12CollectVars(forms any, smap any) any {
	if (!pairp(forms)) {
		return smap
	} else {
		f := alHead(forms)
		return xaeT12CollectVars(
			alTail(forms),
			func() any {
				if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && alTruthy(xaeCaseProperP(f))) {
					hn := stringDowncase(alStr(alHead(f)))
					if (alEqual(hn, "progn") || alEqual(hn, "module")) {
						return xaeT12CollectVars(alTail(f), smap)
					} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
						return xaeT12CollectVars([]any{nth(2, f)}, smap)
					} else if (alEqual(hn, "data") && pairp(alTail(f))) {
						return xaeT12PutVars(alTail(alTail(f)), smap)
					} else {
						return smap
					}
				} else {
					return smap
				}
			}(),
		)
	}
}

// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
func xaeT12PutVars(vs any, smap any) any {
	if (!pairp(vs)) {
		return smap
	} else if (symbolp(alHead(vs)) && (!(alHead(vs) == nil))) {
		return xaeT12PutVars(
			alTail(vs),
			alPut(smap, alSym(alCat("__t12var:", stringDowncase(alStr(alHead(vs))))), true),
		)
	} else if (pairp(alHead(vs)) && symbolp(alHead(alHead(vs))) && (!(alHead(alHead(vs)) == nil))) {
		return xaeT12PutVars(
			alTail(vs),
			alPut(smap, alSym(alCat("__t12var:", stringDowncase(alStr(alHead(alHead(vs)))))), true),
		)
	} else {
		return xaeT12PutVars(alTail(vs), smap)
	}
}

// Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
// type patterns without treating keys, default expressions, or types as binders.
func xaeT12FvPatNames(stk any, smap any, sc any) any {
	if (!pairp(stk)) {
		return sc
	} else if pairp(alHead(stk)) {
		p := alHead(stk)
		hs := func() any { if (symbolp(alHead(p)) && (!(alHead(p) == nil))) { return stringDowncase(alStr(alHead(p))) }; return "" }()
		if (alEqual(hs, "") || alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return xaeT12FvPatNames(alTail(stk), smap, sc)
		} else if alEqual(hs, "record") {
			return xaeT12FvPatNames(xaeT12ePatRecItems(alTail(p), alTail(stk)), smap, sc)
		} else if (alEqual(hs, ":") && alTruthy(xaeCaseProperP(p)) && (xaeProperListLenLoop(p, 0) == 3)) {
			return xaeT12FvPatNames(alCons(nth(1, p), alTail(stk)), smap, sc)
		} else {
			return xaeT12FvPatNames(xaeT12PushElems(alTail(p), alTail(stk)), smap, sc)
		}
	} else if alTruthy(xaeT12FvPatVarP(alHead(stk), smap)) {
		return xaeT12FvPatNames(alTail(stk), smap, alPut(sc, stringDowncase(alStr(alHead(stk))), true))
	} else {
		return xaeT12FvPatNames(alTail(stk), smap, sc)
	}
}

// True for a `cond` / `case` catch-all clause head (`t` or `else`).
func xaeT12FvDefHeadP(hd any) bool {
	return (symbolp(hd) &&
		(!(hd == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(hd))
			return (alEqual(s, "t") || alEqual(s, "else"))
		}()))
}

// True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing.
func xaeT12RecvAfterP(c0 any) bool {
	return (pairp(c0) &&
		symbolp(alHead(c0)) &&
		(!(alHead(c0) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(c0))), ":after"))
}

// Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`.
func xaeT12ClauseBinds(pat any, smap any, sc any) any {
	if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
		return sc
	} else {
		return xaeT12FvPatNames([]any{pat}, smap, sc)
	}
}

// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
// `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
func xaeT12FvPushClauses(cls any, sc any, mode int64, smap any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if (!pairp(alHead(cls))) {
		return xaeT12FvPushClauses(alTail(cls), sc, mode, smap, alCons(alCons(alHead(cls), sc), stk))
	} else if (mode == 0) {
		return xaeT12FvPushClauses(
			alTail(cls),
			sc,
			mode,
			smap,
			xaeT12FvPushBody(
				func() any { if alTruthy(xaeT12FvDefHeadP(alHead(alHead(cls)))) { return alTail(alHead(cls)) }; return alHead(cls) }(),
				sc,
				stk,
			),
		)
	} else if (mode == 1) {
		return xaeT12FvPushClauses(alTail(cls), sc, mode, smap, xaeT12FvPushBody(alTail(alHead(cls)), sc, stk))
	} else if alTruthy(xaeT12RecvAfterP(alHead(alHead(cls)))) {
		return xaeT12FvPushClauses(
			alTail(cls),
			sc,
			mode,
			smap,
			xaeT12FvPushBody(
				alTail(alHead(alHead(cls))),
				sc,
				xaeT12FvPushBody(alTail(alHead(cls)), sc, stk),
			),
		)
	} else {
		return xaeT12FvPushClauses(
			alTail(cls),
			sc,
			mode,
			smap,
			xaeT12eFvPushPatCode(
				alHead(alHead(cls)),
				sc,
				smap,
				xaeT12FvPushBody(alTail(alHead(cls)), xaeT12ClauseBinds(alHead(alHead(cls)), smap, sc), stk),
			),
		)
	}
}

// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
// checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
// inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
// scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
func xaeT12FvPushSpec(texpr any, sc any, smap any, stk any) any {
	u := xaeT12UnwrapOpt(texpr)
	if alTruthy(xaeT12RefineP(u, smap, map[any]any{})) {
		return xaeT12FvPushBody(
			alTail(alTail(u)),
			alPut(sc, stringDowncase(alStr(alHead(alTail(u)))), true),
			stk,
		)
	} else if alTruthy(xaeT15RecordFormP(u)) {
		return xaeT12FvPushLeaves(xaeT12RecLeaves([]any{u}, nil), sc, smap, stk)
	} else if pairp(xaeT12CtrElems(u, smap)) {
		return xaeT12FvPushLeaves(xaeT12CtrElems(u, smap), sc, smap, stk)
	} else {
		return stk
	}
}

// The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
// `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
// unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
func xaeT12CtrElems(u any, smap any) any {
	if (!(pairp(u) && alTruthy(xaeCaseProperP(u)) && symbolp(alHead(u)) && (!(alHead(u) == nil)))) {
		return nil
	} else {
		h := stringDowncase(alStr(alHead(u)))
		n := xaeProperListLenLoop(u, 0)
		if (!(xaeLookupTdeclArity(h, smap) == nil)) {
			return nil
		} else if ((n == 2) &&
			(alEqual(h, "list") ||
				alEqual(h, "vec") ||
				alEqual(h, "vector") ||
				alEqual(h, "pvec") ||
				alEqual(h, "!vec"))) {
			return []any{alHead(alTail(u))}
		} else if ((n == 3) &&
			(alEqual(h, "vec") || alEqual(h, "vector") || alEqual(h, "!vec")) &&
			alTruthy(xaeT12LenIdxP(nth(2, u)))) {
			return []any{alHead(alTail(u))}
		} else if ((n == 3) && (alEqual(h, "map") || alEqual(h, "!map"))) {
			return []any{alHead(alTail(u)), nth(2, u)}
		} else {
			return nil
		}
	}
}

// `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
// unique `(!vec E)` / `(!map K V)` carries no element refinement.
func xaeT12CtrRefElems(u any, smap any) any {
	if (pairp(u) &&
		symbolp(alHead(u)) &&
		(!(alHead(u) == nil)) &&
		alTruthy(stringEqAt(alStr(alHead(u)), 0, "!"))) {
		return nil
	} else {
		return xaeT12CtrElems(u, smap)
	}
}

// True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
// variable), as the compiler's `xa-ref-len-idx-p` reads it.
func xaeT12LenIdxP(x any) bool {
	return (alTruthy(integerp(x)) ||
		(symbolp(x) && (!(x == nil))) ||
		(pairp(x) &&
			alTruthy(xaeCaseProperP(x)) &&
			symbolp(alHead(x)) &&
			(!(alHead(x) == nil)) &&
			(alEqual(alStr(alHead(x)), "+") ||
				alEqual(alStr(alHead(x)), "-") ||
				alEqual(alStr(alHead(x)), "*"))))
}

// `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
func xaeT12FvPushLeaves(ts any, sc any, smap any, stk any) any {
	if (!pairp(ts)) {
		return stk
	} else {
		return xaeT12FvPushLeaves(alTail(ts), sc, smap, xaeT12FvPushSpec(alHead(ts), sc, smap, stk))
	}
}

// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
// row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
func xaeT12RecLeaves(stk any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		u := xaeT12UnwrapOpt(alHead(stk))
		if alTruthy(xaeT15RecordFormP(u)) {
			return xaeT12RecLeaves(xaeT12RecTypes(alTail(u), alTail(stk)), acc)
		} else {
			return xaeT12RecLeaves(alTail(stk), alCons(u, acc))
		}
	}
}

// Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`.
func xaeT12RecTypes(items any, stk any) any {
	if (!pairp(items)) {
		return stk
	} else if (pairp(alHead(items)) &&
		alTruthy(xaeCaseProperP(alHead(items))) &&
		(xaeProperListLenLoop(alHead(items), 0) >= 2)) {
		return xaeT12RecTypes(alTail(items), alCons(alHead(reverse(alHead(items))), stk))
	} else {
		return xaeT12RecTypes(alTail(items), stk)
	}
}

// The type inside every nullable `(? ...)` wrapper of a type annotation.
func xaeT12UnwrapOpt(texpr any) any {
	if alTruthy(xaeT12OptTypeP(texpr)) {
		return xaeT12UnwrapOpt(alHead(alTail(texpr)))
	} else {
		return texpr
	}
}

// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
// field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
// (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
func xaeT12TypeKids(u any, smap any) any {
	if alTruthy(xaeT15RecordFormP(u)) {
		return xaeT12RecLeaves([]any{u}, nil)
	} else {
		return xaeT12CtrElems(u, smap)
	}
}

// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
// and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
// Mirrors the compiler's `xa-ref-spec-leaves`.
func xaeT12SpecLeaves(stk any, smap any, acc any) any {
	if (!pairp(stk)) {
		return acc
	} else {
		u := xaeT12UnwrapOpt(alHead(stk))
		ks := xaeT12TypeKids(u, smap)
		if pairp(ks) {
			return xaeT12SpecLeaves(append(ks, alTail(stk)), smap, acc)
		} else {
			return xaeT12SpecLeaves(alTail(stk), smap, alCons(u, acc))
		}
	}
}

// True for an alias target the compiler's container alias table holds besides a plain name: a container form
// (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
func xaeT12CtrFormP(tg any, smap any) bool {
	return (pairp(xaeT12CtrElems(tg, smap)) || alTruthy(xaeT12OptTypeP(tg)))
}

// True for a typed `let` binding `((name T) init)`.
func xaeT12TypedBndP(b any) bool {
	return (pairp(b) &&
		pairp(alTail(b)) &&
		(alTail(alTail(b)) == nil) &&
		alTruthy(xaeT12TypedVarP(alHead(b))))
}

// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
// binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
// the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
func xaeT12FvPushBndSpecs(bs any, sc any, seq bool, smap any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else {
		bsc := xaeT12FvAddNames([]any{alHead(bs)}, sc)
		return xaeT12FvPushBndSpecs(
			alTail(bs),
			func() any { if alTruthy(seq) { return bsc }; return sc }(),
			seq,
			smap,
			func() any { if alTruthy(xaeT12TypedBndP(alHead(bs))) { return xaeT12FvPushSpec(alHead(alTail(alHead(alHead(bs)))), bsc, smap, stk) }; return stk }(),
		)
	}
}

// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
// every variable. Mirrors `xa-ref-fv-push-var-specs`.
func xaeT12FvPushVarSpecs(vs any, sc any, smap any, stk any) any {
	if (!pairp(vs)) {
		return stk
	} else if alTruthy(xaeT12TypedVarP(alHead(vs))) {
		return xaeT12FvPushVarSpecs(
			alTail(vs),
			sc,
			smap,
			xaeT12FvPushSpec(alHead(alTail(alHead(vs))), sc, smap, stk),
		)
	} else {
		return xaeT12FvPushVarSpecs(alTail(vs), sc, smap, stk)
	}
}

// Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
// and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
// `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
// binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
func xaeT12FvPushLamRefs(ps any, rest any, sc any, smap any, stk any) any {
	rr := func() any {
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			(!(alHead(rest) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
			pairp(alTail(rest))) {
			return alHead(alTail(rest))
		} else {
			return nil
		}
	}()
	s1 := func() any {
		if (rr == nil) {
			return stk
		} else if (pairp(rr) &&
			alTruthy(xaeCaseProperP(rr)) &&
			(xaeProperListLenLoop(rr, 0) == 2) &&
			(pairp(alHead(rr)) ||
				(symbolp(alHead(rr)) &&
					(!(alHead(rr) == nil)) &&
					alTruthy(func() any {
						ar := xaeLookupTdeclArity(stringDowncase(alStr(alHead(rr))), smap)
						return ((!(ar == nil)) && (ar == 0))
					}()))) &&
			alTruthy(xaeT12RetPredFormP(alHead(alTail(rr)), smap, map[any]any{}))) {
			return xaeT12FvPushSpec(
				alHead(rr),
				sc,
				smap,
				alCons(alCons(alHead(alTail(rr)), alPut(sc, "result", true)), stk),
			)
		} else {
			return xaeT12FvPushSpec(rr, sc, smap, stk)
		}
	}()
	return xaeT12FvPushParamRefs(ps, sc, smap, s1)
}

// Pushes the inline refinements of every `lambda` parameter entry.
func xaeT12FvPushParamRefs(ps any, sc any, smap any, stk any) any {
	if (!pairp(ps)) {
		return stk
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		p := alHead(ps)
		s1 := xaeT12FvPushSpec(alHead(alTail(p)), sc, smap, stk)
		return xaeT12FvPushParamRefs(
			alTail(ps),
			sc,
			smap,
			func() any { if pairp(alTail(alTail(p))) { return alCons(alCons(nth(2, p), sc), s1) }; return s1 }(),
		)
	} else {
		return xaeT12FvPushParamRefs(alTail(ps), sc, smap, stk)
	}
}

// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
// inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
// each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
func xaeT12FvPushBinder(e any, sc any, smap any, rem any) any {
	hs := stringDowncase(alStr(alHead(e)))
	bs := func() any { if pairp(alTail(e)) { return alHead(alTail(e)) }; return nil }()
	nsc := xaeT12FvAddNames(bs, sc)
	if alEqual(hs, "lambda") {
		return xaeT12FvPushLamRefs(
			bs,
			alTail(alTail(e)),
			nsc,
			smap,
			xaeT12FvPushBody(xaeT12FvLamBody(e), nsc, rem),
		)
	} else if (alEqual(hs, "let") || alEqual(hs, "par-let")) {
		return xaeT12FvPushBndSpecs(
			bs,
			sc,
			nil,
			smap,
			xaeT12FvPushInits(bs, sc, xaeT12FvPushBody(alTail(alTail(e)), nsc, rem)),
		)
	} else if alEqual(hs, "let*") {
		return xaeT12FvPushBndSpecs(
			bs,
			sc,
			true,
			smap,
			xaeT12FvPushInitsSeq(bs, sc, xaeT12FvPushBody(alTail(alTail(e)), nsc, rem)),
		)
	} else if (alEqual(hs, "if-some") || alEqual(hs, "when-some")) {
		sbs := func() any { if (pairp(bs) && symbolp(alHead(bs))) { return []any{bs} }; return bs }()
		snsc := xaeT12FvAddNames(sbs, sc)
		rest := alTail(alTail(e))
		thenEs := func() any { if alEqual(hs, "if-some") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-some") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaeT12FvPushBndSpecs(
			sbs,
			sc,
			true,
			smap,
			xaeT12FvPushInitsSeq(sbs, sc, xaeT12FvPushBody(thenEs, snsc, xaeT12FvPushBody(elseEs, sc, rem))),
		)
	} else if (alEqual(hs, "if-match") || alEqual(hs, "when-match")) {
		pat := xaeT12NthOr(1, e)
		scrut := xaeT12NthOr(2, e)
		rest := xaeT12Tail(3, e)
		psc := xaeT12ClauseBinds(pat, smap, sc)
		thenEs := func() any { if alEqual(hs, "if-match") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-match") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaeT12eFvPushPatCode(
			pat,
			sc,
			smap,
			alCons(alCons(scrut, sc), xaeT12FvPushBody(thenEs, psc, xaeT12FvPushBody(elseEs, sc, rem))),
		)
	} else if (alEqual(hs, "bind") || alEqual(hs, "mv-let")) {
		return xaeT12FvPushVarSpecs(
			bs,
			nsc,
			smap,
			alCons(alCons(func() any { if pairp(alTail(alTail(e))) { return alHead(alTail(alTail(e))) }; return nil }(), sc), xaeT12FvPushBody(
				func() any { if pairp(alTail(alTail(e))) { return alTail(alTail(alTail(e))) }; return nil }(),
				nsc,
				rem,
			)),
		)
	} else if alEqual(hs, "cond") {
		return xaeT12FvPushClauses(alTail(e), sc, 0, smap, rem)
	} else if alEqual(hs, "case") {
		return alCons(alCons(bs, sc), xaeT12FvPushClauses(alTail(alTail(e)), sc, 1, smap, rem))
	} else if alEqual(hs, "recv-match") {
		return xaeT12FvPushClauses(alTail(e), sc, 2, smap, rem)
	} else {
		return alCons(alCons(bs, sc), xaeT12FvPushClauses(alTail(alTail(e)), sc, 2, smap, rem))
	}
}

// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
// tokens are types rather than expressions.
func xaeT12FvLamBody(e any) any {
	rest := alTail(alTail(e))
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->")) {
		return alTail(alTail(rest))
	} else {
		return rest
	}
}

// Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form.
func xaeT12FvAddHead(h any, bsym any, sc any, hs any) any {
	s := stringDowncase(alStr(h))
	if (alEqual(s, stringDowncase(alStr(bsym))) || alHas(sc, s) || alTruthy(xaeT12SpecialP(s))) {
		return hs
	} else {
		return alPut(hs, s, true)
	}
}

// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
// inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
// use site, so a free name would silently capture whatever the use site happens to bind under that name
// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
// map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
// too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
func xaeT12FvScan(stk any, bsym any, ctx any, hs any, smap any, n int64) any {
	if (!pairp(stk)) {
		return hs
	} else if (n > xaeT12FvLim()) {
		return hs
	} else {
		it := alHead(stk)
		e := alHead(it)
		sc := alTail(it)
		rem := alTail(stk)
		if alTruthy(xaeT12FvLiteralSymP(e)) {
			return xaeT12FvScan(rem, bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if (symbolp(e) &&
			((ctx == nil) ||
				alEqual(stringDowncase(alStr(e)), stringDowncase(alStr(bsym))) ||
				alHas(sc, stringDowncase(alStr(e))))) {
			return xaeT12FvScan(rem, bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if (symbolp(e) && alEq(ctx, true)) {
			return xaeT12FvScan(rem, bsym, ctx, alPut(hs, stringDowncase(alStr(e)), true), smap, alWrap((n + 1)))
		} else if symbolp(e) {
			return xaeRaise(alCat("Type error: refinement predicate in ", alCat(ctx, alCat(" references free variable ", alCat(alStr(e), alCat("; only the binder ", alCat(alStr(bsym), " and function names may appear")))))))
		} else if (!pairp(e)) {
			return xaeT12FvScan(rem, bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if (!alTruthy(xaeCaseProperP(e))) {
			return xaeT12FvScan(rem, bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if (!symbolp(alHead(e))) {
			return xaeT12FvScan(xaeT12FvPushBody(e, sc, rem), bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if alTruthy(xaeT12FvOpaqueHeadP(stringDowncase(alStr(alHead(e))))) {
			return xaeT12FvScan(rem, bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if alEqual(stringDowncase(alStr(alHead(e))), "quasiquote") {
			return xaeT12FvScan(xaeT12FvPushBody(xaeT12QqCode(e), sc, rem), bsym, ctx, hs, smap, alWrap((n + 1)))
		} else if alTruthy(xaeT12FvBinderHeadP(stringDowncase(alStr(alHead(e))))) {
			return xaeT12FvScan(xaeT12FvPushBinder(e, sc, smap, rem), bsym, ctx, hs, smap, alWrap((n + 1)))
		} else {
			return xaeT12FvScan(
				xaeT12FvPushBody(alTail(e), sc, rem),
				bsym,
				ctx,
				xaeT12FvAddHead(alHead(e), bsym, sc, hs),
				smap,
				alWrap((n + 1)),
			)
		}
	}
}

// Runs the free-variable check over every predicate of one refined alias.
func xaeT12FvChkPreds(ps any, bsym any, ctx string, smap any) any {
	if (!pairp(ps)) {
		return true
	} else {
		_r := xaeT12FvScan([]any{alCons(alHead(ps), map[any]any{})}, bsym, ctx, map[any]any{}, smap, 0)
		return xaeT12FvChkPreds(alTail(ps), bsym, ctx, smap)
	}
}

// Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
// `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
// the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
// nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
// `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
// record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
// container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
// re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
// stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
// field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
func xaeT12ChkAliasFv(f any, smap any, bans any, mode int64) any {
	if (!(pairp(f) &&
		(xaeProperListLenLoop(f, 0) == 3) &&
		(alTruthy(xaeT12RefineShapeP(nth(2, f))) ||
			alTruthy(xaeT15RecordFormP(nth(2, f))) ||
			alTruthy(xaeT12CtrFormP(nth(2, f), smap))))) {
		return true
	} else {
		tgt := nth(2, f)
		hdr := nth(1, f)
		nm := func() any {
			if (symbolp(hdr) && (!(hdr == nil))) {
				return stringDowncase(alStr(hdr))
			} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
				return stringDowncase(alStr(alHead(hdr)))
			} else {
				return ""
			}
		}()
		tpset := func() any { if (pairp(hdr) && alTruthy(xaeCaseProperP(hdr))) { return xaeTparamSet(alTail(hdr), map[any]any{}) }; return map[any]any{} }()
		rec := xaeT15RecordFormP(tgt)
		ctr := alAnd((!alTruthy(rec)), func() any { return xaeT12CtrFormP(tgt, smap) })
		hit := func() any {
			if (mode == 0) {
				return nil
			} else if alTruthy(rec) {
				return xaeT12RecSelfHit(xaeT12SpecLeaves([]any{tgt}, smap, nil), alAt(bans, 1), smap, tpset)
			} else if (alTruthy(ctr) && symbolp(hdr)) {
				return xaeT12RecSelfHit(xaeT12SpecLeaves([]any{tgt}, smap, nil), alAt(bans, 2), smap, tpset)
			} else if alTruthy(ctr) {
				return nil
			} else if alTruthy(xaeT12RefineBaseP(alHead(tgt), smap, tpset)) {
				return xaeT12NamesAlias(alTail(alTail(tgt)), alAt(bans, 0), stringDowncase(alStr(alHead(alTail(tgt)))))
			} else {
				return nil
			}
		}()
		if (!(hit == nil)) {
			return xaeRaise(alCat("Type error: refinement predicate of ", alCat(nm, alCat(" may not name the refined type alias ", hit))))
		} else if (mode == 1) {
			return true
		} else if (alTruthy(rec) || alTruthy(ctr)) {
			return xaeT12FvChkRec(xaeT12SpecLeaves([]any{tgt}, smap, nil), alCat("type ", nm), smap, tpset)
		} else if (!(alTruthy(xaeT12RefineBaseP(alHead(tgt), smap, tpset)))) {
			return true
		} else {
			return xaeT12FvChkPreds(alTail(alTail(tgt)), alHead(alTail(tgt)), alCat("type ", nm), smap)
		}
	}
}

// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
// binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
func xaeT12RecSelfHit(ts any, rset any, smap any, tpset any) any {
	if ((!pairp(ts)) || (alLen(rset) == 0)) {
		return nil
	} else if alTruthy(xaeT12RefineP(alHead(ts), smap, tpset)) {
		hit := xaeT12NamesAlias(
			alTail(alTail(alHead(ts))),
			rset,
			stringDowncase(alStr(alHead(alTail(alHead(ts))))),
		)
		if (hit == nil) {
			return xaeT12RecSelfHit(alTail(ts), rset, smap, tpset)
		} else {
			return hit
		}
	} else {
		return xaeT12RecSelfHit(alTail(ts), rset, smap, tpset)
	}
}

// The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
// those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
// contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
func xaeT12RecAliasSet(forms any) any {
	tfs := xaeT12TypeForms(forms, nil)
	return xaeT12RecAliasFix(tfs, xaeT12RecAliasSeed(tfs, map[any]any{}), 0)
}

// Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too.
func xaeT12TypeForms(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && alTruthy(xaeCaseProperP(f)))) {
			return xaeT12TypeForms(alTail(forms), acc)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "progn") || alEqual(hn, "module")) {
				return xaeT12TypeForms(alTail(forms), xaeT12TypeForms(alTail(f), acc))
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				return xaeT12TypeForms(alTail(forms), xaeT12TypeForms([]any{nth(2, f)}, acc))
			} else if (alEqual(hn, "type") && (xaeProperListLenLoop(f, 0) == 3)) {
				return xaeT12TypeForms(alTail(forms), alCons(f, acc))
			} else {
				return xaeT12TypeForms(alTail(forms), acc)
			}
		}
	}
}

// The names of the record alias declarations among the `type` forms `tfs` added to `acc`.
func xaeT12RecAliasSeed(tfs any, acc any) any {
	if (!pairp(tfs)) {
		return acc
	} else if alTruthy(xaeT15RecordFormP(nth(2, alHead(tfs)))) {
		return xaeT12RecAliasSeed(alTail(tfs), xaeT12AddNom(alHead(alTail(alHead(tfs))), acc))
	} else {
		return xaeT12RecAliasSeed(alTail(tfs), acc)
	}
}

// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes).
func xaeT12RecAliasFix(tfs any, set any, n int64) any {
	ns := xaeT12RecAliasStep(tfs, set)
	if ((alLen(ns) == alLen(set)) || (n > 64)) {
		return ns
	} else {
		return xaeT12RecAliasFix(tfs, ns, alWrap((n + 1)))
	}
}

// One pass of `xae-t12-rec-alias-fix`.
func xaeT12RecAliasStep(tfs any, set any) any {
	if (!pairp(tfs)) {
		return set
	} else {
		tg := nth(2, alHead(tfs))
		return xaeT12RecAliasStep(
			alTail(tfs),
			func() any { if (symbolp(tg) && (!(tg == nil)) && alHas(set, stringDowncase(alStr(tg)))) { return xaeT12AddNom(alHead(alTail(alHead(tfs))), set) }; return set }(),
		)
	}
}

// The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
// every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
// name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
func xaeT12CtrAliasSet(tfs any, smap any, acc any) any {
	if (!pairp(tfs)) {
		return acc
	} else {
		hdr := alHead(alTail(alHead(tfs)))
		tg := nth(2, alHead(tfs))
		return xaeT12CtrAliasSet(
			alTail(tfs),
			smap,
			func() any {
				if (symbolp(hdr) &&
					(!(hdr == nil)) &&
					(alTruthy(xaeT12CtrFormP(tg, smap)) || (symbolp(tg) && (!(tg == nil)) && (!(alEq(tg, true)))))) {
					return alPut(acc, stringDowncase(alStr(hdr)), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
// added: the names a record alias's field spec may not mention, as the compiler's record alias table and
// `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
func xaeT12CtrRecSet(tfs any, smap any, acc any) any {
	if (!pairp(tfs)) {
		return acc
	} else {
		hdr := alHead(alTail(alHead(tfs)))
		tg := nth(2, alHead(tfs))
		take := alAnd(
			symbolp(hdr),
			func() any {
				return alAnd(
					(!(hdr == nil)),
					func() any {
						return alOr(
							(symbolp(tg) && (!(tg == nil)) && (!(alEq(tg, true)))),
							func() any {
								return alAnd(
									xaeT12CtrFormP(tg, smap),
									func() any {
										return xaeT12CtrReachesP([]any{tg}, smap, map[any]any{}, 0)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaeT12CtrRecSet(
			alTail(tfs),
			smap,
			func() any { if alTruthy(take) { return alPut(acc, stringDowncase(alStr(hdr)), true) }; return acc }(),
		)
	}
}

// True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
// key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
// most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
func xaeT12CtrReachesP(stk any, smap any, seen any, n int64) bool {
	if ((!pairp(stk)) || (n > 4096)) {
		return nil
	} else {
		u := xaeT12UnwrapOpt(alHead(stk))
		cn := xaeT12CtralName(u, smap, map[any]any{})
		if (!(alEqual(xaeT12RecalName(u, smap, map[any]any{}), ""))) {
			return true
		} else if ((!(alEqual(cn, ""))) && (!(alHas(seen, cn)))) {
			return xaeT12CtrReachesP(
				alCons(xaeT12CtralRhs(cn, smap, 0), alTail(stk)),
				smap,
				alPut(seen, cn, true),
				alWrap((n + 1)),
			)
		} else {
			return xaeT12CtrReachesP(append(xaeT12TypeKids(u, smap), alTail(stk)), smap, seen, alWrap((n + 1)))
		}
	}
}

// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
// (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
// like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
func xaeT12FvChkRec(ts any, ctx string, smap any, tpset any) any {
	if (!pairp(ts)) {
		return true
	} else if alTruthy(xaeT12RefineP(alHead(ts), smap, tpset)) {
		xaeT12FvChkPreds(alTail(alTail(alHead(ts))), alHead(alTail(alHead(ts))), ctx, smap)
		return xaeT12FvChkRec(alTail(ts), ctx, smap, tpset)
	} else {
		return xaeT12FvChkRec(alTail(ts), ctx, smap, tpset)
	}
}

// First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
// predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
// The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
// vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
// skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
func xaeT12NamesAlias(e any, rtab any, bnd string) any {
	return xaeT12NamesAliasLoop([]any{e}, rtab, bnd)
}

// Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
// pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
func xaeT12NamesAliasLoop(stk any, rtab any, bnd string) any {
	if (!pairp(stk)) {
		return nil
	} else {
		e := alHead(stk)
		hs := func() any { if (pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return stringDowncase(alStr(alHead(e))) }; return "" }()
		if (symbolp(e) &&
			(!(e == nil)) &&
			(!(alEqual(stringDowncase(alStr(e)), bnd))) &&
			alHas(rtab, stringDowncase(alStr(e)))) {
			return stringDowncase(alStr(e))
		} else if (!pairp(e)) {
			return xaeT12NamesAliasLoop(alTail(stk), rtab, bnd)
		} else if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return xaeT12NamesAliasLoop(alTail(stk), rtab, bnd)
		} else if alEqual(hs, "quasiquote") {
			return xaeT12NamesAliasLoop(append(xaeT12QqCode(e), alTail(stk)), rtab, bnd)
		} else {
			return xaeT12NamesAliasLoop(xaeT12PushElems(e, alTail(stk)), rtab, bnd)
		}
	}
}

// Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
// self-reference check knows which names re-enter a refinement.
func xaeT12CollectRefAliases(forms any, smap any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)))) {
			return xaeT12CollectRefAliases(alTail(forms), smap, acc)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeCaseProperP(f))) {
				return xaeT12CollectRefAliases(alTail(forms), smap, xaeT12CollectRefAliases(alTail(f), smap, acc))
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				return xaeT12CollectRefAliases(
					alTail(forms),
					smap,
					xaeT12CollectRefAliases([]any{nth(2, f)}, smap, acc),
				)
			} else if (alEqual(hn, "type") &&
				(xaeProperListLenLoop(f, 0) == 3) &&
				alTruthy(xaeT12RefineShapeP(nth(2, f)))) {
				return xaeT12CollectRefAliases(alTail(forms), smap, xaeT12AddNom(nth(1, f), acc))
			} else {
				return xaeT12CollectRefAliases(alTail(forms), smap, acc)
			}
		}
	}
}

// Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
// ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
func xaeT12ChkAliases(forms any, smap any, bans any, mode int64) any {
	if (!pairp(forms)) {
		return true
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "progn") || alEqual(hn, "module")) && alTruthy(xaeCaseProperP(f))) {
				xaeT12ChkAliases(alTail(f), smap, bans, mode)
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				xaeT12ChkAliases([]any{nth(2, f)}, smap, bans, mode)
			} else if alEqual(hn, "type") {
				xaeT12ChkAliasFv(f, smap, bans, mode)
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT12ChkAliases(alTail(forms), smap, bans, mode)
	}
}

// Free call heads of a predicate list: the function names its calls reach from the declaration site.
func xaeT12HyHeads(ps any, smap any, hs any) any {
	if (!pairp(ps)) {
		return hs
	} else {
		return xaeT12HyHeads(
			alTail(ps),
			smap,
			xaeT12FvScan([]any{alCons(alHead(ps), map[any]any{})}, nil, nil, hs, smap, 0),
		)
	}
}

// Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
// function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
func xaeT12FreeRefs(ps any, smap any, hs any) any {
	if (!pairp(ps)) {
		return hs
	} else {
		return xaeT12FreeRefs(
			alTail(ps),
			smap,
			xaeT12FvScan([]any{alCons(alHead(ps), map[any]any{})}, nil, true, hs, smap, 0),
		)
	}
}

// Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
// (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
// a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
// container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
// or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
// (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
// predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
// `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
func xaeT12AliasPart(rawt any, smap any, tpset any, to_2 any, ret bool) any {
	if alTruthy(xaeT12OptTypeP(rawt)) {
		return xaeT12AliasPart(alHead(alTail(rawt)), smap, tpset, to_2, nil)
	} else if alTruthy(xaeT15RecordFormP(rawt)) {
		return xaeT12AliasParts(xaeT12RecLeaves([]any{rawt}, nil), smap, tpset, to_2, nil)
	} else if pairp(xaeT12CtrElems(rawt, smap)) {
		return xaeT12AliasParts(xaeT12CtrElems(rawt, smap), smap, tpset, to_2, nil)
	} else if (alTruthy(ret) &&
		pairp(rawt) &&
		(xaeProperListLenLoop(rawt, 0) == 2) &&
		alTruthy(xaeT12RetPredFormP(alHead(alTail(rawt)), smap, tpset))) {
		return xaeT12AliasPart(alHead(rawt), smap, tpset, to_2, nil)
	} else {
		r := func() any {
			if (symbolp(rawt) && (!(rawt == nil))) {
				return xaeT12RefineOf(rawt, smap, tpset)
			} else if (pairp(rawt) && alTruthy(xaeT12RefineP(rawt, smap, tpset))) {
				return xaeT12RefineOf(alHead(rawt), smap, tpset)
			} else {
				return nil
			}
		}()
		if (!(r == nil)) {
			return xaeT12LvlLets(alTail(r), alHead(r), to_2, nil, nil)
		} else if (!(alEqual(xaeT12RecalName(rawt, smap, tpset), ""))) {
			return xaeT12RecAliasPart(rawt, smap, tpset, to_2)
		} else if (symbolp(rawt) && (!(rawt == nil))) {
			return xaeT12CtrAliasPart(rawt, smap, tpset, to_2)
		} else {
			return nil
		}
	}
}

// Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
// `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
// alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
func xaeT12RecAliasPart(rawt any, smap any, tpset any, to_2 any) any {
	nm := xaeT12RecalName(rawt, smap, tpset)
	rhs := func() any { if alEqual(nm, "") { return nil }; return xaeT12RecalRhs(nm, smap, 0) }()
	arec := func() any { if alEqual(nm, "") { return nil }; return xaeLookupAlias(nm, smap) }()
	rtps := func() any { if ((!(arec == nil)) && pairp(alAt(arec, 0))) { return xaeTparamSet(alAt(arec, 0), tpset) }; return tpset }()
	own := func() any { if (rhs == nil) { return nil }; return xaeT12CtrFullParts([]any{rhs}, smap, rtps, to_2, nil, alPut(map[any]any{}, nm, true), 0) }()
	if pairp(rawt) {
		return append(own, xaeT12AliasParts(alTail(rawt), smap, tpset, to_2, nil))
	} else {
		return own
	}
}

// Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
// chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
// parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
func xaeT12CtrAliasPart(rawt any, smap any, tpset any, to_2 any) any {
	nm := stringDowncase(alStr(rawt))
	if alHas(tpset, nm) {
		return nil
	} else {
		rhs := xaeT12CtrAliasRhs(nm, smap, 0)
		if (rhs == nil) {
			return nil
		} else {
			return xaeT12CtrFullParts([]any{rhs}, smap, tpset, to_2, nil, alPut(map[any]any{}, nm, true), 0)
		}
	}
}

// The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
// is a container or a nullable container whose elements may be refined; nil otherwise.
func xaeT12CtrAliasRhs(nm string, smap any, n int64) any {
	arec := func() any { if (n > 16) { return nil }; return xaeLookupAlias(nm, smap) }()
	if ((arec == nil) || (!(alAt(arec, 0) == nil))) {
		return nil
	} else {
		u := xaeT12UnwrapOpt(alAt(arec, 1))
		if pairp(xaeT12CtrRefElems(u, smap)) {
			return alAt(arec, 1)
		} else if (symbolp(u) && (!(u == nil))) {
			return xaeT12CtrAliasRhs(stringDowncase(alStr(u)), smap, alWrap((n + 1)))
		} else {
			return nil
		}
	}
}

// Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
// and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
// (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
func xaeT12CtrFullParts(todo any, smap any, tpset any, to_2 any, acc any, seen any, n int64) any {
	if ((!pairp(todo)) || (n > 512)) {
		return acc
	} else {
		u := xaeT12UnwrapOpt(alHead(todo))
		rest := alTail(todo)
		if (symbolp(u) && (!(u == nil))) {
			nm := stringDowncase(alStr(u))
			r := xaeT12RefineOf(u, smap, tpset)
			rnm := func() any { if ((!(r == nil)) || alHas(seen, nm)) { return "" }; return xaeT12RecalName(u, smap, tpset) }()
			crhs := func() any { if ((!(r == nil)) || (!(alEqual(rnm, ""))) || alHas(seen, nm) || alHas(tpset, nm)) { return nil }; return xaeT12CtrAliasRhs(nm, smap, 0) }()
			if (!(r == nil)) {
				return xaeT12CtrFullParts(
					rest,
					smap,
					tpset,
					to_2,
					append(acc, xaeT12LvlLets(alTail(r), alHead(r), to_2, nil, nil)),
					seen,
					alWrap((n + 1)),
				)
			} else if (!(alEqual(rnm, ""))) {
				arec := xaeLookupAlias(rnm, smap)
				rtps := func() any { if ((!(arec == nil)) && pairp(alAt(arec, 0))) { return xaeTparamSet(alAt(arec, 0), tpset) }; return tpset }()
				acc1 := xaeT12CtrFullParts(
					[]any{xaeT12RecalRhs(rnm, smap, 0)},
					smap,
					rtps,
					to_2,
					acc,
					alPut(seen, rnm, true),
					alWrap((n + 1)),
				)
				return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc1, alPut(seen, rnm, true), alWrap((n + 1)))
			} else if (!(crhs == nil)) {
				return xaeT12CtrFullParts(
					alCons(crhs, rest),
					smap,
					tpset,
					to_2,
					acc,
					alPut(seen, nm, true),
					alWrap((n + 1)),
				)
			} else {
				return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc, seen, alWrap((n + 1)))
			}
		} else if (!(alEqual(xaeT12RecalName(u, smap, tpset), ""))) {
			rnm := xaeT12RecalName(u, smap, tpset)
			acc1 := func() any {
				if alHas(seen, rnm) {
					return acc
				} else {
					arec := xaeLookupAlias(rnm, smap)
					rtps := func() any { if ((!(arec == nil)) && pairp(alAt(arec, 0))) { return xaeTparamSet(alAt(arec, 0), tpset) }; return tpset }()
					return xaeT12CtrFullParts(
						[]any{xaeT12RecalRhs(rnm, smap, 0)},
						smap,
						rtps,
						to_2,
						acc,
						alPut(seen, rnm, true),
						alWrap((n + 1)),
					)
				}
			}()
			acc2 := func() any { if pairp(u) { return append(acc1, xaeT12AliasParts(alTail(u), smap, tpset, to_2, nil)) }; return acc1 }()
			return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc2, alPut(seen, rnm, true), alWrap((n + 1)))
		} else if alTruthy(xaeT12RefineP(u, smap, tpset)) {
			return xaeT12CtrFullParts(
				alCons(alHead(u), rest),
				smap,
				tpset,
				to_2,
				append(
					acc,
					xaeT12LvlLets(alTail(alTail(u)), stringDowncase(alStr(alHead(alTail(u)))), to_2, nil, nil),
				),
				seen,
				alWrap((n + 1)),
			)
		} else if pairp(xaeT12CtrRefElems(u, smap)) {
			return xaeT12CtrFullParts(
				append(xaeT12CtrRefElems(u, smap), rest),
				smap,
				tpset,
				to_2,
				acc,
				seen,
				alWrap((n + 1)),
			)
		} else if alTruthy(xaeT15RecordFormP(u)) {
			return xaeT12CtrFullParts(
				append(xaeT12RecLeaves([]any{u}, nil), rest),
				smap,
				tpset,
				to_2,
				acc,
				seen,
				alWrap((n + 1)),
			)
		} else {
			return xaeT12CtrFullParts(rest, smap, tpset, to_2, acc, seen, alWrap((n + 1)))
		}
	}
}

// `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn.
func xaeT12AliasParts(ts any, smap any, tpset any, to_2 any, acc any) any {
	if (!pairp(ts)) {
		return acc
	} else {
		return xaeT12AliasParts(
			alTail(ts),
			smap,
			tpset,
			to_2,
			append(acc, xaeT12AliasPart(alHead(ts), smap, tpset, to_2, nil)),
		)
	}
}

// True for a nullable `(? T)` type annotation.
func xaeT12OptTypeP(texpr any) bool {
	return (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "?") &&
		pairp(alTail(texpr)) &&
		(alTail(alTail(texpr)) == nil))
}

// True for a multi-value `(values T0 T1 ...)` return annotation.
func xaeT12ValuesTypeP(texpr any) bool {
	return (pairp(texpr) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(texpr))), "values") &&
		pairp(alTail(texpr)))
}

// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
// multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
func xaeT12HyChkRet(rawret any, locals any, smap any, tpset any, ctx string) any {
	if alTruthy(xaeT12ValuesTypeP(rawret)) {
		return xaeT12HyChkBinders(xaeT12SlotSpecs(alTail(rawret), 0, nil), locals, smap, tpset, ctx)
	} else {
		return xaeT12HyChk(xaeT12AliasPart(rawret, smap, tpset, alSym("result"), true), locals, smap, ctx)
	}
}

// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
func xaeT12SlotSpecs(slots any, idx int64, acc any) any {
	if (!pairp(slots)) {
		return reverse(acc)
	} else {
		return xaeT12SlotSpecs(
			alTail(slots),
			alWrap((idx + 1)),
			alCons([]any{
				func() any { if (idx == 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }(),
				alHead(slots),
			}, acc),
		)
	}
}

// First key of `ks` that the local set binds, or nil.
func xaeT12HyFirstHit(ks any, locals any) any {
	if (!pairp(ks)) {
		return nil
	} else if alHas(locals, alHead(ks)) {
		return alHead(ks)
	} else {
		return xaeT12HyFirstHit(alTail(ks), locals)
	}
}

// Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
// compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
func xaeT12HyChk(ps any, locals any, smap any, ctx string) any {
	if ((ps == nil) || (alLen(locals) == 0)) {
		return true
	} else {
		hit := xaeT12HyFirstHit(mapKeys(xaeT12HyHeads(ps, smap, map[any]any{})), locals)
		if (hit == nil) {
			return true
		} else {
			return xaeRaise(alCat("Type error: refinement predicate expanded in ", ctx, " calls ", hit, ", which a local binding of the same name shadows there; rename that local"))
		}
	}
}

// Hygiene of every refined-alias binder of a parameter or field list against the local set.
func xaeT12HyChkBinders(ps any, locals any, smap any, tpset any, ctx string) any {
	if (!pairp(ps)) {
		return true
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		symbolp(alHead(alHead(ps))) &&
		(!(alHead(alHead(ps)) == nil))) {
		xaeT12HyChk(
			xaeT12AliasPart(alHead(alTail(alHead(ps))), smap, tpset, alHead(alHead(ps)), nil),
			locals,
			smap,
			ctx,
		)
		return xaeT12HyChkBinders(alTail(ps), locals, smap, tpset, ctx)
	} else {
		return xaeT12HyChkBinders(alTail(ps), locals, smap, tpset, ctx)
	}
}

// Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
// `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
// accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
// `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
func xaeT12HyChkDef(f any, smap any, ctps any) any {
	if (!(pairp(alTail(f)) && pairp(alTail(alTail(f))))) {
		return true
	} else {
		ps := nth(2, f)
		hdr := alHead(alTail(f))
		tpset := func() any { if pairp(hdr) { return mapMerge(ctps, xaeT12HdrTps(alTail(hdr), map[any]any{})) }; return ctps }()
		locals := xaeT12FvAddNames(ps, map[any]any{})
		ctx := alCat(stringDowncase(alStr(alHead(f))), " ", alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()))
		after := alTail(alTail(alTail(f)))
		xaeT12HyChkBinders(ps, locals, smap, tpset, ctx)
		if (pairp(after) &&
			symbolp(alHead(after)) &&
			(!(alHead(after) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(after))), "->") &&
			pairp(alTail(after))) {
			return xaeT12HyChkRet(alHead(alTail(after)), alPut(locals, "result", true), smap, tpset, ctx)
		} else {
			return true
		}
	}
}

// Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
// without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
func xaeT12HdrTps(ps any, tps any) any {
	if (!pairp(ps)) {
		return tps
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		return xaeT12HdrTps(alTail(ps), alPut(tps, stringDowncase(alStr(alHead(ps))), true))
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && (!(alHead(alHead(ps)) == nil))) {
		return xaeT12HdrTps(alTail(ps), alPut(tps, stringDowncase(alStr(alHead(alHead(ps)))), true))
	} else {
		return xaeT12HdrTps(alTail(ps), tps)
	}
}

// Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
// (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
func xaeT12CtrTps(f any, hn string) any {
	if (alEqual(hn, "trait") && pairp(alTail(f)) && pairp(alHead(alTail(f)))) {
		return xaeT12HdrTps(alTail(alHead(alTail(f))), map[any]any{})
	} else if (alEqual(hn, "impl") &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		pairp(alHead(alTail(f))) &&
		pairp(nth(2, f)) &&
		symbolp(alHead(nth(2, f))) &&
		(!(alHead(nth(2, f)) == nil)) &&
		(!(alTruthy(func() any {
			h := stringDowncase(alStr(alHead(nth(2, f))))
			return (alEqual(h, "def") || alEqual(h, "defun"))
		}())))) {
		return xaeT12HdrTps(alHead(alTail(f)), map[any]any{})
	} else {
		return map[any]any{}
	}
}

// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
// name, and the compiler's generated accessor `ensures` binds `result`.
func xaeT12HyChkFields(fs any, smap any, tpset any, ctx string) any {
	return xaeT12HyChkBinders(
		fs,
		alPut(xaeT12FvAddNames(fs, map[any]any{}), "result", true),
		smap,
		tpset,
		ctx,
	)
}

// Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
// type parameters name no alias.
func xaeT12HyChkStruct(f any, smap any) any {
	if (!pairp(alTail(f))) {
		return true
	} else {
		hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Struct error")
		tpset := xaeTparamSet(alAt(hinfo, 2), map[any]any{})
		return xaeT12HyChkFields(
			xaeDefstructRawFields(alTail(alTail(f)), tpset, smap),
			smap,
			tpset,
			alCat("struct ", stringDowncase(alAt(hinfo, 0))),
		)
	}
}

// Hygiene of every variant of one `data` declaration under its type parameters `tpset`.
func xaeT12HyChkVars(vs any, smap any, tpset any, ctx string) any {
	if (!pairp(vs)) {
		return true
	} else if pairp(alHead(vs)) {
		xaeT12HyChkFields(
			xaeRewriteFieldsTypePromote(alTail(alHead(vs)), smap, tpset, nil),
			smap,
			tpset,
			ctx,
		)
		return xaeT12HyChkVars(alTail(vs), smap, tpset, ctx)
	} else {
		return xaeT12HyChkVars(alTail(vs), smap, tpset, ctx)
	}
}

// Hygiene of one `data` declaration.
func xaeT12HyChkData(f any, smap any) any {
	hinfo := xaeParseTypeHdr(alHead(alTail(f)), "Data error")
	return xaeT12HyChkVars(
		alTail(alTail(f)),
		smap,
		xaeTparamSet(alAt(hinfo, 2), map[any]any{}),
		alCat("data ", stringDowncase(alAt(hinfo, 0))),
	)
}

// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
// a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
func xaeT12ReqMethodP(m any) bool {
	return (pairp(m) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		(!alTruthy(xaeImplDefHeadP(alHead(m)))) &&
		pairp(alTail(m)) &&
		((alHead(alTail(m)) == nil) || pairp(alHead(alTail(m)))) &&
		pairp(alTail(alTail(m))) &&
		symbolp(nth(2, m)) &&
		(!(nth(2, m) == nil)) &&
		alEqual(alStr(nth(2, m)), "->") &&
		pairp(alTail(alTail(alTail(m)))))
}

// Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
// default method as a definition, and a required method's refined parameters against its parameter names and its
// refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
// compiler's `xa-ref-rw-trait-sig` check.
func xaeT12HyTrait(ms any, smap any, ctps any) any {
	if (!pairp(ms)) {
		return true
	} else if (symbolp(alHead(ms)) &&
		(!(alHead(ms) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ms))), ":super")) {
		return xaeT12HyTrait(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			smap,
			ctps,
		)
	} else if (pairp(alHead(ms)) && alTruthy(xaeImplDefHeadP(alHead(alHead(ms))))) {
		xaeT12HyChkDef(alHead(ms), smap, ctps)
		return xaeT12HyTrait(alTail(ms), smap, ctps)
	} else if alTruthy(xaeT12ReqMethodP(alHead(ms))) {
		m := alHead(ms)
		locals := xaeT12FvAddNames(alHead(alTail(m)), map[any]any{})
		ctx := alCat("method ", stringDowncase(alStr(alHead(m))))
		xaeT12HyChkBinders(alHead(alTail(m)), locals, smap, ctps, ctx)
		xaeT12HyChkRet(nth(3, m), alPut(locals, "result", true), smap, ctps, ctx)
		return xaeT12HyTrait(alTail(ms), smap, ctps)
	} else {
		return xaeT12HyTrait(alTail(ms), smap, ctps)
	}
}

// Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
// of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
// enclosing trait or parameterized impl.
func xaeT12HyProgram(forms any, smap any, ctps any) any {
	if (!pairp(forms)) {
		return true
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && alTruthy(xaeCaseProperP(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "progn") || alEqual(hn, "module")) {
				xaeT12HyProgram(alTail(f), smap, ctps)
			} else if alEqual(hn, "impl") {
				xaeT12HyProgram(alTail(f), smap, mapMerge(ctps, xaeT12CtrTps(f, hn)))
			} else if alEqual(hn, "trait") {
				xaeT12HyTrait(alTail(alTail(f)), smap, mapMerge(ctps, xaeT12CtrTps(f, hn)))
			} else if (alEqual(hn, "__xa_mod_top") && (xaeProperListLenLoop(f, 0) >= 3)) {
				xaeT12HyProgram([]any{nth(2, f)}, smap, ctps)
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				xaeT12HyChkDef(f, smap, ctps)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				xaeT12HyChkStruct(f, smap)
			} else if (alEqual(hn, "data") && pairp(alTail(f))) {
				xaeT12HyChkData(f, smap)
			} else {
				_ = true
			}
		} else {
			_ = true
		}
		return xaeT12HyProgram(alTail(forms), smap, ctps)
	}
}

// Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
// (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
// parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
// `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
// where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
// `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
// `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
func xaeT12TpChkType(texpr any, smap any, tps any, mode int64) any {
	return xaeT12TpChkLoop([]any{alCons(texpr, mode)}, smap, tps)
}

// Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
// refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
// which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
// splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
// is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
// type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
// rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
// any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
// desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
func xaeT12TpChkLoop(stk any, smap any, tps any) any {
	if (!pairp(stk)) {
		return true
	} else {
		x := alHead(alHead(stk))
		m := alTail(alHead(stk))
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaeT12TpChkLoop(rem, smap, tps)
		} else if ((m >= 1) && (m <= 3) && alTruthy(xaeT12OptTypeP(x))) {
			return xaeT12TpChkLoop(alCons(alCons(alHead(alTail(x)), 1), rem), smap, tps)
		} else if ((m >= 1) && alTruthy(xaeT15RecordFormP(x))) {
			return xaeT12TpChkLoop(xaeT12RecPush(alTail(x), rem), smap, tps)
		} else if ((m == 2) && alTruthy(xaeT12ValuesTypeP(x))) {
			return xaeT12TpChkLoop(xaeT12QqPushElems(alTail(x), 1, rem), smap, tps)
		} else if (((m == 2) || (m == 3)) &&
			(xaeProperListLenLoop(x, 0) == 2) &&
			alTruthy(xaeCaseProperP(x)) &&
			(!(alTail(xaeSplitRetRefinementTp(x, smap, tps)) == nil))) {
			return xaeT12TpChkLoop(alCons(alCons(alHead(x), 1), rem), smap, tps)
		} else if alTruthy(xaeT12FnTypeP(x)) {
			return xaeT12TpChkLoop(
				xaeT12QqPushElems(alHead(alTail(x)), 0, xaeT12QqPushElems(alTail(alTail(x)), 0, rem)),
				smap,
				tps,
			)
		} else if ((m >= 1) && pairp(xaeT12CtrRefElems(x, smap))) {
			return xaeT12TpChkLoop(xaeT12TpPushElems(xaeT12CtrRefElems(x, smap), rem), smap, tps)
		} else if ((m == 0) && alTruthy(xaeT12RefineP(x, smap, tps))) {
			return xaeT12RaiseTapp(x, smap)
		} else if alTruthy(xaeT12BinderTpP(x, smap, tps)) {
			return xaeT12RaiseTapp(x, smap)
		} else if (alTruthy(xaeT12RefineP(x, smap, tps)) ||
			(symbolp(alHead(x)) &&
				(!(alHead(x) == nil)) &&
				alEqual(stringDowncase(alStr(alHead(x))), "quote"))) {
			return xaeT12TpChkLoop(rem, smap, tps)
		} else {
			return xaeT12TpChkLoop(xaeT12QqPushElems(x, 0, rem), smap, tps)
		}
	}
}

// True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list.
func xaeT12FnTypeP(x any) bool {
	return (pairp(x) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		pairp(alTail(x)) &&
		pairp(alHead(alTail(x))) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(x)))
			return (alEqual(h, "fn") || alEqual(h, "function"))
		}()))
}

// Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
// refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
// compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
func xaeT12TpPushElems(es any, stk any) any {
	if (!pairp(es)) {
		return stk
	} else if alTruthy(xaeT15RecordFormP(xaeT12UnwrapOpt(alHead(es)))) {
		return xaeT12TpPushElems(alTail(es), alCons(alCons(alHead(es), 0), stk))
	} else {
		return xaeT12TpPushElems(alTail(es), alCons(alCons(alHead(es), 1), stk))
	}
}

// Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
// mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
func xaeT12RecPush(items any, stk any) any {
	if (!pairp(items)) {
		return stk
	} else if (pairp(alHead(items)) &&
		alTruthy(xaeCaseProperP(alHead(items))) &&
		(xaeProperListLenLoop(alHead(items), 0) == 2)) {
		return xaeT12RecPush(alTail(items), alCons(alCons(alHead(alTail(alHead(items))), 1), stk))
	} else if (pairp(alHead(items)) &&
		alTruthy(xaeCaseProperP(alHead(items))) &&
		(xaeProperListLenLoop(alHead(items), 0) == 3)) {
		return xaeT12RecPush(alTail(items), alCons(alCons(nth(2, alHead(items)), 1), stk))
	} else {
		return xaeT12RecPush(alTail(items), stk)
	}
}

// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
func xaeT12Tail(k int64, x any) any {
	if (k == 0) {
		return x
	} else if pairp(x) {
		return xaeT12Tail(alWrap((k - 1)), alTail(x))
	} else {
		return nil
	}
}

// Element `k` of `x`, or nil past its end.
func xaeT12NthOr(k int64, x any) any {
	tl := xaeT12Tail(k, x)
	if pairp(tl) {
		return alHead(tl)
	} else {
		return nil
	}
}

// True for a `def` / `def-` / `defun` / `defun-local` head name.
func xaeT12DefHsP(hs string) bool {
	return (alEqual(hs, "def") ||
		alEqual(hs, "def-") ||
		alEqual(hs, "defun") ||
		alEqual(hs, "defun-local"))
}

// True when a definition or `lambda` tail starts with a `-> RetType` annotation.
func xaeT12ArrowP(rest any) bool {
	return (pairp(rest) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest)))
}

// Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
// `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
// a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
func xaeT12ScTps(x any, hs string, tps any) any {
	if ((alTruthy(xaeT12DefHsP(hs)) ||
			alEqual(hs, "trait") ||
			alEqual(hs, "struct") ||
			alEqual(hs, "defstruct") ||
			alEqual(hs, "data") ||
			alEqual(hs, "type")) &&
		pairp(alTail(x)) &&
		pairp(alHead(alTail(x)))) {
		return xaeT12HdrTps(alTail(alHead(alTail(x))), tps)
	} else if alEqual(hs, "impl") {
		return mapMerge(tps, xaeT12CtrTps(x, hs))
	} else {
		return tps
	}
}

// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
func xaeT12ScEnvAdd(bs any, env any) any {
	return alCons(xaeT12FvAddNames(bs, alHead(env)), alTail(env))
}

// The walker scope `env` with the one lowercase name `s` added to its value binders.
func xaeT12ScEnvPut(s string, env any) any {
	return alCons(alPut(alHead(env), s, true), alTail(env))
}

// Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form.
func xaeT12ScPushList(xs any, env any, stk any) any {
	if pairp(xs) {
		return xaeT12ScPushList(alTail(xs), env, alCons(alCons(alHead(xs), env), stk))
	} else {
		return stk
	}
}

// Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item.
func xaeT12ScPushDecls(xs any, env any, stk any) any {
	if pairp(xs) {
		return xaeT12ScPushDecls(alTail(xs), env, alCons([]any{alHead(xs), env}, stk))
	} else {
		return stk
	}
}

// Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
// forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
// in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
// (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
// use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
// code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
// `xa-ref-hy-walk`.
func xaeT12ScWalk(stk any, smap any) any {
	if (!pairp(stk)) {
		return true
	} else if vecp(alHead(stk)) {
		return xaeT12ScWalk(xaeT12ScDecl(alAt(alHead(stk), 0), alAt(alHead(stk), 1), alTail(stk), smap), smap)
	} else if (!pairp(alHead(alHead(stk)))) {
		return xaeT12ScWalk(alTail(stk), smap)
	} else {
		x := alHead(alHead(stk))
		hs := func() any { if (symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		env := alTail(alHead(stk))
		if (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit")) {
			return xaeT12ScWalk(alTail(stk), smap)
		} else if alEqual(hs, "quasiquote") {
			return xaeT12ScWalk(xaeT12ScPushList(xaeT12QqCode(x), env, alTail(stk)), smap)
		} else {
			xaeT12ScChkNode(x, hs, env, smap)
			return xaeT12ScWalk(xaeT12ScPush(x, hs, env, alTail(stk), smap), smap)
		}
	}
}

// True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
// `data` or `type`.
func xaeT12DeclHsP(hs string) bool {
	return (alTruthy(xaeT12DefHsP(hs)) ||
		alEqual(hs, "trait") ||
		alEqual(hs, "impl") ||
		alEqual(hs, "defmacro") ||
		alEqual(hs, "struct") ||
		alEqual(hs, "defstruct") ||
		alEqual(hs, "data") ||
		alEqual(hs, "type"))
}

// Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
// of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
// `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
// (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
// read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
// `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
func xaeT12ScDecl(f any, env any, stk any, smap any) any {
	hs := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
	if (alEqual(hs, "progn") || alEqual(hs, "module")) {
		return xaeT12ScPushDecls(alTail(f), env, stk)
	} else if (alEqual(hs, "__xa_mod_top") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
		return alCons([]any{nth(2, f), env}, stk)
	} else if (!alTruthy(xaeT12DeclHsP(hs))) {
		return alCons(alCons(f, env), stk)
	} else {
		denv := alCons(alHead(env), xaeT12ScTps(f, hs, alTail(env)))
		xaeT12ScChkDecl(f, hs, denv, smap)
		return xaeT12ScPushDecl(f, hs, denv, stk, smap)
	}
}

// The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
// of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
// (`xae-t12-tp-chk-type`).
func xaeT12ScChkDecl(f any, hs string, env any, smap any) any {
	tps := alTail(env)
	if alTruthy(xaeT12DefHsP(hs)) {
		return xaeT12ScChkSig(xaeT12NthOr(2, f), xaeT12Tail(3, f), smap, tps, 2)
	} else if (alEqual(hs, "struct") || alEqual(hs, "defstruct")) {
		return xaeT12ScChkFields(xaeDefstructRawFields(xaeT12Tail(2, f), tps, smap), smap, tps)
	} else if alEqual(hs, "data") {
		return xaeT12ScChkVariants(xaeT12Tail(2, f), smap, tps)
	} else if (alEqual(hs, "type") && (xaeProperListLenLoop(f, 0) == 3)) {
		return xaeT12TpChkType(nth(2, f), smap, tps, 4)
	} else if alEqual(hs, "trait") {
		return xaeT12ScChkTrait(xaeT12Tail(2, f), smap, tps)
	} else {
		return true
	}
}

// Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
// `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
// parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
// predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
// record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
// (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
// p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
// neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
func xaeT12ScPushDecl(f any, hs string, env any, stk any, smap any) any {
	if alTruthy(xaeT12DefHsP(hs)) {
		return xaeT12ScPushDef(xaeT12NthOr(2, f), xaeT12Tail(3, f), env, stk, smap)
	} else if alEqual(hs, "impl") {
		return xaeT12ScPushDecls(alTail(f), env, stk)
	} else if alEqual(hs, "trait") {
		return xaeT12ScPushTrait(xaeT12Tail(2, f), env, stk, smap)
	} else if alEqual(hs, "defmacro") {
		return xaeT12ScPushList(alTail(f), xaeT12ScEnvAdd(xaeT12NthOr(2, f), env), stk)
	} else if (alEqual(hs, "struct") || alEqual(hs, "defstruct")) {
		return xaeT12ScPushFields(xaeDefstructRawFields(xaeT12Tail(2, f), alTail(env), smap), env, stk, smap)
	} else if alEqual(hs, "data") {
		return xaeT12ScPushVars(xaeT12Tail(2, f), env, stk, smap)
	} else if (!(xaeProperListLenLoop(f, 0) == 3)) {
		return stk
	} else if alTruthy(xaeT15RecordFormP(nth(2, f))) {
		return xaeT12ScPushRawLeaves(xaeT12RecLeaves([]any{nth(2, f)}, nil), env, stk, smap)
	} else if (symbolp(alHead(alTail(f))) &&
		(!(alHead(alTail(f)) == nil)) &&
		alTruthy(xaeT12RefineP(nth(2, f), smap, alTail(env)))) {
		return xaeT12ScPushSpec(nth(2, f), env, stk, smap)
	} else {
		return stk
	}
}

// Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
// a field naming a record alias is left to that alias's own declaration walk.
func xaeT12ScPushRawLeaves(ts any, env any, stk any, smap any) any {
	if (!pairp(ts)) {
		return stk
	} else if alTruthy(xaeT12RefineP(alHead(ts), smap, alTail(env))) {
		return xaeT12ScPushRawLeaves(
			alTail(ts),
			env,
			xaeT12ScPushList(
				alTail(alTail(alHead(ts))),
				xaeT12ScEnvPut(stringDowncase(alStr(alHead(alTail(alHead(ts))))), env),
				stk,
			),
			smap,
		)
	} else {
		return xaeT12ScPushRawLeaves(alTail(ts), env, stk, smap)
	}
}

// Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
// initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
// binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
// parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
// `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
// own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
func xaeT12ScPush(x any, hs string, env any, stk any, smap any) any {
	if (alEqual(hs, "let") || alEqual(hs, "par-let")) {
		return xaeT12ScPushBndSpecs(
			xaeT12NthOr(1, x),
			env,
			nil,
			xaeT12ScPushInits(
				xaeT12NthOr(1, x),
				env,
				xaeT12ScPushList(xaeT12Tail(2, x), xaeT12ScEnvAdd(xaeT12NthOr(1, x), env), stk),
			),
			smap,
		)
	} else if alEqual(hs, "let*") {
		return xaeT12ScPushBndSpecs(
			xaeT12NthOr(1, x),
			env,
			true,
			xaeT12ScPushSeq(xaeT12NthOr(1, x), env, xaeT12Tail(2, x), stk),
			smap,
		)
	} else if (alEqual(hs, "if-some") || alEqual(hs, "when-some")) {
		bs0 := xaeT12NthOr(1, x)
		sbs := func() any { if (pairp(bs0) && symbolp(alHead(bs0))) { return []any{bs0} }; return bs0 }()
		rest := xaeT12Tail(2, x)
		thenEs := func() any { if alEqual(hs, "if-some") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-some") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaeT12ScPushBndSpecs(
			sbs,
			env,
			true,
			xaeT12ScPushSeq(sbs, env, thenEs, xaeT12ScPushList(elseEs, env, stk)),
			smap,
		)
	} else if alEqual(hs, "lambda") {
		return xaeT12ScPushLam(xaeT12NthOr(1, x), xaeT12Tail(2, x), env, stk, smap)
	} else if (alEqual(hs, "bind") || alEqual(hs, "mv-let")) {
		benv := xaeT12ScEnvAdd(xaeT12NthOr(1, x), env)
		return xaeT12ScPushVarSpecs(
			xaeT12NthOr(1, x),
			benv,
			alCons(alCons(xaeT12NthOr(2, x), env), xaeT12ScPushList(xaeT12Tail(3, x), benv, stk)),
			smap,
		)
	} else if (alEqual(hs, "if-match") || alEqual(hs, "when-match")) {
		pat := xaeT12NthOr(1, x)
		scrut := xaeT12NthOr(2, x)
		rest := xaeT12Tail(3, x)
		penv := alCons(xaeT12ClauseBinds(pat, smap, alHead(env)), alTail(env))
		thenEs := func() any { if alEqual(hs, "if-match") { return func() any { if pairp(rest) { return []any{alHead(rest)} }; return nil }() }; return rest }()
		elseEs := func() any { if (alEqual(hs, "if-match") && pairp(rest)) { return alTail(rest) }; return nil }()
		return xaeT12eScPushPatCode(
			pat,
			env,
			smap,
			alCons(alCons(scrut, env), xaeT12ScPushList(thenEs, penv, xaeT12ScPushList(elseEs, env, stk))),
		)
	} else if alEqual(hs, "match") {
		return alCons(alCons(xaeT12NthOr(1, x), env), xaeT12ScPushCls(xaeT12Tail(2, x), env, stk, smap))
	} else if alEqual(hs, "recv-match") {
		return xaeT12ScPushCls(alTail(x), env, stk, smap)
	} else if alEqual(hs, "case") {
		return alCons(alCons(xaeT12NthOr(1, x), env), xaeT12ScPushInits(xaeT12Tail(2, x), env, stk))
	} else {
		return xaeT12ScPushList(x, env, stk)
	}
}

// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
func xaeT12ScPushInits(bs any, env any, stk any) any {
	if (!pairp(bs)) {
		return stk
	} else if pairp(alHead(bs)) {
		return xaeT12ScPushInits(alTail(bs), env, xaeT12ScPushList(alTail(alHead(bs)), env, stk))
	} else {
		return xaeT12ScPushInits(alTail(bs), env, stk)
	}
}

// Pushes each `let*` initializer under the binders before it, then the body under all of them.
func xaeT12ScPushSeq(bs any, env any, body any, stk any) any {
	if (!pairp(bs)) {
		return xaeT12ScPushList(body, env, stk)
	} else {
		return xaeT12ScPushSeq(
			alTail(bs),
			xaeT12ScEnvAdd([]any{alHead(bs)}, env),
			body,
			func() any { if pairp(alHead(bs)) { return xaeT12ScPushList(alTail(alHead(bs)), env, stk) }; return stk }(),
		)
	}
}

// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
// binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
// `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
func xaeT12ScPushBndSpecs(bs any, env any, seq bool, stk any, smap any) any {
	if (!pairp(bs)) {
		return stk
	} else {
		benv := xaeT12ScEnvAdd([]any{alHead(bs)}, env)
		return xaeT12ScPushBndSpecs(
			alTail(bs),
			func() any { if alTruthy(seq) { return benv }; return env }(),
			seq,
			func() any { if alTruthy(xaeT12TypedBndP(alHead(bs))) { return xaeT12ScPushSpec(alHead(alTail(alHead(alHead(bs)))), benv, stk, smap) }; return stk }(),
			smap,
		)
	}
}

// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
// every variable.
func xaeT12ScPushVarSpecs(vs any, env any, stk any, smap any) any {
	if (!pairp(vs)) {
		return stk
	} else if alTruthy(xaeT12TypedVarP(alHead(vs))) {
		return xaeT12ScPushVarSpecs(
			alTail(vs),
			env,
			xaeT12ScPushSpec(alHead(alTail(alHead(vs))), env, stk, smap),
			smap,
		)
	} else {
		return xaeT12ScPushVarSpecs(alTail(vs), env, stk, smap)
	}
}

// Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
// (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
// plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
// return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
func xaeT12ScPushDef(ps any, rest any, env any, stk any, smap any) any {
	penv := xaeT12ScEnvAdd(ps, env)
	s1 := xaeT12ScPushSpecs(ps, penv, stk, smap)
	s2 := func() any { if alTruthy(xaeT12ArrowP(rest)) { return xaeT12ScPushRet(alHead(alTail(rest)), penv, nil, s1, smap) }; return s1 }()
	return xaeT12ScPushBody(
		xaeT12SkipCap(
			func() any { if alTruthy(xaeT12ArrowP(rest)) { return alTail(alTail(rest)) }; return rest }(),
			true,
		),
		penv,
		s2,
	)
}

// Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
// inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
// A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
func xaeT12ScPushLam(ps any, rest any, env any, stk any, smap any) any {
	penv := xaeT12ScEnvAdd(ps, env)
	s1 := xaeT12ScPushSpecs(ps, penv, stk, smap)
	s2 := func() any { if alTruthy(xaeT12ArrowP(rest)) { return xaeT12ScPushRet(alHead(alTail(rest)), xaeT12ScEnvPut("__xa_lrr", penv), true, s1, smap) }; return s1 }()
	return xaeT12ScPushList(
		xaeT12SkipCap(
			func() any { if alTruthy(xaeT12ArrowP(rest)) { return alTail(alTail(rest)) }; return rest }(),
			true,
		),
		penv,
		s2,
	)
}

// A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
// `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
// `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
func xaeT12SkipCap(xs any, more bool) any {
	if (pairp(xs) &&
		alTruthy(xaeTraitCapFormP(alHead(xs))) &&
		((!alTruthy(more)) || pairp(alTail(xs)))) {
		return alTail(xs)
	} else {
		return xs
	}
}

// Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
// slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
// record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
// definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
// return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
// type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
// `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
// `even-p` here.
func xaeT12ScPushRet(rawret any, env any, lam bool, stk any, smap any) any {
	u := xaeT12UnwrapOpt(rawret)
	renv := func() any { if alTruthy(lam) { return env }; return xaeT12ScEnvPut("result", env) }()
	if ((!alTruthy(lam)) && alTruthy(xaeT12ValuesTypeP(rawret))) {
		return xaeT12ScPushSlots(alTail(rawret), renv, stk, smap)
	} else if (alTruthy(xaeT12RefineP(u, smap, alTail(env))) ||
		alTruthy(xaeT15RecordFormP(u)) ||
		(!(alEqual(xaeT12RecalName(u, smap, alTail(env)), ""))) ||
		(!(alEqual(xaeT12CtralName(u, smap, alTail(env)), ""))) ||
		pairp(xaeT12CtrElems(u, smap))) {
		return xaeT12ScPushSpec(u, renv, stk, smap)
	} else if ((!alTruthy(xaeT12OptTypeP(rawret))) && pairp(rawret) && (xaeProperListLenLoop(rawret, 0) == 2)) {
		return alCons(alCons(alHead(alTail(rawret)), xaeT12ScEnvPut("result", env)), xaeT12ScPushSpec(alHead(rawret), renv, stk, smap))
	} else {
		return stk
	}
}

// Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`.
func xaeT12ScPushSlots(slots any, env any, stk any, smap any) any {
	if (!pairp(slots)) {
		return stk
	} else {
		return xaeT12ScPushSlots(alTail(slots), env, xaeT12ScPushSpec(alHead(slots), env, stk, smap), smap)
	}
}

// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
// under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
// a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
// of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
// `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
// field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
// element specs.
func xaeT12ScPushSpec(texpr any, env any, stk any, smap any) any {
	u := xaeT12UnwrapOpt(texpr)
	if alTruthy(xaeT12RefineP(u, smap, alTail(env))) {
		return xaeT12ScPushList(
			alTail(alTail(u)),
			xaeT12ScEnvPut(stringDowncase(alStr(alHead(alTail(u)))), env),
			stk,
		)
	} else if alTruthy(xaeT15RecordFormP(u)) {
		return xaeT12ScPushLeaves(xaeT12RecLeaves([]any{u}, nil), env, stk, smap)
	} else if ((!(alEqual(xaeT12RecalName(u, smap, alTail(env)), ""))) ||
		(!(alEqual(xaeT12CtralName(u, smap, alTail(env)), "")))) {
		return xaeT12ScPushRecal([]any{u}, map[any]any{}, env, stk, smap, 0)
	} else if pairp(xaeT12CtrElems(u, smap)) {
		return xaeT12ScPushLeaves(xaeT12CtrElems(u, smap), env, stk, smap)
	} else {
		return stk
	}
}

// Pushes the spec code of the record a record alias names or the container a container alias names, as written
// (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
// refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
// p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
// records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
// ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
// Mirrors the compiler's `xa-ref-hy-push-recal`.
func xaeT12ScPushRecal(todo any, seen any, env any, stk any, smap any, n int64) any {
	if ((!pairp(todo)) || (n > 512)) {
		return stk
	} else {
		u := xaeT12UnwrapOpt(alHead(todo))
		nm := xaeT12RecalName(u, smap, alTail(env))
		cn := func() any { if alEqual(nm, "") { return xaeT12CtralName(u, smap, alTail(env)) }; return "" }()
		al := func() any { if alEqual(nm, "") { return cn }; return nm }()
		if ((!(alEqual(nm, ""))) && (!(alHas(seen, nm)))) {
			return xaeT12ScPushRecal(
				append(xaeT12RecLeaves([]any{xaeT12RecalRhs(nm, smap, 0)}, nil), alTail(todo)),
				alPut(seen, nm, true),
				env,
				stk,
				smap,
				alWrap((n + 1)),
			)
		} else if ((!(alEqual(cn, ""))) && (!(alHas(seen, cn)))) {
			return xaeT12ScPushRecal(
				alCons(xaeT12CtralRhs(cn, smap, 0), alTail(todo)),
				alPut(seen, cn, true),
				env,
				stk,
				smap,
				alWrap((n + 1)),
			)
		} else if (!(alEqual(al, ""))) {
			return xaeT12ScPushRecal(alTail(todo), seen, env, stk, smap, alWrap((n + 1)))
		} else if alTruthy(xaeT12RefineP(u, smap, alTail(env))) {
			return xaeT12ScPushRecal(
				alTail(todo),
				seen,
				env,
				xaeT12ScPushList(
					alTail(alTail(u)),
					xaeT12ScEnvPut(stringDowncase(alStr(alHead(alTail(u)))), env),
					stk,
				),
				smap,
				alWrap((n + 1)),
			)
		} else {
			return xaeT12ScPushRecal(
				append(xaeT12TypeKids(u, smap), alTail(todo)),
				seen,
				env,
				stk,
				smap,
				alWrap((n + 1)),
			)
		}
	}
}

// `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
func xaeT12ScPushLeaves(ts any, env any, stk any, smap any) any {
	if (!pairp(ts)) {
		return stk
	} else {
		return xaeT12ScPushLeaves(alTail(ts), env, xaeT12ScPushSpec(alHead(ts), env, stk, smap), smap)
	}
}

// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
// and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
func xaeT12ScPushSpecs(ps any, env any, stk any, smap any) any {
	if (!pairp(ps)) {
		return stk
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) {
		return xaeT12ScPushSpecs(
			alTail(ps),
			env,
			xaeT12ScPushList(
				alTail(alTail(alHead(ps))),
				env,
				xaeT12ScPushSpec(alHead(alTail(alHead(ps))), env, stk, smap),
			),
			smap,
		)
	} else {
		return xaeT12ScPushSpecs(alTail(ps), env, stk, smap)
	}
}

// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
// and `result`, on top of `env`.
func xaeT12ScPushFields(fs any, env any, stk any, smap any) any {
	return xaeT12ScPushSpecs(fs, xaeT12ScEnvPut("result", xaeT12ScEnvAdd(fs, env)), stk, smap)
}

// Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`).
func xaeT12ScPushVars(vs any, env any, stk any, smap any) any {
	if (!pairp(vs)) {
		return stk
	} else if pairp(alHead(vs)) {
		return xaeT12ScPushVars(
			alTail(vs),
			env,
			xaeT12ScPushFields(
				xaeRewriteFieldsTypePromote(alTail(alHead(vs)), smap, alTail(env), nil),
				env,
				stk,
				smap,
			),
			smap,
		)
	} else {
		return xaeT12ScPushVars(alTail(vs), env, stk, smap)
	}
}

// Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
// `ensures` one under `env` plus `result`, then the remaining forms under `env`.
func xaeT12ScPushBody(body any, env any, stk any) any {
	if (pairp(body) &&
		pairp(alTail(body)) &&
		pairp(alHead(body)) &&
		symbolp(alHead(alHead(body))) &&
		(!(alHead(alHead(body)) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(body))))
			return (alEqual(h, "requires") || alEqual(h, "ensures") || alEqual(h, "decreases"))
		}())) {
		return xaeT12ScPushBody(
			alTail(body),
			env,
			xaeT12ScPushList(
				alTail(alHead(body)),
				func() any { if alEqual(stringDowncase(alStr(alHead(alHead(body)))), "ensures") { return alCons(alPut(alHead(env), "result", true), alTail(env)) }; return env }(),
				stk,
			),
		)
	} else {
		return xaeT12ScPushList(body, env, stk)
	}
}

// Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
// timeout clause under the outer scope. The pattern itself is data.
func xaeT12ScPushCls(cls any, env any, stk any, smap any) any {
	if (!pairp(cls)) {
		return stk
	} else if (!pairp(alHead(cls))) {
		return xaeT12ScPushCls(alTail(cls), env, stk, smap)
	} else if alTruthy(xaeT12RecvAfterP(alHead(alHead(cls)))) {
		return xaeT12ScPushCls(alTail(cls), env, xaeT12ScPushList(alHead(cls), env, stk), smap)
	} else {
		return xaeT12ScPushCls(
			alTail(cls),
			env,
			xaeT12eScPushPatCode(
				alHead(alHead(cls)),
				env,
				smap,
				xaeT12ScPushList(
					alTail(alHead(cls)),
					alCons(xaeT12ClauseBinds(alHead(alHead(cls)), smap, alHead(env)), alTail(env)),
					stk,
				),
			),
			smap,
		)
	}
}

// Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
// (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
func xaeT12ScPushTrait(ms any, env any, stk any, smap any) any {
	if (!pairp(ms)) {
		return stk
	} else if (symbolp(alHead(ms)) &&
		(!(alHead(ms) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ms))), ":super")) {
		return xaeT12ScPushTrait(xaeT12Tail(2, ms), env, stk, smap)
	} else if alTruthy(xaeT12ReqMethodP(alHead(ms))) {
		return xaeT12ScPushTrait(alTail(ms), env, xaeT12ScPushSig(alHead(ms), env, stk, smap), smap)
	} else {
		return xaeT12ScPushTrait(alTail(ms), env, alCons([]any{alHead(ms), env}, stk), smap)
	}
}

// Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
// refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
// under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
// contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
func xaeT12ScPushSig(m any, env any, stk any, smap any) any {
	penv := xaeT12ScEnvAdd(alHead(alTail(m)), env)
	s1 := xaeT12ScPushSpecs(alHead(alTail(m)), penv, stk, smap)
	s2 := xaeT12ScPushRet(nth(3, m), penv, nil, s1, smap)
	return xaeT12ScPushBody(append(xaeT12SkipCap(xaeT12Tail(4, m), nil), []any{true}), penv, s2)
}

// The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
// type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
func xaeT12ScChkNode(x any, hs string, env any, smap any) any {
	tps := alTail(env)
	if alEqual(hs, "lambda") {
		ps := xaeT12NthOr(1, x)
		rest := xaeT12Tail(2, x)
		locals := xaeT12FvAddNames(ps, alHead(env))
		xaeT12ScChkSig(ps, rest, smap, tps, 3)
		xaeT12HyChkBinders(ps, locals, smap, tps, "lambda")
		if alTruthy(xaeT12ArrowP(rest)) {
			return xaeT12HyChkRet(alHead(alTail(rest)), alPut(locals, "__xa_lrr", true), smap, tps, "lambda")
		} else {
			return true
		}
	} else if (alEqual(hs, "let") || alEqual(hs, "par-let")) {
		return xaeT12ScChkLet(xaeT12NthOr(1, x), hs, alHead(env), smap, tps)
	} else if alEqual(hs, "let*") {
		return xaeT12ScChkSeq(xaeT12NthOr(1, x), alHead(env), smap, tps)
	} else if (alEqual(hs, "if-some") || alEqual(hs, "when-some")) {
		bs := xaeT12NthOr(1, x)
		if (pairp(bs) && pairp(alHead(bs))) {
			return xaeT12ScChkSeq(bs, alHead(env), smap, tps)
		} else {
			return true
		}
	} else if (alEqual(hs, "bind") || alEqual(hs, "mv-let")) {
		return xaeT12ScChkVars(
			xaeT12NthOr(1, x),
			hs,
			xaeT12FvAddNames(xaeT12NthOr(1, x), alHead(env)),
			smap,
			tps,
		)
	} else {
		return true
	}
}

// Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature.
func xaeT12ScChkSig(ps any, rest any, smap any, tps any, rmode int64) any {
	xaeT12ScChkFields(ps, smap, tps)
	if alTruthy(xaeT12ArrowP(rest)) {
		return xaeT12TpChkType(alHead(alTail(rest)), smap, tps, rmode)
	} else {
		return true
	}
}

// Checks the type of every `(name T ...)` parameter or field spec of a list.
func xaeT12ScChkFields(fs any, smap any, tps any) any {
	if (!pairp(fs)) {
		return true
	} else if (pairp(alHead(fs)) && pairp(alTail(alHead(fs)))) {
		xaeT12TpChkType(alHead(alTail(alHead(fs))), smap, tps, 1)
		return xaeT12ScChkFields(alTail(fs), smap, tps)
	} else {
		return xaeT12ScChkFields(alTail(fs), smap, tps)
	}
}

// Checks the field types of every variant of a `data` declaration.
func xaeT12ScChkVariants(vs any, smap any, tps any) any {
	if (!pairp(vs)) {
		return true
	} else if pairp(alHead(vs)) {
		xaeT12ScChkFields(xaeRewriteFieldsTypePromote(alTail(alHead(vs)), smap, tps, nil), smap, tps)
		return xaeT12ScChkVariants(alTail(vs), smap, tps)
	} else {
		return xaeT12ScChkVariants(alTail(vs), smap, tps)
	}
}

// Checks the parameter and return types of every required method of a trait body.
func xaeT12ScChkTrait(ms any, smap any, tps any) any {
	if (!pairp(ms)) {
		return true
	} else if alTruthy(xaeT12ReqMethodP(alHead(ms))) {
		xaeT12ScChkFields(alHead(alTail(alHead(ms))), smap, tps)
		xaeT12TpChkType(nth(3, alHead(ms)), smap, tps, 2)
		return xaeT12ScChkTrait(alTail(ms), smap, tps)
	} else {
		return xaeT12ScChkTrait(alTail(ms), smap, tps)
	}
}

// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
func xaeT12TypedVarP(v any) bool {
	return (pairp(v) &&
		symbolp(alHead(v)) &&
		(!(alHead(v) == nil)) &&
		pairp(alTail(v)) &&
		(alTail(alTail(v)) == nil))
}

// Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
// `locals`, the binders in scope where its contract check runs.
func xaeT12ScChkBnd(v any, hs string, locals any, smap any, tps any) any {
	xaeT12TpChkType(alHead(alTail(v)), smap, tps, 1)
	return xaeT12HyChk(
		xaeT12AliasPart(alHead(alTail(v)), smap, tps, alHead(v), nil),
		locals,
		smap,
		alCat(hs, " binder ", stringDowncase(alStr(alHead(v)))),
	)
}

// Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
// scope its check sees, never a sibling's.
func xaeT12ScChkLet(bs any, hs string, locals any, smap any, tps any) any {
	if (!pairp(bs)) {
		return true
	} else if (pairp(alHead(bs)) && alTruthy(xaeT12TypedVarP(alHead(alHead(bs))))) {
		xaeT12ScChkBnd(
			alHead(alHead(bs)),
			hs,
			alPut(locals, stringDowncase(alStr(alHead(alHead(alHead(bs))))), true),
			smap,
			tps,
		)
		return xaeT12ScChkLet(alTail(bs), hs, locals, smap, tps)
	} else {
		return xaeT12ScChkLet(alTail(bs), hs, locals, smap, tps)
	}
}

// Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself.
func xaeT12ScChkSeq(bs any, locals any, smap any, tps any) any {
	if (!pairp(bs)) {
		return true
	} else {
		nl := xaeT12FvAddNames([]any{alHead(bs)}, locals)
		if (pairp(alHead(bs)) && alTruthy(xaeT12TypedVarP(alHead(alHead(bs))))) {
			xaeT12ScChkBnd(alHead(alHead(bs)), "let*", nl, smap, tps)
		} else {
			_ = true
		}
		return xaeT12ScChkSeq(alTail(bs), nl, smap, tps)
	}
}

// Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them.
func xaeT12ScChkVars(vs any, hs string, locals any, smap any, tps any) any {
	if (!pairp(vs)) {
		return true
	} else if alTruthy(xaeT12TypedVarP(alHead(vs))) {
		xaeT12ScChkBnd(alHead(vs), hs, locals, smap, tps)
		return xaeT12ScChkVars(alTail(vs), hs, locals, smap, tps)
	} else {
		return xaeT12ScChkVars(alTail(vs), hs, locals, smap, tps)
	}
}

// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
// reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
func xaeT12PrivHit(stk any, privmap any) any {
	if (!pairp(stk)) {
		return nil
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xaeT12PrivHit(alCons(alHead(x), alCons(alTail(x), alTail(stk))), privmap)
		} else if vecp(x) {
			return xaeT12PrivHit(xaeT12VecOnto(x, alWrap((alLen(x) - 1)), alTail(stk)), privmap)
		} else if (symbolp(x) && (!(x == nil)) && (!(xaeModPrivHit(stringDowncase(alStr(x)), privmap) == nil))) {
			return xaeModPrivHit(stringDowncase(alStr(x)), privmap)
		} else {
			return xaeT12PrivHit(alTail(stk), privmap)
		}
	}
}

// Pushes the elements of vector `v`, from index `i` down, onto a worklist.
func xaeT12VecOnto(v any, i int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xaeT12VecOnto(v, alWrap((i - 1)), alCons(alAt(v, i), stk))
	}
}

// Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
// is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
// over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
// not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
// Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
// container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
// `xa-ref-chk-exported`.
func xaeT12ChkExported(forms any, smap any, privmap any) any {
	if (!pairp(forms)) {
		return true
	} else {
		f := alHead(forms)
		ty := (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "type") &&
			(xaeProperListLenLoop(f, 0) == 3))
		rec := alAnd(ty, func() any { return xaeT15RecordFormP(nth(2, f)) })
		hdr := func() any { if alTruthy(ty) { return alHead(alTail(f)) }; return nil }()
		ctr := alAnd(
			ty,
			func() any {
				return ((!alTruthy(rec)) && (!(alEqual(xaeT12CtralName(hdr, smap, map[any]any{}), ""))))
			},
		)
		nm := func() any {
			if (alTruthy(ty) && symbolp(hdr) && (!(hdr == nil))) {
				return stringDowncase(alStr(hdr))
			} else if (alTruthy(rec) && pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
				return stringDowncase(alStr(alHead(hdr)))
			} else {
				return ""
			}
		}()
		pub := ((stringFind(nm, "/", 0) >= 0) && (xaeModPrivHit(nm, privmap) == nil))
		r := func() any { if (alTruthy(pub) && (!alTruthy(rec))) { return xaeT12RefineOf(hdr, smap, map[any]any{}) }; return nil }()
		hit := func() any {
			if (!alTruthy(pub)) {
				return nil
			} else if (alTruthy(rec) || alTruthy(ctr)) {
				return xaeT12PrivHit(
					xaeT12RecReach(
						[]any{nth(2, f)},
						map[any]any{},
						smap,
						func() any { if pairp(hdr) { return xaeTparamSet(alTail(hdr), map[any]any{}) }; return map[any]any{} }(),
						nil,
						0,
					),
					privmap,
				)
			} else if (r == nil) {
				return nil
			} else {
				return xaeT12PrivHit([]any{alTail(r)}, privmap)
			}
		}()
		if (hit == nil) {
			return xaeT12ChkExported(alTail(forms), smap, privmap)
		} else {
			pn := alHead(hit)
			sl := xaeModLastSlash(pn, 0, -1)
			mem := func() any { if (sl < 0) { return pn }; return alSub(pn, alWrap((sl + 1)), alLen(pn)) }()
			return xaeRaise(alCat("Module error: exported refined type alias ", nm, " calls private symbol ", mem, " of module ", alTail(hit), "; export ", mem, " or keep the alias private"))
		}
	}
}

// The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
// alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
// alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
// once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
// `xa-ref-rec-reach`.
func xaeT12RecReach(todo any, seen any, smap any, tpset any, acc any, n int64) any {
	if ((!pairp(todo)) || (n > 512)) {
		return acc
	} else {
		u := xaeT12UnwrapOpt(alHead(todo))
		nm := xaeT12RecalName(u, smap, tpset)
		cn := func() any { if alEqual(nm, "") { return xaeT12CtralName(u, smap, tpset) }; return "" }()
		al := func() any { if alEqual(nm, "") { return cn }; return nm }()
		if (alTruthy(xaeT15RecordFormP(u)) || pairp(xaeT12CtrElems(u, smap))) {
			return xaeT12RecReach(
				append(xaeT12TypeKids(u, smap), alTail(todo)),
				seen,
				smap,
				tpset,
				acc,
				alWrap((n + 1)),
			)
		} else if ((!(alEqual(al, ""))) && alHas(seen, al)) {
			return xaeT12RecReach(alTail(todo), seen, smap, tpset, acc, alWrap((n + 1)))
		} else if (!(alEqual(nm, ""))) {
			return xaeT12RecReach(
				append(xaeT12RecLeaves([]any{xaeT12RecalRhs(nm, smap, 0)}, nil), alTail(todo)),
				alPut(seen, nm, true),
				smap,
				tpset,
				acc,
				alWrap((n + 1)),
			)
		} else if (!(alEqual(cn, ""))) {
			return xaeT12RecReach(
				alCons(xaeT12CtralRhs(cn, smap, 0), alTail(todo)),
				alPut(seen, cn, true),
				smap,
				tpset,
				acc,
				alWrap((n + 1)),
			)
		} else {
			r := xaeT12RefineOf(u, smap, tpset)
			return xaeT12RecReach(
				alTail(todo),
				seen,
				smap,
				tpset,
				func() any { if (r == nil) { return acc }; return alCons(alTail(r), acc) }(),
				alWrap((n + 1)),
			)
		}
	}
}

// Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
// parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
func xaeT12RecalName(u any, smap any, tpset any) string {
	h := func() any {
		if (symbolp(u) && (!(u == nil))) {
			return u
		} else if (pairp(u) &&
			alTruthy(xaeCaseProperP(u)) &&
			symbolp(alHead(u)) &&
			(!(alHead(u) == nil)) &&
			(!alTruthy(xaeT15RecordFormP(u)))) {
			return alHead(u)
		} else {
			return nil
		}
	}()
	s := func() any { if (h == nil) { return "" }; return stringDowncase(alStr(h)) }()
	if (alEqual(s, "") || alHas(tpset, s) || (xaeT12RecalRhs(s, smap, 0) == nil)) {
		return ""
	} else {
		return s
	}
}

// The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
// and as written, or nil.
func xaeT12RecalRhs(nm string, smap any, n int64) any {
	arec := func() any { if (n > 16) { return nil }; return xaeLookupAlias(nm, smap) }()
	if (arec == nil) {
		return nil
	} else {
		rhs := alAt(arec, 1)
		u := func() any { if (alAt(arec, 0) == nil) { return xaeT12UnwrapOpt(rhs) }; return rhs }()
		if alTruthy(xaeT15RecordFormP(u)) {
			return u
		} else if (symbolp(u) && (!(u == nil))) {
			return xaeT12RecalRhs(stringDowncase(alStr(u)), smap, alWrap((n + 1)))
		} else {
			return nil
		}
	}
}

// Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
// alias. Mirrors the compiler's `xa-ref-ctral-name`.
func xaeT12CtralName(u any, smap any, tpset any) string {
	s := func() any { if (symbolp(u) && (!(u == nil))) { return stringDowncase(alStr(u)) }; return "" }()
	if (alEqual(s, "") || alHas(tpset, s) || (xaeT12CtralRhs(s, smap, 0) == nil)) {
		return ""
	} else {
		return s
	}
}

// The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
// plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
func xaeT12CtralRhs(nm string, smap any, n int64) any {
	arec := func() any { if (n > 16) { return nil }; return xaeLookupAlias(nm, smap) }()
	if ((arec == nil) || (!(alAt(arec, 0) == nil))) {
		return nil
	} else {
		u := xaeT12UnwrapOpt(alAt(arec, 1))
		if alTruthy(xaeT12CtrFormP(alAt(arec, 1), smap)) {
			return alAt(arec, 1)
		} else if (symbolp(u) && (!(u == nil))) {
			return xaeT12CtralRhs(stringDowncase(alStr(u)), smap, alWrap((n + 1)))
		} else {
			return nil
		}
	}
}

// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
// as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
// while a parameter or local of the same name stays the local.
func xaeT12ModRwRtype(texpr any, tpset any, env any, lex any) any {
	return alCons(xaeModRwType(alHead(texpr), tpset, env), alCons(alHead(alTail(texpr)), xaeModRwExprs(
		alTail(alTail(texpr)),
		alPut(lex, stringDowncase(alStr(alHead(alTail(texpr)))), true),
		env,
	)))
}

// `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
// read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
// `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
// `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
// p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
// module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
func xaeModRwTypeLex(texpr any, tpset any, env any, lex any) any {
	if alTruthy(xaeT21aNtbaseP(texpr)) {
		return []any{xaeT21aNtbaseTag, xaeModRwTypeLex(alHead(alTail(texpr)), tpset, env, lex)}
	} else if alTruthy(xaeT12WrapTypeP(texpr)) {
		return alCons(alHead(texpr), xaeModRwWrapTypes(alTail(texpr), tpset, env, lex, nil))
	} else if alTruthy(xaeT15RecordFormP(texpr)) {
		return xaeT15ModRwRecord(texpr, tpset, env, lex)
	} else if alTruthy(xaeT12ModCtrP(texpr, tpset, env)) {
		return alCons(xaeModRwType(alHead(texpr), tpset, env), xaeModRwWrapTypes(alTail(texpr), tpset, env, lex, nil))
	} else if (alTruthy(xaeT12RefineShapeP(texpr)) &&
		alTruthy(xaeT12ModRefineBaseP(alHead(texpr), tpset, env))) {
		return xaeT12ModRwRtype(texpr, tpset, env, lex)
	} else {
		return xaeModRwType(texpr, tpset, env)
	}
}

// True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
// `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
// type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
func xaeT12ModCtrP(texpr any, tpset any, env any) bool {
	return (pairp(texpr) &&
		alTruthy(xaeCaseProperP(texpr)) &&
		symbolp(alHead(texpr)) &&
		(!(alHead(texpr) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(texpr)))
			n := xaeProperListLenLoop(texpr, 0)
			return alAnd(
				alOr(
					((n == 2) &&
						(alEqual(h, "list") ||
							alEqual(h, "vec") ||
							alEqual(h, "vector") ||
							alEqual(h, "pvec") ||
							alEqual(h, "!vec"))),
					func() any {
						return alOr(
							alAnd(
								(n == 3),
								func() any {
									return alAnd(
										(alEqual(h, "vec") || alEqual(h, "vector") || alEqual(h, "!vec")),
										func() any {
											return xaeT12LenIdxP(nth(2, texpr))
										},
									)
								},
							),
							func() any {
								return ((n == 3) && (alEqual(h, "map") || alEqual(h, "!map")))
							},
						)
					},
				),
				func() any {
					return ((!(alHas(tpset, h))) &&
						(xaeModLookupTypeArity(
							h,
							mapMerge(alVecGetOr(env, 12, map[any]any{}), xaeModAllTypesMap(env)),
							alAt(env, 5),
							alAt(env, 6),
						) == nil))
				},
			)
		}()))
}

// True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
// inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
// result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
// return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
func xaeT12ModCtrSpecP(texpr any, tpset any, env any) bool {
	return (alTruthy(xaeT12ModCtrP(texpr, tpset, env)) &&
		alTruthy(xaeT12ModSpecLeafP(alTail(texpr), tpset, env, 0)))
}

// Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it).
func xaeT12ModSpecLeafP(stk any, tpset any, env any, n int64) bool {
	if ((!pairp(stk)) || (n > 4096)) {
		return nil
	} else {
		u := xaeT12UnwrapOpt(alHead(stk))
		if (alTruthy(xaeT12RefineShapeP(u)) && alTruthy(xaeT12ModRefineBaseP(alHead(u), tpset, env))) {
			return true
		} else if alTruthy(xaeT15RecordFormP(u)) {
			return xaeT12ModSpecLeafP(xaeT12RecLeaves([]any{u}, alTail(stk)), tpset, env, alWrap((n + 1)))
		} else if alTruthy(xaeT12ModCtrP(u, tpset, env)) {
			return xaeT12ModSpecLeafP(append(alTail(u), alTail(stk)), tpset, env, alWrap((n + 1)))
		} else {
			return xaeT12ModSpecLeafP(alTail(stk), tpset, env, alWrap((n + 1)))
		}
	}
}

// True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
// (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
// compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
// `Unbound symbol: i64`.
func xaeT12CtrSpecP(texpr any, smap any, tpset any) bool {
	ks := xaeT12CtrElems(texpr, smap)
	return (pairp(ks) && alTruthy(xaeT12AnyRefineP(xaeT12SpecLeaves(ks, smap, nil), smap, tpset)))
}

// True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`).
func xaeT12AnyRefineP(us any, smap any, tpset any) bool {
	if (!pairp(us)) {
		return nil
	} else if alTruthy(xaeT12RefineP(alHead(us), smap, tpset)) {
		return true
	} else {
		return xaeT12AnyRefineP(alTail(us), smap, tpset)
	}
}

// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists.
func xaeT12WrapTypeP(texpr any) bool {
	return (pairp(texpr) &&
		alTruthy(xaeCaseProperP(texpr)) &&
		pairp(alTail(texpr)) &&
		(alTruthy(xaeT12OptTypeP(texpr)) || alTruthy(xaeT12ValuesTypeP(texpr))))
}

// `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope.
func xaeModRwWrapTypes(ts any, tpset any, env any, lex any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeModRwWrapTypes(
			alTail(ts),
			tpset,
			env,
			lex,
			alCons(xaeModRwTypeLex(alHead(ts), tpset, env, lex), acc),
		)
	}
}

// Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract.
func xaeT12FieldLex(sp any) any {
	if (symbolp(alHead(sp)) && (!(alHead(sp) == nil))) {
		return alPut(map[any]any{}, stringDowncase(alStr(alHead(sp))), true)
	} else {
		return map[any]any{}
	}
}

// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
// other spec tail stays verbatim for the field validator.
func xaeT12ModRwFieldTail(sp any, env any) any {
	tl := alTail(alTail(sp))
	if (pairp(tl) &&
		(alTail(tl) == nil) &&
		pairp(alHead(tl)) &&
		symbolp(alHead(sp)) &&
		(!(alHead(sp) == nil))) {
		return []any{xaeModRwExpr(alHead(tl), xaeT12FieldLex(sp), env)}
	} else {
		return tl
	}
}

// `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
// and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
// `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
// element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
// after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
// compiler's `xa-mtp-rtype`.
func xaeMtpRwRtype(texpr any, mlex any, env any, sc any) any {
	if (pairp(texpr) &&
		alTruthy(xaeCaseProperP(texpr)) &&
		alTruthy(xaeMtpHoleP(alHead(texpr))) &&
		alTruthy(xaeT12MtpNoHoleTailP(alTail(texpr)))) {
		return alCons(xaeMtpHole(alHead(texpr), mlex, env), xaeMtpRwHoleItems(alTail(texpr), mlex, env, sc, nil))
	} else if (alTruthy(xaeT12WrapTypeP(texpr)) && alTruthy(xaeT12MtpNoHoleTailP(alTail(texpr)))) {
		return alCons(alHead(texpr), xaeMtpRwWrapTypes(alTail(texpr), mlex, env, sc, nil))
	} else if (alTruthy(xaeT15RecordFormP(texpr)) &&
		alTruthy(xaeCaseProperP(texpr)) &&
		alTruthy(xaeT12MtpNoHoleTailP(alTail(texpr)))) {
		return alCons(alHead(texpr), xaeMtpRwRecItems(alTail(texpr), mlex, env, sc, nil))
	} else if (alTruthy(xaeT12ModCtrP(texpr, xaeModEnvTpset(env), env)) &&
		alTruthy(xaeT12MtpNoHoleTailP(alTail(texpr)))) {
		return alCons(xaeMtpRwType(alHead(texpr), mlex, env), xaeMtpRwWrapTypes(alTail(texpr), mlex, env, sc, nil))
	} else if (alTruthy(xaeT12RefineShapeP(texpr)) &&
		alTruthy(xaeT12ModRefineBaseP(alHead(texpr), xaeModEnvTpset(env), env))) {
		return alCons(xaeMtpRwType(alHead(texpr), mlex, env), alCons(alHead(alTail(texpr)), xaeMtpList(alTail(alTail(texpr)), xaeMtpBind(alHead(alTail(texpr)), sc), mlex, env)))
	} else {
		return xaeMtpRwType(texpr, mlex, env)
	}
}

// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
// `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
// scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
func xaeMtpRwHoleItems(items any, mlex any, env any, sc any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		a := alHead(items)
		return xaeMtpRwHoleItems(
			alTail(items),
			mlex,
			env,
			sc,
			alCons(func() any {
				if (pairp(a) &&
					alTruthy(xaeCaseProperP(a)) &&
					symbolp(alHead(a)) &&
					(!(alHead(a) == nil)) &&
					alTruthy(xaeT15KwSymP(alStr(alHead(a))))) {
					return alHead(xaeMtpRwRecItems([]any{a}, mlex, env, sc, nil))
				} else {
					return xaeMtpRwRtype(a, mlex, env, sc)
				}
			}(), acc),
		)
	}
}

// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
// under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
// template type. Mirrors the compiler's `xa-mtp-rec-items`.
func xaeMtpRwRecItems(items any, mlex any, env any, sc any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		a := alHead(items)
		n := func() any { if (pairp(a) && (!alTruthy(xaeMtpHoleP(a))) && alTruthy(xaeCaseProperP(a))) { return xaeProperListLenLoop(a, 0) }; return 0 }()
		return xaeMtpRwRecItems(
			alTail(items),
			mlex,
			env,
			sc,
			alCons(func() any {
				if (n == 2) {
					return []any{xaeMtpRwType(alHead(a), mlex, env), xaeMtpRwRtype(alHead(alTail(a)), mlex, env, sc)}
				} else if (n == 3) {
					return []any{
						xaeMtpRwType(alHead(a), mlex, env),
						xaeMtpRwType(alHead(alTail(a)), mlex, env),
						xaeMtpRwRtype(nth(2, a), mlex, env, sc),
					}
				} else {
					return xaeMtpRwType(a, mlex, env)
				}
			}(), acc),
		)
	}
}

// `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope.
func xaeMtpRwWrapTypes(ts any, mlex any, env any, sc any, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeMtpRwWrapTypes(
			alTail(ts),
			mlex,
			env,
			sc,
			alCons(xaeMtpRwRtype(alHead(ts), mlex, env, sc), acc),
		)
	}
}

// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
// rewriter reads as one hole.
func xaeT12MtpNoHoleTailP(xs any) bool {
	if (!pairp(xs)) {
		return true
	} else if alTruthy(xaeMtpHoleP(xs)) {
		return nil
	} else {
		return xaeT12MtpNoHoleTailP(alTail(xs))
	}
}

// Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
// every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
// check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
// singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
func xaeT12StaticProgram(forms any, smap any, privmap any) any {
	vmap := xaeT12CollectVars(forms, smap)
	tfs := xaeT12TypeForms(forms, nil)
	rset := xaeT12RecAliasSet(forms)
	cset := xaeT12CtrAliasSet(tfs, vmap, map[any]any{})
	rtab := mapMerge(mapMerge(xaeT12CollectRefAliases(forms, smap, map[any]any{}), rset), cset)
	bans := []any{rtab, xaeT12CtrRecSet(tfs, vmap, rset), mapMerge(cset, rset)}
	xaeT12ChkAliases(forms, vmap, bans, 0)
	xaeT12ChkAliases(forms, vmap, bans, 1)
	if (alLen(privmap) == 0) {
		_ = true
	} else {
		xaeT12ChkExported(forms, smap, privmap)
	}
	xaeT12HyProgram(forms, vmap, map[any]any{})
	xaeT12ScWalk(xaeT12ScPushDecls(forms, alCons(map[any]any{}, map[any]any{}), nil), vmap)
	xaeT12WalkList(
		forms,
		map[any]any{},
		xaeT12CollectNoms(forms, map[any]any{}, smap),
		smap,
		xaeT12CollectFsigs(forms, map[any]any{}),
	)
	return xaeT12sProgram(forms, smap)
}

