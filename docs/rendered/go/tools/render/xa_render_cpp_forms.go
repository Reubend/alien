// [Alien pure view (go) | 113 fns, 0 structs | 0 effectful]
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
func alValues(xs ...any) []any { return xs }

// Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates.
func xarCppPatVec(pats any, idx any, n any, scrut any, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		hdr := alCat("al_is_vec(", scrut, ") && (al_len(", scrut, ") == ", xarCppIntLit(n), ")")
		return alCat("(", stringJoin(alCons(hdr, reverse(acc)), " && "), ")")
	} else {
		return xarCppPatVec(
			alTail(pats),
			alWrap((idx + 1)),
			n,
			scrut,
			env,
			stbl,
			alCons(xarCppPatCond(alHead(pats), alCat("al_at_c<", alStr(idx), ">(", scrut, ")"), env, stbl), acc),
		)
	}
}

// Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`.
func xarCppScrutIsVariantP(scrut any, hn any, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		ak, _, _, _ := xarResolveAdtVar(hn, env, stbl)
		adtTname := func() any { if (ak == nil) { return nil }; return alGet(stbl, alCat("__cpp_vowner_", ak)) }()
		lt := alGet(stbl, alCat("__cpp_ltype_", scrut))
		return alAnd(
			stringp(adtTname),
			func() any {
				return alAnd(
					stringp(lt),
					func() any {
						return alAnd(
							(!(alHas(stbl, alCat("__cpp_single_", ak)))),
							func() any {
								return xarCppTypeMatchesP(lt, adtTname)
							},
						)
					},
				)
			},
		)
	}
}

// Format a C++20 field access over a pointer `v->field` or value `v.field`.
func xarCppFieldAccess(base any, isPtr any, rawField any, kw any) any {
	return alCat(base, func() any { if alTruthy(isPtr) { return "->" }; return "." }(), xarCppSanitizeIdent(rawField, kw))
}

// Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan.
func xarCppPatFieldBoxedP(hn any, rawField any, env any, stbl any) any {
	if ((stbl == nil) || (hn == nil)) {
		return nil
	} else {
		bx := alGet(stbl, "__cpp_acc_boxed")
		if (bx == nil) {
			return nil
		} else {
			flow := stringDowncase(rawField)
			cm := xarEnvCurmod(env)
			tmod, mem := xarResolveModSym(hn, true, env, stbl)
			base := func() any { if (!(tmod == nil)) { return alCat(tmod, "/", stringDowncase(mem), "-", flow) }; return alCat(stringDowncase(hn), "-", flow) }()
			cmKey := func() any { if ((!(tmod == nil)) || (cm == nil)) { return nil }; return alCat(cm, "/", base) }()
			return (alHas(bx, base) || ((!(cmKey == nil)) && alHas(bx, cmKey)))
		}
	}
}

// Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct.
func xarCppPatStructFieldsDirect(fields any, args any, base any, isPtr any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return reverse(acc)
	} else {
		facc := xarCppFieldAccess(base, isPtr, alStr(alHead(fields)), xarCppStblKw(stbl))
		sub := xarCppPatCond(alHead(args), facc, env, stbl)
		return xarCppPatStructFieldsDirect(
			alTail(fields),
			alTail(args),
			base,
			isPtr,
			env,
			stbl,
			func() any { if alEqual(sub, "true") { return acc }; return alCons(sub, acc) }(),
		)
	}
}

// Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates.
func xarCppPatStruct(hn any, fields any, args any, scrut any, env any, stbl any) any {
	kw := xarCppStblKw(stbl)
	sname := xarCppPatStructName(hn, scrut, env, stbl, kw)
	isSingle := xarCppSingleAdtP(hn, env, stbl)
	direct := alAnd(isSingle, func() any { return xarCppScrutIsStructP(scrut, sname, stbl) })
	useStd := xarCppScrutIsVariantP(scrut, hn, env, stbl)
	getExpr := func() any { if alTruthy(useStd) { return alCat("std::get_if<", sname, ">(&", scrut, ")") }; return alCat("al_get_if<", sname, ">(", scrut, ")") }()
	hdr := func() any { if alTruthy(direct) { return "true" }; return alCat("(", getExpr, " != nullptr)") }()
	base := func() any { if alTruthy(direct) { return scrut }; return alCat("(*", getExpr, ")") }()
	subs := xarCppPatStructFieldsDirect(fields, args, base, nil, env, stbl, nil)
	if (subs == nil) {
		return hdr
	} else if alTruthy(direct) {
		if (alTail(subs) == nil) {
			return alHead(subs)
		} else {
			return alCat("(", stringJoin(subs, " && "), ")")
		}
	} else {
		return alCat("(", stringJoin(alCons(hdr, subs), " && "), ")")
	}
}

// Compile a quoted literal pattern into a C++20 equality test.
func xarCppPatQuoteEq(q any, scrut any) any {
	if (q == nil) {
		return alCat("al_is_null(", scrut, ")")
	} else if alEq(q, true) {
		return alCat("al_eq(", scrut, ", true)")
	} else if (numberp(q) || alTruthy(xarFiniteF64P(q)) || stringp(q) || symbolp(q)) {
		return alCat("al_eq(", scrut, ", ", xarCppRenderQuote(q), ")")
	} else {
		return alCat("al_equal(", scrut, ", ", xarCppRenderQuote(q), ")")
	}
}

// Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms.
func xarCppPatCond(pat any, scrut any, env any, stbl any) any {
	nullFn := func() any { if ((!(stbl == nil)) && alTruthy(alGet(stbl, alCat("__cpp_is_list_", scrut)))) { return "al_list_empty(" }; return "al_is_null(" }()
	if (pat == nil) {
		return alCat(nullFn, scrut, ")")
	} else if alEq(pat, true) {
		return alCat("al_eq(", scrut, ", true)")
	} else if numberp(pat) {
		return alCat("al_eq(", scrut, ", ", xarCppIntLit(pat), ")")
	} else if f64p(pat) {
		if alTruthy(xarFiniteF64P(pat)) {
			return alCat("al_eq(", scrut, ", ", xarCppF64Lit(pat), ")")
		} else {
			return alCat("al_equal(", scrut, ", ", xarCppF64Lit(pat), ")")
		}
	} else if stringp(pat) {
		return alCat("al_equal(", scrut, ", ", xarCppEscapeStr(pat), ")")
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "nil") {
			return alCat(nullFn, scrut, ")")
		} else if alEqual(nm, "t") {
			return alCat("al_eq(", scrut, ", true)")
		} else if alTruthy(xarCppKeywordSymP(nm)) {
			return alCat("al_eq(", scrut, ", al_sym(", xarCppEscapeStr(nm), "))")
		} else if alTruthy(xarAdtZeroFieldInP(pat, env, stbl)) {
			return xarCppPatStruct(nm, nil, nil, scrut, env, stbl)
		} else {
			return "true"
		}
	} else if (!pairp(pat)) {
		return "true"
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		if (alHead(alTail(pat)) == nil) {
			return alCat(nullFn, scrut, ")")
		} else {
			return xarCppPatQuoteEq(alHead(alTail(pat)), scrut)
		}
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return alCat("al_equal(", scrut, ", ", xarCppRenderQuote(pat), ")")
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return xarCppPatOr(args, scrut, env, stbl, nil)
		} else if alEqual(hn, "cons") {
			if (xarProperListLen(args) == 2) {
				return alCat("(al_is_pair(", scrut, ") && ", xarCppPatCond(alHead(args), alCat("al_head(", scrut, ")"), env, stbl), " && ", xarCppPatCond(alHead(alTail(args)), alCat("al_tail(", scrut, ")"), env, stbl), ")")
			} else {
				return "false"
			}
		} else if alEqual(hn, "list") {
			return xarCppPatList(args, scrut, env, stbl)
		} else if alEqual(hn, "vec") {
			return xarCppPatVec(args, 0, xarProperListLen(args), scrut, env, stbl, nil)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			return xarCppPatStruct(hn, xarStblGetFieldsIn(hn, env, stbl), args, scrut, env, stbl)
		} else {
			return "false"
		}
	} else {
		return "false"
	}
}

// Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors.
func xarCppPatCollectVecBinds(pats any, idx any, access any, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarCppPatCollectVecBinds(
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			xarCppPatCollectBinds(
				alHead(pats),
				alCat("al_at_c<", alStr(idx), ">(", access, ")"),
				env,
				stbl,
				acc,
			),
		)
	}
}

// Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields.
func xarCppPatCollectStructBindsDirect(hn any, fields any, args any, base any, isPtr any, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(args))) {
		return acc
	} else {
		fraw := alStr(alHead(fields))
		facc := xarCppFieldAccess(base, isPtr, fraw, xarCppStblKw(stbl))
		p := alHead(args)
		acc2 := func() any {
			if (symbolp(p) &&
				(!(alEqual(alStr(p), "_"))) &&
				(!(alEqual(alStr(p), "nil"))) &&
				(!(alEqual(alStr(p), "t"))) &&
				(!alTruthy(xarCppKeywordSymP(alStr(p)))) &&
				(!(alTruthy(xarAdtZeroFieldInP(p, env, stbl))))) {
				return alCons([]any{p, facc, xarCppPatFieldBoxedP(hn, fraw, env, stbl)}, acc)
			} else {
				return xarCppPatCollectBinds(p, facc, env, stbl, acc)
			}
		}()
		return xarCppPatCollectStructBindsDirect(
			hn,
			alTail(fields),
			alTail(args),
			base,
			isPtr,
			env,
			stbl,
			acc2,
		)
	}
}

// Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable.
func xarCppPatCollectBinds(pat any, access any, env any, stbl any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alTruthy(xarCppKeywordSymP(nm)) ||
			alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
			return acc
		} else {
			return alCons([]any{pat, access, nil}, acc)
		}
	} else if (!pairp(pat)) {
		return acc
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) ||
			alEq(alHead(pat), alSym("__xa_vec_lit")) ||
			alEq(alHead(pat), alSym("or")))) {
		return acc
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if (alEqual(hn, "cons") && (xarProperListLen(args) == 2)) {
			return xarCppPatCollectBinds(
				alHead(alTail(args)),
				alCat("al_tail(", access, ")"),
				env,
				stbl,
				xarCppPatCollectBinds(alHead(args), alCat("al_head(", access, ")"), env, stbl, acc),
			)
		} else if alEqual(hn, "list") {
			return xarCppPatCollectListBinds(args, access, env, stbl, acc)
		} else if alEqual(hn, "vec") {
			return xarCppPatCollectVecBinds(args, 0, access, env, stbl, acc)
		} else if alTruthy(xarStblHasInP(hn, env, stbl)) {
			sname := xarCppPatStructName(hn, access, env, stbl, xarCppStblKw(stbl))
			isSingle := xarCppSingleAdtP(hn, env, stbl)
			direct := alAnd(isSingle, func() any { return xarCppScrutIsStructP(access, sname, stbl) })
			useStd := xarCppScrutIsVariantP(access, hn, env, stbl)
			base := func() any {
				if alTruthy(direct) {
					return access
				} else if alTruthy(useStd) {
					return alCat("(*std::get_if<", sname, ">(&", access, "))")
				} else {
					return alCat("(*al_get_if<", sname, ">(", access, "))")
				}
			}()
			return xarCppPatCollectStructBindsDirect(
				hn,
				xarStblGetFieldsIn(hn, env, stbl),
				args,
				base,
				nil,
				env,
				stbl,
				acc,
			)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`.
func xarCppUnderPrefixedP(sym any) any {
	return alAnd(
		symbolp(sym),
		func() any {
			return func() any {
				s := alStr(sym)
				return ((alLen(s) > 1) && (alAt(s, 0) == 95))
			}()
		},
	)
}

// Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`.
func xarCppEmitPatBinds(bnds any, lvl any, env any, stbl any, bodyRefs any, acc any) (any, any, any) {
	if (bnds == nil) {
		return env, stbl, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		sym := alAt(b, 0)
		rhs0 := alAt(b, 1)
		isBox := alAt(b, 2)
		rhs := func() any { if alTruthy(isBox) { return alCat("al_unbox(", rhs0, ")") }; return rhs0 }()
		pad := xarCppIndent(lvl)
		isMut := xarCppSymMutInP(sym, stbl)
		isUnused := alOr(
			xarCppUnderPrefixedP(sym),
			func() any {
				return ((!(bodyRefs == nil)) && symbolp(sym) && (!(alHas(bodyRefs, alStr(sym)))))
			},
		)
		muPfx := func() any { if alTruthy(isUnused) { return "[[maybe_unused]] " }; return "" }()
		cPfx := func() any { if alTruthy(isMut) { return "" }; return "const " }()
		nm, env2 := xarCppEnvAlloc(sym, env)
		stbl2 := func() any { if (alTruthy(isBox) && (!(stbl == nil))) { return alPut(stbl, alCat("__cpp_ltype_", nm), "AlBox<>") }; return stbl }()
		return xarCppEmitPatBinds(
			alTail(bnds),
			lvl,
			env2,
			stbl2,
			bodyRefs,
			alCons(alCat(pad, muPfx, cPfx, "auto ", nm, " = ", rhs, ";\n"), acc),
		)
	}
}

// Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`.
func xarCppMatchStructPatInfo(pat any, scrut any, env any, stbl any) any {
	kw := xarCppStblKw(stbl)
	if (symbolp(pat) && alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
		hn := alStr(pat)
		sname := xarCppPatStructName(hn, scrut, env, stbl, kw)
		isSingle := xarCppSingleAdtP(hn, env, stbl)
		direct := alAnd(isSingle, func() any { return xarCppScrutIsStructP(scrut, sname, stbl) })
		useStd := xarCppScrutIsVariantP(scrut, hn, env, stbl)
		return alValues(true, hn, sname, nil, nil, direct, useStd)
	} else if (pairp(pat) && symbolp(alHead(pat)) && alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl))) {
		hn := alStr(alHead(pat))
		sname := xarCppPatStructName(hn, scrut, env, stbl, kw)
		fields := xarStblGetFieldsIn(hn, env, stbl)
		isSingle := xarCppSingleAdtP(hn, env, stbl)
		direct := alAnd(isSingle, func() any { return xarCppScrutIsStructP(scrut, sname, stbl) })
		useStd := xarCppScrutIsVariantP(scrut, hn, env, stbl)
		return alValues(true, hn, sname, fields, alTail(pat), direct, useStd)
	} else {
		return alValues(nil, nil, nil, nil, nil, nil, nil)
	}
}

// Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals.
func xarCppFlattenWsLoop(s any, i any, n any, seg any, inStr any, esc any, inWs any, acc any) any {
	if (i >= n) {
		acc2 := func() any { if ((!alTruthy(inWs)) && (i > seg)) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		acc3 := func() any { if (pairp(acc2) && alEqual(alHead(acc2), " ")) { return alTail(acc2) }; return acc2 }()
		return bytesConcat(reverse(acc3))
	} else {
		cc := alAt(s, i)
		if alTruthy(inStr) {
			if alTruthy(esc) {
				return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, seg, true, nil, nil, acc)
			} else if (cc == 92) {
				return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, seg, true, true, nil, acc)
			} else if (cc == 34) {
				return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, seg, nil, nil, nil, acc)
			} else {
				return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, seg, true, nil, nil, acc)
			}
		} else if (cc == 34) {
			return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, seg, true, nil, nil, acc)
		} else if ((cc == 10) || (cc == 13)) {
			acc2 := func() any { if ((!alTruthy(inWs)) && (i > seg)) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			acc3 := func() any { if (alTruthy(inWs) || (acc2 == nil)) { return acc2 }; return alCons(" ", acc2) }()
			return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), nil, nil, true, acc3)
		} else if (alTruthy(inWs) && ((cc == 32) || (cc == 9))) {
			return xarCppFlattenWsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), nil, nil, true, acc)
		} else {
			return xarCppFlattenWsLoop(
				s,
				alWrap((i + 1)),
				n,
				func() any { if alTruthy(inWs) { return i }; return seg }(),
				nil,
				nil,
				nil,
				acc,
			)
		}
	}
}

// Flatten multi-line C++20 statements onto a single line without any length truncation.
func xarCppFlattenWs(s any) any {
	return xarCppFlattenWsLoop(s, 0, alLen(s), 0, nil, nil, true, nil)
}

// Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate.
func xarCppRenderGuardWithBinds(guard any, bnds any, env any, stbl any) any {
	if (bnds == nil) {
		return xarCppRenderCond(guard, env, stbl)
	} else {
		grefs := xarCppCollectFormRefs(guard, map[any]any{})
		cap_2 := xarCppCapRef(stbl)
		stblIn := xarCppStblInFn(stbl)
		env2, stbl2, bndS := xarCppEmitPatBinds(bnds, 0, env, stblIn, grefs, nil)
		gstr := xarCppRenderCond(guard, env2, stbl2)
		return alCat(cap_2, "() -> bool { ", xarCppFlattenWs(bndS), " return ", gstr, "; }()")
	}
}

// Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode.
func xarCppEmitNilFallback(mode any, lvl any, env any, stbl any, _multiRet any) any {
	pad := xarCppIndent(lvl)
	rty0 := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cpp_cur_ret_ty") }()
	rty := xarCppResolveAlias(rty0, env, stbl)
	if alEqual(mode, "void") {
		return ""
	} else if (stringp(rty) && alTruthy(stringEqAt(rty, 0, "std::optional<"))) {
		return alCat(pad, "return std::nullopt;\n")
	} else if (stringp(rty) && alEqual(rty, "bool")) {
		return alCat(pad, "return false;\n")
	} else if alEqual(mode, "ret-typed") {
		return alCat(pad, "return {};\n")
	} else {
		return alCat(pad, "return nullptr;\n")
	}
}

// Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern.
func xarCppRenderMatchOrGuarded(scrut any, alts any, guard any, body any, rem any, mode any, lvl any, env any, stbl any, first any, isAdt any, multiRet any, doneVar any, prevConds any, acc any) any {
	if (alts == nil) {
		acc2 := func() any { if alTruthy(first) { return acc }; return alCons(alCat(xarCppIndent(lvl), "}\n"), acc) }()
		return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, acc2)
	} else {
		pat := alHead(alts)
		isWild := alOr(
			alEq(pat, alSym("_")),
			func() any {
				return alAnd(isAdt, func() any { return alEq(pat, true) })
			},
		)
		condBase := func() any { if alTruthy(isWild) { return "true" }; return xarCppPatCond(pat, scrut, env, stbl) }()
		baseTrue := alEqual(condBase, "true")
		pad := xarCppIndent(lvl)
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarCppPatCollectBinds(pat, scrut, env, stbl, nil)) }()
		brefs := xarCppCollectFormRefs(body, map[any]any{})
		env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), env, stbl, brefs, nil)
		gstr := xarCppRenderGuardWithBinds(guard, bnds, env, stbl)
		c1 := func() any { if alTruthy(baseTrue) { return gstr }; return alCat(condBase, " && ", gstr) }()
		c2 := xarPrependPrevNegs(prevConds, c1, "go")
		c3 := func() any { if (doneVar == nil) { return c2 }; return alCat("!", doneVar, " && (", c2, ")") }()
		condS := xarIndentCont(c3, pad)
		mark := func() any { if (doneVar == nil) { return "" }; return alCat(xarCppIndent(alWrap((lvl + 1))), doneVar, " = true;\n") }()
		bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, multiRet, nil)
		hdr := alCat(pad, func() any { if alTruthy(first) { return "if (" }; return "} else if (" }(), condS, ") {\n")
		return xarCppRenderMatchOrGuarded(
			scrut,
			alTail(alts),
			guard,
			body,
			rem,
			mode,
			lvl,
			env,
			stbl,
			nil,
			isAdt,
			multiRet,
			doneVar,
			alCons(condBase, prevConds),
			alCons(bstr, alCons(mark, alCons(bndS, alCons(hdr, acc)))),
		)
	}
}

// Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode).
func xarCppMatchHasGuardP(clauses any) any {
	if (!pairp(clauses)) {
		return nil
	} else if (!pairp(alHead(clauses))) {
		return xarCppMatchHasGuardP(alTail(clauses))
	} else {
		_, hasG, _, _ := xarSplitMatchClause(alHead(clauses))
		if alTruthy(hasG) {
			return true
		} else {
			return xarCppMatchHasGuardP(alTail(clauses))
		}
	}
}

// Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`.
func xarCppRenderMatchClausesLoop(scrut any, clauses any, mode any, lvl any, env any, stbl any, isAdt any, multiRet any, doneVar any, acc any) any {
	if (!pairp(clauses)) {
		return bytesConcat(reverse(alCons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarCppRenderMatchClausesLoop(scrut, rem, mode, lvl, env, stbl, isAdt, multiRet, doneVar, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			if alTruthy(xarPatHasOrBindsInP(pat, env, stbl)) {
				alts := xarPatExpandOrsIn(pat, env, stbl)
				if alTruthy(hasG) {
					return xarCppRenderMatchOrGuarded(
						scrut,
						alts,
						guard,
						body,
						rem,
						mode,
						lvl,
						env,
						stbl,
						true,
						isAdt,
						multiRet,
						doneVar,
						nil,
						acc,
					)
				} else {
					return xarCppRenderMatchClausesLoop(
						scrut,
						xarOrPlainClauses(alts, body, rem),
						mode,
						lvl,
						env,
						stbl,
						isAdt,
						multiRet,
						doneVar,
						acc,
					)
				}
			} else {
				isWild := alOr(
					alEq(pat, alSym("_")),
					func() any {
						return alAnd(isAdt, func() any { return alEq(pat, true) })
					},
				)
				pad := xarCppIndent(lvl)
				pad1 := xarCppIndent(alWrap((lvl + 1)))
				pad2 := xarCppIndent(alWrap((lvl + 2)))
				mark1 := func() any { if (doneVar == nil) { return "" }; return alCat(pad1, doneVar, " = true;\n") }()
				mark2 := func() any { if (doneVar == nil) { return "" }; return alCat(pad2, doneVar, " = true;\n") }()
				donePfx := func() any { if (doneVar == nil) { return "" }; return alCat("!", doneVar, " && ") }()
				brefs := func() any {
					if alTruthy(isWild) {
						return map[any]any{}
					} else if alTruthy(hasG) {
						return xarCppCollectFormRefs(guard, xarCppCollectFormRefs(body, map[any]any{}))
					} else {
						return xarCppCollectFormRefs(body, map[any]any{})
					}
				}()
				isSp, spHn, sname, fields, pargs, direct, useStd := func() any { if alTruthy(isWild) { return alValues(nil, nil, nil, nil, nil, nil, nil) }; return xarCppMatchStructPatInfo(pat, scrut, env, stbl) }()
				if alTruthy(isSp) {
					if alTruthy(direct) {
						subConds := xarCppPatStructFieldsDirect(fields, pargs, scrut, nil, env, stbl, nil)
						bnds := reverse(xarCppPatCollectStructBindsDirect(spHn, fields, pargs, scrut, nil, env, stbl, nil))
						if ((subConds == nil) && (!alTruthy(hasG)) && (doneVar == nil)) {
							env2, stbl2, bs0 := xarCppEmitPatBinds(bnds, lvl, env, stbl, brefs, nil)
							b0 := xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, nil)
							return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
						} else {
							subC := func() any { if (subConds == nil) { return "true" }; return stringJoin(subConds, " && ") }()
							fullC := func() any {
								if (doneVar == nil) {
									return subC
								} else if alEqual(subC, "true") {
									return alCat("!", doneVar)
								} else {
									return alCat("!", doneVar, " && (", subC, ")")
								}
							}()
							env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), env, stbl, brefs, nil)
							inner := func() any {
								if alTruthy(hasG) {
									gstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1)
									bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl2, multiRet, nil)
									return alCat(bndS, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
								} else {
									return alCat(bndS, mark1, xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, multiRet, nil))
								}
							}()
							blk := alCat(pad, "if (", xarIndentCont(fullC, pad), ") {\n", inner, pad, "}\n")
							return xarCppRenderMatchClausesLoop(
								scrut,
								rem,
								mode,
								lvl,
								env,
								stbl,
								isAdt,
								multiRet,
								doneVar,
								alCons(blk, acc),
							)
						}
					} else {
						sv, envS := xarCppEnvAlloc(alSym("xar_v"), env)
						getCall := func() any { if alTruthy(useStd) { return alCat("std::get_if<", sname, ">(&", scrut, ")") }; return alCat("al_get_if<", sname, ">(", scrut, ")") }()
						subConds := xarCppPatStructFieldsDirect(fields, pargs, sv, true, env, stbl, nil)
						bnds := reverse(xarCppPatCollectStructBindsDirect(spHn, fields, pargs, sv, true, env, stbl, nil))
						needVoid := ((subConds == nil) && (bnds == nil))
						condTail := func() any {
							if ((doneVar == nil) && (subConds == nil)) {
								return ""
							} else if (subConds == nil) {
								return alCat("; !", doneVar, " && ", sv, " != nullptr")
							} else {
								return alCat("; ", donePfx, sv, " != nullptr && ", func() any { if (alTail(subConds) == nil) { return alHead(subConds) }; return alCat("(", stringJoin(subConds, " && "), ")") }())
							}
						}()
						hdr := alCat(pad, "if (const auto* ", sv, " = ", getCall, condTail, ") {\n")
						env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), envS, stbl, brefs, nil)
						vvoid := func() any { if alTruthy(needVoid) { return alCat(pad1, "(void)", sv, ";\n") }; return "" }()
						inner := func() any {
							if alTruthy(hasG) {
								gstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1)
								bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl2, multiRet, nil)
								return alCat(vvoid, bndS, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
							} else {
								return alCat(vvoid, bndS, mark1, xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, multiRet, nil))
							}
						}()
						blk := alCat(hdr, inner, pad, "}\n")
						return xarCppRenderMatchClausesLoop(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							isAdt,
							multiRet,
							doneVar,
							alCons(blk, acc),
						)
					}
				} else {
					condBase := func() any { if alTruthy(isWild) { return "true" }; return xarCppPatCond(pat, scrut, env, stbl) }()
					baseTrue := alEqual(condBase, "true")
					bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarCppPatCollectBinds(pat, scrut, env, stbl, nil)) }()
					if (alTruthy(baseTrue) && (!alTruthy(hasG)) && (doneVar == nil)) {
						env2, stbl2, bs0 := xarCppEmitPatBinds(bnds, lvl, env, stbl, brefs, nil)
						b0 := xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, nil)
						return bytesConcat(reverse(alCons(b0, alCons(bs0, acc))))
					} else if (alTruthy(baseTrue) && (!alTruthy(hasG))) {
						env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), env, stbl, brefs, nil)
						bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, multiRet, nil)
						blk := alCat(pad, "if (!", doneVar, ") {\n", bndS, mark1, bstr, pad, "}\n")
						return bytesConcat(reverse(alCons(blk, acc)))
					} else if alTruthy(baseTrue) {
						env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), env, stbl, brefs, nil)
						gstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1)
						bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl2, multiRet, nil)
						blk := func() any { if (doneVar == nil) { return alCat(pad, "{\n", bndS, pad1, "if (", gstr, ") {\n", bstr, pad1, "}\n", pad, "}\n") }; return alCat(pad, "if (!", doneVar, ") {\n", bndS, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n", pad, "}\n") }()
						return xarCppRenderMatchClausesLoop(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							isAdt,
							multiRet,
							doneVar,
							alCons(blk, acc),
						)
					} else {
						fullC := func() any { if (doneVar == nil) { return condBase }; return alCat("!", doneVar, " && (", condBase, ")") }()
						env2, stbl2, bndS := xarCppEmitPatBinds(bnds, alWrap((lvl + 1)), env, stbl, brefs, nil)
						inner := func() any {
							if alTruthy(hasG) {
								gstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(guard, env2, stbl2)), pad1)
								bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 2)), env2, stbl2, multiRet, nil)
								return alCat(bndS, pad1, "if (", gstr, ") {\n", mark2, bstr, pad1, "}\n")
							} else {
								return alCat(bndS, mark1, xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl2, multiRet, nil))
							}
						}()
						blk := alCat(pad, "if (", xarIndentCont(xarCppStripOuterParens(fullC), pad), ") {\n", inner, pad, "}\n")
						return xarCppRenderMatchClausesLoop(
							scrut,
							rem,
							mode,
							lvl,
							env,
							stbl,
							isAdt,
							multiRet,
							doneVar,
							alCons(blk, acc),
						)
					}
				}
			}
		}
	}
}

// Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode.
func xarCppRenderMatchClauses(scrut any, clauses any, mode any, lvl any, env any, stbl any, isAdt any, multiRet any) any {
	if (alEqual(mode, "void") && (pairp(alTail(clauses)) || alTruthy(xarCppMatchHasGuardP(clauses)))) {
		dv, env2 := xarCppEnvAlloc(alSym("xar_mdone"), env)
		return alCat(xarCppIndent(lvl), "bool ", dv, " = false;\n", xarCppRenderMatchClausesLoop(scrut, clauses, mode, lvl, env2, stbl, isAdt, multiRet, dv, nil))
	} else {
		return xarCppRenderMatchClausesLoop(scrut, clauses, mode, lvl, env, stbl, isAdt, multiRet, nil, nil)
	}
}

// Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks.
func xarCppCollectMuts(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		a := alHead(forms)
		if symbolp(a) {
			if (alEq(a, alSym("quote")) || alEq(a, alSym("quasiquote"))) {
				return acc
			} else if (alEq(a, alSym("setq")) && pairp(alTail(forms)) && symbolp(alHead(alTail(forms)))) {
				s := alStr(alHead(alTail(forms)))
				acc1 := func() any { if alHas(acc, s) { return acc }; return alPut(acc, s, true) }()
				return xarCppCollectMuts(alTail(alTail(forms)), acc1)
			} else {
				return xarCppCollectMuts(alTail(forms), acc)
			}
		} else if pairp(a) {
			return xarCppCollectMuts(alTail(forms), xarCppCollectMuts(a, acc))
		} else {
			return xarCppCollectMuts(alTail(forms), acc)
		}
	}
}

// O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`.
func xarCppSymMutInP(sym any, stbl any) any {
	return alAnd(
		symbolp(sym),
		func() any {
			return alAnd(
				(!(stbl == nil)),
				func() any {
					return func() any {
						m := alGet(stbl, "__cpp_muts")
						return ((!(m == nil)) && alHas(m, alStr(sym)))
					}()
				},
			)
		},
	)
}

// Emit a rendered C++20 expression as a `return expr;` statement or a void statement.
func xarCppEmitRetStr(s any, mode any, lvl any, _multiRet any) any {
	pad := xarCppIndent(lvl)
	s2 := xarIndentCont(s, pad)
	if alEqual(mode, "void") {
		return alCat(pad, "(void)(", s2, ");\n")
	} else {
		return alCat(pad, "return ", s2, ";\n")
	}
}

// Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`.
func xarCppEmitLetLine(nm any, rstr any, tyS any, isMut any, isU any, isUnused any, pad any) any {
	r2 := xarIndentCont(rstr, pad)
	muPfx := func() any { if alTruthy(isUnused) { return "[[maybe_unused]] " }; return "" }()
	cPfx := func() any { if alTruthy(isMut) { return "" }; return "const " }()
	ucmt := func() any { if alTruthy(isU) { return " // !unique" }; return "" }()
	if alEqual(nm, "_") {
		return alCat(pad, "(void)(", r2, ");", ucmt, "\n")
	} else if (!(tyS == nil)) {
		return alCat(pad, muPfx, cPfx, tyS, " ", nm, " = ", r2, ";", ucmt, "\n")
	} else if (alTruthy(isMut) && alEqual(rstr, "nullptr")) {
		return alCat(pad, muPfx, "AlVal ", nm, " = nullptr;", ucmt, "\n")
	} else {
		return alCat(pad, muPfx, cPfx, "auto ", nm, " = ", r2, ";", ucmt, "\n")
	}
}

// Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing.
func xarCppExprIsOptCallP(e any, env any, stbl any) any {
	if ((stbl == nil) || (!(pairp(e) && symbolp(alHead(e))))) {
		return nil
	} else if (alEqual(alStr(alHead(e)), "__xar_t15_call") && pairp(alTail(e)) && pairp(alHead(alTail(e)))) {
		return xarTyOptP(nth(5, alHead(alTail(e))))
	} else {
		ofns := alGet(stbl, "__cpp_fn_opt")
		if (ofns == nil) {
			return nil
		} else {
			hn := alStr(alHead(e))
			cm := xarEnvCurmod(env)
			low := stringDowncase(hn)
			return (((!(cm == nil)) && alHas(ofns, alCat(cm, "/", low))) || alHas(ofns, low))
		}
	}
}

// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names.
func xarCppLetPrepLoop(bnds any, _body any, outerEnv any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return reverse(acc), env, stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		tyS := func() any { if alTruthy(hasTy) { return xarCppRenderType(ty, xarEnvKw(env), outerEnv, stbl) }; return nil }()
		rstr := func() any { if (!(tyS == nil)) { return xarCppRenderTypedExpr(rhs, tyS, outerEnv, stbl) }; return xarCppRenderExpr(rhs, outerEnv, stbl) }()
		isMut := xarCppSymMutInP(sym, stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		isUnused := xarCppUnderPrefixedP(sym)
		isBx := alAnd((tyS == nil), func() any { return xarCppExprIsBoxedP(rhs, outerEnv, stbl) })
		isOpt := alAnd(
			(tyS == nil),
			func() any {
				return alAnd((!alTruthy(isBx)), func() any { return xarCppExprIsOptCallP(rhs, outerEnv, stbl) })
			},
		)
		isLst := func() any { if alTruthy(hasTy) { return xarCppAlienTyIsListP(ty, outerEnv, stbl) }; return xarCppExprIsListP(rhs, outerEnv, stbl) }()
		nm, env2 := xarCppEnvAllocWild(sym, env)
		stbl1 := func() any {
			if ((!(alEqual(nm, "_"))) && stringp(tyS) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), tyS)
			} else if ((!(alEqual(nm, "_"))) && alTruthy(isBx) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), "AlBox<>")
			} else if ((!(alEqual(nm, "_"))) && alTruthy(isOpt) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), "std::optional<>")
			} else {
				return stbl
			}
		}()
		stbl2 := func() any { if ((!(alEqual(nm, "_"))) && alTruthy(isLst) && (!(stbl1 == nil))) { return alPut(stbl1, alCat("__cpp_is_list_", nm), true) }; return stbl1 }()
		return xarCppLetPrepLoop(
			alTail(bnds),
			_body,
			outerEnv,
			env2,
			stbl2,
			alCons([]any{nm, rstr, tyS, isMut, isU, isUnused}, acc),
		)
	}
}

// Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level.
func xarCppEmitLetBnds(pbnds any, lvl any, acc any) any {
	if (pbnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		b := alHead(pbnds)
		line := xarCppEmitLetLine(
			alAt(b, 0),
			alAt(b, 1),
			alAt(b, 2),
			alAt(b, 3),
			alAt(b, 4),
			alAt(b, 5),
			xarCppIndent(lvl),
		)
		return xarCppEmitLetBnds(alTail(pbnds), lvl, alCons(line, acc))
	}
}

// Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding.
func xarCppLetstarEmitLoop(bnds any, _body any, lvl any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return env, stbl, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		tyS := func() any { if alTruthy(hasTy) { return xarCppRenderType(ty, xarEnvKw(env), env, stbl) }; return nil }()
		rstr := func() any { if (!(tyS == nil)) { return xarCppRenderTypedExpr(rhs, tyS, env, stbl) }; return xarCppRenderExpr(rhs, env, stbl) }()
		isMut := xarCppSymMutInP(sym, stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		isUnused := xarCppUnderPrefixedP(sym)
		isBx := alAnd((tyS == nil), func() any { return xarCppExprIsBoxedP(rhs, env, stbl) })
		isOpt := alAnd(
			(tyS == nil),
			func() any {
				return alAnd((!alTruthy(isBx)), func() any { return xarCppExprIsOptCallP(rhs, env, stbl) })
			},
		)
		isLst := func() any { if alTruthy(hasTy) { return xarCppAlienTyIsListP(ty, env, stbl) }; return xarCppExprIsListP(rhs, env, stbl) }()
		nm, env2 := xarCppEnvAllocWild(sym, env)
		stbl1 := func() any {
			if ((!(alEqual(nm, "_"))) && stringp(tyS) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), tyS)
			} else if ((!(alEqual(nm, "_"))) && alTruthy(isBx) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), "AlBox<>")
			} else if ((!(alEqual(nm, "_"))) && alTruthy(isOpt) && (!(stbl == nil))) {
				return alPut(stbl, alCat("__cpp_ltype_", nm), "std::optional<>")
			} else {
				return stbl
			}
		}()
		stbl2 := func() any { if ((!(alEqual(nm, "_"))) && alTruthy(isLst) && (!(stbl1 == nil))) { return alPut(stbl1, alCat("__cpp_is_list_", nm), true) }; return stbl1 }()
		line := xarCppEmitLetLine(nm, rstr, tyS, isMut, isU, isUnused, xarCppIndent(lvl))
		return xarCppLetstarEmitLoop(alTail(bnds), _body, lvl, env2, stbl2, alCons(line, acc))
	}
}

// Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots.
func xarCppMvletBindLoop(vars any, env any, stbl any, accN any, accM any, accU any, accDisc any) (any, any, any, any, any) {
	if (vars == nil) {
		return reverse(accN), reverse(accM), reverse(accU), reverse(accDisc), env
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		isWild := (symbolp(sym) && alEqual(alStr(sym), "_"))
		allocSym := func() any { if alTruthy(isWild) { return alSym("xar_unused") }; return sym }()
		isMut := alAnd((!alTruthy(isWild)), func() any { return xarCppSymMutInP(sym, stbl) })
		isUn := alOr(isWild, func() any { return xarCppUnderPrefixedP(sym) })
		nm, env2 := xarCppEnvAlloc(allocSym, env)
		return xarCppMvletBindLoop(
			alTail(vars),
			env2,
			stbl,
			alCons(nm, accN),
			alCons(isMut, accM),
			alCons(isUn, accU),
			func() any { if alTruthy(isWild) { return alCons(nm, accDisc) }; return accDisc }(),
		)
	}
}

// Check whether any boolean in a list is truthy.
func xarCppAnyTrueP(xs any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(alHead(xs)) {
		return true
	} else {
		return xarCppAnyTrueP(alTail(xs))
	}
}

// Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers.
func xarCppEmitVoidLines(nms any, pad any, acc any) any {
	if (nms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppEmitVoidLines(alTail(nms), pad, alCons(alCat(pad, "(void)", alHead(nms), ";\n"), acc))
	}
}

// Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects.
func xarCppEmitMvletDirect(nms any, muts any, unuses any, vars any, exprs any, pad any, acc any) any {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else if (nms == nil) {
		return xarCppEmitMvletDirect(
			nil,
			nil,
			nil,
			nil,
			alTail(exprs),
			pad,
			alCons(alCat(pad, "(void)(", xarIndentCont(alHead(exprs), pad), ");\n"), acc),
		)
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		isWild := (symbolp(sym) && alEqual(alStr(sym), "_"))
		e2 := xarIndentCont(alHead(exprs), pad)
		line := func() any {
			if alTruthy(isWild) {
				return alCat(pad, "(void)(", e2, ");\n")
			} else {
				mu := func() any { if alTruthy(alHead(unuses)) { return "[[maybe_unused]] " }; return "" }()
				cp := func() any { if alTruthy(alHead(muts)) { return "" }; return "const " }()
				if (alTruthy(alHead(muts)) && alEqual(alHead(exprs), "nullptr")) {
					return alCat(pad, mu, "AlVal ", alHead(nms), " = nullptr;\n")
				} else {
					return alCat(pad, mu, cp, "auto ", alHead(nms), " = ", e2, ";\n")
				}
			}
		}()
		return xarCppEmitMvletDirect(
			alTail(nms),
			alTail(muts),
			alTail(unuses),
			alTail(vars),
			alTail(exprs),
			pad,
			alCons(line, acc),
		)
	}
}

// Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`.
func xarCppScalarLitP(prod any) any {
	return ((prod == nil) || alEq(prod, true) || numberp(prod) || f64p(prod) || stringp(prod))
}

// Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability.
func xarCppEmitMvlet(vars any, prod any, lvl any, env any, stbl any) any {
	pad := xarCppIndent(lvl)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return alValues(env, stbl, xarCppEmitRetStr(xarCppRenderExpr(prod, env, stbl), "void", lvl, nil))
	} else if (alTail(vars) == nil) {
		sym, hasTy, ty := xarSplitLetLhs(alHead(vars))
		tyS := func() any { if alTruthy(hasTy) { return xarCppRenderType(ty, xarEnvKw(env), env, stbl) }; return nil }()
		isMut := xarCppSymMutInP(sym, stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		isUn := xarCppUnderPrefixedP(sym)
		nm, env2 := xarCppEnvAllocWild(sym, env)
		stbl2 := func() any { if ((!(alEqual(nm, "_"))) && stringp(tyS) && (!(stbl == nil))) { return alPut(stbl, alCat("__cpp_ltype_", nm), tyS) }; return stbl }()
		if (pairp(prod) && symbolp(alHead(prod)) && alEq(alHead(prod), alSym("values"))) {
			vargs := alTail(prod)
			e0 := func() any {
				if pairp(vargs) {
					if (!(tyS == nil)) {
						return xarCppRenderTypedExpr(alHead(vargs), tyS, env, stbl)
					} else {
						return xarCppRenderExpr(alHead(vargs), env, stbl)
					}
				} else if (!(tyS == nil)) {
					return xarCppRenderTypedExpr(nil, tyS, env, stbl)
				} else {
					return "nullptr"
				}
			}()
			extras := func() any {
				if (pairp(vargs) && pairp(alTail(vargs))) {
					return xarCppEmitMvletDirect(
						nil,
						nil,
						nil,
						nil,
						xarCppRenderExprList(alTail(vargs), env, stbl, nil),
						pad,
						nil,
					)
				} else {
					return ""
				}
			}()
			return alValues(env2, stbl2, alCat(xarCppEmitLetLine(nm, e0, tyS, isMut, isU, isUn, pad), extras))
		} else {
			rstr0 := func() any { if (!(tyS == nil)) { return xarCppRenderTypedExpr(prod, tyS, env, stbl) }; return xarCppRenderExpr(prod, env, stbl) }()
			noWrap := alOr(
				xarCppScalarLitP(prod),
				func() any {
					return (alEqual(rstr0, "{}") || alEqual(rstr0, "std::nullopt"))
				},
			)
			rstr := func() any { if alTruthy(noWrap) { return rstr0 }; return alCat("al_first_val(", rstr0, ")") }()
			return alValues(env2, stbl2, xarCppEmitLetLine(nm, rstr, tyS, isMut, isU, isUn, pad))
		}
	} else {
		nms, muts, unuses, discs, env2 := xarCppMvletBindLoop(vars, env, stbl, nil, nil, nil, nil)
		if (pairp(prod) &&
			symbolp(alHead(prod)) &&
			alEq(alHead(prod), alSym("values")) &&
			(xarProperListLen(alTail(prod)) >= xarProperListLen(nms))) {
			return alValues(env2, stbl, xarCppEmitMvletDirect(
				nms,
				muts,
				unuses,
				vars,
				xarCppRenderExprList(alTail(prod), env, stbl, nil),
				pad,
				nil,
			))
		} else {
			rawRhs := func() any { if alTruthy(xarCppCompoundFormP(prod)) { return xarCppRenderIifeRet(prod, xarCppTupleAlvalLoop(xarProperListLen(nms), nil), true, env, stbl) }; return xarCppRenderExpr(prod, env, stbl) }()
			rhs := xarIndentCont(rawRhs, pad)
			anyMut := xarCppAnyTrueP(muts)
			cPfx := func() any { if alTruthy(anyMut) { return "" }; return "const " }()
			voids := xarCppEmitVoidLines(discs, pad, nil)
			return alValues(env2, stbl, alCat(pad, cPfx, "auto [", stringJoin(nms, ", "), "] = ", rhs, ";\n", voids))
		}
	}
}

// Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte).
func xarCppWrappedParensLoop(s any, i any, last any, depth any, inStr any, esc any) any {
	if (i >= last) {
		return (depth == 1)
	} else {
		c := alAt(s, i)
		if alTruthy(inStr) {
			if alTruthy(esc) {
				return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, true, nil)
			} else if (c == 92) {
				return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, true, true)
			} else if (c == 34) {
				return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, nil, nil)
			} else {
				return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, true, nil)
			}
		} else if (c == 34) {
			return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, true, nil)
		} else if (c == 40) {
			return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, alWrap((depth + 1)), nil, nil)
		} else if (c == 41) {
			nd := alWrap((depth - 1))
			if (nd <= 0) {
				return nil
			} else {
				return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, nd, nil, nil)
			}
		} else {
			return xarCppWrappedParensLoop(s, alWrap((i + 1)), last, depth, nil, nil)
		}
	}
}

// Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers.
func xarCppStripOuterParens(s any) any {
	n := alLen(s)
	if ((n >= 2) &&
		(alAt(s, 0) == 40) &&
		(alAt(s, alWrap((n - 1))) == 41) &&
		alTruthy(xarCppWrappedParensLoop(s, 1, alWrap((n - 1)), 1, nil, nil))) {
		return xarCppStripOuterParens(alSub(s, 1, alWrap((n - 1))))
	} else {
		return s
	}
}

// Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time.
// local
func xarCppIfcondLoop(work any, mode any, stbl any, multiRet any, acc any) string {
	if (work == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarCppIfcondLoop(rem, mode, stbl, multiRet, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("stmts")) {
			return xarCppIfcondLoop(
				rem,
				mode,
				stbl,
				multiRet,
				alCons(xarCppRenderStmts(alAt(fr, 1), mode, alAt(fr, 2), alAt(fr, 3), stbl, multiRet, nil), acc),
			)
		} else if alEq(tag, alSym("stmt")) {
			e := alAt(fr, 1)
			lvl := alAt(fr, 2)
			env := alAt(fr, 3)
			ip := xarIfParts(e)
			if (!(ip == nil)) {
				return xarCppIfcondLoop(
					alCons([]any{alSym("if-chain"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl, true, env}, rem),
					mode,
					stbl,
					multiRet,
					acc,
				)
			} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
				return xarCppIfcondLoop(
					alCons([]any{alSym("cond-chain"), alTail(e), lvl, true, env}, rem),
					mode,
					stbl,
					multiRet,
					acc,
				)
			} else {
				return xarCppIfcondLoop(
					rem,
					mode,
					stbl,
					multiRet,
					alCons(xarCppRenderStmts([]any{e}, mode, lvl, env, stbl, multiRet, nil), acc),
				)
			}
		} else if alEq(tag, alSym("if-chain")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			isFirst := alAt(fr, 5)
			env := alAt(fr, 6)
			pad := xarCppIndent(lvl)
			cstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(tst, env, stbl)), pad)
			hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if (" }; return "} else if (" }(), cstr, ") {\n")
			eip := xarIfParts(els)
			after := func() any {
				if (!(eip == nil)) {
					return alCons([]any{alSym("if-chain"), alAt(eip, 0), alAt(eip, 1), alAt(eip, 2), lvl, nil, env}, rem)
				} else if ((els == nil) && alEqual(mode, "void")) {
					return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)
				} else if ((els == nil) && alEqual(mode, "ret-typed")) {
					return alCons([]any{
						alSym("raw"),
						alCat(pad, "} else {\n", xarCppEmitNilFallback(mode, alWrap((lvl + 1)), env, stbl, multiRet), pad, "}\n"),
					}, rem)
				} else {
					return alCons([]any{alSym("raw"), alCat(pad, "} else {\n")}, alCons([]any{alSym("stmt"), els, alWrap((lvl + 1)), env}, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)))
				}
			}()
			return xarCppIfcondLoop(
				alCons([]any{alSym("stmt"), thn, alWrap((lvl + 1)), env}, after),
				mode,
				stbl,
				multiRet,
				alCons(hdr, acc),
			)
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			isFirst := alAt(fr, 3)
			env := alAt(fr, 4)
			if (!pairp(clauses)) {
				tail := func() any {
					if (!(alEqual(mode, "void"))) {
						pad := xarCppIndent(lvl)
						if alTruthy(isFirst) {
							return xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet)
						} else {
							return alCat(pad, "} else {\n", xarCppEmitNilFallback(mode, alWrap((lvl + 1)), env, stbl, multiRet), pad, "}\n")
						}
					} else if alTruthy(isFirst) {
						return ""
					} else {
						return alCat(xarCppIndent(lvl), "}\n")
					}
				}()
				return xarCppIfcondLoop(
					rem,
					mode,
					stbl,
					multiRet,
					func() any { if (alLen(tail) == 0) { return acc }; return alCons(tail, acc) }(),
				)
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarCppIfcondLoop(
						alCons([]any{alSym("cond-chain"), crem, lvl, isFirst, env}, rem),
						mode,
						stbl,
						multiRet,
						acc,
					)
				} else {
					tst := alHead(cl)
					noBody := (alTail(cl) == nil)
					body := func() any { if alTruthy(noBody) { return []any{tst} }; return alTail(cl) }()
					isElse := ((alEq(tst, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
						(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true)))
					pad := xarCppIndent(lvl)
					bfr := func() any {
						if (pairp(body) && (alTail(body) == nil)) {
							return []any{
								alSym("stmt"),
								alHead(body),
								func() any { if (alTruthy(isElse) && alTruthy(isFirst)) { return lvl }; return alWrap((lvl + 1)) }(),
								env,
							}
						} else {
							return []any{
								alSym("stmts"),
								body,
								func() any { if (alTruthy(isElse) && alTruthy(isFirst)) { return lvl }; return alWrap((lvl + 1)) }(),
								env,
							}
						}
					}()
					if alTruthy(isElse) {
						if alTruthy(isFirst) {
							return xarCppIfcondLoop(alCons(bfr, rem), mode, stbl, multiRet, acc)
						} else {
							return xarCppIfcondLoop(
								alCons(bfr, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)),
								mode,
								stbl,
								multiRet,
								alCons(alCat(pad, "} else {\n"), acc),
							)
						}
					} else if alTruthy(noBody) {
						cv, env2 := xarCppEnvAlloc(alSym("xar_cond"), env)
						tstr := xarIndentCont(xarCppRenderExpr(tst, env, stbl), pad)
						tchk := func() any { if alTruthy(xarCppExprIsListP(tst, env, stbl)) { return alCat("!al_list_empty(", cv, ")") }; return alCat("al_truthy(", cv, ")") }()
						hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if (" }; return "} else if (" }(), "const auto ", cv, " = ", tstr, "; ", tchk, ") {\n")
						bstr := xarCppEmitRetStr(cv, mode, alWrap((lvl + 1)), multiRet)
						return xarCppIfcondLoop(
							alCons([]any{alSym("cond-chain"), crem, lvl, nil, env2}, rem),
							mode,
							stbl,
							multiRet,
							alCons(bstr, alCons(hdr, acc)),
						)
					} else {
						cstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(tst, env, stbl)), pad)
						hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if (" }; return "} else if (" }(), cstr, ") {\n")
						return xarCppIfcondLoop(
							alCons(bfr, alCons([]any{alSym("cond-chain"), crem, lvl, nil, env}, rem)),
							mode,
							stbl,
							multiRet,
							alCons(hdr, acc),
						)
					}
				}
			}
		}
	}
}

// Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains.
func xarCppRenderIfChain(tst any, thn any, els any, mode any, lvl any, env any, stbl any, isFirst any, multiRet any, acc any) any {
	return xarCppIfcondLoop(
		[]any{[]any{alSym("if-chain"), tst, thn, els, lvl, isFirst, env}},
		mode,
		stbl,
		multiRet,
		acc,
	)
}

// Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses.
func xarCppRenderCondChain(clauses any, mode any, lvl any, env any, stbl any, isFirst any, multiRet any, acc any) any {
	return xarCppIfcondLoop(
		[]any{[]any{alSym("cond-chain"), clauses, lvl, isFirst, env}},
		mode,
		stbl,
		multiRet,
		acc,
	)
}

// Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`.
func xarCppCaseKeysIntP(ks any, seen any) any {
	if (ks == nil) {
		return alValues(true, seen)
	} else if (!pairp(ks)) {
		return alValues(nil, seen)
	} else if (numberp(alHead(ks)) &&
		(alHead(ks) <= 9223372036854775807) &&
		(alHead(ks) >= -9223372036854775808) &&
		(!(alHas(seen, alStr(alHead(ks)))))) {
		return xarCppCaseKeysIntP(alTail(ks), alPut(seen, alStr(alHead(ks)), true))
	} else {
		return alValues(nil, seen)
	}
}

// Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`.
func xarCppCaseAllIntP(clauses any, seen any, hasKey any) any {
	if (!pairp(clauses)) {
		return hasKey
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarCppCaseAllIntP(alTail(clauses), seen, hasKey)
		} else {
			kpat := alHead(cl)
			if alTruthy(xarCaseDefaultP(kpat)) {
				return hasKey
			} else {
				keys := xarCaseKeys(kpat)
				ok, seen2 := xarCppCaseKeysIntP(keys, seen)
				if alTruthy(ok) {
					return xarCppCaseAllIntP(alTail(clauses), seen2, alOr(hasKey, func() any { return (!(keys == nil)) }))
				} else {
					return nil
				}
			}
		}
	}
}

// Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement.
func xarCppSwitchCaseLabels(ks any, pad any, acc any) any {
	if (!pairp(ks)) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppSwitchCaseLabels(
			alTail(ks),
			pad,
			alCons(alCat(pad, "case ", xarCppIntLit(alHead(ks)), ":\n"), acc),
		)
	}
}

