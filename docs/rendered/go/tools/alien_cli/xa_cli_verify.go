// [Alien pure view (go) | 181 fns, 0 structs | 24 effectful]
// effects: sys-exec=9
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

// Return the length of a proper list, or -1 if the list is dotted/improper.
func xacProperListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xacProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Test whether an AST node is a symbol beginning with '!' (capability annotation).
func xacBangSymP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 33))
		}()))
}

// Lowercase a symbol name and strip a leading '!' if present.
func xacUnbangStr(sym AlSym) string {
	s := stringDowncase(alStr(sym))
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		return alSub(s, 1, alLen(s))
	} else {
		return s
	}
}

// Test whether an AST node is the return-type arrow symbol '->'.
func xacArrowSymP(x any) bool {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), "->"))
}

// Check whether a lowercased capability name (including 'dyn') is recognized in function signatures.
func xacValidCapNameP(low string) bool {
	return (alEqual(low, "io") ||
		alEqual(low, "fs-ro") ||
		alEqual(low, "fs-rw") ||
		alEqual(low, "fs") ||
		alEqual(low, "net") ||
		alEqual(low, "exec") ||
		alEqual(low, "actors") ||
		alEqual(low, "jit") ||
		alEqual(low, "try") ||
		alEqual(low, "dyn"))
}

// Check whether an AST node is a valid '!cap' capability symbol.
func xacValidCapSymP(x any) bool {
	return (alTruthy(xacBangSymP(x)) && alTruthy(xacValidCapNameP(xacUnbangStr(x))))
}

// Check whether an AST node is a non-empty proper list of valid '!cap' capability symbols.
func xacValidCapListP(xs any) bool {
	if ((xs == nil) || (!pairp(xs))) {
		return nil
	} else if (alTail(xs) == nil) {
		return xacValidCapSymP(alHead(xs))
	} else {
		return (alTruthy(xacValidCapSymP(alHead(xs))) && alTruthy(xacValidCapListP(alTail(xs))))
	}
}

// Test whether an AST node is a valid capability annotation (single '!cap' or list of them).
func xacCapFormP(x any) bool {
	return (alTruthy(xacValidCapSymP(x)) || alTruthy(xacValidCapListP(x)))
}

// Skip an optional leading capability annotation before a function's contract/body forms.
func xacSkipCapSpec(forms any) any {
	if (pairp(forms) && alTruthy(xacCapFormP(alHead(forms))) && pairp(alTail(forms))) {
		return alTail(forms)
	} else {
		return forms
	}
}

// Check whether a symbol names a built-in primitive or container type in contract/refinement scanning.
func xacKnownPrimTypeP(sym any) bool {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := xacUnbangStr(sym)
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "integer") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "slice") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alEqual(s, "pid") ||
			alEqual(s, "any") ||
			alEqual(s, "val") ||
			alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "fn") ||
			alEqual(s, "function") ||
			alEqual(s, "values") ||
			alEqual(s, "struct") ||
			alEqual(s, "future"))
	}
}

// Count the number of type parameters declared on a struct or ADT header form.
func xacTparamCnt(hdr any) int64 {
	if symbolp(hdr) {
		return 0
	} else if (pairp(hdr) && symbolp(alHead(hdr)) && pairp(alTail(hdr))) {
		n := xacProperListLenLoop(alTail(hdr), 0)
		if (n > 0) {
			return n
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Extract the lowercased type name from a struct/data header symbol or parameterized list.
func xacTypeHdrName(hdr any) any {
	if symbolp(hdr) {
		return stringDowncase(alStr(hdr))
	} else if (pairp(hdr) && symbolp(alHead(hdr))) {
		return stringDowncase(alStr(alHead(hdr)))
	} else {
		return nil
	}
}

// Find the index of the final '/' byte in a string, scanning forward.
func xacLastSlashIdx(s string, i int64, last int64) int64 {
	if (i >= alLen(s)) {
		return last
	} else {
		return xacLastSlashIdx(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Parse optional :as alias and :only symbol-list clauses from an (import ...) form.
func xacParseImpAliasOnly(opts any, alias any, onlys []any, hasOnly bool) []any {
	if (opts == nil) {
		return []any{alias, onlys, hasOnly}
	} else if (!pairp(opts)) {
		return []any{alias, onlys, hasOnly}
	} else {
		kw := alHead(opts)
		if (symbolp(kw) && pairp(alTail(opts))) {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				al := func() any { if symbolp(alHead(alTail(opts))) { return stringDowncase(alStr(alHead(alTail(opts)))) }; return alias }()
				return xacParseImpAliasOnly(alTail(alTail(opts)), al, onlys, hasOnly)
			} else if alEqual(ks, ":only") {
				ol := func() any { if (xacProperListLenLoop(alHead(alTail(opts)), 0) >= 0) { return alHead(alTail(opts)) }; return onlys }()
				return xacParseImpAliasOnly(alTail(alTail(opts)), alias, ol, true)
			} else {
				return []any{alias, onlys, hasOnly}
			}
		} else {
			return []any{alias, onlys, hasOnly}
		}
	}
}

// Bind imported module type arities into the active type map under qualified and/or unqualified names.
func xacBindImportedTkeys(keys XacStrlist, tm string, pfx any, unqual bool, tmap XacStrintmap) XacStrintmap {
	if (keys == nil) {
		return tmap
	} else {
		k := alHead(keys)
		ar := alGet(tmap, alCat(tm, "/", k))
		if (ar == nil) {
			return xacBindImportedTkeys(alTail(keys), tm, pfx, unqual, tmap)
		} else {
			t1 := func() any { if (!(pfx == nil)) { return alPut(tmap, alCat(pfx, "/", k), ar) }; return tmap }()
			t2 := func() any { if alTruthy(unqual) { return alPut(t1, k, ar) }; return t1 }()
			return xacBindImportedTkeys(alTail(keys), tm, pfx, unqual, t2)
		}
	}
}

// Collect lowercased string names from a list of symbol AST nodes.
func xacSymNamesLoop(xs []any, acc XacStrlist) XacStrlist {
	if (xs == nil) {
		return reverse(acc)
	} else if symbolp(alHead(xs)) {
		return xacSymNamesLoop(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	} else {
		return xacSymNamesLoop(alTail(xs), acc)
	}
}

// Apply an (import ...) form's exported type declarations into the current scope's type map.
func xacApplyImpTypes(f struct{ Head any; Tail any }, curMod any, tmap XacStrintmap, mexps XacOpts, mtyps XacModtypemap) XacStrintmap {
	if (!(pairp(f.Tail) && symbolp(alHead(alTail(f))))) {
		return tmap
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		parsed := xacParseImpAliasOnly(alTail(alTail(f)), nil, nil, nil)
		al := alAt(parsed, 0)
		onlys := alAt(parsed, 1)
		hason := alAt(parsed, 2)
		allkeys := func() any {
			mt := alGet(mtyps, tm)
			if (mt == nil) {
				return nil
			} else {
				return mapKeys(mt)
			}
		}()
		keys := func() any { if alTruthy(hason) { return xacSymNamesLoop(onlys, nil) }; return allkeys }()
		pfx := func() any { if (al == nil) { return tm }; return al }()
		t1 := xacBindImportedTkeys(allkeys, tm, pfx, nil, tmap)
		if (al == nil) {
			return xacBindImportedTkeys(keys, tm, nil, true, t1)
		} else {
			return t1
		}
	}
}

// Apply top-level (import ...) type bindings to build the effective type map for a scope.
func xacResolveImpTmapLoop(forms []any, curMod any, tmap XacStrintmap, mexps XacOpts, mtyps XacModtypemap) XacStrintmap {
	if (forms == nil) {
		return tmap
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				mt := alGet(mtyps, mname)
				modT := func() any { if (mt == nil) { return tmap }; return xacBindImportedTkeys(mapKeys(mt), mname, nil, true, tmap) }()
				_sub := xacResolveImpTmapLoop(alTail(alTail(f)), mname, modT, mexps, mtyps)
				return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps)
			} else if alEqual(hn, "import") {
				return xacResolveImpTmapLoop(
					rem,
					curMod,
					xacApplyImpTypes(f, curMod, tmap, mexps, mtyps),
					mexps,
					mtyps,
				)
			} else {
				return xacResolveImpTmapLoop(rem, curMod, tmap, mexps, mtyps)
			}
		}
	}
}

// Check whether every element of a list is a well-formed Alien type expression under tmap.
func xacTypeExprListP(xs any, tmap XacStrintmap) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xacTypeExprP(alHead(xs), tmap))) {
		return xacTypeExprListP(alTail(xs), tmap)
	} else {
		return nil
	}
}

// Check closed-union members, where the nullable `nil` member is legal beside ordinary type expressions.
func xacUnionMemberListP(xs any, tmap XacStrintmap) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && ((alHead(xs) == nil) || alTruthy(xacTypeExprP(alHead(xs), tmap)))) {
		return xacUnionMemberListP(alTail(xs), tmap)
	} else {
		return nil
	}
}

// Recognize a well-formed closed union so `(list (or i64 str))` is read as a type, never as a refinement predicate.
func xacOrTypeExprP(p0 any, tmap XacStrintmap) bool {
	return (pairp(p0) &&
		symbolp(alHead(p0)) &&
		(!(alHead(p0) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(p0))), "or") &&
		alTruthy(xacTypeExprP(p0, tmap)))
}

// Check whether an AST node is a syntactically valid `!cap` or `!e` effect symbol inside a 3-arg `fn` type.
func xacFnEffSymP(x any, allowPure bool) bool {
	if (!symbolp(x)) {
		return nil
	} else {
		raw := alStr(x)
		return ((alLen(raw) > 1) &&
			(alAt(raw, 0) == 33) &&
			(bytesFindByte(raw, 0, 47) < 0) &&
			alTruthy(func() any {
				low := stringDowncase(alSub(raw, 1, alLen(raw)))
				return alAnd(
					alOr(allowPure, func() any { return (!(alEqual(low, "pure"))) }),
					func() any {
						return alOr(
							alEqual(low, "pure"),
							func() any {
								return alOr(
									xacValidCapNameP(low),
									func() any {
										return (!(alEqual(low, "vec") ||
											alEqual(low, "map") ||
											alEqual(low, "i64-vec") ||
											alEqual(low, "f64-vec") ||
											alEqual(low, "f32-vec") ||
											alEqual(low, "i32-vec") ||
											alEqual(low, "u8-vec")))
									},
								)
							},
						)
					},
				)
			}()))
	}
}

// Check whether a non-empty proper list contains only valid `!cap`/`!e` effect symbols (excluding `!pure`).
func xacFnEffListP(xs any) bool {
	if ((xs == nil) || (!pairp(xs))) {
		return nil
	} else if (alTail(xs) == nil) {
		return xacFnEffSymP(alHead(xs), nil)
	} else {
		return (alTruthy(xacFnEffSymP(alHead(xs), nil)) && alTruthy(xacFnEffListP(alTail(xs))))
	}
}

// Check whether the 3rd argument of `(fn (A ...) R eff)` is a valid effect annotation (`()`, `!pure`, `!cap`/`!e`, or list).
func xacFnEffSyntaxP(eff any) bool {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		return xacFnEffSymP(eff, true)
	} else if pairp(eff) {
		return xacFnEffListP(eff)
	} else {
		return nil
	}
}

// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
func xacVecLenMax() int64 {
	return 1048576
}

// Check whether an AST node is a usable length index of `(vec T N)` / `(f64-vec N)`: an integer in `0..1048576`.
func xacVecLenOkP(x any) bool {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= xacVecLenMax()))
}

// Recognize the five unboxed typed-array heads that accept a length index, e.g. `(f64-vec 4)`.
func xacTypedVecHeadP(s string) bool {
	return (alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Check whether every argument of a user-declared parameterized type parses, allowing effect arguments
// (`(Router !io)`, `(Router !pure)`, `(Router !e)`, `(Handler ())`, `(Handler (!io !fs))`) where bound.
func xacTargListP(xs any, tmap XacStrintmap) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) &&
		(alTruthy(xacFnEffSyntaxP(alHead(xs))) || alTruthy(xacTypeExprP(alHead(xs), tmap)))) {
		return xacTargListP(alTail(xs), tmap)
	} else {
		return nil
	}
}

// Validate whether an AST form is a recognized primitive, compound, or declared user type expression.
func xacTypeExprP(expr any, tmap XacStrintmap) bool {
	if symbolp(expr) {
		ls := stringDowncase(alStr(expr))
		return (alTruthy(xacKnownPrimTypeP(expr)) || (alMapGetOr(tmap, ls, -1) == 0))
	} else if (pairp(expr) &&
		(xacProperListLenLoop(expr, 0) >= 0) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alEq(alHead(expr), true)))) {
		hd := alHead(expr)
		args := alTail(expr)
		hs := stringDowncase(alStr(hd))
		s := xacUnbangStr(hd)
		n := xacProperListLenLoop(args, 0)
		if alEqual(s, "vec") {
			return (((n == 1) || ((n == 2) && alTruthy(xacVecLenOkP(alHead(alTail(args)))))) &&
				alTruthy(xacTypeExprP(alHead(args), tmap)))
		} else if alTruthy(xacTypedVecHeadP(s)) {
			return ((n == 1) && alTruthy(xacVecLenOkP(alHead(args))))
		} else if (alEqual(hs, "list") || alEqual(hs, "pvec") || alEqual(hs, "?") || alEqual(hs, "future")) {
			return ((n == 1) && alTruthy(xacTypeExprP(alHead(args), tmap)))
		} else if (alEqual(hs, "pair") || alEqual(s, "map")) {
			return ((n == 2) && alTruthy(xacTypeExprListP(args, tmap)))
		} else if alEqual(hs, "pid") {
			return ((n == 1) && alTruthy(xacTypeExprP(alHead(args), tmap)))
		} else if alEqual(hs, "or") {
			return ((n >= 2) && alTruthy(xacUnionMemberListP(args, tmap)))
		} else if alEqual(hs, "values") {
			return xacTypeExprListP(args, tmap)
		} else if alEqual(hs, "tuple") {
			return ((n >= 1) && alTruthy(xacTypeExprListP(args, tmap)))
		} else if alEqual(hs, "struct") {
			return ((n == 1) && alTruthy(xacTypeExprP(alHead(args), tmap)))
		} else if (alEqual(hs, "fn") || alEqual(hs, "function")) {
			return (((n == 2) || ((n == 3) && alTruthy(xacFnEffSyntaxP(nth(2, args))))) &&
				(xacProperListLenLoop(alHead(args), 0) >= 0) &&
				alTruthy(xacTypeExprListP(alHead(args), tmap)) &&
				alTruthy(xacTypeExprP(alHead(alTail(args)), tmap)))
		} else {
			nt := alMapGetOr(tmap, hs, 0)
			return ((nt > 0) && (n == nt) && alTruthy(xacTargListP(args, tmap)))
		}
	} else {
		return nil
	}
}

// Explicit-stack mirror of the compiler's xa-ret-mentions-result-loop: true when an unquoted `result`
// symbol occurs anywhere in a form, call heads included (skips quote and __xa_vec_lit subforms).
func xacRetMentionsResultLoop(stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			if alEqual(stringDowncase(alStr(e)), "result") {
				return true
			} else {
				return xacRetMentionsResultLoop(rem)
			}
		} else if pairp(e) {
			hd := alHead(e)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xacRetMentionsResultLoop(rem)
			} else {
				return xacRetMentionsResultLoop(alCons(alHead(e), alCons(alTail(e), rem)))
			}
		} else {
			return xacRetMentionsResultLoop(rem)
		}
	}
}

// Mirror of the compiler's xa-ret-pred-head-p: does a return spec's second item start with a refinement predicate?
func xacRetPredHeadP(p0 any) bool {
	return (pairp(p0) &&
		symbolp(alHead(p0)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(alHead(p0)))
			return (alEqual(s, "=") ||
				alEqual(s, "<") ||
				alEqual(s, ">") ||
				alEqual(s, "<=") ||
				alEqual(s, ">=") ||
				alEqual(s, "fx=") ||
				alEqual(s, "fx<") ||
				alEqual(s, "fx>") ||
				alEqual(s, "fx<=") ||
				alEqual(s, "fx>=") ||
				alEqual(s, "f64=") ||
				alEqual(s, "f64<") ||
				alEqual(s, "f64>") ||
				alEqual(s, "and") ||
				alEqual(s, "or") ||
				alEqual(s, "not") ||
				alEqual(s, "eq") ||
				alEqual(s, "equal") ||
				alEqual(s, "null") ||
				alEqual(s, "pairp") ||
				alEqual(s, "vecp") ||
				alEqual(s, "pvecp") ||
				alEqual(s, "mapp") ||
				alEqual(s, "numberp") ||
				alEqual(s, "stringp") ||
				alEqual(s, "symbolp") ||
				alEqual(s, "futurep"))
		}()))
}

// Mirror the compiler's return splitter (xa-split-ret-refinement-tp): is a 2-element return spec `(T0 P0)` a
// refinement (runtime ensures P0)? Keeps the anti-skip contract count >= the contracts the compiler emits.
func xacRetHasRefinementP(rawret any, tmap XacStrintmap, resIsTp bool) bool {
	if (pairp(rawret) && (xacProperListLenLoop(rawret, 0) == 2)) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		ment := alAnd((!alTruthy(resIsTp)), func() any { return xacRetMentionsResultLoop([]any{p0}) })
		if (!pairp(p0)) {
			return nil
		} else if (!symbolp(t0)) {
			return true
		} else {
			ts := stringDowncase(alStr(t0))
			ar := alMapGetOr(tmap, ts, -1)
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple")) {
				return nil
			} else if (alEqual(ts, "or") || alEqual(ts, "pid")) {
				return (!(alTruthy(xacTypeExprP(rawret, tmap))))
			} else if (ar > 0) {
				return ment
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "future")) {
				return (alTruthy(ment) || (alTruthy(xacRetPredHeadP(p0)) && (!(alTruthy(xacOrTypeExprP(p0, tmap))))))
			} else {
				return true
			}
		}
	} else {
		panic("non-exhaustive")
	}
}

// Return true when a function header's type-parameter list declares a parameter named `result` (case-insensitive).
func xacHdrResultTparamP(hdr any) bool {
	return (pairp(hdr) && alTruthy(xacSymListHasResultP(alTail(hdr))))
}

// Scan a (possibly improper) list for a symbol spelled `result` in any letter case, looking inside Wave-T9C
// `(a Trait ...)` constraint entries so a constrained type parameter named `result` is still seen.
func xacSymListHasResultP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) && alEqual(stringDowncase(alStr(alHead(xs))), "result")) {
		return true
	} else if (pairp(alHead(xs)) &&
		symbolp(alHead(alHead(xs))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(xs)))), "result")) {
		return true
	} else {
		return xacSymListHasResultP(alTail(xs))
	}
}

// Accept a plain `name` or polymorphic `(name tp ...)` function header (the compiler emits contracts for both).
func xacDefHeaderP(hdr any) bool {
	return (symbolp(hdr) || (pairp(hdr) && symbolp(alHead(hdr))))
}

