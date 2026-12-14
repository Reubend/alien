// [Alien pure view (go) | 101 fns, 0 structs | 0 effectful]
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
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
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

// Scans a string slice for any ASCII uppercase byte (`A`–`Z`) so frontend and macro scanners can skip
// `string-downcase` on already-lowercase identifiers.
func xaStrHasUpperP(s any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if ((c >= 65) && (c <= 90)) {
			return true
		} else {
			return xaStrHasUpperP(s, alWrap((i + 1)), n)
		}
	}
}

// Records any `__xm_`, `__pl_`, or `__th_` symbol (case-insensitively) into the used-name AVL set so
// macro gensyms never collide with user identifiers.
func xaMacUsedSym(item any, names any) any {
	raw := alStr(item)
	n := alLen(raw)
	if ((n >= 5) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95) && (alAt(raw, 4) == 95)) {
		name := stringDowncase(raw)
		pfx := alSub(name, 0, 5)
		if (alEqual(pfx, "__xm_") || alEqual(pfx, "__pl_") || alEqual(pfx, "__th_")) {
			return xaAvlPut(name, true, names)
		} else {
			return names
		}
	} else {
		return names
	}
}

// Inner list-walking step of `xa-mac-used-names` that checks the 5-char `__*_` prefix inline before calling `xa-mac-used-sym`.
func xaMacUsedList(xs any, rest any, names any) any {
	if pairp(xs) {
		hd := alHead(xs)
		tl := alTail(xs)
		if symbolp(hd) {
			raw := alStr(hd)
			if ((alLen(raw) >= 5) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95) && (alAt(raw, 4) == 95)) {
				return xaMacUsedList(tl, rest, xaMacUsedSym(hd, names))
			} else {
				return xaMacUsedList(tl, rest, names)
			}
		} else if pairp(hd) {
			return xaMacUsedList(tl, alCons(hd, rest), names)
		} else {
			return xaMacUsedList(tl, rest, names)
		}
	} else if symbolp(xs) {
		raw := alStr(xs)
		if ((alLen(raw) >= 5) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95) && (alAt(raw, 4) == 95)) {
			return xaMacUsedNames(rest, xaMacUsedSym(xs, names))
		} else {
			return xaMacUsedNames(rest, names)
		}
	} else {
		return xaMacUsedNames(rest, names)
	}
}

// Explicit-stack scan recording existing `__xm_`/`__pl_`/`__th_` user symbols so macro gensyms never collide.
func xaMacUsedNames(stk any, names any) any {
	if (stk == nil) {
		return names
	} else {
		item := alHead(stk)
		rest := alTail(stk)
		if pairp(item) {
			return xaMacUsedList(item, rest, names)
		} else if symbolp(item) {
			raw := alStr(item)
			if ((alLen(raw) >= 5) && (alAt(raw, 0) == 95) && (alAt(raw, 1) == 95) && (alAt(raw, 4) == 95)) {
				return xaMacUsedNames(rest, xaMacUsedSym(item, names))
			} else {
				return xaMacUsedNames(rest, names)
			}
		} else {
			return xaMacUsedNames(rest, names)
		}
	}
}

// Generates a hygienic macro symbol with the requested prefix, realizing a lazy used-name set on first gensym.
func xaMacGensymPfx(pfx any, gid any) any {
	u0 := alTail(gid)
	used := func() any { if (pairp(u0) && alEq(alHead(u0), alSym("lazy"))) { return xaMacUsedNames(alTail(u0), nil) }; return u0 }()
	name := alCat(pfx, alStr(alHead(gid)))
	next := alCons((alHead(gid) + 1), used)
	if alTruthy(xaAvlGet(name, used)) {
		return xaMacGensymPfx(pfx, next)
	} else {
		return alCons(alSym(name), next)
	}
}

// Generates a fresh `__xm_<n>` hygienic macro temporary symbol.
func xaMacGensym(gid any) any {
	return xaMacGensymPfx("__xm_", gid)
}

// Checks whether a `let`/`let*` binding list contains any typed `((x T) init)` binder needing desugaring.
func xaMacBndsTypedP(bnds any) any {
	if (pairp(bnds) == nil) {
		return nil
	} else if (pairp(alHead(bnds)) && pairp(alHead(alHead(bnds)))) {
		return true
	} else {
		return xaMacBndsTypedP(alTail(bnds))
	}
}

// Extracts the variable symbol from a plain `(x init)` or typed `((x T) init)` binding entry.
func xaMacBndVar(b any) any {
	v := alHead(b)
	if pairp(v) {
		return alHead(v)
	} else {
		return v
	}
}

// Tests even list length to recognize `(map k1 v1 ...)` map-literal sugar.
func xaMacEvenLenP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if (pairp(alTail(xs)) == nil) {
		return nil
	} else {
		return xaMacEvenLenP(alTail(alTail(xs)))
	}
}

// Desugars alternating key/value pairs from `(map ...)` into shadow-proof nested `(__xa_b_map-put ...)` calls.
func xaMacBuildMapPut(kvs any, acc any) any {
	if ((kvs == nil) || (alTail(kvs) == nil)) {
		return acc
	} else {
		return xaMacBuildMapPut(
			alTail(alTail(kvs)),
			[]any{alSym("__xa_b_map-put"), acc, alHead(kvs), alHead(alTail(kvs))},
		)
	}
}

// Case-normalized fallback for `xa-mac-has-match-loop` that detects macro-expandable forms on mixed-case
// or `_`-prefixed heads and resumes the worklist scan.
func xaMacHasMatchStr(hn any, args any, rem any) any {
	if (alEqual(hn, "match") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "future") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing")) {
		return true
	} else if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		return xaMacHasMatchLoop(rem)
	} else if (alEqual(hn, "map") && alTruthy(xaMacEvenLenP(args))) {
		return true
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		if (pairp(args) == nil) {
			return xaMacHasMatchLoop(rem)
		} else if alTruthy(xaMacBndsTypedP(alHead(args))) {
			return true
		} else {
			return xaMacHasMatchLoop(xaFfiPushAny(alTail(args), xaPushMcRhssSafe(alHead(args), rem)))
		}
	} else if alEqual(hn, "mv-let") {
		if (pairp(args) == nil) {
			return xaMacHasMatchLoop(rem)
		} else {
			return xaMacHasMatchLoop(xaFfiPushAny(alTail(args), rem))
		}
	} else if alEqual(hn, "lambda") {
		if (pairp(args) == nil) {
			return xaMacHasMatchLoop(rem)
		} else {
			return xaMacHasMatchLoop(xaFfiPushAny(nth(4, xaParseLambdaHdr(args)), rem))
		}
	} else if alEqual(hn, "case") {
		if (pairp(args) == nil) {
			return xaMacHasMatchLoop(rem)
		} else {
			return xaMacHasMatchLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)))
		}
	} else if alEqual(hn, "cond") {
		return xaMacHasMatchLoop(xaLeafCondPush(args, rem))
	} else if alEqual(hn, "__xa_setq") {
		if (pairp(args) && pairp(alTail(args))) {
			return xaMacHasMatchLoop(alCons(nth(1, args), rem))
		} else {
			return xaMacHasMatchLoop(rem)
		}
	} else {
		return xaMacHasMatchLoop(xaFfiPushAny(args, rem))
	}
}

// Fast-path scan detecting whether an AST contains sugar forms (`match`, `bind`, `->>`, quasiquote, typed `let`, etc.).
func xaMacHasMatchLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (pairp(expr) == nil) {
			return xaMacHasMatchLoop(rem)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaMacHasMatchLoop(xaFfiPushAny(expr, rem))
			} else if alTruthy(xaStrIn(alStr(hd), "if-some", "when-some", "if-match", "when-match")) {
				return true
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("match"), alSym("bind"), alSym("recv-match"), alSym("par-let"), alSym("future"), alSym("->>"), alSym("quasiquote"), alSym("unquote"), alSym("unquote-splicing"):
					return true
				case alSym("quote"):
					return xaMacHasMatchLoop(rem)
				case alSym("map"):
					if alTruthy(xaMacEvenLenP(args)) {
						return true
					} else {
						return xaMacHasMatchLoop(xaFfiPushAny(args, rem))
					}
				case alSym("let"), alSym("let*"):
					if (pairp(args) == nil) {
						return xaMacHasMatchLoop(rem)
					} else if alTruthy(xaMacBndsTypedP(alHead(args))) {
						return true
					} else {
						return xaMacHasMatchLoop(xaFfiPushAny(alTail(args), xaPushMcRhssSafe(alHead(args), rem)))
					}
				case alSym("mv-let"):
					if (pairp(args) == nil) {
						return xaMacHasMatchLoop(rem)
					} else {
						return xaMacHasMatchLoop(xaFfiPushAny(alTail(args), rem))
					}
				case alSym("lambda"):
					if (pairp(args) == nil) {
						return xaMacHasMatchLoop(rem)
					} else {
						return xaMacHasMatchLoop(xaFfiPushAny(nth(4, xaParseLambdaHdr(args)), rem))
					}
				case alSym("case"):
					if (pairp(args) == nil) {
						return xaMacHasMatchLoop(rem)
					} else {
						return xaMacHasMatchLoop(alCons(alHead(args), xaRefScanPushCase(alTail(args), rem)))
					}
				case alSym("cond"):
					return xaMacHasMatchLoop(xaLeafCondPush(args, rem))
				default:
					raw := alStr(hd)
					n := alLen(raw)
					if ((n < 3) || (n > 16)) {
						return xaMacHasMatchLoop(xaFfiPushAny(args, rem))
					} else {
						__xar_case_k_2 := alAt(raw, 0)
						switch __xar_case_k_2 {
						case 95, 66, 67, 70, 76, 77, 80, 81, 82, 85:
							return xaMacHasMatchStr(stringDowncase(raw), args, rem)
						case 98, 99, 102, 108, 109, 112, 113, 114, 117:
							if alTruthy(xaStrHasUpperP(raw, 1, n)) {
								return xaMacHasMatchStr(stringDowncase(raw), args, rem)
							} else {
								return xaMacHasMatchLoop(xaFfiPushAny(args, rem))
							}
						default:
							return xaMacHasMatchLoop(xaFfiPushAny(args, rem))
						}
					}
				}
			}
		}
	}
}

// Checks whether a `defun` signature tail begins with `-> <ret-type>` followed by body forms.
func xaDefunHasRetP(rest any) any {
	return (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest))))
}

// Parses a `lambda` argument tail `(params [-> RetType] body...)` into `(rawps pnames hasret rawret body)`.
func xaParseLambdaHdr(args any) any {
	if (pairp(args) == nil) {
		return []any{nil, nil, nil, nil, nil}
	} else {
		rawps := alHead(args)
		pnames := xaPureParamNames(rawps, nil)
		rest := alTail(args)
		hasret := xaDefunHasRetP(rest)
		rawret := func() any { if alTruthy(hasret) { return nth(1, rest) }; return nil }()
		body := func() any { if alTruthy(hasret) { return alTail(alTail(rest)) }; return rest }()
		return []any{rawps, pnames, hasret, rawret, body}
	}
}

// Tests whether a datum is a `!`-prefixed annotation symbol (capability or uniqueness).
func xaSymBangP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return ((alLen(s) > 0) && alEqual(alAt(s, 0), 33))
			}()
		},
	)
}

// Separates an optional `!cap` or `(!c1 !c2)` capability annotation from a `defun` body.
func xaDefunSplitCap(rest any) any {
	if (pairp(rest) && pairp(alTail(rest))) {
		c0 := alHead(rest)
		if alTruthy(xaSymBangP(c0)) {
			return []any{true, c0, alTail(rest)}
		} else if (pairp(c0) && alTruthy(xaSymBangP(alHead(c0)))) {
			return []any{true, c0, alTail(rest)}
		} else {
			return []any{nil, nil, rest}
		}
	} else {
		return []any{nil, nil, rest}
	}
}

// Parses a `defun` tail after its parameter list into `(has-ret raw-ret has-cap raw-cap body)`.
func xaSplitDefunSig(rest any) any {
	hasret := xaDefunHasRetP(rest)
	rawret := func() any { if alTruthy(hasret) { return nth(1, rest) }; return nil }()
	afterret := func() any { if alTruthy(hasret) { return alTail(alTail(rest)) }; return rest }()
	cr := xaDefunSplitCap(afterret)
	return []any{hasret, rawret, alHead(cr), nth(1, cr), nth(2, cr)}
}

