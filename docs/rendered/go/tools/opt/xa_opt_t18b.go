// [Alien pure view (go) | 17 fns, 0 structs | 0 effectful]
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

// Classify effect arguments without mistaking !vec-style target types for effects.
func xaoT18bEffTokenP(x any) bool {
	return ((symbolp(x) && alEqual(stringDowncase(alStr(x)), "!pure")) ||
		alTruthy(xaoValidCapSymP(x)) ||
		alTruthy(xaoEparamSymP(x)))
}

// Recognize a non-empty grouped effect specification without treating a type application as an effect.
func xaoT18bEffArgP(x any) bool {
	return (alTruthy(xaoT18bEffTokenP(x)) ||
		(pairp(x) && alTruthy(xaoProperListAllP(x, xaoT18bEffTokenP))))
}

// Check a trailing effect argument list once type positions have ended.
func xaoT18bEffTailP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if ((alHead(xs) == nil) || alTruthy(xaoT18bEffArgP(alHead(xs)))) {
		return xaoT18bEffTailP(alTail(xs))
	} else {
		return nil
	}
}

// Check the type sequence and optional effect tail of a trait constraint or impl application.
func xaoT18bTraitArgsOkP(xs any, validType any, haveType bool) bool {
	if (xs == nil) {
		return haveType
	} else if (!pairp(xs)) {
		return nil
	} else if ((alHead(xs) == nil) || alTruthy(xaoT18bEffArgP(alHead(xs)))) {
		return (alTruthy(haveType) && alTruthy(xaoT18bEffTailP(xs)))
	} else if alTruthy(validType(alHead(xs))) {
		return xaoT18bTraitArgsOkP(alTail(xs), validType, true)
	} else {
		return nil
	}
}

// Check trait header entries without widening associated-type bounds to accept effect parameters.
func xaoT18bTraitParamsOkP(xs any, seen XaoStrSet, haveType bool) bool {
	if (xs == nil) {
		return haveType
	} else if (!pairp(xs)) {
		return nil
	} else {
		x := alHead(xs)
		isType := xaoT15TvarP(x)
		name := func() any { if symbolp(x) { return stringDowncase(alStr(x)) }; return "" }()
		return ((alTruthy(isType) || alTruthy(xaoEparamSymP(x))) &&
			(!(alEqual(name, "!unique"))) &&
			(!(alHas(seen, name))) &&
			alTruthy(xaoT18bTraitParamsOkP(
				alTail(xs),
				alPut(seen, name, true),
				alOr(haveType, func() any { return isType }),
			)))
	}
}

// Record whether any top-level trait header entries represent an effect parameter or binding.
func xaoT18bHasEffectP(xs any) bool {
	return (pairp(xs) &&
		((alHead(xs) == nil) ||
			alTruthy(xaoT18bEffArgP(alHead(xs))) ||
			alTruthy(xaoT18bHasEffectP(alTail(xs)))))
}

// Put effect-trait metadata beside operator-shadow information, under a non-user type name.
// local
func xaoT18bTraitKey(name any) AlSym {
	low := stringDowncase(alStr(name))
	base := xaoT15NameTail(low, 0, 0)
	return alSym(alCat(alSub(low, 0, alWrap((alLen(low) - alLen(base)))), " xao:effect-trait:", base))
}

// Track local effect traits so impls that omit their pure bindings also pass through untouched.
func xaoT18bShadowTrait(f any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	hdr := alHead(alTail(f))
	if (pairp(hdr) && alTruthy(xaoT18bHasEffectP(alTail(hdr)))) {
		return alNarrow[XaoUniqShadowSet](alPut(acc, xaoT18bTraitKey(alHead(hdr)), alSym("type")))
	} else {
		return acc
	}
}