// Scan leading requires/ensures/decreases contract clauses to check if any non-empty ensures clause is present.
func xacSplitContractsHasEnsP(forms any, hasEns bool) bool {
	if (pairp(forms) && pairp(alTail(forms)) && pairp(alHead(forms)) && symbolp(alHead(alHead(forms)))) {
		hd := stringDowncase(alStr(alHead(alHead(forms))))
		if alEqual(hd, "ensures") {
			return xacSplitContractsHasEnsP(
				alTail(forms),
				alOr(hasEns, func() any { return pairp(alTail(alHead(forms))) }),
			)
		} else if (alEqual(hd, "requires") || alEqual(hd, "decreases")) {
			return xacSplitContractsHasEnsP(alTail(forms), hasEns)
		} else {
			return hasEns
		}
	} else {
		return hasEns
	}
}

// Determine whether a top-level function definition (plain or polymorphic header) declares a return refinement or ensures postcondition.
func xacDefunHasEnsuresWith(f any, tmap XacStrintmap) bool {
	if (pairp(f) &&
		(alEq(alHead(f), alSym("defun")) ||
			alEq(alHead(f), alSym("defun-local")) ||
			alEq(alHead(f), alSym("def")) ||
			alEq(alHead(f), alSym("def-"))) &&
		(xacProperListLenLoop(f, 0) >= 4) &&
		alTruthy(xacDefHeaderP(alHead(alTail(f))))) {
		after := alTail(alTail(alTail(f)))
		resTp := xacHdrResultTparamP(alHead(alTail(f)))
		if (pairp(after) && alTruthy(xacArrowSymP(alHead(after)))) {
			if (xacProperListLenLoop(after, 0) >= 3) {
				rawret := alHead(alTail(after))
				if alTruthy(xacRetHasRefinementP(rawret, tmap, resTp)) {
					return true
				} else {
					return xacSplitContractsHasEnsP(xacSkipCapSpec(alTail(alTail(after))), nil)
				}
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xacSplitContractsHasEnsP(xacSkipCapSpec(after), nil)
		}
	} else {
		panic("non-exhaustive")
	}
}

// Test whether a top-level form is a Wave-T9C `(impl (Trait Type) (def m ...) ...)` declaration whose method
// clauses hold ordinary def bodies the contract and spec scanners must still see.
func xacIsImplFormP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(stringDowncase(alStr(alHead(f))), "impl") &&
		pairp(alTail(f)) &&
		pairp(alHead(alTail(f))))
}

// Ignore symbol and grouped effect arguments when counting value type targets in an impl application.
// local
func xacImplHasTypeTargetP(args any) bool {
	return (pairp(args) &&
		alTruthy(func() any {
			if ((alHead(args) == nil) ||
				alTruthy(xacFnEffSymP(alHead(args), true)) ||
				(pairp(alHead(args)) && alTruthy(xacFnEffListP(alHead(args))))) {
				return xacImplHasTypeTargetP(alTail(args))
			} else {
				return true
			}
		}()))
}

// Require a value target in a proper trait application, ignoring its trailing effects.
func xacImplConstrainedP(f any) bool {
	return (alTruthy(xacIsImplFormP(f)) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		alTruthy(func() any {
			y := alHead(alTail(alTail(f)))
			return alAnd(
				pairp(y),
				func() any {
					return alAnd(
						symbolp(alHead(y)),
						func() any {
							return alAnd(
								(!(alHead(y) == nil)),
								func() any {
									return alAnd(
										(xacProperListLenLoop(y, 0) >= 2),
										func() any {
											return alAnd(
												xacImplHasTypeTargetP(alTail(y)),
												func() any {
													return func() any {
														h := stringDowncase(alStr(alHead(y)))
														return (!(alEqual(h, "def") ||
															alEqual(h, "defun") ||
															alEqual(h, "def-") ||
															alEqual(h, "defun-local") ||
															((alLen(h) > 0) && (alAt(h, 0) == 58))))
													}()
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
		}()))
}

// Method clauses of an impl declaration (its def forms), skipping a Wave-T11 leading constraint list, or nil
// for any other form.
func xacImplClauses(f any) any {
	if (!alTruthy(xacIsImplFormP(f))) {
		return nil
	} else if alTruthy(xacImplConstrainedP(f)) {
		if pairp(alTail(alTail(f))) {
			return alTail(alTail(alTail(f)))
		} else {
			return nil
		}
	} else {
		return alTail(alTail(f))
	}
}

// Test whether a form introduces a trait default method: the `def` and `defun` heads a `(trait ...)` body may
// use. The private `def-` and `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in
// `src/xa_comp_traits.aln` is the compiler's own answer), so a trait entry written with one is never scanned
// here as a default method the compiler then rejects.
func xacDefClauseP(m any) bool {
	return (pairp(m) &&
		symbolp(alHead(m)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(m)))
			return (alEqual(h, "def") || alEqual(h, "defun"))
		}()))
}

// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
func xacSuperKwP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Test whether a top-level form is a `(trait (Ord a) ...)` declaration, whose Wave-T11 body may carry default
// `(def ...)` methods the contract and spec scanners must still see.
func xacIsTraitFormP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(stringDowncase(alStr(alHead(f))), "trait") &&
		pairp(alTail(f)))
}

// Collect the default `(def ...)` methods of a trait body, skipping bare method signatures and every
// `:super <spec>` pair.
func xacTraitDefsLoop(ms any, acc any) any {
	if (!pairp(ms)) {
		return reverse(acc)
	} else if alTruthy(xacSuperKwP(alHead(ms))) {
		return xacTraitDefsLoop(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			acc,
		)
	} else if alTruthy(xacDefClauseP(alHead(ms))) {
		return xacTraitDefsLoop(alTail(ms), alCons(alHead(ms), acc))
	} else {
		return xacTraitDefsLoop(alTail(ms), acc)
	}
}

// Default method clauses of a trait declaration, or nil for any other form.
func xacTraitClauses(f any) any {
	if alTruthy(xacIsTraitFormP(f)) {
		return xacTraitDefsLoop(alTail(alTail(f)), nil)
	} else {
		return nil
	}
}

// Count functions with ensures/refinement contracts across top-level and module forms to guard against silent proof skipping.
func xacCountContractsLoop(forms []any, acc int64, curMod any, baseTmap XacStrintmap, tmap XacStrintmap, mexps XacOpts, mtyps XacModtypemap, ra XacStrset) int64 {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			pairp(alTail(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			mt := alGet(mtyps, mname)
			modT := func() any { if (mt == nil) { return baseTmap }; return xacBindImportedTkeys(mapKeys(mt), mname, nil, true, baseTmap) }()
			subCnt := xacCountContractsLoop(alTail(alTail(f)), 0, mname, modT, modT, mexps, mtyps, ra)
			return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra)
		} else if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			nt := xacApplyImpTypes(f, curMod, tmap, mexps, mtyps)
			return xacCountContractsLoop(rem, acc, curMod, baseTmap, nt, mexps, mtyps, ra)
		} else if alTruthy(xacIsImplFormP(f)) {
			subCnt := xacCountContractsLoop(xacImplClauses(f), 0, curMod, baseTmap, tmap, mexps, mtyps, ra)
			return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra)
		} else if alTruthy(xacIsTraitFormP(f)) {
			subCnt := xacCountContractsLoop(xacTraitClauses(f), 0, curMod, baseTmap, tmap, mexps, mtyps, ra)
			return xacCountContractsLoop(rem, (acc + subCnt), curMod, baseTmap, tmap, mexps, mtyps, ra)
		} else {
			return xacCountContractsLoop(
				rem,
				func() any { if (alTruthy(xacDefunHasEnsuresWith(f, tmap)) || alTruthy(xacDefAliasRefinedP(f, ra, nil))) { return (acc + 1) }; return acc }(),
				curMod,
				baseTmap,
				tmap,
				mexps,
				mtyps,
				ra,
			)
		}
	}
}

// Collect all declared struct/data/type-alias arities and per-module type sets across a parsed program.
func xacCollectModTdeclsState(forms []any, curMod any, tmap XacStrintmap, mtyps XacModtypemap) struct{ Head XacStrintmap; Tail XacModtypemap } {
	if (forms == nil) {
		return struct{ Head XacStrintmap; Tail XacModtypemap }{Head: tmap, Tail: mtyps}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xacCollectModTdeclsState(rem, curMod, tmap, mtyps)
		} else {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				sub := xacCollectModTdeclsState(alTail(alTail(f)), mname, tmap, mtyps)
				return xacCollectModTdeclsState(rem, curMod, alHead(sub), alTail(sub))
			} else if ((alEqual(hn, "struct") ||
					alEqual(hn, "defstruct") ||
					alEqual(hn, "data") ||
					alEqual(hn, "type")) &&
				pairp(alTail(f))) {
				nm := xacTypeHdrName(alHead(alTail(f)))
				if (nm == nil) {
					return xacCollectModTdeclsState(rem, curMod, tmap, mtyps)
				} else {
					ar := xacTparamCnt(alHead(alTail(f)))
					t1 := func() any { if (curMod == nil) { return alPut(tmap, nm, ar) }; return alPut(tmap, alCat(curMod, "/", nm), ar) }()
					mt1 := func() any { if (curMod == nil) { return mtyps }; return alPut(mtyps, curMod, alPut(alMapGetOr(mtyps, curMod, map[any]any{}), nm, true)) }()
					return xacCollectModTdeclsState(rem, curMod, t1, mt1)
				}
			} else {
				return xacCollectModTdeclsState(rem, curMod, tmap, mtyps)
			}
		}
	}
}

// Parse a source file and count its declared postcondition contracts for --verify completeness checking.
// !caps: !fs-ro
func xacCountContractsFile(path string) XacResult[any] {
	return xacLetOkWith(
		e(alCons(nil, alCat("parse error in ", path, ": ", e))),
		forms(xacParseLisp(readFile(path)))(),
		func() any {
			st := xacCollectModTdeclsState(forms, nil, map[any]any{}, map[any]any{})
			baseT := alHead(st)
			mtyps := alTail(st)
			return alCons(true, xacCountContractsLoop(
				forms,
				0,
				nil,
				baseT,
				baseT,
				map[any]any{},
				mtyps,
				xacRefinedAliasNames(forms),
			))
		}(),
	)
}

// Check whether any parameter binding in a function signature carries a refinement predicate.
func xacParamsHaveRefinementP(params any) bool {
	if (!pairp(params)) {
		return nil
	} else {
		p := alHead(params)
		if (pairp(p) && (xacProperListLenLoop(p, 0) >= 3)) {
			return true
		} else {
			return xacParamsHaveRefinementP(alTail(params))
		}
	}
}

// Scan leading contract clauses to check if any requires, ensures, or decreases specification is present.
func xacSplitContractsHasAnyP(forms any, hasC bool) bool {
	if (pairp(forms) && pairp(alTail(forms)) && pairp(alHead(forms)) && symbolp(alHead(alHead(forms)))) {
		hd := stringDowncase(alStr(alHead(alHead(forms))))
		if (alEqual(hd, "ensures") || alEqual(hd, "requires") || alEqual(hd, "decreases")) {
			return xacSplitContractsHasAnyP(
				alTail(forms),
				alOr(hasC, func() any { return pairp(alTail(alHead(forms))) }),
			)
		} else {
			return hasC
		}
	} else {
		return hasC
	}
}

// Determine whether a function definition (plain or polymorphic header) carries any parameter/return refinement or contract clause.
func xacDefunHasAnyContractWith(f any, tmap XacStrintmap) bool {
	if (pairp(f) &&
		(alEq(alHead(f), alSym("defun")) ||
			alEq(alHead(f), alSym("defun-local")) ||
			alEq(alHead(f), alSym("def")) ||
			alEq(alHead(f), alSym("def-"))) &&
		(xacProperListLenLoop(f, 0) >= 4) &&
		alTruthy(xacDefHeaderP(alHead(alTail(f))))) {
		params := nth(2, f)
		after := alTail(alTail(alTail(f)))
		resTp := xacHdrResultTparamP(alHead(alTail(f)))
		if alTruthy(xacParamsHaveRefinementP(params)) {
			return true
		} else if (pairp(after) && alTruthy(xacArrowSymP(alHead(after)))) {
			if (xacProperListLenLoop(after, 0) >= 3) {
				rawret := alHead(alTail(after))
				if alTruthy(xacRetHasRefinementP(rawret, tmap, resTp)) {
					return true
				} else {
					return xacSplitContractsHasAnyP(xacSkipCapSpec(alTail(alTail(after))), nil)
				}
			} else {
				panic("non-exhaustive")
			}
		} else {
			return xacSplitContractsHasAnyP(xacSkipCapSpec(after), nil)
		}
	} else {
		panic("non-exhaustive")
	}
}

// Test whether an AST form is a proof law declaration (law, bidi-law, or verify-theorem).
func xacIsLawFormP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		(alEq(alHead(f), alSym("law")) ||
			alEq(alHead(f), alSym("bidi-law")) ||
			alEq(alHead(f), alSym("verify-theorem"))))
}

// Validate that a law declaration's bound variable list consists of distinct non-boolean symbols.
func xacLawBindersValidP(vars any, seen XacSymset) bool {
	if (vars == nil) {
		return true
	} else {
		return (pairp(vars) &&
			alTruthy(func() any {
				v := alHead(vars)
				return alAnd(
					symbolp(v),
					func() any {
						return alAnd(
							(!(v == nil)),
							func() any {
								return alAnd(
									(!(alEq(v, true))),
									func() any {
										return alAnd(
											(!(alHas(seen, v))),
											func() any {
												return xacLawBindersValidP(alTail(vars), alPut(seen, v, true))
											},
										)
									},
								)
							},
						)
					},
				)
			}()))
	}
}

// Validate the 5-element shape, name, and distinct binder list of a law/bidi-law/verify-theorem form.
func xacLawFormValidP(f any) bool {
	return ((xacProperListLenLoop(f, 0) == 5) &&
		symbolp(alHead(alTail(f))) &&
		(!(alHead(alTail(f)) == nil)) &&
		(!(alEq(alHead(alTail(f)), true))) &&
		alTruthy(xacLawBindersValidP(nth(2, f), map[any]any{})))
}

// Only verification treats top-level laws as proof declarations. Keep the
// original source for the extractor, optimizer and source fingerprint.
func xacVerifyProjectForms(forms []any, acc []any, laws int64, seen XacSymset) XacResult[any] {
	if (forms == nil) {
		return alCons(true, alCons(reverse(acc), laws))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if alTruthy(xacIsLawFormP(f)) {
			if (!alTruthy(xacLawFormValidP(f))) {
				return alCons(nil, alCat("Malformed ", alStr(alHead(f)), ": expected (name (vars...) lhs rhs) with valid, distinct variables"))
			} else if alHas(seen, alHead(alTail(f))) {
				return alCons(nil, alCat("Duplicate law name '", alStr(alHead(alTail(f))), "'"))
			} else {
				return xacVerifyProjectForms(rem, acc, alWrap((laws + 1)), alPut(seen, alHead(alTail(f)), true))
			}
		} else if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			(xacProperListLenLoop(f, 0) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			return xacLetOk(
				(projected(xacVerifyProjectForms(alTail(alTail(f)), nil, 0, map[any]any{})))(),
				xacVerifyProjectForms(
					rem,
					alCons(alCons(alHead(f), alCons(alHead(alTail(f)), alHead(projected))), acc),
					alWrap((laws + alTail(projected))),
					seen,
				),
			)
		} else {
			return xacVerifyProjectForms(rem, alCons(f, acc), laws, seen)
		}
	}
}

// Lowercased base name of a symbol after its last '/' module qualifier.
func xacSymBaseName(s any) string {
	low := stringDowncase(alStr(s))
	i := xacLastSlashIdx(low, 0, -1)
	if (i < 0) {
		return low
	} else {
		return alSub(low, alWrap((i + 1)), alLen(low))
	}
}

// Push every element of a vector literal onto an explicit scan stack.
func xacPushVecElems(v any, i int64, stk []any) []any {
	if (i < 0) {
		return stk
	} else {
		return xacPushVecElems(v, alWrap((i - 1)), alCons(alAt(v, i), stk))
	}
}

// Add the base name of every symbol occurring in a form (quoted data included, conservatively) to a set.
func xacPruneScanSyms(stk []any, acc XacStrset) XacStrset {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			return xacPruneScanSyms(rem, alPut(acc, xacSymBaseName(e), true))
		} else if pairp(e) {
			return xacPruneScanSyms(alCons(alHead(e), alCons(alTail(e), rem)), acc)
		} else if vecp(e) {
			return xacPruneScanSyms(xacPushVecElems(e, alWrap((alLen(e) - 1)), rem), acc)
		} else {
			return xacPruneScanSyms(rem, acc)
		}
	}
}

// Base name of a def/def-/defun/defun-local form's (plain or polymorphic) header, or nil for other forms.
func xacPruneDefName(f any) any {
	if (pairp(f) &&
		(alEq(alHead(f), alSym("def")) ||
			alEq(alHead(f), alSym("def-")) ||
			alEq(alHead(f), alSym("defun")) ||
			alEq(alHead(f), alSym("defun-local"))) &&
		(xacProperListLenLoop(f, 0) >= 4)) {
		hdr := alHead(alTail(f))
		if symbolp(hdr) {
			return xacSymBaseName(hdr)
		} else if (pairp(hdr) && symbolp(alHead(hdr))) {
			return xacSymBaseName(alHead(hdr))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Conservative test: could a def carry any contract (parameter refinement, return refinement, or a
// requires/ensures/decreases clause)? Such defs are never pruned. The return check deliberately consults no user
// type map: the compiler's splitter treats a `(type ...)` alias head, or a type its scope cannot see, as a
// refinement head, so only builtin heads like `(? (list i64))` or `(tuple ...)` are ever judged contract-free.
func xacPruneMaybeContractP(f any) bool {
	after := alTail(alTail(alTail(f)))
	resTp := xacHdrResultTparamP(alHead(alTail(f)))
	return (alTruthy(xacParamsHaveRefinementP(nth(2, f))) ||
		(pairp(after) &&
			alTruthy(xacArrowSymP(alHead(after))) &&
			pairp(alTail(after)) &&
			alTruthy(xacRetHasRefinementP(alHead(alTail(after)), map[any]any{}, resTp))) ||
		alTruthy(xacSplitContractsHasAnyP(
			xacSkipCapSpec(func() any { if (pairp(after) && alTruthy(xacArrowSymP(alHead(after))) && pairp(alTail(after))) { return alTail(alTail(after)) }; return after }()),
			nil,
		)))
}

// Is a module-body form a prunable candidate (a contract-free def)?
func xacPruneCandidateP(f any) bool {
	return ((!(xacPruneDefName(f) == nil)) && (!alTruthy(xacPruneMaybeContractP(f))))
}

// Gather every def form of a program: top level, module bodies, and impl and trait method clauses.
func xacPruneAllDefs(forms any, acc []any) []any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(xacPruneDefName(f) == nil)) {
			return xacPruneAllDefs(rem, alCons(f, acc))
		} else if (pairp(f) && alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xacPruneAllDefs(rem, xacPruneAllDefs(alTail(alTail(f)), acc))
		} else if alTruthy(xacIsImplFormP(f)) {
			return xacPruneAllDefs(rem, xacPruneAllDefs(xacImplClauses(f), acc))
		} else if alTruthy(xacIsTraitFormP(f)) {
			return xacPruneAllDefs(rem, xacPruneAllDefs(xacTraitClauses(f), acc))
		} else {
			return xacPruneAllDefs(rem, acc)
		}
	}
}

// Is `f` a type declaration (struct, defstruct, data, type, enum or newtype) with a header?
func xacPruneTdeclP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		pairp(alTail(f)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(f)))
			return (alEqual(h, "struct") ||
				alEqual(h, "defstruct") ||
				alEqual(h, "data") ||
				alEqual(h, "type") ||
				alEqual(h, "enum") ||
				alEqual(h, "newtype"))
		}()))
}

