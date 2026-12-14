// [Alien pure view (go) | 77 fns, 0 structs | 0 effectful]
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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

// Recognizes the five packed length-indexed vector constructors, whose element type is fixed by the kind
// itself so `(f64-vec N)` takes only the compile-time length.
func xaVecnPackedKindP(s any) any {
	return (alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Upper bound on a compile-time vector length index; it keeps `(vec T N)` lengths inside the fixnum range
// every static length computation (index bounds, descriptor strings) assumes.
func xaVecnMaxLen() any {
	return 1048576
}

// Tests whether `n` is a usable compile-time vector length literal (a non-negative fixnum within the budget).
func xaVecnLenOkP(n any) any {
	return (numberp(n) && (f64p(n) == nil) && (n >= 0) && (n <= xaVecnMaxLen()))
}

// Element type term of a packed length-indexed vector kind (`f64`-valued vs `i64`-valued lanes).
func xaVecnPackedElem(kind any) any {
	if (alEqual(kind, "f64-vec") || alEqual(kind, "f32-vec")) {
		return "f64"
	} else {
		return "i64"
	}
}

// Runtime descriptor prefix of a length-indexed vector kind, the locked `xa-norm-type` contract shared with
// the AIR lowering and evaluator guards (`(f64-vec 16)` -> `"f64vn:16"`).
func xaVecnDescPfx(kind any) any {
	if alEqual(kind, "vec") {
		return "vecn:"
	} else if alEqual(kind, "f64-vec") {
		return "f64vn:"
	} else if alEqual(kind, "i64-vec") {
		return "i64vn:"
	} else if alEqual(kind, "f32-vec") {
		return "f32vn:"
	} else if alEqual(kind, "i32-vec") {
		return "i32vn:"
	} else {
		return "u8vn:"
	}
}

// Builds the runtime descriptor string of a length-indexed vector type. A literal length prints as its
// decimal count and a Wave-T12 symbolic length as the `"#name"` suffix `xa-vecn-sym-suffix` produced.
func xaVecnDesc(kind any, n any) any {
	return alCat(xaVecnDescPfx(kind), alStr(n))
}

// Recovers the vector kind of a length-indexed runtime descriptor string, or `nil` for any other type code.
func xaTypVecnKind(tp any) any {
	if ((stringp(tp) == nil) || (alLen(tp) < 6)) {
		return nil
	} else if alEqual(alSub(tp, 0, 5), "vecn:") {
		return "vec"
	} else if alEqual(alSub(tp, 0, 6), "f64vn:") {
		return "f64-vec"
	} else if alEqual(alSub(tp, 0, 6), "i64vn:") {
		return "i64-vec"
	} else if alEqual(alSub(tp, 0, 6), "f32vn:") {
		return "f32-vec"
	} else if alEqual(alSub(tp, 0, 6), "i32vn:") {
		return "i32-vec"
	} else if alEqual(alSub(tp, 0, 5), "u8vn:") {
		return "u8-vec"
	} else {
		return nil
	}
}

// Tests whether a runtime descriptor string is length-indexed.
func xaTypIsVecnP(tp any) any {
	return (!(xaTypVecnKind(tp) == nil))
}

// Length suffix of a length-indexed runtime descriptor string (the text after the kind prefix), or `nil`.
func xaVecnDescSuffix(tp any) any {
	k := xaTypVecnKind(tp)
	if (k == nil) {
		return nil
	} else {
		return alSub(tp, alLen(xaVecnDescPfx(k)), alLen(tp))
	}
}

// Parses the LITERAL declared length out of a length-indexed runtime descriptor string. A Wave-T12
// symbolic length has no statically known count, so it reads as `nil` rather than a bogus zero.
func xaTypVecnLen(tp any) any {
	suf := xaVecnDescSuffix(tp)
	if (suf == nil) {
		return nil
	} else if alTruthy(xaVecnSymSuffixP(suf)) {
		return nil
	} else {
		return xaParseUintStr(suf, 0, 0)
	}
}

// Byte code of the marker that opens a symbolic length suffix, chosen because `#` can never begin the
// decimal count a Wave-T9B literal descriptor carries.
func xaVecnSymMark() any {
	return 35
}

// Encodes a declared length parameter name as the descriptor suffix `"#name"`.
func xaVecnSymSuffix(nm any) any {
	return alCat("#", nm)
}

// Tests whether a descriptor length suffix names a generic parameter rather than a literal count.
func xaVecnSymSuffixP(suf any) any {
	return (stringp(suf) && (alLen(suf) > 1) && alEqual(alAt(suf, 0), xaVecnSymMark()))
}

// Name of the symbolic length carried by a runtime descriptor string, or `nil` when its length is literal
// or the string is not a length-indexed descriptor at all.
func xaVecnDescSymName(tp any) any {
	suf := xaVecnDescSuffix(tp)
	if (alTruthy(xaVecnSymSuffixP(suf)) && (!alTruthy(xaVlinDescSuffixP(suf)))) {
		return alSub(suf, 1, alLen(suf))
	} else {
		return nil
	}
}

// Lowercased name of a symbolic length type argument, or `nil` when the argument cannot name one: an
// effect token, a reserved built-in type name and a numeric type name all stay out of the length slot.
func xaVecnLenSymName(x any) any {
	if (symbolp(x) == nil) {
		return nil
	} else {
		s := stringDowncase(alStr(x))
		if alEqual(alLen(s), 0) {
			return nil
		} else if alEqual(alAt(s, 0), 33) {
			return nil
		} else if alTruthy(xaBuiltinTypeNameP(s)) {
			return nil
		} else if alTruthy(xaNumericTypeNameP(s)) {
			return nil
		} else {
			return s
		}
	}
}

// Tests whether a parsed length argument is a symbolic parameter rather than an integer literal.
func xaVecnLenSymP(x any) any {
	return (!(xaVecnLenSymName(x) == nil))
}

// Tests whether a type argument may sit in a vector length slot at all, the shape test `xa-vecn-parse`
// applies before any declaration lookup: an integer literal, or a plausible parameter name.
func xaVecnLenArgP(x any) any {
	return alOr(
		pairp(x),
		func() any {
			return alOr(xaVecnIntLitP(x), func() any { return xaVecnLenSymP(x) })
		},
	)
}

// Reports whether a symbolic length name is declared, by the enclosing header's own type parameters or
// (where the caller admits them) by any generic declaration in scope.
func xaVecnLenDeclaredP(nm any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	return (((!(tpset == nil)) && (!(xaSbHasP(nm, tpset) == nil))) ||
		((!(allow_alltp == nil)) && (!(xaAllTparamsHasP(nm, stbl, isstypes) == nil))))
}

// Acceptance test for a length argument in the syntactic type-expression validator: a literal inside the
// budget, or a symbolic name the enclosing signature declared.
func xaVecnLenArgOkP(raw any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	nm := xaVecnLenSymName(raw)
	if pairp(raw) {
		return (!(xaVlinNormLen(raw, []any{alSym("vec"), raw}, stbl, isstypes, tpset, allow_alltp) == nil))
	} else if (nm == nil) {
		return xaVecnLenOkP(raw)
	} else {
		return xaVecnLenDeclaredP(nm, stbl, isstypes, tpset, allow_alltp)
	}
}

// Validated length of a parsed length-indexed vector type: a literal stays its own count and a declared
// parameter becomes its `"#name"` suffix. An undeclared name is the Wave-T12 compile-time rejection, named
// so the fix (adding it to the generic header) is obvious.
func xaVecnNormLen(pr any, typ any, stbl any, isstypes any, tpset any, allow_alltp any) any {
	nm := xaVecnLenSymName(nth(2, pr))
	if pairp(nth(2, pr)) {
		return xaVlinNormLen(nth(2, pr), typ, stbl, isstypes, tpset, allow_alltp)
	} else if (nm == nil) {
		return xaVecnCheckLen(pr, typ)
	} else if alTruthy(xaVecnLenDeclaredP(nm, stbl, isstypes, tpset, allow_alltp)) {
		return xaVecnSymSuffix(nm)
	} else {
		panic(alCat("Type error: undeclared length parameter ", alCat(alStr(nth(2, pr)), alCat(" in ", alCat(formatSexp(typ), "; declare it in the generic header, as (def (f N) ((v (f64-vec N))) ...)")))))
	}
}

// Tests whether a type argument is an integer literal, the only shape that turns `(vec T x)` into a
// length-indexed vector instead of the historical wrong-arity diagnostic.
func xaVecnIntLitP(n any) any {
	return (numberp(n) && (f64p(n) == nil))
}

// Recognizes a length-indexed vector type expression (`(vec T N)`, `(!vec T N)`, `(f64-vec N)`, `(!u8-vec N)`),
// returning `(kind elem-raw raw-N)` with the length argument still unvalidated, else `nil`. `raw-N` is an
// integer literal or, since Wave-T12, a symbolic length parameter name.
func xaVecnParse(typ any) any {
	if ((pairp(typ) == nil) || (symbolp(alHead(typ)) == nil) || (xaAsmProperListP(typ) == nil)) {
		return nil
	} else {
		raw := stringDowncase(alStr(alHead(typ)))
		kind := func() any { if ((alLen(raw) > 1) && (alEqual(alAt(raw, 0), 33) || alTruthy(xaBorHeadP(raw)))) { return alSub(raw, 1, alLen(raw)) }; return raw }()
		args := alTail(typ)
		argc := xaListLen(args)
		if (alEqual(kind, "vec") && alEqual(argc, 2) && alTruthy(xaVecnLenArgP(nth(1, args)))) {
			return []any{kind, nth(0, args), nth(1, args)}
		} else if (alTruthy(xaVecnPackedKindP(kind)) && alEqual(argc, 1) && alTruthy(xaVecnLenArgP(nth(0, args)))) {
			return []any{kind, nil, nth(0, args)}
		} else {
			return nil
		}
	}
}

// Validates the length argument of a parsed length-indexed vector type, raising a compile-time error for a
// negative or over-budget `N`.
func xaVecnCheckLen(pr any, typ any) any {
	n := nth(2, pr)
	if alTruthy(xaVecnLenOkP(n)) {
		return n
	} else {
		panic(alCat("Type error: ", alCat(nth(0, pr), alCat(" length must be a non-negative integer literal <= 1048576, got ", alStr(nth(2, pr))))))
	}
}

// Pushes the type arguments of one type expression onto the role-scan worklist, tagging the length slot of
// a length-indexed vector so one walk separates length names from value-type names. A `(fn ...)` type's
// first argument is a LIST OF TYPES rather than a constructor application, so its elements are pushed one
// by one; any other headless list is pushed element-wise for the same reason.
func xaVecnRolesPush(typ any, rem any) any {
	pr := xaVecnParse(typ)
	if (!(pr == nil)) {
		l := nth(2, pr)
		rem1 := func() any { if pairp(l) { return xaVlinRoleItems(nth(1, xaVlinParseData(l, nil)), rem) }; return alCons(alCons(l, true), rem) }()
		if (nth(1, pr) == nil) {
			return rem1
		} else {
			return alCons(alCons(nth(1, pr), nil), rem1)
		}
	} else if (alAnd(pairp(typ), func() any { return xaAsmProperListP(typ) }) == nil) {
		return rem
	} else if alTruthy(xaRecTypeP(typ)) {
		return xaRecRolesPush(alTail(typ), rem)
	} else if (symbolp(alHead(typ)) &&
		alEqual(stringDowncase(alStr(alHead(typ))), "fn") &&
		pairp(alTail(typ))) {
		return xaVecnRolesPushArgs(xaNthSafe(1, typ), xaVecnRolesPushArgs(alTail(alTail(typ)), rem))
	} else if symbolp(alHead(typ)) {
		return xaVecnRolesPushArgs(alTail(typ), rem)
	} else {
		return xaVecnRolesPushArgs(typ, rem)
	}
}

// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
func xaVecnRolesPushArgs(xs any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else {
		return xaVecnRolesPushArgs(alTail(xs), alCons(alCons(alHead(xs), nil), rem))
	}
}

// Explicit-stack walk over a signature's type expressions collecting, into two sets, the declared parameter
// names used as vector lengths and those used as ordinary value types. Returns `(lens . vals)`.
func xaVecnRolesLoop(stk any, tpset any, lens any, vals any) any {
	if (stk == nil) {
		return alCons(lens, vals)
	} else {
		it := alHead(stk)
		typ := alHead(it)
		islen := alTail(it)
		rem := alTail(stk)
		if (alEq(islen, alSym("row")) && symbolp(typ)) {
			s := stringDowncase(alStr(typ))
			return xaVecnRolesLoop(
				rem,
				tpset,
				func() any { if alTruthy(xaSbHasP(s, tpset)) { return xaAvlPut(alCat(" row:", s), true, lens) }; return lens }(),
				vals,
			)
		} else if (alTruthy(islen) && symbolp(typ)) {
			nm := xaVecnLenSymName(typ)
			if ((!(nm == nil)) && (!(xaSbHasP(nm, tpset) == nil))) {
				return xaVecnRolesLoop(rem, tpset, xaAvlPut(nm, true, lens), vals)
			} else {
				return xaVecnRolesLoop(rem, tpset, lens, vals)
			}
		} else if symbolp(typ) {
			s := stringDowncase(alStr(typ))
			if (!(xaSbHasP(s, tpset) == nil)) {
				return xaVecnRolesLoop(rem, tpset, lens, xaAvlPut(s, true, vals))
			} else {
				return xaVecnRolesLoop(rem, tpset, lens, vals)
			}
		} else if (pairp(typ) && alTruthy(xaAsmProperListP(typ))) {
			return xaVecnRolesLoop(xaVecnRolesPush(typ, rem), tpset, lens, vals)
		} else {
			return xaVecnRolesLoop(rem, tpset, lens, vals)
		}
	}
}

// Names the first parameter that plays both roles in one signature, or `nil` when none does.
func xaVecnRolesClash(names any, vals any) any {
	if (names == nil) {
		return nil
	} else if (!(xaSbHasP(alHead(names), vals) == nil)) {
		return alHead(names)
	} else {
		return xaVecnRolesClash(alTail(names), vals)
	}
}

// Collects the declared type annotations of a `def` parameter list, skipping untyped parameters.
func xaVecnSigParamTypes(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (pairp(alHead(ps)) && alTruthy(xaAsmProperListP(alHead(ps))) && (xaListLen(alHead(ps)) >= 2)) {
		return xaVecnSigParamTypes(alTail(ps), alCons(alCons(nth(1, alHead(ps)), nil), acc))
	} else {
		return xaVecnSigParamTypes(alTail(ps), acc)
	}
}

// Collects the `-> RetType` annotations written in a `def` body so the return type joins the role scan.
func xaVecnSigRetTypes(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if (symbolp(alHead(xs)) && alEqual(alStr(alHead(xs)), "->") && pairp(alTail(xs))) {
		return xaVecnSigRetTypes(alTail(alTail(xs)), alCons(alCons(nth(1, xs), nil), acc))
	} else {
		return xaVecnSigRetTypes(alTail(xs), acc)
	}
}

// Rejects a generic signature that uses one declared parameter as BOTH a value type variable and a vector
// length variable: no instantiation could satisfy both roles, so the header is a mistake rather than a
// polymorphic signature. `hi` is the `xa-parse-fn-hdr` record and `args` the whole `def` tail.
func xaVecnChkSigRoles(hi any, args any) any {
	tps := nth(2, hi)
	if (tps == nil) {
		return true
	} else {
		tpset := xaStrListToAvl(tps, nil)
		stk := xaVecnSigRetTypes(alTail(alTail(args)), xaVecnSigParamTypes(nth(1, args), nil))
		rr := xaVecnRolesLoop(stk, tpset, nil, nil)
		bad := xaVecnRolesClash(xaAvlKeysStk([]any{alHead(rr)}, nil), alTail(rr))
		_rw := xaRecChkRowRoles(xaAvlKeysStk([]any{alHead(rr)}, nil), alHead(rr), alTail(rr), nth(0, hi))
		if (bad == nil) {
			return true
		} else {
			panic(alCat("Type error in ", alCat(nth(0, hi), alCat(": parameter ", alCat(bad, " is used both as a vector length and as a value type; use two separate parameters")))))
		}
	}
}

// Recognizes the generic-unifier term of a length-indexed vector, `("vn" kind elem N)`.
func xaGtypVnP(tp any) any {
	return (pairp(tp) && alEqual(alHead(tp), "vn"))
}

// Constructs the generic-unifier term of a length-indexed vector type.
func xaGtypMkVn(kind any, elem any, n any) any {
	return []any{"vn", kind, elem, n}
}

// Constructs a length-indexed vector term keeping the `'inf` marker of an INFERRED length (a `*-make`
// call), which constant-index bounds rejection must not treat as a programmer-declared length.
func xaGtypMkVnK(kind any, elem any, n any, inf any) any {
	if (inf == nil) {
		return []any{"vn", kind, elem, n}
	} else {
		return []any{"vn", kind, elem, n, inf}
	}
}

// Tests whether a length-indexed vector term's length was inferred from a constructor rather than declared.
func xaGtypVnInferredP(tp any) any {
	return (!(xaNthSafe(4, tp) == nil))
}

// Recognizes the FLEXIBLE length term a call site instantiates a generic length parameter to; it is an
// ordinary unification variable, so one substitution carries both value-type and length bindings.
func xaVecnLenVarP(l any) any {
	return (pairp(l) && alEqual(alHead(l), "uv"))
}

// Recognizes the RIGID length term a generic body checks its own length slots against (a skolemized `N`).
func xaVecnLenRigidP(l any) any {
	return (pairp(l) && alEqual(alHead(l), "tp"))
}

// Follows flexible variables inside any length slot (atomic or compound `"lin"`), collapsing
// resolved sums to their canonical form or `nil` on budget overflow.
func xaVecnDerefLen(l any, subst any) any {
	return xaVluDerefLen(l, subst)
}

// Human-readable spelling of a length slot for a diagnostic: counts print as themselves,
// parameters by name, and compound linear lengths in user-facing grammar form.
func xaVecnFmtLen(l any, subst any) any {
	return xaVluFmtLen(l, subst)
}

// Resolves a length slot for a reported or stored type: bound variables collapse to their count,
// rigid parameter, or canonical linear slot; budget overflow or unknown `any` returns `nil` to widen.
func xaVecnResolveLen(l any, subst any) any {
	return xaVecnDerefLen(l, subst)
}

// Binds a flexible length variable to `val` in the substitution, the one write length unification makes.
func xaVecnBindLen(l any, val any, subst any) any {
	return xaAvlPut(xaGtypUvKey(nth(1, l)), val, subst)
}

// Unifies two length slots: equal canonical slots pass, any compound `"lin"` slot records an equation
// in the active call length transaction instead of solving greedily, and atomic flexible variables
// bind as in Wave-T12. Returns `(ok . subst)`.
func xaVecnUnifyLen(l1 any, l2 any, subst any) any {
	d1 := xaVecnDerefLen(l1, subst)
	d2 := xaVecnDerefLen(l2, subst)
	if ((d1 == nil) || (d2 == nil)) {
		return alCons(nil, subst)
	} else if alEqual(d1, d2) {
		return alCons(true, subst)
	} else if (alTruthy(xaVlinP(l1)) ||
		alTruthy(xaVlinP(l2)) ||
		alTruthy(xaVlinP(d1)) ||
		alTruthy(xaVlinP(d2)) ||
		(alTruthy(subst) &&
			(!(alGet(subst, " ?vlrec") == nil)) &&
			(alTruthy(xaVecnLenVarP(d1)) || alTruthy(xaVecnLenVarP(d2))))) {
		if (alTruthy(subst) && (!(alGet(subst, " ?vltx") == nil))) {
			return alCons(true, xaVluTxAdd(d1, d2, subst))
		} else {
			return alCons(nil, subst)
		}
	} else if alTruthy(xaVecnLenVarP(d1)) {
		return alCons(true, xaVecnBindLen(d1, d2, subst))
	} else if alTruthy(xaVecnLenVarP(d2)) {
		return alCons(true, xaVecnBindLen(d2, d1, subst))
	} else {
		return alCons(nil, subst)
	}
}

// Diagnostic for a rejected length pairing, naming the parameter or compound expression when one
// side is symbolic/linear and the two concrete counts otherwise.
func xaVecnLenMismatchMsg(l1 any, l2 any, subst any) any {
	d1 := xaVecnDerefLen(l1, subst)
	d2 := xaVecnDerefLen(l2, subst)
	if (alTruthy(xaVecnLenRigidP(d1)) ||
		alTruthy(xaVecnLenRigidP(d2)) ||
		alTruthy(xaVlinP(d1)) ||
		alTruthy(xaVlinP(d2))) {
		return alCat("length mismatch: ", alCat(xaVecnFmtLen(d2, subst), alCat(" vs ", xaVecnFmtLen(d1, subst))))
	} else {
		return alCat("vector length mismatch: expected ", alCat(xaVecnFmtLen(d2, subst), alCat(", got ", xaVecnFmtLen(d1, subst))))
	}
}

// Extra clause appended to an argument type error when both sides are the same vector kind and only their
// lengths disagree, naming the two lengths (declared parameters by name) so the cause reads as the length
// rather than the element type. Empty for every other pairing.
func xaVecnArgLenNote(da any, dk any, subst any) any {
	if (alTruthy(xaGtypVnP(da)) &&
		alTruthy(xaGtypVnP(dk)) &&
		alEqual(nth(1, da), nth(1, dk)) &&
		(alHead(xaVecnUnifyLen(nth(3, da), nth(3, dk), subst)) == nil)) {
		return alCat("; ", xaVecnLenMismatchMsg(nth(3, da), nth(3, dk), subst))
	} else {
		return ""
	}
}

// Unifies a length-indexed vector term against its partner, enforcing the one-way widening of the feature:
// `(vec T N)` flows into `(vec T)` / `vec` / an N-element tuple (and a packed `(f64-vec N)` into `f64-vec`),
// an exactly N-element vector literal flows into `(vec T N)`, and every other pairing (reverse widening or a
// mismatched length) is rejected so a length index is never invented or silently dropped. Wave-T12 routes
// the length slots through `xa-vecn-unify-len`, so a symbolic `N` unifies instead of comparing literally.
func xaGtypUnifyVn(t1 any, t2 any, rem any, subst any, n any) any {
	if (alTruthy(xaGtypVnP(t1)) && alTruthy(xaGtypVnP(t2))) {
		if (alEqual(nth(1, t1), nth(1, t2)) == nil) {
			return alCons(nil, subst)
		} else {
			lr := xaVecnUnifyLen(nth(3, t1), nth(3, t2), subst)
			if (alHead(lr) == nil) {
				return alCons(nil, subst)
			} else if alTruthy(xaGtypCovArgOkP(nth(2, t1), nth(2, t2), alTail(lr))) {
				return xaGtypUnifyLoopN(alCons(alCons(nth(2, t1), nth(2, t2)), rem), alTail(lr), n)
			} else {
				return alCons(nil, alTail(lr))
			}
		}
	} else if alTruthy(xaGtypVnP(t1)) {
		if alEqual(t2, nth(1, t1)) {
			if (xaGtypEffClaimNegP(nth(2, t1), subst) == nil) {
				return xaGtypUnifyLoopN(rem, subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (alEqual(nth(1, t1), "vec") &&
			pairp(t2) &&
			alEqual(alHead(t2), "g") &&
			alEqual(nth(1, t2), "vec") &&
			alEqual(xaListLen(nth(2, t2)), 1)) {
			if alTruthy(xaGtypCovArgOkP(nth(2, t1), alHead(nth(2, t2)), subst)) {
				return xaGtypUnifyLoopN(alCons(alCons(nth(2, t1), alHead(nth(2, t2))), rem), subst, n)
			} else {
				return alCons(nil, subst)
			}
		} else if (alEqual(nth(1, t1), "vec") &&
			pairp(t2) &&
			alEqual(alHead(t2), "g") &&
			alEqual(nth(1, t2), "tuple") &&
			alEqual(xaListLen(nth(2, t2)), xaVecnDerefLen(nth(3, t1), subst))) {
			return xaGtypUnifyLoopN(xaTrdynPushMs(nth(2, t1), nth(2, t2), rem), subst, n)
		} else {
			return alCons(nil, subst)
		}
	} else if (alEqual(nth(1, t2), "vec") == nil) {
		return alCons(nil, subst)
	} else if (pairp(t1) && alEqual(alHead(t1), "h") && alEqual(nth(1, t1), "vec") && pairp(xaNthSafe(2, t1))) {
		lr := xaVecnUnifyLen(xaListLen(xaNthSafe(2, t1)), nth(3, t2), subst)
		if alTruthy(alHead(lr)) {
			return xaGtypUnifyLoopN(xaAirOptKdAddRefAliases(xaNthSafe(2, t1), nth(2, t2), rem), alTail(lr), n)
		} else {
			return alCons(nil, subst)
		}
	} else if (pairp(t1) && alEqual(alHead(t1), "g") && alEqual(nth(1, t1), "tuple")) {
		lr := xaVecnUnifyLen(xaListLen(nth(2, t1)), nth(3, t2), subst)
		if alTruthy(alHead(lr)) {
			return xaGtypUnifyLoopN(xaAirOptKdAddRefAliases(nth(2, t1), nth(2, t2), rem), alTail(lr), n)
		} else {
			return alCons(nil, subst)
		}
	} else if (pairp(t1) &&
		alEqual(alHead(t1), "g") &&
		alEqual(nth(1, t1), "vec") &&
		alEqual(xaListLen(nth(2, t1)), 1) &&
		(!(xaGtypVecLitLen(t1) == nil))) {
		lr := xaVecnUnifyLen(xaGtypVecLitLen(t1), nth(3, t2), subst)
		if (alHead(lr) == nil) {
			return alCons(nil, subst)
		} else if alTruthy(xaGtypCovArgOkP(alHead(nth(2, t1)), nth(2, t2), alTail(lr))) {
			return xaGtypUnifyLoopN(alCons(alCons(alHead(nth(2, t1)), nth(2, t2)), rem), alTail(lr), n)
		} else {
			return alCons(nil, alTail(lr))
		}
	} else {
		return alCons(nil, subst)
	}
}

// Statically known element count of an inferred `(vec ...)` literal term (`'empty` marks the zero-element
// literal), or `nil` when the term carries no literal element list.
func xaGtypVecLitLen(t0 any) any {
	lits := xaNthSafe(3, t0)
	if pairp(lits) {
		return xaListLen(lits)
	} else if alEq(lits, alSym("empty")) {
		return 0
	} else {
		return nil
	}
}

// Constant index of an indexing call on a DECLARED length-indexed vector; a length merely inferred from a
// `*-make` call yields `nil` so such a call keeps the runtime trap its `xa-try` callers expect.
func xaGtypVecnDeclIdx(t0 any, args_orig any) any {
	if alTruthy(xaGtypVnInferredP(t0)) {
		return nil
	} else {
		return nth(1, args_orig)
	}
}

// Rejects a compile-time constant index that provably traps on a length-indexed vector, accepting the
// negative-from-the-end form `-N .. -1` exactly as the runtime does. A Wave-T12 symbolic length proves
// nothing statically, so an indexing call on one is left to the runtime bounds check.
func xaGtypChkVecnIdx(hn any, idx any, n any, state any) any {
	if (numberp(n) &&
		(f64p(n) == nil) &&
		numberp(idx) &&
		(f64p(idx) == nil) &&
		((idx < (0 - n)) || (idx >= n))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": index ", alCat(alStr(idx), alCat(" out of bounds for ", alCat(hn, alCat(" on a length-", alStr(n), " vector"))))))))
	} else {
		return true
	}
}

// Names the length-indexed vector kind a packed builtin operates on (`"f64-vec-ref"` -> `"f64-vec"`), or
// `nil` when `hn` is not one of the packed `*-ref` / `*-set` / `*-make` operations at that arity.
func xaGtypPackedBiKind(hn any, argc any) any {
	n := alLen(hn)
	if (alEqual(argc, 2) && (n > 4) && alEqual(alSub(hn, (n - 4), n), "-ref")) {
		return xaGtypPackedKindOrNil(alSub(hn, 0, (n - 4)))
	} else if (alEqual(argc, 3) && (n > 4) && alEqual(alSub(hn, (n - 4), n), "-set")) {
		return xaGtypPackedKindOrNil(alSub(hn, 0, (n - 4)))
	} else if (alEqual(argc, 2) && (n > 5) && alEqual(alSub(hn, (n - 5), n), "-make")) {
		return xaGtypPackedKindOrNil(alSub(hn, 0, (n - 5)))
	} else {
		return nil
	}
}

// Returns `k` when it names a packed flat vector kind, else `nil`.
func xaGtypPackedKindOrNil(k any) any {
	if alTruthy(xaVecnPackedKindP(k)) {
		return k
	} else {
		return nil
	}
}

// Names the packed vector kind CONSTRUCTED by a 1-argument `*-from-list` builtin, which is the only way
// `f64-vec` values are built, so `(f64-vec N)` stays an inhabitable type rather than a dead annotation.
func xaGtypPackedFromlistKind(hn any, argc any) any {
	n := alLen(hn)
	if (alEqual(argc, 1) && (n > 10) && alEqual(alSub(hn, (n - 10), n), "-from-list")) {
		return xaGtypPackedKindOrNil(alSub(hn, 0, (n - 10)))
	} else {
		return nil
	}
}

// Names the packed vector kind of a LENGTH-PRESERVING elementwise builtin (`f64-vec-add`, `f64-vec-mul`,
// `f64-vec-scale`, `f32-vec-add`, `f32-vec-scale`, `i32-vec-add`), whose result has exactly the length of
// its first argument; `*-set` keeps its length through `xa-gtyp-eval-packed-vecn`'s 3-argument path.
func xaGtypPackedKeeplenKind(hn any, argc any) any {
	if (!(alEqual(argc, 2))) {
		return nil
	} else if alTruthy(xaStrIn(hn, "f64-vec-add", "f64-vec-mul", "f64-vec-scale")) {
		return "f64-vec"
	} else if alTruthy(xaStrIn(hn, "f32-vec-add", "f32-vec-scale")) {
		return "f32-vec"
	} else if alEqual(hn, "i32-vec-add") {
		return "i32-vec"
	} else {
		return nil
	}
}

// Reports whether `hn` at arity `argc` is a packed vector operation whose length-indexed behavior
// `xa-gtyp-eval-packed-vecn` refines (`*-ref` / `*-set` / `*-make`, `*-from-list`, length-preserving ops).
func xaGtypPackedBiP(hn any, argc any) any {
	return ((!(xaGtypPackedBiKind(hn, argc) == nil)) ||
		(!(xaGtypPackedFromlistKind(hn, argc) == nil)) ||
		(!(xaGtypPackedKeeplenKind(hn, argc) == nil)))
}

// Refines a packed vector builtin on a length-indexed receiver: `*-make` and `*-from-list` with a literal
// length infer `(f64-vec N)`, an elementwise op keeps its first argument's length, `*-ref` / `*-set` reject
// a provably out-of-range constant index, and `*-set` keeps the length in its result. Returns `nil` when no
// length index is involved so the generic path applies.
func xaGtypEvalPackedVecn(hn any, argc any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	vk := xaGtypPackedBiKind(hn, argc)
	if (vk == nil) {
		return xaGtypEvalPackedVecnExt(hn, argc, args_orig, arg_vals, env, state, dyn)
	} else if alEqual(argc, 2) {
		if alEqual(alSub(hn, (alLen(hn) - 5), alLen(hn)), "-make") {
			dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
			nlen := xaVluLenExpr(alHead(args_orig), env, state, alHead(dyn1))
			if ((!(nlen == nil)) && alTruthy(xaVlinNonnegP(nlen, xaVluFacts(alHead(dyn1))))) {
				return alCons(xaGtypMkVnK(vk, xaVecnPackedElem(vk), nlen, alSym("inf")), dyn1)
			} else {
				return alCons(vk, dyn1)
			}
		} else {
			t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
			if (xaGtypVnP(t0) == nil) {
				return nil
			} else {
				dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
				_b := xaGtypChkVecnIdx(hn, xaGtypVecnDeclIdx(t0, args_orig), nth(3, t0), state)
				return alCons(xaVecnPackedElem(vk), dyn1)
			}
		}
	} else {
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if (xaGtypVnP(t0) == nil) {
			return nil
		} else {
			dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
			_b := xaGtypChkVecnIdx(hn, xaGtypVecnDeclIdx(t0, args_orig), nth(3, t0), state)
			return alCons(t0, dyn1)
		}
	}
}

// Types `(vec-make n init)` like a vector literal of its fill: `(vec T)` for a fill of type `T`, or `(vec T L)`
// (length marked inferred, like the packed `*-make` builtins) when `n` is a length expression whose
// non-negativity is entailed. A `nil` fill or a zero length leaves the element type unknown.
func xaGtypEvalVecMake(args_orig any, arg_vals any, env any, state any, dyn any) any {
	dyn1 := xaGtypChkBiArgs("vec-make", 2, arg_vals, 0, state, dyn)
	er := xaGtypEvalVecElems(alTail(arg_vals), dyn1, alVecRef(state, 10))
	vt := alHead(er)
	et0 := func() any { if (pairp(vt) && alEqual(alHead(vt), "g")) { return alHead(nth(2, vt)) }; return nil }()
	nlen := xaVluLenExpr(alHead(args_orig), env, state, alHead(alTail(er)))
	et := func() any { if (alEqual(et0, "nil") || alEqual(nlen, 0)) { return nil }; return et0 }()
	if ((!(nlen == nil)) && alTruthy(xaVlinNonnegP(nlen, xaVluFacts(alHead(alTail(er)))))) {
		return alCons(xaGtypMkVnK("vec", et, nlen, alSym("inf")), alTail(er))
	} else {
		return alCons([]any{"g", "vec", []any{et}}, alTail(er))
	}
}

// Length-index refinement of the packed builtins outside the `*-ref` / `*-set` / `*-make` trio: a
// `*-from-list` of a literal list of length `N` infers `(kind N)`, and an elementwise op inherits the
// length index of its first argument. Lengths inferred here stay marked `'inf`, so they type-check as
// `(f64-vec N)` without ever turning a runtime bounds trap into a compile-time rejection.
func xaGtypEvalPackedVecnExt(hn any, argc any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	fk := xaGtypPackedFromlistKind(hn, argc)
	if (!(fk == nil)) {
		nlit := xaGtypLitListLen(alHead(args_orig), env, state)
		dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
		if ((!(nlit == nil)) && alTruthy(xaVecnLenOkP(nlit))) {
			return alCons(xaGtypMkVnK(fk, xaVecnPackedElem(fk), nlit, alSym("inf")), dyn1)
		} else {
			return alCons(fk, dyn1)
		}
	} else {
		kk := xaGtypPackedKeeplenKind(hn, argc)
		t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn))
		if ((kk == nil) || (xaGtypVnP(t0) == nil) || (alEqual(nth(1, t0), kk) == nil)) {
			return nil
		} else {
			dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
			return alCons(xaGtypMkVnK(kk, xaVecnPackedElem(kk), nth(3, t0), alSym("inf")), dyn1)
		}
	}
}

