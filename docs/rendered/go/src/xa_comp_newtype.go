// [Alien pure view (go) | 179 fns, 0 structs | 0 effectful]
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

// Raises a newtype declaration diagnostic with the exact `Macro expansion error:` prefix the old macro produced.
func xaNtErr(msg any) any {
	panic(alCat("Macro expansion error: newtype: ", msg))
}

// Lowercased name of a form's head symbol, or nil when the form is not a symbol-headed list.
func xaNtHeadName(f any) any {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		return stringDowncase(alStr(alHead(f)))
	} else {
		return nil
	}
}

// True when `hn` spells the newtype declaration head in a scope whose `macros` aliases are `als`.
func xaNtHeadP(hn any, als any) any {
	if (hn == nil) {
		return nil
	} else if alEqual(hn, "newtype") {
		return true
	} else if alEqual(hn, "macros/newtype") {
		return true
	} else if ((alLen(hn) > 8) && alTruthy(stringEqAt(hn, (alLen(hn) - 8), "/newtype"))) {
		return (!(member(alSub(hn, 0, (alLen(hn) - 8)), als) == nil))
	} else {
		return nil
	}
}

// True when a head name could be a newtype declaration in any scope (the cheap fast-path test).
func xaNtHeadAnyP(hn any) any {
	return alAnd(
		(!(hn == nil)),
		func() any {
			return alOr(
				alEqual(hn, "newtype"),
				func() any {
					return alAnd((alLen(hn) > 8), func() any { return stringEqAt(hn, (alLen(hn) - 8), "/newtype") })
				},
			)
		},
	)
}

// Aliases `m` that `(import macros :as m)` forms in one scope bind.
func xaNtImportAliases(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		al := func() any {
			if (alEqual(xaNtHeadName(f), "import") &&
				alEqual(xaListLen(f), 4) &&
				symbolp(nth(1, f)) &&
				alEqual(stringDowncase(alStr(nth(1, f))), "macros") &&
				symbolp(nth(2, f)) &&
				alEqual(stringDowncase(alStr(nth(2, f))), ":as") &&
				symbolp(nth(3, f))) {
				return stringDowncase(alStr(nth(3, f)))
			} else {
				return nil
			}
		}()
		return xaNtImportAliases(
			alTail(forms),
			func() any { if (al == nil) { return acc }; return alCons(al, acc) }(),
		)
	}
}

// True when some form of one scope's list is headed like a newtype declaration.
func xaNtAnyTopP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else if alTruthy(xaNtHeadAnyP(xaNtHeadCand(alHead(forms)))) {
		return true
	} else {
		return xaNtAnyTopP(alTail(forms))
	}
}

// True when some form of the list, or of a directly nested module body, is headed like a newtype declaration.
func xaNtAnyP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else if alTruthy(xaNtHeadAnyP(xaNtHeadCand(alHead(forms)))) {
		return true
	} else if (alEqual(xaNtHeadCand(alHead(forms)), "module") &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xaNtAnyTopP(alTail(alTail(alHead(forms)))))) {
		return true
	} else {
		return xaNtAnyP(alTail(forms))
	}
}

// Desugars every newtype declaration at top level and in module bodies; returns `forms` itself when none occurs.
// A declaration nested anywhere else raises message 9.
func xaNtDesugarForms(forms any) any {
	_n := xaNtChkNested(xaNtNestedRoots(forms, nil), nil)
	if (xaNtAnyP(forms) == nil) {
		return forms
	} else {
		return xaNtDsList(forms, xaNtImportAliases(forms, nil), nil)
	}
}

// Sub-forms of the declaration positions (top level and module bodies) that may not hold a newtype declaration.
func xaNtNestedRoots(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else if (alEqual(xaNtHeadCand(alHead(forms)), "module") &&
		pairp(alTail(alHead(forms))) &&
		alTruthy(xaAsmProperListP(alHead(forms)))) {
		return xaNtNestedRoots(xaRevPrepend(alTail(alTail(alHead(forms))), alTail(forms)), acc)
	} else if alTruthy(xaNtHeadAnyP(xaNtHeadCand(alHead(forms)))) {
		return xaNtNestedRoots(alTail(forms), acc)
	} else if (pairp(alHead(forms)) && alTruthy(xaAsmProperListP(alHead(forms)))) {
		return xaNtNestedRoots(alTail(forms), xaRevPrepend(alTail(alHead(forms)), acc))
	} else {
		return xaNtNestedRoots(alTail(forms), acc)
	}
}

// Pushes the bodies of `case` clauses (never their literal keys) onto `stk`.
func xaNtCaseBodies(cls any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else if (pairp(alHead(cls)) && alTruthy(xaAsmProperListP(alHead(cls)))) {
		return xaNtCaseBodies(alTail(cls), xaRevPrepend(alTail(alHead(cls)), stk))
	} else {
		return xaNtCaseBodies(alTail(cls), stk)
	}
}

// Downcased head name of a symbol-headed form when its byte length could spell a head the declaration walks test
// (`case`, `quote`, `module`, `newtype`, `quasiquote` or `<alias>/newtype`), else nil, so most forms skip the downcase.
func xaNtHeadCand(f any) any {
	if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
		s := alStr(alHead(f))
		n := alLen(s)
		if (((n >= 4) && (n <= 7)) || alEqual(n, 10) || ((n > 8) && alEqual(alAt(s, (n - 8)), 47))) {
			return stringDowncase(s)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Raises message 9 on a `newtype`-headed form below declaration position (quoted data skipped), walking proper-list
// tails `cur` with a stack of pending tails so a nested list costs one cons instead of one per element.
func xaNtChkNested(cur any, stk any) any {
	if (!pairp(cur)) {
		if (stk == nil) {
			return true
		} else {
			return xaNtChkNested(alHead(stk), alTail(stk))
		}
	} else if (!pairp(alHead(cur))) {
		return xaNtChkNested(alTail(cur), stk)
	} else {
		e := alHead(cur)
		hn := xaNtHeadCand(e)
		stk2 := func() any { if (alTail(cur) == nil) { return stk }; return alCons(alTail(cur), stk) }()
		if alTruthy(xaStrIn(hn, "quote", "quasiquote")) {
			return xaNtChkNested(alTail(cur), stk)
		} else if (alEqual(hn, "case") && pairp(alTail(e)) && alTruthy(xaAsmProperListP(e))) {
			return xaNtChkNested(alCons(nth(1, e), xaNtCaseBodies(alTail(alTail(e)), nil)), stk2)
		} else if (alTruthy(xaNtHeadAnyP(hn)) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
			return xaNtNestedErr()
		} else if alTruthy(xaAsmProperListP(e)) {
			return xaNtChkNested(e, stk2)
		} else {
			return xaNtChkNested(alTail(cur), stk)
		}
	}
}

// Rewrites one scope's form list, recursing into directly nested module bodies.
func xaNtDsList(forms any, als any, acc any) any {
	if (pairp(forms) == nil) {
		return xaRevPrepend(acc, forms)
	} else {
		f := alHead(forms)
		hn := xaNtHeadName(f)
		nf := func() any {
			if alTruthy(xaNtHeadP(hn, als)) {
				return xaNtDesugarForm(f)
			} else if (alEqual(hn, "module") && pairp(alTail(f)) && alTruthy(xaNtAnyTopP(alTail(alTail(f))))) {
				return alCons(alHead(f), alCons(nth(1, f), xaNtDsBody(alTail(alTail(f)), xaNtImportAliases(alTail(alTail(f)), nil), nil)))
			} else {
				return f
			}
		}()
		return xaNtDsList(alTail(forms), als, alCons(nf, acc))
	}
}

// Rewrites one module body's form list (modules do not nest).
func xaNtDsBody(forms any, als any, acc any) any {
	if (pairp(forms) == nil) {
		return xaRevPrepend(acc, forms)
	} else {
		f := alHead(forms)
		return xaNtDsBody(
			alTail(forms),
			als,
			alCons(func() any { if alTruthy(xaNtHeadP(xaNtHeadName(f), als)) { return xaNtDesugarForm(f) }; return f }(), acc),
		)
	}
}

// Old macro `valid-sym-p`: a non-nil symbol that is not a keyword, `!`-name, quote head or reserved prefix.
func xaNtValidSymP(s any) any {
	if ((symbolp(s) == nil) || (s == nil) || alEq(s, true)) {
		return nil
	} else {
		low := stringDowncase(alStr(s))
		n := alLen(low)
		if alEqual(n, 0) {
			return nil
		} else if alTruthy(xaStrIn(low, "nil", "t", "&rest", "quote", "quasiquote", "unquote", "unquote-splicing")) {
			return nil
		} else if alEqual(alAt(low, 0), 58) {
			return nil
		} else if alEqual(alAt(low, 0), 33) {
			return nil
		} else if alTruthy(stringEqAt(low, 0, "__xa_")) {
			return nil
		} else if alTruthy(stringEqAt(low, 0, "__xam_")) {
			return nil
		} else if alTruthy(stringEqAt(low, 0, "xa-std-")) {
			return nil
		} else {
			return true
		}
	}
}

// Old macro `valid-binder-p`: a valid symbol with no module qualifier.
func xaNtValidBinderP(s any) any {
	return alAnd(xaNtValidSymP(s), func() any { return (stringFind(alStr(s), "/", 0) < 0) })
}

// Old macro `valid-type-ident-p`: a binder that is a bar-quoted name or not a builtin type or form name.
func xaNtValidTypeIdentP(s any) any {
	return alAnd(
		xaNtValidBinderP(s),
		func() any {
			return func() any {
				low := stringDowncase(alStr(s))
				return ((stringFind(low, "|", 0) >= 0) ||
					(stringFind(
						"|any|t|nil|_|?|or|tuple|future|i64|int|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|data|type|module|import|",
						alCat("|", alCat(low, "|")),
						0,
					) < 0))
			}()
		},
	)
}

// True when `s` (text after a `!`) reads back as a number literal rather than a symbol.
func xaNtNumericTextP(s any) any {
	n := alLen(s)
	if alEqual(n, 0) {
		return nil
	} else if ((alAt(s, 0) >= 48) && (alAt(s, 0) <= 57)) {
		return true
	} else if ((n > 1) &&
		(alEqual(alAt(s, 0), 43) || alEqual(alAt(s, 0), 45) || alEqual(alAt(s, 0), 46)) &&
		(alAt(s, 1) >= 48) &&
		(alAt(s, 1) <= 57)) {
		return true
	} else {
		return nil
	}
}

// Old macro `valid-type-sym-p`: base symbols including qualified types and `!`-prefixed linear types, never `_`.
func xaNtValidTypeSymP(s any) any {
	return alAnd(
		symbolp(s),
		func() any {
			return alAnd(
				(!(s == nil)),
				func() any {
					return func() any {
						low := stringDowncase(alStr(s))
						n := alLen(low)
						return alAnd(
							(n > 0),
							func() any {
								return alAnd(
									(!(alEqual(low, "_"))),
									func() any {
										return alAnd(
											(!(alEqual(alAt(low, 0), 47))),
											func() any {
												return alAnd(
													(!(alEqual(alAt(low, (n - 1)), 47))),
													func() any {
														return func() any {
															if alEqual(alAt(low, 0), 33) {
																base := alSub(low, 1, n)
																return alAnd(
																	(n > 1),
																	func() any {
																		return alAnd(
																			(!(alEqual(base, "_"))),
																			func() any {
																				return alAnd(
																					(!(alEqual(alAt(base, 0), 47))),
																					func() any {
																						return alAnd((xaNtNumericTextP(base) == nil), func() any { return xaNtValidSymP(alSym(base)) })
																					},
																				)
																			},
																		)
																	},
																)
															} else {
																return xaNtValidSymP(s)
															}
														}()
													},
												)
											},
										)
									},
								)
							},
						)
					}()
				},
			)
		},
	)
}

// Validates header parameters: type identifiers or `!e` effect parameters, unique case-insensitively.
func xaNtChkTparams(ps any, seen any) any {
	if (ps == nil) {
		return true
	} else {
		tp := alHead(ps)
		en := xaEffTokenName(tp)
		low := func() any {
			if stringp(en) {
				return alCat("!", en)
			} else if alTruthy(xaNtValidTypeIdentP(tp)) {
				return stringDowncase(alStr(tp))
			} else {
				return xaNtErr(alCat("invalid type parameter ", formatSexp(tp)))
			}
		}()
		if alTruthy(member(low, seen)) {
			return xaNtErr(alCat("duplicate type parameter ", formatSexp(tp)))
		} else {
			return xaNtChkTparams(alTail(ps), alCons(low, seen))
		}
	}
}

// Validates a header as a type identifier or `(Name tp ...)` with at least one unique parameter.
func xaNtChkHdr(hdr any) any {
	if symbolp(hdr) {
		if alTruthy(xaNtValidTypeIdentP(hdr)) {
			return true
		} else {
			return xaNtErr(alCat("invalid type name ", formatSexp(hdr)))
		}
	} else if (pairp(hdr) && alTruthy(xaAsmProperListP(hdr)) && alTruthy(xaNtValidTypeIdentP(alHead(hdr)))) {
		if pairp(alTail(hdr)) {
			return xaNtChkTparams(alTail(hdr), []any{stringDowncase(alStr(alHead(hdr)))})
		} else {
			return xaNtErr(alCat("generic type header expects at least 1 type parameter ", formatSexp(hdr)))
		}
	} else {
		return xaNtErr(alCat("invalid type header ", formatSexp(hdr)))
	}
}

// Validates a base type with the old macro's rule: a valid type symbol or a proper application of one.
func xaNtChkBase(base any) any {
	if (alTruthy(xaNtValidTypeSymP(base)) ||
		(pairp(base) &&
			alTruthy(xaAsmProperListP(base)) &&
			alTruthy(xaNtValidTypeSymP(alHead(base))) &&
			pairp(alTail(base)))) {
		return true
	} else {
		return xaNtErr(alCat("invalid base type ", formatSexp(base)))
	}
}

// The field name: `val` by default, else one binder other than `p` and `_`.
func xaNtChkField(rest any) any {
	if (rest == nil) {
		return alSym("val")
	} else if (pairp(rest) && (alTail(rest) == nil)) {
		f := alHead(rest)
		if (alTruthy(xaNtValidBinderP(f)) &&
			(!(alEqual(alStr(f), "_"))) &&
			(!(alEqual(stringDowncase(alStr(f)), "p")))) {
			return f
		} else {
			return xaNtErr(alCat("invalid field name ", formatSexp(f)))
		}
	} else {
		return xaNtErr("expected (newtype Name BaseType [field-name])")
	}
}

// Length slot expression of a vector type application (`(vec T N)`, `(vector T N)` or a packed `(f64-vec N)`), else nil.
func xaNtLenSlot(t0 any) any {
	hn0 := xaNtHeadName(t0)
	hn := func() any { if (stringp(hn0) && (alLen(hn0) > 1) && alEqual(alAt(hn0, 0), 33)) { return alSub(hn0, 1, alLen(hn0)) }; return hn0 }()
	if (hn == nil) {
		return nil
	} else if (alTruthy(xaStrIn(hn, "vec", "vector")) && alEqual(xaListLen(t0), 3)) {
		return nth(2, t0)
	} else if (alTruthy(xaStrIn(hn, "f64-vec", "i64-vec", "f32-vec", "i32-vec", "u8-vec")) &&
		alEqual(xaListLen(t0), 2)) {
		return nth(1, t0)
	} else {
		return nil
	}
}

// Explicit-stack walk rejecting any symbol inside a vector length expression that names a header parameter (message 17).
func xaNtChkLenExpr(stk any, tps any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		if (symbolp(e) && (!(e == nil)) && alTruthy(member(stringDowncase(alStr(e)), tps))) {
			return xaNtErr(alCat("length parameter ", alCat(formatSexp(e), " is not supported in a newtype header")))
		} else if pairp(e) {
			return xaNtChkLenExpr(alCons(alHead(e), alCons(alTail(e), alTail(stk))), tps)
		} else {
			return xaNtChkLenExpr(alTail(stk), tps)
		}
	}
}

// Explicit-stack walk rejecting a header parameter used as a vector length anywhere in the base (message 17).
func xaNtChkNoLenParam(stk any, tps any) any {
	if (stk == nil) {
		return true
	} else {
		t0 := alHead(stk)
		ls := xaNtLenSlot(t0)
		_l := func() any { if (ls == nil) { return true }; return xaNtChkLenExpr([]any{ls}, tps) }()
		if (pairp(t0) && alTruthy(xaAsmProperListP(t0))) {
			return xaNtChkNoLenParam(xaRevPrepend(t0, alTail(stk)), tps)
		} else {
			return xaNtChkNoLenParam(alTail(stk), tps)
		}
	}
}

// Lowercased names of a header's plain type parameters.
func xaNtHdrTparams(hdr any, acc any) any {
	if (pairp(hdr) == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(hdr)) && (xaEffTokenName(alHead(hdr)) == nil)) {
		return xaNtHdrTparams(alTail(hdr), alCons(stringDowncase(alStr(alHead(hdr))), acc))
	} else {
		return xaNtHdrTparams(alTail(hdr), acc)
	}
}

