// [Alien pure view (go) | 213 fns, 0 structs | 1 effectful]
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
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
func alValues(xs ...any) []any { return xs }

// Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
func xaeT21aNtbaseTag() any {
	return nil
}

// True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`.
func xaeT21aNtbaseP(x any) bool {
	return (pairp(x) &&
		alEq(alHead(x), xaeT21aNtbaseTag) &&
		pairp(alTail(x)) &&
		(alTail(alTail(x)) == nil))
}

// True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`.
func xaeT21aCarrierR2P(r2 any) bool {
	return (pairp(r2) &&
		(alTail(r2) == nil) &&
		alTruthy(func() any {
			f0 := alHead(r2)
			return alAnd(
				pairp(f0),
				func() any {
					return alAnd(
						symbolp(alHead(f0)),
						func() any {
							return alAnd(
								(!(alHead(f0) == nil)),
								func() any {
									return alAnd(
										pairp(alTail(f0)),
										func() any {
											return alAnd((alTail(alTail(f0)) == nil), func() any { return xaeT21aNtbaseP(alHead(alTail(f0))) })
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

// True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`.
func xaeT21aCarrierArgsP(args any) bool {
	return (pairp(args) && alTruthy(xaeT21aCarrierR2P(alTail(args))))
}

// True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
func xaeT21aCarrierP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(f))), "struct") &&
		alTruthy(xaeT21aCarrierArgsP(alTail(f))))
}

// Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers.
func xaeT21aUnwrapCarrierR2(r2 any) any {
	f0 := alHead(r2)
	return []any{[]any{alHead(f0), alHead(alTail(alHead(alTail(f0))))}}
}

// Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier.
func xaeT21aPrescanCarrier(f any, nm string, tps any, smap any) any {
	if (!alTruthy(xaeT21aCarrierP(f))) {
		return smap
	} else {
		f0 := nth(2, f)
		field := alHead(f0)
		base := alHead(alTail(alHead(alTail(f0))))
		prev := alMapGetOr(smap, alSym("__nt_names"), nil)
		return alPut(alPut(smap, alSym(alCat("__nt_base:", nm)), []any{tps, base, field}), alSym("__nt_names"), alCons(nm, prev))
	}
}

// Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes.
// local
func xaeT21aValidSymP(s any) bool {
	if ((symbolp(s) == nil) || (s == nil) || alEq(s, true)) {
		return nil
	} else {
		low := stringDowncase(alStr(s))
		n := alLen(low)
		if (n == 0) {
			return nil
		} else if (alEqual(low, "nil") || alEqual(low, "t")) {
			return nil
		} else if ((alAt(low, 0) == 58) || (alAt(low, 0) == 33)) {
			return nil
		} else if (alEqual(low, "&rest") ||
			alEqual(low, "quote") ||
			alEqual(low, "quasiquote") ||
			alEqual(low, "unquote") ||
			alEqual(low, "unquote-splicing")) {
			return nil
		} else if (alTruthy(xaeStrPfxP(low, "__xa_")) ||
			alTruthy(xaeStrPfxP(low, "__xam_")) ||
			alTruthy(xaeStrPfxP(low, "xa-std-"))) {
			return nil
		} else {
			return true
		}
	}
}

// Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`).
// local
func xaeT21aValidBinderP(s any) bool {
	return (alTruthy(xaeT21aValidSymP(s)) && (stringFind(alStr(s), "/", 0) < 0))
}

// Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords.
// local
func xaeT21aValidTypeIdentP(s any) bool {
	return (alTruthy(xaeT21aValidBinderP(s)) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(s))
			return ((stringFind(low, "|", 0) >= 0) ||
				(stringFind(
					"|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|",
					alCat("|", low, "|"),
					0,
				) < 0))
		}()))
}

// Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases).
// local
func xaeT21aValidEffParamP(s any) bool {
	return (symbolp(s) &&
		(!(s == nil)) &&
		(!(alEq(s, true))) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(s))
			n := alLen(low)
			return alAnd(
				(n > 1),
				func() any {
					return alAnd(
						(alAt(low, 0) == 33),
						func() any {
							return alAnd(
								(stringFind(low, "/", 0) < 0),
								func() any {
									return func() any {
										tail := alSub(low, 1, n)
										return alAnd(
											(!(alEqual(tail, "pure"))),
											func() any {
												return alAnd(
													(!(alEqual(tail, "unique"))),
													func() any {
														return alAnd(
															(!alTruthy(xaeCapNameValidP(tail))),
															func() any {
																return alAnd(
																	(!alTruthy(xaeTypeFbipBaseP(tail))),
																	func() any {
																		return alAnd(
																			(!(alEqual(tail, "record"))),
																			func() any {
																				return alAnd((!(alEqual(tail, "strbuf"))), func() any { return xaeT21aValidBinderP(alSym(tail)) })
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
									}()
								},
							)
						},
					)
				},
			)
		}()))
}

// Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`).
// local
func xaeT21aValidTypeSymP(s any) bool {
	return (symbolp(s) &&
		(!(s == nil)) &&
		(!(alEq(s, true))) &&
		alTruthy(func() any {
			low := stringDowncase(alStr(s))
			n := alLen(low)
			return alAnd(
				(n > 0),
				func() any {
					return alAnd(
						(!(alEqual(low, "_"))),
						func() any {
							return alAnd(
								(!(alAt(low, 0) == 47)),
								func() any {
									return alAnd(
										(!(alAt(low, alWrap((n - 1))) == 47)),
										func() any {
											return func() any {
												if (alAt(low, 0) == 33) {
													return alAnd(
														(n > 1),
														func() any {
															return func() any {
																base := alSub(low, 1, n)
																p := tryParseLisp(base)
																return alAnd(
																	(!(alEqual(base, "_"))),
																	func() any {
																		return alAnd(
																			(!(alAt(base, 0) == 47)),
																			func() any {
																				return alAnd(
																					alEq(alAt(p, 0), alSym("ok")),
																					func() any {
																						return alAnd(
																							alEqual(alAt(p, 1), []any{alSym(base)}),
																							func() any {
																								return xaeT21aValidSymP(alSym(base))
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
												} else {
													return xaeT21aValidSymP(s)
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
		}()))
}

// Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name).
// local
func xaeT21aCheckTparams(ps any, seen any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		tp := alHead(ps)
		ok := alOr(xaeT21aValidTypeIdentP(tp), func() any { return xaeT21aValidEffParamP(tp) })
		low := func() any { if alTruthy(ok) { return stringDowncase(alStr(tp)) }; return xaeRaise(alCat("newtype: invalid type parameter ", xaeFormatSexp(tp))) }()
		if alHas(seen, low) {
			return xaeRaise(alCat("newtype: duplicate type parameter ", xaeFormatSexp(tp)))
		} else {
			return xaeT21aCheckTparams(alTail(ps), alPut(seen, low, true), alCons(low, acc))
		}
	}
}

// Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names.
// local
func xaeT21aCheckHdr(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil))) {
		if alTruthy(xaeT21aValidTypeIdentP(hdr)) {
			return nil
		} else {
			return xaeRaise(alCat("newtype: invalid type name ", xaeFormatSexp(hdr)))
		}
	} else if (pairp(hdr) && alTruthy(xaeProperListP(hdr)) && alTruthy(xaeT21aValidTypeIdentP(alHead(hdr)))) {
		if pairp(alTail(hdr)) {
			return xaeT21aCheckTparams(
				alTail(hdr),
				alPut(map[any]any{}, stringDowncase(alStr(alHead(hdr))), true),
				nil,
			)
		} else {
			return xaeRaise(alCat("newtype: generic type header expects at least 1 type parameter ", xaeFormatSexp(hdr)))
		}
	} else {
		return xaeRaise(alCat("newtype: invalid type header ", xaeFormatSexp(hdr)))
	}
}

// Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`.
// local
func xaeT21aChkLenExpr(e any, tpset any) bool {
	if (symbolp(e) && (!(e == nil))) {
		low := stringDowncase(alStr(e))
		if alHas(tpset, low) {
			return xaeRaise(alCat("newtype: length parameter ", low, " is not supported in a newtype header"))
		} else {
			return true
		}
	} else if pairp(e) {
		xaeT21aChkLenExpr(alHead(e), tpset)
		return xaeT21aChkLenExpr(alTail(e), tpset)
	} else {
		return true
	}
}

// Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17).
// local
func xaeT21aChkNoLenParam(ty any, tpset any) bool {
	if (!(pairp(ty) && alTruthy(xaeProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return true
	} else {
		hs := xaeUnbangTypeStr(alHead(ty))
		args := alTail(ty)
		n := xaeProperListLenLoop(args, 0)
		if ((alEqual(hs, "vec") || alEqual(hs, "vector")) && (n == 2)) {
			xaeT21aChkNoLenParam(alHead(args), tpset)
			return xaeT21aChkLenExpr(alHead(alTail(args)), tpset)
		} else if (alTruthy(xaeTypedVecHeadP(hs)) && (n == 1)) {
			return xaeT21aChkLenExpr(alHead(args), tpset)
		} else {
			return xaeT21aChkNoLenList(args, tpset)
		}
	}
}

// Helper walking child type expressions for `xae-t21a-chk-no-len-param`.
// local
func xaeT21aChkNoLenList(xs any, tpset any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		xaeT21aChkNoLenParam(alHead(xs), tpset)
		return xaeT21aChkNoLenList(alTail(xs), tpset)
	}
}

// Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`.
// local
func xaeT21aDesugarOne(f any) any {
	if ((!alTruthy(xaeProperListP(f))) || (!pairp(alTail(f))) || (!pairp(alTail(alTail(f))))) {
		return xaeRaise("newtype: expected (newtype Name BaseType [field-name])")
	} else {
		hdr := alHead(alTail(f))
		base := nth(2, f)
		rest := alTail(alTail(alTail(f)))
		tps := xaeT21aCheckHdr(hdr)
		_bt := func() any {
			if (alTruthy(xaeT21aValidTypeSymP(base)) ||
				(pairp(base) &&
					alTruthy(xaeProperListP(base)) &&
					alTruthy(xaeT21aValidTypeSymP(alHead(base))) &&
					pairp(alTail(base)))) {
				return true
			} else {
				return xaeRaise(alCat("newtype: invalid base type ", xaeFormatSexp(base)))
			}
		}()
		field := func() any {
			if (rest == nil) {
				return alSym("val")
			} else if (pairp(rest) && (alTail(rest) == nil)) {
				fn := alHead(rest)
				if (alTruthy(xaeT21aValidBinderP(fn)) &&
					(!(alEqual(alStr(fn), "_"))) &&
					(!(alEqual(stringDowncase(alStr(fn)), "p")))) {
					return fn
				} else {
					return xaeRaise(alCat("newtype: invalid field name ", xaeFormatSexp(fn)))
				}
			} else {
				return xaeRaise("newtype: expected (newtype Name BaseType [field-name])")
			}
		}()
		_nl := func() any { if (tps == nil) { return true }; return xaeT21aChkNoLenParam(base, xaeTparamSet(tps, map[any]any{})) }()
		return []any{alSym("struct"), hdr, []any{field, []any{xaeT21aNtbaseTag, base}}}
	}
}

// True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`.
// local
func xaeT21aNewtypeHeadP(hd any, maliases any) bool {
	return (symbolp(hd) &&
		(!(hd == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(hd))
			return (alEqual(s, "newtype") ||
				((alLen(s) > 8) &&
					alEqual(alSub(s, alWrap((alLen(s) - 8)), alLen(s)), "/newtype") &&
					alHas(maliases, alSub(s, 0, alWrap((alLen(s) - 8))))))
		}()))
}

// True when `forms` defines an explicit `(module macros ...)` declaration.
// local
func xaeT21aHasMacrosModP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			(!(alHead(alTail(f)) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(f)))), "macros")) {
			return true
		} else {
			return xaeT21aHasMacrosModP(alTail(forms))
		}
	}
}

// Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`.
// local
func xaeT21aParseMacrosImport(f any) any {
	if (pairp(f) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(f))), "import") &&
		pairp(alTail(f)) &&
		symbolp(alHead(alTail(f))) &&
		(!(alHead(alTail(f)) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(alTail(f)))), "macros") &&
		alTruthy(xaeProperListP(f))) {
		return alCons(true, xaeT21aFindAsAlias(alTail(alTail(f))))
	} else {
		return alCons(nil, nil)
	}
}

// Scan import option list for `:as <sym>` and return the lowercased alias string or nil.
// local
func xaeT21aFindAsAlias(opts any) any {
	if (!pairp(opts)) {
		return nil
	} else if (symbolp(alHead(opts)) &&
		(!(alHead(opts) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(opts))), ":as") &&
		pairp(alTail(opts)) &&
		symbolp(alHead(alTail(opts))) &&
		(!(alHead(alTail(opts)) == nil))) {
		return stringDowncase(alStr(alHead(alTail(opts))))
	} else {
		return xaeT21aFindAsAlias(alTail(opts))
	}
}

// Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`.
// local
func xaeT21aChkNestedBnds(bnds any, maliases any) bool {
	if (!pairp(bnds)) {
		return true
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			xaeT21aChkNestedList(alTail(b), maliases)
		} else {
			_ = true
		}
		return xaeT21aChkNestedBnds(alTail(bnds), maliases)
	}
}

// Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
// while allowing binders, parameters, and 1-arg forms named `newtype`.
// local
func xaeT21aChkNested(e any, maliases any) bool {
	if (!pairp(e)) {
		return true
	} else {
		hd := alHead(e)
		if (symbolp(hd) && (!(hd == nil))) {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") ||
				alEqual(hn, "quasiquote") ||
				alEqual(hn, "__xa_vec_lit") ||
				alEqual(hn, "defmacro") ||
				alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				return true
			} else if ((alEqual(hn, "def") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "defun-local")) &&
				pairp(alTail(e)) &&
				pairp(alTail(alTail(e)))) {
				return xaeT21aChkNestedList(alTail(alTail(alTail(e))), maliases)
			} else if (alEqual(hn, "lambda") && pairp(alTail(e))) {
				return xaeT21aChkNestedList(alTail(alTail(e)), maliases)
			} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(alTail(e))) {
				xaeT21aChkNestedBnds(alHead(alTail(e)), maliases)
				return xaeT21aChkNestedList(alTail(alTail(e)), maliases)
			} else if (alTruthy(xaeT21aNewtypeHeadP(hd, maliases)) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
				return xaeRaise("newtype: a newtype declaration is only allowed at top level or directly inside a module")
			} else {
				return xaeT21aChkNestedList(alTail(e), maliases)
			}
		} else {
			xaeT21aChkNested(hd, maliases)
			return xaeT21aChkNestedList(alTail(e), maliases)
		}
	}
}

// Walk a list of sub-expressions for `xae-t21a-chk-nested`.
// local
func xaeT21aChkNestedList(xs any, maliases any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		xaeT21aChkNested(alHead(xs), maliases)
		return xaeT21aChkNestedList(alTail(xs), maliases)
	}
}

// Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`.
// local
func xaeT21aDesugarScope(forms any, maliases any, hasMm bool, inMod bool, acc any, found bool) (any, any) {
	if (!pairp(forms)) {
		return reverse(acc), found
	} else {
		f := alHead(forms)
		if (!pairp(f)) {
			return xaeT21aDesugarScope(alTail(forms), maliases, hasMm, inMod, alCons(f, acc), found)
		} else if alTruthy(xaeT21aNewtypeHeadP(alHead(f), maliases)) {
			return xaeT21aDesugarScope(
				alTail(forms),
				maliases,
				hasMm,
				inMod,
				alCons(xaeT21aDesugarOne(f), acc),
				true,
			)
		} else if ((!alTruthy(inMod)) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			alTruthy(xaeProperListP(f))) {
			mbody, mfound := xaeT21aDesugarScope(
	alTail(alTail(f)),
	alPut(map[any]any{}, "macros", true),
	hasMm,
	true,
	nil,
	nil,
)
			mbody2 := func() any { if (alTruthy(mfound) && (!alTruthy(hasMm))) { return xaeT21aStripMacrosImports(mbody, nil) }; return mbody }()
			return xaeT21aDesugarScope(
				alTail(forms),
				maliases,
				hasMm,
				inMod,
				alCons(alCons(alHead(f), alCons(alHead(alTail(f)), mbody2)), acc),
				alOr(found, func() any { return mfound }),
			)
		} else {
			mi := xaeT21aParseMacrosImport(f)
			if alTruthy(alHead(mi)) {
				ma2 := func() any { if (alTail(mi) == nil) { return maliases }; return alPut(maliases, alTail(mi), true) }()
				return xaeT21aDesugarScope(alTail(forms), ma2, hasMm, inMod, alCons(f, acc), found)
			} else {
				xaeT21aChkNested(f, maliases)
				return xaeT21aDesugarScope(alTail(forms), maliases, hasMm, inMod, alCons(f, acc), found)
			}
		}
	}
}

// Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used.
// local
func xaeT21aStripMacrosImports(forms any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		mi := xaeT21aParseMacrosImport(alHead(forms))
		return xaeT21aStripMacrosImports(
			alTail(forms),
			func() any { if alTruthy(alHead(mi)) { return acc }; return alCons(alHead(forms), acc) }(),
		)
	}
}

// Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules.
func xaeT21aDesugarForms(forms any) any {
	hasMm := xaeT21aHasMacrosModP(forms)
	out, found := xaeT21aDesugarScope(forms, alPut(map[any]any{}, "macros", true), hasMm, nil, nil, nil)
	if (alTruthy(found) && (!alTruthy(hasMm))) {
		return xaeT21aStripMacrosImports(out, nil)
	} else {
		return out
	}
}

// Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype.
// local
func xaeT21aBaseTarget(ty any, tpset any, smap any, depth int64) any {
	if (depth > 32) {
		return nil
	} else if (symbolp(ty) && (!(ty == nil))) {
		s := xaeUnbangTypeStr(ty)
		if alHas(tpset, s) {
			return nil
		} else if alHas(smap, alSym(alCat("__nt_base:", s))) {
			return s
		} else if (!(xaeLookupAlias(s, smap) == nil)) {
			ar := xaeLookupAlias(s, smap)
			if (alAt(ar, 0) == nil) {
				return xaeT21aBaseTarget(alAt(ar, 1), map[any]any{}, smap, alWrap((depth + 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		hs := xaeUnbangTypeStr(alHead(ty))
		if alHas(smap, alSym(alCat("__nt_base:", hs))) {
			return hs
		} else if alTruthy(xaeT12RefineP(ty, smap, tpset)) {
			return xaeT21aBaseTarget(alHead(ty), tpset, smap, alWrap((depth + 1)))
		} else if (!(xaeLookupAlias(hs, smap) == nil)) {
			ar := xaeLookupAlias(hs, smap)
			return xaeT21aBaseTarget(
				alAt(ar, 1),
				xaeTparamSet(alAt(ar, 0), map[any]any{}),
				smap,
				alWrap((depth + 1)),
			)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`.
// local
func xaeT21aCycleSlice(path XaeStrList, target string) XaeStrList {
	if (!pairp(path)) {
		return []any{target}
	} else if alEqual(alHead(path), target) {
		return append(path, []any{target})
	} else {
		return xaeT21aCycleSlice(alTail(path), target)
	}
}

// True when `target` already appears in `path`.
// local
func xaeT21aInPathP(path XaeStrList, target string) bool {
	return (pairp(path) &&
		(alEqual(alHead(path), target) || alTruthy(xaeT21aInPathP(alTail(path), target))))
}

// Follow newtype base links from `nm`, raising message 16 on any cycle.
// local
func xaeT21aCheckOneCycle(nm string, path XaeStrList, smap any) bool {
	rec := alGet(smap, alSym(alCat("__nt_base:", nm)))
	if (rec == nil) {
		return true
	} else {
		tpset := xaeTparamSet(alAt(rec, 0), map[any]any{})
		nxt := xaeT21aBaseTarget(alAt(rec, 1), tpset, smap, 0)
		if (nxt == nil) {
			return true
		} else if alTruthy(xaeT21aInPathP(path, nxt)) {
			return xaeRaise(alCat("newtype: cyclic newtype definition ", stringJoin(xaeT21aCycleSlice(path, nxt), " -> ")))
		} else {
			return xaeT21aCheckOneCycle(nxt, append(path, []any{nxt}), smap)
		}
	}
}

// True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
// type aliases of each base expanded as the compiler expands them before it collects newtype bases.
// local
func xaeT21aBaseAffineP(ty any, tpset any, smap any, depth int64) bool {
	if (depth > 32) {
		return nil
	} else {
		ex := xaeT21aUnwrapNt(xaeT21aTaExp(ty, tpset, map[any]any{}, nil, smap, 0), tpset, smap)
		hd := func() any {
			if (symbolp(ex) && (!(ex == nil))) {
				return ex
			} else if (pairp(ex) && symbolp(alHead(ex)) && (!(alHead(ex) == nil))) {
				return alHead(ex)
			} else {
				return nil
			}
		}()
		s := func() any { if (hd == nil) { return "" }; return stringDowncase(alStr(hd)) }()
		if (hd == nil) {
			return nil
		} else if alTruthy(xaeSymBangP(hd)) {
			return true
		} else if (symbolp(ex) && alHas(tpset, s)) {
			return nil
		} else if alHas(smap, alSym(alCat("__nt_base:", s))) {
			rec := alGet(smap, alSym(alCat("__nt_base:", s)))
			return xaeT21aBaseAffineP(
				alAt(rec, 1),
				xaeTparamSet(alAt(rec, 0), map[any]any{}),
				smap,
				alWrap((depth + 1)),
			)
		} else {
			return nil
		}
	}
}

// The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
// shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
// local
func xaeT21aUnwrapNt(ty any, tpset any, smap any) any {
	if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "struct") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(alHead(alTail(ty))) &&
		(!(alHead(alTail(ty)) == nil))) {
		s := stringDowncase(alStr(alHead(alTail(ty))))
		if (alHas(smap, alSym(alCat("__nt_base:", s))) && (!(alHas(tpset, s)))) {
			return alHead(alTail(ty))
		} else {
			return ty
		}
	} else {
		return ty
	}
}

// Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
// (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
// body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
// `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
// local
func xaeT21aTaExp(ty any, tpset any, sub any, inbody bool, smap any, depth int64) any {
	if (depth > 32) {
		return ty
	} else if (symbolp(ty) && (!(ty == nil))) {
		s := stringDowncase(alStr(ty))
		ar := func() any { if (alHas(sub, s) || alHas(tpset, s)) { return nil }; return xaeLookupAlias(s, smap) }()
		if alHas(sub, s) {
			return alGet(sub, s)
		} else if alHas(tpset, s) {
			return ty
		} else if ((!(ar == nil)) && (alAt(ar, 0) == nil)) {
			return xaeT21aTaExp(alAt(ar, 1), map[any]any{}, map[any]any{}, true, smap, alWrap((depth + 1)))
		} else if (alTruthy(inbody) && (ar == nil) && alEqual(xaeLookupTdeclArity(s, smap), 0)) {
			return []any{alSym("struct"), ty}
		} else {
			return ty
		}
	} else if (pairp(ty) && alTruthy(xaeProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		hs := stringDowncase(alStr(alHead(ty)))
		if (alEqual(hs, "struct") || alEqual(hs, "quote")) {
			return ty
		} else {
			ar := xaeLookupAlias(hs, smap)
			args := xaeT21aTaExpList(alTail(ty), tpset, sub, inbody, smap, depth, nil)
			if ((!(ar == nil)) && (xaeProperListLenLoop(alAt(ar, 0), 0) == xaeProperListLenLoop(args, 0))) {
				return xaeT21aTaExp(
					alAt(ar, 1),
					map[any]any{},
					xaeT15rZipMap(alAt(ar, 0), args, map[any]any{}),
					true,
					smap,
					alWrap((depth + 1)),
				)
			} else {
				return alCons(alHead(ty), args)
			}
		}
	} else {
		return ty
	}
}

// Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order.
// local
func xaeT21aTaExpList(ts any, tpset any, sub any, inbody bool, smap any, depth int64, acc any) any {
	if (!pairp(ts)) {
		return reverse(acc)
	} else {
		return xaeT21aTaExpList(
			alTail(ts),
			tpset,
			sub,
			inbody,
			smap,
			depth,
			alCons(xaeT21aTaExp(alHead(ts), tpset, sub, inbody, smap, alWrap((depth + 1))), acc),
		)
	}
}

// Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks).
// local
func xaeT21aEraseOne(nm string, smap any) any {
	ek := alSym(alCat("__nt_erased:", nm))
	if alHas(smap, ek) {
		return smap
	} else {
		rec := alGet(smap, alSym(alCat("__nt_base:", nm)))
		if (rec == nil) {
			return smap
		} else {
			tpset := xaeTparamSet(alAt(rec, 0), map[any]any{})
			base := alAt(rec, 1)
			nxt := xaeT21aBaseTarget(base, tpset, smap, 0)
			sm1 := func() any { if (nxt == nil) { return smap }; return xaeT21aEraseOne(nxt, smap) }()
			pt := xaeNormType(base, tpset, sm1)
			aff := xaeT21aBaseAffineP(base, tpset, sm1, 0)
			return alPut(alPut(sm1, ek, pt), alSym(alCat("__nt_affine:", nm)), aff)
		}
	}
}

// Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`.
func xaeT21aFinalizePrescan(ntNames any, smap any) any {
	if (ntNames == nil) {
		return smap
	} else {
		_chk := xaeT21aCheckCyclesAll(ntNames, smap)
		return xaeT21aEraseAll(ntNames, smap)
	}
}

// Helper running cycle detection over all prescanned newtype names.
// local
func xaeT21aCheckCyclesAll(nms any, smap any) bool {
	if (!pairp(nms)) {
		return true
	} else {
		xaeT21aCheckOneCycle(alHead(nms), []any{alHead(nms)}, smap)
		return xaeT21aCheckCyclesAll(alTail(nms), smap)
	}
}

// Helper computing erased runtime descriptors for all prescanned newtype names.
// local
func xaeT21aEraseAll(nms any, smap any) any {
	if (!pairp(nms)) {
		return smap
	} else {
		return xaeT21aEraseAll(alTail(nms), xaeT21aEraseOne(alHead(nms), smap))
	}
}

// True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`.
func xaeT21aSymAmpP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return ((alLen(s) > 1) && (alAt(s, 0) == 38) && (!(alEqual(s, "&rest"))) && (!(alEqual(s, "&open"))))
		}()))
}

// True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`.
func xaeT21aQualNtHeadP(hd any, smap any) bool {
	return ((alTruthy(xaeSymBangP(hd)) || alTruthy(xaeT21aSymAmpP(hd))) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(hd))
			return ((alLen(s) > 1) && alHas(smap, alSym(alCat("__nt_erased:", alSub(s, 1, alLen(s))))))
		}()))
}

// Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15.
func xaeT21aErasedName(nm string, smap any) string {
	pt := alGet(smap, alSym(alCat("__nt_erased:", nm)))
	if alEqual(pt, 1) {
		return "i64"
	} else if alEqual(pt, 0) {
		return "any"
	} else if pairp(pt) {
		if alTruthy(xaeOrPtP(pt)) {
			return "or"
		} else if alTruthy(xaeOptPtP(pt)) {
			return "?"
		} else {
			return alStr(alHead(pt))
		}
	} else if stringp(pt) {
		if alTruthy(xaeStrPfxP(pt, "opt:")) {
			return alCat("(? ", alSub(pt, 4, alLen(pt)), ")")
		} else if alTruthy(xaeStrPfxP(pt, "tup:")) {
			return "tuple"
		} else if alTruthy(xaeStrPfxP(pt, "sym:")) {
			return alCat("'", alSub(pt, 4, alLen(pt)))
		} else {
			return pt
		}
	} else {
		return "any"
	}
}

// Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base.
// local
func xaeT21aRaiseBadQual(isAmp bool, tail string, smap any) any {
	bn := xaeT21aErasedName(tail, smap)
	if alTruthy(isAmp) {
		return xaeRaise(alCat("Type error: &", tail, " is not a borrow type: newtype ", tail, " erases to ", bn, ", which has no borrowed form"))
	} else {
		return xaeRaise(alCat("Type error: !", tail, " is not a unique type: newtype ", tail, " erases to ", bn, ", which has no unique form"))
	}
}

// Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity.
func xaeT21aValidateQualSym(isAmp bool, tail string, smap any, intarg any) bool {
	if ((!alTruthy(isAmp)) && alTruthy(intarg)) {
		return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
	} else if (alTruthy(isAmp) && alTruthy(intarg)) {
		return xaeRaise(alCat("Type error: unknown type &", tail))
	} else if (!(alTruthy(xaeT21aQualNtOkP(isAmp, tail, smap)))) {
		return xaeT21aRaiseBadQual(isAmp, tail, smap)
	} else {
		ar := xaeLookupTdeclArity(tail, smap)
		if ((!(ar == nil)) && (ar == 0)) {
			return true
		} else {
			return xaeRaise(alCat("Type error: type ", tail, " expects ", alStr(ar), func() any { if (ar == 1) { return " type argument, got 0" }; return " type arguments, got 0" }()))
		}
	}
}

// Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args.
func xaeT21aValidateQualApp(isAmp bool, tail string, args any, smap any, tpset any, effset any, intarg any) bool {
	if ((!alTruthy(isAmp)) && alTruthy(intarg)) {
		return xaeRaise("Type error: uniqueness annotation ! is only allowed at top level")
	} else if (alTruthy(isAmp) && alTruthy(intarg)) {
		return xaeRaise(alCat("Type error: unknown parameterized type &", tail))
	} else if (!(alTruthy(xaeT21aQualNtOkP(isAmp, tail, smap)))) {
		return xaeT21aRaiseBadQual(isAmp, tail, smap)
	} else {
		ar := xaeLookupTdeclArity(tail, smap)
		n := xaeProperListLenLoop(args, 0)
		if ((ar == nil) || (!(n == ar))) {
			return xaeRaise(alCat("Type error: type ", tail, " expects ", alStr(ar), func() any { if (ar == 1) { return " type argument, got " }; return " type arguments, got " }(), alStr(n)))
		} else {
			return xaeValidateTargListPos(args, xaeLookupTdeclParams(tail, smap), nil, tail, smap, tpset, effset)
		}
	}
}

// Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names.
func xaeT21aModRwQualSym(texpr any, tpset any, env any) any {
	s := alStr(texpr)
	low := stringDowncase(s)
	n := alLen(s)
	if ((n <= 1) || alHas(tpset, low)) {
		return texpr
	} else {
		pfx := alSub(s, 0, 1)
		tail := alSub(s, 1, n)
		tlow := alSub(low, 1, n)
		if (alTruthy(xaeTypeFbipBaseP(tlow)) ||
			alEqual(tlow, "record") ||
			alEqual(tlow, "strbuf") ||
			alEqual(tlow, "rest") ||
			alEqual(tlow, "open") ||
			alEqual(tlow, "pure") ||
			alTruthy(xaeCapNameValidP(tlow))) {
			return texpr
		} else {
			rw := xaeModRwSym(alSym(tail), tpset, true, env)
			if alEqual(stringDowncase(alStr(rw)), tlow) {
				return texpr
			} else {
				return alSym(alCat(pfx, alStr(rw)))
			}
		}
	}
}

// Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`.
func xaeT21aExtractBindLhs(lhs any, smap any) any {
	if symbolp(lhs) {
		return lhs
	} else if (pairp(lhs) && symbolp(alHead(lhs)) && pairp(alTail(lhs)) && (alTail(alTail(lhs)) == nil)) {
		ty := alHead(alTail(lhs))
		if ((symbolp(ty) && alTruthy(xaeT21aQualNtHeadP(ty, smap))) ||
			(pairp(ty) && symbolp(alHead(ty)) && alTruthy(xaeT21aQualNtHeadP(alHead(ty), smap)))) {
			return alHead(lhs)
		} else {
			return xaeExtractBindLhs(lhs)
		}
	} else {
		return nil
	}
}

// True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type.
func xaeT21aBangNtOkP(s string, smap any) bool {
	if (!(alHas(smap, alSym(alCat("__nt_erased:", s))))) {
		return nil
	} else {
		pt := alGet(smap, alSym(alCat("__nt_erased:", s)))
		return (stringp(pt) &&
			(alTruthy(xaeTypeFbipBaseP(pt)) ||
				alEqual(pt, "strbuf") ||
				alTruthy(xaeStrPfxP(pt, "rec:")) ||
				alTruthy(xaeStrPfxP(pt, "vecn:")) ||
				alTruthy(xaeStrPfxP(pt, "i64vn:")) ||
				alTruthy(xaeStrPfxP(pt, "f64vn:")) ||
				alTruthy(xaeStrPfxP(pt, "f32vn:")) ||
				alTruthy(xaeStrPfxP(pt, "i32vn:")) ||
				alTruthy(xaeStrPfxP(pt, "u8vn:"))))
	}
}

// True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
// is admissible for newtype `s`, matching the compiler's messages 14 and 15.
func xaeT21aQualNtOkP(isAmp bool, s string, smap any) bool {
	return (alTruthy(xaeT21aBangNtOkP(s, smap)) &&
		(alTruthy(isAmp) || (!(alMapGetOr(smap, alSym(alCat("__nt_affine:", s)), nil) == nil))))
}

// True when lowercase name `low` is a declared newtype in `smap`.
func xaeT21aIsNewtypeP(low string, smap any) bool {
	return alHas(smap, alSym(alCat("__nt_erased:", low)))
}

// Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
// (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
func xaeT21aTypePatTest(low string, val any, smap any) bool {
	pt := alGet(smap, alSym(alCat("__nt_erased:", low)))
	if (alEqual(pt, "bool") || alEqual(pt, "opt:bool")) {
		return (alEq(val, true) || (val == nil))
	} else {
		return xaeTypeOkP(pt, val, smap)
	}
}

// Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test.
// !caps: (!io !fs !net !exec !actors !jit !try)
func xaeT21aEvalNtOkP(args any, lenv any, genv any, d int64) (any, any) {
	v, ng1 := xaeEvalNtD(alHead(alTail(args)), lenv, genv, d)
	return xaeTypeOkP(alHead(args), v, xaeGenvStructs(ng1)), ng1
}

// Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers.
func xaeT21aEvalNewtype(args any, genv any) (any, any) {
	hinfo := xaeParseTypeHdr(alHead(args), "Struct error")
	nstr := alAt(hinfo, 0)
	_dchk := xaeChkStructRedecl(nstr, xaeGenvStructs(genv))
	ntparams := alAt(hinfo, 1)
	tparams := alAt(hinfo, 2)
	tpset := xaeTparamSet(tparams, map[any]any{})
	sname := alSym(nstr)
	f0 := alHead(alTail(args))
	fieldSym := alHead(f0)
	fstr := stringDowncase(alStr(fieldSym))
	base := alHead(alTail(alHead(alTail(f0))))
	smap := xaeGenvStructs(genv)
	smap0 := xaeSmapAddAllTparams(
		alPut(alPut(alPut(smap, alSym(alCat("__typ_decl:", nstr)), ntparams), alSym(alCat("__typ_params:", nstr)), tparams), alSym(alCat("__stype:", nstr)), true),
		tparams,
	)
	rawFields := []any{[]any{fieldSym, base}}
	_vbase := xaeStripParamTypes(rawFields, "newtype", smap0, tpset)
	basePt := func() any { if alHas(smap0, alSym(alCat("__nt_erased:", nstr))) { return alGet(smap0, alSym(alCat("__nt_erased:", nstr))) }; return xaeNormType(base, tpset, smap0) }()
	isAff := alMapGetOr(smap0, alSym(alCat("__nt_affine:", nstr)), xaeT21aBaseAffineP(base, tpset, smap0, 0))
	freqs := xaeT12FieldReqs(rawFields, []any{fieldSym}, smap0, tpset)
	fupds := xaeT12FieldUpdReqs(rawFields, smap0, tpset)
	fens := xaeT12PredsFor(base, smap0, tpset, alSym("result"))
	tsc := xaeT12Tscope(tpset)
	mp := xaeSplitModPrefix(nstr)
	mksym := alSym(alCat(alHead(mp), "make-", alTail(mp)))
	accsym := alSym(alCat(nstr, "-", fstr))
	updsym := alSym(alCat(nstr, "-with-", fstr))
	predsym := alSym(alCat(nstr, "-p"))
	_rm := xaeChkReservedName(mksym)
	_ra := xaeChkReservedName(accsym)
	_ru := xaeChkReservedName(updsym)
	_rp := xaeChkReservedName(predsym)
	g1 := xaeGenvWithStructs(genv, smap0)
	g2 := xaeEnvDefineGlobal(
		mksym,
		xaeMakeCloT(
			[]any{fieldSym},
			[]any{fieldSym},
			tsc,
			g1,
			alStr(mksym),
			freqs,
			nil,
			nil,
			xaeOptPts([]any{basePt}),
			nil,
		),
		g1,
	)
	g3 := xaeEnvDefineGlobal(
		accsym,
		xaeMakeCloT(
			[]any{alSym("__xa_sv")},
			[]any{alSym("__xa_sv")},
			tsc,
			g2,
			alStr(accsym),
			nil,
			fens,
			nil,
			xaeOptPts([]any{basePt}),
			nil,
		),
		g2,
	)
	g4 := xaeEnvDefineGlobal(
		updsym,
		xaeMakeCloT(
			[]any{alSym("__xa_sv"), alSym("__xa_snv")},
			[]any{alSym("__xa_snv")},
			tsc,
			g3,
			alStr(updsym),
			func() any { if pairp(fupds) { return alHead(fupds) }; return nil }(),
			nil,
			nil,
			xaeOptPts([]any{basePt, basePt}),
			nil,
		),
		g3,
	)
	g5 := func() any {
		if alTruthy(isAff) {
			return g4
		} else {
			return xaeEnvDefineGlobal(
				predsym,
				xaeMakeClo(
					[]any{alSym("v")},
					[]any{[]any{alSym("__xae_b_nt_ok_p"), basePt, alSym("v")}},
					nil,
					g4,
					alStr(predsym),
				),
				g4,
			)
		}
	}()
	return sname, g5
}

// Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
// newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
// local
func xaeT21aHelperNames(nm string, smap any) any {
	rec := alGet(smap, alSym(alCat("__nt_base:", nm)))
	if (rec == nil) {
		return nil
	} else {
		fstr := stringDowncase(alStr(alAt(rec, 2)))
		mp := xaeSplitModPrefix(nm)
		tl := []any{alCat(nm, "-", fstr), alCat(nm, "-with-", fstr)}
		return alCons(alCat(alHead(mp), "make-", alTail(mp)), func() any { if alTruthy(alGet(smap, alSym(alCat("__nt_affine:", nm)))) { return tl }; return alCons(alCat(nm, "-p"), tl) }())
	}
}

// Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`.
// local
func xaeT21aHelperClash(h string, nm string) any {
	return xaeRaise(alCat("newtype: helper ", h, " of newtype ", nm, " collides with another definition of ", h, " in this unit"))
}

// Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
// of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
// local
func xaeT21aHelperPut(hs any, nm string, hm any) any {
	if (!pairp(hs)) {
		return hm
	} else if alHas(hm, alHead(hs)) {
		return xaeT21aHelperClash(alHead(hs), nm)
	} else {
		return xaeT21aHelperPut(alTail(hs), nm, alPut(hm, alHead(hs), nm))
	}
}

// Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
// newtype is the duplicate type evaluation reports.
// local
func xaeT21aHelperMap(nms any, smap any, hm any, seen any) any {
	if (!pairp(nms)) {
		return hm
	} else if alHas(seen, alHead(nms)) {
		return xaeT21aHelperMap(alTail(nms), smap, hm, seen)
	} else {
		return xaeT21aHelperMap(
			alTail(nms),
			smap,
			xaeT21aHelperPut(xaeT21aHelperNames(alHead(nms), smap), alHead(nms), hm),
			alPut(seen, alHead(nms), true),
		)
	}
}

// Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none.
// local
func xaeT21aSpecName(spec any) string {
	x := func() any { if pairp(spec) { return alHead(spec) }; return spec }()
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return ""
	}
}

// Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`.
// local
func xaeT21aFieldNames(s string, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fnm := xaeT21aSpecName(alHead(fields))
		return xaeT21aFieldNames(
			s,
			alTail(fields),
			func() any { if alEqual(fnm, "") { return acc }; return alCons(alCat(s, "-with-", fnm), alCons(alCat(s, "-", fnm), acc)) }(),
		)
	}
}

// Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`.
// local
func xaeT21aVariantNames(vars any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		v := alHead(vars)
		vn := xaeT21aSpecName(v)
		return xaeT21aVariantNames(
			alTail(vars),
			func() any {
				if alEqual(vn, "") {
					return acc
				} else {
					return xaeT21aVfieldNames(
						vn,
						func() any { if pairp(v) { return alTail(v) }; return nil }(),
						alCons(alCat(vn, "-p"), alCons(vn, acc)),
					)
				}
			}(),
		)
	}
}

// Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`.
// local
func xaeT21aVfieldNames(v string, fields any, acc any) any {
	if (!pairp(fields)) {
		return acc
	} else {
		fnm := xaeT21aSpecName(alHead(fields))
		return xaeT21aVfieldNames(
			v,
			alTail(fields),
			func() any { if alEqual(fnm, "") { return acc }; return alCons(alCat(v, "-", fnm), acc) }(),
		)
	}
}

// Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
// `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
// accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
// parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
// local
func xaeT21aDeclNames(hn string, f any, smap any) any {
	hdr := alHead(alTail(f))
	h := xaeDefHdrName(hdr)
	nm := func() any { if (h == nil) { return "" }; return stringDowncase(alStr(h)) }()
	if (alEqual(nm, "") || (!(alGet(smap, alSym(alCat("__nt_base:", nm))) == nil))) {
		return nil
	} else if alEqual(hn, "data") {
		return reverse(xaeT21aVariantNames(alTail(alTail(f)), []any{alCat(nm, "-p")}))
	} else {
		mp := xaeSplitModPrefix(nm)
		tps := func() any { if pairp(hdr) { return xaeCollectSymStrs(alTail(hdr), nil) }; return nil }()
		return reverse(
			xaeT21aFieldNames(
				nm,
				xaeDefstructRawFields(alTail(alTail(f)), xaeTparamSet(tps, map[any]any{}), smap),
				[]any{alCat(nm, "-p"), alCat(alHead(mp), "make-", alTail(mp))},
			),
		)
	}
}

// Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
// of a struct or ADT declaration.
// local
func xaeT21aFormNames(hn string, f any, smap any) any {
	if (alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "defun-local")) {
		nm := xaeDefHdrName(alHead(alTail(f)))
		if (nm == nil) {
			return nil
		} else {
			return []any{stringDowncase(alStr(nm))}
		}
	} else if alTruthy(xaeT21aCarrierP(f)) {
		return nil
	} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) {
		return xaeT21aDeclNames(hn, f, smap)
	} else {
		return nil
	}
}

// Raises when one of `names` is a generated helper of map `hm`.
// local
func xaeT21aChkNames(names any, hm any) bool {
	if (!pairp(names)) {
		return true
	} else if alHas(hm, alHead(names)) {
		return xaeT21aHelperClash(alHead(names), alGet(hm, alHead(names)))
	} else {
		return xaeT21aChkNames(alTail(names), hm)
	}
}

// Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`.
// local
func xaeT21aChkDefs(forms any, hm any, smap any) bool {
	if (!pairp(forms)) {
		return true
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
			return xaeT21aChkDefs(alCons(nth(2, f), alTail(forms)), hm, smap)
		} else if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
			return xaeT21aChkDefs(append(alTail(f), alTail(forms)), hm, smap)
		} else {
			_c := xaeT21aChkNames(xaeT21aFormNames(hn, f, smap), hm)
			return xaeT21aChkDefs(alTail(forms), hm, smap)
		}
	}
}

// Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
// a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
// name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
// checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
func xaeT21aChkHelperRedefs(forms any, smap any) bool {
	nms := alMapGetOr(smap, alSym("__nt_names"), nil)
	hm := func() any { if (nms == nil) { return map[any]any{} }; return xaeT21aHelperMap(reverse(nms), smap, map[any]any{}, map[any]any{}) }()
	_h := func() any { if (nms == nil) { return true }; return xaeT21aChkDefs(forms, hm, smap) }()
	return xaeT21aChkExterns(forms, hm, smap)
}

// Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
// definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
// helper (`hm`), or a public function of the embedded stdlib.
// local
func xaeT21aChkExterns(forms any, hm any, smap any) bool {
	ext := alAt(xaeT21aTopNames(forms, smap, []any{nil, hm}, nil), 0)
	if (ext == nil) {
		return true
	} else {
		return xaeT21aChkExternHits(reverse(ext), alAt(xaeT21aTopNames(forms, smap, []any{nil, hm}, true), 1))
	}
}

// Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
// binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
// local
func xaeT21aTopNames(forms any, smap any, acc any, defsP bool) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
			return xaeT21aTopNames(alCons(nth(2, f), alTail(forms)), smap, acc, defsP)
		} else if (alEqual(hn, "progn") && alTruthy(xaeProperListP(f))) {
			return xaeT21aTopNames(append(alTail(f), alTail(forms)), smap, acc, defsP)
		} else if (alEqual(hn, "extern-c") && symbolp(alHead(alTail(f))) && (!(alHead(alTail(f)) == nil))) {
			return xaeT21aTopNames(
				alTail(forms),
				smap,
				[]any{alCons(alHead(alTail(f)), alAt(acc, 0)), alAt(acc, 1)},
				defsP,
			)
		} else if (!alTruthy(defsP)) {
			return xaeT21aTopNames(alTail(forms), smap, acc, defsP)
		} else {
			return xaeT21aTopNames(
				alTail(forms),
				smap,
				[]any{alAt(acc, 0), xaeT21aPutNames(xaeT21aFormNames(hn, f, smap), alAt(acc, 1))},
				defsP,
			)
		}
	}
}

// Adds each name of `names` to set `m`.
// local
func xaeT21aPutNames(names any, m any) any {
	if (!pairp(names)) {
		return m
	} else {
		return xaeT21aPutNames(alTail(names), alPut(m, alHead(names), true))
	}
}

// Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function.
// local
func xaeT21aChkExternHits(exts any, defs any) bool {
	if (!pairp(exts)) {
		return true
	} else if alTruthy(func() any {
		low := stringDowncase(alStr(alHead(exts)))
		return alOr(alHas(defs, low), func() any { return xaeT21aStdFnP(low) })
	}()) {
		return xaeRaise(alCat("FFI error: extern-c binding ", alStr(alHead(exts)), " collides with a defined function"))
	} else {
		return xaeT21aChkExternHits(alTail(exts), defs)
	}
}

// True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
// defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
// local
func xaeT21aStdFnP(low string) bool {
	return xaeT21aStrInP(
		low,
		[]any{
			"pvec-empty",
			"pvecp",
			"pvec-len",
			"pvec-ref",
			"pvec-set",
			"pvec-push",
			"map-get-or",
			"get-or",
			"vec-get-or",
			"pvec-get-or",
			"list-head-or",
			"try-parse-lisp",
		},
	)
}

// Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
// helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
func xaeT21aChkExternName(aname any, smap any) bool {
	if alTruthy(xaeT21aHelperOfP(stringDowncase(alStr(aname)), alMapGetOr(smap, alSym("__nt_names"), nil), smap)) {
		return xaeRaise(alCat("FFI error: extern-c binding ", alStr(aname), " collides with a defined function"))
	} else {
		return true
	}
}

// True when lowercase name `h` is a generated helper of one of the newtype names `nms`.
// local
func xaeT21aHelperOfP(h string, nms any, smap any) bool {
	return (pairp(nms) &&
		(alTruthy(xaeT21aStrInP(h, xaeT21aHelperNames(alHead(nms), smap))) ||
			alTruthy(xaeT21aHelperOfP(h, alTail(nms), smap))))
}

// True when string `s` is an element of list `xs`.
// local
func xaeT21aStrInP(s string, xs any) bool {
	return (pairp(xs) && (alEqual(alHead(xs), s) || alTruthy(xaeT21aStrInP(s, alTail(xs)))))
}

// Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source).
func xaeT21nSpecPfx() string {
	return "__xae_b_nts:"
}

// Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand.
func xaeT21nKeyPfx() string {
	return "__xae_b_ntkey:"
}

// Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling.
func xaeT21nNorm(ty any) any {
	if (symbolp(ty) && (!(ty == nil))) {
		return alSym(stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return alCons(xaeT21nNorm(alHead(ty)), xaeT21nNorm(alTail(ty)))
	} else {
		return ty
	}
}

// True when normalized type `ty` mentions a declared newtype anywhere.
func xaeT21nMentP(ty any, nts any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alHas(nts, alStr(ty))
	} else if pairp(ty) {
		return (alTruthy(xaeT21nMentP(alHead(ty), nts)) || alTruthy(xaeT21nMentP(alTail(ty), nts)))
	} else {
		return nil
	}
}

// Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
// is recognized as that newtype.
func xaeT21nUnalias(ty any, smap any, d int64) any {
	if (d > 16) {
		return ty
	} else if (symbolp(ty) && (!(ty == nil))) {
		a := xaeLookupAlias(stringDowncase(alStr(ty)), smap)
		if (vecp(a) && (!(pairp(alAt(a, 0))))) {
			return xaeT21nUnalias(alAt(a, 1), smap, alWrap((d + 1)))
		} else {
			return ty
		}
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)) && alTruthy(xaeProperListP(ty))) {
		a := xaeLookupAlias(stringDowncase(alStr(alHead(ty))), smap)
		if (vecp(a) &&
			pairp(alAt(a, 0)) &&
			(xaeProperListLenLoop(alAt(a, 0), 0) == xaeProperListLenLoop(alTail(ty), 0))) {
			return xaeT21nUnalias(
				xaeT15SubstMany(alAt(a, 1), xaeT21nZip(alAt(a, 0), alTail(ty), map[any]any{})),
				smap,
				alWrap((d + 1)),
			)
		} else {
			return alCons(alHead(ty), xaeT21nUnaliasList(alTail(ty), smap, d, nil))
		}
	} else {
		return ty
	}
}

// Maps `xae-t21n-unalias` over a list of types.
func xaeT21nUnaliasList(xs any, smap any, d int64, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT21nUnaliasList(alTail(xs), smap, d, alCons(xaeT21nUnalias(alHead(xs), smap, d), acc))
	}
}

// Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil.
func xaeT21nTy(e any, env any, cx any) any {
	ty := xaeT15InferRawTy(e, env, alAt(cx, 0))
	if (ty == nil) {
		return nil
	} else {
		return xaeT21nNorm(xaeT21nUnalias(xaeT15SubstMany(ty, alAt(cx, 4)), alAt(alAt(cx, 0), 0), 0))
	}
}

// Static types of a list of expressions.
func xaeT21nTys(es any, env any, cx any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeT21nTys(alTail(es), env, cx, alCons(xaeT21nTy(alHead(es), env, cx), acc))
	}
}

// Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied).
func xaeT21nDeclTy(texpr any, cx any) any {
	return xaeT21nNorm(xaeT21nUnalias(xaeT15SubstMany(texpr, alAt(cx, 4)), alAt(alAt(cx, 0), 0), 0))
}

// Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
// generic newtype), or nil when `h` is no such helper.
func xaeT21nHelperTy(h string, args any, env any, ctx any) any {
	smap := alAt(ctx, 0)
	mp := xaeSplitModPrefix(h)
	mk := func() any { if alTruthy(xaeStrPfxP(alTail(mp), "make-")) { return alCat(alHead(mp), alSub(alTail(mp), 5, alLen(alTail(mp)))) }; return "" }()
	if ((!(alEqual(mk, ""))) && alHas(smap, alSym(alCat("__nt_base:", mk)))) {
		if pairp(alAt(alGet(smap, alSym(alCat("__nt_base:", mk))), 0)) {
			return nil
		} else {
			return alSym(mk)
		}
	} else {
		return xaeT21nWithTy(h, stringFind(h, "-with-", 0), args, env, ctx)
	}
}

// Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`.
func xaeT21nWithTy(h string, i int64, args any, env any, ctx any) any {
	if (i < 0) {
		return nil
	} else {
		smap := alAt(ctx, 0)
		n := alSub(h, 0, i)
		nb := alGet(smap, alSym(alCat("__nt_base:", n)))
		if ((!(nb == nil)) &&
			alEqual(alSub(h, alWrap((i + 6)), alLen(h)), stringDowncase(alStr(alAt(nb, 2))))) {
			if pairp(alAt(nb, 0)) {
				if pairp(args) {
					return xaeT15InferRawTy(alHead(args), env, ctx)
				} else {
					return nil
				}
			} else {
				return alSym(n)
			}
		} else {
			return xaeT21nWithTy(h, stringFind(h, "-with-", alWrap((i + 1))), args, env, ctx)
		}
	}
}

// Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
// specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
func xaeT21nRewrite(forms any, smap any) any {
	nl := alMapGetOr(smap, alSym("__nt_names"), nil)
	if (!(alTruthy(xaeHasTraitP(forms)) && (pairp(nl) || alTruthy(xaeT21nNeedP(forms))))) {
		return []any{forms, nil}
	} else {
		t15 := xaeT15CollectProgCtx(forms, smap)
		heads := xaeT21nNameSet(
			nl,
			func() any { if alTruthy(xaeT21nOptImplsP(forms)) { return alPut(map[any]any{}, "?", true) }; return map[any]any{} }(),
		)
		cx := []any{
			t15,
			heads,
			xaeT21nGens(alAt(t15, 4), mapKeys(alAt(t15, 4)), map[any]any{}),
			xaeT21nBimpls(forms, map[any]any{}),
			map[any]any{},
			map[any]any{},
			nil,
		}
		out := xaeT21nTopForms(forms, cx, nil)
		dfl := xaeT21nDflts(forms, cx, map[any]any{})
		roots := xaeT21nScan([]any{out, xaeT21nMapVals(dfl, mapKeys(dfl), nil)}, map[any]any{})
		specs := xaeT21nSpecs(roots, 1, cx, map[any]any{}, nil)
		return []any{append(specs, out), func() any { if (alLen(dfl) == 0) { return nil }; return dfl }()}
	}
}