// Split `(case ...)` clauses into non-default integer clauses and an optional default clause body.
func xarCppSplitCaseDefault(clauses any, acc any) (any, any, any) {
	if (!pairp(clauses)) {
		return reverse(acc), nil, nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarCppSplitCaseDefault(alTail(clauses), acc)
		} else if alTruthy(xarCaseDefaultP(alHead(cl))) {
			return reverse(acc), true, func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
		} else {
			return xarCppSplitCaseDefault(alTail(clauses), alCons(cl, acc))
		}
	}
}

// Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking.
func xarCppRenderSwitchClausesOpt(clauses any, mode any, lvl any, env any, stbl any, hasDef any, multiRet any, hitVar any, emitBreakDef any, acc any) any {
	if (!pairp(clauses)) {
		acc2 := func() any {
			if alTruthy(emitBreakDef) {
				return alCons(alCat(xarCppIndent(lvl), "default: break;\n"), acc)
			} else if ((!alTruthy(hasDef)) && (!(alEqual(mode, "void")))) {
				return alCons(alCat(xarCppIndent(lvl), "default: {\n", xarCppEmitNilFallback(mode, alWrap((lvl + 1)), env, stbl, multiRet), xarCppIndent(lvl), "}\n"), acc)
			} else {
				return acc
			}
		}()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarCppRenderSwitchClausesOpt(
				rem,
				mode,
				lvl,
				env,
				stbl,
				hasDef,
				multiRet,
				hitVar,
				emitBreakDef,
				acc,
			)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarCppIndent(lvl)
			pad1 := xarCppIndent(alWrap((lvl + 1)))
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarCppRenderSwitchClausesOpt(
					rem,
					mode,
					lvl,
					env,
					stbl,
					hasDef,
					multiRet,
					hitVar,
					emitBreakDef,
					acc,
				)
			} else if (alTruthy(isElse) && alTruthy(hasDef)) {
				return xarCppRenderSwitchClausesOpt(
					nil,
					mode,
					lvl,
					env,
					stbl,
					hasDef,
					multiRet,
					hitVar,
					emitBreakDef,
					acc,
				)
			} else {
				lbl := func() any { if alTruthy(isElse) { return alCat(pad, "default: {\n") }; return alCat(xarCppSwitchCaseLabels(keys, pad, nil), pad, "{\n") }()
				mark := func() any { if (hitVar == nil) { return "" }; return alCat(pad1, hitVar, " = true;\n") }()
				bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, multiRet, nil)
				brk := func() any { if alEqual(mode, "void") { return alCat(pad1, "break;\n") }; return "" }()
				arm := alCat(lbl, mark, bstr, brk, pad, "}\n")
				return xarCppRenderSwitchClausesOpt(
					func() any { if alTruthy(isElse) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					alOr(hasDef, func() any { return isElse }),
					multiRet,
					hitVar,
					emitBreakDef,
					alCons(arm, acc),
				)
			}
		}
	}
}

// Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key.
func xarCppCaseIfCond(kv any, keys any, acc any) any {
	if (!pairp(keys)) {
		return stringJoin(reverse(acc), " || ")
	} else {
		return xarCppCaseIfCond(
			kv,
			alTail(keys),
			alCons(alCat("al_equal(", kv, ", ", xarCppRenderQuote(alHead(keys)), ")"), acc),
		)
	}
}

// Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys.
func xarCppRenderCaseIfClauses(kv any, clauses any, mode any, lvl any, env any, stbl any, isFirst any, multiRet any, acc any) any {
	if (!pairp(clauses)) {
		if (!(alEqual(mode, "void"))) {
			pad := xarCppIndent(lvl)
			tail := func() any { if alTruthy(isFirst) { return xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet) }; return alCat(pad, "} else {\n", xarCppEmitNilFallback(mode, alWrap((lvl + 1)), env, stbl, multiRet), pad, "}\n") }()
			return bytesConcat(reverse(alCons(tail, acc)))
		} else if alTruthy(isFirst) {
			return bytesConcat(reverse(acc))
		} else {
			return bytesConcat(reverse(alCons(alCat(xarCppIndent(lvl), "}\n"), acc)))
		}
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarCppRenderCaseIfClauses(kv, rem, mode, lvl, env, stbl, isFirst, multiRet, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarCppIndent(lvl)
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarCppRenderCaseIfClauses(kv, rem, mode, lvl, env, stbl, isFirst, multiRet, acc)
			} else if alTruthy(isElse) {
				if alTruthy(isFirst) {
					return bytesConcat(reverse(alCons(xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, nil), acc)))
				} else {
					hdr := alCat(pad, "} else {\n")
					bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, multiRet, nil)
					return bytesConcat(reverse(alCons(alCat(pad, "}\n"), alCons(bstr, alCons(hdr, acc)))))
				}
			} else {
				cstr := xarCppCaseIfCond(kv, keys, nil)
				hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if (" }; return "} else if (" }(), cstr, ") {\n")
				bstr := xarCppRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, multiRet, nil)
				return xarCppRenderCaseIfClauses(
					kv,
					rem,
					mode,
					lvl,
					env,
					stbl,
					nil,
					multiRet,
					alCons(bstr, alCons(hdr, acc)),
				)
			}
		}
	}
}

// Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed).
func xarCppStaticIntKeyP(key any, kstr any, env any, stbl any) any {
	if numberp(key) {
		return true
	} else if (symbolp(key) && (!(stbl == nil))) {
		lt := xarCppResolveAlias(alGet(stbl, alCat("__cpp_ltype_", kstr)), env, stbl)
		return (alEqual(lt, "int64_t") ||
			alEqual(lt, "int32_t") ||
			alEqual(lt, "uint32_t") ||
			alEqual(lt, "uint64_t") ||
			alEqual(lt, "uint8_t"))
	} else {
		return nil
	}
}

// Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`.
func xarCppRenderCaseStmt(key any, clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pad := xarCppIndent(lvl)
	pad1 := xarCppIndent(alWrap((lvl + 1)))
	kstr := xarIndentCont(xarCppRenderExpr(key, env, stbl), pad)
	kv, env2 := xarCppEnvAlloc(alSym("xar_case_k"), env)
	if alTruthy(xarCppCaseAllIntP(clauses, map[any]any{}, nil)) {
		if alTruthy(xarCppStaticIntKeyP(key, kstr, env, stbl)) {
			return alCat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "switch (al_int(", kv, ")) {\n", xarCppRenderSwitchClausesOpt(
				clauses,
				mode,
				alWrap((lvl + 1)),
				env2,
				stbl,
				nil,
				multiRet,
				nil,
				nil,
				nil,
			), pad, "}\n")
		} else {
			intCls, hasDef, defBody := xarCppSplitCaseDefault(clauses, nil)
			if alEqual(mode, "void") {
				if alTruthy(hasDef) {
					hv, env3 := xarCppEnvAlloc(alSym("xar_case_hit"), env2)
					return alCat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "bool ", hv, " = false;\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xarCppRenderSwitchClausesOpt(
						intCls,
						mode,
						alWrap((lvl + 2)),
						env3,
						stbl,
						true,
						multiRet,
						hv,
						true,
						nil,
					), pad1, "}\n", pad, "}\n", pad, "if (!", hv, ") {\n", xarCppRenderStmts(defBody, mode, alWrap((lvl + 1)), env3, stbl, multiRet, nil), pad, "}\n")
				} else {
					return alCat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xarCppRenderSwitchClausesOpt(
						intCls,
						mode,
						alWrap((lvl + 2)),
						env2,
						stbl,
						true,
						multiRet,
						nil,
						true,
						nil,
					), pad1, "}\n", pad, "}\n")
				}
			} else {
				return alCat(pad, "const auto ", kv, " = ", kstr, ";\n", pad, "if (al_is_int(", kv, ")) {\n", pad1, "switch (al_int(", kv, ")) {\n", xarCppRenderSwitchClausesOpt(
					intCls,
					mode,
					alWrap((lvl + 2)),
					env2,
					stbl,
					true,
					multiRet,
					nil,
					true,
					nil,
				), pad1, "}\n", pad, "}\n", func() any { if alTruthy(hasDef) { return xarCppRenderStmts(defBody, mode, lvl, env2, stbl, multiRet, nil) }; return xarCppEmitNilFallback(mode, lvl, env2, stbl, multiRet) }())
			}
		}
	} else {
		return alCat(pad, "const auto ", kv, " = ", kstr, ";\n", xarCppRenderCaseIfClauses(kv, clauses, mode, lvl, env2, stbl, true, multiRet, nil))
	}
}

// Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains.
func xarCppRenderMatchStmt(scrut any, clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pad := xarCppIndent(lvl)
	sstr := xarIndentCont(xarCppRenderExpr(scrut, env, stbl), pad)
	isAdt := xarMatchAdtInP(clauses, env, stbl)
	mv, env2 := xarCppEnvAlloc(alSym("xar_m"), env)
	slt := func() any { if (symbolp(scrut) && (!(stbl == nil))) { return alGet(stbl, alCat("__cpp_ltype_", sstr)) }; return nil }()
	stbl1 := func() any { if stringp(slt) { return alPut(stbl, alCat("__cpp_ltype_", mv), slt) }; return stbl }()
	stbl2 := func() any { if ((!(stbl1 == nil)) && alTruthy(xarCppExprIsListP(scrut, env, stbl))) { return alPut(stbl1, alCat("__cpp_is_list_", mv), true) }; return stbl1 }()
	mstr := xarCppRenderMatchClauses(mv, clauses, mode, lvl, env2, stbl2, isAdt, multiRet)
	bindS := func() any { if (!(alTruthy(xarStrContainsP(mstr, mv)))) { return alCat(pad, "(void)(", sstr, ");\n") }; return alCat(pad, "const auto ", mv, " = ", sstr, ";\n") }()
	return alCat(bindS, mstr)
}

// Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`.
func xarCppRenderRecvMatchStmt(clauses any, mode any, lvl any, env any, stbl any, multiRet any) any {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(clauses, nil)
	pad := xarCppIndent(lvl)
	isAdt := xarMatchAdtInP(pcls, env, stbl)
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarCppEnvAlloc(alSym("xar_msg"), env)
		return alCat(pad, "const auto ", mv, " = al_recv(); // recv-match\n", func() any { if (pcls == nil) { return xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet) }; return xarCppRenderMatchClauses(mv, pcls, mode, lvl, env2, stbl, isAdt, multiRet) }())
	} else {
		msgv, env1 := xarCppEnvAlloc(alSym("xar_msg"), env)
		mv, env2 := xarCppEnvAlloc(alSym("xar_m"), env1)
		tstr := xarCppRenderExpr(toE, env, stbl)
		pad1 := xarCppIndent(alWrap((lvl + 1)))
		astr := xarCppRenderStmts(abody, mode, alWrap((lvl + 1)), env1, stbl, multiRet, nil)
		mstr := func() any { if (pcls == nil) { return xarCppEmitNilFallback(mode, alWrap((lvl + 1)), env, stbl, multiRet) }; return xarCppRenderMatchClauses(mv, pcls, mode, alWrap((lvl + 1)), env2, stbl, isAdt, multiRet) }()
		return alCat(pad, "const auto ", msgv, " = al_recv_timeout(", tstr, "); // recv-match\n", pad, "if (al_is_null(", msgv, ")) {\n", astr, pad, "} else {\n", func() any { if (pcls == nil) { return "" }; return alCat(pad1, "const auto ", mv, " = al_at_c<1>(", msgv, ");\n") }(), mstr, pad, "}\n")
	}
}

// Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode.
func xarCppRenderStmts(stmts any, mode any, lvl any, env any, stbl any, multiRet any, acc any) any {
	if (!pairp(stmts)) {
		return bytesConcat(reverse(alCons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)))
	} else {
		cur := alHead(stmts)
		rem := alTail(stmts)
		if pairp(rem) {
			s1 := func() any {
				if alTruthy(xarStmtNeedsBlockP(cur, true)) {
					pad := xarCppIndent(lvl)
					return alCat(pad, "{\n", xarCppRenderStmts([]any{cur}, "void", alWrap((lvl + 1)), env, stbl, nil, nil), pad, "}\n")
				} else {
					return xarCppRenderStmts([]any{cur}, "void", lvl, env, stbl, nil, nil)
				}
			}()
			return xarCppRenderStmts(rem, mode, lvl, env, stbl, multiRet, alCons(s1, acc))
		} else if (pairp(cur) && symbolp(alHead(cur))) {
			hn := alStr(alHead(cur))
			args := alTail(cur)
			if alEqual(hn, "progn") {
				if (args == nil) {
					return bytesConcat(reverse(alCons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)))
				} else {
					return xarCppRenderStmts(args, mode, lvl, env, stbl, multiRet, acc)
				}
			} else if alEqual(hn, "with-arena") {
				pad := xarCppIndent(lvl)
				cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
				return bytesConcat(reverse(alCons(alCat(pad, "// with-arena\n", xarCppRenderStmts(cbody, mode, lvl, env, stbl, multiRet, nil)), acc)))
			} else if (alTruthy(xarStrEq2(hn, "let", "par-let")) && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				isPar := alEqual(hn, "par-let")
				pad := xarCppIndent(lvl)
				if (!alTruthy(xarProperListP(bnds))) {
					return xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, acc)
				} else {
					pbnds, env2, stbl2 := xarCppLetPrepLoop(bnds, body, env, env, stbl, nil)
					cmt := func() any { if alTruthy(isPar) { return alCat(pad, "// par-let\n") }; return "" }()
					bstr := alCat(cmt, xarCppEmitLetBnds(pbnds, lvl, nil))
					return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, alCons(bstr, acc))
				}
			} else if (alEqual(hn, "let*") && pairp(args)) {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarCppRenderStmts(body, mode, lvl, env, stbl, multiRet, acc)
				} else {
					env2, stbl2, bstr := xarCppLetstarEmitLoop(bnds, body, lvl, env, stbl, nil)
					return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, alCons(bstr, acc))
				}
			} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(alTail(args))) {
				vars := alHead(args)
				prod := alHead(alTail(args))
				body := func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }()
				env2, stbl2, bstr := xarCppEmitMvlet(vars, prod, lvl, env, stbl)
				return xarCppRenderStmts(body, mode, lvl, env2, stbl2, multiRet, alCons(bstr, acc))
			} else if alEqual(hn, "if") {
				n := xarProperListLen(args)
				if (n < 2) {
					return bytesConcat(reverse(alCons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)))
				} else {
					tst := alHead(args)
					thn := alHead(alTail(args))
					els := func() any { if (n >= 3) { return alHead(alTail(alTail(args))) }; return nil }()
					s := xarCppRenderIfChain(tst, thn, els, mode, lvl, env, stbl, true, multiRet, nil)
					return bytesConcat(reverse(alCons(s, acc)))
				}
			} else if alEqual(hn, "cond") {
				return bytesConcat(reverse(alCons(xarCppRenderCondChain(args, mode, lvl, env, stbl, true, multiRet, nil), acc)))
			} else if alEqual(hn, "->>") {
				return xarCppRenderStmts([]any{xarDesugarThread(args, env)}, mode, lvl, env, stbl, multiRet, acc)
			} else if (alEqual(hn, "case") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarCppRenderCaseStmt(alHead(args), alTail(args), mode, lvl, env, stbl, multiRet), acc)))
			} else if (alEqual(hn, "match") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarCppRenderMatchStmt(alHead(args), alTail(args), mode, lvl, env, stbl, multiRet), acc)))
			} else if (alEqual(hn, "recv-match") && pairp(args)) {
				return bytesConcat(reverse(alCons(xarCppRenderRecvMatchStmt(args, mode, lvl, env, stbl, multiRet), acc)))
			} else if alEqual(hn, "error") {
				pad := xarCppIndent(lvl)
				vals := xarCppRenderExprList(args, env, stbl, nil)
				argS := alListHeadOr(vals, "\"error\"")
				return bytesConcat(reverse(alCons(alCat(pad, "throw std::runtime_error(al_str(", argS, "));\n"), acc)))
			} else if (alEqual(hn, "setq") && (xarProperListLen(args) == 2) && symbolp(alHead(args))) {
				pad := xarCppIndent(lvl)
				vnm := xarCppEnvLookup(alStr(alHead(args)), env, stbl)
				val := xarIndentCont(xarCppRenderExpr(alHead(alTail(args)), env, stbl), pad)
				asgn := alCat(pad, vnm, " = ", val, ";\n")
				tail := func() any { if alEqual(mode, "void") { return "" }; return alCat(pad, "return ", vnm, ";\n") }()
				return bytesConcat(reverse(alCons(alCat(asgn, tail), acc)))
			} else if (alEqual(hn, "while") && pairp(args)) {
				pad := xarCppIndent(lvl)
				cstr := xarIndentCont(xarCppStripOuterParens(xarCppRenderCond(alHead(args), env, stbl)), pad)
				bstr := xarCppRenderStmts(alTail(args), "void", alWrap((lvl + 1)), env, stbl, nil, nil)
				loopS := alCat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n")
				tail := func() any { if alEqual(mode, "void") { return "" }; return xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet) }()
				return bytesConcat(reverse(alCons(alCat(loopS, tail), acc)))
			} else if alEqual(hn, "catch-return") {
				pad := xarCppIndent(lvl)
				cap_2 := xarCppCapRef(stbl)
				cbody := func() any { if (args == nil) { return []any{nil} }; return args }()
				stblAny := alPut(xarCppStblInFn(stbl), "__cpp_cur_ret_ty", nil)
				bstr := xarCppRenderStmts(cbody, "ret", alWrap((lvl + 1)), env, stblAny, nil, nil)
				call := alCat("al_catch_return(", cap_2, "() -> AlVal {\n", bstr, pad, "})")
				return bytesConcat(reverse(alCons(xarCppEmitRetStr(call, mode, lvl, multiRet), acc)))
			} else if alEqual(hn, "return-val") {
				pad := xarCppIndent(lvl)
				vstr := func() any { if (args == nil) { return "nullptr" }; return xarIndentCont(xarCppRenderExpr(alHead(args), env, stbl), pad) }()
				return bytesConcat(reverse(alCons(alCat(pad, "al_return_val(", vstr, ");\n"), acc)))
			} else if alEqual(hn, "values") {
				rtyCur := func() any { if ((!alTruthy(multiRet)) || (stbl == nil)) { return nil }; return xarCppResolveAlias(alGet(stbl, "__cpp_cur_ret_ty"), env, stbl) }()
				tupEts := xarCppTupleElemTys(rtyCur)
				vals := func() any { if (alTruthy(multiRet) && (!(tupEts == nil))) { return xarCppRenderTupleArgs(args, tupEts, env, stbl, nil) }; return xarCppRenderExprList(args, env, stbl, nil) }()
				n := xarProperListLen(vals)
				pad := xarCppIndent(lvl)
				if alEqual(mode, "void") {
					return bytesConcat(reverse(alCons(alCat(pad, "(void)al_values(", xarIndentCont(stringJoin(vals, ", "), pad), ");\n"), acc)))
				} else if (n == 0) {
					return bytesConcat(reverse(alCons(xarCppEmitNilFallback(mode, lvl, env, stbl, multiRet), acc)))
				} else if (n == 1) {
					return bytesConcat(reverse(alCons(alCat(pad, "return ", xarIndentCont(alHead(vals), pad), ";\n"), acc)))
				} else if alTruthy(multiRet) {
					return bytesConcat(reverse(alCons(alCat(pad, "return std::make_tuple(", xarIndentCont(stringJoin(vals, ", "), pad), ");\n"), acc)))
				} else {
					return bytesConcat(reverse(alCons(alCat(pad, "return al_values(", xarIndentCont(stringJoin(vals, ", "), pad), ");\n"), acc)))
				}
			} else {
				estr := func() any { if alEqual(mode, "void") { return xarCppRenderExpr(cur, env, stbl) }; return xarCppRenderRetExpr(cur, env, stbl) }()
				return bytesConcat(reverse(alCons(xarCppEmitRetStr(estr, mode, lvl, multiRet), acc)))
			}
		} else {
			estr := func() any { if alEqual(mode, "void") { return xarCppRenderExpr(cur, env, stbl) }; return xarCppRenderRetExpr(cur, env, stbl) }()
			return bytesConcat(reverse(alCons(xarCppEmitRetStr(estr, mode, lvl, multiRet), acc)))
		}
	}
}

// Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection.
func xarCppRawParamNamesLoop(ps any, isMacro any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			sym, _, _, _, _ := xarSplitTypedParam(alHead(alTail(ps)))
			return reverse(alCons(func() any { if symbolp(sym) { return alStr(sym) }; return "_" }(), acc))
		} else {
			return reverse(acc)
		}
	} else if pairp(ps) {
		sym, _, _, _, _ := xarSplitTypedParam(alHead(ps))
		return xarCppRawParamNamesLoop(
			alTail(ps),
			isMacro,
			alCons(func() any { if symbolp(sym) { return alStr(sym) }; return "_" }(), acc),
		)
	} else if symbolp(ps) {
		return reverse(alCons(alStr(ps), acc))
	} else {
		return reverse(acc)
	}
}

// Check whether any type expression in a list mentions a template parameter in `tpset`.
func xarTyListMentionsTpsetP(xs any, tpset any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xarTyMentionsTpsetP(alHead(xs), tpset)) {
		return true
	} else {
		return xarTyListMentionsTpsetP(alTail(xs), tpset)
	}
}

// Check whether a raw type expression mentions any template type parameter in `tpset`, used by
// C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
// do not block template argument deduction.
func xarTyMentionsTpsetP(ty any, tpset any) bool {
	if (tpset == nil) {
		return nil
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alHas(tpset, nm)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if alTruthy(xarStrEq2(hn, "fn", "function")) {
			args := alTail(ty)
			return ((pairp(args) && alTruthy(xarTyListMentionsTpsetP(alHead(args), tpset))) ||
				(pairp(args) &&
					pairp(alTail(args)) &&
					alTruthy(xarTyMentionsTpsetP(alHead(alTail(args)), tpset))))
		} else {
			return xarTyListMentionsTpsetP(alTail(ty), tpset)
		}
	} else if pairp(ty) {
		return xarTyListMentionsTpsetP(ty, tpset)
	} else {
		return nil
	}
}

// Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
// it references an enclosing template parameter so callers can pass lambdas directly.
func xarCppRenderParamType(ty any, kw any, env any, stbl any) string {
	if alTruthy(xarT21BorTypeP(ty)) {
		return xarT21BorViewCpp(ty, kw, env, stbl)
	} else {
		base := xarCppRenderType(ty, kw, env, stbl)
		tpset := xarEffTpset(nil, stbl)
		if (alTruthy(xarTyIsFnP(ty)) && (!(tpset == nil)) && alTruthy(xarTyMentionsTpsetP(ty, tpset))) {
			return alCat("std::type_identity_t<", base, ">")
		} else {
			return base
		}
	}
}

// Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees.
func xarCppRecordParamTypes(pnames any, ptypes any, stbl any) any {
	if ((pnames == nil) || (ptypes == nil)) {
		return stbl
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		return xarCppRecordParamTypes(
			alTail(pnames),
			alTail(ptypes),
			func() any { if (stringp(ty) && (!(alEqual(nm, "_")))) { return func() any { if (alEqual(ty, "AlVal") || alEqual(ty, "auto")) { return alPut(stbl, alCat("__cpp_vty_", nm), ty) }; return alPut(alPut(stbl, alCat("__cpp_ltype_", nm), ty), alCat("__cpp_vty_", nm), ty) }() }; return stbl }(),
		)
	}
}

// Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors.
func xarCppRecordParamLists(pnames any, rawParams any, isMacro any, env any, stbl any) any {
	if ((pnames == nil) || (rawParams == nil)) {
		return stbl
	} else if (pairp(rawParams) &&
		symbolp(alHead(rawParams)) &&
		alEqual(stringDowncase(alStr(alHead(rawParams))), "&rest")) {
		nm := alHead(pnames)
		if alEqual(nm, "_") {
			return stbl
		} else {
			return alPut(stbl, alCat("__cpp_is_list_", nm), true)
		}
	} else if pairp(rawParams) {
		_, hasTy, ty, _, _ := xarSplitTypedParam(alHead(rawParams))
		nm := alHead(pnames)
		st2 := func() any { if ((!(alEqual(nm, "_"))) && alTruthy(hasTy) && alTruthy(xarCppAlienTyIsListP(ty, env, stbl))) { return alPut(stbl, alCat("__cpp_is_list_", nm), true) }; return stbl }()
		return xarCppRecordParamLists(alTail(pnames), alTail(rawParams), isMacro, env, st2)
	} else if (symbolp(rawParams) && alTruthy(isMacro)) {
		nm := alHead(pnames)
		if alEqual(nm, "_") {
			return stbl
		} else {
			return alPut(stbl, alCat("__cpp_is_list_", nm), true)
		}
	} else {
		return stbl
	}
}

// Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
// tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
// emitting unnamed types for `_`.
func xarCppFmtParams(pnames any, ptypes any, hasRest any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isLast := (alTail(pnames) == nil)
		restTy := func() any { if ((ty == nil) || alEqual(ty, "auto")) { return "AlVal" }; return ty }()
		entry := func() any {
			if (alTruthy(hasRest) && alTruthy(isLast)) {
				return alCat("const std::vector<", restTy, ">&", func() any { if alEqual(nm, "_") { return "" }; return alCat(" ", nm) }())
			} else if alEqual(nm, "_") {
				return ty
			} else {
				return alCat(ty, " ", nm)
			}
		}()
		return xarCppFmtParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares.
func xarCppFmtParamsDefLoop(pnames any, ptypes any, raws any, hasRest any, usedSyms any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		raw := func() any { if pairp(raws) { return alHead(raws) }; return "_" }()
		remR := func() any { if pairp(raws) { return alTail(raws) }; return nil }()
		isLast := (alTail(pnames) == nil)
		restTy := func() any { if ((ty == nil) || alEqual(ty, "auto")) { return "AlVal" }; return ty }()
		isUnused := ((!(alEqual(nm, "_"))) && (!(usedSyms == nil)) && (!(alHas(usedSyms, raw))))
		mu := func() any { if alTruthy(isUnused) { return "[[maybe_unused]] " }; return "" }()
		elideWild := (alEqual(nm, "_") && ((usedSyms == nil) || (!(alHas(usedSyms, raw)))))
		entry := func() any {
			if (alTruthy(hasRest) && alTruthy(isLast)) {
				return alCat(func() any { if alTruthy(elideWild) { return "" }; return mu }(), "const std::vector<", restTy, ">&", func() any { if alTruthy(elideWild) { return "" }; return alCat(" ", nm) }())
			} else if alTruthy(elideWild) {
				return ty
			} else {
				return alCat(mu, ty, " ", nm)
			}
		}()
		return xarCppFmtParamsDefLoop(
			alTail(pnames),
			alTail(ptypes),
			remR,
			hasRest,
			usedSyms,
			alCons(entry, acc),
		)
	}
}

// Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`.
func xarCppFmtParamsDef(pnames any, ptypes any, rawParams any, hasRest any, usedSyms any, isMacro any) any {
	raws := xarCppRawParamNamesLoop(rawParams, isMacro, nil)
	return xarCppFmtParamsDefLoop(pnames, ptypes, raws, hasRest, usedSyms, nil)
}

// Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2.
func xarCppClausesValuesArity(clauses any, isMatch any) any {
	if (!pairp(clauses)) {
		return 0
	} else {
		cl := alHead(clauses)
		a := func() any {
			if (!pairp(cl)) {
				return 0
			} else if alTruthy(isMatch) {
				_, _, _, b := xarSplitMatchClause(cl)
				return xarCppBodyValuesArity(b)
			} else if pairp(alTail(cl)) {
				return xarCppBodyValuesArity(alTail(cl))
			} else {
				return 0
			}
		}()
		if (a >= 2) {
			return a
		} else {
			return xarCppClausesValuesArity(alTail(clauses), isMatch)
		}
	}
}

// Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`).
func xarCppExprValuesArity(e any) any {
	if (!(pairp(e) && symbolp(alHead(e)))) {
		return 0
	} else {
		hn := alStr(alHead(e))
		args := alTail(e)
		if alEqual(hn, "values") {
			return xarProperListLen(args)
		} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
			if (pairp(args) && pairp(alTail(args))) {
				return xarCppBodyValuesArity(alTail(args))
			} else {
				return 0
			}
		} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
			if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
				return xarCppBodyValuesArity(alTail(alTail(args)))
			} else {
				return 0
			}
		} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
			return xarCppBodyValuesArity(args)
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 2)) {
			a1 := xarCppExprValuesArity(alHead(alTail(args)))
			if (a1 >= 2) {
				return a1
			} else if pairp(alTail(alTail(args))) {
				return xarCppExprValuesArity(alHead(alTail(alTail(args))))
			} else {
				return 0
			}
		} else if alEqual(hn, "cond") {
			return xarCppClausesValuesArity(args, nil)
		} else if (alEqual(hn, "case") && pairp(args)) {
			return xarCppClausesValuesArity(alTail(args), nil)
		} else if (alEqual(hn, "match") && pairp(args)) {
			return xarCppClausesValuesArity(alTail(args), true)
		} else {
			return 0
		}
	}
}

// Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return.
func xarCppRenderDefunProto(form any, kindTag any, env0 any, stbl any) any {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	cm := xarEnvCurmod(env0)
	fnName := xarCppFnNameFor(fnRaw, cm, kw)
	modCtx := xarEnvToModCtx(env0)
	if (!((params == nil) || pairp(params) || symbolp(params))) {
		return ""
	} else {
		tvars, tpset0 := xarCppDisambigTparams(tparams, kw, env0, stbl, nil)
		tpset := xarT12TpsetWithLens(tpset0, lenvs)
		bounds := xarTparamBounds(tparams, xarHdrConstraints(alHead(alTail(form))), nil)
		evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
		stblTp := xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
		tdecl := func() any {
			if (!(xarT15Where(alHead(alTail(form))) == nil)) {
				return xarT15CppTparamsDecl(alHead(alTail(form)), tvars, bounds, env0, stblTp, kw, tpset)
			} else if alTruthy(xarAnyBoundsP(bounds)) {
				return xarCppTparamsDeclB(tvars, bounds, env0, stbl, kw, nil, nil)
			} else {
				return xarCppFmtTparamsDeclOpts(tvars, true, nil)
			}
		}()
		hasRet, rawRet, _, _, _, _, _, body := xarSplitDefunPartsEv(rest, evset)
		retTyExpr, _, _ := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx) }; return alValues(nil, nil, nil) }()
		pnames, ptypes, hasRest, _, _, env1 := xarCppBindParams(params, alEqual(kindTag, "macro"), env0, stblTp)
		inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarCppBodyValuesArity(body) }()
		retAnn := func() any {
			if alTruthy(hasRet) {
				return xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblTp, tpset)
			} else if (inferredMv >= 2) {
				return xarCppTupleAlvalLoop(inferredMv, nil)
			} else {
				return "AlVal"
			}
		}()
		pstr := xarCppFmtParams(pnames, ptypes, hasRest, nil)
		return alCat(tdecl, "[[nodiscard]] ", retAnn, " ", fnName, "(", pstr, ");\n")
	}
}

// Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline.
func xarCppCollectQqRefsIn(expr any, depth any, want any, acc any) any {
	if (!pairp(expr)) {
		return acc
	} else {
		a := alHead(expr)
		if (symbolp(a) &&
			(alEq(a, alSym("unquote")) || alEq(a, alSym("unquote-splicing"))) &&
			pairp(alTail(expr))) {
			if (depth == 1) {
				return xarCppCollectFormRefsIn(alHead(alTail(expr)), want, acc)
			} else {
				return xarCppCollectQqRefsIn(alHead(alTail(expr)), alWrap((depth - 1)), want, acc)
			}
		} else if (symbolp(a) && alEq(a, alSym("quasiquote")) && pairp(alTail(expr))) {
			return xarCppCollectQqRefsIn(alHead(alTail(expr)), alWrap((depth + 1)), want, acc)
		} else if pairp(a) {
			return xarCppCollectQqRefsIn(alTail(expr), depth, want, xarCppCollectQqRefsIn(a, depth, want, acc))
		} else {
			return xarCppCollectQqRefsIn(alTail(expr), depth, want, acc)
		}
	}
}

// Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline.
func xarCppCollectFormRefsIn(expr any, want any, acc any) any {
	if pairp(expr) {
		a := alHead(expr)
		if symbolp(a) {
			if alEq(a, alSym("quote")) {
				return acc
			} else if alEq(a, alSym("quasiquote")) {
				if pairp(alTail(expr)) {
					return xarCppCollectQqRefsIn(alHead(alTail(expr)), 1, want, acc)
				} else {
					return acc
				}
			} else {
				s := alStr(a)
				acc1 := func() any { if (((want == nil) || alHas(want, s)) && (!(alHas(acc, s)))) { return alPut(acc, s, true) }; return acc }()
				return xarCppCollectFormRefsIn(alTail(expr), want, acc1)
			}
		} else if pairp(a) {
			return xarCppCollectFormRefsIn(alTail(expr), want, xarCppCollectFormRefsIn(a, want, acc))
		} else {
			return xarCppCollectFormRefsIn(alTail(expr), want, acc)
		}
	} else if symbolp(expr) {
		s := alStr(expr)
		if (((want == nil) || alHas(want, s)) && (!(alHas(acc, s)))) {
			return alPut(acc, s, true)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)).
func xarCppCollectFormRefs(expr any, acc any) any {
	return xarCppCollectFormRefsIn(expr, nil, acc)
}

// Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil).
func xarCppCollectMutsAndUsed(expr any, want any, muts any, used any) any {
	if pairp(expr) {
		a := alHead(expr)
		if symbolp(a) {
			if alEq(a, alSym("quote")) {
				return alValues(muts, used)
			} else if alEq(a, alSym("quasiquote")) {
				if ((!(want == nil)) && pairp(alTail(expr))) {
					return alValues(muts, xarCppCollectQqRefsIn(alHead(alTail(expr)), 1, want, used))
				} else {
					return alValues(muts, used)
				}
			} else if (alEq(a, alSym("setq")) && pairp(alTail(expr)) && symbolp(alHead(alTail(expr)))) {
				sv := alStr(alHead(alTail(expr)))
				m1 := func() any { if alHas(muts, sv) { return muts }; return alPut(muts, sv, true) }()
				u1 := func() any { if ((!(want == nil)) && alHas(want, sv) && (!(alHas(used, sv)))) { return alPut(used, sv, true) }; return used }()
				u2 := func() any { if ((!(want == nil)) && alHas(want, "setq") && (!(alHas(u1, "setq")))) { return alPut(u1, "setq", true) }; return u1 }()
				return xarCppCollectMutsAndUsed(alTail(alTail(expr)), want, m1, u2)
			} else {
				u1 := func() any {
					if (!(want == nil)) {
						s := alStr(a)
						if (alHas(want, s) && (!(alHas(used, s)))) {
							return alPut(used, s, true)
						} else {
							return used
						}
					} else {
						return used
					}
				}()
				return xarCppCollectMutsAndUsed(alTail(expr), want, muts, u1)
			}
		} else if pairp(a) {
			m1, u1 := xarCppCollectMutsAndUsed(a, want, muts, used)
			return xarCppCollectMutsAndUsed(alTail(expr), want, m1, u1)
		} else {
			return xarCppCollectMutsAndUsed(alTail(expr), want, muts, used)
		}
	} else if ((!(want == nil)) && symbolp(expr)) {
		s := alStr(expr)
		if (alHas(want, s) && (!(alHas(used, s)))) {
			return alValues(muts, alPut(used, s, true))
		} else {
			return alValues(muts, used)
		}
	} else {
		return alValues(muts, used)
	}
}

// Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration.
func xarCppIsFnOrMacroP(f any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				symbolp(alHead(f)),
				func() any {
					return alAnd(
						(xarProperListLen(f) >= 3),
						func() any {
							return alOr(
								alAnd(
									(alEq(alHead(f), alSym("def")) ||
										alEq(alHead(f), alSym("defun")) ||
										alEq(alHead(f), alSym("def-")) ||
										alEq(alHead(f), alSym("defun-local"))),
									func() any {
										return xarFnHdrP(alHead(alTail(f)))
									},
								),
								func() any {
									return (alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`.
func xarCppFnFormInfo(f any) (any, any) {
	if (!alTruthy(xarCppIsFnOrMacroP(f))) {
		return nil, nil
	} else {
		hn := alHead(f)
		if alEq(hn, alSym("defmacro")) {
			return alStr(alHead(alTail(f))), "macro"
		} else {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			return fraw, func() any { if (alEq(hn, alSym("def-")) || alEq(hn, alSym("defun-local"))) { return "local" }; return "pub" }()
		}
	}
}

// Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes.
func xarCppCollectStructFwdsLoop(forms any, idx any, lastTy any, env any, stbl any, acc any) any {
	if (forms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) &&
			pairp(alTail(f)) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(f)))
			kw := xarEnvKw(env)
			cm := xarEnvCurmod(env)
			cname := xarCppDeclPascal(snameRaw, cm, stbl, kw)
			if (!(alEqual(alGet(lastTy, cname), idx))) {
				return xarCppCollectStructFwdsLoop(rem, alWrap((idx + 1)), lastTy, env, stbl, acc)
			} else {
				tvars, _ := xarCppDisambigTparams(tparams, kw, env, stbl, []any{cname})
				tdecl := xarCppFmtTparamsDecl(tvars, nil)
				return xarCppCollectStructFwdsLoop(
					rem,
					alWrap((idx + 1)),
					lastTy,
					env,
					stbl,
					alCons(alCat(tdecl, "struct ", cname, ";\n"), acc),
				)
			}
		} else {
			return xarCppCollectStructFwdsLoop(rem, alWrap((idx + 1)), lastTy, env, stbl, acc)
		}
	}
}

// Collect forward declarations and the set of forward-declared C++ function names in O(N).
func xarCppCollectFwdDeclsLoop(forms any, idx any, lastVal any, wantFns any, seenRefs any, env any, stbl any, acc any, fwdSet any) (any, any) {
	if (forms == nil) {
		return func() any { if (acc == nil) { return "" }; return alCat(bytesConcat(reverse(acc)), "\n") }(), fwdSet
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		skipSeen := (pairp(f) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("export")) || alEq(alHead(f), alSym("import"))))
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		fraw, ktag := xarCppFnFormInfo(f)
		cn := func() any { if (fraw == nil) { return nil }; return xarCppFnNameFor(fraw, cm, kw) }()
		isSurv := func() any { if (fraw == nil) { return true }; return alEqual(alGet(lastVal, cn), idx) }()
		needsFwd := alAnd(
			(!(fraw == nil)),
			func() any {
				return alAnd(isSurv, func() any { return alHas(seenRefs, fraw) })
			},
		)
		proto := func() any { if alTruthy(needsFwd) { return xarCppRenderDefunProto(f, ktag, env, stbl) }; return "" }()
		hasP := (alLen(proto) > 0)
		acc2 := func() any { if alTruthy(hasP) { return alCons(proto, acc) }; return acc }()
		fwd2 := func() any { if alTruthy(hasP) { return alPut(fwdSet, cn, true) }; return fwdSet }()
		seen2 := func() any { if (alTruthy(skipSeen) || (!alTruthy(isSurv))) { return seenRefs }; return xarCppCollectFormRefsIn(f, wantFns, seenRefs) }()
		return xarCppCollectFwdDeclsLoop(
			rem,
			alWrap((idx + 1)),
			lastVal,
			wantFns,
			seen2,
			env,
			stbl,
			acc2,
			fwd2,
		)
	}
}

// Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`.
func xarCppRenderDefunEnv(form any, kindTag any, env0 any, stbl any) any {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	cm := xarEnvCurmod(env0)
	fnName := xarCppFnNameFor(fnRaw, cm, kw)
	modCtx := xarEnvToModCtx(env0)
	fwdFns := alGet(stbl, "__cpp_fwd_fns")
	wasFwd := ((!(fwdFns == nil)) && alHas(fwdFns, fnName))
	tvars, tpset0 := xarCppDisambigTparams(tparams, kw, env0, stbl, nil)
	tpset := xarT12TpsetWithLens(tpset0, lenvs)
	bounds := xarTparamBounds(tparams, xarHdrConstraints(alHead(alTail(form))), nil)
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	stblTp := xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
	tdecl := func() any {
		if (!(xarT15Where(alHead(alTail(form))) == nil)) {
			return xarT15CppTparamsDecl(alHead(alTail(form)), tvars, bounds, env0, stblTp, kw, tpset)
		} else if alTruthy(xarAnyBoundsP(bounds)) {
			return xarCppTparamsDeclB(tvars, bounds, env0, stbl, kw, nil, nil)
		} else {
			return xarCppFmtTparamsDeclOpts(tvars, (!alTruthy(wasFwd)), nil)
		}
	}()
	if (!((params == nil) || pairp(params) || symbolp(params))) {
		return alCat("inline const auto ", fnName, " = ", xarCppRenderExpr(params, env0, stbl), ";\n\n")
	} else {
		hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
		retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx) }; return alValues(nil, nil, nil) }()
		pnames, ptypes, hasRest, paramReqs, uniqPs, env1 := xarCppBindParams(params, alEqual(kindTag, "macro"), env0, stblTp)
		isMac := alEqual(kindTag, "macro")
		reqs := xarAppendFast(paramReqs, reqs0)
		ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
		wantPs := func() any { if (params == nil) { return nil }; return xarCppParamRawSet(params, isMac, map[any]any{}) }()
		muts0, used0 := xarCppCollectMutsAndUsed(body, wantPs, map[any]any{}, map[any]any{})
		muts := func() any { if (alLen(mapKeys(muts0)) == 0) { return nil }; return muts0 }()
		stblIn := alPut(alPut(xarCppStblInFn(stblTp), "__cpp_muts", muts), "__cpp_cur_ret_ty", nil)
		stblFn0 := xarCppRecordParamTypes(pnames, ptypes, stblIn)
		stblFn := xarCppRecordParamLists(pnames, params, isMac, env1, stblFn0)
		inferredMv := func() any { if alTruthy(hasRet) { return 0 }; return xarCppBodyValuesArity(body) }()
		multiRet := alOr(
			alAnd(hasRet, func() any { return xarCppMultiRetTyP(retTyExpr) }),
			func() any {
				return (inferredMv >= 2)
			},
		)
		retAnn := func() any {
			if alTruthy(hasRet) {
				return xarCppRenderRetTypeTp(retTyExpr, kw, env1, stblFn, tpset)
			} else if (inferredMv >= 2) {
				return xarCppTupleAlvalLoop(inferredMv, nil)
			} else {
				return "AlVal"
			}
		}()
		retMode := func() any { if (alEqual(retAnn, "AlVal") || (alLen(retAnn) == 0)) { return "ret" }; return "ret-typed" }()
		stblBody := func() any { if alEqual(retMode, "ret-typed") { return alPut(stblFn, "__cpp_cur_ret_ty", retAnn) }; return alPut(stblFn, "__cpp_cur_ret_ty", nil) }()
		uniqAll := func() any { if (alTruthy(hasRet) && alTruthy(xarTyIsUniqueP(retTyExpr))) { return xarAppendFast(uniqPs, []any{alCat("-> ", alStr(retTyExpr))}) }; return uniqPs }()
		capS := func() any {
			if alTruthy(hasCap) {
				return xarFmtCapSpec(capSpec)
			} else if (!(evars == nil)) {
				return stringJoin(evars, " ")
			} else {
				return nil
			}
		}()
		kindCmt := func() any {
			if alEqual(kindTag, "local") {
				return "// local\n"
			} else if alTruthy(isMac) {
				return "// macro\n"
			} else {
				return ""
			}
		}()
		capCmt := func() any { if (capS == nil) { return "" }; return alCat("// effects: ", xarCppSanitizeComment(capS, nil), "\n") }()
		uniqCmt := func() any { if (uniqAll == nil) { return "" }; return alCat("// !unique: ", xarCppSanitizeComment(stringJoin(uniqAll, ", "), nil), "\n") }()
		used1 := func() any { if ((wantPs == nil) || (reqs == nil)) { return used0 }; return xarCppCollectFormRefsIn(reqs, wantPs, used0) }()
		used2 := func() any { if ((wantPs == nil) || (ens == nil)) { return used1 }; return xarCppCollectFormRefsIn(ens, wantPs, used1) }()
		usedSyms := func() any { if ((wantPs == nil) || (decs == nil)) { return used2 }; return xarCppCollectFormRefsIn(decs, wantPs, used2) }()
		decS := xarCppRenderContractComments(decs, "decreases", env1, stblFn, nil)
		reqS := xarCppRenderContractAsserts(reqs, "requires", env1, stblFn, nil)
		pstr := xarCppFmtParamsDef(pnames, ptypes, params, hasRest, usedSyms, isMac)
		bstr := func() any {
			if (ens == nil) {
				return xarCppRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil)
			} else if alTruthy(multiRet) {
				return alCat(xarCppRenderContractComments(ens, "ensures", env1, stblFn, nil), xarCppRenderStmts(body, retMode, 1, env1, stblBody, multiRet, nil))
			} else {
				resNm, envEns := xarCppEnvAlloc(alSym("result"), env1)
				stblEns := func() any { if (stringp(retAnn) && (!(alEqual(retAnn, "AlVal")))) { return alPut(stblFn, alCat("__cpp_ltype_", resNm), retAnn) }; return stblFn }()
				resBind := func() any { if (pairp(body) && (alTail(body) == nil) && (!alTruthy(xarCppCompoundFormP(alHead(body))))) { return alCat("  const ", retAnn, " ", resNm, " = ", xarCppRenderRetExpr(alHead(body), env1, stblBody), ";\n") }; return alCat("  const ", retAnn, " ", resNm, " = [&]() -> ", retAnn, " {\n", xarCppRenderStmts(body, retMode, 2, env1, stblBody, nil, nil), "  }();\n") }()
				return alCat(resBind, xarCppRenderContractAsserts(ens, "ensures", envEns, stblEns, nil), "  return ", resNm, ";\n")
			}
		}()
		return alCat(kindCmt, capCmt, uniqCmt, tdecl, "[[nodiscard]] ", retAnn, " ", fnName, "(", pstr, ") {\n", decS, reqS, bstr, "}\n\n")
	}
}

// Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`).
func xarCppPrepStructFields(fields any, env any, stbl any, kw any, tpset any, boxSet any, accFn any, accPn any, accT any, seenF any) (any, any, any) {
	if (!pairp(fields)) {
		return reverse(accFn), reverse(accPn), reverse(accT)
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fbase := xarCppSanitizeIdent(alStr(fsym), kw)
		fnm := func() any { if alHas(seenF, fbase) { return xarMangleFresh(fbase, 2, seenF, seenF) }; return fbase }()
		pnm := fnm
		stblB := func() any { if ((boxSet == nil) || (stbl == nil)) { return stbl }; return alPut(stbl, "__cpp_box_types", boxSet) }()
		fty := func() any { if alTruthy(hasTy) { return xarCppRenderTypeTp(ty, kw, env, stblB, tpset) }; return "AlVal" }()
		return xarCppPrepStructFields(
			alTail(fields),
			env,
			stbl,
			kw,
			tpset,
			boxSet,
			alCons(fnm, accFn),
			alCons(pnm, accPn),
			alCons(fty, accT),
			alPut(seenF, fnm, true),
		)
	}
}

// Format C++20 struct member declarations as 2-space indented `Type field;` lines.
func xarCppStructFieldLines(fnames any, ftypes any, acc any) any {
	if (fnames == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarCppStructFieldLines(
			alTail(fnames),
			alTail(ftypes),
			alCons(alCat("  ", alHead(ftypes), " ", alHead(fnames), ";\n"), acc),
		)
	}
}

// Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors.
func xarCppCtorInits(pnames any, acc any) any {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarCppCtorInits(alTail(pnames), alCons(alCat("std::move(", alHead(pnames), ")"), acc))
	}
}

// Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined.
func xarCppRenderDefstructEnv(form any, env any, stbl any, fwdTypes any, boxSet any) any {
	_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	slow := stringDowncase(snameRaw)
	cname := xarCppDeclPascal(snameRaw, cm, stbl, kw)
	wasFwd := ((!(fwdTypes == nil)) && alHas(fwdTypes, slow))
	tvars, tpset := xarCppDisambigTparams(tparams, kw, env, stbl, []any{cname})
	tdecl := xarCppFmtTparamsDeclOpts(tvars, (!alTruthy(wasFwd)), nil)
	tdeclCtor := xarCppFmtTparamsDecl(tvars, nil)
	tuse := xarCppFmtTparamsUse(tvars)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	fields := xarStructFieldsCtx(
		form,
		stblTp,
		func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
		xarEnvToModCtx(env),
	)
	bset := alPut(func() any { if (boxSet == nil) { return map[any]any{} }; return boxSet }(), slow, true)
	fnames, pnames, ftypes := xarCppPrepStructFields(fields, env, stblTp, kw, tpset, bset, nil, nil, nil, map[any]any{})
	sdef := func() any { if (fnames == nil) { return alCat(tdecl, "struct ", cname, " {};\n\n") }; return alCat(tdecl, "struct ", cname, " {\n", xarCppStructFieldLines(fnames, ftypes, nil), "};\n\n") }()
	makeRaw := alCat("make-", snameRaw)
	userHasMake := (!(alGet(xarEnvRmap(env), makeRaw) == nil))
	makeFn := xarCppSanitizeIdent(makeRaw, kw)
	ctor := func() any { if alTruthy(userHasMake) { return "" }; return alCat(tdeclCtor, "[[nodiscard]] inline ", cname, tuse, " ", makeFn, "(", xarCppCtorParams(pnames, ftypes, nil), ") {\n", "  return ", cname, tuse, "{", xarCppCtorInits(pnames, nil), "};\n", "}\n\n") }()
	return alCat(sdef, ctor)
}

// Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation.
func xarCppDataDeclNames(variants any, tname any, cm any, stbl any, kw any, singleSame any, acc any) any {
	if (variants == nil) {
		return alCons(tname, acc)
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vname0 := xarCppDeclPascal(vraw, cm, stbl, kw)
		vname := func() any { if ((!alTruthy(singleSame)) && alEqual(vname0, tname)) { return alCat(vname0, "Variant") }; return vname0 }()
		return xarCppDataDeclNames(
			alTail(variants),
			tname,
			cm,
			stbl,
			kw,
			singleSame,
			alCons(vname, alCons(vname0, acc)),
		)
	}
}

// Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types).
func xarCppTyRefsSetP(ty any, tset any) any {
	if (tset == nil) {
		return nil
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alHas(tset, nm)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if alHas(tset, hn) {
			return true
		} else if (alEqual(hn, "?") || alEqual(hn, "tuple") || alEqual(hn, "pair") || alEqual(hn, "struct")) {
			return xarCppTyListRefsSetP(alTail(ty), tset)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether any type expression in a list references a type in `tset`.
func xarCppTyListRefsSetP(tys any, tset any) any {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xarCppTyRefsSetP(alHead(tys), tset)) {
		return true
	} else {
		return xarCppTyListRefsSetP(alTail(tys), tset)
	}
}

// Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`.
func xarCppCollectTyRefs(ty any, candSet any, acc any) any {
	if (candSet == nil) {
		return acc
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		if alHas(candSet, nm) {
			return alPut(acc, nm, true)
		} else {
			return acc
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		a1 := func() any { if alHas(candSet, hn) { return alPut(acc, hn, true) }; return acc }()
		return xarCppCollectTyListRefs(alTail(ty), candSet, a1)
	} else {
		return acc
	}
}

// Collect type references across a list of type expressions.
func xarCppCollectTyListRefs(tys any, candSet any, acc any) any {
	if (!pairp(tys)) {
		return acc
	} else {
		return xarCppCollectTyListRefs(alTail(tys), candSet, xarCppCollectTyRefs(alHead(tys), candSet, acc))
	}
}

// Collect type references from a list of struct/variant field descriptors.
func xarCppCollectFieldsTyRefs(fields any, candSet any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		return xarCppCollectFieldsTyRefs(
			alTail(fields),
			candSet,
			func() any { if alTruthy(hasTy) { return xarCppCollectTyRefs(ty, candSet, acc) }; return acc }(),
		)
	}
}

// Collect type references across all variants of a `(data ...)` / `(deftype ...)` form.
func xarCppCollectVariantsTyRefs(vs any, candSet any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		v := alHead(vs)
		return xarCppCollectVariantsTyRefs(
			alTail(vs),
			candSet,
			func() any { if pairp(v) { return xarCppCollectFieldsTyRefs(alTail(v), candSet, acc) }; return acc }(),
		)
	}
}

// Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT).
func xarCppFieldsRefSelfP(fields any, tlow any) any {
	if (!pairp(fields)) {
		return nil
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		if (alTruthy(hasTy) && alTruthy(xarCppTyRefsSetP(ty, alPut(map[any]any{}, tlow, true)))) {
			return true
		} else {
			return xarCppFieldsRefSelfP(alTail(fields), tlow)
		}
	}
}

// Test whether any variant of an ADT is self-recursive.
func xarCppDataIsSelfRecP(variants any, tlow any) any {
	if (!pairp(variants)) {
		return nil
	} else {
		v := alHead(variants)
		if (pairp(v) && alTruthy(xarCppFieldsRefSelfP(alTail(v), tlow))) {
			return true
		} else {
			return xarCppDataIsSelfRecP(alTail(variants), tlow)
		}
	}
}

// Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`.
func xarCppDataVariantTypes(variants any, tname any, tvars any, cm any, stbl any, kw any, singleSame any, acc any) any {
	if (variants == nil) {
		return reverse(acc)
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vname0 := xarCppDeclPascal(vraw, cm, stbl, kw)
		vname := func() any { if ((!alTruthy(singleSame)) && alEqual(vname0, tname)) { return alCat(vname0, "Variant") }; return vname0 }()
		tuse := xarCppFmtTparamsUse(tvars)
		return xarCppDataVariantTypes(
			alTail(variants),
			tname,
			tvars,
			cm,
			stbl,
			kw,
			singleSame,
			alCons(alCat(vname, tuse), acc),
		)
	}
}

// Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs.
func xarCppRenderDataFwdDecls(variants any, tname any, tvars any, cm any, stbl any, kw any, singleSame any, acc any) any {
	if (variants == nil) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vname0 := xarCppDeclPascal(vraw, cm, stbl, kw)
		vname := func() any { if ((!alTruthy(singleSame)) && alEqual(vname0, tname)) { return alCat(vname0, "Variant") }; return vname0 }()
		tdecl := xarCppFmtTparamsDeclOpts(tvars, true, nil)
		return xarCppRenderDataFwdDecls(
			alTail(variants),
			tname,
			tvars,
			cm,
			stbl,
			kw,
			singleSame,
			alCons(alCat(tdecl, "struct ", vname, ";\n"), acc),
		)
	}
}

// Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition.
func xarCppRenderDataVariants(variants any, env any, tname any, tvars any, tpset any, stbl any, kw any, singleSame any, withDefs any, boxSet any, acc any) any {
	if (variants == nil) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vname0 := xarCppDeclPascal(vraw, xarEnvCurmod(env), stbl, kw)
		vname := func() any { if ((!alTruthy(singleSame)) && alEqual(vname0, tname)) { return alCat(vname0, "Variant") }; return vname0 }()
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		tdecl := xarCppFmtTparamsDeclOpts(tvars, withDefs, nil)
		fnames, _, ftypes := xarCppPrepStructFields(fields, env, stbl, kw, tpset, boxSet, nil, nil, nil, map[any]any{})
		vdef := func() any { if (fnames == nil) { return alCat(tdecl, "struct ", vname, " {};\n\n") }; return alCat(tdecl, "struct ", vname, " {\n", xarCppStructFieldLines(fnames, ftypes, nil), "};\n\n") }()
		return xarCppRenderDataVariants(
			alTail(variants),
			env,
			tname,
			tvars,
			tpset,
			stbl,
			kw,
			singleSame,
			withDefs,
			boxSet,
			alCons(vdef, acc),
		)
	}
}

// Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty).
func xarCppRenderDataEnv(form any, env any, stbl any, fwdTypes any, boxSet any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	tlow := stringDowncase(tnameRaw)
	tname := xarCppDeclPascal(tnameRaw, cm, stbl, kw)
	vs := alTail(alTail(form))
	singleSame := alAnd(
		pairp(vs),
		func() any {
			return alAnd(
				(alTail(vs) == nil),
				func() any {
					return func() any {
						v0 := alHead(vs)
						vraw := func() any { if pairp(v0) { return alStr(alHead(v0)) }; return alStr(v0) }()
						return alEqual(xarCppDeclPascal(vraw, cm, stbl, kw), tname)
					}()
				},
			)
		},
	)
	declNames := xarCppDataDeclNames(vs, tname, cm, stbl, kw, singleSame, nil)
	wasFwd := ((!(fwdTypes == nil)) && alHas(fwdTypes, tlow))
	tvars, tpset := xarCppDisambigTparams(tparams, kw, env, stbl, declNames)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	tdeclDef := xarCppFmtTparamsDeclOpts(tvars, true, nil)
	isRec := alAnd(
		(!alTruthy(singleSame)),
		func() any {
			return alAnd((!(vs == nil)), func() any { return xarCppDataIsSelfRecP(vs, tlow) })
		},
	)
	vtypes := xarCppDataVariantTypes(vs, tname, tvars, cm, stbl, kw, singleSame, nil)
	bset := alPut(func() any { if (boxSet == nil) { return map[any]any{} }; return boxSet }(), tlow, true)
	aliasDef := func() any {
		if alTruthy(singleSame) {
			return ""
		} else if (vtypes == nil) {
			return alCat(tdeclDef, "using ", tname, " = std::monostate;\n\n")
		} else {
			return alCat(tdeclDef, "using ", tname, " = std::variant<", stringJoin(vtypes, ", "), ">;\n\n")
		}
	}()
	if alTruthy(wasFwd) {
		return xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, nil, bset, nil)
	} else if alTruthy(isRec) {
		return alCat(xarCppRenderDataFwdDecls(vs, tname, tvars, cm, stbl, kw, singleSame, nil), aliasDef, xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, nil, bset, nil))
	} else {
		return alCat(xarCppRenderDataVariants(vs, env, tname, tvars, tpset, stblTp, kw, singleSame, true, bset, nil), aliasDef)
	}
}

// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias.
func xarCppRenderTypeAliasEnv(form any, env any, stbl any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	cname := xarCppDeclPascal(tnameRaw, xarEnvCurmod(env), stbl, kw)
	tvars, tpset := xarCppDisambigTparams(tparams, kw, env, stbl, []any{cname})
	tdecl := xarCppFmtTparamsDeclOpts(tvars, true, nil)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	rhs := xarCppRenderTypeTp(alHead(alTail(alTail(form))), kw, env, stblTp, tpset)
	return alCat(tdecl, "using ", cname, " = ", rhs, ";\n\n")
}

// Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments.
func xarCppRenderImport(args any, kw any) any {
	if ((args == nil) || (!symbolp(alHead(args)))) {
		return ""
	} else {
		mraw := alStr(alHead(args))
		ns := xarCppFmtModPath(mraw, kw)
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(args), nil, nil, nil, nil)
		if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
			return alCat("// using ", xarCppSanitizeComment(alCat(ns, "::{", stringJoin(xarExportNames(onlys, nil), ", "), "}"), nil), "\n")
		} else if alTruthy(hasAl) {
			return alCat("// namespace ", xarCppSanitizeComment(alCat(xarCppSanitizeIdent(alStr(alias), kw), " = ", ns), nil), "  (import ", xarCppSanitizeComment(mraw, nil), ")\n")
		} else {
			return alCat("// using namespace ", xarCppSanitizeComment(ns, nil), "  (import ", xarCppSanitizeComment(mraw, nil), ")\n")
		}
	}
}

// Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope.
func xarCppScopeLastDefs(forms any, idx any, env any, stbl any, lastVal any, lastTy any, allTys any, rawVals any) (any, any, any, any) {
	if (forms == nil) {
		return lastVal, lastTy, allTys, rawVals
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarCppScopeLastDefs(rem, alWrap((idx + 1)), env, stbl, lastVal, lastTy, allTys, rawVals)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if alTruthy(xarCppIsFnOrMacroP(f)) {
				fraw, _ := xarCppFnFormInfo(f)
				cn := xarCppFnNameFor(fraw, cm, kw)
				return xarCppScopeLastDefs(
					rem,
					alWrap((idx + 1)),
					env,
					stbl,
					alPut(lastVal, cn, idx),
					lastTy,
					allTys,
					alPut(rawVals, fraw, true),
				)
			} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				raw := alStr(alHead(alTail(f)))
				vn := xarCppSanitizeIdent(raw, kw)
				return xarCppScopeLastDefs(
					rem,
					alWrap((idx + 1)),
					env,
					stbl,
					alPut(lastVal, vn, idx),
					lastTy,
					allTys,
					alPut(rawVals, raw, true),
				)
			} else if ((alTruthy(xarStrEq2(hn, "struct", "defstruct")) ||
					alTruthy(xarStrEq2(hn, "data", "deftype")) ||
					alEqual(hn, "type") ||
					alEqual(hn, "newtype")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				cn := xarCppDeclPascal(traw, cm, stbl, kw)
				tlow := stringDowncase(traw)
				return xarCppScopeLastDefs(
					rem,
					alWrap((idx + 1)),
					env,
					stbl,
					lastVal,
					alPut(lastTy, cn, idx),
					func() any { if alEqual(hn, "type") { return allTys }; return alPut(allTys, tlow, true) }(),
					rawVals,
				)
			} else {
				return xarCppScopeLastDefs(rem, alWrap((idx + 1)), env, stbl, lastVal, lastTy, allTys, rawVals)
			}
		}
	}
}

// Collect raw names of functions, macros, and `defvar`s directly defined inside a module body.
func xarCppModLocalVals(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if alTruthy(xarCppIsFnOrMacroP(f)) {
			fraw, _ := xarCppFnFormInfo(f)
			return xarCppModLocalVals(rem, alPut(acc, fraw, true))
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("defvar")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xarCppModLocalVals(rem, alPut(acc, alStr(alHead(alTail(f))), true))
		} else {
			return xarCppModLocalVals(rem, acc)
		}
	}
}

// Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`.
func xarCppExprRefsOuterP(expr any, outerVals any, localVals any) any {
	if symbolp(expr) {
		s := alStr(expr)
		return (alHas(outerVals, s) && (!(alHas(localVals, s))))
	} else if (!pairp(expr)) {
		return nil
	} else if (symbolp(alHead(expr)) &&
		(alEq(alHead(expr), alSym("quote")) || alEq(alHead(expr), alSym("quasiquote")))) {
		return nil
	} else {
		return alOr(
			xarCppExprRefsOuterP(alHead(expr), outerVals, localVals),
			func() any {
				return xarCppExprRefsOuterP(alTail(expr), outerVals, localVals)
			},
		)
	}
}

// Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`.
func xarCppModRefsOuterP(modBody any, rawVals any) any {
	if (alLen(mapKeys(rawVals)) == 0) {
		return nil
	} else {
		lvals := xarCppModLocalVals(modBody, map[any]any{})
		return xarCppExprRefsOuterP(modBody, rawVals, lvals)
	}
}

// Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`).
func xarCppTypeDeclFormP(f any) any {
	return alAnd(
		pairp(f),
		func() any {
			return alAnd(
				symbolp(alHead(f)),
				func() any {
					return func() any {
						hn := alStr(alHead(f))
						flen := xarProperListLen(f)
						return alOr(
							alAnd(
								alOr(
									xarStrEq2(hn, "struct", "defstruct"),
									func() any {
										return xarStrEq2(hn, "data", "deftype")
									},
								),
								func() any {
									return ((flen >= 2) &&
										(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f)))))))
								},
							),
							func() any {
								return ((alEqual(hn, "type") || alEqual(hn, "newtype")) &&
									(flen >= 3) &&
									(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f)))))))
							},
						)
					}()
				},
			)
		},
	)
}

// Collect type references from an impl's member parameter and return annotations for C++20 forward decls.
func xarCppImplTyRefsLoop(ds any, allTys any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		params, hasRet, ret := xarDefSigParts(alHead(ds))
		a1 := xarCppCollectFieldsTyRefs(params, allTys, acc)
		a2 := func() any { if alTruthy(hasRet) { return xarCppCollectTyRefs(ret, allTys, a1) }; return a1 }()
		return xarCppImplTyRefsLoop(alTail(ds), allTys, a2)
	}
}

// Identify sibling `struct`/`data` types referenced before their definition (including top-level types
// used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
func xarCppFindFwdTypes(forms any, idx any, lastTy any, allTys any, defined any, env any, stbl any, needFwd any) any {
	if (forms == nil) {
		return needFwd
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import")) {
			return xarCppFindFwdTypes(
				rem,
				alWrap((idx + 1)),
				lastTy,
				allTys,
				defined,
				xarCppEnvApplyImport(env, f, stbl),
				stbl,
				needFwd,
			)
		} else if alTruthy(xarImplFormP(f)) {
			traw, ty := xarImplHdr(f)
			tkey := xarResolveTraitKeyEnv(traw, env, stbl)
			tmod := xarTraitKeyMod(tkey, stbl)
			hoisted := (((cm == nil) && (!(tmod == nil))) ||
				(alEqual(cm, tmod) && (!(xarTraitFormOf(tkey, stbl) == nil))))
			nf2 := func() any {
				if alTruthy(hoisted) {
					refs := xarCppImplTyRefsLoop(xarImplMembers(f), allTys, xarCppCollectTyRefs(ty, allTys, map[any]any{}))
					return xarCppMarkUndefRefs(mapKeys(refs), map[any]any{}, "", needFwd)
				} else {
					return needFwd
				}
			}()
			return xarCppFindFwdTypes(rem, alWrap((idx + 1)), lastTy, allTys, defined, env, stbl, nf2)
		} else if (!alTruthy(xarCppTypeDeclFormP(f))) {
			return xarCppFindFwdTypes(rem, alWrap((idx + 1)), lastTy, allTys, defined, env, stbl, needFwd)
		} else {
			hn := alStr(alHead(f))
			_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
			cn := xarCppDeclPascal(traw, cm, stbl, kw)
			tlow := stringDowncase(traw)
			if (!(alEqual(alGet(lastTy, cn), idx))) {
				return xarCppFindFwdTypes(rem, alWrap((idx + 1)), lastTy, allTys, defined, env, stbl, needFwd)
			} else {
				refs := func() any {
					if alTruthy(xarStrEq2(hn, "struct", "defstruct")) {
						fields := xarStructFieldsCtx(f, stbl, map[any]any{}, xarEnvToModCtx(env))
						return xarCppCollectFieldsTyRefs(fields, allTys, map[any]any{})
					} else if alTruthy(xarStrEq2(hn, "data", "deftype")) {
						return xarCppCollectVariantsTyRefs(alTail(alTail(f)), allTys, map[any]any{})
					} else if (alEqual(hn, "type") || alEqual(hn, "newtype")) {
						return xarCppCollectTyRefs(alHead(alTail(alTail(f))), allTys, map[any]any{})
					} else {
						return map[any]any{}
					}
				}()
				nf2 := xarCppMarkUndefRefs(mapKeys(refs), defined, tlow, needFwd)
				return xarCppFindFwdTypes(
					rem,
					alWrap((idx + 1)),
					lastTy,
					allTys,
					alPut(defined, tlow, true),
					env,
					stbl,
					nf2,
				)
			}
		}
	}
}

// Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`.
func xarCppMarkUndefRefs(ks any, defined any, selfLow any, needFwd any) any {
	if (ks == nil) {
		return needFwd
	} else {
		k := alHead(ks)
		return xarCppMarkUndefRefs(
			alTail(ks),
			defined,
			selfLow,
			func() any { if (alEqual(k, selfLow) || alHas(defined, k)) { return needFwd }; return alPut(needFwd, k, true) }(),
		)
	}
}

// Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition.
func xarCppEmitFwdTypesLoop(forms any, idx any, lastTy any, needFwd any, env any, stbl any, acc any) any {
	if (forms == nil) {
		if (acc == nil) {
			return ""
		} else {
			return alCat(bytesConcat(reverse(acc)), "\n")
		}
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if (!alTruthy(xarCppTypeDeclFormP(f))) {
			return xarCppEmitFwdTypesLoop(rem, alWrap((idx + 1)), lastTy, needFwd, env, stbl, acc)
		} else {
			hn := alStr(alHead(f))
			_, traw, tparams := xarSplitTypeHdr(alHead(alTail(f)))
			cn := xarCppDeclPascal(traw, cm, stbl, kw)
			tlow := stringDowncase(traw)
			if ((!(alEqual(alGet(lastTy, cn), idx))) || (!(alHas(needFwd, tlow)))) {
				return xarCppEmitFwdTypesLoop(rem, alWrap((idx + 1)), lastTy, needFwd, env, stbl, acc)
			} else if alTruthy(xarStrEq2(hn, "struct", "defstruct")) {
				tvars, _ := xarCppDisambigTparams(tparams, kw, env, stbl, []any{cn})
				tdecl := xarCppFmtTparamsDeclOpts(tvars, true, nil)
				return xarCppEmitFwdTypesLoop(
					rem,
					alWrap((idx + 1)),
					lastTy,
					needFwd,
					env,
					stbl,
					alCons(alCat(tdecl, "struct ", cn, ";\n"), acc),
				)
			} else if alTruthy(xarStrEq2(hn, "data", "deftype")) {
				vs := alTail(alTail(f))
				singleSame := alAnd(
					pairp(vs),
					func() any {
						return alAnd(
							(alTail(vs) == nil),
							func() any {
								return func() any {
									v0 := alHead(vs)
									vraw := func() any { if pairp(v0) { return alStr(alHead(v0)) }; return alStr(v0) }()
									return alEqual(xarCppDeclPascal(vraw, cm, stbl, kw), cn)
								}()
							},
						)
					},
				)
				declNames := xarCppDataDeclNames(vs, cn, cm, stbl, kw, singleSame, nil)
				tvars, _ := xarCppDisambigTparams(tparams, kw, env, stbl, declNames)
				tdecl := xarCppFmtTparamsDeclOpts(tvars, true, nil)
				vtypes := xarCppDataVariantTypes(vs, cn, tvars, cm, stbl, kw, singleSame, nil)
				vfwds := xarCppRenderDataFwdDecls(vs, cn, tvars, cm, stbl, kw, singleSame, nil)
				alias := func() any {
					if alTruthy(singleSame) {
						return ""
					} else if (vtypes == nil) {
						return alCat(tdecl, "using ", cn, " = std::monostate;\n")
					} else {
						return alCat(tdecl, "using ", cn, " = std::variant<", stringJoin(vtypes, ", "), ">;\n")
					}
				}()
				return xarCppEmitFwdTypesLoop(
					rem,
					alWrap((idx + 1)),
					lastTy,
					needFwd,
					env,
					stbl,
					alCons(alCat(vfwds, alias), acc),
				)
			} else {
				return xarCppEmitFwdTypesLoop(rem, alWrap((idx + 1)), lastTy, needFwd, env, stbl, acc)
			}
		}
	}
}

// Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs).
func xarCppPartitionScope(forms any, idx any, rawVals any, p1 any, p2 any, splitMods any) (any, any, any) {
	if (forms == nil) {
		return reverse(p1), reverse(p2), splitMods
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		isPair := (pairp(f) && symbolp(alHead(f)))
		hn := func() any { if alTruthy(isPair) { return alStr(alHead(f)) }; return "" }()
		flen := func() any { if alTruthy(isPair) { return xarProperListLen(f) }; return 0 }()
		isMod := alAnd(
			isPair,
			func() any {
				return (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f))))
			},
		)
		if alTruthy(isMod) {
			if alTruthy(xarCppModRefsOuterP(alTail(alTail(f)), rawVals)) {
				return xarCppPartitionScope(
					rem,
					alWrap((idx + 1)),
					rawVals,
					alCons(alCons(idx, f), p1),
					alCons(alCons(idx, f), p2),
					alPut(splitMods, idx, true),
				)
			} else {
				return xarCppPartitionScope(rem, alWrap((idx + 1)), rawVals, alCons(alCons(idx, f), p1), p2, splitMods)
			}
		} else if (alTruthy(xarCppTypeDeclFormP(f)) ||
			alTruthy(xarTraitFormP(f)) ||
			(alTruthy(isPair) &&
				(alEqual(hn, "import") ||
					alEqual(hn, "export") ||
					alEqual(hn, "extern-c") ||
					alEqual(hn, "export-c")))) {
			return xarCppPartitionScope(rem, alWrap((idx + 1)), rawVals, alCons(alCons(idx, f), p1), p2, splitMods)
		} else {
			return xarCppPartitionScope(rem, alWrap((idx + 1)), rawVals, p1, alCons(alCons(idx, f), p2), splitMods)
		}
	}
}

// Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point).
func xarCppDiffSets(ks any, defined any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xarCppDiffSets(
			alTail(ks),
			defined,
			func() any { if alHas(defined, k) { return acc }; return alPut(acc, k, true) }(),
		)
	}
}

// Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half.
func xarCppRenderModuleP1(form any, env any, stbl any, annotate any, docmap any, docPfx any) (any, any) {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	kw := xarEnvKw(env)
	ns := xarCppFmtModPath(mname, kw)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarCppEnvEmpty(stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarCppEnvSeedTopDefs(body, menv0)
	lastVal, lastTy, allTys, rawVals := xarCppScopeLastDefs(
	body,
	0,
	menv,
	stbl,
	map[any]any{},
	map[any]any{},
	map[any]any{},
	map[any]any{},
)
	mp1, mp2, msplit := xarCppPartitionScope(body, 0, rawVals, nil, nil, map[any]any{})
	needFwd := xarCppFindFwdTypes(body, 0, lastTy, allTys, map[any]any{}, menv, stbl, map[any]any{})
	typeFwds := xarCppEmitFwdTypesLoop(body, 0, lastTy, needFwd, menv, stbl, nil)
	menv1, mp1Str, msplitSt := xarCppRenderPass1(
	mp1,
	lastTy,
	allTys,
	needFwd,
	map[any]any{},
	msplit,
	map[any]any{},
	stbl,
	annotate,
	menv,
	docmap,
	docPfx,
	nil,
)
	p1Inner := alCat(typeFwds, mp1Str)
	p1Code := func() any { if (alLen(p1Inner) == 0) { return "" }; return alCat("namespace ", ns, " {\n\n", p1Inner, "}  // namespace ", ns, "\n\n") }()
	state := []any{ns, body, menv1, lastVal, mp2, msplit, msplitSt, docPfx, (alLen(p1Code) > 0)}
	return p1Code, state
}

// Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls.
func xarCppRenderPass1(items any, lastTy any, allTys any, fwdTypes any, defined any, splitMods any, splitStates any, stbl any, annotate any, env any, docmap any, docPfx any, acc any) (any, any, any) {
	if (items == nil) {
		return env, bytesConcat(reverse(acc)), splitStates
	} else {
		item := alHead(items)
		idx := alHead(item)
		f := alTail(item)
		rem := alTail(items)
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return alStr(alHead(f)) }; return "" }()
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if alEqual(hn, "import") {
			env2 := xarCppEnvApplyImport(env, f, stbl)
			code := xarCppRenderImport(alTail(f), kw)
			nextIsImp := (pairp(rem) &&
				pairp(alTail(alHead(rem))) &&
				symbolp(alHead(alTail(alHead(rem)))) &&
				alEqual(alStr(alHead(alTail(alHead(rem)))), "import"))
			code2 := func() any { if ((!alTruthy(nextIsImp)) && (alLen(code) > 0)) { return alCat(code, "\n") }; return code }()
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			return xarCppRenderPass1(
				rem,
				lastTy,
				allTys,
				fwdTypes,
				defined,
				splitMods,
				splitStates,
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				alCons(code2, alCons(ann, acc)),
			)
		} else if alEqual(hn, "export") {
			code := alCat("// export: ", xarCppSanitizeComment(stringJoin(xarExportNames(alTail(f), nil), ", "), nil), "\n\n")
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			return xarCppRenderPass1(
				rem,
				lastTy,
				allTys,
				fwdTypes,
				defined,
				splitMods,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(ann, acc)),
			)
		} else if alEqual(hn, "extern-c") {
			code := xarRenderExternC(f, env, "cpp")
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			return xarCppRenderPass1(
				rem,
				lastTy,
				allTys,
				fwdTypes,
				defined,
				splitMods,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(ann, acc)),
			)
		} else if alEqual(hn, "export-c") {
			code := xarRenderExportC(f, env, "cpp")
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			return xarCppRenderPass1(
				rem,
				lastTy,
				allTys,
				fwdTypes,
				defined,
				splitMods,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(ann, acc)),
			)
		} else if alTruthy(xarTraitFormP(f)) {
			code := xarCppRenderTraitEnv(f, env, stbl)
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
			return xarCppRenderPass1(
				rem,
				lastTy,
				allTys,
				fwdTypes,
				defined,
				splitMods,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(doc, alCons(ann, acc))),
			)
		} else if alEqual(hn, "module") {
			cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
			if alHas(splitMods, idx) {
				p1Code, mstate := xarCppRenderModuleP1(f, env, stbl, annotate, docmap, cpfx)
				ann := func() any { if (alTruthy(annotate) && (alLen(p1Code) > 0)) { return xarCppAnnotateLine(f) }; return "" }()
				doc := func() any { if (alLen(p1Code) > 0) { return xarCppRenderDocblockFor(f, docmap, docPfx, idx) }; return "" }()
				acc2 := func() any { if (alLen(p1Code) > 0) { return alCons(p1Code, alCons(doc, alCons(ann, acc))) }; return acc }()
				return xarCppRenderPass1(
					rem,
					lastTy,
					allTys,
					fwdTypes,
					defined,
					splitMods,
					alPut(splitStates, idx, mstate),
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					acc2,
				)
			} else {
				code := xarCppRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx)
				ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
				doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
				return xarCppRenderPass1(
					rem,
					lastTy,
					allTys,
					fwdTypes,
					defined,
					splitMods,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		} else {
			_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
			cn := xarCppDeclPascal(traw, cm, stbl, kw)
			tlow := stringDowncase(traw)
			if (!(alEqual(alGet(lastTy, cn), idx))) {
				return xarCppRenderPass1(
					rem,
					lastTy,
					allTys,
					fwdTypes,
					defined,
					splitMods,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					acc,
				)
			} else {
				undefSet := xarCppDiffSets(mapKeys(allTys), defined, map[any]any{})
				code := func() any {
					if alTruthy(xarStrEq2(hn, "struct", "defstruct")) {
						return xarCppRenderDefstructEnv(f, env, stbl, fwdTypes, undefSet)
					} else if alTruthy(xarStrEq2(hn, "data", "deftype")) {
						return xarCppRenderDataEnv(f, env, stbl, fwdTypes, undefSet)
					} else if alEqual(hn, "newtype") {
						return xarT21aRenderCppDecl(f, env, stbl)
					} else {
						return xarCppRenderTypeAliasEnv(f, env, stbl)
					}
				}()
				ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
				doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
				return xarCppRenderPass1(
					rem,
					lastTy,
					allTys,
					fwdTypes,
					alPut(defined, tlow, true),
					splitMods,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		}
	}
}

// Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls.
func xarCppAddMemberRefs(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		s := alHead(ks)
		sl := xarLastSlashLoop(s, 0, alLen(s), -1)
		a1 := alPut(acc, s, true)
		a2 := func() any { if ((sl > 0) && (alWrap((sl + 1)) < alLen(s))) { return alPut(a1, alSub(s, alWrap((sl + 1)), alLen(s)), true) }; return a1 }()
		return xarCppAddMemberRefs(alTail(ks), a2)
	}
}

// Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope.
func xarCppCollectModNeededProtos(body any, idx any, lastVal any, wantRefs any, menv any, stbl any, acc any) any {
	if (body == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(body)
		kw := xarEnvKw(menv)
		cm := xarEnvCurmod(menv)
		fraw, ktag := xarCppFnFormInfo(f)
		isSurv := ((!(fraw == nil)) && alEqual(alGet(lastVal, xarCppFnNameFor(fraw, cm, kw)), idx))
		proto := func() any { if (alTruthy(isSurv) && alHas(wantRefs, fraw)) { return xarCppRenderDefunProto(f, ktag, menv, stbl) }; return "" }()
		acc2 := func() any { if (alLen(proto) > 0) { return alCons(proto, acc) }; return acc }()
		return xarCppCollectModNeededProtos(
			alTail(body),
			alWrap((idx + 1)),
			lastVal,
			wantRefs,
			menv,
			stbl,
			acc2,
		)
	}
}

// Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms.
func xarCppEmitSplitModFwds(forms any, idx any, splitMods any, splitStates any, seenRefs any, stbl any, acc any) any {
	if (forms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if alHas(splitMods, idx) {
			st := alGet(splitStates, idx)
			ns := alAt(st, 0)
			body := alAt(st, 1)
			menv1 := alAt(st, 2)
			mlastVal := alAt(st, 3)
			want := xarCppAddMemberRefs(mapKeys(seenRefs), map[any]any{})
			protos := xarCppCollectModNeededProtos(body, 0, mlastVal, want, menv1, stbl, nil)
			blk := func() any { if (alLen(protos) == 0) { return "" }; return alCat("namespace ", ns, " {\n", protos, "}  // namespace ", ns, "\n\n") }()
			seen2 := xarCppCollectFormRefs(f, seenRefs)
			return xarCppEmitSplitModFwds(
				rem,
				alWrap((idx + 1)),
				splitMods,
				splitStates,
				seen2,
				stbl,
				func() any { if (alLen(blk) > 0) { return alCons(blk, acc) }; return acc }(),
			)
		} else {
			skip := (pairp(f) &&
				symbolp(alHead(f)) &&
				(alEq(alHead(f), alSym("export")) || alEq(alHead(f), alSym("import"))))
			seen2 := func() any { if alTruthy(skip) { return seenRefs }; return xarCppCollectFormRefs(f, seenRefs) }()
			return xarCppEmitSplitModFwds(rem, alWrap((idx + 1)), splitMods, splitStates, seen2, stbl, acc)
		}
	}
}

// Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`.
func xarCppRenderModuleP2(mstate any, stbl any, annotate any, docmap any) any {
	ns := alAt(mstate, 0)
	body := alAt(mstate, 1)
	menv1 := alAt(mstate, 2)
	mlastVal := alAt(mstate, 3)
	mp2 := alAt(mstate, 4)
	msplit := alAt(mstate, 5)
	msplitSt := alAt(mstate, 6)
	cpfx := alAt(mstate, 7)
	mfnFwds, mfwdSet := xarCppCollectFwdDeclsLoop(
	body,
	0,
	mlastVal,
	nil,
	map[any]any{},
	menv1,
	stbl,
	nil,
	map[any]any{},
)
	msplitFwds := func() any { if (alLen(mapKeys(msplit)) == 0) { return "" }; return xarCppEmitSplitModFwds(body, 0, msplit, msplitSt, map[any]any{}, stbl, nil) }()
	mp2Str := xarCppRenderPass2(
		mp2,
		mlastVal,
		msplitSt,
		alPut(stbl, "__cpp_fwd_fns", mfwdSet),
		annotate,
		menv1,
		docmap,
		cpfx,
		nil,
	)
	inner := alCat(mfnFwds, msplitFwds, mp2Str)
	if (alLen(inner) == 0) {
		return ""
	} else {
		return alCat("namespace ", ns, " {\n\n", inner, "}  // namespace ", ns, "\n\n")
	}
}

// Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions.
func xarCppRenderPass2(items any, lastVal any, splitStates any, stbl any, annotate any, env any, docmap any, docPfx any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		item := alHead(items)
		idx := alHead(item)
		f := alTail(item)
		rem := alTail(items)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		if alTruthy(xarImplFormP(f)) {
			code := xarCppRenderImplEnv(f, env, stbl)
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
			return xarCppRenderPass2(
				rem,
				lastVal,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(doc, alCons(ann, acc))),
			)
		} else if alTruthy(xarCppIsFnOrMacroP(f)) {
			fraw, ktag := xarCppFnFormInfo(f)
			cn := xarCppFnNameFor(fraw, cm, kw)
			if (!(alEqual(alGet(lastVal, cn), idx))) {
				return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc)
			} else {
				code := xarCppRenderDefunEnv(f, ktag, env, stbl)
				ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
				doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
				return xarCppRenderPass2(
					rem,
					lastVal,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(alStr(alHead(f)), "defvar") &&
			(xarProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			vn := xarCppSanitizeIdent(alStr(alHead(alTail(f))), kw)
			if (!(alEqual(alGet(lastVal, vn), idx))) {
				return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc)
			} else {
				vval := func() any { if (xarProperListLen(f) >= 3) { return xarCppRenderExpr(alHead(alTail(alTail(f))), env, stbl) }; return "nullptr" }()
				ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
				doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
				return xarCppRenderPass2(
					rem,
					lastVal,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					alCons(alCat("inline auto ", vn, " = ", vval, ";\n\n"), alCons(doc, alCons(ann, acc))),
				)
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(alStr(alHead(f)), "module") &&
			(xarProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			mstate := func() any { if (splitStates == nil) { return nil }; return alGet(splitStates, idx) }()
			if (!(mstate == nil)) {
				code := xarCppRenderModuleP2(mstate, stbl, annotate, docmap)
				hadP1 := alAt(mstate, 8)
				ann := func() any { if (alTruthy(annotate) && (!alTruthy(hadP1)) && (alLen(code) > 0)) { return xarCppAnnotateLine(f) }; return "" }()
				doc := func() any { if ((!alTruthy(hadP1)) && (alLen(code) > 0)) { return xarCppRenderDocblockFor(f, docmap, docPfx, idx) }; return "" }()
				acc2 := func() any { if (alLen(code) > 0) { return alCons(code, alCons(doc, alCons(ann, acc))) }; return acc }()
				return xarCppRenderPass2(rem, lastVal, splitStates, stbl, annotate, env, docmap, docPfx, acc2)
			} else {
				cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
				code := xarCppRenderModuleEnv(f, env, stbl, annotate, docmap, cpfx)
				ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
				doc := xarCppRenderDocblockFor(f, docmap, docPfx, idx)
				return xarCppRenderPass2(
					rem,
					lastVal,
					splitStates,
					stbl,
					annotate,
					env,
					docmap,
					docPfx,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		} else {
			muts0 := xarCppCollectMuts(f, map[any]any{})
			muts := func() any { if (alLen(mapKeys(muts0)) == 0) { return nil }; return muts0 }()
			stblIn := alPut(xarCppStblInFn(stbl), "__cpp_muts", muts)
			code := alCat("[[maybe_unused]] static const int xar_init_", alStr(idx), " = []() -> int {\n", xarCppRenderStmts([]any{f}, "void", 1, env, stblIn, nil, nil), "  return 0;\n}();\n\n")
			ann := func() any { if alTruthy(annotate) { return xarCppAnnotateLine(f) }; return "" }()
			return xarCppRenderPass2(
				rem,
				lastVal,
				splitStates,
				stbl,
				annotate,
				env,
				docmap,
				docPfx,
				alCons(code, alCons(ann, acc)),
			)
		}
	}
}

// Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits.
func xarCppRenderScope(forms any, env any, stbl any, annotate any, docmap any, docPfx any) any {
	lastVal, lastTy, allTys, rawVals := xarCppScopeLastDefs(
	forms,
	0,
	env,
	stbl,
	map[any]any{},
	map[any]any{},
	map[any]any{},
	map[any]any{},
)
	p1, p2, splitMods := xarCppPartitionScope(forms, 0, rawVals, nil, nil, map[any]any{})
	needFwd := xarCppFindFwdTypes(forms, 0, lastTy, allTys, map[any]any{}, env, stbl, map[any]any{})
	typeFwds := xarCppEmitFwdTypesLoop(forms, 0, lastTy, needFwd, env, stbl, nil)
	env1, p1Str, splitStates := xarCppRenderPass1(
	p1,
	lastTy,
	allTys,
	needFwd,
	map[any]any{},
	splitMods,
	map[any]any{},
	stbl,
	annotate,
	env,
	docmap,
	docPfx,
	nil,
)
	t15Specs := xarT15CppCollectImplDecls(forms, env1, stbl, nil)
	fnFwds0, fwdSet := xarCppCollectFwdDeclsLoop(
	forms,
	0,
	lastVal,
	rawVals,
	map[any]any{},
	env1,
	stbl,
	nil,
	map[any]any{},
)
	fnFwds := func() any { if (alLen(fnFwds0) == 0) { return "" }; return alCat(xarCppCollectStructFwdsLoop(forms, 0, lastTy, env1, stbl, nil), fnFwds0) }()
	splitFwds := func() any { if (alLen(mapKeys(splitMods)) == 0) { return "" }; return xarCppEmitSplitModFwds(forms, 0, splitMods, splitStates, map[any]any{}, stbl, nil) }()
	p2Str := xarCppRenderPass2(
		p2,
		lastVal,
		splitStates,
		alPut(stbl, "__cpp_fwd_fns", fwdSet),
		annotate,
		env1,
		docmap,
		docPfx,
		nil,
	)
	return alCat(typeFwds, p1Str, t15Specs, fnFwds, splitFwds, p2Str)
}

// Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block.
func xarCppRenderModuleEnv(form any, env any, stbl any, annotate any, docmap any, docPfx any) any {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	kw := xarEnvKw(env)
	ns := xarCppFmtModPath(mname, kw)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarCppEnvEmpty(stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarCppEnvSeedTopDefs(body, menv0)
	bstr := xarCppRenderScope(body, menv, stbl, annotate, docmap, docPfx)
	return alCat("namespace ", ns, " {\n\n", bstr, "}  // namespace ", ns, "\n\n")
}