// Refreshes a length slot at a call site exactly as the element type is refreshed: a rigid parameter maps
// through the skolem map, a variable through the call's variable map (allocating a fresh variable when new),
// and a compound `"lin"` refreshes every term inside it. Returns `(len uvmap gid)`.
func xaVecnFreshLen(l any, tmap any, uvmap any, gid any) any {
	if alTruthy(xaVlinP(l)) {
		return xaVluFreshLen(l, tmap, uvmap, gid)
	} else if (alTruthy(xaVecnLenRigidP(l)) && (!(tmap == nil))) {
		th := xaGtypLrGet(nth(1, l), tmap)
		return []any{func() any { if (th == nil) { return l }; return alTail(th) }(), uvmap, gid}
	} else if alTruthy(xaVecnLenVarP(l)) {
		uk := alStr(nth(1, l))
		uh := xaAvlGet(uk, uvmap)
		if (!(uh == nil)) {
			return []any{alTail(uh), uvmap, gid}
		} else {
			nv := []any{"uv", gid}
			return []any{nv, xaAvlPut(uk, nv, uvmap), (gid + 1)}
		}
	} else {
		return []any{l, uvmap, gid}
	}
}

// Length term of a RAW surface type for the generic checker: a literal stays its count and a declared
// parameter becomes the term its enclosing signature bound it to, rigid while checking a generic body and
// a fresh variable at each call site, so one substitution carries value-type and length bindings alike.
func xaVecnRawLen(pr any, rawt any, tmap any, st0 any) any {
	nm := xaVecnLenSymName(nth(2, pr))
	if pairp(nth(2, pr)) {
		return xaVlinRawLen(nth(2, pr), rawt, tmap, st0)
	} else if (nm == nil) {
		return xaVecnCheckLen(pr, rawt)
	} else {
		return xaVlinRawName(nm, rawt, tmap, st0)
	}
}