// Add a declared name to `acc` both as written and with trailing '?'/'!' stripped, the two spellings
// xac-prune-any-tname-p compares mentioned symbols against.
func xacPrunePutName(acc XacStrset, nm string) XacStrset {
	return alNarrow[XacStrset](alPut(alPut(acc, nm, true), xacPruneStripSuffix(nm, alLen(nm)), true))
}

// Add the variant names of an ADT or enum body (bare symbols and clause heads) to `acc`.
func xacPruneVariantNames(vs any, acc XacStrset) XacStrset {
	if (!pairp(vs)) {
		return acc
	} else if symbolp(alHead(vs)) {
		return xacPruneVariantNames(alTail(vs), xacPrunePutName(acc, xacSymBaseName(alHead(vs))))
	} else if (pairp(alHead(vs)) && symbolp(alHead(alHead(vs)))) {
		return xacPruneVariantNames(alTail(vs), xacPrunePutName(acc, xacSymBaseName(alHead(alHead(vs)))))
	} else {
		return xacPruneVariantNames(alTail(vs), acc)
	}
}

// Record one type declaration: an unparameterized `(type NAME body)` alias seen once goes to the alias map;
// every other declared name (structs, ADTs, enums, newtypes, their variants, parameterized or repeated
// aliases) goes to `others`. Returns (aliases . others).
func xacPruneTdeclAdd(f any, al map[string]any, others XacStrset) struct{ Head map[string]any; Tail XacStrset } {
	h := stringDowncase(alStr(alHead(f)))
	raw := xacTypeHdrName(alHead(alTail(f)))
	nm := func() any { if (raw == nil) { return nil }; return xacSymBaseName(raw) }()
	o1 := func() any { if (alEqual(h, "data") || alEqual(h, "enum")) { return xacPruneVariantNames(alTail(alTail(f)), others) }; return others }()
	if (nm == nil) {
		return struct{ Head map[string]any; Tail XacStrset }{Head: al, Tail: o1}
	} else if (alEqual(h, "type") &&
		symbolp(alHead(alTail(f))) &&
		(xacProperListLenLoop(f, 0) == 3) &&
		(!(alHas(al, nm)))) {
		return struct{ Head map[string]any; Tail XacStrset }{Head: alPut(al, nm, nth(2, f)), Tail: o1}
	} else {
		return struct{ Head map[string]any; Tail XacStrset }{Head: al, Tail: xacPrunePutName(o1, nm)}
	}
}

// Collect the type declarations of a program at any nesting as (aliases . others) (xac-prune-tdecl-add).
func xacPruneTdecls(forms any, acc struct{ Head map[string]any; Tail XacStrset }) struct{ Head map[string]any; Tail XacStrset } {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) && alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			return xacPruneTdecls(rem, xacPruneTdecls(alTail(alTail(f)), acc))
		} else if alTruthy(xacPruneTdeclP(f)) {
			return xacPruneTdecls(rem, xacPruneTdeclAdd(f, acc.Head, acc.Tail))
		} else {
			return xacPruneTdecls(rem, acc)
		}
	}
}

// Arity a compound plain type head takes: 1 for list/pvec/?/future/vec (a second `vec` argument is a
// length index), 2 for pair/map, -1 (one or more) for tuple, -2 (two or more) for or, and 0 for every other
// head (scalars, typed vectors, fn, values, user types), which is never plain.
func xacPruneHeadArity(h any) int64 {
	if (!symbolp(h)) {
		return 0
	} else {
		s := xacUnbangStr(h)
		if (alEqual(s, "list") ||
			alEqual(s, "pvec") ||
			alEqual(s, "?") ||
			alEqual(s, "future") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector")) {
			return 1
		} else if (alEqual(s, "pair") || alEqual(s, "map")) {
			return 2
		} else if alEqual(s, "tuple") {
			return -1
		} else if alEqual(s, "or") {
			return -2
		} else {
			return 0
		}
	}
}

// Is a type expression built purely from builtin type names, well-formed unions, lists, pairs, maps, tuples
// and options of them, and the plain aliases `pa` (no refinement, struct, ADT, singleton symbol, literal,
// function type or length index)?
func xacPrunePlainTypeP(ty any, pa XacStrset) bool {
	if symbolp(ty) {
		return (alTruthy(xacKnownPrimTypeP(ty)) || alHas(pa, xacSymBaseName(ty)))
	} else if pairp(ty) {
		ar := xacPruneHeadArity(alHead(ty))
		n := xacProperListLenLoop(alTail(ty), 0)
		return ((!(ar == 0)) &&
			alTruthy(func() any { if (ar > 0) { return (n == ar) }; return (n >= alWrap((0 - ar))) }()) &&
			alTruthy(xacPrunePlainTypesP(alTail(ty), pa)))
	} else {
		return nil
	}
}

// Is every element of a proper list a plain type (xac-prune-plain-type-p)?
func xacPrunePlainTypesP(ts any, pa XacStrset) bool {
	if (ts == nil) {
		return true
	} else if pairp(ts) {
		return (alTruthy(xacPrunePlainTypeP(alHead(ts), pa)) && alTruthy(xacPrunePlainTypesP(alTail(ts), pa)))
	} else {
		return nil
	}
}

// One pass of the plain-alias fixpoint: add each alias outside `others` whose body is plain under `pa`.
// Returns (changed . pa).
func xacPrunePaPass(names []string, al map[string]any, others XacStrset, pa XacStrset, changed bool) struct{ Head bool; Tail XacStrset } {
	if (names == nil) {
		return struct{ Head bool; Tail XacStrset }{Head: changed, Tail: pa}
	} else if ((!(alHas(pa, alHead(names)))) &&
		(!(alHas(others, alHead(names)))) &&
		alTruthy(xacPrunePlainTypeP(al[alHead(names)], pa))) {
		return xacPrunePaPass(alTail(names), al, others, alPut(pa, alHead(names), true), true)
	} else {
		return xacPrunePaPass(alTail(names), al, others, pa, changed)
	}
}

// Iterate xac-prune-pa-pass to its fixpoint: the aliases that only rename plain types.
func xacPrunePaFix(al map[string]any, others XacStrset, pa XacStrset) XacStrset {
	r := xacPrunePaPass(mapKeys(al), al, others, pa, nil)
	if alTruthy(alHead(r)) {
		return xacPrunePaFix(al, others, alTail(r))
	} else {
		return alTail(r)
	}
}

// Declared type names that may carry an obligation: every name in `others` plus each alias not in `pa`.
func xacPruneOblTnames(names []string, pa XacStrset, acc XacStrset) XacStrset {
	if (names == nil) {
		return acc
	} else if alHas(pa, alHead(names)) {
		return xacPruneOblTnames(alTail(names), pa, acc)
	} else {
		return xacPruneOblTnames(alTail(names), pa, xacPrunePutName(acc, alHead(names)))
	}
}

// Is every parameter of a def either bare or a two-element `(name type)` with a plain type?
func xacPruneParamsPlainP(ps any, pa XacStrset) bool {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if symbolp(alHead(ps)) {
		return xacPruneParamsPlainP(alTail(ps), pa)
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps))) && (alTail(alTail(alHead(ps))) == nil)) {
		return (alTruthy(xacPrunePlainTypeP(alHead(alTail(alHead(ps))), pa)) &&
			alTruthy(xacPruneParamsPlainP(alTail(ps), pa)))
	} else {
		return nil
	}
}

// Are the parameter annotations and the declared return type (if any) of def `f` all plain?
func xacPruneSigPlainP(f any, pa XacStrset) bool {
	after := alTail(alTail(alTail(f)))
	return (alTruthy(xacPruneParamsPlainP(nth(2, f), pa)) &&
		((!(pairp(after) && alTruthy(xacArrowSymP(alHead(after))) && pairp(alTail(after)))) ||
			alTruthy(xacPrunePlainTypeP(alHead(alTail(after)), pa))))
}

// Drop trailing '?' and '!' bytes from the first `n` bytes of `s`.
func xacPruneStripSuffix(s string, n int64) string {
	if ((n > 0) && ((alAt(s, alWrap((n - 1))) == 63) || (alAt(s, alWrap((n - 1))) == 33))) {
		return xacPruneStripSuffix(s, alWrap((n - 1)))
	} else {
		return alSub(s, 0, n)
	}
}

// Is some run of '-'-separated components of `s` starting at byte `i` (ending at or after `j`) in `tn`?
func xacPruneTnameEnds(s string, i int64, j int64, n int64, tn XacStrset) bool {
	d := stringFind(s, "-", j)
	if (d < 0) {
		return alHas(tn, alSub(s, i, n))
	} else {
		return (alHas(tn, alSub(s, i, d)) || alTruthy(xacPruneTnameEnds(s, i, alWrap((d + 1)), n, tn)))
	}
}

// Try every component start of `s` at or after byte `i` for xac-prune-tname-ends.
func xacPruneTnameStarts(s string, i int64, n int64, tn XacStrset) bool {
	if (i > n) {
		return nil
	} else if alTruthy(xacPruneTnameEnds(s, i, i, n, tn)) {
		return true
	} else {
		d := stringFind(s, "-", i)
		if (d < 0) {
			return nil
		} else {
			return xacPruneTnameStarts(s, alWrap((d + 1)), n, tn)
		}
	}
}

// Does any mentioned symbol name a declared type or contain one as a run of '-'-separated components (after
// trailing '?'/'!'), the way struct/ADT constructors, accessors and predicates (make-s, s-a, s?) do?
func xacPruneAnyTnameP(syms []string, tn XacStrset) bool {
	if (syms == nil) {
		return nil
	} else if alTruthy(xacPruneTnameStarts(alHead(syms), 0, alLen(alHead(syms)), tn)) {
		return true
	} else if alTruthy(func() any {
		core := xacPruneStripSuffix(alHead(syms), alLen(alHead(syms)))
		return xacPruneTnameStarts(core, 0, alLen(core), tn)
	}()) {
		return true
	} else {
		return xacPruneAnyTnameP(alTail(syms), tn)
	}
}

// Is any string of `xs` in the set `s`?
func xacPruneAnyInP(xs []string, s XacStrset) bool {
	if (xs == nil) {
		return nil
	} else if alHas(s, alHead(xs)) {
		return true
	} else {
		return xacPruneAnyInP(alTail(xs), s)
	}
}

// Is a `let`-family binding list free of non-plain `((name type) value)` annotations?
func xacPruneBindsPlainP(bs any, pa XacStrset) bool {
	if (!pairp(bs)) {
		return true
	} else if (pairp(alHead(bs)) && pairp(alHead(alHead(bs)))) {
		return (alTruthy(xacPruneParamsPlainP([]any{alHead(alHead(bs))}, pa)) &&
			alTruthy(xacPruneBindsPlainP(alTail(bs), pa)))
	} else {
		return xacPruneBindsPlainP(alTail(bs), pa)
	}
}

// Does a lambda/fn form carry a non-plain parameter or `-> type` annotation?
func xacPruneLambdaOblP(e any, pa XacStrset) bool {
	return ((!pairp(alTail(e))) ||
		(!(alTruthy(xacPruneParamsPlainP(alHead(alTail(e)), pa)))) ||
		(pairp(alTail(alTail(e))) &&
			alTruthy(xacArrowSymP(alHead(alTail(alTail(e))))) &&
			((!pairp(alTail(alTail(alTail(e))))) ||
				(!(alTruthy(xacPrunePlainTypeP(alHead(alTail(alTail(alTail(e)))), pa)))))))
}

// Does a def/def-/defun/defun-local form carry an own obligation: a possible contract, a generic header (type
// or length parameters), or a non-plain signature?
func xacPruneDefOblP(e any, pa XacStrset) bool {
	return (alTruthy(xacPruneMaybeContractP(e)) ||
		pairp(alHead(alTail(e))) ||
		(!(alTruthy(xacPruneSigPlainP(e, pa)))))
}

// Does one subform of a def carry a Wave-T12 annotation: a non-plain lambda/let/bind/nested-def annotation,
// a typed-vector head `(i64-vec ...)`, a `(vec T N)` whose element is a type name, or an `or` with a quoted
// singleton symbol? Over-approximates on ordinary code (only keeps more defs).
func xacPruneNodeOblP(e any, pa XacStrset, tn XacStrset) bool {
	h := func() any { if symbolp(alHead(e)) { return xacUnbangStr(alHead(e)) }; return "" }()
	if (!(xacPruneDefName(e) == nil)) {
		return xacPruneDefOblP(e, pa)
	} else if (alEqual(h, "lambda") || alEqual(h, "fn")) {
		return xacPruneLambdaOblP(e, pa)
	} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "letrec") || alEqual(h, "letrec*")) {
		return (pairp(alTail(e)) && (!(alTruthy(xacPruneBindsPlainP(alHead(alTail(e)), pa)))))
	} else if alEqual(h, "bind") {
		return (pairp(alTail(e)) && (!(alTruthy(xacPruneParamsPlainP(alHead(alTail(e)), pa)))))
	} else if (alEqual(h, "i64-vec") ||
		alEqual(h, "f64-vec") ||
		alEqual(h, "f32-vec") ||
		alEqual(h, "i32-vec") ||
		alEqual(h, "u8-vec")) {
		return true
	} else if (alEqual(h, "vec") || alEqual(h, "vector")) {
		return (pairp(alTail(e)) &&
			pairp(alTail(alTail(e))) &&
			symbolp(alHead(alTail(e))) &&
			(alTruthy(xacKnownPrimTypeP(alHead(alTail(e)))) ||
				alHas(pa, xacSymBaseName(alHead(alTail(e)))) ||
				alHas(tn, xacSymBaseName(alHead(alTail(e))))))
	} else if alEqual(h, "or") {
		return xacPruneHasQuotedSymP(alTail(e))
	} else {
		return nil
	}
}

// Does a list contain a quoted symbol element `'s`?
func xacPruneHasQuotedSymP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		alEq(alHead(alHead(xs)), alSym("quote")) &&
		pairp(alTail(alHead(xs))) &&
		symbolp(alHead(alTail(alHead(xs))))) {
		return true
	} else {
		return xacPruneHasQuotedSymP(alTail(xs))
	}
}

// Walk every subform (lists, improper tails and vector literals) on an explicit stack, reporting whether any
// carries a Wave-T12 annotation (xac-prune-node-obl-p).
func xacPruneWalkOblP(stk []any, pa XacStrset, tn XacStrset) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if pairp(e) {
			if alTruthy(xacPruneNodeOblP(e, pa, tn)) {
				return true
			} else {
				return xacPruneWalkOblP(alCons(alHead(e), alCons(alTail(e), rem)), pa, tn)
			}
		} else if vecp(e) {
			return xacPruneWalkOblP(xacPushVecElems(e, alWrap((alLen(e) - 1)), rem), pa, tn)
		} else {
			return xacPruneWalkOblP(rem, pa, tn)
		}
	}
}

// Per-def facts for the obligation fixpoint: (vec base-name mentioned-symbols self-obligated), where a def is
// self-obligated when it or any subform carries an own obligation or annotation (xac-prune-walk-obl-p) or it
// mentions an obligation-bearing declared type name `tn`.
func xacPruneDefInfos(defs []any, pa XacStrset, tn XacStrset, acc []any) []any {
	if (defs == nil) {
		return acc
	} else {
		f := alHead(defs)
		syms := mapKeys(xacPruneScanSyms([]any{f}, map[any]any{}))
		self := alOr(xacPruneWalkOblP([]any{f}, pa, tn), func() any { return xacPruneAnyTnameP(syms, tn) })
		return xacPruneDefInfos(alTail(defs), pa, tn, alCons([]any{xacPruneDefName(f), syms, self}, acc))
	}
}

// One propagation pass: add each def that is self-obligated or mentions an obligated name. Returns (changed . set).
func xacPruneOblPass(infos []any, obl XacStrset, changed bool) struct{ Head bool; Tail XacStrset } {
	if (infos == nil) {
		return struct{ Head bool; Tail XacStrset }{Head: changed, Tail: obl}
	} else {
		inf := alHead(infos)
		nm := alAt(inf, 0)
		if ((!(alHas(obl, nm))) && (alTruthy(alAt(inf, 2)) || alTruthy(xacPruneAnyInP(alAt(inf, 1), obl)))) {
			return xacPruneOblPass(alTail(infos), alPut(obl, nm, true), true)
		} else {
			return xacPruneOblPass(alTail(infos), obl, changed)
		}
	}
}

// Iterate xac-prune-obl-pass to its fixpoint.
func xacPruneOblFix(infos []any, obl XacStrset) XacStrset {
	r := xacPruneOblPass(infos, obl, nil)
	if alTruthy(alHead(r)) {
		return xacPruneOblFix(infos, alTail(r))
	} else {
		return alTail(r)
	}
}

// Base names of every def that carries, or reaches by mention, a contract or a derived Wave-T12 obligation.
func xacPruneObligatedNames(forms []any) XacStrset {
	td := xacPruneTdecls(forms, alCons(map[any]any{}, map[any]any{}))
	pa := xacPrunePaFix(alHead(td), alTail(td), map[any]any{})
	tn := xacPruneOblTnames(mapKeys(alHead(td)), pa, alTail(td))
	return xacPruneOblFix(xacPruneDefInfos(xacPruneAllDefs(forms, nil), pa, tn, nil), map[any]any{})
}

// Is an alias body a refinement `(base binder pred)` over a scalar base or a refined alias in `ra` (with a
// comparison/logical predicate head), or a plain rename of a refined alias?
func xacRefinedAliasBodyP(b any, ra XacStrset) bool {
	if symbolp(b) {
		return alHas(ra, xacSymBaseName(b))
	} else if (pairp(b) &&
		(xacProperListLenLoop(b, 0) == 3) &&
		symbolp(alHead(b)) &&
		symbolp(alHead(alTail(b)))) {
		h := xacUnbangStr(alHead(b))
		return ((alEqual(h, "i64") ||
				alEqual(h, "int") ||
				alEqual(h, "integer") ||
				alEqual(h, "fixnum") ||
				alEqual(h, "num") ||
				alEqual(h, "number") ||
				alEqual(h, "f64") ||
				alEqual(h, "float") ||
				alHas(ra, xacSymBaseName(alHead(b)))) &&
			alTruthy(xacRetPredHeadP(nth(2, b))))
	} else {
		return nil
	}
}

