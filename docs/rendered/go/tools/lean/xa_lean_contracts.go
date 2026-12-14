// [Alien pure view (go) | 138 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Runtime `equal` compares maps order-insensitively and floats numerically, but Lean's derived structural `=` does not.
// A typed `equal` may therefore be emitted as `=` only when the compared kind contains no AVal / float / generic
// payload (those compare through aEqual/aValEq in the untyped path instead).
// Checks whether a type expression contains no `AVal`, float, or generic payload so Lean `=` matches runtime `equal`.
func xalTypeAvalfreePWith(ty any, tpset any, smap any, dmap any, depth any) any {
	if (depth <= 0) {
		return nil
	} else if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		if ((!(tpset == nil)) && (!(member(ty, tpset) == nil))) {
			return nil
		} else {
			s := xalUnbangTypeStr(ty)
			if (alEqual(s, "i64") ||
				alEqual(s, "int") ||
				alEqual(s, "integer") ||
				alEqual(s, "fixnum") ||
				alEqual(s, "bool") ||
				alEqual(s, "str") ||
				alEqual(s, "string") ||
				alEqual(s, "i64-vec") ||
				alEqual(s, "i32-vec") ||
				alEqual(s, "u8-vec")) {
				return true
			} else if ((!(smap == nil)) &&
				alHas(smap, ty) &&
				alTruthy(alAt(alGet(smap, ty), 3)) &&
				(alAt(alGet(smap, ty), 4) == nil)) {
				return xalAllAvalfreePWith(alAt(alGet(smap, ty), 2), nil, smap, dmap, alWrap((depth - 1)))
			} else if ((!(dmap == nil)) && alHas(dmap, ty) && (alAt(alGet(dmap, ty), 2) == nil)) {
				return xalDataAvalfreePWith(alAt(alGet(dmap, ty), 1), nil, smap, dmap, alWrap((depth - 1)))
			} else {
				return nil
			}
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		hd := alHead(ty)
		targs := alTail(ty)
		tlen := xalProperListLen(alTail(ty))
		hs := xalUnbangTypeStr(alHead(ty))
		if (alEqual(stringDowncase(alStr(hd)), "list") && (tlen == 1)) {
			return xalTypeAvalfreePWith(alHead(targs), tpset, smap, dmap, alWrap((depth - 1)))
		} else if (((alEqual(hs, "vec") || alEqual(hs, "pvec") || alEqual(hs, "?") || alEqual(hs, "pid")) &&
				(tlen == 1)) ||
			((alEqual(hs, "map") || alEqual(hs, "pair")) && (tlen == 2)) ||
			((alEqual(hs, "tuple") || alEqual(hs, "values")) && (tlen >= 1)) ||
			(alEqual(hs, "or") && (tlen >= 2))) {
			return nil
		} else if ((!(smap == nil)) &&
			alHas(smap, hd) &&
			alTruthy(alAt(alGet(smap, hd), 3)) &&
			(tlen == xalProperListLen(alAt(alGet(smap, hd), 4)))) {
			return alAnd(
				xalAllAvalfreePWith(
					alAt(alGet(smap, hd), 2),
					alAt(alGet(smap, hd), 4),
					smap,
					dmap,
					alWrap((depth - 1)),
				),
				func() any {
					return xalAllAvalfreePWith(targs, tpset, smap, dmap, alWrap((depth - 1)))
				},
			)
		} else if ((!(dmap == nil)) && alHas(dmap, hd) && (tlen == xalProperListLen(alAt(alGet(dmap, hd), 2)))) {
			return alAnd(
				xalDataAvalfreePWith(
					alAt(alGet(dmap, hd), 1),
					alAt(alGet(dmap, hd), 2),
					smap,
					dmap,
					alWrap((depth - 1)),
				),
				func() any {
					return xalAllAvalfreePWith(targs, tpset, smap, dmap, alWrap((depth - 1)))
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Verifies `AVal`/float-freedom across all field types of a struct or variant.
func xalAllAvalfreePWith(ftypes any, tpset any, smap any, dmap any, depth any) any {
	if (ftypes == nil) {
		return true
	} else if alTruthy(xalTypeAvalfreePWith(alHead(ftypes), tpset, smap, dmap, depth)) {
		return xalAllAvalfreePWith(alTail(ftypes), tpset, smap, dmap, depth)
	} else {
		return nil
	}
}

// Verifies `AVal`/float-freedom across all variants of a `data` declaration.
func xalDataAvalfreePWith(vs any, tpset any, smap any, dmap any, depth any) any {
	if (vs == nil) {
		return true
	} else if alTruthy(xalAllAvalfreePWith(alAt(alHead(vs), 2), tpset, smap, dmap, depth)) {
		return xalDataAvalfreePWith(alTail(vs), tpset, smap, dmap, depth)
	} else {
		return nil
	}
}

// Checks that every instantiated type-argument kind in a list is free of `AVal` and floats.
func xalKindListAvalfreeP(ks any, smap any, dmap any) any {
	if (ks == nil) {
		return true
	} else if alTruthy(xalKindAvalfreeP(alHead(ks), smap, dmap)) {
		return xalKindListAvalfreeP(alTail(ks), smap, dmap)
	} else {
		return nil
	}
}

// Determines whether an internal type kind is free of `AVal`/float payloads for sound Lean `=` lowering.
func xalKindAvalfreeP(k any, smap any, dmap any) any {
	if (alEq(k, alSym("int")) ||
		alEq(k, alSym("bool")) ||
		alEq(k, alSym("str")) ||
		alEq(k, alSym("i64vec")) ||
		alEq(k, alSym("i32vec")) ||
		alEq(k, alSym("u8vec"))) {
		return true
	} else if alTruthy(xalListKindP(k)) {
		return xalKindAvalfreeP(alHead(alTail(k)), smap, dmap)
	} else if (pairp(k) && alEq(alHead(k), alSym("struct"))) {
		sn := alHead(alTail(k))
		targs := xalKindTargs(k)
		if ((!(smap == nil)) && alHas(smap, sn)) {
			return alAnd(
				xalAllAvalfreePWith(alAt(alGet(smap, sn), 2), alAt(alGet(smap, sn), 4), smap, dmap, 16),
				func() any {
					return xalKindListAvalfreeP(targs, smap, dmap)
				},
			)
		} else {
			return nil
		}
	} else if (pairp(k) && alEq(alHead(k), alSym("data"))) {
		tn := alHead(alTail(k))
		targs := xalKindTargs(k)
		if ((!(dmap == nil)) && alHas(dmap, tn)) {
			return alAnd(
				xalDataAvalfreePWith(alAt(alGet(dmap, tn), 1), alAt(alGet(dmap, tn), 2), smap, dmap, 16),
				func() any {
					return xalKindListAvalfreeP(targs, smap, dmap)
				},
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Checks whether `eq`, `equal` or a numeric comparison is faithfully modelled by Lean's relation on a kind; `equal`
// on lists/structs/ADTs is excluded (unchecked elements and payloads can make it non-reflexive, V-01/V-05), except a
// newtype over an `i64`, `str` or `bool` base (`xal-t21a-nt-cmp-kind-p`).
func xalComparisonKindP(op any, kind any, tenv any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("eq"):
		return alEq(kind, alSym("bool"))
	case alSym("equal"):
		return alOr(
			alAnd(
				(alEq(kind, alSym("int")) ||
					alEq(kind, alSym("str")) ||
					alEq(kind, alSym("bool")) ||
					alEq(kind, alSym("i64vec")) ||
					alEq(kind, alSym("i32vec")) ||
					alEq(kind, alSym("u8vec"))),
				func() any {
					return alAnd(
						xalKindDecidableEqP(kind, xalTenvSmap(tenv), xalTenvDmap(tenv)),
						func() any {
							return xalKindAvalfreeP(kind, xalTenvSmap(tenv), xalTenvDmap(tenv))
						},
					)
				},
			),
			func() any {
				return xalT21aNtCmpKindP(alSym("equal"), kind, tenv)
			},
		)
	default:
		return alEq(kind, alSym("int"))
	}
}

// Maps Alien comparison and equality operators to Lean `Prop` relation symbols (`≤`, `<`, `≥`, `>`, `=`).
func xalContractCmpPropOp(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("<="):
		return "≤"
	case alSym("fx<="):
		return "≤"
	case alSym("<"):
		return "<"
	case alSym("fx<"):
		return "<"
	case alSym(">="):
		return "≥"
	case alSym("fx>="):
		return "≥"
	case alSym(">"):
		return ">"
	case alSym("fx>"):
		return ">"
	case alSym("="):
		return "="
	case alSym("fx="):
		return "="
	case alSym("eq"):
		return "="
	case alSym("equal"):
		return "="
	default:
		return nil
	}
}

// Translates a list of contract subterms, optionally checking each against an expected kind.
func xalContractTermList(args any, vt any, tsigs any, tenv any, expectedK any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, expectedK)
		if ((r == nil) || ((!(expectedK == nil)) && (!(alEqual(alHead(r), expectedK))))) {
			return alCons(nil, nil)
		} else {
			return xalContractTermList(alTail(args), vt, tsigs, tenv, expectedK, alCons(alTail(r), acc))
		}
	}
}

// Translates int-operator operands inside a contract (same admissibility as xal-int-args-typed).
func xalIntArgsContract(args any, vt any, tsigs any, tenv any, ks any, ss any) any {
	if (args == nil) {
		return alCons(true, alCons(reverse(ks), reverse(ss)))
	} else {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("int"))
		if ((r == nil) || (!(alEq(alHead(r), alSym("int")) || alTruthy(xalUtdIntP(alHead(r)))))) {
			return alCons(nil, nil)
		} else {
			return xalIntArgsContract(alTail(args), vt, tsigs, tenv, alCons(alHead(r), ks), alCons(alTail(r), ss))
		}
	}
}

// Translates function call arguments inside a contract against a typed callee's parameter kinds.
func xalContractCallArgs(args any, paramKinds any, vt any, tsigs any, tenv any, acc any) any {
	if ((args == nil) && (paramKinds == nil)) {
		return alCons(true, reverse(acc))
	} else if ((args == nil) || (paramKinds == nil)) {
		return alCons(nil, nil)
	} else {
		storage := alHead(paramKinds)
		base := xalT14ValueKind(storage)
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, base)
		if ((r == nil) || (!(alTruthy(xalKindBoundaryOkP(alHead(r), base, true))))) {
			return alCons(nil, nil)
		} else {
			return xalContractCallArgs(
				alTail(args),
				alTail(paramKinds),
				vt,
				tsigs,
				tenv,
				alCons(xalT14Pack(storage, alTail(r)), acc),
			)
		}
	}
}

// Translates `let`/`let*` bindings inside contracts, handling shadowing of the special `result` postcondition symbol.
func xalContractLetBindsIn(binds any, vt any, tsigs any, tenv any, seqP any, boundSet any, pnames any, vstrs any, vtCur any) any {
	if (binds == nil) {
		return alCons(true, []any{reverse(pnames), reverse(vstrs), vtCur})
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xalProperListLen(b) == 2)) { return xalLetLhsParts(alHead(b)) }; return nil }()
		if (!(lp == nil)) {
			vsym := alAt(lp, 0)
			hasTy := alAt(lp, 1)
			vty := alAt(lp, 2)
			ek := func() any { if (hasTy == nil) { return nil }; return xalTypeKind(vty, xalTenvSmap(tenv), xalTenvDmap(tenv)) }()
			if (alTruthy(hasTy) && (ek == nil)) {
				return alCons(nil, nil)
			} else {
				evVt := func() any { if alTruthy(seqP) { return vtCur }; return vt }()
				r := xalContractTerm(alHead(alTail(b)), evVt, tsigs, tenv, ek)
				if ((r == nil) || ((!(ek == nil)) && (!(alEqual(alHead(r), ek))))) {
					return alCons(nil, nil)
				} else {
					vt1 := xalVtPutVar(vtCur, vsym, alHead(r))
					vt1f := func() any { if (alTruthy(xalnTagP(r, alSym("int"))) && alTruthy(xalFix61ExprP(alHead(alTail(b)), evVt))) { return xalVtMarkFix(vt1, vsym) }; return vt1 }()
					vt1v := xalVtBindI64vecInfoIn(vt1f, vsym, alHead(alTail(b)), evVt, boundSet)
					vt2 := func() any { if alEq(vsym, alSym("result")) { return alPut(vt1v, 8, xalLeanVar(vsym)) }; return vt1v }()
					return xalContractLetBindsIn(
						alTail(binds),
						vt,
						tsigs,
						tenv,
						seqP,
						boundSet,
						alCons(xalLeanVar(vsym), pnames),
						alCons(alTail(r), vstrs),
						vt2,
					)
				}
			}
		} else {
			return alCons(nil, nil)
		}
	}
}

// Evaluates a non-empty sequence of pure contract body expressions, returning the final term and discarding prefixes.
func xalContractPrognTerm(exprs any, vt any, tsigs any, tenv any, expectedK any) any {
	if (exprs == nil) {
		return nil
	} else if (alTail(exprs) == nil) {
		return xalContractTerm(alHead(exprs), vt, tsigs, tenv, expectedK)
	} else {
		r0 := xalContractTerm(alHead(exprs), vt, tsigs, tenv, nil)
		if (r0 == nil) {
			return nil
		} else {
			rr := xalContractPrognTerm(alTail(exprs), vt, tsigs, tenv, expectedK)
			if (rr == nil) {
				return nil
			} else {
				return alCons(alHead(rr), alCat("(let _ := ", alTail(r0), "; ", alTail(rr), ")"))
			}
		}
	}
}

// Evaluates a non-empty sequence of pure contract body expressions, returning the final Prop and discarding prefixes.
func xalContractPrognProp(exprs any, vt any, tsigs any, tenv any) any {
	if (exprs == nil) {
		return nil
	} else if (alTail(exprs) == nil) {
		return xalContractProp(alHead(exprs), vt, tsigs, tenv)
	} else {
		r0 := xalContractTerm(alHead(exprs), vt, tsigs, tenv, nil)
		if (r0 == nil) {
			return nil
		} else {
			pr := xalContractPrognProp(alTail(exprs), vt, tsigs, tenv)
			if (pr == nil) {
				return nil
			} else {
				return alCat("(let _ := ", alTail(r0), "; ", pr, ")")
			}
		}
	}
}

// Wrapper around `xal-contract-let-binds-in` collecting the bound-variable set for parallel `let` blocks.
func xalContractLetBinds(binds any, vt any, tsigs any, tenv any, seqP any, pnames any, vstrs any, vtCur any) any {
	boundSet := func() any { if alTruthy(seqP) { return nil }; return xalCollectLetBoundSet(binds, map[any]any{}) }()
	return xalContractLetBindsIn(binds, vt, tsigs, tenv, seqP, boundSet, pnames, vstrs, vtCur)
}

// Resolves a variable name in contract context, mapping `result` to the theorem's `_xa_result` binding unless shadowed.
func xalContractVar(sym any, vt any) any {
	resultName := alGet(vt, 8)
	if (alEq(sym, alSym("result")) && (!(resultName == nil))) {
		return resultName
	} else {
		return xalLeanVar(sym)
	}
}

// Translates a contract's f32 input using the same direct integer rounding as the runtime model.
func xalContractAsFloat(expr any, vt any, tsigs any, tenv any) any {
	r := xalContractTerm(expr, vt, tsigs, tenv, alSym("float"))
	if (r == nil) {
		return nil
	} else if alTruthy(xalnTagP(r, alSym("float"))) {
		return alTail(r)
	} else if alTruthy(xalnTagP(r, alSym("int"))) {
		return alCat("(aIntToF32Float ", alTail(r), ")")
	} else {
		return nil
	}
}

// Translates literal float-vector element terms inside contracts, rounding each with `aF32Cast`.
func xalContractFloatList(xs any, vt any, tsigs any, tenv any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		s := xalContractAsFloat(alHead(xs), vt, tsigs, tenv)
		if (s == nil) {
			return alCons(nil, nil)
		} else {
			return xalContractFloatList(alTail(xs), vt, tsigs, tenv, alCons(alCat("(aF32Cast ", s, ")"), acc))
		}
	}
}

// Translates literal `i32`/`u8` vector element terms inside contracts with optional width wrapping.
func xalContractIntList(xs any, vt any, tsigs any, tenv any, wrapFn any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		r := xalContractTerm(alHead(xs), vt, tsigs, tenv, alSym("int"))
		if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
			return alCons(nil, nil)
		} else {
			return xalContractIntList(
				alTail(xs),
				vt,
				tsigs,
				tenv,
				wrapFn,
				alCons(func() any { if (wrapFn == nil) { return alTail(r) }; return alCat("(", wrapFn, " ", alTail(r), ")") }(), acc),
			)
		}
	}
}

// Translates an Alien expression inside a contract (`requires`/`ensures`/`decreases`) and taints untrusted bools.
func xalContractTerm(expr any, vt any, tsigs any, tenv any, expectedK any) any {
	ek := xalStripUtd(expectedK)
	return xalOptCoerceRes(xalTaintResult(expr, tsigs, xalContractTermCore(expr, vt, tsigs, tenv, ek)), ek)
}

// Verify argument kinds and emit the selected ADT constructor.
// local
func xalContractTermAdt(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, smap any, dmap any) any {
	vi := alGet(vmap, hd)
	tname := alAt(vi, 0)
	vname := alAt(vi, 1)
	ftypes := alAt(vi, 3)
	tps := alAt(vi, 4)
	cname := alCat(xalLeanTypeIdent(tname), ".", xalLeanVariantIdent(vname))
	if (!(len_2 == xalProperListLen(ftypes))) {
		return nil
	} else if (tps == nil) {
		if alTruthy(xalAnyAvalFieldGuardedP(ftypes, nil, nil, smap, dmap)) {
			return nil
		} else {
			fkinds := xalFieldKindsList(ftypes, smap, dmap, nil)
			return xalLetOkNil(
				(astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
				alCons([]any{alSym("data"), tname, nil}, func() any { if (astrs == nil) { return cname }; return alCat("(", cname, " ", xalJoin(astrs, " "), ")") }()),
			)
		}
	} else {
		expTargs := func() any {
			if (pairp(expectedK) &&
				alTruthy(xalnTagP(expectedK, alSym("data"))) &&
				alEq(alHead(alTail(expectedK)), tname)) {
				return xalKindTargs(expectedK)
			} else {
				return nil
			}
		}()
		if (!(expTargs == nil)) {
			tpEnv := xalMakeTpEnv(tps, expTargs, map[any]any{})
			if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fkinds := xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, nil)
				return xalLetOkNil(
					(astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
					func() any {
						app := func() any { if (astrs == nil) { return cname }; return alCat(cname, " ", xalJoin(astrs, " ")) }()
						return alCons(expectedK, alCat("(", app, " : ", xalKindLeanType(expectedK), ")"))
					}(),
				)
			}
		} else {
			ir := xalContractInferCtorArgs(args, ftypes, tps, map[any]any{}, vt, tsigs, tenv, nil)
			if (alHead(ir) == nil) {
				return nil
			} else {
				tpEnv := alHead(alTail(ir))
				astrs := alTail(alTail(ir))
				if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
					return nil
				} else {
					return xalLetOkNil(
						(tr(xalResolveTargsFromMap(tps, tpEnv, nil)))(),
						func() any {
							rk := []any{alSym("data"), tname, tr}
							app := func() any { if (astrs == nil) { return cname }; return alCat(cname, " ", xalJoin(astrs, " ")) }()
							return alCons(rk, alCat("(", app, " : ", xalKindLeanType(rk), ")"))
						}(),
					)
				}
			}
		}
	}
}