// Runtime guard for a length-indexed vector value: its kind predicate, plus an exact-length check only
// when the length is a literal count. A symbolic length has no count until the call, so it is covered by
// the shared-length entry guard of Section 6 instead.
func xaVecnGuardAndLen(kindg any, lenexpr any, n any) any {
	if (n == nil) {
		return kindg
	} else {
		return []any{alSym("and"), kindg, []any{alSym("__xa_b_fx="), lenexpr, n}}
	}
}

// Symbolic length name of a normalized parameter type, or `nil` when the parameter is not a vector whose
// length is a generic parameter. This is the key the shared-length entry guard groups on. A nullable
// `(? (f64-vec N))` normalizes to an `"opt:"`-prefixed descriptor and shares the same length, so the
// prefix is looked through rather than hiding the parameter from the guard.
func xaVecnPtypeSym(pt any) any {
	if (stringp(pt) == nil) {
		return nil
	} else if ((alLen(pt) > 4) && alEqual(alSub(pt, 0, 4), "opt:")) {
		return xaVecnDescSymName(alSub(pt, 4, alLen(pt)))
	} else {
		return xaVecnDescSymName(pt)
	}
}

// Source-level entry guard asserting that two values sharing one symbolic length are equally long. It is
// emitted with the other parameter guards, so it holds across `-O1`, `-O2`, GC64K, `--no-typecheck` and
// every backend.
func xaVecnLenEqGuard(psym any, anchor any) any {
	return []any{alSym("__xa_b_fx="), []any{alSym("__xa_b_len"), psym}, []any{alSym("__xa_b_len"), anchor}}
}