// Validates one declaration and returns its carrier `(struct Hdr (field (__xa_ntbase Base)))`.
func xaNtDesugarForm(f any) any {
	if (alAnd(xaAsmProperListP(f), func() any { return (pairp(alTail(f)) && pairp(alTail(alTail(f)))) }) == nil) {
		return xaNtErr("expected (newtype Name BaseType [field-name])")
	} else {
		hdr := nth(1, f)
		base := nth(2, f)
		_h := xaNtChkHdr(hdr)
		_b := xaNtChkBase(base)
		field := xaNtChkField(alTail(alTail(alTail(f))))
		_l := func() any { if pairp(hdr) { return xaNtChkNoLenParam([]any{base}, xaNtHdrTparams(alTail(hdr), nil)) }; return true }()
		return []any{alSym("struct"), hdr, []any{field, []any{alSym("__xa_ntbase"), base}}}
	}
}

// Declaration arguments the internal-symbol checks read: a carrier's marker is removed, since a carrier is exactly
// the desugared `newtype` it came from (writing it by hand declares the same newtype).
func xaNtDeclArgs(hn any, args any) any {
	if (alTruthy(xaStrIn(hn, "struct", "defstruct")) &&
		alTruthy(xaNtCarrierP(alCons(alSym("struct"), args)))) {
		sp := nth(1, args)
		return []any{alHead(args), alCons(alHead(sp), alCons(nth(1, nth(1, sp)), alTail(alTail(sp))))}
	} else {
		return args
	}
}

// A unit's `(forms . privmap)` for the XAO compile paths (`.xme` privacy restored first), newtypes desugared.
func xaNtUnit(forms0 any, xmeP any) any {
	u := func() any { if alTruthy(xmeP) { return xaModXaoPrivmeta(forms0) }; return alCons(forms0, nil) }()
	return alCons(xaNtDesugarForms(alHead(u)), alTail(u))
}

// Raises message 9 for a newtype declaration reached in expression position.
func xaNtNestedErr() any {
	return xaNtErr("a newtype declaration is only allowed at top level or directly inside a module")
}

// True when a field type is the carrier marker `(__xa_ntbase Base)`.
func xaNtMarkerP(t0 any) any {
	return (pairp(t0) &&
		symbolp(alHead(t0)) &&
		alEqual(alStr(alHead(t0)), "__xa_ntbase") &&
		pairp(alTail(t0)) &&
		(alTail(alTail(t0)) == nil))
}

// A field type with the carrier marker removed (`(__xa_ntbase B)` -> `B`).
func xaNtStripMarker(t0 any) any {
	if alTruthy(xaNtMarkerP(t0)) {
		return nth(1, t0)
	} else {
		return t0
	}
}

// The single field spec of a carrier struct form, or nil when the form is not a newtype carrier.
func xaNtCarrierSpec(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alTruthy(xaStrIn(alStr(alHead(f)), "struct", "defstruct")) &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f))) &&
		(alTail(alTail(alTail(f))) == nil)) {
		sp := nth(2, f)
		if (pairp(sp) && symbolp(alHead(sp)) && pairp(alTail(sp)) && alTruthy(xaNtMarkerP(nth(1, sp)))) {
			return sp
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when a top-level form is a newtype carrier struct.
func xaNtCarrierP(f any) any {
	return (!(xaNtCarrierSpec(f) == nil))
}

// Validates a carrier's base and field name like the declaration it stands for (its header may be
// module-qualified by now); returns it.
func xaNtChkCarrier(f any) any {
	sp := xaNtCarrierSpec(f)
	_b := xaNtChkBase(nth(1, nth(1, sp)))
	_f := xaNtChkField([]any{alHead(sp)})
	return f
}

// The canonical seven-element record `(__xa_newtype_meta name ntparams tparams base field preds)` of a carrier.
func xaNtMeta(f any) any {
	hdr := nth(1, f)
	sp := xaNtCarrierSpec(f)
	nstr := stringDowncase(alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()))
	tps := func() any { if pairp(hdr) { return xaNtMetaTparams(alTail(hdr), nil) }; return nil }()
	pred := func() any { if pairp(alTail(alTail(sp))) { return []any{nth(2, sp)} }; return nil }()
	return []any{
		alSym("__xa_newtype_meta"),
		nstr,
		xaListLen(tps),
		tps,
		nth(1, nth(1, sp)),
		stringDowncase(alStr(alHead(sp))),
		pred,
	}
}

// Lowercased parameter names of a header, effect parameters spelled with their `!`.
func xaNtMetaTparams(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		en := xaEffTokenName(alHead(ps))
		return xaNtMetaTparams(
			alTail(ps),
			alCons(func() any { if stringp(en) { return alCat("!", en) }; return stringDowncase(alStr(alHead(ps))) }(), acc),
		)
	}
}

// True when a form is a well-shaped seven-element newtype record.
func xaNtMetaFormP(f any) any {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "__xa_newtype_meta") &&
		alEqual(xaListLen(f), 7) &&
		stringp(nth(1, f)) &&
		numberp(nth(2, f)))
}

// Records every carrier and imported newtype record of `forms` under ` ?ntmeta:<n>` (the record tail).
func xaNtCollectMetas(forms any, tbl any) any {
	if (pairp(forms) == nil) {
		return tbl
	} else {
		f := alHead(forms)
		m := func() any {
			if alTruthy(xaNtCarrierP(f)) {
				return xaNtMeta(xaNtChkCarrier(f))
			} else if alTruthy(xaNtMetaFormP(f)) {
				return f
			} else {
				return nil
			}
		}()
		return xaNtCollectMetas(
			alTail(forms),
			func() any { if (m == nil) { return tbl }; return xaSbPut(alCat(" ?ntmeta:", nth(1, m)), alTail(m), tbl) }(),
		)
	}
}

// Newtype name an erased-base walk steps into from type `t0`, or nil when `t0` names no newtype.
func xaNtStepName(t0 any, tbl any) any {
	s := func() any {
		if (symbolp(t0) && (!(t0 == nil))) {
			return stringDowncase(alStr(t0))
		} else if (pairp(t0) && symbolp(alHead(t0)) && (!(alHead(t0) == nil))) {
			return stringDowncase(alStr(alHead(t0)))
		} else {
			return nil
		}
	}()
	if (stringp(s) && (!(xaSbGetVal(alCat(" ?ntmeta:", s), tbl) == nil))) {
		return s
	} else {
		return nil
	}
}

// True when raw type `t0` mentions one of the header parameter names `tps`.
func xaNtMentionsP(stk any, tps any) any {
	if (stk == nil) {
		return nil
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(member(stringDowncase(alStr(alHead(stk))), tps))) {
		return true
	} else if (pairp(alHead(stk)) && alTruthy(xaAsmProperListP(alHead(stk)))) {
		return xaNtMentionsP(xaRevPrepend(alHead(stk), alTail(stk)), tps)
	} else {
		return xaNtMentionsP(alTail(stk), tps)
	}
}

// Plain (non-effect) parameter names of a newtype record.
func xaNtPlainTps(tps any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else if (stringp(alHead(tps)) && (alLen(alHead(tps)) > 0) && alEqual(alAt(alHead(tps), 0), 33)) {
		return xaNtPlainTps(alTail(tps), acc)
	} else {
		return xaNtPlainTps(alTail(tps), alCons(alHead(tps), acc))
	}
}

// Formats a cycle path `a -> b -> ... -> a` for message 16.
func xaNtFmtPath(path any, acc any) any {
	if (path == nil) {
		return acc
	} else {
		return xaNtFmtPath(
			alTail(path),
			func() any { if alEqual(acc, "") { return alHead(path) }; return alCat(alHead(path), alCat(" -> ", acc)) }(),
		)
	}
}

// Follows a newtype chain from `n` to its erased raw base, rejecting cycles; a base naming a parameter is `any`.
func xaNtResolveChain(n any, tbl any, seen any) any {
	if alTruthy(member(n, seen)) {
		return xaNtErr(alCat("cyclic newtype definition ", xaNtFmtPath(alCons(n, seen), "")))
	} else {
		m := xaSbGetVal(alCat(" ?ntmeta:", n), tbl)
		tps := nth(2, m)
		base := nth(3, m)
		nx := xaNtStepName(base, tbl)
		if (!(nx == nil)) {
			return xaNtResolveChainNext(nx, base, tps, tbl, alCons(n, seen))
		} else if alTruthy(xaNtAffineRawP(base)) {
			return base
		} else if ((!(tps == nil)) && alTruthy(xaNtMentionsP([]any{base}, xaNtPlainTps(tps, nil)))) {
			return alSym("any")
		} else {
			return base
		}
	}
}

// Chain step of `xa-nt-resolve-chain`: the next newtype's erased base (cycles detected first); a step through a
// parameter-mentioning application of a non-affine newtype erases to `any`.
func xaNtResolveChainNext(nx any, base any, tps any, tbl any, seen any) any {
	r := xaNtResolveChain(nx, tbl, seen)
	if (alTruthy(xaNtAffineRawP(r)) ||
		(tps == nil) ||
		(xaNtMentionsP([]any{base}, xaNtPlainTps(tps, nil)) == nil)) {
		return r
	} else {
		return alSym("any")
	}
}

// Representation class of an erased raw base: `"f"` for `f64`, `"i"` for `i64`, else `"o"`.
func xaNtCodeRk(raw any) any {
	s := func() any { if (symbolp(raw) && (!(raw == nil))) { return stringDowncase(alStr(raw)) }; return "" }()
	if alTruthy(xaStrIn(s, "f64", "float")) {
		return "f"
	} else if alTruthy(xaStrIn(s, "i64", "fixnum")) {
		return "i"
	} else {
		return "o"
	}
}

// True when an erased raw base is an FBIP unique form (`!vec`, `(!vec i64)`), making the newtype affine.
func xaNtAffineRawP(raw any) any {
	h := func() any {
		if symbolp(raw) {
			return raw
		} else if pairp(raw) {
			return alHead(raw)
		} else {
			return nil
		}
	}()
	return (symbolp(h) && (!(h == nil)) && (alLen(alStr(h)) > 1) && alEqual(alAt(alStr(h), 0), 33))
}

// Seeds ` ?ntrep:<n>` = `(raw rk affine-p)` for every newtype name in `names`.
func xaNtSeedReps(names any, tbl any) any {
	if (names == nil) {
		return tbl
	} else {
		raw := xaNtResolveChain(alHead(names), tbl, nil)
		return xaNtSeedReps(
			alTail(names),
			xaSbPut(alCat(" ?ntrep:", alHead(names)), []any{raw, xaNtCodeRk(raw), xaNtAffineRawP(raw)}, tbl),
		)
	}
}