// Names a refinement predicate head (`(= result 1)`, `(and ...)`): the vocabulary that tells a refinement
// apart from a nested type argument in a 2-element return spec.
func xaRetPredHeadSymP(hd any) any {
	return alAnd(
		symbolp(hd),
		func() any {
			return alAnd(
				(!(hd == nil)),
				func() any {
					return xaStrIn(
						stringDowncase(alStr(hd)),
						"=",
						"<",
						">",
						"<=",
						">=",
						"fx=",
						"fx<",
						"fx>",
						"fx<=",
						"fx>=",
						"f64=",
						"f64<",
						"f64>",
						"and",
						"or",
						"not",
						"eq",
						"equal",
						"null",
						"pairp",
						"vecp",
						"pvecp",
						"mapp",
						"numberp",
						"stringp",
						"symbolp",
						"futurep",
					)
				},
			)
		},
	)
}

// Tests whether `hd` names a declared parameterized user type (a generic struct, ADT, or type alias) in the
// caller's declaration context `ctx`: `(tbl stbl isstypes)` for the scanner's type table, `(env env)` for
// module and template rewriting, `(ta sdmap tamap)` for the alias pass, or `nil` (no user types known).
// The reader folds symbol case, so only the declarations can tell `(Box i64)` from a predicate call.
func xaRetUserTypeHeadP(hd any, ctx any) any {
	if ((ctx == nil) || (hd == nil) || (symbolp(hd) == nil)) {
		return nil
	} else {
		nm := stringDowncase(alStr(hd))
		k := alHead(ctx)
		if alEq(k, alSym("tbl")) {
			td := xaLookupTdeclInfo(nm, nth(1, ctx), nth(2, ctx))
			return ((!(td == nil)) && numberp(nth(1, td)) && (nth(1, td) > 0))
		} else if alEq(k, alSym("env")) {
			ar := xaModTypeArity(hd, nth(1, ctx))
			return (numberp(ar) && (ar > 0))
		} else if alEq(k, alSym("ta")) {
			sh := xaAvlGet(nm, nth(1, ctx))
			ah := xaAvlGet(nm, nth(2, ctx))
			return (((!(sh == nil)) && numberp(alTail(sh)) && (alTail(sh) > 0)) ||
				((!(ah == nil)) && pairp(alTail(ah)) && numberp(nth(0, alTail(ah))) && (nth(0, alTail(ah)) > 0)))
		} else {
			return nil
		}
	}
}