// True when a normalized parameter or return type is the nullable `(? ...)` form, whose value may be `nil`
// at run time and therefore has no length to compare.
func xaVecnPtypeOptP(pt any) any {
	return (stringp(pt) && (alLen(pt) > 4) && alEqual(alSub(pt, 0, 4), "opt:"))
}

// True when `popt` or any peer of the group is nullable, the case that needs the pairwise form.
func xaVecnPeersAnyOptP(popt any, peers any) any {
	if (!(popt == nil)) {
		return true
	} else if (peers == nil) {
		return nil
	} else if (!(alTail(alHead(peers)) == nil)) {
		return true
	} else {
		return xaVecnPeersAnyOptP(nil, alTail(peers))
	}
}

// One pairwise length check between two values sharing a symbolic length, skipped at run time for
// whichever side is a nullable `(? ...)` holding `nil`, so `(f v nil)` passes while two present vectors of
// different lengths still trap.
func xaVecnLenPairGuard(psym any, popt any, qsym any, qopt any) any {
	eqg := xaVecnLenEqGuard(psym, qsym)
	if ((popt == nil) && (qopt == nil)) {
		return eqg
	} else if (qopt == nil) {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), psym}, eqg}
	} else if (popt == nil) {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), qsym}, eqg}
	} else {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), psym}, []any{alSym("__xa_b_null"), qsym}, eqg}
	}
}