// Newtype names declared or imported by `forms`.
func xaNtNames(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		return xaNtNames(
			alTail(forms),
			func() any {
				if alTruthy(xaNtCarrierP(f)) {
					return alCons(nth(1, xaNtMeta(f)), acc)
				} else if alTruthy(xaNtMetaFormP(f)) {
					return alCons(nth(1, f), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Collects every local carrier and imported record of `forms` into the newtype tables of `tbl` (fast no-op).
func xaNtCollectBases(forms any, tbl any) any {
	names := xaNtNames(forms, nil)
	if (names == nil) {
		return tbl
	} else {
		t1 := xaSbPut(" ?nt", true, xaNtCollectMetas(forms, tbl))
		return xaNtSeedReps(names, t1)
	}
}

// Header, newtype and body collection in one call, the shared entry of the macro and interface front ends.
func xaNtCollectAll(forms any, stbl any, alltp any) any {
	return xaNtCollectBodies(forms, xaNtCollectBases(forms, xaMacCollectHdrs(forms, stbl, alltp)))
}

// Struct and ADT body collection over forms whose `!N` / `&N` / affine field types are rewritten first, so a field
// type naming an affine newtype normalizes like its wrapper (and `!UserId` raises message 14).
func xaNtCollectBodies(forms any, tbl any) any {
	return xaMacCollectBodies(xaNtRwForms(forms, tbl), tbl)
}

// Unwraps a module-flattened `(__xa_mod_top owner form)` to its form.
func xaNtUnwrapTop(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "__xa_mod_top") &&
		pairp(alTail(f)) &&
		pairp(alTail(alTail(f)))) {
		return nth(2, f)
	} else {
		return f
	}
}

// Newtype record forms of an expanded form list (module wrappers unwrapped).
func xaNtMetaForms(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := xaNtUnwrapTop(alHead(forms))
		return xaNtMetaForms(
			alTail(forms),
			func() any { if alTruthy(xaNtMetaFormP(f)) { return alCons(f, acc) }; return acc }(),
		)
	}
}

// Registers each record's one-field struct view under ` ?typmeta:<n>` (variance, kinds, effect parameters).
func xaNtSeedTypmeta(ms any, st any) any {
	if (ms == nil) {
		return st
	} else {
		m := alHead(ms)
		ntp := nth(2, m)
		tps := nth(3, m)
		st1 := xaSbPut(alCat(" ?typmeta:", nth(1, m)), []any{ntp, tps, []any{nth(4, m)}, nil}, st)
		st2 := func() any { if ((ntp > 0) || (!(nth(6, m) == nil))) { return xaSbPut(" ?has_gen", true, st1) }; return st1 }()
		oldall := xaSbGetVal(" ?all_tparams", st2)
		st3 := func() any { if (tps == nil) { return st2 }; return xaSbPut(" ?all_tparams", xaStrListToAvl(xaNtPlainTps(tps, nil), oldall), st2) }()
		return xaNtSeedTypmeta(alTail(ms), st3)
	}
}

// Scan pre-pass seeding of stypes from the expanded forms' newtype records (fast no-op without a record or an imported
// newtype). A definition sharing its name with a generated helper of a local or imported newtype is rejected first,
// and the imported names stay in ` ?nt_names`, so erasure rewrites their helper calls in a unit with local newtypes too.
func xaNtScanSeed(forms any, mod any) any {
	ms := xaNtMetaForms(forms, nil)
	tt := xaCmodTyptbl(mod)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	imp := xaNtImportedNames(st, ms)
	if ((ms == nil) && (imp == nil)) {
		return mod
	} else if (ms == nil) {
		_hr := xaNtChkHelperRedefs(forms, st, nil, nil, xaNtHelperSeed(imp, st, nil), nil, nil)
		return mod
	} else {
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		st1 := xaNtCollectBases(ms, st)
		_hr := xaNtChkHelperRedefs(forms, st1, nil, nil, xaNtHelperSeed(imp, st1, nil), nil, nil)
		st2 := xaSbPut(" ?nt_names", xaAppendFast(xaNtNames(ms, nil), imp), xaNtSeedTypmeta(ms, st1))
		return xaCmodSetTyptbl(mod, []any{ft, st2})
	}
}

// Newtype names stypes `st` already records (the sibling and imported newtypes the interface pass of a separately
// compiled unit seeds) that no record of `ms` declares again, so a re-scan never reserves a local newtype's own helpers.
func xaNtImportedNames(st any, ms any) any {
	ns := func() any { if (st == nil) { return nil }; return xaSbGetVal(" ?nt_names", st) }()
	if (pairp(ns) == nil) {
		return nil
	} else {
		return xaNtDropNames(ns, xaNtNames(ms, nil), nil)
	}
}

// Names of `ns` that are not members of `local`, in order.
func xaNtDropNames(ns any, local any, acc any) any {
	if (pairp(ns) == nil) {
		return reverse(acc)
	} else if alTruthy(member(alHead(ns), local)) {
		return xaNtDropNames(alTail(ns), local, acc)
	} else {
		return xaNtDropNames(alTail(ns), local, alCons(alHead(ns), acc))
	}
}

// Helper map `name -> newtype` of the imported newtypes `ns`: their helpers are as reserved in the unit as local ones.
func xaNtHelperSeed(ns any, st any, hm any) any {
	if (ns == nil) {
		return hm
	} else {
		return xaNtHelperSeed(
			alTail(ns),
			st,
			xaAirLSccStoreEff(xaNtHelperNames(alHead(ns), st), alHead(ns), hm),
		)
	}
}

// Generated helper names of newtype `n` in emission order: `make-<n>`, `<n>-p` (not for an affine newtype),
// `<n>-<field>` and `<n>-with-<field>`, the names `xa-nt-expand-decl` defines and `xa-nte-add-helpers` erases.
func xaNtHelperNames(n any, st any) any {
	m := xaSbGetVal(alCat(" ?ntmeta:", n), st)
	rep := xaNtRep(n, st)
	fld := nth(4, m)
	mp := xaSplitModPrefix(n)
	tl := []any{alCat(n, alCat("-", fld)), alCat(n, alCat("-with-", fld))}
	mk := alCat(alHead(mp), alCat("make-", alTail(mp)))
	if (pairp(rep) && alTruthy(nth(2, rep))) {
		return alCons(mk, tl)
	} else {
		return alCons(mk, alCons(alCat(n, "-p"), tl))
	}
}

// Lowercased name of an expanded top-level `defun` / `defun-local` (module wrapper removed), or nil.
func xaNtDefunName(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		alTruthy(xaStrIn(alStr(alHead(f)), "defun", "defun-local")) &&
		pairp(alTail(f))) {
		h := xaDefHdrName(nth(1, f))
		if (symbolp(h) && (!(h == nil))) {
			return stringDowncase(alStr(h))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Rejects a unit in which a generated newtype helper shares its name with any other definition (a user `def`, or a
// struct, ADT or other newtype helper): the checkers would type its calls with that definition while erasure rewrites
// them to the helper's guard identity. The helpers of a local record directly follow it (`pend`: the names still
// expected, of newtype `own`); `hm` maps each generated name to its newtype (seeded with the imported newtypes') and
// `defs` lists every other name, newest first, so the first clashing definition in source order is the one reported
// (as `alien-eval` reports it). The embedded stdlib block (`instd`) is skipped: a helper may shadow a stdlib name.
func xaNtChkHelperRedefs(forms any, st any, pend any, own any, hm any, defs any, instd any) any {
	if (pairp(forms) == nil) {
		if (hm == nil) {
			return true
		} else {
			return xaNtChkHelperHits(reverse(defs), hm)
		}
	} else {
		f := xaNtUnwrapTop(alHead(forms))
		dn := func() any { if alTruthy(instd) { return nil }; return xaNtDefunName(f) }()
		if (pairp(f) && alEqual(alHead(f), alSym("__xa_std_begin"))) {
			return xaNtChkHelperRedefs(alTail(forms), st, nil, nil, hm, defs, true)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_std_end"))) {
			return xaNtChkHelperRedefs(alTail(forms), st, nil, nil, hm, defs, nil)
		} else if alTruthy(instd) {
			return xaNtChkHelperRedefs(alTail(forms), st, nil, nil, hm, defs, true)
		} else if alTruthy(xaNtMetaFormP(f)) {
			return xaNtChkHelperRedefs(alTail(forms), st, xaNtHelperNames(nth(1, f), st), nth(1, f), hm, defs, nil)
		} else if (stringp(dn) && pairp(pend) && alEqual(dn, alHead(pend))) {
			if alTruthy(xaSbHasP(dn, hm)) {
				return xaNtHelperClash(dn, own)
			} else {
				return xaNtChkHelperRedefs(alTail(forms), st, alTail(pend), own, xaSbPut(dn, own, hm), defs, nil)
			}
		} else if stringp(dn) {
			return xaNtChkHelperRedefs(alTail(forms), st, nil, nil, hm, alCons(dn, defs), nil)
		} else {
			return xaNtChkHelperRedefs(alTail(forms), st, nil, nil, hm, defs, nil)
		}
	}
}

// Final step of `xa-nt-chk-helper-redefs`: the first name of `ds` (source order) that is a generated helper raises.
func xaNtChkHelperHits(ds any, hm any) any {
	if (ds == nil) {
		return true
	} else if alTruthy(xaSbHasP(alHead(ds), hm)) {
		return xaNtHelperClash(alHead(ds), xaSbGetVal(alHead(ds), hm))
	} else {
		return xaNtChkHelperHits(alTail(ds), hm)
	}
}

// Raises the helper collision diagnostic for generated name `h` of newtype `n`.
func xaNtHelperClash(h any, n any) any {
	return xaNtErr(alCat("helper ", alCat(h, alCat(" of newtype ", alCat(n, alCat(" collides with another definition of ", alCat(h, " in this unit")))))))
}

// Number of generated helper defuns following a newtype record (three for an affine newtype, which has no `-p`).
func xaNtGenfnCount(f any, mod any) any {
	tt := xaCmodTyptbl(mod)
	rep := xaNtRep(nth(1, f), func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }())
	if (pairp(rep) && alTruthy(nth(2, rep))) {
		return 3
	} else {
		return 4
	}
}

// ` ?ntrep:<n>` record of a newtype name, or nil.
func xaNtRep(n any, tbl any) any {
	if ((tbl == nil) || (stringp(n) == nil)) {
		return nil
	} else {
		return xaSbGetVal(alCat(" ?ntrep:", n), tbl)
	}
}

// Representation test of the erased base on variable `v`: the AIR entry guard for primitives, the declared
// predicate for a struct or ADT base, `t` when the base erases to `any`.
func xaNtRepTest(v any, raw any, tbl any) any {
	code := xaNormTypeIn(raw, nil, nil, nil, nil)
	pg := func() any {
		if (alEqual(code, 1) || alEqual(code, "i64")) {
			return []any{alSym("__xa_b_fixnump"), v}
		} else if stringp(code) {
			return xaAirLCmodPrimGuardExpr(v, code)
		} else {
			return nil
		}
	}()
	if (!(pg == nil)) {
		return pg
	} else if (stringp(code) && alTruthy(xaTypIsStructP(code))) {
		return []any{alSym(alCat(alSub(code, 7, alLen(code)), "-p")), v}
	} else {
		return true
	}
}

// Raw struct slot read `(refop __xa_sv idx)`, wrapped back into the nominal type when field spec `sp` of a raw
// struct names a newtype, so accessors, updaters and `match` projections agree with the nominal field type.
func xaNtRawRead(refop any, idx any, sp any, stbl any) any {
	rd := []any{refop, alSym("__xa_sv"), idx}
	ft := func() any { if (pairp(sp) && pairp(alTail(sp))) { return nth(1, sp) }; return nil }()
	if (symbolp(refop) &&
		alTruthy(xaStrIn(alStr(refop), "__xa_raw_f64_ref", "__xa_raw_i64_ref")) &&
		(!(ft == nil)) &&
		(!(xaNtStepName(ft, stbl) == nil))) {
		return []any{alSym("__xa_ntwrap"), []any{alSym("quote"), ft}, rd}
	} else {
		return rd
	}
}

// Generic header parameters as `(Name a ...)` symbols for helper headers, or nil for a plain header.
func xaNtTpsyms(hdr any) any {
	if pairp(hdr) {
		return alTail(hdr)
	} else {
		return nil
	}
}

// Constructor `make-<n>`: wraps its (possibly refined) parameter into the nominal type with a cast.
func xaNtMkFn(nstr any, hdr any, sp any) any {
	mp := xaSplitModPrefix(nstr)
	mksym := alSym(alCat(alHead(mp), alCat("make-", alTail(mp))))
	par := xaRefMkParam([]any{alHead(sp), nth(1, nth(1, sp)), xaNthSafe(2, sp)})
	return xaMacGenDefun(
		mksym,
		xaNtTpsyms(hdr),
		[]any{xaNtStripNil(par)},
		hdr,
		[]any{alSym("__xa_ntwrap"), []any{alSym("quote"), hdr}, alHead(sp)},
	)
}

// Drops a trailing nil predicate slot from a three-element parameter spec.
func xaNtStripNil(par any) any {
	if (pairp(par) && alEqual(xaListLen(par), 3) && (nth(2, par) == nil)) {
		return []any{alHead(par), nth(1, par)}
	} else {
		return par
	}
}

// Accessor `<n>-<field>`: unwraps to the base, ensuring a refinement on `result`.
func xaNtAccFn(nstr any, hdr any, sp any) any {
	fstr := stringDowncase(alStr(alHead(sp)))
	accsym := alSym(alCat(nstr, alCat("-", fstr)))
	base := nth(1, nth(1, sp))
	fsp := func() any { if pairp(alTail(alTail(sp))) { return []any{alHead(sp), base, nth(2, sp)} }; return []any{alHead(sp), base} }()
	return xaMacGenDefunPure(
		accsym,
		xaNtTpsyms(hdr),
		[]any{[]any{alSym("__xa_sv"), hdr}},
		xaRefAccRet(fsp),
		[]any{alSym("__xa_ntunwrap"), []any{alSym("quote"), base}, alSym("__xa_sv")},
	)
}

// Updater `<n>-with-<field>`: rewraps the replacement value, checking its refinement like the constructor.
func xaNtWithFn(nstr any, hdr any, sp any) any {
	fstr := stringDowncase(alStr(alHead(sp)))
	updsym := alSym(alCat(nstr, alCat("-with-", fstr)))
	base := nth(1, nth(1, sp))
	fsp := func() any { if pairp(alTail(alTail(sp))) { return []any{alHead(sp), base, nth(2, sp)} }; return []any{alHead(sp), base} }()
	return xaMacGenDefun(
		updsym,
		xaNtTpsyms(hdr),
		[]any{[]any{alSym("__xa_sv"), hdr}, xaRefUpdParam(fsp, alSym("__xa_snv"))},
		hdr,
		[]any{alSym("__xa_ntwrap"), []any{alSym("quote"), hdr}, alSym("__xa_snv")},
	)
}

// Predicate `<n>-p`: the representation test of the erased base only, never the refinement.
func xaNtPredFn(nstr any, raw any, tbl any) any {
	return []any{
		alSym("defun"),
		alSym(alCat(nstr, "-p")),
		[]any{alSym("v")},
		alSym("->"),
		alSym("bool"),
		xaNtRepTest(alSym("v"), raw, tbl),
	}
}

// Expands one carrier into its record and helpers, consed onto `acc` in expansion order (affine: no `-p`).
func xaNtExpandDecl(form any, stbl any, acc any) any {
	hdr := nth(1, form)
	sp := xaNtCarrierSpec(form)
	meta := xaNtMeta(form)
	nstr := nth(1, meta)
	rep := xaNtRep(nstr, stbl)
	raw := func() any { if (rep == nil) { return alSym("any") }; return alHead(rep) }()
	a1 := alCons(xaNtRwExpr(xaNtMkFn(nstr, hdr, sp), stbl), alCons(meta, acc))
	a2 := func() any { if (pairp(rep) && alTruthy(nth(2, rep))) { return a1 }; return alCons(xaNtPredFn(nstr, raw, stbl), a1) }()
	return alCons(xaNtRwExpr(xaNtWithFn(nstr, hdr, sp), stbl), alCons(xaNtRwExpr(xaNtAccFn(nstr, hdr, sp), stbl), a2))
}

// Nominal code `"nt:<n>:<rk>"` of a declared newtype name, or nil when `s` names none in `tbl`.
func xaNtCode(s any, tbl any) any {
	rep := xaNtRep(s, tbl)
	if (rep == nil) {
		return nil
	} else {
		return alCat("nt:", alCat(s, alCat(":", nth(1, rep))))
	}
}

// Nominal code of a raw type head (symbol or application), or nil.
func xaNtCodeOfRaw(typ any, tbl any) any {
	if (tbl == nil) {
		return nil
	} else if (xaSbHasP(" ?nt", tbl) == nil) {
		return nil
	} else if (symbolp(typ) && (!(typ == nil))) {
		return xaNtCode(stringDowncase(alStr(typ)), tbl)
	} else if (pairp(typ) && symbolp(alHead(typ)) && (!(alHead(typ) == nil))) {
		return xaNtCode(stringDowncase(alStr(alHead(typ))), tbl)
	} else {
		return nil
	}
}

// Code a newtype-headed raw type normalizes to: the nominal code, or the erased base once the module is erased.
func xaNtNormCode(typ any, tbl any) any {
	if alTruthy(xaSbHasP(" ?nt_erased", tbl)) {
		return xaNteNameCode(
			stringDowncase(alStr(func() any { if pairp(typ) { return alHead(typ) }; return typ }())),
			tbl,
		)
	} else {
		return xaNtCodeOfRaw(typ, tbl)
	}
}

// True for a nominal newtype code string.
func xaNtCodeP(c any) any {
	return alAnd(
		stringp(c),
		func() any {
			return alAnd((alLen(c) > 5), func() any { return stringEqAt(c, 0, "nt:") })
		},
	)
}

// Newtype name inside a nominal code.
func xaNtCodeName(c any) any {
	e := (alLen(c) - 2)
	return alSub(c, 3, e)
}

// Representation class letter of a nominal code.
func xaNtCodeCls(c any) any {
	return alSub(c, (alLen(c) - 1), alLen(c))
}

// True for the two internal casts.
func xaNtCastHeadP(hn any) any {
	return (alEqual(hn, "__xa_ntwrap") || alEqual(hn, "__xa_ntunwrap"))
}

// Raw type quoted in a cast's first argument.
func xaNtCastType(args any) any {
	a := alHead(args)
	if (pairp(a) && symbolp(alHead(a)) && alEqual(alStr(alHead(a)), "quote")) {
		return nth(1, a)
	} else {
		return a
	}
}

// Nominal (or base) code a cast evaluates to, normalized through stypes `st` in the scope of the enclosing generated
// helper `fn`: its own header parameters erase to `any` even where a declared nullary type shares one's name.
func xaNtCastCode(args any, st any, fn any) any {
	tps := xaNtFnPlainTps(fn, st)
	return xaNormTypeIn(
		xaNtCastType(args),
		st,
		true,
		func() any { if (tps == nil) { return nil }; return xaStrListToAvl(tps, nil) }(),
		true,
	)
}

// Plain (non-effect) explicit header parameters of function `fn` (` ?gfntp:<fn>`), or nil.
func xaNtFnPlainTps(fn any, st any) any {
	if ((st == nil) || (stringp(fn) == nil)) {
		return nil
	} else {
		return xaNtPlainTps(xaSbGetVal(alCat(" ?gfntp:", fn), st), nil)
	}
}

// Canonical disjointness class of a mono code: `"*"` overlaps every class (a nullable `"opt:..."` code included, as it
// holds `nil` and its base); the generic checker's `"tuple"` is a `vec`, and a singleton symbol keeps its own class,
// which `sym` contains (`xa-nt-cls-overlap-p`).
func xaNtCodeClsOf(c any) any {
	if alEqual(c, 1) {
		return "i"
	} else if (alEqual(c, 0) || (stringp(c) == nil)) {
		return "*"
	} else if alEqual(c, "f64") {
		return "f"
	} else if (alTruthy(xaStrIn(c, "int", "num", "number")) || alTruthy(xaTypIsOptP(c))) {
		return "*"
	} else if alTruthy(xaStrIn(c, "sym", "bool")) {
		return "sym"
	} else if alTruthy(xaStrIn(c, "list", "pair")) {
		return "pair"
	} else if (alTruthy(xaStrIn(c, "vec", "pvec", "tuple")) ||
		alTruthy(xaTypIsStructP(c)) ||
		alTruthy(stringEqAt(c, 0, "tup:")) ||
		alTruthy(stringEqAt(c, 0, "vecn:"))) {
		return "vec"
	} else if alTruthy(xaTypRecCodeP(c)) {
		return "map"
	} else {
		return c
	}
}

// Disjointness class of one mono member, reading a nominal code through its erased base.
func xaNtMemberCls(c any, st any) any {
	if alTruthy(xaNtCodeP(c)) {
		rep := xaNtRep(xaNtCodeName(c), st)
		if (rep == nil) {
			return "*"
		} else {
			return xaNtCodeClsOf(xaNormTypeIn(alHead(rep), nil, nil, nil, nil))
		}
	} else {
		return xaNtCodeClsOf(c)
	}
}

// Members of a mono code (flattening `(or ...)` and `(opt ...)`, adding `"nil"` for nullable forms).
func xaNtMembers(c any) any {
	if (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf")))) {
		return alTail(c)
	} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
		return alCons("nil", xaNtMembersInner(alTail(c)))
	} else if alTruthy(xaTypIsOptP(c)) {
		return []any{"nil", xaTypOptInner(c)}
	} else {
		return []any{c}
	}
}

// Members of the inner code of a nullable descriptor.
func xaNtMembersInner(c any) any {
	if (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf")))) {
		return alTail(c)
	} else {
		return []any{c}
	}
}

// First member of `ms` (other than nominal code `self`) whose class overlaps class `cls`, or nil.
func xaNtOverlap(ms any, self any, cls any, st any) any {
	if (ms == nil) {
		return nil
	} else if alEqual(alHead(ms), self) {
		return xaNtOverlap(alTail(ms), self, cls, st)
	} else if alEqual(alHead(ms), "nil") {
		if alTruthy(xaStrIn(cls, "sym", "pair", "*")) {
			return "nil"
		} else {
			return xaNtOverlap(alTail(ms), self, cls, st)
		}
	} else {
		mc := xaNtMemberCls(alHead(ms), st)
		if alTruthy(xaNtClsOverlapP(mc, cls)) {
			return alHead(ms)
		} else {
			return xaNtOverlap(alTail(ms), self, cls, st)
		}
	}
}

// True when disjointness classes `a` and `b` overlap: equal, either `"*"`, or `sym` beside a singleton symbol.
func xaNtClsOverlapP(a any, b any) any {
	return alOr(
		alEqual(a, "*"),
		func() any {
			return alOr(
				alEqual(b, "*"),
				func() any {
					return alOr(
						alEqual(a, b),
						func() any {
							return alOr(
								alAnd(alEqual(a, "sym"), func() any { return xaSymLitP(b) }),
								func() any {
									return alAnd(alEqual(b, "sym"), func() any { return xaSymLitP(a) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Message 11 check for `(<n>-p e)` given the argument's static code; returns t when admissible. A predicate that is
// `t` (`xa-mty-nt-test-all-p`: a record, tuple, length-indexed vector, `bool`, nullable, union or parametric base)
// tells nothing apart, so it overlaps every class and is admitted only against the newtype itself, like `(: x N)`.
func xaNtChkPredCall(n any, targ any, st any) any {
	self := xaNtCode(n, st)
	cls := func() any { if alTruthy(xaMtyNtTestAllP(xaNteNameCode(n, st))) { return "*" }; return xaNtMemberCls(self, st) }()
	bad := func() any { if alEqual(targ, 0) { return 0 }; return xaNtOverlap(xaNtMembers(targ), self, cls, st) }()
	if (bad == nil) {
		return true
	} else {
		panic(alCat("Type error: ", alCat(n, alCat("-p cannot distinguish ", alCat(n, alCat(" from ", alCat(xaTypName(xaNtDisp(bad)), "; newtypes are erased to their base representation, so test a tagged data type instead")))))))
	}
}

// Displayable code: a nominal code prints as its newtype name.
func xaNtDisp(c any) any {
	if alTruthy(xaNtCodeP(c)) {
		return xaNtCodeName(c)
	} else {
		return c
	}
}

// Newtype name when `hn` is a `<n>-p` predicate of a non-affine newtype in `st`, else nil.
func xaNtPredName(hn any, st any) any {
	if (stringp(hn) &&
		(alLen(hn) > 2) &&
		alTruthy(stringEqAt(hn, (alLen(hn) - 2), "-p")) &&
		alTruthy(xaSbHasP(" ?nt", st))) {
		n := alSub(hn, 0, (alLen(hn) - 2))
		rep := xaNtRep(n, st)
		if (pairp(rep) && (nth(2, rep) == nil)) {
			return n
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Message 12: a newtype predicate used as a first-class value.
func xaNtChkPredValue(hn any, st any) any {
	n := xaNtPredName(hn, st)
	if (n == nil) {
		return true
	} else {
		panic(alCat("Type error: newtype predicate ", alCat(hn, " cannot be used as a value; its answer depends on the static type of its argument")))
	}
}

// True when a mono code mentions a nominal newtype code anywhere.
func xaNtCodeHasNtP(c any) any {
	if alTruthy(xaNtCodeP(c)) {
		return true
	} else if alTruthy(xaTypIsOptP(c)) {
		return xaNtCodeHasNtP(xaTypOptInner(c))
	} else if pairp(c) {
		return xaNtListHasNtP(alTail(c))
	} else {
		return nil
	}
}

// List form of `xa-nt-code-has-nt-p`.
func xaNtListHasNtP(xs any) any {
	if (pairp(xs) == nil) {
		return xaNtCodeHasNtP(xs)
	} else if alTruthy(xaNtCodeHasNtP(alHead(xs))) {
		return true
	} else {
		return xaNtListHasNtP(alTail(xs))
	}
}

// True when every member code is a known identity (no `any`, unknown or error member).
func xaNtAllKnownP(ms any) any {
	if (ms == nil) {
		return true
	} else if (alEqual(alHead(ms), "nil") || alTruthy(xaNtKnownP(alHead(ms)))) {
		return xaNtAllKnownP(alTail(ms))
	} else {
		return nil
	}
}

// True when member code `a` matches any code in `m2` (treating `sym` and singleton `"sym:<name>"` as overlapping).
func xaNtMemberInP(a any, m2 any) any {
	if (m2 == nil) {
		return nil
	} else if (alEqual(a, alHead(m2)) || alTruthy(xaSymMonoCompatP(a, alHead(m2)))) {
		return true
	} else {
		return xaNtMemberInP(a, alTail(m2))
	}
}

// True when the member lists share a member.
func xaNtCommonP(m1 any, m2 any) any {
	if (m1 == nil) {
		return nil
	} else if alTruthy(xaNtMemberInP(alHead(m1), m2)) {
		return true
	} else {
		return xaNtCommonP(alTail(m1), m2)
	}
}

// Display name of a mono code for messages 13 and 19: nominal codes print as their newtype name.
func xaNtCodeDisp(c any) any {
	n := xaNtIdent(c)
	if ((!(n == nil)) && alEqual(n, c)) {
		return xaNtCodeName(n)
	} else if (pairp(c) && (alEq(alHead(c), alSym("or")) || alEq(alHead(c), alSym("or-inf")))) {
		return alCat("(or", alCat(xaNtDispList(alTail(c), ""), ")"))
	} else {
		return xaTypName(xaNtDisp(c))
	}
}

// Space-prefixed display names of member codes.
func xaNtDispList(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xaNtDispList(alTail(ms), alCat(acc, alCat(" ", xaNtCodeDisp(alHead(ms)))))
	}
}

// The one nominal identity of a mono code (a bare `nt:` code or its nullable form), else nil.
func xaNtIdent(c any) any {
	if alTruthy(xaNtCodeP(c)) {
		return c
	} else if (alTruthy(xaTypIsOptP(c)) && alTruthy(xaNtCodeP(xaTypOptInner(c)))) {
		return xaTypOptInner(c)
	} else if (pairp(c) && alEq(alHead(c), alSym("opt"))) {
		return xaNtIdent(alTail(c))
	} else {
		return nil
	}
}

// True when `c` is a known nominal identity (a newtype, struct, ADT or concrete base) other than `any`.
func xaNtKnownP(c any) any {
	return ((!(alEqual(c, 0))) &&
		(stringp(c) || alEqual(c, 1)) &&
		(!(alTruthy(xaStrIn(c, "nil", "__err__")))))
}

// Message 13 for an equality builtin between two fully known static types with a newtype among them and no
// member in common (two different identities, `(or UserId str)` against `OrderId`, a newtype against its base).
func xaNtChkEqCall(op any, t1 any, t2 any) any {
	m1 := xaNtMembers(t1)
	m2 := xaNtMembers(t2)
	if ((alTruthy(xaNtListHasNtP(m1)) || alTruthy(xaNtListHasNtP(m2))) &&
		alTruthy(xaNtAllKnownP(m1)) &&
		alTruthy(xaNtAllKnownP(m2)) &&
		(xaNtCommonP(m1, m2) == nil)) {
		return xaNtEqErr(op, xaNtCodeDisp(t1), xaNtCodeDisp(t2))
	} else {
		return true
	}
}

// Raises message 13 with display names `d1` and `d2`.
func xaNtEqErr(op any, d1 any, d2 any) any {
	panic(alCat("Type error: ", alCat(op, alCat(" compares ", alCat(d1, alCat(" with ", alCat(d2, "; newtypes are erased to their base representation, so unwrap both sides or compare values of one type")))))))
}

// Message 13 for `case` literal keys compared against a newtype scrutinee; returns `v` (the exhaustiveness result
// the caller threads through) when admissible. A nullable `(? N)` scrutinee may still match `nil`.
func xaNtChkCaseMono(scrut any, cls any, env any, state any, v any) any {
	st := nth(2, state)
	if ((st == nil) || (xaSbHasP(" ?nt", st) == nil)) {
		return v
	} else {
		ts := xaTypInferVal(scrut, env, state)
		n := xaNtIdent(ts)
		optP := ((!(n == nil)) && (!(alEqual(n, ts))))
		lit := func() any { if (n == nil) { return nil }; return xaNtCaseLit(cls, optP) }()
		if (lit == nil) {
			return v
		} else {
			return xaNtEqErr("case", xaNtCodeName(n), lit)
		}
	}
}

// Type name of the first disallowed literal key among `case` clauses, else nil.
func xaNtCaseLit(cls any, optP any) any {
	if (pairp(cls) == nil) {
		return nil
	} else if (pairp(alHead(cls)) == nil) {
		return xaNtCaseLit(alTail(cls), optP)
	} else {
		k := xaNtLitKind(alHead(alHead(cls)), optP)
		if (k == nil) {
			return xaNtCaseLit(alTail(cls), optP)
		} else {
			return k
		}
	}
}

// Type name of one key inside a `case` key list `(k1 k2 ...)`: `t` is the literal boolean `t`, not a catch-all.
func xaNtLitKindElem(k any, optP any) any {
	if (k == nil) {
		if alTruthy(optP) {
			return nil
		} else {
			return "nil"
		}
	} else if alEq(k, true) {
		return "bool"
	} else if stringp(k) {
		return "str"
	} else if (numberp(k) && f64p(k)) {
		return "f64"
	} else if numberp(k) {
		return "i64"
	} else if symbolp(k) {
		return alCat("'", stringDowncase(alStr(k)))
	} else {
		return nil
	}
}

// Type name of a literal `case` key (or the first disallowed literal of a key list): `i64`, `f64`, `str`, `nil`, `bool`, or `'sym`.
func xaNtLitKind(k any, optP any) any {
	if (k == nil) {
		if alTruthy(optP) {
			return nil
		} else {
			return "nil"
		}
	} else if alEq(k, true) {
		return nil
	} else if stringp(k) {
		return "str"
	} else if (numberp(k) && f64p(k)) {
		return "f64"
	} else if numberp(k) {
		return "i64"
	} else if symbolp(k) {
		low := stringDowncase(alStr(k))
		if alTruthy(xaStrIn(low, "else", "otherwise", "default", "t")) {
			return nil
		} else {
			return alCat("'", low)
		}
	} else if (pairp(k) && alEqual(xaNtHeadName(k), "quote") && pairp(alTail(k))) {
		return xaNtLitKindElem(nth(1, k), optP)
	} else if pairp(k) {
		return xaNtLitKindList(k, optP)
	} else {
		return nil
	}
}

// List form of `xa-nt-lit-kind-elem`.
func xaNtLitKindList(ks any, optP any) any {
	if (pairp(ks) == nil) {
		return nil
	} else {
		d := xaNtLitKindElem(alHead(ks), optP)
		if (d == nil) {
			return xaNtLitKindList(alTail(ks), optP)
		} else {
			return d
		}
	}
}

// Collection builtins that never apply to a newtype implicitly (message 19).
func xaNtCollOpP(hn any) any {
	return xaStrIn(
		hn,
		"at",
		"len",
		"put",
		"get",
		"has",
		"del",
		"vec-set",
		"vec-ref",
		"vec-len",
		"sub",
		"slice",
		"map-get",
		"map-put",
		"map-has",
		"map-del",
		"string-length",
		"length",
		"first",
		"rest",
		"car",
		"cdr",
		"nth",
		"vec-push",
		"push",
	)
}

// Message 19: a collection builtin applied to a value of static newtype type.
func xaNtChkCollCall(op any, targ any, st any) any {
	n := xaNtIdent(targ)
	if ((!(n == nil)) && alEqual(n, targ)) {
		nm := xaNtCodeName(n)
		m := xaSbGetVal(alCat(" ?ntmeta:", nm), st)
		panic(alCat("Type error: ", alCat(op, alCat(" cannot take newtype ", alCat(nm, alCat("; unwrap it with ", alCat(nm, alCat("-", alCat(func() any { if pairp(m) { return nth(4, m) }; return "val" }(), " first")))))))))
	} else {
		return true
	}
}

// True for the equality builtins message 13 covers.
func xaNtEqOpP(hn any) any {
	return xaStrIn(hn, "equal", "eq", "=", "/=", "__xa_b_equal", "__xa_b_eq", "__xa_b_num_eq")
}

// True when newtype `n` is refined in `st`: its own record or a newtype it is declared over carries a predicate.
func xaNtRefinedNameP(n any, st any, seen any) any {
	m := xaSbGetVal(alCat(" ?ntmeta:", n), st)
	if ((pairp(m) == nil) || alTruthy(member(n, seen))) {
		return nil
	} else if (!(nth(5, m) == nil)) {
		return true
	} else {
		nx := xaNtStepName(nth(3, m), st)
		if (nx == nil) {
			return nil
		} else {
			return xaNtRefinedNameP(nx, st, alCons(n, seen))
		}
	}
}

// Positive effect-claim table seed (`name -> t`, or `acc` when none) of the refined newtypes among the
// `" ?ntmeta:<n>"` records of `keys` in `st0` whose own record carries a predicate (`xa-gtyp-claim-noms`); a newtype
// declared over a refined one claims through its base in that table's fixpoint.
func xaNtRefinedClaims(keys any, st0 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		m := func() any { if (stringp(k) && (alLen(k) > 9) && alTruthy(stringEqAt(k, 0, " ?ntmeta:"))) { return alGet(st0, k) }; return nil }()
		return xaNtRefinedClaims(
			alTail(keys),
			st0,
			func() any { if (pairp(m) && (!(nth(5, m) == nil))) { return xaAvlPut(alSub(k, 9, alLen(k)), true, acc) }; return acc }(),
		)
	}
}

// Variance of argument `idx` of a `("g"/"m" name args)` term for the refined-flow walks: the immutable builtin
// containers and records are covariant (`'cov`), a `pid` protocol is invariant (`'inv`), and a user generic (struct,
// ADT or newtype) reads its field-use variance from `" ?tvar"` (`'cov`, `'contra`, `'inv`, or `'none` for a phantom
// parameter); a position the table does not cover is invariant.
func xaNtGrefVar(name any, idx any, st any) any {
	if (alTruthy(xaGtrecNameP(name)) ||
		alTruthy(xaStrIn(name, "list", "vec", "pvec", "pair", "tuple", "map", "future"))) {
		return alSym("cov")
	} else if alEqual(name, "pid") {
		return alSym("inv")
	} else {
		tv := xaSbGetVal(" ?tvar", st)
		vs := func() any { if (tv == nil) { return nil }; return xaSbGetVal(name, tv) }()
		v := xaNthSafe(idx, vs)
		if alEq(v, alSym("cov")) {
			return alSym("cov")
		} else if alEq(v, alSym("contra")) {
			return alSym("contra")
		} else if alEq(v, alSym("none")) {
			return alSym("none")
		} else {
			return alSym("inv")
		}
	}
}

// Pushes the arguments `args` of a `("g"/"m" name args)` term onto a polarity worklist of `(term . positive-p)` items
// read in polarity `pos`, by each position's variance: an invariant one both ways, a contravariant one flipped, a
// phantom one not at all.
func xaNtGrefPushG(name any, args any, idx any, pos any, st any, rem any) any {
	if (pairp(args) == nil) {
		return rem
	} else {
		v := xaNtGrefVar(name, idx, st)
		a := alHead(args)
		return xaNtGrefPushG(
			name,
			alTail(args),
			(idx + 1),
			pos,
			st,
			func() any {
				if alEq(v, alSym("cov")) {
					return alCons(alCons(a, pos), rem)
				} else if alEq(v, alSym("contra")) {
					return alCons(alCons(a, (!alTruthy(pos))), rem)
				} else if alEq(v, alSym("none")) {
					return rem
				} else {
					return alCons(alCons(a, true), alCons(alCons(a, nil), rem))
				}
			}(),
		)
	}
}

// Pushes every term of the list `xs` onto a polarity worklist as an item of polarity `pos`.
func xaNtGrefPushPol(xs any, pos any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else {
		return xaNtGrefPushPol(alTail(xs), pos, alCons(alCons(alHead(xs), pos), rem))
	}
}

// Refined newtype met at a positive item of the worklist `stk` of `(term . positive-p)` items, or nil. A positive
// position is one its holder reads a value from (the term itself, `(? T)`, union and `values` members, container
// elements and record fields, a function result); a function parameter flips the polarity, since the holder supplies
// that value, and a generic argument follows its variance (`xa-nt-gref-push-g`). Seeded positive, the walk finds where
// an unknown value would be read as a refined one; seeded negative, where a function inside the term expects one.
func xaNtGrefPol(stk any, subst any, st any, n any) any {
	if ((stk == nil) || (n > xaGtypSizeLim())) {
		return nil
	} else {
		d := xaGtypDeref(alHead(alHead(stk)), subst)
		pos := alTail(alHead(stk))
		rem := alTail(stk)
		if (alTruthy(pos) &&
			alTruthy(xaNtCodeP(d)) &&
			alTruthy(xaNtRefinedNameP(xaNtCodeName(d), st, nil))) {
			return xaNtCodeName(d)
		} else if (pairp(d) == nil) {
			return xaNtGrefPol(rem, subst, st, (n + 1))
		} else if (alTruthy(pos) &&
			alTruthy(xaStrIn(alHead(d), "g", "m")) &&
			stringp(nth(1, d)) &&
			alTruthy(xaNtRefinedNameP(nth(1, d), st, nil))) {
			return nth(1, d)
		} else if alTruthy(xaStrIn(alHead(d), "g", "m")) {
			return xaNtGrefPol(xaNtGrefPushG(nth(1, d), xaNthSafe(2, d), 0, pos, st, rem), subst, st, (n + 1))
		} else if alEqual(alHead(d), "fn") {
			return xaNtGrefPol(
				alCons(alCons(xaNthSafe(2, d), pos), xaNtGrefPushPol(xaNthSafe(1, d), (!alTruthy(pos)), rem)),
				subst,
				st,
				(n + 1),
			)
		} else if alTruthy(xaStrIn(alHead(d), "or", "values")) {
			return xaNtGrefPol(xaNtGrefPushPol(xaNthSafe(1, d), pos, rem), subst, st, (n + 1))
		} else if alEqual(alHead(d), "h") {
			return xaNtGrefPol(xaNtGrefPushPol(xaNthSafe(2, d), pos, rem), subst, st, (n + 1))
		} else if alTruthy(xaStrIn(alHead(d), "?", "u")) {
			return xaNtGrefPol(xaNtGrefPushPol(alTail(d), pos, rem), subst, st, (n + 1))
		} else if alEqual(alHead(d), "vn") {
			return xaNtGrefPol(alCons(alCons(xaNthSafe(2, d), pos), rem), subst, st, (n + 1))
		} else {
			return xaNtGrefPol(rem, subst, st, (n + 1))
		}
	}
}

// Refined newtype read at a positive position of term `t0` (an unknown value flowing into `t0` would be read there as a
// refined one), or nil.
func xaNtGrefPos(t0 any, subst any, st any) any {
	return xaNtGrefPol([]any{alCons(t0, true)}, subst, st, 0)
}

// Refined newtype a function held inside term `t0` expects as an argument (once `t0` is widened to `any`, a bare
// container or a bare `fn`, any value could be passed there), or nil.
func xaNtGrefNeg(t0 any, subst any, st any) any {
	return xaNtGrefPol([]any{alCons(t0, nil)}, subst, st, 0)
}

// True for a bare container or `fn` name, a type that stands for every instance of its shape (its positions unknown).
func xaNtGrefBareNameP(d any) any {
	return alAnd(
		stringp(d),
		func() any {
			return xaStrIn(d, "vec", "list", "pvec", "pair", "tuple", "map", "fn", "future")
		},
	)
}

// True when bare container or `fn` name `da` (an actual standing for every instance, its positions unknown) meets an
// expected instance `dk` of a shape it may hold: `vec` or `tuple` against `(vec T)`, `(tuple ...)`, `(vec T N)` or a
// vector literal, a bare `pair` or `list` against `(list T)` or `(pair A B)`, `map` against `(map K V)` or a record,
// `fn` against a function type.
func xaNtGrefBareP(da any, dk any) any {
	if (alTruthy(xaStrIn(alHead(dk), "g", "m")) && alTruthy(xaStrIn(da, "pair", "list"))) {
		return xaStrIn(nth(1, dk), "pair", "list")
	} else if (alTruthy(xaStrIn(alHead(dk), "g", "m")) && alTruthy(xaStrIn(da, "vec", "tuple"))) {
		return xaStrIn(nth(1, dk), "vec", "tuple")
	} else if (alTruthy(xaStrIn(alHead(dk), "g", "m")) && alEqual(da, "map")) {
		return alOr(alEqual(nth(1, dk), "map"), func() any { return xaGtrecNameP(nth(1, dk)) })
	} else if alTruthy(xaStrIn(alHead(dk), "g", "m")) {
		return alEqual(da, nth(1, dk))
	} else if alEqual(alHead(dk), "fn") {
		return alEqual(da, "fn")
	} else if alEqual(alHead(dk), "vn") {
		return xaStrIn(da, "vec", "tuple")
	} else if alEqual(alHead(dk), "h") {
		return alEqual(da, nth(1, dk))
	} else {
		return nil
	}
}

// Refined newtype the flow of actual `da` into expected `dk` exposes at their top, or nil: an unknown actual (`any`,
// or a bare name standing for every instance of `dk`'s shape) where `dk` reads a refined value, or a known actual
// widened to `any` or a bare name while a function it holds expects a refined argument.
func xaNtGrefLeaf(da any, dk any, subst any, st any) any {
	if (da == nil) {
		if (dk == nil) {
			return nil
		} else {
			return xaNtGrefPos(dk, subst, st)
		}
	} else if (dk == nil) {
		if pairp(da) {
			return xaNtGrefNeg(da, subst, st)
		} else {
			return nil
		}
	} else if (pairp(da) && alTruthy(xaNtGrefBareNameP(dk))) {
		return xaNtGrefNeg(da, subst, st)
	} else if (stringp(da) && pairp(dk) && alTruthy(xaNtGrefBareP(da, dk))) {
		return xaNtGrefPos(dk, subst, st)
	} else {
		return nil
	}
}

// Refined newtype the flow of actual term `ta` into expected term `tk` lets an unknown value reach, or nil, checked at
// the top and at every position the two terms share (`xa-nt-gref-step`), so no unknown value reaches a refined newtype
// through a container element, record field, union member, option or function result, nor through the parameter of a
// function once the function is widened. Worklist of `(actual . expected)` pairs.
func xaNtGrefHole(stk any, subst any, st any, n any) any {
	if ((stk == nil) || (n > xaGtypSizeLim())) {
		return nil
	} else {
		da := xaGtypDeref(alHead(alHead(stk)), subst)
		dk := xaGtypDeref(alTail(alHead(stk)), subst)
		hit := xaNtGrefLeaf(da, dk, subst, st)
		if (hit == nil) {
			return xaNtGrefHole(xaNtGrefStep(da, dk, subst, st, alTail(stk)), subst, st, (n + 1))
		} else {
			return hit
		}
	}
}

// Worklist step of `xa-nt-gref-hole` for known terms `da` (actual) and `dk` (expected): pushes the `(actual . expected)`
// pairs of the positions they share in the direction values flow. A function parameter and a contravariant generic
// argument flow from the expected side into the actual one, so their pairs are swapped; an actual union meets the
// expected type with every member, and an expected union every member with the actual (the value may be read as any).
func xaNtGrefStep(da any, dk any, subst any, st any, rem any) any {
	if (pairp(dk) == nil) {
		return rem
	} else if alEqual(alHead(dk), "?") {
		return alCons(alCons(func() any { if (pairp(da) && alEqual(alHead(da), "?")) { return nth(1, da) }; return da }(), nth(1, dk)), rem)
	} else if (pairp(da) && alEqual(alHead(da), "or")) {
		return xaNtGrefPushPol(nth(1, da), dk, rem)
	} else if alEqual(alHead(dk), "or") {
		return xaNtGrefToEach(da, nth(1, dk), rem)
	} else if (pairp(da) == nil) {
		return rem
	} else if alEqual(alHead(da), "?") {
		return alCons(alCons(nth(1, da), dk), rem)
	} else if (alTruthy(xaGtrecTermP(da)) && alTruthy(xaGtrecTermP(dk))) {
		return xaNtGrefRecPairs(da, dk, subst, rem)
	} else if (alTruthy(xaStrIn(alHead(da), "g", "m")) &&
		alTruthy(xaStrIn(alHead(dk), "g", "m")) &&
		alEqual(nth(1, da), nth(1, dk))) {
		return xaNtGrefZipG(nth(1, dk), xaNthSafe(2, da), xaNthSafe(2, dk), 0, st, rem)
	} else if (alEqual(alHead(da), "fn") && alEqual(alHead(dk), "fn")) {
		return alCons(alCons(xaNthSafe(2, da), xaNthSafe(2, dk)), xaNtGrefZip(xaNthSafe(1, dk), xaNthSafe(1, da), rem))
	} else if (alEqual(alHead(da), "values") && alEqual(alHead(dk), "values")) {
		return xaNtGrefZip(nth(1, da), nth(1, dk), rem)
	} else {
		return xaNtGrefElems(da, dk, subst, rem)
	}
}

// Pushes the argument pairs of two applications of one generic `name` in their flow direction: a covariant argument
// `(a . k)`, a contravariant one `(k . a)`, an invariant one both ways, a phantom one neither.
func xaNtGrefZipG(name any, as any, ks any, idx any, st any, rem any) any {
	if ((pairp(as) == nil) || (pairp(ks) == nil)) {
		return rem
	} else {
		v := xaNtGrefVar(name, idx, st)
		return xaNtGrefZipG(
			name,
			alTail(as),
			alTail(ks),
			(idx + 1),
			st,
			func() any {
				if alEq(v, alSym("cov")) {
					return alCons(alCons(alHead(as), alHead(ks)), rem)
				} else if alEq(v, alSym("contra")) {
					return alCons(alCons(alHead(ks), alHead(as)), rem)
				} else if alEq(v, alSym("none")) {
					return rem
				} else {
					return alCons(alCons(alHead(as), alHead(ks)), alCons(alCons(alHead(ks), alHead(as)), rem))
				}
			}(),
		)
	}
}

// Field pairs of two record terms by key, over their flattened views: a shared key pairs its two field types, and a
// key only the expected record has meets `any` when the actual record is open (its other fields are unknown).
func xaNtGrefRecPairs(da any, dk any, subst any, rem any) any {
	fa := xaGtrecFlat(da, subst)
	fk := xaGtrecFlat(dk, subst)
	c := xaGtrecCmp(xaGtrecFFields(fa), xaGtrecFFields(fk), true, nil, nil, nil)
	return xaObjWasmBs(
		nth(1, c),
		func() any { if (alTruthy(nth(1, fa)) && (nth(2, fa) == nil)) { return xaNtGrefUnknownFields(nth(3, c), rem) }; return rem }(),
	)
}

// Pushes `(any . T)` for the type `T` of every record field of `fs`.
func xaNtGrefUnknownFields(fs any, rem any) any {
	if (fs == nil) {
		return rem
	} else {
		return xaNtGrefUnknownFields(alTail(fs), alCons(alCons(nil, nth(2, alHead(fs))), rem))
	}
}

// Element view of a sequence term: `("hom" T)` for one element type (`(vec T)`, `(list T)`, `(pvec T)`, a
// length-indexed `("vn" kind T n)`), `("pos" T1 ...)` per position (a tuple, a literal `("h" ctor (T1 ...))`), else nil.
func xaNtGrefSeq(d any) any {
	if alEqual(alHead(d), "vn") {
		return []any{"hom", xaNthSafe(2, d)}
	} else if (alEqual(alHead(d), "h") && pairp(xaNthSafe(2, d))) {
		return alCons("pos", nth(2, d))
	} else if (alTruthy(xaStrIn(alHead(d), "g", "m")) &&
		alTruthy(xaStrIn(nth(1, d), "vec", "list", "pvec")) &&
		pairp(xaNthSafe(2, d))) {
		return []any{"hom", alHead(nth(2, d))}
	} else if (alTruthy(xaStrIn(alHead(d), "g", "m")) &&
		alEqual(nth(1, d), "tuple") &&
		pairp(xaNthSafe(2, d))) {
		return alCons("pos", nth(2, d))
	} else {
		return nil
	}
}

// Element pairs of two known terms of different shapes the checker lets meet: a pair's head and tail against a list,
// a list against a pair, sequence elements against sequence elements (`xa-nt-gref-seq`: one element type feeds every
// slot, slots of equal count pair by position, any other slot meets the one element type), and record fields against
// the value type of a map, either way round.
func xaNtGrefElems(da any, dk any, subst any, rem any) any {
	if (alTruthy(xaNtGrefAppP(da, "pair")) && alTruthy(xaNtGrefAppP(dk, "list"))) {
		return alCons(alCons(alHead(nth(2, da)), alHead(nth(2, dk))), alCons(alCons(xaNthSafe(1, nth(2, da)), dk), rem))
	} else if (alTruthy(xaNtGrefAppP(da, "list")) && alTruthy(xaNtGrefAppP(dk, "pair"))) {
		return alCons(alCons(alHead(nth(2, da)), alHead(nth(2, dk))), alCons(alCons(da, xaNthSafe(1, nth(2, dk))), rem))
	} else if (alTruthy(xaGtrecTermP(da)) && alTruthy(xaNtGrefAppP(dk, "map"))) {
		return xaNtGrefPushPol(
			xaGtrecFieldTypes(xaGtrecFFields(xaGtrecFlat(da, subst)), nil),
			xaNthSafe(1, nth(2, dk)),
			rem,
		)
	} else if (alTruthy(xaNtGrefAppP(da, "map")) && alTruthy(xaGtrecTermP(dk))) {
		return xaNtGrefToEach(
			xaNthSafe(1, nth(2, da)),
			xaGtrecFieldTypes(xaGtrecFFields(xaGtrecFlat(dk, subst)), nil),
			rem,
		)
	} else {
		return xaNtGrefSeqPairs(xaNtGrefSeq(da), xaNtGrefSeq(dk), rem)
	}
}

// True for a `("g"/"m" name (args ...))` application of builtin container `name` with at least one argument.
func xaNtGrefAppP(d any, name any) any {
	return alAnd(
		xaStrIn(alHead(d), "g", "m"),
		func() any {
			return (alEqual(nth(1, d), name) && pairp(xaNthSafe(2, d)))
		},
	)
}

// Pairs the element views `sa` (actual) and `sk` (expected) of `xa-nt-gref-elems`.
func xaNtGrefSeqPairs(sa any, sk any, rem any) any {
	if ((sa == nil) || (sk == nil)) {
		return rem
	} else if alEqual(alHead(sk), "hom") {
		return xaNtGrefPushPol(alTail(sa), nth(1, sk), rem)
	} else if alEqual(alHead(sa), "hom") {
		return xaNtGrefToEach(nth(1, sa), alTail(sk), rem)
	} else if alEqual(xaListLen(alTail(sa)), xaListLen(alTail(sk))) {
		return xaNtGrefZip(alTail(sa), alTail(sk), rem)
	} else {
		return rem
	}
}

// Pushes `(a . k)` for actual term `a` against every expected term `k` of `ks` onto `rem`.
func xaNtGrefToEach(a any, ks any, rem any) any {
	if (pairp(ks) == nil) {
		return rem
	} else {
		return xaNtGrefToEach(a, alTail(ks), alCons(alCons(a, alHead(ks)), rem))
	}
}

// Pushes the pairs of two term lists, position by position, onto `rem`.
func xaNtGrefZip(as any, ks any, rem any) any {
	if ((pairp(as) == nil) || (pairp(ks) == nil)) {
		return rem
	} else {
		return xaNtGrefZip(alTail(as), alTail(ks), alCons(alCons(alHead(as), alHead(ks)), rem))
	}
}

// Message 18 in the generic checker: an actual term `ta` flowing into expected term `tk` lets a value of static type
// `any` reach a refined newtype (`xa-nt-gref-hole`: directly, at a position the terms share, or through the parameter
// of a function widened to `any`, a bare `fn` or an `any` parameter); returns t when admissible.
func xaNtGchkRefined(ta any, tk any, state any, dyn any) any {
	return xaNtGchkRefinedIn(ta, tk, alVecRef(state, 3), alHead(dyn))
}

// `xa-nt-gchk-refined` over symbol table `st` and substitution `subst` (the typed-match analysis holds no state).
func xaNtGchkRefinedIn(ta any, tk any, st any, subst any) any {
	if ((st == nil) || (xaSbHasP(" ?nt", st) == nil)) {
		return true
	} else {
		n := xaNtGrefHole([]any{alCons(ta, tk)}, subst, st, 0)
		if (n == nil) {
			return true
		} else {
			mp := xaSplitModPrefix(n)
			panic(alCat("Type error: a value of type any cannot flow into refined newtype ", alCat(n, alCat("; construct it with ", alCat(alHead(mp), alCat("make-", alTail(mp)))))))
		}
	}
}

// `xa-nt-gchk-refined` over argument and parameter term lists.
func xaNtGchkRefinedArgs(args any, exps any, state any, dyn any) any {
	if ((pairp(args) == nil) || (pairp(exps) == nil)) {
		return true
	} else {
		_r := xaNtGchkRefined(alHead(args), alHead(exps), state, dyn)
		return xaNtGchkRefinedArgs(alTail(args), alTail(exps), state, dyn)
	}
}

// `xa-nt-gchk-refined` of every actual term of `args` against an `any` parameter (a call to an all-`any` signature).
func xaNtGchkRefinedUnk(args any, state any, dyn any) any {
	if (pairp(args) == nil) {
		return true
	} else {
		_r := xaNtGchkRefined(alHead(args), nil, state, dyn)
		return xaNtGchkRefinedUnk(alTail(args), state, dyn)
	}
}

// Message 12 for a newtype predicate read as a value (a bare symbol not bound locally); returns t otherwise.
func xaNtChkSymVal(expr any, env any, st any) any {
	if (symbolp(expr) &&
		(!(expr == nil)) &&
		alTruthy(xaSbHasP(" ?nt", st)) &&
		(xaSbHasP(alStr(expr), env) == nil)) {
		return xaNtChkPredValue(stringDowncase(alStr(expr)), st)
	} else {
		return true
	}
}

// Mono-checker newtype rules for one call: `<n>-p` admissibility, nominal equality and refined flow
// (arguments and the expected result); a module without newtypes returns t at once.
func xaNtChkMonoCall(hn any, args any, expr any, env any, exp any, state any) any {
	st := nth(2, state)
	if ((st == nil) || (xaSbHasP(" ?nt", st) == nil) || alTruthy(xaSbHasP(hn, env))) {
		return true
	} else {
		pn := xaNtPredName(hn, st)
		fhit := xaSbGetVal(hn, nth(1, state))
		_p := func() any { if ((!(pn == nil)) && pairp(args) && (alTail(args) == nil)) { return xaNtChkPredCall(pn, xaTypInferVal(alHead(args), env, state), st) }; return true }()
		_e := func() any {
			if (alTruthy(xaNtEqOpP(xaBiName(hn))) &&
				pairp(args) &&
				pairp(alTail(args)) &&
				(alTail(alTail(args)) == nil)) {
				return xaNtChkEqCall(
					xaBiName(hn),
					xaTypInferVal(alHead(args), env, state),
					xaTypInferVal(nth(1, args), env, state),
				)
			} else {
				return true
			}
		}()
		if ((fhit == nil) && pairp(args) && alTruthy(xaNtCollOpP(xaBiName(hn)))) {
			return xaNtChkCollCall(xaBiName(hn), xaTypInferVal(alHead(args), env, state), st)
		} else {
			return true
		}
	}
}

// Mono view of one dereferenced generic member term: nominal codes, base codes, `"struct:<n>"`, container heads,
// `0` for unknown, parametric and unification terms.
func xaNtGmemberCode(t0 any, st any) any {
	if (t0 == nil) {
		return 0
	} else if alEqual(t0, "i64") {
		return 1
	} else if stringp(t0) {
		return t0
	} else if (pairp(t0) && alEqual(alHead(t0), "g") && stringp(nth(1, t0))) {
		c := xaNtCode(nth(1, t0), st)
		if (!(c == nil)) {
			return c
		} else if alTruthy(xaStrIn(nth(1, t0), "vec", "list", "pvec", "map", "pair", "tuple")) {
			return nth(1, t0)
		} else if alTruthy(xaGtrecNameP(nth(1, t0))) {
			return "map"
		} else {
			return alCat("struct:", nth(1, t0))
		}
	} else if (pairp(t0) && alEqual(alHead(t0), "fn")) {
		return "fn"
	} else {
		return 0
	}
}

// Mono union code of a generic term (members of `("or" ...)` and `("?" x)` flattened, `nil` kept).
func xaNtGcode(t0 any, dyn any, st any) any {
	d := xaGtypDeref(t0, alHead(dyn))
	if (pairp(d) && alEqual(alHead(d), "?")) {
		return alCons(alSym("or"), alCons("nil", xaNtGcodeList([]any{nth(1, d)}, dyn, st, nil)))
	} else if (pairp(d) && alEqual(alHead(d), "or") && pairp(alTail(d))) {
		return alCons(alSym("or"), xaNtGcodeList(nth(1, d), dyn, st, nil))
	} else {
		return xaNtGmemberCode(d, st)
	}
}

// Member codes of a list of generic terms, flattening nested unions.
func xaNtGcodeList(ts any, dyn any, st any, acc any) any {
	if (pairp(ts) == nil) {
		return reverse(acc)
	} else {
		c := xaNtGcode(alHead(ts), dyn, st)
		return xaNtGcodeList(
			alTail(ts),
			dyn,
			st,
			func() any { if (pairp(c) && alEq(alHead(c), alSym("or"))) { return xaRevPrepend(alTail(c), acc) }; return alCons(c, acc) }(),
		)
	}
}

// Generic-checker newtype rules for one builtin or user call: nominal equality and `<n>-p` admissibility.
func xaNtGchkCall(hn any, argc any, arg_vals any, state any, dyn any) any {
	st := alVecRef(state, 3)
	if ((st == nil) || (xaSbHasP(" ?nt", st) == nil)) {
		return true
	} else if (alEqual(argc, 2) && alTruthy(xaNtEqOpP(hn))) {
		return xaNtChkEqCall(
			hn,
			xaNtGeqCode(alHead(arg_vals), dyn, st),
			xaNtGeqCode(nth(1, arg_vals), dyn, st),
		)
	} else if (alEqual(argc, 2) && (alEqual(hn, "apply") || alEqual(hn, "spawn"))) {
		return xaNtGchkApply(alHead(arg_vals), nth(1, arg_vals), state, dyn)
	} else if ((argc > 0) && alTruthy(xaNtCollOpP(hn)) && (xaSbHasP(alCat(" ?gfn:", hn), st) == nil)) {
		return xaNtChkCollCall(hn, xaNtGcode(alHead(arg_vals), dyn, st), st)
	} else if (alEqual(argc, 1) && (!(xaNtPredName(hn, st) == nil))) {
		c := xaNtGcode(alHead(arg_vals), dyn, st)
		return xaNtChkPredCall(
			xaNtPredName(hn, st),
			func() any { if (pairp(c) && alTruthy(member(0, alTail(c)))) { return 0 }; return c }(),
			st,
		)
	} else {
		return true
	}
}

// Message 18 for `(apply f xs)` and `(spawn f xs)`: an argument list element of unknown type cannot feed a refined
// newtype parameter of `f`. A heterogeneous list type records its distinct element types, not their positions, so
// each of them is checked against every parameter; one with no recorded elements holds unknown ones.
func xaNtGchkApply(ft any, lt any, state any, dyn any) any {
	df := xaGtypDeref(ft, alHead(dyn))
	dl := xaGtypDeref(lt, alHead(dyn))
	els := func() any {
		if (pairp(dl) && alEqual(alHead(dl), "g") && pairp(alTail(alTail(dl))) && pairp(nth(2, dl))) {
			return []any{alHead(nth(2, dl))}
		} else if (pairp(dl) && alEqual(alHead(dl), "h") && pairp(xaNthSafe(2, dl))) {
			return nth(2, dl)
		} else {
			return []any{nil}
		}
	}()
	if (pairp(df) && alEqual(alHead(df), "fn") && pairp(alTail(df))) {
		return xaNtGchkRefinedEls(els, nth(1, df), state, dyn)
	} else {
		return true
	}
}

// `xa-nt-gchk-refined-all` of every possible element type of `els` against the parameter types `exps`.
func xaNtGchkRefinedEls(els any, exps any, state any, dyn any) any {
	if (pairp(els) == nil) {
		return true
	} else {
		_r := xaNtGchkRefinedAll(alHead(els), exps, state, dyn)
		return xaNtGchkRefinedEls(alTail(els), exps, state, dyn)
	}
}

// `xa-nt-gchk-refined` of one actual term against every expected term of a list.
func xaNtGchkRefinedAll(ta any, exps any, state any, dyn any) any {
	if (pairp(exps) == nil) {
		return true
	} else {
		_r := xaNtGchkRefined(ta, alHead(exps), state, dyn)
		return xaNtGchkRefinedAll(ta, alTail(exps), state, dyn)
	}
}

// Equality view of a generic term: an applied newtype with ground arguments keeps them (`(id user)` and
// `(id order)` are different identities), everything else is `xa-nt-gcode`.
func xaNtGeqCode(t0 any, dyn any, st any) any {
	d := xaGtypDeref(t0, alHead(dyn))
	if (pairp(d) &&
		alEqual(alHead(d), "g") &&
		stringp(nth(1, d)) &&
		pairp(alTail(alTail(d))) &&
		pairp(nth(2, d)) &&
		(!(xaNtRep(nth(1, d), st) == nil))) {
		f := xaGtypFmtEval(d, alHead(dyn), nil)
		c := xaNtCode(nth(1, d), st)
		if ((stringFind(f, "?", 0) >= 0) || (stringFind(f, "any", 0) >= 0)) {
			return c
		} else {
			return alCat("nt:", alCat(xaNtStripStructPfx(f, ""), alSub(c, (alLen(c) - 2), alLen(c))))
		}
	} else {
		return xaNtGcode(t0, dyn, st)
	}
}

// Display text with every `struct:` prefix removed.
func xaNtStripStructPfx(s any, acc any) any {
	i := stringFind(s, "struct:", 0)
	if (i < 0) {
		return alCat(acc, s)
	} else {
		return xaNtStripStructPfx(alSub(s, (i + 7), alLen(s)), alCat(acc, alSub(s, 0, i)))
	}
}

// Generic term of a cast's quoted raw type, in the scope of the enclosing generated helper: its own header
// parameters read as their rigid skolems even where a declared nullary type shares one's name.
func xaNtGcastTerm(args any, state any) any {
	st0 := alVecRef(state, 3)
	tps := xaNtFnPlainTps(alVecRef(state, 0), st0)
	return xaGtypRawEval(
		xaNtCastType(args),
		func() any { if (tps == nil) { return nil }; return xaGtypSkolemTmap(tps, nil) }(),
		st0,
		nil,
	)
}

// True for the internal unique wrapper `(__xa_ntu RawNominal BaseBang)`.
func xaNtNtuP(t0 any) any {
	return (pairp(t0) &&
		symbolp(alHead(t0)) &&
		(!(alHead(t0) == nil)) &&
		alEqual(alStr(alHead(t0)), "__xa_ntu") &&
		pairp(alTail(t0)) &&
		pairp(alTail(alTail(t0))))
}

// True for the internal borrow wrapper `(__xa_ntb RawNominal BaseAmp)`.
func xaNtNtbP(t0 any) any {
	return (pairp(t0) &&
		symbolp(alHead(t0)) &&
		(!(alHead(t0) == nil)) &&
		alEqual(alStr(alHead(t0)), "__xa_ntb") &&
		pairp(alTail(t0)) &&
		pairp(alTail(alTail(t0))))
}

// The `&` spelling of an FBIP `!` base (`(!vec i64)` -> `(&vec i64)`, `!strbuf` -> `&strbuf`).
func xaNtAmpOf(b any) any {
	h := func() any { if pairp(b) { return alHead(b) }; return b }()
	a := alSym(alCat("&", alSub(alStr(h), 1, alLen(alStr(h)))))
	if pairp(b) {
		return alCons(a, alTail(b))
	} else {
		return a
	}
}

// Rewrites one newtype reference `raw` (symbol or application of newtype `n`) under prefix `pfx`
// (`""`, `"!"` or `"&"`), raising messages 14 and 15 for a newtype whose base has no unique form.
func xaNtRwRef(n any, raw any, pfx any, stbl any) any {
	rep := xaNtRep(n, stbl)
	aff := alAnd(pairp(rep), func() any { return nth(2, rep) })
	if (alEqual(pfx, "!") && (aff == nil)) {
		panic(alCat("Type error: !", alCat(n, alCat(" is not a unique type: newtype ", alCat(n, alCat(" erases to ", alCat(formatSexp(alHead(rep)), ", which has no unique form")))))))
	} else if alEqual(pfx, "&") {
		amp := func() any { if pairp(rep) { return xaNtAmpBase(alHead(rep)) }; return nil }()
		if (amp == nil) {
			panic(alCat("Type error: &", alCat(n, alCat(" is not a borrow type: newtype ", alCat(n, alCat(" erases to ", alCat(formatSexp(alHead(rep)), ", which has no borrowed form")))))))
		} else {
			return []any{alSym("__xa_ntb"), raw, amp}
		}
	} else if (aff == nil) {
		return raw
	} else {
		return []any{alSym("__xa_ntu"), raw, alHead(rep)}
	}
}

// The `!` spelling of a plain container base (`f64-vec` -> `!f64-vec`, `(vec str)` -> `(!vec str)`), or nil for a
// base that is not a symbol or a proper application headed by one.
func xaNtBangOf(b any) any {
	if (symbolp(b) && (!(b == nil))) {
		return alSym(alCat("!", alStr(b)))
	} else if (pairp(b) && alTruthy(xaAsmProperListP(b)) && symbolp(alHead(b)) && (!(alHead(b) == nil))) {
		return alCons(alSym(alCat("!", alStr(alHead(b)))), alTail(b))
	} else {
		return nil
	}
}

// The `&` base of a borrowable erased base: the `&` spelling of an affine `!B`, or of a plain `B` whose `!B` is a
// well-formed unique type (`vec`, `map`, `record`, `strbuf`, a packed vector); nil for a scalar or other base.
func xaNtAmpBase(raw any) any {
	if alTruthy(xaNtAffineRawP(raw)) {
		return xaNtAmpOf(raw)
	} else {
		bang := xaNtBangOf(raw)
		if ((!(bang == nil)) && alTruthy(xaBorValidBangP(bang))) {
			return xaNtAmpOf(bang)
		} else {
			return nil
		}
	}
}

// Newtype name and prefix of a type head symbol (`Buf`, `!Buf`, `&Buf`), as `(n . pfx)`, or nil.
func xaNtHeadRef(h any, stbl any) any {
	if (symbolp(h) && (!(h == nil))) {
		s := stringDowncase(alStr(h))
		c0 := func() any { if (alLen(s) > 1) { return alAt(s, 0) }; return 0 }()
		pfx := func() any {
			if alEqual(c0, 33) {
				return "!"
			} else if alEqual(c0, 38) {
				return "&"
			} else {
				return ""
			}
		}()
		n := func() any { if alEqual(pfx, "") { return s }; return alSub(s, 1, alLen(s)) }()
		if (xaNtRep(n, stbl) == nil) {
			return nil
		} else {
			return alCons(n, pfx)
		}
	} else {
		return nil
	}
}

// Rewrites one raw type: affine and prefixed newtype references become internal wrappers; other applications
// are rewritten argument by argument.
func xaNtRwType(t0 any, stbl any) any {
	if alTruthy(xaNtMarkerP(t0)) {
		return t0
	} else if (alTruthy(xaNtNtuP(t0)) || alTruthy(xaNtNtbP(t0))) {
		return t0
	} else if symbolp(t0) {
		r := xaNtHeadRef(t0, stbl)
		if (r == nil) {
			return t0
		} else {
			return xaNtRwRef(
				alHead(r),
				func() any { if alEqual(alTail(r), "") { return t0 }; return alSym(alHead(r)) }(),
				alTail(r),
				stbl,
			)
		}
	} else if (pairp(t0) && alTruthy(xaAsmProperListP(t0))) {
		r := xaNtHeadRef(alHead(t0), stbl)
		if (r == nil) {
			return xaNtRwTypes(t0, stbl, nil)
		} else {
			return xaNtRwRef(
				alHead(r),
				func() any { if alEqual(alTail(r), "") { return t0 }; return alCons(alSym(alHead(r)), alTail(t0)) }(),
				alTail(r),
				stbl,
			)
		}
	} else {
		return t0
	}
}

// Type-rewrites each element of a type application.
func xaNtRwTypes(ts any, stbl any, acc any) any {
	if (ts == nil) {
		return reverse(acc)
	} else {
		return xaNtRwTypes(alTail(ts), stbl, alCons(xaNtRwType(alHead(ts), stbl), acc))
	}
}

// Rewrites the type slot of each `(name T ...)` parameter or field spec of a list.
func xaNtRwParams(ps any, stbl any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (pairp(ps) == nil) {
		return xaRevPrepend(acc, ps)
	} else if (pairp(alHead(ps)) && symbolp(alHead(alHead(ps))) && pairp(alTail(alHead(ps)))) {
		p := alHead(ps)
		return xaNtRwParams(
			alTail(ps),
			stbl,
			alCons(alCons(alHead(p), alCons(xaNtRwType(nth(1, p), stbl), alTail(alTail(p)))), acc),
		)
	} else {
		return xaNtRwParams(alTail(ps), stbl, alCons(alHead(ps), acc))
	}
}

// Rewrites a definition tail `[-> T] body...`: the return type, then the body expressions.
func xaNtRwTail(rest any, stbl any) any {
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest))) {
		return alCons(alHead(rest), alCons(xaNtRwType(nth(1, rest), stbl), xaNtRwList(alTail(alTail(rest)), stbl, nil)))
	} else {
		return xaNtRwList(rest, stbl, nil)
	}
}

// Rewrites the typed bindings `((x T) e)` (and the legacy `(x T e)` spelling) of a `let` / `let*` and the
// initializers of all bindings, so an affine `((b Buf) e)` binder becomes `(__xa_ntu ...)` and is tracked as unique.
func xaNtRwBinds(bs any, stbl any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else if (pairp(bs) == nil) {
		return xaRevPrepend(acc, bs)
	} else if alTruthy(xaNtTypedBindP(alHead(bs))) {
		b := alHead(bs)
		lhs := alHead(b)
		return xaNtRwBinds(
			alTail(bs),
			stbl,
			alCons(alCons(alCons(alHead(lhs), alCons(xaNtRwType(nth(1, lhs), stbl), xaNtRwList(alTail(alTail(lhs)), stbl, nil))), xaNtRwList(alTail(b), stbl, nil)), acc),
		)
	} else if (pairp(alHead(bs)) &&
		alTruthy(xaAsmProperListP(alHead(bs))) &&
		alEqual(xaListLen(alHead(bs)), 3)) {
		b := alHead(bs)
		return xaNtRwBinds(
			alTail(bs),
			stbl,
			alCons([]any{alHead(b), xaNtRwType(nth(1, b), stbl), xaNtRwExpr(nth(2, b), stbl)}, acc),
		)
	} else if pairp(alHead(bs)) {
		return xaNtRwBinds(alTail(bs), stbl, alCons(xaNtRwList(alHead(bs), stbl, nil), acc))
	} else {
		return xaNtRwBinds(alTail(bs), stbl, alCons(alHead(bs), acc))
	}
}

// True for a typed `let` / `let*` / `par-let` binding `((name T ...) e)`: a proper 2-element list whose binder is `(symbol T ...)`.
func xaNtTypedBindP(b any) any {
	return alAnd(
		pairp(b),
		func() any {
			return alAnd(
				xaAsmProperListP(b),
				func() any {
					return alAnd(
						alEqual(xaListLen(b), 2),
						func() any {
							return alAnd(
								pairp(alHead(b)),
								func() any {
									return alAnd(
										xaAsmProperListP(alHead(b)),
										func() any {
											return ((xaListLen(alHead(b)) >= 2) && symbolp(alHead(alHead(b))) && (!(alHead(alHead(b)) == nil)))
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

// Rewrites one form: definitions, lambdas, typed bindings (`let`/`let*`/`par-let`/`bind`/`mv-let`) and struct/ADT fields get their type slots rewritten.
func xaNtRwExpr(e any, stbl any) any {
	hn := xaNtHeadName(e)
	if (pairp(e) == nil) {
		return e
	} else if alTruthy(xaStrIn(hn, "quote", "quasiquote")) {
		return e
	} else if (alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
		pairp(alTail(e)) &&
		pairp(alTail(alTail(e)))) {
		return alCons(alHead(e), alCons(nth(1, e), alCons(xaNtRwParams(nth(2, e), stbl, nil), xaNtRwTail(alTail(alTail(alTail(e))), stbl))))
	} else if (alEqual(hn, "lambda") && pairp(alTail(e)) && alTruthy(xaAsmProperListP(nth(1, e)))) {
		return alCons(alHead(e), alCons(xaNtRwParams(nth(1, e), stbl, nil), xaNtRwTail(alTail(alTail(e)), stbl)))
	} else if (alTruthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(alTail(e))) {
		return alCons(alHead(e), alCons(xaNtRwBinds(nth(1, e), stbl, nil), xaNtRwList(alTail(alTail(e)), stbl, nil)))
	} else if (alTruthy(xaStrIn(hn, "bind", "mv-let")) && pairp(alTail(e))) {
		return alCons(alHead(e), alCons(xaNtRwParams(nth(1, e), stbl, nil), xaNtRwList(alTail(alTail(e)), stbl, nil)))
	} else if (alTruthy(xaStrIn(hn, "struct", "defstruct")) && pairp(alTail(e)) && (xaNtCarrierP(e) == nil)) {
		return alCons(alHead(e), alCons(nth(1, e), xaNtRwParams(alTail(alTail(e)), stbl, nil)))
	} else if (alTruthy(xaStrIn(hn, "data", "defdata")) && pairp(alTail(e)) && alTruthy(xaAsmProperListP(e))) {
		return alCons(alHead(e), alCons(nth(1, e), xaNtRwVariants(alTail(alTail(e)), stbl, nil)))
	} else {
		return xaNtRwList(e, stbl, nil)
	}
}

// Rewrites the field types of ADT variants `(V f (g T) ...)` (bare or typed field specs, like struct fields).
func xaNtRwVariants(vs any, stbl any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(vs)) && alTruthy(xaAsmProperListP(alHead(vs)))) {
		return xaNtRwVariants(
			alTail(vs),
			stbl,
			alCons(alCons(alHead(alHead(vs)), xaNtRwVfields(alTail(alHead(vs)), stbl, nil)), acc),
		)
	} else {
		return xaNtRwVariants(alTail(vs), stbl, alCons(alHead(vs), acc))
	}
}

// Variant field entries: typed `(f T)` entries like struct fields, and positional `!N` / `&N` type symbols.
func xaNtRwVfields(fs any, stbl any, acc any) any {
	if (pairp(fs) == nil) {
		return xaRevPrepend(acc, fs)
	} else if (symbolp(alHead(fs)) &&
		(!(alHead(fs) == nil)) &&
		(alLen(alStr(alHead(fs))) > 1) &&
		(alEqual(alAt(alStr(alHead(fs)), 0), 33) || alEqual(alAt(alStr(alHead(fs)), 0), 38))) {
		return xaNtRwVfields(alTail(fs), stbl, alCons(xaNtRwType(alHead(fs), stbl), acc))
	} else {
		return xaNtRwVfields(alTail(fs), stbl, alCons(alHead(xaNtRwParams([]any{alHead(fs)}, stbl, nil)), acc))
	}
}

// Rewrites each form of a list, keeping an improper tail.
func xaNtRwList(xs any, stbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaRevPrepend(acc, xs)
	} else {
		return xaNtRwList(alTail(xs), stbl, alCons(xaNtRwExpr(alHead(xs), stbl), acc))
	}
}

// Rewrites top-level forms for newtype `!N`/`&N`/affine-`N` wrappers, auto-promoting bare 0-arity type
// fields on top-level non-carrier `struct`/`defstruct` and `data` declarations before rewriting their types.
func xaNtRwTopList(forms any, stbl any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if (pairp(forms) == nil) {
		return xaRevPrepend(acc, forms)
	} else {
		e := alHead(forms)
		hn := xaNtHeadName(e)
		ne := func() any {
			if (alTruthy(xaStrIn(hn, "struct", "defstruct")) &&
				pairp(alTail(e)) &&
				alTruthy(xaAsmProperListP(e)) &&
				(xaNtCarrierP(e) == nil)) {
				tpset := xaStrListToAvl(nth(2, xaParseTypeHdr(nth(1, e), "Struct error")), nil)
				fs := xaMacRewriteFieldsTypePromote(xaMacStructFieldsInWith(e, stbl, tpset), stbl, tpset, nil)
				return alCons(alHead(e), alCons(nth(1, e), xaNtRwParams(fs, stbl, nil)))
			} else if (alTruthy(xaStrIn(hn, "data", "defdata")) && pairp(alTail(e)) && alTruthy(xaAsmProperListP(e))) {
				tpset := xaStrListToAvl(nth(2, xaParseTypeHdr(nth(1, e), "Data error")), nil)
				return alCons(alHead(e), alCons(nth(1, e), xaNtRwTopVariants(alTail(alTail(e)), stbl, tpset, nil)))
			} else {
				return xaNtRwExpr(e, stbl)
			}
		}()
		return xaNtRwTopList(alTail(forms), stbl, alCons(ne, acc))
	}
}

// Rewrites top-level ADT variants, auto-promoting bare 0-arity type fields before newtype type rewriting.
func xaNtRwTopVariants(vs any, stbl any, tpset any, acc any) any {
	if (vs == nil) {
		return reverse(acc)
	} else if (pairp(vs) == nil) {
		return xaRevPrepend(acc, vs)
	} else if (pairp(alHead(vs)) && alTruthy(xaAsmProperListP(alHead(vs)))) {
		fs := xaMacRewriteFieldsTypePromote(alTail(alHead(vs)), stbl, tpset, nil)
		return xaNtRwTopVariants(
			alTail(vs),
			stbl,
			tpset,
			alCons(alCons(alHead(alHead(vs)), xaNtRwVfields(fs, stbl, nil)), acc),
		)
	} else {
		return xaNtRwTopVariants(alTail(vs), stbl, tpset, alCons(alHead(vs), acc))
	}
}

// Rewrites `!N`, `&N` and bare affine `N` in every type slot after newtype collection (fast no-op without newtypes).
func xaNtRwForms(forms any, stbl any) any {
	if (xaSbHasP(" ?nt", stbl) == nil) {
		return forms
	} else {
		return xaNtRwTopList(forms, stbl, nil)
	}
}

// Newtype name when `hn` is the field accessor of a borrowable newtype (an affine base, or a plain base with a
// borrowed form) in stypes `st`, else nil.
func xaNtAffineAccName(hn any, ns any, st any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(func() any {
		n := alHead(ns)
		m := xaSbGetVal(alCat(" ?ntmeta:", n), st)
		rep := xaNtRep(n, st)
		return alAnd(
			pairp(rep),
			func() any {
				return alAnd(
					pairp(m),
					func() any {
						return alAnd(
							alEqual(hn, alCat(n, alCat("-", nth(4, m)))),
							func() any {
								return alOr(nth(2, rep), func() any { return (!(xaNtAmpBase(alHead(rep)) == nil)) })
							},
						)
					},
				)
			},
		)
	}()) {
		return alHead(ns)
	} else {
		return xaNtAffineAccName(hn, alTail(ns), st)
	}
}

// True when `a` is one borrowable newtype field accessor call `(<n>-<field> x)` with exactly one operand and
// its head is not lexically shadowed in `vars`.
func xaNtProjStepP(a any, st any, vars any) any {
	return alAnd(
		pairp(a),
		func() any {
			return alAnd(
				symbolp(alHead(a)),
				func() any {
					return alAnd(
						(!(alHead(a) == nil)),
						func() any {
							return alAnd(
								pairp(alTail(a)),
								func() any {
									return alAnd(
										(alTail(alTail(a)) == nil),
										func() any {
											return func() any {
												s := alStr(alHead(a))
												low := stringDowncase(s)
												return ((xaSbHasP(s, vars) == nil) &&
													(xaSbHasP(low, vars) == nil) &&
													(!(xaNtAffineAccName(low, xaSbGetVal(" ?nt_names", st), st) == nil)))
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
}

// Variable projected by a chain of unshadowed borrowable newtype field accessors (`(names-val (hi-val h))` -> `h`),
// or nil.
func xaNtProjRoot(a any, st any, vars any) any {
	if (xaNtProjStepP(a, st, vars) == nil) {
		return nil
	} else if (symbolp(nth(1, a)) && (!(nth(1, a) == nil))) {
		return nth(1, a)
	} else {
		return xaNtProjRoot(nth(1, a), st, vars)
	}
}

// True when `a` is a chain of unshadowed borrowable newtype field accessors over one variable: in a borrow position
// (a read-only builtin operand) it projects that variable in borrow mode instead of consuming it.
func xaNtProjCallP(a any, st any, vars any) any {
	return (!(xaNtProjRoot(a, st, vars) == nil))
}

// Read-only builtin operands with unshadowed borrow-projecting accessor calls replaced by the variable they project.
func xaNtUnprojArgs(args any, st any, vars any, acc any) any {
	if ((st == nil) || (xaSbHasP(" ?nt", st) == nil)) {
		return args
	} else if (pairp(args) == nil) {
		return xaRevPrepend(acc, args)
	} else if alTruthy(xaNtProjCallP(alHead(args), st, vars)) {
		return xaNtUnprojArgs(alTail(args), st, vars, alCons(xaNtProjRoot(alHead(args), st, vars), acc))
	} else {
		return xaNtUnprojArgs(alTail(args), st, vars, alCons(alHead(args), acc))
	}
}

// Module qualification of a `!`- or `&`-prefixed type symbol: the name after the prefix is qualified like any type
// name (`!buf` -> `!bufs/buf` for an imported newtype), while builtin `!vec` / `&vec` forms are kept.
func xaNtModRwPrefixed(texpr any, tpset any, env any) any {
	s := alStr(texpr)
	rest := alSub(s, 1, alLen(s))
	q := func() any { if (alTruthy(xaTypeFbipBaseP(stringDowncase(rest))) || alEqual(stringDowncase(rest), "record")) { return nil }; return xaModRwSym(alSym(rest), tpset, true, env) }()
	if ((q == nil) || alEqual(alStr(q), rest)) {
		return texpr
	} else {
		return alSym(alCat(alSub(s, 0, 1), alStr(q)))
	}
}