// Recognizes the shape of a closed union form `(or T1 T2 ...)`: a proper list with at least two arguments.
func xaRetOrUnionShapeP(p0 any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(
				symbolp(alHead(p0)),
				func() any {
					return alAnd(
						(!(alHead(p0) == nil)),
						func() any {
							return alAnd(
								alEqual(stringDowncase(alStr(alHead(p0))), "or"),
								func() any {
									return alAnd(xaAsmProperListP(p0), func() any { return (xaListLen(alTail(p0)) >= 2) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Explicit-stack check that every pending `(or ...)` argument reads as a type rather than as a predicate call: a bare
// symbol (`i64`), a quoted symbol literal (`'get`), the nullable `nil` member, a builtin container application, an
// application of a user type declared in `ctx` (see `xa-ret-user-type-head-p`), or a nested closed union, whose own
// arguments are pushed in turn.
func xaRetOrTypeArgsLoop(stk any, ctx any) any {
	if (stk == nil) {
		return true
	} else {
		a := alHead(stk)
		rem := alTail(stk)
		if ((a == nil) || symbolp(a)) {
			return xaRetOrTypeArgsLoop(rem, ctx)
		} else if (pairp(a) == nil) {
			return nil
		} else if (symbolp(alHead(a)) == nil) {
			return nil
		} else if alTruthy(xaRetOrUnionShapeP(a)) {
			return xaRetOrTypeArgsLoop(xaFfiPushAny(alTail(a), rem), ctx)
		} else if alTruthy(xaSymTypeQuoteP(a)) {
			return xaRetOrTypeArgsLoop(rem, ctx)
		} else if alTruthy(xaRetPredHeadSymP(alHead(a))) {
			return nil
		} else if (alTruthy(xaRetUserTypeHeadP(alHead(a), ctx)) ||
			alTruthy(xaStrIn(
				stringDowncase(alStr(alHead(a))),
				"list",
				"vec",
				"pvec",
				"!vec",
				"map",
				"!map",
				"pair",
				"tuple",
				"fn",
				"?",
				"pid",
				"future",
				"slice",
				"i64-vec",
				"f64-vec",
				"f32-vec",
				"i32-vec",
				"u8-vec",
				"!i64-vec",
				"!f64-vec",
				"!f32-vec",
				"!i32-vec",
				"!u8-vec",
				"record",
				"!record",
			))) {
			return xaRetOrTypeArgsLoop(rem, ctx)
		} else {
			return nil
		}
	}
}

// Recognizes a closed union TYPE argument `(or T1 T2 ...)` (nested unions and `nil` members included), so the `or`
// refinement head never swallows the element type of `-> (<container> (or ...))`.
func xaRetOrTypeUnionP(p0 any, ctx any) any {
	return alAnd(xaRetOrUnionShapeP(p0), func() any { return xaRetOrTypeArgsLoop(alTail(p0), ctx) })
}

// Tests whether a 2-element return spec's second item starts with a known refinement predicate head,
// distinguishing `(list (= x 999))` refinements from nested type arguments like `(list (or i64 str))` and
// `(list (or (Box i64) str))` (whose user type `ctx` declares; see `xa-ret-user-type-head-p`).
func xaRetPredHeadCtxP(p0 any, ctx any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(xaRetPredHeadSymP(alHead(p0)), func() any { return (xaRetOrTypeUnionP(p0, ctx) == nil) })
		},
	)
}

// Context-free `xa-ret-pred-head-ctx-p`, for callers that know no user type declarations.
func xaRetPredHeadP(p0 any) any {
	return xaRetPredHeadCtxP(p0, nil)
}

// Splits a return refinement `(T (pred result ...))` under optional local `tpset` while leaving generic return types intact.
// A quoted datum is a singleton type, never a predicate: split, `(Port 'foo)` dropped `Port`'s refinement for an
// always-true `'foo`, and `(i64 'foo)` compiled while every `lambda` return of that shape was rejected.
func xaSplitRetRefinementTp(rawret any, stbl any, isstypes any, tpset any) any {
	if (pairp(rawret) &&
		alTruthy(xaAsmProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil)) {
		t0 := alHead(rawret)
		p0 := nth(1, rawret)
		resIsTp := ((!(tpset == nil)) && (!(xaSbHasP("result", tpset) == nil)))
		mentRes := alAnd((resIsTp == nil), func() any { return xaRetMentionsResultP(p0) })
		if ((pairp(p0) == nil) || alTruthy(xaSymTypeQuoteP(p0))) {
			return alCons(rawret, nil)
		} else if symbolp(t0) {
			ts := stringDowncase(alStr(t0))
			if (alTruthy(xaXifLenvecRetP(rawret)) ||
				alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple") ||
				alEqual(ts, "record") ||
				alEqual(ts, "!record")) {
				return alCons(rawret, nil)
			} else {
				td := xaLookupTdeclInfo(ts, stbl, isstypes)
				if ((!(td == nil)) && (nth(1, td) > 0)) {
					if (alEqual(nth(1, td), 1) &&
						(mentRes == nil) &&
						alTruthy(xaIsTypeExprLoop([]any{alCons(p0, true)}, stbl, isstypes, tpset, true, true))) {
						return alCons(rawret, nil)
					} else if alTruthy(mentRes) {
						return alCons(t0, p0)
					} else {
						return alCons(rawret, nil)
					}
				} else if (alEqual(ts, "list") ||
					alEqual(ts, "vec") ||
					alEqual(ts, "pvec") ||
					alEqual(ts, "!vec") ||
					alEqual(ts, "future") ||
					alEqual(ts, "pid")) {
					if (alTruthy(mentRes) || alTruthy(xaRetPredHeadCtxP(p0, []any{alSym("tbl"), stbl, isstypes}))) {
						return alCons(t0, p0)
					} else {
						return alCons(rawret, nil)
					}
				} else {
					return alCons(t0, p0)
				}
			}
		} else {
			return alCons(t0, p0)
		}
	} else {
		return alCons(rawret, nil)
	}
}

// Splits a return refinement `(T (pred result ...))` while leaving generic return types like `(list T)` intact.
func xaSplitRetRefinementIn(rawret any, stbl any, isstypes any) any {
	return xaSplitRetRefinementTp(rawret, stbl, isstypes, nil)
}

// Whitelist of valid capability annotation names (`io`, `fs-ro`, `fs-rw`, `fs`, `net`, `exec`, `actors`,
// `jit`, `try`, `dyn`, `ffi`).
func xaCapNameValidP(low any) any {
	return (alEqual(low, "io") ||
		alEqual(low, "fs-ro") ||
		alEqual(low, "fs-rw") ||
		alEqual(low, "fs") ||
		alEqual(low, "net") ||
		alEqual(low, "exec") ||
		alEqual(low, "actors") ||
		alEqual(low, "jit") ||
		alEqual(low, "try") ||
		alEqual(low, "dyn") ||
		alEqual(low, "ffi"))
}

// Formats a list of capability symbols into `(!c1 !c2)` syntax for diagnostics and metadata.
func xaFmtCapListLoop(xs any, acc any) any {
	if (xs == nil) {
		return alCat(acc, ")")
	} else {
		sep := func() any { if alEqual(alLen(acc), 1) { return "" }; return " " }()
		return xaFmtCapListLoop(alTail(xs), alCat(acc, alCat(sep, alStr(alHead(xs)))))
	}
}

// Validates one `!cap` or declared `!e` effect variable annotation against `effset`, returning `('cap . low)` or `('evar . low)`.
func xaParseOneCapIn(sym any, effset any) any {
	if (symbolp(sym) == nil) {
		panic(alCat("Unknown capability annotation: ", alStr(sym)))
	} else {
		raw := alStr(sym)
		if ((alLen(raw) < 2) || (!(alEqual(alAt(raw, 0), 33)))) {
			panic(alCat("Unknown capability annotation: ", raw))
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			if alEqual(low, "pure") {
				panic("Capability error: functions are pure by default; !pure is removed")
			} else if alTruthy(xaCapNameValidP(low)) {
				return alCons(alSym("cap"), low)
			} else if ((!(effset == nil)) && alTruthy(xaSbHasP(low, effset))) {
				return alCons(alSym("evar"), low)
			} else {
				panic(alCat("Unknown capability annotation: ", raw))
			}
		}
	}
}

// Validates a list of `!cap`/`!e` capability annotations against `effset`, partitioning them into `(caps evars)`.
func xaParseCapListIn(xs any, effset any, caps any, evs any) any {
	if (xs == nil) {
		return []any{reverse(caps), reverse(evs)}
	} else if (pairp(xs) == nil) {
		panic("Unknown capability annotation: invalid capability list")
	} else {
		pr := xaParseOneCapIn(alHead(xs), effset)
		if alEq(alHead(pr), alSym("evar")) {
			return xaParseCapListIn(alTail(xs), effset, caps, alCons(alTail(pr), evs))
		} else {
			return xaParseCapListIn(alTail(xs), effset, alCons(alTail(pr), caps), evs)
		}
	}
}

// Parses a `defun` capability annotation allowing declared effect variables in `effset`, returning `(list (cons caps rawstr) evars)`.
func xaParseFnCapSpecIn(c0 any, effset any) any {
	if symbolp(c0) {
		pr := xaParseOneCapIn(c0, effset)
		if alEq(alHead(pr), alSym("evar")) {
			return []any{alCons(nil, alStr(c0)), []any{alTail(pr)}}
		} else {
			return []any{alCons([]any{alTail(pr)}, alStr(c0)), nil}
		}
	} else if pairp(c0) {
		res := xaParseCapListIn(c0, effset, nil, nil)
		caps := nth(0, res)
		evs := nth(1, res)
		if ((caps == nil) && (evs == nil)) {
			panic("Unknown capability annotation: empty capability list")
		} else {
			return []any{alCons(caps, xaFmtCapListLoop(c0, "(")), evs}
		}
	} else {
		panic("Unknown capability annotation: invalid capability spec")
	}
}

// Peels leading `requires`, `ensures`, and `decreases` contract clauses off a function body.
func xaSplitDefunContracts(body any, reqs any, enss any, decs any) any {
	if (pairp(body) && pairp(alTail(body))) {
		form := alHead(body)
		if (pairp(form) && symbolp(alHead(form))) {
			hn := stringDowncase(alStr(alHead(form)))
			if alEqual(hn, "requires") {
				return xaSplitDefunContracts(alTail(body), xaAppendFast(reqs, alTail(form)), enss, decs)
			} else if alEqual(hn, "ensures") {
				return xaSplitDefunContracts(alTail(body), reqs, xaAppendFast(enss, alTail(form)), decs)
			} else if alEqual(hn, "decreases") {
				return xaSplitDefunContracts(alTail(body), reqs, enss, xaAppendFast(decs, alTail(form)))
			} else {
				return []any{reqs, enss, decs, body}
			}
		} else {
			return []any{reqs, enss, decs, body}
		}
	} else {
		return []any{reqs, enss, decs, body}
	}
}

// Wraps a return expression in runtime `ensures` checks triggering `__xa_contract_fail` on failure.
func xaWrapEnsuresLoop(revs any, fname any, acc any) any {
	if (revs == nil) {
		return acc
	} else {
		msg := alCat("Contract violation: ensures in ", fname)
		nacc := []any{alSym("if"), alHead(revs), acc, []any{alSym("__xa_contract_fail"), msg}}
		return xaWrapEnsuresLoop(alTail(revs), fname, nacc)
	}
}

// Wraps a function body in runtime `requires` precondition checks triggering `__xa_contract_fail`.
func xaWrapRequiresLoop(revs any, fname any, acc any) any {
	if (revs == nil) {
		return acc
	} else {
		msg := alCat("Contract violation: requires in ", fname)
		nacc := []any{alSym("if"), alHead(revs), acc, []any{alSym("__xa_contract_fail"), msg}}
		return xaWrapRequiresLoop(alTail(revs), fname, nacc)
	}
}

// Wraps a function body in runtime non-negativity checks for `decreases` termination measures.
func xaWrapDecreasesLoop(revs any, fname any, acc any) any {
	if (revs == nil) {
		return acc
	} else {
		msg := alCat("Contract violation: decreases < 0 in ", fname)
		nacc := []any{
			alSym("if"),
			[]any{alSym("__xa_contract_nonnegative"), alHead(revs), 0},
			acc,
			[]any{alSym("__xa_contract_fail"), msg},
		}
		return xaWrapDecreasesLoop(alTail(revs), fname, nacc)
	}
}

// Generates `(result __xa_cr1 ... __xa_cr<N-1>)` binder names for multi-value `ensures` contract checks.
func xaContractResultNames(n any, idx any, acc any) any {
	if (idx >= n) {
		return reverse(acc)
	} else {
		return xaContractResultNames(
			n,
			alWrap((idx + 1)),
			alCons(func() any { if (idx == 0) { return alSym("result") }; return alSym(alCat("__xa_cr", alStr(idx))) }(), acc),
		)
	}
}

// Emits a persistent vector update through the builtin closure, never the FBIP updater.
// The predicate and nonempty guard make the same-element update total on valid input.
// A `strbuf` has no `-ref`/`-set` pair and stays appendable when empty, so it is always cloned into a fresh builder
// from a `strbuf-to-str` snapshot taken through the builtin closure (never the consuming FBIP `strbuf-to-str`).
func xaCcCopyVec(v any, base any) any {
	if alEqual(base, "strbuf") {
		return []any{
			alSym("if"),
			[]any{alSym("__xa_b_strbufp"), v},
			[]any{
				alSym("__xa_b_strbuf-push-str!"),
				[]any{alSym("__xa_b_strbuf-new"), 0},
				[]any{alSym("__xa_b_funcall"), alSym("__xa_b_strbuf-to-str"), v},
			},
			v,
		}
	} else {
		pred := alSym(alCat("__xa_b_", alCat(base, "p")))
		lenop := alSym(alCat("__xa_b_", alCat(base, "-len")))
		refop := alSym(alCat("__xa_b_", alCat(base, "-ref")))
		setop := alSym(alCat("__xa_b_", alCat(base, "-set")))
		idx := func() any { if alEqual(base, "vec") { return []any{alSym("if"), []any{alSym("__xa_b_fx>"), []any{lenop, v}, 1}, 1, 0} }; return 0 }()
		return []any{
			alSym("if"),
			[]any{alSym("and"), []any{pred, v}, []any{alSym("__xa_b_fx>"), []any{lenop, v}, 0}},
			[]any{alSym("__xa_b_funcall"), setop, v, idx, []any{refop, v, idx}},
			v,
		}
	}
}

// Copy the body input, leaving the original handle in scope for `ensures`. Persistent insertion and
// deletion of a fresh identity key give the body a new HAMT header; its older shared nodes are not FBIP-owned.
func xaCcCopyMap(v any) any {
	key := alSym("__xa_cc_key")
	return []any{
		alSym("if"),
		[]any{alSym("__xa_b_mapp"), v},
		[]any{
			alSym("let"),
			[]any{[]any{key, []any{alSym("lambda"), nil, nil}}},
			[]any{
				alSym("__xa_b_map-del"),
				[]any{alSym("__xa_b_funcall"), alSym("__xa_b_map-put"), v, key, nil},
				key,
			},
		},
		v,
	}
}

// Recognizes a contract snapshot wrapper tag `(cc-copy <param-sym>)` carrying the original parameter symbol.
func xaCcCopyTagP(tag any) any {
	return (pairp(tag) &&
		alEq(alHead(tag), alSym("cc-copy")) &&
		pairp(alTail(tag)) &&
		symbolp(nth(1, tag)))
}

// Recognizes a contract wrapper's shared read `(__xa_uniq nil <param> cc-borrow)` of a `!T` parameter
// (xa-cc-copy-bind, xa-cc-shared-binds). A `!T` cast of it is a non-copying rebind of the very object an `ensures`
// reads after the body, so neither the type-annotation strip nor AIR lowering lets that rebind update it in place.
func xaCcBorrowReadP(e any) any {
	return (pairp(e) &&
		alEq(alHead(e), alSym("__xa_uniq")) &&
		pairp(alTail(e)) &&
		(nth(1, e) == nil) &&
		pairp(alTail(alTail(e))) &&
		symbolp(nth(2, e)) &&
		pairp(alTail(alTail(alTail(e)))) &&
		alEq(nth(3, e), alSym("cc-borrow")) &&
		(alTail(alTail(alTail(alTail(e)))) == nil))
}

// Unions two parameter-provenance string lists without duplicates.
func xaCcPsetUnion(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else if alTruthy(xaAirDualStrMemP(alHead(a), b)) {
		return xaCcPsetUnion(alTail(a), b)
	} else {
		return xaCcPsetUnion(alTail(a), alCons(alHead(a), b))
	}
}

// Initializes provenance env mapping each `!T` parameter name to `(name)` and non-unique params to `nil`.
func xaCcMutInitEnv(params any, pu any, env any) any {
	if (params == nil) {
		return env
	} else {
		nm := alStr(alHead(params))
		u := func() any { if pairp(pu) { return alHead(pu) }; return nil }()
		rpu := func() any { if pairp(pu) { return alTail(pu) }; return nil }()
		return xaCcMutInitEnv(
			alTail(params),
			rpu,
			xaAvlPut(nm, func() any { if alTruthy(u) { return []any{nm} }; return nil }(), env),
		)
	}
}

// Shadows a list of local binder symbols in provenance `env` by mapping each to `nil`.
func xaCcMutShadowSyms(syms any, env any) any {
	if (syms == nil) {
		return env
	} else {
		return xaCcMutShadowSyms(alTail(syms), xaAvlPut(alStr(alHead(syms)), nil, env))
	}
}

// Marks parameter provenances for every argument passed to a callee's `!T` parameter slot.
func xaCcMutMarkCall(pvals any, pu any, mut any) any {
	if ((pvals == nil) || (pu == nil)) {
		return mut
	} else {
		mut1 := func() any { if stringp(alHead(pu)) { return xaStrListToAvl(alHead(pvals), mut) }; return mut }()
		return xaCcMutMarkCall(alTail(pvals), alTail(pu), mut1)
	}
}

// Evaluates a sequence of forms in the contract mutation-provenance scan, forwarding only the final provenance.
func xaCcMutSeq(forms any, env any, mut any, kstk any, state any) any {
	if (forms == nil) {
		return xaCcMutCont(nil, mut, kstk, state)
	} else if (alTail(forms) == nil) {
		return xaCcMutEval(alHead(forms), env, mut, kstk, state)
	} else {
		return xaCcMutEval(
			alHead(forms),
			env,
			mut,
			alCons([]any{alSym("seq"), alTail(forms), env}, kstk),
			state,
		)
	}
}

// Starts parallel `let` provenance evaluation, binding all evaluated RHS provenances before scanning `body`.
func xaCcMutEvalLet(bnds any, body any, oenv any, cenv any, mut any, kstk any, state any) any {
	if (bnds == nil) {
		return xaCcMutSeq(body, cenv, mut, kstk, state)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil)) {
			return xaCcMutEvalLet(alTail(bnds), body, oenv, cenv, mut, kstk, state)
		} else {
			return xaCcMutEval(
				nth(1, b0),
				oenv,
				mut,
				alCons([]any{alSym("let-bnd"), alStr(xaMacBndVar(b0)), alTail(bnds), body, oenv, cenv}, kstk),
				state,
			)
		}
	}
}

// Starts sequential `let*` provenance evaluation, extending `cenv` after each binding RHS.
func xaCcMutEvalLetstar(bnds any, body any, cenv any, mut any, kstk any, state any) any {
	if (bnds == nil) {
		return xaCcMutSeq(body, cenv, mut, kstk, state)
	} else {
		b0 := alHead(bnds)
		if ((pairp(b0) == nil) || (pairp(alTail(b0)) == nil)) {
			return xaCcMutEvalLetstar(alTail(bnds), body, cenv, mut, kstk, state)
		} else {
			return xaCcMutEval(
				nth(1, b0),
				cenv,
				mut,
				alCons([]any{alSym("letstar-bnd"), alStr(xaMacBndVar(b0)), alTail(bnds), body, cenv}, kstk),
				state,
			)
		}
	}
}

// Evaluates `cond` clauses in the mutation-provenance scan, unioning all arm provenances.
func xaCcMutEvalCond(cls any, env any, acc any, mut any, kstk any, state any) any {
	if (cls == nil) {
		return xaCcMutCont(acc, mut, kstk, state)
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaCcMutEvalCond(alTail(cls), env, acc, mut, kstk, state)
		} else {
			return xaCcMutEval(
				alHead(cl),
				env,
				mut,
				alCons([]any{alSym("cond-tst"), cl, alTail(cls), env, acc}, kstk),
				state,
			)
		}
	}
}

// Evaluates `case` clauses in the mutation-provenance scan, unioning all arm provenances.
func xaCcMutEvalCase(cls any, env any, acc any, mut any, kstk any, state any) any {
	if (cls == nil) {
		return xaCcMutCont(acc, mut, kstk, state)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return xaCcMutEvalCase(alTail(cls), env, acc, mut, kstk, state)
		} else {
			return xaCcMutSeq(
				alTail(cl),
				env,
				mut,
				alCons([]any{alSym("case-cl"), alTail(cls), env, acc}, kstk),
				state,
			)
		}
	}
}

// Evaluates `or` operands left-to-right in the mutation-provenance scan, unioning their provenances.
func xaCcMutEvalOr(args any, env any, acc any, mut any, kstk any, state any) any {
	if (args == nil) {
		return xaCcMutCont(acc, mut, kstk, state)
	} else {
		return xaCcMutEval(
			alHead(args),
			env,
			mut,
			alCons([]any{alSym("or-arg"), alTail(args), env, acc}, kstk),
			state,
		)
	}
}

// Applies callee `!T` parameter and FBIP updater mutation effects once all call arguments are evaluated. The updated
// container of an in-place SIMD/beam builtin (xa-uq-ro-upd-idx) counts as mutated like a `put`/`*-set` target.
func xaCcMutFinishCall(hn any, pvals any, env any, mut any, kstk any, state any) any {
	isBi := xaBiAliasP(hn)
	bhn := func() any { if alTruthy(isBi) { return xaBiName(hn) }; return hn }()
	funs := nth(0, state)
	if ((isBi == nil) && (!(xaSbHasP(hn, env) == nil))) {
		return xaCcMutCont(nil, mut, kstk, state)
	} else {
		frec := func() any {
			if alTruthy(isBi) {
				return nil
			} else {
				fh0 := xaSbGetVal(hn, funs)
				if (fh0 == nil) {
					return xaSbGetVal(stringDowncase(hn), funs)
				} else {
					return fh0
				}
			}
		}()
		if (!(frec == nil)) {
			utbl := nth(1, state)
			uhit := xaUqUtblGet(hn, utbl)
			pu := func() any { if ((uhit == nil) || (alTail(uhit) == nil)) { return nil }; return alHead(alTail(uhit)) }()
			mut1 := xaCcMutMarkCall(pvals, pu, mut)
			return xaCcMutCont(nil, mut1, kstk, state)
		} else {
			argc := xaListLen(pvals)
			tidx0 := xaUqUpdTargetIdx(bhn, argc)
			tidx := func() any { if (tidx0 >= 0) { return tidx0 }; return xaUqRoUpdIdx(bhn, argc) }()
			if (tidx >= 0) {
				tp := nth(tidx, pvals)
				return xaCcMutCont(tp, xaStrListToAvl(tp, mut), kstk, state)
			} else if (alEqual(bhn, "send") && alEqual(xaListLen(pvals), 2)) {
				return xaCcMutCont(nil, xaStrListToAvl(nth(1, pvals), mut), kstk, state)
			} else {
				return xaCcMutCont(nil, mut, kstk, state)
			}
		}
	}
}

// Explicit-stack provenance evaluator tracking which `!T` parameters reach an FBIP updater or `!T` callee slot.
func xaCcMutEval(expr any, env any, mut any, kstk any, state any) any {
	if ((expr == nil) || numberp(expr) || stringp(expr) || alEq(expr, true)) {
		return xaCcMutCont(nil, mut, kstk, state)
	} else if symbolp(expr) {
		return xaCcMutCont(xaSbGetVal(alStr(expr), env), mut, kstk, state)
	} else if (pairp(expr) == nil) {
		return xaCcMutCont(nil, mut, kstk, state)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaCcMutSeq(expr, env, mut, alCons([]any{alSym("discard-nil")}, kstk), state)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, "function")) {
				return xaCcMutCont(nil, mut, kstk, state)
			} else if alEqual(hn, "__xa_uniq") {
				if pairp(alTail(args)) {
					return xaCcMutEval(nth(1, args), env, mut, kstk, state)
				} else {
					return xaCcMutCont(nil, mut, kstk, state)
				}
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena") || alEqual(hn, "and")) {
				return xaCcMutSeq(args, env, mut, kstk, state)
			} else if alEqual(hn, "or") {
				return xaCcMutEvalOr(args, env, nil, mut, kstk, state)
			} else if alEqual(hn, "let") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaCcMutCont(nil, mut, kstk, state)
				} else {
					return xaCcMutEvalLet(alHead(args), alTail(args), env, env, mut, kstk, state)
				}
			} else if alEqual(hn, "let*") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaCcMutCont(nil, mut, kstk, state)
				} else {
					return xaCcMutEvalLetstar(alHead(args), alTail(args), env, mut, kstk, state)
				}
			} else if alEqual(hn, "mv-let") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil) || (pairp(alTail(alTail(args))) == nil)) {
					return xaCcMutCont(nil, mut, kstk, state)
				} else {
					return xaCcMutEval(
						nth(1, args),
						env,
						mut,
						alCons([]any{alSym("mvlet"), alHead(args), alTail(alTail(args)), env}, kstk),
						state,
					)
				}
			} else if alEqual(hn, "lambda") {
				if (pairp(args) == nil) {
					return xaCcMutCont(nil, mut, kstk, state)
				} else {
					lh := xaParseLambdaHdr(args)
					lenv := xaCcMutShadowSyms(nth(1, lh), env)
					return xaCcMutSeq(nth(4, lh), lenv, mut, alCons([]any{alSym("discard-nil")}, kstk), state)
				}
			} else if alEqual(hn, "__xa_while") {
				return xaCcMutSeq(args, env, mut, alCons([]any{alSym("discard-nil")}, kstk), state)
			} else if alEqual(hn, "__xa_setq") {
				if pairp(alTail(args)) {
					return xaCcMutEval(nth(1, args), env, mut, kstk, state)
				} else {
					return xaCcMutCont(nil, mut, kstk, state)
				}
			} else if alEqual(hn, "if") {
				argc := xaListLen(args)
				if ((argc < 2) || (argc > 3)) {
					return xaCcMutSeq(args, env, mut, alCons([]any{alSym("discard-nil")}, kstk), state)
				} else {
					return xaCcMutEval(
						alHead(args),
						env,
						mut,
						alCons([]any{
							alSym("if-thn"),
							nth(1, args),
							func() any { if alEqual(argc, 3) { return nth(2, args) }; return nil }(),
							alEqual(argc, 3),
							env,
						}, kstk),
						state,
					)
				}
			} else if alEqual(hn, "cond") {
				return xaCcMutEvalCond(args, env, nil, mut, kstk, state)
			} else if alEqual(hn, "case") {
				if (pairp(args) == nil) {
					return xaCcMutCont(nil, mut, kstk, state)
				} else {
					return xaCcMutEval(
						alHead(args),
						env,
						mut,
						alCons([]any{alSym("case-key"), alTail(args), env}, kstk),
						state,
					)
				}
			} else if (alEqual(hn, "catch-return") ||
				alEqual(hn, "return-val") ||
				alEqual(hn, "values") ||
				alEqual(hn, "__xa_par_run") ||
				alEqual(hn, "__xa_future") ||
				alEqual(hn, "__xa_par_vec") ||
				alEqual(hn, "__xa_par_ref")) {
				return xaCcMutSeq(args, env, mut, alCons([]any{alSym("discard-nil")}, kstk), state)
			} else if (args == nil) {
				return xaCcMutFinishCall(hn, nil, env, mut, kstk, state)
			} else {
				return xaCcMutEval(
					alHead(args),
					env,
					mut,
					alCons([]any{alSym("call-arg"), hn, nil, alTail(args), env}, kstk),
					state,
				)
			}
		}
	}
}