// True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
// the compiler checks abstractly) or a definition with a generic header.
func xaeT21nNeedP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if alTruthy(func() any {
		f := xaeUnwrapModTop(alHead(forms))
		return alAnd(
			pairp(f),
			func() any {
				return alOr(
					alAnd(alEqual(xaeTopHead(f), "impl"), func() any { return xaeT15ImplParFormP(alTail(f)) }),
					func() any {
						return alAnd(
							xaeImplDefHeadP(alHead(f)),
							func() any {
								return (pairp(alTail(f)) && pairp(alHead(alTail(f))) && pairp(alTail(alHead(alTail(f)))))
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaeT21nNeedP(alTail(forms))
	}
}

// True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
// dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
func xaeT21nOptImplsP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if alTruthy(func() any {
		f := xaeUnwrapModTop(alHead(forms))
		args := func() any { if pairp(f) { return alTail(f) }; return nil }()
		hdr := func() any { if (alEqual(xaeTopHead(f), "impl") && alTruthy(xaeT15ImplParFormP(args))) { return alHead(alTail(args)) }; return nil }()
		tg := func() any { if (pairp(hdr) && pairp(alTail(hdr)) && (alTail(alTail(hdr)) == nil)) { return alHead(alTail(hdr)) }; return nil }()
		return (pairp(tg) && symbolp(alHead(tg)) && (!(alHead(tg) == nil)) && alEqual(alStr(alHead(tg)), "?"))
	}()) {
		return true
	} else {
		return xaeT21nOptImplsP(alTail(forms))
	}
}

// Set of declared newtype names.
func xaeT21nNameSet(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaeT21nNameSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Values of map `m` for keys `ks`.
func xaeT21nMapVals(m any, ks any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		return xaeT21nMapVals(m, alTail(ks), alCons(alGet(m, alHead(ks)), acc))
	}
}

// Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name.
func xaeT21nGens(fsigs any, ks any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		sig := alGet(fsigs, alHead(ks))
		return xaeT21nGens(
			fsigs,
			alTail(ks),
			func() any { if (pairp(alAt(sig, 1)) && (pairp(alAt(sig, 6)) || pairp(alAt(sig, 4)))) { return alPut(acc, alHead(ks), sig) }; return acc }(),
		)
	}
}

// Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
func xaeT21nCsTps(cs any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else if (symbolp(alHead(cs)) &&
		(!(alHead(cs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(cs))), ":where")) {
		return reverse(acc)
	} else if (symbolp(alHead(cs)) && (!(alHead(cs) == nil))) {
		return xaeT21nCsTps(alTail(cs), alCons(stringDowncase(alStr(alHead(cs))), acc))
	} else if (pairp(alHead(cs)) && symbolp(alHead(alHead(cs))) && (!(alHead(alHead(cs)) == nil))) {
		return xaeT21nCsTps(alTail(cs), alCons(stringDowncase(alStr(alHead(alHead(cs)))), acc))
	} else {
		return xaeT21nCsTps(alTail(cs), acc)
	}
}

// Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
// `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
func xaeT21nBimpls(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		args := func() any { if pairp(f) { return alTail(f) }; return nil }()
		hdr := func() any { if (alEqual(xaeTopHead(f), "impl") && alTruthy(xaeT15ImplParFormP(args))) { return alHead(alTail(args)) }; return nil }()
		tg := func() any { if (pairp(hdr) && pairp(alTail(hdr)) && (alTail(alTail(hdr)) == nil)) { return alHead(alTail(hdr)) }; return nil }()
		return xaeT21nBimpls(
			alTail(forms),
			func() any {
				if (pairp(hdr) &&
					symbolp(alHead(hdr)) &&
					(!(alHead(hdr) == nil)) &&
					pairp(tg) &&
					symbolp(alHead(tg)) &&
					(!(alHead(tg) == nil))) {
					return alPut(acc, alCat(stringDowncase(alStr(alHead(hdr))), "|", stringDowncase(alStr(alHead(tg)))), []any{
						xaeT21nCsTps(alHead(args), nil),
						[]any{tg},
						alTail(alTail(args)),
						xaeModCsTpSet(alHead(args), map[any]any{}),
						alHead(args),
					})
				} else {
					return acc
				}
			}(),
		)
	}
}

// Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is.
func xaeT21nTopForms(forms any, cx any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		return xaeT21nTopForms(alTail(forms), cx, alCons(xaeT21nTop(alHead(forms), cx), acc))
	}
}

// Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
// methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
func xaeT21nTop(f any, cx any) any {
	h := xaeTopHead(f)
	if alTruthy(xaeImplDefHeadP(func() any { if pairp(f) { return alHead(f) }; return nil }())) {
		return xaeT21nDef(f, cx)
	} else if (alEqual(h, "impl") && alTruthy(xaeProperListP(f)) && pairp(alTail(f))) {
		if alTruthy(xaeT15ImplParFormP(alTail(f))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nth(2, f), xaeT21nItems(alTail(alTail(alTail(f))), xaeT21nImplCx(f, cx), nil))))
		} else {
			return alCons(alHead(f), alCons(alHead(alTail(f)), xaeT21nItems(alTail(alTail(f)), cx, nil)))
		}
	} else if (alEqual(h, "__xa_mod_top") && alTruthy(xaeProperListP(f)) && (xaeProperListLenLoop(f, 0) == 3)) {
		return []any{alHead(f), alHead(alTail(f)), xaeT21nTop(nth(2, f), cx)}
	} else if (alEqual(h, "struct") ||
		alEqual(h, "defstruct") ||
		alEqual(h, "data") ||
		alEqual(h, "type") ||
		alEqual(h, "trait") ||
		alEqual(h, "export") ||
		alEqual(h, "extern-c") ||
		alEqual(h, "export-c") ||
		alEqual(h, "law") ||
		alEqual(h, "bidi-law") ||
		alEqual(h, "verify-theorem") ||
		alTruthy(xaeStrPfxP(h, "__xa_"))) {
		return f
	} else {
		return xaeT21nEx(f, map[any]any{}, cx)
	}
}

// Rewrites the method definitions among an impl's items (associated-type bindings are kept).
func xaeT21nItems(items any, cx any, acc any) any {
	if (!pairp(items)) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaeT21nItems(
			alTail(items),
			cx,
			alCons(func() any { if (pairp(it) && alTruthy(xaeImplDefHeadP(alHead(it)))) { return xaeT21nDef(it, cx) }; return it }(), acc),
		)
	}
}

// Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
// parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
// abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
func xaeT21nDef(f any, cx0 any) any {
	if (!(alTruthy(xaeProperListP(f)) && (xaeProperListLenLoop(f, 0) >= 3))) {
		return f
	} else {
		cx := []any{
			alAt(cx0, 0),
			alAt(cx0, 1),
			alAt(cx0, 2),
			alAt(cx0, 3),
			alAt(cx0, 4),
			func() any { if pairp(alHead(alTail(f))) { return xaeT21nOpenTvs(alTail(alHead(alTail(f))), map[any]any{}) }; return map[any]any{} }(),
			xaeT21nDefAbs(alHead(alTail(f)), cx0),
		}
		ps := nth(2, f)
		env := xaeT21nParamEnv(ps, map[any]any{}, cx)
		after := alTail(alTail(alTail(f)))
		return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps, func() any { if (alTruthy(xaeReturnArrowP(after)) && pairp(alTail(after))) { return alCons(alHead(after), alCons(alHead(alTail(after)), xaeT21nExs(alTail(alTail(after)), env, cx, nil))) }; return xaeT21nExs(after, env, cx, nil) }())))
	}
}

// Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
// concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
// context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
func xaeT21nDefAbs(hdr any, cx any) any {
	a := alAt(cx, 6)
	if (alLen(alAt(cx, 4)) > 0) {
		return nil
	} else if pairp(hdr) {
		if (symbolp(alHead(hdr)) &&
			(!(alHead(hdr) == nil)) &&
			(alLen(xaeT21nOpenTvs(alTail(hdr), map[any]any{})) == 0)) {
			return xaeT21nAbsCtx(stringDowncase(alStr(alHead(hdr))), alTail(hdr), cx)
		} else {
			return nil
		}
	} else if ((!(a == nil)) && symbolp(hdr) && (!(hdr == nil))) {
		return []any{
			alCat(alAt(a, 0), xaeXatSanitize(xaeBaseName(stringDowncase(alStr(hdr))))),
			alAt(a, 1),
			alAt(a, 2),
			alAt(a, 3),
		}
	} else {
		return nil
	}
}

// Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
// abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
func xaeT21nImplCx(f any, cx any) any {
	hdr := nth(2, f)
	tg := func() any { if (pairp(hdr) && pairp(alTail(hdr)) && (alTail(alTail(hdr)) == nil)) { return alHead(alTail(hdr)) }; return nil }()
	pfx := func() any {
		if (pairp(hdr) &&
			symbolp(alHead(hdr)) &&
			(!(alHead(hdr) == nil)) &&
			pairp(tg) &&
			symbolp(alHead(tg)) &&
			(!(alHead(tg) == nil))) {
			return alCat("__xat_bimpl_", xaeXatSanitize(stringDowncase(alStr(alHead(hdr)))), "_", xaeXatSanitize(stringDowncase(alStr(alHead(tg)))), "_")
		} else {
			return nil
		}
	}()
	return []any{
		alAt(cx, 0),
		alAt(cx, 1),
		alAt(cx, 2),
		alAt(cx, 3),
		alAt(cx, 4),
		alAt(cx, 5),
		func() any { if (pfx == nil) { return nil }; return xaeT21nAbsCtx(pfx, alHead(alTail(f)), cx) }(),
	}
}

// Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
// type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
// `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
// each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
func xaeT21nAbsCtx(name string, xs any, cx any) any {
	bs, ws := xaeT21nAbsTps(xs, map[any]any{})
	bs2, fs, eqs := xaeT21nAbsWhere(ws, bs, nil, map[any]any{})
	return []any{
		name,
		xaeT21nAbsClose(mapKeys(bs2), bs2, cx, map[any]any{}),
		xaeT21nFactClose(fs, cx, nil),
		eqs,
	}
}

// Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`.
func xaeT21nAbsTps(xs any, bs any) any {
	if (!pairp(xs)) {
		return alValues(bs, nil)
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":where")) {
		return alValues(bs, alTail(xs))
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!alTruthy(xaeSymBangP(alHead(xs))))) {
		v := stringDowncase(alStr(alHead(xs)))
		return xaeT21nAbsTps(alTail(xs), alPut(bs, v, alMapGetOr(bs, v, nil)))
	} else if (pairp(alHead(xs)) && symbolp(alHead(alHead(xs))) && (!(alHead(alHead(xs)) == nil))) {
		v := stringDowncase(alStr(alHead(alHead(xs))))
		return xaeT21nAbsTps(
			alTail(xs),
			alPut(bs, v, append(xaeT21nTrNames(alTail(alHead(xs)), nil), alMapGetOr(bs, v, nil))),
		)
	} else {
		return xaeT21nAbsTps(alTail(xs), bs)
	}
}

// Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
// unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
func xaeT21nAbsWhere(ws any, bs any, fs any, eqs any) (any, any, any) {
	if (!pairp(ws)) {
		return bs, fs, eqs
	} else {
		w := alHead(ws)
		isEq := alAnd(
			pairp(w),
			func() any {
				return alAnd(
					xaeProperListP(w),
					func() any {
						return ((xaeProperListLenLoop(w, 0) == 3) &&
							symbolp(alHead(w)) &&
							(!(alHead(w) == nil)) &&
							alEqual(alStr(alHead(w)), "="))
					},
				)
			},
		)
		ta := func() any {
			if ((!alTruthy(isEq)) &&
				pairp(w) &&
				alTruthy(xaeProperListP(w)) &&
				symbolp(alHead(w)) &&
				(!(alHead(w) == nil))) {
				return xaeT18bStripEffArgs(alTail(w))
			} else {
				return nil
			}
		}()
		tn := func() any { if (pairp(ta) && (alTail(ta) == nil)) { return xaeT21nTrName(alHead(w)) }; return "" }()
		ty := func() any { if alEqual(tn, "") { return nil }; return xaeT21nNorm(alHead(ta)) }()
		if alTruthy(isEq) {
			lhs := xaeT21nNorm(alHead(alTail(w)))
			rhs := xaeT21nNorm(nth(2, w))
			return xaeT21nAbsWhere(alTail(ws), bs, fs, alPut(eqs, stringDowncase(xaeFormatSexp(lhs)), rhs))
		} else if alEqual(tn, "") {
			return xaeT21nAbsWhere(alTail(ws), bs, fs, eqs)
		} else if (symbolp(ty) && (!(ty == nil)) && alHas(bs, alStr(ty))) {
			return xaeT21nAbsWhere(alTail(ws), alPut(bs, alStr(ty), alCons(tn, alGet(bs, alStr(ty)))), fs, eqs)
		} else {
			return xaeT21nAbsWhere(alTail(ws), bs, alCons(alCons(tn, ty), fs), eqs)
		}
	}
}

// Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
// entry.
func xaeT21nTrName(x any) string {
	if stringp(x) {
		if alTruthy(xaeStrPfxP(x, "!")) {
			return ""
		} else {
			return x
		}
	} else if (symbolp(x) && (!(x == nil)) && (!alTruthy(xaeSymBangP(x)))) {
		return stringDowncase(alStr(x))
	} else {
		return ""
	}
}

// Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`.
func xaeT21nTrNames(trs any, acc any) any {
	if (!pairp(trs)) {
		return acc
	} else if alEqual(xaeT21nTrName(alHead(trs)), "") {
		return xaeT21nTrNames(alTail(trs), acc)
	} else {
		return xaeT21nTrNames(alTail(trs), alCons(xaeT21nTrName(alHead(trs)), acc))
	}
}

// Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure).
func xaeT21nAbsClose(ks any, bs any, cx any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		return xaeT21nAbsClose(
			alTail(ks),
			bs,
			cx,
			alPut(acc, alHead(ks), xaeT21nTrClosure(alGet(bs, alHead(ks)), cx, nil)),
		)
	}
}

// Every trait of `trs` and every supertrait of each, onto `acc`.
func xaeT21nTrClosure(trs any, cx any, acc any) any {
	if (!pairp(trs)) {
		return acc
	} else {
		return xaeT21nTrClosure(
			alTail(trs),
			cx,
			alCons(alHead(trs), append(xaeT21nAllSups(alHead(trs), cx), acc)),
		)
	}
}

// `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait.
func xaeT21nFactClose(fs any, cx any, acc any) any {
	if (!pairp(fs)) {
		return acc
	} else {
		return xaeT21nFactClose(
			alTail(fs),
			cx,
			xaeT21nFactKeys(xaeT21nTrClosure([]any{alHead(alHead(fs))}, cx, nil), alTail(alHead(fs)), acc),
		)
	}
}

// `trait|type` key of each trait of `trs` at type `ty`, onto `acc`.
func xaeT21nFactKeys(trs any, ty any, acc any) any {
	if (!pairp(trs)) {
		return acc
	} else {
		return xaeT21nFactKeys(alTail(trs), ty, alCons(xaeT21nFactKey(alHead(trs), ty), acc))
	}
}

// Key of constraint `(tn ty)` among an abstract context's facts.
func xaeT21nFactKey(tn string, ty any) string {
	return alCat(tn, "|", stringDowncase(xaeFormatSexp(ty)))
}

// Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
// of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
// generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
// static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
func xaeT21nOpenTvs(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (!(symbolp(alHead(xs)) && (!(alHead(xs) == nil)))) {
		return map[any]any{}
	} else if alEqual(stringDowncase(alStr(alHead(xs))), ":where") {
		return map[any]any{}
	} else if alTruthy(xaeSymBangP(alHead(xs))) {
		return xaeT21nOpenTvs(alTail(xs), acc)
	} else {
		return xaeT21nOpenTvs(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	}
}

// Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil.
func xaeT21nParamEnv(ps any, env any, cx any) any {
	if (symbolp(ps) && (!(ps == nil))) {
		return alPut(env, stringDowncase(alStr(ps)), nil)
	} else if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		return xaeT21nParamEnv(
			alTail(ps),
			func() any {
				if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alPut(env, stringDowncase(alStr(alHead(p))), func() any { if pairp(alTail(p)) { return xaeT21nDeclTy(alHead(alTail(p)), cx) }; return nil }())
				} else if (symbolp(p) && (!(p == nil)) && (!alTruthy(xaeRestMarkerP(p)))) {
					return alPut(env, stringDowncase(alStr(p)), nil)
				} else {
					return env
				}
			}(),
			cx,
		)
	}
}

// Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`).
func xaeT21nValuesTys(pty any) any {
	if (pty == nil) {
		return nil
	} else if (pairp(pty) &&
		alTruthy(xaeProperListP(pty)) &&
		symbolp(alHead(pty)) &&
		alEqual(stringDowncase(alStr(alHead(pty))), "values")) {
		return alTail(pty)
	} else {
		return []any{pty}
	}
}

// Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`.
func xaeT21nBindEnv(ps any, ptys any, env any, cx any) any {
	if (symbolp(ps) && (!(ps == nil))) {
		return alPut(env, stringDowncase(alStr(ps)), func() any { if pairp(ptys) { return alHead(ptys) }; return nil }())
	} else if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		pty := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		return xaeT21nBindEnv(
			alTail(ps),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			func() any {
				if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
					return alPut(env, stringDowncase(alStr(alHead(p))), func() any { if pairp(alTail(p)) { return xaeT21nDeclTy(alHead(alTail(p)), cx) }; return pty }())
				} else if (symbolp(p) && (!(p == nil)) && (!alTruthy(xaeRestMarkerP(p)))) {
					return alPut(env, stringDowncase(alStr(p)), pty)
				} else {
					return env
				}
			}(),
			cx,
		)
	}
}