// Folds a guard list into one expression, keeping a single-element list as the bare guard.
func xaVecnConjList(gs any) any {
	if (gs == nil) {
		return nil
	} else if (alTail(gs) == nil) {
		return alHead(gs)
	} else {
		return alCons(alSym("and"), gs)
	}
}

// Conjunction of the pairwise checks of `psym` against every peer, which is exactly "all present values of
// the group have the same length" once every parameter of the group carries its own conjunction.
func xaVecnLenConj(psym any, popt any, peers any, acc any) any {
	if (peers == nil) {
		return xaVecnConjList(reverse(acc))
	} else {
		return xaVecnLenConj(
			psym,
			popt,
			alTail(peers),
			alCons(xaVecnLenPairGuard(psym, popt, alHead(alHead(peers)), alTail(alHead(peers))), acc),
		)
	}
}

// Length guard of one value against the parameters sharing its symbolic length: the plain equality against
// the leftmost peer when no nullable parameter takes part (the shape every non-nullable signature already
// emitted), and the nil-tolerant pairwise conjunction otherwise.
func xaVecnLenGuardOf(psym any, pt any, peers any) any {
	return xaVecnLenGuardOpt(psym, xaVecnPtypeOptP(pt), peers)
}

// `xa-vecn-len-guard-of` for a value (a parameter symbol or a pure record field read) whose nullability `popt`
// the caller already knows.
func xaVecnLenGuardOpt(psym any, popt any, peers any) any {
	if (peers == nil) {
		return nil
	} else if alTruthy(xaVecnPeersAnyOptP(popt, peers)) {
		return xaVecnLenConj(psym, popt, peers, nil)
	} else {
		return xaVecnLenEqGuard(psym, alHead(alHead(peers)))
	}
}