// Check and emit structure construction, field reads, and functional updates.
// local
func xalContractTermStruct(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, sop any, smap any, dmap any) any {
	opinfo := alGet(sop, hd)
	okind := alAt(opinfo, 0)
	sn := alAt(opinfo, 1)
	tps := alAt(opinfo, 4)
	if alEq(okind, alSym("make")) {
		ftypes := alAt(opinfo, 3)
		mkname := alCat(xalLeanTypeIdent(sn), ".mk")
		if (!(len_2 == xalProperListLen(ftypes))) {
			return nil
		} else if (tps == nil) {
			if alTruthy(xalAnyAvalFieldGuardedP(ftypes, nil, nil, smap, dmap)) {
				return nil
			} else {
				fkinds := xalFieldKindsList(ftypes, smap, dmap, nil)
				return xalLetOkNil(
					(astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
					alCons([]any{alSym("struct"), sn, nil}, func() any { if (astrs == nil) { return mkname }; return alCat("(", mkname, " ", xalJoin(astrs, " "), ")") }()),
				)
			}
		} else {
			expTargs := func() any {
				if (pairp(expectedK) &&
					alTruthy(xalnTagP(expectedK, alSym("struct"))) &&
					alEq(alHead(alTail(expectedK)), sn)) {
					return xalKindTargs(expectedK)
				} else {
					return nil
				}
			}()
			if (!(expTargs == nil)) {
				tpEnv := xalMakeTpEnv(tps, expTargs, map[any]any{})
				if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
					return nil
				} else {
					fkinds := xalFieldKindsListIn(ftypes, tpEnv, smap, dmap, nil)
					return xalLetOkNil(
						(astrs(xalContractCallArgs(args, fkinds, vt, tsigs, tenv, nil)))(),
						func() any {
							app := func() any { if (astrs == nil) { return mkname }; return alCat(mkname, " ", xalJoin(astrs, " ")) }()
							return alCons(expectedK, alCat("(", app, " : ", xalKindLeanType(expectedK), ")"))
						}(),
					)
				}
			} else {
				ir := xalContractInferCtorArgs(args, ftypes, tps, map[any]any{}, vt, tsigs, tenv, nil)
				if (alHead(ir) == nil) {
					return nil
				} else {
					tpEnv := alHead(alTail(ir))
					astrs := alTail(alTail(ir))
					if alTruthy(xalAnyAvalFieldGuardedP(ftypes, tps, tpEnv, smap, dmap)) {
						return nil
					} else {
						return xalLetOkNil(
							(tr(xalResolveTargsFromMap(tps, tpEnv, nil)))(),
							func() any {
								rk := []any{alSym("struct"), sn, tr}
								app := func() any { if (astrs == nil) { return mkname }; return alCat(mkname, " ", xalJoin(astrs, " ")) }()
								return alCons(rk, alCat("(", app, " : ", xalKindLeanType(rk), ")"))
							}(),
						)
					}
				}
			}
		}
	} else if (alEq(okind, alSym("get")) && (len_2 == 1)) {
		r0 := xalContractTerm(alHead(args), vt, tsigs, tenv, nil)
		if ((r0 == nil) ||
			(!pairp(xalStripUtd(alHead(r0)))) ||
			(!(alTruthy(xalnTagP(xalStripUtd(alHead(r0)), alSym("struct"))))) ||
			(!(alEq(alHead(alTail(xalStripUtd(alHead(r0)))), sn)))) {
			return nil
		} else {
			tpEnv := xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(alHead(r0))), map[any]any{})
			if alTruthy(xalAvalFieldGuardedP(alAt(opinfo, 3), tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fk0 := xalFieldTypeKindIn(alAt(opinfo, 3), tpEnv, smap, dmap)
				fk := func() any { if (tps == nil) { return fk0 }; return xalUtdKind(fk0) }()
				return alCons(fk, alCat(alTail(r0), ".", xalLeanIdent(alAt(opinfo, 2))))
			}
		}
	} else if (alEq(okind, alSym("set")) && (len_2 == 2)) {
		r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, nil)
		if ((r0 == nil) ||
			(!pairp(xalStripUtd(alHead(r0)))) ||
			(!(alTruthy(xalnTagP(xalStripUtd(alHead(r0)), alSym("struct"))))) ||
			(!(alEq(alHead(alTail(xalStripUtd(alHead(r0)))), sn)))) {
			return nil
		} else {
			tpEnv := xalMakeTpEnv(tps, xalKindTargs(xalStripUtd(alHead(r0))), map[any]any{})
			if alTruthy(xalAvalFieldGuardedP(alAt(opinfo, 3), tps, tpEnv, smap, dmap)) {
				return nil
			} else {
				fk := xalFieldTypeKindIn(alAt(opinfo, 3), tpEnv, smap, dmap)
				r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, fk)
				if ((!(r1 == nil)) && alTruthy(xalKindBoundaryOkP(alHead(r1), fk, true))) {
					return alCons(xalStripUtd(alHead(r0)), alCat("{ ", alTail(r0), " with ", xalLeanIdent(alAt(opinfo, 2)), " := ", alTail(r1), " }"))
				} else {
					return nil
				}
			}
		}
	} else {
		return nil
	}
}