// Rewrites one expression (see T21A.6).
func xaeT21nEx(e any, env any, cx any) any {
	if (!(pairp(e) && alTruthy(xaeProperListP(e)))) {
		return e
	} else if (symbolp(alHead(e)) && (!(alHead(e) == nil))) {
		return xaeT21nForm(stringDowncase(alStr(alHead(e))), e, alTail(e), env, cx)
	} else {
		return xaeT21nExs(e, env, cx, nil)
	}
}

// Rewrites every expression of a list in order.
func xaeT21nExs(es any, env any, cx any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else {
		return xaeT21nExs(alTail(es), env, cx, alCons(xaeT21nEx(alHead(es), env, cx), acc))
	}
}

// Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
// constrained generic call may be resolved, and every other form has its operands rewritten.
func xaeT21nForm(h string, e any, args any, env any, cx any) any {
	if (alEqual(h, "quote") || alEqual(h, "quasiquote") || alEqual(h, "__xa_vec_lit")) {
		return e
	} else if (alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) {
		if pairp(args) {
			nb, env2 := xaeT21nLetBnds(alHead(args), env, env, alEqual(h, "let*"), cx, nil)
			return alCons(alHead(e), alCons(nb, xaeT21nExs(alTail(args), env2, cx, nil)))
		} else {
			return e
		}
	} else if (alEqual(h, "bind") || alEqual(h, "mv-let")) {
		if (pairp(args) && pairp(alTail(args))) {
			ptys := xaeT21nValuesTys(xaeT21nTy(alHead(alTail(args)), env, cx))
			env2 := xaeT21nBindEnv(alHead(args), ptys, env, cx)
			return alCons(alHead(e), alCons(alHead(args), alCons(xaeT21nEx(alHead(alTail(args)), env, cx), xaeT21nExs(alTail(alTail(args)), env2, cx, nil))))
		} else {
			return e
		}
	} else if alEqual(h, "lambda") {
		if pairp(args) {
			env2 := xaeT21nParamEnv(alHead(args), env, cx)
			after := alTail(args)
			return alCons(alHead(e), alCons(alHead(args), func() any { if (alTruthy(xaeReturnArrowP(after)) && pairp(alTail(after))) { return alCons(alHead(after), alCons(alHead(alTail(after)), xaeT21nExs(alTail(alTail(after)), env2, cx, nil))) }; return xaeT21nExs(after, env2, cx, nil) }()))
		} else {
			return e
		}
	} else if alEqual(h, "match") {
		if pairp(args) {
			return alCons(alHead(e), alCons(xaeT21nEx(alHead(args), env, cx), xaeT21nCls(alTail(args), env, cx, alSym("pat"), xaeT21nTy(alHead(args), env, cx), nil)))
		} else {
			return e
		}
	} else if alEqual(h, "recv-match") {
		return alCons(alHead(e), xaeT21nCls(args, env, cx, alSym("pat"), nil, nil))
	} else if alEqual(h, "case") {
		if pairp(args) {
			return alCons(alHead(e), alCons(xaeT21nEx(alHead(args), env, cx), xaeT21nCls(alTail(args), env, cx, alSym("key"), nil, nil)))
		} else {
			return e
		}
	} else if alEqual(h, "cond") {
		return alCons(alHead(e), xaeT21nCls(args, env, cx, alSym("cond"), nil, nil))
	} else if (alEqual(h, "if-some") || alEqual(h, "when-some")) {
		return xaeT21nSome(e, args, env, cx)
	} else if (alEqual(h, "if-match") || alEqual(h, "when-match")) {
		if (pairp(args) && pairp(alTail(args))) {
			env2 := xaeT21nPatEnv(alHead(args), xaeT21nTy(alHead(alTail(args)), env, cx), env, cx)
			return alCons(alHead(e), alCons(alHead(args), alCons(xaeT21nEx(alHead(alTail(args)), env, cx), func() any { if (alEqual(h, "if-match") && pairp(alTail(alTail(args)))) { return alCons(xaeT21nEx(nth(2, args), env2, cx), xaeT21nExs(alTail(alTail(alTail(args))), env, cx, nil)) }; return xaeT21nExs(alTail(alTail(args)), env2, cx, nil) }())))
		} else {
			return e
		}
	} else if alEqual(h, "->>") {
		if pairp(args) {
			return alCons(alHead(e), alCons(xaeT21nEx(alHead(args), env, cx), xaeT21nSteps(alTail(args), xaeT21nTy(alHead(args), env, cx), env, cx, nil)))
		} else {
			return e
		}
	} else if alEqual(h, "pack-dyn") {
		return xaeT21nPack(e, args, env, cx)
	} else if alHas(env, h) {
		return alCons(alHead(e), xaeT21nExs(args, env, cx, nil))
	} else if alTruthy(xaeT21nSpMethodP(h, cx)) {
		return xaeT21nTcall(e, args, env, cx)
	} else if alHas(alAt(cx, 2), h) {
		return xaeT21nGcall(h, e, args, env, cx)
	} else {
		return alCons(alHead(e), xaeT21nExs(args, env, cx, nil))
	}
}

// Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
// type and an untyped one the static type of its (unrewritten) initializer.
func xaeT21nLetBnds(bnds any, outer any, cur any, isStar bool, cx any, acc any) (any, any) {
	if (!pairp(bnds)) {
		return reverse(acc), cur
	} else {
		b := alHead(bnds)
		renv := func() any { if alTruthy(isStar) { return cur }; return outer }()
		if (pairp(b) &&
			pairp(alTail(b)) &&
			pairp(alHead(b)) &&
			symbolp(alHead(alHead(b))) &&
			(!(alHead(alHead(b)) == nil))) {
			return xaeT21nLetBnds(
				alTail(bnds),
				outer,
				alPut(cur, stringDowncase(alStr(alHead(alHead(b)))), func() any { if pairp(alTail(alHead(b))) { return xaeT21nDeclTy(alHead(alTail(alHead(b))), cx) }; return nil }()),
				isStar,
				cx,
				alCons(alCons(alHead(b), xaeT21nExs(alTail(b), renv, cx, nil)), acc),
			)
		} else if (pairp(b) && pairp(alTail(b)) && symbolp(alHead(b)) && (!(alHead(b) == nil))) {
			return xaeT21nLetBnds(
				alTail(bnds),
				outer,
				alPut(cur, stringDowncase(alStr(alHead(b))), xaeT21nTy(alHead(alTail(b)), renv, cx)),
				isStar,
				cx,
				alCons(alCons(alHead(b), xaeT21nExs(alTail(b), renv, cx, nil)), acc),
			)
		} else if (pairp(b) && symbolp(alHead(b)) && (!(alHead(b) == nil))) {
			return xaeT21nLetBnds(
				alTail(bnds),
				outer,
				alPut(cur, stringDowncase(alStr(alHead(b))), nil),
				isStar,
				cx,
				alCons(b, acc),
			)
		} else if (symbolp(b) && (!(b == nil))) {
			return xaeT21nLetBnds(
				alTail(bnds),
				outer,
				alPut(cur, stringDowncase(alStr(b)), nil),
				isStar,
				cx,
				alCons(b, acc),
			)
		} else {
			return xaeT21nLetBnds(alTail(bnds), outer, cur, isStar, cx, alCons(b, acc))
		}
	}
}

// Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`.
// local
func xaeT21nNormEnv(ks any, env0 any, env1 any, cx any, acc any) any {
	if (!pairp(ks)) {
		return acc
	} else {
		k := alHead(ks)
		v := alGet(env1, k)
		return xaeT21nNormEnv(
			alTail(ks),
			env0,
			env1,
			cx,
			func() any { if ((!(v == nil)) && (!(alHas(env0, k) && alEqual(alGet(env0, k), v)))) { return alPut(acc, k, xaeT21nDeclTy(v, cx)) }; return acc }(),
		)
	}
}

// Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`.
// local
func xaeT21nPatEnv(pat any, scrTy any, env any, cx any) any {
	env1 := xaeT15BindPatEnv(pat, scrTy, env, alAt(cx, 0))
	return xaeT21nNormEnv(mapKeys(env1), env, env1, cx, env1)
}

// Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
// (`'cond`: every element rewritten) clauses.
func xaeT21nCls(cls any, env any, cx any, mode AlSym, scrTy any, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		return xaeT21nCls(
			alTail(cls),
			env,
			cx,
			mode,
			scrTy,
			alCons(func() any {
				if (!pairp(cl)) {
					return cl
				} else if alEq(mode, alSym("cond")) {
					return xaeT21nExs(cl, env, cx, nil)
				} else if alEq(mode, alSym("key")) {
					return alCons(alHead(cl), xaeT21nExs(alTail(cl), env, cx, nil))
				} else {
					return alCons(alHead(cl), xaeT21nExs(alTail(cl), xaeT21nPatEnv(alHead(cl), scrTy, env, cx), cx, nil))
				}
			}(), acc),
		)
	}
}

// Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially.
func xaeT21nSome(e any, args any, env any, cx any) any {
	if (!(pairp(args) && pairp(alHead(args)))) {
		return alCons(alHead(e), xaeT21nExs(args, env, cx, nil))
	} else {
		spec := alHead(args)
		single := ((symbolp(alHead(spec)) && (!(alHead(spec) == nil))) ||
			(pairp(alHead(spec)) &&
				symbolp(alHead(alHead(spec))) &&
				pairp(alTail(alHead(spec))) &&
				(alTail(alTail(alHead(spec))) == nil) &&
				pairp(alTail(spec)) &&
				(alTail(alTail(spec)) == nil)))
		bs := func() any { if alTruthy(single) { return []any{spec} }; return spec }()
		nbs, env2 := xaeT21nSomeBnds(bs, env, cx, nil)
		nspec := func() any { if alTruthy(single) { return alHead(nbs) }; return nbs }()
		if (alEqual(stringDowncase(alStr(alHead(e))), "if-some") && pairp(alTail(args))) {
			return alCons(alHead(e), alCons(nspec, alCons(xaeT21nEx(alHead(alTail(args)), env2, cx), xaeT21nExs(alTail(alTail(args)), env, cx, nil))))
		} else {
			return alCons(alHead(e), alCons(nspec, xaeT21nExs(alTail(args), env2, cx, nil)))
		}
	}
}

// Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types.
func xaeT21nSomeBnds(bs any, env any, cx any, acc any) (any, any) {
	if (!pairp(bs)) {
		return reverse(acc), env
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xaeT21nSomeBnds(alTail(bs), env, cx, alCons(b, acc))
		} else {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			nrhs := xaeT21nExs(alTail(b), env, cx, nil)
			env2 := func() any {
				if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil)) && pairp(alTail(lhs))) {
					return alPut(env, stringDowncase(alStr(alHead(lhs))), xaeT21nDeclTy(alHead(alTail(lhs)), cx))
				} else if (symbolp(lhs) && (!(lhs == nil))) {
					rty := xaeT21nTy(rhs, env, cx)
					uty := xaeT15UnwrapOptTy(rty, alAt(alAt(cx, 0), 0), 0)
					return alPut(env, stringDowncase(alStr(lhs)), func() any { if (uty == nil) { return nil }; return xaeT21nDeclTy(uty, cx) }())
				} else {
					return env
				}
			}()
			return xaeT21nSomeBnds(alTail(bs), env2, cx, alCons(alCons(lhs, nrhs), acc))
		}
	}
}

// True when `h` names a method of a declared single-parameter trait.
func xaeT21nSpMethodP(h string, cx any) bool {
	t15 := alAt(cx, 0)
	msig := alGet(alAt(t15, 3), h)
	tr := func() any { if (msig == nil) { return nil }; return alGet(alAt(t15, 1), alAt(msig, 0)) }()
	return ((!(tr == nil)) && pairp(alAt(tr, 1)) && (alTail(alAt(tr, 1)) == nil))
}

// Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1.
func xaeT21nSelfIdx(ptys any, tp string, i int64) int64 {
	if (!pairp(ptys)) {
		return -1
	} else if (symbolp(alHead(ptys)) &&
		(!(alHead(ptys) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ptys))), tp)) {
		return i
	} else {
		return xaeT21nSelfIdx(alTail(ptys), tp, alWrap((i + 1)))
	}
}

// Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
// parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
func xaeT21nTcall(e any, args any, env any, cx any) any {
	t15 := alAt(cx, 0)
	msig := alGet(alAt(t15, 3), stringDowncase(alStr(alHead(e))))
	tnm := alAt(msig, 0)
	tp := stringDowncase(alStr(alHead(alAt(alGet(alAt(t15, 1), tnm), 1))))
	ptys := alAt(msig, 2)
	sargs := xaeT21nExs(args, env, cx, nil)
	si := xaeT21nSelfIdx(ptys, tp, 0)
	if ((si < 0) || (!(xaeProperListLenLoop(args, 0) == xaeProperListLenLoop(ptys, 0)))) {
		return alCons(alHead(e), sargs)
	} else {
		hit := xaeT21nDisp(tnm, alAt(msig, 1), xaeT21nTy(nth(si, args), env, cx), cx)
		return alCons(func() any { if (hit == nil) { return alHead(e) }; return hit }(), sargs)
	}
}

// True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`.
func xaeT21nConcImplP(tnm string, k string, entries any) bool {
	if (!pairp(entries)) {
		return nil
	} else if (alEqual(alAt(alHead(entries), 0), k) && (!(alTruthy(alAt(alHead(entries), 2))))) {
		return true
	} else {
		return xaeT21nConcImplP(tnm, k, alTail(entries))
	}
}

// Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
// is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
// whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
// receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
// structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
// since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
// does (xae-t21n-chk-entail).
func xaeT21nDisp(tnm string, m string, d any, cx any) any {
	_ab := func() any { if alTruthy(xaeT21nAbsMentP(d, cx)) { return xaeT21nChkEntail(tnm, d, cx) }; return true }()
	if (symbolp(d) && (!(d == nil)) && alHas(alAt(cx, 1), alStr(d))) {
		if alTruthy(xaeT21nConcImplP(tnm, alStr(d), alMapGetOr(alAt(alAt(cx, 0), 2), tnm, nil))) {
			return xaeImplFnSym(tnm, alStr(d), m)
		} else {
			return xaeRaise(alCat("Type error: type ", alStr(d), " does not implement trait ", tnm, " (calling trait method ", m, ")"))
		}
	} else if (pairp(d) && symbolp(alHead(d)) && (!(alHead(d) == nil))) {
		hn := alStr(alHead(d))
		bi := alGet(alAt(cx, 3), alCat(tnm, "|", hn))
		_ck := func() any { if alTruthy(xaeT21nChkP(d, tnm, cx)) { return xaeT21nChkCall(tnm, d, cx) }; return true }()
		if (bi == nil) {
			return nil
		} else {
			ok, b := xaeT21nTgBind(bi, d, cx)
			bl := xaeT21nBindsList(alAt(bi, 0), b, nil)
			if ((!alTruthy(ok)) || (bl == nil)) {
				return nil
			} else if ((alTruthy(xaeT21nMentP(bl, alAt(cx, 1))) || alHas(alAt(cx, 1), hn)) &&
				(!(xaeT21nBdef(bi, tnm, m, cx) == nil))) {
				return alSym(xaeT21nSpecName("b", alCat(tnm, " ", hn, " ", m), bl))
			} else if alHas(alAt(cx, 1), hn) {
				return xaeImplFnSym(tnm, hn, m)
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
// (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
// nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
// dispatches through its vtable).
func xaeT21nChkP(d any, tn string, cx any) bool {
	return ((!(d == nil)) &&
		(alTruthy(xaeT21nMentP(d, alAt(cx, 1))) || alTruthy(xaeT21nOpenP(d, alAt(cx, 5)))) &&
		alTruthy(xaeT21nKnownTyP(d, tn, cx)) &&
		(!(pairp(d) && alEq(alHead(d), alSym("dyn")))))
}

// True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
// application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
// `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
// its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
// Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
// left to run-time dispatch.
func xaeT21nKnownTyP(ty any, tn string, cx any) bool {
	if pairp(ty) {
		return (symbolp(alHead(ty)) && (!(alHead(ty) == nil)) && alTruthy(xaeProperListP(ty)))
	} else if (symbolp(ty) && (!(ty == nil))) {
		h := alStr(ty)
		return (alHas(alAt(cx, 1), h) ||
			alTruthy(xaeImplTargetOkP(h, alAt(alAt(cx, 0), 0))) ||
			alTruthy(xaeT21nConcImplP(tn, h, alMapGetOr(alAt(alAt(cx, 0), 2), tn, nil))) ||
			alTruthy(xaeT21nBuiltinTyP(h)) ||
			alHas(alAt(cx, 5), h))
	} else {
		return nil
	}
}

// True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
// impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
func xaeT21nBuiltinTyP(h string) bool {
	return (alTruthy(xaeStrPfxP(h, " dyn:")) ||
		alTruthy(xaeStrPfxP(h, "__struct_ dyn:")) ||
		(!(member(
			h,
			[]any{
				"any",
				"list",
				"vec",
				"pvec",
				"map",
				"pair",
				"fn",
				"function",
				"tuple",
				"record",
				"future",
				"chan",
				"ref",
				"pid",
				"slice",
				"strbuf",
				"bytes",
				"i64-vec",
				"f64-vec",
				"i32-vec",
				"f32-vec",
				"u8-vec",
			},
		) == nil)))
}

// True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
// concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
// target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
// type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
// passes and is left to run-time dispatch.
func xaeT21nImplOkP(tn string, ty any, cx any, d int64) bool {
	ents := alMapGetOr(alAt(alAt(cx, 0), 2), tn, nil)
	if (d > 16) {
		return nil
	} else if (!(alTruthy(xaeT21nKnownTyP(ty, tn, cx)))) {
		return true
	} else if symbolp(ty) {
		return ((!(alHas(alAt(cx, 5), alStr(ty)))) && alTruthy(xaeT21nConcImplP(tn, alStr(ty), ents)))
	} else if alTruthy(xaeT21nConcImplP(tn, alStr(alHead(ty)), ents)) {
		return true
	} else {
		bi := alGet(alAt(cx, 3), alCat(tn, "|", alStr(alHead(ty))))
		return ((!(bi == nil)) &&
			alTruthy(func() any {
				ok, bm := xaeT21nTgBind(bi, ty, cx)
				return alAnd(ok, func() any { return xaeT21nCsOkP(alAt(bi, 4), bm, cx, alWrap((d + 1)), nil) })
			}()))
	}
}

// Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
// `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
// an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
// target shape goes through the pattern matcher. Returns `(values ok binding)`.
func xaeT21nTgBind(bi any, ty any, cx any) (any, any) {
	tg := alHead(alAt(bi, 1))
	if (pairp(tg) &&
		alTruthy(xaeProperListP(ty)) &&
		alTruthy(xaeT21nDistTpsP(alTail(tg), alAt(bi, 3), map[any]any{})) &&
		(xaeProperListLenLoop(alTail(tg), 0) == xaeProperListLenLoop(alTail(ty), 0))) {
		return true, xaeT21nZip(alTail(tg), alTail(ty), map[any]any{})
	} else {
		return xaeT15MatchTyList(alAt(bi, 1), []any{ty}, alAt(bi, 3), alAt(alAt(cx, 0), 0), map[any]any{})
	}
}

// True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met).
func xaeT21nDistTpsP(xs any, tpset any, seen any) bool {
	if (xs == nil) {
		return true
	} else if (!(pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)))) {
		return nil
	} else {
		s := stringDowncase(alStr(alHead(xs)))
		return (alHas(tpset, s) &&
			(!(alHas(seen, s))) &&
			alTruthy(xaeT21nDistTpsP(alTail(xs), tpset, alPut(seen, s, true))))
	}
}

// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
// name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
// raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
func xaeT21nCsOkP(cs any, bm any, cx any, d int64, raiseP bool) bool {
	return xaeT21nCsWalk(
		cs,
		bm,
		func(trs any, bt any) any {
			return xaeT21nTrsOkP(trs, bt, cx, d, raiseP)
		},
	)
}

// Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
// calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
// each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
// constraints are left to the impl's own checks). True when every call is.
func xaeT21nCsWalk(cs any, bm any, chk any) bool {
	if (!pairp(cs)) {
		return true
	} else if (symbolp(alHead(cs)) &&
		(!(alHead(cs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(cs))), ":where")) {
		return xaeT21nWcsWalk(alTail(cs), bm, chk)
	} else if (pairp(alHead(cs)) && symbolp(alHead(alHead(cs))) && (!(alHead(alHead(cs)) == nil))) {
		return (alTruthy(chk(alTail(alHead(cs)), alMapGetOr(bm, stringDowncase(alStr(alHead(alHead(cs)))), nil))) &&
			alTruthy(xaeT21nCsWalk(alTail(cs), bm, chk)))
	} else {
		return xaeT21nCsWalk(alTail(cs), bm, chk)
	}
}

// xae-t21n-cs-walk over the constraints `ws` of a `:where` tail.
func xaeT21nWcsWalk(ws any, bm any, chk any) bool {
	if (!pairp(ws)) {
		return true
	} else {
		w := alHead(ws)
		ta := func() any {
			if (pairp(w) &&
				alTruthy(xaeProperListP(w)) &&
				symbolp(alHead(w)) &&
				(!(alHead(w) == nil)) &&
				(!(alEqual(alStr(alHead(w)), "=")))) {
				return xaeT18bStripEffArgs(alTail(w))
			} else {
				return nil
			}
		}()
		return (((!(pairp(ta) && (alTail(ta) == nil))) ||
				alTruthy(chk([]any{alHead(w)}, xaeT21nNorm(xaeT15SubstMany(alHead(ta), bm))))) &&
			alTruthy(xaeT21nWcsWalk(alTail(ws), bm, chk)))
	}
}

// True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
// impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
// diagnostic.
func xaeT21nTrsOkP(trs any, bt any, cx any, d int64, raiseP bool) bool {
	if (!pairp(trs)) {
		return true
	} else {
		tn := xaeT21nTrName(alHead(trs))
		if (alEqual(tn, "") || alTruthy(xaeT21nImplOkP(tn, bt, cx, d))) {
			return xaeT21nTrsOkP(alTail(trs), bt, cx, d, raiseP)
		} else if alTruthy(raiseP) {
			return xaeT21nNoImpl(bt, tn)
		} else {
			return nil
		}
	}
}

// Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
// type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
func xaeT21nNoImpl(ty any, tn string) bool {
	dt := xaeT21nDispTy(ty)
	return xaeRaise(alCat("Type error: type ", stringDowncase(func() any { if symbolp(dt) { return alStr(dt) }; return xaeFormatSexp(dt) }()), " does not implement trait ", tn))
}

// Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`.
func xaeT21nDispTy(ty any) any {
	if (pairp(ty) &&
		alEq(alHead(ty), alSym("dyn")) &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(alHead(alTail(ty))) &&
		(!(alHead(alTail(ty)) == nil))) {
		return alSym(alCat(" dyn:", xaeT18bDynNom(alStr(alHead(alTail(ty))))))
	} else if pairp(ty) {
		return alCons(xaeT21nDispTy(alHead(ty)), xaeT21nDispTy(alTail(ty)))
	} else {
		return ty
	}
}

// Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
// `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
// parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
// element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
// compiler's type error.
func xaeT21nChkCall(tn string, d any, cx any) bool {
	hn := alStr(alHead(d))
	if alTruthy(xaeT21nConcImplP(tn, hn, alMapGetOr(alAt(alAt(cx, 0), 2), tn, nil))) {
		return true
	} else {
		bi := alGet(alAt(cx, 3), alCat(tn, "|", hn))
		if (bi == nil) {
			return xaeT21nNoImpl(d, tn)
		} else {
			ok, bm := xaeT21nTgBind(bi, d, cx)
			if (!alTruthy(ok)) {
				return xaeT21nNoImpl(d, tn)
			} else {
				return (alTruthy(xaeT21nCsOkP(alAt(bi, 4), bm, cx, 0, true)) &&
					alTruthy(xaeT21nSupsOkP(xaeT21nAllSups(tn, cx), d, tn, cx)))
			}
		}
	}
}

// Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic.
func xaeT21nSupsOkP(ss any, d any, tn string, cx any) bool {
	if (!pairp(ss)) {
		return true
	} else if alTruthy(xaeT21nImplOkP(alHead(ss), d, cx, 0)) {
		return xaeT21nSupsOkP(alTail(ss), d, tn, cx)
	} else {
		return xaeRaise(alCat("Type error: type ", stringDowncase(xaeFormatSexp(d)), " must implement supertrait ", alHead(ss), " required by ", tn))
	}
}

// Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name.
func xaeT21nAllSups(tn string, cx any) any {
	return xaeT21nSupsWalk(xaeT21nSupList(tn, cx), cx, alPut(map[any]any{}, tn, true), nil)
}

// Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait).
func xaeT21nSupList(tn string, cx any) any {
	tr := alGet(alAt(alAt(cx, 0), 1), tn)
	if (tr == nil) {
		return nil
	} else {
		return xaeT21nSupNames(alAt(tr, 3), nil)
	}
}

// Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`.
func xaeT21nSupsWalk(wl any, cx any, vis any, acc any) any {
	if (!pairp(wl)) {
		return reverse(acc)
	} else if alHas(vis, alHead(wl)) {
		return xaeT21nSupsWalk(alTail(wl), cx, vis, acc)
	} else {
		return xaeT21nSupsWalk(
			append(alTail(wl), xaeT21nSupList(alHead(wl), cx)),
			cx,
			alPut(vis, alHead(wl), true),
			alCons(alHead(wl), acc),
		)
	}
}

// Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
// (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
// of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
func xaeT21nChkPack(tn string, d any, cx any) bool {
	if (!(alTruthy(xaeT21nImplOkP(tn, d, cx, 0)))) {
		return xaeT21nNoImpl(d, tn)
	} else if pairp(d) {
		return xaeT21nChkCalls(alCons(tn, xaeT21nAllSups(tn, cx)), d, cx)
	} else {
		return true
	}
}

// xae-t21n-chk-call of each trait of `trs` at `d`.
func xaeT21nChkCalls(trs any, d any, cx any) bool {
	if (!pairp(trs)) {
		return true
	} else {
		return (alTruthy(xaeT21nChkCall(alHead(trs), d, cx)) && alTruthy(xaeT21nChkCalls(alTail(trs), d, cx)))
	}
}

// True when static type `d` mentions a type variable of the template being rewritten (context slot 6).
func xaeT21nAbsMentP(d any, cx any) bool {
	return ((!(alAt(cx, 6) == nil)) && alTruthy(xaeT21nOpenP(d, alAt(alAt(cx, 6), 1))))
}

// Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
// check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
// receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
func xaeT21nChkEntail(tn string, d0 any, cx any) bool {
	eqs := func() any { if ((!(alAt(cx, 6) == nil)) && (alLen(alAt(cx, 6)) > 3)) { return alAt(alAt(cx, 6), 3) }; return map[any]any{} }()
	dk := func() any { if pairp(d0) { return stringDowncase(xaeFormatSexp(d0)) }; return "" }()
	d := func() any { if ((!(alEqual(dk, ""))) && alHas(eqs, dk)) { return alGet(eqs, dk) }; return d0 }()
	if (pairp(d) && alEq(alHead(d), alSym("dyn"))) {
		return true
	} else if symbolp(d) {
		return xaeT21nEntTrs([]any{tn}, d, cx)
	} else if (!(symbolp(alHead(d)) && (!(alHead(d) == nil)) && alTruthy(xaeProperListP(d)))) {
		return true
	} else if alTruthy(xaeT21nConcImplP(tn, alStr(alHead(d)), alMapGetOr(alAt(alAt(cx, 0), 2), tn, nil))) {
		return true
	} else {
		bi := alGet(alAt(cx, 3), alCat(tn, "|", alStr(alHead(d))))
		if (bi == nil) {
			return xaeT21nNoImpl(d, tn)
		} else {
			ok, bm := xaeT21nTgBind(bi, d, cx)
			if alTruthy(ok) {
				return xaeT21nCsWalk(
					alAt(bi, 4),
					bm,
					func(trs any, bt any) any {
						return xaeT21nEntTrs(trs, bt, cx)
					},
				)
			} else {
				return xaeT21nNoImpl(d, tn)
			}
		}
	}
}

// Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
// binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
// it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
// element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
func xaeT21nEntTrs(trs any, bt any, cx any) bool {
	if (!pairp(trs)) {
		return true
	} else {
		tn := xaeT21nTrName(alHead(trs))
		bs := alAt(alAt(cx, 6), 1)
		return (alTruthy(func() any {
				if alEqual(tn, "") {
					return true
				} else if (symbolp(bt) && (!(bt == nil)) && alHas(bs, alStr(bt))) {
					return alOr(
						xaeEffMemberP(tn, alGet(bs, alStr(bt))),
						func() any {
							return xaeRaise(alCat("Type error: type parameter ", alStr(bt), " lacks required trait constraint ", tn))
						},
					)
				} else if (symbolp(bt) && (!(bt == nil))) {
					return alOr(xaeT21nImplOkP(tn, bt, cx, 0), func() any { return xaeT21nNoImpl(bt, tn) })
				} else if (pairp(bt) && symbolp(alHead(bt)) && (!(alHead(bt) == nil))) {
					return alOr(
						alHas(alAt(cx, 3), alCat(tn, "|", alStr(alHead(bt)))),
						func() any {
							return xaeT21nNoImpl(bt, tn)
						},
					)
				} else {
					return true
				}
			}()) &&
			alTruthy(xaeT21nEntTrs(alTail(trs), bt, cx)))
	}
}

// xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
// binding is checked when the call runs.
func xaeT21nEntOpen(trs any, bt any, cx any) bool {
	return ((!(alTruthy(xaeT21nOpenP(bt, alAt(alAt(cx, 6), 1))))) || alTruthy(xaeT21nEntTrs(trs, bt, cx)))
}

// Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
// `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
func xaeT21nChkEntailed(tn string, d any, cx any) bool {
	return (alTruthy(xaeT21nEntailedP(tn, d, cx, 0)) ||
		alTruthy(xaeRaise(alCat("Type error: constraint (", tn, " ", stringDowncase(xaeFormatSexp(xaeT21nDispTy(d))), ") is not entailed in ", alAt(alAt(cx, 6), 0)))))
}

// Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
// decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
// (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
// constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
func xaeT21nEntailedP(tn string, ty any, cx any, d int64) bool {
	bs := alAt(alAt(cx, 6), 1)
	if (d > 16) {
		return nil
	} else if alTruthy(xaeEffMemberP(xaeT21nFactKey(tn, ty), alAt(alAt(cx, 6), 2))) {
		return true
	} else if (symbolp(ty) && (!(ty == nil)) && alHas(bs, alStr(ty))) {
		return xaeEffMemberP(tn, alGet(bs, alStr(ty)))
	} else if (!(alTruthy(xaeT21nOpenP(ty, bs)))) {
		return xaeT21nImplOkP(tn, ty, cx, 0)
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)) && alTruthy(xaeProperListP(ty))) {
		bi := alGet(alAt(cx, 3), alCat(tn, "|", alStr(alHead(ty))))
		return ((!(bi == nil)) &&
			alTruthy(func() any {
				ok, bm := xaeT21nTgBind(bi, ty, cx)
				return alAnd(
					ok,
					func() any {
						return xaeT21nCsWalk(
							alAt(bi, 4),
							bm,
							func(trs any, bt any) any {
								return xaeT21nEntAllP(trs, bt, cx, alWrap((d + 1)))
							},
						)
					},
				)
			}()))
	} else {
		return nil
	}
}

// xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped).
func xaeT21nEntAllP(trs any, bt any, cx any, d int64) bool {
	return ((!pairp(trs)) ||
		alTruthy(func() any {
			tn := xaeT21nTrName(alHead(trs))
			return alAnd(
				alOr(alEqual(tn, ""), func() any { return xaeT21nEntailedP(tn, bt, cx, d) }),
				func() any {
					return xaeT21nEntAllP(alTail(trs), bt, cx, d)
				},
			)
		}()))
}

// Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
// generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
// of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
// supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
func xaeT21nChkOpenPack(sp any, d any, cx any) bool {
	if ((!(alTruthy(xaeT21nOpenP(d, alAt(cx, 5))))) ||
		((alAt(sp, 2) == nil) &&
			pairp(d) &&
			alTruthy(xaeT21nFreeImplsP(alCons(alAt(sp, 0), xaeT21nAllSups(alAt(sp, 0), cx)), alStr(alHead(d)), cx)))) {
		return true
	} else {
		return xaeRaise(alCat("Type error: pack-dyn needs a statically known receiver type for trait ", alAt(sp, 0), "; annotate the operand"))
	}
}

// True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element.
func xaeT21nFreeImplsP(trs any, hn string, cx any) bool {
	return ((!pairp(trs)) ||
		alTruthy(func() any {
			bi := alGet(alAt(cx, 3), alCat(alHead(trs), "|", hn))
			return alAnd(
				(!(bi == nil)),
				func() any {
					return alAnd(xaeT21nCsFreeP(alAt(bi, 4)), func() any { return xaeT21nFreeImplsP(alTail(trs), hn, cx) })
				},
			)
		}()))
}

// True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
// and no `:where` constraint.
func xaeT21nCsFreeP(cs any) bool {
	if (!pairp(cs)) {
		return true
	} else if (symbolp(alHead(cs)) &&
		(!(alHead(cs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(cs))), ":where")) {
		return (!pairp(alTail(cs)))
	} else if (symbolp(alHead(cs)) || (pairp(alHead(cs)) && (alTail(alHead(cs)) == nil))) {
		return xaeT21nCsFreeP(alTail(cs))
	} else {
		return nil
	}
}

// True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic).
func xaeT21nOpenP(ty any, tvs any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alHas(tvs, alStr(ty))
	} else if pairp(ty) {
		return (alTruthy(xaeT21nOpenP(alHead(ty), tvs)) || alTruthy(xaeT21nOpenP(alTail(ty), tvs)))
	} else {
		return nil
	}
}

// Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound.
func xaeT21nBindsList(tps any, b any, acc any) any {
	if (!pairp(tps)) {
		return reverse(acc)
	} else if alHas(b, alHead(tps)) {
		return xaeT21nBindsList(alTail(tps), b, alCons(xaeT21nNorm(alGet(b, alHead(tps))), acc))
	} else {
		return nil
	}
}

// Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
// with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
func xaeT21nBdef(bi any, tnm string, m string, cx any) any {
	own := xaeT21nItemDef(alAt(bi, 2), m)
	if (!(own == nil)) {
		return own
	} else {
		tr := alGet(alAt(alAt(cx, 0), 1), tnm)
		d := func() any { if (tr == nil) { return nil }; return xaeT21nItemDef(alAt(tr, 4), m) }()
		if ((d == nil) || (!pairp(alTail(alTail(d))))) {
			return nil
		} else {
			tp := stringDowncase(alStr(alHead(alAt(tr, 1))))
			tg := alHead(alAt(bi, 1))
			after := alTail(alTail(alTail(d)))
			return alCons(alHead(d), alCons(alHead(alTail(d)), alCons(xaeSubstParamTypes(nth(2, d), tp, tg, nil), func() any { if (alTruthy(xaeReturnArrowP(after)) && pairp(alTail(after))) { return alCons(alHead(after), alCons(xaeSubstTparam(alHead(alTail(after)), tp, tg), alTail(alTail(after)))) }; return after }())))
		}
	}
}