// Continuation machine for `xa-cc-mut-eval`, returning `(provenance . mutated-param-set)` when `kstk` empties.
func xaCcMutCont(pval any, mut any, kstk any, state any) any {
	if (kstk == nil) {
		return alCons(pval, mut)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEq(kind, alSym("seq")) {
			return xaCcMutSeq(nth(1, fr), nth(2, fr), mut, rem, state)
		} else if alEq(kind, alSym("discard-nil")) {
			return xaCcMutCont(nil, mut, rem, state)
		} else if alEq(kind, alSym("let-bnd")) {
			nenv := xaAvlPut(nth(1, fr), pval, nth(5, fr))
			return xaCcMutEvalLet(nth(2, fr), nth(3, fr), nth(4, fr), nenv, mut, rem, state)
		} else if alEq(kind, alSym("letstar-bnd")) {
			nenv := xaAvlPut(nth(1, fr), pval, nth(4, fr))
			return xaCcMutEvalLetstar(nth(2, fr), nth(3, fr), nenv, mut, rem, state)
		} else if alEq(kind, alSym("mvlet")) {
			nenv := xaCcMutShadowSyms(nth(1, fr), nth(3, fr))
			return xaCcMutSeq(nth(2, fr), nenv, mut, rem, state)
		} else if alEq(kind, alSym("if-thn")) {
			return xaCcMutEval(
				nth(1, fr),
				nth(4, fr),
				mut,
				alCons([]any{alSym("if-els"), nth(2, fr), nth(3, fr), nth(4, fr)}, rem),
				state,
			)
		} else if alEq(kind, alSym("if-els")) {
			if alTruthy(nth(2, fr)) {
				return xaCcMutEval(nth(1, fr), nth(3, fr), mut, alCons([]any{alSym("if-done"), pval}, rem), state)
			} else {
				return xaCcMutCont(pval, mut, rem, state)
			}
		} else if alEq(kind, alSym("if-done")) {
			return xaCcMutCont(xaCcPsetUnion(nth(1, fr), pval), mut, rem, state)
		} else if alEq(kind, alSym("cond-tst")) {
			cl := nth(1, fr)
			if pairp(alTail(cl)) {
				return xaCcMutSeq(
					alTail(cl),
					nth(3, fr),
					mut,
					alCons([]any{alSym("cond-arm"), nth(2, fr), nth(3, fr), nth(4, fr)}, rem),
					state,
				)
			} else {
				return xaCcMutEvalCond(nth(2, fr), nth(3, fr), xaCcPsetUnion(nth(4, fr), pval), mut, rem, state)
			}
		} else if alEq(kind, alSym("cond-arm")) {
			return xaCcMutEvalCond(nth(1, fr), nth(2, fr), xaCcPsetUnion(nth(3, fr), pval), mut, rem, state)
		} else if alEq(kind, alSym("case-key")) {
			return xaCcMutEvalCase(nth(1, fr), nth(2, fr), nil, mut, rem, state)
		} else if alEq(kind, alSym("case-cl")) {
			return xaCcMutEvalCase(nth(1, fr), nth(2, fr), xaCcPsetUnion(nth(3, fr), pval), mut, rem, state)
		} else if alEq(kind, alSym("or-arg")) {
			return xaCcMutEvalOr(nth(1, fr), nth(2, fr), xaCcPsetUnion(nth(3, fr), pval), mut, rem, state)
		} else {
			ndone := alCons(pval, nth(2, fr))
			todo := nth(3, fr)
			env := nth(4, fr)
			if (todo == nil) {
				return xaCcMutFinishCall(nth(1, fr), reverse(ndone), env, mut, rem, state)
			} else {
				return xaCcMutEval(
					alHead(todo),
					env,
					mut,
					alCons([]any{alSym("call-arg"), nth(1, fr), ndone, alTail(todo), env}, rem),
					state,
				)
			}
		}
	}
}

// Checks whether any unique parameter appearing free in `ensures` was consumed in the body.
func xaCcAnyConsumedFreeP(params any, pu any, dead any, free any, uid any) any {
	if ((params == nil) || (pu == nil)) {
		return nil
	} else if (alTruthy(alHead(pu)) &&
		alTruthy(xaUqDeadHasP(uid, dead)) &&
		alTruthy(xaSbHasP(alStr(alHead(params)), free))) {
		return true
	} else {
		return xaCcAnyConsumedFreeP(alTail(params), alTail(pu), dead, free, alWrap((uid + 1)))
	}
}

// Give the body a private input when it may mutate a handle, keeping the original alive for `ensures`.
// Non-mutating moves only rebind ownership so pointer identity `(eq result p)` is preserved.
func xaCcCopyBind(p any, base any, copyP any) any {
	v := alSym("__xa_cc_input")
	borrow := []any{alSym("__xa_uniq"), nil, p, alSym("cc-borrow")}
	input := func() any {
		if alTruthy(copyP) {
			return []any{
				alSym("let"),
				[]any{[]any{v, borrow}},
				func() any { if alEqual(base, "map") { return xaCcCopyMap(v) }; return xaCcCopyVec(v, base) }(),
			}
		} else {
			return borrow
		}
	}()
	return []any{p, []any{alSym("__xa_uniq"), base, input, []any{alSym("cc-copy"), p}}}
}