// Check i64-vector operations against index, length, and element facts in contracts.
// local
func xalContractTermI64Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if alTruthy(xalT21cVecxOpP(hd)) {
		return xalT21cTypedExpr(hd, args, len_2, vt, tsigs, tenv, true)
	} else if (alEq(hd, alSym("i64-vec-len")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("i64vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i64vec")))) {
			return alCons(alSym("int"), alCat("(aI64VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("i64-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-make"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("int"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("int"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("i64vec"), alCat("(aI64VecMakeTyped ", alTail(r0), " ", alTail(r1), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-ref"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i64vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i64vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("int"), alCat("(aI64VecRefTyped ", alTail(r0), " ", alTail(r1), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalI64vecSafeP(alSym("i64-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i64vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			r2 := xalContractTerm(nth(2, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i64vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("i64vec"), alCat("(aI64VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i64-vec-sum")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("i64vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i64vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ", alTail(r), ")"))
		} else {
			return nil
		}
	} else {
		return xalContractTermF32Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
	}
}

// Check f32-vector construction and typed lane operations in contracts.
// local
func xalContractTermF32Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("f32-vec-len")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("f32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("f32vec")))) {
			return alCons(alSym("int"), alCat("(aF32VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("f32-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-make"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("int"))
			s1 := xalContractAsFloat(nth(1, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) && alTruthy(xalnTagP(r0, alSym("int"))) && (!(s1 == nil))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecMakeTyped ", alTail(r0), " ", s1, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(fr(xalContractFloatList(lr, vt, tsigs, tenv, nil))),
				alCons(alSym("f32vec"), alCat("[", xalJoin(fr, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("f32-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("f32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int")),
				alSym("f32vec"),
				alSym("int"),
				alSym("float"),
				"(aF32VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("f32vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			s2 := xalContractAsFloat(nth(2, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(s2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("f32vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int")))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecSetTyped ", alTail(r0), " ", alTail(r1), " ", s2, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-add")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-add"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("f32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("f32vec")),
				alSym("f32vec"),
				alSym("f32vec"),
				alSym("f32vec"),
				"(aF32VecAddTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-scale")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-scale"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("f32vec"))
			s1 := xalContractAsFloat(nth(1, args), vt, tsigs, tenv)
			if ((!(r0 == nil)) && alTruthy(xalnTagP(r0, alSym("f32vec"))) && (!(s1 == nil))) {
				return alCons(alSym("f32vec"), alCat("(aF32VecScaleTyped ", alTail(r0), " ", s1, ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("f32-vec-dot")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("f32-vec-dot"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("f32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("f32vec")),
				alSym("f32vec"),
				alSym("f32vec"),
				alSym("float"),
				"(aF32VecDotTyped ",
			)
		}
	} else if (alEq(hd, alSym("f32-vec-sum")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("f32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("f32vec")))) {
			return alCons(alSym("float"), alCat("(aF32VecSumTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else {
		return xalContractTermI32Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
	}
}

// Check signed narrow-vector operations in the contract model.
// local
func xalContractTermI32Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("i32-vec-len")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("i32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i32vec")))) {
			return alCons(alSym("int"), alCat("(aI32VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("i32-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-make"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("int")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int")),
				alSym("int"),
				alSym("int"),
				alSym("i32vec"),
				"(aI32VecMakeTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(ir(xalContractIntList(lr, vt, tsigs, tenv, "aI32Wrap", nil))),
				alCons(alSym("i32vec"), alCat("[", xalJoin(ir, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("i32-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int")),
				alSym("i32vec"),
				alSym("int"),
				alSym("int"),
				"(aI32VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i32vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			r2 := xalContractTerm(nth(2, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("i32vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("i32vec"), alCat("(aI32VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("i32-vec-add")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-add"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("i32vec")),
				alSym("i32vec"),
				alSym("i32vec"),
				alSym("i32vec"),
				"(aI32VecAddTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-dot")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("i32-vec-dot"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("i32vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("i32vec")),
				alSym("i32vec"),
				alSym("i32vec"),
				alSym("int"),
				"(aI32VecDotTyped ",
			)
		}
	} else if (alEq(hd, alSym("i32-vec-sum")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("i32vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("i32vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ((", alTail(r), ").map aI32Wrap))"))
		} else {
			return nil
		}
	} else {
		return xalContractTermU8Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
	}
}

// Check byte-vector operations, including the bounded start index of a search.
// local
func xalContractTermU8Vectors(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("u8-vec-len")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("u8vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("u8vec")))) {
			return alCons(alSym("int"), alCat("(aU8VecLenTyped ", alTail(r), ")"))
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("u8-vec-make")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-make"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("int")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int")),
				alSym("int"),
				alSym("int"),
				alSym("u8vec"),
				"(aU8VecMakeTyped ",
			)
		}
	} else if (alEq(hd, alSym("u8-vec-from-list")) && (len_2 == 1)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-from-list"), args, vt)))) {
			return nil
		} else {
			return xalLetOkNil(
				lr(xalLiteralListElems(alHead(args)))(ir(xalContractIntList(lr, vt, tsigs, tenv, "aU8Wrap", nil))),
				alCons(alSym("u8vec"), alCat("[", xalJoin(ir, ", "), "]")),
			)
		}
	} else if (alEq(hd, alSym("u8-vec-ref")) && (len_2 == 2)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-ref"), args, vt)))) {
			return nil
		} else {
			return xalnEmitBinop(
				xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("u8vec")),
				xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int")),
				alSym("u8vec"),
				alSym("int"),
				alSym("int"),
				"(aU8VecRefTyped ",
			)
		}
	} else if (alEq(hd, alSym("u8-vec-set")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-set"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("u8vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			r2 := xalContractTerm(nth(2, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("u8vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("u8vec"), alCat("(aU8VecSetTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("u8-vec-find")) && (len_2 == 3)) {
		if (!(alTruthy(xalVecSafeP(alSym("u8-vec-find"), args, vt)))) {
			return nil
		} else {
			r0 := xalContractTerm(nth(0, args), vt, tsigs, tenv, alSym("u8vec"))
			r1 := xalContractTerm(nth(1, args), vt, tsigs, tenv, alSym("int"))
			r2 := xalContractTerm(nth(2, args), vt, tsigs, tenv, alSym("int"))
			if ((!(r0 == nil)) &&
				(!(r1 == nil)) &&
				(!(r2 == nil)) &&
				alTruthy(xalnTagP(r0, alSym("u8vec"))) &&
				alTruthy(xalnTagP(r1, alSym("int"))) &&
				alTruthy(xalnTagP(r2, alSym("int")))) {
				return alCons(alSym("int"), alCat("(aU8VecFindTyped ", alTail(r0), " ", alTail(r1), " ", alTail(r2), ")"))
			} else {
				return nil
			}
		}
	} else if (alEq(hd, alSym("u8-vec-sum")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("u8vec"))
		if ((!(r == nil)) && alTruthy(xalnTagP(r, alSym("u8vec")))) {
			return alCons(alSym("int"), alCat("(aSumInts ((", alTail(r), ").map aU8Wrap))"))
		} else {
			return nil
		}
	} else {
		return xalContractTermControl(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
	}
}

// Lower null, lengths, branches and scoped contract bindings after primitive dispatch.
// local
func xalContractTermControl(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if (alEq(hd, alSym("null")) && (len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, nil)
		if (r == nil) {
			return nil
		} else if alTruthy(xalListKindP(alHead(r))) {
			return alCons(alSym("bool"), alCat("(", alTail(r), ").isEmpty"))
		} else if alTruthy(xalOptKindP(alHead(r))) {
			return alCons(alSym("bool"), alCat("(", alTail(r), ").isNone"))
		} else if (pairp(alHead(r)) && alEq(alHead(alHead(r)), alSym("rlist"))) {
			return alCons(alSym("bool"), alCat("(decide (", alTail(r), " = AVal.nil))"))
		} else {
			return nil
		}
	} else if ((alEq(hd, alSym("length")) ||
			alEq(hd, alSym("len")) ||
			alEq(hd, alSym("string-length")) ||
			alEq(hd, alSym("vec-len"))) &&
		(len_2 == 1)) {
		r := xalContractTerm(alHead(args), vt, tsigs, tenv, nil)
		if (r == nil) {
			return nil
		} else if (alTruthy(xalnTagP(r, alSym("str"))) &&
			(alEq(hd, alSym("len")) || alEq(hd, alSym("string-length")))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if (alEq(hd, alSym("vec-len")) && alEq(alHead(r), alSym("bvec"))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if (((alEq(hd, alSym("length")) || alEq(hd, alSym("len"))) && alTruthy(xalListKindP(alHead(r)))) ||
			(alEq(hd, alSym("len")) && alTruthy(xalTypedVecLenKindP(alHead(r))))) {
			return alCons(alSym("int"), alCat("(Int.ofNat (", alTail(r), ").length)"))
		} else if alTruthy(xalT18AvalKindP(alHead(r))) {
			return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, nil, expectedK, true)
		} else {
			return nil
		}
	} else if (alEq(hd, alSym("if")) && (len_2 == 3)) {
		condE := nth(0, args)
		ov := xalOptIfVar(condE, vt)
		if (!(ov == nil)) {
			v := alAt(ov, 0)
			ik := alAt(ov, 1)
			nullThen := alAt(ov, 2)
			lv := xalContractVar(v, vt)
			eNone := func() any { if alTruthy(nullThen) { return nth(1, args) }; return nth(2, args) }()
			eSome := func() any { if alTruthy(nullThen) { return nth(2, args) }; return nth(1, args) }()
			vtSome := alPut(vt, v, ik)
			rn0 := xalContractTerm(eNone, vt, tsigs, tenv, expectedK)
			expS := func() any {
				if (!(expectedK == nil)) {
					return expectedK
				} else if (rn0 == nil) {
					return nil
				} else {
					return alHead(rn0)
				}
			}()
			rs := xalContractTerm(eSome, vtSome, tsigs, tenv, expS)
			rn := func() any { if ((rn0 == nil) && (!(rs == nil)) && (expectedK == nil)) { return xalContractTerm(eNone, vt, tsigs, tenv, alHead(rs)) }; return rn0 }()
			if ((!(rn == nil)) && (!(rs == nil)) && (!(xalKindJoin(alHead(rn), alHead(rs)) == nil))) {
				return alCons(xalKindJoin(alHead(rn), alHead(rs)), alCat("(match ", lv, " with | none => ", alTail(rn), " | some ", lv, " => ", alTail(rs), ")"))
			} else {
				return nil
			}
		} else {
			pc := xalContractProp(condE, vt, tsigs, tenv)
			vtT := xalVtAddNzFromPred(condE, vt)
			vtF := xalVtAddNzFromPred([]any{alSym("not"), condE}, vt)
			rt0 := xalContractTerm(nth(1, args), vtT, tsigs, tenv, expectedK)
			expB := func() any {
				if (!(expectedK == nil)) {
					return expectedK
				} else if (rt0 == nil) {
					return nil
				} else {
					return alHead(rt0)
				}
			}()
			rf := xalContractTerm(nth(2, args), vtF, tsigs, tenv, expB)
			rt := func() any { if ((rt0 == nil) && (!(rf == nil)) && (expectedK == nil)) { return xalContractTerm(nth(1, args), vtT, tsigs, tenv, alHead(rf)) }; return rt0 }()
			if ((!(pc == nil)) &&
				(!(rt == nil)) &&
				(!(rf == nil)) &&
				(!(xalKindJoin(alHead(rt), alHead(rf)) == nil))) {
				return alCons(xalKindJoin(alHead(rt), alHead(rf)), alCat("(if _h : ", pc, " then ", alTail(rt), " else ", alTail(rf), ")"))
			} else {
				return nil
			}
		}
	} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
		(len_2 >= 2) &&
		alTruthy(xalProperListP(alHead(args)))) {
		seqP := alEq(hd, alSym("let*"))
		return xalLetOkNil(
			(info(xalContractLetBinds(alHead(args), vt, tsigs, tenv, seqP, nil, nil, vt)))(),
			func() any {
				pnames := alAt(info, 0)
				vstrs := alAt(info, 1)
				vt2 := alAt(info, 2)
				rbody := xalContractPrognTerm(alTail(args), vt2, tsigs, tenv, expectedK)
				if (rbody == nil) {
					return nil
				} else if (alTruthy(seqP) || (pnames == nil) || (alTail(pnames) == nil)) {
					return alCons(alHead(rbody), xalTypedLetStarEmit(pnames, vstrs, alTail(rbody)))
				} else {
					return alCons(alHead(rbody), xalEmitParLetTemps(pnames, vstrs, alTail(rbody), 0, nil))
				}
			}(),
		)
	} else {
		return xalContractTermCall(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
	}
}

// Resolve a constructor, structure operation, or declared function signature in a contract.
// local
func xalContractTermCall(hd any, args any, len_2 any, vt any, tsigs any, tenv any, expectedK any, vmap any, sop any, smap any, dmap any) any {
	if ((!(vmap == nil)) && alHas(vmap, hd)) {
		return xalContractTermAdt(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, smap, dmap)
	} else if ((!(sop == nil)) && alHas(sop, hd)) {
		return xalContractTermStruct(hd, args, len_2, vt, tsigs, tenv, expectedK, sop, smap, dmap)
	} else if alHas(tsigs, hd) {
		sig := alGet(tsigs, hd)
		rk := alAt(sig, 0)
		pks := alAt(sig, 1)
		pvlens := alAt(sig, 2)
		if (!(alTruthy(xalCallVlensOkP(args, pvlens, vt, tsigs)))) {
			return nil
		} else {
			return xalLetOkNil(
				(ra(xalContractCallArgs(args, pks, vt, tsigs, tenv, nil)))(),
				func() any {
					cname := alCat(xalLeanIdent(hd), "_typed")
					astrs := ra
					return alCons(rk, func() any { if (astrs == nil) { return cname }; return alCat("(", cname, " ", xalJoin(astrs, " "), ")") }())
				}(),
			)
		}
	} else {
		return xalT18ExprDispatch(hd, args, len_2, vt, tsigs, tenv, nil, expectedK, true)
	}
}

// Core contract term translator lowering arithmetic, vectors, structs, ADTs, and typed calls into Lean terms.
func xalContractTermCore(expr any, vt any, tsigs any, tenv any, expectedK any) any {
	if numberp(expr) {
		return alCons(alSym("int"), xalLeanInt(expr))
	} else if alEq(expr, true) {
		return alCons(alSym("bool"), "true")
	} else if (expr == nil) {
		if alTruthy(xalOptKindP(expectedK)) {
			return alCons(expectedK, alCat("(none : ", xalKindLeanType(expectedK), ")"))
		} else if (pairp(expectedK) && alEq(alHead(expectedK), alSym("rlist"))) {
			return alCons(expectedK, "AVal.nil")
		} else {
			return alCons(alSym("bool"), "false")
		}
	} else if stringp(expr) {
		return alCons(alSym("str"), xalLeanBytes(expr))
	} else if (!(xalT12SymlitName(expr) == nil)) {
		return alCons(xalT12SymsetKind(expr), alCat("(AVal.sym ", xalLeanStr(xalT12SymlitName(expr)), ")"))
	} else if symbolp(expr) {
		k := alGet(vt, expr)
		if (!(k == nil)) {
			return alCons(k, xalContractVar(expr, vt))
		} else {
			vmap := xalTenvVmap(tenv)
			if ((!(vmap == nil)) && alHas(vmap, expr) && (alAt(alGet(vmap, expr), 2) == nil)) {
				vi := alGet(vmap, expr)
				tname := alAt(vi, 0)
				vname := alAt(vi, 1)
				tps := alAt(vi, 4)
				cname := alCat(xalLeanTypeIdent(tname), ".", xalLeanVariantIdent(vname))
				if (tps == nil) {
					return alCons([]any{alSym("data"), tname, nil}, cname)
				} else if (pairp(expectedK) &&
					alTruthy(xalnTagP(expectedK, alSym("data"))) &&
					alEq(alHead(alTail(expectedK)), tname)) {
					return alCons(expectedK, alCat("(", cname, " : ", xalKindLeanType(expectedK), ")"))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else if (!alTruthy(xalProperListP(expr))) {
		return nil
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		len_2 := xalProperListLen(args)
		aop := xalContractArithOp(hd)
		fxop := xalFxBinIntFn(hd)
		cop := xalContractCmpPropOp(hd)
		vmap := xalTenvVmap(tenv)
		sop := xalTenvSop(tenv)
		smap := xalTenvSmap(tenv)
		dmap := xalTenvDmap(tenv)
		if (!(aop == nil)) {
			if (alEqual(aop, "Int.fdiv") || alEqual(aop, "Int.fmod")) {
				if ((!(len_2 == 2)) || (!(alTruthy(xalDivDivisorSafeP(nth(1, args), vt, nil))))) {
					return nil
				} else {
					return xalLetOkNil(
						(ir(xalIntArgsContract(args, vt, tsigs, tenv, nil, nil)))(),
						alCons(xalIntArithKind(alHead(ir)), xalIntArithTerm(aop, alHead(ir), alTail(ir))),
					)
				}
			} else if (len_2 == 0) {
				if alEqual(aop, "+") {
					return alCons(alSym("int"), "0")
				} else if alEqual(aop, "*") {
					return alCons(alSym("int"), "1")
				} else {
					return nil
				}
			} else if (len_2 == 1) {
				r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("int"))
				if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int"))) || alTruthy(xalUtdIntP(alHead(r)))))) {
					return nil
				} else if alEqual(aop, "-") {
					return alCons(alSym("int"), alCat("(0 - ", alTail(r), ")"))
				} else {
					return r
				}
			} else {
				return xalLetOkNil(
					(ir(xalIntArgsContract(args, vt, tsigs, tenv, nil, nil)))(),
					alCons(xalIntArithKind(alHead(ir)), xalIntArithTerm(aop, alHead(ir), alTail(ir))),
				)
			}
		} else if (!(fxop == nil)) {
			if (!(alTruthy(xalFix61ExprListP(args, vt)))) {
				return nil
			} else if (alEq(hd, alSym("fx-")) && (len_2 == 1)) {
				r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("int"))
				if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
					return nil
				} else {
					return alCons(alSym("int"), alCat("(aFxSubInt 0 ", alTail(r), ")"))
				}
			} else if ((alEq(hd, alSym("fx+")) || alEq(hd, alSym("fx*"))) && (len_2 == 1)) {
				r := xalContractTerm(alHead(args), vt, tsigs, tenv, alSym("int"))
				if ((r == nil) || (!(alTruthy(xalnTagP(r, alSym("int")))))) {
					return nil
				} else {
					return alCons(alSym("int"), alCat("(aFxWrap ", alTail(r), ")"))
				}
			} else if alTruthy(xalFxDivOpP(hd)) {
				if ((!(len_2 == 2)) || (!(alTruthy(xalDivDivisorSafeP(nth(1, args), vt, true))))) {
					return nil
				} else {
					return xalLetOkNil(
						(rs(xalContractTermList(args, vt, tsigs, tenv, alSym("int"), nil)))(),
						alCons(alSym("int"), xalFoldLeft(fxop, alTail(rs), alHead(rs))),
					)
				}
			} else if alTruthy(func() any { if alTruthy(xalIntBinOnlyOpP(hd)) { return (len_2 == 2) }; return (len_2 >= 2) }()) {
				return xalLetOkNil(
					(rs(xalContractTermList(args, vt, tsigs, tenv, alSym("int"), nil)))(),
					alCons(alSym("int"), xalFoldLeft(fxop, alTail(rs), alHead(rs))),
				)
			} else {
				return nil
			}
		} else if (!(cop == nil)) {
			p := xalContractProp(expr, vt, tsigs, tenv)
			if (p == nil) {
				return nil
			} else {
				return alCons(alSym("bool"), alCat("(decide (", p, "))"))
			}
		} else if (alEq(hd, alSym("and")) || alEq(hd, alSym("or")) || alEq(hd, alSym("not"))) {
			p := xalContractProp(expr, vt, tsigs, tenv)
			ko := func() any { if alEq(hd, alSym("not")) { return alCons(true, []any{alSym("bool")}) }; return xalContractBoolOperands(args, vt, tsigs, tenv, nil) }()
			if ((p == nil) || (alHead(ko) == nil)) {
				return nil
			} else {
				return alCons(func() any { if alEq(hd, alSym("not")) { return alSym("bool") }; return xalAndorKind(hd, alTail(ko)) }(), alCat("(decide (", p, "))"))
			}
		} else {
			return xalContractTermI64Vectors(hd, args, len_2, vt, tsigs, tenv, expectedK, vmap, sop, smap, dmap)
		}
	}
}

// Translates a list of contract predicates into Lean `Prop` strings without threading refinements between siblings.
func xalContractPropList(args any, vt any, tsigs any, tenv any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := xalContractProp(alHead(args), vt, tsigs, tenv)
		if (p == nil) {
			return alCons(nil, nil)
		} else {
			return xalContractPropList(alTail(args), vt, tsigs, tenv, alCons(p, acc))
		}
	}
}

// Translates a conjunction of contract predicates left-to-right, threading earlier facts into `vt` for later conjuncts.
func xalContractPropAndList(args any, vt any, tsigs any, tenv any, acc any) any {
	if (args == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := xalContractProp(alHead(args), vt, tsigs, tenv)
		if (p == nil) {
			return alCons(nil, nil)
		} else {
			return xalContractPropAndList(
				alTail(args),
				xalVtAddNzFromPred(alHead(args), vt),
				tsigs,
				tenv,
				alCons(p, acc),
			)
		}
	}
}

// Emits contract `and` via nested dependent `if _h : ... then ... else False` when later clauses call typed functions.
func xalContractPropAndDep(args any, vt any, tsigs any, tenv any) any {
	if (args == nil) {
		return "True"
	} else if (alTail(args) == nil) {
		return xalContractProp(alHead(args), vt, tsigs, tenv)
	} else {
		p1 := xalContractProp(alHead(args), vt, tsigs, tenv)
		if (p1 == nil) {
			return nil
		} else {
			vt1 := xalVtAddNzFromPred(alHead(args), vt)
			p2 := xalContractPropAndDep(alTail(args), vt1, tsigs, tenv)
			if (p2 == nil) {
				return nil
			} else {
				return alCat("(if _h : ", p1, " then ", p2, " else False)")
			}
		}
	}
}

// Emits contract `or` via nested dependent `if _h : ... then True else ...` so negated earlier clauses refine later calls.
func xalContractPropOrDep(args any, vt any, tsigs any, tenv any) any {
	if (args == nil) {
		return "False"
	} else if (alTail(args) == nil) {
		return xalContractProp(alHead(args), vt, tsigs, tenv)
	} else {
		p1 := xalContractProp(alHead(args), vt, tsigs, tenv)
		if (p1 == nil) {
			return nil
		} else {
			vt1 := xalVtAddNzFromPred([]any{alSym("not"), alHead(args)}, vt)
			p2 := xalContractPropOrDep(alTail(args), vt1, tsigs, tenv)
			if (p2 == nil) {
				return nil
			} else {
				return alCat("(if _h : ", p1, " then True else ", p2, ")")
			}
		}
	}
}

// Translates a boolean contract formula (`requires`/`ensures`) into a Lean 4 `Prop` expression.
func xalContractProp(expr any, vt any, tsigs any, tenv any) any {
	if alEq(expr, true) {
		return "True"
	} else if (expr == nil) {
		return "False"
	} else if symbolp(expr) {
		k := alGet(vt, expr)
		if (alEq(k, alSym("bool")) || alEq(k, alSym("tbool"))) {
			return alCat(xalContractVar(expr, vt), " = true")
		} else {
			return nil
		}
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else if (!alTruthy(xalProperListP(expr))) {
		return nil
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		len_2 := xalProperListLen(args)
		cop := xalContractCmpPropOp(hd)
		if alEq(hd, alSym("__xal_t18_all")) {
			return xalT18AllProp(args, vt, tsigs, tenv)
		} else if alEq(hd, alSym("__xal_t18_rec")) {
			return xalT18RecProp(args, vt, tsigs, tenv)
		} else if (alEq(hd, alSym("null")) && (len_2 == 1)) {
			r := xalContractTerm(alHead(args), vt, tsigs, tenv, nil)
			if (r == nil) {
				return nil
			} else if (pairp(alHead(r)) && alEq(alHead(alHead(r)), alSym("rlist"))) {
				return alCat("(", alTail(r), " = AVal.nil)")
			} else if alTruthy(xalListKindP(alHead(r))) {
				return alCat("(", alTail(r), ").isEmpty = true")
			} else if alTruthy(xalOptKindP(alHead(r))) {
				return alCat("(", alTail(r), ").isNone = true")
			} else {
				return nil
			}
		} else if (!(cop == nil)) {
			if ((!(len_2 == 2)) || (alTruthy(xalFxCmpOpP(hd)) && (!(alTruthy(xalFix61ExprListP(args, vt)))))) {
				return nil
			} else {
				r0a := xalContractTerm(nth(0, args), vt, tsigs, tenv, nil)
				r1 := func() any { if (!(r0a == nil)) { return xalContractTerm(nth(1, args), vt, tsigs, tenv, alHead(r0a)) }; return xalContractTerm(nth(1, args), vt, tsigs, tenv, nil) }()
				r0 := func() any { if ((r0a == nil) && (!(r1 == nil))) { return xalContractTerm(nth(0, args), vt, tsigs, tenv, alHead(r1)) }; return r0a }()
				if ((!(r0 == nil)) &&
					(!(r1 == nil)) &&
					alTruthy(func() any {
						if (alEq(hd, alSym("eq")) || alEq(hd, alSym("equal"))) {
							return alOr(
								xalT12SymCmpOkP(alHead(r0), alHead(r1)),
								func() any {
									return alAnd(
										alEqual(alHead(r0), alHead(r1)),
										func() any {
											return xalComparisonKindP(hd, alHead(r0), tenv)
										},
									)
								},
							)
						} else {
							return alOr(
								xalIntOperandPairOkP(alHead(r0), alHead(r1), xalFxCmpOpP(hd)),
								func() any {
									return alAnd(
										alEqual(alHead(r0), alHead(r1)),
										func() any {
											return xalT21aNtCmpKindP(hd, alHead(r0), tenv)
										},
									)
								},
							)
						}
					}())) {
					isFx := xalFxCmpOpP(hd)
					s0 := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", alTail(r0), ")") }; return xalT21aNtCmpTerm(alHead(r0), alTail(r0), tenv) }()
					s1 := func() any { if alTruthy(isFx) { return alCat("(aFxWrap ", alTail(r1), ")") }; return xalT21aNtCmpTerm(alHead(r1), alTail(r1), tenv) }()
					return alCat(s0, " ", cop, " ", s1)
				} else {
					return nil
				}
			}
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
			(len_2 >= 2) &&
			alTruthy(xalProperListP(alHead(args)))) {
			seqP := alEq(hd, alSym("let*"))
			return xalLetOkNil(
				(info(xalContractLetBinds(alHead(args), vt, tsigs, tenv, seqP, nil, nil, vt)))(),
				func() any {
					pnames := alAt(info, 0)
					vstrs := alAt(info, 1)
					vt2 := alAt(info, 2)
					pbody := xalContractPrognProp(alTail(args), vt2, tsigs, tenv)
					if (pbody == nil) {
						return nil
					} else if (alTruthy(seqP) || (pnames == nil) || (alTail(pnames) == nil)) {
						return xalTypedLetStarEmit(pnames, vstrs, pbody)
					} else {
						return xalEmitParLetTemps(pnames, vstrs, pbody, 0, nil)
					}
				}(),
			)
		} else if alEq(hd, alSym("and")) {
			if (len_2 == 0) {
				return "True"
			} else if (len_2 == 1) {
				return xalContractProp(alHead(args), vt, tsigs, tenv)
			} else if alTruthy(xalExprHasTsigsCallP(alTail(args), tsigs)) {
				return xalContractPropAndDep(args, vt, tsigs, tenv)
			} else {
				return xalLetOkNil(
					(ps(xalContractPropAndList(args, vt, tsigs, tenv, nil)))(),
					xalFoldInfix("∧", alTail(ps), alHead(ps)),
				)
			}
		} else if alEq(hd, alSym("or")) {
			if (len_2 == 0) {
				return "False"
			} else if (len_2 == 1) {
				return xalContractProp(alHead(args), vt, tsigs, tenv)
			} else if alTruthy(xalExprHasTsigsCallP(alTail(args), tsigs)) {
				return xalContractPropOrDep(args, vt, tsigs, tenv)
			} else {
				return xalLetOkNil(
					(ps(xalContractPropList(args, vt, tsigs, tenv, nil)))(),
					xalFoldInfix("∨", alTail(ps), alHead(ps)),
				)
			}
		} else if alEq(hd, alSym("not")) {
			if (!(len_2 == 1)) {
				return nil
			} else {
				p := xalContractProp(alHead(args), vt, tsigs, tenv)
				if (p == nil) {
					return nil
				} else {
					return alCat("(¬ (", p, "))")
				}
			}
		} else if (alEq(hd, alSym("if")) && (len_2 == 3)) {
			condE := nth(0, args)
			ov := xalOptIfVar(condE, vt)
			if (!(ov == nil)) {
				v := alAt(ov, 0)
				ik := alAt(ov, 1)
				nullThen := alAt(ov, 2)
				lv := xalContractVar(v, vt)
				eNone := func() any { if alTruthy(nullThen) { return nth(1, args) }; return nth(2, args) }()
				eSome := func() any { if alTruthy(nullThen) { return nth(2, args) }; return nth(1, args) }()
				pn := xalContractProp(eNone, vt, tsigs, tenv)
				ps := xalContractProp(eSome, alPut(vt, v, ik), tsigs, tenv)
				if ((!(pn == nil)) && (!(ps == nil))) {
					return alCat("(match ", lv, " with | none => ", pn, " | some ", lv, " => ", ps, ")")
				} else {
					return nil
				}
			} else {
				pc := xalContractProp(condE, vt, tsigs, tenv)
				vtT := xalVtAddNzFromPred(condE, vt)
				vtF := xalVtAddNzFromPred([]any{alSym("not"), condE}, vt)
				pt := xalContractProp(nth(1, args), vtT, tsigs, tenv)
				pf := xalContractProp(nth(2, args), vtF, tsigs, tenv)
				if ((!(pc == nil)) && (!(pt == nil)) && (!(pf == nil))) {
					return alCat("(if _h : ", pc, " then ", pt, " else ", pf, ")")
				} else {
					return nil
				}
			}
		} else {
			rt := xalContractTerm(expr, vt, tsigs, tenv, alSym("bool"))
			if alTruthy(xalBoolishP(rt)) {
				return alCat(alTail(rt), " = true")
			} else {
				return nil
			}
		}
	}
}

// Emits `(_h_reqN : Prop)` hypothesis binders for a `<name>_spec` theorem while threading preconditions into `vt`.
func xalContractReqParams(reqs any, idx any, vt any, tsigs any, tenv any, acc any) any {
	if (reqs == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := xalContractProp(alHead(reqs), vt, tsigs, tenv)
		if (p == nil) {
			return alCons(nil, nil)
		} else {
			return xalContractReqParams(
				alTail(reqs),
				alWrap((idx + 1)),
				xalVtAddNzFromPred(alHead(reqs), vt),
				tsigs,
				tenv,
				alCons(alCat("(_h_req", alStr(idx), " : ", p, ")"), acc),
			)
		}
	}
}

// Emits auto-discharged `(_h_reqN : Prop := by ...)` precondition binders on recursive/contracted `_typed` functions.
func xalRecReqBinders(reqs any, idx any, vt any, tsigs any, tenv any, acc any) any {
	if (reqs == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := xalContractProp(alHead(reqs), vt, tsigs, tenv)
		if (p == nil) {
			return alCons(nil, nil)
		} else {
			return xalRecReqBinders(
				alTail(reqs),
				alWrap((idx + 1)),
				xalVtAddNzFromPred(alHead(reqs), vt),
				tsigs,
				tenv,
				alCons(alCat("(_h_req", alStr(idx), " : ", p, " := ", xalT18ReqTac(tenv), ")"), acc),
			)
		}
	}
}

// Generates the ordered list of `_h_req0`, `_h_req1`, ... hypothesis names passed to a `_typed` call in its spec theorem.
func xalRecReqNames(reqs any, idx any, acc any) any {
	if (reqs == nil) {
		return reverse(acc)
	} else {
		return xalRecReqNames(alTail(reqs), alWrap((idx + 1)), alCons(alCat("_h_req", alStr(idx)), acc))
	}
}

// Formats encoded Lean parameter variable names separated by spaces for function application.
func xalFmtParamNames(params any, acc any) any {
	if (params == nil) {
		return xalJoin(reverse(acc), " ")
	} else {
		return xalFmtParamNames(alTail(params), alCons(xalLeanVar(alHead(params)), acc))
	}
}

// Iteratively checks whether any expression in a worklist mentions a target symbol (e.g. `result` in `ensures`).
func xalExprMentionsSymWork(work any, target any) any {
	if (work == nil) {
		return nil
	} else {
		cur := alHead(work)
		rem := alTail(work)
		if symbolp(cur) {
			if alEq(cur, target) {
				return true
			} else {
				return xalExprMentionsSymWork(rem, target)
			}
		} else if pairp(cur) {
			return xalExprMentionsSymWork(alCons(alHead(cur), alCons(alTail(cur), rem)), target)
		} else {
			return xalExprMentionsSymWork(rem, target)
		}
	}
}

// Collects transitive non-recursive `_typed` callees so non-recursive spec theorems can unfold them via `dsimp only`.
func xalCollectTypedCalleesLoop(work any, cg any, nf any, tsigs any, visited any, acc any) any {
	if (work == nil) {
		return reverse(acc)
	} else {
		cur := alHead(work)
		rem := alTail(work)
		if alHas(visited, cur) {
			return xalCollectTypedCalleesLoop(rem, cg, nf, tsigs, visited, acc)
		} else {
			visited1 := alPut(visited, cur, true)
			callees := alGet(cg, cur)
			work1 := xalAppendFast(callees, rem)
			acc1 := func() any { if (alHas(tsigs, cur) && (!(alHas(nf, cur)))) { return alCons(alCat(xalLeanIdent(cur), "_typed"), acc) }; return acc }()
			return xalCollectTypedCalleesLoop(work1, cg, nf, tsigs, visited1, acc1)
		}
	}
}

// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments in O(N) time.
// local
func xalFmtTryUnfoldsLoop(callees XalStrlist, acc any) string {
	if (callees == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalFmtTryUnfoldsLoop(
			alTail(callees),
			alCons(alCat("(try unfold ", alHead(callees), " at *); "), acc),
		)
	}
}

// Builds a chain of guarded per-callee `(try unfold <c> at *);` tactic fragments.
// `unfold` in Lean 4 is strict and aborts when any listed identifier is absent from
// the goal, so we must guard each callee individually (a helper called only inside
// `(requires ...)` lives in `_h_req*` hypotheses, not the goal; `at *` reaches them).
// local
func xalFmtTryUnfolds(callees XalStrlist, acc string) string {
	if (callees == nil) {
		return acc
	} else {
		return alCat(acc, xalFmtTryUnfoldsLoop(callees, nil))
	}
}

// Wave-T11 `i64 <: int` widening: reports whether any type in a list is the fix61-ranged `i64`/`fixnum`.
func xalAnyI64TypeP(tys any) any {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xalI64TypeP(alHead(tys))) {
		return true
	} else {
		return xalAnyI64TypeP(alTail(tys))
	}
}

// Reports whether any type in a list is the exact arbitrary-precision `int`.
func xalAnyIntExactTypeP(tys any) any {
	if (!pairp(tys)) {
		return nil
	} else if alTruthy(xalIntExactTypeP(alHead(tys))) {
		return true
	} else {
		return xalAnyIntExactTypeP(alTail(tys))
	}
}

// True exactly where a function widens `i64` into an exact `int` position (an `i64` parameter together with
// an exact `int` parameter or return type), the only signatures that need the widened fix61 range facts.
func xalWidensI64ToIntP(ptypes any, retTy any) any {
	return alAnd(
		xalAnyI64TypeP(ptypes),
		func() any {
			return alOr(xalIntExactTypeP(retTy), func() any { return xalAnyIntExactTypeP(ptypes) })
		},
	)
}

// Emits `(_h_fix61_N : -2^60 <= x /\ x <= 2^60-1)` hypothesis binders carrying each `i64` parameter's runtime
// range into a `_spec` theorem, so a value widened to the exact `int` keeps its fix61 bounds.  The runtime
// `aIn61` parameter guard rejects every out-of-range argument before the body runs, so the hypothesis holds
// on exactly the runs the partial-correctness statement is about.
func xalFix61SpecBinders(params any, ptypes any, idx any, acc any) any {
	if ((params == nil) || (!pairp(ptypes))) {
		return reverse(acc)
	} else {
		p := alHead(params)
		ty := alHead(ptypes)
		return xalFix61SpecBinders(
			alTail(params),
			alTail(ptypes),
			alWrap((idx + 1)),
			func() any { if alTruthy(xalI64TypeP(ty)) { return alCons(alCat("(_h_fix61_", alStr(idx), " : -1152921504606846976 ≤ ", xalLeanVar(p), " ∧ ", xalLeanVar(p), " ≤ 1152921504606846975)"), acc) }; return acc }(),
		)
	}
}

// Emits a Lean `<name>_spec` theorem (plus `#print axioms`) proving a function's `ensures` contract under its length, record, and `requires` hypotheses.
func xalTryEmitSpecTheorem(lname any, nm any, params any, pkinds any, ptypes any, retTy any, vfacts any, rfacts any, reqs any, ens any, retK any, vt0 any, tsigs any, tenv any, cg any, nf any, isRec any, hasReqs any) any {
	if (ens == nil) {
		return ""
	} else {
		rparams := xalContractReqParams(reqs, 0, vt0, tsigs, tenv, nil)
		if (alHead(rparams) == nil) {
			return ""
		} else {
			resBinder := "__xal_result"
			letBinder := func() any { if alTruthy(xalExprMentionsSymWork(ens, alSym("result"))) { return resBinder }; return "_" }()
			vtReq := xalVtAddNzFromPreds(reqs, vt0)
			vtEns := alPut(xalVtPutVar(vtReq, alSym("result"), retK), 8, resBinder)
			epRes := xalContractPropList(ens, vtEns, tsigs, tenv, nil)
			if (alHead(epRes) == nil) {
				return ""
			} else {
				eprops := alTail(epRes)
				ensProp := func() any { if (alTail(eprops) == nil) { return alHead(eprops) }; return xalFoldInfix("∧", alTail(eprops), alHead(eprops)) }()
				tpstr := xalFmtTypedParamsLoop(params, pkinds, nil)
				vlstrs := xalVlenSpecBinders(vfacts, 0, nil)
				rcstrs := xalT18RecSpecBinders(rfacts, 0, nil)
				fixstrs := func() any {
					if (alTruthy(xalWidensI64ToIntP(ptypes, retTy)) ||
						alTruthy(xalT18NeedsFix61P(ptypes, retTy, xalTenvRmap(tenv)))) {
						return xalFix61SpecBinders(params, ptypes, 0, nil)
					} else {
						return nil
					}
				}()
				rstrs := xalAppendFast(vlstrs, xalAppendFast(rcstrs, xalAppendFast(alTail(rparams), fixstrs)))
				allBinders := func() any {
					if (rstrs == nil) {
						return tpstr
					} else if (alLen(tpstr) == 0) {
						return xalJoin(rstrs, " ")
					} else {
						return alCat(tpstr, " ", xalJoin(rstrs, " "))
					}
				}()
				pnames := xalFmtParamNames(params, nil)
				vlnames := xalVlenArgNames(vfacts, 0, nil)
				rcnames := xalT18RecArgNames(rfacts, 0, nil)
				reqnames := func() any { if alTruthy(hasReqs) { return xalRecReqNames(reqs, 0, nil) }; return nil }()
				rnames := xalJoin(xalAppendFast(vlnames, xalAppendFast(rcnames, reqnames)), " ")
				callArgs := func() any {
					if ((alLen(pnames) == 0) && (alLen(rnames) == 0)) {
						return ""
					} else if (alLen(pnames) == 0) {
						return rnames
					} else if (alLen(rnames) == 0) {
						return pnames
					} else {
						return alCat(pnames, " ", rnames)
					}
				}()
				callRhs := func() any { if (alLen(callArgs) == 0) { return alCat(lname, "_typed") }; return alCat(lname, "_typed ", callArgs) }()
				sigBinders := func() any { if (alLen(allBinders) == 0) { return "" }; return alCat(" ", allBinders) }()
				unfoldCallees := func() any {
					if (alTruthy(isRec) || (cg == nil)) {
						return []any{alCat(lname, "_typed")}
					} else {
						cExtra := xalCollectCallsLoop(xalAppendFast(reqs, ens), tsigs, nil)
						return xalCollectTypedCalleesLoop(
							xalAppendFast(alGet(cg, nm), cExtra),
							cg,
							nf,
							tsigs,
							alPut(map[any]any{}, nm, true),
							[]any{alCat(lname, "_typed")},
						)
					}
				}()
				gargs := xalT18GrindArgs(tenv)
				proofTac := func() any { if alTruthy(isRec) { return alCat("  fun_induction ", callRhs, " <;> (try simp_all +zetaDelta) <;>\n", "    (repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all +zetaDelta | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "    all_goals (try omega); all_goals (try (simp_all +zetaDelta; omega)); all_goals (try decide); all_goals (try grind [", gargs, "])\n") }; return alCat("  ", xalFmtTryUnfolds(unfoldCallees, ""), "\n", "    first\n", "    | rfl\n", "    | omega\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf] at *; omega)\n", "    | (simp only [aFxWrap, aFxModVal, aFxHalf]; decide)\n", "    | grind (splits := 32)\n", "    | grind [", gargs, "]\n", "    | (dsimp only; grind [aFxWrap_of_bounds, aFxWrap_aFxMulInt, aFxWrap_aFxAddInt, aFxWrap_aFxSubInt, aFxWrap_aFxDivInt, aFxAddInt, aFxSubInt, aFxMulInt_of_small])\n", "    | ((repeat (first | rfl | omega | apply And.intro | (split <;> try dsimp only) | simp_all | (simp only [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega) | (apply Int.mul_pos <;> omega) | (apply Int.mul_nonneg <;> omega) | decide | grind [", gargs, "]));\n", "       all_goals (try omega); all_goals (try (simp_all; omega)); all_goals (try decide); all_goals (try grind [", gargs, "]))\n") }()
				return alCat("set_option linter.unusedSimpArgs false in\n", "theorem ", lname, "_spec", sigBinders, " :\n", "    let ", letBinder, " := ", callRhs, "\n", "    ", ensProp, " := by\n", proofTac, "#print axioms ", lname, "_spec\n\n")
			}
		}
	}
}

// Emits a `@[simp] private theorem __xal_vlen_<name>` recording the exact return length of a non-recursive length-indexed vector helper.
// local
func xalTryEmitVlenTheorem(lname any, nm any, params any, pkinds any, vfacts any, reqs any, retVlen any, vt0 any, tsigs any, tenv any, cg any, nf any, hasReqs any) any {
	rparams := xalContractReqParams(reqs, 0, vt0, tsigs, tenv, nil)
	if (alHead(rparams) == nil) {
		return ""
	} else {
		tpstr := xalFmtTypedParamsLoop(params, pkinds, nil)
		vlstrs := xalVlenSpecBinders(vfacts, 0, nil)
		rstrs := xalAppendFast(vlstrs, alTail(rparams))
		allBinders := func() any {
			if (rstrs == nil) {
				return tpstr
			} else if (alLen(tpstr) == 0) {
				return xalJoin(rstrs, " ")
			} else {
				return alCat(tpstr, " ", xalJoin(rstrs, " "))
			}
		}()
		pnames := xalFmtParamNames(params, nil)
		vlnames := xalVlenArgNames(vfacts, 0, nil)
		reqnames := func() any { if alTruthy(hasReqs) { return xalRecReqNames(reqs, 0, nil) }; return nil }()
		rnames := xalJoin(xalAppendFast(vlnames, reqnames), " ")
		callArgs := func() any {
			if ((alLen(pnames) == 0) && (alLen(rnames) == 0)) {
				return ""
			} else if (alLen(pnames) == 0) {
				return rnames
			} else if (alLen(rnames) == 0) {
				return pnames
			} else {
				return alCat(pnames, " ", rnames)
			}
		}()
		callRhs := func() any { if (alLen(callArgs) == 0) { return alCat(lname, "_typed") }; return alCat(lname, "_typed ", callArgs) }()
		sigBinders := func() any { if (alLen(allBinders) == 0) { return "" }; return alCat(" ", allBinders) }()
		unfoldCallees := func() any {
			if (cg == nil) {
				return []any{alCat(lname, "_typed")}
			} else {
				return xalCollectTypedCalleesLoop(
					alGet(cg, nm),
					cg,
					nf,
					tsigs,
					alPut(map[any]any{}, nm, true),
					[]any{alCat(lname, "_typed")},
				)
			}
		}()
		return alCat("set_option linter.unusedSimpArgs false in\n", "@[simp] private theorem __xal_vlen_", lname, sigBinders, " :\n", "    (", callRhs, ").length = ", alStr(retVlen), " := by\n", "  dsimp only [", xalJoin(unfoldCallees, ", "), "]; repeat (first | rfl | (split <;> try dsimp only) | omega | simp_all)\n\n")
	}
}

// Translates a single `decreases` expression into a Lean well-founded termination measure (`.toNat` or `sizeOf`).
func xalDecAtom(expr any, vt any, tsigs any, tenv any) any {
	r := xalTypedExpr(expr, vt, tsigs, tenv, nil, nil)
	if (r == nil) {
		return nil
	} else {
		k := alHead(r)
		s := alTail(r)
		if alEq(k, alSym("int")) {
			if numberp(expr) {
				return alCat("Int.toNat ", s)
			} else {
				return alCat(s, ".toNat")
			}
		} else if (alEq(k, alSym("i64vec")) ||
			alEq(k, alSym("i32vec")) ||
			alEq(k, alSym("u8vec")) ||
			alEq(k, alSym("f32vec")) ||
			alEq(k, alSym("f64vec")) ||
			alEq(k, alSym("bvec")) ||
			alTruthy(xalListKindP(k)) ||
			(pairp(k) && alTruthy(xalnTagP(k, alSym("data"))))) {
			return alCat("sizeOf ", s)
		} else {
			return nil
		}
	}
}

// `(>= m 0)` obligations for every int-kinded `decreases` measure (list/vector/ADT sizes are never negative).
func xalDecNonnegObligations(decs any, vt any, tsigs any, tenv any, acc any) any {
	if (decs == nil) {
		return reverse(acc)
	} else {
		r := xalTypedExpr(alHead(decs), vt, tsigs, tenv, nil, nil)
		return xalDecNonnegObligations(
			alTail(decs),
			vt,
			tsigs,
			tenv,
			func() any { if ((!(r == nil)) && alEq(alHead(r), alSym("int"))) { return alCons([]any{alSym(">="), alHead(decs), 0}, acc) }; return acc }(),
		)
	}
}

// Translates all expressions in a `(decreases ...)` clause into Lean termination measure components.
func xalDecList(decs any, vt any, tsigs any, tenv any, acc any) any {
	if (decs == nil) {
		return alCons(true, reverse(acc))
	} else {
		a := xalDecAtom(alHead(decs), vt, tsigs, tenv)
		if (a == nil) {
			return alCons(nil, nil)
		} else {
			return xalDecList(alTail(decs), vt, tsigs, tenv, alCons(a, acc))
		}
	}
}

// Emits Lean `termination_by` and `decreasing_by` clauses from a function's `decreases` measure expressions.
func xalEmitTerminationBy(decs any, vt any, tsigs any, tenv any) any {
	return xalLetOkNil(
		(ms(xalDecList(decs, vt, tsigs, tenv, nil)))(),
		func() any {
			if (ms == nil) {
				return nil
			} else {
				meas := func() any { if (alTail(ms) == nil) { return alHead(ms) }; return alCat("(", xalJoin(ms, ", "), ")") }()
				return alCat("\ntermination_by ", meas, "\ndecreasing_by all_goals (try simp_wf); first | omega | simp_all | (simp_all; omega)")
			}
		}(),
	)
}

// Checks whether any parameter has an inductive `data` type, enabling structural recursion without `decreases`.
func xalHasDataParamP(pkinds any) any {
	if (pkinds == nil) {
		return nil
	} else {
		k := alHead(pkinds)
		if (pairp(k) && alTruthy(xalnTagP(k, alSym("data")))) {
			return true
		} else {
			return xalHasDataParamP(alTail(pkinds))
		}
	}
}

// Removes a list of shadowed type-parameter symbols from a struct/data declaration map.
func xalMapDelSyms(m any, syms any) any {
	if ((syms == nil) || (m == nil)) {
		return m
	} else {
		return xalMapDelSyms(
			func() any { if alHas(m, alHead(syms)) { return alDel(m, alHead(syms)) }; return m }(),
			alTail(syms),
		)
	}
}

// Extracts a `{fn-sym -> (ret-len . param-vlens)}` map from `tsigs` for return-length propagation in `vt` key 14.
// local
func xalTsigsRetVlensLoop(ks any, tsigs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		sig := alGet(tsigs, k)
		vl := alAt(sig, 3)
		return xalTsigsRetVlensLoop(
			alTail(ks),
			tsigs,
			func() any { if (vl == nil) { return acc }; return alPut(acc, k, alCons(vl, alAt(sig, 2))) }(),
		)
	}
}

// Extracts the set of `tsigs` functions declared to return `i64` for `vt` key 15: their results are runtime
// range-guarded fixnums, so an `fx*` operand may be a call to one.  A function declared `-> int` shares the
// `'int` KIND but returns an EXACT integer with no 61-bit guard, so entry 4 of its signature marks it exact
// and it is excluded here.
// local
func xalTsigsFix61FnsLoop(ks any, tsigs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		sig := alGet(tsigs, k)
		return xalTsigsFix61FnsLoop(
			alTail(ks),
			tsigs,
			func() any { if (alEq(alAt(sig, 0), alSym("int")) && (!alTruthy(xalTsigRetExactP(sig)))) { return alPut(acc, k, true) }; return acc }(),
		)
	}
}

// True when a `tsigs` entry records an exact arbitrary-precision `int` return type.
// local
func xalTsigRetExactP(sig any) any {
	return ((alLen(sig) >= 5) && (!(alAt(sig, 4) == nil)))
}

// Build the `(fn-vlens . fn-fix61)` incremental cache once from an existing `tsigs` map.
// local
func xalTsigsMakeCache(tsigs any) any {
	if ((tsigs == nil) || (alLen(tsigs) == 0)) {
		return alCons(map[any]any{}, map[any]any{})
	} else {
		ks := mapKeys(tsigs)
		return alCons(xalTsigsRetVlensLoop(ks, tsigs, map[any]any{}), xalTsigsFix61FnsLoop(ks, tsigs, map[any]any{}))
	}
}

// Update the `(fn-vlens . fn-fix61)` cache in O(1) when one new typed signature is registered.
// local
func xalTsigsCacheAdd(cache any, nm any, sig any) any {
	vl := alAt(sig, 3)
	vlens := func() any { if (vl == nil) { return alHead(cache) }; return alPut(alHead(cache), nm, alCons(vl, alAt(sig, 2))) }()
	fix61 := func() any { if (alEq(alAt(sig, 0), alSym("int")) && (!alTruthy(xalTsigRetExactP(sig)))) { return alPut(alTail(cache), nm, true) }; return alTail(cache) }()
	return alCons(vlens, fix61)
}

// Emits a native `<name>_typed` companion using pre-indexed `tcache = (fn-vlens . fn-fix61)` in O(1) per defun.
// local
func xalTryEmitTypedDefunC(d any, tsigs any, tcache any, tenv any, cg any, nf any, isRec any, inMutual any) any {
	nm := alAt(d, 0)
	lname := xalLeanIdent(nm)
	params := alAt(d, 1)
	body := alAt(d, 2)
	ptypes := alAt(d, 3)
	retTy := alAt(d, 4)
	reqs := alAt(d, 6)
	ens := alAt(d, 7)
	decs := alAt(d, 8)
	fnTparams := alAt(d, 12)
	hasEns := (!(ens == nil))
	hasContract := alOr(
		(!(reqs == nil)),
		func() any {
			return alOr(hasEns, func() any { return (!(decs == nil)) })
		},
	)
	failMsg := alCat("Lean verify error: cannot extract contract for ", alStr(nm))
	smap := xalMapDelSyms(xalTenvSmap(tenv), fnTparams)
	dmap := xalMapDelSyms(xalTenvDmap(tenv), fnTparams)
	tenv1 := func() any { if (fnTparams == nil) { return tenv }; return []any{smap, dmap, xalTenvVmap(tenv), xalTenvSop(tenv), nil, xalTenvRmap(tenv)} }()
	retK := func() any { if ((!(fnTparams == nil)) && (!alTruthy(hasContract))) { return nil }; return xalTypeKind(retTy, smap, dmap) }()
	if ((retK == nil) || (body == nil) || (alTruthy(isRec) && alTruthy(inMutual))) {
		if alTruthy(hasContract) {
			return []any{nil, failMsg, tsigs}
		} else {
			return []any{true, "", tsigs}
		}
	} else {
		pksRes := xalTypedParamKinds(ptypes, smap, dmap, nil)
		if (alHead(pksRes) == nil) {
			if alTruthy(hasContract) {
				return []any{nil, failMsg, tsigs}
			} else {
				return []any{true, "", tsigs}
			}
		} else {
			pkinds := alTail(pksRes)
			recOk := alOr(
				(!alTruthy(isRec)),
				func() any {
					return alOr((!(decs == nil)), func() any { return xalHasDataParamP(pkinds) })
				},
			)
			if (!alTruthy(recOk)) {
				if alTruthy(hasContract) {
					return []any{nil, failMsg, tsigs}
				} else {
					return []any{true, "", tsigs}
				}
			} else {
				allowBig := alAnd(
					pairp(retK),
					func() any {
						return alAnd(xalnTagP(retK, alSym("struct")), func() any { return (!alTruthy(xalMvAllI64P(ptypes))) })
					},
				)
				vfacts := xalVlenParamFacts(params, ptypes, nil)
				rfacts := xalT18RecParamFacts(params, ptypes, xalTenvRmap(tenv1), nil)
				paramVlens := xalParamVlensList(ptypes, nil)
				retVlen := xalPackedVecTypeLen(retTy)
				fnVlens := func() any { if (tcache == nil) { return map[any]any{} }; return alHead(tcache) }()
				fnFix61 := func() any { if ((tcache == nil) || (!(allowBig == nil))) { return map[any]any{} }; return alTail(tcache) }()
				vt0a := xalVtMarkVlenParams(vfacts, xalTypedBindVars(params, pkinds, ptypes, map[any]any{}, allowBig))
				vt0b := func() any { if (alLen(fnVlens) == 0) { return vt0a }; return alPut(vt0a, 14, fnVlens) }()
				vt0 := func() any { if (alLen(fnFix61) == 0) { return vt0b }; return alPut(vt0b, 15, fnFix61) }()
				hasReqs := (!(reqs == nil))
				rrRes := func() any { if alTruthy(hasReqs) { return xalRecReqBinders(reqs, 0, vt0, tsigs, tenv1, nil) }; return alCons(true, nil) }()
				if (alHead(rrRes) == nil) {
					if alTruthy(hasContract) {
						return []any{nil, failMsg, tsigs}
					} else {
						return []any{true, "", tsigs}
					}
				} else {
					vt := xalVtAddNzFromPreds(reqs, vt0)
					tsigsBody := alPut(tsigs, nm, []any{retK, pkinds, paramVlens, retVlen, xalIntExactTypeP(retTy)})
					bres := xalTypedProgn(body, vt, tsigsBody, tenv1, retK)
					if ((bres == nil) ||
						(!(alTruthy(xalKindBoundaryOkP(alHead(bres), retK, nil)))) ||
						((!(retVlen == nil)) && (!(alEqual(xalPrognExactVecLen(body, vt, tsigsBody), retVlen))))) {
						if alTruthy(hasContract) {
							return []any{nil, failMsg, tsigs}
						} else {
							return []any{true, "", tsigs}
						}
					} else {
						measure := func() any { if (decs == nil) { return "" }; return xalEmitTerminationBy(decs, vt, tsigsBody, tenv1) }()
						termStr := func() any { if alTruthy(isRec) { return measure }; return "" }()
						if (measure == nil) {
							if alTruthy(hasContract) {
								return []any{nil, failMsg, tsigs}
							} else {
								return []any{true, "", tsigs}
							}
						} else {
							tpstr := xalFmtTypedParamsLoop(params, pkinds, nil)
							vlstrs := xalVlenTypedBinders(vfacts, 0, nil)
							rcstrs := xalT18RecTypedBinders(rfacts, 0, tenv1, nil)
							rrstrs := xalAppendFast(vlstrs, xalAppendFast(rcstrs, alTail(rrRes)))
							allPstr := func() any {
								if (rrstrs == nil) {
									return tpstr
								} else if (alLen(tpstr) == 0) {
									return xalJoin(rrstrs, " ")
								} else {
									return alCat(tpstr, " ", xalJoin(rrstrs, " "))
								}
							}()
							rstr := xalKindLeanType(retK)
							emitBody := alTail(bres)
							mens := xalDecNonnegObligations(decs, vt0, tsigsBody, tenv1, nil)
							specEns := xalAppendFast(ens, mens)
							singleInv := alAnd(
								(mens == nil),
								func() any {
									return alAnd(
										(xalProperListLen(ens) == 1),
										func() any {
											return alAnd(pairp(alHead(ens)), func() any { return xalT18ContractHeadP(alHead(alHead(ens))) })
										},
									)
								},
							)
							invThm := func() any {
								if ((!alTruthy(isRec)) &&
									(!(alTruthy(xalStrContainsP(emitBody, "aVecSetChecked")))) &&
									(!(alTruthy(xalStrContainsP(emitBody, "aMapPutChecked")))) &&
									(!alTruthy(xalT21cCheckedBodyP(emitBody)))) {
									return xalT18EmitInvTheorem(
										lname,
										params,
										pkinds,
										ptypes,
										retTy,
										retK,
										vfacts,
										rfacts,
										reqs,
										vt0,
										tsigsBody,
										tenv1,
										hasReqs,
										singleInv,
									)
								} else {
									return ""
								}
							}()
							tsimpAttr := func() any {
								if ((!alTruthy(isRec)) &&
									(alLen(emitBody) < 512) &&
									(alLen(invThm) == 0) &&
									(!(alTruthy(xalStrContainsP(emitBody, "aVecSetChecked")))) &&
									(!(alTruthy(xalStrContainsP(emitBody, "aMapPutChecked")))) &&
									(!alTruthy(xalT21cCheckedBodyP(emitBody)))) {
									return "@[simp] "
								} else {
									return ""
								}
							}()
							tdef := func() any { if (alLen(allPstr) == 0) { return alCat(tsimpAttr, "def ", lname, "_typed : ", rstr, " :=\n  ", emitBody, termStr, "\n\n") }; return alCat(tsimpAttr, "def ", lname, "_typed ", allPstr, " : ", rstr, " :=\n  ", emitBody, termStr, "\n\n") }()
							vlenThm := func() any {
								if ((!alTruthy(isRec)) && (!alTruthy(hasReqs)) && (!(retVlen == nil))) {
									return xalTryEmitVlenTheorem(
										lname,
										nm,
										params,
										pkinds,
										vfacts,
										reqs,
										retVlen,
										vt0,
										tsigsBody,
										tenv1,
										cg,
										nf,
										hasReqs,
									)
								} else {
									return ""
								}
							}()
							specThm := xalTryEmitSpecTheorem(
								lname,
								nm,
								params,
								pkinds,
								ptypes,
								retTy,
								vfacts,
								rfacts,
								reqs,
								specEns,
								retK,
								vt0,
								tsigsBody,
								tenv1,
								cg,
								nf,
								isRec,
								hasReqs,
							)
							tsigsOut := func() any { if ((!(retVlen == nil)) && (alLen(vlenThm) == 0)) { return alPut(tsigs, nm, []any{retK, pkinds, paramVlens, nil}) }; return tsigsBody }()
							if ((!(specEns == nil)) && (alLen(specThm) == 0)) {
								return []any{nil, failMsg, tsigs}
							} else {
								return []any{true, alCat(tdef, vlenThm, specThm, invThm), tsigsOut}
							}
						}
					}
				}
			}
		}
	}
}

// Emits a native `<name>_typed` companion (and optional `<name>_spec` theorem); fails closed if a contracted fn cannot lower.
func xalTryEmitTypedDefun(d any, tsigs any, tenv any, cg any, nf any, isRec any, inMutual any) any {
	return xalTryEmitTypedDefunC(d, tsigs, xalTsigsMakeCache(tsigs), tenv, cg, nf, isRec, inMutual)
}

// Attaches (or clears) a declaration's generic type-parameter list in `tenv` so only in-scope type params skip guards.
func xalTenvWithTparams(tenv any, tps any) any {
	if (tenv == nil) {
		return nil
	} else {
		return []any{alAt(tenv, 0), alAt(tenv, 1), alAt(tenv, 2), alAt(tenv, 3), tps, xalTenvRmap(tenv)}
	}
}

// Emits a non-recursive `AVal` function plus optional `_int`, `_typed`, and `_spec` companions using cached `tcache`.
// local
func xalEmitNonfuelDefunC(d any, nf any, tsigs any, tcache any, tenv any, cg any) any {
	tres := xalTryEmitTypedDefunC(d, tsigs, tcache, tenv, cg, nf, nil, nil)
	if (alAt(tres, 0) == nil) {
		return tres
	} else {
		nm := alAt(d, 0)
		lname := xalLeanIdent(nm)
		params := alAt(d, 1)
		body := alAt(d, 2)
		smap := xalTenvSmap(tenv)
		dmap := xalTenvDmap(tenv)
		tenvFn := xalTenvWithTparams(tenv, alAt(d, 12))
		doc := xalEmitDefunDoc(d, smap, dmap)
		pstr := xalFmtParamsLoop(params, "AVal", nil)
		bstr := xalFnI64Guard(d, xalEmitProgn(body, nf, nil, tenvFn, params), tenvFn)
		head := alCat(doc, func() any { if (alLen(pstr) == 0) { return alCat("def ", lname, " : AVal :=\n  ", bstr, "\n\n") }; return alCat("def ", lname, " ", pstr, " : AVal :=\n  ", bstr, "\n\n") }())
		ihead := func() any {
			if alTruthy(xalDefunPureIntP(d)) {
				ipstr := xalFmtParamsLoop(params, "Int", nil)
				ibstr := xalEmitIntExpr(alHead(body))
				if (alLen(ipstr) == 0) {
					return alCat("def ", lname, "_int : Int :=\n  ", ibstr, "\n\n")
				} else {
					return alCat("def ", lname, "_int ", ipstr, " : Int :=\n  ", ibstr, "\n\n")
				}
			} else {
				return ""
			}
		}()
		return []any{true, alCat(head, ihead, alAt(tres, 1)), alAt(tres, 2)}
	}
}

// Emits a non-recursive `AVal` function (with AOT-faithful guards) plus optional `_int`, `_typed`, and `_spec` companions.
func xalEmitNonfuelDefun(d any, nf any, tsigs any, tenv any, cg any) any {
	return xalEmitNonfuelDefunC(d, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg)
}

// Emits a fuel-indexed recursive `AVal` function matching `fuel` (`0 => AVal.nil | fuel + 1 => ...`) for a `mutual` block.
func xalEmitMutualDefun(d any, nf any, tenv any) any {
	nm := alAt(d, 0)
	lname := xalLeanIdent(nm)
	params := alAt(d, 1)
	body := alAt(d, 2)
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	tenvFn := xalTenvWithTparams(tenv, alAt(d, 12))
	doc := xalEmitDefunDoc(d, smap, dmap)
	pstr := xalFmtParamsLoop(params, "AVal", nil)
	bstr := xalFnI64Guard(d, xalEmitProgn(body, nf, nil, tenvFn, params), tenvFn)
	sig := func() any { if (alLen(pstr) == 0) { return "(fuel : Nat)" }; return alCat("(fuel : Nat) ", pstr) }()
	return alCat(doc, "def ", lname, " ", sig, " : AVal :=\n", "  match fuel with\n", "  | 0 => AVal.nil\n", "  | fuel + 1 =>\n", "    ", bstr, "\n\n")
}

// Emits a non-cyclic `AVal` wrapper function that forwards `(fuel : Nat)` to recursive callees without decrementing it.
func xalEmitWrapperDefun(d any, nf any, tenv any) any {
	nm := alAt(d, 0)
	lname := xalLeanIdent(nm)
	params := alAt(d, 1)
	body := alAt(d, 2)
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	tenvFn := xalTenvWithTparams(tenv, alAt(d, 12))
	doc := xalEmitDefunDoc(d, smap, dmap)
	pstr := xalFmtParamsLoop(params, "AVal", nil)
	bstr := xalFnI64Guard(d, xalEmitProgn(body, nf, nil, tenvFn, params), tenvFn)
	sig := func() any { if (alLen(pstr) == 0) { return "(fuel : Nat)" }; return alCat("(fuel : Nat) ", pstr) }()
	return alCat(doc, "def ", lname, " ", sig, " : AVal :=\n  ", bstr, "\n\n")
}

// Emit one non-fuel Lean definition inside a scratch arena using cached `tcache`.
// local
func xalEmitNonfuelDefunArenaC(d any, nf any, tsigs any, tcache any, tenv any, cg any) any {
	// with-arena
	res := xalEmitNonfuelDefunC(d, nf, tsigs, tcache, tenv, cg)
	if (alAt(res, 0) == nil) {
		return []any{nil, alAt(res, 1), nil}
	} else {
		nm := alAt(d, 0)
		ts2 := alAt(res, 2)
		sig := func() any { if ((!(alEq(ts2, tsigs))) && alHas(ts2, nm)) { return alCons(nm, alGet(ts2, nm)) }; return nil }()
		return []any{true, alAt(res, 1), sig}
	}
}

// Emit one non-fuel Lean definition inside a scratch arena and return its Lean text plus any newly registered typed signature entry.
func xalEmitNonfuelDefunArena(d any, nf any, tsigs any, tenv any, cg any) any {
	return xalEmitNonfuelDefunArenaC(d, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg)
}

// Thread `tcache` across non-fuel defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
func xalEmitNonfuelDefunsLoopC(defuns any, nf any, tsigs any, tcache any, tenv any, cg any, acc any) any {
	if (defuns == nil) {
		return []any{true, bytesConcat(reverse(acc)), tsigs}
	} else {
		res := xalEmitNonfuelDefunArenaC(alHead(defuns), nf, tsigs, tcache, tenv, cg)
		if (alAt(res, 0) == nil) {
			return []any{nil, alAt(res, 1), tsigs}
		} else {
			sig := alAt(res, 2)
			tsigs2 := func() any { if (sig == nil) { return tsigs }; return alPut(tsigs, alHead(sig), alTail(sig)) }()
			tcache2 := func() any { if (sig == nil) { return tcache }; return xalTsigsCacheAdd(tcache, alHead(sig), alTail(sig)) }()
			return xalEmitNonfuelDefunsLoopC(
				alTail(defuns),
				nf,
				tsigs2,
				tcache2,
				tenv,
				cg,
				alCons(alAt(res, 1), acc),
			)
		}
	}
}

// Emits all acyclic non-fuel definitions in topological order while accumulating typed signatures in `tsigs`.
func xalEmitNonfuelDefunsLoop(defuns any, nf any, tsigs any, tenv any, cg any, acc any) any {
	return xalEmitNonfuelDefunsLoopC(defuns, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, cg, acc)
}

// Emits either a mutual-block (`kind=2`) or wrapper-block list of fuel-indexed `AVal` functions.
func xalEmitDefunsLoop(defuns any, kind any, nf any, tenv any, acc any) any {
	if (defuns == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := func() any {
			// with-arena
			__xar_case_k := kind
			switch __xar_case_k {
			case 2:
				return xalEmitMutualDefun(alHead(defuns), nf, tenv)
			default:
				return xalEmitWrapperDefun(alHead(defuns), nf, tenv)
			}
		}()
		return xalEmitDefunsLoop(alTail(defuns), kind, nf, tenv, alCons(s, acc))
	}
}

// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena using cached `tcache`.
// local
func xalEmitRecTypedArenaC(d any, cyc any, cg any, nf any, tsigs any, tcache any, tenv any) any {
	// with-arena
	nm := alAt(d, 0)
	isRec := alHas(cyc, nm)
	inMut := alEq(alGet(cyc, nm), alSym("mutual"))
	res := xalTryEmitTypedDefunC(d, tsigs, tcache, tenv, cg, nf, isRec, inMut)
	if (alAt(res, 0) == nil) {
		return []any{nil, alAt(res, 1), nil}
	} else {
		ts2 := alAt(res, 2)
		sig := func() any { if ((!(alEq(ts2, tsigs))) && alHas(ts2, nm)) { return alCons(nm, alGet(ts2, nm)) }; return nil }()
		return []any{true, alAt(res, 1), sig}
	}
}

// Attempt typed Lean emission for a recursive or mutual function inside a scratch arena, returning its Lean text and newly registered signature if accepted.
func xalEmitRecTypedArena(d any, cyc any, cg any, nf any, tsigs any, tenv any) any {
	return xalEmitRecTypedArenaC(d, cyc, cg, nf, tsigs, xalTsigsMakeCache(tsigs), tenv)
}

// Thread `tcache` across fuel-indexed defuns so `fn-vlens` and `fn-fix61` update in O(1) per defun.
// local
func xalEmitRecTypedLoopC(defuns any, cyc any, cg any, nf any, tsigs any, tcache any, tenv any, acc any) any {
	if (defuns == nil) {
		return []any{true, bytesConcat(reverse(acc)), tsigs}
	} else {
		res := xalEmitRecTypedArenaC(alHead(defuns), cyc, cg, nf, tsigs, tcache, tenv)
		if (alAt(res, 0) == nil) {
			return []any{nil, alAt(res, 1), tsigs}
		} else {
			sig := alAt(res, 2)
			tsigs2 := func() any { if (sig == nil) { return tsigs }; return alPut(tsigs, alHead(sig), alTail(sig)) }()
			tcache2 := func() any { if (sig == nil) { return tcache }; return xalTsigsCacheAdd(tcache, alHead(sig), alTail(sig)) }()
			return xalEmitRecTypedLoopC(
				alTail(defuns),
				cyc,
				cg,
				nf,
				tsigs2,
				tcache2,
				tenv,
				alCons(alAt(res, 1), acc),
			)
		}
	}
}

// Attempts to emit native `_typed` companions and `_spec` theorems for fuel-indexed functions (via `decreases` or structural ADT).
func xalEmitRecTypedLoop(defuns any, cyc any, cg any, nf any, tsigs any, tenv any, acc any) any {
	return xalEmitRecTypedLoopC(defuns, cyc, cg, nf, tsigs, xalTsigsMakeCache(tsigs), tenv, acc)
}

// Law / verify-theorem emission
// Checks whether both sides of a `law`/`verify-theorem` stay within pure-Int arithmetic to select `Int` vs `AVal` binders.
func xalLawIsIntP(vars any, lhs any, rhs any) any {
	return alAnd(xalPureIntExprP(lhs, vars), func() any { return xalPureIntExprP(rhs, vars) })
}

// Collects transitive non-fuel user-defined function names called by a law so Lean's `simp` can unfold them safely.
func xalLawCalleesBfs(work any, cg any, nf any, seen any, acc any) any {
	if (work == nil) {
		return reverse(acc)
	} else {
		fn := alHead(work)
		rem := alTail(work)
		if (alHas(seen, fn) || alHas(nf, fn)) {
			return xalLawCalleesBfs(rem, cg, nf, seen, acc)
		} else {
			next := alGet(cg, fn)
			return xalLawCalleesBfs(
				xalRevAppend(next, rem),
				cg,
				nf,
				alPut(seen, fn, true),
				alCons(xalLeanIdent(fn), acc),
			)
		}
	}
}

// Emits a `theorem law_<name>` equality proof (with `#print axioms`) over either unboxed `Int` or `AVal` parameters.
func xalEmitLaw(form any, nf any, defMap any, cg any, tenv any) any {
	lname := xalLeanIdent(nth(1, form))
	vars := nth(2, form)
	lhs := nth(3, form)
	rhs := nth(4, form)
	isInt := alAnd(
		xalProperListP(vars),
		func() any {
			return alAnd(xalAllSymbolsP(vars), func() any { return xalLawIsIntP(vars, lhs, rhs) })
		},
	)
	if alTruthy(isInt) {
		pstr := xalFmtParamsLoop(vars, "Int", nil)
		lstr := xalEmitExpr(lhs, nf, vars, tenv, vars)
		rstr := xalEmitExpr(rhs, nf, vars, tenv, vars)
		return alCat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  first\n", "  | simp [Int.mul_add, Int.add_mul, Int.add_assoc, Int.add_comm, Int.mul_comm, Int.mul_assoc]\n", "  | (simp; omega)\n", "#print axioms law_", lname, "\n\n")
	} else {
		pstr := xalFmtParamsLoop(vars, "AVal", nil)
		lstr := xalEmitExpr(lhs, nf, nil, tenv, vars)
		rstr := xalEmitExpr(rhs, nf, nil, tenv, vars)
		direct := xalCollectCallsLoop([]any{lhs, rhs}, defMap, nil)
		unfolds := func() any { if (direct == nil) { return nil }; return xalLawCalleesBfs(direct, cg, nf, map[any]any{}, nil) }()
		if (unfolds == nil) {
			return alCat("theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp\n", "#print axioms law_", lname, "\n\n")
		} else {
			return alCat("set_option linter.unusedSimpArgs false in\n", "theorem law_", lname, " ", pstr, " :\n", "    ", lstr, " = ", rstr, " := by\n", "  simp [", xalJoin(unfolds, ", "), "]\n", "#print axioms law_", lname, "\n\n")
		}
	}
}

// Emits Lean theorem blocks for all collected `law`, `bidi-law`, and `verify-theorem` declarations.
func xalEmitLawsLoop(laws any, nf any, defMap any, cg any, tenv any, acc any) any {
	if (laws == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalEmitLawsLoop(
			alTail(laws),
			nf,
			defMap,
			cg,
			tenv,
			alCons(xalEmitLaw(alHead(laws), nf, defMap, cg, tenv), acc),
		)
	}
}

// Partitions functions into non-fuel, mutual-fuel, and wrapper-fuel buckets for Lean emission ordering.
func xalSplitDefunsLoop(defuns any, nf any, mut any, nonf any, mutf any, wrapf any) (any, any, any) {
	if (defuns == nil) {
		return reverse(nonf), reverse(mutf), reverse(wrapf)
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		if (!(alHas(nf, nm))) {
			return xalSplitDefunsLoop(alTail(defuns), nf, mut, alCons(d, nonf), mutf, wrapf)
		} else if alHas(mut, nm) {
			return xalSplitDefunsLoop(alTail(defuns), nf, mut, nonf, alCons(d, mutf), wrapf)
		} else {
			return xalSplitDefunsLoop(alTail(defuns), nf, mut, nonf, mutf, alCons(d, wrapf))
		}
	}
}

// F6 Audit Validation: Duplicate Match Pattern Vars & Post-Sanitization Identifier Collisions
// Validates each arm of an `(or ...)` pattern independently against outer pattern variables for duplicates.
func xalCheckDupPvarsOr(arms any, seen any, vmap any, smap any) any {
	if (arms == nil) {
		return alCons(true, seen)
	} else {
		return xalLetOk(
			(r(xalCheckDupPvarsPat(alHead(arms), seen, vmap, smap)))(),
			xalCheckDupPvarsOr(alTail(arms), seen, vmap, smap),
		)
	}
}

// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative), mirroring
// the compiler's binder-consistency rule.
func xalOrAltVars(pat any, vmap any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) ||
			((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return acc
		} else {
			return alPut(acc, pat, true)
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
			return acc
		} else if alEq(alHead(pat), alSym("or")) {
			if pairp(alTail(pat)) {
				return xalOrAltVars(alHead(alTail(pat)), vmap, acc)
			} else {
				return acc
			}
		} else {
			return xalOrAltVarsList(alTail(pat), vmap, acc)
		}
	} else {
		return acc
	}
}

// Folds `xal-or-alt-vars` over the sub-patterns of a compound pattern.
func xalOrAltVarsList(pats any, vmap any, acc any) any {
	if pairp(pats) {
		return xalOrAltVarsList(alTail(pats), vmap, xalOrAltVars(alHead(pats), vmap, acc))
	} else {
		return acc
	}
}

// Tests whether every key of a variable list is present in a variable map.
func xalKeysInP(ks any, m any) any {
	if (ks == nil) {
		return true
	} else if alHas(m, alHead(ks)) {
		return xalKeysInP(alTail(ks), m)
	} else {
		return nil
	}
}

// Rejects an empty `(or)` and `or` alternatives that bind different variables (the compiler's compile errors), so
// an alternative's body can never silently read an outer binding.
func xalCheckOrAltsSym(arms any, vmap any) any {
	if (arms == nil) {
		return alCons(nil, "Match error: invalid or-pattern")
	} else {
		ref := xalOrAltVars(alHead(arms), vmap, map[any]any{})
		return xalCheckOrAltsSymLoop(alTail(arms), vmap, ref)
	}
}

// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
func xalCheckOrAltsSymLoop(arms any, vmap any, ref any) any {
	if (arms == nil) {
		return alCons(true, nil)
	} else {
		vs := xalOrAltVars(alHead(arms), vmap, map[any]any{})
		if ((alLen(vs) == alLen(ref)) && alTruthy(xalKeysInP(mapKeys(vs), ref))) {
			return xalCheckOrAltsSymLoop(alTail(arms), vmap, ref)
		} else {
			return alCons(nil, "Match error: or-pattern alternatives must bind identical variables")
		}
	}
}

// Checks a sequence of sub-patterns for duplicate variable bindings after Lean identifier sanitization.
func xalCheckDupPvarsList(pats any, seen any, vmap any, smap any) any {
	if (pats == nil) {
		return alCons(true, seen)
	} else {
		return xalLetOk(
			(r(xalCheckDupPvarsPat(alHead(pats), seen, vmap, smap)))(),
			xalCheckDupPvarsList(alTail(pats), r, vmap, smap),
		)
	}
}

// Rejects duplicate pattern variables (including post-sanitization Lean ident collisions) within a single `match` pattern.
func xalCheckDupPvarsPat(pat any, seen any, vmap any, smap any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return alCons(true, seen)
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) ||
			((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return alCons(true, seen)
		} else {
			lid := xalLeanIdent(pat)
			if alHas(seen, lid) {
				return alCons(nil, alCat("Match error: duplicate pattern variable '", alStr(pat), "' (Lean ident '", lid, "')"))
			} else {
				return alCons(true, alPut(seen, lid, alStr(pat)))
			}
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		args := alTail(pat)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
			return alCons(true, seen)
		} else if alEq(hd, alSym("or")) {
			return xalLetOk((_sym(xalCheckOrAltsSym(args, vmap)))(), xalCheckDupPvarsOr(args, seen, vmap, smap))
		} else {
			return xalCheckDupPvarsList(args, seen, vmap, smap)
		}
	} else {
		return alCons(true, seen)
	}
}

// Flattens `(or ...)` patterns in `match` clauses into `(vec pat has-guard from-or)` entries for exhaustiveness checking.
func xalExpandMatchClausesChkWork(work any, acc any) any {
	if (work == nil) {
		return alCons(true, reverse(acc))
	} else {
		item := alHead(work)
		cl := alAt(item, 0)
		fromOr := alAt(item, 1)
		sr := xalSplitMatchClause(cl)
		if (alAt(sr, 0) == nil) {
			return alCons(nil, nil)
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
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
					return alCons(nil, nil)
				} else {
					return xalExpandMatchClausesChkWork(
						xalMatchExpandOrTaggedRev(reverse(alts), alTail(cl), alTail(work)),
						acc,
					)
				}
			} else {
				return xalExpandMatchClausesChkWork(alTail(work), alCons([]any{pat, hasg, fromOr}, acc))
			}
		}
	}
}

// Tags and expands raw `match` clauses before running the static exhaustiveness check.
func xalExpandMatchClausesChk(clauses any, acc any) any {
	return xalExpandMatchClausesChkWork(xalTagMatchClauses(clauses, nil, nil), acc)
}

// Tests whether a pattern matches a literal boolean (`t`, `nil`, `'t`, or `'nil`).
func xalPatBoolLitP(pat any) any {
	return alOr(
		(pat == nil),
		func() any {
			return alOr(
				alEq(pat, true),
				func() any {
					return alAnd(
						pairp(pat),
						func() any {
							return alAnd(
								xalProperListP(pat),
								func() any {
									return alAnd(
										xalnTagP(pat, alSym("quote")),
										func() any {
											return ((xalProperListLen(pat) == 2) &&
												((alHead(alTail(pat)) == nil) || alEq(alHead(alTail(pat)), true)))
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

// Structural pattern heads the AVal model lowers itself; they are never ADT constructors, so an unknown-head
// check must not flag them.
func xalPatBuiltinHeadP(hd any) any {
	return (alEq(hd, alSym("quote")) ||
		alEq(hd, alSym("__xa_vec_lit")) ||
		alEq(hd, alSym("or")) ||
		alEq(hd, alSym("list")) ||
		alEq(hd, alSym("cons")) ||
		alEq(hd, alSym("vec")))
}

// Validates one `match` pattern head against the declared `data` constructor table (existence and field arity),
// mirroring the macro expander so a source the Alien compiler refuses cannot be extracted at all.
func xalCheckOneAdtPat(pat any, hasAdt any, vmap any, smap any) any {
	if (vmap == nil) {
		return alCons(true, nil)
	} else if (symbolp(pat) &&
		(!(pat == nil)) &&
		(!(alEq(pat, true))) &&
		(!(alEq(pat, alSym("_")))) &&
		(!(alEq(pat, alSym("else")))) &&
		alHas(vmap, pat) &&
		(!(alAt(alGet(vmap, pat), 2) == nil))) {
		return alCons(nil, alCat("Lean verify error: match variant ", alStr(pat), " expects ", alStr(xalProperListLen(alAt(alGet(vmap, pat), 2))), " fields, got 0"))
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		alHas(vmap, alHead(pat))) {
		k := xalProperListLen(alAt(alGet(vmap, alHead(pat)), 2))
		got := xalProperListLen(alTail(pat))
		if (got == k) {
			return alCons(true, nil)
		} else {
			return alCons(nil, alCat("Lean verify error: match variant ", alStr(alHead(pat)), " expects ", alStr(k), " fields, got ", alStr(got)))
		}
	} else if (alTruthy(hasAdt) &&
		pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(!alTruthy(xalPatBuiltinHeadP(alHead(pat)))) &&
		((smap == nil) || (!(alHas(smap, alHead(pat)))))) {
		return alCons(nil, alCat("Lean verify error: unknown match constructor ", alStr(alHead(pat))))
	} else {
		return alCons(true, nil)
	}
}

// Audits every expanded `match` arm, including arms earlier clauses already make unreachable, so a malformed or
// wrong-arity constructor pattern fails closed instead of being silently dropped from the emitted Lean match.
func xalCheckAdtPatWf(items any, hasAdt any, vmap any, smap any) any {
	if (items == nil) {
		return alCons(true, nil)
	} else {
		r := xalCheckOneAdtPat(alAt(alHead(items), 0), hasAdt, vmap, smap)
		if (alHead(r) == nil) {
			return r
		} else {
			return xalCheckAdtPatWf(alTail(items), hasAdt, vmap, smap)
		}
	}
}

// Identifies the parent `data` type name if a pattern matches a declared ADT constructor.
func xalPatAdtType(pat any, vmap any) any {
	if (symbolp(pat) && (!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
		return alAt(alGet(vmap, pat), 0)
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		(!(vmap == nil)) &&
		alHas(vmap, alHead(pat))) {
		return alAt(alGet(vmap, alHead(pat)), 0)
	} else {
		return nil
	}
}

// Walks expanded `match` arms to enforce exhaustiveness for ADTs (including nested multi-field ADTs), booleans, and `:when`-guarded matches.
func xalMatchExhaustStep(cls any, hasAdt any, covWild any, ungBt any, ungBf any, sawGuard any, prevCov any, adtType any, mixedAdt any, ungAdts any, ungPats any, onlyBool any, tenv any) any {
	if (cls == nil) {
		vmap := xalTenvVmap(tenv)
		dmap := xalTenvDmap(tenv)
		adtCov := alAnd(
			(!(adtType == nil)),
			func() any {
				return alAnd(
					(!alTruthy(mixedAdt)),
					func() any {
						return alAnd(
							(!(dmap == nil)),
							func() any {
								return alAnd(
									alHas(dmap, adtType),
									func() any {
										return alOr(
											xalAllVariantsCoveredP(alAt(alGet(dmap, adtType), 1), ungAdts),
											func() any {
												return xalAdtPatsExhaustiveP(adtType, reverse(ungPats), tenv)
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
		boolCov := alAnd(onlyBool, func() any { return alAnd(ungBt, func() any { return ungBf }) })
		if alTruthy(sawGuard) {
			if (alTruthy(covWild) || alTruthy(adtCov) || alTruthy(boolCov)) {
				return alCons(true, nil)
			} else {
				return alCons(nil, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
			}
		} else if (alTruthy(hasAdt) && (!alTruthy(covWild)) && (!alTruthy(adtCov))) {
			return alCons(nil, "Lean verify error: non-exhaustive ADT match")
		} else if (alTruthy(onlyBool) &&
			(alTruthy(ungBt) || alTruthy(ungBf)) &&
			(!alTruthy(covWild)) &&
			(!alTruthy(boolCov))) {
			return alCons(nil, "Lean verify error: non-exhaustive Bool match")
		} else {
			return alCons(true, nil)
		}
	} else {
		item := alHead(cls)
		pat := alAt(item, 0)
		hasg := alAt(item, 1)
		fromOr := alAt(item, 2)
		isOrTElse := alAnd(fromOr, func() any { return xalPatOrLitTP(pat) })
		if (alTruthy(hasAdt) && alTruthy(isOrTElse)) {
			return alCons(nil, "Lean verify error: t inside (or ...) is not an ADT wildcard")
		} else {
			isLast := (alTail(cls) == nil)
			vmap := xalTenvVmap(tenv)
			dmap := xalTenvDmap(tenv)
			irref := func() any { if alTruthy(isOrTElse) { return nil }; return xalPatIrrefutableP(pat, tenv) }()
			atp := xalPatAdtType(pat, vmap)
			nadt := func() any { if (adtType == nil) { return atp }; return adtType }()
			nmixed := alOr(
				mixedAdt,
				func() any {
					return ((!(adtType == nil)) && (!(atp == nil)) && (!(alEq(adtType, atp))))
				},
			)
			adtDone := alAnd(
				(!(nadt == nil)),
				func() any {
					return alAnd(
						(!alTruthy(nmixed)),
						func() any {
							return alAnd(
								(!(dmap == nil)),
								func() any {
									return alAnd(
										alHas(dmap, nadt),
										func() any {
											return alOr(
												xalAllVariantsCoveredP(alAt(alGet(dmap, nadt), 1), ungAdts),
												func() any {
													return xalAdtPatsExhaustiveP(nadt, reverse(ungPats), tenv)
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
			nowPrev := alOr(
				prevCov,
				func() any {
					return alOr(
						covWild,
						func() any {
							return alOr(
								adtDone,
								func() any {
									return alAnd(onlyBool, func() any { return alAnd(ungBt, func() any { return ungBf }) })
								},
							)
						},
					)
				},
			)
			if alTruthy(hasg) {
				if (alTruthy(isLast) && (!alTruthy(nowPrev))) {
					return alCons(nil, "Lean verify error: non-exhaustive match (guarded arm requires unguarded fallback)")
				} else {
					nb := alAnd(onlyBool, func() any { return alOr(irref, func() any { return xalPatBoolLitP(pat) }) })
					return xalMatchExhaustStep(
						alTail(cls),
						hasAdt,
						covWild,
						ungBt,
						ungBf,
						true,
						nowPrev,
						nadt,
						nmixed,
						ungAdts,
						ungPats,
						nb,
						tenv,
					)
				}
			} else {
				isWc := alOr(
					irref,
					func() any {
						return alAnd(hasAdt, func() any { return ((!alTruthy(fromOr)) && alEq(pat, true)) })
					},
				)
				bl := xalPatBoolLit(pat)
				nbt := alOr(ungBt, func() any { return alEq(bl, alSym("bool_true")) })
				nbf := alOr(ungBf, func() any { return alEq(bl, alSym("bool_false")) })
				cv := xalPatTopCtorCovered(pat, tenv)
				nuadts := func() any { if (cv == nil) { return ungAdts }; return alPut(ungAdts, cv, true) }()
				nb := alAnd(onlyBool, func() any { return alOr(isWc, func() any { return (!(bl == nil)) }) })
				return xalMatchExhaustStep(
					alTail(cls),
					hasAdt,
					alOr(covWild, func() any { return isWc }),
					nbt,
					nbf,
					sawGuard,
					nowPrev,
					nadt,
					nmixed,
					nuadts,
					alCons(pat, ungPats),
					nb,
					tenv,
				)
			}
		}
	}
}

// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
// common position); nil means they may overlap.
func xalPatsDisjointP(p1 any, p2 any, vmap any) any {
	c1 := xalPatCtorName(p1, vmap)
	c2 := xalPatCtorName(p2, vmap)
	if ((!(c1 == nil)) && (!(c2 == nil))) {
		if alEq(c1, c2) {
			return alAnd(
				pairp(p1),
				func() any {
					return alAnd(pairp(p2), func() any { return xalPatsDisjointListP(alTail(p1), alTail(p2), vmap) })
				},
			)
		} else {
			return true
		}
	} else if (numberp(p1) && numberp(p2)) {
		return (!(alEqual(p1, p2)))
	} else if (stringp(p1) && stringp(p2)) {
		return (!(alEqual(p1, p2)))
	} else if (((p1 == nil) && alEq(p2, true)) || (alEq(p1, true) && (p2 == nil))) {
		return true
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("cons")) &&
		alEq(alHead(p2), alSym("cons")) &&
		(xalProperListLen(p1) == 3) &&
		(xalProperListLen(p2) == 3)) {
		return xalPatsDisjointListP(alTail(p1), alTail(p2), vmap)
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("vec")) &&
		alEq(alHead(p2), alSym("vec")) &&
		alTruthy(xalProperListP(p1)) &&
		alTruthy(xalProperListP(p2))) {
		if (xalProperListLen(p1) == xalProperListLen(p2)) {
			return xalPatsDisjointListP(alTail(p1), alTail(p2), vmap)
		} else {
			return true
		}
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("list")) &&
		alEq(alHead(p2), alSym("list")) &&
		alTruthy(xalProperListP(p1)) &&
		alTruthy(xalProperListP(p2))) {
		if (xalProperListLen(p1) == xalProperListLen(p2)) {
			return xalPatsDisjointListP(alTail(p1), alTail(p2), vmap)
		} else {
			return true
		}
	} else if ((alTruthy(xalPatSeqKindP(p1, alSym("list"))) && alTruthy(xalPatSeqKindP(p2, alSym("vec")))) ||
		(alTruthy(xalPatSeqKindP(p1, alSym("vec"))) && alTruthy(xalPatSeqKindP(p2, alSym("list"))))) {
		return true
	} else {
		return nil
	}
}

// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
func xalPatSeqKindP(p any, kind any) any {
	return alAnd(
		pairp(p),
		func() any {
			return alAnd(
				symbolp(alHead(p)),
				func() any {
					return func() any { if alEq(kind, alSym("vec")) { return alEq(alHead(p), alSym("vec")) }; return (alEq(alHead(p), alSym("cons")) || alEq(alHead(p), alSym("list"))) }()
				},
			)
		},
	)
}

// Tests whether some pair of corresponding sub-patterns is disjoint.
func xalPatsDisjointListP(ps1 any, ps2 any, vmap any) any {
	if ((!pairp(ps1)) || (!pairp(ps2))) {
		return nil
	} else if alTruthy(xalPatsDisjointP(alHead(ps1), alHead(ps2), vmap)) {
		return true
	} else {
		return xalPatsDisjointListP(alTail(ps1), alTail(ps2), vmap)
	}
}

// Returns the ADT constructor a pattern requires (nullary symbol or constructor head), or nil.
func xalPatCtorName(pat any, vmap any) any {
	if (vmap == nil) {
		return nil
	} else if (symbolp(pat) && (!(pat == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)) {
		return pat
	} else if (pairp(pat) && symbolp(alHead(pat)) && alHas(vmap, alHead(pat))) {
		return alHead(pat)
	} else {
		return nil
	}
}

// Tests whether an alternative is disjoint from every alternative in a list.
func xalPatDisjointAllP(p any, ps any, vmap any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xalPatsDisjointP(p, alHead(ps), vmap)) {
		return xalPatDisjointAllP(p, alTail(ps), vmap)
	} else {
		return nil
	}
}

// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
func xalOrAltsDisjointP(alts any, vmap any) any {
	if (alts == nil) {
		return true
	} else if alTruthy(xalPatDisjointAllP(alHead(alts), alTail(alts), vmap)) {
		return xalOrAltsDisjointP(alTail(alts), vmap)
	} else {
		return nil
	}
}

// A guarded `or` arm tests its guard only with the first matching alternative (the per-alternative expansion would
// retry later ones), so a variable-binding guarded `or` must have pairwise disjoint alternatives or fail closed.
func xalCheckGuardedOr(pat any, hasg any, vmap any) any {
	if (alTruthy(hasg) &&
		pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		alTruthy(xalnTagP(pat, alSym("or"))) &&
		(alLen(xalOrAltVars(pat, vmap, map[any]any{})) > 0) &&
		(!(alTruthy(xalOrAltsDisjointP(alTail(pat), vmap))))) {
		return alCons(nil, "Lean verify error: guarded or-pattern alternatives that bind variables must be disjoint")
	} else {
		return alCons(true, nil)
	}
}

// Checks every arm of a `match` for duplicate pattern variables and queues guards and bodies for nested match checks.
func xalCheckMatchDupsClauses(clauses any, vmap any, smap any, stk any, tenv any) any {
	if (clauses == nil) {
		return alCons(true, stk)
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xalCheckMatchDupsClauses(alTail(clauses), vmap, smap, stk, tenv)
		} else {
			sr := xalSplitMatchClause(cl)
			pat := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 1) }; return alHead(cl) }()
			hasg := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 2) }; return nil }()
			guard := alAt(sr, 3)
			body := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 4) }; return alTail(cl) }()
			return xalLetOk(
				(pr(xalCheckDupPvarsPat(pat, map[any]any{}, vmap, smap)))(),
				func() any {
					stk0 := func() any { if alTruthy(hasg) { return alCons(guard, stk) }; return stk }()
					stk1 := func() any { if alTruthy(xalProperListP(body)) { return xalRevAppend(body, stk0) }; return stk0 }()
					return xalCheckMatchDupsClauses(alTail(clauses), vmap, smap, stk1, tenv)
				}(),
			)
		}
	}
}

// Iteratively audits all `match` expressions in a worklist for exhaustiveness and duplicate pattern variables.
func xalCheckMatchDupsLoop(stk any, tenv any) any {
	if (stk == nil) {
		return alCons(true, nil)
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (!pairp(expr)) {
			return xalCheckMatchDupsLoop(rem, tenv)
		} else {
			hd := alHead(expr)
			vmap := xalTenvVmap(tenv)
			smap := xalTenvSmap(tenv)
			if (!symbolp(hd)) {
				stk1 := func() any { if alTruthy(xalProperListP(expr)) { return xalRevAppend(expr, rem) }; return rem }()
				return xalCheckMatchDupsLoop(stk1, tenv)
			} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
				return xalCheckMatchDupsLoop(rem, tenv)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
				pairp(alTail(expr))) {
				binds := alHead(alTail(expr))
				body := alTail(alTail(expr))
				stk1 := func() any { if alTruthy(xalProperListP(body)) { return xalRevAppend(body, rem) }; return rem }()
				stk2 := func() any { if alTruthy(xalProperListP(binds)) { return xalPushBindVals(binds, stk1) }; return stk1 }()
				return xalCheckMatchDupsLoop(stk2, tenv)
			} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
				pairp(alTail(expr)) &&
				pairp(alTail(alTail(expr)))) {
				stk1 := func() any { if alTruthy(xalProperListP(alTail(alTail(expr)))) { return xalRevAppend(alTail(alTail(expr)), rem) }; return rem }()
				return xalCheckMatchDupsLoop(stk1, tenv)
			} else if (alEq(hd, alSym("lambda")) && pairp(alTail(expr)) && pairp(alTail(alTail(expr)))) {
				rest := alTail(alTail(expr))
				body := func() any {
					if (pairp(rest) &&
						alTruthy(xalArrowSymP(alHead(rest))) &&
						pairp(alTail(rest)) &&
						pairp(alTail(alTail(rest)))) {
						return alTail(alTail(rest))
					} else {
						return rest
					}
				}()
				stk1 := func() any { if alTruthy(xalProperListP(body)) { return xalRevAppend(body, rem) }; return rem }()
				return xalCheckMatchDupsLoop(stk1, tenv)
			} else if (alEq(hd, alSym("match")) && alTruthy(xalProperListP(expr)) && pairp(alTail(expr))) {
				cls := alTail(alTail(expr))
				er := xalExpandMatchClausesChk(cls, nil)
				if (alHead(er) == nil) {
					return alCons(nil, "Lean verify error: malformed match clause")
				} else {
					hadt := xalMatchHasAdtP(cls, vmap)
					return xalLetOk(
						(wfr(func() any { if alTruthy(xalT18aTypedClsP(cls)) { return alCons(true, nil) }; return xalCheckAdtPatWf(alTail(er), hadt, vmap, smap) }()))(
							exr(
								func() any {
									if alTruthy(xalT18aTypedClsP(cls)) {
										return alCons(true, nil)
									} else {
										return xalMatchExhaustStep(
											alTail(er),
											hadt,
											nil,
											nil,
											nil,
											nil,
											nil,
											nil,
											nil,
											map[any]any{},
											nil,
											true,
											tenv,
										)
									}
								}(),
							),
						),
						func() any {
							stk1 := alCons(alHead(alTail(expr)), rem)
							return xalLetOk(
								(cr(xalCheckMatchDupsClauses(cls, vmap, smap, stk1, tenv)))(),
								xalCheckMatchDupsLoop(cr, tenv),
							)
						}(),
					)
				}
			} else {
				stk1 := func() any { if alTruthy(xalProperListP(alTail(expr))) { return xalRevAppend(alTail(expr), rem) }; return rem }()
				return xalCheckMatchDupsLoop(stk1, tenv)
			}
		}
	}
}

// Collects all pure function bodies, contracts, law sides, and top-level expressions into a uniform audit worklist.
func xalCollectMatchStkLoop(forms any, tmap any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		drec := xalParseDefunFormWith(f, tmap)
		if (!(drec == nil)) {
			if alEq(alAt(drec, 9), alSym("effect")) {
				return xalCollectMatchStkLoop(alTail(forms), tmap, acc)
			} else {
				acc1 := xalRevAppend(
					alAt(drec, 6),
					xalRevAppend(alAt(drec, 7), xalRevAppend(alAt(drec, 8), xalRevAppend(alAt(drec, 2), acc))),
				)
				return xalCollectMatchStkLoop(alTail(forms), tmap, acc1)
			}
		} else if ((!(xalParseDefstructFormWith(f, tmap) == nil)) ||
			(!(xalParseDataForm(f) == nil)) ||
			(pairp(f) &&
				(alTruthy(xalnTagP(f, alSym("export"))) ||
					alTruthy(xalnTagP(f, alSym("type"))) ||
					alTruthy(xalnTagP(f, alSym("extern-c"))) ||
					alTruthy(xalnTagP(f, alSym("export-c")))))) {
			return xalCollectMatchStkLoop(alTail(forms), tmap, acc)
		} else if (pairp(f) &&
			(alTruthy(xalnTagP(f, alSym("law"))) ||
				alTruthy(xalnTagP(f, alSym("bidi-law"))) ||
				alTruthy(xalnTagP(f, alSym("verify-theorem")))) &&
			(xalProperListLen(f) >= 5) &&
			symbolp(alHead(alTail(f)))) {
			return xalCollectMatchStkLoop(alTail(forms), tmap, alCons(nth(3, f), alCons(nth(4, f), acc)))
		} else {
			return xalCollectMatchStkLoop(alTail(forms), tmap, alCons(f, acc))
		}
	}
}

// Top-level entry running pattern-variable uniqueness and match-exhaustiveness audits across a whole program.
func xalCheckMatchDupsForms(forms any, tmap any, tenv any) any {
	return xalCheckMatchDupsLoop(xalCollectMatchStkLoop(forms, tmap, nil), tenv)
}

// Ensures a list of parameter, field, or law variable symbols remains pairwise distinct after Lean identifier sanitization.
func xalCheckUniqueSanitizedSyms(syms any, seen any, ctx any) any {
	if (syms == nil) {
		return alCons(true, nil)
	} else {
		s := alHead(syms)
		lid := xalLeanIdent(s)
		if alHas(seen, lid) {
			return alCons(nil, alCat("Lean identifier collision in ", ctx, ": '", alStr(s), "' -> '", lid, "' (conflicts with '", alStr(alGet(seen, lid)), "')"))
		} else {
			return xalCheckUniqueSanitizedSyms(alTail(syms), alPut(seen, lid, s), ctx)
		}
	}
}

// Registers a sanitized top-level Lean name and rejects collisions with earlier top-level or generated sibling names.
func xalRegTopName(lid any, desc any, seenTop any, seenSibs any) any {
	if alHas(seenTop, lid) {
		return alCons(nil, alCat("Lean identifier collision: '", lid, "' (", desc, " conflicts with ", alGet(seenTop, lid), ")"))
	} else if ((!(seenSibs == nil)) && alHas(seenSibs, lid)) {
		return alCons(nil, alCat("Lean identifier collision: '", lid, "' (", desc, " conflicts with generated ", alGet(seenSibs, lid), ")"))
	} else {
		return alCons(true, alPut(seenTop, lid, desc))
	}
}

// Verifies that every generated struct getter and `-with-` updater sanitizes to a unique top-level Lean name.
func xalCheckStructOpNames(sn any, fields any, seenTop any) any {
	if (fields == nil) {
		return alCons(true, seenTop)
	} else {
		fn := alHead(fields)
		an := xalLeanIdent(xalStructOpSymGet(sn, fn))
		un := xalLeanIdent(xalStructOpSymSet(sn, fn))
		sl := xalLeanIdent(sn)
		fl := xalLeanIdent(fn)
		return xalLetOk(
			(r1(xalRegTopName(an, alCat("struct accessor ", sl, ".", fl), seenTop, nil)))(r2(xalRegTopName(un, alCat("struct updater ", sl, ".", fl), r1, nil))),
			xalCheckStructOpNames(sn, alTail(fields), r2),
		)
	}
}

// Checks that all ADT constructor names and their field names stay collision-free after Lean sanitization,
// registering each variant name in `seen-top` so collisions with `def` or struct ops fail closed.
func xalCheckVariantsSanitized(tname any, vs any, seenVars any, seenTop any) any {
	if (vs == nil) {
		return []any{true, seenVars, seenTop}
	} else {
		v := alHead(vs)
		vn := alAt(v, 0)
		lv := xalLeanVariantIdent(vn)
		if alHas(seenVars, lv) {
			prev := alGet(seenVars, lv)
			return []any{
				nil,
				alCat("Lean identifier collision for data variant '", alStr(vn), "' -> '", lv, "' (conflicts with '", alStr(alTail(prev)), "' in ", alStr(alHead(prev)), ")"),
				nil,
			}
		} else {
			return xalLetOkOr(
				xalFailVec3,
				(_fr(xalCheckUniqueSanitizedSyms(alAt(v, 1), map[any]any{}, alCat("variant ", alStr(vn), " field"))))(top1(xalRegTopName(lv, alCat("data variant ", alStr(vn), " of ", alStr(tname)), seenTop, nil))),
				xalCheckVariantsSanitized(tname, alTail(vs), alPut(seenVars, lv, alCons(tname, vn)), top1),
			)
		}
	}
}

// Audits all struct and data declarations for post-sanitization collisions among types, variants, fields, and struct ops.
func xalCheckTdeclsCollisions(tdecls any, seenTypes any, seenVars any, seenTop any) any {
	if (tdecls == nil) {
		return []any{true, seenTop}
	} else {
		td := alHead(tdecls)
		kind := alHead(td)
		rec := alTail(td)
		tn := alAt(rec, 0)
		lt := xalLeanTypeIdent(tn)
		if (alHas(seenTypes, lt) || alHas(seenTop, lt)) {
			return []any{nil, alCat("Lean identifier collision for type '", alStr(tn), "' -> '", lt, "'"), nil}
		} else {
			st1 := alPut(seenTypes, lt, tn)
			top1 := alPut(seenTop, lt, alCat("type ", alStr(tn)))
			if alEq(kind, alSym("data")) {
				vr := xalCheckVariantsSanitized(tn, alAt(rec, 1), seenVars, top1)
				if (alAt(vr, 0) == nil) {
					return vr
				} else {
					return xalCheckTdeclsCollisions(alTail(tdecls), st1, alAt(vr, 1), alAt(vr, 2))
				}
			} else {
				fields := alAt(rec, 1)
				return xalLetOkOr(
					xalFailVec3,
					(fr(xalCheckUniqueSanitizedSyms(fields, map[any]any{}, alCat("struct ", alStr(tn), " field"))))(),
					func() any {
						mkLn := xalLeanIdent(xalStructOpSymMake(tn))
						pLn := xalLeanIdent(xalStructOpSymPred(tn))
						return xalLetOkOr(
							xalFailVec3,
							(r1(xalRegTopName(mkLn, alCat("struct ", mkLn), top1, nil)))(
								r2(xalRegTopName(pLn, alCat("struct ", pLn), r1, nil)),
								r3(xalCheckStructOpNames(tn, fields, r2)),
							),
							xalCheckTdeclsCollisions(alTail(tdecls), st1, seenVars, r3),
						)
					}(),
				)
			}
		}
	}
}

// Reserves a generated `_int`, `_typed`, or `_spec` sibling identifier and rejects clashes with any declaration.
func xalRegSiblingName(sib any, desc any, seenTop any, seenSibs any) any {
	if alHas(seenTop, sib) {
		return alCons(nil, alCat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", alGet(seenTop, sib)))
	} else if alHas(seenSibs, sib) {
		return alCons(nil, alCat("Lean identifier collision: generated ", desc, " '", sib, "' conflicts with ", alGet(seenSibs, sib)))
	} else {
		return alCons(true, alPut(seenSibs, sib, desc))
	}
}

// Checks all functions for parameter shadowing of `t`, duplicate sanitized params, and top-level/sibling name clashes.
func xalCheckDefunsCollisions(defuns any, seenTop any, seenSibs any) any {
	if (defuns == nil) {
		return []any{true, seenTop, seenSibs}
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		lname := xalLeanIdent(nm)
		params := alAt(d, 1)
		return xalLetOkOr(
			xalFailVec3,
			(pr(func() any { if alTruthy(member(true, params)) { return alCons(nil, alCat("Lean verify error: parameter shadows t in ", alStr(nm))) }; return xalCheckUniqueSanitizedSyms(params, map[any]any{}, alCat("defun ", alStr(nm), " parameter")) }()))(
				top1(xalRegTopName(lname, alCat("defun ", alStr(nm)), seenTop, seenSibs)),
				sib1(func() any { if alTruthy(xalDefunPureIntP(d)) { return xalRegSiblingName(alCat(lname, "_int"), alCat("unboxed ", alStr(nm), "_int"), top1, seenSibs) }; return alCons(true, seenSibs) }()),
				sib2(
					func() any {
						if (((alAt(d, 12) == nil) ||
								(!(alAt(d, 6) == nil)) ||
								(!(alAt(d, 7) == nil)) ||
								(!(alAt(d, 8) == nil))) &&
							((!(alAt(d, 4) == nil)) ||
								(!(alAt(d, 6) == nil)) ||
								(!(alAt(d, 7) == nil)) ||
								(!(alAt(d, 8) == nil)))) {
							return xalRegSiblingName(alCat(lname, "_typed"), alCat("typed ", alStr(nm), "_typed"), top1, sib1)
						} else {
							return alCons(true, sib1)
						}
					}(),
				),
				sib3(
					func() any {
						if (((alAt(d, 12) == nil) ||
								(!(alAt(d, 6) == nil)) ||
								(!(alAt(d, 7) == nil)) ||
								(!(alAt(d, 8) == nil))) &&
							(!(xalPackedVecTypeLen(alAt(d, 4)) == nil))) {
							return xalRegSiblingName(
								alCat("__xal_vlen_", lname),
								alCat("vlen lemma __xal_vlen_", alStr(nm)),
								top1,
								sib2,
							)
						} else {
							return alCons(true, sib2)
						}
					}(),
				),
				r3(func() any { if (!(alAt(d, 7) == nil)) { return xalRegSiblingName(alCat(lname, "_spec"), alCat("spec theorem ", alStr(nm), "_spec"), top1, sib3) }; return alCons(true, sib3) }()),
			),
			xalCheckDefunsCollisions(alTail(defuns), top1, r3),
		)
	}
}

// Checks all `law`/`verify-theorem` names (`law_<id>`) and binder lists for post-sanitization Lean collisions.
func xalCheckLawsCollisions(laws any, seenTop any, seenSibs any) any {
	if (laws == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(laws)
		lnm := nth(1, f)
		vars := nth(2, f)
		lname := alCat("law_", xalLeanIdent(lnm))
		r0 := xalRegTopName(lname, alCat("law ", alStr(lnm)), seenTop, seenSibs)
		if (alHead(r0) == nil) {
			return r0
		} else if (alTruthy(xalProperListP(vars)) && alTruthy(xalAllSymbolsP(vars))) {
			return xalLetOk(
				(vr(xalCheckUniqueSanitizedSyms(vars, map[any]any{}, alCat("law ", alStr(lnm), " variable"))))(),
				xalCheckLawsCollisions(alTail(laws), alTail(r0), seenSibs),
			)
		} else {
			return xalCheckLawsCollisions(alTail(laws), alTail(r0), seenSibs)
		}
	}
}

// The extractor has a first-order model. Resolve lexical call heads before
// recognizing operators so an indirect call cannot be modeled as a builtin.
// Pushes a list of expressions paired with the active lexical variable list onto the first-order scope worklist.
func xalScopePush(exprs any, vars any, work any) any {
	if (exprs == nil) {
		return work
	} else {
		return xalScopePush(alTail(exprs), vars, alCons(alCons(alHead(exprs), vars), work))
	}
}

// Queues `let`/`let*` initializer expressions for call-head scope checking, extending lexical vars sequentially for `let*`.
func xalScopeLet(binds any, vars any, sequential any, work any) any {
	if (binds == nil) {
		return work
	} else {
		binding := alHead(binds)
		vsym := func() any { if pairp(binding) { return xalLetLhsSym(alHead(binding)) }; return nil }()
		nextVars := func() any { if (alTruthy(sequential) && (!(vsym == nil))) { return alCons(vsym, vars) }; return vars }()
		return xalScopeLet(
			alTail(binds),
			nextVars,
			sequential,
			alCons(alCons(alHead(alTail(binding)), vars), work),
		)
	}
}

// Adds non-wildcard, non-nullary-ctor variables bound by a `match` pattern to the lexical variable list.
func xalScopePatternVars(pat any, vars any, vmap any) any {
	if (symbolp(pat) &&
		(!(pat == nil)) &&
		(!(alEq(pat, true))) &&
		(!(alEq(pat, alSym("_")))) &&
		(!(alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil)))) {
		return alCons(pat, vars)
	} else if (pairp(pat) && (!(alTruthy(xalnTagP(pat, alSym("quote"))))) && alTruthy(xalProperListP(pat))) {
		return xalScopePatternList(alTail(pat), vars, vmap)
	} else {
		return vars
	}
}

// Extends a lexical variable list across a list of `match` sub-patterns.
func xalScopePatternList(pats any, vars any, vmap any) any {
	if (pats == nil) {
		return vars
	} else {
		return xalScopePatternList(alTail(pats), xalScopePatternVars(alHead(pats), vars, vmap), vmap)
	}
}

// Queues `case` or `match` arm guards and bodies with their lexical pattern bindings for call-head checking.
func xalScopeClauses(clauses any, kind any, vars any, vmap any, work any) any {
	if (clauses == nil) {
		return work
	} else {
		clause := alHead(clauses)
		if alEq(kind, alSym("match")) {
			sr := xalSplitMatchClause(clause)
			pat := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 1) }; return alHead(clause) }()
			hasg := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 2) }; return nil }()
			guard := alAt(sr, 3)
			body := func() any { if alTruthy(alAt(sr, 0)) { return alAt(sr, 4) }; return alTail(clause) }()
			armVars := xalScopePatternVars(pat, vars, vmap)
			w1 := func() any { if alTruthy(hasg) { return alCons(alCons(guard, armVars), work) }; return work }()
			return xalScopeClauses(alTail(clauses), kind, vars, vmap, xalScopePush(body, armVars, w1))
		} else {
			return xalScopeClauses(alTail(clauses), kind, vars, vmap, xalScopePush(alTail(clause), vars, work))
		}
	}
}

// Queues `cond` clauses for scope checking and rejects unbound `else` (Alien `cond` uses `t` as default).
func xalScopeCondClauses(clauses any, vars any, work any) any {
	if (clauses == nil) {
		return alCons(true, work)
	} else {
		clause := alHead(clauses)
		test := alHead(clause)
		if alEq(test, true) {
			return alCons(true, xalScopePush(alTail(clause), vars, work))
		} else if (alEq(test, alSym("else")) && (!(alTruthy(member(alSym("else"), vars))))) {
			return alCons(nil, "Lean verify error: cond requires a binding for else. Use t for the default clause")
		} else {
			return xalScopeCondClauses(alTail(clauses), vars, xalScopePush(clause, vars, work))
		}
	}
}

// Rejects indirect calls where a lexically bound variable appears in call-head position (unsupported in first-order model).
func xalCheckCallScopeLoop(work any, vmap any) any {
	if (work == nil) {
		return alCons(true, nil)
	} else {
		expr := alHead(alHead(work))
		vars := alTail(alHead(work))
		rest := alTail(work)
		if vecp(expr) {
			return xalCheckCallScopeLoop(rest, vmap)
		} else if (!pairp(expr)) {
			return xalCheckCallScopeLoop(rest, vmap)
		} else {
			op := alHead(expr)
			args := alTail(expr)
			if alEq(op, alSym("quote")) {
				return xalCheckCallScopeLoop(rest, vmap)
			} else if (alEq(op, alSym("let")) || alEq(op, alSym("par-let")) || alEq(op, alSym("let*"))) {
				binds := alHead(args)
				rhs := xalScopeLet(binds, vars, alEq(op, alSym("let*")), rest)
				next := xalScopePush(alTail(args), xalBindNames(binds, vars), rhs)
				return xalCheckCallScopeLoop(next, vmap)
			} else if (alEq(op, alSym("bind")) || alEq(op, alSym("mv-let"))) {
				return xalCheckCallScopeLoop(
					xalScopePush(
						alTail(alTail(args)),
						xalAppendFast(xalMvBinderSyms(alHead(args), nil), vars),
						alCons(alCons(alHead(alTail(args)), vars), rest),
					),
					vmap,
				)
			} else if alEq(op, alSym("lambda")) {
				li := xalParseLambdaForm(expr)
				if (li == nil) {
					return xalCheckCallScopeLoop(rest, vmap)
				} else {
					return xalCheckCallScopeLoop(xalScopePush(alAt(li, 4), xalAppendFast(alAt(li, 0), vars), rest), vmap)
				}
			} else if (pairp(op) && alEq(alHead(op), alSym("lambda"))) {
				return xalCheckCallScopeLoop(alCons(alCons(op, vars), xalScopePush(args, vars, rest)), vmap)
			} else if alEq(op, alSym("cond")) {
				res := xalScopeCondClauses(args, vars, rest)
				if alTruthy(alHead(res)) {
					return xalCheckCallScopeLoop(alTail(res), vmap)
				} else {
					return res
				}
			} else if (alEq(op, alSym("case")) || alEq(op, alSym("match"))) {
				return xalCheckCallScopeLoop(
					xalScopeClauses(alTail(args), op, vars, vmap, alCons(alCons(alHead(args), vars), rest)),
					vmap,
				)
			} else if (alTruthy(member(op, vars)) && (!alTruthy(xalPureSpecialP(op)))) {
				return alCons(nil, alCat("Lean verify error: indirect call to local binding ", alStr(op)))
			} else {
				return xalCheckCallScopeLoop(xalScopePush(args, vars, rest), vmap)
			}
		}
	}
}

// Runs first-order call-head scope auditing across every pure function's body and contracts.
func xalCheckDefunScopes(defuns any, vmap any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		params := alAt(d, 1)
		work := xalScopePush(
			alAt(d, 2),
			params,
			xalScopePush(
				alAt(d, 6),
				params,
				xalScopePush(alAt(d, 7), alCons(alSym("result"), params), xalScopePush(alAt(d, 8), params, nil)),
			),
		)
		return xalLetOk((res(xalCheckCallScopeLoop(work, vmap)))(), xalCheckDefunScopes(alTail(defuns), vmap))
	}
}

// Validates law variable lists and runs first-order call-head scope auditing across both sides of every law.
func xalCheckLawScopes(laws any, vmap any) any {
	if (laws == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(laws)
		vars := nth(2, f)
		return xalLetOk(
			(res(func() any { if (alTruthy(xalProperListP(vars)) && (!(alTruthy(member(true, vars))))) { return xalCheckCallScopeLoop(xalScopePush([]any{nth(3, f), nth(4, f)}, vars, nil), vmap) }; return alCons(nil, "Lean verify error: invalid law variables") }()))(),
			xalCheckLawScopes(alTail(laws), vmap),
		)
	}
}

// Master hygiene audit checking prelude/type/defun/sibling/law name collisions and lexical call-head shadowing.
func xalCheckLeanCollisions(tdecls any, defuns any, laws any, tenv any) any {
	initTop := alPut(alPut(map[any]any{}, "AVal", "prelude type AVal"), "aTrue", "prelude abbrev aTrue")
	tr := xalCheckTdeclsCollisions(tdecls, map[any]any{}, map[any]any{}, initTop)
	if (alAt(tr, 0) == nil) {
		return alCons(nil, alAt(tr, 1))
	} else {
		dr := xalCheckDefunsCollisions(defuns, alAt(tr, 1), map[any]any{})
		if (alAt(dr, 0) == nil) {
			return alCons(nil, alAt(dr, 1))
		} else {
			lr := xalCheckLawsCollisions(laws, alAt(dr, 1), alAt(dr, 2))
			vmap := xalTenvVmap(tenv)
			return xalLetOk(
				(drScope(func() any { if (alHead(lr) == nil) { return lr }; return xalCheckDefunScopes(defuns, vmap) }()))(),
				xalCheckLawScopes(laws, vmap),
			)
		}
	}
}

// Checks whether an `eq` operand is a runtime immediate literal (nil, t, symbol, or 61-bit fixnum) with portable pointer identity.
func xalSafeEqImmP(e any) any {
	return alOr(
		(e == nil),
		func() any {
			return alOr(
				alEq(e, true),
				func() any {
					return alOr(
						xalSafeConstForCmp(e, true),
						func() any {
							return alAnd(
								pairp(e),
								func() any {
									return alAnd(
										xalnTagP(e, alSym("quote")),
										func() any {
											return alAnd(
												pairp(alTail(e)),
												func() any {
													return alAnd(
														(alTail(alTail(e)) == nil),
														func() any {
															return func() any {
																q := alHead(alTail(e))
																return alOr(
																	(q == nil),
																	func() any {
																		return alOr(symbolp(q), func() any { return xalSafeConstForCmp(q, true) })
																	},
																)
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
				},
			)
		},
	)
}

// Static literal division/mod by zero & non-immediate eq check across all expressions and contracts
func xalCheckDiv0Loop(stk any) any {
	if (stk == nil) {
		return alCons(true, nil)
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if vecp(expr) {
			return xalCheckDiv0Loop(rem)
		} else if (!pairp(expr)) {
			return xalCheckDiv0Loop(rem)
		} else {
			hd := alHead(expr)
			if (!symbolp(hd)) {
				stk1 := func() any { if alTruthy(xalProperListP(expr)) { return xalRevAppend(expr, rem) }; return rem }()
				return xalCheckDiv0Loop(stk1)
			} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
				return xalCheckDiv0Loop(rem)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
				pairp(alTail(expr))) {
				binds := alHead(alTail(expr))
				body := alTail(alTail(expr))
				stk1 := func() any { if alTruthy(xalProperListP(body)) { return xalRevAppend(body, rem) }; return rem }()
				stk2 := func() any { if alTruthy(xalProperListP(binds)) { return xalPushBindVals(binds, stk1) }; return stk1 }()
				return xalCheckDiv0Loop(stk2)
			} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
				pairp(alTail(expr)) &&
				pairp(alTail(alTail(expr)))) {
				stk1 := func() any { if alTruthy(xalProperListP(alTail(alTail(expr)))) { return xalRevAppend(alTail(alTail(expr)), rem) }; return rem }()
				return xalCheckDiv0Loop(stk1)
			} else if (alEq(hd, alSym("lambda")) && pairp(alTail(expr)) && pairp(alTail(alTail(expr)))) {
				rest := alTail(alTail(expr))
				body := func() any {
					if (pairp(rest) &&
						alTruthy(xalArrowSymP(alHead(rest))) &&
						pairp(alTail(rest)) &&
						pairp(alTail(alTail(rest)))) {
						return alTail(alTail(rest))
					} else {
						return rest
					}
				}()
				stk1 := func() any { if alTruthy(xalProperListP(body)) { return xalRevAppend(body, rem) }; return rem }()
				return xalCheckDiv0Loop(stk1)
			} else if alEq(hd, alSym("cond")) {
				return xalCheckDiv0Loop(xalPushCondClauses(alTail(expr), rem))
			} else if (alEq(hd, alSym("case")) && pairp(alTail(expr))) {
				scrut := alHead(alTail(expr))
				stk1 := xalPushCaseClauses(alTail(alTail(expr)), rem)
				return xalCheckDiv0Loop(alCons(scrut, stk1))
			} else if (alEq(hd, alSym("match")) && pairp(alTail(expr))) {
				scrut := alHead(alTail(expr))
				mr := xalPushMatchClauses(alTail(alTail(expr)), rem)
				stk1 := func() any { if alTruthy(alHead(mr)) { return alTail(mr) }; return xalPushCaseClauses(alTail(alTail(expr)), rem) }()
				return xalCheckDiv0Loop(alCons(scrut, stk1))
			} else if (alTruthy(xalDivOpP(hd)) &&
				(xalProperListLen(expr) == 3) &&
				alTruthy(xalZeroLitP(nth(2, expr), xalFxDivOpP(hd)))) {
				return alCons(nil, "Lean verify error: division/mod by zero")
			} else if (alEq(hd, alSym("eq")) &&
				(xalProperListLen(expr) == 3) &&
				(!(alTruthy(xalSafeEqImmP(nth(1, expr))) || alTruthy(xalSafeEqImmP(nth(2, expr)))))) {
				return alCons(nil, "Lean verify error: eq requires at least one immediate literal (sym/nil/t/fixnum); use = or equal")
			} else {
				stk1 := func() any { if alTruthy(xalProperListP(alTail(expr))) { return xalRevAppend(alTail(expr), rem) }; return rem }()
				return xalCheckDiv0Loop(stk1)
			}
		}
	}
}

// Top-level entry running literal div-by-zero and immediate-`eq` checks across all pure forms and contracts.
func xalCheckDiv0Forms(forms any, tmap any) any {
	return xalCheckDiv0Loop(xalCollectMatchStkLoop(forms, tmap, nil))
}

// Soundness audit for i64-vec-make / i64-vec-ref / i64-vec-set across BOTH typed & untyped defs
// Seeds `vt` with known parameter types, 61-bit fixnum facts, and length-indexed vector lengths for the standalone typed-vector safety audit.
func xalBindI64ParamsOnly(params XalSymlist, ptypes []any, vt map[any]any, smap any, dmap any, allowBig bool) map[any]any {
	if (params == nil) {
		return vt
	} else {
		p := alHead(params)
		pt := alListHeadOr(ptypes, nil)
		k := func() any { if (pt == nil) { return nil }; return xalTypeKind(pt, smap, dmap) }()
		vt0 := func() any { if (k == nil) { return vt }; return alPut(vt, p, k) }()
		vt1 := func() any {
			if (alEq(k, alSym("int")) && alTruthy(xalIntExactTypeP(pt))) {
				return xalVtMarkExactInt(vt0, p)
			} else if (alEq(k, alSym("int")) && (allowBig == nil)) {
				return xalVtMarkFix(vt0, p)
			} else {
				return vt0
			}
		}()
		vlen := func() any { if (pt == nil) { return nil }; return xalPackedVecTypeLen(pt) }()
		vt2 := func() any { if (vlen == nil) { return vt1 }; return xalVtMarkVlenExact(vt1, p, vlen) }()
		return xalBindI64ParamsOnly(
			alTail(params),
			func() any { if pairp(ptypes) { return alTail(ptypes) }; return nil }(),
			vt2,
			smap,
			dmap,
			allowBig,
		)
	}
}

// Seeds length-indexed packed-vector facts for typed `lambda` parameters during the typed-vector safety audit.
// local
func xalBindLambdaVlenParams(raw any, vt any) any {
	if (raw == nil) {
		return vt
	} else {
		p := alHead(raw)
		if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 2) && symbolp(alHead(p))) {
			vl := xalPackedVecTypeLen(alHead(alTail(p)))
			return xalBindLambdaVlenParams(
				alTail(raw),
				func() any { if (vl == nil) { return vt }; return xalVtMarkVlenExact(vt, alHead(p), vl) }(),
			)
		} else {
			return xalBindLambdaVlenParams(alTail(raw), vt)
		}
	}
}

// Collects all bound variable symbols from a list of `match` sub-patterns so stale `vt` facts can be cleared.
func xalCollectPatVarsList(pats any, vmap any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xalCollectPatVarsList(alTail(pats), vmap, xalCollectPatVars(alHead(pats), vmap, acc))
	}
}

// Collects variable symbols introduced by a `match` pattern (skipping wildcards, quotes, and nullary constructors).
func xalCollectPatVars(pat any, vmap any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) ||
			((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return acc
		} else {
			return alCons(pat, acc)
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		if (alTruthy(xalnTagP(pat, alSym("quote"))) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
			return acc
		} else {
			return xalCollectPatVarsList(alTail(pat), vmap, acc)
		}
	} else {
		return acc
	}
}

// Extracts bare or type-annotated binder symbols from `mv-let`/`bind`/`lambda` parameter lists.
func xalExtractBindSyms(raw any, acc any) any {
	if (raw == nil) {
		return acc
	} else {
		p := alHead(raw)
		if symbolp(p) {
			return xalExtractBindSyms(alTail(raw), alCons(p, acc))
		} else if (pairp(p) && symbolp(alHead(p))) {
			return xalExtractBindSyms(alTail(raw), alCons(alHead(p), acc))
		} else {
			return xalExtractBindSyms(alTail(raw), acc)
		}
	}
}

// Runs the typed-vector bounds and domain safety audit over a list of expressions.
func xalCheckI64vecList(exprs any, vt any, fnName any, vmap any) any {
	if (exprs == nil) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(r(xalCheckI64vecExpr(alHead(exprs), vt, fnName, vmap)))(),
			xalCheckI64vecList(alTail(exprs), vt, fnName, vmap),
		)
	}
}

// Infers lightweight `'int`/`'float` result kinds for untyped `let` bindings during the typed-vector safety audit.
func xalAuditInferValKind(rhs any, vt any) any {
	if symbolp(rhs) {
		return alGet(vt, rhs)
	} else if (pairp(rhs) && alTruthy(xalProperListP(rhs)) && symbolp(alHead(rhs))) {
		hd := alHead(rhs)
		if (alEq(hd, alSym("f32-vec-ref")) ||
			alEq(hd, alSym("f32-vec-dot")) ||
			alEq(hd, alSym("f32-vec-sum"))) {
			return alSym("float")
		} else if (alEq(hd, alSym("i32-vec-ref")) ||
			alEq(hd, alSym("i32-vec-dot")) ||
			alEq(hd, alSym("i32-vec-sum")) ||
			alEq(hd, alSym("u8-vec-ref")) ||
			alEq(hd, alSym("u8-vec-find")) ||
			alEq(hd, alSym("u8-vec-sum")) ||
			alEq(hd, alSym("i64-vec-ref")) ||
			alEq(hd, alSym("i64-vec-sum")) ||
			alEq(hd, alSym("i32-vec-len")) ||
			alEq(hd, alSym("u8-vec-len")) ||
			alEq(hd, alSym("f32-vec-len")) ||
			alEq(hd, alSym("i64-vec-len")) ||
			alEq(hd, alSym("+")) ||
			alEq(hd, alSym("-")) ||
			alEq(hd, alSym("*")) ||
			alEq(hd, alSym("/")) ||
			alEq(hd, alSym("mod"))) {
			return alSym("int")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Audits `let`/`let*` initializers for safe typed-vector ops while propagating fix61, length, and interval facts.
func xalCheckI64vecLetBindsIn(binds any, vt any, vtCur any, seqP any, boundSet any, fnName any, vmap any) any {
	if (binds == nil) {
		return alCons(true, vtCur)
	} else {
		b := alHead(binds)
		if (pairp(b) && (xalProperListLen(b) == 2)) {
			evVt := func() any { if alTruthy(seqP) { return vtCur }; return vt }()
			vs := func() any {
				if symbolp(alHead(b)) {
					return alHead(b)
				} else if (pairp(alHead(b)) && symbolp(alHead(alHead(b)))) {
					return alHead(alHead(b))
				} else {
					return nil
				}
			}()
			rhs := alHead(alTail(b))
			return xalLetOk(
				(r(xalCheckI64vecExpr(rhs, evVt, fnName, vmap)))(),
				func() any {
					vt1 := func() any { if (vs == nil) { return vtCur }; return xalVtClearNz(vtCur, vs) }()
					rk := func() any { if (vs == nil) { return nil }; return xalAuditInferValKind(rhs, evVt) }()
					vt1b := func() any { if (rk == nil) { return vt1 }; return alPut(vt1, vs, rk) }()
					vt2 := func() any { if ((!(vs == nil)) && alTruthy(xalFix61ExprP(rhs, evVt))) { return xalVtMarkFix(vt1b, vs) }; return vt1b }()
					vt3 := func() any { if (vs == nil) { return vt2 }; return xalVtBindI64vecInfoIn(vt2, vs, rhs, evVt, boundSet) }()
					return xalCheckI64vecLetBindsIn(alTail(binds), vt, vt3, seqP, boundSet, fnName, vmap)
				}(),
			)
		} else {
			return xalCheckI64vecLetBindsIn(alTail(binds), vt, vtCur, seqP, boundSet, fnName, vmap)
		}
	}
}

// Wrapper around `xal-check-i64vec-let-binds-in` computing the parallel bound-variable set for non-sequential `let`.
func xalCheckI64vecLetBinds(binds any, vt any, vtCur any, seqP any, fnName any, vmap any) any {
	boundSet := func() any { if alTruthy(seqP) { return nil }; return xalCollectLetBoundSet(binds, map[any]any{}) }()
	return xalCheckI64vecLetBindsIn(binds, vt, vtCur, seqP, boundSet, fnName, vmap)
}

// Audits `cond` clauses for typed-vector safety, refining `vt` with each branch predicate and its negation.
func xalCheckI64vecCond(clauses any, vt any, fnName any, vmap any) any {
	if (clauses == nil) {
		return alCons(true, nil)
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalCheckI64vecCond(alTail(clauses), vt, fnName, vmap)
		} else {
			test := alHead(cl)
			body := alTail(cl)
			isElse := alEq(test, true)
			return xalLetOk(
				(rt(func() any { if alTruthy(isElse) { return alCons(true, nil) }; return xalCheckI64vecExpr(test, vt, fnName, vmap) }()))(),
				func() any {
					vtThen := func() any { if alTruthy(isElse) { return vt }; return xalVtAddNzFromPred(test, vt) }()
					rb := xalCheckI64vecList(body, vtThen, fnName, vmap)
					if (alHead(rb) == nil) {
						return rb
					} else if alTruthy(isElse) {
						return alCons(true, nil)
					} else {
						return xalCheckI64vecCond(
							alTail(clauses),
							xalVtAddNzFromPred([]any{alSym("not"), test}, vt),
							fnName,
							vmap,
						)
					}
				}(),
			)
		}
	}
}

// Audits `case` and `match` arm guards and bodies for typed-vector safety while clearing shadowed pattern vars.
func xalCheckI64vecMatchClauses(clauses any, vt any, isMatch any, fnName any, vmap any) any {
	if (clauses == nil) {
		return alCons(true, nil)
	} else {
		cl := alHead(clauses)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalCheckI64vecMatchClauses(alTail(clauses), vt, isMatch, fnName, vmap)
		} else if alTruthy(isMatch) {
			sr := xalSplitMatchClause(cl)
			if (alAt(sr, 0) == nil) {
				return xalCheckI64vecMatchClauses(alTail(clauses), vt, isMatch, fnName, vmap)
			} else {
				pat := alAt(sr, 1)
				hasg := alAt(sr, 2)
				guard := alAt(sr, 3)
				body := alAt(sr, 4)
				vtArm := xalVtClearSyms(vt, xalCollectPatVars(pat, vmap, nil))
				return xalLetOk(
					(rg(func() any { if alTruthy(hasg) { return xalCheckI64vecExpr(guard, vtArm, fnName, vmap) }; return alCons(true, nil) }()))(),
					func() any {
						vtBody := func() any { if alTruthy(hasg) { return xalVtAddNzFromPred(guard, vtArm) }; return vtArm }()
						return xalLetOk(
							(rb(xalCheckI64vecList(body, vtBody, fnName, vmap)))(),
							xalCheckI64vecMatchClauses(alTail(clauses), vt, isMatch, fnName, vmap),
						)
					}(),
				)
			}
		} else {
			return xalLetOk(
				(rb(xalCheckI64vecList(alTail(cl), vt, fnName, vmap)))(),
				xalCheckI64vecMatchClauses(alTail(clauses), vt, isMatch, fnName, vmap),
			)
		}
	}
}

