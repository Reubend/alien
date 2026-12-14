// [Alien pure view (go) | 173 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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

// Normalize symbol/string identifier to lowercase string (nil for non-ident)
func xavAirId(x any) any {
	if symbolp(x) {
		return alStr(x)
	} else if stringp(x) {
		return stringDowncase(x)
	} else {
		return nil
	}
}

// Recognized AIR block terminators
func xavAirTermOpP(op any) bool {
	return (stringp(op) &&
		(alEqual(op, "jump") ||
			alEqual(op, "br") ||
			alEqual(op, "switch") ||
			alEqual(op, "ret") ||
			alEqual(op, "tailcall") ||
			alEqual(op, "tailcall.u") ||
			alEqual(op, "tailcall.clo") ||
			alEqual(op, "tailcall.rt") ||
			alEqual(op, "h.catch-ret") ||
			alEqual(op, "trap") ||
			alEqual(op, "unreachable")))
}

// Tail clauses emitted at end of instructions / terminators by xa-air-print-mod
func xavAirTailClauseP(x any) bool {
	return (pairp(x) &&
		alTruthy(func() any {
			h := xavAirId(alHead(x))
			return ((!(h == nil)) &&
				(alEqual(h, "facts") ||
					alEqual(h, "src") ||
					alEqual(h, "ord") ||
					alEqual(h, "reuse") ||
					alEqual(h, "cap") ||
					alEqual(h, "eff") ||
					alEqual(h, "attr") ||
					alEqual(h, "attrs")))
		}()))
}

// Verify every element of a list of AIR clauses or subforms is either atomic or a proper list.
func xavAirClausesProperP(cls any) bool {
	if (cls == nil) {
		return true
	} else if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && (xavListLen(alHead(cls)) < 0)) {
		return nil
	} else {
		return xavAirClausesProperP(alTail(cls))
	}
}

// Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err).
func xavAirSplitClausesLoop(xs any, args []any, cls []any) any {
	if (xs == nil) {
		return alValues(true, reverse(args), reverse(cls), nil)
	} else if (!pairp(xs)) {
		return alValues(nil, nil, nil, "malformed AIR instruction (dotted tail)")
	} else {
		x := alHead(xs)
		if alTruthy(xavAirTailClauseP(x)) {
			if ((xavListLen(x) < 1) || (!alTruthy(xavAirClausesProperP(alTail(x))))) {
				return alValues(nil, nil, nil, "malformed AIR tail clause (dotted tail)")
			} else {
				return xavAirSplitClausesLoop(alTail(xs), args, alCons(x, cls))
			}
		} else if (pairp(x) &&
			(alEqual(xavAirId(alHead(x)), "blk") || alEqual(xavAirId(alHead(x)), "default")) &&
			(xavListLen(x) < 2)) {
			return alValues(nil, nil, nil, "malformed AIR block/default operand (dotted tail)")
		} else {
			return xavAirSplitClausesLoop(alTail(xs), alCons(x, args), cls)
		}
	}
}

// Check whether clause list contains (attr key val) or bare key inside (attrs ...).
func xavAirClausesHasAttrP(cls any, key string) bool {
	if (!pairp(cls)) {
		return nil
	} else {
		c := alHead(cls)
		h := func() any { if pairp(c) { return xavAirId(alHead(c)) }; return nil }()
		if (alEqual(h, "attr") && pairp(alTail(c)) && alEqual(xavAirId(nth(1, c)), key)) {
			if pairp(alTail(alTail(c))) {
				return (!(nth(2, c) == nil))
			} else {
				return true
			}
		} else if (alEqual(h, "attrs") && pairp(alTail(c))) {
			if alTruthy(xavAirListHasIdP(alTail(c), key)) {
				return true
			} else {
				return xavAirClausesHasAttrP(alTail(cls), key)
			}
		} else {
			return xavAirClausesHasAttrP(alTail(cls), key)
		}
	}
}

// Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair.
func xavAirListHasIdP(xs any, key string) bool {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(xavAirId(alHead(xs)), key) {
		return true
	} else if (pairp(alHead(xs)) && alEqual(xavAirId(alHead(alHead(xs))), key)) {
		if pairp(alTail(alHead(xs))) {
			return (!(nth(1, alHead(xs)) == nil))
		} else {
			return true
		}
	} else {
		return xavAirListHasIdP(alTail(xs), key)
	}
}

// Extract effect names from function attrs list ((effects ...) ...).
func xavAirFnHasAllocEffP(attrs any) bool {
	if (!pairp(attrs)) {
		return nil
	} else {
		a := alHead(attrs)
		h := func() any { if pairp(a) { return xavAirId(alHead(a)) }; return nil }()
		if alEqual(h, "effects") {
			return (alTruthy(xavAirListHasIdP(alTail(a), "alloc")) ||
				alTruthy(xavAirListHasIdP(alTail(a), "move")) ||
				alTruthy(xavAirListHasIdP(alTail(a), "hp")))
		} else {
			return xavAirFnHasAllocEffP(alTail(attrs))
		}
	}
}

// Parse type forms, preserving lane type and count for vector operations with mixed shapes.
func xavAirTypeStr(ty any) string {
	if (symbolp(ty) || stringp(ty)) {
		s := func() any { if symbolp(ty) { return alStr(ty) }; return stringDowncase(ty) }()
		if alTruthy(xavAirVecTyP(s)) {
			return "unknown"
		} else {
			return s
		}
	} else if (pairp(ty) &&
		(xavListLen(ty) == 3) &&
		(alEqual(xavAirId(alHead(ty)), "v") || alEqual(xavAirId(alHead(ty)), "vec")) &&
		alTruthy(xavAirTyInP(xavAirId(nth(1, ty)), "scalar")) &&
		alTruthy(fixnump(nth(2, ty))) &&
		(nth(2, ty) > 0)) {
		return alCat("vec:", xavAirId(nth(1, ty)), ":", alStr(nth(2, ty)))
	} else {
		return "unknown"
	}
}

// Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err)
func xavAirParseParamsLoop(ps any, acc XaiStrPairList) any {
	if (ps == nil) {
		return alValues(true, reverse(acc), nil)
	} else if (!pairp(ps)) {
		return alValues(nil, nil, "malformed AIR parameter list (dotted tail)")
	} else {
		p := alHead(ps)
		if (symbolp(p) && (!(p == nil)) && (!(alEq(p, true)))) {
			return xavAirParseParamsLoop(alTail(ps), alCons(alCons(alStr(p), "val"), acc))
		} else if (pairp(p) && (xavListLen(p) >= 2)) {
			nm := xavAirId(nth(0, p))
			if ((nm == nil) || alEqual(nm, "t")) {
				return alValues(nil, nil, "invalid AIR parameter name")
			} else {
				return xavAirParseParamsLoop(alTail(ps), alCons(alCons(nm, xavAirTypeStr(nth(1, p))), acc))
			}
		} else {
			return alValues(nil, nil, "malformed AIR parameter")
		}
	}
}

// Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...)
func xavAirParseDsts(dspec any) any {
	if (!pairp(dspec)) {
		return alValues(nil, nil, "malformed '=' destination")
	} else if pairp(alHead(dspec)) {
		return xavAirParseParamsLoop(dspec, nil)
	} else {
		if (xavListLen(dspec) < 2) {
			return alValues(nil, nil, "malformed single '=' destination")
		} else {
			nm := xavAirId(nth(0, dspec))
			if ((nm == nil) || alEqual(nm, "t")) {
				return alValues(nil, nil, "invalid '=' destination name")
			} else {
				return alValues(true, []any{alCons(nm, xavAirTypeStr(nth(1, dspec)))}, nil)
			}
		}
	}
}

// Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`.
func xavAirCheckCallExtArgs(op any, args any) any {
	if (!(alEqual(op, "call.ext") || alEqual(op, "call.ext.raw"))) {
		return nil
	} else if (xavListLen(args) < 2) {
		return alCat(op, " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)")
	} else {
		a0 := nth(0, args)
		a1 := nth(1, args)
		if (!(pairp(a0) &&
			alEqual(xavAirId(alHead(a0)), "sym") &&
			pairp(alTail(a0)) &&
			(alTail(alTail(a0)) == nil) &&
			(symbolp(nth(1, a0)) || stringp(nth(1, a0))))) {
			return alCat(op, " operand 0 must be (sym C_NAME)")
		} else if (!(pairp(a1) &&
			alEqual(xavAirId(alHead(a1)), "i") &&
			pairp(alTail(a1)) &&
			(alTail(alTail(a1)) == nil) &&
			numberp(nth(1, a1)) &&
			(nth(1, a1) >= 0))) {
			return alCat(op, " operand 1 must be non-negative (i nfixed)")
		} else {
			return nil
		}
	}
}

// Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err)
func xavAirParseInst(form any) (any, any, any) {
	if ((!pairp(form)) || (xavListLen(form) < 1)) {
		return nil, nil, "AIR instruction is not a proper list"
	} else {
		hd := xavAirId(alHead(form))
		if alEqual(hd, "=") {
			if (xavListLen(form) < 3) {
				return nil, nil, "malformed '=' instruction"
			} else {
				okD, dsts, errD := xavAirParseDsts(nth(1, form))
				if (okD == nil) {
					return nil, nil, errD
				} else {
					rhs := nth(2, form)
					tcls := alTail(alTail(alTail(form)))
					if ((!pairp(rhs)) || (xavListLen(rhs) < 1)) {
						return nil, nil, "malformed '=' RHS"
					} else if (!alTruthy(xavAirClausesProperP(tcls))) {
						return nil, nil, "malformed '=' trailing clause (dotted tail)"
					} else {
						op := xavAirId(alHead(rhs))
						if (op == nil) {
							return nil, nil, "missing op in '=' RHS"
						} else {
							okS, args, cls0, errS := xavAirSplitClausesLoop(alTail(rhs), nil, nil)
							if (okS == nil) {
								return nil, nil, errS
							} else {
								ceErr := xavAirCheckCallExtArgs(op, args)
								if (!(ceErr == nil)) {
									return nil, nil, ceErr
								} else {
									return true, []any{dsts, op, args, xavAppendFast(cls0, tcls)}, nil
								}
							}
						}
					}
				}
			}
		} else if (hd == nil) {
			return nil, nil, "missing op in AIR instruction"
		} else {
			okS, args, cls, errS := xavAirSplitClausesLoop(alTail(form), nil, nil)
			if (okS == nil) {
				return nil, nil, errS
			} else {
				ceErr := xavAirCheckCallExtArgs(hd, args)
				if (!(ceErr == nil)) {
					return nil, nil, ceErr
				} else {
					return true, []any{nil, hd, args, cls}, nil
				}
			}
		}
	}
}

// Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err)
func xavAirParseBlkRef(x any) any {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		return alValues(true, alCons(alStr(x), nil), nil)
	} else if (pairp(x) && (xavListLen(x) >= 1) && (!(xavAirId(alHead(x)) == nil))) {
		return alValues(true, alCons(xavAirId(alHead(x)), alTail(x)), nil)
	} else {
		return alValues(nil, nil, "malformed block reference")
	}
}