// One pass of the refined-alias fixpoint over the unique aliases outside `others`. Returns (changed . ra).
func xacRaPass(names []string, al map[string]any, others XacStrset, ra XacStrset, changed bool) struct{ Head bool; Tail XacStrset } {
	if (names == nil) {
		return struct{ Head bool; Tail XacStrset }{Head: changed, Tail: ra}
	} else if ((!(alHas(ra, alHead(names)))) &&
		(!(alHas(others, alHead(names)))) &&
		alTruthy(xacRefinedAliasBodyP(al[alHead(names)], ra))) {
		return xacRaPass(alTail(names), al, others, alPut(ra, alHead(names), true), true)
	} else {
		return xacRaPass(alTail(names), al, others, ra, changed)
	}
}

// Iterate xac-ra-pass to its fixpoint.
func xacRaFix(al map[string]any, others XacStrset, ra XacStrset) XacStrset {
	r := xacRaPass(mapKeys(al), al, others, ra, nil)
	if alTruthy(alHead(r)) {
		return xacRaFix(al, others, alTail(r))
	} else {
		return alTail(r)
	}
}

// Base names of the uniquely declared refined type aliases of a program (`(type Port (i64 p (>= p 1)))`,
// chains of them, and renames of them), whose uses synthesize contracts the verifiers report as specs.
func xacRefinedAliasNames(forms any) XacStrset {
	td := xacPruneTdecls(forms, alCons(map[any]any{}, map[any]any{}))
	return xacRaFix(alHead(td), alTail(td), map[any]any{})
}

// Does some `(name type)` parameter of a def use a refined alias in `ra` as its type?
func xacParamsAliasP(ps any, ra XacStrset) bool {
	if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) &&
		pairp(alTail(alHead(ps))) &&
		symbolp(alHead(alTail(alHead(ps)))) &&
		alHas(ra, xacSymBaseName(alHead(alTail(alHead(ps)))))) {
		return true
	} else {
		return xacParamsAliasP(alTail(ps), ra)
	}
}

// Does def `f` declare a refined alias (`ra`) as its return type or, when `params` is set, as a parameter
// type? The counters add such defs so a verifier that silently drops their synthesized contract is caught.
func xacDefAliasRefinedP(f any, ra XacStrset, params bool) bool {
	return ((!(xacPruneDefName(f) == nil)) &&
		alTruthy(func() any {
			after := alTail(alTail(alTail(f)))
			return alOr(
				alAnd(
					pairp(after),
					func() any {
						return alAnd(
							xacArrowSymP(alHead(after)),
							func() any {
								return (pairp(alTail(after)) &&
									symbolp(alHead(alTail(after))) &&
									alHas(ra, xacSymBaseName(alHead(alTail(after)))))
							},
						)
					},
				),
				func() any {
					return alAnd(params, func() any { return xacParamsAliasP(nth(2, f), ra) })
				},
			)
		}()))
}

// Is a top-level form a `(module NAME ...)` bundled from an imported library (a member of `libs`)?
func xacPruneLibModP(f any, libs XacStrset) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("module")) &&
		pairp(alTail(f)) &&
		symbolp(alHead(alTail(f))) &&
		alHas(libs, alStr(alHead(alTail(f)))))
}

// Is `f` prunable in its module: a contract-free def that, outside library modules, also carries no derived
// obligation (its base name is not in the obligated-name set `obl`)?
// Under both rules a def using a refined alias in its signature stays, like an inline refinement, so the
// anti-skip counters (which count such defs) never exceed what the verifiers see.
func xacPruneCandInP(f any, lib bool, obl XacStrset, ra XacStrset) bool {
	return (alTruthy(xacPruneCandidateP(f)) &&
		(!(alTruthy(xacDefAliasRefinedP(f, ra, true)))) &&
		(alTruthy(lib) || (!(alHas(obl, xacPruneDefName(f))))))
}

// Split top-level forms into (candidates . roots): candidates are the prunable defs directly inside
// (module ...) forms (xac-prune-cand-in-p); roots are every other form (module export lists excluded).
func xacPruneSplitLoop(forms []any, libs XacStrset, obl XacStrset, ra XacStrset, cands []any, roots []any) struct{ Head []any; Tail []any } {
	if (forms == nil) {
		return struct{ Head []any; Tail []any }{Head: cands, Tail: roots}
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("module")) && pairp(alTail(f))) {
			sub := xacPruneSplitBody(alTail(alTail(f)), xacPruneLibModP(f, libs), obl, ra, cands, roots)
			return xacPruneSplitLoop(alTail(forms), libs, obl, ra, alHead(sub), alTail(sub))
		} else {
			return xacPruneSplitLoop(alTail(forms), libs, obl, ra, cands, alCons(f, roots))
		}
	}
}

// Classify the forms of one module body for xac-prune-split-loop.
func xacPruneSplitBody(body any, lib bool, obl XacStrset, ra XacStrset, cands []any, roots []any) struct{ Head []any; Tail []any } {
	if (!pairp(body)) {
		return struct{ Head []any; Tail []any }{Head: cands, Tail: roots}
	} else if alTruthy(xacPruneCandInP(alHead(body), lib, obl, ra)) {
		return xacPruneSplitBody(alTail(body), lib, obl, ra, alCons(alHead(body), cands), roots)
	} else if (pairp(alHead(body)) && alEq(alHead(alHead(body)), alSym("export"))) {
		return xacPruneSplitBody(alTail(body), lib, obl, ra, cands, roots)
	} else {
		return xacPruneSplitBody(alTail(body), lib, obl, ra, cands, alCons(alHead(body), roots))
	}
}

// One pass of the reachability fixpoint over indexed candidates: keep (and scan) every candidate whose base
// name is referenced. Returns (changed kept-ids names).
func xacPrunePass(cands []any, idx int64, keptIds map[int64]bool, names XacStrset, changed bool) []any {
	if (cands == nil) {
		return []any{changed, keptIds, names}
	} else {
		f := alHead(cands)
		nm := xacPruneDefName(f)
		if (alHas(keptIds, idx) || (!(alHas(names, nm)))) {
			return xacPrunePass(alTail(cands), alWrap((idx + 1)), keptIds, names, changed)
		} else {
			return xacPrunePass(
				alTail(cands),
				alWrap((idx + 1)),
				alPut(keptIds, idx, true),
				xacPruneScanSyms([]any{f}, names),
				true,
			)
		}
	}
}

// Iterate xac-prune-pass to a fixpoint; returns the final referenced-name set (kept candidates are exactly
// those whose base name it contains).
func xacPruneFix(cands []any, keptIds map[int64]bool, names XacStrset) XacStrset {
	r := xacPrunePass(cands, 0, keptIds, names, nil)
	if alTruthy(alAt(r, 0)) {
		return xacPruneFix(cands, alAt(r, 1), alAt(r, 2))
	} else {
		return alAt(r, 2)
	}
}

// Base names of all candidates (kept or not) for export-list filtering.
func xacPruneCandNames(cands []any, acc XacStrset) XacStrset {
	if (cands == nil) {
		return acc
	} else {
		return xacPruneCandNames(alTail(cands), alPut(acc, xacPruneDefName(alHead(cands)), true))
	}
}

// Drop exported names that only refer to pruned defs.
func xacPruneExportSyms(xs any, dropped XacStrset, acc []any) []any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (symbolp(alHead(xs)) && alHas(dropped, xacSymBaseName(alHead(xs)))) {
		return xacPruneExportSyms(alTail(xs), dropped, acc)
	} else {
		return xacPruneExportSyms(alTail(xs), dropped, alCons(alHead(xs), acc))
	}
}

// Rewrite one module body, dropping pruned candidate defs and their export entries.
func xacPruneBody(body any, lib bool, obl XacStrset, ra XacStrset, kept XacStrset, dropped XacStrset, acc []any) []any {
	if (!pairp(body)) {
		return reverse(acc)
	} else if (alTruthy(xacPruneCandInP(alHead(body), lib, obl, ra)) &&
		(!(alHas(kept, xacPruneDefName(alHead(body)))))) {
		return xacPruneBody(alTail(body), lib, obl, ra, kept, dropped, acc)
	} else if (pairp(alHead(body)) && alEq(alHead(alHead(body)), alSym("export"))) {
		return xacPruneBody(
			alTail(body),
			lib,
			obl,
			ra,
			kept,
			dropped,
			alCons(alCons(alSym("export"), xacPruneExportSyms(alTail(alHead(body)), dropped, nil)), acc),
		)
	} else {
		return xacPruneBody(alTail(body), lib, obl, ra, kept, dropped, alCons(alHead(body), acc))
	}
}

// Rewrite top-level forms with every module body pruned.
func xacPruneFormsLoop(forms []any, libs XacStrset, obl XacStrset, ra XacStrset, kept XacStrset, dropped XacStrset, acc []any) []any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xacPruneFormsLoop(
			alTail(forms),
			libs,
			obl,
			ra,
			kept,
			dropped,
			alCons(func() any { if (pairp(f) && alEq(alHead(f), alSym("module")) && pairp(alTail(f))) { return alCons(alSym("module"), alCons(alHead(alTail(f)), xacPruneBody(alTail(alTail(f)), xacPruneLibModP(f, libs), obl, ra, kept, dropped, nil))) }; return f }(), acc),
		)
	}
}

// Names of pruned (unreachable) candidates that no kept candidate shares a base name with.
func xacPruneDropped(names []string, kept XacStrset, acc XacStrset) XacStrset {
	if (names == nil) {
		return acc
	} else if alHas(kept, alHead(names)) {
		return xacPruneDropped(alTail(names), kept, acc)
	} else {
		return xacPruneDropped(alTail(names), kept, alPut(acc, alHead(names), true))
	}
}

// Prune a parsed program whose library modules are `libs`: returns (cons pruned-forms dropped-count).
func xacPruneVerifyForms(forms []any, libs XacStrset) struct{ Head []any; Tail int64 } {
	obl := xacPruneObligatedNames(forms)
	ra := xacRefinedAliasNames(forms)
	sp := xacPruneSplitLoop(forms, libs, obl, ra, nil, nil)
	cands := alHead(sp)
	names0 := xacPruneScanSyms(alTail(sp), map[any]any{})
	kept := xacPruneFix(cands, map[any]any{}, names0)
	dropped := xacPruneDropped(mapKeys(xacPruneCandNames(cands, map[any]any{})), kept, map[any]any{})
	if (mapKeys(dropped) == nil) {
		return struct{ Head []any; Tail int64 }{Head: forms, Tail: 0}
	} else {
		return struct{ Head []any; Tail int64 }{Head: xacPruneFormsLoop(forms, libs, obl, ra, kept, dropped, nil), Tail: alLen(mapKeys(dropped))}
	}
}

// Library module names: declared in the bundle, imported by some bundled form, and not declared in the entry.
func xacPruneLibFilter(mods []string, entryMods XacStrset, imported XacStrset, acc XacStrset) XacStrset {
	if (mods == nil) {
		return acc
	} else if (alHas(imported, alHead(mods)) && (!(alHas(entryMods, alHead(mods))))) {
		return xacPruneLibFilter(alTail(mods), entryMods, imported, alPut(acc, alHead(mods), true))
	} else {
		return xacPruneLibFilter(alTail(mods), entryMods, imported, acc)
	}
}