// Preserve effect-aware impls as source forms without changing the existing optimizer for T15 impl members.
func xaoT18bPreserveImplP(f any, shadow XaoShadowSet) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		pairp(alTail(f)) &&
		alTruthy(func() any {
			parameterized := xaoT15PimplShapeP(f)
			hdr := func() any { if alTruthy(parameterized) { return nth(2, f) }; return alHead(alTail(f)) }()
			return alAnd(
				pairp(hdr),
				func() any {
					return alOr(
						alHas(shadow, xaoT18bTraitKey(alHead(hdr))),
						func() any {
							return alOr(
								xaoT18bHasEffectP(alTail(hdr)),
								func() any {
									return alAnd(
										parameterized,
										func() any {
											return alOr(
												xaoT18bHasEffectP(xaoT15HdrPre(alHead(alTail(f)))),
												func() any {
													return xaoT18bEffectConstraintsP(xaoT15HdrWhere(alHead(alTail(f))))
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

// Detect effect arguments supplied only in a parameterized impl's constraints.
// local
func xaoT18bEffectConstraintsP(cs any) bool {
	return (pairp(cs) &&
		((pairp(alHead(cs)) &&
				(!(alEq(alHead(alHead(cs)), alSym("=")))) &&
				alTruthy(xaoT18bHasEffectP(alTail(alHead(cs))))) ||
			alTruthy(xaoT18bEffectConstraintsP(alTail(cs)))))
}

// Validate a dyn associated binding and return its type payload for ordinary type validation.
// local
func xaoT18bDynAssocP(x any) bool {
	return (alTruthy(xaoListLenEq(x, 3)) &&
		alEq(alHead(x), alSym("=")) &&
		alTruthy(xaoListLenEq(alHead(alTail(x)), 1)) &&
		alTruthy(xaoT15CheadP(alHead(alHead(alTail(x))))))
}

// Collect associated types from a dyn spec, rejecting misplaced effects and malformed bindings.
// local
func xaoT18bDynPayload(xs any, assocSeen bool, acc []any) any {
	if (xs == nil) {
		return acc
	} else if (!pairp(xs)) {
		return alSym("bad")
	} else if alTruthy(xaoT18bDynAssocP(alHead(xs))) {
		return xaoT18bDynPayload(alTail(xs), true, alCons(nth(2, alHead(xs)), acc))
	} else if ((!alTruthy(assocSeen)) && ((alHead(xs) == nil) || alTruthy(xaoT18bEffArgP(alHead(xs))))) {
		return xaoT18bDynPayload(alTail(xs), nil, acc)
	} else {
		return alSym("bad")
	}
}

// Validate a dyn type while keeping trait names and erased effects out of ordinary type argument traversal.
func xaoT18bDynTypes(args any) any {
	if (!(alTruthy(xaoListLenEq(args, 1)))) {
		return alSym("bad")
	} else {
		spec := alHead(args)
		if alTruthy(xaoT15CheadP(spec)) {
			return nil
		} else if (pairp(spec) && alTruthy(xaoT15CheadP(alHead(spec)))) {
			return xaoT18bDynPayload(alTail(spec), nil, nil)
		} else {
			return alSym("bad")
		}
	}
}

// Depth-bounded literal-get rewrite on the value operand of pack-dyn without traversing the static trait spec.
func xaoT18bLitgetPackD(e any, shadow any, intVars any, impureFns any, depth int64) any {
	if alTruthy(xaoListLenEq(e, 3)) {
		out := xaoT15LgExprD(nth(2, e), shadow, intVars, impureFns, depth)
		if (alTail(out) == 0) {
			return alCons(e, 0)
		} else {
			return alCons([]any{alSym("pack-dyn"), alHead(alTail(e)), alHead(out)}, alTail(out))
		}
	} else {
		return alCons(e, 0)
	}
}

// Rewrite literal map accesses in the receiver without traversing the static trait specification.
func xaoT18bLitgetPack(e any, shadow any, intVars any, impureFns any) any {
	return xaoT18bLitgetPackD(e, shadow, intVars, impureFns, 0)
}

// Depth-bounded rewrite of only the value operand of pack-dyn: its trait spec is data, not an e-graph law node.
func xaoT18bOptPackD(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64) (any, any, any, any, any) {
	if alTruthy(xaoListLenEq(expr, 3)) {
		value, _, ok, changed, _ := xaoOptimizeExprRecD(
	nth(2, expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
		return func() any { if alTruthy(changed) { return []any{alSym("pack-dyn"), alHead(alTail(expr)), value} }; return expr }(), nil, ok, changed, nil
	} else {
		return expr, nil, true, nil, nil
	}
}

// Rewrite only the value operand of pack-dyn: its trait spec is data, and the pack is not an e-graph law node.
func xaoT18bOptPack(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any) any {
	return xaoT18bOptPackD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, 0)
}