// Extract all SSA variable names (strings) referenced by a single AIR operand
func xavAirOpndVars(x any, acc XaiStrList) XaiStrList {
	if ((x == nil) || alEq(x, true) || numberp(x) || stringp(x)) {
		return acc
	} else if symbolp(x) {
		return alCons(alStr(x), acc)
	} else if pairp(x) {
		h := xavAirId(alHead(x))
		if (alEqual(h, "i") ||
			alEqual(h, "f") ||
			alEqual(h, "sym") ||
			alEqual(h, "str") ||
			alEqual(h, "data") ||
			alEqual(h, "type") ||
			alEqual(h, "kind") ||
			alEqual(h, "fact") ||
			alEqual(h, "facts") ||
			alEqual(h, "src") ||
			alEqual(h, "ord") ||
			alEqual(h, "reuse") ||
			alEqual(h, "cap") ||
			alEqual(h, "eff") ||
			alEqual(h, "attr") ||
			alEqual(h, "attrs")) {
			return acc
		} else if alEqual(h, "blk") {
			if (pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
				return xavAirOpndsVarsLoop(alTail(alTail(x)), acc)
			} else {
				return acc
			}
		} else if alEqual(h, "default") {
			if (pairp(alTail(x)) && pairp(nth(1, x))) {
				return xavAirOpndsVarsLoop(alTail(nth(1, x)), acc)
			} else {
				return acc
			}
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`.
func xavAirOpndsVarsLoop(xs any, acc XaiStrList) XaiStrList {
	if (!pairp(xs)) {
		return acc
	} else {
		return xavAirOpndsVarsLoop(alTail(xs), xavAirOpndVars(alHead(xs), acc))
	}
}

// Extract all (blk bname arg...) handler/branch block refs embedded in instruction args
func xavAirCollectBlkOpndsLoop(args any, acc []struct{ Head string; Tail []any }) []struct{ Head string; Tail []any } {
	if (!pairp(args)) {
		return reverse(acc)
	} else {
		x := alHead(args)
		if (pairp(x) && alEqual(xavAirId(alHead(x)), "blk") && (xavListLen(x) >= 2)) {
			bn := xavAirId(nth(1, x))
			return xavAirCollectBlkOpndsLoop(
				alTail(args),
				func() any { if (bn == nil) { return acc }; return alCons(alCons(bn, alTail(alTail(x))), acc) }(),
			)
		} else {
			return xavAirCollectBlkOpndsLoop(alTail(args), acc)
		}
	}
}

// Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err)
func xavAirParseSwArms(arms any, acc any) any {
	if (arms == nil) {
		return alValues(true, reverse(acc), nil)
	} else if (!pairp(arms)) {
		return alValues(nil, nil, "malformed switch arms list (dotted tail)")
	} else {
		a := alHead(arms)
		if (!(pairp(a) && (xavListLen(a) == 2))) {
			return alValues(nil, nil, "malformed switch arm")
		} else {
			okR, bref, errR := xavAirParseBlkRef(nth(1, a))
			if (okR == nil) {
				return alValues(nil, nil, errR)
			} else {
				return xavAirParseSwArms(alTail(arms), alCons(bref, acc))
			}
		}
	}
}

// Extract terminator CFG targets and value operands:
// Returns (values ok-p targets-list val-vars err)
// where targets-list is list of (cons bname arg-list)
func xavAirTermInfo(term any) any {
	op := nth(1, term)
	args := nth(2, term)
	if alEqual(op, "jump") {
		if (args == nil) {
			return alValues(nil, nil, nil, "jump missing target block")
		} else {
			bn := xavAirId(alHead(args))
			bargs := alTail(args)
			if (bn == nil) {
				return alValues(nil, nil, nil, "jump target must be block name")
			} else {
				return alValues(true, []any{alCons(bn, bargs)}, xavAirOpndsVarsLoop(bargs, nil), nil)
			}
		}
	} else if alEqual(op, "br") {
		if (!(xavListLen(args) == 3)) {
			return alValues(nil, nil, nil, "br requires (br cond then-tgt else-tgt)")
		} else {
			ok1, r1, e1 := xavAirParseBlkRef(nth(1, args))
			if (ok1 == nil) {
				return alValues(nil, nil, nil, alCat("br then target: ", e1))
			} else {
				ok2, r2, e2 := xavAirParseBlkRef(nth(2, args))
				if (ok2 == nil) {
					return alValues(nil, nil, nil, alCat("br else target: ", e2))
				} else {
					v0 := xavAirOpndVars(nth(0, args), nil)
					v1 := xavAirOpndsVarsLoop(alTail(r1), v0)
					v2 := xavAirOpndsVarsLoop(alTail(r2), v1)
					return alValues(true, []any{r1, r2}, v2, nil)
				}
			}
		}
	} else if alEqual(op, "switch") {
		if (xavListLen(args) < 3) {
			return alValues(nil, nil, nil, "switch requires val, arms, and default")
		} else {
			valOp := nth(0, args)
			armsForm := nth(1, args)
			defForm := nth(2, args)
			if (!(pairp(defForm) && alEqual(xavAirId(alHead(defForm)), "default") && pairp(alTail(defForm)))) {
				return alValues(nil, nil, nil, "switch missing (default <blk>)")
			} else {
				okA, arefs, errA := func() any { if (armsForm == nil) { return alValues(true, nil, nil) }; return xavAirParseSwArms(armsForm, nil) }()
				if (okA == nil) {
					return alValues(nil, nil, nil, errA)
				} else {
					okD, dref, errD := xavAirParseBlkRef(nth(1, defForm))
					if (okD == nil) {
						return alValues(nil, nil, nil, alCat("switch default target: ", errD))
					} else {
						tgts := alCons(dref, arefs)
						v0 := xavAirOpndVars(valOp, nil)
						vs := xavAirCollectTgtsVars(tgts, v0)
						return alValues(true, tgts, vs, nil)
					}
				}
			}
		}
	} else if (alEqual(op, "ret") ||
		alEqual(op, "tailcall") ||
		alEqual(op, "tailcall.u") ||
		alEqual(op, "tailcall.clo") ||
		alEqual(op, "tailcall.rt") ||
		alEqual(op, "h.catch-ret") ||
		alEqual(op, "trap") ||
		alEqual(op, "unreachable")) {
		return alValues(true, nil, xavAirOpndsVarsLoop(args, nil), nil)
	} else {
		return alValues(nil, nil, nil, alCat("invalid terminator op: ", op))
	}
}

// Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges.
func xavAirCollectTgtsVars(tgts []struct{ Head string; Tail []any }, acc XaiStrList) XaiStrList {
	if (tgts == nil) {
		return acc
	} else {
		return xavAirCollectTgtsVars(alTail(tgts), xavAirOpndsVarsLoop(alTail(alHead(tgts)), acc))
	}
}

// Parse all blocks of a function:
// Returns (values ok-p blks-list bname->id bname->arity err)
// Each parsed block is: (list bid bname bparams insts-list term)
func xavAirParseBlkBody(forms any, instsAcc []any, fnName string, bname string) any {
	if (forms == nil) {
		return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": empty block missing terminator"))
	} else if (!pairp(forms)) {
		return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": malformed block body (dotted tail)"))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		okI, pi, errI := xavAirParseInst(f)
		if (okI == nil) {
			return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": ", errI))
		} else {
			op := nth(1, pi)
			hasDsts := (!(nth(0, pi) == nil))
			if (rem == nil) {
				if (alTruthy(hasDsts) || (!alTruthy(xavAirTermOpP(op)))) {
					return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": block does not end in a valid terminator (got ", op, ")"))
				} else {
					return alValues(true, reverse(instsAcc), pi, nil)
				}
			} else if (!pairp(rem)) {
				return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": malformed block body (dotted tail)"))
			} else if ((!alTruthy(hasDsts)) && alTruthy(xavAirTermOpP(op))) {
				return alValues(nil, nil, nil, alCat(fnName, "/", bname, ": terminator '", op, "' in middle of block"))
			} else {
				return xavAirParseBlkBody(rem, alCons(pi, instsAcc), fnName, bname)
			}
		}
	}
}

// Return true when a block's `(attrs ...)` clause list contains the `handler` attribute.
func xavAirBattrsHasHandlerP(xs []any) bool {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		a := alHead(xs)
		return (alEqual(xavAirId(a), "handler") || (pairp(a) && alEqual(xavAirId(alHead(a)), "handler")))
	}()) {
		return true
	} else {
		return xavAirBattrsHasHandlerP(alTail(xs))
	}
}

// Return true when every parsed block parameter `(name . ty-str)` has type `"val"`.
func xavAirAllValParamsP(ps XaiStrPairList) bool {
	if (ps == nil) {
		return true
	} else if alEqual(alTail(alHead(ps)), "val") {
		return xavAirAllValParamsP(alTail(ps))
	} else {
		return nil
	}
}

// Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
// while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
func xavAirParseBlocksLoop(forms any, bid int64, blks []any, b2i XaiStrIntMap, b2a XaiStrIntMap, b2h XaiBlkMetaMap, fnName string) any {
	if (forms == nil) {
		if (bid == 0) {
			return alValues(nil, nil, nil, nil, nil, alCat(fnName, ": function has zero blocks"))
		} else {
			return alValues(true, reverse(blks), b2i, b2a, b2h, nil)
		}
	} else if (!pairp(forms)) {
		return alValues(nil, nil, nil, nil, nil, alCat(fnName, ": malformed block list (dotted tail)"))
	} else {
		f := alHead(forms)
		if (!(pairp(f) &&
			alEqual(xavAirId(alHead(f)), "block") &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f))))) {
			return alValues(nil, nil, nil, nil, nil, alCat(fnName, ": expected (block <name> (<params>...) ...)"))
		} else {
			bname := xavAirId(nth(1, f))
			pform := nth(2, f)
			body0 := alTail(alTail(alTail(f)))
			if (bname == nil) {
				return alValues(nil, nil, nil, nil, nil, alCat(fnName, ": invalid block name"))
			} else if alHas(b2i, bname) {
				return alValues(nil, nil, nil, nil, nil, alCat(fnName, ": duplicate block name ", bname))
			} else {
				okP, bparams, errP := func() any { if (pform == nil) { return alValues(true, nil, nil) }; return xavAirParseParamsLoop(pform, nil) }()
				if (okP == nil) {
					return alValues(nil, nil, nil, nil, nil, alCat(fnName, "/", bname, ": ", errP))
				} else {
					hasBattrs := (pairp(body0) && pairp(alHead(body0)) && alEqual(xavAirId(alHead(alHead(body0))), "attrs"))
					if (alTruthy(hasBattrs) &&
						((xavListLen(alHead(body0)) < 1) || (!alTruthy(xavAirClausesProperP(alTail(alHead(body0))))))) {
						return alValues(nil, nil, nil, nil, nil, alCat(fnName, "/", bname, ": malformed block (attrs ...)"))
					} else {
						isHnd := func() any { if alTruthy(hasBattrs) { return xavAirBattrsHasHandlerP(alTail(alHead(body0))) }; return nil }()
						allVal := xavAirAllValParamsP(bparams)
						body := func() any { if alTruthy(hasBattrs) { return alTail(body0) }; return body0 }()
						okB, insts, term, errB := xavAirParseBlkBody(body, nil, fnName, bname)
						if (okB == nil) {
							return alValues(nil, nil, nil, nil, nil, errB)
						} else {
							return xavAirParseBlocksLoop(
								alTail(forms),
								alWrap((bid + 1)),
								alCons([]any{bid, bname, bparams, insts, term}, blks),
								alPut(b2i, bname, bid),
								alPut(b2a, bname, xavListLen(bparams)),
								alPut(b2h, bname, alCons(isHnd, allVal)),
								fnName,
							)
						}
					}
				}
			}
		}
	}
}

// Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
// When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
// and an empty argument list is accepted only when every target block parameter has type `val`.
func xavAirCheckTgtList(tgts []struct{ Head string; Tail []any }, b2i XaiStrIntMap, b2a XaiStrIntMap, b2h XaiBlkMetaMap, fnName string, bname string, allowOmitP bool, succsAcc XaiIntList) (any, any, any) {
	if (tgts == nil) {
		return true, reverse(succsAcc), nil
	} else {
		t1 := alHead(tgts)
		tn := alHead(t1)
		targs := alTail(t1)
		if (!(alHas(b2i, tn))) {
			return nil, nil, alCat(fnName, "/", bname, ": branch/jump to non-existent block '", tn, "'")
		} else {
			hm := alMapGetOr(b2h, tn, alCons(nil, nil))
			if (alTruthy(allowOmitP) && (!alTruthy(alHead(hm)))) {
				return nil, nil, alCat(fnName, "/", bname, ": h.catch.enter target '", tn, "' must carry (attrs handler)")
			} else if ((!(alTruthy(allowOmitP) && (targs == nil) && alTruthy(alTail(hm)))) &&
				(!(xavListLen(targs) == alGet(b2a, tn)))) {
				return nil, nil, alCat(fnName, "/", bname, ": block arg arity mismatch to '", tn, "' (got ", alStr(xavListLen(targs)), ", want ", alStr(alGet(b2a, tn)), ")")
			} else {
				return xavAirCheckTgtList(
					alTail(tgts),
					b2i,
					b2a,
					b2h,
					fnName,
					bname,
					allowOmitP,
					alCons(alGet(b2i, tn), succsAcc),
				)
			}
		}
	}
}

// Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions.
func xavAirCollectInstBlkRefs(insts []any, acc []struct{ Head string; Tail []any }) []struct{ Head string; Tail []any } {
	if (insts == nil) {
		return acc
	} else {
		return xavAirCollectInstBlkRefs(
			alTail(insts),
			xavAppendFast(xavAirCollectBlkOpndsLoop(nth(2, alHead(insts)), nil), acc),
		)
	}
}

// Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`.
func xavAirPartitionInstBlkRefs(insts []any, hacc []struct{ Head string; Tail []any }, oacc []struct{ Head string; Tail []any }) struct{ Head []struct{ Head string; Tail []any }; Tail []struct{ Head string; Tail []any } } {
	if (insts == nil) {
		return struct{ Head []struct{ Head string; Tail []any }; Tail []struct{ Head string; Tail []any } }{Head: hacc, Tail: oacc}
	} else {
		ins := alHead(insts)
		op := nth(1, ins)
		refs := xavAirCollectBlkOpndsLoop(nth(2, ins), nil)
		if alEqual(op, "h.catch.enter") {
			return xavAirPartitionInstBlkRefs(alTail(insts), xavAppendFast(refs, hacc), oacc)
		} else {
			return xavAirPartitionInstBlkRefs(alTail(insts), hacc, xavAppendFast(refs, oacc))
		}
	}
}

// Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps.
func xavAirBuildCfgLoop(blks []any, b2i XaiStrIntMap, b2a XaiStrIntMap, b2h XaiBlkMetaMap, fnName string, succsM XaiIntListMap, predsM XaiIntListMap) (any, any, any, any) {
	if (blks == nil) {
		return true, succsM, predsM, nil
	} else {
		blk := alHead(blks)
		bid := nth(0, blk)
		bname := nth(1, blk)
		insts := nth(3, blk)
		term := nth(4, blk)
		okT, ttgts, _, errT := xavAirTermInfo(term)
		if (okT == nil) {
			return nil, succsM, predsM, alCat(fnName, "/", bname, ": ", errT)
		} else {
			irefs := xavAirPartitionInstBlkRefs(insts, nil, nil)
			htgts := alHead(irefs)
			otgts := alTail(irefs)
			okS, sids1, errS := xavAirCheckTgtList(xavAppendFast(ttgts, otgts), b2i, b2a, b2h, fnName, bname, nil, nil)
			if (okS == nil) {
				return nil, succsM, predsM, errS
			} else {
				okH, sids2, errH := xavAirCheckTgtList(htgts, b2i, b2a, b2h, fnName, bname, true, nil)
				if (okH == nil) {
					return nil, succsM, predsM, errH
				} else {
					sids := xavAppendFast(sids1, sids2)
					pm2 := xavAirAddPreds(sids, bid, predsM)
					return xavAirBuildCfgLoop(alTail(blks), b2i, b2a, b2h, fnName, alPut(succsM, bid, sids), pm2)
				}
			}
		}
	}
}

// Record `from-b` as a CFG predecessor for each successor block ID in `sids`.
func xavAirAddPreds(sids XaiIntList, fromB int64, predsM XaiIntListMap) XaiIntListMap {
	if (sids == nil) {
		return predsM
	} else {
		sb := alHead(sids)
		cur := alMapGetOr(predsM, sb, nil)
		return xavAirAddPreds(alTail(sids), fromB, alPut(predsM, sb, alCons(fromB, cur)))
	}
}

// `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
// zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
// local
func xavAirInterSet(small XaiIntSet, big XaiIntSet) XaiIntSet {
	return alMapFold(func(acc XaiIntSet, k int64, _v any) XaiIntSet {
		if alHas(big, k) {
			return acc
		} else {
			return alNarrow[XaiIntSet](alDel(acc, k))
		}
	}, small, small)
}

// Intersect the smaller dominator set with the larger one without rebuilding it.
func xavAirMapInter(a XaiIntSet, b XaiIntSet) XaiIntSet {
	if alEq(a, b) {
		return a
	} else if (alLen(a) <= alLen(b)) {
		return xavAirInterSet(a, b)
	} else {
		return xavAirInterSet(b, a)
	}
}

// Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks.
func xavAirInitDomLoop(rblks XaiIntList, allReach XaiIntSet, domM XaiDomMap) XaiDomMap {
	if (rblks == nil) {
		return domM
	} else {
		b := alHead(rblks)
		return xavAirInitDomLoop(
			alTail(rblks),
			allReach,
			alPut(domM, b, func() any { if (b == 0) { return alPut(map[any]any{}, 0, true) }; return allReach }()),
		)
	}
}

// Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis.
func xavAirInterPreds(preds XaiIntList, reach XaiIntSet, domM XaiDomMap, acc any) any {
	if (preds == nil) {
		return acc
	} else {
		p := alHead(preds)
		if (!(alHas(reach, p))) {
			return xavAirInterPreds(alTail(preds), reach, domM, acc)
		} else {
			dp := alGet(domM, p)
			return xavAirInterPreds(
				alTail(preds),
				reach,
				domM,
				func() any { if (acc == nil) { return dp }; return xavAirMapInter(acc, dp) }(),
			)
		}
	}
}

// Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank.
func xavAirDomPass(rblks XaiIntList, reach XaiIntSet, predsM XaiIntListMap, domM XaiDomMap, changed bool) (any, any) {
	if (rblks == nil) {
		return domM, changed
	} else {
		b := alHead(rblks)
		if (b == 0) {
			return xavAirDomPass(alTail(rblks), reach, predsM, domM, changed)
		} else {
			inter := xavAirInterPreds(alMapGetOr(predsM, b, nil), reach, domM, nil)
			nd := alPut(func() any { if (inter == nil) { return map[any]any{} }; return inter }(), b, true)
			od := alGet(domM, b)
			if alTruthy(xavSetEqP(od, nd)) {
				return xavAirDomPass(alTail(rblks), reach, predsM, domM, changed)
			} else {
				return xavAirDomPass(alTail(rblks), reach, predsM, alPut(domM, b, nd), true)
			}
		}
	}
}

// Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
// Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
func xavAirRpoLoop(stk []XaiRpoFrame, succsM XaiIntListMap, vis XaiIntSet, po XaiIntList) (any, any) {
	if (stk == nil) {
		return po, vis
	} else {
		top := alHead(stk)
		b := alHead(top)
		srem := alTail(top)
		if (srem == nil) {
			return xavAirRpoLoop(alTail(stk), succsM, vis, alCons(b, po))
		} else {
			s := alHead(srem)
			stk1 := alCons(alCons(b, alTail(srem)), alTail(stk))
			if alHas(vis, s) {
				return xavAirRpoLoop(stk1, succsM, vis, po)
			} else {
				return xavAirRpoLoop(
					alCons(alCons(s, alMapGetOr(succsM, s, nil)), stk1),
					succsM,
					alPut(vis, s, true),
					po,
				)
			}
		}
	}
}

// Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted.
func xavAirDomFixpt(rpo XaiIntList, reach XaiIntSet, predsM XaiIntListMap, domM XaiDomMap, iters int64, fnName string) (any, any, any) {
	if (iters <= 0) {
		return nil, domM, alCat(fnName, ": AIR dominator fixed-point did not converge")
	} else {
		dm2, ch := xavAirDomPass(rpo, reach, predsM, domM, nil)
		if (ch == nil) {
			return true, dm2, nil
		} else {
			return xavAirDomFixpt(rpo, reach, predsM, dm2, alWrap((iters - 1)), fnName)
		}
	}
}

// Collect SSA defs across the function & reject duplicate defs.
// Entry block params may mirror function params (exact same names).
// Returns (values ok-p def-blk def-pos val-ty err)
func xavAirRegDefsLoop(defs XaiStrPairList, bid int64, pos int64, defBlk XaiStrIntMap, defPos XaiStrIntMap, valTy XaiStrStrMap, fnName string, allowDupM XaiStrSet) (any, any, any, any, any) {
	if (defs == nil) {
		return true, defBlk, defPos, valTy, nil
	} else {
		d := alHead(defs)
		nm := alHead(d)
		ty := alTail(d)
		if (alHas(defBlk, nm) && (!(alHas(allowDupM, nm)))) {
			return nil, defBlk, defPos, valTy, alCat(fnName, ": duplicate SSA definition of '", nm, "'")
		} else {
			return xavAirRegDefsLoop(
				alTail(defs),
				bid,
				pos,
				alPut(defBlk, nm, bid),
				alPut(defPos, nm, pos),
				alPut(valTy, nm, ty),
				fnName,
				allowDupM,
			)
		}
	}
}

// Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions.
func xavAirRegInstsDefs(insts []any, bid int64, idx int64, defBlk XaiStrIntMap, defPos XaiStrIntMap, valTy XaiStrStrMap, fnName string) (any, any, any, any, any) {
	if (insts == nil) {
		return true, defBlk, defPos, valTy, nil
	} else {
		dsts := nth(0, alHead(insts))
		ok, db, dp, vt, err := xavAirRegDefsLoop(dsts, bid, idx, defBlk, defPos, valTy, fnName, map[any]any{})
		if (ok == nil) {
			return nil, db, dp, vt, err
		} else {
			return xavAirRegInstsDefs(alTail(insts), bid, alWrap((idx + 1)), db, dp, vt, fnName)
		}
	}
}

// Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params).
func xavAirCollectAllDefs(blks []any, fnParamsM XaiStrSet, defBlk XaiStrIntMap, defPos XaiStrIntMap, valTy XaiStrStrMap, fnName string) (any, any, any, any, any) {
	if (blks == nil) {
		return true, defBlk, defPos, valTy, nil
	} else {
		blk := alHead(blks)
		bid := nth(0, blk)
		bparams := nth(2, blk)
		insts := nth(3, blk)
		allowM := func() any { if (bid == 0) { return fnParamsM }; return map[any]any{} }()
		ok1, db1, dp1, vt1, e1 := xavAirRegDefsLoop(bparams, bid, -1, defBlk, defPos, valTy, fnName, allowM)
		if (ok1 == nil) {
			return nil, db1, dp1, vt1, e1
		} else {
			ok2, db2, dp2, vt2, e2 := xavAirRegInstsDefs(insts, bid, 0, db1, dp1, vt1, fnName)
			if (ok2 == nil) {
				return nil, db2, dp2, vt2, e2
			} else {
				return xavAirCollectAllDefs(alTail(blks), fnParamsM, db2, dp2, vt2, fnName)
			}
		}
	}
}

// Check strict dominance of every SSA variable use in reachable blocks
func xavAirCheckUsesList(vars XaiStrList, bid int64, pos int64, domB XaiIntSet, defBlk XaiStrIntMap, defPos XaiStrIntMap, fnName string, bname string) any {
	if (vars == nil) {
		return nil
	} else {
		v := alHead(vars)
		if (!(alHas(defBlk, v))) {
			return alCat(fnName, "/", bname, ": use of undefined SSA value '", v, "'")
		} else {
			db := alGet(defBlk, v)
			dp := alGet(defPos, v)
			if ((db == bid) && (dp < pos)) {
				return xavAirCheckUsesList(alTail(vars), bid, pos, domB, defBlk, defPos, fnName, bname)
			} else if ((!(db == bid)) && alHas(domB, db)) {
				return xavAirCheckUsesList(alTail(vars), bid, pos, domB, defBlk, defPos, fnName, bname)
			} else {
				return alCat(fnName, "/", bname, ": non-dominating SSA use of '", v, "' (defined in blk#", alStr(db), ")")
			}
		}
	}
}

// Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition.
func xavAirCheckBlkDomInsts(insts []any, bid int64, idx int64, domB XaiIntSet, defBlk XaiStrIntMap, defPos XaiStrIntMap, fnName string, bname string) any {
	if (insts == nil) {
		return nil
	} else {
		ins := alHead(insts)
		uvs := func() any { if alEqual(nth(1, ins), "l.fence") { return nil }; return xavAirOpndsVarsLoop(nth(2, ins), nil) }()
		e1 := xavAirCheckUsesList(uvs, bid, idx, domB, defBlk, defPos, fnName, bname)
		if (!(e1 == nil)) {
			return e1
		} else {
			return xavAirCheckBlkDomInsts(
				alTail(insts),
				bid,
				alWrap((idx + 1)),
				domB,
				defBlk,
				defPos,
				fnName,
				bname,
			)
		}
	}
}

// Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function.
func xavAirCheckAllDom(blks []any, reach XaiIntSet, domM XaiDomMap, defBlk XaiStrIntMap, defPos XaiStrIntMap, fnName string) any {
	if (blks == nil) {
		return nil
	} else {
		blk := alHead(blks)
		bid := nth(0, blk)
		bname := nth(1, blk)
		insts := nth(3, blk)
		term := nth(4, blk)
		if (!(alHas(reach, bid))) {
			return xavAirCheckAllDom(alTail(blks), reach, domM, defBlk, defPos, fnName)
		} else {
			domB := alGet(domM, bid)
			e1 := xavAirCheckBlkDomInsts(insts, bid, 0, domB, defBlk, defPos, fnName, bname)
			if (!(e1 == nil)) {
				return e1
			} else {
				_, _, tvs, _ := xavAirTermInfo(term)
				e2 := xavAirCheckUsesList(tvs, bid, 1000000, domB, defBlk, defPos, fnName, bname)
				if (!(e2 == nil)) {
					return e2
				} else {
					return xavAirCheckAllDom(alTail(blks), reach, domM, defBlk, defPos, fnName)
				}
			}
		}
	}
}

// These operations safepoint independently of their operands, attributes and callees.
// local
func xavAirOpAlwaysSpP(op string) bool {
	return (alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "tailcall.clo") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "h.cons") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "h.add") ||
		alEqual(op, "h.sub") ||
		alEqual(op, "h.mul") ||
		alEqual(op, "h.div") ||
		alEqual(op, "h.mod") ||
		alEqual(op, "h.f64.box") ||
		alEqual(op, "h.map.put") ||
		alEqual(op, "h.map.put.reuse") ||
		alEqual(op, "h.rev.reuse") ||
		alEqual(op, "h.str.cat") ||
		alEqual(op, "h.struct.new") ||
		alEqual(op, "h.vec.new") ||
		alEqual(op, "h.vec.set") ||
		alEqual(op, "h.vec.set.reuse") ||
		alEqual(op, "h.arena.exit") ||
		alEqual(op, "h.catch.exit"))
}

// Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
// alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
func xavAirInstIsSafepointP(ins []any, fnEffMap XaiStrSet) bool {
	op := nth(1, ins)
	args := nth(2, ins)
	cls := nth(3, ins)
	if (alEqual(op, "call") || alEqual(op, "call.u")) {
		c0 := alListHeadOr(args, nil)
		if (pairp(c0) && alEqual(xavAirId(alHead(c0)), "sym") && pairp(alTail(c0))) {
			cn := xavAirId(nth(1, c0))
			if ((!(cn == nil)) && alHas(fnEffMap, cn)) {
				return (alTruthy(alGet(fnEffMap, cn)) || alTruthy(xavAirClausesHasAttrP(cls, "safepoint")))
			} else {
				return true
			}
		} else {
			return true
		}
	} else if (alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.ext")) {
		return true
	} else if alEqual(op, "call.ext.raw") {
		return nil
	} else {
		return xavAirOpAlwaysSpP(op)
	}
}

// Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks.
func xavAirIsAnyCallP(op string) bool {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw") ||
		alEqual(op, "h.mv.call"))
}

// Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
// State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
func xavAirP1CheckPoisoned(vars XaiStrList, pois XaiStrSet, fnName string, bname string) any {
	if (vars == nil) {
		return nil
	} else if alHas(pois, alHead(vars)) {
		return alCat(fnName, "/", bname, ": Rule P1 violation: derived ptr '", alHead(vars), "' used after safepoint")
	} else {
		return xavAirP1CheckPoisoned(alTail(vars), pois, fnName, bname)
	}
}

// Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall.
func xavAirP1CheckCallArgs(vars XaiStrList, defd XaiStrSet, op string, fnName string, bname string) any {
	if (vars == nil) {
		return nil
	} else if alHas(defd, alHead(vars)) {
		return alCat(fnName, "/", bname, ": Rule P1 violation: live heap ptr '", alHead(vars), "' passed to safepointing ", op)
	} else {
		return xavAirP1CheckCallArgs(alTail(vars), defd, op, fnName, bname)
	}
}

// Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`.
func xavAirP1AddDsts(dsts XaiStrPairList, op string, defd XaiStrSet, untag XaiStrSet) struct{ Head XaiStrSet; Tail XaiStrSet } {
	if (dsts == nil) {
		return struct{ Head XaiStrSet; Tail XaiStrSet }{Head: defd, Tail: untag}
	} else {
		d := alHead(dsts)
		nm := alHead(d)
		ty := alTail(d)
		isPtr := (alEqual(ty, "ptr") && (!(alEqual(op, "l.alloca"))))
		isAlloc := (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill"))
		return xavAirP1AddDsts(
			alTail(dsts),
			op,
			func() any { if alTruthy(isPtr) { return alPut(defd, nm, true) }; return defd }(),
			func() any { if (alTruthy(isPtr) && alTruthy(isAlloc)) { return alPut(untag, nm, true) }; return untag }(),
		)
	}
}

// Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC.
func xavAirP1StepInsts(insts []any, defd XaiStrSet, pois XaiStrSet, untag XaiStrSet, fnEffMap XaiStrSet, fnName string, bname string) (any, any, any) {
	if (insts == nil) {
		return true, []any{defd, pois, untag}, nil
	} else {
		ins := alHead(insts)
		dsts := nth(0, ins)
		op := nth(1, ins)
		args := nth(2, ins)
		spP := alAnd(
			((alLen(defd) > 0) || (alLen(untag) > 0)),
			func() any {
				return xavAirInstIsSafepointP(ins, fnEffMap)
			},
		)
		checkCall := alAnd(
			spP,
			func() any {
				return alAnd(xavAirIsAnyCallP(op), func() any { return (alLen(defd) > 0) })
			},
		)
		uvs := func() any { if (alTruthy(checkCall) || (alLen(pois) > 0)) { return xavAirOpndsVarsLoop(args, nil) }; return nil }()
		e1 := xavAirP1CheckPoisoned(uvs, pois, fnName, bname)
		if (!(e1 == nil)) {
			return nil, nil, e1
		} else {
			e2 := func() any { if alTruthy(checkCall) { return xavAirP1CheckCallArgs(uvs, defd, op, fnName, bname) }; return nil }()
			if (!(e2 == nil)) {
				return nil, nil, e2
			} else if (alTruthy(spP) && (alLen(untag) > 0)) {
				return nil, nil, alCat(fnName, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", alHead(mapKeys(untag)), "' live at safepoint ", op)
			} else {
				untag1 := func() any {
					if (alEqual(op, "l.tag") && pairp(args) && symbolp(alHead(args))) {
						vn := alStr(alHead(args))
						if alHas(untag, vn) {
							return alDel(untag, vn)
						} else {
							return untag
						}
					} else {
						return untag
					}
				}()
				pois1 := func() any { if alTruthy(spP) { return xavMapUnion(pois, defd) }; return pois }()
				pois2 := xavAirP1DelDsts(dsts, pois1)
				defd1 := func() any { if alTruthy(spP) { return map[any]any{} }; return defd }()
				du2 := xavAirP1AddDsts(dsts, op, defd1, untag1)
				return xavAirP1StepInsts(alTail(insts), alHead(du2), pois2, alTail(du2), fnEffMap, fnName, bname)
			}
		}
	}
}

// Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list.
func xavAirP1DelDsts(dsts XaiStrPairList, pois XaiStrSet) XaiStrSet {
	if (dsts == nil) {
		return pois
	} else {
		nm := alHead(alHead(dsts))
		return xavAirP1DelDsts(
			alTail(dsts),
			func() any { if alHas(pois, nm) { return alDel(pois, nm) }; return pois }(),
		)
	}
}

// Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets.
func xavAirP1StMerge(s1 XaiP1State, s2 XaiP1State) XaiP1State {
	return []any{
		xavMapUnion(nth(0, s1), nth(0, s2)),
		xavMapUnion(nth(1, s1), nth(1, s2)),
		xavMapUnion(nth(2, s1), nth(2, s2)),
	}
}

// Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence.
func xavAirP1StEqP(s1 XaiP1State, s2 XaiP1State) bool {
	return (alTruthy(xavSetEqP(nth(0, s1), nth(0, s2))) &&
		alTruthy(xavSetEqP(nth(1, s1), nth(1, s2))) &&
		alTruthy(xavSetEqP(nth(2, s1), nth(2, s2))))
}

// Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry.
func xavAirP1AddParamPtrs(bparams XaiStrPairList, defd XaiStrSet) XaiStrSet {
	if (bparams == nil) {
		return defd
	} else {
		p := alHead(bparams)
		return xavAirP1AddParamPtrs(
			alTail(bparams),
			func() any { if alEqual(alTail(p), "ptr") { return alPut(defd, alHead(p), true) }; return defd }(),
		)
	}
}

// Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors.
func xavAirP1PropSuccs(sids XaiIntList, outSt XaiP1State, isHandlerP bool, inM XaiP1StateMap, wl XaiIntList) (any, any) {
	if (sids == nil) {
		return inM, wl
	} else {
		sb := alHead(sids)
		est := func() any { if alTruthy(isHandlerP) { return []any{map[any]any{}, xavMapUnion(nth(1, outSt), nth(0, outSt)), nth(2, outSt)} }; return outSt }()
		if (!(alHas(inM, sb))) {
			return xavAirP1PropSuccs(alTail(sids), outSt, isHandlerP, alPut(inM, sb, est), alCons(sb, wl))
		} else {
			old := alGet(inM, sb)
			mrg := xavAirP1StMerge(old, est)
			if alTruthy(xavAirP1StEqP(old, mrg)) {
				return xavAirP1PropSuccs(alTail(sids), outSt, isHandlerP, inM, wl)
			} else {
				return xavAirP1PropSuccs(alTail(sids), outSt, isHandlerP, alPut(inM, sb, mrg), alCons(sb, wl))
			}
		}
	}
}

// Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
// `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
func xavAirTermIsSafepointP(term []any, fnEffMap XaiStrSet) bool {
	op := nth(1, term)
	args := nth(2, term)
	cls := nth(3, term)
	if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
		c0 := alListHeadOr(args, nil)
		if (pairp(c0) && alEqual(xavAirId(alHead(c0)), "sym") && pairp(alTail(c0))) {
			cn := xavAirId(nth(1, c0))
			if ((!(cn == nil)) && alHas(fnEffMap, cn)) {
				return (alTruthy(alGet(fnEffMap, cn)) || alTruthy(xavAirClausesHasAttrP(cls, "safepoint")))
			} else {
				return true
			}
		} else {
			return true
		}
	} else if (alEqual(op, "tailcall.clo") || alEqual(op, "tailcall.rt")) {
		return true
	} else {
		return nil
	}
}

// Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
// union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
// runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
// 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
func xavAirP1StepBound(nblks int64, nptr int64) int64 {
	per := alWrap((2 + alWrap((3 * nptr))))
	return alWrap((20000 + alWrap((nblks * func() any { if (per > 64) { return per }; return 64 }()))))
}

// Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function.
func xavAirP1WlLoop(wl XaiIntList, blkM XaiInstMap, b2i XaiStrIntMap, fnEffMap XaiStrSet, inM XaiP1StateMap, fnName string, steps int64) any {
	if (wl == nil) {
		return nil
	} else if (steps <= 0) {
		return alCat(fnName, ": AIR P1 fixed-point exceeded iteration bound")
	} else {
		bid := alHead(wl)
		rem := alTail(wl)
		blk := alGet(blkM, bid)
		bname := nth(1, blk)
		bparams := nth(2, blk)
		insts := nth(3, blk)
		term := nth(4, blk)
		ist := alGet(inM, bid)
		defd0 := xavAirP1AddParamPtrs(bparams, nth(0, ist))
		pois0 := xavAirP1DelDsts(bparams, nth(1, ist))
		okS, outSt, errS := xavAirP1StepInsts(insts, defd0, pois0, nth(2, ist), fnEffMap, fnName, bname)
		if (okS == nil) {
			return errS
		} else {
			_, ttgts, tvs, _ := xavAirTermInfo(term)
			eTv := xavAirP1CheckPoisoned(tvs, nth(1, outSt), fnName, bname)
			tSp := xavAirTermIsSafepointP(term, fnEffMap)
			eTc := func() any {
				if (!(eTv == nil)) {
					return eTv
				} else if (!alTruthy(tSp)) {
					return nil
				} else if (!(xavAirP1CheckCallArgs(tvs, nth(0, outSt), nth(1, term), fnName, bname) == nil)) {
					return xavAirP1CheckCallArgs(tvs, nth(0, outSt), nth(1, term), fnName, bname)
				} else if (alLen(nth(2, outSt)) > 0) {
					return alCat(fnName, "/", bname, ": Alloc-Init-Tag violation: untagged l.alloc ptr '", alHead(mapKeys(nth(2, outSt))), "' live at safepointing ", nth(1, term))
				} else {
					return nil
				}
			}()
			if (!(eTc == nil)) {
				return eTc
			} else {
				tsids := xavAirTgtsToIds(ttgts, b2i, nil)
				hsids := xavAirTgtsToIds(xavAirCollectInstBlkRefs(insts, nil), b2i, nil)
				im1, wl1 := xavAirP1PropSuccs(tsids, outSt, nil, inM, rem)
				im2, wl2 := xavAirP1PropSuccs(hsids, outSt, true, im1, wl1)
				return xavAirP1WlLoop(wl2, blkM, b2i, fnEffMap, im2, fnName, alWrap((steps - 1)))
			}
		}
	}
}

// Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`.
func xavAirTgtsToIds(tgts []struct{ Head string; Tail []any }, b2i XaiStrIntMap, acc XaiIntList) XaiIntList {
	if (tgts == nil) {
		return reverse(acc)
	} else {
		return xavAirTgtsToIds(alTail(tgts), b2i, alCons(alGet(b2i, alHead(alHead(tgts))), acc))
	}
}

// Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification.
func xavAirIndexBlksM(blks []any, m XaiInstMap) XaiInstMap {
	if (blks == nil) {
		return m
	} else {
		return xavAirIndexBlksM(alTail(blks), alPut(m, nth(0, alHead(blks)), alHead(blks)))
	}
}

// Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
// unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
// times: the worklist budget scales with it.
func xavAirCountPtrVals(valTy XaiStrStrMap) int64 {
	return alMapFold(func(acc int64, _k any, v any) int64 {
		if alEqual(v, "ptr") {
			return alWrap((acc + 1))
		} else {
			return acc
		}
	}, 0, valTy)
}

// AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
// One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
// marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
func xavAirOpRows() []any {
	return []any{
		[]any{"h.fx.add", 2, 2, nil},
		[]any{"h.fx.sub", 2, 2, nil},
		[]any{"h.fx.mul", 2, 2, nil},
		[]any{"h.fx.div", 2, 2, nil},
		[]any{"h.fx.mod", 2, 2, nil},
		[]any{"h.fx.and", 2, 2, nil},
		[]any{"h.fx.or", 2, 2, nil},
		[]any{"h.fx.xor", 2, 2, nil},
		[]any{"h.fx.shl", 2, 2, nil},
		[]any{"h.fx.shr", 2, 2, nil},
		[]any{"h.fx.eq", 2, 2, nil},
		[]any{"h.fx.lt", 2, 2, nil},
		[]any{"h.fx.le", 2, 2, nil},
		[]any{"h.fx.gt", 2, 2, nil},
		[]any{"h.fx.ge", 2, 2, nil},
		[]any{"h.const", 1, 1, nil},
		[]any{"h.check", 2, 2, nil},
		[]any{"h.cons", 2, 2, nil},
		[]any{"h.car", 1, 1, nil},
		[]any{"h.cdr", 1, 1, nil},
		[]any{"h.clo.new", 1, -1, nil},
		[]any{"h.catch.enter", 1, 1, nil},
		[]any{"h.catch.exit", 0, -1, nil},
		[]any{"h.catch-ret", 0, -1, nil},
		[]any{"h.case", 2, -1, nil},
		[]any{"h.add", 2, 2, nil},
		[]any{"h.arena.enter", 0, 0, nil},
		[]any{"h.arena.exit", 1, -1, nil},
		[]any{"h.div", 2, 2, nil},
		[]any{"h.eq", 2, 2, nil},
		[]any{"h.equal", 2, 2, nil},
		[]any{"h.f64.box", 1, 1, nil},
		[]any{"h.f64.unbox", 1, 1, nil},
		[]any{"h.fuel", 0, 1, nil},
		[]any{"h.ge", 2, 2, nil},
		[]any{"h.gt", 2, 2, nil},
		[]any{"h.is", 2, 2, nil},
		[]any{"h.le", 2, 2, nil},
		[]any{"h.lt", 2, 2, nil},
		[]any{"h.mul", 2, 2, nil},
		[]any{"h.mod", 2, 2, nil},
		[]any{"h.map.get", 2, 2, nil},
		[]any{"h.map.put", 3, 3, nil},
		[]any{"h.map.put.reuse", 3, 3, nil},
		[]any{"h.mv.call", 1, -1, nil},
		[]any{"h.null?", 1, 1, nil},
		[]any{"h.num.eq", 2, 2, nil},
		[]any{"h.ne", 2, 2, nil},
		[]any{"h.refine", 2, 2, nil},
		[]any{"h.rev.reuse", 1, 2, nil},
		[]any{"h.sub", 2, 2, nil},
		[]any{"h.str.len", 1, 1, nil},
		[]any{"h.str.byte", 2, 2, nil},
		[]any{"h.str.cat", 2, -1, nil},
		[]any{"h.struct.new", 1, -1, nil},
		[]any{"h.struct.get", 2, 3, nil},
		[]any{"h.vec.new", 0, -1, nil},
		[]any{"h.vec.ref", 2, 2, nil},
		[]any{"h.vec.len", 1, 1, nil},
		[]any{"h.vec.set", 3, 3, nil},
		[]any{"h.vec.set.reuse", 3, 3, nil},
		[]any{"l.add", 2, 2, nil},
		[]any{"l.add.ovf", 2, 2, nil},
		[]any{"l.add.c", 2, 2, nil},
		[]any{"l.and", 2, 2, nil},
		[]any{"l.alloc", 2, 2, nil},
		[]any{"l.alloc.fill", 3, 3, nil},
		[]any{"l.addr", 1, 1, nil},
		[]any{"l.alloca", 1, 1, true},
		[]any{"l.bitcast", 1, 2, nil},
		[]any{"l.bswap", 1, 1, nil},
		[]any{"l.cas", 5, 5, nil},
		[]any{"l.clz", 1, 1, nil},
		[]any{"l.ctz", 1, 1, nil},
		[]any{"l.cycles", 0, 0, nil},
		[]any{"l.clo.self", 0, 0, nil},
		[]any{"l.cpu.has", 1, 1, nil},
		[]any{"l.cvt.i64.f64", 1, 1, nil},
		[]any{"l.cvt.f64.i64", 1, 1, nil},
		[]any{"l.cvt.f32.f64", 1, 1, nil},
		[]any{"l.cvt.f64.f32", 1, 1, nil},
		[]any{"l.eq", 2, 2, nil},
		[]any{"l.fadd", 2, 2, nil},
		[]any{"l.fsub", 2, 2, nil},
		[]any{"l.fmul", 2, 2, nil},
		[]any{"l.fdiv", 2, 2, nil},
		[]any{"l.fsqrt", 1, 1, nil},
		[]any{"l.ffloor", 1, 1, nil},
		[]any{"l.fceil", 1, 1, nil},
		[]any{"l.ftrunc", 1, 1, nil},
		[]any{"l.fma", 3, 3, nil},
		[]any{"l.fmsub", 3, 3, nil},
		[]any{"l.fmin", 2, 2, nil},
		[]any{"l.fmax", 2, 2, nil},
		[]any{"l.fcmp", 2, 3, nil},
		[]any{"l.fence", 0, 1, nil},
		[]any{"l.fp.get", 0, 0, true},
		[]any{"l.fix.word", 1, 1, nil},
		[]any{"l.ge", 2, 2, nil},
		[]any{"l.gt", 2, 2, nil},
		[]any{"l.hp.get", 0, 0, true},
		[]any{"l.hp.set", 1, 1, true},
		[]any{"l.hl.get", 0, 0, true},
		[]any{"l.hl.set", 1, 1, true},
		[]any{"l.i64.to.ptr", 1, 1, true},
		[]any{"l.icache.flush", 2, 2, true},
		[]any{"l.isa", 0, 4, true},
		[]any{"l.le", 2, 2, nil},
		[]any{"l.lt", 2, 2, nil},
		[]any{"l.load", 3, 3, nil},
		[]any{"l.load.imm", 3, 3, nil},
		[]any{"l.load.vol", 3, 3, nil},
		[]any{"l.loadx", 4, 5, nil},
		[]any{"l.load.acq", 3, 3, nil},
		[]any{"l.load.sc", 3, 3, nil},
		[]any{"l.memcpy", 3, 3, nil},
		[]any{"l.memset", 3, 3, nil},
		[]any{"l.mul", 2, 2, nil},
		[]any{"l.mul.ovf", 2, 2, nil},
		[]any{"l.mulh", 2, 2, nil},
		[]any{"l.ne", 2, 2, nil},
		[]any{"l.neg", 1, 1, nil},
		[]any{"l.not", 1, 1, nil},
		[]any{"l.or", 2, 2, nil},
		[]any{"l.popcnt", 1, 1, nil},
		[]any{"l.ptr.to.i64", 1, 1, true},
		[]any{"l.ptr.add", 2, 2, true},
		[]any{"l.rotr32", 2, 2, nil},
		[]any{"l.sar", 2, 2, nil},
		[]any{"l.sdiv", 2, 2, nil},
		[]any{"l.select", 3, 3, nil},
		[]any{"l.sext", 1, 2, nil},
		[]any{"l.shl", 2, 2, nil},
		[]any{"l.shr", 2, 2, nil},
		[]any{"l.spin-hint", 0, 0, nil},
		[]any{"l.srem", 2, 2, nil},
		[]any{"l.store", 4, 4, nil},
		[]any{"l.storex", 5, 6, nil},
		[]any{"l.store.wb", 3, 4, nil},
		[]any{"l.store.rel", 4, 4, nil},
		[]any{"l.store.sc", 4, 4, nil},
		[]any{"l.store.vol", 4, 4, nil},
		[]any{"l.sub", 2, 2, nil},
		[]any{"l.sub.ovf", 2, 2, nil},
		[]any{"l.sub.c", 2, 2, nil},
		[]any{"l.sym.addr", 1, 1, true},
		[]any{"l.sys", 1, 7, nil},
		[]any{"l.tag", 2, 2, nil},
		[]any{"l.tc.load", 1, 3, nil},
		[]any{"l.tc.store", 2, 4, nil},
		[]any{"l.trunc", 1, 2, nil},
		[]any{"l.udiv", 2, 2, nil},
		[]any{"l.uge", 2, 2, nil},
		[]any{"l.ugt", 2, 2, nil},
		[]any{"l.ule", 2, 2, nil},
		[]any{"l.ult", 2, 2, nil},
		[]any{"l.umulh", 2, 2, nil},
		[]any{"l.urem", 2, 2, nil},
		[]any{"l.val.bits", 1, 1, nil},
		[]any{"l.val.from.i64", 1, 1, true},
		[]any{"l.xadd", 4, 4, nil},
		[]any{"l.xchg", 4, 4, nil},
		[]any{"l.xor", 2, 2, nil},
		[]any{"l.zext", 1, 2, nil},
		[]any{"v.load", 3, 3, nil},
		[]any{"v.store", 4, 4, nil},
		[]any{"v.add", 2, 2, nil},
		[]any{"v.sub", 2, 2, nil},
		[]any{"v.mul", 2, 2, nil},
		[]any{"v.min", 2, 2, nil},
		[]any{"v.max", 2, 2, nil},
		[]any{"v.div", 2, 2, nil},
		[]any{"v.sqrt", 1, 1, nil},
		[]any{"v.sdot", 3, 3, nil},
		[]any{"v.f16.widen", 2, 2, nil},
		[]any{"v.f16.narrow", 2, 2, nil},
		[]any{"l.f16.widen", 1, 1, nil},
		[]any{"l.f16.narrow", 1, 1, nil},
		[]any{"v.or", 2, 2, nil},
		[]any{"v.and", 2, 2, nil},
		[]any{"v.xor", 2, 2, nil},
		[]any{"v.fma", 3, 3, nil},
		[]any{"v.broadcast", 1, 2, nil},
		[]any{"v.pack", 3, 3, nil},
		[]any{"v.packh", 3, 3, nil},
		[]any{"v.cmpeq", 2, 2, nil},
		[]any{"v.cmpgt", 2, 2, nil},
		[]any{"v.movemask", 1, 2, nil},
		[]any{"v.reduce", 1, 3, nil},
		[]any{"v.widen", 1, 2, nil},
		[]any{"v.extract", 3, 3, nil},
		[]any{"v.zeroupper", 0, 0, nil},
		[]any{"call", 1, -1, nil},
		[]any{"call.u", 1, -1, nil},
		[]any{"call.clo", 1, -1, nil},
		[]any{"call.rt", 1, -1, nil},
		[]any{"call.ext", 2, -1, nil},
		[]any{"call.ext.raw", 2, -1, nil},
		[]any{"jump", 1, -1, nil},
		[]any{"br", 3, 3, nil},
		[]any{"switch", 2, -1, nil},
		[]any{"ret", 0, -1, nil},
		[]any{"tailcall", 1, -1, nil},
		[]any{"tailcall.u", 1, -1, nil},
		[]any{"tailcall.clo", 1, -1, nil},
		[]any{"tailcall.rt", 1, -1, nil},
		[]any{"trap", 1, -1, nil},
		[]any{"unreachable", 0, 0, nil},
	}
}

// Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass.
func xavAirBuildOpMap(rows []any, m map[string][]any) map[string][]any {
	if (rows == nil) {
		return m
	} else {
		r := alHead(rows)
		return xavAirBuildOpMap(alTail(rows), alPut(m, alHead(r), []any{nth(1, r), nth(2, r), nth(3, r)}))
	}
}

// TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
// (src/xa_air.aln): (name gc-scanned-p qwords public-p).
func xavAirTcSlotRows() []any {
	return []any{
		[]any{"arena-base", nil, 1, nil},
		[]any{"arena-depth", nil, 1, nil},
		[]any{"arena-epoch", nil, 1, nil},
		[]any{"arena-epoch-gen", nil, 1, nil},
		[]any{"arena-epochs", nil, 64, nil},
		[]any{"arena-stack", nil, 256, nil},
		[]any{"base", nil, 1, nil},
		[]any{"caps-mask", nil, 1, nil},
		[]any{"catch-records", nil, 6836, nil},
		[]any{"catch-top", nil, 1, nil},
		[]any{"efw", nil, 8, nil},
		[]any{"equal-depth", nil, 1, nil},
		[]any{"errbuf", nil, 128, nil},
		[]any{"extra-argc", nil, 1, true},
		[]any{"extra-args", true, 1024, true},
		[]any{"ffi-cleanup-top", nil, 1, nil},
		[]any{"ffi-depth", nil, 1, nil},
		[]any{"ffi-host-gs", nil, 1, nil},
		[]any{"ffi-last-err", nil, 1, nil},
		[]any{"ffi-saved-fp", nil, 1, nil},
		[]any{"ffi-saved-hl", nil, 1, nil},
		[]any{"ffi-saved-hp", nil, 1, nil},
		[]any{"ffi-tramp-prev", nil, 1, nil},
		[]any{"fmt-depth", nil, 1, nil},
		[]any{"gc-bytes-alloc", nil, 1, nil},
		[]any{"gc-bytes-live", nil, 1, nil},
		[]any{"gc-major-cnt", nil, 1, nil},
		[]any{"gc-minor-cnt", nil, 1, nil},
		[]any{"is-major", nil, 1, nil},
		[]any{"jit-chain", true, 1, nil},
		[]any{"jit-roots", true, 2, nil},
		[]any{"mv-count", nil, 1, true},
		[]any{"mv-marker", nil, 1, true},
		[]any{"mv-roots", true, 4, true},
		[]any{"non-main", nil, 1, nil},
		[]any{"nursery-end", nil, 1, nil},
		[]any{"nursery-size", nil, 1, nil},
		[]any{"nursery-start", nil, 1, nil},
		[]any{"old-alt-end", nil, 1, nil},
		[]any{"old-alt-start", nil, 1, nil},
		[]any{"old-bump", nil, 1, nil},
		[]any{"old-end", nil, 1, nil},
		[]any{"old-start", nil, 1, nil},
		[]any{"remset-buf", nil, 1, nil},
		[]any{"remset-cap", nil, 1, nil},
		[]any{"remset-count", nil, 1, nil},
		[]any{"root-stash", true, 1, nil},
		[]any{"sandbox", nil, 10, nil},
		[]any{"sb-stack-limit", nil, 1, nil},
		[]any{"semi-size", nil, 1, nil},
		[]any{"stack-limit", nil, 1, nil},
		[]any{"thread-kind", nil, 1, nil},
		[]any{"weak-sym-dirty", nil, 1, nil},
		[]any{"weak-sym-head", nil, 1, nil},
	}
}

// Find the TC slot row named `name` in `rows`, or nil for an unknown slot.
func xavAirTcSlotRow(name string, rows []any) any {
	if (rows == nil) {
		return nil
	} else if alEqual(alHead(alHead(rows)), name) {
		return alHead(rows)
	} else {
		return xavAirTcSlotRow(name, alTail(rows))
	}
}

// Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
// xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
// (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
func xavAirBuiltinCloNames() XaiStrList {
	return []any{
		"*",
		"+",
		"-",
		"/",
		"<",
		"<=",
		"=",
		">",
		">=",
		"__xa_contract_fail",
		"__xa_contract_nonnegative",
		"__xa_fixp",
		"__xa_future",
		"__xa_map_get_str_range",
		"__xa_par_ref",
		"__xa_par_run",
		"__xa_par_vec",
		"__xa_recv_deadline",
		"__xa_recv_mbox_raw",
		"__xa_recv_stash_put",
		"__xa_recv_stash_take",
		"__xa_slice_chk",
		"__xa_str_range_eq",
		"__xa_str_range_to_str",
		"__xa_str_range_to_sym",
		"adler32-combine",
		"adler32-update",
		"append",
		"append-file",
		"apply",
		"assoc",
		"at",
		"bits->f64",
		"byte",
		"bytes-ascii-downcase",
		"bytes-ascii-upcase",
		"bytes-byte",
		"bytes-concat",
		"bytes-f32-at",
		"bytes-f64-at",
		"bytes-f64be-at",
		"bytes-find-byte",
		"bytes-find-byte-in",
		"bytes-find-html-special",
		"bytes-find-json-special",
		"bytes-find-non-ascii",
		"bytes-i64-at",
		"bytes-patch-u32",
		"bytes-scan-atom",
		"bytes-sha256-from-midstate",
		"bytes-sha256-midstate",
		"bytes-sha256-slice",
		"bytes-skip-json-ws",
		"bytes-skip-ws",
		"bytes-span-eq",
		"bytes-u16-at",
		"bytes-u16be-at",
		"bytes-u32",
		"bytes-u32-at",
		"bytes-u32be-at",
		"bytes-u56-at",
		"bytes-u64",
		"bytes-u64-at",
		"bytes-write-file",
		"bytes-xxh32",
		"bytes-xxh64",
		"bytes-xxh64-low",
		"caar",
		"cadr",
		"car",
		"cat",
		"cdar",
		"cddr",
		"cdr",
		"char-code",
		"char-code-at",
		"cli-args",
		"cons",
		"crc32-ieee-str",
		"crc32-ieee-u8-vec",
		"crc32c-str",
		"crc32c-u8-vec",
		"del",
		"elt",
		"eq",
		"equal",
		"error",
		"f16-bits->f32",
		"f32->f16-bits",
		"f32-fma",
		"f32-vec-add",
		"f32-vec-dot",
		"f32-vec-from-list",
		"f32-vec-len",
		"f32-vec-make",
		"f32-vec-ref",
		"f32-vec-scale",
		"f32-vec-set",
		"f32-vec-sum",
		"f32-vecp",
		"f64",
		"f64*",
		"f64+",
		"f64-",
		"f64->bits",
		"f64->int",
		"f64->str",
		"f64-fma",
		"f64-vec-add",
		"f64-vec-axpy",
		"f64-vec-dot",
		"f64-vec-from-list",
		"f64-vec-len",
		"f64-vec-make",
		"f64-vec-mul",
		"f64-vec-ref",
		"f64-vec-scale",
		"f64-vec-set",
		"f64-vec-sum",
		"f64-vecp",
		"f64/",
		"f64<",
		"f64=",
		"f64>",
		"f64p",
		"f64sqrt",
		"f64-floor",
		"f64-ceil",
		"f64-trunc",
		"fd-close",
		"fd-fallocate",
		"fd-fallocate-keep-size",
		"fd-fdatasync",
		"fd-flock",
		"fd-fsync-dir",
		"fd-ftruncate",
		"fd-mmap-len",
		"fd-mmap-read-f64-vec",
		"fd-mmap-read-i64",
		"fd-mmap-read-i64-vec",
		"fd-mmap-read-u8",
		"fd-mmap-ro",
		"fd-munmap",
		"fd-open",
		"fd-pread",
		"fd-pread-u8",
		"fd-pwrite",
		"fd-pwrite-u8",
		"fd-pwrite-u8-slice",
		"fd-size",
		"fd-write-append",
		"ffi-alloc-buf",
		"ffi-copy-at",
		"ffi-f64-dot-norm-ptr",
		"ffi-f64-dot-ptr",
		"ffi-find-json-special",
		"ffi-free-buf",
		"ffi-handle-free",
		"ffi-handle-get",
		"ffi-handle-new",
		"ffi-handle-poison",
		"ffi-handle-put",
		"ffi-handle-set",
		"ffi-handle-take",
		"ffi-handle-valid-p",
		"ext-bytes-cmp-str-range",
		"ext-bytes-crc32c",
		"ext-bytes-eq",
		"ext-bytes-eq-str-at",
		"ext-bytes-f32-beam-search",
		"ext-bytes-f32-certify-slab",
		"ext-bytes-f32-dot-at",
		"ext-bytes-f32-dot-batch",
		"ext-bytes-f32-l2-at",
		"ext-bytes-from-str",
		"ext-bytes-i64-at",
		"ext-bytes-len",
		"ext-bytes-p",
		"ext-bytes-slice",
		"ext-bytes-to-str",
		"ext-bytes-u16-at",
		"ext-bytes-u32-at",
		"ext-bytes-u64-at",
		"ext-bytes-u8-at",
		"ffi-ext-bytes-wrap",
		"mut-bytes-color-conv!",
		"mut-bytes-copy-from!",
		"mut-bytes-fill!",
		"mut-bytes-i64-at",
		"mut-bytes-len",
		"mut-bytes-p",
		"mut-bytes-png-unfilter-row!",
		"mut-bytes-set-i64!",
		"mut-bytes-set-u16!",
		"mut-bytes-set-u32!",
		"mut-bytes-set-u8!",
		"mut-bytes-swizzle4!",
		"mut-bytes-u16-at",
		"mut-bytes-u32-at",
		"mut-bytes-u8-at",
		"mut-bytes-yuv420-to-rgba!",
		"ffi-memcpy",
		"ffi-memeq",
		"ffi-memset",
		"ffi-parse-f64-to",
		"ffi-parse-i64-to",
		"ffi-read-i32",
		"ffi-read-i64-fx",
		"ffi-read-leb128-to",
		"ffi-read-u32",
		"ffi-read-zigzag-array",
		"ffi-read-zigzag-to",
		"ffi-scan-copy-json-str",
		"ffi-secret-alloc",
		"ffi-skip-json-ws",
		"ffi-span-eq",
		"ffi-state-get",
		"ffi-state-set",
		"ffi-write-i32",
		"ffi-write-i64-dec",
		"ffi-write-leb128",
		"ffi-write-zigzag",
		"ffi-write-zigzag-array",
		"ffi-write-zigzag-from",
		"ffi-null-ptr",
		"ffi-ptr-add",
		"ffi-ptr-null?",
		"ffi-read-bytes",
		"ffi-read-cstr",
		"ffi-read-f32",
		"ffi-read-f64",
		"ffi-read-f64-vec",
		"ffi-read-f64-vec-into!",
		"ffi-read-i64",
		"ffi-read-i64-vec",
		"ffi-read-str",
		"ffi-read-u32-be",
		"ffi-read-u64-be",
		"ffi-read-u8",
		"ffi-write-bytes",
		"ffi-write-f32",
		"ffi-write-f64",
		"ffi-write-f64-vec",
		"ffi-write-i64",
		"ffi-write-i64-vec",
		"ffi-write-u32-be",
		"ffi-write-u64-be",
		"ffi-write-u8",
		"ffi-zeroize!",
		"ffi-aes128-gcm-seal",
		"ffi-aes128-gcm-open",
		"ffi-aes256-gcm-seal",
		"ffi-aes256-gcm-open",
		"ffi-chacha20-poly1305-seal",
		"ffi-chacha20-poly1305-open",
		"ffi-sha256",
		"ffi-hmac-sha256",
		"force",
		"format-program",
		"format-sexp",
		"funcall",
		"functionp",
		"futurep",
		"fx*",
		"fx+",
		"fx-",
		"fx/",
		"fx<",
		"fx<=",
		"fx=",
		"fx>",
		"fx>=",
		"fxand",
		"fxmod",
		"fxmulhi",
		"fxor",
		"fxshl",
		"fxshr",
		"fxxor",
		"get",
		"has",
		"hmac-sha256",
		"i32-vec-add",
		"i32-vec-dot",
		"i32-vec-from-list",
		"i32-vec-jpeg-idct8x8",
		"i32-vec-len",
		"i32-vec-make",
		"i32-vec-ref",
		"i32-vec-set",
		"i32-vec-sum",
		"i32-vec-vp8l-xform",
		"i32-vecp",
		"i64-clz",
		"i64-ctz",
		"i64-popcnt",
		"i64-vec-from-list",
		"i64-vec-jpeg-fdct8x8",
		"i64-vec-len",
		"i64-vec-make",
		"i64-vec-ref",
		"i64-vec-set",
		"i64-vec-sum",
		"i64-vecp",
		"int",
		"integerp",
		"len",
		"length",
		"list",
		"make-map",
		"make-pid",
		"map",
		"map-del",
		"map-fold",
		"map-from-pairs",
		"map-get",
		"map-has",
		"map-keys",
		"map-len",
		"map-merge",
		"map-put",
		"mapp",
		"member",
		"mmap-file",
		"mod",
		"monitor",
		"node-connect",
		"node-listen",
		"not",
		"nth",
		"null",
		"number-to-string",
		"numberp",
		"pairp",
		"parse-lisp",
		"pfold",
		"pidp",
		"pmap",
		"pmap-vec",
		"print",
		"print-err",
		"proc-read-line",
		"proc-spawn",
		"proc-wait",
		"proc-write",
		"put",
		"read-file",
		"read-line",
		"recv",
		"recv-timeout",
		"reverse",
		"secret-slot-from-ffi",
		"self",
		"send",
		"sha256",
		"shm-ring-attach",
		"shm-ring-call",
		"shm-ring-close",
		"slice",
		"slice-eq",
		"slice-len",
		"slice-ref",
		"slice-to-string",
		"slice-to-symbol",
		"slicep",
		"spawn",
		"str",
		"strbuf-clear!",
		"strbuf-len",
		"strbuf-new",
		"strbuf-push-backref!",
		"strbuf-push-byte!",
		"strbuf-push-f32!",
		"strbuf-push-f64!",
		"strbuf-push-i64!",
		"strbuf-push-slice!",
		"strbuf-push-str!",
		"strbuf-push-u16!",
		"strbuf-push-u32!",
		"strbuf-push-u56!",
		"strbuf-push-u64!",
		"strbuf-to-str",
		"strbufp",
		"string-append",
		"string-downcase",
		"string-eq-at",
		"string-find",
		"string-join",
		"string-length",
		"string-ref",
		"string-to-number",
		"string-to-symbol",
		"stringp",
		"sub",
		"substring",
		"sym",
		"symbol-to-string",
		"symbolp",
		"sys-argv",
		"sys-exec",
		"sys-fd-read-bytes",
		"sys-fd-read-exact-ptr",
		"sys-fd-read-ptr",
		"sys-fd-write-bytes",
		"sys-fd-write-ptr",
		"sys-getcwd",
		"sys-lstat",
		"sys-mkdir",
		"sys-readdir",
		"sys-readlink",
		"sys-rename",
		"sys-stat",
		"sys-time-ns",
		"sys-unlink",
		"sys-wall-seconds",
		"u8-vec-byte-op",
		"u8-vec-copy-str",
		"u8-vec-deinterleave",
		"u8-vec-find",
		"u8-vec-from-list",
		"u8-vec-interleave",
		"u8-vec-len",
		"u8-vec-lut256",
		"u8-vec-macc-u8",
		"u8-vec-make",
		"u8-vec-png-unfilter-row",
		"u8-vec-ref",
		"u8-vec-resample-h",
		"u8-vec-resample-v16",
		"u8-vec-swizzle4",
		"u8-vec-vp8-lpf",
		"u8-vec-set",
		"u8-vec-sum",
		"u8-vecp",
		"unix-accept",
		"unix-close",
		"unix-connect",
		"unix-listen",
		"unix-read-line",
		"unix-read-line-bounded",
		"unix-write",
		"unix-write-bounded",
		"uring-batch-pread-u8",
		"uring-batch-pwrite-sync",
		"uring-probe",
		"vec",
		"vec-len",
		"vec-make",
		"vec-ref",
		"vec-set",
		"vecp",
		"write-file",
		"write-stdout",
		"xa-jit-call",
		"xa-jit-sandbox",
		"xa-jit-sandbox-isolated",
		"xa-jit-sandbox-stats",
		"xa-try",
		"xa-write-elf-raw",
		"bytes-aes128-cbc-mac",
		"bytes-aes128-ctr32be",
		"bytes-aes128-ecb-block",
		"bytes-aes128-ecb-decrypt-block",
		"bytes-aes256-ecb-block",
		"bytes-aes256-ecb-decrypt-block",
		"bytes-crc32c",
		"bytes-from-tvec",
		"bytes-to-f32-vec",
		"bytes-to-f64-vec",
		"bytes-to-i32-vec",
		"bytes-to-i64-vec",
		"f16-bits->f32",
		"f32->f16-bits",
		"f32-fma",
		"f64-fma",
		"f32-beam-search",
		"f32-beam-step",
		"f32-vec-dot-at",
		"f32-vec-dot-batch",
		"f32-vec-dot-rows",
		"f32-vec-rng-select",
		"f64-beam-merge",
		"f64-beam-pop",
		"f64-beam-reset",
		"f64-beam-sort",
		"f64-vec-dot-sel",
		"f64-vec-filter-sel",
		"f64-vec-mask-dot",
		"f64-vec-mask-filter",
		"f64-vec-mul-add1",
		"f64-vec-scatter-add",
		"f64-vec-scatter-add2",
		"fd-mmap-read-f32-vec",
		"fd-mmap-read-i32-vec",
		"i32-vec-filter-range",
		"i32-vec-filter-sel",
		"i32-vec-hist",
		"i32-vec-mask-range",
		"i32-vec-pack-cond",
		"i32-vec-argon2-fill-block",
		"i64-vec-count-distinct-sel",
		"i64-vec-ecc",
		"i64-vec-hash-sum",
		"i64-vec-ntt",
		"i64-vec-pqmul",
		"i64-vec-radix-part8",
		"u8-vec-adc-rows",
		"u8-vec-blit-2d",
		"u8-vec-copy",
		"u8-vec-copy-str-2d",
		"u8-vec-fill",
		"u8-vec-eq-range",
		"u8-vec-hamming-rows",
		"u8-vec-set-u16",
		"u8-vec-set-u32",
		"u8-vec-set-u56",
		"secret-slot-aead-seal-into",
		"secret-slot-aead-open-into",
		"secret-slot-quic-1rtt-seal-into",
		"secret-slot-quic-1rtt-open-into",
		"u64",
		"u64->i64",
		"u64-not",
		"u64-bswap",
		"u64+",
		"u64-",
		"u64*",
		"u64-mulhi",
		"u64-div",
		"u64-rem",
		"u64-add-carry",
		"u64-sub-borrow",
		"u64-and",
		"u64-or",
		"u64-xor",
		"u64-shl",
		"u64-shr",
		"u64-sar",
		"u64-rotl",
		"u64-rotr",
		"u64=",
		"u64<",
		"u64<=",
		"u64>",
		"u64>=",
		"u8-vec-u16-at",
		"u8-vec-u32-at",
		"u8-vec-u56-at",
		"i32-vec-jpeg-idct8x8",
		"i32-vec-vp8l-xform",
		"i64-vec-jpeg-fdct8x8",
		"u8-vec-png-unfilter-row",
		"u8-vec-vp8-lpf",
		"ext-bytes-f32-dot-at",
		"ext-bytes-f32-dot-batch",
		"ext-bytes-f32-l2-at",
		"uring-close",
		"uring-open",
		"uring-ring-pread-u8",
		"uring-ring-pwrite-sync",
		"vec-append",
		"vec-drop",
		"vec-push",
		"vec-sub",
		"vec-tail",
		"vec-take",
	}
}

// Build a string lookup set from a list of names.
func xavAirBuildStrSet(xs XaiStrList, m XaiStrSet) XaiStrSet {
	if (xs == nil) {
		return m
	} else {
		return xavAirBuildStrSet(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix.
func xavAirBiAliasP(cn string) bool {
	return ((alLen(cn) >= 7) && alEqual(alSub(cn, 0, 7), "__xa_b_"))
}

// Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol).
func xavAirVarOpndP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// Recognize canonical lane-typed vectors, excluding malformed vector type forms.
// local
func xavAirVecTyP(ty any) bool {
	return (stringp(ty) && alTruthy(xavStrStartsWithP(ty, "vec:")))
}

// Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors.
func xavAirValidTyP(ty any) bool {
	return (stringp(ty) &&
		(alEqual(ty, "val") ||
			alEqual(ty, "ptr") ||
			alEqual(ty, "i64") ||
			alEqual(ty, "i32") ||
			alEqual(ty, "i16") ||
			alEqual(ty, "i8") ||
			alEqual(ty, "b1") ||
			alEqual(ty, "f64") ||
			alEqual(ty, "f32") ||
			alTruthy(xavAirVecTyP(ty))))
}

// Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p).
func xavAirRawIntTyP(ty any) bool {
	return (alEqual(ty, "i64") || alEqual(ty, "i32") || alEqual(ty, "i16") || alEqual(ty, "i8"))
}

// Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns.
func xavAirBitcastBytes(ty any) int64 {
	if (alEqual(ty, "i64") || alEqual(ty, "f64")) {
		return 8
	} else if (alEqual(ty, "i32") || alEqual(ty, "f32")) {
		return 4
	} else if alEqual(ty, "i16") {
		return 2
	} else if alEqual(ty, "i8") {
		return 1
	} else {
		return -1
	}
}

// Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
// integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
// "b1-or-raw-int" or "i64-or-i8".
func xavAirTyInP(ty any, cls string) bool {
	if (!stringp(ty)) {
		return nil
	} else if alEqual(cls, "vec") {
		return xavAirVecTyP(ty)
	} else if alEqual(cls, "raw-int") {
		return xavAirRawIntTyP(ty)
	} else if alEqual(cls, "float") {
		return (alEqual(ty, "f64") || alEqual(ty, "f32"))
	} else if alEqual(cls, "scalar") {
		return (alTruthy(xavAirRawIntTyP(ty)) || alEqual(ty, "f64") || alEqual(ty, "f32"))
	} else if alEqual(cls, "mem-base") {
		return (alEqual(ty, "val") || alEqual(ty, "ptr"))
	} else if alEqual(cls, "int-or-ptr") {
		return (alTruthy(xavAirRawIntTyP(ty)) || alEqual(ty, "ptr"))
	} else if alEqual(cls, "i64-or-ptr") {
		return (alEqual(ty, "i64") || alEqual(ty, "ptr"))
	} else if alEqual(cls, "val-or-i64") {
		return (alEqual(ty, "val") || alEqual(ty, "i64"))
	} else if alEqual(cls, "val-or-raw-int") {
		return (alEqual(ty, "val") || alTruthy(xavAirRawIntTyP(ty)))
	} else if alEqual(cls, "b1-or-raw-int") {
		return (alEqual(ty, "b1") || alTruthy(xavAirRawIntTyP(ty)))
	} else if alEqual(cls, "i64-or-i8") {
		return (alEqual(ty, "i64") || alEqual(ty, "i8"))
	} else {
		return alEqual(ty, cls)
	}
}

// Printable name of a possibly missing type.
func xavAirTyName(ty any) string {
	if stringp(ty) {
		return ty
	} else {
		return "none"
	}
}

// Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
// val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
func xavAirOpndTy(x any, valTy XaiStrStrMap) *string {
	if alTruthy(xavAirVarOpndP(x)) {
		return alNarrow[*string](alMapGetOr(valTy, alStr(x), nil))
	} else if ((x == nil) || alEq(x, true) || stringp(x)) {
		return "val"
	} else if f64p(x) {
		return "f64"
	} else if numberp(x) {
		return "i64"
	} else if pairp(x) {
		h := xavAirId(alHead(x))
		if alEqual(h, "i") {
			return "i64"
		} else if alEqual(h, "f") {
			return "f64"
		} else if (alEqual(h, "sym") || alEqual(h, "str") || alEqual(h, "data")) {
			return "val"
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
// missing operand is never mistaken for the nil literal, which is a val.
func xavAirNthOpnd(xs any, i int64) any {
	if (!pairp(xs)) {
		return []any{}
	} else if (i <= 0) {
		return alHead(xs)
	} else {
		return xavAirNthOpnd(alTail(xs), alWrap((i - 1)))
	}
}

// Error unless operand `x` (described by `what`) has a type in class `cls`.
func xavAirOpndInErr(x any, cls string, valTy XaiStrStrMap, what string) *string {
	ty := xavAirOpndTy(x, valTy)
	if alTruthy(xavAirTyInP(ty, cls)) {
		return nil
	} else {
		return alCat(what, " must be ", cls, " (got ", xavAirTyName(ty), ")")
	}
}

// Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil.
func xavAirOpndsInErr(xs any, cls string, valTy XaiStrStrMap, op string, i int64) *string {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xavAirTyInP(xavAirOpndTy(alHead(xs), valTy), cls)) {
		return xavAirOpndsInErr(alTail(xs), cls, valTy, op, alWrap((i + 1)))
	} else {
		return xavAirOpndInErr(alHead(xs), cls, valTy, alCat(op, " operand ", alStr(i)))
	}
}

// Error unless the instruction has exactly one destination and its type is in class `cls`.
func xavAirDst1Err(dsts XaiStrPairList, cls string, op string) *string {
	if (pairp(dsts) && (alTail(dsts) == nil) && alTruthy(xavAirTyInP(alTail(alHead(dsts)), cls))) {
		return nil
	} else {
		return alCat(op, " must produce exactly 1 ", cls, " destination")
	}
}

// Error for the first destination whose declared type is outside class `cls`, or nil.
func xavAirDstsInErr(dsts XaiStrPairList, cls string, op string) *string {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xavAirTyInP(alTail(alHead(dsts)), cls)) {
		return xavAirDstsInErr(alTail(dsts), cls, op)
	} else {
		return alCat(op, " destination '", alHead(alHead(dsts)), "' must be ", cls, " (got ", alTail(alHead(dsts)), ")")
	}
}

// Error unless the instruction has no destinations.
func xavAirNoDstErr(dsts XaiStrPairList, op string) *string {
	if (dsts == nil) {
		return nil
	} else {
		return alCat(op, " cannot have destinations")
	}
}

// Error for the first destination whose declared type is not a valid AIR type, or nil.
func xavAirDstsValidErr(dsts XaiStrPairList, op string) *string {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xavAirValidTyP(alTail(alHead(dsts)))) {
		return xavAirDstsValidErr(alTail(dsts), op)
	} else {
		return alCat(op, " destination '", alHead(alHead(dsts)), "' has invalid AIR type ", alTail(alHead(dsts)))
	}
}

// Tests whether any parsed `(name . type)` destination has type `ptr`.
func xavAirHasPtrDstP(dsts XaiStrPairList) bool {
	if (dsts == nil) {
		return nil
	} else if alEqual(alTail(alHead(dsts)), "ptr") {
		return true
	} else {
		return xavAirHasPtrDstP(alTail(dsts))
	}
}

// The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none.
func xavAirLeadTy(args any) *string {
	if (pairp(args) &&
		pairp(alHead(args)) &&
		alEqual(xavAirId(alHead(alHead(args))), "type") &&
		pairp(alTail(alHead(args)))) {
		return xavAirTypeStr(nth(1, alHead(args)))
	} else {
		panic("non-exhaustive")
	}
}

// The operands that follow an optional leading (type T).
func xavAirAfterTy(args any) any {
	if (xavAirLeadTy(args) == nil) {
		return args
	} else {
		return alTail(args)
	}
}

// Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check).
func xavAirKindOpndP(x any) bool {
	return (pairp(x) && alEqual(xavAirId(alHead(x)), "kind"))
}

// Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable.
func xavAirStructKind(x any, valTy XaiStrStrMap) *string {
	if (alTruthy(xavAirKindOpndP(x)) && pairp(alTail(x))) {
		return xavAirId(nth(1, x))
	} else if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))) && (!(alHas(valTy, alStr(x))))) {
		k := alStr(x)
		if (alEqual(k, "raw-i64-struct") ||
			alEqual(k, "raw-f64-struct") ||
			alEqual(k, "vec") ||
			alEqual(k, "struct")) {
			return k
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Tests whether an operand is a (sym S) immediate.
func xavAirSymOpndP(x any) bool {
	return (pairp(x) && alEqual(xavAirId(alHead(x)), "sym") && pairp(alTail(x)))
}

// Tests whether an operand is an integer (i N) immediate.
func xavAirIntImmP(x any) bool {
	return (pairp(x) &&
		alEqual(xavAirId(alHead(x)), "i") &&
		pairp(alTail(x)) &&
		numberp(nth(1, x)) &&
		(!(f64p(nth(1, x)))))
}

// Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v.").
func xavAirOpFamilyP(op string, pfx string) bool {
	return ((alLen(op) >= 2) && alEqual(alSub(op, 0, 2), pfx))
}

// Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p).
func xavAirType0OpP(op string) bool {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "v.load") ||
		alEqual(op, "v.store"))
}

// Load ops whose first operand after the (type T) is the memory base.
func xavAirMemLoadOpP(op string) bool {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "v.load"))
}

// Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`.
func xavAirMemBaseOpP(op string) bool {
	return (alTruthy(xavAirMemLoadOpP(op)) ||
		alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xadd") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "v.store"))
}

// Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered).
func xavAirRawIntOpP(op string) bool {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem") ||
		alEqual(op, "l.mulh") ||
		alEqual(op, "l.umulh") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.popcnt") ||
		alEqual(op, "l.clz") ||
		alEqual(op, "l.ctz") ||
		alEqual(op, "l.bswap") ||
		alEqual(op, "l.rotr32"))
}

// Overflow and carry ops producing (i64 b1) from i64 operands.
func xavAirOvfOpP(op string) bool {
	return (alEqual(op, "l.add.ovf") ||
		alEqual(op, "l.sub.ovf") ||
		alEqual(op, "l.mul.ovf") ||
		alEqual(op, "l.add.c") ||
		alEqual(op, "l.sub.c"))
}

// Integer and pointer comparisons producing a b1.
func xavAirIntCmpOpP(op string) bool {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// AIR-H predicates producing a b1 from val operands.
func xavAirHPredOpP(op string) bool {
	return (alEqual(op, "h.is") ||
		alEqual(op, "h.null?") ||
		alEqual(op, "h.fx.eq") ||
		alEqual(op, "h.fx.lt") ||
		alEqual(op, "h.fx.le") ||
		alEqual(op, "h.fx.gt") ||
		alEqual(op, "h.fx.ge") ||
		alEqual(op, "h.num.eq") ||
		alEqual(op, "h.lt") ||
		alEqual(op, "h.le") ||
		alEqual(op, "h.gt") ||
		alEqual(op, "h.ge") ||
		alEqual(op, "h.eq") ||
		alEqual(op, "h.ne") ||
		alEqual(op, "h.equal"))
}

// AIR-H value ops producing one val from val operands.
func xavAirHValOpP(op string) bool {
	return (alEqual(op, "h.check") ||
		alEqual(op, "h.add") ||
		alEqual(op, "h.sub") ||
		alEqual(op, "h.mul") ||
		alEqual(op, "h.div") ||
		alEqual(op, "h.mod") ||
		alEqual(op, "h.fx.add") ||
		alEqual(op, "h.fx.sub") ||
		alEqual(op, "h.fx.mul") ||
		alEqual(op, "h.fx.div") ||
		alEqual(op, "h.fx.mod") ||
		alEqual(op, "h.fx.and") ||
		alEqual(op, "h.fx.or") ||
		alEqual(op, "h.fx.xor") ||
		alEqual(op, "h.fx.shl") ||
		alEqual(op, "h.fx.shr") ||
		alEqual(op, "h.cons") ||
		alEqual(op, "h.car") ||
		alEqual(op, "h.cdr") ||
		alEqual(op, "h.vec.new") ||
		alEqual(op, "h.vec.len") ||
		alEqual(op, "h.str.len") ||
		alEqual(op, "h.str.cat") ||
		alEqual(op, "h.map.get") ||
		alEqual(op, "h.map.put") ||
		alEqual(op, "h.map.put.reuse") ||
		alEqual(op, "h.rev.reuse"))
}

// Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
// the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
func xavAirHasPtrTypeArgP(args any) bool {
	if (!pairp(args)) {
		return nil
	} else if (pairp(alHead(args)) &&
		alEqual(xavAirId(alHead(alHead(args))), "type") &&
		pairp(alTail(alHead(args))) &&
		alEqual(xavAirTypeStr(nth(1, alHead(args))), "ptr")) {
		return true
	} else {
		return xavAirHasPtrTypeArgP(alTail(args))
	}
}

// Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
// ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
// stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
func xavAirMemValueErr(dsts XaiStrPairList, op string, mty string, rem any, valTy XaiStrStrMap) *string {
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	if alTruthy(xavAirMemLoadOpP(op)) {
		if (!(pairp(dsts) && (alTail(dsts) == nil))) {
			return alCat(op, " requires exactly 1 destination")
		} else if (alEqual(op, "v.load") && (!alTruthy(xavAirVecTyP(d0)))) {
			return "v.load must produce a vec destination"
		} else if (!(alEqual(d0, mty))) {
			return alCat(op, " destination type ", xavAirTyName(d0), " mismatches (type ", mty, ")")
		} else {
			return nil
		}
	} else if (alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc")) {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(rem, 2), mty, valTy, alCat(op, " stored value"))
			},
		)
	} else if alEqual(op, "l.storex") {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return xavAirOpndInErr(
					xavAirNthOpnd(rem, alWrap((xavListLen(rem) - 1))),
					mty,
					valTy,
					"l.storex stored value",
				)
			},
		)
	} else if alEqual(op, "l.store.wb") {
		if (!(dsts == nil)) {
			return "l.store.wb cannot have destinations"
		} else if (!(alEqual(mty, "none") || alEqual(mty, "val"))) {
			return "l.store.wb (type T) must be val"
		} else if (!(xavListLen(rem) == 3)) {
			return "l.store.wb expects base, offset and value operands"
		} else {
			return xavAirOpndInErr(xavAirNthOpnd(rem, 2), "val", valTy, "l.store.wb value")
		}
	} else if alEqual(op, "v.store") {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return alOr(
					func() any { if alTruthy(xavAirVecTyP(mty)) { return nil }; return "v.store (type T) must be a vector type" }(),
					func() any {
						return xavAirOpndInErr(xavAirNthOpnd(rem, 2), "vec", valTy, "v.store value")
					},
				)
			},
		)
	} else if alEqual(op, "l.cas") {
		if (!((xavListLen(dsts) == 1) || (xavListLen(dsts) == 2))) {
			return "l.cas must have 1 or 2 destinations"
		} else if (!(alEqual(d0, mty))) {
			return "l.cas old-value destination must match its (type T)"
		} else if (pairp(alTail(dsts)) && (!(alTruthy(xavAirTyInP(alTail(nth(1, dsts)), "b1-or-raw-int"))))) {
			return "l.cas success destination must be b1 or a raw integer"
		} else {
			return alOr(
				xavAirOpndInErr(xavAirNthOpnd(rem, 2), mty, valTy, "l.cas expected value"),
				func() any {
					return xavAirOpndInErr(xavAirNthOpnd(rem, 3), mty, valTy, "l.cas new value")
				},
			)
		}
	} else if (alEqual(op, "l.xchg") || alEqual(op, "l.xadd")) {
		if (pairp(dsts) && (alTail(dsts) == nil) && alEqual(d0, mty)) {
			return xavAirOpndInErr(xavAirNthOpnd(rem, 2), mty, valTy, alCat(op, " value"))
		} else {
			return alCat(op, " must produce exactly 1 destination of its (type T)")
		}
	} else {
		return nil
	}
}