// Set of the strings in a list.
func xacPruneStrSet(xs []string, acc XacStrset) XacStrset {
	if (xs == nil) {
		return acc
	} else {
		return xacPruneStrSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// The exact text the bundler appends for an entry file `raw`: a shebang line blanked to a newline and a
// final newline added when missing (mirrors xac-concat-pair-contents-loop).
func xacPruneEntryPart(raw string) string {
	n := alLen(raw)
	sb := xacSkipShebang(raw, n)
	txt := func() any { if (sb > 0) { return alCat("\n", alSub(raw, sb, n)) }; return raw }()
	tn := alLen(txt)
	if ((tn > 0) && (alAt(txt, alWrap((tn - 1))) == 10)) {
		return txt
	} else {
		return alCat(txt, "\n")
	}
}

// Library module names from the bundle text and the entry part it ends with: declared in the bundle,
// imported by some bundled form, and not declared by the entry part. Empty when either side fails to parse.
func xacPruneLibModsText(btxt string, part string) XacStrset {
	er := xacParseLisp(part)
	br := xacParseLisp(btxt)
	es := func() any { if alTruthy(alHead(er)) { return xacScanAstModsImports(alTail(er)) }; return alCons(nil, nil) }()
	bs := func() any { if alTruthy(alHead(br)) { return xacScanAstModsImports(alTail(br)) }; return alCons(nil, nil) }()
	if (alTruthy(alHead(es)) && alTruthy(alHead(bs))) {
		return xacPruneLibFilter(
			mapKeys(alAt(alTail(bs), 0)),
			alAt(alTail(es), 0),
			xacPruneStrSet(alAt(alTail(bs), 1), map[any]any{}),
			map[any]any{},
		)
	} else {
		return map[any]any{}
	}
}

// Names of the modules a bundled verification input took from imported library files. `bundle` is the
// private staged bundle and `entry-raw` the entry source the bundler held in memory when it wrote that
// bundle (slot 3 of its record), so no re-read of the entry file is involved. A bundle that does not end
// with the entry part, an unreadable bundle, or a parse failure yields the empty set (no module is treated
// as a library; every module gets the obligation-aware rule).
// !caps: (!fs-ro !try)
func xacPruneLibMods(bundle string, entryRaw any) XacStrset {
	rb := xaTry(
		func() any {
			return readFile(bundle)
		},
	)
	if (alEq(alAt(rb, 0), alSym("ok")) && stringp(alAt(rb, 1)) && stringp(entryRaw)) {
		btxt := alAt(rb, 1)
		part := xacPruneEntryPart(entryRaw)
		lb := alLen(btxt)
		lp := alLen(part)
		if ((lb >= lp) && alEqual(alSub(btxt, alWrap((lb - lp)), lb), part)) {
			return xacPruneLibModsText(btxt, part)
		} else {
			return map[any]any{}
		}
	} else {
		return map[any]any{}
	}
}

// Library module names for a verify run: empty for a self-contained entry (no bundle record), otherwise
// xac-prune-lib-mods over the staged bundle and the bundler's in-memory entry text.
// !caps: (!fs-ro !try)
func xacVerifyLibMods(bundle string, bpair any) XacStrset {
	if (pairp(bpair) && vecp(alHead(bpair)) && (alLen(alHead(bpair)) >= 4)) {
		return xacPruneLibMods(bundle, alAt(alHead(bpair), 3))
	} else {
		return map[any]any{}
	}
}

// Write the pruned extractor input next to `src` (or return `src` unchanged when nothing is pruned), with
// `libs` the library module names (xac-prune-lib-mods), failing closed unless the pruned program
// round-trips through the reader.
// !caps: !fs
func xacPruneVerifyFile(src string, libs XacStrset, dir string, tag string) XacResult[any] {
	return xacLetOkWith(
		e(alCons(nil, alCat("parse error in ", src, ": ", e))),
		forms(xacParseLisp(readFile(src)))(),
		func() any {
			pr := xacPruneVerifyForms(forms, libs)
			if (alTail(pr) == 0) {
				return alCons(true, src)
			} else {
				text := formatProgram(alHead(pr))
				dest := xacPathJoin(dir, alCat(tag, "_pruned.aln"))
				return xacLetOk(
					roundtrip(xacParseLisp(text))(),
					func() any {
						if alEqual(roundtrip, alHead(pr)) {
							writeFile(dest, text)
							return alCons(true, dest)
						} else {
							return alCons(nil, "pruned verification source changed a kept form")
						}
					}(),
				)
			}
		}(),
	)
}

// Strip top-level proof law declarations into a verified round-trippable runtime source file for pure compilation.
// !caps: !fs
func xacVerifyRuntimeSource(source string, dir string) XacResult[any] {
	return xacLetOkWith(
		e(alCons(nil, alCat("parse error in ", source, ": ", e))),
		forms(xacParseLisp(readFile(source)))(),
		xacLetOk(
			(projected(xacVerifyProjectForms(forms, nil, 0, map[any]any{})))(),
			func() any {
				laws := alTail(projected)
				if (laws == 0) {
					return alCons(true, alCons(source, laws))
				} else {
					runtimeSrc := xacPathJoin(dir, "runtime.aln")
					runtimeForms := alHead(projected)
					runtimeText := formatProgram(runtimeForms)
					return xacLetOk(
						roundtrip(xacParseLisp(runtimeText))(),
						func() any {
							if alEqual(roundtrip, runtimeForms) {
								writeFile(runtimeSrc, runtimeText)
								return alCons(true, alCons(runtimeSrc, laws))
							} else {
								return alCons(nil, "runtime source projection changed an executable form")
							}
						}(),
					)
				}
			}(),
		),
	)
}

// Count functions with any contract/refinement and top-level law declarations across a parsed program.
func xacCountNativeLoop(forms []any, sAcc int64, lAcc int64, curMod any, baseTmap XacStrintmap, tmap XacStrintmap, mexps XacOpts, mtyps XacModtypemap, ra XacStrset) struct{ Head int64; Tail int64 } {
	if (forms == nil) {
		return struct{ Head int64; Tail int64 }{Head: sAcc, Tail: lAcc}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			pairp(alTail(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			mt := alGet(mtyps, mname)
			modT0 := func() any { if (mt == nil) { return baseTmap }; return xacBindImportedTkeys(mapKeys(mt), mname, nil, true, baseTmap) }()
			modT := xacResolveImpTmapLoop(alTail(alTail(f)), mname, modT0, mexps, mtyps)
			sub := xacCountNativeLoop(alTail(alTail(f)), 0, 0, mname, modT, modT, mexps, mtyps, ra)
			return xacCountNativeLoop(
				rem,
				(sAcc + alHead(sub)),
				(lAcc + alTail(sub)),
				curMod,
				baseTmap,
				tmap,
				mexps,
				mtyps,
				ra,
			)
		} else if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			nt := xacApplyImpTypes(f, curMod, tmap, mexps, mtyps)
			return xacCountNativeLoop(rem, sAcc, lAcc, curMod, baseTmap, nt, mexps, mtyps, ra)
		} else if alTruthy(xacIsLawFormP(f)) {
			return xacCountNativeLoop(rem, sAcc, (lAcc + 1), curMod, baseTmap, tmap, mexps, mtyps, ra)
		} else if alTruthy(xacIsImplFormP(f)) {
			sub := xacCountNativeLoop(xacImplClauses(f), 0, 0, curMod, baseTmap, tmap, mexps, mtyps, ra)
			return xacCountNativeLoop(
				rem,
				(sAcc + alHead(sub)),
				(lAcc + alTail(sub)),
				curMod,
				baseTmap,
				tmap,
				mexps,
				mtyps,
				ra,
			)
		} else if alTruthy(xacIsTraitFormP(f)) {
			sub := xacCountNativeLoop(xacTraitClauses(f), 0, 0, curMod, baseTmap, tmap, mexps, mtyps, ra)
			return xacCountNativeLoop(
				rem,
				(sAcc + alHead(sub)),
				(lAcc + alTail(sub)),
				curMod,
				baseTmap,
				tmap,
				mexps,
				mtyps,
				ra,
			)
		} else {
			return xacCountNativeLoop(
				rem,
				func() any { if (alTruthy(xacDefunHasAnyContractWith(f, tmap)) || alTruthy(xacDefAliasRefinedP(f, ra, true))) { return (sAcc + 1) }; return sAcc }(),
				lAcc,
				curMod,
				baseTmap,
				tmap,
				mexps,
				mtyps,
				ra,
			)
		}
	}
}

// Parse a source file and count declared specs and laws for --verify-native completeness checks.
// !caps: !fs-ro
func xacCountNativeSpecsAndLawsFile(path string) XacResult[any] {
	return xacLetOkWith(
		e(alCons(nil, alCat("parse error in ", path, ": ", e))),
		forms(xacParseLisp(readFile(path)))(),
		func() any {
			st := xacCollectModTdeclsState(forms, nil, map[any]any{}, map[any]any{})
			baseT := alHead(st)
			mtyps := alTail(st)
			topT := xacResolveImpTmapLoop(forms, nil, baseT, map[any]any{}, mtyps)
			return alCons(true, xacCountNativeLoop(
				forms,
				0,
				0,
				nil,
				baseT,
				topT,
				map[any]any{},
				mtyps,
				xacRefinedAliasNames(forms),
			))
		}(),
	)
}

// Advance past consecutive ASCII decimal digits starting at index i.
func xacScanDigitsEnd(s string, i int64, n int64) int64 {
	if ((i < n) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xacScanDigitsEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Find the first whitespace-delimited key=<uint> metric in tool output.
func xacExtractStatUintLoop(text string, key string, klen int64, start int64) any {
	hit := xacStrFindFrom(text, key, start)
	if (hit < 0) {
		return nil
	} else {
		okBnd := alOr((hit == 0), func() any { return xacWsByteP(alAt(text, alWrap((hit - 1)))) })
		dstart := alWrap((hit + klen))
		if alTruthy(okBnd) {
			dend := xacScanDigitsEnd(text, dstart, alLen(text))
			numS := alSub(text, dstart, dend)
			if ((dend > dstart) && ((dend == alLen(text)) || alTruthy(xacWsByteP(alAt(text, dend))))) {
				return xacParseUint(numS)
			} else {
				return xacExtractStatUintLoop(text, key, klen, dstart)
			}
		} else {
			return xacExtractStatUintLoop(text, key, klen, dstart)
		}
	}
}

// Extract the first unsigned integer metric matching key from verifier or optimizer stats output.
func xacExtractStatUint(text string, key string) any {
	return xacExtractStatUintLoop(text, key, alLen(key), 0)
}

// Scan tool output for the last whitespace-delimited key=<uint> metric to resist forged earlier lines.
func xacExtractStatUintLastLoop(text string, key string, klen int64, start int64, lastV any) any {
	hit := xacStrFindFrom(text, key, start)
	if (hit < 0) {
		return lastV
	} else {
		okBnd := alOr((hit == 0), func() any { return xacWsByteP(alAt(text, alWrap((hit - 1)))) })
		dstart := alWrap((hit + klen))
		if alTruthy(okBnd) {
			dend := xacScanDigitsEnd(text, dstart, alLen(text))
			numS := alSub(text, dstart, dend)
			v := func() any { if ((dend > dstart) && ((dend == alLen(text)) || alTruthy(xacWsByteP(alAt(text, dend))))) { return xacParseUint(numS) }; return nil }()
			return xacExtractStatUintLastLoop(
				text,
				key,
				klen,
				func() any { if (v == nil) { return dstart }; return dend }(),
				func() any { if (v == nil) { return lastV }; return v }(),
			)
		} else {
			return xacExtractStatUintLastLoop(text, key, klen, dstart, lastV)
		}
	}
}

// Extract the final unsigned integer metric matching key from verifier or optimizer stats output.
func xacExtractStatUintLast(text string, key string) any {
	return xacExtractStatUintLastLoop(text, key, alLen(key), 0, nil)
}

// Return the first existing regular file path from a candidate list.
// !caps: (!fs-ro !try)
func xacProbeRegular(paths XacStrlist) any {
	if (paths == nil) {
		return nil
	} else if alTruthy(xacRegularFileP(alHead(paths))) {
		return alHead(paths)
	} else {
		return xacProbeRegular(alTail(paths))
	}
}

// Locate bench/verify/alien_opt_rules.lean relative to the running binary for --verify --opt certification.
// !caps: (!fs-ro !exec !try)
func xacResolveOptRulesLean(selfDir string) any {
	d := xacRealSelfDir(selfDir)
	if alTruthy(xacAbsPathP(d)) {
		return xacProbeRegular(
			[]any{
				xacPathJoin(d, "../bench/verify/alien_opt_rules.lean"),
				xacPathJoin(d, "bench/verify/alien_opt_rules.lean"),
			},
		)
	} else {
		return nil
	}
}

// Check whether a list of strings contains an exact match for needle.
func xacStrListContainsP(xs XacStrlist, needle string) bool {
	return xacListContainsP(xs, needle)
}

// Check whether string s ends with suffix suf.
func xacStrEndsWithP(s string, suf string) bool {
	slen := alLen(s)
	suflen := alLen(suf)
	return ((slen >= suflen) && alEqual(alSub(s, alWrap((slen - suflen)), slen), suf))
}

// Check whether string s starts with prefix pfx.
func xacStrStartsWithP(s string, pfx string) bool {
	slen := alLen(s)
	plen := alLen(pfx)
	return ((slen >= plen) && alEqual(alSub(s, 0, plen), pfx))
}

// Tail-recursively count elements of a list matching a pure predicate.
func xacListCountP[A any](xs []A, pred func(A) bool, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else {
		return xacListCountP(
			alTail(xs),
			pred,
			func() any { if alTruthy(pred(alHead(xs))) { return (acc + 1) }; return acc }(),
		)
	}
}

// Count optimizer soundness theorems matching the opt_*_sound naming convention.
func xacCountOptSoundThms(thmNames XacStrlist, acc int64) int64 {
	return xacListCountP(
		thmNames,
		func(nm any) any {
			return alAnd(xacStrStartsWithP(nm, "opt_"), func() any { return xacStrEndsWithP(nm, "_sound") })
		},
		acc,
	)
}

// Run alien-opt with --emit-lean-proof for --verify --opt, asserting rewritten == verified and disallowing --opt-laws.
// !caps: (!io !fs !exec !try)
func xacRunOptForVerify(opts XacOpts, selfDir string, srcPath string) XacResult[any] {
	if (!(alGet(opts, "opt-laws") == nil)) {
		return alCons(nil, "--verify --opt does not allow --opt-laws (custom uncertified rewrite laws cannot be kernel-certified)")
	} else {
		return xacLetOk(
			(optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_opt"))),
			func() any {
				tmpOpt := xacPathJoin(tmpDir, "opt.aln")
				tmpCert := xacPathJoin(tmpDir, "opt_cert.lean")
				wantStats := alGet(opts, "opt-stats")
				cmd := []any{optBin, "--file", srcPath, "--out", tmpOpt, "--emit-lean-proof", tmpCert, "--stats"}
				ex := sysExec(cmd, "")
				rc := nth(0, ex)
				out := nth(1, ex)
				err := nth(2, ex)
				if ((!(rc == 0)) || (!alTruthy(xacRegularFileP(tmpOpt))) || (!alTruthy(xacRegularFileP(tmpCert)))) {
					xacRmTempDir(tmpDir)
					if (alGet(opts, "json") == nil) {
						xacForwardIo(out, err)
					}
					return alCons(nil, func() any { if alTruthy(alGet(opts, "json")) { return xacPickErrMsg(out, err, "alien-opt proof-carrying optimization failed") }; return "alien-opt proof-carrying optimization failed" }())
				} else {
					combined := alCat(out, "\n", err)
					rw := xacExtractStatUint(combined, "rewritten=")
					vf := xacExtractStatUint(combined, "verified=")
					if ((rw == nil) || (vf == nil) || (!(rw == vf))) {
						xacSafeUnlink(tmpOpt)
						xacSafeUnlink(tmpCert)
						xacRmTempDir(tmpDir)
						return alCons(nil, alCat("alien-opt rewrite verification failed (rewritten=", func() any { if (rw == nil) { return "missing" }; return alStr(rw) }(), ", verified=", func() any { if (vf == nil) { return "missing" }; return alStr(vf) }(), ")"))
					} else {
						if (alTruthy(wantStats) && (alGet(opts, "json") == nil)) {
							xacWriteStdout(out)
							xacWriteStderr(err)
						}
						return alCons(true, []any{alCons(tmpDir, tmpOpt), rw})
					}
				}
			}(),
		)
	}
}

// Lex Lean 4 source (handling comments, raw/interpolated strings, and guillemets) to collect public theorems, namespace, and forbidden tokens.
func xacLeanScanLoop(s string, i int64, n int64, thm int64, thmNames XacStrlist, forb XacStrlist, modName string, expect int64, istk []int64) []any {
	if (i >= n) {
		return []any{
			thm,
			reverse(thmNames),
			reverse(forb),
			func() any { if (alLen(modName) == 0) { return "AlienExtracted" }; return modName }(),
		}
	} else {
		c := alAt(s, i)
		if ((c == 45) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 45)) {
			return xacLeanScanLoop(
				s,
				xacLeanSkipLineComment(s, alWrap((i + 2)), n),
				n,
				thm,
				thmNames,
				forb,
				modName,
				expect,
				istk,
			)
		} else if ((c == 47) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 45)) {
			return xacLeanScanLoop(
				s,
				xacLeanSkipBlockComment(s, alWrap((i + 2)), n, 1),
				n,
				thm,
				thmNames,
				forb,
				modName,
				expect,
				istk,
			)
		} else if ((c == 194) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 171)) {
			return xacLeanScanLoop(s, alWrap((i + 2)), n, thm, thmNames, forb, modName, expect, istk)
		} else if ((c == 194) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 187)) {
			return xacLeanScanLoop(s, alWrap((i + 2)), n, thm, thmNames, forb, modName, 0, istk)
		} else if ((c == 123) && (!(istk == nil))) {
			return xacLeanScanLoop(
				s,
				alWrap((i + 1)),
				n,
				thm,
				thmNames,
				forb,
				modName,
				0,
				alCons(alWrap((alHead(istk) + 1)), alTail(istk)),
			)
		} else if ((c == 125) && (!(istk == nil))) {
			if (alHead(istk) == 0) {
				ir := xacLeanSkipInterpStr(s, alWrap((i + 1)), n)
				if alTruthy(alHead(ir)) {
					return xacLeanScanLoop(s, alTail(ir), n, thm, thmNames, forb, modName, 0, istk)
				} else {
					return xacLeanScanLoop(s, alTail(ir), n, thm, thmNames, forb, modName, 0, alTail(istk))
				}
			} else {
				return xacLeanScanLoop(
					s,
					alWrap((i + 1)),
					n,
					thm,
					thmNames,
					forb,
					modName,
					0,
					alCons(alWrap((alHead(istk) - 1)), alTail(istk)),
				)
			}
		} else if ((c == 33) &&
			(alWrap((i + 1)) < n) &&
			(alAt(s, alWrap((i + 1))) == 34) &&
			(i > 0) &&
			alTruthy(xacLeanIdentCharP(alAt(s, alWrap((i - 1)))))) {
			ir := xacLeanSkipInterpStr(s, alWrap((i + 2)), n)
			if alTruthy(alHead(ir)) {
				return xacLeanScanLoop(s, alTail(ir), n, thm, thmNames, forb, modName, 0, alCons(0, istk))
			} else {
				return xacLeanScanLoop(s, alTail(ir), n, thm, thmNames, forb, modName, 0, istk)
			}
		} else if ((c == 114) && (alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 35)) {
			hr := xacLeanCountHashes(s, alWrap((i + 1)), n, 0)
			hashes := alHead(hr)
			qpos := alTail(hr)
			if ((hashes > 0) && (qpos < n) && (alAt(s, qpos) == 34)) {
				return xacLeanScanLoop(
					s,
					xacLeanSkipRawStr(s, alWrap((qpos + 1)), n, hashes),
					n,
					thm,
					thmNames,
					forb,
					modName,
					0,
					istk,
				)
			} else {
				end := xacLeanScanIdentEnd(s, alWrap((i + 1)), n)
				tok := alSub(s, i, end)
				nforb := func() any { if alTruthy(xacLeanForbiddenTokP(tok)) { return alCons(tok, forb) }; return forb }()
				if (expect == 1) {
					return xacLeanScanLoop(s, end, n, (thm + 1), alCons(tok, thmNames), nforb, modName, 0, istk)
				} else if (expect == 2) {
					mn := func() any { if (alLen(modName) == 0) { return tok }; return modName }()
					return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, mn, 0, istk)
				} else {
					return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 0, istk)
				}
			}
		} else if (c == 34) {
			return xacLeanScanLoop(
				s,
				xacLeanSkipStr(s, alWrap((i + 1)), n),
				n,
				thm,
				thmNames,
				forb,
				modName,
				0,
				istk,
			)
		} else if (c == 39) {
			return xacLeanScanLoop(
				s,
				xacLeanSkipChar(s, alWrap((i + 1)), n),
				n,
				thm,
				thmNames,
				forb,
				modName,
				0,
				istk,
			)
		} else if alTruthy(xacLeanIdentStartP(c)) {
			end := xacLeanScanIdentEnd(s, alWrap((i + 1)), n)
			tok := alSub(s, i, end)
			nforb := func() any { if alTruthy(xacLeanForbiddenTokP(tok)) { return alCons(tok, forb) }; return forb }()
			if (expect == 1) {
				return xacLeanScanLoop(s, end, n, (thm + 1), alCons(tok, thmNames), nforb, modName, 0, istk)
			} else if (expect == 2) {
				mn := func() any { if (alLen(modName) == 0) { return tok }; return modName }()
				return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, mn, 0, istk)
			} else if alEqual(tok, "private") {
				return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 3, istk)
			} else if alEqual(tok, "theorem") {
				return xacLeanScanLoop(
					s,
					end,
					n,
					thm,
					thmNames,
					nforb,
					modName,
					func() any { if (expect == 3) { return 0 }; return 1 }(),
					istk,
				)
			} else if alEqual(tok, "namespace") {
				return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 2, istk)
			} else {
				return xacLeanScanLoop(s, end, n, thm, thmNames, nforb, modName, 0, istk)
			}
		} else if alTruthy(xacWsByteP(c)) {
			return xacLeanScanLoop(s, alWrap((i + 1)), n, thm, thmNames, forb, modName, expect, istk)
		} else {
			return xacLeanScanLoop(s, alWrap((i + 1)), n, thm, thmNames, forb, modName, 0, istk)
		}
	}
}

// A `<fn>_spec` theorem name: the extracted proof of a declared user contract. Such a theorem is never a
// synthetic helper, whatever namespace its function lives in.
func xacSpecSuffixP(tname string) bool {
	return ((alLen(tname) >= 6) && alTruthy(xacStrEndsWithP(tname, "_spec")))
}

// Identify built-in extracted Lean 4 prelude helper theorems, and the synthetic Wave-T9C `__xat_*`
// monomorphized trait helpers, excluded from user theorem counts. A `*_spec` theorem is excluded from that
// exclusion: `__xat_impl_<trait>_<ty>_<method>_spec` proves a contract the user declared on a trait impl
// method, so dropping it would let the proof-count gate pass a program whose contract was never proved.
func xacPreludeThmP(tname string) bool {
	return (alEqual(tname, "aTruth_aBool") ||
		alEqual(tname, "aTruth_if_true_nil") ||
		alTruthy(xacStrStartsWithP(tname, "__xal_vlen_")) ||
		(alTruthy(xacStrStartsWithP(tname, "__xat_")) && (!alTruthy(xacSpecSuffixP(tname)))) ||
		alEqual(tname, "aMapGetList_remove_ne") ||
		alEqual(tname, "aMapGetOrList_remove_ne") ||
		alEqual(tname, "aMapAnyDataTagCmp_sym") ||
		alEqual(tname, "aMapAnyDataTagCmp_str") ||
		alEqual(tname, "aMapAnyDataTagCmp_nil") ||
		alEqual(tname, "aMapHasList_put_eq") ||
		alEqual(tname, "aMapHasList_put_ne") ||
		alEqual(tname, "aMapHasList_remove_eq") ||
		alEqual(tname, "aMapHasList_remove_ne") ||
		alEqual(tname, "aI64VecLenTyped_set") ||
		alEqual(tname, "aI32VecLenTyped_set") ||
		alEqual(tname, "aU8VecLenTyped_set") ||
		alEqual(tname, "aF32VecLenTyped_set") ||
		alEqual(tname, "aF32VecLenTyped_scale") ||
		alTruthy(xacStrStartsWithP(tname, "__xal_inv_")) ||
		alTruthy(xacPreludeT18AP(tname)) ||
		alTruthy(xacPreludeT18BP(tname)) ||
		alTruthy(xacPreludeT21cP(tname)))
}

// Identify the Wave-T21C Lean 4 prelude length lemmas of the vector append/push/sub/take/drop/tail builtins,
// emitted into every extraction and so excluded from user theorem counts.
// local
func xacPreludeT21cP(tname string) bool {
	return (alEqual(tname, "aVecAppend_vec_len") ||
		alEqual(tname, "aVecAppend_i64_len") ||
		alEqual(tname, "aVecAppend_i32_len") ||
		alEqual(tname, "aVecAppend_u8_len") ||
		alEqual(tname, "aVecPush_vec_len") ||
		alEqual(tname, "aVecPush_i64_len") ||
		alEqual(tname, "aVecPush_i32_len") ||
		alEqual(tname, "aVecPush_u8_len") ||
		alEqual(tname, "aVecSub_vec_len") ||
		alEqual(tname, "aVecSub_i64_len") ||
		alEqual(tname, "aVecAppendChecked_length") ||
		alEqual(tname, "aVecPushChecked_length") ||
		alEqual(tname, "aVecPushIntChecked_length") ||
		alEqual(tname, "aVecSubChecked_length") ||
		alEqual(tname, "aVecTakeChecked_length") ||
		alEqual(tname, "aVecDropChecked_length") ||
		alEqual(tname, "aVecTailChecked_length"))
}

