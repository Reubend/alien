// [Alien pure view (go) | 232 fns, 0 structs | 0 effectful]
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
func alValues(xs ...any) []any { return xs }

// Conservative pure (non-effectful) allowlist: ops with no side effects,
// I/O, actor, JIT, or mutation. Totality / trap-freedom is tracked separately
// by xao-total-expr-p so partial pure ops (car, f32-vec-ref, *-get-or,
// list-head-or, try-parse-lisp, etc.) are never dropped or reordered across traps.
func xaoPureOpP(sym any) any {
	__xar_case_k := sym
	switch __xar_case_k {
	case alSym("+"):
		return true
	case alSym("-"):
		return true
	case alSym("*"):
		return true
	case alSym("fx+"):
		return true
	case alSym("fx-"):
		return true
	case alSym("fx*"):
		return true
	case alSym("fxand"):
		return true
	case alSym("fxor"):
		return true
	case alSym("fxxor"):
		return true
	case alSym("fxshl"):
		return true
	case alSym("fxshr"):
		return true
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
	case alSym("<"):
		return true
	case alSym(">"):
		return true
	case alSym("<="):
		return true
	case alSym(">="):
		return true
	case alSym("="):
		return true
	case alSym("eq"):
		return true
	case alSym("equal"):
		return true
	case alSym("not"):
		return true
	case alSym("null"):
		return true
	case alSym("pairp"):
		return true
	case alSym("numberp"):
		return true
	case alSym("stringp"):
		return true
	case alSym("symbolp"):
		return true
	case alSym("vecp"):
		return true
	case alSym("mapp"):
		return true
	case alSym("pidp"):
		return true
	case alSym("cons"):
		return true
	case alSym("list"):
		return true
	case alSym("vec"):
		return true
	case alSym("vec-make"):
		return true
	case alSym("car"):
		return true
	case alSym("cdr"):
		return true
	case alSym("len"):
		return true
	case alSym("length"):
		return true
	case alSym("string-length"):
		return true
	case alSym("vec-len"):
		return true
	case alSym("vec-append"):
		return true
	case alSym("vec-push"):
		return true
	case alSym("vec-sub"):
		return true
	case alSym("vec-take"):
		return true
	case alSym("vec-drop"):
		return true
	case alSym("vec-tail"):
		return true
	case alSym("map-len"):
		return true
	case alSym("map-get-or"):
		return true
	case alSym("get-or"):
		return true
	case alSym("vec-get-or"):
		return true
	case alSym("pvec-get-or"):
		return true
	case alSym("list-head-or"):
		return true
	case alSym("try-parse-lisp"):
		return true
	case alSym("f64"):
		return true
	case alSym("%f64"):
		return true
	case alSym("f64+"):
		return true
	case alSym("f64-"):
		return true
	case alSym("f64*"):
		return true
	case alSym("f64<"):
		return true
	case alSym("f64>"):
		return true
	case alSym("f64="):
		return true
	case alSym("f64-floor"):
		return true
	case alSym("f64-ceil"):
		return true
	case alSym("f64-trunc"):
		return true
	case alSym("f64-vec-make"):
		return true
	case alSym("f32-vec-make"):
		return true
	case alSym("f32-vec-from-list"):
		return true
	case alSym("f32-vecp"):
		return true
	case alSym("f64-vecp"):
		return true
	case alSym("f32-vec-len"):
		return true
	case alSym("f32-vec-ref"):
		return true
	case alSym("f32-vec-set"):
		return true
	case alSym("f32-vec-dot"):
		return true
	case alSym("f32-vec-add"):
		return true
	case alSym("f32-vec-scale"):
		return true
	case alSym("f32-vec-sum"):
		return true
	case alSym("i32-vec-make"):
		return true
	case alSym("i32-vec-from-list"):
		return true
	case alSym("i32-vecp"):
		return true
	case alSym("i32-vec-len"):
		return true
	case alSym("i32-vec-ref"):
		return true
	case alSym("i32-vec-set"):
		return true
	case alSym("i32-vec-add"):
		return true
	case alSym("i32-vec-dot"):
		return true
	case alSym("i32-vec-sum"):
		return true
	case alSym("u8-vec-make"):
		return true
	case alSym("u8-vec-from-list"):
		return true
	case alSym("u8-vecp"):
		return true
	case alSym("u8-vec-len"):
		return true
	case alSym("u8-vec-ref"):
		return true
	case alSym("u8-vec-set"):
		return true
	case alSym("u8-vec-u16-at"):
		return true
	case alSym("u8-vec-u32-at"):
		return true
	case alSym("u8-vec-u56-at"):
		return true
	case alSym("u8-vec-set-u16"):
		return true
	case alSym("u8-vec-set-u32"):
		return true
	case alSym("u8-vec-set-u56"):
		return true
	case alSym("u8-vec-copy"):
		return true
	case alSym("u8-vec-fill"):
		return true
	case alSym("u8-vec-eq-range"):
		return true
	case alSym("u8-vec-find"):
		return true
	case alSym("u8-vec-sum"):
		return true
	case alSym("crc32-ieee-str"):
		return true
	case alSym("crc32-ieee-u8-vec"):
		return true
	case alSym("adler32-update"):
		return true
	case alSym("adler32-combine"):
		return true
	default:
		return nil
	}
}

// Return true if a symbol starts with '!' (capability tag or linear type sigil).
func xaoSymBangP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return ((alLen(s) > 0) && (alAt(s, 0) == 33))
			}()
		},
	)
}

// Check whether a type annotation names the fixnum-backed machine integer (i64 or fixnum): the only integer type
// whose values are known to carry the 61-bit fix61 range the fixnum-only rewrite families assume.
func xaoI64TypeP(ty any) any {
	return alAnd(
		symbolp(ty),
		func() any {
			return func() any {
				s := stringDowncase(alStr(ty))
				return (alEqual(s, "i64") || alEqual(s, "fixnum"))
			}()
		},
	)
}

// Check whether a type annotation names the exact arbitrary-precision integer `int` (alias `integer`). It carries no
// fix61 range, so wrap-or-trap fixnum reasoning is unavailable on it even though its values are exact integers.
func xaoExactIntTypeP(ty any) any {
	return alAnd(
		symbolp(ty),
		func() any {
			return func() any {
				s := stringDowncase(alStr(ty))
				return (alEqual(s, "int") || alEqual(s, "integer"))
			}()
		},
	)
}

// Check whether a type annotation names the numeric union `num` (alias `number`), which widens from i64, int and
// f64; a `num` value may be a float, so arithmetic over it is unmodelled here and every such rewrite fails closed.
func xaoNumTypeP(ty any) any {
	return alAnd(
		symbolp(ty),
		func() any {
			return func() any {
				s := stringDowncase(alStr(ty))
				return (alEqual(s, "num") || alEqual(s, "number"))
			}()
		},
	)
}

// Check whether a type annotation names an exact integer type: the fixnum-backed i64/fixnum or the
// arbitrary-precision int/integer. Exactness alone never licenses a fixnum-only rewrite (see xao-i64-type-p).
func xaoIntTypeP(ty any) any {
	return alOr(xaoI64TypeP(ty), func() any { return xaoExactIntTypeP(ty) })
}

// Unwrap a Wave-T12 refinement type `(Base binder pred ...)` to its base, bounded so a malformed or cyclic
// annotation cannot loop; any other annotation is returned unchanged.
// local
func xaoDeclTypeBase(ty any, depth int64) any {
	if ((depth < 32) && alTruthy(xaoRefineTypeFormP(ty, nil, nil))) {
		return xaoDeclTypeBase(alHead(ty), alWrap((depth + 1)))
	} else {
		return ty
	}
}

// Map a declared binder or parameter annotation to the type-environment kind it forces, or nil when the annotation
// decides nothing: `int` binds the exact-integer kind (no fix61 facts) and `num` the fail-closed numeric kind, so
// neither can ever be refined into a fixnum fact by the surrounding RHS or call-site inference. A Wave-T12
// refinement is classified by its base, so `(int p (>= p 0))` keeps the exact-integer kind of `int`.
func xaoDeclaredTypeKind(ty any) any {
	base := xaoDeclTypeBase(ty, 0)
	if alTruthy(xaoExactIntTypeP(base)) {
		return alSym("exact-int")
	} else if alTruthy(xaoNumTypeP(base)) {
		return alSym("num")
	} else {
		return xaoT15DeclKind(base, nil, nil)
	}
}

// Resolve a declared annotation to the fail-closed kind it forces, following `(type ...)` aliases (0-parameter and
// generic, substituting the arguments at the use site) and unwrapping Wave-T12 refinements, with the usual cycle
// and depth guards, so `(type PosInt (int p (>= p 0)))`, a plain `(type MyInt int)` and `(type (Id a) a)` applied
// as `(Id num)` all keep the fail-closed kind of their base instead of looking like an unknown type.
// local
func xaoDeclKindResolve(ty any, subst any, aliases any, visiting any, depth int64) any {
	base := xaoDeclTypeBase(ty, 0)
	if alTruthy(xaoExactIntTypeP(base)) {
		return alSym("exact-int")
	} else if alTruthy(xaoNumTypeP(base)) {
		return alSym("num")
	} else if (!(xaoT15DeclKind(base, subst, aliases) == nil)) {
		return alSym("num")
	} else if (depth >= 24) {
		return nil
	} else if alTruthy(xaoNonNilSymP(base)) {
		s := stringDowncase(alStr(base))
		if ((!(subst == nil)) && alHas(subst, s)) {
			return xaoDeclKindResolve(alGet(subst, s), nil, aliases, visiting, alWrap((depth + 1)))
		} else if ((aliases == nil) || alHas(visiting, s) || (!(alHas(aliases, s)))) {
			return nil
		} else {
			entry := alGet(aliases, s)
			if (alEq(alAt(entry, 0), alSym("alias")) && (alAt(entry, 1) == nil)) {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
				return xaoDeclKindResolve(alAt(entry, 2), nil, eal, alPut(visiting, s, true), alWrap((depth + 1)))
			} else {
				return nil
			}
		}
	} else if (pairp(base) &&
		alTruthy(xaoProperListP(base)) &&
		alTruthy(xaoNonNilSymP(alHead(base))) &&
		(!(aliases == nil))) {
		s := stringDowncase(alStr(alHead(base)))
		args := alTail(base)
		if (alHas(visiting, s) || (!(alHas(aliases, s)))) {
			return nil
		} else {
			entry := alGet(aliases, s)
			if (alEq(alAt(entry, 0), alSym("alias")) &&
				(!(alAt(entry, 1) == nil)) &&
				(xaoProperListLen(args) == xaoProperListLen(alAt(entry, 1)))) {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
				return xaoDeclKindResolve(
					alAt(entry, 2),
					xaoTyuseBind(alAt(entry, 1), args, subst, map[any]any{}),
					eal,
					alPut(visiting, s, true),
					alWrap((depth + 1)),
				)
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Alias-aware declared kind: same contract as xao-declared-type-kind, but an annotation naming a declared alias is
// followed to its target first, so an `int` or `num` reached through an alias still fails closed.
func xaoDeclaredTypeKindAl(ty any, aliases any) any {
	if (aliases == nil) {
		return xaoDeclaredTypeKind(ty)
	} else {
		return xaoDeclKindResolve(ty, nil, aliases, map[any]any{}, 0)
	}
}

// Check whether a type annotation names a list type (bare list or parameterized (list T)).
func xaoListTypeP(ty any) any {
	return ((symbolp(ty) && alEqual(stringDowncase(alStr(ty)), "list")) ||
		(pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), "list")))
}

// Extract the bound variable symbol from an untyped or typed let/let* binding pair (rejecting `&rest` and malformed shapes).
func xaoBindVarSym(b any) any {
	if (!pairp(b)) {
		return nil
	} else if (alHead(b) == nil) {
		return alSym("__xa_nil_sym")
	} else if (symbolp(alHead(b)) && (!alTruthy(xaoRestKwP(alHead(b))))) {
		return alHead(b)
	} else if (pairp(alHead(b)) && alTruthy(xaoListLenEq(alHead(b), 2)) && (alHead(alHead(b)) == nil)) {
		return alSym("__xa_nil_sym")
	} else if (pairp(alHead(b)) &&
		alTruthy(xaoListLenEq(alHead(b), 2)) &&
		symbolp(alHead(alHead(b))) &&
		(!alTruthy(xaoRestKwP(alHead(alHead(b)))))) {
		return alHead(alHead(b))
	} else {
		return nil
	}
}

// Extract the optional type annotation from a typed let/let* binding pair.
func xaoBindVarType(b any) any {
	if (pairp(b) && pairp(alHead(b)) && pairp(alTail(alHead(b))) && (alTail(alTail(alHead(b))) == nil)) {
		return alHead(alTail(alHead(b)))
	} else {
		return nil
	}
}

// Return true if a form is the `&rest` variadic parameter keyword symbol.
func xaoRestKwP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) && alEqual(stringDowncase(alStr(x)), "&rest"))
}

// Return true if a declared type annotation is non-empty and names no exact integer type (so neither i64/fixnum nor
// int/integer); such a binder gets no integer facts at all.
func xaoNonIntTypeP(ty any) bool {
	return ((!(ty == nil)) && (!alTruthy(xaoIntTypeP(ty))))
}

// Extract the parameter symbol from a bare, typed, or refined function parameter spec, skipping `&rest`.
func xaoParamSym(p any) any {
	if (p == nil) {
		return alSym("__xa_nil_sym")
	} else if alTruthy(xaoRestKwP(p)) {
		return nil
	} else if symbolp(p) {
		return p
	} else if (pairp(p) &&
		((alHead(p) == nil) || symbolp(alHead(p))) &&
		(!alTruthy(xaoRestKwP(alHead(p)))) &&
		pairp(alTail(p)) &&
		((alTail(alTail(p)) == nil) || (pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)))) {
		if (alHead(p) == nil) {
			return alSym("__xa_nil_sym")
		} else {
			return alHead(p)
		}
	} else {
		return nil
	}
}

// Extract the optional type annotation from a typed or refined function parameter spec.
func xaoParamType(p any) any {
	if (pairp(p) &&
		((alHead(p) == nil) || symbolp(alHead(p))) &&
		(!alTruthy(xaoRestKwP(alHead(p)))) &&
		pairp(alTail(p)) &&
		((alTail(alTail(p)) == nil) || (pairp(alTail(alTail(p))) && (alTail(alTail(alTail(p))) == nil)))) {
		return alHead(alTail(p))
	} else {
		return nil
	}
}

// Record all parameter names from a parameter list into the lexical shadow map.
func xaoShadowAddParams(params []any, shadow XaoShadowSet) XaoShadowSet {
	if (params == nil) {
		return shadow
	} else {
		ps := xaoParamSym(alHead(params))
		if (ps == nil) {
			return xaoShadowAddParams(alTail(params), shadow)
		} else {
			return xaoShadowAddParams(alTail(params), alPut(shadow, ps, true))
		}
	}
}

// Record a list of bound variable symbols (including nil sentinel) into the lexical shadow map.
func xaoShadowAddSyms(syms []any, shadow XaoShadowSet) XaoShadowSet {
	if (syms == nil) {
		return shadow
	} else {
		s := alHead(syms)
		if (s == nil) {
			return xaoShadowAddSyms(alTail(syms), alPut(shadow, alSym("__xa_nil_sym"), true))
		} else if symbolp(s) {
			return xaoShadowAddSyms(alTail(syms), alPut(shadow, s, true))
		} else {
			return xaoShadowAddSyms(alTail(syms), shadow)
		}
	}
}

// Remove shadowed symbols from the known integer/list/non-int type environment.
func xaoIntvarsDelSyms(syms []any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (syms == nil) {
		return iv
	} else {
		s := alHead(syms)
		if symbolp(s) {
			return xaoIntvarsDelSyms(alTail(syms), alDel(iv, s))
		} else {
			return xaoIntvarsDelSyms(alTail(syms), iv)
		}
	}
}

// Mark setq-mutated symbols as `'non-int` so mutation invalidates integer/list facts and blocks i64 laws on reassigned variables.
// A variable whose kind came from an `int` or `num` type keeps a fail-closed numeric kind instead: its value is no
// longer a known exact integer, but it may still be one, so no fixnum-only or custom rewrite may observe it.
func xaoIntvarsDelMutSyms(syms []any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (syms == nil) {
		return iv
	} else {
		s := alHead(syms)
		if symbolp(s) {
			return xaoIntvarsDelMutSyms(
				alTail(syms),
				alPut(iv, s, func() any { if alTruthy(xaoVarIsNonfixTypedP(s, iv)) { return alSym("num") }; return alSym("non-int") }()),
			)
		} else {
			return xaoIntvarsDelMutSyms(alTail(syms), iv)
		}
	}
}

// Mark a list of newly bound pattern or binder symbols as `'non-int` in the type environment.
func xaoIntvarsMarkNonIntSyms(syms []any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (syms == nil) {
		return iv
	} else {
		s := alHead(syms)
		if symbolp(s) {
			return xaoIntvarsMarkNonIntSyms(alTail(syms), alPut(iv, s, alSym("non-int")))
		} else {
			return xaoIntvarsMarkNonIntSyms(alTail(syms), iv)
		}
	}
}

// Remove parameter names from the known integer/list type environment on inner binder entry.
func xaoIntvarsDelParams(params []any, iv XaoSymAnyMap) XaoSymAnyMap {
	if (params == nil) {
		return iv
	} else {
		ps := xaoParamSym(alHead(params))
		if (ps == nil) {
			return xaoIntvarsDelParams(alTail(params), iv)
		} else {
			return xaoIntvarsDelParams(alTail(params), alDel(iv, ps))
		}
	}
}

// Build a typed `'non-int` type-env entry carrying the declared type and its defining alias map for match-binder resolution.
func xaoMkNonIntIv(ty any, aliases any) any {
	if (ty == nil) {
		return alSym("non-int")
	} else {
		return alCons(alSym("non-int"), alCons(ty, aliases))
	}
}

// Build a typed `'list` type-env entry carrying the declared list type and its defining alias map.
func xaoMkListIv(ty any, aliases any) any {
	if (ty == nil) {
		return alSym("list")
	} else {
		return alCons(alSym("list"), alCons(ty, aliases))
	}
}

// Return true if a type-environment entry represents a non-integer value (bare `'non-int` or typed `('non-int . (ty . al))`).
func xaoIvkNonIntP(k any) bool {
	return (alEq(k, alSym("non-int")) || (pairp(k) && alEq(alHead(k), alSym("non-int"))))
}

// Return true if a type-environment entry represents a list value (bare `'list` or typed `('list . (ty . al))`).
func xaoIvkListP(k any) bool {
	return (alEq(k, alSym("list")) || (pairp(k) && alEq(alHead(k), alSym("list"))))
}

// Extract the `(ty . aliases)` pair from a typed `'non-int` or `'list` type-environment entry, or nil if untyped.
func xaoIvkTypeEnv(k any) any {
	if (pairp(k) &&
		(alEq(alHead(k), alSym("non-int")) || alEq(alHead(k), alSym("list"))) &&
		pairp(alTail(k))) {
		return alTail(k)
	} else {
		return nil
	}
}