// Rebind postcondition inputs as shared. Even an update in a predicate must not mutate the original
// handle or any HAMT nodes the body retained from it.
func xaCcSharedBinds(copies any, acc any) any {
	if (copies == nil) {
		return reverse(acc)
	} else {
		p := alHead(alHead(copies))
		return xaCcSharedBinds(
			alTail(copies),
			alCons([]any{p, []any{alSym("__xa_uniq"), nil, p, alSym("cc-borrow")}}, acc),
		)
	}
}

// Copies only array/map values that may be mutated in place; non-mutating moves and direct returns only rebind ownership.
// Postconditions still see the entry value and run after the body, in their original order.
func xaCcCopyBindsLoop(params any, pu any, dead any, val any, free any, mut any, uid any, acc any) any {
	if ((params == nil) || (pu == nil)) {
		return reverse(acc)
	} else {
		p := alHead(params)
		base := alHead(pu)
		ps := alStr(p)
		consumed := xaUqDeadHasP(uid, dead)
		returned := (pairp(val) && alEq(alHead(val), alSym("uvar")) && alEqual(uid, nth(2, val)))
		copyP := (!(xaSbHasP(ps, mut) == nil))
		next := func() any { if (alTruthy(base) && (alTruthy(consumed) || alTruthy(returned)) && alTruthy(xaSbHasP(ps, free))) { return alCons(xaCcCopyBind(p, base, copyP), acc) }; return acc }()
		return xaCcCopyBindsLoop(alTail(params), alTail(pu), dead, val, free, mut, alWrap((uid + 1)), next)
	}
}

// Reuse the affine checker (including lexical shadowing and callee ownership) to detect moves and
// potential in-place mutations in the body.
func xaCcCopyBinds(fname any, params any, pu0 any, enss any, body any, results any, state any) any {
	pu := xaBorUniqOnly(pu0)
	return xaCcCopyBindsU(fname, params, pu, enss, body, results, state)
}

// Worker of `xa-cc-copy-binds` over the owned (`!T`) slots only: a `&` borrow parameter is never mutated by its
// callee, so a postcondition reading it needs no pre-state copy.
func xaCcCopyBindsU(fname any, params any, pu any, enss any, body any, results any, state any) any {
	if (pu == nil) {
		return nil
	} else {
		pset := xaO2UniqParamNames(params, pu, nil)
		bnd := xaSymSetAddList(results, nil)
		free := alHead(xaFreeVarsLoop(xaPushExprsWith(bnd, nil, enss), pset, nil, nil))
		if (xaCcAnyFreeP(params, pu, free) == nil) {
			return nil
		} else {
			bp := xaUqBindParams(params, pu, nil, 1)
			env := []any{alHead(bp), 0, 0, 0}
			r := xaUqEvalSeq(
				body,
				env,
				alCons(nil, nil),
				alTail(bp),
				nil,
				[]any{nth(0, state), nth(1, state), nth(2, state), fname, nth(3, state)},
			)
			dead := nth(1, r)
			mut := func() any { if alTruthy(xaCcAnyConsumedFreeP(params, pu, dead, free, 1)) { return alTail(xaCcMutSeq(body, xaCcMutInitEnv(params, pu, nil), nil, nil, state)) }; return nil }()
			return xaCcCopyBindsLoop(params, pu, dead, alHead(r), free, mut, 1, nil)
		}
	}
}

// Skip the ownership walk when no unique parameter appears free in a postcondition.
func xaCcAnyFreeP(params any, pu any, free any) any {
	if ((params == nil) || (pu == nil)) {
		return nil
	} else if (alTruthy(alHead(pu)) && alTruthy(xaSbHasP(alStr(alHead(params)), free))) {
		return true
	} else {
		return xaCcAnyFreeP(alTail(params), alTail(pu), free)
	}
}

// Lower runtime checks without moving postcondition evaluation across the body, guards, or earlier clauses.
func xaWrapContractsMvUq(fname any, reqs any, enss any, decs any, body any, retcnt any, copies any, runiq any) any {
	body1 := func() any {
		if (enss == nil) {
			return body
		} else {
			bexpr0 := func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("let"), alCons(nil, body)) }()
			ncap := func() any { if (retcnt > 8) { return 8 }; return retcnt }()
			results := func() any { if (ncap <= 1) { return nil }; return xaContractResultNames(ncap, 0, nil) }()
			input := func() any { if (copies == nil) { return bexpr0 }; return []any{alSym("let"), copies, bexpr0} }()
			bexpr := func() any { if ((ncap <= 1) && (!(runiq == nil))) { return []any{alSym("__xa_uniq"), runiq, input} }; return input }()
			retExpr := func() any { if (ncap <= 1) { return alSym("result") }; return alCons(alSym("values"), results) }()
			checks0 := xaWrapEnsuresLoop(reverse(enss), fname, retExpr)
			checks := func() any { if (copies == nil) { return checks0 }; return []any{alSym("let"), xaCcSharedBinds(copies, nil), checks0} }()
			if (ncap <= 1) {
				return []any{[]any{alSym("let"), []any{[]any{alSym("result"), bexpr}}, checks}}
			} else {
				return []any{[]any{alSym("mv-let"), results, bexpr, checks}}
			}
		}
	}()
	body2 := func() any {
		if (decs == nil) {
			return body1
		} else {
			inner1 := func() any { if (alTail(body1) == nil) { return alHead(body1) }; return alCons(alSym("let"), alCons(nil, body1)) }()
			return []any{xaWrapDecreasesLoop(reverse(decs), fname, inner1)}
		}
	}()
	if (reqs == nil) {
		return body2
	} else {
		inner2 := func() any { if (alTail(body2) == nil) { return alHead(body2) }; return alCons(alSym("let"), alCons(nil, body2)) }()
		return []any{xaWrapRequiresLoop(reverse(reqs), fname, inner2)}
	}
}

// Checks whether any typed parameter default expression contains macro/sugar forms needing expansion.
func xaMacParamsNeedP(ps any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			if alTruthy(xaMacHasMatchLoop([]any{nth(2, p)})) {
				return true
			} else {
				return xaMacParamsNeedP(alTail(ps))
			}
		} else {
			return xaMacParamsNeedP(alTail(ps))
		}
	}
}

// Checks whether a compound return-type or refinement expression contains sugar forms needing expansion.
func xaMacRetNeedsP(hasret any, rawret any) any {
	if (hasret == nil) {
		return nil
	} else if pairp(rawret) {
		return xaMacHasMatchLoop([]any{rawret})
	} else {
		return nil
	}
}

// Whole-program fast path deciding whether the struct/data/match/sugar expansion pass can be skipped. A `defun` /
// `defun-local` carrying refinement syntax (`xa-ref-needs-p`) needs it too: the pass runs `xa-ref-desugar`, and a
// module a user-macro expansion had already flattened into `defun`s skipped it, so every inline spec failed.
func xaMacTopNeedsP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "defstruct") ||
				alEqual(hn, "struct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type") ||
				alEqual(hn, "trait") ||
				alEqual(hn, "impl") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "__xa_mod_priv_meta") ||
				alEqual(hn, "__xa_mod_top")) {
				return true
			} else if (alEqual(hn, "export") ||
				alEqual(hn, "extern-c") ||
				alEqual(hn, "export-c") ||
				alEqual(hn, "__xa_type_meta") ||
				alEqual(hn, "__xa_struct_meta") ||
				alEqual(hn, "__xa_data_meta") ||
				alEqual(hn, "__xa_newtype_meta")) {
				return xaMacTopNeedsP(alTail(forms))
			} else if (alEqual(hn, "defun") || alEqual(hn, "defun-local")) {
				sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
				if (pairp(nth(1, f)) ||
					alTruthy(xaMacHasMatchLoop(nth(4, sig))) ||
					alTruthy(nth(2, sig)) ||
					alTruthy(xaMacParamsNeedP(nth(2, f))) ||
					alTruthy(xaMacRetNeedsP(alHead(sig), nth(1, sig))) ||
					alTruthy(xaRefNeedsP([]any{f}))) {
					return true
				} else {
					return xaMacTopNeedsP(alTail(forms))
				}
			} else if alTruthy(xaMacHasMatchLoop([]any{f})) {
				return true
			} else if alTruthy(xaRefNeedsP([]any{f})) {
				return true
			} else {
				return xaMacTopNeedsP(alTail(forms))
			}
		} else if alTruthy(xaMacHasMatchLoop([]any{f})) {
			return true
		} else {
			return xaMacTopNeedsP(alTail(forms))
		}
	}
}

// Extracts the field name symbol from a bare `f` or typed `(f T)` struct/variant field specification.
func xaMacFieldName(spec any) any {
	if pairp(spec) {
		return alHead(spec)
	} else {
		return spec
	}
}

// Extracts and normalizes a field's optional type annotation within the active type and generic scope.
func xaMacFieldTypeIn(spec any, stbl any, tpset any) any {
	if (pairp(spec) && pairp(alTail(spec))) {
		_vchk := xaChkNotValuesType(nth(1, spec))
		return xaNormTypeIn(nth(1, spec), stbl, nil, tpset, nil)
	} else {
		return 0
	}
}

// Rejects a `(values ...)` annotation on a parameter, binder or field: it is only valid as a function return type.
func xaChkNotValuesType(rawt any) any {
	if (pairp(rawt) && symbolp(alHead(rawt)) && alEqual(stringDowncase(alStr(alHead(rawt))), "values")) {
		panic(alCat("Type error: (values ...) is only allowed as a return type, got ", formatSexp(rawt)))
	} else {
		return true
	}
}

