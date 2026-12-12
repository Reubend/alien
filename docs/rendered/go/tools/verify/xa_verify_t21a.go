// [Alien pure view (go) | 47 fns, 0 structs | 0 effectful]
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

// True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`).
// local
func xanT21aRawHeadP(f any, aliases any) bool {
	return (pairp(f) &&
		alTruthy(xanProperListP(f)) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(f)))
			return (alEqual(h, "newtype") ||
				alEqual(h, "macros/newtype") ||
				((!(aliases == nil)) && alHas(aliases, h)))
		}()))
}

// True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
// or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
// local
func xanT21aCarrierP(f any) bool {
	return (pairp(f) &&
		alTruthy(xanProperListP(f)) &&
		(xanProperListLen(f) == 3) &&
		symbolp(alHead(f)) &&
		(alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) &&
		alTruthy(func() any {
			fld := nth(2, f)
			return alAnd(
				pairp(fld),
				func() any {
					return alAnd(
						xanProperListP(fld),
						func() any {
							return alAnd(
								(xanProperListLen(fld) >= 2),
								func() any {
									return alAnd(
										symbolp(alHead(fld)),
										func() any {
											return alAnd(
												(!(alHead(fld) == nil)),
												func() any {
													return func() any {
														bt := alHead(alTail(fld))
														return alAnd(
															pairp(bt),
															func() any {
																return alAnd(
																	xanProperListP(bt),
																	func() any {
																		return ((xanProperListLen(bt) == 2) &&
																			symbolp(alHead(bt)) &&
																			alEqual(stringDowncase(alStr(alHead(bt))), "__xa_ntbase"))
																	},
																)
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
		}()))
}

// Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope.
// local
func xanT21aMacroAliases(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xanT21aMacroAliases(
			alTail(forms),
			func() any {
				if (pairp(f) &&
					alTruthy(xanProperListP(f)) &&
					(xanProperListLen(f) >= 4) &&
					symbolp(alHead(f)) &&
					alEqual(stringDowncase(alStr(alHead(f))), "import") &&
					symbolp(nth(1, f)) &&
					alEqual(stringDowncase(alStr(nth(1, f))), "macros") &&
					symbolp(nth(2, f)) &&
					alEqual(stringDowncase(alStr(nth(2, f))), ":as") &&
					symbolp(nth(3, f)) &&
					(!(nth(3, f) == nil))) {
					return alPut(acc, alCat(stringDowncase(alStr(nth(3, f))), "/newtype"), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier.
func xanT21aPresentP(forms any, aliases any) bool {
	if (!pairp(forms)) {
		return nil
	} else if (alTruthy(xanT21aRawHeadP(alHead(forms), aliases)) || alTruthy(xanT21aCarrierP(alHead(forms)))) {
		return true
	} else if (pairp(alHead(forms)) &&
		alTruthy(xanProperListP(alHead(forms))) &&
		alEq(alHead(alHead(forms)), alSym("module")) &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(func() any {
			mb := alTail(alTail(alHead(forms)))
			return xanT21aPresentP(mb, xanT21aMacroAliases(mb, aliases))
		}())) {
		return true
	} else {
		return xanT21aPresentP(alTail(forms), aliases)
	}
}

// Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln).
// local
func xanT21aReservedTypeP(s string) bool {
	return (alTruthy(xanBuiltinTypeNameP(s)) ||
		alEqual(s, "or") ||
		alEqual(s, "?") ||
		alEqual(s, "tuple") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "record") ||
		alEqual(s, "!record") ||
		alEqual(s, "values") ||
		alEqual(s, "dyn") ||
		alEqual(s, "t") ||
		alEqual(s, "nil") ||
		alEqual(s, "_") ||
		alEqual(s, "newtype"))
}

// True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed).
// local
func xanT21aValidTypeNameP(s any) bool {
	return (symbolp(s) &&
		(!(s == nil)) &&
		(!(alEq(s, true))) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(s))
			return ((alLen(low) > 0) &&
				(!(alAt(low, 0) == 58)) &&
				(!(alAt(low, 0) == 33)) &&
				(!(alAt(low, 0) == 38)) &&
				(!alTruthy(xanT21aReservedTypeP(low))))
		}()))
}

// True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base).
// local
func xanT21aValidTparamP(p any) bool {
	return (symbolp(p) &&
		(!(p == nil)) &&
		(!(alEq(p, true))) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(p))
			if (alLen(low) == 0) {
				return nil
			} else if (alAt(low, 0) == 33) {
				rest := alSub(low, 1, alLen(low))
				return ((alLen(rest) > 0) &&
					(!(alEqual(rest, "pure"))) &&
					(!(alEqual(rest, "unique"))) &&
					(!alTruthy(xanBangBaseP(rest))) &&
					(!(alEqual(rest, "strbuf"))) &&
					(!(alTruthy(member(
						rest,
						[]any{"io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"},
					)))))
			} else {
				return ((!(alAt(low, 0) == 58)) && (!(alAt(low, 0) == 38)) && (!alTruthy(xanT21aReservedTypeP(low))))
			}
		}()))
}

// Validates a non-empty list of newtype type parameters with no duplicates.
// local
func xanT21aChkTparams(tps any, seen any) XanRespair {
	if (tps == nil) {
		return alCons(true, true)
	} else if (!pairp(tps)) {
		return alCons(nil, "newtype: invalid type header")
	} else if (!alTruthy(xanT21aValidTparamP(alHead(tps)))) {
		return alCons(nil, alCat("newtype: invalid type parameter ", alStr(alHead(tps))))
	} else if alHas(seen, stringDowncase(alStr(alHead(tps)))) {
		return alCons(nil, alCat("newtype: duplicate type parameter ", alStr(alHead(tps))))
	} else {
		return xanT21aChkTparams(alTail(tps), alPut(seen, stringDowncase(alStr(alHead(tps))), true))
	}
}

// Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`.
// local
func xanT21aChkHdr(hdr any) XanRespair {
	if symbolp(hdr) {
		if alTruthy(xanT21aValidTypeNameP(hdr)) {
			return alCons(true, alCons(hdr, nil))
		} else {
			return alCons(nil, alCat("newtype: invalid type name ", alStr(hdr)))
		}
	} else if (pairp(hdr) && alTruthy(xanProperListP(hdr))) {
		if (!alTruthy(xanT21aValidTypeNameP(alHead(hdr)))) {
			return alCons(nil, alCat("newtype: invalid type name ", alStr(alHead(hdr))))
		} else if (alTail(hdr) == nil) {
			return alCons(nil, alCat("newtype: generic type header expects at least 1 type parameter ", alStr(hdr)))
		} else {
			return xanLetOk(
				(_ok(xanT21aChkTparams(alTail(hdr), map[any]any{})))(),
				alCons(true, alCons(alHead(hdr), alTail(hdr))),
			)
		}
	} else {
		return alCons(nil, alCat("newtype: invalid type header ", alStr(hdr)))
	}
}

// True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`).
// local
func xanT21aValidBangSymP(low string) bool {
	return ((alLen(low) > 1) &&
		(alAt(low, 0) == 33) &&
		alTruthy(func() any {
			rest := alSub(low, 1, alLen(low))
			return alOr(
				xanBangBaseP(rest),
				func() any {
					return (alEqual(rest, "strbuf") || alEqual(rest, "record"))
				},
			)
		}()))
}

// Validates the surface base type expression of a newtype declaration.
// local
func xanT21aChkBase(base any) XanRespair {
	if (symbolp(base) && (!(base == nil)) && (!(alEq(base, true)))) {
		low := stringDowncase(alStr(base))
		if ((alAt(low, 0) == 33) && (!alTruthy(xanT21aValidBangSymP(low)))) {
			return alCons(nil, alCat("newtype: invalid base type ", alStr(base)))
		} else {
			return alCons(true, base)
		}
	} else if (pairp(base) && alTruthy(xanProperListP(base)) && (!(alHead(base) == nil))) {
		return alCons(true, base)
	} else {
		return alCons(nil, alCat("newtype: invalid base type ", alStr(base)))
	}
}

// Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans).
// local
func xanT21aChkField(fld any) XanRespair {
	if (symbolp(fld) &&
		(!(fld == nil)) &&
		(!(alEq(fld, true))) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(fld))
			return ((alLen(low) > 0) &&
				(!(alEqual(low, "p"))) &&
				(!(alEqual(low, "_"))) &&
				(!(alAt(low, 0) == 58)) &&
				(!(alAt(low, 0) == 33)) &&
				(!(alAt(low, 0) == 38)))
		}())) {
		return alCons(true, fld)
	} else {
		return alCons(nil, alCat("newtype: invalid field name ", alStr(fld)))
	}
}

// Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17).
// local
func xanT21aChkNoLenParam(stk any, tpSet any) XanRespair {
	if (stk == nil) {
		return alCons(true, true)
	} else if pairp(alHead(stk)) {
		e := alHead(stk)
		if (alTruthy(xanProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) {
			h := xanUnbangTypeStr(alHead(e))
			ln := xanProperListLen(e)
			if ((alEqual(h, "vec") || alEqual(h, "vector")) &&
				(ln == 3) &&
				symbolp(nth(2, e)) &&
				alHas(tpSet, stringDowncase(alStr(nth(2, e))))) {
				return alCons(nil, alCat("newtype: length parameter ", alStr(nth(2, e)), " is not supported in a newtype header"))
			} else if (alTruthy(xanPackedVecBaseP(h)) &&
				(ln == 2) &&
				symbolp(nth(1, e)) &&
				alHas(tpSet, stringDowncase(alStr(nth(1, e))))) {
				return alCons(nil, alCat("newtype: length parameter ", alStr(nth(1, e)), " is not supported in a newtype header"))
			} else {
				return xanT21aChkNoLenParam(xanAppendFast(alTail(e), alTail(stk)), tpSet)
			}
		} else {
			return xanT21aChkNoLenParam(alCons(alHead(e), alCons(alTail(e), alTail(stk))), tpSet)
		}
	} else {
		return xanT21aChkNoLenParam(alTail(stk), tpSet)
	}
}

// Builds a lowercase string set from a list of parameter symbols.
// local
func xanT21aSymSet(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanT21aSymSet(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	}
}

// Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
// into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
// local
func xanT21aParseDecl(f any) XanRespair {
	isCar := xanT21aCarrierP(f)
	ln := xanProperListLen(f)
	if ((!alTruthy(isCar)) && (!((ln == 3) || (ln == 4)))) {
		return alCons(nil, "newtype: expected (newtype Name BaseType [field-name])")
	} else {
		hdr := nth(1, f)
		cfld := func() any { if alTruthy(isCar) { return nth(2, f) }; return nil }()
		base := func() any {
			if alTruthy(isCar) {
				inner := alHead(alTail(alHead(alTail(cfld))))
				if (xanProperListLen(cfld) == 2) {
					return inner
				} else {
					rr := xanT12RefineFacts(
						[]any{alHead(cfld), alTail(alTail(cfld))},
						alSym("nt-b"),
						alCat("newtype ", alStr(hdr)),
						nil,
					)
					return alCons(inner, alCons(alSym("nt-b"), func() any { if alTruthy(alHead(rr)) { return alTail(rr) }; return xanT12SubstPredList(alTail(alTail(cfld)), alHead(cfld), alSym("nt-b"), nil) }()))
				}
			} else {
				return nth(2, f)
			}
		}()
		fld := func() any {
			if alTruthy(isCar) {
				return alHead(cfld)
			} else if (ln == 4) {
				return nth(3, f)
			} else {
				return alSym("val")
			}
		}()
		return xanLetOk(
			hp(xanT21aChkHdr(hdr))(
				_b(xanT21aChkBase(base)),
				_f(xanT21aChkField(fld)),
				_l(xanT21aChkNoLenParam([]any{base}, xanT21aSymSet(alTail(hp), map[any]any{}))),
			),
			alCons(true, []any{alHead(hp), alTail(hp), hdr, base, fld}),
		)
	}
}

// Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined).
// local
func xanT21aUnrefine(base any) any {
	if alTruthy(xanT12RefineShapeP(base, nil)) {
		return alHead(base)
	} else {
		return base
	}
}

// True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`).
// local
func xanT21aDirectAffineP(base any) bool {
	u := xanT21aUnrefine(base)
	if (symbolp(u) && (!(u == nil))) {
		s := stringDowncase(alStr(u))
		return ((alLen(s) > 1) && (alAt(s, 0) == 33))
	} else if (pairp(u) && symbolp(alHead(u)) && (!(alHead(u) == nil))) {
		s := stringDowncase(alStr(alHead(u)))
		return ((alLen(s) > 1) && (alAt(s, 0) == 33))
	} else {
		return nil
	}
}

// Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle.
// local
func xanT21aResolveBase(nm string, ntmap map[string]any, vis []string) XanRespair {
	if alTruthy(member(nm, vis)) {
		return alCons(nil, alCat("newtype: cyclic newtype definition ", stringJoin(reverse(alCons(nm, vis)), " -> ")))
	} else {
		d := ntmap[nm]
		base := xanT21aUnrefine(alAt(d, 3))
		bhead := func() any {
			if (symbolp(base) && (!(base == nil))) {
				return stringDowncase(alStr(base))
			} else if (pairp(base) && symbolp(alHead(base)) && (!(alHead(base) == nil))) {
				return stringDowncase(alStr(alHead(base)))
			} else {
				return ""
			}
		}()
		if ((alLen(bhead) > 0) && alHas(ntmap, bhead)) {
			return xanT21aResolveBase(bhead, ntmap, alCons(nm, vis))
		} else {
			return alCons(true, base)
		}
	}
}

// Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`.
// local
func xanT21aCheckCycles(names any, ntmap any, acc any) XanRespair {
	if (names == nil) {
		return alCons(true, acc)
	} else {
		return xanLetOk(
			(rb(xanT21aResolveBase(alHead(names), ntmap, nil)))(),
			xanT21aCheckCycles(alTail(names), ntmap, alPut(acc, alHead(names), rb)),
		)
	}
}

// Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
// Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
// except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
// local
func xanT21aPredExpr(rb any, vsym any, tpSet any, sdmap any, amap any, depth int64) XanRespair {
	if (depth <= 0) {
		return alCons(nil, alCat("Unmodelled newtype predicate: base type alias chain too deep for ", alStr(rb)))
	} else if alTruthy(xanT12SymlitP(rb)) {
		return alCons(true, []any{alSym("and"), []any{alSym("symbolp"), vsym}, []any{alSym("eq"), vsym, rb}})
	} else if (symbolp(rb) && (!(rb == nil))) {
		s := stringDowncase(alStr(rb))
		if (alHas(tpSet, s) || alEqual(s, "any") || alEqual(s, "val")) {
			return alCons(true, true)
		} else if (alEqual(s, "i64") || alEqual(s, "fixnum")) {
			return alCons(true, []any{alSym("fixnump"), vsym})
		} else if (alEqual(s, "int") || alEqual(s, "integer")) {
			return alCons(true, []any{alSym("numberp"), vsym})
		} else if (alEqual(s, "f64") || alEqual(s, "float")) {
			return alCons(true, []any{alSym("f64p"), vsym})
		} else if (alEqual(s, "num") || alEqual(s, "number")) {
			return alCons(true, []any{alSym("or"), []any{alSym("numberp"), vsym}, []any{alSym("f64p"), vsym}})
		} else if (alEqual(s, "str") || alEqual(s, "string")) {
			return alCons(true, []any{alSym("stringp"), vsym})
		} else if (alEqual(s, "sym") || alEqual(s, "symbol")) {
			return alCons(true, []any{alSym("symbolp"), vsym})
		} else if (alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "null") ||
			alEqual(s, "nil") ||
			alEqual(s, "pvec")) {
			return alCons(true, true)
		} else if alEqual(s, "pair") {
			return alCons(true, []any{alSym("pairp"), vsym})
		} else if alEqual(s, "list") {
			return alCons(true, []any{alSym("or"), []any{alSym("null"), vsym}, []any{alSym("pairp"), vsym}})
		} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
			return alCons(true, []any{alSym("vecp"), vsym})
		} else if alEqual(s, "map") {
			return alCons(true, []any{alSym("mapp"), vsym})
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			return alCons(true, []any{alSym("functionp"), vsym})
		} else if alEqual(s, "pid") {
			return alCons(true, []any{alSym("pidp"), vsym})
		} else if alEqual(s, "slice") {
			return alCons(true, []any{alSym("slicep"), vsym})
		} else if alEqual(s, "i64-vec") {
			return alCons(true, []any{alSym("i64-vecp"), vsym})
		} else if alEqual(s, "i32-vec") {
			return alCons(true, []any{alSym("i32-vecp"), vsym})
		} else if alEqual(s, "u8-vec") {
			return alCons(true, []any{alSym("u8-vecp"), vsym})
		} else if alEqual(s, "f32-vec") {
			return alCons(true, []any{alSym("f32-vecp"), vsym})
		} else if alEqual(s, "f64-vec") {
			return alCons(true, []any{alSym("f64-vecp"), vsym})
		} else if alHas(sdmap, s) {
			return alCons(true, []any{alSym(alCat(alStr(alGet(sdmap, s)), "-p")), vsym})
		} else if alHas(amap, s) {
			return xanT21aPredExpr(xanT21aUnrefine(alGet(amap, s)), vsym, tpSet, sdmap, amap, alWrap((depth - 1)))
		} else {
			return alCons(nil, alCat("Unmodelled newtype predicate for base type ", alStr(rb)))
		}
	} else if (pairp(rb) && alTruthy(xanProperListP(rb)) && symbolp(alHead(rb)) && (!(alHead(rb) == nil))) {
		h := stringDowncase(alStr(alHead(rb)))
		n := xanProperListLen(rb)
		if (alEqual(h, "?") ||
			alEqual(h, "or") ||
			alEqual(h, "record") ||
			alEqual(h, "tuple") ||
			alEqual(h, "pvec")) {
			return alCons(true, true)
		} else if (alEqual(h, "vec") || alEqual(h, "vector")) {
			if (n == 3) {
				return alCons(true, true)
			} else {
				return alCons(true, []any{alSym("vecp"), vsym})
			}
		} else if alEqual(h, "list") {
			return alCons(true, []any{alSym("or"), []any{alSym("null"), vsym}, []any{alSym("pairp"), vsym}})
		} else if alEqual(h, "pair") {
			return alCons(true, []any{alSym("pairp"), vsym})
		} else if alEqual(h, "map") {
			return alCons(true, []any{alSym("mapp"), vsym})
		} else if (alEqual(h, "fn") || alEqual(h, "function")) {
			return alCons(true, []any{alSym("functionp"), vsym})
		} else if alEqual(h, "pid") {
			return alCons(true, []any{alSym("pidp"), vsym})
		} else if (alEqual(h, "i64-vec") ||
			alEqual(h, "i32-vec") ||
			alEqual(h, "u8-vec") ||
			alEqual(h, "f32-vec") ||
			alEqual(h, "f64-vec")) {
			if (n == 2) {
				return alCons(true, true)
			} else {
				return alCons(true, []any{alSym(alCat(h, "p")), vsym})
			}
		} else if alHas(sdmap, h) {
			return alCons(true, []any{alSym(alCat(alStr(alGet(sdmap, h)), "-p")), vsym})
		} else if alHas(amap, h) {
			return xanT21aPredExpr(xanT21aUnrefine(alGet(amap, h)), vsym, tpSet, sdmap, amap, alWrap((depth - 1)))
		} else {
			return alCons(nil, alCat("Unmodelled newtype predicate for base type ", alStr(rb)))
		}
	} else {
		return alCons(nil, alCat("Unmodelled newtype predicate for base type ", alStr(rb)))
	}
}

// Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil.
func xanT21aNomPredTarget(hd any, smap any, dmap any) any {
	if (!(symbolp(hd) && (!(hd == nil)))) {
		return nil
	} else {
		s := stringDowncase(alStr(hd))
		n := alLen(s)
		if ((n > 2) && alEqual(alSub(s, alWrap((n - 2)), n), "-p")) {
			base := alSym(alSub(s, 0, alWrap((n - 2))))
			if ((!(smap == nil)) && alHas(smap, base)) {
				return alCons(alSym("struct"), base)
			} else if ((!(dmap == nil)) && alHas(dmap, base)) {
				return alCons(alSym("data"), base)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`.
// local
func xanT21aNomKindMatch(target any, m any) any {
	tk := alHead(target)
	tn := alTail(target)
	if (alEq(m, alSym("any")) || (pairp(m) && alEq(alHead(m), alSym("tparam")))) {
		return alSym("maybe")
	} else if (pairp(m) && alEq(alHead(m), tk) && alEq(alHead(alTail(m)), tn)) {
		return alSym("yes")
	} else if (alTruthy(xanVecKindP(m)) ||
		alTruthy(xanTupleKindP(m)) ||
		alEq(m, alSym("pvec")) ||
		(pairp(m) && alEq(alHead(m), alSym("pvec")))) {
		return alSym("maybe")
	} else {
		return alSym("no")
	}
}

// Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`).
// local
func xanT21aFilterNomMembers(target any, polarity any, ms any, acc any) any {
	if (ms == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		r := xanT21aNomKindMatch(target, m)
		keep := func() any { if alTruthy(polarity) { return (!(alEq(r, alSym("no")))) }; return (!(alEq(r, alSym("yes")))) }()
		return xanT21aFilterNomMembers(
			target,
			polarity,
			alTail(ms),
			func() any { if alTruthy(keep) { return alCons(m, acc) }; return acc }(),
		)
	}
}

// Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`.
// local
func xanT21aEvalNomOne(target any, hd any, br any, acc any) any {
	vid := alAt(br, 0)
	k := alAt(br, 1)
	st := alAt(br, 2)
	rootVid := xanVcNarrowRootVid(vid, alAt(st, 1))
	ar := xanStApp(
		st,
		alCat("pred:", alStr(hd)),
		alCons(alSym("pred"), hd),
		[]any{rootVid},
		alSym("bool"),
	)
	pid := alHead(ar)
	s1 := alTail(ar)
	tBase := xanStAddTne(
		xanStAssertValTagEq(xanStAddTne(s1, pid, xanStFalseId()), rootVid, 16),
		rootVid,
		xanStFalseId(),
	)
	fBase := xanStAddTeq(s1, pid, xanStFalseId())
	if alTruthy(xanUtdP(k)) {
		return alCons([]any{xanStFalseId(), alSym("bool"), fBase}, alCons([]any{xanStTrueId(), alSym("bool"), tBase}, acc))
	} else {
		ms := xanKindAtomicMembers(k)
		posMs := xanT21aFilterNomMembers(target, true, ms, nil)
		negMs := xanT21aFilterNomMembers(target, nil, ms, nil)
		negK := func() any { if (negMs == nil) { return nil }; return xanMakeUnionKind(negMs) }()
		ntag := func() any { if (negK == nil) { return nil }; return xanKindDisjointTag(negK) }()
		fSt0 := func() any { if ((negK == nil) || (ntag == nil)) { return fBase }; return xanStAssertValTagEq(fBase, rootVid, ntag) }()
		fSt := func() any { if alEq(negK, alSym("null")) { return xanStAddTeq(fSt0, rootVid, xanStFalseId()) }; return fSt0 }()
		a1 := func() any { if (posMs == nil) { return acc }; return alCons([]any{xanStTrueId(), alSym("bool"), tBase}, acc) }()
		if (negMs == nil) {
			return a1
		} else {
			return alCons([]any{xanStFalseId(), alSym("bool"), fSt}, a1)
		}
	}
}

// Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches.
// local
func xanT21aEvalNomLoop(target any, hd any, brs any, acc any) any {
	if (brs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanT21aEvalNomLoop(target, hd, alTail(brs), xanT21aEvalNomOne(target, hd, alHead(brs), acc))
	}
}

// Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`.
func xanT21aEvalNomPred(target any, hd any, args any, env any, st any, genv any) XanRespair {
	return xanLetOk(
		(brs(xanVcEval(alHead(args), env, st, genv, nil)))(),
		xanT21aEvalNomLoop(target, hd, brs, nil),
	)
}

// True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`.
// local
func xanT21aMentionsSymP(stk any, target string) bool {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(stk))), target)) {
		return true
	} else if pairp(alHead(stk)) {
		return xanT21aMentionsSymP(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			target,
		)
	} else {
		return xanT21aMentionsSymP(alTail(stk), target)
	}
}

// Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers).
// local
func xanT21aUsedTparams(tps any, base any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		return xanT21aUsedTparams(
			alTail(tps),
			base,
			func() any { if alTruthy(xanT21aMentionsSymP([]any{base}, stringDowncase(alStr(alHead(tps))))) { return alCons(alHead(tps), acc) }; return acc }(),
		)
	}
}

// Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`.
// local
func xanT21aFreshSym(pfx string, k int64, avoid any) any {
	cand := func() any { if (k == 0) { return pfx }; return alCat(pfx, alStr(k)) }()
	if alHas(avoid, cand) {
		return xanT21aFreshSym(pfx, alWrap((k + 1)), avoid)
	} else {
		return alSym(cand)
	}
}

// Wraps each substituted refinement predicate in `(requires p)`.
// local
func xanT21aReqClauses(preds any, acc any) any {
	if (preds == nil) {
		return reverse(acc)
	} else {
		return xanT21aReqClauses(alTail(preds), alCons([]any{alSym("requires"), alHead(preds)}, acc))
	}
}

// Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic.
// local
func xanT21aDefHdr(fnSym any, tps any) any {
	if (tps == nil) {
		return fnSym
	} else {
		return alCons(fnSym, tps)
	}
}

// Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
// for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
// local
func xanT21aSynthOne(d any, rb any, sdmap any, amap any) XanRespair {
	name := alAt(d, 0)
	tparams := alAt(d, 1)
	hdr := alAt(d, 2)
	base := alAt(d, 3)
	fld := alAt(d, 4)
	nlow := stringDowncase(alStr(name))
	flow := stringDowncase(alStr(fld))
	isRef := xanT12RefineShapeP(base, nil)
	baseUnr := func() any { if alTruthy(isRef) { return alHead(base) }; return base }()
	refB := func() any { if alTruthy(isRef) { return alHead(alTail(base)) }; return nil }()
	refPs := func() any { if alTruthy(isRef) { return alTail(alTail(base)) }; return nil }()
	usedTps := xanT21aUsedTparams(tparams, baseUnr, nil)
	allUsed := (xanProperListLen(usedTps) == xanProperListLen(tparams))
	ntTy := func() any {
		if (tparams == nil) {
			return name
		} else if alTruthy(allUsed) {
			return hdr
		} else {
			return baseUnr
		}
	}()
	avoid0 := xanT21aSymSet(tparams, alPut(alPut(map[any]any{}, nlow, true), flow, true))
	selfS := xanT21aFreshSym("nt-self", 0, avoid0)
	newS := xanT21aFreshSym("nt-new", 0, alPut(avoid0, alStr(selfS), true))
	valS := xanT21aFreshSym("nt-v", 0, avoid0)
	tpSet := xanT21aSymSet(tparams, map[any]any{})
	isBoolB := xanT21aBoolBaseP(rb)
	mkBody := func() any { if alTruthy(isBoolB) { return []any{alSym("__xan_nt_bool_id"), fld} }; return fld }()
	accBody := func() any { if alTruthy(isBoolB) { return []any{alSym("__xan_nt_bool_id"), selfS} }; return selfS }()
	withBody := func() any { if alTruthy(isBoolB) { return []any{alSym("__xan_nt_bool_id"), newS} }; return newS }()
	typeForm := []any{alSym("type"), hdr, base}
	isAff := xanT21aDirectAffineP(rb)
	pTvar := xanT21aFreshSym("nt-t", 0, alPut(avoid0, alStr(valS), true))
	return xanLetOk(
		(mkPs(func() any { if alTruthy(isRef) { return xanT12RefineFacts([]any{refB, refPs}, fld, alCat("newtype ", nlow), nil) }; return alCons(true, nil) }()))(wiPs(func() any { if alTruthy(isRef) { return xanT12RefineFacts([]any{refB, refPs}, newS, alCat("newtype ", nlow), nil) }; return alCons(true, nil) }())),
		func() any {
			mkReqs := func() any { if alTruthy(isRef) { return xanT21aReqClauses(mkPs, nil) }; return nil }()
			wiReqs := func() any { if alTruthy(isRef) { return xanT21aReqClauses(wiPs, nil) }; return nil }()
			mkForm := alCons(alSym("def"), alCons(xanT21aDefHdr(alSym(alCat("make-", nlow)), usedTps), alCons([]any{[]any{fld, baseUnr}}, alCons(alSym("->"), alCons(ntTy, xanAppendFast(mkReqs, []any{mkBody}))))))
			accForm := []any{
				alSym("def"),
				xanT21aDefHdr(alSym(alCat(nlow, "-", flow)), usedTps),
				[]any{[]any{selfS, ntTy}},
				alSym("->"),
				baseUnr,
				accBody,
			}
			withForm := alCons(alSym("def"), alCons(xanT21aDefHdr(alSym(alCat(nlow, "-with-", flow)), usedTps), alCons([]any{[]any{selfS, ntTy}, []any{newS, baseUnr}}, alCons(alSym("->"), alCons(ntTy, xanAppendFast(wiReqs, []any{withBody}))))))
			if alTruthy(isAff) {
				return alCons(true, []any{typeForm, mkForm, accForm, withForm})
			} else {
				return xanLetOk(
					(pexpr(xanT21aPredExpr(rb, valS, tpSet, sdmap, amap, 32)))(),
					func() any {
						predForm := []any{
							alSym("def"),
							[]any{alSym(alCat(nlow, "-p")), pTvar},
							[]any{[]any{valS, pTvar}},
							alSym("->"),
							alSym("bool"),
							pexpr,
						}
						return alCons(true, []any{typeForm, mkForm, accForm, withForm, predForm})
					}(),
				)
			}
		}(),
	)
}

// Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`).
// local
func xanT21aEraseNtType(ty any, ntmap any) any {
	if (symbolp(ty) && (!(ty == nil))) {
		s := stringDowncase(alStr(ty))
		if ((alLen(s) > 1) &&
			((alAt(s, 0) == 38) || (alAt(s, 0) == 33)) &&
			alHas(ntmap, alSub(s, 1, alLen(s)))) {
			return alSym(alSub(alStr(ty), 1, alLen(alStr(ty))))
		} else {
			return ty
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		hd := alHead(ty)
		if (symbolp(hd) && (!(hd == nil))) {
			s := stringDowncase(alStr(hd))
			if ((alLen(s) > 1) &&
				((alAt(s, 0) == 38) || (alAt(s, 0) == 33)) &&
				alHas(ntmap, alSub(s, 1, alLen(s)))) {
				return alCons(alSym(alSub(alStr(hd), 1, alLen(alStr(hd)))), xanT21aEraseNtTypes(alTail(ty), ntmap, nil))
			} else {
				return alCons(hd, xanT21aEraseNtTypes(alTail(ty), ntmap, nil))
			}
		} else {
			return ty
		}
	} else {
		return ty
	}
}

// Maps `xan-t21a-erase-nt-type` over a list of type expressions.
// local
func xanT21aEraseNtTypes(xs any, ntmap any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xanT21aEraseNtTypes(alTail(xs), ntmap, alCons(xanT21aEraseNtType(alHead(xs), ntmap), acc))
	}
}

// Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list.
// local
func xanT21aEraseParams(ps any, ntmap any, acc any) any {
	if (!pairp(ps)) {
		return xanT18cRevTail(acc, ps)
	} else {
		p := alHead(ps)
		return xanT21aEraseParams(
			alTail(ps),
			ntmap,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xanT21aEraseNtType(alHead(alTail(p)), ntmap), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present).
// local
func xanT21aEraseRet(rest any, ntmap any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest))) {
		return alCons(alHead(rest), alCons(xanT21aEraseNtType(alHead(alTail(rest)), ntmap), alTail(alTail(rest))))
	} else {
		return rest
	}
}

// Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope.
// local
func xanT21aEraseForm(f any, ntmap any) any {
	if (alLen(ntmap) == 0) {
		return f
	} else if (!(pairp(f) &&
		alTruthy(xanProperListP(f)) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		pairp(alTail(f)))) {
		return f
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if ((alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) &&
			pairp(alTail(alTail(f)))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(xanT21aEraseParams(nth(2, f), ntmap, nil), xanT21aEraseRet(alTail(alTail(alTail(f))), ntmap))))
		} else {
			return f
		}
	}
}

// Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope.
// local
func xanT21aCollectTypeEnv(forms any, aliases any, sdmap any, amap any) any {
	if (!pairp(forms)) {
		return alCons(sdmap, amap)
	} else {
		f := alHead(forms)
		if (alTruthy(xanT21aRawHeadP(f, aliases)) || alTruthy(xanT21aCarrierP(f))) {
			return xanT21aCollectTypeEnv(alTail(forms), aliases, sdmap, amap)
		} else if (pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f)) && pairp(alTail(f))) {
			h := stringDowncase(alStr(alHead(f)))
			hdr := alHead(alTail(f))
			if (alEqual(h, "struct") || alEqual(h, "defstruct") || alEqual(h, "data")) {
				nm := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
				return xanT21aCollectTypeEnv(
					alTail(forms),
					aliases,
					func() any { if (symbolp(nm) && (!(nm == nil))) { return alPut(sdmap, stringDowncase(alStr(nm)), nm) }; return sdmap }(),
					amap,
				)
			} else if (alEqual(h, "type") && (xanProperListLen(f) == 3) && symbolp(hdr) && (!(hdr == nil))) {
				return xanT21aCollectTypeEnv(
					alTail(forms),
					aliases,
					sdmap,
					alPut(amap, stringDowncase(alStr(hdr)), nth(2, f)),
				)
			} else {
				return xanT21aCollectTypeEnv(alTail(forms), aliases, sdmap, amap)
			}
		} else {
			return xanT21aCollectTypeEnv(alTail(forms), aliases, sdmap, amap)
		}
	}
}