// Tail-recursive binder parameter environment updater tracking `&rest` so both typed and bare rest params are marked `'non-int`;
// a declared `int` or `num` binder takes its fail-closed kind instead of inheriting any outer fixnum fact.
func xaoIntvarsUpdateBinderParamsLoop(params []any, iv XaoSymAnyMap, afterRest bool, aliases any) XaoSymAnyMap {
	if (params == nil) {
		return iv
	} else {
		p := alHead(params)
		if alTruthy(xaoRestKwP(p)) {
			return xaoIntvarsUpdateBinderParamsLoop(alTail(params), iv, true, aliases)
		} else {
			ps := xaoParamSym(p)
			pt := xaoParamType(p)
			dk := xaoDeclaredTypeKindAl(pt, aliases)
			if (ps == nil) {
				return xaoIntvarsUpdateBinderParamsLoop(alTail(params), iv, afterRest, aliases)
			} else {
				return xaoIntvarsUpdateBinderParamsLoop(
					alTail(params),
					func() any {
						if alTruthy(afterRest) {
							return alPut(iv, ps, alSym("non-int"))
						} else if (!(dk == nil)) {
							return alPut(iv, ps, dk)
						} else if alTruthy(xaoNonIntTypeP(pt)) {
							return alPut(iv, ps, xaoMkNonIntIv(pt, aliases))
						} else {
							return alDel(iv, ps)
						}
					}(),
					afterRest,
					aliases,
				)
			}
		}
	}
}

// Update the type environment on lambda or bind/mv-let entry: drop outer facts and mark rest or non-int binders as `'non-int`.
func xaoIntvarsUpdateBinderParams(params []any, iv XaoSymAnyMap) XaoSymAnyMap {
	return xaoIntvarsUpdateBinderParamsLoop(params, iv, nil, nil)
}

// Alias-aware lambda binder environment update: a binder annotated with a declared alias of `int` or `num` keeps
// that fail-closed kind instead of reading as an unknown, non-integer type.
func xaoIntvarsUpdateBinderParamsAl(params []any, iv XaoSymAnyMap, aliases any) XaoSymAnyMap {
	return xaoIntvarsUpdateBinderParamsLoop(params, iv, nil, aliases)
}

// Collect variable symbols bound by a match/recv-match pattern, skipping wildcards and literals. A bare
// top-level `else` clause head is the catch-all and binds nothing; an `else` nested in a pattern is a variable.
func xaoCollectMatchPatVars(pat any, acc any) any {
	if alEq(pat, alSym("else")) {
		return acc
	} else {
		return xaoCollectMatchSubpatVars(pat, acc)
	}
}

// Collect variable symbols bound by a (sub-)pattern, where every symbol except `_`, `nil` and `t` binds.
func xaoCollectMatchSubpatVars(pat any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		if alEq(pat, alSym("_")) {
			return acc
		} else {
			return alCons(pat, acc)
		}
	} else if pairp(pat) {
		if (symbolp(alHead(pat)) &&
			(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
			return acc
		} else if alTruthy(xaoT18TyPatP(pat)) {
			if (pairp(alTail(pat)) && pairp(alTail(alTail(pat)))) {
				return xaoCollectMatchSubpatVars(alHead(alTail(pat)), acc)
			} else {
				return acc
			}
		} else if alTruthy(xaoT18RecPatP(pat)) {
			return xaoT18CollectRecPatVars(alTail(pat), acc)
		} else {
			return xaoCollectMatchPatVarsList(alTail(pat), acc)
		}
	} else {
		return acc
	}
}

// Collect bound pattern variables across a proper or dotted list of sub-patterns.
func xaoCollectMatchPatVarsList(pats any, acc any) any {
	if (pats == nil) {
		return acc
	} else if pairp(pats) {
		return xaoCollectMatchPatVarsList(alTail(pats), xaoCollectMatchSubpatVars(alHead(pats), acc))
	} else {
		return xaoCollectMatchSubpatVars(pats, acc)
	}
}

// Iteratively scan expressions (skipping quote) for variables mutated by setq so type facts are invalidated.
func xaoCollectSetqVarsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xaoCollectSetqVarsLoop(rem, acc)
		} else {
			hd := alHead(e)
			if (!symbolp(hd)) {
				return xaoCollectSetqVarsLoop(xaoPushVecOrPair(e, rem), acc)
			} else if (alEq(hd, alSym("pack-dyn")) && pairp(alTail(e))) {
				return xaoCollectSetqVarsLoop(xaoPushVecOrPair(alTail(alTail(e)), rem), acc)
			} else if (alEq(hd, alSym("setq")) && pairp(alTail(e)) && symbolp(alHead(alTail(e)))) {
				return xaoCollectSetqVarsLoop(xaoPushVecOrPair(alTail(alTail(e)), rem), alCons(alHead(alTail(e)), acc))
			} else {
				return xaoCollectSetqVarsLoop(xaoPushVecOrPair(alTail(e), rem), acc)
			}
		}
	}
}

// Push elements of a list or dotted pair onto an iterative traversal stack.
func xaoPushVecOrPair(xs any, stk any) any {
	if (xs == nil) {
		return stk
	} else if pairp(xs) {
		return xaoPushVecOrPair(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return alCons(xs, stk)
	}
}

// Collect all variable symbols targeted by setq anywhere within a single expression.
func xaoCollectSetqVars(expr any, acc any) any {
	return xaoCollectSetqVarsLoop([]any{expr}, acc)
}

// Collect all variable symbols targeted by setq across a sequence of expressions.
func xaoCollectSetqVarsList(exprs any, acc any) any {
	return xaoCollectSetqVarsLoop(xaoPushVecOrPair(exprs, nil), acc)
}

// Recognize built-in Alien type names to distinguish them from user-defined structs.
func xaoBuiltinTypeNameP(s any) any {
	return (alEqual(s, "any") ||
		alEqual(s, "val") ||
		alEqual(s, "t") ||
		alEqual(s, "nil") ||
		alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "fixnum") ||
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
		alEqual(s, "pair") ||
		alEqual(s, "list") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "values") ||
		alEqual(s, "struct") ||
		alEqual(s, "future") ||
		alEqual(s, "tuple") ||
		alEqual(s, "?") ||
		alEqual(s, "or"))
}

// Recognize container base types eligible for the ! uniqueness prefix.
func xaoTypeFbipBaseP(s any) any {
	return (alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Recognize specialized typed-vector constructors eligible for a length literal argument N.
// local
func xaoTypedVecCtorP(s string) bool {
	return (alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Recognize unique (!-prefixed) specialized typed-vector constructors eligible for a length literal argument N.
// local
func xaoUniqTypedVecCtorP(s string) bool {
	return (alEqual(s, "!i64-vec") ||
		alEqual(s, "!f64-vec") ||
		alEqual(s, "!f32-vec") ||
		alEqual(s, "!i32-vec") ||
		alEqual(s, "!u8-vec"))
}

// Return true if a form is an exact non-negative integer literal within the length-indexed vector bound (0..1048576).
// local
func xaoValidVecLenP(x any) bool {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= 1048576))
}

// Wave-T12 #5 / Wave-T21 Pillar C: a vector length slot is a literal, header length variable, or bounded linear length expression.
// local
func xaoVecLenCtxP(x any, tpset any, subst any, depth int64) bool {
	return xaoT21VecLenCtxP(x, tpset, subst, depth)
}

// Position legality for a vector length slot (compound lengths allowed at top-level, `(? ...)`, and `fn`; atomic in record fields).
// local
func xaoVecLenPosOkP(x any, intarg any) bool {
	return xaoT21LenPosOkP(x, intarg)
}

// One header binder is either the element type or a length variable of a vector type, never both.
// local
func xaoVecElemLenClashP(elem any, lenx any) bool {
	return xaoT21LenMentionsP(elem, lenx)
}

// Record a header binder occurrence; only names bound by the enclosing generic header matter, since a free symbol
// is rejected elsewhere.
// local
func xaoTyuseNote(s string, tpset any, acc any) any {
	if ((!(tpset == nil)) && alHas(tpset, s)) {
		return alPut(acc, s, true)
	} else {
		return acc
	}
}

// Follow a symbol through the alias-argument substitution so a binder passed into a generic alias is scored in the
// position the alias actually uses it in, not the position it was written in.
// local
func xaoTyuseResolve(ty any, subst any, depth int64) any {
	if ((depth < 16) &&
		alTruthy(xaoNonNilSymP(ty)) &&
		(!(subst == nil)) &&
		alHas(subst, stringDowncase(alStr(ty)))) {
		return xaoTyuseResolve(alGet(subst, stringDowncase(alStr(ty))), subst, alWrap((depth + 1)))
	} else {
		return ty
	}
}

// Score a vector length slot (atomic or compound linear expression), resolving through alias substitutions.
// local
func xaoTyuseLenNote(x any, subst any, tpset any, lset any) any {
	return xaoT21TyuseLenNote(x, subst, tpset, lset)
}

// Queue every argument of an applied type for scanning in the enclosing substitution scope.
// local
func xaoTyusePush(args any, subst any, depth int64, stk any) any {
	if (!pairp(args)) {
		return stk
	} else {
		return xaoTyusePush(alTail(args), subst, depth, alCons([]any{alHead(args), subst, depth}, stk))
	}
}

// Bind a generic alias's parameters to the concrete arguments at this use site, resolving each argument in the
// caller's own substitution so nested alias applications stay accurate.
// local
func xaoTyuseBind(aparams any, args any, subst any, acc any) any {
	if ((!pairp(aparams)) || (!pairp(args))) {
		return acc
	} else {
		return xaoTyuseBind(
			alTail(aparams),
			alTail(args),
			subst,
			alPut(acc, alHead(aparams), xaoTyuseResolve(alHead(args), subst, 0)),
		)
	}
}

// Explicit-stack scan of a signature's surface types collecting, per header binder, whether it is used as a vector
// LENGTH index and whether it is used as an element or ordinary type, expanding declared generic aliases on the
// way. Returns `(lset . eset)`, or nil when the fuel runs out so the caller can fail safe.
// local
func xaoTyuseLoop(stk any, tpset any, aliases any, fuel int64, lset any, eset any) any {
	if (fuel <= 0) {
		return nil
	} else if (stk == nil) {
		return alCons(lset, eset)
	} else {
		it := alHead(stk)
		ty := alAt(it, 0)
		subst := alAt(it, 1)
		depth := alAt(it, 2)
		rem := alTail(stk)
		if alTruthy(xaoNonNilSymP(ty)) {
			s := stringDowncase(alStr(ty))
			if ((!(subst == nil)) && alHas(subst, s) && (depth < 24)) {
				return xaoTyuseLoop(
					alCons([]any{alGet(subst, s), nil, alWrap((depth + 1))}, rem),
					tpset,
					aliases,
					alWrap((fuel - 1)),
					lset,
					eset,
				)
			} else {
				return xaoTyuseLoop(rem, tpset, aliases, alWrap((fuel - 1)), lset, xaoTyuseNote(s, tpset, eset))
			}
		} else if (pairp(ty) && alTruthy(xaoProperListP(ty)) && alTruthy(xaoNonNilSymP(alHead(ty)))) {
			s := stringDowncase(alStr(alHead(ty)))
			args := alTail(ty)
			argc := xaoProperListLen(args)
			entry := func() any { if ((!(aliases == nil)) && alHas(aliases, s)) { return alGet(aliases, s) }; return nil }()
			if alEqual(s, "quote") {
				return xaoTyuseLoop(rem, tpset, aliases, alWrap((fuel - 1)), lset, eset)
			} else if ((alEqual(s, "vec") || alEqual(s, "!vec") || alEqual(s, "&vec")) && (argc == 2)) {
				return xaoTyuseLoop(
					alCons([]any{alHead(args), subst, depth}, rem),
					tpset,
					aliases,
					alWrap((fuel - 1)),
					xaoTyuseLenNote(alHead(alTail(args)), subst, tpset, lset),
					eset,
				)
			} else if (alTruthy(xaoT21AnyPackedVecCtorP(s)) && (argc == 1)) {
				return xaoTyuseLoop(
					rem,
					tpset,
					aliases,
					alWrap((fuel - 1)),
					xaoTyuseLenNote(alHead(args), subst, tpset, lset),
					eset,
				)
			} else if ((!(entry == nil)) &&
				alEq(alAt(entry, 0), alSym("alias")) &&
				(depth < 24) &&
				(argc == xaoProperListLen(alAt(entry, 1)))) {
				return xaoTyuseLoop(
					alCons([]any{
						alAt(entry, 2),
						xaoTyuseBind(alAt(entry, 1), args, subst, map[any]any{}),
						alWrap((depth + 1)),
					}, rem),
					tpset,
					aliases,
					alWrap((fuel - 1)),
					lset,
					eset,
				)
			} else {
				return xaoTyuseLoop(
					xaoTyusePush(args, subst, depth, rem),
					tpset,
					aliases,
					alWrap((fuel - 1)),
					lset,
					xaoTyuseNote(s, tpset, eset),
				)
			}
		} else {
			return xaoTyuseLoop(rem, tpset, aliases, alWrap((fuel - 1)), lset, eset)
		}
	}
}

// Return true when any scanned binder is used both ways.
// local
func xaoTyuseClashLoop(ks []string, eset any) bool {
	if (ks == nil) {
		return nil
	} else if alHas(eset, alHead(ks)) {
		return true
	} else {
		return xaoTyuseClashLoop(alTail(ks), eset)
	}
}

// Collect the declared type of every parameter spec (bare, typed or refined) for the signature scan.
// local
func xaoTyuseParamTypes(params any, acc any) any {
	if (!pairp(params)) {
		return acc
	} else {
		pt := xaoParamType(alHead(params))
		return xaoTyuseParamTypes(
			alTail(params),
			func() any { if (pt == nil) { return acc }; return alCons(pt, acc) }(),
		)
	}
}

// A header binder that is both a vector length index and an element or ordinary type makes the whole signature
// unclassifiable (`alien-verify` rejects it), so alien-opt must keep such a def verbatim rather than optimize
// around an annotation it cannot read. Fails safe: an exhausted scan budget also reports a clash.
func xaoDefLengthClashP(params any, rawret any, tpset any, aliases any) bool {
	if ((tpset == nil) || (mapKeys(tpset) == nil)) {
		return nil
	} else {
		tys := xaoTyuseParamTypes(
			params,
			func() any { if (rawret == nil) { return nil }; return []any{rawret} }(),
		)
		r := xaoTyuseLoop(xaoTyusePush(tys, nil, 0, nil), tpset, aliases, 4096, map[any]any{}, map[any]any{})
		if (r == nil) {
			return true
		} else {
			return xaoTyuseClashLoop(mapKeys(alHead(r)), alTail(r))
		}
	}
}

// Wave-T12 #4: a singleton symbol literal type `'ok` reads as `(quote ok)`; only a real symbol qualifies, so
// `'nil`, `'t`, `'3`, `'"s"` and `'(a b)` are not singleton symbol types.
// local
func xaoSymLitTypeP(x any) bool {
	return (pairp(x) &&
		alTruthy(xaoListLenEq(x, 2)) &&
		alEq(alHead(x), alSym("quote")) &&
		alTruthy(xaoNonNilSymP(alHead(alTail(x)))) &&
		(!(alEq(alHead(alTail(x)), true))) &&
		(alLen(alStr(alHead(alTail(x)))) > 0))
}

// A singleton symbol type declares one exact symbol value, so it is legal only in parameter, return, union member
// and struct or ADT field positions, never nested inside a container type argument.
// local
func xaoSymLitTypePosP(intarg any) bool {
	return ((intarg == nil) || alEq(intarg, alSym("or")) || alEq(intarg, alSym("field")))
}

// Membership test for one quoted symbol among the remaining members of a union type.
// local
func xaoSymLitMemberP(s any, rest any) bool {
	if (!pairp(rest)) {
		return nil
	} else if (alTruthy(xaoSymLitTypeP(alHead(rest))) && alEq(alHead(alTail(alHead(rest))), s)) {
		return true
	} else {
		return xaoSymLitMemberP(s, alTail(rest))
	}
}

// Does this union member tree contain a singleton symbol literal? A nested union carrying one cannot be checked
// for coverage or duplicates by a flat scan, so a union mixing nesting with singletons is treated as malformed.
// local
func xaoUnionHasSymLitP(args any, depth int64) bool {
	if ((!pairp(args)) || (depth >= 16)) {
		return nil
	} else if alTruthy(xaoSymLitTypeP(alHead(args))) {
		return true
	} else if (pairp(alHead(args)) &&
		alTruthy(xaoProperListP(alHead(args))) &&
		alTruthy(xaoNonNilSymP(alHead(alHead(args)))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(args)))), "or") &&
		alTruthy(xaoUnionHasSymLitP(alTail(alHead(args)), alWrap((depth + 1))))) {
		return true
	} else {
		return xaoUnionHasSymLitP(alTail(args), depth)
	}
}

// A nested union inside a union whose members include singleton symbol literals is rejected, matching the
// verifier, which only reads a FLAT closed union of singleton symbols.
// local
func xaoUnionNestedSymP(args any) bool {
	if (!pairp(args)) {
		return nil
	} else if (pairp(alHead(args)) &&
		alTruthy(xaoProperListP(alHead(args))) &&
		alTruthy(xaoNonNilSymP(alHead(alHead(args)))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(args)))), "or") &&
		alTruthy(xaoUnionHasSymLitP(alTail(alHead(args)), 0))) {
		return true
	} else {
		return xaoUnionNestedSymP(alTail(args))
	}
}

// A union repeating one singleton symbol literal is rejected by the Wave-T12 grammar, so alien-opt treats it as
// malformed and keeps the declaration verbatim rather than optimizing around it.
// local
func xaoOrDupSymLitP(args any) bool {
	if (!pairp(args)) {
		return nil
	} else if (alTruthy(xaoSymLitTypeP(alHead(args))) &&
		alTruthy(xaoSymLitMemberP(alHead(alTail(alHead(args))), alTail(args)))) {
		return true
	} else {
		return xaoOrDupSymLitP(alTail(args))
	}
}

// Wave-T12 #6: every predicate of a refinement type is a contract form, so a non-pair in the predicate tail means
// the form is an ordinary applied type rather than a refinement.
// local
func xaoRefinePredsP(ps any) bool {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) && (!alTruthy(xaoFlFormP(alHead(ps))))) {
		return xaoRefinePredsP(alTail(ps))
	} else {
		return nil
	}
}

// A refinement binder names the refined value itself, so it must be a fresh plain symbol: `t`, an effect sigil, a
// qualified name, a builtin type name or a declared nominal `struct`/`data` name would make the form an ordinary
// applied type instead. Type aliases are per-declaration and do not block binders in other aliases, so
// `(type P (i64 p (>= p 1)))` and `(type Q (i64 p (<= p 10)))` coexist cleanly.
// local
func xaoRefineBinderP(b any, curAl any, visiting any) bool {
	return (alTruthy(xaoNonNilSymP(b)) &&
		(!(alEq(b, true))) &&
		(!alTruthy(xaoSymBangP(b))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(b))
			return ((alLen(s) > 0) &&
				(!alTruthy(xaoStrHasSlash(s))) &&
				(!(alEqual(s, "_"))) &&
				(!alTruthy(xaoBuiltinTypeNameP(s))) &&
				(!alTruthy(xaoBuiltinTypeCtorP(s))) &&
				((curAl == nil) ||
					(!(alHas(curAl, s))) ||
					(!(alEq(alAt(alGet(curAl, s), 0), alSym("nominal")))) ||
					((!(visiting == nil)) && alHas(visiting, s))))
		}()))
}

// A refinement type expression is `(Base binder pred ...)` of length >= 3; alien-opt recognizes the shape only to
// accept it, keeps every predicate verbatim and never reasons about any of them.
// local
func xaoRefineTypeFormP(expr any, curAl any, visiting any) bool {
	return (pairp(expr) &&
		alTruthy(xaoProperListP(expr)) &&
		(xaoProperListLen(expr) >= 3) &&
		(xaoProperListLen(alTail(alTail(expr))) <= 64) &&
		alTruthy(xaoNonNilSymP(alHead(expr))) &&
		alTruthy(xaoRefineBinderP(alHead(alTail(expr)), curAl, visiting)) &&
		alTruthy(xaoRefinePredsP(alTail(alTail(expr)))))
}