// Heuristic identifying type expressions in 2-element lists to disambiguate `(defstruct S (x T))` vs
// `(defstruct S (x y))`.
func xaMacFieldTexprPIn(texpr any, stbl any, tpset any) any {
	if alTruthy(xaIsTypeExprLoop([]any{alCons(texpr, nil)}, stbl, nil, tpset, nil, true)) {
		return true
	} else if (pairp(texpr) && alTruthy(xaAsmProperListP(texpr)) && symbolp(alHead(texpr))) {
		return true
	} else if symbolp(texpr) {
		nm := stringDowncase(alStr(texpr))
		if (stringFind(nm, "/", 0) >= 0) {
			return true
		} else if (!(stbl == nil)) {
			return ((!(xaSbHasP(nm, stbl) == nil)) ||
				(!(xaSbHasP(alCat("__data_type:", nm), stbl) == nil)) ||
				(!(xaSbHasP(alCat("__typ_decl:", nm), stbl) == nil)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extracts field specs from either `(defstruct S (f1 f2))` or `(defstruct S (f1 T1) (f2 T2))` syntax.
func xaMacStructFieldsInWith(form any, stbl any, tpset any) any {
	r2 := alTail(alTail(form))
	if (r2 == nil) {
		return nil
	} else {
		f0 := alHead(r2)
		if (alTail(r2) == nil) {
			if (f0 == nil) {
				return nil
			} else if pairp(f0) {
				if (symbolp(alHead(f0)) &&
					pairp(alTail(f0)) &&
					alTruthy(xaRefFieldTailOkP(alTail(alTail(f0)))) &&
					alTruthy(xaMacFieldTexprPIn(nth(1, f0), stbl, tpset))) {
					return r2
				} else {
					return f0
				}
			} else {
				return r2
			}
		} else {
			return r2
		}
	}
}

// Deterministic polynomial hash (mod 100000) seeding an ADT's variant discriminant base tag.
func xaDataStrHash(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaDataStrHash(s, (i + 1), n, alMod(((acc * 31) + alAt(s, i)), 100000))
	}
}

// Linear-probing allocator assigning each ADT a collision-free 64-tag discriminant range starting at 1000.
func xaDataAllocBaseLoop(h any, cnt any, stbl any) any {
	if (cnt >= 100000) {
		panic("Data error: exhausted ADT tag space")
	} else {
		base := (1000 + (h * 64))
		if (xaSbHasP(alCat("__data_base:", alStr(base)), stbl) == nil) {
			return base
		} else {
			return xaDataAllocBaseLoop(alMod((h + 1), 100000), (cnt + 1), stbl)
		}
	}
}

// Allocates a unique base integer tag for an ADT from its lowercased name. Under separate compilation the linker pins
// the base (`__data_base_pin:<name>`, seeded from `__xa_data_base`) to the whole-program allocation, failing closed if
// another type already holds that base in this unit.
func xaDataAllocBaseTag(tname any, stbl any) any {
	low := stringDowncase(tname)
	pin := xaAvlGet(alCat("__data_base_pin:", low), stbl)
	if (pin == nil) {
		return xaDataAllocBaseLoop(xaDataStrHash(low, 0, alLen(low), 7), 0, stbl)
	} else {
		owner := xaAvlGet(alCat("__data_base:", alStr(alTail(pin))), stbl)
		if (owner == nil) {
			return alTail(pin)
		} else {
			panic(alCat("Data error: pinned ADT tag base ", alCat(alStr(alTail(pin)), alCat(" of ", alCat(low, alCat(" is taken by ", alTail(owner)))))))
		}
	}
}

// Collects and validates normalized field types for a struct or ADT variant.
func xaMacStructFtypesIn(fields any, stbl any, tpset any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaMacStructFtypesIn(
			alTail(fields),
			stbl,
			tpset,
			alCons(xaMacFieldTypeIn(alHead(fields), stbl, tpset), acc),
		)
	}
}

// Collects raw surface field type expressions for generic instantiation and static typechecking.
func xaMacStructRawftypes(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		sp := alHead(fields)
		rt := func() any { if (pairp(sp) && pairp(alTail(sp))) { return nth(1, sp) }; return 0 }()
		return xaMacStructRawftypes(alTail(fields), alCons(rt, acc))
	}
}

// Validates that every struct/variant field spec is either a bare symbol or a 2-element
// proper list `(field type)` with a symbol name, rejecting malformed or duplicate fields.
func xaMacValidateFields(fields any, pfx any, ctx any, seen any) any {
	if (fields == nil) {
		return true
	} else if (!pairp(fields)) {
		panic(alCat(pfx, alCat(": malformed field list in ", ctx)))
	} else {
		sp := alHead(fields)
		if (!(symbolp(sp) ||
			(pairp(sp) &&
				symbolp(alHead(sp)) &&
				pairp(alTail(sp)) &&
				alTruthy(xaRefFieldTailOkP(alTail(alTail(sp))))))) {
			panic(alCat(pfx, alCat(": invalid field specification in ", ctx)))
		} else {
			fnm := stringDowncase(alStr(func() any { if pairp(sp) { return alHead(sp) }; return sp }()))
			_b := func() any { if pairp(sp) { return xaBorChkNotHere(nth(1, sp)) }; return true }()
			if (!(xaSbHasP(fnm, seen) == nil)) {
				panic(alCat(pfx, alCat(": duplicate field name ", alCat(fnm, alCat(" in ", ctx)))))
			} else {
				return xaMacValidateFields(alTail(fields), pfx, ctx, xaSbPut(fnm, true, seen))
			}
		}
	}
}

// Recognizes nullary builtin/scalar value type names eligible for bare-field auto-promotion,
// excluding form-head keywords and compound-only type constructors (`?`, `tuple`, `or`, `record`, `dyn`).
func xaMacPromotableBuiltinP(s any) any {
	return alAnd(
		alOr(xaBuiltinTypeNameP(s), func() any { return xaNumericTypeNameP(s) }),
		func() any {
			return (xaStrIn(
				s,
				"type",
				"module",
				"import",
				"struct",
				"data",
				"values",
				"_",
				"t",
				"nil",
				"?",
				"tuple",
				"or",
				"record",
				"dyn",
			) == nil)
		},
	)
}

// Opus-R479 / Neon-R479b: Auto-promotes a bare-symbol field spec whose name is a 0-arity declared type
// (newtype, struct, data, or type alias), an in-scope value generic type parameter, or a nullary builtin value
// type to the equivalent `(name type)` spec with the lowercase type as the field name. A bare-symbol spec in
// `(struct Box (OrderId))`, `(data MyBox (B OrderId))` or `(data (Box a) (B a))` otherwise reads as the FIELD
// NAME with NO type annotation, so the generated constructor's parameter `(def mkbox (OrderId) ...)` accepts
// ANY value and a later read casts into `OrderId` under gradual typing - a silent newtype forgery
// (`(take (B 42))` of the sort R434 sealed for `apply`). Form-head keywords, compound-only type constructors,
// parameterized (arity > 0) declared types, and non-type names keep their untyped field meaning, and improper
// field-list tails are preserved verbatim so `xa-mac-validate-fields` still rejects malformed dotted lists.
func xaMacRewriteFieldsTypePromote(fields any, stbl any, tpset any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else if (!pairp(fields)) {
		return xaRevPrepend(acc, fields)
	} else {
		sp := alHead(fields)
		bare := (symbolp(sp) && (!(sp == nil)) && (!(alEq(sp, true))))
		if (bare == nil) {
			return xaMacRewriteFieldsTypePromote(alTail(fields), stbl, tpset, alCons(sp, acc))
		} else {
			fnm := stringDowncase(alStr(sp))
			td := xaAvlGet(alCat("__typ_decl:", fnm), stbl)
			nt := func() any { if (td == nil) { return xaAvlGet(alCat(" ?ntmeta:", fnm), stbl) }; return nil }()
			prom := func() any {
				if (!(td == nil)) {
					return alEqual(nth(1, alTail(td)), 0)
				} else if (!(nt == nil)) {
					return alEqual(nth(1, alTail(nt)), 0)
				} else if ((!(xaSbHasP(fnm, tpset) == nil)) && (alLen(fnm) > 0) && (!(alEqual(alAt(fnm, 0), 33)))) {
					return true
				} else {
					return xaMacPromotableBuiltinP(fnm)
				}
			}()
			return xaMacRewriteFieldsTypePromote(
				alTail(fields),
				stbl,
				tpset,
				alCons(func() any { if alTruthy(prom) { return []any{alSym(fnm), sp} }; return sp }(), acc),
			)
		}
	}
}

// Validates up to 64 ADT variants (forbidding `nil`/`t`/`_`) and constructs variant tag and field metadata.
func xaMacDataBuildVmetaIn(tname any, vars any, base any, idx any, acc any, racc any, stbl any, tpset any) any {
	if (vars == nil) {
		return alCons(reverse(acc), reverse(racc))
	} else if (!pairp(vars)) {
		panic(alCat("Data error: malformed data declaration in ", tname))
	} else if (idx >= 64) {
		panic(alCat("Data error: too many variants (max 64) in ", tname))
	} else {
		v := alHead(vars)
		if (!(symbolp(v) || (pairp(v) && alTruthy(xaAsmProperListP(v)) && symbolp(alHead(v))))) {
			panic(alCat("Data error: invalid variant spec in ", tname))
		} else {
			vname := func() any { if symbolp(v) { return stringDowncase(alStr(v)) }; return stringDowncase(alStr(alHead(v))) }()
			if alTruthy(xaStrIn(vname, "nil", "t", "_", "record", ":")) {
				panic(alCat("Data error: reserved variant name ", vname))
			} else {
				fspecs0 := func() any { if pairp(v) { return alTail(v) }; return nil }()
				fspecs := xaMacRewriteFieldsTypePromote(fspecs0, stbl, tpset, nil)
				_fchk := xaMacValidateFields(fspecs, "Data error", alCat(tname, alCat("/", vname)), nil)
				fnames := xaMacStructFnames(fspecs, nil)
				ftypes := xaMacStructFtypesIn(fspecs, stbl, tpset, nil)
				rawftypes := xaMacStructRawftypes(fspecs, nil)
				entry := []any{vname, (base + idx), fnames, ftypes}
				return xaMacDataBuildVmetaIn(
					tname,
					alTail(vars),
					base,
					(idx + 1),
					alCons(entry, acc),
					alCons(alCons(vname, rawftypes), racc),
					stbl,
					tpset,
				)
			}
		}
	}
}

// Registers every ADT variant in the macro table under `"__data_var:<vname>"`, rejecting duplicate variant names.
func xaMacDataPutVars(vmeta any, tname any, base any, allv any, stbl any) any {
	if (vmeta == nil) {
		return stbl
	} else {
		ent := alHead(vmeta)
		vname := alHead(ent)
		vkey := alCat("__data_var:", vname)
		if (!(xaSbHasP(vkey, stbl) == nil)) {
			panic(alCat("Data error: duplicate variant name ", vname))
		} else {
			tagk := nth(1, ent)
			fnames := nth(2, ent)
			ftypes := nth(3, ent)
			vrec := []any{tname, base, tagk, fnames, ftypes, allv}
			return xaMacDataPutVars(alTail(vmeta), tname, base, allv, xaAvlPut(vkey, vrec, stbl))
		}
	}
}

// Rejects a user `struct`/`data` name that is empty, starts with `!`, or is a builtin type name, which annotations
// would never resolve to (`i64` stays the builtin) yet generated constructors and guards would silently use.
func xaChkUserTypeName(nm any, pfx any) any {
	if (alEqual(alLen(nm), 0) || alEqual(alAt(nm, 0), 33) || alTruthy(xaBuiltinTypeNameP(nm))) {
		panic(alCat(pfx, alCat(": cannot redefine builtin type ", nm)))
	} else {
		_b := xaBorChkTypeName(nm)
		return xaRecChkDeclName(nm)
	}
}

// Recognizes builtin names used in compiler-generated struct/ADT helpers that must switch to `__xa_b_*` if shadowed.
func xaMacShadBiP(nm any) any {
	return xaStrIn(
		nm,
		"vec",
		"vecp",
		"vec-len",
		"vec-ref",
		"vec-set",
		"eq",
		"fx=",
		"numberp",
		">=",
		"<",
		"error",
	)
}

// Marks a shadowed builtin name inside `stbl` so generated struct/ADT helpers emit its unshadowable `__xa_b_` alias.
func xaMacMarkShadBi(nm any, stbl any) any {
	if ((!(nm == nil)) && alTruthy(xaMacShadBiP(nm))) {
		return xaAvlPut(alCat("__shad_bi:", nm), true, stbl)
	} else {
		return stbl
	}
}

// Records accessor and updater names that can shadow builtins in generated helpers.
func xaMacMarkFieldShad(owner any, fields any, isstruct any, stbl any) any {
	if (pairp(fields) == nil) {
		return stbl
	} else {
		field := xaMacFieldName(alHead(fields))
		name := func() any { if symbolp(field) { return stringDowncase(alStr(field)) }; return nil }()
		s1 := func() any { if (name == nil) { return stbl }; return xaMacMarkShadBi(alCat(owner, alCat("-", name)), stbl) }()
		s2 := func() any { if (alTruthy(isstruct) && alTruthy(name)) { return xaMacMarkShadBi(alCat(owner, alCat("-with-", name)), s1) }; return s1 }()
		return xaMacMarkFieldShad(owner, alTail(fields), isstruct, s2)
	}
}

// Records variant constructor, predicate and accessor names that shadow generated helper builtins.
func xaMacMarkDataShad(vars any, stbl any) any {
	if (pairp(vars) == nil) {
		return stbl
	} else {
		v := alHead(vars)
		vs := func() any {
			if symbolp(v) {
				return stringDowncase(alStr(v))
			} else if (pairp(v) && symbolp(alHead(v))) {
				return stringDowncase(alStr(alHead(v)))
			} else {
				return nil
			}
		}()
		s1 := xaMacMarkShadBi(vs, stbl)
		s2 := func() any { if (vs == nil) { return s1 }; return xaMacMarkShadBi(alCat(vs, "-p"), s1) }()
		s3 := func() any { if (alTruthy(vs) && pairp(v)) { return xaMacMarkFieldShad(vs, alTail(v), nil, s2) }; return s2 }()
		return xaMacMarkDataShad(alTail(vars), s3)
	}
}

// Returns the builtin symbol `nm`, or its unshadowable `__xa_b_<nm>` alias whenever user code shadows `nm`.
func xaMacBiSym(nm any, stbl any) any {
	if (!(xaSbHasP(alCat("__shad_bi:", nm), stbl) == nil)) {
		return alSym(alCat("__xa_b_", nm))
	} else {
		return alSym(nm)
	}
}

// Pass 1 of type collection: registers struct/data headers, cross-module metas, and generic type params for
// mutual recursion.
func xaMacCollectHdrs(forms any, stbl any, alltp any) any {
	if (forms == nil) {
		return xaAvlPut("__all_tparams", alltp, stbl)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := alStr(alHead(f))
			if (alEqual(hn, "defstruct") || alEqual(hn, "struct")) {
				if (pairp(alTail(f)) == nil) {
					panic("Struct error: expected struct name")
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
					nstr := nth(0, hinfo)
					_bchk := xaChkUserTypeName(nstr, "Struct error")
					_dupchk := func() any {
						if (!(xaSbHasP(alCat("__data_type:", nstr), stbl) == nil)) {
							panic(alCat("Struct error: type ", alCat(nstr, " conflicts with existing data type")))
						} else if (!(xaSbHasP(alCat("__typ_decl:", nstr), stbl) == nil)) {
							panic(alCat("Struct error: duplicate struct type ", nstr))
						} else {
							return true
						}
					}()
					ntparams := nth(1, hinfo)
					tparams := nth(2, hinfo)
					st1 := xaAvlPut(alCat("__typ_decl:", nstr), []any{nil, ntparams, tparams}, stbl)
					return xaMacCollectHdrs(alTail(forms), st1, xaStrListToAvl(tparams, alltp))
				}
			} else if alEqual(hn, "data") {
				if (pairp(alTail(f)) == nil) {
					panic("Data error: expected type name")
				} else {
					hinfo := xaParseTypeHdr(nth(1, f), "Data error")
					tname := nth(0, hinfo)
					_bchk := xaChkUserTypeName(tname, "Data error")
					ntparams := nth(1, hinfo)
					tparams := nth(2, hinfo)
					if (!(xaSbHasP(alCat("__data_type:", tname), stbl) == nil)) {
						panic(alCat("Data error: duplicate data type ", tname))
					} else if (!(xaSbHasP(alCat("__typ_decl:", tname), stbl) == nil)) {
						panic(alCat("Data error: type ", alCat(tname, " conflicts with existing struct type")))
					} else {
						base := xaDataAllocBaseTag(tname, stbl)
						st0 := xaAvlPut(alCat("__data_base:", alStr(base)), tname, stbl)
						st1 := xaAvlPut(alCat("__data_type:", tname), []any{tname, base, nil, ntparams, tparams, nil}, st0)
						st2 := xaAvlPut(alCat("__typ_decl:", tname), []any{true, ntparams, tparams}, st1)
						st3 := xaMacMarkDataShad(alTail(alTail(f)), st2)
						return xaMacCollectHdrs(alTail(forms), st3, xaStrListToAvl(tparams, alltp))
					}
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun-local")) {
				fnm := func() any { if pairp(alTail(f)) { return xaDefHdrName(nth(1, f)) }; return nil }()
				st1 := func() any { if (fnm == nil) { return stbl }; return xaMacMarkShadBi(stringDowncase(alStr(fnm)), stbl) }()
				return xaMacCollectHdrs(alTail(forms), st1, alltp)
			} else if alEqual(hn, "__xa_struct_meta") {
				nstr := nth(1, f)
				ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
				tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
				st1 := xaAvlPut(alCat("__typ_decl:", nstr), []any{nil, ntparams, tparams}, stbl)
				return xaMacCollectHdrs(alTail(forms), st1, xaStrListToAvl(tparams, alltp))
			} else if (alEqual(hn, "__xa_newtype_meta") && alTruthy(xaNtMetaFormP(f))) {
				st1 := xaAvlPut(alCat("__typ_decl:", nth(1, f)), []any{nil, nth(2, f), nth(3, f)}, stbl)
				return xaMacCollectHdrs(alTail(forms), st1, xaStrListToAvl(xaNtPlainTps(nth(3, f), nil), alltp))
			} else if alEqual(hn, "__xa_data_meta") {
				tname := nth(1, f)
				ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
				tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }()
				st1 := xaAvlPut(alCat("__typ_decl:", tname), []any{true, ntparams, tparams}, stbl)
				return xaMacCollectHdrs(alTail(forms), st1, xaStrListToAvl(tparams, alltp))
			} else {
				return xaMacCollectHdrs(alTail(forms), stbl, alltp)
			}
		} else {
			return xaMacCollectHdrs(alTail(forms), stbl, alltp)
		}
	}
}

// Pass 2 of type collection: validates struct fields and ADT variants against all headers and fills the macro table.
func xaMacCollectBodies(forms any, stbl any) any {
	if (forms == nil) {
		return stbl
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			hn := alStr(alHead(f))
			if alTruthy(xaNtCarrierP(f)) {
				return xaMacCollectBodies(alTail(forms), stbl)
			} else if (alEqual(hn, "defstruct") || alEqual(hn, "struct")) {
				_pchk := func() any { if (alTruthy(xaAsmProperListP(f)) && pairp(alTail(f))) { return true }; return func() any { panic("Struct error: malformed struct form") }() }()
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				nstr := nth(0, hinfo)
				ntparams := nth(1, hinfo)
				tparams := nth(2, hinfo)
				tpset := xaStrListToAvl(tparams, nil)
				fields0 := xaMacStructFieldsInWith(f, stbl, tpset)
				fields := xaMacRewriteFieldsTypePromote(fields0, stbl, tpset, nil)
				_fchk := xaMacValidateFields(fields, "Struct error", nstr, nil)
				ftypes := xaMacStructFtypesIn(fields, stbl, tpset, nil)
				isf64raw := alAnd(alEqual(ntparams, 0), func() any { return xaTypAllF64FieldsP(ftypes) })
				isi64raw := func() any { if alTruthy(isf64raw) { return nil }; return alAnd(alEqual(ntparams, 0), func() any { return xaTypAllI64FieldsP(ftypes) }) }()
				rk := func() any {
					if alTruthy(isf64raw) {
						return alSym("f64")
					} else if alTruthy(isi64raw) {
						return alSym("i64")
					} else {
						return nil
					}
				}()
				tag := alSym(alCat("__struct_", nstr))
				nf := xaListLen(fields)
				st1 := xaMacMarkFieldShad(nstr, fields, true, stbl)
				st2 := func() any { if (rk == nil) { return st1 }; return xaAvlPut(alCat("__struct_raw:", nstr), rk, st1) }()
				return xaMacCollectBodies(alTail(forms), xaAvlPut(nstr, alCons(tag, nf), st2))
			} else if alEqual(hn, "data") {
				hinfo := xaParseTypeHdr(nth(1, f), "Data error")
				tname := nth(0, hinfo)
				ntparams := nth(1, hinfo)
				tparams := nth(2, hinfo)
				tpset := xaStrListToAvl(tparams, nil)
				drec := alTail(xaAvlGet(alCat("__data_type:", tname), stbl))
				base := nth(1, drec)
				vres := xaMacDataBuildVmetaIn(tname, alTail(alTail(f)), base, 0, nil, nil, stbl, tpset)
				vmeta := alHead(vres)
				rawvars := alTail(vres)
				__th_1 := stbl
				__th_2 := xaAvlPut(
					alCat("__data_type:", tname),
					[]any{tname, base, vmeta, ntparams, tparams, rawvars},
					__th_1,
				)
				__th_3 := xaMacDataPutVars(vmeta, tname, base, vmeta, __th_2)
				return xaMacCollectBodies(alTail(forms), __th_3)
			} else {
				return xaMacCollectBodies(alTail(forms), stbl)
			}
		} else {
			return xaMacCollectBodies(alTail(forms), stbl)
		}
	}
}