// Identify Wave-T18D Lean 4 prelude helper theorems (first half) excluded from user theorem counts.
// local
func xacPreludeT18AP(tname string) bool {
	return (alEqual(tname, "aAllElems_getElemOpt") ||
		alEqual(tname, "aAllElems_mono") ||
		alEqual(tname, "aAllElems_set") ||
		alEqual(tname, "aAllList_append") ||
		alEqual(tname, "aAllList_car") ||
		alEqual(tname, "aAllList_cdr") ||
		alEqual(tname, "aAllList_cons") ||
		alEqual(tname, "aAllList_headOr") ||
		alEqual(tname, "aAllList_mono") ||
		alEqual(tname, "aAllList_nth") ||
		alEqual(tname, "aAllList_nthNat") ||
		alEqual(tname, "aAllList_revAcc") ||
		alEqual(tname, "aAllList_reverse") ||
		alEqual(tname, "aAllMapPairs_getList") ||
		alEqual(tname, "aAllMapPairs_getOrList") ||
		alEqual(tname, "aAllMapPairs_mono") ||
		alEqual(tname, "aAllMapPairs_remove") ||
		alEqual(tname, "aAllMapVals_del_isSym") ||
		alEqual(tname, "aAllMapVals_del_str") ||
		alEqual(tname, "aAllMapVals_del_sym") ||
		alEqual(tname, "aAllMapVals_getOr_isSym") ||
		alEqual(tname, "aAllMapVals_getOr_str") ||
		alEqual(tname, "aAllMapVals_getOr_sym") ||
		alEqual(tname, "aAllMapVals_get_isSym") ||
		alEqual(tname, "aAllMapVals_get_str") ||
		alEqual(tname, "aAllMapVals_get_sym") ||
		alEqual(tname, "aAllMapVals_mono") ||
		alEqual(tname, "aAllMapVals_put_isSym") ||
		alEqual(tname, "aAllMapVals_put_str") ||
		alEqual(tname, "aAllMapVals_put_sym") ||
		alEqual(tname, "aAllVec_getOr") ||
		alEqual(tname, "aAllVec_mono") ||
		alEqual(tname, "aAllVec_ref") ||
		alEqual(tname, "aAllVec_set") ||
		alEqual(tname, "aFix61Pred_in61"))
}

// Identify Wave-T18D Lean 4 prelude helper theorems (second half) excluded from user theorem counts.
// local
func xacPreludeT18BP(tname string) bool {
	return (alEqual(tname, "aFix61Pred_noErr") ||
		alEqual(tname, "aFix61Pred_unbox") ||
		alEqual(tname, "aIntPred_noErr") ||
		alEqual(tname, "aIntPred_unbox") ||
		alEqual(tname, "aIsMap_del_sym") ||
		alEqual(tname, "aIsMap_put_sym") ||
		alEqual(tname, "aKeyEq_sym_disjoint") ||
		alEqual(tname, "aKeyEq_sym_iff") ||
		alEqual(tname, "aLenAcc_shift") ||
		alEqual(tname, "aMapGetOrList_of_has") ||
		alEqual(tname, "aMapGetOrList_of_not_has") ||
		alEqual(tname, "aMapGetOr_sym_of_has") ||
		alEqual(tname, "aMapGetOr_sym_of_not_has") ||
		alEqual(tname, "aMapGet_del_sym_ne") ||
		alEqual(tname, "aMapGet_put_sym_ne") ||
		alEqual(tname, "aMapGet_put_sym_same") ||
		alEqual(tname, "aMapHasB_del_sym_ne") ||
		alEqual(tname, "aMapHasB_del_sym_same") ||
		alEqual(tname, "aMapHasB_put_sym_ne") ||
		alEqual(tname, "aMapHasB_put_sym_same") ||
		alEqual(tname, "aMapHasList_remove_imp") ||
		alEqual(tname, "aMapHasList_remove_sym_self") ||
		alEqual(tname, "aMapLenN_del_sym") ||
		alEqual(tname, "aMapLenN_put_sym") ||
		alEqual(tname, "aMapNoDupList_remove") ||
		alEqual(tname, "aMapNoDup_del_sym") ||
		alEqual(tname, "aMapNoDup_put_sym") ||
		alEqual(tname, "aMapPutChecked_eq") ||
		alEqual(tname, "aMapRemoveList_len_not_has") ||
		alEqual(tname, "aMapRemoveList_len_sym_has") ||
		alEqual(tname, "aStrPred_noErr") ||
		alEqual(tname, "aStrPred_unbox") ||
		alEqual(tname, "aSymPred_noErr") ||
		alEqual(tname, "aSymPred_val") ||
		alEqual(tname, "aVecLen_set_vec") ||
		alEqual(tname, "aVecSetChecked_eq"))
}

// Identify non-prelude extracted Lean 4 contract specification theorems ending in '_spec'.
func xacSpecThmP(tname string) bool {
	return (alTruthy(xacSpecSuffixP(tname)) && (!alTruthy(xacPreludeThmP(tname))))
}

// Count extracted user *_spec contract theorems in a scanned Lean 4 file.
func xacCountSpecThms(thmNames XacStrlist, acc int64) int64 {
	return xacListCountP(thmNames, xacSpecThmP, acc)
}

// Count non-prelude theorems in a scanned Lean 4 file.
func xacCountUserThms(thmNames XacStrlist, acc int64) int64 {
	return xacListCountP(
		thmNames,
		func(nm any) any {
			return (!alTruthy(xacPreludeThmP(nm)))
		},
		acc,
	)
}

// Count extracted law_* theorems in a scanned Lean 4 file.
func xacCountLawThms(thmNames XacStrlist, acc int64) int64 {
	return xacListCountP(
		thmNames,
		func(nm any) any {
			return xacStrStartsWithP(nm, "law_")
		},
		acc,
	)
}

// Count theorems that are contract specs or laws, each ONCE (F4): a law named `foo-spec` (theorem `law_foo_spec`)
// must not satisfy both counts and so mask a contract whose spec theorem the extractor dropped.
func xacCountSpecOrLawThms(thmNames XacStrlist, acc int64) int64 {
	return xacListCountP(
		thmNames,
		func(nm any) any {
			return alOr(xacSpecThmP(nm), func() any { return xacStrStartsWithP(nm, "law_") })
		},
		acc,
	)
}

// Scan a Lean 4 source buffer inside a fresh arena and return theorem list, forbidden tokens, and namespace.
func xacLeanScanTokens(s any) []any {
	if (s == nil) {
		return []any{0, nil, nil, "AlienExtracted"}
	} else {
		// with-arena
		return xacLeanScanLoop(s, 0, alLen(s), 0, nil, nil, "", 0, nil)
	}
}

// Generate '#print axioms <mod>.<thm>' lines for every theorem to be checked by the Lean 4 kernel.
func xacBuildPrintAxiomsLoop(modName string, thmNames XacStrlist, acc XacStrlist) string {
	if (thmNames == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xacBuildPrintAxiomsLoop(
			modName,
			alTail(thmNames),
			alCons(alCat("#print axioms ", modName, ".", alHead(thmNames), "\n"), acc),
		)
	}
}

// Whitelist the three standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound).
func xacAllowedAxiomP(ax string) bool {
	return (alEqual(ax, "propext") || alEqual(ax, "Classical.choice") || alEqual(ax, "Quot.sound"))
}

// Advance past LF, CR, or CRLF at nl to the start index of the following line.
// local
func xacNextLinePos(s string, nl int64, n int64) int64 {
	if (nl >= n) {
		return n
	} else if ((alAt(s, nl) == 13) && (alWrap((nl + 1)) < n) && (alAt(s, alWrap((nl + 1))) == 10)) {
		return alWrap((nl + 2))
	} else {
		return alWrap((nl + 1))
	}
}

// Verify every byte in a reported Lean theorem name is printable non-whitespace without brackets or double quotes.
// local
func xacAxiomThmNameOkLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if ((c <= 32) || (c == 127) || (c == 91) || (c == 93) || (c == 34)) {
			return nil
		} else {
			return xacAxiomThmNameOkLoop(s, alWrap((i + 1)), n)
		}
	}
}

// Check whether a continuation line starts with horizontal whitespace and holds non-whitespace content.
// local
func xacAxiomContLineP(line string) bool {
	return ((alLen(line) > 0) &&
		((alAt(line, 0) == 32) || (alAt(line, 0) == 9)) &&
		(alLen(xacTrim(line)) > 0))
}

// Join bounded indented continuation lines from the opening '[' tail through the closing ']', failing closed on malformed wraps.
// local
func xacCollectAxiomBody(text string, seg string, pos int64, n int64, contRem int64, tname string, acc XacStrlist) XacResult[any] {
	nestedLb := xacStrFindFrom(seg, "[", 0)
	rb := xacStrFindFrom(seg, "]", 0)
	if (nestedLb >= 0) {
		return alCons(nil, alCat("malformed Lean axiom report: nested '[' in ", tname))
	} else if (rb >= 0) {
		if (!(alWrap((rb + 1)) == alLen(seg))) {
			return alCons(nil, alCat("malformed Lean axiom report: trailing text after ']' in ", tname))
		} else {
			body := bytesConcat(reverse(alCons(alSub(seg, 0, rb), acc)))
			return alCons(true, alCons(body, pos))
		}
	} else if (contRem <= 0) {
		return alCons(nil, alCat("malformed Lean axiom report: too many continuation lines in ", tname))
	} else if (pos >= n) {
		return alCons(nil, alCat("malformed Lean axiom report: unclosed '[' in ", tname))
	} else {
		nl2 := xacFindNl(text, pos, n)
		cln := alSub(text, pos, nl2)
		nxt2 := xacNextLinePos(text, nl2, n)
		if (!alTruthy(xacAxiomContLineP(cln))) {
			return alCons(nil, alCat("malformed Lean axiom report: unclosed '[' in ", tname))
		} else {
			return xacCollectAxiomBody(
				text,
				cln,
				nxt2,
				n,
				alWrap((contRem - 1)),
				tname,
				alCons("\n", alCons(seg, acc)),
			)
		}
	}
}

// Check whether a trimmed axiom token contains embedded ASCII whitespace (e.g. a missing comma).
// local
func xacHasWsLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xacWsByteP(alAt(s, i))) {
		return true
	} else {
		return xacHasWsLoop(s, alWrap((i + 1)), n)
	}
}

// Parse and validate a non-empty comma-separated Lean 4 axiom list against the allowed axiom whitelist.
func xacSplitCheckAxiomsLoop(s string, i int64, n int64, accOk bool) any {
	if (i > n) {
		return accOk
	} else {
		comma := xacStrFindFrom(s, ",", i)
		end := func() any { if (comma < 0) { return n }; return comma }()
		item := xacTrim(alSub(s, i, end))
		nxt := func() any { if (comma < 0) { return alWrap((n + 1)) }; return alWrap((comma + 1)) }()
		if (alLen(item) == 0) {
			return alCons(nil, "")
		} else if alTruthy(xacHasWsLoop(item, 0, alLen(item))) {
			return alCons(nil, " ")
		} else if alTruthy(xacAllowedAxiomP(item)) {
			return xacSplitCheckAxiomsLoop(s, nxt, n, true)
		} else {
			return alCons(nil, item)
		}
	}
}

// Extract the column-0 single-quoted theorem name ending at pos from a Lean 4 '#print axioms' output line.
func xacExtractQuotedThm(line string, pos int64) any {
	if ((pos <= 1) || (pos >= alLen(line)) || (!(alAt(line, 0) == 39)) || (!(alAt(line, pos) == 39))) {
		return nil
	} else {
		tname := alSub(line, 1, pos)
		if alTruthy(xacAxiomThmNameOkLoop(tname, 0, alLen(tname))) {
			return tname
		} else {
			return nil
		}
	}
}

// Parse all '#print axioms' lines (including bounded multi-line wrapped lists) from Lean 4 output, rejecting malformed reports or forbidden axioms.
func xacScanAxiomLines(text string, i int64, n int64, reported XacStrset) XacResult[any] {
	if (i >= n) {
		return alCons(true, reported)
	} else {
		nl := xacFindNl(text, i, n)
		line := alSub(text, i, nl)
		nxt := xacNextLinePos(text, nl, n)
		depPos := xacStrFindFrom(line, "' depends on axioms: [", 0)
		noaxPos := xacStrFindFrom(line, "' does not depend on any axioms", 0)
		if (alLen(xacTrim(line)) == 0) {
			return xacScanAxiomLines(text, nxt, n, reported)
		} else if (depPos >= 0) {
			tname := xacExtractQuotedThm(line, depPos)
			if (tname == nil) {
				return alCons(nil, alCat("malformed Lean axiom report: ", line))
			} else {
				return xacLetOk(
					(collected(
						xacCollectAxiomBody(
							text,
							alSub(line, alWrap((depPos + 22)), alLen(line)),
							nxt,
							n,
							8,
							tname,
							nil,
						),
					))(),
					func() any {
						axBody := alHead(collected)
						nextI := alTail(collected)
						chk := xacSplitCheckAxiomsLoop(axBody, 0, alLen(axBody), nil)
						if (!(alEq(chk, true))) {
							if (pairp(chk) && (alLen(alTail(chk)) == 0)) {
								return alCons(nil, alCat("malformed Lean axiom report: empty axiom entry in ", tname))
							} else if (pairp(chk) && alEqual(alTail(chk), " ")) {
								return alCons(nil, alCat("malformed Lean axiom report: missing comma in ", tname))
							} else {
								return alCons(nil, alCat("forbidden Lean axiom in ", tname, ": ", func() any { if pairp(chk) { return alTail(chk) }; return axBody }()))
							}
						} else {
							return xacScanAxiomLines(text, nextI, n, alPut(reported, tname, true))
						}
					}(),
				)
			}
		} else if (noaxPos >= 0) {
			tname := xacExtractQuotedThm(line, noaxPos)
			if ((tname == nil) || (!(alWrap((noaxPos + 31)) == alLen(line)))) {
				return alCons(nil, alCat("malformed Lean axiom report: ", line))
			} else {
				return xacScanAxiomLines(text, nxt, n, alPut(reported, tname, true))
			}
		} else {
			return alCons(nil, alCat("malformed Lean axiom report: ", line))
		}
	}
}

// Verify that every expected theorem in mod-name appeared in Lean 4's '#print axioms' output.
func xacCheckAllThmsReported(modName string, thmNames XacStrlist, reported XacStrset) XacResult[any] {
	if (thmNames == nil) {
		return alCons(true, nil)
	} else {
		full := alCat(modName, ".", alHead(thmNames))
		if alHas(reported, full) {
			return xacCheckAllThmsReported(modName, alTail(thmNames), reported)
		} else {
			return alCons(nil, alCat("missing Lean #print axioms verification for ", full))
		}
	}
}

// Confirm Lean 4 reported axioms for every theorem and depended only on whitelisted kernel axioms.
func xacVerifyAxiomsOutput(fullK string, modName string, thmNames XacStrlist) XacResult[any] {
	return xacLetOk(
		(reported(xacScanAxiomLines(fullK, 0, alLen(fullK), map[any]any{})))(),
		xacCheckAllThmsReported(modName, thmNames, reported),
	)
}

// Kernel-check alien_opt_rules.lean and the emitted AlienOptCert Lean certificate with zero sorry/warnings/forbidden axioms.
// !caps: (!fs-ro !exec !try)
func xacVerifyOptCert(leanExe string, optDir string, selfDir string, expectedRw int64) XacResult[any] {
	certPath := xacPathJoin(optDir, "opt_cert.lean")
	if (!alTruthy(xacRegularFileP(certPath))) {
		return alCons(nil, "alien-opt did not emit Lean proof certificate")
	} else {
		certTxt := readFile(certPath)
		toks := xacLeanScanTokens(certTxt)
		thmNames := alAt(toks, 1)
		thmCnt := xacProperListLenLoop(thmNames, 0)
		soundCnt := xacCountOptSoundThms(thmNames, 0)
		forb := alAt(toks, 2)
		modName := alAt(toks, 3)
		if (!(forb == nil)) {
			return alCons(nil, alCat("alien-opt Lean certificate contains forbidden token (", alHead(forb), ")"))
		} else if (!(alEqual(modName, "AlienOptCert"))) {
			return alCons(nil, alCat("alien-opt Lean certificate has unexpected namespace: ", modName))
		} else if ((!(alTruthy(xacStrListContainsP(thmNames, "opt_cert_laws_certified")))) ||
			(!(alTruthy(xacStrListContainsP(thmNames, "opt_cert_steps_certified"))))) {
			return alCons(nil, "alien-opt Lean certificate missing opt_cert_laws_certified / opt_cert_steps_certified")
		} else if ((thmCnt < (2 + expectedRw)) || (soundCnt < expectedRw)) {
			return alCons(nil, alCat("alien-opt Lean certificate incomplete: opt_theorems=", alStr(thmCnt), " (opt_*_sound=", alStr(soundCnt), "), required >= ", alStr((2 + expectedRw)), " for rewritten=", alStr(expectedRw)))
		} else {
			rulesPath := xacResolveOptRulesLean(selfDir)
			if (rulesPath == nil) {
				return alCons(nil, "bench/verify/alien_opt_rules.lean not found (required for --verify --opt)")
			} else {
				rulesToks := xacLeanScanTokens(readFile(rulesPath))
				rulesThms := alAt(rulesToks, 1)
				rulesForb := alAt(rulesToks, 2)
				rulesMod := alAt(rulesToks, 3)
				if (!(rulesForb == nil)) {
					return alCons(nil, alCat("alien_opt_rules.lean contains forbidden token (", alHead(rulesForb), ")"))
				} else if ((!(alEqual(rulesMod, "AlienOptRules"))) || (rulesThms == nil)) {
					return alCons(nil, alCat("alien_opt_rules.lean missing AlienOptRules theorems (mod=", rulesMod, ")"))
				} else {
					rulesDir := xacDirname(rulesPath)
					oleanPath := xacPathJoin(optDir, "alien_opt_rules.olean")
					exR := sysExec([]any{leanExe, "-R", rulesDir, "-o", oleanPath, rulesPath}, "")
					rcR := nth(0, exR)
					outR := nth(1, exR)
					errR := nth(2, exR)
					fullR := alCat(outR, "\n", errR)
					btSorry := alCat("uses ", bytesByte(96), "sorry", bytesByte(96))
					if ((!(rcR == 0)) || (!alTruthy(xacRegularFileP(oleanPath)))) {
						return alCons(nil, xacPickLeanErrMsg(outR, errR, "Lean 4 compilation of alien_opt_rules.lean failed"))
					} else if (alTruthy(xacStrContainsP(fullR, "sorryAx")) ||
						alTruthy(xacStrContainsP(fullR, "uses 'sorry'")) ||
						alTruthy(xacStrContainsP(fullR, btSorry))) {
						return alCons(nil, "alien_opt_rules.lean output references sorryAx/sorry")
					} else if alTruthy(xacHasLeanWarningP(fullR)) {
						return alCons(nil, xacPickLeanErrMsg(outR, errR, "alien_opt_rules.lean emitted a Lean 4 warning"))
					} else {
						return xacLetOkWith(
							e(alCons(nil, alCat("alien_opt_rules.lean axiom check failed: ", e))),
							(_rules(xacVerifyAxiomsOutput(fullR, rulesMod, rulesThms)))(),
							func() any {
								exC := sysExec([]any{"/usr/bin/env", alCat("LEAN_PATH=", optDir), leanExe, certPath}, "")
								rcC := nth(0, exC)
								outC := nth(1, exC)
								errC := nth(2, exC)
								fullC := alCat(outC, "\n", errC)
								if (!(rcC == 0)) {
									return alCons(nil, xacPickLeanErrMsg(outC, errC, "Lean 4 kernel verification of alien-opt certificate failed"))
								} else if (alTruthy(xacStrContainsP(fullC, "sorryAx")) ||
									alTruthy(xacStrContainsP(fullC, "uses 'sorry'")) ||
									alTruthy(xacStrContainsP(fullC, btSorry))) {
									return alCons(nil, "alien-opt Lean certificate output references sorryAx/sorry")
								} else if alTruthy(xacHasLeanWarningP(fullC)) {
									return alCons(nil, xacPickLeanErrMsg(outC, errC, "alien-opt Lean certificate emitted a Lean 4 warning"))
								} else {
									return xacLetOkWith(
										e(alCons(nil, alCat("alien-opt certificate axiom check failed: ", e))),
										(_ax(xacVerifyAxiomsOutput(fullC, modName, thmNames)))(),
										alCons(true, thmCnt),
									)
								}
							}(),
						)
					}
				}
			}
		}
	}
}