// First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
// `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
// local
func xanT21aCollectScope(forms any, aliases any, ntmap any, order any) XanRespair {
	if (!pairp(forms)) {
		return alCons(true, []any{ntmap, reverse(order)})
	} else {
		f := alHead(forms)
		if (alTruthy(xanT21aRawHeadP(f, aliases)) || alTruthy(xanT21aCarrierP(f))) {
			return xanLetOk(
				d(xanT21aParseDecl(f))(),
				func() any {
					nlow := stringDowncase(alStr(alAt(d, 0)))
					return xanT21aCollectScope(alTail(forms), aliases, alPut(ntmap, nlow, d), alCons(nlow, order))
				}(),
			)
		} else {
			return xanT21aCollectScope(alTail(forms), aliases, ntmap, order)
		}
	}
}

// Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
// erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
// local
func xanT21aRewriteScope(forms any, aliases any, ntmap any, rbmap any, sdmap any, amap any, acc any) XanRespair {
	if (!pairp(forms)) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (alTruthy(xanT21aRawHeadP(f, aliases)) || alTruthy(xanT21aCarrierP(f))) {
			return xanLetOk(
				d(xanT21aParseDecl(f))(),
				func() any {
					nlow := stringDowncase(alStr(alAt(d, 0)))
					rb := alGet(rbmap, nlow)
					return xanLetOk(
						(emitted(xanT21aSynthOne(d, rb, sdmap, amap)))(),
						xanT21aRewriteScope(
							alTail(forms),
							aliases,
							ntmap,
							rbmap,
							sdmap,
							amap,
							xanRevAppend(emitted, acc),
						),
					)
				}(),
			)
		} else if (pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f))) {
			return xanLetOk(
				(mb2(xanT21aDesugarScope(alTail(alTail(f)), xanT21aMacroAliases(alTail(alTail(f)), aliases))))(),
				xanT21aRewriteScope(
					alTail(forms),
					aliases,
					ntmap,
					rbmap,
					sdmap,
					amap,
					alCons(alCons(alSym("module"), alCons(alHead(alTail(f)), mb2)), acc),
				),
			)
		} else if (pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "__xa_newtype_meta")) {
			return xanT21aRewriteScope(alTail(forms), aliases, ntmap, rbmap, sdmap, amap, acc)
		} else {
			return xanT21aRewriteScope(
				alTail(forms),
				aliases,
				ntmap,
				rbmap,
				sdmap,
				amap,
				alCons(xanT21aEraseForm(f, ntmap), acc),
			)
		}
	}
}