// A refinement TYPE is confined to an alias target and to struct or ADT fields. Written directly as a parameter
// or return type it is shape-identical to a parameterized type application, so alien-verify and alien-lean reject
// it and alien-opt must treat the def carrying one as unclassifiable and keep it verbatim. No declaration target
// is being read at a parameter or return position, so no binder is exempt from the shadowing rule here.
func xaoInlineRefineTypeP(ty any, tpset any, tctx any) bool {
	al := xaoTctxAliases(tctx)
	return (pairp(ty) &&
		alTruthy(xaoProperListP(ty)) &&
		alTruthy(xaoNonNilSymP(alHead(ty))) &&
		alTruthy(xaoRefineTypeFormP(ty, al, nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(alHead(ty)))
			return alAnd(
				(!(alTruthy(xaoDeclGenericHeadP(s, al)))),
				func() any {
					return alOr(xaoRefineBaseKnownP(s, tpset, al), func() any { return xaoBuiltinTypeCtorP(s) })
				},
			)
		}()))
}

// A refinement rides on a parameter, return or field declaration; a nested container position cannot discharge the
// predicate, so refinements stay rejected there exactly as a length index is.
// local
func xaoRefineTypePosP(intarg any) bool {
	return ((intarg == nil) || alEq(intarg, alSym("field")))
}

// A head naming a declared generic alias or nominal type is an ordinary type application with arguments, never a
// refinement over a 0-arity base.
// local
func xaoDeclGenericHeadP(s string, curAl any) bool {
	return ((!(curAl == nil)) && alHas(curAl, s) && (!(alAt(alGet(curAl, s), 1) == nil)))
}

// A refinement base is 0-arity: a builtin type name, an in-scope type parameter, or a declared 0-arity alias or
// nominal type. Anything else is only a base when the file may name user types at all.
// local
func xaoRefineBaseKnownP(s string, tpset any, curAl any) bool {
	return (alTruthy(xaoBuiltinTypeNameP(s)) ||
		((!(tpset == nil)) && alHas(tpset, s)) ||
		((!(curAl == nil)) && alHas(curAl, s) && (alAt(alGet(curAl, s), 1) == nil)))
}

// Every predicate heads with a comparison, boolean or type-test operator. Required only of a refinement over an
// UNDECLARED user base, where the shape is otherwise indistinguishable from a malformed applied type, so a
// previously rejected form such as `(MyType a (!vec i64))` keeps failing closed.
// local
func xaoRefinePredsStrictP(ps any) bool {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if alTruthy(xaoRetPredHeadP(alHead(ps))) {
		return xaoRefinePredsStrictP(alTail(ps))
	} else {
		return nil
	}
}

// Guard the refinement reading of an applied form: a known 0-arity base accepts any contract predicate, while an
// undeclared user base must neither be an expression, effect or definition head nor carry non-predicate arguments.
// local
func xaoRefineHeadOkP(s string, tpset any, curAl any) bool {
	return xaoRefineBaseKnownP(s, tpset, curAl)
}