// Fingerprint the verified source with SHA-256 and print the --verify success report in JSON or text format.
// !caps: (!io !fs !exec)
func xacEmitVerifyOk(opts XacOpts, path string, source string, contracts int64, theorems int64, optThms int64, leanLines int64, t0 int64) int64 {
	hashLine := xacMacroDigest(readFile(source))
	ms := xacFormatMs((sysTimeNs() - t0))
	if (alLen(hashLine) < 64) {
		return xacErrOpts(opts, "verify", "could not fingerprint checked source", 1, t0)
	} else {
		digest := alSub(hashLine, 0, 64)
		if alTruthy(alGet(opts, "json")) {
			print(
				bytesConcat(
					[]any{
						"{\"ok\":true,\"stage\":\"verify\",\"file\":",
						xacJsonStr(path),
						",\"source_sha256\":",
						xacJsonStr(digest),
						",\"optimized_contracts_checked\":",
						func() any { if alTruthy(alGet(opts, "opt")) { return "true" }; return "false" }(),
						",\"pure\":true,\"caps\":\"none\",\"lean_exit\":0,\"contracts\":",
						alStr(contracts),
						",\"theorems\":",
						alStr(theorems),
						func() any { if (optThms > 0) { return alCat(",\"opt_theorems\":", alStr(optThms)) }; return "" }(),
						",\"sorry\":0,\"lean_lines\":",
						alStr(leanLines),
						",\"ms\":",
						ms,
						"}",
					},
				),
			)
		} else {
			print(alCat("[VERIFIED] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, Lean 4 kernel exit=0", ", contracts=", alStr(contracts), ", theorems=", alStr(theorems), func() any { if (optThms > 0) { return alCat(", opt_theorems=", alStr(optThms)) }; return "" }(), ", sorry=0 (", alStr(leanLines), " lines) in ", ms, " ms"))
		}
		return 0
	}
}

// Extract the (module-helper-pruned) source via alien-lean, check forbidden tokens and theorem counts, append #print axioms, and run the Lean 4 kernel.
// !caps: (!io !fs !exec !try)
func xacVerifyLeanKernel(opts XacOpts, fileP string, leanBin string, leanExe string, workSrc string, libs XacStrset, contractsCnt int64, lawsCnt int64, optThms int64, t0 int64, emitOk bool) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "verify", e, 1, t0)),
		leanDir(xacMktempDir("xa_ver_lean"))(),
		func() any {
			tmpLean := xacPathJoin(leanDir, "verify.lean")
			pr := xacPruneVerifyFile(workSrc, libs, leanDir, "lean_input")
			exGen := func() any { if alTruthy(alHead(pr)) { return sysExec([]any{leanBin, "--file", alTail(pr), "--out", tmpLean, "--stats"}, "") }; return []any{1, "", alTail(pr)} }()
			rcGen := nth(0, exGen)
			outGen := nth(1, exGen)
			errGen := nth(2, exGen)
			if ((!(rcGen == 0)) || (!alTruthy(xacRegularFileP(tmpLean)))) {
				xacRmTempDir(leanDir)
				return xacErrOpts(
					opts,
					"verify",
					xacPickErrMsg(outGen, errGen, "alien-lean failed"),
					func() any { if (rcGen == 0) { return 1 }; return xacNormRc(rcGen) }(),
					t0,
				)
			} else {
				leanTxt := readFile(tmpLean)
				toks := xacLeanScanTokens(leanTxt)
				thmNames := alAt(toks, 1)
				theorems := xacCountUserThms(thmNames, 0)
				specTheorems := xacCountSpecThms(thmNames, 0)
				lawTheorems := xacCountLawThms(thmNames, 0)
				specLawTheorems := xacCountSpecOrLawThms(thmNames, 0)
				forb := alAt(toks, 2)
				modName := alAt(toks, 3)
				leanLines := xacCountLines(leanTxt)
				if (!(forb == nil)) {
					xacRmTempDir(leanDir)
					return xacErrOpts(
						opts,
						"verify",
						alCat("Lean proof contains forbidden construct (", alHead(forb), "): sorry/admit/sorryAx/axiom/opaque/unsafe/implemented_by/extern/partial/native_decide are disallowed"),
						1,
						t0,
					)
				} else if (specTheorems < contractsCnt) {
					xacRmTempDir(leanDir)
					return xacErrOpts(
						opts,
						"verify",
						alCat("Lean proof count (", alStr(specTheorems), ") < declared contracts (", alStr(contractsCnt), ")"),
						1,
						t0,
					)
				} else if (lawTheorems < lawsCnt) {
					xacRmTempDir(leanDir)
					return xacErrOpts(
						opts,
						"verify",
						alCat("Lean law proof count (", alStr(lawTheorems), ") < declared laws (", alStr(lawsCnt), ")"),
						1,
						t0,
					)
				} else if (specLawTheorems < (contractsCnt + lawsCnt)) {
					xacRmTempDir(leanDir)
					return xacErrOpts(
						opts,
						"verify",
						alCat("Lean spec+law proof count (", alStr(specLawTheorems), ") < declared contracts + laws (", alStr((contractsCnt + lawsCnt)), ")"),
						1,
						t0,
					)
				} else {
					if (!(thmNames == nil)) {
						axCmds := xacBuildPrintAxiomsLoop(modName, thmNames, nil)
						writeFile(tmpLean, alCat(leanTxt, "\n", axCmds))
					}
					exK := sysExec([]any{leanExe, tmpLean}, "")
					rcK := nth(0, exK)
					outK := nth(1, exK)
					errK := nth(2, exK)
					xacRmTempDir(leanDir)
					if (!(rcK == 0)) {
						return xacErrOpts(
							opts,
							"verify",
							xacPickLeanErrMsg(outK, errK, "Lean 4 kernel verification failed"),
							xacNormRc(rcK),
							t0,
						)
					} else {
						btSorry := alCat("uses ", bytesByte(96), "sorry", bytesByte(96))
						fullK := alCat(outK, "\n", errK)
						if (alTruthy(xacStrContainsP(fullK, "sorryAx")) ||
							alTruthy(xacStrContainsP(fullK, "uses 'sorry'")) ||
							alTruthy(xacStrContainsP(fullK, btSorry))) {
							return xacErrOpts(opts, "verify", "Lean 4 verification output references sorryAx/sorry", 1, t0)
						} else if alTruthy(xacHasLeanWarningP(fullK)) {
							return xacErrOpts(
								opts,
								"verify",
								xacPickLeanErrMsg(outK, errK, "Lean 4 verification emitted a warning"),
								1,
								t0,
							)
						} else {
							return xacLetOkWith(
								e(xacErrOpts(opts, "verify", e, 1, t0)),
								(_ax(xacVerifyAxiomsOutput(fullK, modName, thmNames)))(),
								func() any { if alTruthy(emitOk) { return xacEmitVerifyOk(opts, fileP, workSrc, contractsCnt, theorems, optThms, leanLines, t0) }; return 0 }(),
							)
						}
					}
				}
			}
		}(),
	)
}

// Project out proof laws, pure-compile with --caps none, and run Lean 4 kernel verification on a snapshot.
// !caps: (!io !fs !exec !try)
func xacVerifyFile(opts XacOpts, compiler string, leanBin string, leanExe string, source string, libs XacStrset, label string, dir string, contractsCnt int64, optThms int64, t0 int64, emitOk bool) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "verify", e, 1, t0)),
		(runtimeSource(xacVerifyRuntimeSource(source, dir)))(),
		func() any {
			tmpBin := xacPathJoin(dir, "verify_bin")
			optsPure := alDel(alPut(alPut(opts, "caps", "none"), "file", alHead(runtimeSource)), "manifest")
			_ = xacSafeUnlink(tmpBin)
			ex := xacRunElfCompile(optsPure, compiler, tmpBin)
			rc := alHead(ex)
			if ((!(rc == 0)) || (!alTruthy(xacRegularFileP(tmpBin)))) {
				return xacErrOpts(
					opts,
					"verify",
					xacPickErrMsg(alHead(alTail(ex)), nth(2, ex), "pure compilation failed"),
					func() any { if (rc == 0) { return 1 }; return xacNormRc(rc) }(),
					t0,
				)
			} else {
				return xacVerifyLeanKernel(
					opts,
					label,
					leanBin,
					leanExe,
					source,
					libs,
					contractsCnt,
					alTail(runtimeSource),
					optThms,
					t0,
					emitOk,
				)
			}
		}(),
	)
}

// Snapshot input source, count contracts, and run --verify (certifying alien-opt + both optimized and original snapshots if --opt).
// !caps: (!io !fs !exec !try)
func xacVerifySnapshot(opts XacOpts, selfDir string, compiler string, leanBin string, leanExe string, srcFile string, libs XacStrset, origLabel string, dir string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "verify", e, 1, t0)),
		srcBytes(xacTryReadFile(srcFile))(),
		func() any {
			source := xacPathJoin(dir, "source.aln")
			_ = writeFile(source, srcBytes)
			return xacLetOkWith(
				e(xacErrOpts(opts, "verify", e, 1, t0)),
				contractsCnt(xacCountContractsFile(source))(),
				func() any {
					if (alGet(opts, "opt") == nil) {
						return xacVerifyFile(
							opts,
							compiler,
							leanBin,
							leanExe,
							source,
							libs,
							origLabel,
							dir,
							contractsCnt,
							0,
							t0,
							true,
						)
					} else {
						return xacLetOkWith(
							e(xacErrOpts(opts, "verify", e, 1, t0)),
							(optInfo(xacRunOptForVerify(opts, selfDir, source)))(),
							func() any {
								optPair := alAt(optInfo, 0)
								optRw := alAt(optInfo, 1)
								return xacLetOkWith(
									e(
										func() any {
											xacCleanupOptPair(optPair)
											return xacErrOpts(opts, "verify", e, 1, t0)
										}(),
									),
									(optThms(xacVerifyOptCert(leanExe, alHead(optPair), selfDir, optRw)))(),
									func() any {
										rc := xacVerifyFile(
											opts,
											compiler,
											leanBin,
											leanExe,
											alTail(optPair),
											libs,
											origLabel,
											dir,
											contractsCnt,
											optThms,
											t0,
											nil,
										)
										xacCleanupOptPair(optPair)
										if (rc == 0) {
											return xacVerifyFile(
												opts,
												compiler,
												leanBin,
												leanExe,
												source,
												libs,
												origLabel,
												dir,
												contractsCnt,
												optThms,
												t0,
												true,
											)
										} else {
											return rc
										}
									}(),
								)
							}(),
						)
					}
				}(),
			)
		}(),
	)
}

// Run alien-opt for --verify-native --opt and independently prove equivalence via alien-verify --equiv-orig.
// !caps: (!io !fs !exec !try)
func xacRunOptForVerifyNative(opts XacOpts, selfDir string, verifyBin string, srcPath string) XacResult[any] {
	if (!(alGet(opts, "opt-laws") == nil)) {
		return alCons(nil, "--verify-native --opt does not allow --opt-laws (custom uncertified rewrite laws are disallowed)")
	} else {
		return xacLetOk(
			(optBin(xacResolveOptBin(opts, selfDir)))(tmpDir(xacMktempDir("xa_cli_optn"))),
			func() any {
				tmpOpt := xacPathJoin(tmpDir, "opt.aln")
				snapOpt := xacPathJoin(tmpDir, "opt_snap.aln")
				wantStats := alGet(opts, "opt-stats")
				cmd := []any{optBin, "--file", srcPath, "--out", tmpOpt, "--stats", "--equiv-orig"}
				ex := sysExec(cmd, "")
				rc := nth(0, ex)
				out := nth(1, ex)
				err := nth(2, ex)
				if ((!(rc == 0)) || (!alTruthy(xacRegularFileP(tmpOpt))) || alTruthy(xacSymlinkP(tmpOpt))) {
					xacRmTempDir(tmpDir)
					if (alGet(opts, "json") == nil) {
						xacForwardIo(out, err)
					}
					return alCons(nil, func() any { if alTruthy(alGet(opts, "json")) { return xacPickErrMsg(out, err, "alien-opt proof-carrying optimization failed") }; return "alien-opt proof-carrying optimization failed" }())
				} else {
					_snap := writeFile(snapOpt, readFile(tmpOpt))
					_unlk := xacSafeUnlink(tmpOpt)
					combined := alCat(out, "\n", err)
					rw := xacExtractStatUintLast(combined, "rewritten=")
					vf := xacExtractStatUintLast(combined, "verified=")
					if ((rw == nil) || (vf == nil) || (!(rw == vf))) {
						xacRmTempDir(tmpDir)
						return alCons(nil, alCat("alien-opt rewrite verification failed (rewritten=", func() any { if (rw == nil) { return "missing" }; return alStr(rw) }(), ", verified=", func() any { if (vf == nil) { return "missing" }; return alStr(vf) }(), ")"))
					} else {
						exEq := sysExec([]any{verifyBin, "--equiv-orig", srcPath, "--file", snapOpt, "--stats"}, "")
						rcEq := nth(0, exEq)
						outEq := nth(1, exEq)
						errEq := nth(2, exEq)
						combEq := alCat(outEq, "\n", errEq)
						eqRw := xacExtractStatUintLast(combEq, "rewritten=")
						eqCerts := xacExtractStatUintLast(combEq, "kernel_certs=")
						if ((!(rcEq == 0)) || (eqRw == nil) || (eqCerts == nil)) {
							xacRmTempDir(tmpDir)
							return alCons(nil, xacPickErrMsg(outEq, errEq, "alien-verify optimizer equivalence proof failed"))
						} else if (!(rw == eqRw)) {
							xacRmTempDir(tmpDir)
							return alCons(nil, alCat("alien-opt rewrite count mismatch (opt reported rewritten=", alStr(rw), ", verifier observed rewritten=", alStr(eqRw), ")"))
						} else if ((eqRw > 0) && (eqCerts == 0)) {
							xacRmTempDir(tmpDir)
							return alCons(nil, "alien-verify optimizer equivalence produced 0 kernel certificates for rewritten defuns")
						} else {
							if (alTruthy(wantStats) && (alGet(opts, "json") == nil)) {
								xacWriteStdout(out)
								xacWriteStderr(err)
							}
							return alCons(true, []any{alCons(tmpDir, snapOpt), eqRw, eqCerts})
						}
					}
				}
			}(),
		)
	}
}

// Fingerprint the verified source with SHA-256 and print the --verify-native success report in JSON or text format.
// !caps: (!io !fs !exec)
func xacEmitVerifyNativeOk(opts XacOpts, path string, source string, contracts int64, specs int64, laws int64, vcs int64, certs int64, optRw int64, optCerts int64, t0 int64) int64 {
	hashLine := xacMacroDigest(readFile(source))
	ms := xacFormatMs((sysTimeNs() - t0))
	if (alLen(hashLine) < 64) {
		return xacErrOpts(opts, "verify-native", "could not fingerprint checked source", 1, t0)
	} else {
		digest := alSub(hashLine, 0, 64)
		if alTruthy(alGet(opts, "json")) {
			print(
				bytesConcat(
					[]any{
						"{\"ok\":true,\"stage\":\"verify-native\",\"backend\":\"native\",\"file\":",
						xacJsonStr(path),
						",\"source_sha256\":",
						xacJsonStr(digest),
						",\"optimized_contracts_checked\":",
						func() any { if alTruthy(alGet(opts, "opt")) { return "true" }; return "false" }(),
						",\"pure\":true,\"caps\":\"none\",\"contracts\":",
						alStr(contracts),
						",\"specs\":",
						alStr(specs),
						",\"laws\":",
						alStr(laws),
						",\"vcs\":",
						alStr(vcs),
						",\"kernel_certs\":",
						alStr(certs),
						func() any { if (optRw > 0) { return alCat(",\"opt_rewrites_verified\":", alStr(optRw)) }; return "" }(),
						func() any { if alTruthy(alGet(opts, "opt")) { return alCat(",\"opt_equiv_verified\":true,\"opt_equiv_certs\":", alStr(optCerts)) }; return "" }(),
						",\"ms\":",
						ms,
						"}",
					},
				),
			)
		} else {
			print(alCat("[VERIFIED-NATIVE] ", path, " (SHA-256 ", digest, ")", ": pure --caps none OK, native kernel exit=0", ", contracts=", alStr(contracts), ", specs=", alStr(specs), ", laws=", alStr(laws), ", vcs=", alStr(vcs), ", kernel_certs=", alStr(certs), func() any { if (optRw > 0) { return alCat(", opt_verified=", alStr(optRw)) }; return "" }(), func() any { if alTruthy(alGet(opts, "opt")) { return alCat(", opt_equiv_certs=", alStr(optCerts)) }; return "" }(), " in ", ms, " ms"))
		}
		return 0
	}
}