// Desugars all newtype declarations and carriers in one scope (top-level or module body).
// local
func xanT21aDesugarScope(forms any, aliases any) XanRespair {
	tenv := xanT21aCollectTypeEnv(forms, aliases, map[any]any{}, map[any]any{})
	return xanLetOk(
		(col(xanT21aCollectScope(forms, aliases, map[any]any{}, nil)))(rbmap(xanT21aCheckCycles(alAt(col, 1), alAt(col, 0), map[any]any{}))),
		xanT21aRewriteScope(forms, aliases, alAt(col, 0), rbmap, alHead(tenv), alTail(tenv), nil),
	)
}

// True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation.
// local
func xanT21aBoolBaseP(rb any) bool {
	if (symbolp(rb) && (!(rb == nil))) {
		s := stringDowncase(alStr(rb))
		return (alEqual(s, "bool") || alEqual(s, "boolean"))
	} else if (pairp(rb) &&
		alTruthy(xanProperListP(rb)) &&
		(xanProperListLen(rb) == 2) &&
		symbolp(alHead(rb)) &&
		alEqual(stringDowncase(alStr(alHead(rb))), "?") &&
		symbolp(alHead(alTail(rb))) &&
		(!(alHead(alTail(rb)) == nil))) {
		s := stringDowncase(alStr(alHead(alTail(rb))))
		return (alEqual(s, "bool") || alEqual(s, "boolean"))
	} else {
		return nil
	}
}