// True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base.
// local
func xavAirMemWriteOpP(op string) bool {
	return (alEqual(op, "l.store") ||
		alEqual(op, "l.store.vol") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "v.store") ||
		alEqual(op, "l.cas") ||
		alEqual(op, "l.xchg") ||
		alEqual(op, "l.xadd"))
}

// True when `x` is a static `(data ...)` operand.
// local
func xavAirDataOpndP(x any) bool {
	return (pairp(x) && alEqual(xavAirId(alHead(x)), "data"))
}

// Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64.
// local
func xavAirIdxTailErr(op string, rem any, valTy XaiStrStrMap) *string {
	stP := alEqual(op, "l.storex")
	nrem := xavListLen(rem)
	scErr := func() any { if (nrem >= func() any { if alTruthy(stP) { return 4 }; return 3 }()) { return xavAirOpndInErr(xavAirNthOpnd(rem, 2), "i64", valTy, alCat(op, " scale")) }; return nil }()
	return alOr(
		scErr,
		func() any {
			return func() any { if (nrem >= func() any { if alTruthy(stP) { return 5 }; return 4 }()) { return xavAirOpndInErr(xavAirNthOpnd(rem, 3), "i64", valTy, alCat(op, " offset")) }; return nil }()
		},
	)
}

// Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
// ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
// (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
func xavAirMemTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	mty := xavAirLeadTy(args)
	rem := xavAirAfterTy(args)
	baseOp := xavAirNthOpnd(rem, 0)
	if (alTruthy(xavAirType0OpP(op)) && (mty == nil)) {
		return alCat(op, " requires a leading (type T) operand")
	} else if ((!(mty == nil)) && (!alTruthy(xavAirValidTyP(mty)))) {
		return alCat(op, " has an invalid (type ", mty, ")")
	} else if (alTruthy(xavAirMemWriteOpP(op)) && alTruthy(xavAirDataOpndP(baseOp))) {
		return alCat(op, " illegal on immutable static data base")
	} else {
		return alOr(
			xavAirOpndInErr(baseOp, "mem-base", valTy, alCat(op, " memory base")),
			func() any {
				return alOr(
					xavAirOpndInErr(
						xavAirNthOpnd(rem, 1),
						"i64",
						valTy,
						alCat(op, func() any { if (alEqual(op, "l.loadx") || alEqual(op, "l.storex")) { return " index" }; return " offset" }()),
					),
					func() any {
						return alOr(
							func() any { if (alEqual(op, "l.loadx") || alEqual(op, "l.storex")) { return xavAirIdxTailErr(op, rem, valTy) }; return nil }(),
							func() any {
								return xavAirMemValueErr(dsts, op, xavAirTyName(mty), rem, valTy)
							},
						)
					},
				)
			},
		)
	}
}

// The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name).
func xavAirTcSlotName(x any) *string {
	if stringp(x) {
		return x
	} else if (pairp(x) &&
		pairp(alTail(x)) &&
		(alEqual(xavAirId(alHead(x)), "sym") ||
			alEqual(xavAirId(alHead(x)), "str") ||
			alEqual(xavAirId(alHead(x)), "kind"))) {
		v := nth(1, x)
		if symbolp(v) {
			return alStr(v)
		} else if stringp(v) {
			return v
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
// index needs a privileged module) within an array slot of `qwords` words.
func xavAirTcIdxErr(x any, op string, sname string, qwords int64, valTy XaiStrStrMap) *string {
	if (!(alEqual(xavAirOpndTy(x, valTy), "i64"))) {
		return alCat(op, " index must have type i64")
	} else if (qwords == 1) {
		return alCat(op, " indexed form not allowed on scalar slot ", sname)
	} else if (!alTruthy(xavAirIntImmP(x))) {
		return alCat(op, " dynamic TC index requires privileged module")
	} else if ((nth(1, x) < 0) || (nth(1, x) >= qwords)) {
		return alCat(op, " index out of bounds for TC slot ", sname, ": ", alStr(nth(1, x)))
	} else {
		return nil
	}
}

// Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot.
func xavAirTcStoreValErr(vx any, mty *string, scannedP bool, sname string, valTy XaiStrStrMap) *string {
	vty := xavAirOpndTy(vx, valTy)
	if ((vty == nil) || ((!(mty == nil)) && (!(alEqual(vty, mty))))) {
		return "l.tc.store value type mismatches (type T)"
	} else if alEqual(vty, "ptr") {
		return "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)"
	} else if (alTruthy(scannedP) && (!(alEqual(vty, "val")))) {
		return alCat("Cannot store non-val type ", vty, " into GC-scanned TC slot ", sname)
	} else {
		return nil
	}
}

// TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
// into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
// indices on array slots only, and never a raw ptr in or out of the TC block.
func xavAirTcTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	mty := xavAirLeadTy(args)
	rem := xavAirAfterTy(args)
	nrem := xavListLen(rem)
	sname := xavAirTyName(xavAirTcSlotName(xavAirNthOpnd(rem, 0)))
	row := xavAirTcSlotRow(sname, xavAirTcSlotRows())
	loadP := alEqual(op, "l.tc.load")
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	if ((!(mty == nil)) && (!alTruthy(xavAirValidTyP(mty)))) {
		return alCat(op, " has an invalid (type ", mty, ")")
	} else if (row == nil) {
		return alCat("Unknown or invalid TC slot in ", op)
	} else if ((!(alTruthy(nth(3, row)))) &&
		(!(alTruthy(loadP) &&
			alEqual(sname, "sandbox") &&
			(nrem == 1) &&
			pairp(dsts) &&
			(alTail(dsts) == nil) &&
			alEqual(d0, "i64")))) {
		return alCat(op, " on privileged TC slot requires privileged module: ", sname)
	} else if alTruthy(loadP) {
		if (!(pairp(dsts) && (alTail(dsts) == nil))) {
			return "l.tc.load must have 1 destination"
		} else if ((!(mty == nil)) && (!(alEqual(d0, mty)))) {
			return "l.tc.load destination type mismatches (type T)"
		} else if alEqual(d0, "ptr") {
			return "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)"
		} else if (alTruthy(nth(1, row)) && (!(alEqual(d0, "val")))) {
			return alCat("GC-scanned TC slot ", sname, " requires a val destination")
		} else if (nrem == 1) {
			return nil
		} else if (nrem == 2) {
			return xavAirTcIdxErr(nth(1, rem), op, sname, nth(2, row), valTy)
		} else {
			return "Malformed l.tc.load operands"
		}
	} else if (!(dsts == nil)) {
		return "l.tc.store cannot have destinations"
	} else if (nrem == 2) {
		return xavAirTcStoreValErr(nth(1, rem), mty, nth(1, row), sname, valTy)
	} else if (nrem == 3) {
		return alOr(
			xavAirTcIdxErr(nth(1, rem), op, sname, nth(2, row), valTy),
			func() any {
				return xavAirTcStoreValErr(nth(2, rem), mty, nth(1, row), sname, valTy)
			},
		)
	} else {
		return "Malformed l.tc.store operands"
	}
}

// Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
// widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
// equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
func xavAirConvTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	mty := xavAirLeadTy(args)
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	sty := xavAirOpndTy(xavAirNthOpnd(xavAirAfterTy(args), 0), valTy)
	if (!(pairp(dsts) && (alTail(dsts) == nil))) {
		return alCat(op, " requires exactly 1 destination")
	} else if ((!(mty == nil)) && (!(alEqual(d0, mty)))) {
		return alCat(op, " destination type mismatches (type ", mty, ")")
	} else if alEqual(op, "l.bitcast") {
		if ((xavAirBitcastBytes(d0) > 0) && (xavAirBitcastBytes(d0) == xavAirBitcastBytes(sty))) {
			return nil
		} else {
			return alCat("Illegal l.bitcast between ", xavAirTyName(sty), " and ", xavAirTyName(d0))
		}
	} else if (!alTruthy(xavAirRawIntTyP(d0))) {
		return alCat(op, " must produce exactly 1 raw-int destination")
	} else if (alTruthy(xavAirRawIntTyP(sty)) || (alEqual(op, "l.zext") && alEqual(sty, "b1"))) {
		return nil
	} else {
		return alCat(op, " invalid source type ", xavAirTyName(sty))
	}
}

// Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
// destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
func xavAirLMiscTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	a0 := xavAirNthOpnd(args, 0)
	a1 := xavAirNthOpnd(args, 1)
	a2 := xavAirNthOpnd(args, 2)
	if alEqual(op, "l.select") {
		if (!(pairp(dsts) && (alTail(dsts) == nil))) {
			return "l.select requires exactly 1 destination"
		} else if (!(alEqual(xavAirOpndTy(a0, valTy), "b1"))) {
			return "l.select condition must be b1"
		} else if (alEqual(xavAirOpndTy(a1, valTy), d0) && alEqual(xavAirOpndTy(a2, valTy), d0)) {
			return nil
		} else {
			return "l.select arm types must match its destination type"
		}
	} else if alEqual(op, "l.fcmp") {
		hasP := xavAirSymOpndP(a0)
		rem := func() any { if alTruthy(hasP) { return alTail(args) }; return args }()
		p0 := func() any { if alTruthy(hasP) { return stringDowncase(alStr(nth(1, a0))) }; return "eq" }()
		pok := (alEqual(p0, "eq") ||
			alEqual(p0, "ne") ||
			alEqual(p0, "lt") ||
			alEqual(p0, "le") ||
			alEqual(p0, "gt") ||
			alEqual(p0, "ge") ||
			alEqual(p0, "oeq") ||
			alEqual(p0, "one") ||
			alEqual(p0, "olt") ||
			alEqual(p0, "ole") ||
			alEqual(p0, "ogt") ||
			alEqual(p0, "oge") ||
			alEqual(p0, "ueq") ||
			alEqual(p0, "une") ||
			alEqual(p0, "ult") ||
			alEqual(p0, "ule") ||
			alEqual(p0, "ugt") ||
			alEqual(p0, "uge") ||
			alEqual(p0, "ord") ||
			alEqual(p0, "uno") ||
			alEqual(p0, "==") ||
			alEqual(p0, "!=") ||
			alEqual(p0, "<") ||
			alEqual(p0, "<=") ||
			alEqual(p0, ">") ||
			alEqual(p0, ">="))
		t0 := xavAirOpndTy(xavAirNthOpnd(rem, 0), valTy)
		t1 := xavAirOpndTy(xavAirNthOpnd(rem, 1), valTy)
		return alOr(
			func() any { if alTruthy(pok) { return nil }; return alCat("l.fcmp unknown predicate: ", p0) }(),
			func() any {
				return alOr(
					xavAirDst1Err(dsts, "b1", op),
					func() any {
						return func() any { if (alTruthy(xavAirTyInP(t0, "float")) && alEqual(t0, t1)) { return nil }; return "l.fcmp expects matching float operands" }()
					},
				)
			},
		)
	} else if (alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.fma") ||
		alEqual(op, "l.fmsub")) {
		return alOr(
			xavAirDst1Err(dsts, "float", op),
			func() any {
				return xavAirOpndsInErr(args, d0, valTy, op, 0)
			},
		)
	} else if (alEqual(op, "l.fmin") ||
		alEqual(op, "l.fmax") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc")) {
		return alOr(
			xavAirDst1Err(dsts, "f64", op),
			func() any {
				return xavAirOpndsInErr(args, "f64", valTy, op, 0)
			},
		)
	} else if alEqual(op, "l.cvt.i64.f64") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return xavAirOpndsInErr(args, "f64", valTy, op, 0)
			},
		)
	} else if alEqual(op, "l.cvt.f64.i64") {
		return alOr(
			xavAirDst1Err(dsts, "f64", op),
			func() any {
				return xavAirOpndsInErr(args, "i64", valTy, op, 0)
			},
		)
	} else if alEqual(op, "l.cvt.f32.f64") {
		return alOr(
			xavAirDst1Err(dsts, "f32", op),
			func() any {
				return xavAirOpndsInErr(args, "f64", valTy, op, 0)
			},
		)
	} else if alEqual(op, "l.cvt.f64.f32") {
		return alOr(
			xavAirDst1Err(dsts, "f64", op),
			func() any {
				return xavAirOpndsInErr(args, "f32", valTy, op, 0)
			},
		)
	} else if alEqual(op, "l.val.bits") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return xavAirOpndInErr(a0, "val", valTy, "l.val.bits operand")
			},
		)
	} else if alEqual(op, "l.fix.word") {
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return xavAirOpndInErr(a0, "i64", valTy, "l.fix.word operand")
			},
		)
	} else if alEqual(op, "l.addr") {
		return alOr(
			xavAirDst1Err(dsts, "ptr", op),
			func() any {
				return xavAirOpndInErr(a0, "val", valTy, "l.addr operand")
			},
		)
	} else if alEqual(op, "l.i64.to.ptr") {
		return alOr(
			xavAirDst1Err(dsts, "ptr", op),
			func() any {
				return xavAirOpndInErr(a0, "i64", valTy, "l.i64.to.ptr operand")
			},
		)
	} else if alEqual(op, "l.ptr.to.i64") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return xavAirOpndInErr(a0, "ptr", valTy, "l.ptr.to.i64 operand")
			},
		)
	} else if alEqual(op, "l.ptr.add") {
		return alOr(
			xavAirDst1Err(dsts, "ptr", op),
			func() any {
				return alOr(
					xavAirOpndInErr(a0, "ptr", valTy, "l.ptr.add base"),
					func() any {
						return xavAirOpndInErr(a1, "i64", valTy, "l.ptr.add offset")
					},
				)
			},
		)
	} else if alEqual(op, "l.alloca") {
		return alOr(
			xavAirDst1Err(dsts, "ptr", op),
			func() any {
				return func() any { if (alTruthy(xavAirIntImmP(a0)) && (nth(1, a0) >= 1) && (nth(1, a0) <= 65536)) { return nil }; return "l.alloca size must be (i N) in 1..65536" }()
			},
		)
	} else if alEqual(op, "l.sym.addr") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return func() any { if alTruthy(xavAirSymOpndP(a0)) { return nil }; return "l.sym.addr expects a (sym NAME)" }()
			},
		)
	} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
		return alOr(
			xavAirDst1Err(dsts, "ptr", op),
			func() any {
				return alOr(
					xavAirOpndInErr(a0, "i64", valTy, alCat(op, " size")),
					func() any {
						return alOr(
							xavAirOpndInErr(a1, "i64", valTy, alCat(op, " header")),
							func() any {
								return func() any {
									if (alEqual(op, "l.alloc.fill") &&
										(!(alTruthy(xavAirTyInP(xavAirOpndTy(a2, valTy), "scalar")) ||
											alEqual(xavAirOpndTy(a2, valTy), "val") ||
											alEqual(xavAirOpndTy(a2, valTy), "b1")))) {
										return "l.alloc.fill fill operand must be a non-ptr scalar or val"
									} else {
										return nil
									}
								}()
							},
						)
					},
				)
			},
		)
	} else if alEqual(op, "l.tag") {
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return alOr(
					xavAirOpndInErr(a0, "ptr", valTy, "l.tag operand"),
					func() any {
						return func() any { if (alTruthy(xavAirIntImmP(a1)) && (nth(1, a1) >= 1) && (nth(1, a1) <= 6)) { return nil }; return "l.tag tag must be an (i N) in 1..6" }()
					},
				)
			},
		)
	} else if alEqual(op, "l.clo.self") {
		return xavAirDst1Err(dsts, "val", op)
	} else if alEqual(op, "l.cycles") {
		return xavAirDst1Err(dsts, "i64", op)
	} else if alEqual(op, "l.cpu.has") {
		return alOr(
			xavAirDst1Err(dsts, "b1-or-raw-int", op),
			func() any {
				return func() any { if alTruthy(xavAirSymOpndP(a0)) { return nil }; return "l.cpu.has expects a (sym FEATURE)" }()
			},
		)
	} else if alEqual(op, "l.sys") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return alOr(
					func() any { if alTruthy(xavAirSymOpndP(a0)) { return nil }; return "l.sys operand 0 must be a (sym SYSCALL)" }(),
					func() any {
						return xavAirOpndsInErr(alTail(args), "i64-or-ptr", valTy, op, 1)
					},
				)
			},
		)
	} else if alEqual(op, "l.memcpy") {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return alOr(
					xavAirOpndInErr(a0, "ptr", valTy, "l.memcpy destination"),
					func() any {
						return alOr(
							xavAirOpndInErr(a1, "ptr", valTy, "l.memcpy source"),
							func() any {
								return xavAirOpndInErr(a2, "i64", valTy, "l.memcpy size")
							},
						)
					},
				)
			},
		)
	} else if alEqual(op, "l.memset") {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return alOr(
					xavAirOpndInErr(a0, "ptr", valTy, "l.memset destination"),
					func() any {
						return alOr(
							xavAirOpndInErr(a1, "i64-or-i8", valTy, "l.memset byte"),
							func() any {
								return xavAirOpndInErr(a2, "i64", valTy, "l.memset size")
							},
						)
					},
				)
			},
		)
	} else if (alEqual(op, "l.fence") || alEqual(op, "l.spin-hint")) {
		return xavAirNoDstErr(dsts, op)
	} else {
		return nil
	}
}

// Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
// on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
// rules.
func xavAirLTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	if alTruthy(xavAirRawIntOpP(op)) {
		return alOr(
			xavAirDst1Err(dsts, "raw-int", op),
			func() any {
				return xavAirOpndsInErr(args, "raw-int", valTy, op, 0)
			},
		)
	} else if alTruthy(xavAirOvfOpP(op)) {
		if (pairp(dsts) &&
			pairp(alTail(dsts)) &&
			(alTail(alTail(dsts)) == nil) &&
			alEqual(alTail(alHead(dsts)), "i64") &&
			alEqual(alTail(nth(1, dsts)), "b1")) {
			return xavAirOpndsInErr(args, "i64", valTy, op, 0)
		} else {
			return alCat(op, " must have destinations (i64 b1)")
		}
	} else if alTruthy(xavAirIntCmpOpP(op)) {
		return alOr(
			xavAirDst1Err(dsts, "b1", op),
			func() any {
				return xavAirOpndsInErr(args, "int-or-ptr", valTy, op, 0)
			},
		)
	} else if (alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.bitcast")) {
		return xavAirConvTypingErr(dsts, op, args, valTy)
	} else {
		return xavAirLMiscTypingErr(dsts, op, args, valTy)
	}
}

// Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
// predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
// through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
// catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
func xavAirHTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	if alEqual(op, "h.refine") {
		if (pairp(dsts) &&
			(alTail(dsts) == nil) &&
			stringp(d0) &&
			alEqual(d0, xavAirOpndTy(xavAirNthOpnd(args, 0), valTy))) {
			return nil
		} else {
			return "h.refine destination type must match its input type"
		}
	} else if alEqual(op, "h.f64.unbox") {
		return alOr(
			xavAirDst1Err(dsts, "f64", op),
			func() any {
				return xavAirOpndsInErr(args, "val", valTy, op, 0)
			},
		)
	} else if alEqual(op, "h.f64.box") {
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return xavAirOpndsInErr(args, "f64", valTy, op, 0)
			},
		)
	} else if alTruthy(xavAirHPredOpP(op)) {
		return alOr(
			xavAirDst1Err(dsts, "b1", op),
			func() any {
				return xavAirOpndsInErr(
					func() any { if (alEqual(op, "h.is") && alTruthy(xavAirKindOpndP(alHead(args)))) { return alTail(args) }; return args }(),
					"val",
					valTy,
					op,
					0,
				)
			},
		)
	} else if alEqual(op, "h.const") {
		return xavAirDst1Err(dsts, "val", op)
	} else if alTruthy(xavAirHValOpP(op)) {
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return xavAirOpndsInErr(
					func() any { if (alEqual(op, "h.check") && alTruthy(xavAirKindOpndP(alHead(args)))) { return alTail(args) }; return args }(),
					"val",
					valTy,
					op,
					0,
				)
			},
		)
	} else if (alEqual(op, "h.vec.ref") ||
		alEqual(op, "h.vec.set") ||
		alEqual(op, "h.vec.set.reuse") ||
		alEqual(op, "h.str.byte")) {
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return alOr(
					xavAirOpndInErr(xavAirNthOpnd(args, 0), "val", valTy, alCat(op, " operand 0")),
					func() any {
						return alOr(
							xavAirOpndInErr(xavAirNthOpnd(args, 1), "val-or-i64", valTy, alCat(op, " index")),
							func() any {
								return func() any { if (alEqual(op, "h.vec.set") || alEqual(op, "h.vec.set.reuse")) { return xavAirOpndInErr(xavAirNthOpnd(args, 2), "val", valTy, alCat(op, " element")) }; return nil }()
							},
						)
					},
				)
			},
		)
	} else if alEqual(op, "h.arena.exit") {
		if (xavListLen(dsts) == xavListLen(args)) {
			return alOr(
				xavAirDstsInErr(dsts, "val", op),
				func() any {
					return xavAirOpndsInErr(args, "val", valTy, op, 0)
				},
			)
		} else {
			return "h.arena.exit destination count must equal its operand count"
		}
	} else if alEqual(op, "h.clo.new") {
		return xavAirDst1Err(dsts, "val", op)
	} else if alEqual(op, "h.struct.new") {
		k := func() any { if pairp(args) { return xavAirStructKind(alHead(args), valTy) }; return nil }()
		rem := func() any { if (k == nil) { return args }; return alTail(args) }()
		fcls := func() any {
			if alEqual(k, "raw-i64-struct") {
				return "i64"
			} else if alEqual(k, "raw-f64-struct") {
				return "f64"
			} else {
				return "val"
			}
		}()
		return alOr(
			xavAirDst1Err(dsts, "val", op),
			func() any {
				return xavAirOpndsInErr(rem, fcls, valTy, op, func() any { if (k == nil) { return 0 }; return 1 }())
			},
		)
	} else if alEqual(op, "h.struct.get") {
		nargs := xavListLen(args)
		k := func() any { if (nargs == 3) { return xavAirStructKind(alHead(args), valTy) }; return nil }()
		rem := func() any { if (nargs == 3) { return alTail(args) }; return args }()
		dcls := func() any {
			if alEqual(k, "raw-i64-struct") {
				return "i64"
			} else if alEqual(k, "raw-f64-struct") {
				return "f64"
			} else {
				return "val"
			}
		}()
		if ((nargs == 3) && (k == nil)) {
			return "h.struct.get 3-operand form requires a valid struct kind"
		} else {
			return alOr(
				xavAirDst1Err(dsts, dcls, op),
				func() any {
					return alOr(
						xavAirOpndInErr(xavAirNthOpnd(rem, 0), "val", valTy, "h.struct.get struct"),
						func() any {
							return xavAirOpndInErr(xavAirNthOpnd(rem, 1), "val-or-i64", valTy, "h.struct.get index")
						},
					)
				},
			)
		}
	} else if alEqual(op, "h.case") {
		return alOr(
			xavAirDstsInErr(dsts, "val", op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(args, 0), "val", valTy, "h.case scrutinee")
			},
		)
	} else if alEqual(op, "h.catch.enter") {
		return alOr(
			xavAirNoDstErr(dsts, op),
			func() any {
				return func() any {
					if (pairp(args) &&
						(alTail(args) == nil) &&
						pairp(alHead(args)) &&
						alEqual(xavAirId(alHead(alHead(args))), "blk")) {
						return nil
					} else {
						return "h.catch.enter requires exactly 1 (blk HANDLER) argument"
					}
				}()
			},
		)
	} else if (alEqual(op, "h.catch.exit") || alEqual(op, "h.arena.enter") || alEqual(op, "h.fuel")) {
		return xavAirNoDstErr(dsts, op)
	} else {
		return nil
	}
}

// Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check.
// local
func xavAirFpxTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	a := xavAirNthOpnd(args, 0)
	b := xavAirNthOpnd(args, 1)
	ty := xavAirOpndTy(b, valTy)
	if alEqual(op, "l.f16.widen") {
		return alOr(xavAirDst1Err(dsts, "f32", op), func() any { return xavAirOpndInErr(a, "i64", valTy, op) })
	} else if alEqual(op, "l.f16.narrow") {
		return alOr(xavAirDst1Err(dsts, "i64", op), func() any { return xavAirOpndInErr(a, "f32", valTy, op) })
	} else if alEqual(op, "v.f16.widen") {
		return alOr(
			xavAirDst1Err(dsts, "vec:f32:4", op),
			func() any {
				return alOr(
					xavAirOpndInErr(a, "vec:i16:8", valTy, op),
					func() any {
						return func() any {
							if (alTruthy(xavAirIntImmP(b)) &&
								(xavListLen(b) == 2) &&
								(alEqual(nth(1, b), 0) || alEqual(nth(1, b), 1))) {
								return nil
							} else {
								return "v.f16.widen requires an (i 0) or (i 1) half selector"
							}
						}()
					},
				)
			},
		)
	} else if alEqual(op, "v.f16.narrow") {
		return alOr(
			xavAirDst1Err(dsts, "vec:i16:8", op),
			func() any {
				return xavAirOpndsInErr(args, "vec:f32:4", valTy, op, 0)
			},
		)
	} else {
		return alOr(
			xavAirDst1Err(dsts, "vec:i32:4", op),
			func() any {
				return alOr(
					xavAirOpndInErr(a, "vec:i32:4", valTy, op),
					func() any {
						return func() any {
							if ((alEqual(ty, "vec:i16:8") || alEqual(ty, "vec:i8:16")) &&
								alEqual(ty, xavAirOpndTy(xavAirNthOpnd(args, 2), valTy))) {
								return nil
							} else {
								return "v.sdot requires matching i8x16 or i16x8 operands"
							}
						}()
					},
				)
			},
		)
	}
}

// Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask.
func xavAirVTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	mty := xavAirLeadTy(args)
	rem := xavAirAfterTy(args)
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	if (alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.min") ||
		alEqual(op, "v.max") ||
		alEqual(op, "v.fma") ||
		alEqual(op, "v.cmpeq") ||
		alEqual(op, "v.cmpgt") ||
		alEqual(op, "v.or") ||
		alEqual(op, "v.and") ||
		alEqual(op, "v.xor") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.sqrt")) {
		return alOr(
			xavAirDst1Err(dsts, "vec", op),
			func() any {
				return xavAirOpndsInErr(args, "vec", valTy, op, 0)
			},
		)
	} else if alEqual(op, "v.broadcast") {
		return alOr(
			xavAirDst1Err(dsts, "vec", op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(rem, 0), "scalar", valTy, "v.broadcast lane")
			},
		)
	} else if (alEqual(op, "v.pack") || alEqual(op, "v.packh")) {
		t0 := xavAirOpndTy(xavAirNthOpnd(rem, 0), valTy)
		t1 := xavAirOpndTy(xavAirNthOpnd(rem, 1), valTy)
		if (!(stringp(mty) &&
			(alEqual(mty, "vec:f64:2") || (alEqual(op, "v.pack") && alEqual(mty, "vec:f64:4"))))) {
			return alCat(op, " needs a leading (type (vec f64 2|4))")
		} else if (!(pairp(dsts) && (alTail(dsts) == nil) && alEqual(d0, mty))) {
			return alCat(op, " needs one destination matching its (type T)")
		} else if (alEqual(op, "v.packh") || alEqual(mty, "vec:f64:4")) {
			if (alEqual(t0, "vec:f64:2") && alEqual(t1, "vec:f64:2")) {
				return nil
			} else {
				return alCat(op, " requires two (vec f64 2) operands")
			}
		} else {
			if ((alEqual(t0, "f64") && alEqual(t1, "f64")) ||
				(alEqual(t0, "vec:f64:2") && alEqual(t1, "vec:f64:2"))) {
				return nil
			} else {
				return "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands"
			}
		}
	} else if alEqual(op, "v.widen") {
		return alOr(
			xavAirDst1Err(dsts, "vec", op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(rem, 0), "vec", valTy, "v.widen operand")
			},
		)
	} else if alEqual(op, "v.movemask") {
		return alOr(
			xavAirDst1Err(dsts, "i64", op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(rem, 0), "vec", valTy, "v.movemask operand")
			},
		)
	} else if alEqual(op, "v.extract") {
		if (!(stringp(mty) && (alTruthy(xavAirVecTyP(mty)) || alTruthy(xavAirTyInP(mty, "scalar"))))) {
			return "v.extract needs a leading lane or vector (type T)"
		} else if (!(pairp(dsts) && (alTail(dsts) == nil) && alEqual(d0, mty))) {
			return "v.extract needs one destination of its (type T)"
		} else if (!(alTruthy(xavAirIntImmP(xavAirNthOpnd(rem, 1))) && (nth(1, xavAirNthOpnd(rem, 1)) >= 0))) {
			return "v.extract expects a vector and an immediate index"
		} else {
			return xavAirOpndInErr(xavAirNthOpnd(rem, 0), "vec", valTy, "v.extract operand")
		}
	} else if alEqual(op, "v.reduce") {
		r1 := func() any { if alTruthy(xavAirSymOpndP(alHead(args))) { return alTail(args) }; return args }()
		r2 := xavAirAfterTy(r1)
		return alOr(
			xavAirDst1Err(dsts, "scalar", op),
			func() any {
				return xavAirOpndInErr(xavAirNthOpnd(r2, 0), "vec", valTy, "v.reduce operand")
			},
		)
	} else if alEqual(op, "v.zeroupper") {
		if ((dsts == nil) && (args == nil)) {
			return nil
		} else {
			return "v.zeroupper takes no operands and no destinations"
		}
	} else {
		return nil
	}
}

// Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
// `var-results` return may stop early, as in xa-air-v-check-ret-types).
func xavAirOpndsMatchErr(xs any, tys XaiStrList, valTy XaiStrStrMap, what string, i int64, shortOk bool) *string {
	if ((xs == nil) && (alTruthy(shortOk) || (tys == nil))) {
		return nil
	} else if ((xs == nil) || (tys == nil)) {
		return alCat(what, " operand count mismatch")
	} else {
		return alOr(
			xavAirOpndInErr(alHead(xs), alHead(tys), valTy, alCat(what, " operand ", alStr(i))),
			func() any {
				return xavAirOpndsMatchErr(alTail(xs), alTail(tys), valTy, what, alWrap((i + 1)), shortOk)
			},
		)
	}
}

// Check call destinations against a callee's declared result types (count and order).
func xavAirDstsMatchErr(dsts XaiStrPairList, tys XaiStrList, what string) *string {
	if ((dsts == nil) && (tys == nil)) {
		return nil
	} else if ((dsts == nil) || (tys == nil)) {
		return alCat(what, " result count mismatch")
	} else if (!(alEqual(alTail(alHead(dsts)), alHead(tys)))) {
		return alCat(what, " result '", alHead(alHead(dsts)), "' must have type ", alHead(tys), " (got ", alTail(alHead(dsts)), ")")
	} else {
		return xavAirDstsMatchErr(alTail(dsts), alTail(tys), what)
	}
}

// The callee name of a call or tail call whose first operand is (sym F) or a string, or nil.
func xavAirCalleeName(args any) *string {
	c0 := xavAirNthOpnd(args, 0)
	if stringp(c0) {
		return c0
	} else if alTruthy(xavAirSymOpndP(c0)) {
		return xavAirId(nth(1, c0))
	} else {
		return nil
	}
}

// Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil.
func xavAirDirectSig(op any, args any, sigm map[string]any) any {
	if (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "tailcall") ||
		alEqual(op, "tailcall.u")) {
		cn := xavAirCalleeName(args)
		if (cn == nil) {
			return nil
		} else {
			return alMapGetOr(sigm, cn, nil)
		}
	} else {
		return nil
	}
}

// Tests whether every type of a type list is val.
func xavAirAllValTysP(tys XaiStrList) bool {
	if (tys == nil) {
		return true
	} else if alEqual(alHead(tys), "val") {
		return xavAirAllValTysP(alTail(tys))
	} else {
		return nil
	}
}

// Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
// `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
func xavAirExtArgsErr(xs any, i int64, nfixed int64, op string, valTy XaiStrStrMap) *string {
	if (!pairp(xs)) {
		return nil
	} else {
		ty := xavAirOpndTy(alHead(xs), valTy)
		if (!(alEqual(ty, "i64") || alEqual(ty, "ptr") || alEqual(ty, "f64") || alEqual(ty, "f32"))) {
			return alCat(op, " C argument ", alStr(i), " must be raw i64/ptr/f64/f32 (got ", xavAirTyName(ty), ")")
		} else if ((nfixed > 0) && (i >= nfixed) && alEqual(ty, "f32")) {
			return alCat(op, " variadic C argument ", alStr(i), " must be promoted to i64/ptr/f64 (got f32)")
		} else {
			return xavAirExtArgsErr(alTail(xs), alWrap((i + 1)), nfixed, op, valTy)
		}
	}
}

// Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
// (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
// result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
func xavAirExtCallTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap) *string {
	nf := xavAirNthOpnd(args, 1)
	nfixed := func() any { if alTruthy(xavAirIntImmP(nf)) { return nth(1, nf) }; return 0 }()
	d0 := func() any { if pairp(dsts) { return alTail(alHead(dsts)) }; return nil }()
	if (pairp(dsts) && pairp(alTail(dsts))) {
		return alCat(op, " supports at most 1 return value")
	} else if alEqual(d0, "ptr") {
		return alCat(op, " cannot define a ptr destination (a C result is unchecked)")
	} else if (pairp(dsts) && (!(alEqual(d0, "i64") || alEqual(d0, "f64") || alEqual(d0, "f32")))) {
		return alCat(op, " return must be raw i64/f64/f32 (got ", xavAirTyName(d0), ")")
	} else {
		return xavAirExtArgsErr(
			func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }(),
			0,
			nfixed,
			op,
			valTy,
		)
	}
}

// Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
// closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
// xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
func xavAirCallTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap, sigm map[string]any) *string {
	if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw")) {
		return xavAirExtCallTypingErr(dsts, op, args, valTy)
	} else if (alEqual(op, "call") || alEqual(op, "call.u")) {
		sig := xavAirDirectSig(op, args, sigm)
		if (sig == nil) {
			return alCat(op, " target must be a function of this module (got ", xavAirTyName(xavAirCalleeName(args)), ")")
		} else {
			return alOr(
				xavAirOpndsMatchErr(alTail(args), alHead(sig), valTy, alCat(op, " argument"), 0, nil),
				func() any {
					return xavAirDstsMatchErr(dsts, alTail(sig), op)
				},
			)
		}
	} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return alOr(
			xavAirDstsInErr(dsts, "val", op),
			func() any {
				return xavAirOpndsInErr(args, "val", valTy, op, 0)
			},
		)
	} else if alTruthy(xavAirHasPtrDstP(dsts)) {
		return alCat(op, " cannot define a ptr destination (its result types are unchecked)")
	} else {
		return nil
	}
}