// Pure-compile projected runtime source with --caps none and invoke alien-verify on the module-helper-pruned source, checking spec/law/VC/cert counts.
// !caps: (!io !fs !exec !try)
func xacVerifyNativeFile(opts XacOpts, compiler string, verifyBin string, source string, libs XacStrset, label string, dir string, contractsCnt int64, lawsCnt int64, optRw int64, optCerts int64, t0 int64, emitOk bool) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "verify-native", e, 1, t0)),
		(runtimeSource(xacVerifyRuntimeSource(source, dir)))(),
		func() any {
			tmpBin := xacPathJoin(dir, "verify_native_bin")
			optsPure := alDel(alPut(alPut(opts, "caps", "none"), "file", alHead(runtimeSource)), "manifest")
			_ = xacSafeUnlink(tmpBin)
			ex := xacRunElfCompile(optsPure, compiler, tmpBin)
			rc := alHead(ex)
			if ((!(rc == 0)) || (!alTruthy(xacRegularFileP(tmpBin)))) {
				return xacErrOpts(
					opts,
					"verify-native",
					xacPickErrMsg(alHead(alTail(ex)), nth(2, ex), "pure compilation failed"),
					func() any { if (rc == 0) { return 1 }; return xacNormRc(rc) }(),
					t0,
				)
			} else {
				pr := xacPruneVerifyFile(source, libs, dir, "native_input")
				exV := func() any { if alTruthy(alHead(pr)) { return sysExec([]any{verifyBin, "--file", alTail(pr), "--stats"}, "") }; return []any{1, "", alTail(pr)} }()
				rcV := nth(0, exV)
				outV := nth(1, exV)
				errV := nth(2, exV)
				if (!(rcV == 0)) {
					return xacErrOpts(
						opts,
						"verify-native",
						xacPickErrMsg(outV, errV, "alien-verify failed"),
						xacNormRc(rcV),
						t0,
					)
				} else {
					combined := alCat(outV, "\n", errV)
					specs := xacExtractStatUint(combined, "specs=")
					laws := xacExtractStatUint(combined, "laws=")
					vcs := xacExtractStatUint(combined, "vcs=")
					certs := xacExtractStatUint(combined, "kernel_certs=")
					if ((specs == nil) || (laws == nil) || (vcs == nil) || (certs == nil)) {
						return xacErrOpts(opts, "verify-native", "alien-verify did not emit verifiable stats", 1, t0)
					} else if (specs < contractsCnt) {
						return xacErrOpts(
							opts,
							"verify-native",
							alCat("native verifier spec count (", alStr(specs), ") < declared contracts (", alStr(contractsCnt), ")"),
							1,
							t0,
						)
					} else if (laws < lawsCnt) {
						return xacErrOpts(
							opts,
							"verify-native",
							alCat("native verifier law count (", alStr(laws), ") < declared laws (", alStr(lawsCnt), ")"),
							1,
							t0,
						)
					} else if alTruthy(emitOk) {
						return xacEmitVerifyNativeOk(
							opts,
							label,
							source,
							contractsCnt,
							specs,
							laws,
							vcs,
							certs,
							optRw,
							optCerts,
							t0,
						)
					} else {
						return 0
					}
				}
			}
		}(),
	)
}

// Snapshot input source, count specs/laws, and run native certification (verifying both optimized and original when --opt is set).
// !caps: (!io !fs !exec !try)
func xacVerifyNativeSnapshot(opts XacOpts, selfDir string, compiler string, verifyBin string, srcFile string, libs XacStrset, origLabel string, dir string, t0 int64) int64 {
	return xacLetOkWith(
		e(xacErrOpts(opts, "verify-native", e, 1, t0)),
		srcBytes(xacTryReadFile(srcFile))(),
		func() any {
			source := xacPathJoin(dir, "source.aln")
			_ = writeFile(source, srcBytes)
			return xacLetOkWith(
				e(xacErrOpts(opts, "verify-native", e, 1, t0)),
				counts(xacCountNativeSpecsAndLawsFile(source))(),
				func() any {
					contractsCnt := alHead(counts)
					lawsCnt := alTail(counts)
					if (alGet(opts, "opt") == nil) {
						return xacVerifyNativeFile(
							opts,
							compiler,
							verifyBin,
							source,
							libs,
							origLabel,
							dir,
							contractsCnt,
							lawsCnt,
							0,
							0,
							t0,
							true,
						)
					} else {
						return xacLetOkWith(
							e(xacErrOpts(opts, "verify-native", e, 1, t0)),
							(optInfo(xacRunOptForVerifyNative(opts, selfDir, verifyBin, source)))(),
							func() any {
								optPair := alAt(optInfo, 0)
								optRw := alAt(optInfo, 1)
								optCerts := alAt(optInfo, 2)
								rc := xacVerifyNativeFile(
									opts,
									compiler,
									verifyBin,
									alTail(optPair),
									libs,
									origLabel,
									dir,
									contractsCnt,
									lawsCnt,
									optRw,
									optCerts,
									t0,
									nil,
								)
								xacCleanupOptPair(optPair)
								if (rc == 0) {
									return xacVerifyNativeFile(
										opts,
										compiler,
										verifyBin,
										source,
										libs,
										origLabel,
										dir,
										contractsCnt,
										lawsCnt,
										optRw,
										optCerts,
										t0,
										true,
									)
								} else {
									return rc
								}
							}(),
						)
					}
				}(),
			)
		}(),
	)
}

// Whitelist option keys permitted alongside --verify-native.
func xacVerifyNativeAllowedKeyP(k string) bool {
	return (alEqual(k, "lean-out-flag") ||
		alEqual(k, "verify-native") ||
		alEqual(k, "verify") ||
		alEqual(k, "native") ||
		alEqual(k, "file") ||
		alEqual(k, "orig-file") ||
		alEqual(k, "caps") ||
		alEqual(k, "opt") ||
		alEqual(k, "opt-bin") ||
		alEqual(k, "opt-stats") ||
		alEqual(k, "verify-bin") ||
		alEqual(k, "compiler") ||
		alEqual(k, "lib-dir") ||
		alEqual(k, "no-macro-cache") ||
		alEqual(k, "json") ||
		alEqual(k, "o2") ||
		alEqual(k, "o1-set") ||
		alEqual(k, "strict-types"))
}

// Find the first active CLI option key incompatible with --verify-native.
func xacVerifyNativeBadKey(ks XacStrlist, opts XacOpts) any {
	return xacFindBadOptKey(ks, opts, xacVerifyNativeAllowedKeyP)
}

// Validate that --verify-native is not combined with disallowed laws, manifests, capabilities, or flags.
func xacVerifyNativeConflictErr(opts XacOpts) any {
	if alTruthy(alGet(opts, "no-typecheck")) {
		return "--verify-native cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program"
	} else if alTruthy(alGet(opts, "opt-laws")) {
		return "--verify-native requires built-in optimizer laws"
	} else if (!(alGet(opts, "manifest") == nil)) {
		return "--verify-native does not support --aln-manifest (use --file <path>)"
	} else if ((!(alGet(opts, "caps") == nil)) && (!(alEqual(alGet(opts, "caps"), "none")))) {
		return "--verify-native requires --caps none (or omit --caps)"
	} else if ((alGet(opts, "opt") == nil) &&
		((!(alGet(opts, "opt-bin") == nil)) || alTruthy(alGet(opts, "opt-stats")))) {
		return "--verify-native: --opt-bin and --opt-stats require --opt"
	} else {
		badk := xacVerifyNativeBadKey(mapKeys(opts), opts)
		if (badk == nil) {
			return nil
		} else {
			return alCat("--verify-native cannot be combined with ", xacFlagForKey(opts, badk))
		}
	}
}

// Handle --verify-native / --verify --native: bundle imports, expand macros, resolve tools, and verify in a temp dir.
// !caps: (!io !fs !exec !try)
func xacDoVerifyNative(opts XacOpts, selfDir string, t0 int64) int64 {
	fileP := alGet(opts, "file")
	confErr := xacVerifyNativeConflictErr(opts)
	if (!(confErr == nil)) {
		return xacErrOpts(opts, "verify-native", confErr, 1, t0)
	} else if (fileP == nil) {
		return xacErrOpts(opts, "verify-native", "--verify-native requires --file <path>", 1, t0)
	} else if (!alTruthy(xacRegularFileP(fileP))) {
		return xacErrOpts(opts, "verify-native", alCat("input file not found: ", fileP), 1, t0)
	} else {
		return xacLetTagged(
			e(xacErrOpts(opts, "verify-native", e, 1, t0)),
			alSym("bundled"),
			workSrc0,
			bpair,
			xacPrepareBundledFile(opts, fileP, selfDir),
			xacLetTagged(
				e(
					func() any {
						xacCleanupBundle(bpair)
						return xacErrOpts(opts, "verify-native", e, 1, t0)
					}(),
				),
				alSym("expanded"),
				workSrc,
				mpair,
				xacMaybeExpandMacros(opts, selfDir, workSrc0, bpair),
				xacLetOkWith(
					e(
						func() any {
							xacCleanupMac(mpair)
							xacCleanupBundle(bpair)
							return xacErrOpts(opts, "verify-native", e, 1, t0)
						}(),
					),
					(compiler(xacResolveCompiler(opts, selfDir)))(
						verifyBin(xacResolveVerifyBin(opts, selfDir)),
						td(xacMktempDir("xa_verify_nat")),
					),
					func() any {
						rc := xacVerifyNativeSnapshot(
							opts,
							selfDir,
							compiler,
							verifyBin,
							workSrc,
							xacVerifyLibMods(workSrc0, bpair),
							xacOrigLabel(opts, "file"),
							td,
							t0,
						)
						xacRmTempDir(td)
						xacCleanupMac(mpair)
						xacCleanupBundle(bpair)
						return rc
					}(),
				),
			),
		)
	}
}

// Handle --verify: route --native to alien-verify, otherwise validate flags, locate Lean 4, and run full Lean kernel verification.
// !caps: (!io !fs !exec !try)
func xacDoVerify(opts XacOpts, selfDir string, t0 int64) int64 {
	if alTruthy(alGet(opts, "native")) {
		return xacDoVerifyNative(opts, selfDir, t0)
	} else {
		fileP := alGet(opts, "file")
		if alTruthy(alGet(opts, "no-typecheck")) {
			return xacErrOpts(
				opts,
				"verify",
				"--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program",
				1,
				t0,
			)
		} else if (!(alGet(opts, "manifest") == nil)) {
			return xacErrOpts(
				opts,
				"verify",
				"--verify does not support --aln-manifest (use --file <path>)",
				1,
				t0,
			)
		} else if (fileP == nil) {
			return xacErrOpts(opts, "verify", "--verify requires --file <path>", 1, t0)
		} else if (!alTruthy(xacRegularFileP(fileP))) {
			return xacErrOpts(opts, "verify", alCat("input file not found: ", fileP), 1, t0)
		} else if alTruthy(xacNonX64TargetP(opts)) {
			return xacErrOpts(
				opts,
				"verify",
				alCat("--verify does not support --target ", alGet(opts, "target")),
				1,
				t0,
			)
		} else if (!(alGet(opts, "xao-cache") == nil)) {
			return xacErrOpts(opts, "verify", "--verify does not support --xao-cache", 1, t0)
		} else if ((!(alGet(opts, "caps") == nil)) && (!(alEqual(alGet(opts, "caps"), "none")))) {
			return xacErrOpts(opts, "verify", "--verify requires --caps none (or omit --caps)", 1, t0)
		} else if alTruthy(alGet(opts, "opt-laws")) {
			return xacErrOpts(opts, "verify", "--verify requires built-in optimizer laws", 1, t0)
		} else {
			return xacLetTagged(
				e(xacErrOpts(opts, "verify", e, 1, t0)),
				alSym("bundled"),
				workSrc0,
				bpair,
				xacPrepareBundledFile(opts, fileP, selfDir),
				xacLetTagged(
					e(
						func() any {
							xacCleanupBundle(bpair)
							return xacErrOpts(opts, "verify", e, 1, t0)
						}(),
					),
					alSym("expanded"),
					workSrc,
					mpair,
					xacMaybeExpandMacros(opts, selfDir, workSrc0, bpair),
					xacLetOkWith(
						e(
							func() any {
								xacCleanupMac(mpair)
								xacCleanupBundle(bpair)
								return xacErrOpts(opts, "verify", e, 1, t0)
							}(),
						),
						(compiler(xacResolveCompiler(opts, selfDir)))(leanBin(xacResolveLeanBin(opts, selfDir))),
						func() any {
							leanExe := xacProbeLeanExe()
							if (leanExe == nil) {
								xacCleanupMac(mpair)
								xacCleanupBundle(bpair)
								return xacErrOpts(
									opts,
									"verify",
									"Lean 4 binary not found on PATH or $HOME/.local/lean4/bin/lean",
									1,
									t0,
								)
							} else {
								return xacLetOkWith(
									e(
										func() any {
											xacCleanupMac(mpair)
											xacCleanupBundle(bpair)
											return xacErrOpts(opts, "verify", e, 1, t0)
										}(),
									),
									td(xacMktempDir("xa_verify"))(),
									func() any {
										rc := xacVerifySnapshot(
											opts,
											selfDir,
											compiler,
											leanBin,
											leanExe,
											workSrc,
											xacVerifyLibMods(workSrc0, bpair),
											xacOrigLabel(opts, "file"),
											td,
											t0,
										)
										xacRmTempDir(td)
										xacCleanupMac(mpair)
										xacCleanupBundle(bpair)
										return rc
									}(),
								)
							}
						}(),
					),
				),
			)
		}
	}
}

// Return the 16 MiB cap enforced when snapshotting non-regular stream inputs (pipes, FIFOs, /dev/fd).
func xacInputCap() int64 {
	return 16777216
}

// Check whether a string is a 1..9-digit ASCII decimal file descriptor number.
func xacAllDigitsP(s string) bool {
	return ((alLen(s) > 0) && (alLen(s) <= 9) && alTruthy(xacAllDigitsLoop(s, 0, alLen(s))))
}

// Tail-recursively verify every byte in a string is an ASCII digit ('0'..'9').
func xacAllDigitsLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xacAllDigitsLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Test whether string s starts with literal prefix pfx.
func xacHasPrefixP(s string, pfx string) bool {
	return ((alLen(s) >= alLen(pfx)) && alEqual(alSub(s, 0, alLen(pfx)), pfx))
}

// Return (fd-or-nil . stat-or-nil) for p so callers can reuse the sys-stat tuple on ordinary regular files.
// local
// !caps: (!fs-ro !try)
func xacStreamFdWithStat(p string) struct{ Head any; Tail any } {
	if alEqual(p, "/dev/stdin") {
		return struct{ Head any; Tail any }{Head: "0", Tail: nil}
	} else if (alTruthy(xacHasPrefixP(p, "/dev/fd/")) && alTruthy(xacAllDigitsP(alSub(p, 8, alLen(p))))) {
		return struct{ Head any; Tail any }{Head: alSub(p, 8, alLen(p)), Tail: nil}
	} else if (alTruthy(xacHasPrefixP(p, "/proc/self/fd/")) &&
		alTruthy(xacAllDigitsP(alSub(p, 14, alLen(p))))) {
		return struct{ Head any; Tail any }{Head: alSub(p, 14, alLen(p)), Tail: nil}
	} else {
		st := xacTryStat(p)
		if ((!(st == nil)) &&
			(!(alTruthy(nth(3, st)))) &&
			alTruthy(func() any {
				ty := (nth(2, st) & 61440)
				return ((ty == 4096) || (ty == 8192) || (ty == 49152))
			}())) {
			return struct{ Head any; Tail any }{Head: "", Tail: st}
		} else {
			return struct{ Head any; Tail any }{Head: nil, Tail: st}
		}
	}
}

// fd paths are read through /proc/<our pid>/fd/N (the child sees its own fds
// on /dev/fd), everything is capped with head -c.
// !caps: !exec
func xacReadStream(p string, fdn string) XacResult[string] {
	cap_2 := xacInputCap()
	script := func() any { if (alLen(fdn) > 0) { return "exec /usr/bin/head -c \"$1\" \"/proc/$PPID/fd/$2\"" }; return "exec /usr/bin/head -c \"$1\" -- \"$2\"" }()
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			script,
			"_",
			alStr(alWrap((cap_2 + 1))),
			func() any { if (alLen(fdn) > 0) { return fdn }; return p }(),
		},
		"",
	)
	out := nth(1, ex)
	if (!(nth(0, ex) == 0)) {
		return alCons(nil, alCat("cannot read input ", p, ": ", xacTrim(nth(2, ex))))
	} else if (alLen(out) > cap_2) {
		return alCons(nil, alCat("input ", p, " exceeds ", alStr(cap_2), " byte limit"))
	} else {
		return alCons(true, out)
	}
}

// -> (ok . #(opts tmpdir file-st)) | (nil . (msg . tmpdir))
// Snapshot any non-regular stream inputs referenced by the listed CLI option keys into private temp files,
// returning any cached stat tuple for ordinary --file paths separately so opts stays pure CLI flags.
// !caps: (!fs !exec !try)
func xacMatKeys(keys XacStrlist, opts XacOpts, td any) XacResult[any] {
	return xacMatKeysSeen(keys, opts, td, map[any]any{}, nil)
}

// seen: map from normalized stream key to snapshot path so each distinct stream is read once
// and shared by every option that names it (a pipe cannot be read twice).
// !caps: (!fs !exec !try)
func xacMatKeysSeen(keys XacStrlist, opts XacOpts, td any, seen XacStrmap, fileSt any) XacResult[any] {
	if (keys == nil) {
		return alCons(true, []any{opts, td, fileSt})
	} else {
		k := alHead(keys)
		p := alGet(opts, k)
		sres := func() any { if ((!(p == nil)) && stringp(p) && (alLen(p) > 0)) { return xacStreamFdWithStat(p) }; return alCons(nil, nil) }()
		fdn := alHead(sres)
		st := alTail(sres)
		if (fdn == nil) {
			fst1 := func() any { if (alEqual(k, "file") && (!(st == nil))) { return st }; return fileSt }()
			return xacMatKeysSeen(alTail(keys), opts, td, seen, fst1)
		} else if alHas(seen, xacSeenKey(p, fdn)) {
			return xacMatKeysSeen(
				alTail(keys),
				xacMatNote(k, p, alPut(opts, k, alGet(seen, xacSeenKey(p, fdn)))),
				td,
				seen,
				fileSt,
			)
		} else {
			return xacLetOkWith(
				e(alCons(nil, alCons(e, td))),
				(bytes(xacReadStream(p, fdn)))(dir(func() any { if (td == nil) { return xacMktempDir("xa_cli_in") }; return alCons(true, td) }())),
				func() any {
					dest := xacPathJoin(dir, alCat(k, ".in"))
					w := xaTry(
						func() any {
							return bytesWriteFile(bytes, dest, 384)
						},
					)
					if alEq(alAt(w, 0), alSym("ok")) {
						return xacMatKeysSeen(
							alTail(keys),
							xacMatNote(k, p, alPut(opts, k, dest)),
							dir,
							alPut(seen, xacSeenKey(p, fdn), dest),
							fileSt,
						)
					} else {
						return alCons(nil, alCons(alCat("cannot snapshot input ", p), dir))
					}
				}(),
			)
		}
	}
}

// Remember the path the user typed (snapshot paths are temp files).
// Normalize a stream path or numeric fd into a deduplication key so pipes are never read twice.
func xacSeenKey(p string, fdn string) string {
	if (alLen(fdn) > 0) {
		return alCat("fd:", fdn)
	} else {
		return p
	}
}

// Record the original user-supplied path under 'orig-<key>' before replacing it with a temp snapshot path.
func xacMatNote(k string, p string, opts XacOpts) XacOpts {
	return alNarrow[XacOpts](alPut(opts, alCat("orig-", k), p))
}

// Return the user's original path label for an option key, falling back to its current value.
func xacOrigLabel(opts XacOpts, k string) any {
	return alMapGetOr(opts, alCat("orig-", k), alGet(opts, k))
}