// Symbolic-length occurrences `(expr name nullable)` of one parameter or result: the value itself when its type
// has a symbolic length, then every record field (Wave-T15) with one, read through `__xa_b_map-get`.
func xaVecnOccsOf(psym any, pt any) any {
	nm := xaVecnPtypeSym(pt)
	rs := xaRecLenOccs(psym, pt)
	lin := xaVlinPtypeLin(pt)
	if alTruthy(lin) {
		return alCons([]any{psym, lin, xaVecnPtypeOptP(pt)}, rs)
	} else if alTruthy(nm) {
		return alCons([]any{psym, nm, xaVecnPtypeOptP(pt)}, rs)
	} else if alTruthy(xaVlinPtypeUnionP(pt)) {
		return xaVlinUnionOccs(xaVlinPtypeSlots(pt), psym, rs)
	} else {
		return rs
	}
}

// Every occurrence of the parameters of a reversed prefix, in source order.
func xaVecnPrefixOccs(rparams any, rptypes any, acc any) any {
	if ((rparams == nil) || (rptypes == nil)) {
		return acc
	} else {
		return xaVecnPrefixOccs(
			alTail(rparams),
			alTail(rptypes),
			xaAppendFast(xaVecnOccsOf(alHead(rparams), alHead(rptypes)), acc),
		)
	}
}