// The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
// results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
// every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
func xavAirCloNewErr(args any, valTy XaiStrStrMap, sigm map[string]any, bclos XaiStrSet) *string {
	cn := xavAirCalleeName(args)
	caps := func() any { if pairp(args) { return alTail(args) }; return nil }()
	sig := func() any { if (cn == nil) { return nil }; return alMapGetOr(sigm, cn, nil) }()
	if (cn == nil) {
		return "h.clo.new target must be a (sym FN)"
	} else if alTruthy(xavAirBiAliasP(cn)) {
		if ((caps == nil) && alHas(bclos, alSub(cn, 7, alLen(cn)))) {
			return nil
		} else {
			return alCat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")")
		}
	} else if (!(sig == nil)) {
		if (alTruthy(xavAirAllValTysP(alHead(sig))) && alTruthy(xavAirAllValTysP(alTail(sig)))) {
			return xavAirOpndsInErr(caps, "val", valTy, "h.clo.new", 1)
		} else {
			return alCat("h.clo.new target ", cn, " must have an all-val signature (closure calls are untyped)")
		}
	} else if ((caps == nil) && alHas(bclos, cn)) {
		return nil
	} else {
		return alCat("h.clo.new target must be a module function or 0-capture builtin closure (got ", cn, ")")
	}
}

// Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule.
func xavAirOpTypingErr(dsts XaiStrPairList, op string, args any, valTy XaiStrStrMap, sigm map[string]any, bclos XaiStrSet) *string {
	if alTruthy(xavAirMemBaseOpP(op)) {
		return xavAirMemTypingErr(dsts, op, args, valTy)
	} else if (alEqual(op, "l.tc.load") || alEqual(op, "l.tc.store")) {
		return xavAirTcTypingErr(dsts, op, args, valTy)
	} else if alTruthy(xavAirIsAnyCallP(op)) {
		return xavAirCallTypingErr(dsts, op, args, valTy, sigm)
	} else if alEqual(op, "h.clo.new") {
		return alOr(
			xavAirHTypingErr(dsts, op, args, valTy),
			func() any {
				return xavAirCloNewErr(args, valTy, sigm, bclos)
			},
		)
	} else if (alEqual(op, "v.sdot") ||
		alEqual(op, "v.f16.widen") ||
		alEqual(op, "v.f16.narrow") ||
		alEqual(op, "l.f16.widen") ||
		alEqual(op, "l.f16.narrow")) {
		return xavAirFpxTypingErr(dsts, op, args, valTy)
	} else if alTruthy(xavAirOpFamilyP(op, "v.")) {
		return xavAirVTypingErr(dsts, op, args, valTy)
	} else if alTruthy(xavAirOpFamilyP(op, "h.")) {
		return xavAirHTypingErr(dsts, op, args, valTy)
	} else {
		return xavAirLTypingErr(dsts, op, args, valTy)
	}
}

// Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
// operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
// or refused at the call's safepoint by Rule P1).
func xavAirPtrOpndPosOkP(op string, args any, i int64) bool {
	if alTruthy(xavAirMemBaseOpP(op)) {
		return (i == func() any { if (xavAirLeadTy(args) == nil) { return 0 }; return 1 }())
	} else if (alEqual(op, "l.tag") ||
		alEqual(op, "l.memset") ||
		alEqual(op, "h.refine") ||
		alEqual(op, "l.ptr.to.i64") ||
		alEqual(op, "l.ptr.add")) {
		return (i == 0)
	} else if alEqual(op, "l.memcpy") {
		return (i < 2)
	} else if alTruthy(xavAirIntCmpOpP(op)) {
		return true
	} else if alEqual(op, "l.select") {
		return (i > 0)
	} else if (alEqual(op, "l.sys") || alTruthy(xavAirIsAnyCallP(op))) {
		return (i > 0)
	} else {
		return nil
	}
}

// Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr.
func xavAirPtrOpndsErr(op string, args any, xs any, valTy XaiStrStrMap, i int64) *string {
	if (!pairp(xs)) {
		return nil
	} else if (alTruthy(xavAirVarOpndP(alHead(xs))) &&
		alEqual(alMapGetOr(valTy, alStr(alHead(xs)), nil), "ptr") &&
		(!(alTruthy(xavAirPtrOpndPosOkP(op, args, i))))) {
		return alCat(op, " operand ", alStr(i), " cannot be a raw ptr ('", alStr(alHead(xs)), "' would escape Rule P1 tracking)")
	} else {
		return xavAirPtrOpndsErr(op, args, alTail(xs), valTy, alWrap((i + 1)))
	}
}

// Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
// verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
func xavAirPtrDstOkP(op string, ffiI2pP bool, privP bool) bool {
	return (alEqual(op, "l.addr") ||
		alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "l.select") ||
		alEqual(op, "h.refine") ||
		alTruthy(ffiI2pP) ||
		(alTruthy(privP) &&
			(alEqual(op, "l.alloca") || alEqual(op, "l.i64.to.ptr") || alEqual(op, "l.ptr.add"))))
}

// True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast).
func xavAirClausesFfiCapP(cls any) bool {
	if (!pairp(cls)) {
		return nil
	} else {
		c := alHead(cls)
		h := func() any { if pairp(c) { return xavAirId(alHead(c)) }; return nil }()
		if (alEqual(h, "cap") && pairp(alTail(c)) && alEqual(xavAirId(nth(1, c)), "ffi")) {
			return true
		} else if (alEqual(h, "attr") &&
			pairp(alTail(c)) &&
			pairp(alTail(alTail(c))) &&
			alEqual(xavAirId(nth(1, c)), "cap") &&
			alEqual(xavAirId(nth(2, c)), "ffi")) {
			return true
		} else if (alEqual(h, "attrs") && pairp(alTail(c)) && alTruthy(xavAirClausesFfiCapP(alTail(c)))) {
			return true
		} else {
			return xavAirClausesFfiCapP(alTail(cls))
		}
	}
}

// True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`.
func xavAirFnHasFfiCapP(attrs any) bool {
	if (!pairp(attrs)) {
		return nil
	} else {
		a := alHead(attrs)
		h := func() any { if pairp(a) { return xavAirId(alHead(a)) }; return nil }()
		if (alEqual(h, "caps") && alTruthy(xavAirListHasIdP(alTail(a), "ffi"))) {
			return true
		} else {
			return xavAirFnHasFfiCapP(alTail(attrs))
		}
	}
}

// Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
// (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
// (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
// `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
func xavAirCheckInstTypes(ins any, env []any, pfx string) *string {
	dsts := nth(0, ins)
	op := nth(1, ins)
	args := nth(2, ins)
	cls := nth(3, ins)
	valTy := alAt(env, 2)
	info := alMapGetOr(alAt(env, 0), op, nil)
	nargs := xavListLen(args)
	privP := alAnd((alLen(env) > 8), func() any { return alAt(env, 8) })
	ffiI2pP := alAnd(
		alEqual(op, "l.i64.to.ptr"),
		func() any {
			return alAnd(alAt(env, 7), func() any { return xavAirClausesFfiCapP(cls) })
		},
	)
	e := func() any {
		if (info == nil) {
			return alCat("unknown AIR op '", op, "'")
		} else if alTruthy(xavAirTermOpP(op)) {
			return alCat("terminator '", op, "' used as an instruction")
		} else if ((nargs < alAt(info, 0)) || ((alAt(info, 1) >= 0) && (nargs > alAt(info, 1)))) {
			return alCat("AIR op '", op, "' arity mismatch (got ", alStr(nargs), " operands)")
		} else if (alTruthy(alAt(info, 2)) && (!alTruthy(ffiI2pP)) && (!alTruthy(privP))) {
			return alCat("privileged AIR op '", op, "' requires a privileged module")
		} else if alTruthy(xavAirHasPtrTypeArgP(args)) {
			return alCat(op, " moves a raw ptr through memory or the TC block, which Rule P1 cannot track")
		} else {
			return alOr(
				xavAirDstsValidErr(dsts, op),
				func() any {
					return alOr(
						func() any { if (pairp(cls) || alEqual(op, "l.fence")) { return xavAirFenceOrderErr(op, args, xavAirOrderClauses(cls, nil)) }; return nil }(),
						func() any {
							return alOr(
								xavAirOpTypingErr(dsts, op, args, valTy, alAt(env, 1), alAt(env, 6)),
								func() any {
									return alOr(
										xavAirPtrOpndsErr(op, args, args, valTy, 0),
										func() any {
											return func() any { if (alTruthy(xavAirHasPtrDstP(dsts)) && (!(alTruthy(xavAirPtrDstOkP(op, ffiI2pP, privP))))) { return alCat(op, " cannot define a ptr destination") }; return nil }()
										},
									)
								},
							)
						},
					)
				},
			)
		}
	}()
	if (e == nil) {
		return nil
	} else {
		return alCat(pfx, e)
	}
}

// Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
// after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
// target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
func xavAirEdgesTypesErr(tgts []struct{ Head string; Tail []any }, b2p map[string]any, allowOmit bool, valTy XaiStrStrMap, pfx string) *string {
	if (tgts == nil) {
		return nil
	} else {
		tg := alHead(tgts)
		ptys := alMapGetOr(b2p, alHead(tg), nil)
		return alOr(
			func() any {
				if (alTruthy(allowOmit) && alTruthy(xavAirHasTyP(ptys, "ptr"))) {
					return alCat(pfx, "handler block '", alHead(tg), "' cannot take a raw ptr parameter (it is entered after a safepoint)")
				} else if (alTruthy(allowOmit) && (alTail(tg) == nil)) {
					if alTruthy(xavAirAllValTysP(ptys)) {
						return nil
					} else {
						return alCat(pfx, "handler edge to '", alHead(tg), "' omits its arguments but the target has non-val parameters")
					}
				} else {
					return xavAirOpndsMatchErr(alTail(tg), ptys, valTy, alCat(pfx, "edge to '", alHead(tg), "'"), 0, nil)
				}
			}(),
			func() any {
				return xavAirEdgesTypesErr(alTail(tgts), b2p, allowOmit, valTy, pfx)
			},
		)
	}
}

// Tests whether a type list contains `ty`.
func xavAirHasTyP(tys XaiStrList, ty string) bool {
	if (tys == nil) {
		return nil
	} else if alEqual(alHead(tys), ty) {
		return true
	} else {
		return xavAirHasTyP(alTail(tys), ty)
	}
}

// Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p).
func xavAirRetGuardKindP(k any) bool {
	return (stringp(k) &&
		(alEqual(k, "any") ||
			alEqual(k, "fix") ||
			alEqual(k, "f64") ||
			alEqual(k, "string") ||
			alEqual(k, "symbol") ||
			alEqual(k, "pair") ||
			alEqual(k, "list") ||
			alEqual(k, "vec") ||
			alEqual(k, "map") ||
			alEqual(k, "closure") ||
			alEqual(k, "slice") ||
			alEqual(k, "pid") ||
			alEqual(k, "i64-vec") ||
			alEqual(k, "f64-vec") ||
			alEqual(k, "f32-vec") ||
			alEqual(k, "i32-vec") ||
			alEqual(k, "u8-vec") ||
			alEqual(k, "number") ||
			alEqual(k, "bigint") ||
			alEqual(k, "future") ||
			alEqual(k, "raw-f64-struct") ||
			alEqual(k, "raw-i64-struct") ||
			alEqual(k, "ext-bytes") ||
			alEqual(k, "mut-bytes")))
}

// The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent.
func xavAirClauseAttr(cls any, key string) struct{ Head bool; Tail any } {
	if (!pairp(cls)) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	} else if alTruthy(func() any {
		c := alHead(cls)
		return (pairp(c) &&
			alEqual(xavAirId(alHead(c)), "attr") &&
			pairp(alTail(c)) &&
			alEqual(xavAirId(nth(1, c)), key))
	}()) {
		return struct{ Head bool; Tail any }{Head: true, Tail: func() any { if pairp(alTail(alTail(alHead(cls)))) { return nth(2, alHead(cls)) }; return nil }()}
	} else {
		return xavAirClauseAttr(alTail(cls), key)
	}
}

// Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates.
// local
func xavAirOrderClauses(cls any, acc any) []any {
	if (!pairp(cls)) {
		return acc
	} else {
		c := alHead(cls)
		hd := func() any { if pairp(c) { return xavAirId(alHead(c)) }; return nil }()
		k := func() any { if (alEqual(hd, "attr") && pairp(alTail(c))) { return xavAirId(nth(1, c)) }; return nil }()
		if (alEqual(hd, "ord") && pairp(alTail(c)) && (alTail(alTail(c)) == nil)) {
			return xavAirOrderClauses(alTail(cls), alCons(nth(1, c), acc))
		} else if ((alEqual(k, "ord") || alEqual(k, "ordering")) &&
			pairp(alTail(alTail(c))) &&
			(alTail(alTail(alTail(c))) == nil)) {
			return xavAirOrderClauses(alTail(cls), alCons(nth(2, c), acc))
		} else if (alEqual(hd, "ord") || alEqual(k, "ord") || alEqual(k, "ordering")) {
			return xavAirOrderClauses(alTail(cls), alCons(nil, acc))
		} else {
			return xavAirOrderClauses(alTail(cls), acc)
		}
	}
}

// Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops.
// local
func xavAirFenceOrderErr(op string, args any, orders []any) *string {
	fenceP := alEqual(op, "l.fence")
	raw := func() any {
		if pairp(orders) {
			return alHead(orders)
		} else if (alTruthy(fenceP) && pairp(args)) {
			return alHead(args)
		} else {
			return nil
		}
	}()
	ord := func() any {
		if (alTruthy(fenceP) &&
			(orders == nil) &&
			pairp(raw) &&
			pairp(alTail(raw)) &&
			(alTail(alTail(raw)) == nil) &&
			alTruthy(member(xavAirId(alHead(raw)), []any{"sym", "str"}))) {
			return xavAirId(nth(1, raw))
		} else {
			return xavAirId(raw)
		}
	}()
	ioP := member(ord, []any{"io-acq", "io-rel", "io-seq"})
	if (pairp(orders) && (pairp(alTail(orders)) || (alTruthy(fenceP) && pairp(args)))) {
		return "multiple ordering clauses"
	} else if alTruthy(fenceP) {
		if (alTruthy(ioP) || alTruthy(member(ord, []any{"acq", "rel", "acqrel", "sc"}))) {
			return nil
		} else {
			return "invalid or missing l.fence ordering"
		}
	} else if alTruthy(ioP) {
		return "I/O ordering is only valid on l.fence"
	} else if (pairp(orders) &&
		(!(alTruthy(member(
			op,
			[]any{"l.load.acq", "l.load.sc", "l.store.rel", "l.store.sc", "l.cas", "l.xchg", "l.xadd"},
		))))) {
		return "ordering attributes are only valid on atomic ops and l.fence"
	} else {
		return nil
	}
}

// Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
// function, rt_call_clo(_vec), or an rt_b_* builtin.
func xavAirRtReturnsValP(cn *string, sigm map[string]any) bool {
	if (cn == nil) {
		return nil
	} else if alHas(sigm, cn) {
		return xavAirAllValTysP(alTail(sigm[cn]))
	} else if (alEqual(cn, "rt_call_clo") || alEqual(cn, "rt_call_clo_vec")) {
		return true
	} else {
		return ((alLen(cn) >= 5) && alEqual(alSub(cn, 0, 5), "rt_b_"))
	}
}

// Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
// dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
// local
func xavAirRtTaggedValNameP(cn *string) bool {
	return (stringp(cn) &&
		(!(alEqual(cn, "rt_b_error"))) &&
		(alEqual(cn, "rt_call_clo") ||
			alEqual(cn, "rt_call_clo_vec") ||
			((alLen(cn) >= 5) && alEqual(alSub(cn, 0, 5), "rt_b_"))))
}

// Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
// unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
// local
func xavAirTailRetsErr(op string, cn any, crets any, frets any) *string {
	if (alTruthy(xavAirAllValTysP(crets)) &&
		alTruthy(xavAirAllValTysP(frets)) &&
		(xavListLen(crets) <= xavListLen(frets))) {
		return nil
	} else if alEqual(crets, frets) {
		return nil
	} else {
		return alCat(op, " to ", xavAirTyName(cn), " return types do not match the caller's result types")
	}
}

// Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals.
// local
func xavAirTailValRetErr(head string, frets any) *string {
	if (pairp(frets) && alTruthy(xavAirAllValTysP(frets))) {
		return nil
	} else if (frets == nil) {
		return alCat(head, " requires an all-val caller return signature (the caller returns no values)")
	} else {
		return alCat(head, " requires an all-val caller return signature")
	}
}

// Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
// types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
// unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
// returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
// single-val caller and a val-returning target.
func xavAirTailcallTypesErr(op string, args any, cls any, env []any) *string {
	valTy := alAt(env, 2)
	frets := alAt(env, 4)
	rg := xavAirClauseAttr(cls, "ret-guard")
	directP := (alEqual(op, "tailcall") || alEqual(op, "tailcall.u"))
	sig := xavAirDirectSig(op, args, alAt(env, 1))
	cn := xavAirCalleeName(args)
	rtSig := func() any { if (alEqual(op, "tailcall.rt") && (!(cn == nil))) { return alMapGetOr(alAt(env, 1), cn, nil) }; return nil }()
	if (alTruthy(alHead(rg)) && (!alTruthy(xavAirRetGuardKindP(alTail(rg))))) {
		return alCat("Invalid ret-guard kind on ", op)
	} else if (alTruthy(alHead(rg)) &&
		(alTruthy(alAt(env, 5)) ||
			(!(pairp(frets) && (alTail(frets) == nil) && alEqual(alHead(frets), "val"))))) {
		return alCat(op, " ret-guard requires single val return signature")
	} else if (alTruthy(directP) && (sig == nil)) {
		return alCat(op, " target must be a function of this module (got ", xavAirTyName(cn), ")")
	} else if alTruthy(directP) {
		return alOr(
			xavAirOpndsMatchErr(alTail(args), alHead(sig), valTy, alCat(op, " argument"), 0, nil),
			func() any {
				return func() any { if alTruthy(alHead(rg)) { return func() any { if alTruthy(xavAirAllValTysP(alTail(sig))) { return nil }; return alCat(op, " to ", xavAirTyName(cn), " ret-guard callee must return val results") }() }; return xavAirTailRetsErr(op, cn, alTail(sig), frets) }()
			},
		)
	} else if alEqual(op, "tailcall.clo") {
		return alOr(
			xavAirOpndsInErr(args, "val", valTy, op, 0),
			func() any {
				return func() any { if alTruthy(alHead(rg)) { return nil }; return xavAirTailValRetErr(op, frets) }()
			},
		)
	} else if (alTruthy(alHead(rg)) &&
		alEqual(op, "tailcall.rt") &&
		(!(alTruthy(xavAirRtReturnsValP(cn, alAt(env, 1)))))) {
		return alCat("tailcall.rt ret-guard target must return tagged val: ", xavAirTyName(cn))
	} else if (alTruthy(alHead(rg)) || (!(alEqual(op, "tailcall.rt")))) {
		return nil
	} else if (!(rtSig == nil)) {
		return xavAirTailRetsErr(op, cn, alTail(rtSig), frets)
	} else if alTruthy(xavAirRtTaggedValNameP(cn)) {
		return xavAirTailValRetErr(alCat("tailcall.rt to ", xavAirTyName(cn)), frets)
	} else {
		return nil
	}
}

// Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
// `(str "k")`), returning the lower-case kind string or nil.
func xavAirTrapKindNorm(a any) *string {
	if (stringp(a) || symbolp(a)) {
		return xavAirId(a)
	} else if (pairp(a) &&
		pairp(alTail(a)) &&
		alTruthy(member(xavAirId(alHead(a)), []any{"sym", "kind", "str"}))) {
		k := nth(1, a)
		if (stringp(k) || symbolp(k)) {
			return xavAirId(k)
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
// it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
func xavAirLeafBailErr(args any) *string {
	if (pairp(args) && alEqual(xavAirTrapKindNorm(alHead(args)), "leaf_bail")) {
		return "trap kind leaf_bail is reserved for compiler leaf clones"
	} else {
		panic("non-exhaustive")
	}
}

// Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
// `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
func xavAirFnPrivAttrErr(fnName string, fnAttrs any) *string {
	if alTruthy(xavAirListHasIdP(fnAttrs, "noguard")) {
		return alCat(fnName, ": function attr noguard requires a privileged module")
	} else if alTruthy(xavAirListHasIdP(fnAttrs, "no-tc")) {
		return alCat(fnName, ": function attr no-tc requires a privileged module")
	} else {
		return nil
	}
}

// Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
// or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
// the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
// return, tail-call or jump position, and typed CFG edges.
func xavAirCheckTermTypes(term any, env []any, pfx string) *string {
	op := nth(1, term)
	args := nth(2, term)
	valTy := alAt(env, 2)
	info := alMapGetOr(alAt(env, 0), op, nil)
	nargs := xavListLen(args)
	e := func() any {
		if (info == nil) {
			return alCat("unknown AIR terminator '", op, "'")
		} else if (pairp(nth(3, term)) && pairp(xavAirOrderClauses(nth(3, term), nil))) {
			return "ordering attributes are not valid on terminators"
		} else if ((nargs < alAt(info, 0)) || ((alAt(info, 1) >= 0) && (nargs > alAt(info, 1)))) {
			return alCat("AIR terminator '", op, "' arity mismatch (got ", alStr(nargs), " operands)")
		} else if alEqual(op, "br") {
			return xavAirOpndInErr(xavAirNthOpnd(args, 0), "b1", valTy, "br condition")
		} else if alEqual(op, "switch") {
			return xavAirOpndInErr(xavAirNthOpnd(args, 0), "val-or-raw-int", valTy, "switch scrutinee")
		} else if alEqual(op, "h.catch-ret") {
			return xavAirOpndsInErr(args, "val", valTy, op, 0)
		} else if alEqual(op, "ret") {
			return xavAirOpndsMatchErr(args, alAt(env, 4), valTy, "ret", 0, alAt(env, 5))
		} else if (alEqual(op, "tailcall") ||
			alEqual(op, "tailcall.u") ||
			alEqual(op, "tailcall.clo") ||
			alEqual(op, "tailcall.rt")) {
			return xavAirTailcallTypesErr(op, args, nth(3, term), env)
		} else if alEqual(op, "jump") {
			return nil
		} else if (alEqual(op, "trap") && (!(xavAirLeafBailErr(args) == nil))) {
			return xavAirLeafBailErr(args)
		} else {
			return xavAirPtrOpndsErr(op, args, args, valTy, 0)
		}
	}()
	if (!(e == nil)) {
		return alCat(pfx, e)
	} else {
		ok, tgts, _, _ := xavAirTermInfo(term)
		if alTruthy(ok) {
			return xavAirEdgesTypesErr(tgts, alAt(env, 3), nil, valTy, pfx)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
// dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
func xavAirCheckBlksTypes(blks []any, env []any, fnName string) *string {
	if (blks == nil) {
		return nil
	} else {
		blk := alHead(blks)
		pfx := alCat(fnName, "/", nth(1, blk), ": ")
		insts := nth(3, blk)
		irefs := xavAirPartitionInstBlkRefs(insts, nil, nil)
		e1 := xavAirCheckInstsTypes(insts, env, pfx)
		return alOr(
			e1,
			func() any {
				return alOr(
					xavAirEdgesTypesErr(alTail(irefs), alAt(env, 3), nil, alAt(env, 2), pfx),
					func() any {
						return alOr(
							xavAirEdgesTypesErr(alHead(irefs), alAt(env, 3), true, alAt(env, 2), pfx),
							func() any {
								return alOr(
									xavAirCheckTermTypes(nth(4, blk), env, pfx),
									func() any {
										return xavAirCheckBlksTypes(alTail(blks), env, fnName)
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

// Check each instruction of a block in order, returning the first type-discipline violation or nil.
func xavAirCheckInstsTypes(insts []any, env []any, pfx string) *string {
	if (insts == nil) {
		return nil
	} else {
		return alOr(
			xavAirCheckInstTypes(alHead(insts), env, pfx),
			func() any {
				return xavAirCheckInstsTypes(alTail(insts), env, pfx)
			},
		)
	}
}

// Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order.
func xavAirPairTys(ps XaiStrPairList, acc XaiStrList) XaiStrList {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xavAirPairTys(alTail(ps), alCons(alTail(alHead(ps)), acc))
	}
}

// Map every block name of a parsed function to the list of its parameter type strings.
func xavAirBlkParamTys(blks []any, m map[string]any) map[string]any {
	if (blks == nil) {
		return m
	} else {
		blk := alHead(blks)
		return xavAirBlkParamTys(alTail(blks), alPut(m, nth(1, blk), xavAirPairTys(nth(2, blk), nil)))
	}
}

// Parse a `(func ...)` result-type list into canonical type strings.
func xavAirResultTys(rform any, acc XaiStrList) XaiStrList {
	if pairp(rform) {
		return xavAirResultTys(alTail(rform), alCons(xavAirTypeStr(alHead(rform)), acc))
	} else {
		return reverse(acc)
	}
}

func xavAirSigTysErrOpts(tys XaiStrList, what string, privP bool) *string {
	if (tys == nil) {
		return nil
	} else if (!alTruthy(xavAirValidTyP(alHead(tys)))) {
		return alCat(what, " has invalid AIR type ", alHead(tys))
	} else if ((!alTruthy(privP)) && alEqual(alHead(tys), "ptr")) {
		return alCat(what, " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)")
	} else {
		return xavAirSigTysErrOpts(alTail(tys), what, privP)
	}
}

// Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
// pointer: closure and runtime calls are untyped), naming the signature part `what`.
func xavAirSigTysErr(tys XaiStrList, what string) *string {
	return xavAirSigTysErrOpts(tys, what, nil)
}

// Error for the first block whose parameter list holds an invalid AIR type, or nil.
func xavAirBlkParamsValidErr(blks []any, fnName string) *string {
	if (blks == nil) {
		return nil
	} else {
		e := xavAirDstsValidErr(nth(2, alHead(blks)), "block parameter")
		if (e == nil) {
			return xavAirBlkParamsValidErr(alTail(blks), fnName)
		} else {
			return alCat(fnName, "/", nth(1, alHead(blks)), ": ", e)
		}
	}
}

func xavAirFnSigErrOpts(fnName string, ptys XaiStrList, frets XaiStrList, vrP bool, privP bool) *string {
	e := alOr(
		xavAirSigTysErrOpts(ptys, "function parameter", privP),
		func() any {
			return alOr(
				xavAirSigTysErrOpts(frets, "function result", privP),
				func() any {
					return func() any {
						if (alTruthy(vrP) &&
							(!(alEqual(frets, []any{"val", "val", "val", "val", "val", "val", "val", "val"})))) {
							return "var-results requires eight val result slots"
						} else {
							return nil
						}
					}()
				},
			)
		},
	)
	if (e == nil) {
		return nil
	} else {
		return alCat(fnName, ": ", e)
	}
}

// Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
// the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
func xavAirFnSigErr(fnName string, ptys XaiStrList, frets XaiStrList, vrP bool) *string {
	return xavAirFnSigErrOpts(fnName, ptys, frets, vrP, nil)
}

// Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names.
func xavAirCollectSigs(fns []any, m map[string]any) (bool, map[string]any, *string) {
	if (fns == nil) {
		return true, m, nil
	} else {
		f := alHead(fns)
		nm := xavAirId(nth(1, f))
		if (nm == nil) {
			return xavAirCollectSigs(alTail(fns), m)
		} else if alHas(m, nm) {
			return nil, m, alCat("duplicate AIR function '", nm, "'")
		} else {
			ok, ps, _ := func() any { if (nth(2, f) == nil) { return alValues(true, nil, nil) }; return xavAirParseParamsLoop(nth(2, f), nil) }()
			if (ok == nil) {
				return xavAirCollectSigs(alTail(fns), m)
			} else {
				return xavAirCollectSigs(
					alTail(fns),
					alPut(m, nm, alCons(xavAirPairTys(ps, nil), xavAirResultTys(nth(4, f), nil))),
				)
			}
		}
	}
}

// Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)?
func xavAirModPrivilegedP(modForm any) bool {
	return xavAirItemsPrivilegedP(alTail(alTail(modForm)))
}

// Scan module items for an `(attrs ... privileged ...)` item.
func xavAirItemsPrivilegedP(items any) bool {
	if (!pairp(items)) {
		return nil
	} else if (pairp(alHead(items)) &&
		alEqual(xavAirId(alHead(alHead(items))), "attrs") &&
		alTruthy(xavAirListHasIdP(alTail(alHead(items)), "privileged"))) {
		return true
	} else {
		return xavAirItemsPrivilegedP(alTail(items))
	}
}

// Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass.
func xavAirVerifyFnForm(fform any, fnEffMap XaiStrSet, menv []any) (any, any) {
	if (!(pairp(fform) &&
		alEqual(xavAirId(alHead(fform)), "func") &&
		pairp(alTail(fform)) &&
		pairp(alTail(alTail(fform))) &&
		pairp(alTail(alTail(alTail(fform)))) &&
		pairp(alTail(alTail(alTail(alTail(fform))))) &&
		pairp(alTail(alTail(alTail(alTail(alTail(fform)))))))) {
		return nil, "malformed (func ...) form"
	} else {
		fnName := xavAirId(nth(1, fform))
		pform := nth(2, fform)
		arr := xavAirId(nth(3, fform))
		body0 := alTail(alTail(alTail(alTail(alTail(fform)))))
		if (fnName == nil) {
			return nil, "invalid AIR function name"
		} else if (!(alEqual(arr, "->"))) {
			return nil, alCat(fnName, ": expected '->' in func signature")
		} else {
			okFp, fparams, errFp := func() any { if (pform == nil) { return alValues(true, nil, nil) }; return xavAirParseParamsLoop(pform, nil) }()
			if (okFp == nil) {
				return nil, alCat(fnName, ": ", errFp)
			} else {
				bforms := func() any { if (pairp(body0) && pairp(alHead(body0)) && alEqual(xavAirId(alHead(alHead(body0))), "attrs")) { return alTail(body0) }; return body0 }()
				okBs, blks, b2i, b2a, b2h, errBs := xavAirParseBlocksLoop(bforms, 0, nil, map[any]any{}, map[any]any{}, map[any]any{}, fnName)
				if (okBs == nil) {
					return nil, errBs
				} else if (!((nth(2, alHead(blks)) == nil) || alEqual(nth(2, alHead(blks)), fparams))) {
					return nil, alCat(fnName, ": entry block parameters must be empty or mirror the function parameters")
				} else {
					okCfg, succsM, predsM, errCfg := xavAirBuildCfgLoop(blks, b2i, b2a, b2h, fnName, map[any]any{}, map[any]any{})
					if (okCfg == nil) {
						return nil, errCfg
					} else {
						fpM := xavAirP1AddParamPtrsAll(fparams, map[any]any{})
						initDb := xavAirInitFpMap(fparams, 0, map[any]any{})
						initDp := xavAirInitFpMap(fparams, -1, map[any]any{})
						initVt := xavAirInitFpTy(fparams, map[any]any{})
						okD, defBlk, defPos, valTy, errD := xavAirCollectAllDefs(blks, fpM, initDb, initDp, initVt, fnName)
						if (okD == nil) {
							return nil, errD
						} else {
							rpo, reach := xavAirRpoLoop(
	[]any{alCons(0, alMapGetOr(succsM, 0, nil))},
	succsM,
	alPut(map[any]any{}, 0, true),
	nil,
)
							dom0 := xavAirInitDomLoop(rpo, reach, map[any]any{})
							maxIt := alWrap((alWrap((4 * xavListLen(rpo))) + 64))
							okDom, domM, domConvErr := xavAirDomFixpt(rpo, reach, predsM, dom0, maxIt, fnName)
							if (okDom == nil) {
								return nil, domConvErr
							} else {
								domErr := xavAirCheckAllDom(blks, reach, domM, defBlk, defPos, fnName)
								frets := xavAirResultTys(nth(4, fform), nil)
								fnAttrs := func() any { if (pairp(body0) && pairp(alHead(body0)) && alEqual(xavAirId(alHead(alHead(body0))), "attrs")) { return alTail(alHead(body0)) }; return nil }()
								vrP := xavAirListHasIdP(fnAttrs, "var-results")
								fnFfiP := xavAirFnHasFfiCapP(fnAttrs)
								privP := alAnd((alLen(menv) > 3), func() any { return alAt(menv, 3) })
								noTcP := alAnd(privP, func() any { return xavAirListHasIdP(fnAttrs, "no-tc") })
								tenv := []any{
									alAt(menv, 0),
									alAt(menv, 1),
									valTy,
									xavAirBlkParamTys(blks, map[any]any{}),
									frets,
									vrP,
									alAt(menv, 2),
									fnFfiP,
									privP,
								}
								tyErr := func() any {
									if (domErr == nil) {
										return alOr(
											func() any { if alTruthy(privP) { return nil }; return xavAirFnPrivAttrErr(fnName, fnAttrs) }(),
											func() any {
												return alOr(
													xavAirFnSigErrOpts(fnName, xavAirPairTys(fparams, nil), frets, vrP, privP),
													func() any {
														return alOr(
															xavAirBlkParamsValidErr(blks, fnName),
															func() any {
																return xavAirCheckBlksTypes(blks, tenv, fnName)
															},
														)
													},
												)
											},
										)
									} else {
										return nil
									}
								}()
								if (!(domErr == nil)) {
									return nil, domErr
								} else if (!(tyErr == nil)) {
									return nil, tyErr
								} else if alTruthy(noTcP) {
									return true, "OK"
								} else {
									nptrs := xavAirCountPtrVals(valTy)
									if (nptrs == 0) {
										return true, "OK"
									} else {
										blkM := xavAirIndexBlksM(blks, map[any]any{})
										eDefd := xavAirP1AddParamPtrs(fparams, map[any]any{})
										in0 := alPut(map[any]any{}, 0, []any{eDefd, map[any]any{}, map[any]any{}})
										p1Steps := xavAirP1StepBound(xavListLen(blks), nptrs)
										p1Err := xavAirP1WlLoop([]any{0}, blkM, b2i, fnEffMap, in0, fnName, p1Steps)
										if (!(p1Err == nil)) {
											return nil, p1Err
										} else {
											return true, "OK"
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters).
func xavAirP1AddParamPtrsAll(ps XaiStrPairList, m XaiStrSet) XaiStrSet {
	return xavListFold(
		func(acc XaiStrSet, p XaiStrPair) XaiStrSet {
			return alNarrow[XaiStrSet](alPut(acc, alHead(p), true))
		},
		m,
		ps,
	)
}

// Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters.
func xavAirInitFpMap[K any, A any, V any](ps []struct{ Head K; Tail A }, val V, m map[K]V) map[K]V {
	return xavListFold(
		func(acc map[K]V, p struct{ Head K; Tail A }) map[K]V {
			return alNarrow[map[K]V](alPut(acc, alHead(p), val))
		},
		m,
		ps,
	)
}

// Seed the SSA value-type map with the declared types of all function parameters.
func xavAirInitFpTy(ps XaiStrPairList, m XaiStrStrMap) XaiStrStrMap {
	return xavListFold(
		func(acc XaiStrStrMap, p XaiStrPair) XaiStrStrMap {
			return alNarrow[XaiStrStrMap](alPut(acc, alHead(p), alTail(p)))
		},
		m,
		ps,
	)
}

// Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails.
func xavAirScanModItems(items any, fns []any, fnEffMap XaiStrSet) (bool, []any, XaiStrSet, *string) {
	if (items == nil) {
		return true, reverse(fns), fnEffMap, nil
	} else if (!pairp(items)) {
		return nil, nil, fnEffMap, "malformed air-module item list (dotted tail)"
	} else {
		it := alHead(items)
		if (pairp(it) && alEqual(xavAirId(alHead(it)), "func")) {
			if (xavListLen(it) < 6) {
				return nil, nil, fnEffMap, "malformed (func ...) form"
			} else {
				fnName := xavAirId(nth(1, it))
				body0 := alTail(alTail(alTail(alTail(alTail(it)))))
				hasAttrs := (pairp(body0) && pairp(alHead(body0)) && alEqual(xavAirId(alHead(alHead(body0))), "attrs"))
				if (fnName == nil) {
					return nil, nil, fnEffMap, "invalid AIR function name"
				} else if alHas(fnEffMap, fnName) {
					return nil, nil, fnEffMap, alCat("duplicate AIR function name: ", fnName)
				} else if (alTruthy(hasAttrs) &&
					((xavListLen(alHead(body0)) < 1) || (!alTruthy(xavAirClausesProperP(alTail(alHead(body0))))))) {
					return nil, nil, fnEffMap, "malformed function (attrs ...) form"
				} else {
					allocP := func() any { if alTruthy(hasAttrs) { return xavAirFnHasAllocEffP(alTail(alHead(body0))) }; return nil }()
					return xavAirScanModItems(alTail(items), alCons(it, fns), alPut(fnEffMap, fnName, allocP))
				}
			}
		} else if (pairp(it) && (alEqual(xavAirId(alHead(it)), "attrs") || alEqual(xavAirId(alHead(it)), "data"))) {
			return xavAirScanModItems(alTail(items), fns, fnEffMap)
		} else {
			return nil, nil, fnEffMap, alCat("unknown air-module item: ", xavTrunc(formatSexp(it), 80))
		}
	}
}

// Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions.
func xavAirVerifyFnsLoop(fns []any, fnEffMap XaiStrSet, cnt int64, menv []any) (bool, string, int64) {
	if (fns == nil) {
		return true, "OK", cnt
	} else {
		ok, err := xavAirVerifyFnForm(alHead(fns), fnEffMap, menv)
		if (ok == nil) {
			return nil, err, cnt
		} else {
			return xavAirVerifyFnsLoop(alTail(fns), fnEffMap, alWrap((cnt + 1)), menv)
		}
	}
}

// The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
// The later structural pass still parses and validates every statement, including faulting shapes here.
func xavAirEffRawInstSpP(form any, fnEffMap XaiStrSet) bool {
	if (!pairp(form)) {
		return nil
	} else {
		head := xavAirId(alHead(form))
		rhs := func() any { if alEqual(head, "=") { return nth(2, form) }; return nil }()
		op := func() any { if alEqual(head, "=") { return func() any { if pairp(rhs) { return xavAirId(alHead(rhs)) }; return nil }() }; return head }()
		if (op == nil) {
			return nil
		} else if alTruthy(xavAirOpAlwaysSpP(op)) {
			return true
		} else if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
			ok, ins, _ := xavAirParseInst(form)
			return (alTruthy(ok) && alTruthy(xavAirInstIsSafepointP(ins, fnEffMap)))
		} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			ok, ins, _ := xavAirParseInst(form)
			return (alTruthy(ok) && alTruthy(xavAirTermIsSafepointP(ins, fnEffMap)))
		} else {
			return nil
		}
	}
}

// Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`.
func xavAirEffScanStmts(stmts any, fnEffMap XaiStrSet) bool {
	if (!pairp(stmts)) {
		return nil
	} else if alTruthy(xavAirEffRawInstSpP(alHead(stmts), fnEffMap)) {
		return true
	} else {
		return xavAirEffScanStmts(alTail(stmts), fnEffMap)
	}
}

// Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint.
func xavAirEffScanBlks(blks any, fnEffMap XaiStrSet) bool {
	if (!pairp(blks)) {
		return nil
	} else if (pairp(alHead(blks)) &&
		alEqual(xavAirId(alHead(alHead(blks))), "block") &&
		(xavListLen(alHead(blks)) >= 4) &&
		alTruthy(xavAirEffScanStmts(alTail(alTail(alTail(alHead(blks)))), fnEffMap))) {
		return true
	} else {
		return xavAirEffScanBlks(alTail(blks), fnEffMap)
	}
}

// Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map.
func xavAirEffFnBodySpP(fnForm any, fnEffMap XaiStrSet) bool {
	if (!(pairp(fnForm) && (xavListLen(fnForm) >= 6))) {
		return nil
	} else {
		body0 := alTail(alTail(alTail(alTail(alTail(fnForm)))))
		blks := func() any { if (pairp(body0) && pairp(alHead(body0)) && alEqual(xavAirId(alHead(alHead(body0))), "attrs")) { return alTail(body0) }; return body0 }()
		return xavAirEffScanBlks(blks, fnEffMap)
	}
}

// Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op.
func xavAirEffPass(fns []any, fnEffMap XaiStrSet, changed bool) (any, any) {
	if (fns == nil) {
		return fnEffMap, changed
	} else {
		fnForm := alHead(fns)
		fname := xavAirId(nth(1, fnForm))
		if ((fname == nil) || alTruthy(alMapGetOr(fnEffMap, fname, nil))) {
			return xavAirEffPass(alTail(fns), fnEffMap, changed)
		} else if alTruthy(xavAirEffFnBodySpP(fnForm, fnEffMap)) {
			return xavAirEffPass(alTail(fns), alPut(fnEffMap, fname, true), true)
		} else {
			return xavAirEffPass(alTail(fns), fnEffMap, changed)
		}
	}
}

// Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity.
func xavAirEffFixpt(fns []any, fnEffMap XaiStrSet, iters int64) (any, any, any) {
	if (iters <= 0) {
		return nil, fnEffMap, "AIR transitive safepoint effect closure did not converge"
	} else {
		m2, ch := xavAirEffPass(fns, fnEffMap, nil)
		if (ch == nil) {
			return true, m2, nil
		} else {
			return xavAirEffFixpt(fns, m2, alWrap((iters - 1)))
		}
	}
}

// Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
// declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
func xavAirVerifyMod(modForm any) any {
	return xavAirVerifyModOpts(modForm, nil)
}

// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
// opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
func xavAirVerifyModEx(modForm any, allowEmpty bool, allowPriv bool) (any, any, any) {
	if ((!pairp(modForm)) ||
		(!(alEqual(xavAirId(alHead(modForm)), "air-module"))) ||
		(xavListLen(modForm) < 2)) {
		return nil, "expected (air-module <name> ...)", 0
	} else {
		okS, fns, fnEff0, errS := xavAirScanModItems(alTail(alTail(modForm)), nil, map[any]any{})
		if (okS == nil) {
			return nil, errS, 0
		} else if ((!alTruthy(allowPriv)) && alTruthy(xavAirModPrivilegedP(modForm))) {
			return nil, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", 0
		} else if ((fns == nil) && alTruthy(allowEmpty)) {
			return true, "OK", 0
		} else if (fns == nil) {
			return nil, "air-module contains zero functions", 0
		} else {
			okE, fnEffMap, errE := xavAirEffFixpt(fns, fnEff0, alWrap((xavListLen(fns) + 4)))
			if (okE == nil) {
				return nil, errE, 0
			} else {
				okG, sigm, errG := xavAirCollectSigs(fns, map[any]any{})
				if (okG == nil) {
					return nil, errG, 0
				} else {
					okF, msgF, nf := xavAirVerifyFnsLoop(
	fns,
	fnEffMap,
	0,
	[]any{
		xavAirBuildOpMap(xavAirOpRows(), map[any]any{}),
		sigm,
		xavAirBuildStrSet(xavAirBuiltinCloNames(), map[any]any{}),
		allowPriv,
	},
)
					if (okF == nil) {
						return nil, msgF, nf
					} else if alTruthy(allowPriv) {
						return true, "OK", nf
					} else {
						okA, msgA := xavT2CheckAirAbiMod(modForm)
						if (okA == nil) {
							return nil, msgA, nf
						} else {
							return true, "OK", nf
						}
					}
				}
			}
		}
	}
}

// Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
// macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
func xavAirVerifyModOpts(modForm any, allowEmpty bool) any {
	return xavAirVerifyModEx(modForm, allowEmpty, nil)
}