// True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source).
// local
func xanT21aUsesBoolIdP(stk any) bool {
	if (stk == nil) {
		return nil
	} else if alEq(alHead(stk), alSym("__xan_nt_bool_id")) {
		return true
	} else if pairp(alHead(stk)) {
		return xanT21aUsesBoolIdP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else {
		return xanT21aUsesBoolIdP(alTail(stk))
	}
}

// Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present.
func xanT21aDesugar(forms any) XanRespair {
	if alTruthy(xanT21aUsesBoolIdP(forms)) {
		return alCons(nil, "Reserved internal form __xan_nt_bool_id is not allowed in user code")
	} else {
		aliases := xanT21aMacroAliases(forms, map[any]any{})
		if (!(alTruthy(xanT21aPresentP(forms, aliases)))) {
			return alCons(true, forms)
		} else {
			return xanT21aDesugarScope(forms, aliases)
		}
	}
}

// Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
// trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
// each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
func xanT21aNominalScalars(forms any) map[string]bool {
	return xanT21aNominalLoop(forms, xanT21aMacroAliases(forms, map[any]any{}), "", map[any]any{})
}

// Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body.
// local
func xanT21aNominalLoop(forms any, aliases any, pfx string, acc any) map[string]bool {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xanT21aNominalLoop(
			alTail(forms),
			aliases,
			pfx,
			func() any {
				if (alTruthy(xanT21aRawHeadP(f, aliases)) || alTruthy(xanT21aCarrierP(f))) {
					r := xanT21aParseDecl(f)
					if (alTruthy(alHead(r)) &&
						(alAt(alTail(r), 1) == nil) &&
						alTruthy(xanT21aScalarBaseP(xanT21aUnrefine(alAt(alTail(r), 3))))) {
						return alPut(acc, alCat(pfx, stringDowncase(alStr(alAt(alTail(r), 0)))), true)
					} else {
						return acc
					}
				} else if (pairp(f) &&
					alTruthy(xanProperListP(f)) &&
					alEq(alHead(f), alSym("module")) &&
					pairp(alTail(f)) &&
					symbolp(alHead(alTail(f))) &&
					(!(alHead(alTail(f)) == nil))) {
					return xanT21aNominalLoop(
						alTail(alTail(f)),
						xanT21aMacroAliases(alTail(alTail(f)), aliases),
						alCat(stringDowncase(alStr(alHead(alTail(f)))), "/"),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// True for an unrefined base the trait desugar models exactly as a scalar.
// local
func xanT21aScalarBaseP(b any) bool {
	return (symbolp(b) &&
		(!(b == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(b))
			return (alEqual(s, "i64") ||
				alEqual(s, "int") ||
				alEqual(s, "fixnum") ||
				alEqual(s, "bool") ||
				alEqual(s, "boolean") ||
				alEqual(s, "str") ||
				alEqual(s, "string"))
		}()))
}