// Peer cells `(expr . nullable)` of the earlier occurrences sharing name `nm`, in source order, without `self`.
func xaVecnOccPeers(occs any, nm any, self any, acc any) any {
	if (occs == nil) {
		return reverse(acc)
	} else if (alEqual(nth(1, alHead(occs)), nm) && (!(alEqual(nth(0, alHead(occs)), self)))) {
		return xaVecnOccPeers(
			alTail(occs),
			nm,
			self,
			alCons(alCons(nth(0, alHead(occs)), nth(2, alHead(occs))), acc),
		)
	} else {
		return xaVecnOccPeers(alTail(occs), nm, self, acc)
	}
}

// Conjoined length guards of the occurrences `own` against all earlier occurrences (`prior`, then the earlier
// ones of `own` itself).
func xaVecnOccsGuards(own any, prior any, acc any) any {
	if (own == nil) {
		return xaVecnConjList(reverse(acc))
	} else {
		o := alHead(own)
		g := func() any { if alTruthy(xaVlinP(nth(1, o))) { return nil }; return xaVecnLenGuardOpt(nth(0, o), nth(2, o), xaVecnOccPeers(prior, nth(1, o), nth(0, o), nil)) }()
		return xaVecnOccsGuards(
			alTail(own),
			xaAppendFast(prior, []any{o}),
			func() any { if (g == nil) { return acc }; return alCons(g, acc) }(),
		)
	}
}