// Recognize built-in parameterized type constructors including length-indexed typed vectors.
func xaoBuiltinTypeCtorP(s any) any {
	return alOr(
		alEqual(s, "vec"),
		func() any {
			return alOr(
				alEqual(s, "!vec"),
				func() any {
					return alOr(
						alEqual(s, "&vec"),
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
														alEqual(s, "!map"),
														func() any {
															return alOr(
																alEqual(s, "pair"),
																func() any {
																	return alOr(
																		alEqual(s, "values"),
																		func() any {
																			return alOr(
																				alEqual(s, "fn"),
																				func() any {
																					return alOr(
																						alEqual(s, "struct"),
																						func() any {
																							return alOr(
																								alEqual(s, "?"),
																								func() any {
																									return alOr(
																										alEqual(s, "tuple"),
																										func() any {
																											return alOr(
																												alEqual(s, "future"),
																												func() any {
																													return alOr(
																														alEqual(s, "pid"),
																														func() any {
																															return alOr(alEqual(s, "or"), func() any { return xaoT21AnyPackedVecCtorP(s) })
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

// Extract the effect-parameter set from a bare `epset` map, a `(epset . aliases)` pair, or a `#(tctx epset aliases tpset [ctors])` vector.
func xaoTctxEpset(tctx any) any {
	if (vecp(tctx) && (alLen(tctx) >= 4) && alEq(alAt(tctx, 0), alSym("tctx"))) {
		return alAt(tctx, 1)
	} else if pairp(tctx) {
		return alHead(tctx)
	} else {
		return tctx
	}
}

// Extract the type-declaration map from a type context pair or vector, or nil for a bare `epset` map.
func xaoTctxAliases(tctx any) any {
	if (vecp(tctx) && (alLen(tctx) >= 4) && alEq(alAt(tctx, 0), alSym("tctx"))) {
		return alAt(tctx, 2)
	} else if pairp(tctx) {
		return alTail(tctx)
	} else {
		return nil
	}
}

// Extract the enclosing value type-parameter set from a `#(tctx epset aliases tpset [ctors])` vector, or nil otherwise.
// local
func xaoTctxTpset(tctx any) any {
	if (vecp(tctx) && (alLen(tctx) >= 4) && alEq(alAt(tctx, 0), alSym("tctx"))) {
		return alAt(tctx, 3)
	} else {
		return nil
	}
}

// Remove every key in `ks` from an alias map so generic function type parameters shadow same-named top-level aliases.
// local
func xaoDelStrKeysLoop(ks []any, al any) any {
	if (ks == nil) {
		return al
	} else {
		return xaoDelStrKeysLoop(alTail(ks), alDel(al, alHead(ks)))
	}
}

// Return `aliases` with any names bound by `tpset` removed (O(1) no-op when `tpset` is empty).
func xaoAliasesWithoutTpset(aliases any, tpset any) any {
	if ((aliases == nil) || (tpset == nil) || (alLen(tpset) == 0)) {
		return aliases
	} else {
		return xaoDelStrKeysLoop(mapKeys(tpset), aliases)
	}
}

// Extract the caller-scoped alias map from `tctx` with any enclosing generic type parameters shadowed out.
func xaoTctxCallerAliases(tctx any) any {
	return xaoAliasesWithoutTpset(xaoTctxAliases(tctx), xaoTctxTpset(tctx))
}

// Extract the cached ADT/struct constructor index from `tctx`, building it from `aliases` on demand when absent.
func xaoTctxCtors(tctx any) any {
	if (vecp(tctx) &&
		(alLen(tctx) >= 5) &&
		alEq(alAt(tctx, 0), alSym("tctx")) &&
		(!(alAt(tctx, 4) == nil))) {
		return alAt(tctx, 4)
	} else {
		al := xaoTctxAliases(tctx)
		if (al == nil) {
			return map[any]any{}
		} else {
			return xaoBuildCtorsFromAliases(al)
		}
	}
}

// Build a compact `(epset . aliases)` type context pair (nil when both components are absent).
func xaoMakeTctx(epset any, aliases any) any {
	if ((epset == nil) && (aliases == nil)) {
		return nil
	} else {
		return alCons(epset, aliases)
	}
}

// Build a full type context carrying effect params, top-level type declarations, and enclosing value type params.
// local
func xaoMakeTctxFull(epset any, aliases any, tpset any) any {
	if ((epset == nil) && (aliases == nil) && (tpset == nil)) {
		return nil
	} else if (tpset == nil) {
		return alCons(epset, aliases)
	} else {
		return []any{alSym("tctx"), epset, aliases, tpset}
	}
}

// Build a full type context also carrying the precomputed ADT/struct constructor index for match-binder typing.
// local
func xaoMakeTctxFullCtors(epset any, aliases any, tpset any, ctors any) any {
	if (ctors == nil) {
		return xaoMakeTctxFull(epset, aliases, tpset)
	} else {
		return []any{alSym("tctx"), epset, aliases, tpset, ctors}
	}
}

// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after flattening nested `(or ...)`.
func xaoOrHasNonNilLoop(stk any) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (e == nil) {
			return xaoOrHasNonNilLoop(rem)
		} else if (pairp(e) &&
			alTruthy(xaoProperListP(e)) &&
			symbolp(alHead(e)) &&
			(!(alHead(e) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(e))), "or")) {
			return xaoOrHasNonNilLoop(xaoAppendFast(alTail(e), rem))
		} else {
			return true
		}
	}
}

// Return true if a union member list contains at least one non-nil type member (rejecting all-nil `(or nil nil)`).
func xaoOrHasNonNilP(args any) bool {
	return xaoOrHasNonNilLoop(args)
}

// Lowercase a list of type-parameter symbols into a string list for generic alias instantiation.
func xaoLowerSymsLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaoLowerSymsLoop(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// Push type arguments onto an explicit validation worklist tagged with inner-argument context.
func xaoPushTargsTag[A any, B any](xs []A, tag B, stk []struct{ Head A; Tail B }) []struct{ Head A; Tail B } {
	if (xs == nil) {
		return stk
	} else {
		return xaoPushTargsTag(alTail(xs), tag, alCons(alCons(alHead(xs), tag), stk))
	}
}

// Push type arguments onto the alias-aware validation worklist, preserving each item's subst, visiting set, depth, and active decl table.
func xaoPushTargsCtx(xs any, tag any, subst any, visiting any, depth int64, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaoPushTargsCtx(
			alTail(xs),
			tag,
			subst,
			visiting,
			depth,
			alCons([]any{alHead(xs), tag, subst, visiting, depth, nil}, stk),
		)
	}
}

// Push type arguments onto the alias-aware worklist with an explicit active declaration table `cur-al`.
// local
func xaoPushTargsCtxAl(xs any, tag any, subst any, visiting any, depth int64, curAl any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaoPushTargsCtxAl(
			alTail(xs),
			tag,
			subst,
			visiting,
			depth,
			curAl,
			alCons([]any{alHead(xs), tag, subst, visiting, depth, curAl}, stk),
		)
	}
}

// Convert a legacy `(expr . intarg)` stack list into alias-aware worklist entries.
func xaoLiftTargsStk(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		return xaoLiftTargsStk(
			alTail(xs),
			alCons([]any{alHead(it), alTail(it), nil, map[any]any{}, 0, nil}, acc),
		)
	}
}

// Validate a single effect symbol (concrete cap or in-scope/substituted effect variable) under `epset` and alias `subst`.
// local
func xaoValidEffSymCtxP(sym any, epset any, subst any, depth int64) bool {
	if alTruthy(xaoValidCapSymP(sym)) {
		return true
	} else if (!alTruthy(xaoEparamSymP(sym))) {
		return nil
	} else {
		low := stringDowncase(alStr(sym))
		if ((!(subst == nil)) && alHas(subst, low)) {
			if (depth >= 32) {
				return nil
			} else {
				bnd := alGet(subst, low)
				if alEq(alAt(bnd, 3), alSym("eff")) {
					return xaoValidFnEffSpecCtxP(alAt(bnd, 0), epset, alAt(bnd, 1), alWrap((depth + 1)))
				} else {
					panic("non-exhaustive")
				}
			}
		} else if ((!(epset == nil)) && alHas(epset, low)) {
			return true
		} else {
			return nil
		}
	}
}

// Validate every entry of a parenthesized effect list `(!io !e ...)` under `epset` and alias `subst`.
// local
func xaoValidEffListCtxP(xs any, epset any, subst any, depth int64) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaoValidEffSymCtxP(alHead(xs), epset, subst, depth))) {
		return xaoValidEffListCtxP(alTail(xs), epset, subst, depth)
	} else {
		return nil
	}
}

// Validate an effect spec (`()`, `!pure`, `!cap`, in-scope/substituted `!e`, or `(!c1 !e ...)`) under `epset` and alias `subst`.
// local
func xaoValidFnEffSpecCtxP(eff any, epset any, subst any, depth int64) bool {
	if (eff == nil) {
		return true
	} else if (symbolp(eff) && alEqual(stringDowncase(alStr(eff)), "!pure")) {
		return true
	} else if alTruthy(xaoValidEffSymCtxP(eff, epset, subst, depth)) {
		return true
	} else if (pairp(eff) && alTruthy(xaoValidEffListCtxP(eff, epset, subst, depth))) {
		return true
	} else {
		return nil
	}
}

// Push union arguments onto the substitution-aware non-nil union checker worklist.
// local
func xaoPushOrCtxArgs(xs any, subst any, visiting any, depth int64, aliases any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaoPushOrCtxArgs(
			alTail(xs),
			subst,
			visiting,
			depth,
			aliases,
			alCons([]any{alHead(xs), subst, visiting, depth, aliases}, stk),
		)
	}
}

// Bind alias parameters for substitution-aware union non-nil checking without mutating caller state.
// local
func xaoBindOrSubst(aparams any, args any, callerSubst any, callerVis any, callerAl any, acc any) any {
	if ((aparams == nil) || (args == nil)) {
		return acc
	} else {
		ap := alHead(aparams)
		kind := func() any { if ((alLen(ap) > 0) && (alAt(ap, 0) == 33)) { return alSym("eff") }; return alSym("val") }()
		return xaoBindOrSubst(
			alTail(aparams),
			alTail(args),
			callerSubst,
			callerVis,
			callerAl,
			alPut(acc, ap, []any{alHead(args), callerSubst, callerVis, kind, callerAl}),
		)
	}
}

// Iterative worklist checking that an `(or ...)` union contains at least one non-nil member after alias and subst expansion.
// local
func xaoOrHasNonNilCtxLoop(stk any) bool {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		e := alAt(it, 0)
		subst := alAt(it, 1)
		visiting := alAt(it, 2)
		depth := alAt(it, 3)
		aliases := alAt(it, 4)
		rem := alTail(stk)
		if (e == nil) {
			return xaoOrHasNonNilCtxLoop(rem)
		} else if (symbolp(e) && (!(e == nil))) {
			s := stringDowncase(alStr(e))
			if ((!(subst == nil)) && alHas(subst, s)) {
				if (depth >= 32) {
					return nil
				} else {
					bnd := alGet(subst, s)
					return xaoOrHasNonNilCtxLoop(alCons([]any{alAt(bnd, 0), alAt(bnd, 1), alAt(bnd, 2), alWrap((depth + 1)), alAt(bnd, 4)}, rem))
				}
			} else if ((!(aliases == nil)) && alHas(aliases, s)) {
				entry := alGet(aliases, s)
				if (alEq(alAt(entry, 0), alSym("alias")) && (alAt(entry, 1) == nil)) {
					if ((depth >= 32) || alHas(visiting, s)) {
						return nil
					} else {
						eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
						return xaoOrHasNonNilCtxLoop(alCons([]any{alAt(entry, 2), nil, alPut(visiting, s, true), alWrap((depth + 1)), eal}, rem))
					}
				} else {
					return true
				}
			} else {
				return true
			}
		} else if (pairp(e) && alTruthy(xaoProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
			s := stringDowncase(alStr(alHead(e)))
			args := alTail(e)
			if alEqual(s, "or") {
				return xaoOrHasNonNilCtxLoop(xaoPushOrCtxArgs(reverse(args), subst, visiting, depth, aliases, rem))
			} else if ((!(aliases == nil)) && alHas(aliases, s)) {
				entry := alGet(aliases, s)
				if (alEq(alAt(entry, 0), alSym("alias")) &&
					(!(alAt(entry, 1) == nil)) &&
					(xaoProperListLen(args) == xaoProperListLen(alAt(entry, 1)))) {
					if ((depth >= 32) || alHas(visiting, s)) {
						return nil
					} else {
						bs := xaoBindOrSubst(alAt(entry, 1), args, subst, visiting, aliases, map[any]any{})
						eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
						return xaoOrHasNonNilCtxLoop(alCons([]any{alAt(entry, 2), bs, alPut(visiting, s, true), alWrap((depth + 1)), eal}, rem))
					}
				} else {
					return true
				}
			} else {
				return true
			}
		} else {
			return true
		}
	}
}

// Return true if a union member list contains at least one non-nil member after expanding aliases and generic substitutions.
// local
func xaoOrHasNonNilCtxP(args any, subst any, visiting any, depth int64, aliases any) bool {
	return xaoOrHasNonNilCtxLoop(xaoPushOrCtxArgs(reverse(args), subst, visiting, depth, aliases, nil))
}

// Bind generic alias parameters to concrete arguments, validating `!e` slots as effect specs and queueing value slots for eager validation in the caller's scope.
// local
func xaoBindAliasSubstEff(aparams any, args any, epset any, callerSubst any, callerVis any, callerAl any, depth int64, acc any, stk any) any {
	if ((aparams == nil) && (args == nil)) {
		return []any{true, acc, stk}
	} else if ((aparams == nil) || (args == nil)) {
		return []any{nil, acc, stk}
	} else {
		ap := alHead(aparams)
		arg := alHead(args)
		if ((alLen(ap) > 0) && (alAt(ap, 0) == 33)) {
			if alTruthy(xaoValidFnEffSpecCtxP(arg, epset, callerSubst, depth)) {
				return xaoBindAliasSubstEff(
					alTail(aparams),
					alTail(args),
					epset,
					callerSubst,
					callerVis,
					callerAl,
					depth,
					alPut(acc, ap, []any{arg, callerSubst, callerVis, alSym("eff"), callerAl}),
					stk,
				)
			} else {
				return []any{nil, acc, stk}
			}
		} else {
			return xaoBindAliasSubstEff(
				alTail(aparams),
				alTail(args),
				epset,
				callerSubst,
				callerVis,
				callerAl,
				depth,
				alPut(acc, ap, []any{arg, callerSubst, callerVis, alSym("val"), callerAl}),
				alCons([]any{arg, true, callerSubst, callerVis, alWrap((depth + 1)), callerAl}, stk),
			)
		}
	}
}

// Validate concrete arguments against a declared struct/data parameter list, checking `!e` slots as effect specs and queueing value slots.
// local
func xaoPushNominalArgs(aparams any, args any, epset any, subst any, visiting any, curAl any, depth int64, stk any) any {
	if ((aparams == nil) && (args == nil)) {
		return alCons(true, stk)
	} else if ((aparams == nil) || (args == nil)) {
		return alCons(nil, stk)
	} else {
		ap := alHead(aparams)
		arg := alHead(args)
		if ((alLen(ap) > 0) && (alAt(ap, 0) == 33)) {
			if alTruthy(xaoValidFnEffSpecCtxP(arg, epset, subst, depth)) {
				return xaoPushNominalArgs(alTail(aparams), alTail(args), epset, subst, visiting, curAl, depth, stk)
			} else {
				return alCons(nil, stk)
			}
		} else {
			return xaoPushNominalArgs(
				alTail(aparams),
				alTail(args),
				epset,
				subst,
				visiting,
				curAl,
				depth,
				alCons([]any{arg, true, subst, visiting, depth, curAl}, stk),
			)
		}
	}
}

// Bind generic alias parameters to their concrete argument expressions, capturing the caller's substitution map per arg.
func xaoBindAliasSubst(aparams any, args any, callerSubst any, acc any) any {
	r := xaoBindAliasSubstEff(aparams, args, nil, callerSubst, map[any]any{}, nil, 0, acc, nil)
	return alCons(alAt(r, 0), alAt(r, 1))
}

// Follow top-level `(type ...)` aliases (with cycle and depth guard) to test whether a type resolves to `list` or `(list T)`.
func xaoExpandAliasForListLoop(ty any, aliases any, visiting any, depth int64) bool {
	if alTruthy(xaoListTypeP(ty)) {
		return true
	} else if ((aliases == nil) || (depth >= 32)) {
		return nil
	} else if (symbolp(ty) && (!(ty == nil))) {
		s := stringDowncase(alStr(ty))
		if (alHas(visiting, s) || (!(alHas(aliases, s)))) {
			return nil
		} else {
			entry := alGet(aliases, s)
			if (alEq(alAt(entry, 0), alSym("alias")) && (alAt(entry, 1) == nil)) {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
				return xaoExpandAliasForListLoop(alAt(entry, 2), eal, alPut(visiting, s, true), alWrap((depth + 1)))
			} else {
				panic("non-exhaustive")
			}
		}
	} else if (pairp(ty) && alTruthy(xaoProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		s := stringDowncase(alStr(alHead(ty)))
		argc := xaoProperListLen(alTail(ty))
		if (alHas(visiting, s) || (!(alHas(aliases, s)))) {
			return nil
		} else {
			entry := alGet(aliases, s)
			if (alEq(alAt(entry, 0), alSym("alias")) && (argc == xaoProperListLen(alAt(entry, 1)))) {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return aliases }()
				return xaoExpandAliasForListLoop(alAt(entry, 2), eal, alPut(visiting, s, true), alWrap((depth + 1)))
			} else {
				panic("non-exhaustive")
			}
		}
	} else {
		return nil
	}
}

// Return true when `ty` is directly a list type or expands via `aliases` to `list` or `(list T)`.
func xaoExpandAliasForListP(ty any, aliases any) bool {
	return xaoExpandAliasForListLoop(ty, aliases, map[any]any{}, 0)
}

// Return true if a lowercased name is reserved and cannot be redefined by `(type ...)`, `(struct ...)`, or `(data ...)`.
func xaoReservedTypeAliasNameP(s string) bool {
	return (alTruthy(xaoBuiltinTypeNameP(s)) ||
		alTruthy(xaoBuiltinTypeCtorP(s)) ||
		alEqual(s, "_") ||
		alEqual(s, "data") ||
		alEqual(s, "module") ||
		alEqual(s, "import") ||
		alEqual(s, "type") ||
		alEqual(s, "record") ||
		alEqual(s, "dyn") ||
		alEqual(s, "pack-dyn") ||
		alTruthy(xaoT15SpaceNameP(s)))
}

// Explicit-stack validator checking well-formedness, arity, effect specs, length-indexed vectors, and declaration-aware expansion.
func xaoTypeExprLoopEffCtx(stk any, tpset any, epset any, allowUser any, aliases any) any {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		expr := alAt(item, 0)
		intarg := alAt(item, 1)
		subst := alAt(item, 2)
		visiting := alAt(item, 3)
		depth := alAt(item, 4)
		curAl := func() any { if ((alLen(item) > 5) && (!(alAt(item, 5) == nil))) { return alAt(item, 5) }; return aliases }()
		rem := alTail(stk)
		if alTruthy(xaoFlFormP(expr)) {
			return nil
		} else if (expr == nil) {
			if (alEq(intarg, alSym("or")) ||
				alEq(intarg, alSym("or-nested")) ||
				alEq(intarg, alSym("uarg")) ||
				alEq(intarg, alSym("field"))) {
				return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
			} else {
				return nil
			}
		} else if (symbolp(expr) && (!(expr == nil))) {
			return xaoTypeExprSymStep(
				expr,
				intarg,
				subst,
				visiting,
				depth,
				curAl,
				rem,
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else if (pairp(expr) &&
			alTruthy(xaoProperListP(expr)) &&
			symbolp(alHead(expr)) &&
			(!(alHead(expr) == nil))) {
			return xaoTypeExprAppStep(
				expr,
				intarg,
				subst,
				visiting,
				depth,
				curAl,
				rem,
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	}
}

// Validates one symbol type atom popped by xao-type-expr-loop-eff-ctx (substitution, effect var, builtin,
// type param, alias or user type) and continues with the remaining stack, or returns nil.
func xaoTypeExprSymStep(expr any, intarg any, subst any, visiting any, depth any, curAl any, rem any, tpset any, epset any, allowUser any, aliases any) any {
	s := stringDowncase(alStr(expr))
	if ((!(subst == nil)) && alHas(subst, s)) {
		if (depth >= 32) {
			return nil
		} else {
			bnd := alGet(subst, s)
			bkind := alAt(bnd, 3)
			effIntarg := func() any {
				if (alEq(bkind, alSym("val")) && alEq(intarg, alSym("uarg"))) {
					return true
				} else if (alEq(bkind, alSym("eff")) && (!(alEq(intarg, alSym("uarg"))))) {
					return alSym("bad")
				} else {
					return intarg
				}
			}()
			if alEq(effIntarg, alSym("bad")) {
				return nil
			} else {
				return xaoTypeExprLoopEffCtx(
					alCons([]any{alAt(bnd, 0), effIntarg, alAt(bnd, 1), alAt(bnd, 2), alWrap((depth + 1)), alAt(bnd, 4)}, rem),
					tpset,
					epset,
					allowUser,
					aliases,
				)
			}
		}
	} else if ((alLen(s) >= 1) && (alAt(s, 0) == 33)) {
		if ((intarg == nil) &&
			(((alLen(s) > 1) && alTruthy(xaoTypeFbipBaseP(alSub(s, 1, alLen(s))))) ||
				alTruthy(xaoT21aBangNewtypeP(s, curAl)))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else if (alEq(intarg, alSym("uarg")) && alTruthy(xaoValidFnEffSpecCtxP(expr, epset, subst, depth))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if ((intarg == nil) && (alEqual(s, "&vec") || alTruthy(xaoT21BorTypedVecCtorP(s)))) {
		return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
	} else if alTruthy(xaoBuiltinTypeNameP(s)) {
		if (alEqual(s, "values") ||
			alEqual(s, "struct") ||
			alEqual(s, "t") ||
			alEqual(s, "nil") ||
			alEqual(s, "?") ||
			alEqual(s, "tuple") ||
			alEqual(s, "or")) {
			return nil
		} else {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		}
	} else if ((!(tpset == nil)) && alHas(tpset, s)) {
		return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
	} else if ((!(curAl == nil)) && alHas(curAl, s)) {
		entry := alGet(curAl, s)
		if (!(alAt(entry, 1) == nil)) {
			return nil
		} else if alEq(alAt(entry, 0), alSym("alias")) {
			if ((depth >= 32) || alHas(visiting, s)) {
				return nil
			} else {
				eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return curAl }()
				return xaoTypeExprLoopEffCtx(
					alCons([]any{alAt(entry, 2), intarg, nil, alPut(visiting, s, true), alWrap((depth + 1)), eal}, rem),
					tpset,
					epset,
					allowUser,
					aliases,
				)
			}
		} else {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		}
	} else if (alTruthy(allowUser) &&
		(alLen(s) > 0) &&
		(!alTruthy(xaoStrHasSlash(s))) &&
		(!(alEqual(s, "_"))) &&
		(!(alEqual(s, "record"))) &&
		(!alTruthy(xaoT15SpaceNameP(s))) &&
		(!(alEqual(s, "data"))) &&
		(!(alEqual(s, "module"))) &&
		(!(alEqual(s, "import"))) &&
		(!(alEqual(s, "type")))) {
		return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
	} else {
		return nil
	}
}

// Validates one applied type form popped by xao-type-expr-loop-eff-ctx (effect spec, container ctor, fn,
// or alias/nominal/user application) and continues with its args pushed, or returns nil.
func xaoTypeExprAppStep(expr any, intarg any, subst any, visiting any, depth any, curAl any, rem any, tpset any, epset any, allowUser any, aliases any) any {
	hd := alHead(expr)
	s := stringDowncase(alStr(hd))
	args := alTail(expr)
	argc := xaoProperListLen(args)
	if (alEq(intarg, alSym("uarg")) &&
		alTruthy(xaoSymBangP(hd)) &&
		(!(alEqual(s, "!vec"))) &&
		(!(alEqual(s, "!map"))) &&
		(!alTruthy(xaoUniqTypedVecCtorP(s)))) {
		if alTruthy(xaoValidFnEffSpecCtxP(expr, epset, subst, depth)) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if alEqual(s, "quote") {
		if (alTruthy(xaoSymLitTypePosP(intarg)) && alTruthy(xaoSymLitTypeP(expr))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if alEqual(s, "dyn") {
		payload := xaoT18bDynTypes(args)
		return alAnd(
			(!(alEq(payload, alSym("bad")))),
			func() any {
				return xaoTypeExprLoopEffCtx(
					xaoPushTargsCtxAl(payload, alSym("field"), subst, visiting, depth, curAl, rem),
					tpset,
					epset,
					allowUser,
					aliases,
				)
			},
		)
	} else if alTruthy(xaoT15RecHeadP(hd)) {
		fts := xaoT15RecAppFields(expr, intarg, tpset)
		if alEq(fts, alSym("bad")) {
			return nil
		} else {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(fts), alSym("field"), subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		}
	} else if (alTruthy(xaoRefineTypePosP(intarg)) &&
		alTruthy(xaoBuiltinTypeCtorP(s)) &&
		alTruthy(xaoRefineTypeFormP(expr, curAl, visiting)) &&
		alTruthy(xaoRefinePredsStrictP(alTail(alTail(expr))))) {
		return xaoTypeExprLoopEffCtx(
			alCons([]any{hd, intarg, subst, visiting, depth, curAl}, rem),
			tpset,
			epset,
			allowUser,
			aliases,
		)
	} else if (alEqual(s, "!vec") || alEqual(s, "&vec")) {
		if ((intarg == nil) && (argc == 1)) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else if ((intarg == nil) &&
			(argc == 2) &&
			alTruthy(xaoVecLenCtxP(alHead(alTail(args)), tpset, subst, 0)) &&
			(!(alTruthy(xaoVecElemLenClashP(alHead(args), alHead(alTail(args))))))) {
			return xaoTypeExprLoopEffCtx(
				alCons([]any{alHead(args), true, subst, visiting, depth, curAl}, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alEqual(s, "!map") {
		if ((intarg == nil) && (argc == 2)) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if (alTruthy(xaoUniqTypedVecCtorP(s)) || alTruthy(xaoT21BorTypedVecCtorP(s))) {
		if ((intarg == nil) && (argc == 1) && alTruthy(xaoVecLenCtxP(alHead(args), tpset, subst, 0))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if alEqual(s, "vec") {
		if (argc == 1) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else if ((argc == 2) &&
			alTruthy(xaoVecLenCtxP(alHead(alTail(args)), tpset, subst, 0)) &&
			alTruthy(xaoVecLenPosOkP(alHead(alTail(args)), intarg)) &&
			(!(alTruthy(xaoVecElemLenClashP(alHead(args), alHead(alTail(args))))))) {
			return xaoTypeExprLoopEffCtx(
				alCons([]any{alHead(args), true, subst, visiting, depth, curAl}, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alTruthy(xaoTypedVecCtorP(s)) {
		if ((argc == 1) &&
			alTruthy(xaoVecLenCtxP(alHead(args), tpset, subst, 0)) &&
			alTruthy(xaoVecLenPosOkP(alHead(args), intarg))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if (alEqual(s, "list") ||
		alEqual(s, "pvec") ||
		alEqual(s, "?") ||
		alEqual(s, "future") ||
		alEqual(s, "pid")) {
		if (argc == 1) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(
					reverse(args),
					func() any { if (alEqual(s, "?") && (intarg == nil)) { return alSym("opt") }; return true }(),
					subst,
					visiting,
					depth,
					curAl,
					rem,
				),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alEqual(s, "or") {
		if ((argc >= 2) &&
			((argc <= 512) || (!(alTruthy(xaoUnionHasSymLitP(args, 0))))) &&
			(!alTruthy(xaoOrDupSymLitP(args))) &&
			(!alTruthy(xaoUnionNestedSymP(args))) &&
			alTruthy(xaoOrHasNonNilCtxP(args, subst, visiting, depth, curAl))) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(
					reverse(args),
					func() any { if alTruthy(xaoSymLitTypePosP(intarg)) { return alSym("or") }; return alSym("or-nested") }(),
					subst,
					visiting,
					depth,
					curAl,
					rem,
				),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if (alEqual(s, "map") || alEqual(s, "pair")) {
		if (argc == 2) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alEqual(s, "values") {
		if ((intarg == nil) && (argc >= 1)) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alEqual(s, "tuple") {
		if (argc >= 1) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(reverse(args), true, subst, visiting, depth, curAl, rem),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if alEqual(s, "struct") {
		if ((argc == 1) &&
			symbolp(alHead(args)) &&
			(!(alHead(args) == nil)) &&
			(alLen(alStr(alHead(args))) > 0) &&
			(!alTruthy(xaoSymBangP(alHead(args))))) {
			return xaoTypeExprLoopEffCtx(rem, tpset, epset, allowUser, aliases)
		} else {
			return nil
		}
	} else if alEqual(s, "fn") {
		if ((argc == 2) && alTruthy(xaoProperListP(alHead(args)))) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(
					reverse(alHead(args)),
					func() any { if (intarg == nil) { return alSym("fn") }; return true }(),
					subst,
					visiting,
					depth,
					curAl,
					alCons([]any{
						alHead(alTail(args)),
						func() any { if (intarg == nil) { return alSym("fn") }; return true }(),
						subst,
						visiting,
						depth,
						curAl,
					}, rem),
				),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else if ((argc == 3) &&
			alTruthy(xaoProperListP(alHead(args))) &&
			alTruthy(xaoValidFnEffSpecCtxP(nth(2, args), epset, subst, depth))) {
			return xaoTypeExprLoopEffCtx(
				xaoPushTargsCtxAl(
					reverse(alHead(args)),
					func() any { if (intarg == nil) { return alSym("fn") }; return true }(),
					subst,
					visiting,
					depth,
					curAl,
					alCons([]any{
						alHead(alTail(args)),
						func() any { if (intarg == nil) { return alSym("fn") }; return true }(),
						subst,
						visiting,
						depth,
						curAl,
					}, rem),
				),
				tpset,
				epset,
				allowUser,
				aliases,
			)
		} else {
			return nil
		}
	} else if (alTruthy(xaoRefineTypePosP(intarg)) &&
		alTruthy(xaoRefineTypeFormP(expr, curAl, visiting)) &&
		(!(alTruthy(xaoDeclGenericHeadP(s, curAl)))) &&
		alTruthy(xaoRefineHeadOkP(s, tpset, curAl))) {
		return xaoTypeExprLoopEffCtx(
			alCons([]any{hd, intarg, subst, visiting, depth, curAl}, rem),
			tpset,
			epset,
			allowUser,
			aliases,
		)
	} else if ((!(curAl == nil)) && alHas(curAl, s)) {
		entry := alGet(curAl, s)
		aparams := alAt(entry, 1)
		if (aparams == nil) {
			return nil
		} else if alEq(alAt(entry, 0), alSym("alias")) {
			if ((depth >= 32) || alHas(visiting, s)) {
				return nil
			} else {
				bs := xaoBindAliasSubstEff(aparams, args, epset, subst, visiting, curAl, depth, map[any]any{}, rem)
				if (alAt(bs, 0) == nil) {
					return nil
				} else {
					eal := func() any { if ((alLen(entry) > 3) && (!(alAt(entry, 3) == nil))) { return alAt(entry, 3) }; return curAl }()
					return xaoTypeExprLoopEffCtx(
						alCons([]any{alAt(entry, 2), intarg, alAt(bs, 1), alPut(visiting, s, true), alWrap((depth + 1)), eal}, alAt(bs, 2)),
						tpset,
						epset,
						allowUser,
						aliases,
					)
				}
			}
		} else {
			nr := xaoPushNominalArgs(aparams, args, epset, subst, visiting, curAl, depth, rem)
			if (alHead(nr) == nil) {
				return nil
			} else {
				return xaoTypeExprLoopEffCtx(alTail(nr), tpset, epset, allowUser, aliases)
			}
		}
	} else if (alTruthy(allowUser) &&
		(argc >= 1) &&
		(alLen(s) > 0) &&
		(!alTruthy(xaoStrHasSlash(s))) &&
		(!(alAt(s, 0) == 33)) &&
		(!alTruthy(xaoT15SpaceNameP(s))) &&
		(!alTruthy(xaoBuiltinTypeNameP(s))) &&
		(!(alEqual(s, "_"))) &&
		(!(alEqual(s, "data"))) &&
		(!(alEqual(s, "module"))) &&
		(!(alEqual(s, "import"))) &&
		(!(alEqual(s, "type"))) &&
		(!alTruthy(xaoRetPredHeadP(expr))) &&
		(!alTruthy(xaoPureOpP(hd))) &&
		(!alTruthy(xaoSpecialOpaqueHeadP(hd))) &&
		(!alTruthy(xaoDefunHeadP(hd))) &&
		(!(alEq(hd, alSym("if"))))) {
		return xaoTypeExprLoopEffCtx(
			xaoPushTargsCtxAl(reverse(args), alSym("uarg"), subst, visiting, depth, curAl, rem),
			tpset,
			epset,
			allowUser,
			aliases,
		)
	} else {
		return nil
	}
}

// Explicit-stack validator checking syntactic well-formedness, arity, and effect specs of surface type expressions (accepting bare `epset`, `(epset . aliases)`, or full `tctx`).
func xaoTypeExprLoopEff(stk any, tpset any, tctx any, allowUser any) any {
	effTpset := func() any { if (tpset == nil) { return xaoTctxTpset(tctx) }; return tpset }()
	return xaoTypeExprLoopEffCtx(
		xaoLiftTargsStk(stk, nil),
		effTpset,
		xaoTctxEpset(tctx),
		allowUser,
		xaoTctxAliases(tctx),
	)
}

// Explicit-stack validator checking syntactic well-formedness and arity of surface type expressions without effect vars.
func xaoTypeExprLoop(stk any, tpset any, allowUser any) any {
	return xaoTypeExprLoopEff(stk, tpset, nil, allowUser)
}

// Check whether an expression is a well-formed surface type within type-parameter scope `tpset` and effect/alias context `tctx`.
func xaoTypeExprPWithEff(expr any, tpset any, tctx any, allowUser any) any {
	return xaoTypeExprLoopEff([]any{alCons(expr, nil)}, tpset, tctx, allowUser)
}

// Check whether an expression is a well-formed built-in/parameterized type within type-parameter scope `tpset`.
func xaoTypeExprPWith(expr any, tpset any, allowUser any) any {
	return xaoTypeExprLoopEff([]any{alCons(expr, nil)}, tpset, nil, allowUser)
}

// Split a list of lowercased header parameter strings into `(tpset . epset)` string sets.
// local
func xaoSplitParamSetsLoop(ps any, tpset any, epset any) any {
	if (ps == nil) {
		return alCons(tpset, epset)
	} else {
		p := alHead(ps)
		if ((alLen(p) > 0) && (alAt(p, 0) == 33)) {
			return xaoSplitParamSetsLoop(alTail(ps), tpset, alPut(epset, p, true))
		} else {
			return xaoSplitParamSetsLoop(alTail(ps), alPut(tpset, p, true), epset)
		}
	}
}

// Extract struct field specs while recognizing declared type aliases and nominal types in single-field forms.
// local
func xaoExtractStructFieldsWithAliases(r2 any, tpset XaoStrSet, aliases any) any {
	if (r2 == nil) {
		return nil
	} else if ((alTail(r2) == nil) && (alHead(r2) == nil)) {
		return nil
	} else if ((alTail(r2) == nil) && pairp(alHead(r2))) {
		f0 := alHead(r2)
		if pairp(alHead(f0)) {
			return f0
		} else if (alTruthy(xaoListLenEq(f0, 2)) &&
			(alTruthy(xaoKnownFieldTypeP(alHead(alTail(f0)))) ||
				(symbolp(alHead(alTail(f0))) &&
					alTruthy(func() any {
						low := stringDowncase(alStr(alHead(alTail(f0))))
						return (alHas(tpset, low) || ((!(aliases == nil)) && alHas(aliases, low)))
					}())))) {
			return r2
		} else {
			return f0
		}
	} else {
		return r2
	}
}

// Validate every field spec in a struct or ADT variant under `(tpset, epset)` and `aliases`, rejecting duplicates and unique fields.
// local
func xaoValidateFieldSpecsLoop(fields any, tpset any, epset any, aliases any, seen any) bool {
	if (fields == nil) {
		return true
	} else if (!pairp(fields)) {
		return nil
	} else {
		sp := alHead(fields)
		if alTruthy(xaoNonNilSymP(sp)) {
			fnm := stringDowncase(alStr(sp))
			if ((alLen(fnm) == 0) || alHas(seen, fnm)) {
				return nil
			} else {
				return xaoValidateFieldSpecsLoop(alTail(fields), tpset, epset, aliases, alPut(seen, fnm, true))
			}
		} else if (pairp(sp) && alTruthy(xaoListLenEq(sp, 2)) && alTruthy(xaoNonNilSymP(alHead(sp)))) {
			fnm := stringDowncase(alStr(alHead(sp)))
			if ((alLen(fnm) == 0) || alHas(seen, fnm)) {
				return nil
			} else if alTruthy(xaoTypeExprLoopEffCtx(
				[]any{[]any{alHead(alTail(sp)), alSym("field"), nil, map[any]any{}, 0, nil}},
				tpset,
				epset,
				true,
				aliases,
			)) {
				return xaoValidateFieldSpecsLoop(alTail(fields), tpset, epset, aliases, alPut(seen, fnm, true))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Validate every variant and its field type annotations in a `(data ...)` declaration, rejecting reserved, duplicate, or >64 variants.
// local
func xaoValidateDataVariantsLoop(vs any, tpset any, epset any, aliases any, seenVars any, idx int64) any {
	if (vs == nil) {
		return alCons(true, seenVars)
	} else if ((!pairp(vs)) || (idx >= 64)) {
		return alCons(nil, seenVars)
	} else {
		v := alHead(vs)
		if alTruthy(xaoNonNilSymP(v)) {
			vname := stringDowncase(alStr(v))
			if ((alLen(vname) == 0) ||
				alEqual(vname, "nil") ||
				alEqual(vname, "t") ||
				alEqual(vname, "_") ||
				alHas(seenVars, vname)) {
				return alCons(nil, seenVars)
			} else {
				return xaoValidateDataVariantsLoop(
					alTail(vs),
					tpset,
					epset,
					aliases,
					alPut(seenVars, vname, true),
					alWrap((idx + 1)),
				)
			}
		} else if (pairp(v) && alTruthy(xaoProperListP(v)) && alTruthy(xaoNonNilSymP(alHead(v)))) {
			vname := stringDowncase(alStr(alHead(v)))
			if ((alLen(vname) == 0) ||
				alEqual(vname, "nil") ||
				alEqual(vname, "t") ||
				alEqual(vname, "_") ||
				alHas(seenVars, vname)) {
				return alCons(nil, seenVars)
			} else if alTruthy(xaoValidateFieldSpecsLoop(alTail(v), tpset, epset, aliases, map[any]any{})) {
				return xaoValidateDataVariantsLoop(
					alTail(vs),
					tpset,
					epset,
					aliases,
					alPut(seenVars, vname, true),
					alWrap((idx + 1)),
				)
			} else {
				return alCons(nil, seenVars)
			}
		} else {
			return alCons(nil, seenVars)
		}
	}
}

// Collect local `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in one scope, rejecting duplicate names per scope.
// local
func xaoCollectTypeDeclsLoop(forms any, aliases any, decls any, seen any) any {
	if (forms == nil) {
		return []any{true, aliases, reverse(decls), seen}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hd := alHead(f)
			if alEq(hd, alSym("type")) {
				if (!(alTruthy(xaoProperListP(f)) &&
					alTruthy(xaoListLenEq(f, 3)) &&
					alTruthy(xaoTypeHdrValidP(alHead(alTail(f)))))) {
					return []any{nil, aliases, nil, seen}
				} else {
					hdr := alHead(alTail(f))
					name := stringDowncase(alStr(xaoTypeHdrName(hdr)))
					aps := xaoLowerSymsLoop(xaoTypeHdrParams(hdr), nil)
					ent := []any{alSym("alias"), aps, nth(2, f)}
					if (alTruthy(xaoReservedTypeAliasNameP(name)) ||
						alTruthy(xaoStrHasSlash(name)) ||
						alHas(seen, name)) {
						return []any{nil, aliases, nil, seen}
					} else {
						return xaoCollectTypeDeclsLoop(
							alTail(forms),
							alPut(aliases, name, ent),
							alCons(alCons(name, ent), decls),
							alPut(seen, name, true),
						)
					}
				}
			} else if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
				if (!(alTruthy(xaoProperListP(f)) &&
					(xaoProperListLen(f) >= 2) &&
					alTruthy(xaoTypeHdrValidP(alHead(alTail(f)))))) {
					return []any{nil, aliases, nil, seen}
				} else {
					hdr := alHead(alTail(f))
					name := stringDowncase(alStr(xaoTypeHdrName(hdr)))
					aps := xaoLowerSymsLoop(xaoTypeHdrParams(hdr), nil)
					ent := []any{alSym("nominal"), aps, alTail(alTail(f)), alSym("struct")}
					if (alTruthy(xaoReservedTypeAliasNameP(name)) ||
						alTruthy(xaoStrHasSlash(name)) ||
						alHas(seen, name)) {
						return []any{nil, aliases, nil, seen}
					} else {
						return xaoCollectTypeDeclsLoop(
							alTail(forms),
							alPut(aliases, name, ent),
							alCons(alCons(name, ent), decls),
							alPut(seen, name, true),
						)
					}
				}
			} else if alEq(hd, alSym("newtype")) {
				nr := xaoT21aCollectEntry(f, seen)
				if (alAt(nr, 0) == nil) {
					return []any{nil, aliases, nil, seen}
				} else {
					nm := alAt(nr, 1)
					ent := alAt(nr, 2)
					return xaoCollectTypeDeclsLoop(
						alTail(forms),
						alPut(aliases, nm, ent),
						alCons(alCons(nm, ent), decls),
						alPut(seen, nm, true),
					)
				}
			} else if alEq(hd, alSym("data")) {
				if (!(alTruthy(xaoProperListP(f)) &&
					(xaoProperListLen(f) >= 2) &&
					alTruthy(xaoTypeHdrValidP(alHead(alTail(f)))))) {
					return []any{nil, aliases, nil, seen}
				} else {
					hdr := alHead(alTail(f))
					name := stringDowncase(alStr(xaoTypeHdrName(hdr)))
					aps := xaoLowerSymsLoop(xaoTypeHdrParams(hdr), nil)
					ent := []any{alSym("nominal"), aps, alTail(alTail(f)), alSym("data")}
					if (alTruthy(xaoReservedTypeAliasNameP(name)) ||
						alTruthy(xaoStrHasSlash(name)) ||
						alHas(seen, name)) {
						return []any{nil, aliases, nil, seen}
					} else {
						return xaoCollectTypeDeclsLoop(
							alTail(forms),
							alPut(aliases, name, ent),
							alCons(alCons(name, ent), decls),
							alPut(seen, name, true),
						)
					}
				}
			} else {
				return xaoCollectTypeDeclsLoop(alTail(forms), aliases, decls, seen)
			}
		} else {
			return xaoCollectTypeDeclsLoop(alTail(forms), aliases, decls, seen)
		}
	}
}

// Collect top-level `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations into a declaration map.
func xaoCollectTypeAliasesLoop(forms any, aliases any) any {
	r := xaoCollectTypeDeclsLoop(forms, aliases, nil, map[any]any{})
	return alCons(alAt(r, 0), alAt(r, 1))
}

// Build a lowercased string set from a list of lowercased type-parameter names.
func xaoStrListToSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaoStrListToSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Validate every collected `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` body under its own `(tpset, epset)` and per-scope variant tracking.
// local
func xaoValidateTypeDeclsLoop(decls any, aliases any, seenVars any) bool {
	if (decls == nil) {
		return true
	} else {
		d := alHead(decls)
		k := alHead(d)
		entry := alTail(d)
		psets := xaoSplitParamSetsLoop(alAt(entry, 1), map[any]any{}, map[any]any{})
		tpset := alHead(psets)
		epset := alTail(psets)
		if alEq(alAt(entry, 0), alSym("alias")) {
			if alTruthy(xaoTypeExprLoopEffCtx(
				[]any{[]any{alAt(entry, 2), nil, nil, alPut(map[any]any{}, k, true), 0, nil}},
				tpset,
				epset,
				true,
				aliases,
			)) {
				return xaoValidateTypeDeclsLoop(alTail(decls), aliases, seenVars)
			} else {
				panic("non-exhaustive")
			}
		} else if alEq(alAt(entry, 3), alSym("newtype")) {
			if alTruthy(xaoT21aValidateBase(alAt(entry, 2), tpset, epset, aliases)) {
				return xaoValidateTypeDeclsLoop(alTail(decls), aliases, seenVars)
			} else {
				panic("non-exhaustive")
			}
		} else if alEq(alAt(entry, 3), alSym("struct")) {
			fields := xaoExtractStructFieldsWithAliases(alAt(entry, 2), tpset, aliases)
			if alTruthy(xaoValidateFieldSpecsLoop(fields, tpset, epset, aliases, map[any]any{})) {
				return xaoValidateTypeDeclsLoop(alTail(decls), aliases, seenVars)
			} else {
				panic("non-exhaustive")
			}
		} else {
			vr := xaoValidateDataVariantsLoop(alAt(entry, 2), tpset, epset, aliases, seenVars, 0)
			if alTruthy(alHead(vr)) {
				return xaoValidateTypeDeclsLoop(alTail(decls), aliases, alTail(vr))
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Validate every collected declaration entry in `aliases` by key list.
func xaoValidateTypeAliasesLoop(ks any, aliases any) bool {
	if (ks == nil) {
		return true
	} else {
		k := alHead(ks)
		entry := alGet(aliases, k)
		if alTruthy(xaoValidateTypeDeclsLoop([]any{alCons(k, entry)}, aliases, map[any]any{})) {
			return xaoValidateTypeAliasesLoop(alTail(ks), aliases)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Project one module's validated local type declarations onto its export set, capturing local alias scope on exported aliases.
// local
func xaoProjectExportedTdeclsLoop(ks any, al any, hasExp any, expMap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		ok := ((hasExp == nil) || alHas(expMap, alSym(k)))
		if (!alTruthy(ok)) {
			return xaoProjectExportedTdeclsLoop(alTail(ks), al, hasExp, expMap, acc)
		} else {
			ent := alGet(al, k)
			e2 := func() any {
				if alEq(alAt(ent, 0), alSym("alias")) {
					return []any{alSym("alias"), alAt(ent, 1), alAt(ent, 2), al}
				} else if alEq(alAt(ent, 0), alSym("nominal")) {
					return []any{alSym("nominal"), alAt(ent, 1), alAt(ent, 2), alAt(ent, 3), al}
				} else {
					return ent
				}
			}()
			return xaoProjectExportedTdeclsLoop(alTail(ks), al, hasExp, expMap, alPut(acc, k, e2))
		}
	}
}

// Insert qualified `pfx/tname` entries for every exported type declaration in `tmap` into `aliases`.
// local
func xaoPutPrefixedTdeclsLoop(ks any, tmap any, pfx string, aliases any) any {
	if (ks == nil) {
		return aliases
	} else {
		k := alHead(ks)
		return xaoPutPrefixedTdeclsLoop(
			alTail(ks),
			tmap,
			pfx,
			alPut(aliases, alCat(pfx, "/", k), alGet(tmap, k)),
		)
	}
}

// Insert unqualified entries for every exported type declaration in `tmap` into `aliases`.
// local
func xaoPutUnqualTdeclsLoop(ks any, tmap any, aliases any) any {
	if (ks == nil) {
		return aliases
	} else {
		k := alHead(ks)
		return xaoPutUnqualTdeclsLoop(alTail(ks), tmap, alPut(aliases, k, alGet(tmap, k)))
	}
}

// Insert unqualified entries only for names listed in an `(import M :only (...))` list.
// local
func xaoPutOnlyTdeclsLoop(xs any, tmap any, aliases any) any {
	if (xs == nil) {
		return aliases
	} else if symbolp(alHead(xs)) {
		k := stringDowncase(alStr(alHead(xs)))
		if alHas(tmap, k) {
			return xaoPutOnlyTdeclsLoop(alTail(xs), tmap, alPut(aliases, k, alGet(tmap, k)))
		} else {
			return xaoPutOnlyTdeclsLoop(alTail(xs), tmap, aliases)
		}
	} else {
		return xaoPutOnlyTdeclsLoop(alTail(xs), tmap, aliases)
	}
}

// Register qualified `mname/tname` entries for all modules present in `mod-tdecls`.
// local
func xaoSeedModQualifiedTdeclsLoop(mks any, modTdecls any, aliases any) any {
	if (mks == nil) {
		return aliases
	} else {
		mn := alHead(mks)
		tm := alGet(modTdecls, mn)
		return xaoSeedModQualifiedTdeclsLoop(
			alTail(mks),
			modTdecls,
			xaoPutPrefixedTdeclsLoop(mapKeys(tm), tm, mn, aliases),
		)
	}
}

// Apply all `(import ...)` forms in `forms` against `mod-tdecls` to bring imported type declarations into `aliases`.
// local
func xaoApplyImportsTdeclsLoop(forms any, modTdecls any, aliases any) any {
	if (forms == nil) {
		return aliases
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("import")) && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			opts := func() any { if alTruthy(xaoProperListP(alTail(alTail(f)))) { return xaoParseImportOptsStrict(alTail(alTail(f)), nil, nil, nil) }; return []any{nil, nil, nil, nil} }()
			optsOk := alAt(opts, 0)
			alias := alAt(opts, 1)
			hasOnly := alAt(opts, 2)
			onlyList := alAt(opts, 3)
			if ((optsOk == nil) || (modTdecls == nil) || (!(alHas(modTdecls, mname)))) {
				return xaoApplyImportsTdeclsLoop(alTail(forms), modTdecls, aliases)
			} else {
				tm := alGet(modTdecls, mname)
				ks := mapKeys(tm)
				al1 := func() any {
					if (!(alias == nil)) {
						return xaoPutPrefixedTdeclsLoop(ks, tm, alias, aliases)
					} else if alTruthy(hasOnly) {
						return xaoPutOnlyTdeclsLoop(onlyList, tm, aliases)
					} else {
						return xaoPutUnqualTdeclsLoop(ks, tm, aliases)
					}
				}()
				return xaoApplyImportsTdeclsLoop(alTail(forms), modTdecls, al1)
			}
		} else {
			return xaoApplyImportsTdeclsLoop(alTail(forms), modTdecls, aliases)
		}
	}
}

// Collect and validate exported type declarations for every in-file `(module M ...)` form into `mod-tdecls`.
// local
func xaoCollectInFileModTdeclsLoop(forms any, baseAliases any, modTdecls any) any {
	if (forms == nil) {
		return alCons(true, modTdecls)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			(xaoProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			mbody := alTail(alTail(f))
			mr := xaoCollectAndValidateAliasesWith(mbody, baseAliases, modTdecls)
			if (alAt(mr, 0) == nil) {
				return alCons(nil, modTdecls)
			} else {
				mal := alAt(mr, 1)
				mseen := alAt(mr, 3)
				er := xaoCollectModBodyExps(mbody, map[any]any{}, nil)
				exptm := xaoProjectExportedTdeclsLoop(mapKeys(mseen), mal, alHead(er), alTail(er), map[any]any{})
				return xaoCollectInFileModTdeclsLoop(alTail(forms), baseAliases, alPut(modTdecls, mname, exptm))
			}
		} else {
			return xaoCollectInFileModTdeclsLoop(alTail(forms), baseAliases, modTdecls)
		}
	}
}

// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, `(data ...)`, and module-exported declarations over `base-aliases` and `mod-tdecls`,
// with every Wave-T15 associated type name registered first so projections taint.
// local
func xaoCollectAndValidateAliasesWith(forms any, baseAliases any, modTdecls any) any {
	baseAl := xaoT15RegAssoc(
		forms,
		"",
		func() any { if (baseAliases == nil) { return map[any]any{} }; return baseAliases }(),
	)
	mt0 := func() any { if (modTdecls == nil) { return map[any]any{} }; return modTdecls }()
	mr := xaoCollectInFileModTdeclsLoop(forms, baseAl, mt0)
	if (alHead(mr) == nil) {
		return []any{nil, baseAl, mt0, map[any]any{}}
	} else {
		mt1 := alTail(mr)
		al0 := xaoSeedModQualifiedTdeclsLoop(mapKeys(mt1), mt1, baseAl)
		al1 := xaoApplyImportsTdeclsLoop(forms, mt1, al0)
		r := xaoCollectTypeDeclsLoop(forms, al1, nil, map[any]any{})
		if (alAt(r, 0) == nil) {
			return []any{nil, alAt(r, 1), mt1, alAt(r, 3)}
		} else {
			al2 := alAt(r, 1)
			decls := alAt(r, 2)
			seen := alAt(r, 3)
			if alTruthy(xaoValidateTypeDeclsLoop(decls, al2, map[any]any{})) {
				return []any{true, al2, mt1, seen}
			} else {
				return []any{nil, al2, mt1, seen}
			}
		}
	}
}

// Collect and validate all `(type ...)`, `(struct ...)`, `(defstruct ...)`, and `(data ...)` declarations in `forms` over `base-aliases`, returning `(ok-p . aliases)`.
func xaoCollectAndValidateAliases(forms any, baseAliases any) any {
	r := xaoCollectAndValidateAliasesWith(forms, baseAliases, map[any]any{})
	return alCons(alAt(r, 0), alAt(r, 1))
}

// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads under `tpset`/`epset`).
// local
func xaoRetMentionsResultLoopWith(stk any, tpset any, epset any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (symbolp(expr) && (!(expr == nil))) {
			if alEqual(stringDowncase(alStr(expr)), "result") {
				return true
			} else {
				return xaoRetMentionsResultLoopWith(rem, tpset, epset)
			}
		} else if pairp(expr) {
			hd := alHead(expr)
			if (symbolp(hd) &&
				(!(hd == nil)) &&
				alTruthy(func() any {
					hs := stringDowncase(alStr(hd))
					return (alEqual(hs, "quote") || alEqual(hs, "__xa_vec_lit") || alEqual(hs, "%f64"))
				}())) {
				return xaoRetMentionsResultLoopWith(rem, tpset, epset)
			} else if (symbolp(hd) &&
				(!(hd == nil)) &&
				alEqual(stringDowncase(alStr(hd)), "result") &&
				pairp(alTail(expr)) &&
				alTruthy(xaoProperListP(alTail(expr))) &&
				alTruthy(xaoTypeExprLoopEff(xaoPushTargsTag(reverse(alTail(expr)), true, nil), tpset, epset, true))) {
				return xaoRetMentionsResultLoopWith(alCons(alTail(expr), rem), tpset, epset)
			} else {
				return xaoRetMentionsResultLoopWith(alCons(alHead(expr), alCons(alTail(expr), rem)), tpset, epset)
			}
		} else {
			return xaoRetMentionsResultLoopWith(rem, tpset, epset)
		}
	}
}

// Explicit-stack walk checking whether an expression contains an unquoted reference to `result` (excluding `(Result T ...)` ADT type heads).
func xaoRetMentionsResultLoop(stk any) any {
	return xaoRetMentionsResultLoopWith(stk, nil, nil)
}

// Return true when a return-annotation subform mentions `result` unquoted under `tpset`/`epset` (indicating a refinement predicate).
// local
func xaoRetMentionsResultWithP(expr any, tpset any, epset any) any {
	return xaoRetMentionsResultLoopWith([]any{expr}, tpset, epset)
}

// Return true when a return-annotation subform mentions `result` unquoted (indicating a refinement predicate).
func xaoRetMentionsResultP(expr any) any {
	return xaoRetMentionsResultLoopWith([]any{expr}, nil, nil)
}

// Recognize known refinement predicate heads to distinguish refinements from nested parameterized types.
func xaoRetPredHeadP(p0 any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(
				symbolp(alHead(p0)),
				func() any {
					return alAnd(
						(!(alHead(p0) == nil)),
						func() any {
							return func() any {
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
									alEqual(s, "pidp") ||
									alEqual(s, "futurep") ||
									alEqual(s, "numberp") ||
									alEqual(s, "stringp") ||
									alEqual(s, "symbolp") ||
									alEqual(s, "->>"))
							}()
						},
					)
				},
			)
		},
	)
}

// Tail-recursive check whether an `(or ...)` form contains an expression/predicate branch (including nested call arguments or defined functions in `val-env`) rather than type arguments.
func xaoOrLooksLikePredLoop(stk any, valEnv any) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (numberp(e) || stringp(e) || alEq(e, true) || alTruthy(xaoFlFormP(e))) {
			return true
		} else if (e == nil) {
			return xaoOrLooksLikePredLoop(rem, valEnv)
		} else if symbolp(e) {
			if alEqual(stringDowncase(alStr(e)), "result") {
				return true
			} else {
				return xaoOrLooksLikePredLoop(rem, valEnv)
			}
		} else if (pairp(e) && alTruthy(xaoProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
			hd := alHead(e)
			hs := stringDowncase(alStr(hd))
			if alEqual(hs, "or") {
				return xaoOrLooksLikePredLoop(xaoAppendFast(alTail(e), rem), valEnv)
			} else if (alTruthy(xaoT21AnyPackedVecCtorP(hs)) &&
				(!((!(valEnv == nil)) && alEq(alMapGetOr(valEnv, hd, nil), true)))) {
				return xaoOrLooksLikePredLoop(rem, valEnv)
			} else if ((alEqual(hs, "vec") || alEqual(hs, "!vec") || alEqual(hs, "&vec")) &&
				alTruthy(xaoListLenEq(alTail(e), 2)) &&
				alTruthy(xaoT21LenShapeP(nth(2, e)))) {
				return xaoOrLooksLikePredLoop(alCons(alHead(alTail(e)), rem), valEnv)
			} else if alTruthy(xaoSymLitTypeP(e)) {
				return xaoOrLooksLikePredLoop(rem, valEnv)
			} else if (alTruthy(xaoRetPredHeadP(e)) ||
				alTruthy(xaoPureOpP(hd)) ||
				alTruthy(xaoSpecialOpaqueHeadP(hd)) ||
				alTruthy(xaoDefunHeadP(hd)) ||
				alEq(hd, alSym("if"))) {
				return true
			} else if alEqual(hs, "fn") {
				return xaoOrLooksLikePredLoop(rem, valEnv)
			} else if ((!(valEnv == nil)) &&
				((!alTruthy(xaoBuiltinTypeCtorP(hs))) || alTruthy(xaoTypedVecCtorP(hs))) &&
				alEq(alMapGetOr(valEnv, hd, nil), true)) {
				return true
			} else {
				return xaoOrLooksLikePredLoop(xaoAppendFast(alTail(e), rem), valEnv)
			}
		} else {
			return true
		}
	}
}

// Return true when an `(or ...)` return subform looks like a boolean refinement predicate rather than a union type.
func xaoOrLooksLikePredWithP(p0 any, valEnv any) bool {
	return xaoOrLooksLikePredLoop(alTail(p0), valEnv)
}

// Return true when an `(or ...)` return subform looks like a boolean refinement predicate without value-scope lookup.
func xaoOrLooksLikePredP(p0 any) bool {
	return xaoOrLooksLikePredLoop(alTail(p0), nil)
}

// Distinguish a refinement predicate from a nested type argument using optional `val-env` for defined predicate functions.
func xaoRetIsPredWithP(p0 any, tpset any, epset any, valEnv any) bool {
	if alTruthy(xaoRetMentionsResultWithP(p0, tpset, epset)) {
		return true
	} else if (pairp(p0) &&
		alTruthy(xaoProperListP(p0)) &&
		symbolp(alHead(p0)) &&
		(!(alHead(p0) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(p0))), "or")) {
		return xaoOrLooksLikePredWithP(p0, valEnv)
	} else {
		return xaoRetPredHeadP(p0)
	}
}

// Distinguish a refinement predicate from a nested type argument, treating type-like `(or ...)` forms as union types so invalid unions stay in the base type.
func xaoRetIsPredP(p0 any, tpset any, epset any) bool {
	return xaoRetIsPredWithP(p0, tpset, epset, nil)
}

// Validate generic type and effect parameters in a struct, data, or type header, rejecting empty, slash-containing, reserved, duplicate, and invalid `!` names.
func xaoTypeHdrParamsValidLoop(xs any, seen any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		p := alHead(xs)
		if (!alTruthy(xaoNonNilSymP(p))) {
			return nil
		} else {
			low := stringDowncase(alStr(p))
			if (alLen(low) == 0) {
				return nil
			} else if alTruthy(xaoStrHasSlash(low)) {
				return nil
			} else if alHas(seen, low) {
				return nil
			} else if (alAt(low, 0) == 33) {
				if alTruthy(xaoEparamSymP(p)) {
					return xaoTypeHdrParamsValidLoop(alTail(xs), alPut(seen, low, true))
				} else {
					panic("non-exhaustive")
				}
			} else if alTruthy(xaoReservedTypeAliasNameP(low)) {
				return nil
			} else {
				return xaoTypeHdrParamsValidLoop(alTail(xs), alPut(seen, low, true))
			}
		}
	}
}

// Validate a struct, data, or type declaration header (accepting type vars and valid `!e` effect binders, rejecting invalid binders and duplicates).
func xaoTypeHdrValidP(hdr any) bool {
	if (alTruthy(xaoNonNilSymP(hdr)) && (alLen(alStr(hdr)) > 0) && (!alTruthy(xaoSymBangP(hdr)))) {
		return true
	} else if (pairp(hdr) &&
		alTruthy(xaoProperListP(hdr)) &&
		alTruthy(xaoNonNilSymP(alHead(hdr))) &&
		(alLen(alStr(alHead(hdr))) > 0) &&
		(!alTruthy(xaoSymBangP(alHead(hdr)))) &&
		pairp(alTail(hdr)) &&
		alTruthy(xaoTypeHdrParamsValidLoop(alTail(hdr), map[any]any{}))) {
		return true
	} else {
		return nil
	}
}

// Extract the type name symbol from a valid plain or generic struct/data/type header, or nil if invalid.
func xaoTypeHdrName(hdr any) any {
	if alTruthy(xaoTypeHdrValidP(hdr)) {
		if pairp(hdr) {
			return alHead(hdr)
		} else {
			return hdr
		}
	} else {
		return nil
	}
}

// Extract all header parameters (value type params and `!e` effect params in positional order) from a valid parameterized struct/data/type header.
func xaoTypeHdrParams(hdr any) any {
	if (pairp(hdr) && alTruthy(xaoTypeHdrValidP(hdr))) {
		return alTail(hdr)
	} else {
		return nil
	}
}

// Extract value type parameters (excluding `!e` effect params) from a valid parameterized struct/data/type header, or nil.
func xaoTypeHdrTparams(hdr any) any {
	if (pairp(hdr) && alTruthy(xaoTypeHdrValidP(hdr))) {
		return xaoFnHdrFilterParamsLoop(alTail(hdr), nil, nil)
	} else {
		return nil
	}
}

// Extract `!e` effect parameters from a valid parameterized struct/data/type header, or nil.
func xaoTypeHdrEparams(hdr any) any {
	if (pairp(hdr) && alTruthy(xaoTypeHdrValidP(hdr))) {
		return xaoFnHdrFilterParamsLoop(alTail(hdr), true, nil)
	} else {
		return nil
	}
}

// Split a return spec into (base-type . pred-or-nil), decoding reader float atoms and respecting parameterized containers, length-indexed vectors, effect-parameterized types, unions, pids, type/effect scopes, aliases, and defined predicate functions in `val-env`.
func xaoSplitRetRefinementWithCtx(rawret any, tpset any, epset any, valEnv any) any {
	if (pairp(rawret) &&
		alTruthy(xaoListLenEq(rawret, 2)) &&
		pairp(alHead(alTail(rawret))) &&
		(!alTruthy(xaoFlFormP(alHead(alTail(rawret)))))) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		if alTruthy(xaoSymLitTypeP(p0)) {
			return alCons(rawret, nil)
		} else if (symbolp(t0) && (!(t0 == nil))) {
			ts := stringDowncase(alStr(t0))
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple") ||
				alEqual(ts, "or") ||
				alTruthy(xaoT15RecHeadP(t0))) {
				return alCons(rawret, nil)
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "&vec") ||
				alEqual(ts, "future") ||
				alEqual(ts, "pid")) {
				if alTruthy(xaoRetIsPredWithP(p0, tpset, epset, valEnv)) {
					return alCons(t0, p0)
				} else {
					return alCons(rawret, nil)
				}
			} else if (alTruthy(xaoT21AnyPackedVecCtorP(ts)) && alTruthy(xaoT21LenHeadP(p0, tpset, epset))) {
				return alCons(rawret, nil)
			} else if (alTruthy(xaoSymBangP(t0)) ||
				alTruthy(xaoBuiltinTypeNameP(ts)) ||
				((!(tpset == nil)) && alHas(tpset, ts))) {
				return alCons(t0, p0)
			} else if alTruthy(xaoRetIsPredWithP(p0, tpset, epset, valEnv)) {
				return alCons(t0, p0)
			} else if (pairp(p0) &&
				symbolp(alHead(p0)) &&
				(!(alHead(p0) == nil)) &&
				(alEqual(stringDowncase(alStr(alHead(p0))), "or") ||
					alTruthy(xaoValidCapSymP(alHead(p0))) ||
					alTruthy(xaoEparamSymP(alHead(p0))))) {
				return alCons(rawret, nil)
			} else if alTruthy(xaoTypeExprLoopEff([]any{alCons(p0, true)}, tpset, epset, true)) {
				return alCons(rawret, nil)
			} else {
				return alCons(t0, p0)
			}
		} else {
			return alCons(t0, p0)
		}
	} else {
		return alCons(rawret, nil)
	}
}

// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers, unions, pids, type params, and effect params.
func xaoSplitRetRefinementWithEff(rawret any, tpset any, epset any) any {
	return xaoSplitRetRefinementWithCtx(rawret, tpset, epset, nil)
}

// Split a return spec into (base-type . pred-or-nil), respecting parameterized containers and in-scope type params.
func xaoSplitRetRefinementWith(rawret any, tpset any) any {
	return xaoSplitRetRefinementWithEff(rawret, tpset, nil)
}

// Strip a refinement predicate from a return-type spec within type- and effect-parameter scopes.
func xaoSplitRetBaseTypeWithEff(rawret any, tpset any, epset any) any {
	return alHead(xaoSplitRetRefinementWithEff(rawret, tpset, epset))
}

// Strip a refinement predicate from a return-type spec within type-parameter scope `tpset`.
func xaoSplitRetBaseTypeWith(rawret any, tpset any) any {
	return alHead(xaoSplitRetRefinementWithEff(rawret, tpset, nil))
}

// Strip a refinement predicate from a return-type spec to obtain its underlying base type.
func xaoSplitRetBaseType(rawret any) any {
	return alHead(xaoSplitRetRefinementWithEff(rawret, nil, nil))
}

// Detect user-defined struct (or unresolved type-param) return types within type- and effect-parameter scopes.
func xaoUserStructRetPWithEff(retTy any, tpset any, epset any) any {
	base := xaoSplitRetBaseTypeWithEff(retTy, tpset, epset)
	if ((base == nil) || alTruthy(xaoFlFormP(base))) {
		return nil
	} else if alTruthy(xaoSymBangP(base)) {
		return nil
	} else if symbolp(base) {
		return (!alTruthy(xaoBuiltinTypeNameP(stringDowncase(alStr(base)))))
	} else if (pairp(base) && symbolp(alHead(base))) {
		hs := stringDowncase(alStr(alHead(base)))
		return (alEqual(hs, "struct") || (!alTruthy(xaoBuiltinTypeCtorP(hs))))
	} else {
		return nil
	}
}

// Detect user-defined struct (or unresolved type-param) return types whose i64 params may carry BigInts.
func xaoUserStructRetPWith(retTy any, tpset any) any {
	return xaoUserStructRetPWithEff(retTy, tpset, nil)
}

// Detect user-defined struct return types without enclosing function type parameters.
func xaoUserStructRetP(retTy any) any {
	return xaoUserStructRetPWithEff(retTy, nil, nil)
}

// True when a def header prefix carries an (ensures ...) contract.
func xaoPrefixHasEnsuresP(prefix any) bool {
	if (!pairp(prefix)) {
		return nil
	} else if (pairp(alHead(prefix)) &&
		symbolp(alHead(alHead(prefix))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(prefix)))), "ensures")) {
		return true
	} else {
		return xaoPrefixHasEnsuresP(alTail(prefix))
	}
}

// Declared return class enabling the root exception: a plain i64/fixnum, str/string, f64/float or sym/symbol
// return type on a non-generic def with a single body form and no ensures clause; nil otherwise. An exact `int`
// or a `num` return yields nil, so the i64-only root folds and narrowing rewrites fail closed there.
func xaoDefRootClass(fhdr any, prefix any, body any) any {
	rt := xaoPrefixRetType(prefix)
	if ((rt == nil) ||
		(!symbolp(rt)) ||
		pairp(fhdr) ||
		(!(alTruthy(xaoListLenEq(body, 1)))) ||
		alTruthy(xaoPrefixHasEnsuresP(prefix))) {
		return nil
	} else {
		s := stringDowncase(alStr(rt))
		if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
			return alSym("i64")
		} else if (alEqual(s, "str") || alEqual(s, "string")) {
			return alSym("str")
		} else if (alEqual(s, "f64") || alEqual(s, "float")) {
			return alSym("f64")
		} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
			return alSym("sym")
		} else {
			return nil
		}
	}
}

// Optimize a single-form def body as the return-position root with declared class root-k; same result shape as
// xao-opt-expr-list.
func xaoOptRootBody(e any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, rootK any) (any, any, any, any) {
	oe, _, ok, chg, pcert := xaoOptimizeExprRecK(
	e,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	rootK,
)
	return []any{oe}, ok, chg, []any{pcert}
}

// Extract the declared return type after '->' from a parsed def/defun header prefix.
func xaoPrefixRetType(prefix any) any {
	if (pairp(prefix) &&
		symbolp(alHead(prefix)) &&
		alEqual(stringDowncase(alStr(alHead(prefix))), "->") &&
		pairp(alTail(prefix))) {
		return alHead(alTail(prefix))
	} else {
		return nil
	}
}

// Tail-recursive parameter info collector tracking `&rest` so both typed and bare rest params are marked `'non-int`;
// `int` parameters bind the exact-integer kind and `num` parameters the fail-closed numeric kind, never a fixnum fact.
func xaoSplitParamInfoLoop(params any, shadow any, iv any, allowBig any, afterRest bool, aliases any) (any, any) {
	if (params == nil) {
		return shadow, iv
	} else {
		p := alHead(params)
		if alTruthy(xaoRestKwP(p)) {
			return xaoSplitParamInfoLoop(alTail(params), shadow, iv, allowBig, true, aliases)
		} else {
			ps := xaoParamSym(p)
			pt := xaoParamType(p)
			dk := xaoDeclaredTypeKindAl(pt, aliases)
			if (ps == nil) {
				return xaoSplitParamInfoLoop(alTail(params), shadow, iv, allowBig, afterRest, aliases)
			} else {
				sh1 := alPut(shadow, ps, true)
				iv1 := func() any {
					if alTruthy(afterRest) {
						return alPut(iv, ps, alSym("non-int"))
					} else if (!(dk == nil)) {
						return alPut(iv, ps, dk)
					} else if alTruthy(xaoI64TypeP(pt)) {
						return alPut(iv, ps, func() any { if alTruthy(allowBig) { return alSym("int") }; return alSym("fix") }())
					} else if alTruthy(xaoNonIntTypeP(pt)) {
						return alPut(iv, ps, xaoMkNonIntIv(pt, aliases))
					} else {
						return alDel(iv, ps)
					}
				}()
				return xaoSplitParamInfoLoop(alTail(params), sh1, iv1, allowBig, afterRest, aliases)
			}
		}
	}
}

// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list, following declared
// `(type ...)` aliases so an `int` or `num` parameter spelled through an alias keeps its fail-closed kind.
func xaoSplitParamInfoAl(params any, shadow any, iv any, allowBig any, aliases any) any {
	return xaoSplitParamInfoLoop(params, shadow, iv, allowBig, nil, aliases)
}

// Extend lexical shadow and known integer/non-int type maps from a defun's parameter list (skipping `&rest`).
func xaoSplitParamInfo(params any, shadow any, iv any, allowBig any) any {
	return xaoSplitParamInfoLoop(params, shadow, iv, allowBig, nil, nil)
}

// Return true if a form head introduces a top-level function definition (defun, defun-local, def, def-).
func xaoDefunHeadP(sym any) any {
	return (alEq(sym, alSym("defun")) ||
		alEq(sym, alSym("defun-local")) ||
		alEq(sym, alSym("def")) ||
		alEq(sym, alSym("def-")))
}

// Separate leading (requires ...), (ensures ...), and (decreases ...) clauses from a function body.
func xaoSplitContractsLoop(rem any, prefix any) (any, any) {
	if (pairp(rem) && pairp(alTail(rem)) && pairp(alHead(rem)) && symbolp(alHead(alHead(rem)))) {
		hn := stringDowncase(alStr(alHead(alHead(rem))))
		if (alEqual(hn, "requires") || alEqual(hn, "ensures") || alEqual(hn, "decreases")) {
			return xaoSplitContractsLoop(alTail(rem), alCons(alHead(rem), prefix))
		} else {
			return reverse(prefix), rem
		}
	} else {
		return reverse(prefix), rem
	}
}

// Check whether a lowercased capability name after '!' is a valid Alien effect capability.
func xaoCapNameValidP(low any) any {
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

// Validate a single capability symbol such as !io, !fs-ro, or !dyn.
func xaoValidCapSymP(sym any) bool {
	return (alTruthy(xaoSymBangP(sym)) &&
		alTruthy(func() any {
			raw := alStr(sym)
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			return xaoCapNameValidP(low)
		}()))
}

// Validate a capability symbol or an in-scope effect variable !e declared in `epset`.
func xaoValidCapSymWithP(sym any, epset any) bool {
	return (alTruthy(xaoValidCapSymP(sym)) ||
		(alTruthy(xaoEparamSymP(sym)) && (!(epset == nil)) && alHas(epset, stringDowncase(alStr(sym)))))
}

// Validate that every element in a parenthesized capability list is a valid builtin cap or in-scope effect variable.
func xaoValidCapListWithP(xs any, epset any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xaoValidCapSymWithP(alHead(xs), epset))) {
		return xaoValidCapListWithP(alTail(xs), epset)
	} else {
		return nil
	}
}

// Validate that every element in a parenthesized capability list is a valid builtin capability symbol.
func xaoValidCapListP(xs any) bool {
	return xaoProperListAllP(xs, xaoValidCapSymP)
}

// Recognize a valid def-header capability spec (single cap/!e or non-empty list of caps/!e) under effect scope `epset`.
func xaoValidCapSpecWithP(c0 any, epset any) bool {
	return (alTruthy(xaoValidCapSymWithP(c0, epset)) ||
		(pairp(c0) && alTruthy(xaoValidCapListWithP(c0, epset))))
}

// Recognize a valid single capability symbol or list of capability symbols in a def header.
func xaoValidCapSpecP(c0 any) any {
	return xaoValidCapSpecWithP(c0, nil)
}

// Validate the 3rd-argument effect spec of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e).
func xaoValidFnEffSpecP(eff any, epset any) bool {
	if (eff == nil) {
		return true
	} else if (symbolp(eff) && alEqual(stringDowncase(alStr(eff)), "!pure")) {
		return true
	} else if alTruthy(xaoValidCapSymWithP(eff, epset)) {
		return true
	} else if (pairp(eff) && alTruthy(xaoValidCapListWithP(eff, epset))) {
		return true
	} else {
		return nil
	}
}

// Capability slot exactly as the compiler's xa-defun-split-cap reads it: any `!` symbol or a list headed by one
// (invalid names are its error to report, never body expressions to optimize).
func xaoCapSlotP(c0 any) bool {
	return (alTruthy(xaoSymBangP(c0)) || (pairp(c0) && alTruthy(xaoSymBangP(alHead(c0)))))
}

// Return true if a parsed def header prefix includes a capability or effect-variable clause.
func xaoPrefixHasCapP(prefix any, epset any) bool {
	rem := func() any {
		if (pairp(prefix) &&
			symbolp(alHead(prefix)) &&
			alEqual(stringDowncase(alStr(alHead(prefix))), "->") &&
			pairp(alTail(prefix))) {
			return alTail(alTail(prefix))
		} else {
			return prefix
		}
	}()
	return (pairp(rem) &&
		(alTruthy(xaoValidCapSpecWithP(alHead(rem), epset)) || alTruthy(xaoCapSlotP(alHead(rem)))))
}

// Split optional return type, capability spec, and contract clauses from a defun's executable body, mirroring the
// compiler's xa-split-defun-sig + xa-split-defun-contracts.
func xaoSplitDefParts(rest any) any {
	hasRet := (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest))))
	pre0 := func() any { if alTruthy(hasRet) { return []any{alHead(alTail(rest)), alHead(rest)} }; return nil }()
	rem0 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
	hasCap := alAnd(
		pairp(rem0),
		func() any {
			return alAnd(pairp(alTail(rem0)), func() any { return xaoCapSlotP(alHead(rem0)) })
		},
	)
	pre1 := func() any { if alTruthy(hasCap) { return alCons(alHead(rem0), pre0) }; return pre0 }()
	rem1 := func() any { if alTruthy(hasCap) { return alTail(rem0) }; return rem0 }()
	return xaoSplitContractsLoop(rem1, pre1)
}

// Split optional return type, capability/effect spec, and contract clauses from a defun's body under `epset`.
func xaoSplitDefPartsWith(rest any, _epset any) any {
	return xaoSplitDefParts(rest)
}

// Def-tail item some compiler pass may read as header syntax: `->`, a capability slot, or a contract form. The module
// rewriter (xa-mod-rw-contracts-body) peels a leading contract even when no body form follows it.
func xaoHdrLikeP(x any) bool {
	return ((symbolp(x) && alEqual(alStr(x), "->")) ||
		alTruthy(xaoCapSlotP(x)) ||
		(pairp(x) &&
			symbolp(alHead(x)) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(alHead(x)))
				return (alEqual(hn, "requires") || alEqual(hn, "ensures") || alEqual(hn, "decreases"))
			}())))
}

// Keep a rewritten def tail parsing as before: a first body form newly turned into header-like syntax gets the original
// first form back, and if the compiler's header split still differs the whole original body is kept.
func xaoDefBodyKeepHeader(prefix any, body any, obody any) any {
	n0 := xaoProperListLen(prefix)
	ob1 := func() any { if (pairp(obody) && alTruthy(xaoHdrLikeP(alHead(obody))) && (!alTruthy(xaoHdrLikeP(alHead(body))))) { return alCons(alHead(body), alTail(obody)) }; return obody }()
	p1, _ := xaoSplitDefParts(xaoAppendFast(prefix, ob1))
	if (xaoProperListLen(p1) == n0) {
		return ob1
	} else {
		ob2 := alCons(alHead(body), alTail(obody))
		p2, _ := xaoSplitDefParts(xaoAppendFast(prefix, ob2))
		if (xaoProperListLen(p2) == n0) {
			return ob2
		} else {
			return body
		}
	}
}

// Validate a type annotation appearing in a lambda param or bind/mv-let binder under effect scope `epset`, rejecting ! unique types.
func xaoBinderTypeOkWithP(ty any, epset any) bool {
	return xaoTypeExprLoopEff([]any{alCons(ty, true)}, nil, epset, true)
}

// Validate a type annotation appearing in a lambda param or bind/mv-let binder without effect params, rejecting ! unique types.
func xaoBinderTypeOkP(ty any) bool {
	return xaoBinderTypeOkWithP(ty, nil)
}

// Validate one bare or typed (sym T) binder for lambda or bind/mv-let under effect scope `epset` (rejecting ! unique types and `&rest`).
func xaoValidTypedBinderWithP(b any, epset any) bool {
	if ((b == nil) || (symbolp(b) && (!alTruthy(xaoRestKwP(b))))) {
		return true
	} else if (pairp(b) &&
		alTruthy(xaoListLenEq(b, 2)) &&
		((alHead(b) == nil) || (symbolp(alHead(b)) && (!alTruthy(xaoRestKwP(alHead(b))))))) {
		return xaoBinderTypeOkWithP(alHead(alTail(b)), epset)
	} else {
		return nil
	}
}

// Validate one bare or typed (sym T) binder for lambda or bind/mv-let without effect params (rejecting ! unique types).
func xaoValidTypedBinderP(b any) bool {
	return xaoValidTypedBinderWithP(b, nil)
}

// Validate a proper list of mixed bare and typed (sym T) binders under effect scope `epset`.
func xaoValidTypedBindersWithP(bs any, epset any) bool {
	if (bs == nil) {
		return true
	} else if (pairp(bs) && alTruthy(xaoValidTypedBinderWithP(alHead(bs), epset))) {
		return xaoValidTypedBindersWithP(alTail(bs), epset)
	} else {
		return nil
	}
}

// Validate a proper list of mixed bare and typed (sym T) binders for lambda or bind/mv-let without effect params.
func xaoValidTypedBindersP(bs any) bool {
	return xaoValidTypedBindersWithP(bs, nil)
}

// Validate a trailing `&rest` parameter spec (`xs`, `(xs (list T))`, `(xs list)`, aliased list types, or refined in def), rejecting `t`, `&rest`, non-list, or `!unique` types.
func xaoValidRestParamWithP(p any, allowRef bool, tpset any, epset any) bool {
	if (alTruthy(xaoNonNilSymP(p)) && (!(alEq(p, true))) && (!alTruthy(xaoRestKwP(p)))) {
		return true
	} else if (pairp(p) &&
		alTruthy(xaoProperListP(p)) &&
		alTruthy(xaoNonNilSymP(alHead(p))) &&
		(!(alEq(alHead(p), true))) &&
		(!alTruthy(xaoRestKwP(alHead(p))))) {
		n := xaoProperListLen(p)
		return (((n == 2) || (alTruthy(allowRef) && (n == 3))) &&
			alTruthy(xaoExpandAliasForListP(alHead(alTail(p)), xaoTctxAliases(epset))) &&
			alTruthy(xaoTypeExprLoopEff([]any{alCons(alHead(alTail(p)), true)}, tpset, epset, true)))
	} else {
		return nil
	}
}

// Validate one fixed def/defun parameter spec (bare, typed `(sym T)`, or refined `(sym T pred)`) under type/effect scopes.
func xaoValidDefParamWithP(p any, tpset any, epset any) bool {
	if ((p == nil) || (symbolp(p) && (!alTruthy(xaoRestKwP(p))))) {
		return true
	} else if (pairp(p) &&
		alTruthy(xaoProperListP(p)) &&
		((alHead(p) == nil) || (symbolp(alHead(p)) && (!alTruthy(xaoRestKwP(alHead(p))))))) {
		n := xaoProperListLen(p)
		return (((n == 2) || (n == 3)) &&
			(!(alTruthy(xaoInlineRefineTypeP(alHead(alTail(p)), tpset, epset)))) &&
			alTruthy(xaoTypeExprPWithEff(alHead(alTail(p)), tpset, epset, true)))
	} else {
		return nil
	}
}

// Check whether a parameter name duplicates a prior non-`_` parameter (case-insensitively) and extend `seen`.
func xaoParamSeenAdd(p any, seen XaoStrSet) struct{ Head bool; Tail XaoStrSet } {
	ps := xaoParamSym(p)
	if (ps == nil) {
		return struct{ Head bool; Tail XaoStrSet }{Head: nil, Tail: seen}
	} else {
		low := stringDowncase(alStr(ps))
		if alEqual(low, "_") {
			return struct{ Head bool; Tail XaoStrSet }{Head: true, Tail: seen}
		} else if alHas(seen, low) {
			return struct{ Head bool; Tail XaoStrSet }{Head: nil, Tail: seen}
		} else {
			return struct{ Head bool; Tail XaoStrSet }{Head: true, Tail: alPut(seen, low, true)}
		}
	}
}

// Tail-recursive parser for fixed parameters plus an optional trailing `&rest <param>` entry, rejecting duplicate parameter names.
func xaoParseParamsLoop(rem any, allowRef bool, allowUniq bool, tpset any, epset any, seen XaoStrSet, acc any) any {
	if (rem == nil) {
		return alValues(true, reverse(acc), nil)
	} else if (!pairp(rem)) {
		return alValues(nil, nil, nil)
	} else {
		p := alHead(rem)
		if alTruthy(xaoRestKwP(p)) {
			if (pairp(alTail(rem)) &&
				(alTail(alTail(rem)) == nil) &&
				alTruthy(xaoValidRestParamWithP(alHead(alTail(rem)), allowRef, tpset, epset)) &&
				alTruthy(alHead(xaoParamSeenAdd(alHead(alTail(rem)), seen)))) {
				return alValues(true, reverse(acc), alHead(alTail(rem)))
			} else {
				return alValues(nil, nil, nil)
			}
		} else {
			ok := func() any { if alTruthy(allowUniq) { return xaoValidDefParamWithP(p, tpset, epset) }; return xaoValidTypedBinderWithP(p, epset) }()
			if (ok == nil) {
				return alValues(nil, nil, nil)
			} else {
				sr := xaoParamSeenAdd(p, seen)
				if (alHead(sr) == nil) {
					return alValues(nil, nil, nil)
				} else {
					return xaoParseParamsLoop(alTail(rem), allowRef, allowUniq, tpset, epset, alTail(sr), alCons(p, acc))
				}
			}
		}
	}
}

// Parse and validate a function or lambda parameter list into `(values ok-p fixed-params rest-param)`, accepting trailing `&rest (xs (list T))`.
func xaoParseParamsWith(params any, allowRef bool, allowUniq bool, tpset any, epset any) (any, any, any) {
	if (!alTruthy(xaoProperListP(params))) {
		return nil, nil, nil
	} else {
		return xaoParseParamsLoop(params, allowRef, allowUniq, tpset, epset, map[any]any{}, nil)
	}
}

// Parse and validate a parameter list with def-style options (refinements and top-level `!unique` allowed, trailing `&rest (xs (list T))` supported).
func xaoParseParams(params any) any {
	return xaoParseParamsWith(params, true, true, nil, nil)
}

// Validate a lambda parameter list under effect scope `epset`, accepting typed binders and optional trailing `&rest (xs (list T))`.
func xaoValidLambdaParamsWithP(params any, epset any) bool {
	ok, _, _ := xaoParseParamsWith(params, nil, nil, nil, epset)
	return ok
}

// Split a lambda form into (values valid-p params ret-prefix body) under effect scope `epset`, validating typed/rest params and optional -> RetType.
func xaoSplitLambdaPartsWith(expr any, epset any) (any, any, any, any) {
	if (!(pairp(expr) &&
		alTruthy(xaoProperListP(expr)) &&
		(xaoProperListLen(expr) >= 3) &&
		alTruthy(xaoProperListP(alHead(alTail(expr)))) &&
		alTruthy(xaoValidLambdaParamsWithP(alHead(alTail(expr)), epset)))) {
		return nil, nil, nil, nil
	} else {
		params := alHead(alTail(expr))
		rest := alTail(alTail(expr))
		if (pairp(rest) && symbolp(alHead(rest)) && alEqual(stringDowncase(alStr(alHead(rest))), "->")) {
			if (pairp(alTail(rest)) &&
				pairp(alTail(alTail(rest))) &&
				alTruthy(xaoBinderTypeOkWithP(alHead(alTail(rest)), epset))) {
				return true, params, []any{alHead(rest), alHead(alTail(rest))}, alTail(alTail(rest))
			} else {
				return nil, nil, nil, nil
			}
		} else {
			return true, params, nil, rest
		}
	}
}

// Split a lambda form into (values valid-p params ret-prefix body) without enclosing effect params.
func xaoSplitLambdaParts(expr any) any {
	return xaoSplitLambdaPartsWith(expr, nil)
}

// Return true if a lambda form has valid (non-unique) typed/bare params and optional -> RetType under `epset`.
func xaoValidLambdaFormWithP(expr any, epset any) bool {
	ok, _, _, _ := xaoSplitLambdaPartsWith(expr, epset)
	return ok
}

// Return true if a lambda form has valid (non-unique) typed/bare params and a valid optional -> RetType before a non-empty body.
func xaoValidLambdaFormP(expr any) bool {
	return xaoValidLambdaFormWithP(expr, nil)
}

// Push let/par-let binding RHS expressions with their enclosing shadow map onto the purity worklist.
func xaoPushBindValsSh(binds any, sh any, stk any) any {
	if (binds == nil) {
		return stk
	} else {
		b := alHead(binds)
		if (pairp(b) && pairp(alTail(b))) {
			return xaoPushBindValsSh(alTail(binds), sh, alCons(alCons(alHead(alTail(b)), sh), stk))
		} else {
			return xaoPushBindValsSh(alTail(binds), sh, stk)
		}
	}
}

// Add all variable names bound by a let/par-let binding list to the shadow map.
func xaoExtendBindShadow(binds any, sh any) any {
	if (binds == nil) {
		return sh
	} else {
		vs := xaoBindVarSym(alHead(binds))
		if (vs == nil) {
			return xaoExtendBindShadow(alTail(binds), sh)
		} else {
			return xaoExtendBindShadow(alTail(binds), alPut(sh, vs, true))
		}
	}
}

// Push let* binding RHSes and body onto the purity worklist while incrementally updating shadowing.
func xaoPushLetstarSh(binds any, sh any, body any, stk any) any {
	if (binds == nil) {
		return xaoPushExprsSh(body, sh, stk)
	} else {
		b := alHead(binds)
		vs := xaoBindVarSym(b)
		stk1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(alHead(alTail(b)), sh), stk) }; return stk }()
		sh1 := func() any { if (vs == nil) { return sh }; return alPut(sh, vs, true) }()
		return xaoPushLetstarSh(alTail(binds), sh1, body, stk1)
	}
}

// Push a list of expressions paired with a shared shadow map onto the purity worklist.
func xaoPushExprsSh[A any, B any](exprs []A, sh B, stk []struct{ Head A; Tail B }) []struct{ Head A; Tail B } {
	if (exprs == nil) {
		return stk
	} else {
		return xaoPushExprsSh(alTail(exprs), sh, alCons(alCons(alHead(exprs), sh), stk))
	}
}

// Push all subexpressions of cond clauses onto the purity worklist.
func xaoPushCondClausesSh(clauses any, sh any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
			return xaoPushCondClausesSh(alTail(clauses), sh, xaoPushExprsSh(cl, sh, stk))
		} else {
			return xaoPushCondClausesSh(alTail(clauses), sh, stk)
		}
	}
}

// Push case branch body expressions (skipping literal match keys) onto the purity worklist.
func xaoPushCaseClausesSh(clauses any, sh any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl))) {
			return xaoPushCaseClausesSh(alTail(clauses), sh, xaoPushExprsSh(alTail(cl), sh, stk))
		} else {
			return xaoPushCaseClausesSh(alTail(clauses), sh, stk)
		}
	}
}

// Return true if an expression is a non-zero integer literal (making / and mod safe from division by zero).
func xaoNonzeroIntLitP(x any) any {
	return (numberp(x) && (!f64p(x)) && (!(x == 0)))
}

// Validate one let/let*/par-let binding pair `(var rhs)` or `((var T) rhs)` under type/effect scopes (allowing top-level `!unique`, rejecting `&rest` and invalid types).
func xaoValidLetBindWithP(b any, tpset any, epset any) bool {
	if (!(pairp(b) && alTruthy(xaoListLenEq(b, 2)))) {
		return nil
	} else {
		lhs := alHead(b)
		if ((lhs == nil) || (symbolp(lhs) && (!alTruthy(xaoRestKwP(lhs))))) {
			return true
		} else if (pairp(lhs) &&
			alTruthy(xaoListLenEq(lhs, 2)) &&
			((alHead(lhs) == nil) || (symbolp(alHead(lhs)) && (!alTruthy(xaoRestKwP(alHead(lhs))))))) {
			return xaoTypeExprPWithEff(alHead(alTail(lhs)), tpset, epset, true)
		} else {
			return nil
		}
	}
}

// Verify that a let/let*/par-let binding list has valid binder shapes and valid type annotations under `tpset`/`epset`.
func xaoValidLetBindsWithP(binds any, tpset any, epset any) bool {
	if (binds == nil) {
		return true
	} else if (!pairp(binds)) {
		return nil
	} else if alTruthy(xaoValidLetBindWithP(alHead(binds), tpset, epset)) {
		return xaoValidLetBindsWithP(alTail(binds), tpset, epset)
	} else {
		return nil
	}
}

// Verify that a let/let* binding list consists solely of well-formed 2-element (var rhs) or ((var T) rhs) entries.
func xaoValidLetBindsP(binds any) bool {
	return xaoValidLetBindsWithP(binds, nil, nil)
}

// Verify that every cond clause is a non-empty proper list.
func xaoValidCondClausesP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
			return xaoValidCondClausesP(alTail(clauses))
		} else {
			return nil
		}
	}
}

// Verify that every case clause is a proper list with at least a key and body expression.
func xaoValidCaseClausesP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl))) {
			return xaoValidCaseClausesP(alTail(clauses))
		} else {
			return nil
		}
	}
}

// Split a match/recv-match clause into pattern, optional :when guard, and body expressions.
func xaoSplitMatchClause(cl any) (any, any, any, any, any) {
	pat := alHead(cl)
	crest := alTail(cl)
	if (pairp(crest) &&
		symbolp(alHead(crest)) &&
		alEqual(stringDowncase(alStr(alHead(crest))), ":when") &&
		pairp(alTail(crest)) &&
		pairp(alTail(alTail(crest)))) {
		return pat, true, alHead(alTail(crest)), alTail(alTail(crest)), alHead(crest)
	} else {
		return pat, nil, nil, crest, nil
	}
}

// Verify that every match clause is well-formed, including any :when guard and body.
func xaoValidMatchClausesP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl))) {
			crest := alTail(cl)
			if (pairp(crest) &&
				symbolp(alHead(crest)) &&
				alEqual(stringDowncase(alStr(alHead(crest))), ":when")) {
				if (pairp(alTail(crest)) && pairp(alTail(alTail(crest)))) {
					return xaoValidMatchClausesP(alTail(clauses))
				} else {
					return nil
				}
			} else {
				return xaoValidMatchClausesP(alTail(clauses))
			}
		} else {
			return nil
		}
	}
}

// Push match defaults (in outer scope), guards, and bodies onto the purity worklist with pattern-bound variables shadowed.
func xaoPushMatchClausesSh(clauses any, sh any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		pat, hasG, guard, body, _ := xaoSplitMatchClause(cl)
		pvars := xaoCollectMatchPatVars(pat, nil)
		csh := xaoShadowAddSyms(pvars, sh)
		stk0 := xaoT18PushPatDfltsSh(pat, sh, stk)
		stk1 := xaoPushExprsSh(body, csh, stk0)
		stk2 := func() any { if alTruthy(hasG) { return alCons(alCons(guard, csh), stk1) }; return stk1 }()
		return xaoPushMatchClausesSh(alTail(clauses), sh, stk2)
	}
}

// Iterative shadow-, impurity-, and type-context-aware classifier certifying expressions are non-effectful (totality is checked separately by xao-total-expr-ctx-p).
func xaoPureExprLoopCtx(stk any, impureFns any, tctx any) any {
	if (stk == nil) {
		return true
	} else {
		item := alHead(stk)
		expr := alHead(item)
		sh := alTail(item)
		rem := alTail(stk)
		if (!pairp(expr)) {
			return xaoPureExprLoopCtx(rem, impureFns, tctx)
		} else {
			hd := alHead(expr)
			if (!symbolp(hd)) {
				return nil
			} else if alEq(hd, alSym("quote")) {
				return xaoPureExprLoopCtx(rem, impureFns, tctx)
			} else if alEq(hd, alSym("lambda")) {
				if alTruthy(xaoValidLambdaFormWithP(expr, tctx)) {
					return xaoPureExprLoopCtx(rem, impureFns, tctx)
				} else {
					return nil
				}
			} else if (alEq(hd, alSym("recv-match")) ||
				alEq(hd, alSym("module")) ||
				alEq(hd, alSym("import")) ||
				alEq(hd, alSym("future")) ||
				alEq(hd, alSym("->>"))) {
				return nil
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) && pairp(alTail(expr))) {
				binds := alHead(alTail(expr))
				body := alTail(alTail(expr))
				if (alTruthy(xaoProperListP(binds)) &&
					alTruthy(xaoProperListP(body)) &&
					alTruthy(xaoValidLetBindsWithP(binds, nil, tctx))) {
					bsh := xaoExtendBindShadow(binds, sh)
					stk1 := xaoPushExprsSh(body, bsh, rem)
					stk2 := xaoPushBindValsSh(binds, sh, stk1)
					return xaoPureExprLoopCtx(stk2, impureFns, tctx)
				} else {
					return nil
				}
			} else if (alEq(hd, alSym("let*")) && pairp(alTail(expr))) {
				binds := alHead(alTail(expr))
				body := alTail(alTail(expr))
				if (alTruthy(xaoProperListP(binds)) &&
					alTruthy(xaoProperListP(body)) &&
					alTruthy(xaoValidLetBindsWithP(binds, nil, tctx))) {
					return xaoPureExprLoopCtx(xaoPushLetstarSh(binds, sh, body, rem), impureFns, tctx)
				} else {
					return nil
				}
			} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
				pairp(alTail(expr)) &&
				pairp(alTail(alTail(expr)))) {
				vars := alHead(alTail(expr))
				rhs := nth(2, expr)
				body := alTail(alTail(alTail(expr)))
				if (alTruthy(xaoProperListP(vars)) &&
					alTruthy(xaoProperListP(body)) &&
					pairp(body) &&
					alTruthy(xaoValidTypedBindersWithP(vars, tctx))) {
					bsh := xaoShadowAddParams(vars, sh)
					stk1 := xaoPushExprsSh(body, bsh, rem)
					return xaoPureExprLoopCtx(alCons(alCons(rhs, sh), stk1), impureFns, tctx)
				} else {
					return nil
				}
			} else if alEq(hd, alSym("cond")) {
				if (alTruthy(xaoProperListP(alTail(expr))) && alTruthy(xaoValidCondClausesP(alTail(expr)))) {
					return xaoPureExprLoopCtx(xaoPushCondClausesSh(alTail(expr), sh, rem), impureFns, tctx)
				} else {
					return nil
				}
			} else if (alEq(hd, alSym("case")) && pairp(alTail(expr))) {
				if (alTruthy(xaoProperListP(alTail(alTail(expr)))) &&
					alTruthy(xaoValidCaseClausesP(alTail(alTail(expr))))) {
					scrut := alHead(alTail(expr))
					stk1 := xaoPushCaseClausesSh(alTail(alTail(expr)), sh, rem)
					return xaoPureExprLoopCtx(alCons(alCons(scrut, sh), stk1), impureFns, tctx)
				} else {
					return nil
				}
			} else if (alEq(hd, alSym("match")) && pairp(alTail(expr))) {
				if (alTruthy(xaoProperListP(alTail(alTail(expr)))) &&
					alTruthy(xaoValidMatchClausesP(alTail(alTail(expr))))) {
					scrut := alHead(alTail(expr))
					stk1 := xaoPushMatchClausesSh(alTail(alTail(expr)), sh, rem)
					return xaoPureExprLoopCtx(alCons(alCons(scrut, sh), stk1), impureFns, tctx)
				} else {
					return nil
				}
			} else if (alEq(hd, alSym("if-some")) || alEq(hd, alSym("when-some"))) {
				r := xaoT18PushSomeSh(expr, sh, rem, tctx)
				if (r == nil) {
					return nil
				} else {
					return xaoPureExprLoopCtx(alTail(r), impureFns, tctx)
				}
			} else if (alEq(hd, alSym("if-match")) || alEq(hd, alSym("when-match"))) {
				r := xaoT18PushIfmatchSh(expr, sh, rem)
				if (r == nil) {
					return nil
				} else {
					return xaoPureExprLoopCtx(alTail(r), impureFns, tctx)
				}
			} else if (alEq(hd, alSym("if")) ||
				alEq(hd, alSym("and")) ||
				alEq(hd, alSym("or")) ||
				alEq(hd, alSym("progn")) ||
				alEq(hd, alSym("with-arena"))) {
				if alTruthy(xaoProperListP(alTail(expr))) {
					return xaoPureExprLoopCtx(xaoPushExprsSh(alTail(expr), sh, rem), impureFns, tctx)
				} else {
					return nil
				}
			} else if (alHas(sh, hd) || ((!(impureFns == nil)) && alHas(impureFns, hd))) {
				return nil
			} else if ((alEq(hd, alSym("/")) || alEq(hd, alSym("mod"))) &&
				alTruthy(xaoListLenEq(alTail(expr), 2)) &&
				alTruthy(xaoNonzeroIntLitP(nth(2, expr)))) {
				return xaoPureExprLoopCtx(xaoPushExprsSh(alTail(expr), sh, rem), impureFns, tctx)
			} else if alTruthy(xaoPureOpP(hd)) {
				if alTruthy(xaoProperListP(alTail(expr))) {
					return xaoPureExprLoopCtx(xaoPushExprsSh(alTail(expr), sh, rem), impureFns, tctx)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// Iterative shadow- and impurity-aware classifier certifying expressions are non-effectful without extra effect/alias context.
func xaoPureExprLoop(stk any, impureFns any) any {
	return xaoPureExprLoopCtx(stk, impureFns, nil)
}

// Check expression purity under a given lexical shadow map, impure-function set, and effect/alias context `tctx`.
func xaoPureExprShCtxP(expr any, sh any, impureFns any, tctx any) any {
	return xaoPureExprLoopCtx([]any{alCons(expr, sh)}, impureFns, tctx)
}

// Check expression purity under a given lexical shadow map and interprocedural impure-function set.
func xaoPureExprShP(expr any, sh any, impureFns any) any {
	return xaoPureExprLoopCtx([]any{alCons(expr, sh)}, impureFns, nil)
}

// Check expression purity with an empty shadow map and a given interprocedural impure-function set.
func xaoPureExprWithP(expr any, impureFns any) any {
	return xaoPureExprLoopCtx([]any{alCons(expr, map[any]any{})}, impureFns, nil)
}

// Check expression purity using only built-in pure operators and empty shadowing.
func xaoPureExprP(expr any) any {
	return xaoPureExprLoopCtx([]any{alCons(expr, map[any]any{})}, nil, nil)
}

// Return the module qualifier prefix up to and including the last `'/'` of a type key, or `""` when unqualified.
// local
func xaoKeyModPrefix(k string) string {
	idx := xaoLastSlash(k, alWrap((alLen(k) - 1)))
	if (idx < 0) {
		return ""
	} else {
		return alSub(k, 0, alWrap((idx + 1)))
	}
}

// Map struct or ADT variant field specs to their declared type expressions, using `'any` for untyped fields.
// local
func xaoExtractFieldTypes(fields []any, acc any) []any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		sp := alHead(fields)
		return xaoExtractFieldTypes(
			alTail(fields),
			alCons(func() any { if (pairp(sp) && alTruthy(xaoListLenEq(sp, 2)) && symbolp(alHead(sp))) { return alHead(alTail(sp)) }; return alSym("any") }(), acc),
		)
	}
}

// Insert one constructor record into the constructor index, marking conflicting duplicate keys `'ambiguous` so callers fail closed.
// local
func xaoCtorsPut(ctors any, key string, info any) any {
	if (!(alHas(ctors, key))) {
		return alPut(ctors, key, info)
	} else {
		prev := alGet(ctors, key)
		if ((!(alEq(prev, alSym("ambiguous")))) && alEqual(prev, info)) {
			return ctors
		} else {
			return alPut(ctors, key, alSym("ambiguous"))
		}
	}
}

// Index every variant of a `(data ...)` declaration under `pfx` as `#(tname tparams field-types def-al nil)`.
// local
func xaoCtorsAddVariants(vs []any, pfx string, tname string, tparams any, defAl any, ctors any) any {
	if (vs == nil) {
		return ctors
	} else {
		v := alHead(vs)
		if alTruthy(xaoNonNilSymP(v)) {
			k := alCat(pfx, stringDowncase(alStr(v)))
			return xaoCtorsAddVariants(
				alTail(vs),
				pfx,
				tname,
				tparams,
				defAl,
				xaoCtorsPut(ctors, k, []any{tname, tparams, nil, defAl, nil}),
			)
		} else if (pairp(v) && alTruthy(xaoProperListP(v)) && alTruthy(xaoNonNilSymP(alHead(v)))) {
			k := alCat(pfx, stringDowncase(alStr(alHead(v))))
			ftys := xaoExtractFieldTypes(alTail(v), nil)
			return xaoCtorsAddVariants(
				alTail(vs),
				pfx,
				tname,
				tparams,
				defAl,
				xaoCtorsPut(ctors, k, []any{tname, tparams, ftys, defAl, nil}),
			)
		} else {
			return xaoCtorsAddVariants(alTail(vs), pfx, tname, tparams, defAl, ctors)
		}
	}
}

// Index one `'nominal` struct or ADT entry from `aliases` into the match constructor table.
// local
func xaoCtorsAddEntry(k string, ent any, aliases any, ctors any) any {
	if (!(vecp(ent) && (alLen(ent) >= 4) && alEq(alAt(ent, 0), alSym("nominal")))) {
		return ctors
	} else {
		tparams := alAt(ent, 1)
		raw := alAt(ent, 2)
		kind := alAt(ent, 3)
		defAl := func() any { if ((alLen(ent) > 4) && (!(alAt(ent, 4) == nil))) { return alAt(ent, 4) }; return aliases }()
		if alEq(kind, alSym("newtype")) {
			return ctors
		} else if alEq(kind, alSym("struct")) {
			psets := xaoSplitParamSetsLoop(tparams, map[any]any{}, map[any]any{})
			fields := xaoExtractStructFieldsWithAliases(raw, alHead(psets), defAl)
			ftys := xaoExtractFieldTypes(fields, nil)
			return xaoCtorsPut(ctors, k, []any{k, tparams, ftys, defAl, true})
		} else {
			return xaoCtorsAddVariants(raw, xaoKeyModPrefix(k), k, tparams, defAl, ctors)
		}
	}
}

// Fold over `aliases` keys to populate the ADT variant and struct constructor index for match-binder typing.
// local
func xaoBuildCtorsLoop(ks []any, aliases any, ctors any) any {
	if (ks == nil) {
		return ctors
	} else {
		k := alHead(ks)
		return xaoBuildCtorsLoop(
			alTail(ks),
			aliases,
			func() any { if stringp(k) { return xaoCtorsAddEntry(k, alGet(aliases, k), aliases, ctors) }; return ctors }(),
		)
	}
}

// Build the constructor index mapping lowercased variant/struct names (plain and module-qualified) to field-type records.
func xaoBuildCtorsFromAliases(aliases any) any {
	if (aliases == nil) {
		return map[any]any{}
	} else {
		return xaoBuildCtorsLoop(mapKeys(aliases), aliases, map[any]any{})
	}
}

// Recognize the `#(tdecls aliases mod-tdecls taints [ctors])` type-declaration bundle.
// local
func xaoTdeclsBundleP(env any) bool {
	return (vecp(env) && (alLen(env) >= 4) && alEq(alAt(env, 0), alSym("tdecls")))
}

// Unwrap the active type-declaration map from either a bare map or a type-declaration bundle.
// local
func xaoEnvAl(env any) any {
	if alTruthy(xaoTdeclsBundleP(env)) {
		return alAt(env, 1)
	} else {
		return env
	}
}

// Unwrap the module type-declaration table from a type-declaration bundle, or nil.
// local
func xaoEnvMt(env any) any {
	if alTruthy(xaoTdeclsBundleP(env)) {
		return alAt(env, 2)
	} else {
		return nil
	}
}

// Unwrap the declared `int`/`num` taint map (callee return types and struct/ADT field types) from a
// type-declaration bundle, or an empty map when the environment carries none.
// local
func xaoEnvTaints(env any) any {
	if alTruthy(xaoTdeclsBundleP(env)) {
		return alAt(env, 3)
	} else {
		return map[any]any{}
	}
}

// Unwrap the precomputed ADT/struct constructor index from a type-declaration bundle, or nil if absent.
// local
func xaoEnvCtors(env any) any {
	if (alTruthy(xaoTdeclsBundleP(env)) && (alLen(env) >= 5)) {
		return alAt(env, 4)
	} else {
		return nil
	}
}

// Pack a type-declaration map, module type-declaration table, declared-taint map and constructor index into one opaque bundle.
// local
func xaoPackTdecls(al any, mt any, taints any) any {
	return []any{alSym("tdecls"), al, mt, taints, xaoBuildCtorsFromAliases(al)}
}

// Inter-procedural impurity fixpoint across top-level def/defun forms with `(type ...)` alias scope `aliases`.
func xaoScanDefunsImpurePassModA(forms []any, modPfx any, imp XaoSymSet, chg bool, aliases any) struct{ Head bool; Tail XaoSymSet } {
	if (forms == nil) {
		return struct{ Head bool; Tail XaoSymSet }{Head: chg, Tail: imp}
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			(xaoProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			mpfx := stringDowncase(alStr(alHead(alTail(f))))
			mar := xaoCollectAndValidateAliasesWith(alTail(alTail(f)), xaoEnvAl(aliases), xaoEnvMt(aliases))
			mal := func() any { if alTruthy(alAt(mar, 0)) { return xaoPackTdecls(alAt(mar, 1), alAt(mar, 2), xaoEnvTaints(aliases)) }; return aliases }()
			sub := xaoScanDefunsImpurePassModA(alTail(alTail(f)), mpfx, imp, chg, mal)
			return xaoScanDefunsImpurePassModA(
				alTail(forms),
				modPfx,
				alTail(sub),
				alOr(chg, func() any { return alHead(sub) }),
				aliases,
			)
		} else if (pairp(f) &&
			alTruthy(xaoDefunHeadP(alHead(f))) &&
			(xaoProperListLen(f) >= 4) &&
			alTruthy(xaoFnHdrValidP(alHead(alTail(f))))) {
			fhdr := alHead(alTail(f))
			fname := xaoFnHdrName(fhdr)
			eparams := xaoFnHdrEparams(fhdr)
			epset := xaoEparamsSet(eparams, map[any]any{})
			tpset := xaoTparamsSet(xaoFnHdrTparams(fhdr), map[any]any{})
			tctx := xaoMakeTctxFull(epset, xaoEnvAl(aliases), tpset)
			qsym := func() any { if (modPfx == nil) { return fname }; return alSym(alCat(modPfx, "/", stringDowncase(alStr(fname)))) }()
			params := nth(2, f)
			if (alHas(imp, fname) && alHas(imp, qsym)) {
				return xaoScanDefunsImpurePassModA(alTail(forms), modPfx, imp, chg, aliases)
			} else {
				pre, body := xaoSplitDefPartsWith(alTail(alTail(alTail(f))), epset)
				pok := func() any {
					ok, _, _ := xaoParseParamsWith(params, true, true, tpset, tctx)
					return ok
				}()
				sh := func() any { if alTruthy(pok) { return xaoShadowAddParams(params, map[any]any{}) }; return map[any]any{} }()
				hasEff := alOr((!(eparams == nil)), func() any { return xaoPrefixHasCapP(pre, epset) })
				if (alTruthy(pok) &&
					(hasEff == nil) &&
					alTruthy(xaoPureExprLoopCtx(xaoPushExprsSh(body, sh, nil), imp, tctx))) {
					return xaoScanDefunsImpurePassModA(alTail(forms), modPfx, imp, chg, aliases)
				} else {
					return xaoScanDefunsImpurePassModA(
						alTail(forms),
						modPfx,
						alPut(alPut(imp, fname, true), qsym, true),
						true,
						aliases,
					)
				}
			}
		} else {
			return xaoScanDefunsImpurePassModA(alTail(forms), modPfx, imp, chg, aliases)
		}
	}
}

// Inter-procedural impurity fixpoint across top-level def/defun forms without pre-collected aliases.
func xaoScanDefunsImpurePassMod(forms []any, modPfx any, imp XaoSymSet, chg bool) struct{ Head bool; Tail XaoSymSet } {
	return xaoScanDefunsImpurePassModA(forms, modPfx, imp, chg, nil)
}

// Run one top-level pass marking functions with impure bodies in the interprocedural impurity map.
func xaoScanDefunsImpurePassA(forms []any, imp XaoSymSet, chg bool, aliases any) struct{ Head bool; Tail XaoSymSet } {
	return xaoScanDefunsImpurePassModA(forms, nil, imp, chg, aliases)
}

// Run one top-level pass marking functions with impure bodies without alias context.
func xaoScanDefunsImpurePass(forms []any, imp XaoSymSet, chg bool) struct{ Head bool; Tail XaoSymSet } {
	return xaoScanDefunsImpurePassModA(forms, nil, imp, chg, nil)
}

// Iterate the interprocedural impurity scan until fixed point or pass cap with alias context `aliases`.
func xaoFindImpureDefunsLoopA(forms []any, imp XaoSymSet, lim int64, aliases any) XaoSymSet {
	if (lim <= 0) {
		return imp
	} else {
		res := xaoScanDefunsImpurePassA(forms, imp, nil, aliases)
		if (alHead(res) == nil) {
			return alTail(res)
		} else {
			return xaoFindImpureDefunsLoopA(forms, alTail(res), alWrap((lim - 1)), aliases)
		}
	}
}

// Compute the set of top-level and module-qualified functions that may have side effects under `aliases`.
func xaoFindImpureDefunsWith(forms []any, aliases any) XaoSymSet {
	return xaoFindImpureDefunsLoopA(forms, map[any]any{}, 16, aliases)
}

// Compute the set of top-level and module-qualified functions that may have side effects (auto-collecting top-level aliases).
func xaoFindImpureDefuns(forms []any) XaoSymSet {
	ar := xaoCollectAndValidateAliases(forms, map[any]any{})
	return xaoFindImpureDefunsLoopA(
		forms,
		map[any]any{},
		16,
		func() any { if alTruthy(alHead(ar)) { return alTail(ar) }; return nil }(),
	)
}