// Two-pass entry point collecting all `defstruct`/`struct`/`data` declarations before macro expansion.
func xaMacCollectStructs(forms any, stbl any) any {
	st1 := xaMacCollectHdrs(forms, stbl, nil)
	return xaNtCollectBodies(forms, xaNtCollectBases(forms, st1))
}

// Extracts the ordered list of field name symbols from a struct or variant field-spec list.
func xaMacStructFnames(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		return xaMacStructFnames(alTail(fields), alCons(xaMacFieldName(alHead(fields)), acc))
	}
}

// Converts struct/variant field specs into typed formal parameters for the generated constructor.
func xaMacStructMkParams(fields any, acc any) any {
	if (fields == nil) {
		return reverse(acc)
	} else {
		sp := alHead(fields)
		item := xaRefMkParam(sp)
		return xaMacStructMkParams(alTail(fields), alCons(item, acc))
	}
}

// Rebuilds a struct around one replacement field so a functional updater never stores into a struct value,
// which keeps the Wave-T12 write seal absolute: every `vec-set` / `put` into a declared type is rejected.
func xaMacStructUpdateFields(i any, count any, updated any, refop any, fts any, stbl any, acc any) any {
	if (i > count) {
		return reverse(acc)
	} else {
		return xaMacStructUpdateFields(
			(i + 1),
			count,
			updated,
			refop,
			func() any { if pairp(fts) { return alTail(fts) }; return nil }(),
			stbl,
			alCons(func() any { if alEqual(i, updated) { return alSym("__xa_snv") }; return xaNtRawRead(refop, i, func() any { if pairp(fts) { return alHead(fts) }; return nil }(), stbl) }(), acc),
		)
	}
}

// Wraps a generated struct/ADT function name with generic type parameters when `tpsyms` is non-empty.
func xaMacGenHdr(sym0 any, tpsyms any) any {
	if (tpsyms == nil) {
		return sym0
	} else {
		return alCons(sym0, tpsyms)
	}
}

// Collects the `!e` effect-parameter symbols of a generated type header, in declaration order.
func xaMacGenEffSyms(tpsyms any, acc any) any {
	if (tpsyms == nil) {
		return reverse(acc)
	} else {
		return xaMacGenEffSyms(
			alTail(tpsyms),
			func() any { if stringp(xaEffTokenName(alHead(tpsyms))) { return alCons(alHead(tpsyms), acc) }; return acc }(),
		)
	}
}

// Capability annotation a generated struct/ADT helper carries: the type's own effect parameters, so an
// effect-carrying field may be constructed, read, or updated without `!dyn`; `nil` when there are none.
func xaMacGenCaps(tpsyms any) any {
	es := xaMacGenEffSyms(tpsyms, nil)
	if (es == nil) {
		return nil
	} else if (alTail(es) == nil) {
		return alHead(es)
	} else {
		return es
	}
}

// Builds one generated struct/ADT helper `defun` with a return type, inserting the effect-parameter
// capability annotation only when the type declares effect parameters. Used for the helpers that BIND an
// effect-carrying field value (constructors and updaters), whose parameter would otherwise escape into the
// built value without a declared effect variable.
func xaMacGenDefun(sym0 any, tpsyms any, params any, rett any, body any) any {
	caps := xaMacGenCaps(tpsyms)
	if (caps == nil) {
		return []any{alSym("defun"), xaMacGenHdr(sym0, tpsyms), params, alSym("->"), rett, body}
	} else {
		return []any{alSym("defun"), xaMacGenHdr(sym0, tpsyms), params, alSym("->"), rett, caps, body}
	}
}

// Builds one generated struct/ADT READER `defun` (a field accessor) with a return type and no capability
// annotation: reading a field is pure even when the type carries effect parameters, so
// `(def get-name ((r (Router !io))) -> str (Router-name r))` stays a pure function. The `!e` parameters stay
// in the header so the field type may still name them, which keeps CALLING the extracted callback checked.
func xaMacGenDefunPure(sym0 any, tpsyms any, params any, rett any, body any) any {
	return []any{alSym("defun"), xaMacGenHdr(sym0, tpsyms), params, alSym("->"), rett, body}
}