// The `(def m ...)` method item of an impl named `m` (by base name), or nil.
func xaeT21nItemDef(items any, m string) any {
	if (!pairp(items)) {
		return nil
	} else if alTruthy(func() any {
		it := alHead(items)
		return alAnd(
			pairp(it),
			func() any {
				return alAnd(
					xaeImplDefHeadP(alHead(it)),
					func() any {
						return (pairp(alTail(it)) &&
							symbolp(alHead(alTail(it))) &&
							(!(alHead(alTail(it)) == nil)) &&
							alEqual(xaeBaseName(stringDowncase(alStr(alHead(alTail(it))))), xaeBaseName(m)))
					},
				)
			},
		)
	}()) {
		return alHead(items)
	} else {
		return xaeT21nItemDef(alTail(items), m)
	}
}

// Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
// specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
func xaeT21nGcall(h string, e any, args any, env any, cx any) any {
	sargs := xaeT21nExs(args, env, cx, nil)
	g := xaeT21nGspec(h, xaeT21nTys(args, env, cx, nil), cx)
	return alCons(func() any { if (g == nil) { return alHead(e) }; return g }(), sargs)
}

// Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
// give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
// matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
// and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
// erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
// time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
// checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
// their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
// head specializes (its header keeps the constraints of the parameters still dispatched at run time,
// xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
func xaeT21nGspec(h string, atys any, cx any) any {
	sig := alGet(alAt(cx, 2), h)
	tps := alAt(sig, 1)
	ptys := alAt(sig, 2)
	if (!(xaeProperListLenLoop(atys, 0) == xaeProperListLenLoop(ptys, 0))) {
		return nil
	} else {
		ok, b := xaeT21nGmatch(
	ptys,
	atys,
	xaeTparamSet(tps, map[any]any{}),
	alAt(alAt(cx, 0), 0),
	true,
	map[any]any{},
)
		bl := func() any { if alTruthy(ok) { return xaeT21nBindsList(tps, b, nil) }; return nil }()
		bc := xaeT21nFillUnbound(tps, b)
		_ab := func() any {
			if (!(alAt(cx, 6) == nil)) {
				return xaeT21nGcsWalk(
					alAt(sig, 6),
					alAt(sig, 4),
					bc,
					func(trs any, bt any) any {
						return xaeT21nEntOpen(trs, bt, cx)
					},
				)
			} else {
				return true
			}
		}()
		if (alTruthy(xaeT21nMentP(bl, alAt(cx, 1))) || alTruthy(xaeT21nMentP(atys, alAt(cx, 1)))) {
			xaeT21nGenCsChk(alAt(sig, 6), alAt(sig, 4), bc, cx)
			if alTruthy(xaeT21nMentP(bl, alAt(cx, 1))) {
				return alSym(xaeT21nSpecName("g", h, bl))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
// every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
// read as a type variable of the caller.
func xaeT21nFillUnbound(tps any, b any) any {
	if (!pairp(tps)) {
		return b
	} else if alHas(b, alHead(tps)) {
		return xaeT21nFillUnbound(alTail(tps), b)
	} else {
		return xaeT21nFillUnbound(alTail(tps), alPut(b, alHead(tps), alSym("__xae_b_unbound")))
	}
}

// Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
// matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
// argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
func xaeT21nGmatch(ps any, as any, tpset any, smap any, ok bool, b any) (any, any) {
	if (!pairp(ps)) {
		return ok, b
	} else {
		ok1, b1 := xaeT21nGmatch1(alHead(ps), alHead(as), tpset, smap, b)
		return xaeT21nGmatch(
			alTail(ps),
			alTail(as),
			tpset,
			smap,
			alAnd(ok, func() any { return ok1 }),
			func() any { if alTruthy(ok1) { return b1 }; return b }(),
		)
	}
}

// xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
// binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
// mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
// one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
// matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
// is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
// A failed pair keeps `b`.
func xaeT21nGmatch1(p any, a any, tpset any, smap any, b any) any {
	pn := xaeT21nNorm(xaeT21nUnalias(p, smap, 0))
	if (!(alTruthy(xaeT21nAnyP(a)) || alTruthy(xaeT21nAnybP(pn, b)))) {
		return xaeT15MatchTy(p, a, tpset, smap, b)
	} else if (symbolp(pn) && (!(pn == nil)) && alHas(tpset, alStr(pn))) {
		if alHas(b, alStr(pn)) {
			return alValues(xaeT21nGconsP(alGet(b, alStr(pn)), a, smap), b)
		} else {
			return alValues(true, alPut(b, alStr(pn), a))
		}
	} else if (pairp(pn) &&
		pairp(a) &&
		alTruthy(xaeProperListP(pn)) &&
		alTruthy(xaeProperListP(a)) &&
		symbolp(alHead(pn)) &&
		(!(alHead(pn) == nil)) &&
		alEq(alHead(pn), alHead(a)) &&
		(alLen(pn) == alLen(a)) &&
		(!(alHas(tpset, alStr(alHead(pn))))) &&
		(xaeT15LookupAssoc(alStr(alHead(pn)), smap) == nil) &&
		(!alTruthy(xaeT15RecordFormP(pn)))) {
		ok1, b1 := xaeT21nGmatch(alTail(pn), alTail(a), tpset, smap, true, b)
		return alValues(ok1, func() any { if alTruthy(ok1) { return b1 }; return b }())
	} else {
		ps := xaeT21nUnopt(xaeT21nAnysub(pn, b))
		return xaeT15MatchTy(func() any { if alEqual(ps, pn) { return p }; return ps }(), a, tpset, smap, b)
	}
}

// True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`.
func xaeT21nAnybP(ty any, b any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return xaeT21nAnyP(alMapGetOr(b, alStr(ty), nil))
	} else if pairp(ty) {
		return (alTruthy(xaeT21nAnybP(alHead(ty), b)) || alTruthy(xaeT21nAnybP(alTail(ty), b)))
	} else {
		return nil
	}
}

// Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it.
func xaeT21nAnysub(ty any, b any) any {
	if (symbolp(ty) && (!(ty == nil)) && alTruthy(xaeT21nAnyP(alMapGetOr(b, alStr(ty), nil)))) {
		return alGet(b, alStr(ty))
	} else if pairp(ty) {
		return alCons(xaeT21nAnysub(alHead(ty), b), xaeT21nAnysub(alTail(ty), b))
	} else {
		return ty
	}
}

// Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
// `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
func xaeT21nGconsP(bt any, a any, smap any) bool {
	ok, _ := xaeT15MatchTy(xaeT21nUnopt(bt), xaeT21nUnopt(a), map[any]any{}, smap, map[any]any{})
	return ok
}

// Normalized type `ty` with every `(? any)` inside it read as `any`.
func xaeT21nUnopt(ty any) any {
	if (!(pairp(ty) && alTruthy(xaeProperListP(ty)))) {
		return ty
	} else if (symbolp(alHead(ty)) &&
		alEqual(alStr(alHead(ty)), "?") &&
		(alLen(ty) == 2) &&
		alEq(xaeT21nUnopt(alHead(alTail(ty))), alSym("any"))) {
		return alSym("any")
	} else {
		return xaeT21nUnoptList(ty, nil)
	}
}

// Maps `xae-t21n-unopt` over a list of types.
func xaeT21nUnoptList(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT21nUnoptList(alTail(xs), alCons(xaeT21nUnopt(alHead(xs)), acc))
	}
}

// True when normalized type `ty` mentions the type `any`.
func xaeT21nAnyP(ty any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alEq(ty, alSym("any"))
	} else if pairp(ty) {
		return (alTruthy(xaeT21nAnyP(alHead(ty))) || alTruthy(xaeT21nAnyP(alTail(ty))))
	} else {
		return nil
	}
}

// Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
// compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
func xaeT21nGenCsChk(cns any, wcons any, b any, cx any) bool {
	return xaeT21nGcsWalk(
		cns,
		wcons,
		b,
		func(trs any, bt any) any {
			return xaeT21nTrsOkP(trs, bt, cx, 0, true)
		},
	)
}

// Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
// each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
// constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
// True when every call is.
func xaeT21nGcsWalk(cns any, wcons any, b any, chk any) bool {
	if pairp(cns) {
		return (((!pairp(alHead(cns))) ||
				alTruthy(chk(alTail(alHead(cns)), alMapGetOr(b, alStr(alHead(alHead(cns))), nil)))) &&
			alTruthy(xaeT21nGcsWalk(alTail(cns), wcons, b, chk)))
	} else if (!pairp(wcons)) {
		return true
	} else if alTruthy(func() any {
		w := alHead(wcons)
		return (vecp(w) &&
			alEq(alAt(w, 0), alSym("trait")) &&
			pairp(xaeT18bStripEffArgs(alAt(w, 2))) &&
			(alTail(xaeT18bStripEffArgs(alAt(w, 2))) == nil))
	}()) {
		return (alTruthy(chk([]any{alAt(alHead(wcons), 1)}, xaeT21nNorm(xaeT15SubstMany(alHead(xaeT18bStripEffArgs(alAt(alHead(wcons), 2))), b)))) &&
			alTruthy(xaeT21nGcsWalk(nil, alTail(wcons), b, chk)))
	} else {
		return xaeT21nGcsWalk(nil, alTail(wcons), b, chk)
	}
}

// Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
// `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
// the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
// any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
// is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
// the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
// verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
func xaeT21nPack(e any, args any, env any, cx any) any {
	if (!(pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil))) {
		return alCons(alHead(e), xaeT21nExs(args, env, cx, nil))
	} else {
		sx := xaeT21nEx(alHead(alTail(args)), env, cx)
		sp := xaeT18bTryParseDynSpec(alHead(args))
		d := func() any { if (sp == nil) { return nil }; return xaeT21nTy(alHead(alTail(args)), env, cx) }()
		_ab := func() any { if ((!(sp == nil)) && alTruthy(xaeT21nAbsMentP(d, cx))) { return xaeT21nChkEntailed(alAt(sp, 0), d, cx) }; return true }()
		_ck := func() any { if ((!(sp == nil)) && alTruthy(xaeT21nChkP(d, alAt(sp, 0), cx))) { return alAnd(xaeT21nChkOpenPack(sp, d, cx), func() any { return xaeT21nChkPack(alAt(sp, 0), d, cx) }) }; return true }()
		k := func() any { if (sp == nil) { return "" }; return xaeT21nPackKey(alAt(sp, 0), d, cx) }()
		ss := func() any { if ((!(sp == nil)) && pairp(d)) { return xaeT21nPackSpecs(alAt(sp, 0), d, cx) }; return nil }()
		if pairp(ss) {
			return []any{alHead(e), alHead(args), sx, alCons(alSym(alCat(xaeT21nKeyPfx(), alStr(alHead(d)))), ss)}
		} else if (!(alEqual(k, ""))) {
			return []any{alHead(e), alHead(args), sx, alSym(alCat(xaeT21nKeyPfx(), k))}
		} else {
			return []any{alHead(e), alHead(args), sx}
		}
	}
}

// Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution.
func xaeT21nPackKey(tnm string, d any, cx any) string {
	if (symbolp(d) &&
		(!(d == nil)) &&
		alHas(alAt(cx, 1), alStr(d)) &&
		alTruthy(xaeT21nConcImplP(tnm, alStr(d), alMapGetOr(alAt(alAt(cx, 0), 2), tnm, nil)))) {
		return alStr(d)
	} else if (pairp(d) &&
		symbolp(alHead(d)) &&
		(!(alHead(d) == nil)) &&
		alHas(alAt(cx, 1), alStr(alHead(d))) &&
		alHas(alAt(cx, 3), alCat(tnm, "|", alStr(alHead(d)))) &&
		(!(alTruthy(xaeT21nMentP(alTail(d), alAt(cx, 1)))))) {
		return alStr(alHead(d))
	} else {
		return ""
	}
}

// Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
// its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
// constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
// its impl-key marker or run-time resolution.
func xaeT21nPackSpecs(tnm string, d any, cx any) any {
	if (!(symbolp(alHead(d)) && (!(alHead(d) == nil)))) {
		return nil
	} else {
		return xaeT21nPackTrSpecs([]any{tnm}, d, cx, map[any]any{}, nil)
	}
}

// Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
// A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
// emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
// the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
// `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
// verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
// keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
// cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
// mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
// `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
// (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
func xaeT21nPackTrSpecs(trs any, d any, cx any, vis any, acc any) any {
	if (!pairp(trs)) {
		return reverse(acc)
	} else if alHas(vis, alHead(trs)) {
		return xaeT21nPackTrSpecs(alTail(trs), d, cx, vis, acc)
	} else {
		tn := alHead(trs)
		tr := alGet(alAt(alAt(cx, 0), 1), tn)
		hn := alStr(alHead(d))
		bi := alGet(alAt(cx, 3), alCat(tn, "|", hn))
		bl := func() any {
			if (bi == nil) {
				return nil
			} else {
				ok, b := xaeT21nTgBind(bi, d, cx)
				if alTruthy(ok) {
					return xaeT21nBindsList(alAt(bi, 0), b, nil)
				} else {
					return nil
				}
			}
		}()
		return xaeT21nPackTrSpecs(
			append(
				func() any { if (tr == nil) { return nil }; return xaeT21nSupNames(alAt(tr, 3), nil) }(),
				alTail(trs),
			),
			d,
			cx,
			alPut(vis, tn, true),
			func() any {
				if ((!(tr == nil)) &&
					(!(bl == nil)) &&
					(alTruthy(xaeT21nMentP(bl, alAt(cx, 1))) || alHas(alAt(cx, 1), hn)) &&
					((!(alTruthy(xaeT21nOpenP(bl, alAt(cx, 5))) ||
							(alTruthy(xaeT21nAbsMentP(bl, cx)) && (!(alTruthy(xaeT21nMentP(bl, alAt(cx, 1)))))))) ||
						alTruthy(xaeT21nCsFreeP(alAt(bi, 4)))) &&
					alTruthy(xaeT21nPackCsOkP(alAt(bi, 4), xaeT21nZip(alAt(bi, 0), bl, map[any]any{}), cx))) {
					ms := xaeT21nPackMSpecs(alAt(tr, 2), bi, tn, hn, bl, cx, acc)
					cps := func() any { if alTruthy(xaeT21nCsFreeP(alAt(bi, 4))) { return nil }; return xaeT21nBareTps(alAt(bi, 0), bl, cx, nil) }()
					if (alEq(ms, acc) || (!pairp(cps))) {
						return ms
					} else {
						return alCons(alSym(xaeT21nSpecName("c", alCat(tn, " ", hn), cps)), ms)
					}
				} else {
					return acc
				}
			}(),
		)
	}
}

// Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
// and no erased head, so a run-time element check sees exactly the value it stands for.
func xaeT21nBareTps(tps any, bl any, cx any, acc any) any {
	if (!(pairp(tps) && pairp(bl))) {
		return reverse(acc)
	} else {
		return xaeT21nBareTps(
			alTail(tps),
			alTail(bl),
			cx,
			func() any {
				if (alTruthy(xaeT21nAbsMentP(alHead(bl), cx)) &&
					(!(alTruthy(xaeT21nMentP(alHead(bl), alAt(cx, 1)))))) {
					return alCons(stringDowncase(alStr(alHead(tps))), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition).
func xaeT21nChkPfx() string {
	return alCat(xaeT21nSpecPfx(), "c:")
}

// Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
// holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
// element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
// position (an erased element, verified statically) being skipped. True when there is no such marker.
func xaeT21nPackSlotChk(specs any, otr string, key string, v any, smap any) bool {
	if (!pairp(specs)) {
		return true
	} else if (!(alTruthy(xaeStrPfxP(alStr(alHead(specs)), xaeT21nChkPfx())))) {
		return xaeT21nPackSlotChk(alTail(specs), otr, key, v, smap)
	} else {
		pr := xaeT21nSpecParse(alStr(alHead(specs)))
		par := alGet(smap, xaeImplParKey(otr, key))
		if (!(alEqual(alAt(pr, 1), alCat(otr, " ", key)))) {
			return xaeT21nPackSlotChk(alTail(specs), otr, key, v, smap)
		} else if (par == nil) {
			return true
		} else {
			return xaeT21nParChkAt(
				alAt(par, 0),
				v,
				alAt(par, 1),
				xaeT21nTrsOnly(alAt(par, 1), alAt(par, 2), alAt(pr, 2), nil),
				otr,
				key,
				smap,
			)
		}
	}
}

// The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
// `ps` emptied (no check there).
func xaeT21nTrsOnly(names any, trss any, ps any, acc any) any {
	if (!(pairp(names) && pairp(trss))) {
		return reverse(acc)
	} else {
		return xaeT21nTrsOnly(
			alTail(names),
			alTail(trss),
			ps,
			alCons(func() any { if alTruthy(xaeT21nStrMemP(alHead(names), ps)) { return alHead(trss) }; return nil }(), acc),
		)
	}
}

// True when string `s` is an element of the list of strings `xs`.
func xaeT21nStrMemP(s string, xs any) bool {
	return (pairp(xs) && (alEqual(s, alHead(xs)) || alTruthy(xaeT21nStrMemP(s, alTail(xs)))))
}

// xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
// trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
func xaeT21nParChkAt(kind string, v any, names any, trss any, tr string, key string, smap any) bool {
	if alEqual(kind, "list") {
		return xaeTraitDescChk(v, alCons(alSym("list"), 0), names, trss, tr, key, smap)
	} else if (alEqual(kind, "vec") || alEqual(kind, "pvec")) {
		return xaeTraitDescChk(v, alCons(alSym("vec"), 0), names, trss, tr, key, smap)
	} else if alEqual(kind, "?") {
		return xaeTraitDescChk(v, alCons(alSym("opt"), 0), names, trss, tr, key, smap)
	} else if alEqual(kind, "pair") {
		return xaeTraitDescChk(v, alCons(alSym("pair"), alCons(0, 1)), names, trss, tr, key, smap)
	} else {
		return xaeTraitUserParChk(v, key, names, trss, tr, smap)
	}
}

// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
// `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
// structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
// diagnostic (as the compiler rejects the instantiation).
func xaeT21nPackCsOkP(cs any, bm any, cx any) bool {
	return xaeT21nCsOkP(cs, bm, cx, 0, true)
}

// Lowercase trait names of raw `(Super a)` supertrait entries.
func xaeT21nSupNames(es any, acc any) any {
	if (!pairp(es)) {
		return reverse(acc)
	} else if (pairp(alHead(es)) && symbolp(alHead(alHead(es))) && (!(alHead(alHead(es)) == nil))) {
		return xaeT21nSupNames(alTail(es), alCons(stringDowncase(alStr(alHead(alHead(es)))), acc))
	} else {
		return xaeT21nSupNames(alTail(es), acc)
	}
}

// Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
// that parameterized impl `bi` over constructor `hn` defines or inherits.
func xaeT21nPackMSpecs(ms any, bi any, tn string, hn string, bl any, cx any, acc any) any {
	if (!pairp(ms)) {
		return acc
	} else {
		return xaeT21nPackMSpecs(
			alTail(ms),
			bi,
			tn,
			hn,
			bl,
			cx,
			func() any { if (xaeT21nBdef(bi, tn, alAt(alHead(ms), 0), cx) == nil) { return acc }; return alCons(alSym(xaeT21nSpecName("b", alCat(tn, " ", hn, " ", alAt(alHead(ms), 0)), bl)), acc) }(),
		)
	}
}

// Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step.
func xaeT21nThrName() string {
	return "__xae_b_t21n_thr"
}

// Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
// resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
// (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
// next step.
func xaeT21nSteps(steps any, ct any, env any, cx any, acc any) any {
	if (!pairp(steps)) {
		return reverse(acc)
	} else {
		s := alHead(steps)
		hd := func() any {
			if (symbolp(s) && (!(s == nil))) {
				return s
			} else if (pairp(s) && alTruthy(xaeProperListP(s)) && symbolp(alHead(s)) && (!(alHead(s) == nil))) {
				return alHead(s)
			} else {
				return nil
			}
		}()
		h := func() any { if (hd == nil) { return "" }; return stringDowncase(alStr(hd)) }()
		sargs0 := func() any { if pairp(s) { return alTail(s) }; return nil }()
		sargs := func() any { if pairp(s) { return xaeT21nExs(sargs0, env, cx, nil) }; return nil }()
		glob := ((!(alEqual(h, ""))) && (!(alHas(env, h))))
		tc := func() any { if (alTruthy(glob) && alTruthy(xaeT21nSpMethodP(h, cx))) { return xaeT21nStepCall(h, sargs0, ct, env, cx) }; return nil }()
		gs := func() any { if (alTruthy(glob) && (tc == nil) && alHas(alAt(cx, 2), h)) { return xaeT21nGspec(h, append(xaeT21nTys(sargs0, env, cx, nil), []any{ct}), cx) }; return nil }()
		callee := func() any { if (tc == nil) { return gs }; return alHead(tc) }()
		return xaeT21nSteps(
			alTail(steps),
			func() any { if (tc == nil) { return xaeT21nStepTy(s, ct, env, cx) }; return alTail(tc) }(),
			env,
			cx,
			alCons(func() any {
				if (!(callee == nil)) {
					if pairp(s) {
						return alCons(callee, sargs)
					} else {
						return callee
					}
				} else if pairp(s) {
					if (hd == nil) {
						return xaeT21nExs(s, env, cx, nil)
					} else {
						return alCons(hd, sargs)
					}
				} else {
					return s
				}
			}(), acc),
		)
	}
}

// Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
// step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
func xaeT21nStepTy(s any, ct any, env any, cx any) any {
	v := alSym(xaeT21nThrName())
	env2 := alPut(env, xaeT21nThrName(), ct)
	if (symbolp(s) && (!(s == nil))) {
		return xaeT21nTy([]any{s, v}, env2, cx)
	} else if (pairp(s) && alTruthy(xaeProperListP(s)) && symbolp(alHead(s)) && (!(alHead(s) == nil))) {
		return xaeT21nTy(append(s, []any{v}), env2, cx)
	} else {
		return nil
	}
}

// Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`.
func xaeT21nStepCall(h string, sargs0 any, ct any, env any, cx any) any {
	t15 := alAt(cx, 0)
	msig := alGet(alAt(t15, 3), h)
	tnm := alAt(msig, 0)
	tp := stringDowncase(alStr(alHead(alAt(alGet(alAt(t15, 1), tnm), 1))))
	ptys := alAt(msig, 2)
	k := xaeProperListLenLoop(sargs0, 0)
	si := xaeT21nSelfIdx(ptys, tp, 0)
	if ((si < 0) || (!(alWrap((k + 1)) == xaeProperListLenLoop(ptys, 0)))) {
		return alCons(nil, nil)
	} else {
		d := func() any { if (si == k) { return ct }; return xaeT21nTy(nth(si, sargs0), env, cx) }()
		return alCons(xaeT21nDisp(tnm, alAt(msig, 1), d, cx), func() any { if ((d == nil) || (alAt(msig, 3) == nil)) { return nil }; return xaeT21nNorm(xaeT15SubstMany(alAt(msig, 3), alPut(map[any]any{}, tp, d))) }())
	}
}

// Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
// kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
// and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
func xaeT21nSpecName(kind string, id string, bl any) string {
	return alCat(xaeT21nSpecPfx(), kind, ":", alStr(alLen(id)), ":", id, ":", xaeFormatSexp(bl))
}

// Parses a specialization name into `#(kind id binding)`.
func xaeT21nSpecParse(s string) any {
	p := alLen(xaeT21nSpecPfx())
	c := stringFind(s, ":", alWrap((p + 2)))
	n := alInt(alSub(s, alWrap((p + 2)), c))
	b := alWrap((alWrap((c + 1)) + n))
	return []any{
		alSub(s, p, alWrap((p + 1))),
		alSub(s, alWrap((c + 1)), b),
		alHead(parseLisp(alSub(s, alWrap((b + 1)), alLen(s)))),
	}
}

// Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
// xae-t21n-chk-pfx, name no definition).
func xaeT21nScan(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			return xaeT21nScan(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else if (symbolp(x) &&
			(!(x == nil)) &&
			alTruthy(xaeStrPfxP(alStr(x), xaeT21nSpecPfx())) &&
			(!(alTruthy(xaeStrPfxP(alStr(x), xaeT21nChkPfx()))))) {
			return xaeT21nScan(rem, alPut(acc, alStr(x), true))
		} else {
			return xaeT21nScan(rem, acc)
		}
	}
}

// Names of `ks` not yet in `done`.
func xaeT21nNewKeys(ks any, done any, acc any) any {
	if (!pairp(ks)) {
		return reverse(acc)
	} else if alHas(done, alHead(ks)) {
		return xaeT21nNewKeys(alTail(ks), done, acc)
	} else {
		return xaeT21nNewKeys(alTail(ks), done, alCons(alHead(ks), acc))
	}
}

// Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
// compiler's monomorphization cap (16) fails with its diagnostic.
func xaeT21nSpecs(todo any, d int64, cx any, done any, acc any) any {
	ks := xaeT21nNewKeys(mapKeys(todo), done, nil)
	if (!pairp(ks)) {
		return reverse(acc)
	} else if (d > 16) {
		return xaeRaise(alCat("Type error: trait specialization depth exceeded while instantiating ", alAt(xaeT21nSpecParse(alHead(ks)), 1)))
	} else {
		defs := xaeT21nGenAll(ks, cx, nil)
		return xaeT21nSpecs(
			xaeT21nScan(defs, map[any]any{}),
			alWrap((d + 1)),
			cx,
			xaeT21nNameSet(ks, done),
			append(reverse(defs), acc),
		)
	}
}

// Generates the specialization definitions named by `ks`.
func xaeT21nGenAll(ks any, cx any, acc any) any {
	if (!pairp(ks)) {
		return reverse(acc)
	} else {
		return xaeT21nGenAll(alTail(ks), cx, alCons(xaeT21nGen(alHead(ks), cx), acc))
	}
}

// Binding map of type-parameter names `tps` to the types of `bl`.
func xaeT21nZip(tps any, bl any, acc any) any {
	if ((!pairp(tps)) || (!pairp(bl))) {
		return acc
	} else {
		return xaeT21nZip(alTail(tps), alTail(bl), alPut(acc, stringDowncase(alStr(alHead(tps))), alHead(bl)))
	}
}

// Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
// inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
// still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
// erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
func xaeT21nGhdrTps(xs any, bm any, cx any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":where")) {
		return reverse(acc)
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaeT21nGhdrTps(alTail(xs), bm, cx, alCons(alHead(xs), acc))
	} else if (pairp(alHead(xs)) && symbolp(alHead(alHead(xs))) && (!(alHead(alHead(xs)) == nil))) {
		return xaeT21nGhdrTps(
			alTail(xs),
			bm,
			cx,
			alCons(func() any { if alTruthy(xaeT21nMentP(alMapGetOr(bm, stringDowncase(alStr(alHead(alHead(xs)))), nil), alAt(cx, 1))) { return alHead(alHead(xs)) }; return alHead(xs) }(), acc),
		)
	} else {
		return xaeT21nGhdrTps(alTail(xs), bm, cx, acc)
	}
}

// Splits `"<trait> <ctor> <method>"` at its spaces.
func xaeT21nSplit3(s string) any {
	i := stringFind(s, " ", 0)
	j := stringFind(s, " ", alWrap((i + 1)))
	return []any{alSub(s, 0, i), alSub(s, alWrap((i + 1)), j), alSub(s, alWrap((j + 1)), alLen(s))}
}

// Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
// apart from the template's own type parameters, xae-t21n-uncap).
func xaeT21nGen(name string, cx any) any {
	pr := xaeT21nSpecParse(name)
	bl := alAt(pr, 2)
	if alEqual(alAt(pr, 0), "g") {
		sig := alGet(alAt(cx, 2), alAt(pr, 1))
		f := alAt(sig, 5)
		return xaeT21nSpecDef(
			alSym(name),
			xaeT21nGhdrTps(alTail(alHead(alTail(f))), xaeT21nZip(alAt(sig, 1), bl, map[any]any{}), cx, nil),
			f,
			[]any{
				alAt(cx, 0),
				alAt(cx, 1),
				alAt(cx, 2),
				alAt(cx, 3),
				xaeT21nZip(
					alAt(sig, 1),
					xaeT21nUncap(bl, xaeT21nLowSet(alAt(sig, 1), map[any]any{})),
					map[any]any{},
				),
				map[any]any{},
				nil,
			},
		)
	} else {
		ps := xaeT21nSplit3(alAt(pr, 1))
		bi := alGet(alAt(cx, 3), alCat(alHead(ps), "|", alHead(alTail(ps))))
		return xaeT21nSpecDef(
			alSym(name),
			xaeT21nSyms(alAt(bi, 0), nil),
			xaeT21nBdef(bi, alHead(ps), nth(2, ps), cx),
			[]any{
				alAt(cx, 0),
				alAt(cx, 1),
				alAt(cx, 2),
				alAt(cx, 3),
				xaeT21nZip(
					alAt(bi, 0),
					xaeT21nUncap(bl, xaeT21nLowSet(alAt(bi, 0), map[any]any{})),
					map[any]any{},
				),
				map[any]any{},
				nil,
			},
		)
	}
}

// Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
// `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
// binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
// xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
// an unknown type, left to run-time dispatch as before.
func xaeT21nUncap(ty any, ks any) any {
	if (symbolp(ty) && (!(ty == nil)) && alHas(ks, stringDowncase(alStr(ty)))) {
		return alSym(alCat("__xae_b_tv:", stringDowncase(alStr(ty))))
	} else if pairp(ty) {
		return alCons(xaeT21nUncap(alHead(ty), ks), xaeT21nUncap(alTail(ty), ks))
	} else {
		return ty
	}
}

// Set of the lowercase names of `xs` (symbols or strings).
func xaeT21nLowSet(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaeT21nLowSet(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	}
}

// Symbols of a list of names.
func xaeT21nSyms(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xaeT21nSyms(alTail(xs), alCons(alSym(alHead(xs)), acc))
	}
}

// Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`.
func xaeT21nSpecDef(nm any, tps any, f any, cx any) any {
	g := xaeT21nDef(f, cx)
	return alCons(alSym("def"), alCons(func() any { if pairp(tps) { return alCons(nm, tps) }; return nm }(), alTail(alTail(g))))
}

// Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
// method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
func xaeT21nDflts(forms any, cx any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := xaeUnwrapModTop(alHead(forms))
		args := func() any { if pairp(f) { return alTail(f) }; return nil }()
		hdr := func() any { if (alEqual(xaeTopHead(f), "impl") && pairp(args) && (!alTruthy(xaeT15ImplParFormP(args)))) { return alHead(args) }; return nil }()
		tnm := func() any { if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) { return stringDowncase(alStr(alHead(hdr))) }; return "" }()
		tg := func() any { if (pairp(hdr) && pairp(alTail(hdr)) && (alTail(alTail(hdr)) == nil)) { return alHead(alTail(hdr)) }; return nil }()
		tr := func() any { if alEqual(tnm, "") { return nil }; return alGet(alAt(alAt(cx, 0), 1), tnm) }()
		return xaeT21nDflts(
			alTail(forms),
			cx,
			func() any {
				if ((!(tr == nil)) &&
					symbolp(tg) &&
					(!(tg == nil)) &&
					alHas(alAt(cx, 1), stringDowncase(alStr(tg))) &&
					pairp(alAt(tr, 1)) &&
					(alTail(alAt(tr, 1)) == nil)) {
					return xaeT21nDfltMs(
						alAt(tr, 4),
						tnm,
						stringDowncase(alStr(alHead(alAt(tr, 1)))),
						xaeT21nNorm(tg),
						alTail(args),
						cx,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`.
func xaeT21nDfltMs(ds any, tnm string, tp string, tg any, items any, cx any, acc any) any {
	if (!pairp(ds)) {
		return acc
	} else {
		d := alHead(ds)
		m := func() any { if (pairp(alTail(d)) && symbolp(alHead(alTail(d))) && (!(alHead(alTail(d)) == nil))) { return stringDowncase(alStr(alHead(alTail(d)))) }; return "" }()
		return xaeT21nDfltMs(
			alTail(ds),
			tnm,
			tp,
			tg,
			items,
			cx,
			func() any {
				if (alEqual(m, "") || (!(xaeT21nItemDef(items, m) == nil)) || (!pairp(alTail(alTail(d))))) {
					return acc
				} else {
					cx2 := []any{
						alAt(cx, 0),
						alAt(cx, 1),
						alAt(cx, 2),
						alAt(cx, 3),
						alPut(map[any]any{}, tp, tg),
						map[any]any{},
						nil,
					}
					after := alTail(alTail(alTail(d)))
					tail := func() any { if (pairp(after) && pairp(alTail(after))) { return alTail(alTail(after)) }; return nil }()
					rest := func() any { if (pairp(tail) && alTruthy(xaeTraitCapFormP(alHead(tail)))) { return alTail(tail) }; return tail }()
					_, body := xaeTraitSplitCtrs(rest, nil)
					return alPut(acc, alCat(tnm, "|", alStr(tg), "|", m), xaeT21nExs(body, xaeT21nParamEnv(nth(2, d), map[any]any{}, cx2), cx2, nil))
				}
			}(),
		)
	}
}

// Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
// target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
func xaeT21nDefaultForm(rec any, tp string, tysym any, tname string, ty string, smap any) any {
	sb := alMapGetOr(alMapGetOr(smap, alSym("__t21n_dflt"), map[any]any{}), alCat(tname, "|", ty, "|", alAt(rec, 0)), nil)
	if (sb == nil) {
		return xaeTraitDefaultForm(rec, tp, tysym)
	} else {
		return append(
			[]any{
				alSym("def"),
				alSym(alAt(rec, 0)),
				xaeSubstParamTypes(alAt(rec, 1), tp, tysym, nil),
				alSym("->"),
				xaeSubstTparam(alAt(rec, 2), tp, tysym),
			},
			append(alAt(alAt(rec, 7), 0), sb),
		)
	}
}

// Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
// `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
func xaeT21nPackOkey(args any) string {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(alTail(alTail(alTail(args))) == nil)) {
		m := alHead(alTail(alTail(args)))
		if alTruthy(xaeT21nKeySymP(m)) {
			s := alStr(m)
			return alSub(s, alLen(xaeT21nKeyPfx()), alLen(s))
		} else if (pairp(m) && alTruthy(xaeT21nKeySymP(alHead(m))) && alTruthy(xaeT21nSpecSymsP(alTail(m)))) {
			s := alStr(alHead(m))
			return alSub(s, alLen(xaeT21nKeyPfx()), alLen(s))
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// True for an unforgeable `pack-dyn` impl-key marker symbol.
func xaeT21nKeySymP(x any) bool {
	return (symbolp(x) && (!(x == nil)) && alTruthy(xaeStrPfxP(alStr(x), xaeT21nKeyPfx())))
}

// True when `xs` is a non-empty proper list of unforgeable specialization symbols.
func xaeT21nSpecSymsP(xs any) bool {
	if (xs == nil) {
		return nil
	} else if (!pairp(xs)) {
		return nil
	} else if (!(symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alTruthy(xaeStrPfxP(alStr(alHead(xs)), xaeT21nSpecPfx())))) {
		return nil
	} else if (alTail(xs) == nil) {
		return true
	} else {
		return xaeT21nSpecSymsP(alTail(xs))
	}
}

// Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list.
func xaeT21nPackOspecs(args any) any {
	if alEqual(xaeT21nPackOkey(args), "") {
		return nil
	} else {
		m := alHead(alTail(alTail(args)))
		if pairp(m) {
			return alTail(m)
		} else {
			return nil
		}
	}
}

// The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
// method a vtable slot calls), or nil.
func xaeT21nPackSlotFn(specs any, otr string, key string, mnm string) any {
	if (!pairp(specs)) {
		return nil
	} else if alTruthy(func() any {
		pr := xaeT21nSpecParse(alStr(alHead(specs)))
		return (alEqual(alAt(pr, 0), "b") && alEqual(alAt(pr, 1), alCat(otr, " ", key, " ", mnm)))
	}()) {
		return alHead(specs)
	} else {
		return xaeT21nPackSlotFn(alTail(specs), otr, key, mnm)
	}
}