// Entry length-equality guard for one parameter of a `def`, given the reversed prefix of the parameters
// walked before it, or `nil` when no length of it is symbolic and shared. Record parameters contribute their
// fields' lengths (Wave-T15), nil-tolerant below an optional key.
func xaVecnParamLenGuard(psym any, pt any, rparams any, rptypes any) any {
	own := xaVecnOccsOf(psym, pt)
	if (own == nil) {
		return nil
	} else {
		return xaVecnOccsGuards(own, xaVecnPrefixOccs(rparams, rptypes, nil), nil)
	}
}

// Conjoins a parameter's own type guard with its shared-length equality guard, keeping a single `and` so
// the emitted entry block stays one check chain whichever of the two is present.
func xaVecnJoinGuard(g any, ge any) any {
	if (ge == nil) {
		return g
	} else if (g == nil) {
		return ge
	} else {
		return []any{alSym("and"), g, ge}
	}
}

// Parameter types for a closed-world rewrap, with each dropped struct parameter's type replaced by untyped
// `0`. A type carrying a shared symbolic length is never zeroed, whatever the closed-world proof says: the
// proof covers a value's KIND and never its length (`(S tup nil)` and `(O . "f64-vec")` carry no count at
// all), so zeroing it would silently erase that parameter's entry length guard and the anchor every later
// parameter of the same length group compares itself against.
func xaVecnCwDropTypes(pts any, drops any, acc any) any {
	if (pts == nil) {
		return reverse(acc)
	} else {
		return xaVecnCwDropTypes(
			alTail(pts),
			func() any { if pairp(drops) { return alTail(drops) }; return nil }(),
			alCons(func() any { if (pairp(drops) && alTruthy(alHead(drops)) && (xaVecnOccsOf(alSym("x"), alHead(pts)) == nil)) { return 0 }; return alHead(pts) }(), acc),
		)
	}
}

// Runtime guard asserting that a symbolic-length return is exactly as long as the parameters anchoring the
// same length name. The declared length of a return such as `-> (f64-vec n)` is a promise every caller
// reads as `n`, and without this check a body may return a vector of any length, which later indexes and
// `-O2` bounds-check elimination then trust. Nil for a literal, unshared or unparameterized length.
func xaVecnRetLenGuard(rsym any, rtype any, params any, ptypes any) any {
	own := xaVecnOccsOf(rsym, rtype)
	if (own == nil) {
		return nil
	} else {
		rp := xaAirLCmodRevParamTypes(params, ptypes, nil, nil)
		return xaVecnOccsGuards(own, xaVecnPrefixOccs(alHead(rp), alTail(rp), nil), nil)
	}
}

// Wraps a definition body in its symbolic-length return check, binding the result once so the body is
// evaluated exactly as before and a failure traps with the same `Runtime type error` every other
// synthesized guard raises.
func xaVecnWrapRetLen(body any, rtype any, params any, ptypes any) any {
	expected := xaVlinRetExpected(rtype, params, ptypes)
	g := func() any { if alTruthy(expected) { return nil }; return xaVecnRetLenGuard(alSym("__air_ret"), rtype, params, ptypes) }()
	if alTruthy(expected) {
		return xaVlinWrapRetExpected(body, rtype, expected)
	} else if (g == nil) {
		return body
	} else {
		return []any{
			[]any{
				alSym("let"),
				[]any{[]any{alSym("__air_ret"), xaAirLCmodBodyExpr(body)}},
				[]any{alSym("if"), g, alSym("__air_ret"), []any{alSym("__xa_b_error"), "Runtime type error\n"}},
			},
		}
	}
}

// Both return guards of a compiler-module definition in one call site: the struct/ADT/union kind guard the
// AIR lowering synthesizes (`symret`), then the symbolic-length check around it. Keeping them together lets
// the lowering store one wrapped body for the closed-world pass to rebuild from, so no guard is lost when
// closed-world elision rewraps a definition.
func xaVecnWrapRetGuards(body any, rtype any, symret any, params any, ptypes any, cmod any) any {
	return xaVlinWrapRetUnion(
		xaVecnWrapRetLen(
			func() any { if (symret == nil) { return body }; return xaAirLCmodWrapRetGuard(body, rtype, cmod) }(),
			rtype,
			params,
			ptypes,
		),
		rtype,
		params,
		ptypes,
		cmod,
	)
}