// Generates typed `<struct>-<field>` accessor and `<struct>-with-<field>` updater `defun`s using raw or boxed
// ops; the updater rebuilds the value with the type's constructor op rather than storing into it.
func xaMacStructFieldFns(nstr any, ptsym any, tpsyms any, fields any, idx any, accop any, mkop any, tag any, nf any, allf any, stbl any, acc any) any {
	if (fields == nil) {
		return acc
	} else {
		sp := alHead(fields)
		fstr := stringDowncase(alStr(xaMacFieldName(sp)))
		accsym := alSym(alCat(nstr, alCat("-", fstr)))
		updsym := alSym(alCat(nstr, alCat("-with-", fstr)))
		hastyp := (pairp(sp) && pairp(alTail(sp)))
		accfn := func() any {
			if alTruthy(hastyp) {
				return xaMacGenDefunPure(
					accsym,
					tpsyms,
					[]any{[]any{alSym("__xa_sv"), ptsym}},
					xaRefAccRet(sp),
					xaNtRawRead(accop, idx, sp, stbl),
				)
			} else {
				return []any{
					alSym("defun"),
					xaMacGenHdr(accsym, tpsyms),
					[]any{[]any{alSym("__xa_sv"), ptsym}},
					[]any{accop, alSym("__xa_sv"), idx},
				}
			}
		}()
		updBody := alCons(mkop, alCons([]any{alSym("quote"), tag}, xaMacStructUpdateFields(1, nf, idx, accop, allf, stbl, nil)))
		updfn := func() any {
			if alTruthy(hastyp) {
				return xaMacGenDefun(
					updsym,
					tpsyms,
					[]any{[]any{alSym("__xa_sv"), ptsym}, xaRefUpdParam(sp, alSym("__xa_snv"))},
					ptsym,
					updBody,
				)
			} else {
				return []any{
					alSym("defun"),
					xaMacGenHdr(updsym, tpsyms),
					[]any{[]any{alSym("__xa_sv"), ptsym}, alSym("__xa_snv")},
					alSym("->"),
					ptsym,
					updBody,
				}
			}
		}()
		return xaMacStructFieldFns(
			nstr,
			ptsym,
			tpsyms,
			alTail(fields),
			(idx + 1),
			accop,
			mkop,
			tag,
			nf,
			allf,
			stbl,
			alCons(updfn, alCons(accfn, acc)),
		)
	}
}

// Expands `defstruct`/`struct` into `__xa_struct_meta`, constructor (raw-f64/raw-i64 when eligible),
// predicate, and accessors.
func xaMacExpandDefstruct(form any, stbl any, acc any) any {
	hdr := nth(1, form)
	hinfo := xaParseTypeHdr(hdr, "Struct error")
	nstr := nth(0, hinfo)
	ntparams := nth(1, hinfo)
	tparams := nth(2, hinfo)
	tpsyms := func() any { if pairp(hdr) { return alTail(hdr) }; return nil }()
	tpset := xaStrListToAvl(tparams, nil)
	fields0 := xaMacStructFieldsInWith(form, stbl, tpset)
	fields := xaMacRewriteFieldsTypePromote(fields0, stbl, tpset, nil)
	tag := alSym(alCat("__struct_", nstr))
	nf := xaListLen(fields)
	fnames := xaMacStructFnames(fields, nil)
	ftypes := xaMacStructFtypesIn(fields, stbl, tpset, nil)
	rawftypes := xaMacStructRawftypes(fields, nil)
	ptsym := hdr
	isf64raw := alAnd(alEqual(ntparams, 0), func() any { return xaTypAllF64FieldsP(ftypes) })
	isi64raw := func() any { if alTruthy(isf64raw) { return nil }; return alAnd(alEqual(ntparams, 0), func() any { return xaTypAllI64FieldsP(ftypes) }) }()
	vrefop := xaMacBiSym("vec-ref", stbl)
	accop := func() any {
		if alTruthy(isf64raw) {
			return alSym("__xa_raw_f64_ref")
		} else if alTruthy(isi64raw) {
			return alSym("__xa_raw_i64_ref")
		} else {
			return vrefop
		}
	}()
	mkop := func() any {
		if alTruthy(isf64raw) {
			return alSym("__xa_raw_f64_struct")
		} else if alTruthy(isi64raw) {
			return alSym("__xa_raw_i64_struct")
		} else {
			return xaMacBiSym("vec", stbl)
		}
	}()
	metafn := []any{alSym("__xa_struct_meta"), nstr, nf, ftypes, ntparams, rawftypes, tparams}
	mp := xaSplitModPrefix(nstr)
	mksym := alSym(alCat(alHead(mp), alCat("make-", alTail(mp))))
	predsym := alSym(alCat(nstr, "-p"))
	mkparams := xaMacStructMkParams(fields, nil)
	mkbody := alCons(mkop, alCons([]any{alSym("quote"), tag}, fnames))
	mkfn := xaMacGenDefun(mksym, tpsyms, mkparams, ptsym, mkbody)
	predbody := func() any {
		if alTruthy(isf64raw) {
			return []any{alSym("__xa_raw_f64_struct_p"), alSym("v"), nf, []any{alSym("quote"), tag}}
		} else if alTruthy(isi64raw) {
			return []any{alSym("__xa_raw_i64_struct_p"), alSym("v"), nf, []any{alSym("quote"), tag}}
		} else {
			return []any{
				alSym("and"),
				[]any{alSym("__xa_plain_vec_p"), alSym("v")},
				[]any{
					alSym("and"),
					[]any{xaMacBiSym("fx=", stbl), []any{xaMacBiSym("vec-len", stbl), alSym("v")}, (nf + 1)},
					[]any{xaMacBiSym("eq", stbl), []any{vrefop, alSym("v"), 0}, []any{alSym("quote"), tag}},
				},
			}
		}
	}()
	predfn := []any{alSym("defun"), predsym, []any{alSym("v")}, alSym("->"), alSym("bool"), predbody}
	return xaMacStructFieldFns(
		nstr,
		ptsym,
		tpsyms,
		fields,
		1,
		accop,
		mkop,
		tag,
		nf,
		fields,
		stbl,
		alCons(predfn, alCons(mkfn, alCons(metafn, acc))),
	)
}

// Generates tag-and-length-checked `<variant>-<field>` accessor `defun`s for each field of an ADT variant.
func xaMacDataFieldFns(vname any, tsym any, tpsyms any, tagk any, nf any, fspecs any, idx any, tpset any, stbl any, acc any) any {
	if (fspecs == nil) {
		return acc
	} else {
		sp := alHead(fspecs)
		fstr := stringDowncase(alStr(xaMacFieldName(sp)))
		accsym := alSym(alCat(vname, alCat("-", fstr)))
		ftyp := xaMacFieldTypeIn(sp, nil, tpset)
		rawt := func() any { if (pairp(sp) && pairp(alTail(sp))) { return nth(1, sp) }; return nil }()
		istv := ((!(tpset == nil)) && symbolp(rawt) && (!(xaSbHasP(stringDowncase(alStr(rawt)), tpset) == nil)))
		hastyp := alAnd(
			pairp(sp),
			func() any {
				return alAnd(
					pairp(alTail(sp)),
					func() any {
						return alOr((!(alEqual(ftyp, 0))), func() any { return alOr(istv, func() any { return pairp(rawt) }) })
					},
				)
			},
		)
		vrefop := xaMacBiSym("vec-ref", stbl)
		chk := []any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{xaMacBiSym("vecp", stbl), alSym("__xa_sx")},
				[]any{
					alSym("and"),
					[]any{xaMacBiSym("fx=", stbl), []any{xaMacBiSym("vec-len", stbl), alSym("__xa_sx")}, (nf + 1)},
					[]any{xaMacBiSym("eq", stbl), []any{vrefop, alSym("__xa_sx"), 0}, tagk},
				},
			},
			[]any{vrefop, alSym("__xa_sx"), idx},
			[]any{
				alSym("__xa_b_error"),
				alCat("ADT accessor tag mismatch: ", alCat(vname, alCat("-", fstr))),
			},
		}
		accfn := func() any { if alTruthy(hastyp) { return xaMacGenDefunPure(accsym, tpsyms, []any{[]any{alSym("__xa_sx"), tsym}}, xaRefAccRet(sp), chk) }; return []any{alSym("defun"), xaMacGenHdr(accsym, tpsyms), []any{[]any{alSym("__xa_sx"), tsym}}, chk} }()
		return xaMacDataFieldFns(
			vname,
			tsym,
			tpsyms,
			tagk,
			nf,
			alTail(fspecs),
			(idx + 1),
			tpset,
			stbl,
			alCons(accfn, acc),
		)
	}
}

// Generates variant constructors, `<variant>-p` predicates, and field accessors for all variants of an ADT.
func xaMacDataExpandVars(vars any, tsym any, tpsyms any, base any, idx any, tpset any, stbl any, acc any) any {
	if (vars == nil) {
		return acc
	} else {
		v := alHead(vars)
		vname := func() any { if symbolp(v) { return stringDowncase(alStr(v)) }; return stringDowncase(alStr(alHead(v))) }()
		fspecs0 := func() any { if symbolp(v) { return nil }; return alTail(v) }()
		fspecs := xaMacRewriteFieldsTypePromote(fspecs0, stbl, tpset, nil)
		tagk := (base + idx)
		m := xaListLen(fspecs)
		fnames := xaMacStructFnames(fspecs, nil)
		mkparams := xaMacStructMkParams(fspecs, nil)
		vsym := alSym(vname)
		vpredsym := alSym(alCat(vname, "-p"))
		mkbody := func() any { if (m == 0) { return []any{alSym("__xa_vec_lit"), tagk} }; return alCons(xaMacBiSym("vec", stbl), alCons(tagk, fnames)) }()
		mkfn := xaMacGenDefun(vsym, tpsyms, mkparams, tsym, mkbody)
		vpredfn := []any{
			alSym("defun"),
			vpredsym,
			[]any{alSym("x")},
			alSym("->"),
			alSym("bool"),
			[]any{
				alSym("if"),
				[]any{xaMacBiSym("vecp", stbl), alSym("x")},
				[]any{
					alSym("if"),
					[]any{xaMacBiSym("fx=", stbl), []any{xaMacBiSym("vec-len", stbl), alSym("x")}, (m + 1)},
					[]any{xaMacBiSym("eq", stbl), []any{xaMacBiSym("vec-ref", stbl), alSym("x"), 0}, tagk},
					nil,
				},
				nil,
			},
		}
		acc1 := xaMacDataFieldFns(
			vname,
			tsym,
			tpsyms,
			tagk,
			m,
			fspecs,
			1,
			tpset,
			stbl,
			alCons(vpredfn, alCons(mkfn, acc)),
		)
		return xaMacDataExpandVars(alTail(vars), tsym, tpsyms, base, (idx + 1), tpset, stbl, acc1)
	}
}

// Expands a `data` ADT declaration into `__xa_data_meta`, tag-range predicate `<type>-p`, and all variant helpers.
func xaMacExpandData(form any, stbl any, acc any) any {
	hdr := nth(1, form)
	hinfo := xaParseTypeHdr(hdr, "Data error")
	tname := nth(0, hinfo)
	dhit := xaAvlGet(alCat("__data_type:", tname), stbl)
	drec := alTail(dhit)
	base := nth(1, drec)
	vmeta := nth(2, drec)
	ntparams := nth(3, drec)
	tparams := nth(4, drec)
	tpsyms := func() any { if pairp(hdr) { return alTail(hdr) }; return nil }()
	rawvars := nth(5, drec)
	tpset := xaStrListToAvl(tparams, nil)
	nvars := xaListLen(vmeta)
	tsym := hdr
	predsym := alSym(alCat(tname, "-p"))
	metafn := []any{alSym("__xa_data_meta"), tname, base, vmeta, ntparams, tparams, rawvars}
	geop := xaMacBiSym(">=", stbl)
	predfn := []any{
		alSym("defun"),
		predsym,
		[]any{alSym("x")},
		alSym("->"),
		alSym("bool"),
		[]any{
			alSym("if"),
			[]any{xaMacBiSym("vecp", stbl), alSym("x")},
			[]any{
				alSym("if"),
				[]any{geop, []any{xaMacBiSym("vec-len", stbl), alSym("x")}, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__dt"), []any{xaMacBiSym("vec-ref", stbl), alSym("x"), 0}}},
					[]any{
						alSym("if"),
						[]any{xaMacBiSym("numberp", stbl), alSym("__dt")},
						[]any{
							alSym("if"),
							[]any{geop, alSym("__dt"), base},
							[]any{xaMacBiSym("<", stbl), alSym("__dt"), (base + nvars)},
							nil,
						},
						nil,
					},
				},
				nil,
			},
			nil,
		},
	}
	return xaMacDataExpandVars(
		alTail(alTail(form)),
		tsym,
		tpsyms,
		base,
		0,
		tpset,
		stbl,
		alCons(predfn, alCons(metafn, acc)),
	)
}

